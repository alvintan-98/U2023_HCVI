/*************************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* PADPS1 VI Physical driver                                               *
\*************************************************************************/

#include "padps1.h"
#include <cmath>
#include <queue>
#include <map>
#include "config/xseries_padps1/PADps1Globals.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "dev/UTLConnectionManager.h"
#include "dev/UTLDriverSupport.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "Sequencer.h" // for IsSeqRecording() API
#include "support_lib/padps1/PADps1CalData.h"
#include "target_name.h" // for BUILD_ID
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "utl_PinML.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"
#include "UTLVIParallelMeasureSupport.h"
#include "include/dev/PinSupport.h"
#include "XDB/Xseries/derived/registers/PADPS1.h"
#include "testerbus/resource/SiteHelper.h"

//#define HW_DEBUG
//#define PADPS1_DEBUG
//#define PADPS1_DEBUG_GANG
//#define PADPS1_DEBUG_TIME
//#define PADPS1_DEBUG_CAPTURE
//#define BW_DEBUG
//#define CAL_DEBUG

#if defined(PADPS1_DEBUG) || defined(PADPS1_DEBUG_GANG) || defined(PADPS1_DEBUG_CAPTURE)
#include <iomanip>
#endif

#ifdef PADPS1_DEBUG_TIME
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#endif

using namespace LTXC;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

namespace {
  UTL_PROPERTY_MANAGER *propMgr(NULL);
  UTL_DELAY_MANAGER *delayMgr(NULL);

  char const DRIVER_NAME[] = "padps1";
  int const RESOURCE_CHANNEL_OFFSET(1);
  int const UTL_PADPS1_MAX_CHANNELS(80<<2); // 80 slots x 4 channels per slot
  double const PADPS1_DOUBLE_LSB(1e-12); // tolerance for double value (16 digits)
  int const PADPS1_USTIMEOUT_LSB(3); // 3us, based on STEPBUS 2 speed
  unsigned const PAR_CSR_1_CAPTURE(6); // Start the measurement
  double const PADPS1_CONNECT_DELAY(1e3);
  double const PADPS1_GATE_DELAY(12e3);
  double const PADPS1_RAIL_CLOSE_DELAY(5000);
  int const CLAMPDAC_DATA_SHIFT(2); //__HACK__ Bit chart is wrong and would require lots of SW re-write if fixed

  // Pin/Cache indexer for the XSeries PADPS1 instrument.
  // The default UTL_Resource has 4 (8 for UDS) instances per board
  // but some cache are really per board
  // This object handles this mapping.
  class PADPS1PinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
  public:
    PADPS1PinIndexer(Core::InstrumentTypeInfo const &tInfo, int itemsPerInstr = 1): typeInfo(tInfo), itemsPerInstr(itemsPerInstr) {}
    ~PADPS1PinIndexer() {}

    virtual int GetPinInstance(utl_PinSRec const &pinSRec) const {
//std::cout<<"PADPS1PinIndexer"<<itemsPerInstr<<"::GetPinInstance "<<(pinSRec.GetTesterBusResourceItem().getInstrInfo().getInstanceIndex() * itemsPerInstr)<< " vs "<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetPinInstance(pinSRec)<<std::endl;
      return pinSRec.GetTesterBusResourceItem().getInstrInfo().getInstanceIndex() * itemsPerInstr;
    }

    int GetNumInstances(int numInstances) const {
//std::cout<<"PADPS1PinIndexer"<<itemsPerInstr<<"::GetNumInstances("<<numInstances<<") "<<(typeInfo.getInstrumentList().size() * itemsPerInstr)<< " vs "<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetNumInstances(numInstances)<<std::endl;
      return typeInfo.getInstrumentList().size() * itemsPerInstr; // Num Cache items is NumBoards * itemsPerInstr.
    }

  private:
    Core::InstrumentTypeInfo const &typeInfo;
    int itemsPerInstr;

    PADPS1PinIndexer(PADPS1PinIndexer const &) = delete;
    PADPS1PinIndexer &operator=(PADPS1PinIndexer const &) = delete;
  };
  // returns a per-pin indexer
  UTL_PROPERTY_PINBASE_INDEXER const &indexerDef(UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
  // a per-board indexer
  UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard(&indexerDef);

  typedef enum {
    MEAS_CPU = 1,    // CPU trigger
    MEAS_SYNC_START, // trigger start
    MEAS_SYNC_STEP   // trigger step
  } MEAS_TRIGGER_MODE;

  // Because PADPS1 is an XSeries only instrument (using stepbus), UTL_PROPERTY_THREAD_SAFE cannot be turned on.
  // Thus at this time there is no need to lock all global variables with mutex.
  // TODO PTE on various design
  // gangMultiplier here is the hw resource multiplier (not he user channel multiplier):
  // apps user channel gangBy1 is hw resource gangBy2
  // apps user channel gangBy2 is hw resource gangBy4
  // apps user channel gangBy3 is hw resource gangBy6
  // apps user channel gangBy4 is hw resource gangBy8
  // 1. store gangBy[4,6,8]MasterRsrc and dynamically create ganged rsrcgrp
  // 2. store rsrcMasterGang (faster check ?) and map<master resID, ganged rsrcgrp> (may consume a lot of space due to map per resId thus per pin per site)
  // 3. store rsrcMasterGang (faster check ?) and map<master relRsrcID, ganged rsrcgrp across segments> with & segItr (save space)
  Core::SitelessHwResource rsrcMasterGang;
  Core::SitelessHwResource rsrcMasterAll; // contains rsrcMasterGang and all by rsrcs
  Core::SitelessHwResource rsrcGangAll; // contains all rsrcs used in ganged mode
  typedef std::map<int , Core::SitelessHwResource> RsrcGangMap; // <master resID, ganged rsrcgrp>
  RsrcGangMap rsrcGangMap;
  enum { // 4 user channels = 8 hw resources
    GANGED_BY_2 = 2,
    GANGED_BY_4 = 4,
    GANGED_BY_6 = 6,
    GANGED_BY_8 = 8,
    GANGED_CHANNELS_MAX = 4,
    GANGED_RESOURCES_MAX = 8,
  };
  unsigned const GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE(GANGED_RESOURCES_MAX + 1);
  Cosmos::BitMask gangInstancesByMultiplier[GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE];

  // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
  int getGangMultiplier(Core::ResourceItem const &rsrcItemMaster) {
#ifdef PADPS1_DEBUG_TIME
    int mult1(0), mult2(0);
		Cosmos::CpuTickTime time0;
    mult1 = (rsrcMasterGang.hasIntersect(rsrcItemMaster)) ? rsrcGangMap[rsrcItemMaster.getRsrcNum()].getNumResourceItems() : 1;
		Cosmos::CpuTickTime time1;
    RsrcGangMap::const_iterator itr(rsrcGangMap.find(rsrcItemMaster.getRsrcNum()));
    mult2 = (itr != rsrcGangMap.end()) ? itr->second.getNumResourceItems() : 1;
		Cosmos::CpuTickTime time2;
    std::cout<<mult1<<"="<<mult2<<" time1us="<<(time1.time(time0)*1e6)<<" time2us="<<(time2.time(time1)*1e6)<<std::endl;
#endif
    return (rsrcMasterGang.hasIntersect(rsrcItemMaster)) ? rsrcGangMap[rsrcItemMaster.getRsrcNum()].getNumResourceItems() : 1;
  }

  // expand the passed in master rsrcs with the associated ganged rsrcs
  void expandGangedRrcs(Core::Resource &rsrc) {
    Core::Resource rsrcMaster(rsrc);
    RsrcGangMap::const_iterator const &gEnd(rsrcGangMap.end());
    for (Core::RsrcItemIter rItr(rsrcMaster); !rItr.atEnd(); ++rItr) {
      RsrcGangMap::const_iterator gtr(rsrcGangMap.find(rItr.getIterId()));
      if (gtr != gEnd)
        rsrc += gtr->second;
    }
  }

  // ********** Idriver Property helpers **********
  VI_PR PADPS1_PR_LOCAL(static_cast<VI_PR>(0));

  // set isGang to true to return the ganged constraints and store and initialize ganged values (constraints and values are adjusted by the property)
  // isGang true is valid only with UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
  // warning: caller is responsible to adjust value with gang when calling SetCache(int instance, ...)
  template<typename TBase, typename TValue>
  class PADPS1_PR_NUM_PM1D : public TBase
  {
  protected:
    static const UTL::SV_TYPE ITER_SVTYPE = TValue::TYPE;
    typedef typename TBase::TFund TFund;

  public:
    PADPS1_PR_NUM_PM1D(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund mini, TFund maxi, TFund init/*, UTL_PROPERTY_PINBASE_INDEXER const &idxer = indexerDef*/, bool isGang = false) :
      TBase(propertyId, usageFlags, maxRsrcPerBucket, init/*, idxer*/),
      _min(mini), _max(maxi), isGang(isGang) {
      if (isGang && !(usageFlags & UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS))
        COSMOS_THROW(Cosmos::RuntimeError, static_cast<char const *>(this->GetName()), "isGang true is valid only with usageFlags containing UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS");
    }
    virtual ~PADPS1_PR_NUM_PM1D() {}

    // cannot be called with isGang true
    void GetConstraints(TFund &mini, TFund &maxi) const {
      mini = _min; maxi = _max;
    }

    virtual void GetConstraints(utl_IPinML const &pins, TValue &mini, TValue &maxi) const {
      if (!isGang) {
        mini = _min;
        maxi = _max;
      }
      else {
        utl_IPinMLIter pinItr;
        utl_IRWDataM1DIter<ITER_SVTYPE> minItr(mini, pinItr);
        utl_IRWDataM1DIter<ITER_SVTYPE> maxItr(maxi, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
          TFund const gangMultiplier((isGang) ? getGangMultiplier(rsrcItemMaster) : 1);
          *minItr = _min * gangMultiplier;
          *maxItr = _max * gangMultiplier;
        }
      }
    }

    virtual void GetConstraints(int hwType, TFund &mini, TFund &maxi) const {
      // TODO how to implement?
      TFund const gangMultiplier((isGang) ? GANGED_RESOURCES_MAX : 1);
      mini = _min * gangMultiplier;
      maxi = _max * gangMultiplier;
    }

    virtual void InitializeCache(int const instance = -1) {
      TBase::InitializeCache(instance); // init to init value
      if (this->HasCache()) {
        if (isGang) { // adjust with gang multiplier
          TFund const init(this->GetInitValue());
          if (instance == -1) { // if entire cache
            for (int multiplier(GANGED_BY_2); multiplier < GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE; multiplier += 2) {
              Cosmos::BitMask &gangInstances(gangInstancesByMultiplier[multiplier]);
              for (Cosmos::BitMask::iterator bItr(gangInstances.begin()); !bItr.atEnd(); ++bItr)
                SetCache(*bItr, init * multiplier);
            }
          }
          else // if single instance (1-based)
            COSMOS_THROW(Cosmos::RuntimeError, static_cast<char const *>(this->GetName()), "InitializeCache(instance != -1) is not supported");
        }
      }
    }

    // warning: caller is responsible to adjust value with gang when calling SetCache(int instance, ...)
    using TBase::SetCache;

    // overwrite SetCache(utl_IPinML, ...) to adjust with gang multiplier
    virtual void SetCache(utl_IPinML const &pins, TValue const &value) {
      if (this->HasCache()) {
        utl_IPinMLIter pinItr;
        utl_IRDataM1DIter<ITER_SVTYPE> valItr(const_cast<TValue &>(value), pinItr);
        for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
          Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
          TFund const gangMultiplier((isGang) ? getGangMultiplier(rsrcItemMaster) : 1);
          //TODO bitmask instances for gang
          SetCache((*pinItr).GetInstance(), (*valItr) * gangMultiplier);
        }
      }
    }

  protected:
    bool const isGang;

  private:
    TFund _min, _max;
  };
  typedef PADPS1_PR_NUM_PM1D<UTL_PROPERTY_FLOAT_PM1D, FloatM1D> PADPS1_PR_FLOAT_PM1D;

  typedef UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> PADPS1_PR_CONNECT_PATH;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> PADPS1_PR_CONNECT_MODE;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE> PADPS1_PR_SWITCH_MODE;
  typedef UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> PADPS1_PR_CONNECT_STATE;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> PADPS1_PR_FORCE_TYPE;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE> PADPS1_PR_ACCURACY;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> PADPS1_PR_MEASURE_TYPE;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE> PADPS1_PR_MEASURE_MODE;
  typedef PADPS1_PR_NUM_PM1D<UTL_PROPERTY_INT_PM1D, IntM1D> PADPS1_PR_INT_PM1D;
  typedef PADPS1_PR_NUM_PM1D<UTL_PROPERTY_UNSIGNED_PM1D, UnsignedM1D> PADPS1_PR_UNSIGNED_PM1D;

  struct LsbValue {
    double const coeff[Core::InstrCal::COEFF_GO_MAX]; // int 2 double conversion coeffs
  };

  struct RangeValue {
    int const index; // index
    double const dval; // double value
    unsigned const ival; // register value
    LsbValue const lsb;
  };

  LsbValue const CI_LSB = {{0.0, 1.146 / 1024.0}};  // Iclamp LSB
  LsbValue const CV_LSB = {{0.0, 17.66 / 1024.0}};  // Vclamp LSB

  RangeValue const rangeValuesFV[PADPS1::RANGEFV_MAX] = {
    {PADPS1::RANGEFV_4V,   4.0, CH1_CSR_FV_RANGE_RESET << CH1_CSR_FV_RANGE_OFFSET, {{ 4.08,  8.16 / 65536.0}}},
    {PADPS1::RANGEFV_8V,   8.0, 0x1 << CH1_CSR_FV_RANGE_OFFSET, {{ 8.16, 16.32 / 65536.0}}},
    {PADPS1::RANGEFV_16V, 16.0, 0x3 << CH1_CSR_FV_RANGE_OFFSET, {{16.32, 32.64 / 65536.0}}},
  };
  RangeValue const rangeValuesFI[PADPS1::RANGEI_MAX] = {
    {PADPS1::RANGEI_2p5uA, 2.5e-6, 0x6 << CH1_CSR_I_RANGE_OFFSET, {{2.55e-6, 5.1e-6  / 65536.0}}},
    {PADPS1::RANGEI_5uA,   5.0e-6, CH1_CSR_I_RANGE_RESET << CH1_CSR_I_RANGE_OFFSET, {{5.1e-6,  1.02e-5 / 65536.0}}},
    {PADPS1::RANGEI_50uA,  5.0e-5, 0x1 << CH1_CSR_I_RANGE_OFFSET, {{5.1e-5,  1.02e-4 / 65536.0}}},
    {PADPS1::RANGEI_500uA, 5.0e-4, 0x2 << CH1_CSR_I_RANGE_OFFSET, {{5.1e-4,  1.02e-3 / 65536.0}}},
    {PADPS1::RANGEI_5mA,   5.0e-3, 0x3 << CH1_CSR_I_RANGE_OFFSET, {{5.1e-3,  1.02e-2 / 65536.0}}},
    {PADPS1::RANGEI_50mA,  5.0e-2, 0x4 << CH1_CSR_I_RANGE_OFFSET, {{5.1e-2,  1.02e-1 / 65536.0}}},
    {PADPS1::RANGEI_1A,    1.0,    0x5 << CH1_CSR_I_RANGE_OFFSET, {{2.3181,  4.6363  / 65536.0}}}
  };
  RangeValue const rangeValuesMV[PADPS1::RANGEMV_MAX] = {
    {PADPS1::RANGEMV_2V,   2.0, 0xF << PAR_CSR_1_MRANGE_OFFSET, {{0.0, 1.02 *  2.5 / 32767.0}}}, //unused
    {PADPS1::RANGEMV_4V,   4.0, 0xE << PAR_CSR_1_MRANGE_OFFSET, {{0.0, 1.02 *  5.0 / 32767.0}}},
    {PADPS1::RANGEMV_8V,   8.0, 0xD << PAR_CSR_1_MRANGE_OFFSET, {{0.0, 1.02 * 10.0 / 32767.0}}},
    {PADPS1::RANGEMV_16V, 16.0, 0xC << PAR_CSR_1_MRANGE_OFFSET, {{0.0, 1.02 * 20.0 / 32767.0}}},
  };
  RangeValue const rangeValuesMI[PADPS1::RANGEI_MAX] = {
    {PADPS1::RANGEI_2p5uA, 2.5e-6, 0x6 << PAR_CSR_1_MRANGE_OFFSET, {{0.0, -0.99908  * 1.02 * 2.5e-6 / 32767.0}}},
    {PADPS1::RANGEI_5uA,   5.0e-6, 0x0 << PAR_CSR_1_MRANGE_OFFSET, {{0.0, -0.99908  * 1.02 * 5.0e-6 / 32767.0}}},
    {PADPS1::RANGEI_50uA,  5.0e-5, 0x1 << PAR_CSR_1_MRANGE_OFFSET, {{0.0, -0.99908  * 1.02 * 5.0e-5 / 32767.0}}},
    {PADPS1::RANGEI_500uA, 5.0e-4, 0x2 << PAR_CSR_1_MRANGE_OFFSET, {{0.0, -1.000079 * 1.02 * 5.0e-4 / 32767.0}}},
    {PADPS1::RANGEI_5mA,   5.0e-3, 0x3 << PAR_CSR_1_MRANGE_OFFSET, {{0.0, -1.002296 * 1.02 * 0.005  / 32767.0}}},
    {PADPS1::RANGEI_50mA,  5.0e-2, 0x4 << PAR_CSR_1_MRANGE_OFFSET, {{0.0, -1.000203 * 1.02 * 0.05   / 32767.0}}},
    {PADPS1::RANGEI_1A,    1.0,    0x5 << PAR_CSR_1_MRANGE_OFFSET, {{0.0, -1.16453  * 1.02 * 1.0    / 32767.0}}}
  };

  Cosmos::ConstArrayOfDouble const iSrcClampsCalCoeffDefault(PADPS1::iSrcClampsDefault, Core::InstrCal::COEFF_GO_MAX, false);

  Cosmos::ConstArrayOfDouble const iSinkClampsCalCoeffDefault(PADPS1::iSinkClampsDefault, Core::InstrCal::COEFF_GO_MAX, false);

  Cosmos::ConstArrayOfDouble const vPosClampsCalCoeffDefault(PADPS1::vPosClampsDefault, Core::InstrCal::COEFF_GO_MAX, false);

  Cosmos::ConstArrayOfDouble const vNegClampsCalCoeffDefault(PADPS1::vNegClampsDefault, Core::InstrCal::COEFF_GO_MAX, false);

  double applyCalCoeffs(double value, Cosmos::ConstArrayOfDouble const &calCoeff) {
#ifdef CAL_DEBUG
printf("applyCalCoeffs  offset = %e, gain = %e\n", calCoeff[Core::InstrCal::COEFF_C0], calCoeff[Core::InstrCal::COEFF_C1]);
#endif
    return calCoeff[Core::InstrCal::COEFF_C0] + calCoeff[Core::InstrCal::COEFF_C1] * value;
  }

  unsigned int convertDouble2Int(double fval, LsbValue const &lsb) {
#ifdef HW_DEBUG
#if 0
    std::cout<<"  convertDouble2Int:"<<std::endl;
    std::cout<<"    fval="<<fval
      <<", offset="<<lsb.coeff[Core::InstrCal::COEFF_C0]
      <<", gain="<<lsb.coeff[Core::InstrCal::COEFF_C1]
      <<std::hex
      <<", hwval=0x"<< static_cast<unsigned int>((fval + lsb.coeff[Core::InstrCal::COEFF_C0]) / lsb.coeff[Core::InstrCal::COEFF_C1] + 0.5)
      <<std::dec
      <<std::endl;
#endif
#endif
#ifdef CAL_DEBUG
    printf("convertDouble2Int  fval = %f, lsb.coeffCOEFF_C0] = %e, lsb.coeffCOEFF_C1] = %e\n", fval, lsb.coeff[Core::InstrCal::COEFF_C0], lsb.coeff[Core::InstrCal::COEFF_C1]);
#endif
   return static_cast<unsigned int>(static_cast<int>((fval + lsb.coeff[Core::InstrCal::COEFF_C0]) / lsb.coeff[Core::InstrCal::COEFF_C1] + 0.5));
  }

  double convertInt2Double(int ival, LsbValue const &lsb) {
#ifdef HW_DEBUG
#if 0
    std::cout<<"  convertInt2Double:"<<std::endl
      <<std::hex
      <<"    ival=0x"<<ival
      <<std::dec
      <<", offset="<<lsb.coeff[Core::InstrCal::COEFF_C0]
      <<", gain="<<lsb.coeff[Core::InstrCal::COEFF_C1]
      <<", fval="<<ival * lsb.coeff[Core::InstrCal::COEFF_C1] - lsb.coeff[Core::InstrCal::COEFF_C0]
      <<std::endl;
#endif
#endif
    return ival * lsb.coeff[Core::InstrCal::COEFF_C1] - lsb.coeff[Core::InstrCal::COEFF_C0];
  }

  // specifications per channel (thus Ivalue are halves for each hw resources)
  // Voltage mode        High           Low
  // railV         [-  5 V,+ 20 V]   [- 5 V,+12 V]
  // railI         [-500mA,+500mA]   [- 2 A,+ 2 A]
  // range FV,MV   [-  2 V,+ 16 V]   [-2V,+8V],[-2V,+4V]
  // CV            [-  5 V,+ 20 V]   [- 5 V,+12 V]
  // CI            [-1.02A,+1.02A]   [-2.04A,+2.04A]
  // range FI      [-1.02A,+1.02A]   [-2.04A,+2.04A]
  // range FI,MI   +-10uA,100uA,1mA,10mA,100mA,2A but FI/MI val < 500mA if HI

  // range I enum and dval are common to FI and MI, thus these functions are globals
  // getHwRangeI needs RangeValue due to different due to different ival and lsb for FI and MI
  RangeValue const &getHwRangeI(RangeValue const ranges[], double hwrange) {
    if ((hwrange - ranges[PADPS1::RANGEI_1A].dval) > fabs(ranges[PADPS1::RANGEI_1A].lsb.coeff[Core::InstrCal::COEFF_C1])) // only for protection, should never be here
      COSMOS_THROW(Cosmos::RuntimeError, "Invalid hwrange",
                   "getHwRangeI(hwrange) should be called with unganged hwrange");
    return ranges[(hwrange - ranges[PADPS1::RANGEI_2p5uA].dval < fabs(ranges[PADPS1::RANGEI_2p5uA].lsb.coeff[Core::InstrCal::COEFF_C1])) ? PADPS1::RANGEI_2p5uA :
                  (hwrange - ranges[PADPS1::RANGEI_5uA  ].dval < fabs(ranges[PADPS1::RANGEI_5uA  ].lsb.coeff[Core::InstrCal::COEFF_C1])) ? PADPS1::RANGEI_5uA :
                  (hwrange - ranges[PADPS1::RANGEI_50uA ].dval < fabs(ranges[PADPS1::RANGEI_50uA ].lsb.coeff[Core::InstrCal::COEFF_C1])) ? PADPS1::RANGEI_50uA :
                  (hwrange - ranges[PADPS1::RANGEI_500uA].dval < fabs(ranges[PADPS1::RANGEI_500uA].lsb.coeff[Core::InstrCal::COEFF_C1])) ? PADPS1::RANGEI_500uA :
                  (hwrange - ranges[PADPS1::RANGEI_5mA  ].dval < fabs(ranges[PADPS1::RANGEI_5mA  ].lsb.coeff[Core::InstrCal::COEFF_C1])) ? PADPS1::RANGEI_5mA :
                  (hwrange - ranges[PADPS1::RANGEI_50mA ].dval < fabs(ranges[PADPS1::RANGEI_50mA ].lsb.coeff[Core::InstrCal::COEFF_C1])) ? PADPS1::RANGEI_50mA :
                  PADPS1::RANGEI_1A];
  }

  // range I enum and dval are common to FI and MI, thus these functions are globals
  // getHwRangeI needs RangeValue due to different due to different ival and lsb for FI and MI
  RangeValue const &getHwRangeI(RangeValue const ranges[], unsigned hwrange) {
    if (hwrange > ranges[PADPS1::RANGEI_2p5uA].ival) // only for protection, should never be here
      COSMOS_THROW(Cosmos::RuntimeError, "Invalid hwrange",
                   "getHwRangeI(hwrange) should be called with unganged hwrange");
    return ranges[(hwrange == ranges[PADPS1::RANGEI_2p5uA].ival) ? PADPS1::RANGEI_2p5uA :
                  (hwrange == ranges[PADPS1::RANGEI_5uA  ].ival) ? PADPS1::RANGEI_5uA :
                  (hwrange == ranges[PADPS1::RANGEI_50uA ].ival) ? PADPS1::RANGEI_50uA :
                  (hwrange == ranges[PADPS1::RANGEI_500uA].ival) ? PADPS1::RANGEI_500uA :
                  (hwrange == ranges[PADPS1::RANGEI_5mA  ].ival) ? PADPS1::RANGEI_5mA :
                  (hwrange == ranges[PADPS1::RANGEI_50mA ].ival) ? PADPS1::RANGEI_50mA :
                  PADPS1::RANGEI_1A];
  }

  void promoteRangeI(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) {
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter rangeItr(rangeM1D, pinItr);
    utl_IRWFloatM1DIter hwRangeItr(hwRange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      // since we do not expand the gang resource, there is only one resource item
      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      double const range((fabs(*rangeItr) - PADPS1_DOUBLE_LSB) / gangMultiplier);
      *hwRangeItr = rangeValuesFI[//(range < rangeValuesFI[PADPS1::RANGEI_2p5uA].dval) ? PADPS1::RANGEI_2p5uA : // not available to user
                                  (range < rangeValuesFI[PADPS1::RANGEI_5uA  ].dval) ? PADPS1::RANGEI_5uA   :
                                  (range < rangeValuesFI[PADPS1::RANGEI_50uA ].dval) ? PADPS1::RANGEI_50uA  :
                                  (range < rangeValuesFI[PADPS1::RANGEI_500uA].dval) ? PADPS1::RANGEI_500uA :
                                  (range < rangeValuesFI[PADPS1::RANGEI_5mA  ].dval) ? PADPS1::RANGEI_5mA   :
                                  (range < rangeValuesFI[PADPS1::RANGEI_50mA ].dval) ? PADPS1::RANGEI_50mA  :
                                                                                       PADPS1::RANGEI_1A].dval;
      *hwRangeItr *= gangMultiplier;
    }
  }

  double const PADPS1_RAILV_MAX_HI( 20.0); // FV R16V, current < 0.5A
  double const PADPS1_RAILV_MIN_HI(- 5.0);

  double const PADPS1_RAILV_MAX_LO( 12.0); // 8V and 4V range
  double const PADPS1_RAILV_MIN_LO(- 5.0);

  double const PADPS1_CLAMPI_SRC_MAX(1.02);
  double const PADPS1_CLAMPI_SRC_MIN(0.0); // sw min
  double const PADPS1_CLAMPI_SRC_DEF(PADPS1_CLAMPI_SRC_MAX);
  double const PADPS1_CLAMPI_SINK_MAX(0.0);
  double const PADPS1_CLAMPI_SINK_MIN(-PADPS1_CLAMPI_SRC_MAX);
  double const PADPS1_CLAMPI_SINK_DEF(PADPS1_CLAMPI_SINK_MIN);

  double const PADPS1_CLAMPV_MAX_MIN( 0.0);
  double const PADPS1_CLAMPV_MAX_MAX(16.32);
  double const PADPS1_CLAMPV_MAX_DEF(rangeValuesFV[PADPS1::RANGEFV_8V].dval); // default is 8V range
  double const PADPS1_CLAMPV_MIN_MIN(-2.32);
  double const PADPS1_CLAMPV_MIN_MAX(PADPS1_CLAMPV_MAX_MIN);

  double const PADPS1_MAX_VOLTAGE_HI(rangeValuesFV[PADPS1::RANGEFV_16V].dval); // // FV R16V, current < 0.5A
  double const PADPS1_MIN_VOLTAGE_HI( -2.0);

  double const PADPS1_MAX_VOLTAGE_LO(rangeValuesFV[PADPS1::RANGEFV_8V].dval); // 8V and 4V range
  double const PADPS1_MIN_VOLTAGE_LO(-2.0);
  double const PADPS1_DEFAULT_VOLTAGE(0.0);

  double const PADPS1_MAX_CURRENT_HI(rangeValuesFI[PADPS1::RANGEI_1A].dval / 4.0); // // FV R16V, current < 0.5A
  double const PADPS1_MIN_CURRENT_HI(-PADPS1_MAX_CURRENT_HI);

  double const PADPS1_MAX_CURRENT_LO(rangeValuesFI[PADPS1::RANGEI_1A].dval); // 8V and 4V range
//  double const PADPS1_MIN_CURRENT_LO(-PADPS1_MAX_CURRENT_LO);

  double const PADPS1_MAX_VRANGE(rangeValuesFV[PADPS1::RANGEFV_16V].dval);
  double const PADPS1_MIN_VRANGE(rangeValuesFV[PADPS1::RANGEFV_4V].dval);

  double const PADPS1_MAX_IRANGE(rangeValuesFI[PADPS1::RANGEI_1A].dval);
  double const PADPS1_MIN_IRANGE(10e-6);

  double const PADPS1_CONFIGI_MAX(PADPS1_MAX_CURRENT_LO * +GANGED_RESOURCES_MAX);
  double const PADPS1_CONFIGI_MIN(-PADPS1_CONFIGI_MAX);

  double const PADPS1_MEASURE_INVALID_DEF(UTL_FAIL_VALUE);
  unsigned int const PADPS1_MEASURE_AVGCOUNT_DEF(1);
  unsigned const PADPS1_MEASURE_SAMPLES_MIN(1);
  unsigned const PADPS1_MEASURE_SAMPLES_MAX(4095);
  unsigned const PADPS1_MEASURE_SAMPLES_DEF(PADPS1_MEASURE_SAMPLES_MIN);
  unsigned const PADPS1_ACCUM_MEASURE_SAMPLES_MIN(0);
  unsigned const PADPS1_ACCUM_MEASURE_SAMPLES_MAX(PADPS1_MEASURE_SAMPLES_MAX);
  unsigned const PADPS1_ACCUM_MEASURE_SAMPLES_DEF(PADPS1_ACCUM_MEASURE_SAMPLES_MIN);
  double const PADPS1_MEASURE_SAMPLE_PERIOD_LSB(4.0e-6);
  double const PADPS1_MEASURE_SAMPLE_PERIOD_MIN(4.0e-6); // OK hardcode because it's multiple of LSB
  double const PADPS1_MEASURE_SAMPLE_PERIOD_MAX(4.0e-6 * 65536); // OK hardcode because it's multiple of LSB
  double const PADPS1_MEASURE_SAMPLE_PERIOD_DEF(PADPS1_MEASURE_SAMPLE_PERIOD_MIN);
  double const PADPS1_MEASURE_FILTER_FREQ_DEF(60e3); // hw measure bandwidth

  STEPREG const ISHARE_INTERNAL_GANG[GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE][GANGED_RESOURCES_MAX] = { // [multiplier][rsrcRelId]
    {0}, {0},
    { // mult=GANGED_BY_2
     ISHARE_INTERNAL_M1_S2, 0,  // rsrcRelId=0,
     ISHARE_INTERNAL_M3_S4, 0,  // rsrcRelId=2
     ISHARE_INTERNAL_M5_S6, 0,  // rsrcRelId=4
     ISHARE_INTERNAL_M7_S8, 0}, // rsrcRelId=6
    {0},
    { // mult=GANGED_BY_4
     ISHARE_INTERNAL_M1_S4 | ISHARE_INTERNAL_M1_S3 | ISHARE_INTERNAL_M1_S2, // rsrcRelId=0
     0, 0, 0,
     ISHARE_INTERNAL_M5_S8 | ISHARE_INTERNAL_M5_S7 | ISHARE_INTERNAL_M5_S6, // rsrcRelId=4
     0, 0, 0},
    {0},
    { // mult=GANGED_BY_6, rsrcRelId=0
     ISHARE_INTERNAL_M1_S6 | ISHARE_INTERNAL_M1_S5 | ISHARE_INTERNAL_M1_S4 | ISHARE_INTERNAL_M1_S3 | ISHARE_INTERNAL_M1_S2},
    {0},
    { // mult=GANGED_BY_8, rsrcRelId=0
     ISHARE_INTERNAL_M1_S8 | ISHARE_INTERNAL_M1_S7 | ISHARE_INTERNAL_M1_S6 | ISHARE_INTERNAL_M1_S5 | ISHARE_INTERNAL_M1_S4 | ISHARE_INTERNAL_M1_S3 | ISHARE_INTERNAL_M1_S2}
  };

  class GangRegister {
  public:
    GangRegister() {}
    ~GangRegister() {}

    void insert(int slot, int multiplier, int rsrcRelId) {
      if (!gangRegValues.count(slot))
        gangRegValues.insert(GangRegValueMap::value_type(slot, GetShadowedRegister(slot, ISHARE_INTERNAL)));

      gangRegValues[slot] |= ISHARE_INTERNAL_GANG[multiplier][rsrcRelId];
#ifdef PADPS1_DEBUG_GANG
      std::cout<<"insert S"<<std::setw(2)<<slot<<" multiplier"<<multiplier<<" rsrcRelId"<<rsrcRelId<<" -> 0x"<<std::setw(4)<<std::hex<<gangRegValues[slot]<<std::dec<<std::endl;
#endif
    }

    void erase(int slot, int multiplier, int rsrcRelId) {
      if (!gangRegValues.count(slot))
        gangRegValues.insert(GangRegValueMap::value_type(slot, GetShadowedRegister(slot, ISHARE_INTERNAL)));

      gangRegValues[slot] &= ~ISHARE_INTERNAL_GANG[multiplier][rsrcRelId];
#ifdef PADPS1_DEBUG_GANG
      std::cout<<"erase S"<<std::setw(2)<<slot<<" multiplier"<<multiplier<<" rsrcRelId"<<rsrcRelId<<" -> 0x"<<std::setw(4)<<std::hex<<gangRegValues[slot]<<std::dec<<std::endl;
#endif
    }

    void write() {
      for (GangRegValueMap::const_iterator gtr(gangRegValues.begin()), gEnd(gangRegValues.end()); gtr != gEnd; ++gtr) {
        WriteRegister(gtr->first, ISHARE_INTERNAL, gtr->second);
#ifdef PADPS1_DEBUG_GANG
std::cout<<"wr S"<<std::setw(2)<<(gtr->first)<<" ISHARE_INTERNAL 0x"<<std::setw(4)<<std::hex<<(gtr->second)<<std::dec<<std::endl;
#endif
      }
      gangRegValues.clear();
    }

  private:
    typedef std::map<int, STEPREG> GangRegValueMap; // map<slot, reg value>
    GangRegValueMap gangRegValues;
  };

  // Ammeter & Load Compensation
  double const PADPS1_COMP_MIN(0.0);
  double const PADPS1_COMP_MAX(DBL_MAX);
  double const PADPS1_COMP_DEF(PADPS1_COMP_MIN);
  unsigned const CH1_COMP_COMP_GAIN2_X1P5(0x0);
  unsigned const CH1_COMP_COMP_GAIN2_X5(CH1_COMP_COMP9_);
  unsigned const CH1_COMP_COMP_GAIN1_X0(0x0 << CH1_COMP_COMP_GAIN_OFFSET);
  unsigned const CH1_COMP_COMP_GAIN1_X1_16(0x1 << CH1_COMP_COMP_GAIN_OFFSET);
  unsigned const CH1_COMP_COMP_GAIN1_X1_4(0x2 << CH1_COMP_COMP_GAIN_OFFSET);
  unsigned const CH1_COMP_COMP_GAIN1_X1(0x4 << CH1_COMP_COMP_GAIN_OFFSET);
  unsigned const CH1_COMP_COMP_GAIN1_X4(0x8 << CH1_COMP_COMP_GAIN_OFFSET);
  enum {COMPENSATION_TIME_10US, COMPENSATION_TIME_50US, COMPENSATION_TIME_500US, COMPENSATION_TIME_5KUS, COMPENSATION_TIME_INF, COMPENSATION_TIME_MAX};
  RangeValue const CompensationTimes[COMPENSATION_TIME_MAX] = {
    {COMPENSATION_TIME_10US,  1e-5, 0x8 << CH1_COMP_COMP_TIME_OFFSET, {{0.0, 1.0}}},
    {COMPENSATION_TIME_50US,  5e-5, 0x4 << CH1_COMP_COMP_TIME_OFFSET, {{0.0, 1.0}}},
    {COMPENSATION_TIME_500US, 5e-4, 0x2 << CH1_COMP_COMP_TIME_OFFSET, {{0.0, 1.0}}},
    {COMPENSATION_TIME_5KUS,  5e-3, 0x1 << CH1_COMP_COMP_TIME_OFFSET, {{0.0, 1.0}}},
    {COMPENSATION_TIME_INF,   0.0 , 0x0 << CH1_COMP_COMP_TIME_OFFSET, {{0.0, 1.0}}} // don't use, see SPR127753
  };
  RangeValue const &getHwCompensationTime(double hwcompTime) {
    return CompensationTimes[(hwcompTime == CompensationTimes[COMPENSATION_TIME_10US ].dval) ? COMPENSATION_TIME_10US :
                             (hwcompTime == CompensationTimes[COMPENSATION_TIME_50US ].dval) ? COMPENSATION_TIME_50US :
                             (hwcompTime == CompensationTimes[COMPENSATION_TIME_500US].dval) ? COMPENSATION_TIME_500US :
                             COMPENSATION_TIME_5KUS];
  }

  ////////////////////////////////////////////////////
  // GDT class
  ////////////////////////////////////////////////////
  class PADPS1_GDT_Instrument: public UTL_VI_GDT_Instrument
  {
  public:
    PADPS1_GDT_Instrument(int hwType) : UTL_VI_GDT_Instrument(hwType) {
    }

    void InitializeSpecific();
  };

  ////////////////////////////////////////////////////////////////////////////////
  // begin Settling time calculation
  ////////////////////////////////////////////////////////////////////////////////
  // Ts = slewRate*dV + settleTime
  struct SettlingTimeFactors {
    double slewRate;
    double settleTime;
  };

  SettlingTimeFactors const settlingTimeFactors[PADPS1::RANGEFV_MAX][COMPENSATION_TIME_MAX][PADPS1::RANGEI_MAX] = {
    { // RANGEFV_4V
      { // RANGEFV_4V COMPENSATION_TIME_10US Gain=0
        {0.000000, 0.000145}, // 2.5uA
        {0.000000, 0.000145}, // 5  uA
        {0.000000, 0.000145}, // 50 uA
        {0.000000, 0.000145}, // 500uA
        {0.000000, 0.000145}, // 5  mA
        {0.000000, 0.000145}, // 50 mA
        {0.000000, 0.000145}  // 1   A
      },
      { // RANGEFV_4V COMPENSATION_TIME_50US Gain=0
        {0.000083,  0.000004}, // 2.5uA
        {0.000083,  0.000004}, // 5  uA
        {0.000081,  0.000004}, // 50 uA
        {0.000081,  0.000004}, // 500uA
        {0.000081, -0.000016}, // 5  mA
        {0.000035,  0.000074}, // 50 mA
        {0.000038,  0.000069}  // 1   A
      },
      { // RANGEFV_4V COMPENSATION_TIME_500US Gain=0
        {0.000660, -0.000137}, // 2.5uA
        {0.000660, -0.000137}, // 5  uA
        {0.000655, -0.000147}, // 50 uA
        {0.000655, -0.000147}, // 500uA
        {0.000585, -0.000077}, // 5  mA
        {0.000272,  0.000276}, // 50 mA
        {0.000252,  0.000316}  // 1   A
      },
      { // RANGEFV_4V COMPENSATION_TIME_5KUS Gain=0
        {0.005806*1.05, -0.000278}, // 2.5uA
        {0.005806*1.05, -0.000278}, // 5  uA
        {0.005746*1.05, -0.000097}, // 50 uA
        {0.005746*1.05, -0.000097}, // 500uA
        {0.005401*1.05,  0.000205}, // 5  mA
        {0.002631     ,  0.002262}, // 50 mA
        {0.002631     ,  0.002020}  // 1   A
      },
      { // RANGEFV_4V COMPENSATION_TIME_INF Gain=0
        {0}, {0}, {0}, {0}, {0}, {0}, {0} // invalid
      }
    },
    { // RANGEFV_8V
      { // RANGEFV_8V COMPENSATION_TIME_10US Gain=0
        {0.000000, 0.000145}, // 2.5uA
        {0.000000, 0.000145}, // 5  uA
        {0.000000, 0.000145}, // 50 uA
        {0.000000, 0.000145}, // 500uA
        {0.000000, 0.000145}, // 5  mA
        {0.000000, 0.000145}, // 50 mA
        {0.000000, 0.000145}  // 1   A
      },
      { // RANGEFV_8V COMPENSATION_TIME_50US Gain=0
        {0.000067, 0.000041}, // 2.5uA
        {0.000067, 0.000041}, // 5  uA
        {0.000067, 0.000036}, // 50 uA
        {0.000066, 0.000032}, // 500uA
        {0.000061, 0.000037}, // 5  mA
        {0.000034, 0.000078}, // 50 mA
        {0.000034, 0.000078}  // 1   A
      },
      { // RANGEFV_8V COMPENSATION_TIME_500US Gain=0
        {0.000606, 0.000101}, // 2.5uA
        {0.000606, 0.000101}, // 5  uA
        {0.000600, 0.000115}, // 50 uA
        {0.000600, 0.000115}, // 500uA
        {0.000541, 0.000162}, // 5  mA
        {0.000270, 0.000501}, // 50 mA
        {0.000265, 0.000501}  // 1   A
      },
      { // RANGEFV_8V COMPENSATION_TIME_5KUS Gain=0
        {0.005574*1.05, 0.001879}, // 2.5uA
        {0.005574*1.05, 0.001879}, // 5  uA
        {0.005574*1.05, 0.001879}, // 50 uA
        {0.005564*1.05, 0.001959}, // 500uA
        {0.005040*1.05, 0.002221}, // 5  mA
        {0.002621     , 0.004701}, // 50 mA
        {0.002550     , 0.004842}  // 1   A
      },
      { // RANGEFV_8V COMPENSATION_TIME_INF Gain=0
        {0}, {0}, {0}, {0}, {0}, {0}, {0} // invalid
      }
    },
    { // RANGEFV_16V //TODO HW need to provide data, for now same as R8V
      { // RANGEFV_16V COMPENSATION_TIME_10US Gain=0
        {0.000000, 0.000145}, // 2.5uA
        {0.000000, 0.000145}, // 5  uA
        {0.000000, 0.000145}, // 50 uA
        {0.000000, 0.000145}, // 500uA
        {0.000000, 0.000145}, // 5  mA
        {0.000000, 0.000400}, // 50 mA
        {0.000000, 0.000400}  // 1   A
      },
      { // RANGEFV_16V COMPENSATION_TIME_50US Gain=0
        {0.000067, 0.000041}, // 2.5uA
        {0.000067, 0.000041}, // 5  uA
        {0.000067, 0.000036}, // 50 uA
        {0.000066, 0.000032}, // 500uA
        {0.000061, 0.000037}, // 5  mA
        {0.000034, 0.000078}, // 50 mA
        {0.000034, 0.000078}  // 1   A
      },
      { // RANGEFV_16V COMPENSATION_TIME_500US Gain=0
        {0.000606, 0.000101}, // 2.5uA
        {0.000606, 0.000101}, // 5  uA
        {0.000600, 0.000115}, // 50 uA
        {0.000600, 0.000115}, // 500uA
        {0.000541, 0.000162}, // 5  mA
        {0.000270, 0.000501}, // 50 mA
        {0.000265, 0.000501}  // 1   A
      },
      { // RANGEFV_16V COMPENSATION_TIME_5KUS Gain=0
        {0.005574*1.05, 0.001879}, // 2.5uA
        {0.005574*1.05, 0.001879}, // 5  uA
        {0.005574*1.05, 0.001879}, // 50 uA
        {0.005564*1.05, 0.001959}, // 500uA
        {0.005040*1.05, 0.002221}, // 5  mA
        {0.002621     , 0.004701}, // 50 mA
        {0.002550     , 0.004842}  // 1   A
      },
      { // RANGEFV_16V COMPENSATION_TIME_INF Gain=0
        {0}, {0}, {0}, {0}, {0}, {0}, {0} // invalid
      }
    }
  };

void computeFVSettlingTime(double vstart, double vstop,
                           SettlingTimeFactors const &factors,
                           double &accumulatedTime)
// This function calculates the settling time in seconds for FV mode and 
// adds it to the accumulatedTime argument.
{
  double const settlingTime(factors.slewRate * fabs(vstop - vstart) + factors.settleTime);
  if (settlingTime > accumulatedTime)
    accumulatedTime = settlingTime;
}

enum PADPS1_CONNECTION_TYPE
{
    PADPS1_CONNECTION_FORCE_SENSE,
    PADPS1_CONNECTION_ABUS
};       

// This function returns the connection settling time in us.
void computeConnectSettlingTime(PADPS1_CONNECTION_TYPE type, CONNECT_STATE state, double &accumulatedTime) 
{
  double settlingTime(0.0);
  switch (type) {
  case PADPS1_CONNECTION_FORCE_SENSE:
    settlingTime = (CONNECT_ON == state) ? 400e-6 : 200e-6;
    break;
  case PADPS1_CONNECTION_ABUS:
    settlingTime = (CONNECT_ON == state) ? 300e-6 : 50e-6;
    break;
  }
  if (settlingTime > accumulatedTime)
    accumulatedTime = settlingTime;
}       
////////////////////////////////////////////////////////////////////////////////
// end Settling time calculation
////////////////////////////////////////////////////////////////////////////////

  struct PADPS1GangInfo {
    int  maxGangedNum;
    bool isMaster;
  };
  PADPS1GangInfo padps1GangInfo[] = {
    {0, false}, // padding
    {4,  true}, // chan 1 - subchannels 1a / 1b
    {1, false}, // chan 2 - subchannels 2a / 2b
    {2,  true}, // chan 3 - subchannels 3a / 3b
    {1, false}  // chan 4 - subchannels 4a / 4b
  };

  class PADPS1_PR_GATE_STATE : public UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>
  {
  public:
    PADPS1_PR_GATE_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                         int maxRsrcPerBucket, VI_GATE_STATE init,
                         UTL_PROPERTY_PINBASE_INDEXER const &idxer = indexerDef,
                         std::vector<VI_GATE_STATE> const &&constraints = std::vector<VI_GATE_STATE>()) :
      UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>(propertyId, usageFlags, maxRsrcPerBucket, init, idxer, std::move(constraints)) {
    }

    void Write(utl_IPinML const &pins, VIGateStateM1D const &value);

  private:
  };

  // Config
  class PADPS1_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PADPS1_PR_CONFIG_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                           PADPS1_PR_FLOAT_PM1D *prConfigV,
                           PADPS1_PR_FLOAT_PM1D *prConfigI,
                           PADPS1_PR_CONNECT_PATH *prConnectPath,
                           PADPS1_PR_GATE_STATE *prGateState,
                           PADPS1_PR_FLOAT_PM1D *prClampISink,
                           PADPS1_PR_FLOAT_PM1D *prClampISrc,
                           PADPS1_PR_FLOAT_PM1D *prForceI,
                           PADPS1_PR_FLOAT_PM1D *prForceIRange,
                           PADPS1_PR_FLOAT_PM1D *prMeasureIRange,
                           PADPS1_PR_FLOAT_PM1D *prVrailMin,
                           PADPS1_PR_FLOAT_PM1D *prVrailMax) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      prConfigV(prConfigV), prConfigI(prConfigI),
      prConnectPath(prConnectPath), prGateState(prGateState),
      prClampISink(prClampISink), prClampISrc(prClampISrc),
      prForceI(prForceI), prForceIRange(prForceIRange),
      prMeasureIRange(prMeasureIRange),
      prVrailMin(prVrailMin), prVrailMax(prVrailMax) {
    }

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    void SetIndependent(utl_PinSRec const &pin, GangRegister &gangReg);
    Core::Resource createGangResourceGroup(std::string const &masterRsrcName, Cosmos::BitMask const &gangMask, int gangMultiplier) const;

    Core::SitelessHwResource rsrcMasterGangStatic; // all master rsrcs ganged by pintype Interpreter (PackageTool)
    Core::SitelessHwResource rsrcMasterGangDynamic; // all master rsrcs dynamically ganged by calling SetConfig
    PADPS1_PR_FLOAT_PM1D *prConfigI;
    PADPS1_PR_FLOAT_PM1D *prClampISink;
    PADPS1_PR_FLOAT_PM1D *prClampISrc;
    PADPS1_PR_FLOAT_PM1D *prForceI;
    PADPS1_PR_FLOAT_PM1D *prForceIRange;
    PADPS1_PR_FLOAT_PM1D *prMeasureIRange;
    PADPS1_PR_FLOAT_PM1D *prConfigV;
    PADPS1_PR_CONNECT_PATH *prConnectPath;
    PADPS1_PR_GATE_STATE *prGateState;

  private:
    PADPS1_PR_FLOAT_PM1D *prVrailMin;
    PADPS1_PR_FLOAT_PM1D *prVrailMax;

    bool validatePinType(utl_IPinMLIter const &pinItr) const;
    bool validateConnection(utl_IPinMLIter const &pinItr, int gangMultiplier) const;
  };

  // Connect
  class PADPS1_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PADPS1_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                            PADPS1_PR_CONNECT_PATH *prConnectPath,
                            PADPS1_PR_CONNECT_MODE *prHSConnectMode,
                            PADPS1_PR_CONNECT_MODE *prLSConnectMode,
                            PADPS1_PR_GATE_STATE *prGateState,
                            PADPS1_PR_SWITCH_MODE *prSwitchMode) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      prConnectPath(prConnectPath), prHSConnectMode(prHSConnectMode), prLSConnectMode(prLSConnectMode),
      prGateState(prGateState),
      prSwitchMode(prSwitchMode) {
    }

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    PADPS1_PR_CONNECT_PATH *prConnectPath;
    PADPS1_PR_CONNECT_MODE *prHSConnectMode;
    PADPS1_PR_CONNECT_MODE *prLSConnectMode;
    PADPS1_PR_GATE_STATE *prGateState;
    PADPS1_PR_SWITCH_MODE *prSwitchMode;

  private:
    void writeDisconnect(Core::ResourceItem const &rsrcItem, VI_GATE_STATE gateState, VI_SWITCH_MODE switchMode);
    void writeConnectHs(Core::ResourceItem const &rsrcItem, VI_GATE_STATE gateState, VI_CONNECT_MODE hsMode, VI_SWITCH_MODE switchMode);
  };

  // Compensation
  class PADPS1_PR_BANDWIDTH_FACTORS_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PADPS1_PR_BANDWIDTH_FACTORS_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                                      PADPS1_PR_FLOAT_PM1D *prBandwidthT2,
                                      PADPS1_PR_FLOAT_PM1D *prBandwidthG,
                                      UTL_PROPERTY_FLOAT_PM1D *prCompensationTime) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      prBandwidthT2(prBandwidthT2), prBandwidthG(prBandwidthG),
      prCompensationTime(prCompensationTime) {
    }

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    void writeCompensation(Core::ResourceItem const &rsrcItemMaster, int inst, double timeT2, double gain, bool isUpdateCache = true, bool isWriteHw = true);

    PADPS1_PR_FLOAT_PM1D *prBandwidthT2;
    PADPS1_PR_FLOAT_PM1D *prBandwidthG;
    UTL_PROPERTY_FLOAT_PM1D *prCompensationTime;

  private:
  };

  class PADPS1_PR_BANDWIDTHV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PADPS1_PR_BANDWIDTHV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                               PADPS1_PR_FLOAT_PM1D *prCompensationVCLoad,
                               PADPS1_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup,
                               PADPS1_PR_FORCE_TYPE *prForceType,
                               PADPS1_PR_FLOAT_PM1D *prMeasureIRange) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      prCompensationVCLoad(prCompensationVCLoad),
      prForceType(prForceType),
      prBandwidthFactorsSetup(prBandwidthFactorsSetup),
      prMeasureIRange(prMeasureIRange) {
    }

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    // capacitance is the non ganged value
    void writeCapacitance(Core::ResourceItem const &rsrcItemMaster, int instMaster, double capacitance, int rangeiIdx);

    PADPS1_PR_FLOAT_PM1D *prCompensationVCLoad;
    PADPS1_PR_FORCE_TYPE *prForceType;

  private:
    PADPS1_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup;
    PADPS1_PR_FLOAT_PM1D *prMeasureIRange;

    enum { CapacitanceSize = 5 };
    static double const Capacitance[CapacitanceSize];
    static double const BandwidthTimeT2s[PADPS1::RANGEI_MAX][CapacitanceSize];
    // table compGains not copied since it's all 0 for now in safe settings
  };

  class PADPS1_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
  {
  public:
    PADPS1_PR_DEFAULT_BANDWIDTH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                                PADPS1_PR_FLOAT_PM1D *prCompensationVCLoad,
                                PADPS1_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup,
                                PADPS1_PR_FORCE_TYPE *prForceType) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags),
      prCompensationVCLoad(prCompensationVCLoad),
      prBandwidthFactorsSetup(prBandwidthFactorsSetup),
      prForceType(prForceType) {
    }

    void Write(utl_IPinML const &pins, int const &value);

  private:
    PADPS1_PR_FLOAT_PM1D *prCompensationVCLoad;
    PADPS1_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup;
    PADPS1_PR_FORCE_TYPE *prForceType;
  };

  // Force
  class PADPS1_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PADPS1_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                           PADPS1_PR_FORCE_TYPE *prForceType,
                           PADPS1_PR_FLOAT_PM1D *prForceV,
                           PADPS1_PR_FLOAT_PM1D *prForceVRange,
                           PADPS1_PR_FLOAT_PM1D *prClampISink,
                           PADPS1_PR_FLOAT_PM1D *prClampISrc,
                           PADPS1_PR_GATE_STATE *prGateState,
                           PADPS1_PR_FLOAT_PM1D *prMeasureIRange,
                           PADPS1_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup,
                           PADPS1_PR_FLOAT_PM1D *prVrailMax,
                           PADPS1_PR_FLOAT_PM1D *prVrailMin) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      prForceType(prForceType), prForceV(prForceV), prForceVRange(prForceVRange),
      prClampISink(prClampISink), prClampISrc(prClampISrc),
      prGateState(prGateState),
      prMeasureIRange(prMeasureIRange),
      prBandwidthFactorsSetup(prBandwidthFactorsSetup),
      prVrailMax(prVrailMax),
      prVrailMin(prVrailMin) {
    }

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value); 

    void writeForceV(Core::ResourceItem const &rsrcItem,
                     int inst,
                     PADPS1::PADps1CalData const &calData,
                     double forcev,
                     RangeValue const &rangeVal,
                     double cisrc,
                     double cisink,
                     bool isModeChanged,
                     bool isRangeChanged,
                     bool isIClampChanged);
    RangeValue const &getHwRangeV(double hwrange) const;
    void promoteRangeV(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const;

    PADPS1_PR_FORCE_TYPE *prForceType;
    PADPS1_PR_FLOAT_PM1D *prForceV;
    PADPS1_PR_FLOAT_PM1D *prForceVRange;
    PADPS1_PR_FLOAT_PM1D *prClampISink;
    PADPS1_PR_FLOAT_PM1D *prClampISrc;
    PADPS1_PR_FLOAT_PM1D *prMeasureIRange;
    PADPS1_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup;
    PADPS1_PR_FLOAT_PM1D *prVrailMax;
    PADPS1_PR_FLOAT_PM1D *prVrailMin;

  private:
    PADPS1_PR_GATE_STATE *prGateState;

    void promoteClampI(int rfvIndex, double &cisrc, double &cisink);
    void writeClampI(Core::ResourceItem const &rsrcItem, double cisrc, double cisink);
  };

  // forward declaration
  class PADPS1_PR_MEASURE_SETUP;

  // This property implements the force current setup.
  // The voltage clamps are tied to the measure voltage range. If a value outside of that
  // range is passed, the corresponding clamp will be set to the maximum possible absolute
  // value for the range and if a higher range that can accommodate the clamp setting is
  // selected later on, the correct clamp value will be set automatically. In other words, the
  // driver will always try to accommodate the clamp setting while clamps, ranges and modes
  // are being changed, and if it can not, it will use the maximum possible absolute value for the
  // current range.
  class PADPS1_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PADPS1_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                           PADPS1_PR_FORCE_TYPE *prForceType,
                           PADPS1_PR_FLOAT_PM1D *prForceI,
                           PADPS1_PR_FLOAT_PM1D *prForceIRange,
                           PADPS1_PR_FLOAT_PM1D *prClampVMin,
                           PADPS1_PR_FLOAT_PM1D *prClampVMax,
                           PADPS1_PR_FLOAT_PM1D *prVrailMax,
                           PADPS1_PR_FLOAT_PM1D *prVrailMin,
                           PADPS1_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup,
                           PADPS1_PR_MEASURE_SETUP *prMeasureSetup) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      prForceType(prForceType),
      prForceI(prForceI),
      prForceIRange(prForceIRange),
      prClampVMin(prClampVMin),
      prClampVMax(prClampVMax),
      prVrailMax(prVrailMax),
      prVrailMin(prVrailMin),
      prBandwidthFactorsSetup(prBandwidthFactorsSetup),
      prMeasureSetup(prMeasureSetup) {
    }

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    void writeForceRangeI(Core::ResourceItem const &rsrcItem, RangeValue const & ifrangeVal, bool isForceModeChanged);
    void writeClampsV(Core::ResourceItem const &rsrcItem, int inst, double vclampMax, double vclampMin);
    void writeRailsV(Core::ResourceItem const &rsrcItem, int inst, double vclampMax, double iforce, double gangMultiplier);
    void writeForceI(Core::ResourceItem const &rsrcItem, PADPS1::PADps1CalData const &calData, double iforce, RangeValue const & ifrangeVal);

    PADPS1_PR_FORCE_TYPE *prForceType;
    PADPS1_PR_FLOAT_PM1D *prForceI;
    PADPS1_PR_FLOAT_PM1D *prForceIRange;
    PADPS1_PR_FLOAT_PM1D *prClampVMin;
    PADPS1_PR_FLOAT_PM1D *prClampVMax;

  private:
    PADPS1_PR_FLOAT_PM1D *prVrailMax;
    PADPS1_PR_FLOAT_PM1D *prVrailMin;
    PADPS1_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup;
    PADPS1_PR_MEASURE_SETUP *prMeasureSetup;
  };
  // prForceVSetup and prForceISetup must be global because of circular dependency with prGateState
  PADPS1_PR_FORCEV_SETUP *prForceVSetup(0);
  PADPS1_PR_FORCEI_SETUP *prForceISetup(0);

  // Analog bus and cal bus
  enum PADPS1_ABUS_CONNECTION_ID {
    PADPS1_ABUS_CONNECTION_ABUS_LOCAL,
    PADPS1_ABUS_CONNECTION_ABUS_REMOTE,
    PADPS1_ABUS_CONNECTION_ABUS_REMOTE_HIZ,
    PADPS1_ABUS_CONNECTION_ABUS_VM,
    PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HF,
    PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HFLF
  };

  class PADPS1_PR_ABUS_CONNECT_QUERY : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PADPS1_PR_ABUS_CONNECT_QUERY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {
    }

    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
  };

  class PADPS1_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:    
    PADPS1_PR_ABUS_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                                 PADPS1_PR_CONNECT_SETUP *prConnectSetup) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      prConnectSetup(prConnectSetup) {
    }

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  private:
    PADPS1_PR_CONNECT_SETUP *prConnectSetup;
  };

  // Miscellaneous
  class PADPS1_PR_RAILSV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PADPS1_PR_RAILSV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {
    }

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    // no Write; padps1 does not support rail
  };

  class PADPS1_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
  {
  public:
    PADPS1_PR_TIMEOUT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, double mini, double maxi, double init) :
      UTL_PROPERTY_FLOAT_S(propertyId, usageFlags, init),
      _min(mini), _max(maxi) {
    }
    void GetConstraints(double &mini, double &maxi) const {
      mini = _min; maxi = _max;
    }

  private:
    double _min, _max;
  };

  double const PADPS1_TIMEOUT_MIN = 0.0;
  double const PADPS1_TIMEOUT_MAX = 120.0; // no max, comply with all other idrivers
  double const PADPS1_TIMEOUT_DEF = 1.0; // default 1s in UTL

#ifdef HW_DEBUG

  typedef enum {
    DBG_CONFIG         = 0x0001,
    DBG_CONNECT        = 0x0002,
    DBG_FORCE          = 0x0004, // force and clamp
    DBG_MEAS_SETUP     = 0x0008,
    DBG_READ_MEAS      = 0x0010,
    DBG_COMPENSATION   = 0x0020,
    DBG_MISC           = 0x0040,
    DBG_ALL            = DBG_CONFIG       |
                         DBG_CONNECT      |
                         DBG_FORCE        |
                         DBG_MEAS_SETUP   |
                         DBG_READ_MEAS    |
                         DBG_COMPENSATION |
                         DBG_MISC
  } DBG_FIELDS;

  // < rsrcRelId, STEPREG >
  typedef std::map<int, STEPREG> ClampDac;
  // < slot, ClampDac >
  std::map<int, ClampDac> posClampDacs;
  std::map<int, ClampDac> negClampDacs;

  void readHwState(
    unsigned int dbgFields,
    std::string const & func,
    const utl_PinSRec& pin, 
    int inst,
    Core::ResourceItem const &rsrcItem,
    PADPS1::PADps1CalData const &calData
  )
  {
    int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
    int const slot(rsrcItem.getSlotId());
    int const rsrcRelId(rsrcItem.getInstrRelativeId());
    std::cout<<std::endl<<"readHwState: called by "<<func
      <<", slot=" <<slot
      <<", inst=" <<inst
      <<", rsrcRelId="<<rsrcRelId;
    if (!UTL_DRIVER_MANAGER::IsUDSProgram())
      std::cout<<"-"<<(rsrcRelId+1);
    std::cout<<std::endl;

    // Connect/Disconnect
    if (dbgFields & DBG_CONNECT) {
      std::cout<<"  Connect/Disconnect: "<<std::endl;
      STEPREG gateOffReg(0), gateOnReg(0), forceReg(0), senseReg(0), abReg(0), caReg(0), diffReg(0);
      ReadRegister(slot, GATEOFF, &gateOffReg);
      ReadRegister(slot, GATEON, &gateOnReg);
      ReadRegister(slot, FO_RELAY, &forceReg);
      ReadRegister(slot, SE_RELAY, &senseReg);
      ReadRegister(slot, AB_RELAY, &abReg);
      ReadRegister(slot, CA_RELAY, &caReg);
      ReadRegister(slot, DIFF_RELAY, &diffReg);
      std::cout<< "    "<<std::hex
        <<"GATEOFF=0x"<<(gateOffReg & GATEOFF_CH)
        <<" GATEON=0x"<<(gateOnReg & GATEON_CH)
        <<" FO_RELAY=0x"<<(forceReg & FO_RELAY_FORCE_RLY)
        <<" SE_RELAY=0x"<<(senseReg & (SE_RELAY_SENSE_RLY | SE_RELAY_GS_TO_GND))
        <<" AB_RELAY=0x"<<(abReg & (AB_RELAY_AB_RLY1 | AB_RELAY_AB_RLY2 | AB_RELAY_AB_RLY3 | AB_RELAY_AB_RLY4 | AB_RELAY_CALBUS))
        <<" CA_RELAY=0x"<<(caReg & CA_RELAY_CH)
        <<" DIFF_RELAY=0x"<<(diffReg & DIFF_RELAY_CH);
      std::cout<<std::dec<<std::endl<<std::endl;
    }

    // Force and Clamp
    if (dbgFields & DBG_FORCE) {
      std::cout<<"  Force/Clamp: "<<std::endl;
      STEPREG railEnReg(GetShadowedRegister(slot, P20V_POS_RAIL_EN) & P20V_POS_RAIL_EN_CH);
      STEPREG chCsrRegs[gangMultiplierDef];
      STEPREG chForceDacRegs[gangMultiplierDef];
      STEPREG clampDacReg;
      for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
        ReadRegister(slot, CH1_CSR + rsrcRelId + gdx, &chCsrRegs[gdx]);
        ReadRegister(slot, CH1_FORCEDAC + rsrcRelId + gdx, &chForceDacRegs[gdx]);
      }
      // since only one register for both neg and pos clamps, the CLAMPDAC is overwritten
      //ReadRegister(slot, CLAMPDAC_1_4 + rsrcRelId >> 2, &clampDacReg);
      // get from CLAMPDAC from the sw cache
      STEPREG negClampDacReg(0);
      std::map<int, ClampDac>::iterator negClampDacsItr(negClampDacs.find(slot));
      if (negClampDacsItr != negClampDacs.end()) {
        ClampDac::iterator negClampDacItr(negClampDacsItr->second.find(rsrcRelId));
        if (negClampDacItr != negClampDacsItr->second.end())
          negClampDacReg = negClampDacItr->second;
      }
      std::map<int, ClampDac>::iterator posClampDacItr(posClampDacs.find(slot));
      STEPREG posClampDacReg(0);
      std::map<int, ClampDac>::iterator posClampDacsItr(posClampDacs.find(slot));
      if (posClampDacsItr != posClampDacs.end()) {
        ClampDac::iterator posClampDacItr(posClampDacsItr->second.find(rsrcRelId));
        if (posClampDacItr != posClampDacsItr->second.end())
          posClampDacReg = posClampDacItr->second;
      }
      int const negClampCh(1 + (negClampDacReg & CLAMPDAC_1_4_REG_SEL) >> (CLAMPDAC_1_4_REG_SEL_OFFSET + 1));
      int const posClampCh(1 + (posClampDacReg & CLAMPDAC_1_4_REG_SEL) >> (CLAMPDAC_1_4_REG_SEL_OFFSET + 1));

      for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
        STEPREG const chCsrReg(chCsrRegs[gdx]);
        STEPREG const chForceDacReg(chForceDacRegs[gdx]);
        if (chCsrReg & CH1_CSR_FORCE_VOLTAGE) { // force voltage mode
          int const vfrange((chCsrReg & CH1_CSR_FV_RANGE) >> CH1_CSR_FV_RANGE_OFFSET);
          std::string vfrangeStr;
          int vfrangeE(0);
          if (vfrange == 0) {
            vfrangeStr = "4V";
            vfrangeE = PADPS1::RANGEFV_4V;
          } else if (vfrange == 1) {
            vfrangeStr = "8V";
            vfrangeE = PADPS1::RANGEFV_8V;
          } else if (vfrange == 3) {
            vfrangeStr = "16V";
            vfrangeE = PADPS1::RANGEFV_16V;
          }
          double const nclamp(-convertInt2Double(negClampDacReg & CLAMPDAC_1_4_DATA, CI_LSB));
          double const pclamp(convertInt2Double(posClampDacReg & CLAMPDAC_1_4_DATA, CI_LSB));
          double const vforce(convertInt2Double(chForceDacReg & CH1_FORCEDAC_DATA, rangeValuesFV[vfrangeE].lsb));
          std::cout<<"    id="<<(rsrcRelId + gdx)
            <<" vrange="<<vfrangeStr
            <<" vforce="<<vforce
            <<"V nclamp="<<nclamp
            <<"A pclamp="<<pclamp
            <<std::hex
            <<"A rails=0x"<<railEnReg
            <<std::dec
            <<std::endl;
        } else { // force current mode
          int const ifrange((chCsrReg & CH1_CSR_I_RANGE) >> CH1_CSR_I_RANGE_OFFSET);
          std::string ifrangeStr;
          int ifrangeE(0);
          if (ifrange == 0) {
            ifrangeStr = "5uA";
            ifrangeE = PADPS1::RANGEI_5uA;
          } else if (ifrange == 1) {
            ifrangeStr = "50uA";
            ifrangeE = PADPS1::RANGEI_50uA;
          } else if (ifrange == 2) {
            ifrangeStr = "500uA";
            ifrangeE = PADPS1::RANGEI_500uA;
          } else if (ifrange == 3) {
            ifrangeStr = "5mA";
            ifrangeE = PADPS1::RANGEI_5mA;
          } else if (ifrange == 4) {
            ifrangeStr = "50mA";
            ifrangeE = PADPS1::RANGEI_50mA;
          } else if (ifrange == 5) {
            ifrangeStr = "1A";
            ifrangeE = PADPS1::RANGEI_1A;
          } else if (ifrange == 6) {
            ifrangeStr = "2.5uA";
            ifrangeE = PADPS1::RANGEI_2p5uA;
          }
          double const nclamp(-convertInt2Double(negClampDacReg & CLAMPDAC_1_4_DATA, CV_LSB));
          double const pclamp(convertInt2Double(posClampDacReg & CLAMPDAC_1_4_DATA, CV_LSB));
          double const iforce(convertInt2Double(chForceDacReg & CH1_FORCEDAC_DATA, rangeValuesFI[ifrangeE].lsb));
          std::cout << "    id="<<(rsrcRelId + gdx)
            <<" irange="<<ifrangeStr
            <<" iforce="<<iforce
            <<"A nclamp="<<nclamp
            <<"V pclamp="<<pclamp
            <<std::hex
            <<"V rails=0x"<<railEnReg
            <<std::dec
            <<std::endl;
        }
      }
      std::cout<< std::endl;
    }

    // Compensation 
    if (dbgFields & DBG_COMPENSATION) {
      std::cout<<"  Compensation:"<<std::endl;
      for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
        STEPREG regValHw(0);
        ReadRegister(slot, CH1_COMP + rsrcRelId + gdx, &regValHw);
        int const dcTest((regValHw & CH1_COMP_DC_TEST) >> CH1_COMP_DC_TEST_OFFSET);
        int const comp9((regValHw & CH1_COMP_COMP9_) >> CH1_COMP_COMP9__OFFSET);
        int const compGain((regValHw & CH1_COMP_COMP_GAIN) >> CH1_COMP_COMP_GAIN_OFFSET);
        int const compTime((regValHw & CH1_COMP_COMP_TIME) >> CH1_COMP_COMP_TIME_OFFSET);
        std::string dcTestStr(dcTest ? "diag" : "default");
        std::string comp9Str(comp9 ? "lg:x5" : "lg:x1.5");
        std::string compGainStr("none");
        if (compGain == 0)
          compGainStr = "lgc:x0";
        else if (compGain == 1)
          compGainStr = "lgc:x0.0625";
        else if (compGain == 2)
          compGainStr = "lgc:x0.25";
        else if (compGain == 4)
          compGainStr = "lgc:x1";
        else if (compGain == 8)
          compGainStr = "lgc:x4";

        std::string compTimeStr("none");
        if (compTime == 0)
          compTimeStr = "itc:infinite,lst:unused";
        else if (compTime == 1)
          compTimeStr = "itc:4.5ms,lst:9400us";
        else if (compTime == 2)
          compTimeStr = "itc:450us,lst:940us";
        else if (compTime == 4)
          compTimeStr = "itc:50us,lst:98us";
        else if (compTime == 8)
          compTimeStr = "itc:9us,lst:14us";

        std::cout<<"    "
          <<" id="<<(rsrcRelId + gdx)
          <<" dcTest="<<dcTestStr
          <<" comp9_="<<comp9Str
          <<" compGain="<<compGainStr
          <<" compTime="<<compTimeStr
          <<std::hex
          <<" compHw=0x"<<regValHw
          <<std::dec
          <<std::endl;
      }
    }

    // Measure Setup
    if (dbgFields & DBG_MEAS_SETUP) {
      std::cout<<"  MeasureSetup:"<<std::endl;
      for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
        STEPREG parCsrReg;
        STEPREG numSampleReg;
        STEPREG periodReg;
        ReadRegister(slot, PAR_CSR_1 + rsrcRelId + gdx, &parCsrReg);
        ReadRegister(slot, PAR_NUM_SAMPLES_1 + rsrcRelId + gdx, &numSampleReg);
        ReadRegister(slot, PAR_SKIP_1 + rsrcRelId + gdx, &periodReg);
        periodReg &= PAR_SKIP_1_COUNT;
        double const period((periodReg + 1) * PADPS1_MEASURE_SAMPLE_PERIOD_LSB);
        unsigned int const syncSel((parCsrReg & PAR_CSR_1_SYNC_SEL) >> PAR_CSR_1_SYNC_SEL_OFFSET);
        unsigned int const mrange((parCsrReg & PAR_CSR_1_MRANGE) >> PAR_CSR_1_MRANGE_OFFSET);
        unsigned int const capMode((parCsrReg & PAR_CSR_1_CAP_MODE) >> PAR_CSR_1_CAP_MODE_OFFSET);
        unsigned int const capState((parCsrReg & PAR_CSR_1_CAP_STATE) >> PAR_CSR_1_CAP_STATE_OFFSET);
        std::string mrangeStr("none");
        if (mrange == 0x0)  // current
          mrangeStr = "5uA";
        else if (mrange == 0x1)
          mrangeStr = "50uA";
        else if (mrange == 0x2)
          mrangeStr = "500uA";
        else if (mrange == 0x3)
          mrangeStr = "5mA";
        else if (mrange == 0x4)
          mrangeStr = "50mA";
        else if (mrange == 0x5)
          mrangeStr = "1A";
        else if (mrange == 0x6)
          mrangeStr = "2.5uA";
        else if (mrange == 0xc) // voltage
          mrangeStr = "16V";
        else if (mrange == 0xd)
          mrangeStr = "8V";
        else if (mrange == 0xe)
          mrangeStr = "4V";
        else if (mrange == 0xf)
          mrangeStr = "2V";

        std::string capModeStr("none");
        if (capMode == 0x0)
          capModeStr = "starts-right-away";
        else if (capMode == 0x1)
          capModeStr = "cpu-trigger";
        else if (capMode == 0x2)
          capModeStr = "start-trig";
        else if (capMode == 0x3)
          capModeStr = "step-trig";

        std::string capStateStr("none");
        if (capState == 0x0)
          capStateStr = "idle";
        else if (capState == 0x1) 
          capStateStr = "armed-wait-for-cpu";
        else if (capState == 0x2)
          capStateStr = "armed-wait-for-sync-start";
        else if (capState == 0x3)
          capStateStr = "blocked-wait-for-sync-step";
        else if (capState == 0x4)
          capStateStr = "capture-err";
        else if (capState == 0x6)
          capStateStr = "capture-underway";
        else if (capState == 0x7)
          capStateStr = "done-need-to-empty-fifo";

        std::cout<<"    "
          <<" id="<<(rsrcRelId + gdx)
          <<" mrange="<<mrangeStr
          <<" capMode="<<capModeStr
          <<" capState="<<capStateStr
          <<" syncSel="<<(syncSel+1)
          <<" numSamples="<<numSampleReg
          <<" period="<<period
          <<std::hex
          <<" skip=0x"<<periodReg
          <<std::dec
          <<std::endl;
      }
      std::cout<<std::endl;
    }

    // Reead Measure
    if (dbgFields & DBG_READ_MEAS) {
      std::cout<<"  ReadMeasure: "<<std::endl;
      for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
        STEPREG fifoSampleReg;
        STEPREG fifoMtagReg;
        ReadRegister(slot, PAR_FIFO_SAMPLES_1 + rsrcRelId + gdx, &fifoSampleReg);
        ReadRegister(slot, PAR_FIFO_MTAG_1 + rsrcRelId + gdx, &fifoMtagReg);
        unsigned int const mtagMrange((fifoMtagReg & PAR_FIFO_MTAG_1_MRANGE) >> PAR_FIFO_MTAG_1_MRANGE_OFFSET);
        unsigned int const mtagFirst((fifoMtagReg & PAR_FIFO_MTAG_1_FIRST) >> PAR_FIFO_MTAG_1_FIRST_OFFSET);
        unsigned int const mtagLast((fifoMtagReg & PAR_FIFO_MTAG_1_LAST) >> PAR_FIFO_MTAG_1_LAST_OFFSET);
        unsigned int const mtagSync((fifoMtagReg & PAR_FIFO_MTAG_1_SYNC) >> PAR_FIFO_MTAG_1_SYNC_OFFSET);

        std::string mtagMrangeStr("none");
        if (mtagMrange == 0x0)
          mtagMrangeStr = "5uA";
        else if (mtagMrange == 0x1)
          mtagMrangeStr = "50uA";
        else if (mtagMrange == 0x2)
          mtagMrangeStr = "500uA";
        else if (mtagMrange == 0x3)
          mtagMrangeStr = "5mA";
        else if (mtagMrange == 0x4)
          mtagMrangeStr = "50mA";
        else if (mtagMrange == 0x5)
          mtagMrangeStr = "1A";
        else if (mtagMrange == 0x6)
          mtagMrangeStr = "2.5uA";
        else if (mtagMrange == 0xc)
          mtagMrangeStr = "16V";
        else if (mtagMrange == 0xd)
          mtagMrangeStr = "8V";
        else if (mtagMrange == 0xe)
          mtagMrangeStr = "4V";
        else if (mtagMrange == 0xf)
          mtagMrangeStr = "2V";

        std::cout<<"    "
          <<" id="<<(rsrcRelId + gdx)
          <<" mtagMrange="<<mtagMrangeStr
          <<" mtagFirst="<<mtagFirst
          <<" mtagLast="<<mtagLast
          <<" mtagSync="<<mtagSync
          <<" fifoSamples="<<fifoSampleReg
          <<std::endl;
      }
      std::cout<<std::endl;
    }
  }

  void readHwState(
    unsigned int dbgFields,
    std::string const & func,
    const utl_IPinML& pins
  )
  {
    int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
      int inst((*pinItr).GetInstance());
      Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
      expandGangedRrcs(rsrcGanged);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference((*rItr).getInstrInfo()));
        readHwState(dbgFields, func, *pinItr, inst, rItr.getResourceItem(), calData);
      }
    }
  }
#endif

};

int PADPS1_DRIVER::hwType(UTL_INVALID_HARDWARE_TYPE);

void PADPS1_PR_GATE_STATE::Write(utl_IPinML const &pins, VIGateStateM1D const &value)
{
#ifdef HW_DEBUG
    std::cout<<std::endl<<"GATE_STATE::Write: begin"<<std::endl;
#endif
  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef((isUds) ? 1 : GANGED_BY_2);
  int const chanMask((isUds) ? 0x1 : 0x3);
  utl_IPinMLIter pinItr;
  utl_IREnumM1DIter vItr(value, pinItr);
  double settlingTime(0.0);
        
  // Update the HW and the cache:
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    VI_GATE_STATE const gateState((VI_GATE_STATE)*vItr);
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
    Core::Resource rsrcGanged(rsrcItemMaster);
    expandGangedRrcs(rsrcGanged);
    for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
      if (! IsRedundant(inst, gateState)) {
        int const slot(rItr->getSlotId());
        int const rsrcRelId(rItr->getInstrRelativeId());

        switch(gateState) {
          case VI_GATE_ON: {
            STEPREG regValue = chanMask << rsrcRelId;
            WriteRegister(slot, GATEON, regValue);
            break;
          }
          case VI_GATE_OFF_LOZ: {
            STEPREG regValue = chanMask << rsrcRelId;
            WriteRegister(slot, GATEOFF, regValue);
            // TBD: force 0V?
            break;
          }
          case VI_GATE_OFF_HIZ: {
            STEPREG regValue = chanMask << rsrcRelId;
            WriteRegister(slot, GATEOFF, regValue);
            // TBD: force 0A?
            break;
          }
        }
        SetCache(inst, gateState);

        // Calculate the settling time in FV mode:
        if (prForceVSetup->prForceType->GetCache(inst) == VI_FORCE_V)
          computeFVSettlingTime(0, prForceVSetup->prForceV->GetCache(inst),
                                settlingTimeFactors[prForceVSetup->getHwRangeV(prForceVSetup->prForceVRange->GetCache(inst)).index][getHwCompensationTime(prForceVSetup->prBandwidthFactorsSetup->prCompensationTime->GetCache(inst)).index][getHwRangeI(rangeValuesMI, prForceVSetup->prMeasureIRange->GetCache(inst) / gangMultiplier).index],
                                settlingTime);
      }
    }
  }

#ifdef HW_DEBUG
    readHwState(DBG_CONNECT|DBG_COMPENSATION, "GATE_STATE::Write:", pins);
#endif

  // Queue a settling delay:
  if (settlingTime != 0.0) {
    delayMgr->QueueSystemDelay(settlingTime);
#ifdef HW_DEBUG
    std::cout<<"GATE_STATE::Write: end, settlingTime="<<settlingTime<<std::endl;
#endif
  }
}

////////////////////////////////////////////////////////////////////////////////
//  begin Config
////////////////////////////////////////////////////////////////////////////////
bool PADPS1_PR_CONFIG_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  bool isPass(true);
  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef((isUds) ? 1 : GANGED_BY_2);
  UTL_VI_CONFIG_SETUP_STRUCT const &val(static_cast<UTL_VI_CONFIG_SETUP_STRUCT const &>(value));
  switch(val.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK: {
    // TODO filter out pins set to gang in package tool, error or noop?
    // TODO check pins were disconnected and gated off?
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      isPass &= validatePinType(pinItr);

      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      int const rsrcRelId(rsrcItemMaster.getInstrRelativeId());
      if (rsrcRelId % 2) { // not the master channel of the group
        //  just invalidate and ignore the request if it is not a master pin
        UTL_ReportError(UTL_ERR_INVALID_PIN,
                        "SetConfigIndependent() must specify a master channel",
                        *pinItr, UTL_VOID, __FILE__, __LINE__);
        isPass = false;
      }
      isPass &= validateConnection(pinItr, getGangMultiplier(rsrcItemMaster));
    }
    break;
  }
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
    VIConfigModeM1D configMode(pins.GetNumPins(), val.Config);
    isPass &= propMgr->ValidateProperty(VI_PR_CONFIG_MODE, pins, configMode);
    // intentionally fall through to the code in the following case
  }
  case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
    // TODO check pins were disconnected and gated off?
    FloatM1D maxV(pins.GetNumPins(), val.MaxV);
    FloatM1D maxI(pins.GetNumPins(), val.MaxI);

    isPass &= propMgr->ValidateProperty(VI_PR_CONFIG_I, pins, maxI);
    isPass &= propMgr->ValidateProperty(VI_PR_CONFIG_V, pins, maxV);
    if ((maxV - PADPS1_DOUBLE_LSB) > rangeValuesFV[PADPS1::RANGEFV_8V].dval &&
        (maxI - PADPS1_DOUBLE_LSB) > (PADPS1_MAX_CURRENT_HI * +GANGED_CHANNELS_MAX)) { // 16V limited to 500mA per user channel
      isPass = false;
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Config current out of range for rails.",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_CONFIG_V),  val.MaxV,
                      propMgr->GetPropertyName(VI_PR_CONFIG_I),  val.MaxI,
                      "Max current for 20V rails", FloatS(PADPS1_MAX_CURRENT_HI * +GANGED_CHANNELS_MAX),
                      __FILE__, __LINE__);
    }

    Core::SitelessHwResource lrsrcMasterAll; // local rsrcs, update store rsrcs only after passing validation
    Core::SitelessHwResource lrsrcGangAll; // local rsrcs, update store rsrcs only after passing validation
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter iItr(maxI, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      isPass &= validatePinType(pinItr);

      int gangMultiplier(static_cast<int>(ceil((fabs(*iItr) - PADPS1_DOUBLE_LSB) / PADPS1_MAX_CURRENT_LO)));

      // check for error condition, can't supply requested current
      if (gangMultiplier <= 0 || gangMultiplier > GANGED_RESOURCES_MAX) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "PADPS1 requested ganged current out of range",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_CONFIG_I), FloatS(*iItr),
                        "Max constraint", FloatS(PADPS1_CONFIGI_MAX),
                        __FILE__, __LINE__);
        isPass = false;
      }

      if (lrsrcMasterAll.hasIntersect(rsrcItemMaster)) { //TODO remove
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Channel usage error - channel already used by another pin or site",
                        *pinItr,
                        "ResourceId", IntS(rsrcItemMaster.getRsrcNum()),
                        __FILE__, __LINE__);
        isPass = false;
      }

      // adjust multiplier to hw supported ratio
      if      (gangMultiplier > GANGED_BY_6) gangMultiplier = GANGED_BY_8;
      else if (gangMultiplier > GANGED_BY_4) gangMultiplier = GANGED_BY_6;
      else if (gangMultiplier > GANGED_BY_2) gangMultiplier = GANGED_BY_4;
      else if (!isUds) gangMultiplier = GANGED_BY_2;
      int const gangMultiplierOld(getGangMultiplier(rsrcItemMaster));
      isPass &= validateConnection(pinItr, (gangMultiplierOld > gangMultiplier) ? gangMultiplierOld : gangMultiplier);
      if (!isPass)
        return isPass;

      int const rsrcRelId(rsrcItemMaster.getInstrRelativeId());
      if (rsrcRelId % gangMultiplier ||
          (GANGED_BY_6 == gangMultiplier && rsrcRelId >= gangMultiplier)) { // not the master channel of the group
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Channel usage error - Channel is not a master channel of ganged group or ganged current request exceeds maximum allowed",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_CONFIG_I), FloatS(*iItr),
                        "Max constraint", FloatS(PADPS1_MAX_CURRENT_LO * gangMultiplier),
                        __FILE__, __LINE__);
        isPass = false;
      }
      else if (gangMultiplierDef < gangMultiplier) {
        int const rsrcItemId(rsrcItemMaster.getRsrcNum()); // valid only for master channel
        Cosmos::BitMask gangMask((gangMultiplier == GANGED_BY_8) ? "0-7" :
                                 (gangMultiplier == GANGED_BY_6) ? "0-5" :
                                 (gangMultiplier == GANGED_BY_4) ? "0-3" : "0-1");
        gangMask.shift(rsrcItemId);
        Core::Resource gangRsrc(createGangResourceGroup(rsrcItemMaster.getName(), gangMask, gangMultiplier));

        // rsrcMasterGangStatic filled in only for gangMultiplier > gangMultiplierDef
        if (rsrcMasterGangStatic.hasIntersect(gangRsrc)) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
                          "Invalid Pin for Ganging specified. Pin already ganged by PackageTool.",
                          *pinItr, UTL_VOID, __FILE__, __LINE__);
          isPass = false;
        }
        // rsrcMasterGangDynamic filled in only for gangMultiplier > gangMultiplierDef
        if (rsrcMasterGangDynamic.hasIntersect(gangRsrc)) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
                          "Invalid Config Setup - Pin must be in independent (unganged) config state",
                          *pinItr,
                          "Gang Multiplier", IntS(gangMultiplierOld),
                          __FILE__, __LINE__);
          isPass = false;
        }

        gangMask.clear();
        if (lrsrcGangAll.hasIntersect(gangRsrc)) {
          // gangMultiplier is valid for master rsrs only so only check against rsrcMasterGang
          gangRsrc &= rsrcMasterGang; // its' now the gangRsrcMasters
          for (Core::RsrcItemIter rItr(gangRsrc); !rItr.atEnd(); ++rItr)
            if (gangMultiplier != getGangMultiplier(rItr.getResourceItem()))
              gangMask += rItr.getInstrRelativeId() / gangMultiplierDef;
        }
        if (gangMask.any()) {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                          "Channel usage error - channel(s) already used by another pin with a different ganging",
                          *pinItr,
                          "Channel(s)", StringS(gangMask.str().c_str()),
                          __FILE__, __LINE__);
          isPass = false;
        }
        else
          lrsrcGangAll += gangRsrc;
      }
      lrsrcMasterAll += rsrcItemMaster;
    }
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (PADPS1/SetConfig)", NO_SITES,
                    "Property", this->GetName(),
                    "Task", IntS(val.Task),
                    __FILE__, __LINE__);
    isPass = false;
    break;
  }
  return isPass;
}

void PADPS1_PR_CONFIG_SETUP::SetIndependent(const utl_PinSRec& pin, GangRegister& gangReg)
{

    bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
    int const gangMultiplierDef((isUds) ? 1 : GANGED_BY_2);
    int const inst(pin.GetInstance());
    Core::ResourceItem const &rsrcItemMaster(pin.GetTesterBusResourceItem());

    // rsrcMasterGangDynamic filled in only for gangMultiplier > gangMultiplierDef
    if (!rsrcMasterGangDynamic.hasIntersect(rsrcItemMaster))
        return;  // skip master rsrcs not dynamically ganged

    Cosmos::BitMask gangInstances;
    int const gangMultiplierOld(getGangMultiplier(rsrcItemMaster));
    int const rsrcItemId(rsrcItemMaster.getRsrcNum());
    int const rsrcRelId(rsrcItemMaster.getInstrRelativeId());
    int const slot(pin.GetBoardSlot());

    // was ganged: delete old entry
    Core::SitelessHwResource rsrcGangOld(rsrcGangMap[rsrcItemId]);
    rsrcGangMap.erase(rsrcItemId);

    Cosmos::BitMask gangMask((isUds) ?
                                       ((gangMultiplierOld == GANGED_BY_8) ? "0-7" :
                                        (gangMultiplierOld == GANGED_BY_6) ? "0-5" :
                                        (gangMultiplierOld == GANGED_BY_4) ? "0-3" : "0-1") :
                                       ((gangMultiplierOld == GANGED_BY_8) ? "0-3" :
                                        (gangMultiplierOld == GANGED_BY_6) ? "0-2" :
                                        (gangMultiplierOld == GANGED_BY_4) ? "0-1" : "0"));
    gangMask.shift(inst);
    gangInstancesByMultiplier[gangMultiplierOld] -= gangMask;
    gangInstances += gangMask;
    gangReg.erase(slot, gangMultiplierOld, rsrcRelId);

    // fill gang map with default gangMultiplier
    if (!isUds)
    {
        for (Core::RsrcItemIter rItr(rsrcGangOld); !rItr.atEnd(); rItr += 2)
        {
            Cosmos::BitMask gangMask("0-1");
            Core::ResourceItem const &rsrcItemMaster(rItr.getResourceItem());
            int const rsrcItemId(rsrcItemMaster.getRsrcNum());
            gangMask.shift(rsrcItemId);
            rsrcGangMap.insert(RsrcGangMap::value_type(rsrcItemId, createGangResourceGroup(rsrcItemMaster.getName(), gangMask, gangMultiplierDef)));
            rsrcMasterAll += rsrcItemMaster;
            rsrcMasterGang += rsrcItemMaster;

            gangMask.clear();
            gangMask = "0";
            gangMask.shift(inst);
            gangInstancesByMultiplier[gangMultiplierDef] |= gangMask;
            gangInstances += gangMask;
            gangReg.insert(slot, gangMultiplierDef, rItr.getInstrRelativeId());
        }
    }
    else {
      rsrcMasterAll -= rsrcItemMaster;
      rsrcMasterGang -= rsrcItemMaster;
    }
    rsrcMasterGangDynamic -= rsrcItemMaster;

    // TODO any reg (other than gangReg) write?
    // maybe not since per rsrc setup did not change, just the caches

    for (Cosmos::BitMask::iterator bItr(gangInstances.begin()); !bItr.atEnd(); ++bItr)
    {
        double gangRatio(gangMultiplierDef);  // int to double
        gangRatio /= gangMultiplierOld;
        prConfigI->SetCache(*bItr, prConfigI->GetCache(*bItr) * gangRatio);
        prClampISink->SetCache(*bItr, prClampISink->GetCache(*bItr) * gangRatio);
        prClampISrc->SetCache(*bItr, prClampISrc->GetCache(*bItr) * gangRatio);
        prForceI->SetCache(*bItr, prForceI->GetCache(*bItr) * gangRatio);
        double const irange(prMeasureIRange->GetCache(*bItr) * gangRatio);
        prForceIRange->SetCache(*bItr, irange);
        prMeasureIRange->SetCache(*bItr, irange);
    }

    // TODO should be called only once per hwtype
    UTLPinTypeStruct ptStruct(pin.GetPinTypeID());
    UTLPinType pinType(ptStruct.PinTypeObjID);
    double const csMax(PADPS1_MAX_CURRENT_LO * gangMultiplierDef);
    pinType.UpdateHWConstraint(pin.GetHardwareType(), PINTYPE_CURRENT, -csMax, csMax);
}


void PADPS1_PR_CONFIG_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_VI_CONFIG_SETUP_STRUCT const &val(static_cast<UTL_VI_CONFIG_SETUP_STRUCT const &>(value));
  GangRegister gangReg;
  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef((isUds) ? 1 : GANGED_BY_2);
  switch(val.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK: {
    int num_pins(pins.GetNumPins());
    // iterate pins per loaded sites, thus cannot use utl_IPinMLIter
    for (SiteIter sites = LoadedSites.Begin(); ! sites.End(); ++sites) {
      for (int pi = 0; pi < num_pins; ++pi) {
        const utl_PinSRec pin(pins.GetFilteredPinRec(*sites, pi));
        if (pin.Valid())
          SetIndependent (pin, gangReg);
      }
    }
    break;
  }
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
  case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
    utl_IPinMLIter pinItr;
    FloatM1D maxV(pins.GetNumPins(), val.MaxV);
    FloatM1D maxI(pins.GetNumPins(), val.MaxI);
    utl_IRWFloatM1DIter vItr(maxV, pinItr);
    utl_IRWFloatM1DIter iItr(maxI, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      int const slot((*pinItr).GetBoardSlot());
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      Core::Resource rsrcGanged(rsrcItemMaster);

      int const gangMultiplierOld(getGangMultiplier(rsrcItemMaster));
      int gangMultiplierNew(static_cast<int>(ceil((fabs(*iItr) - PADPS1_DOUBLE_LSB) / PADPS1_MAX_CURRENT_LO)));
      // adjust multiplier to hw supported ratio
      if      (gangMultiplierNew > GANGED_BY_6) gangMultiplierNew = GANGED_BY_8;
      else if (gangMultiplierNew > GANGED_BY_4) gangMultiplierNew = GANGED_BY_6;
      else if (gangMultiplierNew > GANGED_BY_2) gangMultiplierNew = GANGED_BY_4;
      else if (!isUds) gangMultiplierNew = GANGED_BY_2;
      else if (!gangMultiplierNew) gangMultiplierNew = 1;

      if (gangMultiplierOld != gangMultiplierNew) {
        int const rsrcItemId(rsrcItemMaster.getRsrcNum());
        int const rsrcRelId(rsrcItemMaster.getInstrRelativeId());

        Cosmos::BitMask gangMaskOld((isUds) ?
                                   ((gangMultiplierOld == GANGED_BY_8) ? "0-7" :
                                    (gangMultiplierOld == GANGED_BY_6) ? "0-5" :
                                    (gangMultiplierOld == GANGED_BY_4) ? "0-3" : "0-1") :
                                   ((gangMultiplierOld == GANGED_BY_8) ? "0-3" :
                                    (gangMultiplierOld == GANGED_BY_6) ? "0-2" :
                                    (gangMultiplierOld == GANGED_BY_4) ? "0-1" : "0"));
        gangMaskOld.shift(inst);
        Cosmos::BitMask gangMaskNewRsrc((gangMultiplierNew == GANGED_BY_8) ? "0-7" :
                                        (gangMultiplierNew == GANGED_BY_6) ? "0-5" :
                                        (gangMultiplierNew == GANGED_BY_4) ? "0-3" : "0-1");
        Cosmos::BitMask gangMaskNew((gangMultiplierNew == GANGED_BY_8) ? "0-3" :
                                     (gangMultiplierNew == GANGED_BY_6) ? "0-2" :
                                     (gangMultiplierNew == GANGED_BY_4) ? "0-1" : "0");
        if (isUds) {
          gangMaskNew.clear();
          gangMaskNew = gangMaskNewRsrc;
        }
        gangMaskNew.shift(inst);

#ifdef PADPS1_DEBUG
std::cout<<"SetConfig inst="<<inst<<" rsrcItemMaster="<<rsrcItemMaster<<" multOld="<<gangMultiplierOld<<" multNew="<<gangMultiplierNew
         <<"\ninstbmOld="<<gangMaskOld<<" instbmNew="<<gangMaskNew<<std::endl;
#endif

        // fill gang map
        if (1 < gangMultiplierNew) {
          Cosmos::BitMask gangMask(gangMaskNewRsrc);
          gangMask.shift(rsrcItemId);
          rsrcGanged = createGangResourceGroup(rsrcItemMaster.getName(), gangMask, gangMultiplierNew);
        }

        int instOld(inst);
        for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=GANGED_BY_2, ++instOld) {
          Core::ResourceItem const &rsrcItemOld(rItr.getResourceItem());
          if (rsrcMasterAll.hasIntersect(rsrcItemOld)) { // was ganged: delete old entry
            int const rsrcItemIdOld(rsrcItemOld.getRsrcNum());
            int const gangMultOld(getGangMultiplier(rsrcItemOld));
            if (rsrcItemId != rsrcItemIdOld) {
              rsrcMasterAll -= rsrcItemOld;
              rsrcMasterGang -= rsrcItemOld;
              rsrcGangMap.erase(rsrcItemIdOld);
            }
            Cosmos::BitMask gangMask((isUds) ?
                                     ((gangMultOld == GANGED_BY_8) ? "0-7" :
                                      (gangMultOld == GANGED_BY_6) ? "0-5" :
                                      (gangMultOld == GANGED_BY_4) ? "0-3" : "0-1") :
                                     ((gangMultOld == GANGED_BY_8) ? "0-3" :
                                      (gangMultOld == GANGED_BY_6) ? "0-2" :
                                      (gangMultOld == GANGED_BY_4) ? "0-1" : "0"));
            gangMask.shift(instOld);
#ifdef PADPS1_DEBUG
std::cout<<"instOld="<<instOld<<" rsrcItemIdOld="<<rsrcItemIdOld<<" gangMultOld="<<gangMultOld<<" gangMask="<<gangMask<<std::endl;
#endif
            gangInstancesByMultiplier[gangMultOld] -= gangMask;
            gangReg.erase(slot, gangMultOld, rItr.getInstrRelativeId());
          }
        }

        // fill gang map
        if (1 < gangMultiplierNew) {
          gangInstancesByMultiplier[gangMultiplierNew] |= gangMaskNew;
          rsrcGangMap[rsrcItemId] = rsrcGanged;
          rsrcMasterAll += rsrcItemMaster;
          rsrcMasterGang += rsrcItemMaster;
          // rsrcMasterGangDynamic filled in only for gangMultiplier > gangMultiplierDef
          if (gangMultiplierDef < gangMultiplierNew)
          rsrcMasterGangDynamic += rsrcItemMaster;
          gangReg.insert(slot, gangMultiplierNew, rsrcRelId);
        }

        // update caches
        for (Cosmos::BitMask::iterator bItr(gangMaskNew.begin()); !bItr.atEnd(); ++bItr) {
          double gangRatio(gangMultiplierNew); // int to double
          gangRatio /= gangMultiplierOld;
          prConfigV->SetCache(*bItr, *vItr);
          prConfigI->SetCache(*bItr, prConfigI->GetCache(*bItr) * gangRatio);
          prClampISink->SetCache(*bItr, prClampISink->GetCache(*bItr) * gangRatio);
          prClampISrc->SetCache(*bItr, prClampISrc->GetCache(*bItr) * gangRatio);
          prForceI->SetCache(*bItr, prForceI->GetCache(*bItr) * gangRatio);
          double const irange(prMeasureIRange->GetCache(*bItr) * gangRatio);
          prForceIRange->SetCache(*bItr, irange);
          prMeasureIRange->SetCache(*bItr, irange);
        }
        gangMaskOld -= gangMaskNew;
        if (gangMultiplierNew == GANGED_BY_6) {
#ifdef PADPS1_DEBUG
std::cout<<gangMaskOld<<" -> ";
#endif
          gangMaskOld += gangMaskNew.last() + 1;
          if (isUds)
            gangMaskOld += gangMaskNew.last() + 2;
#ifdef PADPS1_DEBUG
std::cout<<gangMaskOld<<std::endl;
#endif
        }
        for (Cosmos::BitMask::iterator bItr(gangMaskOld.begin()); !bItr.atEnd(); ++bItr) {
          double gangRatio(gangMultiplierDef); // int to double
          gangRatio /= gangMultiplierOld;
          prConfigV->SetCache(*bItr, *vItr);
          prConfigI->SetCache(*bItr, prConfigI->GetCache(*bItr) * gangRatio);
          prClampISink->SetCache(*bItr, prClampISink->GetCache(*bItr) * gangRatio);
          prClampISrc->SetCache(*bItr, prClampISrc->GetCache(*bItr) * gangRatio);
          prForceI->SetCache(*bItr, prForceI->GetCache(*bItr) * gangRatio);
          double const irange(prMeasureIRange->GetCache(*bItr) * gangRatio);
          prForceIRange->SetCache(*bItr, irange);
          prMeasureIRange->SetCache(*bItr, irange);
        }

        // TODO should be called only once per hwtype
        UTLPinTypeStruct ptStruct((*pinItr).GetPinTypeID());
        UTLPinType pinType(ptStruct.PinTypeObjID);
        double const csMax(PADPS1_MAX_CURRENT_LO * gangMultiplierNew);
        pinType.UpdateHWConstraint((*pinItr).GetHardwareType(), PINTYPE_CURRENT, -csMax, csMax);
      }

      // update hw and caches
      //TODO rsrcGanged per pinitr are all on a board, thus should write reg only once outside loop
      //TODO inst is wrong, need some incr
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ++rItr) {
        bool needDelay(false);
        int const rsrcRelId(rItr.getInstrRelativeId());
        STEPREG regValue(GetShadowedRegister(slot, P20V_POS_RAIL_EN));
        if (*vItr > PADPS1_MAX_VOLTAGE_LO) {
          regValue |= 1 << rsrcRelId;
          prVrailMax->SetCache(inst, PADPS1_RAILV_MAX_HI);
          prVrailMin->SetCache(inst, PADPS1_RAILV_MIN_HI);
          needDelay = true;
        }
        else {
          regValue &= ~(1 << rsrcRelId);
          prVrailMax->SetCache(inst, PADPS1_RAILV_MAX_LO);
          prVrailMin->SetCache(inst, PADPS1_RAILV_MIN_LO);
        }
        regValue &= P20V_POS_RAIL_EN_CH;
        WriteRegister(slot, P20V_POS_RAIL_EN, regValue);
        if (needDelay)
          Cosmos::MicroSecDelay::wait(PADPS1_RAIL_CLOSE_DELAY);
      }
    }
    break;
  }
  default:
    break;
  }
  gangReg.write();
#ifdef PADPS1_DEBUG_GANG
  std::cout<<((UTL_VI_SET_CONFIG_INDEPENDENT_TASK == val.Task) ? "SetConfigIndependent()" :
              (UTL_VI_SET_CONFIG_NO_MODE_TASK == val.Task) ? "SetConfig(2)" :
              (UTL_VI_SET_CONFIG_WITH_MODE_TASK == val.Task) ? "SetConfig(3)" :
              "SetConfig(?)")<<std::endl;
//#ifdef PADPS1_DEBUG_GANG
  std::cout<<"rsrcMasterGangStatic="<<rsrcMasterGangStatic<<std::endl;
  std::cout<<"rsrcMasterGangDynamic="<<rsrcMasterGangDynamic<<std::endl;
  std::cout<<"rsrcMasterAll="<<rsrcMasterAll<<std::endl;
  std::cout<<"rsrcMasterGang="<<rsrcMasterGang<<std::endl;
  if (rsrcMasterGang.any()) {
    std::cout<<"RsrcGangMap size="<<rsrcGangMap.size()<<std::endl;
    for (RsrcGangMap::const_iterator gtr(rsrcGangMap.begin()), gEnd(rsrcGangMap.end()); gtr != gEnd; ++gtr)
      std::cout<<" ["<<std::setw(5)<<gtr->first<<"]="<<gtr->second<<std::endl;
  }
  for (int multiplier(2); multiplier < GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE; multiplier += 2)
    std::cout<<" gangInstancesByMultiplier["<<multiplier<<"]="<<gangInstancesByMultiplier[multiplier]<<std::endl;
  std::cout<<std::endl;
#endif
}

Core::Resource PADPS1_PR_CONFIG_SETUP::createGangResourceGroup(std::string const &masterRsrcName, Cosmos::BitMask const &gangMask, int gangMultiplier) const
{
  std::ostringstream gangRsrcName;
  gangRsrcName << masterRsrcName;
  gangRsrcName << "_GangBy" << gangMultiplier;
  Core::ResourceManager::Reference().createResourceGroup(gangRsrcName.str(), gangMask);
  return Core::Resource(gangRsrcName.str());
}

bool PADPS1_PR_CONFIG_SETUP::validatePinType(utl_IPinMLIter const &pinItr) const
{
  bool isPass(true);
  unsigned pinTypeID((*pinItr).GetPinTypeID());
  // bail out if pinTypeID is invalid
  if (pinTypeID >= utl_PinSRec::MaxPinTypeID) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "Invalid Pin specified",
                    *pinItr, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  UTLPinTypeStruct ptStruct(pinTypeID);
  UTLPinType       pinType(ptStruct.PinTypeObjID);
  if (PINTYPE_VI_PIN != pinType.GetBasicType()) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "Invalid Pin Type, VI Pin Type is required",
                    *pinItr, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  UTLVIPinType pinTypeVi(pinType.GetVIPinType());
  if (!pinTypeVi.Valid()) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "Invalid VI Pin Type specified",
                    *pinItr, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  // Do not check the gang enable indicator for UDS (autogen adapterboard does not set gang enabled flag)
  if (!isUds && !pinTypeVi.CheckControlFlag(UTLVIPinType::AllowGanging)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "Ganging is not enabled for specified pin",
                    *pinItr, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  if (pinTypeVi.GetMaxAbsoluteCurrent() > PADPS1_MAX_CURRENT_LO * ((isUds) ? 1 : GANGED_BY_2)) {
    // this is ganged from package tool; not valid to use with SetConfig*
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "Invalid Pin for Ganging specified. Pin already ganged by PackageTool.",
                    *pinItr, UTL_VOID, __FILE__, __LINE__);
    isPass = false;
  }
  return true;
}

bool PADPS1_PR_CONFIG_SETUP::validateConnection(utl_IPinMLIter const &pinItr, int gangMultiplier) const
{
  bool isPass(true);
  // TODO should be instances of old + new gang instances
  Cosmos::BitMask gangInstances((UTL_DRIVER_MANAGER::IsUDSProgram()) ?
                                ((gangMultiplier == GANGED_BY_8) ? "0-7" :
                                 (gangMultiplier == GANGED_BY_6) ? "0-5" :
                                 (gangMultiplier == GANGED_BY_4) ? "0-3" :
                                 (gangMultiplier == GANGED_BY_2) ? "0-1" : "0") :
                                ((gangMultiplier == GANGED_BY_8) ? "0-3" :
                                 (gangMultiplier == GANGED_BY_6) ? "0-2" :
                                 (gangMultiplier == GANGED_BY_4) ? "0-1" : "0"));
  gangInstances.shift((*pinItr).GetInstance());
  for (Cosmos::BitMask::iterator bItr(gangInstances.begin()); !bItr.atEnd(); ++bItr) {
    if (VI_GATE_ON == prGateState->GetCache(*bItr)) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      "Invalid Gate State. Pin must be gated off",
                      *pinItr, UTL_VOID, __FILE__, __LINE__);
      isPass = false;
    }
    if (VI_DISCONNECTED != prConnectPath->GetCache(*bItr)) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      "Invalid Connect Path. Pin must be disconnected",
                      *pinItr, UTL_VOID, __FILE__, __LINE__);
      isPass = false;
    }
  }
  return isPass;
}

////////////////////////////////////////////////////////////////////////////////
// end Config
////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////
// begin Connect
////////////////////////////////////////////////////////////////////////////////
bool PADPS1_PR_CONNECT_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_CONNECT_STRUCT const &val(static_cast<UTL_VI_CONNECT_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK:
    // nothing is passed in so there is nothing to validate
    break;
  case UTL_VI_CONNECT_TASK: {
    // atomic validation
    // perform all validations, even if one fails
    bool isPass(propMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, val.Path));
    isPass &= propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, val.HSMode);
    if (!isPass)
      return false;
    // No inter-dependent validation
    break;
  }
  case UTL_VI_CONNECT_DZ_TASK:
    if (! propMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, val.LSMode))
      return false;
    break;
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (PADPS1/VI_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  // everything OK
  return true;
}


void PADPS1_PR_CONNECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
// Note that we are not waiting for the FV settling time in addition to the
// relay settling time here. This is because the settling time for the forced 
// voltage has already been queued if the instrument is cated on or will be at
// the gate on time. The FV does not need the instrument to be connected in 
// order to settle since the scenario for which we have characterized the 
// settling assumes no load.
{
#ifdef HW_DEBUG
  std::cout<<std::endl<<"CONNECT_SETUP::Write: begin"<<std::endl;
#endif
  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef((isUds) ? 1 : GANGED_BY_2);
  double settlingTime(0.0);

  utl_IPinMLIter pinItr;
  UTL_VI_CONNECT_STRUCT const &val(static_cast<UTL_VI_CONNECT_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK: {
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      VI_GATE_STATE const gateState(prGateState->GetCache(inst));
      VI_SWITCH_MODE const switchMode(prSwitchMode->GetCache(inst));

      Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
      expandGangedRrcs(rsrcGanged);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        if (!prConnectPath->IsRedundant(inst, UTL::VI_DISCONNECTED)) {
          writeDisconnect(rItr.getResourceItem(), gateState, switchMode);

          prConnectPath->SetCache(inst, UTL::VI_DISCONNECTED);
          prHSConnectMode->SetCache(inst, VI_MODE_LOCAL);
          // Accumulate the settling time:
          computeConnectSettlingTime(PADPS1_CONNECTION_FORCE_SENSE, CONNECT_OFF, settlingTime);
        }
      }
    }
#ifdef HW_DEBUG
    readHwState(DBG_CONNECT, "CONNECT_SETUP::Write: Disconnect", pins);
#endif
    break;
  }
  case UTL_VI_CONNECT_TASK: { // Connect() - high sense
    VI_CONNECT_MODE hsMode;
    VI_GATE_STATE   gateState;
    VIGateStateM1D  gateStateM1d;
    VI_SWITCH_MODE  switchMode;
    VISwitchModeM1D switchModeM1d;

    // Check to see if the connect mode and switch mode are scalar values.
    // In that case we can use the parallel legacy API.
    if (prSwitchMode->GetScalar(pins, switchModeM1d) &&
        prGateState->GetScalar(pins, gateStateM1d) &&
        val.HSMode.GetDataConfig() == SV_SCALAR_S) {
      hsMode = val.HSMode.GetScalarValue();
      gateState = gateStateM1d.GetScalarValue();
      switchMode = switchModeM1d.GetScalarValue();

      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst((*pinItr).GetInstance());
        Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
        expandGangedRrcs(rsrcGanged);
        for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
          if (!prHSConnectMode->IsRedundant(inst, hsMode) || !prConnectPath->IsRedundant(inst, VI_TO_DUT)) {
            writeConnectHs(rItr.getResourceItem(), gateState, hsMode, switchMode);

            prHSConnectMode->SetCache(inst, hsMode);
            prConnectPath  ->SetCache(inst, VI_TO_DUT);

            // Accumulate the settling time:
            computeConnectSettlingTime(PADPS1_CONNECTION_FORCE_SENSE, CONNECT_ON, settlingTime);
          }
        }
      }
    }
    else { // non-scalar
      utl_IREnumM1DIter hsmItr(val.HSMode, pinItr);
      utl_IREnumM1DIter gsItr(gateStateM1d, pinItr);
      utl_IREnumM1DIter smItr(switchModeM1d, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst((*pinItr).GetInstance());
        VI_CONNECT_MODE hsMode = (VI_CONNECT_MODE)*hsmItr;
        gateState = (VI_GATE_STATE)*gsItr;
        switchMode = (VI_SWITCH_MODE)*smItr;

        Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
        expandGangedRrcs(rsrcGanged);
        for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
          if (!prHSConnectMode->IsRedundant(inst, hsMode) || !prConnectPath->IsRedundant(inst, VI_TO_DUT)) {
            writeConnectHs(rItr.getResourceItem(), gateState, hsMode, switchMode);

            prHSConnectMode->SetCache(inst, hsMode);
            prConnectPath  ->SetCache(inst, VI_TO_DUT);

            // Accumulate the settling time:
            computeConnectSettlingTime(PADPS1_CONNECTION_FORCE_SENSE, CONNECT_ON, settlingTime);
          }
        }
      }
    } // end non-scalar
#ifdef HW_DEBUG
    readHwState(DBG_CONNECT, "CONNECT_SETUP::Write: Connect", pins);
#endif
    break;
  }
  case UTL_VI_CONNECT_DZ_TASK: {
    utl_IREnumM1DIter lsmItr(val.LSMode, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int const prLSConnectModeInstance(prLSConnectMode->GetIndexer().GetPinInstance(*pinItr));
      VI_CONNECT_MODE lsMode = (VI_CONNECT_MODE)*lsmItr;
      Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
      expandGangedRrcs(rsrcGanged);
      // TODO rsrcGanged are always within the same slot so should not need to iterate per gangedrsrc
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef) {
        if (!prLSConnectMode->IsRedundant(prLSConnectModeInstance, lsMode)) {
          int const slot(rItr->getSlotId());
          if (lsMode == VI_MODE_REMOTE)
            ClearBits(slot, SE_RELAY, SE_RELAY_GS_TO_GND);
          else // VI_MODE_LOCAL
            SetBits(slot, SE_RELAY, SE_RELAY_GS_TO_GND);

          // Accumulate the settling time:
          computeConnectSettlingTime(PADPS1_CONNECTION_FORCE_SENSE, (lsMode == VI_MODE_LOCAL) ? CONNECT_ON: CONNECT_OFF, settlingTime);
        }
      }
      prLSConnectMode->SetCache(prLSConnectModeInstance, lsMode);
    }
#ifdef HW_DEBUG
    readHwState(DBG_CONNECT, "CONNECT_SETUP::Write: ConnectDz", pins);
#endif
    break;
  }
  }//end switch
    
  // Queue a settling delay:
  if (settlingTime != 0.0)
    delayMgr->QueueSystemDelay(settlingTime);
#ifdef HW_DEBUG
  std::cout<<"CONNECT_SETUP::Write: end, settlingTime="<<(settlingTime * 1e-6)<<std::endl;
#endif
}

void PADPS1_PR_CONNECT_SETUP::writeDisconnect(Core::ResourceItem const &rsrcItem, VI_GATE_STATE gateState, VI_SWITCH_MODE switchMode)
{
  int const chanMask((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 0x1 : 0x3);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());
  STEPREG regValue(0);
  // Stage 1: gate off
  if (switchMode == VI_SWITCH_AUTO && gateState == VI_GATE_ON) {
    regValue = chanMask << rsrcRelId;
    WriteRegister(slot, GATEOFF, regValue);
    Cosmos::MicroSecDelay::wait(PADPS1_GATE_DELAY);
  }

  // Stage 2: relays
  regValue = GetShadowedRegister(slot, FO_RELAY);
  regValue &= ~(chanMask << rsrcRelId);
  WriteRegister(slot, FO_RELAY, regValue);
  regValue = GetShadowedRegister(slot, SE_RELAY);
  regValue &= ~(chanMask << rsrcRelId);
  WriteRegister(slot, SE_RELAY, regValue);
  regValue = GetShadowedRegister(slot, DIFF_RELAY);
  regValue |= chanMask << rsrcRelId;
  WriteRegister(slot, DIFF_RELAY, regValue);

  // Stage 3: gate on
  if (switchMode == VI_SWITCH_AUTO && gateState == VI_GATE_ON) {
    Cosmos::MicroSecDelay::wait(PADPS1_CONNECT_DELAY);
    regValue = chanMask << rsrcRelId;
    WriteRegister(slot, GATEON, regValue);
    Cosmos::MicroSecDelay::wait(PADPS1_GATE_DELAY);
  }
}

void PADPS1_PR_CONNECT_SETUP::writeConnectHs(Core::ResourceItem const &rsrcItem, VI_GATE_STATE gateState, VI_CONNECT_MODE hsMode, VI_SWITCH_MODE switchMode)
{
  int const chanMask((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 0x1 : 0x3);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());
  STEPREG regValue(0);
  STEPREG forceRelay(GetShadowedRegister(slot, FO_RELAY));
  STEPREG senseRelay(GetShadowedRegister(slot, SE_RELAY));
  STEPREG diffRelay(GetShadowedRegister(slot, DIFF_RELAY));
  // Stage 1: gate off
  if (switchMode == VI_SWITCH_AUTO && gateState == VI_GATE_ON) {
    regValue = chanMask << rsrcRelId;
    WriteRegister(slot, GATEOFF, regValue);
    Cosmos::MicroSecDelay::wait(PADPS1_GATE_DELAY);
  }
  // Stage 2: relays
  switch (hsMode) {
  case VI_MODE_LOCAL:
    forceRelay |=  (chanMask << rsrcRelId);
    senseRelay &= ~(chanMask << rsrcRelId);
    diffRelay  |=  (chanMask << rsrcRelId);
    break;
  case VI_MODE_REMOTE:
    forceRelay |=  (chanMask << rsrcRelId);
    senseRelay |=  (chanMask << rsrcRelId);
    diffRelay  |=  (chanMask << rsrcRelId);
    break;
  case VI_MODE_VM:
    forceRelay &= ~(chanMask << rsrcRelId);
    senseRelay |=  (chanMask << rsrcRelId);
    diffRelay  &= ~(chanMask << rsrcRelId);
    break;
  case VI_MODE_REMOTE_HIZ:
    forceRelay |=  (chanMask << rsrcRelId);
    senseRelay |=  (chanMask << rsrcRelId);
    diffRelay  &= ~(chanMask << rsrcRelId);
    break;
  }
  WriteRegister(slot, FO_RELAY, forceRelay);
  WriteRegister(slot, SE_RELAY, senseRelay);
  WriteRegister(slot, DIFF_RELAY, diffRelay);

  // Stage 3: gate on
  if (switchMode == VI_SWITCH_AUTO && gateState == VI_GATE_ON) {
    Cosmos::MicroSecDelay::wait(PADPS1_CONNECT_DELAY);
    regValue = chanMask << rsrcRelId;
    WriteRegister(slot, GATEON, regValue);
    Cosmos::MicroSecDelay::wait(PADPS1_GATE_DELAY);
  }
}
////////////////////////////////////////////////////////////////////////////////
// end Connect
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// begin Trigger
////////////////////////////////////////////////////////////////////////////////

int const PADPS1_SYNCLINE_MIN(0);
int const PADPS1_SYNCLINE_MAX(7);
int const PADPS1_SYNCLINE_DEF(PADPS1_SYNCLINE_MIN);

class PADPS1_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:   
  PADPS1_PR_TRIGGER_CONNECT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                            PADPS1_PR_CONNECT_STATE *prMeasTrigStateStart,
                            PADPS1_PR_CONNECT_STATE *prMeasTrigStateStep,
                            UTL_PROPERTY_STRING_PM1D *prMeasTrigSyncRefStart,
                            UTL_PROPERTY_STRING_PM1D *prMeasTrigSyncRefStep,
                            PADPS1_PR_INT_PM1D *prMeasTrigSyncLineStart,
                            PADPS1_PR_INT_PM1D *prMeasTrigSyncLineStep) :
    UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
    prMeasTrigStateStart(prMeasTrigStateStart),
    prMeasTrigStateStep(prMeasTrigStateStep),
    prMeasTrigSyncRefStart(prMeasTrigSyncRefStart),
    prMeasTrigSyncRefStep(prMeasTrigSyncRefStep),
    prMeasTrigSyncLineStart(prMeasTrigSyncLineStart),
    prMeasTrigSyncLineStep(prMeasTrigSyncLineStep) {
  }

  bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  PADPS1_PR_CONNECT_STATE *prMeasTrigStateStart;
  PADPS1_PR_CONNECT_STATE *prMeasTrigStateStep;
  UTL_PROPERTY_STRING_PM1D *prMeasTrigSyncRefStart;
  UTL_PROPERTY_STRING_PM1D *prMeasTrigSyncRefStep;
  PADPS1_PR_INT_PM1D *prMeasTrigSyncLineStart;
  PADPS1_PR_INT_PM1D *prMeasTrigSyncLineStep;
};

bool PADPS1_PR_TRIGGER_CONNECT::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));

  // validate Task
  if (val.Task != UTL_VI_MEASURE_TRIGGER_CONNECT_TASK &&
      val.Task != UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK &&
      val.Task != UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported trigger task", 
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  // validate Type
  if (val.Type != VI_TRIGGER_START && val.Type != VI_TRIGGER_STEP &&
         (val.Task == UTL_VI_MEASURE_TRIGGER_CONNECT_TASK ||
          val.Task == UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK)) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported trigger type",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }
  return true;
}

void PADPS1_PR_TRIGGER_CONNECT::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
  VI_TRIGGER_TYPE const type(val.Type);
  StringS const empty_str("");
  utl_IPinMLIter pinItr;

  // Update the cache:
  switch (val.Task) {
    case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK: {
      utl_IRIntM1DIter liter(val.SyncRefLine, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst((*pinItr).GetInstance());
        Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
        expandGangedRrcs(rsrcGanged);
        for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
          if (type == VI_TRIGGER_START) {
            // set to start trigger
            prMeasTrigStateStart->SetCache(inst, CONNECT_ON);
            prMeasTrigSyncRefStart->SetCache(inst, val.SyncRef);
            prMeasTrigSyncLineStart->SetCache(inst, *liter);

            // disconnect from step trigger
            prMeasTrigStateStep->SetCache(inst, CONNECT_OFF);
            prMeasTrigSyncRefStep->SetCache(inst, empty_str);
            prMeasTrigSyncLineStep->SetCache(inst, -1);
          } else {
            // connect to step trigger
            prMeasTrigStateStep->SetCache(inst, CONNECT_ON);
            prMeasTrigSyncRefStep->SetCache(inst, val.SyncRef);
            prMeasTrigSyncLineStep->SetCache(inst, *liter);

            // disconnect from start trigger
            prMeasTrigStateStart->SetCache(inst, CONNECT_OFF);
            prMeasTrigSyncRefStart->SetCache(inst, empty_str);
            prMeasTrigSyncLineStart->SetCache(inst, -1);
          }
        }
      }
      break;
    }
    case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK: {
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst((*pinItr).GetInstance());
        Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
        expandGangedRrcs(rsrcGanged);
        for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
          if (type == VI_TRIGGER_START) {
            prMeasTrigStateStart->SetCache(inst, CONNECT_OFF);
            prMeasTrigSyncRefStart->SetCache(inst, empty_str);
            prMeasTrigSyncLineStart->SetCache(inst, -1);
          } else {
            prMeasTrigStateStep->SetCache(inst, CONNECT_OFF);
            prMeasTrigSyncRefStep->SetCache(inst, empty_str);
            prMeasTrigSyncLineStep->SetCache(inst, -1);
          }
        }
      }
      break;
    }
  }
}
////////////////////////////////////////////////////////////////////////////////
// end Trigger
////////////////////////////////////////////////////////////////////////////////

namespace {
  // Measure
  class PADPS1_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
  {
  public:
    PADPS1_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, MEASURE_METHOD init, std::vector<UTL::MEASURE_METHOD> const &&constraints = std::vector<UTL::MEASURE_METHOD>()) :
      UTL_PROPERTY_ENUM_S<MEASURE_METHOD>(propertyId, usageFlags, init) {
      for (auto itr(constraints.begin()), iEnd(constraints.end()); itr != iEnd; ++itr)
        AddConstraint(*itr);
    }
  };

  // queue<STEPREG>
  typedef std::queue<STEPREG> FifoMtag;
  // map<rsrcRelId, STEPREG>
  typedef std::map<int, FifoMtag> FifoMtagReg;
  // map<slot, FifoMtagReg>
  typedef std::map<int, FifoMtagReg> FifoMtagRegMap;
  FifoMtagRegMap fifoMtagRegs;

  // for VI_MEASURE_AVERAGE mode, samples should be limited to 1 - 32768
  // it will be checked in PADPS1_PR_MEASURE_SETUP()
  class PADPS1_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:   
    PADPS1_PR_MEASURE_SETUP(VI_PR propertyId,
                            UTL_PROPERTY_DESCRIPTION usageFlags,
                            PADPS1_PR_MEASURE_TYPE *prMeasureType,
                            PADPS1_PR_MEASURE_MODE *prMeasureMode,
                            PADPS1_PR_FLOAT_PM1D *prMeasureVRange,
                            PADPS1_PR_FLOAT_PM1D *prMeasureIRange,
                            PADPS1_PR_FLOAT_PM1D *prForceIRange,
                            PADPS1_PR_FLOAT_PM1D *prMeasureSamplePeriod,
                            PADPS1_PR_UNSIGNED_PM1D *prMeasureSamples,
                            PADPS1_PR_TRIGGER_CONNECT *prTriggerSetup,
                            PADPS1_PR_BANDWIDTHV_SETUP *prBandwidthVSetup,
                            PADPS1_PR_UNSIGNED_PM1D *prAccumMeasureSamples) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      prMeasureType(prMeasureType), prMeasureMode(prMeasureMode),
      prMeasureVRange(prMeasureVRange),
      prMeasureIRange(prMeasureIRange),
      prForceIRange(prForceIRange),
      prMeasureSamplePeriod(prMeasureSamplePeriod),
      prMeasureSamples(prMeasureSamples),
      prTriggerSetup(prTriggerSetup),
      prBandwidthVSetup(prBandwidthVSetup),
      prAccumMeasureSamples(prAccumMeasureSamples) {
      }

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    void startMeasure(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &val);
    void startAtomicMeasure(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &val);
    void measureAvgSamples(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &val);

    RangeValue const &getHwRangeV(double hwrange) const;
    RangeValue const &getHwRangeV(unsigned hwrange) const;
    void writeMeasRangeI(Core::ResourceItem const &rsrcItem, RangeValue const & imrangeVal);
    
    PADPS1_PR_MEASURE_TYPE *prMeasureType;
    PADPS1_PR_MEASURE_MODE *prMeasureMode;
    PADPS1_PR_FLOAT_PM1D *prMeasureVRange;
    PADPS1_PR_FLOAT_PM1D *prMeasureIRange;
    PADPS1_PR_FLOAT_PM1D *prForceIRange;
    PADPS1_PR_FLOAT_PM1D *prMeasureSamplePeriod;
    PADPS1_PR_UNSIGNED_PM1D *prMeasureSamples;
    PADPS1_PR_TRIGGER_CONNECT *prTriggerSetup;
    PADPS1_PR_UNSIGNED_PM1D *prAccumMeasureSamples;

  private:
    PADPS1_PR_BANDWIDTHV_SETUP *prBandwidthVSetup;

    void promoteRangeV(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const;
    void writeVrange(utl_IPinML const &pins, FloatM1D const &vRange);
  public:
    void writeIrange(utl_IPinML const &pins, FloatM1D const &iRange);
  private:
    void writeSamples(utl_IPinML const &pins, UnsignedM1D const &value);
    void writePeriod(utl_IPinML const &pins, FloatM1D const &value);
  protected:
    virtual void writeMeasSetup(Core::ResourceItem const &rsrcItem,
                        int inst,
                        double gangMultiplier,
                        unsigned samples,
                        double period,
                        VI_MEASURE_TYPE measType,
                        double range,
                        Cosmos::BitMask &cpuTrigSlots,
                        VI_TRIGGER_TYPE trigType = VI_TRIGGER_START,
                        CONNECT_STATE trigConnState = CONNECT_OFF,
                        unsigned syncLine = SYNCBUS_LINE_1);
  };

  // DCV properties
  class PADPS1_PR_MEASURE_SETUP_DIAG : public PADPS1_PR_MEASURE_SETUP
  {
  public:   
    PADPS1_PR_MEASURE_SETUP_DIAG(VI_PR propertyId,
                                 UTL_PROPERTY_DESCRIPTION usageFlags,
                                 PADPS1_PR_MEASURE_TYPE *prMeasureType,
                                 PADPS1_PR_MEASURE_MODE *prMeasureMode,
                                 PADPS1_PR_FLOAT_PM1D *prMeasureVRange,
                                 PADPS1_PR_FLOAT_PM1D *prMeasureIRange,
                                 PADPS1_PR_FLOAT_PM1D *prForceIRange,
                                 PADPS1_PR_FLOAT_PM1D *prMeasureSamplePeriod,
                                 PADPS1_PR_UNSIGNED_PM1D *prMeasureSamples,
                                 PADPS1_PR_TRIGGER_CONNECT *prTriggerSetup,
                                 PADPS1_PR_BANDWIDTHV_SETUP *prBandwidthVSetup,
                                 PADPS1_PR_UNSIGNED_PM1D *prAccumMeasureSamples) :
      PADPS1_PR_MEASURE_SETUP(propertyId, usageFlags,
                              prMeasureType, prMeasureMode,
                              prMeasureVRange, prMeasureIRange, prForceIRange,
                              prMeasureSamplePeriod, prMeasureSamples,
                              prTriggerSetup, prBandwidthVSetup,
                              prAccumMeasureSamples) {
    }

  protected:
    virtual void writeMeasSetup(Core::ResourceItem const &rsrcItem,
                                int inst,
                                double gangMultiplier,
                                unsigned samples,
                                double period,
                                VI_MEASURE_TYPE measType,
                                double range,
                                Cosmos::BitMask &cpuTrigSlots,
                                VI_TRIGGER_TYPE trigType = VI_TRIGGER_START,
                                CONNECT_STATE trigConnState = CONNECT_OFF,
                                unsigned syncLine = SYNCBUS_LINE_1);
  };

  class PADPS1_PR_READ_MEASURE_GANGED_DIAG : public UTL_PROPERTY_FLOAT_PM2D
  {
  public:
    PADPS1_PR_READ_MEASURE_GANGED_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                                       UTL_PROPERTY_FLOAT_PM1D *prLastMIGang,
                                       UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid) :
      UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags),
      prLastMIGang(prLastMIGang), prMeasureInvalid(prMeasureInvalid) {
    }

    void Read(utl_IPinML const &pins, FloatM2D &value);

  private:
    UTL_PROPERTY_FLOAT_PM1D *prLastMIGang;
    UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
  };
}

double const PADPS1_PR_BANDWIDTHV_SETUP::Capacitance[CapacitanceSize] = { 1e-6, 1e-5, 1e-4, 1e-3, 0.0 }; // 1uF 10uF 100uF 1mF other
// extracted from HCOVI Idriver
// The Safe Settings work was never completed in HCOVI.
// Following tables were kluged up to work with existing kluged up functions.
// The compTimes table assumes that the compGains table entries are all 0.0.
// It also assumes that the XlateTime function multiplies the table entry by 3 to get
// to the desired time. If XlateTime changes, then this scheme is broken.
// Safe settings
double const PADPS1_PR_BANDWIDTHV_SETUP::BandwidthTimeT2s[PADPS1::RANGEI_MAX][CapacitanceSize] = {
  // 1uF 10uF  100uF 1mF   other
  {1e-3, 1e-3, 1e-3, 1e-3, 1e-3}, // 2.5uA
  {1e-3, 1e-3, 1e-3, 1e-3, 1e-3}, // 5uA
  {1e-3, 1e-3, 1e-3, 1e-3, 1e-3}, // 50uA
  {1e-4, 1e-4, 1e-3, 1e-3, 1e-3}, // 500uA
  {1e-5, 1e-5, 1e-4, 1e-4, 1e-3}, // 5mA
  {1e-6, 1e-6, 1e-5, 1e-5, 1e-3}, // 50mA
  {1e-6, 1e-6, 1e-6, 1e-6, 1e-3}  // 1A
};

bool PADPS1_PR_BANDWIDTH_FACTORS_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_BANDWIDTH_SETUP_STRUCT const &val(static_cast<UTL_VI_BANDWIDTH_SETUP_STRUCT const &>(value));
  // validate Task
  if (UTL_VI_BANDWIDTH_FACTORS_TASK != val.Task) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (PADPS1 compensation Task)", NO_SITES,
                    "Property", this->GetName(),
                    "Task", IntS(val.Task),
                    __FILE__, __LINE__);
    return false;
  }

  // atomic validation
  bool isPass(propMgr->ValidateProperty(VI_PR_BANDWIDTH_T2, pins, val.T2)); // time constant
  isPass &= propMgr->ValidateProperty(VI_PR_BANDWIDTH_GAIN, pins, val.Gain); // loop gain
  return isPass;
  // TODO interdependent validation : is valid pair?
}

void PADPS1_PR_BANDWIDTH_FACTORS_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_VI_BANDWIDTH_SETUP_STRUCT const &val(static_cast<UTL_VI_BANDWIDTH_SETUP_STRUCT const &>(value));
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter t2Itr(val.T2, pinItr);
  utl_IRFloatM1DIter gItr(val.Gain, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const inst((*pinItr).GetInstance());
    if (!prBandwidthT2->IsRedundant(inst, *t2Itr) ||
        !prBandwidthG->IsRedundant(inst, *gItr)) {
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      writeCompensation(rsrcItemMaster, inst, *t2Itr, *gItr);
    }
  }
}

void PADPS1_PR_BANDWIDTH_FACTORS_SETUP::writeCompensation(Core::ResourceItem const &rsrcItemMaster, int inst, double timeT2, double gain, bool isUpdateCache, bool isWriteHw)
{
#ifdef HW_DEBUG
  std::cout<<"BANDWIDTH_FACTORS_SETUP::writeCompensation: begin"<<std::endl;
#endif
  unsigned regValue(0);
  double ctime(timeT2);
  if      (gain < 0.0625) { // 1/16
    ctime *= 3.0; // GAIN2_X1P5 -> ratio of 3
    regValue |= CH1_COMP_COMP_GAIN2_X1P5 | CH1_COMP_COMP_GAIN1_X0;
  }
  else if (gain < 0.1875) { // 3/16
    ctime *= 10.0; // GAIN2_X5 -> ratio of 10
    regValue |= CH1_COMP_COMP_GAIN2_X5 | CH1_COMP_COMP_GAIN1_X0;
  }
  else if (gain < 0.625) { // 10/16
    ctime *= 3.0; // GAIN2_X1P5 -> ratio of 3
    regValue |= CH1_COMP_COMP_GAIN2_X1P5 | CH1_COMP_COMP_GAIN1_X1_16;
  }
  else if (gain < 0.75) { // 3/4
    ctime *= 10.0; // GAIN2_X5 -> ratio of 10
    regValue |= CH1_COMP_COMP_GAIN2_X5 | CH1_COMP_COMP_GAIN1_X1_16;
  }
  else if (gain < 2.5) { // 10/4
    ctime *= 3.0; // GAIN2_X1P5 -> ratio of 3
    regValue |= CH1_COMP_COMP_GAIN2_X1P5 | CH1_COMP_COMP_GAIN1_X1_4;
  }
  else if (gain < 3.0) { // 3/1
    ctime *= 10.0; // GAIN2_X5 -> ratio of 10
    regValue |= CH1_COMP_COMP_GAIN2_X5 | CH1_COMP_COMP_GAIN1_X1_4;
  }
  else if (gain < 10.0) { // 10/1
    ctime *= 3.0; // GAIN2_X1P5 -> ratio of 3
    regValue |= CH1_COMP_COMP_GAIN2_X1P5 | CH1_COMP_COMP_GAIN1_X1;
  }
  else if (gain < 12.0) { // 3*4
    ctime *= 10.0; // GAIN2_X5 -> ratio of 10
    regValue |= CH1_COMP_COMP_GAIN2_X5 | CH1_COMP_COMP_GAIN1_X1;
  }
  else if (gain < 40.0) { // 10*4
    ctime *= 3.0; // GAIN2_X1P5 -> ratio of 3
    regValue |= CH1_COMP_COMP_GAIN2_X1P5 | CH1_COMP_COMP_GAIN1_X4;
  }
  else { // >= 40
    ctime *= 10.0; // GAIN2_X5 -> ratio of 10
    regValue |= CH1_COMP_COMP_GAIN2_X5 | CH1_COMP_COMP_GAIN1_X4;
  }
  // SPR127753 never set to COMPENSATION_TIME_INF
  RangeValue const compTime((ctime <= CompensationTimes[COMPENSATION_TIME_INF ].dval) ? CompensationTimes[COMPENSATION_TIME_5KUS] : // 0=default
                            (ctime < CompensationTimes[COMPENSATION_TIME_10US ].dval) ? CompensationTimes[COMPENSATION_TIME_10US] :
                            (ctime < CompensationTimes[COMPENSATION_TIME_50US ].dval) ? CompensationTimes[COMPENSATION_TIME_50US] :
                            (ctime < CompensationTimes[COMPENSATION_TIME_500US].dval) ? CompensationTimes[COMPENSATION_TIME_500US] : CompensationTimes[COMPENSATION_TIME_5KUS]); // default
  regValue |= compTime.ival;

  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  Core::Resource rsrcGanged(rsrcItemMaster);
  expandGangedRrcs(rsrcGanged);
  for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
    if (isWriteHw) {
      int const slot(rItr->getSlotId());
      int const rsrcRelId(rItr->getInstrRelativeId());
      for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
        STEPREG regValHw(GetShadowedRegister(slot, CH1_COMP + rsrcRelId + gdx));
        regValHw &= ~(CH1_COMP_COMP9_ | CH1_COMP_COMP_GAIN | CH1_COMP_COMP_TIME);
        regValHw |= regValue;
        WriteRegister(slot, CH1_COMP + rsrcRelId + gdx, regValHw);
#ifdef HW_DEBUG
        STEPREG readHw(0);
        ReadRegister(slot, CH1_COMP + rsrcRelId + gdx, &readHw);
        std::cout<<"    "
          <<" id="<<(rsrcRelId + gdx)
          <<" regValue="<<regValue
          <<" regValHw="<<regValHw
          <<" readHw="<<readHw
          <<std::endl;
#endif
      }
    }
    if (isUpdateCache) {
      prBandwidthT2->SetCache(inst, timeT2);
      prBandwidthG->SetCache(inst, gain);
    }
    prCompensationTime->SetCache(inst, compTime.dval);
  }  
#ifdef HW_DEBUG
  std::cout<< "BANDWIDTH_FACTORS_SETUP::writeCompensation: end"<<std::endl;
#endif
}

bool PADPS1_PR_BANDWIDTHV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_BANDWIDTH_SETUP_STRUCT const &val(static_cast<UTL_VI_BANDWIDTH_SETUP_STRUCT const &>(value));
  // validate Task
  if (UTL_VI_BANDWIDTHV_TASK != val.Task) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (PADPS1 compensation Task)", NO_SITES,
                    "Property", this->GetName(),
                    "Task", IntS(val.Task),
                    __FILE__, __LINE__);
    return false;
  }

  // atomic validation
  bool isPass(propMgr->ValidateProperty(VI_PR_COMPENSATIONV_TYPE, pins, val.CompensationType));
  isPass &= propMgr->ValidateProperty(VI_PR_COMPENSATIONV_CLOAD, pins, val.Load);
  return isPass;
}

void PADPS1_PR_BANDWIDTHV_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_VI_BANDWIDTH_SETUP_STRUCT const &val(static_cast<UTL_VI_BANDWIDTH_SETUP_STRUCT const &>(value));
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter lItr(val.Load, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const inst((*pinItr).GetInstance());
    // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
    writeCapacitance(rsrcItemMaster, inst, *lItr / gangMultiplier, getHwRangeI(rangeValuesMI, prMeasureIRange->GetCache(inst) / gangMultiplier).index);
  }
  // Update the cache. Allow update in FI mode.
  prCompensationVCLoad->SetCache(pins, val.Load);
}

// capacitance is the non ganged value
void PADPS1_PR_BANDWIDTHV_SETUP::writeCapacitance(Core::ResourceItem const &rsrcItemMaster, int inst, double capacitance, int rangeiIdx)
{
  int cdx(0); // index
  for (; cdx < CapacitanceSize - 1 ; ++cdx) // don't care about "other" (> 1mF)
    if (capacitance < Capacitance[cdx])
      break;
  double const timeT2(BandwidthTimeT2s[rangeiIdx][cdx]);
  //std::cout<<rsrcItemMaster<<" inst="<<inst<<": gmult="<<gangMultiplier<<" rmi="<<rangeValuesMI[rangeiIdx].dval<<"A cap="<<capacitance<<"F cdx="<<cdx<<" t2="<<timeT2<<std::endl;
  double const gain(prBandwidthFactorsSetup->prBandwidthG->GetInitValue());
  // write to hw only if FV mode
  prBandwidthFactorsSetup->writeCompensation(rsrcItemMaster, inst, timeT2, gain, true, prForceType->GetCache(inst) == VI_FORCE_V);
}

void PADPS1_PR_DEFAULT_BANDWIDTH::Write(utl_IPinML const &pins, int const &value)
{
  double const timeT2(prBandwidthFactorsSetup->prBandwidthT2->GetInitValue());
  double const gain(prBandwidthFactorsSetup->prBandwidthG->GetInitValue());
  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const inst((*pinItr).GetInstance());
    if (prForceType->GetCache(inst) == VI_FORCE_V) {
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      prBandwidthFactorsSetup->writeCompensation(rsrcItemMaster, inst, timeT2, gain);
    }
  }
  // Update the cache. Allow update in FI mode.
  prCompensationVCLoad->SetCache(pins, FloatM1D(pins.GetNumPins(), 0.0));
}
////////////////////////////////////////////////////////////////////////////////
// end Compensation properties
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Begin Force 
////////////////////////////////////////////////////////////////////////////////
bool PADPS1_PR_FORCEV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_FORCEV_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_FORCEV_TASK: {
    // atomic validation
    bool isPass(prForceV->Validate(pins, val.Vforce));
    isPass &= prForceVRange->Validate(pins, val.Vrange);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_FORCEV_WITH_RANGE_TASK:
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    // atomic validation
    // call all validates even if one fails
    bool isPass(prForceV->Validate(pins, val.Vforce));
    isPass &= prForceVRange->Validate(pins, val.Vrange);
    if (UTL_VOID != val.Iclampmin)
      isPass &= prClampISink->Validate(pins, val.Iclampmin);
    if (UTL_VOID != val.Iclampmax)
      isPass &= prClampISrc->Validate(pins, val.Iclampmax);
    if (!isPass)
      return false;

    // inter-dependent validation
    // no need to handle scalar version since pin iterator is still required due to gang multiplier
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter fvIter(val.Vforce, pinItr);
    utl_IRFloatM1DIter frIter(val.Vrange, pinItr);
    utl_IRFloatM1DIter ciSinkIter, ciSrcIter;
    if (UTL_VOID != val.Iclampmin) {
      ciSinkIter.Install(val.Iclampmin);
      ciSinkIter.Install(pinItr);
    }
    if (UTL_VOID != val.Iclampmax) {
      ciSrcIter.Install(val.Iclampmax);
      ciSrcIter.Install(pinItr);
    }
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      double const force(fabs(*fvIter));
      double const range(fabs(*frIter));
      if (force - range > getHwRangeV(range).lsb.coeff[Core::InstrCal::COEFF_C1]) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force voltage value out of constrained range",
                        *pinItr,          
                        "Value", FloatS(force),
                        "Range", FloatS(range),
                        __FILE__, __LINE__);
        return false;
      }

      // do not validate clampi against fv range (CI <= 500mA if rangeFV == 16V), just trim hw clampi
    }
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK: {
    // atomic validation
    bool isPass(prClampISink->Validate(pins, val.Iclampmin));
    isPass &= prClampISrc->Validate(pins, val.Iclampmax);
    if (!isPass)
      return false;

    // inter-dependent validation
    // do not validate clampi against fv range (CI <= 500mA if rangeFV == 16V), just trim hw clampi
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (PADPS1 VI.Force/ForceV)", 
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }
  return true;
}
    
void PADPS1_PR_FORCEV_SETUP::promoteRangeV(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const
{
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter rangeItr(rangeM1D, pinItr);
  utl_IRWFloatM1DIter hwRangeItr(hwRange, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    double const range((fabs(*rangeItr) - PADPS1_DOUBLE_LSB));
    *hwRangeItr = rangeValuesFV[(range < rangeValuesFV[PADPS1::RANGEFV_4V ].dval) ? PADPS1::RANGEFV_4V :
                                (range < rangeValuesFV[PADPS1::RANGEFV_8V ].dval) ? PADPS1::RANGEFV_8V :
                                                                                    PADPS1::RANGEFV_16V].dval;
  }
}
    
RangeValue const &PADPS1_PR_FORCEV_SETUP::getHwRangeV(double hwrange) const
{
  return rangeValuesFV[(hwrange == rangeValuesFV[PADPS1::RANGEFV_4V].dval) ? PADPS1::RANGEFV_4V :
                       (hwrange == rangeValuesFV[PADPS1::RANGEFV_8V].dval) ? PADPS1::RANGEFV_8V :
                                                                             PADPS1::RANGEFV_16V];
}

// Trims the current clamp values if FV R16V and to not get closer to zero than 5% of the range
// cisrc and cisink are the non ganged values
void PADPS1_PR_FORCEV_SETUP::promoteClampI(int rfvIndex, double &cisrc, double &cisink)
{
  // according to Todor, CI have one range and are not tied to rangeMI,
  // thus CI should not be trimmed to rangeMI
  // Validate guarantees that clamp values are always within range
  double const clampSeparation(PADPS1_CLAMPI_SRC_MAX * 0.05);
  if (cisink > -clampSeparation) cisink = -clampSeparation;
  if (cisrc < clampSeparation)   cisrc = clampSeparation;

  // trim ci if rangeFV == 16V
  if (rangeValuesFV[PADPS1::RANGEFV_16V].index == rfvIndex) {
    if (cisink < PADPS1_MIN_CURRENT_HI) cisink = PADPS1_MIN_CURRENT_HI;
    if (cisrc > PADPS1_MAX_CURRENT_HI)   cisrc = PADPS1_MAX_CURRENT_HI;
  }
}

// caller is responsible to set resource
// caller is responsible to handle status pooler after the IDAC is written
// cisrc and cisink are the non ganged values
void PADPS1_PR_FORCEV_SETUP::writeClampI(Core::ResourceItem const &rsrcItem, double cisrc, double cisink)
{
#ifdef HW_DEBUG
  std::cout<<"FORCEV_SETUP::writeClampI: Begin"<<std::endl;
#endif
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());

//  printf("cisrc = %g, cisink= %g\n", cisrc,cisink);

  cisink = applyCalCoeffs(cisink, iSinkClampsCalCoeffDefault);
  cisrc = applyCalCoeffs(cisrc, iSrcClampsCalCoeffDefault);

  unsigned icisinkData((convertDouble2Int(-cisink, CI_LSB) << (CLAMPDAC_DATA_SHIFT + CLAMPDAC_1_4_DATA_OFFSET)) & CLAMPDAC_1_4_DATA);
  unsigned icisrcData((convertDouble2Int(cisrc, CI_LSB) << (CLAMPDAC_DATA_SHIFT + CLAMPDAC_1_4_DATA_OFFSET)) & CLAMPDAC_1_4_DATA);

  if (icisrcData>0xFFF)  icisrcData = 0xFFF;
  if (icisinkData>0xFFF) icisrcData = 0xFFF;

//  printf("cisrc = %g, icisrcData = %x, cisink= %g, icisinkData = %x\n", cisrc,icisrcData, cisink, icisinkData);

  for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
    unsigned rdx(rsrcRelId + gdx);
    unsigned icisink((((((rdx << 1) + 0) % MAX_RESOURCES_PER_BOARD_PADPS1) << CLAMPDAC_1_4_REG_SEL_OFFSET) & CLAMPDAC_1_4_REG_SEL) | icisinkData);
    unsigned icisrc ((((((rdx << 1) + 1) % MAX_RESOURCES_PER_BOARD_PADPS1) << CLAMPDAC_1_4_REG_SEL_OFFSET) & CLAMPDAC_1_4_REG_SEL) | icisrcData);
    WriteRegister(slot, CLAMPDAC_1_4 + (rsrcRelId >> 2), icisink);
#ifdef HW_DEBUG
    STEPREG clampDacReg;
    ReadRegister(slot, CLAMPDAC_1_4 + (rsrcRelId >> 2), &clampDacReg);
    negClampDacs[slot][rdx] = clampDacReg;
    std::cout << "    cisink=" << cisink << std::hex << ", icisink=0x" << icisink << ", negClampDacs[" << slot << "][" << rdx << "]=0x" << negClampDacs[slot][rdx] << std::dec << std::endl;
#endif

    WriteRegister(slot, CLAMPDAC_1_4 + (rsrcRelId >> 2), icisrc);
#ifdef HW_DEBUG
    ReadRegister(slot, CLAMPDAC_1_4 + (rsrcRelId >> 2), &clampDacReg);
    posClampDacs[slot][rdx] = clampDacReg;
    std::cout << "    cisrc=" << cisrc << std::hex << ", icisrc=0x" << icisrc << ", posClampDacs[" << slot << "][" << rdx << "]=0x" << posClampDacs[slot][rdx] << std::dec << std::endl;
#endif
  }
#ifdef HW_DEBUG
std::cout<<"FORCEV_SETUP::writeClampI: End"<<std::endl;
#endif
}

// cisrc and cisink are the non ganged values
void PADPS1_PR_FORCEV_SETUP::writeForceV(
  Core::ResourceItem const &rsrcItem,
  int inst,
  PADPS1::PADps1CalData const &calData,
  double forcev,
  RangeValue const &rangeVal,
  double cisrc,
  double cisink,
  bool isModeChanged,
  bool isVRangeChanged,
  bool isIClampChanged)
{
  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef(isUds ? 1 : GANGED_BY_2);
  int const chanMask((isUds) ? 0x1 : 0x3);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());
  // set the voltage range
  if (isModeChanged || isVRangeChanged) {
    // changing rails (20V or 12V) based the voltage range
    STEPREG railEnReg(GetShadowedRegister(slot, P20V_POS_RAIL_EN));
    bool needDelay(false);
    if (rangeVal.dval > PADPS1_MAX_VOLTAGE_LO) {
      railEnReg |= chanMask << rsrcRelId;
      needDelay = true;
      prVrailMax->SetCache(inst, PADPS1_RAILV_MAX_HI);
      prVrailMin->SetCache(inst, PADPS1_RAILV_MIN_HI);
    } else {
      railEnReg &= ~chanMask << rsrcRelId;
      prVrailMax->SetCache(inst, PADPS1_RAILV_MAX_LO);
      prVrailMin->SetCache(inst, PADPS1_RAILV_MIN_LO);
    }
    WriteRegister(slot, P20V_POS_RAIL_EN, railEnReg & P20V_POS_RAIL_EN_CH);
    if (needDelay)
      Cosmos::MicroSecDelay::wait(PADPS1_RAIL_CLOSE_DELAY);

    // get the previous hardware value for the CH_CSR that include current/voltage ranges and force mode
    STEPREG hwChCsr(GetShadowedRegister(slot, CH1_CSR + rsrcRelId));
    // clear the voltage range and force mode bits
    hwChCsr &= ~CH1_CSR_FV_RANGE;
    // or in the voltage range bits, the voltage force mode bit is 1
    hwChCsr |= rangeVal.ival | CH1_CSR_FORCE_VOLTAGE;
    for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
      WriteRegister(slot, CH1_CSR + rsrcRelId + gdx, hwChCsr);
  }
  // set the current clamps
  if (isModeChanged || isIClampChanged)
    writeClampI(rsrcItem, cisrc, cisink);
  // set the forcev
#ifdef CAL_DEBUG
  std::cout<<"PADPS1_PR_FORCEV_SETUP::writeForceV : rangeVal.index = "<<rangeVal.index<<", forcev = "<<forcev<<"V";
#endif
  for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
    int const rdx(rsrcRelId + gdx);
    Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PADPS1::PADps1CalData::DPS_FV]) ?
                                               calData.fv.getDefault() :
                                               calData.fv.getElement()[rangeVal.index][rdx].getDArray());
    unsigned forceDac(convertDouble2Int(applyCalCoeffs(forcev, calCoeff), rangeVal.lsb) & CH1_FORCEDAC_DATA);
#ifdef CAL_DEBUG
    std::cout<<", applied cal"<<gdx<<" = "<<applyCalCoeffs(forcev, calCoeff)<<"V, forceDac"<<gdx<<" = 0x"<<std::hex<<forceDac<<std::dec;
#endif
    WriteRegister(slot, CH1_FORCEDAC + rdx, forceDac);
  }
#ifdef CAL_DEBUG
  std::cout<<std::endl;
#endif
}

void PADPS1_PR_FORCEV_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
#ifdef HW_DEBUG
  std::cout<<std::endl<<"FORCEV_SETUP::Write: begin"<<std::endl;
#endif
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  double settlingTime(0.0);
  int             inst;
  utl_IPinMLIter  pinItr;

  UTL_VI_FORCEV_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_FORCEV_TASK:                  // VI.ForceV (pin, v)
  case UTL_VI_FORCEV_WITH_RANGE_TASK: {     // VI.ForceV (pin, v, vrange)
    // promote to hw range
    FloatM1D hwRange(pins.GetNumPins());
    promoteRangeV(pins, hwRange, val.Vrange);

    utl_IRFloatM1DIter fvItr(val.Vforce, pinItr);
    utl_IRFloatM1DIter frItr(hwRange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      double const vforce(*fvItr);
      double const vrange(*frItr);
      RangeValue const &vfrangeVal(getHwRangeV(vrange));
      // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());

      // in the case we are switching from FI to FV we need to set the 
      // compensation back to the user setting. 
      if(prForceType->GetCache(inst) != VI_FORCE_V) {
        prBandwidthFactorsSetup->writeCompensation(rsrcItemMaster, inst, prBandwidthFactorsSetup->prBandwidthT2->GetCache(inst), prBandwidthFactorsSetup->prBandwidthG->GetCache(inst), false);
        TIME.Wait(1e-6); // This is needed otherwise it causes the tester to hang SPR   137697
      }

      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      double const rangei(prMeasureIRange->GetCache(inst) / gangMultiplier);
      Core::Resource rsrcGanged(rsrcItemMaster);
      expandGangedRrcs(rsrcGanged);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        bool const isModeChanged(prForceType->GetCache(inst) != VI_FORCE_V);
        bool const isVForceChanged(! prForceV->IsRedundant(inst, vforce));
        bool const isVRangeChanged(! prForceVRange->IsRedundant( inst, vrange));
        if (  isModeChanged || isVForceChanged || isVRangeChanged ) {
          PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference((*rItr).getInstrInfo()));
          double cisink(prClampISink->GetCache(inst) / gangMultiplier);
          double cisrc(prClampISrc->GetCache(inst) / gangMultiplier);
          promoteClampI(vfrangeVal.index, cisrc, cisink);
          writeForceV(rItr.getResourceItem(),
            inst,
            calData,
            vforce,
            vfrangeVal,
            cisrc,
            cisink,
            isModeChanged,
            isVRangeChanged,
            false);

          // Figure out the settling time if it's gated on:
          if (prGateState->GetCache(inst) == VI_GATE_ON)
            computeFVSettlingTime(prForceV->GetCache(inst), vforce,
                                  settlingTimeFactors[vfrangeVal.index][getHwCompensationTime(prBandwidthFactorsSetup->prCompensationTime->GetCache(inst)).index][getHwRangeI(rangeValuesMI, rangei).index],
                                  settlingTime);

          // Update the cache:
          prForceV->SetCache(inst, vforce);
          prForceVRange->SetCache(inst, vfrangeVal.dval);
          prForceType->SetCache(inst, VI_FORCE_V);

#ifdef HW_DEBUG
          std::cout<<"    IClampSink["<<inst<<"]="<<prClampISink->GetCache(inst)<<std::endl;
          std::cout<<"    IClampScr["<<inst<<"]="<<prClampISrc->GetCache(inst)<<std::endl;
#endif
        } // redundant check
      } // expand gang loop
    } // pin loop
#ifdef HW_DEBUG
    readHwState(DBG_FORCE|DBG_COMPENSATION, "FORCEV_SETUP::Write: ForceWithRange", pins);
#endif
    break;
  }

  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    // promote to hw range
    FloatM1D hwRange(pins.GetNumPins());
    promoteRangeV(pins, hwRange, val.Vrange);

    utl_IRFloatM1DIter fvItr(val.Vforce, pinItr);
    utl_IRFloatM1DIter frItr(hwRange, pinItr);
    utl_IRFloatM1DIter cmnItr(val.Iclampmin, pinItr);
    utl_IRFloatM1DIter cmxItr(val.Iclampmax, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      double const vforce(*fvItr);
      double const vfrange(*frItr);
      double cisinkGanged(*cmnItr);
      double cisrcGanged(*cmxItr);
      RangeValue const &vfrangeVal(getHwRangeV(vfrange));
      // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());

      // in the case we are switching from FI to FV we need to set the 
      // compensation back to the user setting. 
      if(prForceType->GetCache(inst) != VI_FORCE_V) {
        prBandwidthFactorsSetup->writeCompensation(rsrcItemMaster, inst, prBandwidthFactorsSetup->prBandwidthT2->GetCache(inst), prBandwidthFactorsSetup->prBandwidthG->GetCache(inst), false);
        TIME.Wait(1e-6); // This is needed otherwise it causes the tester to hang SPR   137697
      }

      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      double const rangei(prMeasureIRange->GetCache(inst) / gangMultiplier);
      Core::Resource rsrcGanged(rsrcItemMaster);
      expandGangedRrcs(rsrcGanged);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        bool const isModeChanged(prForceType->GetCache(inst) != VI_FORCE_V);
        bool const isVForceChanged(!prForceV->IsRedundant(inst, vforce));
        bool const isVRangeChanged(!prForceVRange->IsRedundant( inst, vfrange));
        bool const isIClampChanged(!prClampISink->IsRedundant(inst, cisinkGanged) || !prClampISrc->IsRedundant(inst, cisrcGanged));
        if ( isModeChanged  || isVForceChanged || isVRangeChanged || isIClampChanged ) {
          PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference((*rItr).getInstrInfo()));

          // Trim the clamps if necessary, but save the originals in the cache.
          prClampISink->SetCache(inst, cisinkGanged);
          prClampISrc->SetCache(inst, cisrcGanged);
          double cisink(cisinkGanged / gangMultiplier); // do not modify cisinkGanged to be used in next slave rsrc iter
          double cisrc(cisrcGanged / gangMultiplier); // do not modify cisrcGanged to be used in next slave rsrc iter
          promoteClampI(vfrangeVal.index, cisrc, cisink);
          writeForceV(rItr.getResourceItem(),
            inst,
            calData,
            vforce,
            vfrangeVal,
            cisrc,
            cisink,
            isModeChanged,
            isVRangeChanged,
            isIClampChanged);

          // Figure out the settling time if it's gated on:
          if (prGateState->GetCache(inst) == VI_GATE_ON)
            computeFVSettlingTime(prForceV->GetCache(inst), vforce,
                                  settlingTimeFactors[vfrangeVal.index][getHwCompensationTime(prBandwidthFactorsSetup->prCompensationTime->GetCache(inst)).index][getHwRangeI(rangeValuesMI, rangei).index],
                                  settlingTime);

          // Update the cache:
          prForceV->SetCache(inst, vforce);
          prForceVRange->SetCache(inst, vfrangeVal.dval);
          prForceType->SetCache(inst, VI_FORCE_V);
#ifdef HW_DEBUG
          std::cout<<"    IClampSink["<<inst<<"]="<<prClampISink->GetCache(inst)<<std::endl;
          std::cout<<"    IClampScr["<<inst<<"]="<<prClampISrc->GetCache(inst)<<std::endl;
#endif
        } // redundant
      } // pin loop
    }
#ifdef HW_DEBUG
    readHwState(DBG_FORCE|DBG_COMPENSATION, "FORCEV_SETUP::Write: ForceWithClamps", pins);
#endif
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK: {
    utl_IRFloatM1DIter cisinkItr(val.Iclampmin, pinItr);
    utl_IRFloatM1DIter cisrcItr(val.Iclampmax, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      double cisinkNew(*cisinkItr);
      double cisrcNew(*cisrcItr);
      RangeValue const &vfrangeVal(getHwRangeV(prForceVRange->GetCache(inst)));
      // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      double const rangei(prMeasureIRange->GetCache(inst) / gangMultiplier);
      // clamp values and ranges cannot differ per ganged pins
      bool const isIClampChanged(!prClampISink->IsRedundant(inst, cisinkNew) || !prClampISrc->IsRedundant(inst, cisrcNew));
      double cisinkOld(prClampISink->GetCache(inst) / gangMultiplier);
      double cisrcOld(prClampISrc->GetCache(inst) / gangMultiplier);
      promoteClampI(vfrangeVal.index, cisrcOld, cisinkOld);

      Core::Resource rsrcGanged(rsrcItemMaster);
      expandGangedRrcs(rsrcGanged);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        // SetClampsI() only valid in VI_FORCE_V mode (hw clamp dac is type independent)
        if (prForceType->GetCache(inst) == VI_FORCE_V && isIClampChanged) {
          // Trim the clamps if necessary
          double cisink(cisinkNew / gangMultiplier);
          double cisrc(cisrcNew / gangMultiplier);
          promoteClampI(vfrangeVal.index, cisrc, cisink);
          if (cisink != cisinkOld || cisrc != cisrcOld)
            writeClampI(rItr.getResourceItem(), cisrc, cisink);
        }

        // save user values in cache for each ganged pins
        prClampISink->SetCache(inst, cisinkNew);
        prClampISrc->SetCache(inst, cisrcNew);

#ifdef HW_DEBUG
        std::cout<<"    IClampSink["<<inst<<"]="<<prClampISink->GetCache(inst)<<std::endl;
        std::cout<<"    IClampScr["<<inst<<"]="<<prClampISrc->GetCache(inst)<<std::endl;
#endif
      } // expand gang loop
    } // pin loop
#ifdef HW_DEBUG
    readHwState(DBG_FORCE|DBG_COMPENSATION, "FORCEV_SETUP::Write: SetIClamps", pins);
#endif
    break;
  }
  }//switch;
    
  // Queue a settling delay:
  if (settlingTime != 0.0) {
    delayMgr->QueueSystemDelay(settlingTime); 
#ifdef HW_DEBUG
    std::cout<<"FORCEV_SETUP::Write: end, settlingTime="<<settlingTime<<std::endl;
#endif
  }
}

bool PADPS1_PR_FORCEI_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_FORCEI_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEI_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_FORCEI_TASK: {
    // atomic validation
    bool isPass(prForceI->Validate(pins, val.Iforce));
    isPass &= prForceIRange->Validate(pins, val.Irange);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_FORCEI_WITH_RANGE_TASK:
  case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
    // atomic validation
    // call all validates even if one fails
    bool isPass(prForceI->Validate(pins, val.Iforce));
    isPass &= prForceIRange->Validate(pins, val.Irange);
    if (UTL_VOID != val.Vclampmin)
      isPass &= prClampVMin->Validate(pins, val.Vclampmin);
    if (UTL_VOID != val.Vclampmax)
      isPass &= prClampVMax->Validate(pins, val.Vclampmax);
    if (!isPass)
      return false;

    // inter-dependent validation
    // no need to handle scalar version since pin iterator is still required due to gang multiplier
    FloatM1D hwRange(pins.GetNumPins());
    promoteRangeI(pins, hwRange, val.Irange);

    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter fiItr(val.Iforce, pinItr);
    utl_IRFloatM1DIter frItr(hwRange, pinItr);
    utl_IRFloatM1DIter cvMaxItr;
    if (UTL_VOID != val.Vclampmax) {
      cvMaxItr.Install(val.Vclampmax);
      cvMaxItr.Install(pinItr);
    }
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      double const force(fabs(*fiItr));
      double const range(fabs(*frItr));
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      if (force - range > getHwRangeI(rangeValuesFI, range / gangMultiplier).lsb.coeff[Core::InstrCal::COEFF_C1]) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force current value out of constrained range.",
                        *pinItr,
                        "Value", FloatS(force),
                        "Range", FloatS(range),
                        __FILE__, __LINE__);
        isPass = false;
        continue;
      }
      if (UTL_VOID != val.Vclampmax) {
        // validate fi against clampv requiring railV 20V
        if (force / gangMultiplier > PADPS1_MAX_CURRENT_HI && PADPS1_CLAMPV_MAX_DEF < *cvMaxItr) {
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), FloatS(*cvMaxItr)));
          errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(*fiItr)));
          errors.push_back(UTL_ErrorValueInfo("Min constraint", FloatS(PADPS1_MIN_CURRENT_HI * gangMultiplier)));
          errors.push_back(UTL_ErrorValueInfo("Max constraint", FloatS(PADPS1_MAX_CURRENT_HI * gangMultiplier)));
          UTL_ReportError(UTL_ERR_INVALID_SETUP, "Force current value out of range with respect to clamp voltage max",
                          *pinItr, errors, __FILE__, __LINE__);
          isPass = false;
        }
      }
    }
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_SET_VCLAMPS_TASK: {
    // atomic validation
    // call all validates even if one fails
    bool isPass(prClampVMin->Validate(pins, val.Vclampmin));
    isPass &= prClampVMax->Validate(pins, val.Vclampmax);
    if (!isPass)
      return false;

    // inter-dependent validation
    // no need to handle scalar version since pin iterator is still required due to gang multiplier
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter cvMaxItr(val.Vclampmax, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      double const force(prForceI->GetCache((*pinItr).GetInstance()));
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      // validate fi against clampv requiring railV 20V
      if (fabs(force) / gangMultiplier > PADPS1_MAX_CURRENT_HI && PADPS1_CLAMPV_MAX_DEF < *cvMaxItr) {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(force)));
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), FloatS(*cvMaxItr)));
        errors.push_back(UTL_ErrorValueInfo("Min constraint", FloatS(PADPS1_CLAMPV_MAX_MIN)));
        errors.push_back(UTL_ErrorValueInfo("Max constraint", FloatS(PADPS1_CLAMPV_MAX_DEF)));
        UTL_ReportError(UTL_ERR_INVALID_SETUP, "Clamp voltage max value out of range with respect to force current value",
                        *pinItr, errors, __FILE__, __LINE__);
        isPass = false;
      }
    }
    if (!isPass)
      return false;
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (PADPS1 VI.Force/ForceI)", 
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false; 
  }
  return true;
}

void PADPS1_PR_FORCEI_SETUP::writeForceRangeI(Core::ResourceItem const &rsrcItem, RangeValue const & ifrangeVal, bool isForceModeChanged)
{
#ifdef HW_DEBUG
  std::cout<<std::endl<<"FORCEI_SETUP::writeForceRangeI: begin"<<std::endl;
#endif
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());
  // get the previous hardware value for the CH_CSR that include current/voltage ranges and force mode
  STEPREG hwChCsr(GetShadowedRegister(slot, CH1_CSR + rsrcRelId));
  // clear the current range and force mode bits
  if (isForceModeChanged) {
    hwChCsr &= ~(CH1_CSR_I_RANGE | CH1_CSR_FORCE_VOLTAGE);
    // or in the voltage range bits at the force voltage range at 8A
    hwChCsr |= (ifrangeVal.ival | (0x1 << CH1_CSR_FV_RANGE_OFFSET)); 
  } else {
    hwChCsr &= ~CH1_CSR_I_RANGE;
    // or in the voltage range bits, the current force mode bit is 0
    hwChCsr |= ifrangeVal.ival;
  }
  for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
    WriteRegister(slot, CH1_CSR + rsrcRelId + gdx, hwChCsr);
#ifdef HW_DEBUG
  std::cout<<"FORCEI_SETUP::writeForceRangeI: end, dval="<<ifrangeVal.dval<<std::hex<<" ival=0x"<<ifrangeVal.ival<<std::dec<<std::endl;
#endif
}

void PADPS1_PR_FORCEI_SETUP::writeClampsV(Core::ResourceItem const &rsrcItem, int inst, double vclampMax, double vclampMin)
{
#ifdef HW_DEBUG
  std::cout<<std::endl<<"FORCEI_SETUP::writeClampsV: begin"<<std::endl;
#endif
  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef(isUds ? 1 : GANGED_BY_2);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());


  double vclampMinAdj(applyCalCoeffs(vclampMin, vNegClampsCalCoeffDefault));
  double vclampMaxAdj(applyCalCoeffs(vclampMax, vPosClampsCalCoeffDefault));

  unsigned vclampNegData((convertDouble2Int(fabs(vclampMinAdj), CV_LSB) << (CLAMPDAC_DATA_SHIFT + CLAMPDAC_1_4_DATA_OFFSET)) & CLAMPDAC_1_4_DATA);
  unsigned vclampPosData((convertDouble2Int(fabs(vclampMaxAdj), CV_LSB) << (CLAMPDAC_DATA_SHIFT + CLAMPDAC_1_4_DATA_OFFSET)) & CLAMPDAC_1_4_DATA);

  if (vclampNegData>0xFFF) vclampNegData = 0xFFF;
  if (vclampPosData>0xFFF) vclampPosData = 0xFFF;


  for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
    unsigned rdx(rsrcRelId + gdx);
    unsigned vclampNeg((((((rdx << 1) + 0) % MAX_RESOURCES_PER_BOARD_PADPS1) << CLAMPDAC_1_4_REG_SEL_OFFSET) & CLAMPDAC_1_4_REG_SEL) | vclampNegData);
    unsigned vclampPos((((((rdx << 1) + 1) % MAX_RESOURCES_PER_BOARD_PADPS1) << CLAMPDAC_1_4_REG_SEL_OFFSET) & CLAMPDAC_1_4_REG_SEL) | vclampPosData);
    WriteRegister(slot, CLAMPDAC_1_4 + (rsrcRelId >> 2), vclampNeg);
#ifdef HW_DEBUG
    STEPREG clampDacReg;
    ReadRegister(slot, CLAMPDAC_1_4 + (rsrcRelId >> 2), &clampDacReg);
    negClampDacs[slot][rdx] = clampDacReg;
    std::cout<<"    vclampMin="<<vclampMin<<", vclampMinAdj="<<vclampMinAdj<<std::hex<<", vclampNeg=0x"<<vclampNeg<<", negClampDacs["<<slot<<"]["<<rdx <<"]=0x"<<negClampDacs[slot][rdx]<<std::dec<<std::endl;
#endif
    WriteRegister(slot, CLAMPDAC_1_4 + (rsrcRelId >> 2), vclampPos);
#ifdef HW_DEBUG
    ReadRegister(slot, CLAMPDAC_1_4 + (rsrcRelId >> 2), &clampDacReg);
    posClampDacs[slot][rdx] = clampDacReg;
    std::cout<<"    vclampMax="<<vclampMax<<", vclampMaxAdj="<<vclampMaxAdj<<std::hex<<", vclampPos=0x"<<vclampPos<<", posClampDacs["<<slot<<"]["<<rdx <<"]=0x"<<posClampDacs[slot][rdx]<< std::dec<<std::endl;
#endif
  }

  // update cache
  prClampVMin->SetCache(inst, vclampMin);
  prClampVMax->SetCache(inst, vclampMax);
  
#ifdef HW_DEBUG
  std::cout<<"FORCEI_SETUP::writeClampsV: end"<<std::endl;
#endif
}

void PADPS1_PR_FORCEI_SETUP::writeRailsV(Core::ResourceItem const &rsrcItem, int inst, double vclampMax, double iforce, double gangMultiplier)
{
#ifdef HW_DEBUG
  std::cout<<std::endl<<"FORCEI_SETUP::writeRailsV: begin"<<std::endl;
#endif
  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef(isUds ? 1 : GANGED_BY_2);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());

  // write railv
  bool needDelay(false);
  int const chanMask((isUds) ? 0x1 : 0x3);
  STEPREG regValue(GetShadowedRegister(slot, P20V_POS_RAIL_EN));
  double railvmax(PADPS1_RAILV_MAX_LO);
  double railvmin(PADPS1_RAILV_MIN_LO);
  if (iforce / gangMultiplier > PADPS1_MAX_CURRENT_HI && PADPS1_RAILV_MAX_HI == prVrailMax->GetCache(inst)) {
    regValue &= ~chanMask << rsrcRelId;
  } else {
    if (PADPS1_CLAMPV_MAX_DEF < (vclampMax-PADPS1_DOUBLE_LSB)) {
    regValue |= chanMask << rsrcRelId;
    railvmax = PADPS1_RAILV_MAX_HI;
      railvmin = PADPS1_RAILV_MIN_HI;
    needDelay = true;
  }
  else
    regValue &= ~(chanMask << rsrcRelId);
  }
  regValue &= P20V_POS_RAIL_EN_CH;
  WriteRegister(slot, P20V_POS_RAIL_EN, regValue);
  if (needDelay)
    Cosmos::MicroSecDelay::wait(PADPS1_RAIL_CLOSE_DELAY);

  // update cache
  prVrailMax->SetCache(inst, railvmax);
  prVrailMin->SetCache(inst, railvmin);

#ifdef HW_DEBUG
  std::cout<<"FORCEI_SETUP::writeRailsV: end"<<std::endl;
#endif
}

void PADPS1_PR_FORCEI_SETUP::writeForceI(Core::ResourceItem const &rsrcItem,
                                         PADPS1::PADps1CalData const &calData,
                                         double iforce,
                                         RangeValue const & ifrangeVal)
{
#ifdef HW_DEBUG
  std::cout<<std::endl<<"FORCEI_SETUP::writeForceI: begin"<<std::endl;
#endif
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());
  for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
    int const rdx(rsrcRelId + gdx);
    Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PADPS1::PADps1CalData::DPS_FI]) ?
                                               calData.fi.getDefault() :
                                               calData.fi.getElement()[ifrangeVal.index][rdx].getDArray());
    unsigned forceDac(convertDouble2Int(applyCalCoeffs(iforce , calCoeff), ifrangeVal.lsb) & CH1_FORCEDAC_DATA);
    WriteRegister(slot, CH1_FORCEDAC + rdx, forceDac);
  }
#ifdef HW_DEBUG
  std::cout<<"FORCEI_SETUP::writeForceI: end, iforce="<<iforce<<std::endl;
#endif
}
 
void PADPS1_PR_FORCEI_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
// Note that the default compensation bandwidth (high) is used in FI mode - this
// is how it's done in the Cadence legacy wrapper.
// Also the Vclamps are not trimmed up to the Vmeas range.
{
#ifdef HW_DEBUG
  std::cout<<std::endl<<"FORCEI_SETUP::Write: begin"<<std::endl;
#endif
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  double const gain(prBandwidthFactorsSetup->prBandwidthG->GetInitValue());
  utl_IPinMLIter  pinItr;

  UTL_VI_FORCEI_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEI_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_FORCEI_TASK:
  case UTL_VI_FORCEI_WITH_RANGE_TASK: {
    // promote to hw range
    FloatM1D hwRange(pins.GetNumPins());
    promoteRangeI(pins, hwRange, val.Irange);

    utl_IRFloatM1DIter fiItr(val.Iforce, pinItr);
    utl_IRFloatM1DIter frItr(hwRange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      double const iforce(*fiItr);
      double const irange(*frItr);
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      RangeValue const &ifrangeVal(getHwRangeI(rangeValuesFI, irange / gangMultiplier));
      RangeValue const &imrangeVal(getHwRangeI(rangeValuesMI, irange / gangMultiplier));
      Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
      expandGangedRrcs(rsrcGanged);
      bool isWriteCompensation(false);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
        bool const isModeChanged(prForceType->GetCache(inst) != VI_FORCE_I);
        bool const isIforceChanged(!prForceI->IsRedundant(inst, iforce));
        bool const isIRangeChanged(!prForceIRange->IsRedundant(inst, irange));
        double vclampMax(prClampVMax->GetCache(inst));
        if (isModeChanged || isIRangeChanged) {
          writeForceRangeI(rsrcItem, ifrangeVal, true);
          prMeasureSetup->writeMeasRangeI(rsrcItem, imrangeVal);
          prForceIRange->SetCache(inst, irange);
          prMeasureSetup->prMeasureIRange->SetCache(inst, irange);
        }
        // write clamps before force
        if (isModeChanged) {
          double vclampMin(prClampVMin->GetCache(inst));
          writeClampsV(rsrcItem, inst, vclampMax, vclampMin);
        }
        if (isModeChanged || isIforceChanged || isIRangeChanged) {
          writeRailsV(rsrcItem, inst, vclampMax, iforce, gangMultiplier);
          PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference((*rItr).getInstrInfo()));
          writeForceI(rsrcItem, calData, iforce / gangMultiplier, ifrangeVal);
          isWriteCompensation = true;
          prForceI->SetCache(inst, iforce);
        }
        prForceType->SetCache(inst, VI_FORCE_I);
      } // inst loop
      if (isWriteCompensation) {
        TIME.Wait(1e-6); // This is needed otherwise it causes the tester to hang SPR   137697
        // the legacy wrapper sets the compensation after FI so we will do it here but we have to make sure
        // we set it back to the user values before we FV.
        // Warning: this puts prBandwidthT2 and prBandwidthG caches out of sync with hw
        double const timeT2((ifrangeVal.index >= PADPS1::RANGEI_5mA) ? 5e-6 : 50e-6);
        prBandwidthFactorsSetup->writeCompensation(rsrcItemMaster, (*pinItr).GetInstance(), timeT2, gain, false);
      }
    } // pin loop
#ifdef HW_DEBUG
    readHwState(DBG_FORCE, "FORCEI_SETUP::Write: ForceWithRange", pins);
#endif
    break;
  }
  case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
    // promote to hw range
    FloatM1D hwRange(pins.GetNumPins());
    promoteRangeI(pins, hwRange, val.Irange);

    utl_IRFloatM1DIter fiItr(val.Iforce, pinItr);
    utl_IRFloatM1DIter frItr(hwRange, pinItr);
    utl_IRFloatM1DIter cmnItr(val.Vclampmin, pinItr);
    utl_IRFloatM1DIter cmxItr(val.Vclampmax, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      double const iforce(*fiItr);
      double const irange(*frItr);
      double vclampMin(*cmnItr);
      double vclampMax(*cmxItr);
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      RangeValue const &ifrangeVal(getHwRangeI(rangeValuesFI, irange / gangMultiplier));
      RangeValue const &imrangeVal(getHwRangeI(rangeValuesMI, irange / gangMultiplier));
      Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
      expandGangedRrcs(rsrcGanged);
      bool isWriteCompensation(false);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
        bool const isModeChanged(prForceType->GetCache(inst) != VI_FORCE_I);
        bool const isIForceChanged(!prForceI->IsRedundant(inst, iforce));
        bool const isIRangeChanged(!prForceIRange->IsRedundant( inst, irange));
        bool const isVClampChanged(!prClampVMin->IsRedundant(inst, vclampMin) ||
                                   !prClampVMax->IsRedundant(inst, vclampMax));
        if (isModeChanged || isIRangeChanged) {
          writeForceRangeI(rsrcItem, ifrangeVal, true);
          prMeasureSetup->writeMeasRangeI(rsrcItem, imrangeVal);
          prForceIRange->SetCache(inst, irange);
          prMeasureSetup->prMeasureIRange->SetCache(inst, irange);
        }
        // write clamps before force
        if (isModeChanged || isVClampChanged) {
          writeClampsV(rsrcItem, inst, vclampMax, vclampMin);
        }
        if (isModeChanged || isIForceChanged || isIRangeChanged || isVClampChanged) {
          writeRailsV(rsrcItem, inst, vclampMax, iforce, gangMultiplier);
          PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference((*rItr).getInstrInfo()));
          writeForceI(rsrcItem, calData, iforce / gangMultiplier, ifrangeVal);
          isWriteCompensation = true;
          prForceI->SetCache(inst, iforce);
        }
        prForceType->SetCache(inst, VI_FORCE_I);
      } // inst loop
      if (isWriteCompensation) {
        TIME.Wait(1e-6); // This is needed otherwise it causes the tester to hang SPR   137697
        // the legacy wrapper sets the compensation after FI so we will do it here but we have to make sure
        // we set it back to the user values before we FV.
        // Warning: this puts prBandwidthT2 and prBandwidthG caches out of sync with hw
        double const timeT2((ifrangeVal.index >= PADPS1::RANGEI_5mA) ? 5e-6 : 50e-6);
        prBandwidthFactorsSetup->writeCompensation(rsrcItemMaster, (*pinItr).GetInstance(), timeT2, gain, false);
      }
    } // pin loop
#ifdef HW_DEBUG
    readHwState(DBG_FORCE, "FORCEI_SETUP::Write: ForceWithClamps", pins);
#endif
    break;
  }
  case UTL_VI_SET_VCLAMPS_TASK: {
    utl_IRFloatM1DIter cmnItr(val.Vclampmin, pinItr);
    utl_IRFloatM1DIter cmxItr(val.Vclampmax, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      double const vclampMin(*cmnItr);
      double const vclampMax(*cmxItr);
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      RangeValue const &ifrangeVal(getHwRangeI(rangeValuesFI, prForceIRange->GetCache(inst) / gangMultiplier));
      Core::Resource rsrcGanged(rsrcItemMaster);
      expandGangedRrcs(rsrcGanged);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        bool const isVClampChanged(!prClampVMin->IsRedundant(inst, vclampMin) ||
                                   !prClampVMax->IsRedundant(inst, vclampMax));
        if (prForceType->GetCache(inst) != VI_FORCE_I) {
          // only valid in FORCE_I mode just cache the clamp values
          prClampVMin->SetCache(inst, vclampMin);
          prClampVMax->SetCache(inst, vclampMax);
        }
        else if (!prClampVMin->IsRedundant(inst, vclampMin) ||
                 !prClampVMax->IsRedundant(inst, vclampMax)) {
          Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
          // write clamps before force
          writeClampsV(rsrcItem, inst, vclampMax, vclampMin);
          double const iforce(prForceI->GetCache(inst));
          writeRailsV(rsrcItem, inst, vclampMax, iforce, gangMultiplier);
          PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference((*rItr).getInstrInfo()));
          writeForceI(rsrcItem, calData, iforce / gangMultiplier, ifrangeVal);
        }
      } // inst loop
    } // pin loop
#ifdef HW_DEBUG
    readHwState(DBG_FORCE, "FORCEI_SETUP::Write: SetVClamps", pins);
#endif
    break;
  }
  }//switch;
#ifdef HW_DEBUG
  std::cout<<"FORCEI_SETUP::Write: end"<<std::endl;
#endif
}
////////////////////////////////////////////////////////////////////////////////
// end Force 
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Measure
////////////////////////////////////////////////////////////////////////////////
bool PADPS1_PR_MEASURE_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_MEASURE_SETUP_STRUCT const &val(static_cast<UTL_VI_MEASURE_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_MEASURE_START_TASK: {
    // atomic validation
    // call all validates even if one fails
    bool isPass(propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, VIMeasureTypeM1D(pins.GetNumPins(), VIMeasureTypeM(val.MeasType))));
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, val.MeasMode);
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, val.Samples);
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, val.Delay);
    isPass &= propMgr->ValidateProperty((val.MeasType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE, pins, val.Range);

    // inter-dependent validation
//TODO    isPass &= validatePeriod(pins, val.Delay);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_ATOMIC_MEASURE_START_TASK: {
    // atomic validation
    // call all validates even if one fails
    bool isPass(propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, VIMeasureTypeM1D(pins.GetNumPins(), VIMeasureTypeM(val.MeasType))));
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, val.MeasMode);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_TASK: {
    // atomic validation
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, val.Samples))
      return false;
    break;
  }
  case UTL_VI_MEASURE_DELAY_TASK: {
    // atomic validation
    bool isPass(propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, val.Delay));
    // inter-dependent validation
//TODO    isPass &= validatePeriod(pins, val.Delay);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
//TODO? Report an error if the measure engine is not idle and a measure setup change (method, type, period, samples, range) was requested
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
  case UTL_VI_MEASURE_FILTER_TASK:
    break; // nothing to validate
  case UTL_VI_MEASURE_VRANGE_TASK:
    // atomic validation
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, val.Range))
      return false;
    break;
  case UTL_VI_MEASURE_IRANGE_TASK: {
    // atomic validation
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, val.Range))
      return false;
    // inter-dependent validation
    break;
  }
  case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
  case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
  case UTL_VI_MEASURE_START_DIFF_TASK:
  case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (PADPS1/MEASURE_SETUP)", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

void PADPS1_PR_MEASURE_SETUP::promoteRangeV(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const
{
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter rangeItr(rangeM1D, pinItr);
  utl_IRWFloatM1DIter hwRangeItr(hwRange, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    double const range((fabs(*rangeItr) - PADPS1_DOUBLE_LSB));
    *hwRangeItr = rangeValuesMV[//(range < rangeValuesMV[PADPS1::RANGEMV_2V ].dval) ? PADPS1::RANGEMV_2V : // not available to user
                                (range < rangeValuesMV[PADPS1::RANGEMV_4V ].dval) ? PADPS1::RANGEMV_4V :
                                (range < rangeValuesMV[PADPS1::RANGEMV_8V ].dval) ? PADPS1::RANGEMV_8V :
                                                                                    PADPS1::RANGEMV_16V].dval;
  }
}

RangeValue const &PADPS1_PR_MEASURE_SETUP::getHwRangeV(double hwrange) const
{
  return rangeValuesMV[(hwrange == rangeValuesMV[PADPS1::RANGEMV_2V].dval) ? PADPS1::RANGEMV_2V :
                       (hwrange == rangeValuesMV[PADPS1::RANGEMV_4V].dval) ? PADPS1::RANGEMV_4V :
                       (hwrange == rangeValuesMV[PADPS1::RANGEMV_8V].dval) ? PADPS1::RANGEMV_8V :
                                                                             PADPS1::RANGEMV_16V];
}

RangeValue const &PADPS1_PR_MEASURE_SETUP::getHwRangeV(unsigned hwrange) const
{
  return rangeValuesMV[(hwrange == rangeValuesMV[PADPS1::RANGEMV_2V].ival) ? PADPS1::RANGEMV_2V :
                       (hwrange == rangeValuesMV[PADPS1::RANGEMV_4V].ival) ? PADPS1::RANGEMV_4V :
                       (hwrange == rangeValuesMV[PADPS1::RANGEMV_8V].ival) ? PADPS1::RANGEMV_8V :
                                                                             PADPS1::RANGEMV_16V];
}

void PADPS1_PR_MEASURE_SETUP::writeVrange(utl_IPinML const &pins, FloatM1D const &vRange)
{
#ifdef HW_DEBUG
  std::cout<<"/nMEASURE_SETUP::writeVrange: begin"<<std::endl;
#endif
  // promote to hw range
  FloatM1D hwRange(pins.GetNumPins());
  promoteRangeV(pins, hwRange, vRange);

  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter rangeItr(hwRange, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    double const range(*rangeItr);
    // do not check for redundancy because hwreg bitfield PAR_CSR_1_MRANGE apply to MI and MV

    RangeValue const &rangeVal(getHwRangeV(range));

    Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
    expandGangedRrcs(rsrcGanged);
    for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
      int const slot(rItr->getSlotId());
      int const rsrcRelId(rItr->getInstrRelativeId());
      for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
        WriteRegister(slot, PAR_CSR_1 + rsrcRelId + gdx, PAR_CSR_1_MRANGE_WE | rangeVal.ival);
      prMeasureVRange->SetCache(inst, range);
    }
  }
#ifdef HW_DEBUG
  std::cout<<"MEASURE_SETUP::writeVrange: end"<<std::endl;
#endif
}

void PADPS1_PR_MEASURE_SETUP::writeMeasRangeI(Core::ResourceItem const &rsrcItem, RangeValue const & imrangeVal)
{
#ifdef HW_DEBUG
  std::cout<<"/nMEASURE_SETUP::writeMeasRangeI: begin"<<std::endl;
#endif
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  bool const isSim(hwc.isSimMode());
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());
  for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
    WriteRegister(slot, PAR_CSR_1 + rsrcRelId + gdx, PAR_CSR_1_MRANGE_WE | imrangeVal.ival);
    if (isSim)
      fifoMtagRegs[slot][rsrcRelId + gdx].push(imrangeVal.ival);
#ifdef HW_DEBUG
    STEPREG parCsrReg;
    ReadRegister(slot, PAR_CSR_1 + rsrcRelId + gdx, &parCsrReg);
    unsigned int const mrange((parCsrReg & PAR_CSR_1_MRANGE) >> PAR_CSR_1_MRANGE_OFFSET);
    std::cout<<"    id="<<(rsrcRelId + gdx)
      <<" range="<<imrangeVal.dval
      <<std::hex
      <<" ival=0x"<<(PAR_CSR_1_MRANGE_WE | imrangeVal.ival)
      <<" parCsr=0x"<<parCsrReg
      <<" hwval=0x"<<mrange
      <<std::dec
      <<std::endl;
#endif
  }
#ifdef HW_DEBUG
  std::cout<<"MEASURE_SETUP::writeMeasRangeI: end"<<std::endl;
#endif
}

void PADPS1_PR_MEASURE_SETUP::writeIrange(utl_IPinML const &pins, FloatM1D const &iRange)
{
#ifdef HW_DEBUG
  std::cout<<"MEASURE_SETUP::writeIrange: begin"<<std::endl;
#endif
  // promote to hw range
  FloatM1D hwRange(pins.GetNumPins());
  promoteRangeI(pins, hwRange, iRange);

  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter rangeItr(hwRange, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    VI_FORCE_TYPE const forceType(prForceISetup->prForceType->GetCache(inst));
    double const range(*rangeItr);
    // do not check for redundancy because hwreg bitfield PAR_CSR_1_MRANGE apply to MI and MV

    // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
    RangeValue const &ifrangeVal(getHwRangeI(rangeValuesFI, range / gangMultiplier));
    RangeValue const &imrangeVal(getHwRangeI(rangeValuesMI, range / gangMultiplier));

    Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
    expandGangedRrcs(rsrcGanged);
    bool isWriteCompensation(false);
    for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
      if (forceType == VI_FORCE_V) {
        Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
        prForceISetup->writeForceRangeI(rsrcItem, ifrangeVal, false);
        writeMeasRangeI(rsrcItem, imrangeVal);

        // if irange modified then recalculate bandwidthTimeT2 that depends on rangei
        if (!prMeasureIRange->IsRedundant(inst, range))
          isWriteCompensation = true;

        prForceIRange->SetCache(inst, range);
        prMeasureIRange->SetCache(inst, range);
      }
    }
    if (isWriteCompensation) {
      inst = (*pinItr).GetInstance();
      prBandwidthVSetup->writeCapacitance(rsrcItemMaster, inst, prBandwidthVSetup->prCompensationVCLoad->GetCache(inst) / gangMultiplier, ifrangeVal.index);
    }
  }
#ifdef HW_DEBUG
  std::cout<<"MEASURE_SETUP::writeIrange: end"<<std::endl;
#endif
}

void PADPS1_PR_MEASURE_SETUP::writeSamples(utl_IPinML const &pins, UnsignedM1D const &value)
{
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter samplesItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    int const samples(*samplesItr);
    Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
    expandGangedRrcs(rsrcGanged);
    for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
      if (prMeasureSamples->IsRedundant(inst, samples))
        continue;
      int const slot(rItr->getSlotId());
      int const rsrcRelId(rItr->getInstrRelativeId());
      for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
        WriteRegister(slot, PAR_NUM_SAMPLES_1 + rsrcRelId + gdx, samples);
      prMeasureSamples->SetCache(inst, samples);
    }
  }
}

void PADPS1_PR_MEASURE_SETUP::writePeriod(utl_IPinML const &pins, FloatM1D const &value)
{
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter periodItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    double const period(*periodItr);
    Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
    expandGangedRrcs(rsrcGanged);
    for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
      if (prMeasureSamplePeriod->IsRedundant(inst, period))
        continue;
      int const slot(rItr->getSlotId());
      int const rsrcRelId(rItr->getInstrRelativeId());
      unsigned int regValue(period / PADPS1_MEASURE_SAMPLE_PERIOD_LSB - 1);
      for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
        WriteRegister(slot, PAR_SKIP_1 + rsrcRelId + gdx, regValue & PAR_SKIP_1_COUNT);
      prMeasureSamplePeriod->SetCache(inst, period);
    }
  }
}

void PADPS1_PR_MEASURE_SETUP::writeMeasSetup(
  Core::ResourceItem const &rsrcItem,
  int inst,
  double gangMultiplier,
  unsigned samples,
  double period,
  VI_MEASURE_TYPE measType,
  double mrange,
  Cosmos::BitMask &cpuTrigSlots,
  VI_TRIGGER_TYPE trigType,
  CONNECT_STATE trigConnState,
  unsigned syncLine)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  bool const isSim(hwc.isSimMode());
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());
  // write measure samples
  if (!prMeasureSamples->IsRedundant(inst, samples))
    for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
      WriteRegister(slot, PAR_NUM_SAMPLES_1 + rsrcRelId + gdx, samples);

  // write measure period
  if (!prMeasureSamplePeriod->IsRedundant(inst, period)) {
    unsigned int regValue(period / PADPS1_MEASURE_SAMPLE_PERIOD_LSB - 1);
    for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
      WriteRegister(slot, PAR_SKIP_1 + rsrcRelId + gdx, regValue & PAR_SKIP_1_COUNT);
  }

  // Update the measure range:
  if (measType == VI_MEASURE_I) {
    VI_FORCE_TYPE const forceType(prForceISetup->prForceType->GetCache(inst));
    double const ifrange(prForceIRange->GetCache(inst));
    if (forceType == VI_FORCE_V || mrange == ifrange) {
      RangeValue const &ifrangeVal(getHwRangeI(rangeValuesFI, mrange / gangMultiplier));
      RangeValue const &imrangeVal(getHwRangeI(rangeValuesMI, mrange / gangMultiplier));
      prForceISetup->writeForceRangeI(rsrcItem, ifrangeVal, false);
      writeMeasRangeI(rsrcItem, imrangeVal);
    }
  } else {
    RangeValue const &vmrangeVal(getHwRangeV(mrange));
    for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
      WriteRegister(slot, PAR_CSR_1 + rsrcRelId + gdx, PAR_CSR_1_MRANGE_WE | vmrangeVal.ival);
      if (isSim)
        fifoMtagRegs[slot][rsrcRelId + gdx].push(vmrangeVal.ival);
    }
  }

  // Determine the trigger mode and line:
  MEAS_TRIGGER_MODE trigMode;
  int trigLine;
  if (prTriggerSetup->prMeasTrigStateStart->GetCache(inst) == CONNECT_ON) {
    trigMode = MEAS_SYNC_START;
    trigLine = prTriggerSetup->prMeasTrigSyncLineStart->GetCache(inst);
  } else if (prTriggerSetup->prMeasTrigStateStep->GetCache(inst) == CONNECT_ON) {
    trigMode = MEAS_SYNC_STEP;
    trigLine = prTriggerSetup->prMeasTrigSyncLineStep->GetCache(inst);
  } else {
    trigMode = MEAS_CPU;
    trigLine = SYNCBUS_LINE_1;
    cpuTrigSlots += slot;
  }
  for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
    WriteRegister(slot, PAR_CSR_1 + rsrcRelId + gdx,
                  PAR_CSR_1_CAP_MODE_WE | (trigMode << PAR_CSR_1_CAP_MODE_OFFSET) |
                  PAR_CSR_1_SYNC_SEL_WE | (trigLine << PAR_CSR_1_SYNC_SEL_OFFSET));
    WriteRegister(slot, PAR_CSR_1 + rsrcRelId + gdx,
                  PAR_CSR_1_CAPTURE << PAR_CSR_1_CAP_STATE_OFFSET);
  }
}

void PADPS1_PR_MEASURE_SETUP_DIAG::writeMeasSetup(
  Core::ResourceItem const &rsrcItem,
  int inst,
  double gangMultiplier,
  unsigned samples,
  double period,
  VI_MEASURE_TYPE measType,
  double mrange,
  Cosmos::BitMask &cpuTrigSlots,
  VI_TRIGGER_TYPE trigType,
  CONNECT_STATE trigConnState,
  unsigned syncLine)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  bool const isSim(hwc.isSimMode());
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  int const slot(rsrcItem.getSlotId());
  int const rsrcRelId(rsrcItem.getInstrRelativeId());
  // write measure samples
  if (!prMeasureSamples->IsRedundant(inst, samples))
    for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
      WriteRegister(slot, PAR_NUM_SAMPLES_1 + rsrcRelId + gdx, samples);

  // write measure period
  if (!prMeasureSamplePeriod->IsRedundant(inst, period)) {
    unsigned int regValue(period / PADPS1_MEASURE_SAMPLE_PERIOD_LSB - 1);
    for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
      WriteRegister(slot, PAR_SKIP_1 + rsrcRelId + gdx, regValue & PAR_SKIP_1_COUNT);
  }

  // Update the measure range:
  if (measType == VI_MEASURE_I) {
    VI_FORCE_TYPE const forceType(prForceISetup->prForceType->GetCache(inst));
    double const ifrange(prForceIRange->GetCache(inst));
    if (forceType == VI_FORCE_V || mrange == ifrange) {
      RangeValue const &ifrangeVal(getHwRangeI(rangeValuesFI, mrange / gangMultiplier));
      RangeValue const &imrangeVal(getHwRangeI(rangeValuesMI, mrange / gangMultiplier));
      prForceISetup->writeForceRangeI(rsrcItem, ifrangeVal, false);
      writeMeasRangeI(rsrcItem, imrangeVal);
    }
  } else {
    RangeValue const &vmrangeVal(getHwRangeV(mrange));
    for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
      WriteRegister(slot, PAR_CSR_1 + rsrcRelId + gdx, PAR_CSR_1_MRANGE_WE | vmrangeVal.ival);
      if (isSim)
        fifoMtagRegs[slot][rsrcRelId + gdx].push(vmrangeVal.ival);
    }
  }

  // Determine the trigger mode and line:
  MEAS_TRIGGER_MODE trigMode;
  int trigLine;
  if (trigType == VI_TRIGGER_START && trigConnState == CONNECT_ON) {
    trigMode = MEAS_SYNC_START;
    trigLine = syncLine;
  } else if (trigType == VI_TRIGGER_STEP && trigConnState == CONNECT_ON) {
    trigMode = MEAS_SYNC_STEP;
    trigLine = syncLine;
  } else {
    trigMode = MEAS_CPU;
    trigLine = SYNCBUS_LINE_1;
    cpuTrigSlots += slot;
  }
  for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
    WriteRegister(slot, PAR_CSR_1 + rsrcRelId + gdx,
                  PAR_CSR_1_CAP_MODE_WE | (trigMode << PAR_CSR_1_CAP_MODE_OFFSET) |
                  PAR_CSR_1_SYNC_SEL_WE | (trigLine << PAR_CSR_1_SYNC_SEL_OFFSET));
    WriteRegister(slot, PAR_CSR_1 + rsrcRelId + gdx,
                  PAR_CSR_1_CAPTURE << PAR_CSR_1_CAP_STATE_OFFSET);
  }
}

void PADPS1_PR_MEASURE_SETUP::startMeasure(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &val)
{
  LsbValue const lsb = {{0.0, PADPS1_MEASURE_SAMPLE_PERIOD_LSB}};
  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter samplesItr(val.Samples, pinItr);
  utl_IRUnsignedM1DIter syncLinesItr(val.SyncLines, pinItr);
  VI_TRIGGER_TYPE const diagTrigType(val.TrigType);
  utl_IREnumM1DIter trigConnectStateItr(val.TrigConnectState, pinItr);
  utl_IRFloatM1DIter measPeriodItr(val.Delay, pinItr);
  utl_IREnumM1DIter measureModeItr(val.MeasMode, pinItr);
  VI_MEASURE_TYPE const measType(val.MeasType);
  FloatM1D hwRange(pins.GetNumPins());
  if (measType == VI_MEASURE_I)
    promoteRangeI(pins, hwRange, val.Range);
  else
    promoteRangeV(pins, hwRange, val.Range);
  utl_IRFloatM1DIter rangeItr(hwRange, pinItr);
  Cosmos::BitMask cpuTrigSlots;
    
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    unsigned const samples(*samplesItr);
    double   const measPeriod(*measPeriodItr);
    double   const mrange(*rangeItr);

    // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
    Core::Resource rsrcGanged(rsrcItemMaster);
    expandGangedRrcs(rsrcGanged);
    for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
      unsigned int accumSamples(prAccumMeasureSamples->GetCache(inst));
      accumSamples += samples;
      if (accumSamples > PADPS1_MEASURE_SAMPLES_MAX) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Accumulated measure samples are bigger than the maximum measure samples allowed.",
                        *pinItr,          
                        "Value", IntS(accumSamples),
                        "Max", IntS(PADPS1_ACCUM_MEASURE_SAMPLES_MAX),
                        __FILE__, __LINE__);
      } else {
        if (val.TrigType == UTL_VOID)
          writeMeasSetup(
            rItr.getResourceItem(),
            inst,
            gangMultiplier,
            samples,
            measPeriod,
            measType,
            mrange,
            cpuTrigSlots);
        else
          writeMeasSetup(
            rItr.getResourceItem(),
            inst,
            gangMultiplier,
            samples,
            measPeriod,
            measType,
            mrange,
            cpuTrigSlots,
            diagTrigType,
            static_cast<CONNECT_STATE>(*trigConnectStateItr),
            *syncLinesItr);

        // update caches
        prMeasureSamples->SetCache(inst, samples);
        prMeasureSamplePeriod->SetCache(inst, measPeriod);
        if (measType == VI_MEASURE_I) {
          // The force and measure current ranges are the same.
          prMeasureIRange->SetCache(inst, mrange);
          prForceIRange->SetCache(inst, mrange);
        } else
          prMeasureVRange->SetCache(inst, mrange);  
        prMeasureMode->SetCache(inst, *measureModeItr);
        prMeasureType->SetCache(inst, measType);
        prAccumMeasureSamples->SetCache(inst, accumSamples);
      }
    }
  }
#ifdef HW_DEBUG
    readHwState(DBG_CONNECT|DBG_FORCE|DBG_MEAS_SETUP, "MEASURE_SETUP::startMeasure", pins);
#endif
  // need to wait 50 usec for analog input to settle
  Cosmos::MicroSecDelay::wait(50);

  // do CPU trigger if any
  for (Cosmos::BitMask::iterator itr(cpuTrigSlots.begin()); !itr.atEnd(); ++itr)
    WriteRegister(*itr, BOARD_CSR, BOARD_CSR_CPU_TRIG_START | BOARD_CSR_ALARM_EN);
}
 
void PADPS1_PR_MEASURE_SETUP::startAtomicMeasure(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &val)
{
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  utl_IPinMLIter pinItr;
  utl_IREnumM1DIter measModeItr(val.MeasMode, pinItr);
  VI_MEASURE_TYPE const measType(val.MeasType);
  Cosmos::BitMask cpuTrigSlots;

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
    Core::Resource rsrcGanged(rsrcItemMaster);
    expandGangedRrcs(rsrcGanged);
    for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
      unsigned int const samples(prMeasureSamples->GetCache(inst));
      unsigned int accumSamples(prAccumMeasureSamples->GetCache(inst));
      accumSamples += samples;
      if (accumSamples > PADPS1_MEASURE_SAMPLES_MAX) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Accumulated measure samples are bigger than the maximum measure samples allowed.",
                        *pinItr,          
                        "Value", IntS(accumSamples),
                        "Max", IntS(PADPS1_ACCUM_MEASURE_SAMPLES_MAX),
                        __FILE__, __LINE__);
      } else {
        double const measPeriod(prMeasureSamplePeriod->GetCache(inst));
        double mrange;
        if (measType == VI_MEASURE_I)
          mrange = prMeasureIRange->GetCache(inst);
        else
          mrange = prMeasureVRange->GetCache(inst);
        writeMeasSetup(
          rItr.getResourceItem(),
          inst,
          gangMultiplier,
          samples,
          measPeriod,
          measType,
          mrange,
          cpuTrigSlots);

        // update caches
        prMeasureMode->SetCache(inst, *measModeItr);
        prMeasureType->SetCache(inst, measType);
        prAccumMeasureSamples->SetCache(inst, accumSamples);
      }
    }
  }
#ifdef HW_DEBUG
    readHwState(DBG_CONNECT|DBG_FORCE|DBG_MEAS_SETUP, "MEASURE_SETUP::startAtomicMeasure", pins);
#endif
  // need to wait 50 usec for analog input to settle
  Cosmos::MicroSecDelay::wait(50); // wait 50 us for the CPU trigger

  // do CPU trigger if any
  for (Cosmos::BitMask::iterator itr(cpuTrigSlots.begin()); !itr.atEnd(); ++itr)
    WriteRegister(*itr, BOARD_CSR, BOARD_CSR_CPU_TRIG_START | BOARD_CSR_ALARM_EN);
}

void PADPS1_PR_MEASURE_SETUP::measureAvgSamples(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &val)
{
  VI_MEASURE_TYPE measType;
  VI_MEASURE_MODE measMode;
  switch (val.Task) {
  case UTL_VI_MEASURE_VAVERAGE_TASK:
    measType = VI_MEASURE_V;
    measMode = VI_MEASURE_AVERAGE;
    break;
  case UTL_VI_MEASURE_VSAMPLES_TASK:
    measType = VI_MEASURE_V;
    measMode = VI_MEASURE_SAMPLES;
    break;
  case UTL_VI_MEASURE_IAVERAGE_TASK:
    measType = VI_MEASURE_I;
    measMode = VI_MEASURE_AVERAGE;
    break;
  case UTL_VI_MEASURE_ISAMPLES_TASK:
    measType = VI_MEASURE_I;
    measMode = VI_MEASURE_SAMPLES;
    break;
  }

  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  utl_IPinMLIter pinItr;
  Cosmos::BitMask cpuTrigSlots;

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
    Core::Resource rsrcGanged(rsrcItemMaster);
    expandGangedRrcs(rsrcGanged);
    for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
      unsigned int const samples(prMeasureSamples->GetCache(inst));
      unsigned int accumSamples(prAccumMeasureSamples->GetCache(inst));
      accumSamples += samples;
      if (accumSamples > PADPS1_MEASURE_SAMPLES_MAX) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Accumulated measure samples are bigger than the maximum measure samples allowed.",
                        *pinItr,          
                        "Value", IntS(accumSamples),
                        "Max", IntS(PADPS1_ACCUM_MEASURE_SAMPLES_MAX),
                        __FILE__, __LINE__);
      } else {
        double const measPeriod(prMeasureSamplePeriod->GetCache(inst));
        double mrange;
        if (measType == VI_MEASURE_I)
          mrange = prMeasureIRange->GetCache(inst);
        else
          mrange = prMeasureVRange->GetCache(inst);
        writeMeasSetup(
          rItr.getResourceItem(),
          inst,
          gangMultiplier,
          samples,
          measPeriod,
          measType,
          mrange,
          cpuTrigSlots);

        // update caches
        prMeasureMode->SetCache(inst, measMode);
        prMeasureType->SetCache(inst, measType);
        prAccumMeasureSamples->SetCache(inst, accumSamples);
      }
    }
  }
#ifdef HW_DEBUG
    readHwState(DBG_CONNECT|DBG_FORCE|DBG_MEAS_SETUP, "MEASURE_SETUP::measureAvgSamples", pins);
#endif
  // need to wait 50 usec for analog input to settle
  Cosmos::MicroSecDelay::wait(50); // wait 50 us for the CPU trigger

  // do CPU trigger if any
  for (Cosmos::BitMask::iterator itr(cpuTrigSlots.begin()); !itr.atEnd(); ++itr)
    WriteRegister(*itr, BOARD_CSR, BOARD_CSR_CPU_TRIG_START | BOARD_CSR_ALARM_EN);
}

void PADPS1_PR_MEASURE_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) 
{
#ifdef HW_DEBUG
  std::cout<<std::endl<<"MEASURE_SETUP::Write: begin"<<std::endl;
#endif
  UTL_VI_MEASURE_SETUP_STRUCT const &val(static_cast<UTL_VI_MEASURE_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_MEASURE_START_TASK:
    startMeasure(pins, val);
    break;
  case UTL_VI_ATOMIC_MEASURE_START_TASK:
    startAtomicMeasure(pins, val);
    break;
  case UTL_VI_MEASURE_SAMPLES_TASK:
    writeSamples(pins, val.Samples);
    break;
  case UTL_VI_MEASURE_DELAY_TASK:
    writePeriod(pins, val.Delay);
    break;
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
    measureAvgSamples(pins, val);
    break;
  case UTL_VI_MEASURE_VRANGE_TASK:
    writeVrange(pins, val.Range);
#ifdef HW_DEBUG
    readHwState(DBG_MEAS_SETUP, "MEASURE_SETUP::Write: writeVrange", pins);
#endif
    break;
  case UTL_VI_MEASURE_IRANGE_TASK:
    writeIrange(pins, val.Range);
#ifdef HW_DEBUG
    readHwState(DBG_FORCE|DBG_MEAS_SETUP, "MEASURE_SETUP::Write: writeIrange", pins);
#endif
    break;
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK: // noop
  case UTL_VI_MEASURE_FILTER_TASK: // noop
  default: // Validate ensures no other case are reached
    break;
  }
#ifdef HW_DEBUG
  std::cout<<"MEASURE_SETUP::Write: end"<<std::endl;
#endif
}

class PADPS1_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
{
public:
  PADPS1_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                               PADPS1_PR_MEASURE_SETUP *prMeasureSetup,
                               UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid,
                               UTL_PROPERTY_FLOAT_PM1D *prLastMIGang = 0) :
    UTL_PROPERTY_INT_PINML(propertyId, usageFlags),
    prMeasureSetup(prMeasureSetup), prMeasureInvalid(prMeasureInvalid), prLastMIGang(prLastMIGang) {
  }

  void Write(utl_IPinML const &pins, int const &value)
  {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    bool const isSim(hwc.isSimMode());
    int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);

    double const measureInvalid(prMeasureInvalid->GetInitValue());
    int const samples(prMeasureSetup->prMeasureSamples->GetInitValue());
    int const accumSamples(prMeasureSetup->prAccumMeasureSamples->GetInitValue());
    double const samplePeriod(prMeasureSetup->prMeasureSamplePeriod->GetInitValue());
    double const vRange(prMeasureSetup->prMeasureVRange->GetInitValue());
    double const iRange(prMeasureSetup->prMeasureIRange->GetInitValue());
    double const lastMIGang((prLastMIGang) ? prLastMIGang->GetInitValue() : 0.0);

    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      Core::Resource rsrcGanged(rsrcItemMaster);
      expandGangedRrcs(rsrcGanged);

      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr += gangMultiplierDef, ++inst) {
        Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
        int const slot(rsrcItem.getSlotId());
        int const rsrcRelId(rsrcItem.getInstrRelativeId());

        prMeasureInvalid->SetCache(inst, measureInvalid);
        prMeasureSetup->prMeasureType->SetCache(inst, VI_MEASURE_I);

        ////////////////////////////////////////////////////////////////////
        for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
          WriteRegister(slot, PAR_NUM_SAMPLES_1 + rsrcRelId + gdx, samples);
        prMeasureSetup->prMeasureSamples->SetCache(inst, samples);

        ////////////////////////////////////////////////////////////////////
        for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
          WriteRegister(slot, PAR_CSR_1 + rsrcRelId + gdx, PAR_CSR_1_MEAS_CLR);
          if (isSim) {
            FifoMtagRegMap::iterator fifoMtagRegsItr(fifoMtagRegs.find(slot));
            if (fifoMtagRegsItr != fifoMtagRegs.end()) {
              FifoMtagReg::iterator fifoMtagRegItr(fifoMtagRegsItr->second.find(rsrcRelId + gdx));
              if (fifoMtagRegItr != fifoMtagRegsItr->second.end()) {
                while (!fifoMtagRegItr->second.empty())
                  fifoMtagRegItr->second.pop();
              }
            }
          }
        }
        prMeasureSetup->prAccumMeasureSamples->SetCache(inst, accumSamples);

        ////////////////////////////////////////////////////////////////////
        STEPREG regValue = int((samplePeriod / PADPS1_MEASURE_SAMPLE_PERIOD_LSB - 1)) & PAR_SKIP_1_COUNT;
        for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
          WriteRegister(slot, PAR_SKIP_1 + rsrcRelId + gdx, regValue);
        prMeasureSetup->prMeasureSamplePeriod->SetCache(inst, samplePeriod);

        prMeasureSetup->prMeasureVRange->SetCache(inst, vRange);
        if (prLastMIGang)
          prLastMIGang->SetCache(inst, lastMIGang);
      }
    }
    prMeasureSetup->writeIrange(pins, FloatM1D(pins.GetNumPins(), iRange));
  }

private:
  PADPS1_PR_MEASURE_SETUP *prMeasureSetup;
  UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
  UTL_PROPERTY_FLOAT_PM1D *prLastMIGang;
};


class PADPS1_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
{
public:
  PADPS1_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                          PADPS1_PR_UNSIGNED_PM1D *prAccumMeasureSamples) :
    UTL_PROPERTY_INT_PINML(propertyId, usageFlags),
    prAccumMeasureSamples(prAccumMeasureSamples) {
  }

  void Write(utl_IPinML const &pins, int const &value) {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    bool const isSim(hwc.isSimMode());
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
      int inst((*pinItr).GetInstance());
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
      Core::Resource rsrcGanged(rsrcItemMaster);
      expandGangedRrcs(rsrcGanged);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr += gangMultiplierDef, ++inst)
      {
        int const slot(rItr->getSlotId());
        int const rsrcRelId(rItr->getInstrRelativeId());
        for (int gdx(0); gdx < gangMultiplierDef; ++gdx)
        {
          WriteRegister(rItr->getSlotId(), PAR_CSR_1 + rItr->getInstrRelativeId() + gdx, PAR_CSR_1_MEAS_CLR);
          if (isSim) {
            FifoMtagRegMap::iterator fifoMtagRegsItr(fifoMtagRegs.find(slot));
            if (fifoMtagRegsItr != fifoMtagRegs.end()) {
              FifoMtagReg::iterator fifoMtagRegItr(fifoMtagRegsItr->second.find(rsrcRelId + gdx));
              if (fifoMtagRegItr != fifoMtagRegsItr->second.end()) {
                while (!fifoMtagRegItr->second.empty())
                  fifoMtagRegItr->second.pop();
              }
            }
          }
        }
        prAccumMeasureSamples->SetCache(inst, PADPS1_ACCUM_MEASURE_SAMPLES_DEF);
      }
    }
    //TODO any delay to wait?
  }
private:
  PADPS1_PR_UNSIGNED_PM1D *prAccumMeasureSamples;
};


class PADPS1_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
  PADPS1_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
    UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxRsrcPerBucket, 0) {
  }

  void Read(utl_IPinML const &pins, UnsignedM1D &value) {
    utl_IPinMLIter pinItr;
    utl_IRWUnsignedM1DIter cntItr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      STEPREG cntReg;
      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      // only read count from master channel //TODO is this the right thing to do?
      ReadRegister(rsrcItemMaster.getSlotId(), PAR_FIFO_SAMPLES_1 + rsrcItemMaster.getInstrRelativeId(), &cntReg);
      *cntItr = (cntReg & PAR_FIFO_SAMPLES_1_COUNT) >> PAR_FIFO_SAMPLES_1_COUNT_OFFSET;
    }
  }
};


class PADPS1_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
  PADPS1_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket,
                                 PADPS1_PR_MEASURE_SETUP *prMeasureSetup,
                                 UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid,
                                 PADPS1_PR_TIMEOUT *prTimeout,
                                 UTL_PROPERTY_FLOAT_PM1D *prLastMIGang) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxRsrcPerBucket, 0.0),
    prMeasureSetup(prMeasureSetup), prMeasureInvalid(prMeasureInvalid),
    prTimeout(prTimeout), prLastMIGang(prLastMIGang) {
  }

  void Read(utl_IPinML const &pins, FloatM1D &value);

private:
  PADPS1_PR_MEASURE_SETUP *prMeasureSetup;
  UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
  PADPS1_PR_TIMEOUT *prTimeout;
  UTL_PROPERTY_FLOAT_PM1D *prLastMIGang;
};

void PADPS1_PR_READ_MEASURE_AVERAGE::Read(utl_IPinML const &pins, FloatM1D &value)
{
#ifdef HW_DEBUG
    readHwState(DBG_CONNECT|DBG_FORCE|DBG_MEAS_SETUP|DBG_READ_MEAS, "READ_MEASURE_AVERAGE::Read:", pins);
#endif
  Cosmos::CpuTickTime startRef; // start time reference for all pins
  double const durationMax(prTimeout->GetCache());
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  bool const isSim(hwc.isSimMode());

  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter valueItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    // ganged rsrcs have sames setups
    unsigned int const samples(prMeasureSetup->prMeasureSamples->GetCache(inst));
    double const measInvalid(prMeasureInvalid->GetCache(inst));

    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    Core::Resource rsrcGanged(rsrcItemMaster);
    expandGangedRrcs(rsrcGanged);

    // check for timeout and fifo overflow
    bool isInvalid(false);
    unsigned measClr(0);
    double ustime(0.0);
    // rsrcGanged all all in the same slot thus setregbus only once per pin
    Core::Register &reg(hwc.getRegister());
    Core::RegisterBus &rbus(rsrcGanged.getRegisterBus());
    reg.setRegisterBus(rbus);
    // determine isInvalid per user pin index, thus per ganged rsrcs
    for (Core::RsrcItemIter rItr(rsrcGanged); !isInvalid && !rItr.atEnd(); ++rItr) {
      int const rsrcRelId(rItr->getInstrRelativeId());
      unsigned const func(PAR_FIFO_SAMPLES_1 + rsrcRelId);
      unsigned hwsize((reg.read(func) & PAR_FIFO_SAMPLES_1_COUNT) >> PAR_FIFO_SAMPLES_1_COUNT_OFFSET);
      if (isSim)
        hwsize = samples;
      double duration(Cosmos::CpuTickTime().time(startRef));
      while (hwsize < samples && duration < durationMax) {
        reg.waitForTag(rbus.getTag(PADPS1_USTIMEOUT_LSB));
        hwsize = (reg.read(func) & PAR_FIFO_SAMPLES_1_COUNT) >> PAR_FIFO_SAMPLES_1_COUNT_OFFSET;
        // will not be in here if sim so no need to adjust hwsize
        duration = Cosmos::CpuTickTime().time(startRef);
      };
      // at this time, either hwsize == samples or it timed out
      isInvalid = hwsize < samples; // timeout
      isInvalid |= reg.read(PAR_CSR_1 + rsrcRelId) & PAR_CSR_1_MEAS_CLR; // FIFO overflow
    }

    if (isInvalid)
      *valueItr = measInvalid;
    else {
      int const slot(rsrcItemMaster.getSlotId());
      int const rsrcRelId(rsrcItemMaster.getInstrRelativeId());
      STEPREG fifoMtagReg;
      if (isSim) {
        FifoMtagRegMap::iterator fifoMtagRegsItr(fifoMtagRegs.find(slot));
        if (fifoMtagRegsItr != fifoMtagRegs.end()) {
          FifoMtagReg::iterator fifoMtagRegItr(fifoMtagRegsItr->second.find(rsrcRelId));
          if (fifoMtagRegItr != fifoMtagRegsItr->second.end()) {
            fifoMtagReg = fifoMtagRegItr->second.front();
            fifoMtagRegItr->second.pop();
          }
        }
      }
      else
        fifoMtagReg = reg.read(PAR_FIFO_MTAG_1 + rsrcRelId);

      unsigned int const mtagMrange((fifoMtagReg & PAR_FIFO_MTAG_1_MRANGE) >> PAR_FIFO_MTAG_1_MRANGE_OFFSET); 
      VI_MEASURE_TYPE const measType((mtagMrange & 0x8) ? VI_MEASURE_V : VI_MEASURE_I);
      unsigned const hwrange(mtagMrange << PAR_CSR_1_MRANGE_OFFSET);
      RangeValue const range((measType == VI_MEASURE_V) ? prMeasureSetup->getHwRangeV(hwrange) : getHwRangeI(rangeValuesMI, hwrange));
      double measSum(0.0);
      // all ganged rsrcs are in same slot
      PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(rsrcGanged.getInstrInfo()));
      if (measType == VI_MEASURE_V) { // only read captures from first rsrc
        unsigned const func(PAR_FIFO_RESULT_1 + rsrcRelId);
        Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PADPS1::PADps1CalData::DPS_MV]) ?
                                                   calData.mv.getDefault() :
                                                   calData.mv.getElement()[range.index][rsrcRelId].getDArray());
        for (int idx(0); idx < samples; ++idx) {
          short const hwMeas((reg.read(func) & PAR_FIFO_RESULT_1_ADC) >> PAR_FIFO_RESULT_1_ADC_OFFSET);
          double const fmeas(applyCalCoeffs(convertInt2Double(hwMeas, range.lsb), calCoeff));
          measSum += fmeas;

          // clear up fifo of slave rsrcs
          Core::RsrcItemIter rItr(rsrcGanged); // guaranteed to contain at least the master rsrc
          for (++rItr; !rItr.atEnd(); ++rItr) // skip master rsrc (already processed)
            reg.read(PAR_FIFO_RESULT_1 + rItr->getInstrRelativeId());
        }
      }
      else { // VI_MEASURE_I, accumulate values from all ganged rsrcs
        int instGang(inst);
        unsigned const gangMultiplier(getGangMultiplier(rsrcItemMaster));
        for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ++rItr, ++instGang) {
          double measSumPerRsrc(0.0);
          int const rsrcRelId(rItr->getInstrRelativeId());
          unsigned const func(PAR_FIFO_RESULT_1 + rsrcRelId);
          Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PADPS1::PADps1CalData::DPS_MI]) ?
                                                     calData.mi.getDefault() :
                                                     calData.mi.getElement()[range.index][rsrcRelId].getDArray());
          for (int idx(0); idx < samples; ++idx) {
            short const hwMeas((reg.read(func) & PAR_FIFO_RESULT_1_ADC) >> PAR_FIFO_RESULT_1_ADC_OFFSET);
            double const fmeas(applyCalCoeffs(convertInt2Double(hwMeas, range.lsb), calCoeff));
            measSumPerRsrc += fmeas;
            measSum += fmeas;
#ifdef HW_DEBUG
            std::cout<<"    id="<<rsrcRelId<<" samples="<<samples
                     <<" fMeas="<<fmeas<<" measSum="<<measSum<<" hwMeas=0x"<<std::hex<<hwMeas<<std::dec<<std::endl;
#endif
          }
          // For DCV support, save the averaged measured current value from the ganged resource
          if (prLastMIGang && 1 < gangMultiplier)
            prLastMIGang->SetCache(instGang, measSumPerRsrc / samples);
        }
      }
      *valueItr = measSum / samples;
#ifdef PADPS1_DEBUG_CAPTURE
std::cout<<(*pinItr).GetPinIndex()<<"S"<<(*pinItr).GetSite()<<" mult="<<getGangMultiplier(rsrcItemMaster)<<" r="<<range.dval<<" *valueItr="<<(*valueItr)<<std::endl;
#endif
    }
    unsigned int accumSamples(prMeasureSetup->prAccumMeasureSamples->GetCache(inst));
    accumSamples -= samples;
    if (accumSamples < PADPS1_ACCUM_MEASURE_SAMPLES_MIN) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Accumulated measure samples are less than the minimum measure samples allowed.",
                      *pinItr,          
                      "Value", IntS(accumSamples),
                      "Min", IntS(PADPS1_ACCUM_MEASURE_SAMPLES_MIN),
                      __FILE__, __LINE__);
    }
    else
      prMeasureSetup->prAccumMeasureSamples->SetCache(inst, accumSamples);
  }
}

class PADPS1_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
{
public:
  PADPS1_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                                 PADPS1_PR_MEASURE_SETUP *prMeasureSetup,
                                 UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid,
                                 PADPS1_PR_TIMEOUT *prTimeout) :
    UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags),
    prMeasureSetup(prMeasureSetup), prMeasureInvalid(prMeasureInvalid),
    prTimeout(prTimeout) {
  }

  void Read(utl_IPinML const &pins, FloatM2D &value);

private:
  PADPS1_PR_MEASURE_SETUP *prMeasureSetup;
  UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
  PADPS1_PR_TIMEOUT *prTimeout;
};    

void PADPS1_PR_READ_MEASURE_SAMPLES::Read(utl_IPinML const &pins, FloatM2D &value)
{
#ifdef HW_DEBUG
    readHwState(DBG_CONNECT|DBG_FORCE|DBG_MEAS_SETUP|DBG_READ_MEAS, "READ_MEASURE_SAMPLES::Read:", pins);
#endif
  Cosmos::CpuTickTime startRef; // start time reference for all pins
  double const durationMax(prTimeout->GetCache());
  int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  bool const isSim(hwc.isSimMode());
  unsigned numSamples(value.GetSize(1));

  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    // ganged rsrcs have sames setups
    unsigned int const samples(prMeasureSetup->prMeasureSamples->GetCache(inst));
    double const measInvalid(prMeasureInvalid->GetCache(inst));

    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    Core::Resource rsrcGanged(rsrcItemMaster);
    expandGangedRrcs(rsrcGanged);

    // check for timeout and fifo overflow
    bool isInvalid(false);
    unsigned measClr(0);
    double ustime(0.0);
    unsigned hwsize(0);
    // rsrcGanged all all in the same slot thus setbus only once per pin
    Core::Register &reg(hwc.getRegister());
    Core::RegisterBus &rbus(rsrcGanged.getRegisterBus());
    reg.setRegisterBus(rbus);
    // determine isInvalid per user pin index, thus per ganged rsrcs
    for (Core::RsrcItemIter rItr(rsrcGanged); !isInvalid && !rItr.atEnd(); ++rItr) {
      int const rsrcRelId(rItr->getInstrRelativeId());
      unsigned const func(PAR_FIFO_SAMPLES_1 + rsrcRelId);
      hwsize = (reg.read(func) & PAR_FIFO_SAMPLES_1_COUNT) >> PAR_FIFO_SAMPLES_1_COUNT_OFFSET;
      if (isSim)
        hwsize = samples;
      double duration(Cosmos::CpuTickTime().time(startRef));
      while (hwsize < samples && duration < durationMax) {
        reg.waitForTag(rbus.getTag(PADPS1_USTIMEOUT_LSB));
        hwsize = (reg.read(func) & PAR_FIFO_SAMPLES_1_COUNT) >> PAR_FIFO_SAMPLES_1_COUNT_OFFSET;
        // will not be in here if sim so no need to adjust hwsize
        duration = Cosmos::CpuTickTime().time(startRef);
      };
      // at this time, either hwsize == samples or it timed out
      isInvalid = hwsize < samples; // timeout
      isInvalid |= reg.read(PAR_CSR_1 + rsrcRelId) & PAR_CSR_1_MEAS_CLR; // FIFO overflow
    }
    if (hwsize <= 0)
      continue;
    if (numSamples < hwsize) // limit to user requested num samples
      hwsize = numSamples;

    double *resultPtr, *resultEnd;
    FloatS2DRef tmpRef(value[(*pinItr).GetSite()]);
    tmpRef.GetPointers(resultPtr, resultEnd);
    resultPtr += (*pinItr).GetPinIndex() * numSamples;
    int jdx(0);
    if (!isInvalid) {
      int const slot(rsrcItemMaster.getSlotId());
      int const rsrcRelId(rsrcItemMaster.getInstrRelativeId());
      STEPREG fifoMtagReg;
      if (isSim) {
        FifoMtagRegMap::iterator fifoMtagRegsItr(fifoMtagRegs.find(slot));
        if (fifoMtagRegsItr != fifoMtagRegs.end()) {
          FifoMtagReg::iterator fifoMtagRegItr(fifoMtagRegsItr->second.find(rsrcRelId));
          if (fifoMtagRegItr != fifoMtagRegsItr->second.end()) {
            fifoMtagReg = fifoMtagRegItr->second.front();
            fifoMtagRegItr->second.pop();
          }
        }
      }
      else
        fifoMtagReg = reg.read(PAR_FIFO_MTAG_1 + rsrcRelId);

      unsigned int const mtagMrange((fifoMtagReg & PAR_FIFO_MTAG_1_MRANGE) >> PAR_FIFO_MTAG_1_MRANGE_OFFSET); 
      VI_MEASURE_TYPE const measType((mtagMrange & 0x8) ? VI_MEASURE_V : VI_MEASURE_I);
      unsigned const hwrange(mtagMrange << PAR_CSR_1_MRANGE_OFFSET);
      RangeValue const range((measType == VI_MEASURE_V) ? prMeasureSetup->getHwRangeV(hwrange) : getHwRangeI(rangeValuesMI, hwrange));

      // all ganged rsrcs are in same slot
      PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(rsrcGanged.getInstrInfo()));
      if (measType == VI_MEASURE_V) { // only read captures from first rsrc
        unsigned const func(PAR_FIFO_RESULT_1 + rsrcRelId);
        Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PADPS1::PADps1CalData::DPS_MV]) ?
                                                   calData.mv.getDefault() :
                                                   calData.mv.getElement()[range.index][rsrcRelId].getDArray());
        for (; jdx < hwsize; ++jdx) {
          short const hwMeas((reg.read(func) & PAR_FIFO_RESULT_1_ADC) >> PAR_FIFO_RESULT_1_ADC_OFFSET);
          resultPtr[jdx] = applyCalCoeffs(convertInt2Double(hwMeas, range.lsb), calCoeff);
#ifdef PADPS1_DEBUG_CAPTURE
std::cout<<" -> hwMeas=0x"<<std::hex<<hwMeas<<std::dec<<" resultPtr[jdx]="<<resultPtr[jdx]<<std::endl;
#endif

          // clear up fifo of slave rsrcs
          Core::RsrcItemIter rItr(rsrcGanged); // guaranteed to contain at least the master rsrc
          for (++rItr; !rItr.atEnd(); ++rItr) // skip master rsrc (already processed)
            reg.read(PAR_FIFO_RESULT_1 + rItr->getInstrRelativeId());
        }
      }
      else { // accumulate values from all ganged rsrcs
        for (; jdx < hwsize; ++jdx) {
          double measSum(0.0);
          for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ++rItr) {
            int const rsrcRelId(rItr->getInstrRelativeId());
            unsigned const func(PAR_FIFO_RESULT_1 + rsrcRelId);
            Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PADPS1::PADps1CalData::DPS_MI]) ?
                                                       calData.mi.getDefault() :
                                                       calData.mi.getElement()[range.index][rsrcRelId].getDArray());
            short const hwMeas((reg.read(func) & PAR_FIFO_RESULT_1_ADC) >> PAR_FIFO_RESULT_1_ADC_OFFSET);
            double const fmeas(applyCalCoeffs(convertInt2Double(hwMeas, range.lsb), calCoeff));
            measSum += fmeas;
#ifdef HW_DEBUG
            std::cout<<"    id="<<(rsrcRelId)<<" samples="<<samples
                     <<" fmeas="<<fmeas<<" measSum="<<measSum<<std::hex<<" hwMeas=0x"<<hwMeas<<std::dec<<std::endl;
#endif
          }
          resultPtr[jdx] = measSum;
        }
      }
    }
    // padding or all invalid
    for (; jdx < numSamples; ++jdx)
      resultPtr[jdx] = measInvalid;
    unsigned int accumSamples(prMeasureSetup->prAccumMeasureSamples->GetCache(inst));
    accumSamples -= samples;
    if (accumSamples < PADPS1_ACCUM_MEASURE_SAMPLES_MIN) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Accumulated measure samples are less than the minimum measure samples allowed.",
                      *pinItr,          
                      "Value", IntS(accumSamples),
                      "Min", IntS(PADPS1_ACCUM_MEASURE_SAMPLES_MIN),
                      __FILE__, __LINE__);
    } else {
      prMeasureSetup->prAccumMeasureSamples->SetCache(inst, accumSamples);
    }
  }
}

// DCV only, thus gangMultiplierDef=1
void PADPS1_PR_READ_MEASURE_GANGED_DIAG::Read(utl_IPinML const &pins, FloatM2D &value)
{
  // Array dimensions are FloatM2D value[numPins][numSamples]
  unsigned numSamples(value.GetSize(1));
  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    // ganged rsrcs have sames setups
    double const measInvalid(prMeasureInvalid->GetCache(inst));

    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    unsigned const gangMultiplier(getGangMultiplier(rsrcItemMaster));

    double *resultPtr, *resultEnd;
    FloatS2DRef tmpRef(value[(*pinItr).GetSite()]);
    tmpRef.GetPointers(resultPtr, resultEnd);
    resultPtr += (*pinItr).GetPinIndex() * numSamples;
    int jdx(0);
    for (int jEnd(min(gangMultiplier, numSamples)); jdx < jEnd; ++jdx, ++inst)
      resultPtr[jdx] = prLastMIGang->GetCache(inst);
    // padding
    for (; jdx < numSamples; ++jdx)
      resultPtr[jdx] = measInvalid;
  }
}
////////////////////////////////////////////////////////////////////////////////
// end Measure
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Initialize
////////////////////////////////////////////////////////////////////////////////
class PADPS1_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML
{
public:
    PADPS1_PR_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                         PADPS1_PR_CONFIG_SETUP *prConfigSetup,
                         PADPS1_PR_CONNECT_SETUP *prConnectSetup,
                         PADPS1_PR_ABUS_CONNECT_SETUP *prAbusConnectSetup,
                         PADPS1_PR_FORCEV_SETUP *prForceVSetup,
                         PADPS1_PR_FORCEI_SETUP *prForceISetup,
                         PADPS1_PR_MEASURE_SETUP *prMeasureSetup,
                         PADPS1_PR_FLOAT_PM1D *prCompensationVCLoad,
                         PADPS1_PR_ACCURACY *prAccuracy,
                         PADPS1_PR_FLOAT_PM1D *prVrailMax,
                         UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid,
                         PADPS1_PR_MEASURE_CLEAR* prMeasureClear,
                         PADPS1_PR_DEFAULT_BANDWIDTH* prDefaultBandwidth,
                         PADPS1_PR_TIMEOUT *prTimeout) :
            UTL_PROPERTY_INT_PINML(propertyId, usageFlags),
            prConfigSetup(prConfigSetup),
            prConnectSetup(prConnectSetup),
            prAbusConnectSetup(prAbusConnectSetup),
            prForceVSetup(prForceVSetup), prForceISetup(prForceISetup),
            prMeasureSetup(prMeasureSetup),
            prCompensationVCLoad(prCompensationVCLoad),
            prAccuracy(prAccuracy),
            prVrailMax(prVrailMax),
            prMeasureInvalid(prMeasureInvalid),
            prMeasureClear(prMeasureClear),
            prDefaultBandwidth(prDefaultBandwidth),
            prTimeout(prTimeout) {
    }

    void Write(utl_IPinML const &pins, int const &value)
    {
        double const ciSrcDef(prForceVSetup->prClampISrc->GetInitValue());
        double const ciSinkDef(prForceVSetup->prClampISink->GetInitValue());
        double const cvMinDef(prForceISetup->prClampVMin->GetInitValue());
        double const cvMaxDef(prForceISetup->prClampVMax->GetInitValue());
        double const measIRangeDef(prMeasureSetup->prMeasureIRange->GetInitValue());
        double const forceIRangeDef(prMeasureSetup->prForceIRange->GetInitValue());
        double const cLoadDef(prCompensationVCLoad->GetInitValue());
        double const measureInvalid(prMeasureInvalid->GetInitValue());
        double const samplePeriod = prMeasureSetup->prMeasureSamplePeriod->GetInitValue();

        int numPins = pins.GetNumPins();

        FloatM1D clampsImax(numPins,0);
        FloatM1D clampsImin(numPins,0);
        FloatM1D forceIrange(numPins,0);

        for (UTL::SiteIter siteIter = UTL::LoadedSites.Begin(); !siteIter.End(); ++siteIter)
        {
            SITE site = siteIter.GetValue();
            for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
            {
                const utl_PinSRec& srec = pins.GetFilteredPinRec(site, pinIdx);

                if (srec.Valid())
                {
                    int instance = srec.GetInstance();

                    prMeasureInvalid->SetCache(instance, measureInvalid);
                    prMeasureSetup->prMeasureType->SetCache(instance, VI_MEASURE_I);
                    prConnectSetup->prSwitchMode->SetCache(instance, VI_SWITCH_AUTO);

                    Core::ResourceItem const &rsrcItem(srec.GetTesterBusResourceItem());
                    double const gangMultiplier = getGangMultiplier(rsrcItem);

                    clampsImax[site][pinIdx] = ciSrcDef * gangMultiplier;
                    clampsImin[site][pinIdx] = ciSinkDef * gangMultiplier;
                    forceIrange[site][pinIdx] = forceIRangeDef * gangMultiplier;
                }
            }
        }

        FloatM1D zero(numPins, 0);

        prTimeout->SetCache(1.0);
        prMeasureClear->Write(pins, 1);

        prConnectSetup->prGateState->Write(pins, VIGateStateM1D(numPins, VI_GATE_OFF_LOZ));
        prConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, VIConnectPathM1D(numPins, UTL::VI_DISCONNECTED), VIConnectModeM1D(numPins, VI_MODE_LOCAL), UTL_VOID));
        prConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_DZ_TASK, UTL_VOID, UTL_VOID, VIConnectModeM1D(numPins, VI_MODE_REMOTE)));
        UnsignedM1D abusConnectId(numPins, PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HFLF);
        prAbusConnectSetup->Write(pins, UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, UTL_VOID, UTL_VOID, abusConnectId, UTL_VOID));
        abusConnectId = PADPS1_ABUS_CONNECTION_ABUS_LOCAL;
        prAbusConnectSetup->Write(pins, UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, UTL_VOID, UTL_VOID, abusConnectId, UTL_VOID));

        prMeasureSetup->prTriggerSetup->Write(pins, UTL_VI_TRIGGER_CONNECT_STRUCT(UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK, VITriggerTypeS(VI_TRIGGER_START)));
        prMeasureSetup->prTriggerSetup->Write(pins, UTL_VI_TRIGGER_CONNECT_STRUCT(UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK, VITriggerTypeS(VI_TRIGGER_STEP)));

        prMeasureSetup->Write(pins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_SAMPLES_TASK, UnsignedM1D(numPins, 1)));
        prMeasureSetup->Write(pins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_DELAY_TASK, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, FloatM1D(numPins, samplePeriod)));

        prForceISetup->Write(pins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_TASK, zero, forceIrange));
        prForceISetup->Write(pins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_SET_VCLAMPS_TASK, UTL_VOID, UTL_VOID, FloatM1D(numPins, cvMaxDef), FloatM1D(numPins, cvMinDef)));

        // FV last to set force type to default
        prForceVSetup->Write(pins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_TASK, zero, FloatM1D(numPins, prForceVSetup->prForceVRange->GetInitValue())));
        prForceVSetup->Write(pins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_SET_ICLAMPS_TASK, UTL_VOID, UTL_VOID, clampsImax, clampsImin));
        prDefaultBandwidth->Write(pins, 1);

        //clear alarms
        set<int> slots;
        for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            int slot = (*pinItr).GetBoardSlot();
            if (slots.find(slot) == slots.end())
            {
                WriteRegister(slot, BOARD_CSR, BOARD_CSR_CLR_TEMP_ERR | BOARD_CSR_ALARM_CLEAR | BOARD_CSR_ALARM_EN);
                WriteRegister(slot, BOARD_CSR, BOARD_CSR_ALARM_EN);
                slots.insert(slot);
            }
        }
    }

private:
    PADPS1_PR_CONFIG_SETUP *prConfigSetup;
    PADPS1_PR_CONNECT_SETUP *prConnectSetup;
    PADPS1_PR_ABUS_CONNECT_SETUP *prAbusConnectSetup;
    PADPS1_PR_FORCEV_SETUP *prForceVSetup;
    PADPS1_PR_FORCEI_SETUP *prForceISetup;
    PADPS1_PR_MEASURE_SETUP *prMeasureSetup;
    PADPS1_PR_FLOAT_PM1D *prCompensationVCLoad;
    PADPS1_PR_ACCURACY *prAccuracy;
    PADPS1_PR_FLOAT_PM1D *prVrailMax;
    UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
    PADPS1_PR_TIMEOUT *prTimeout;
    PADPS1_PR_MEASURE_CLEAR* prMeasureClear;
    PADPS1_PR_DEFAULT_BANDWIDTH* prDefaultBandwidth;
};
////////////////////////////////////////////////////////////////////////////////
// end Initialize
////////////////////////////////////////////////////////////////////////////////

void PADPS1_PR_ABUS_CONNECT_QUERY::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
{
//std::cout<<"\nABUS_CONNECT_QUERY::Read: begin "<<(*(propMgr->GetCurrentPins()))<<std::endl;
  UTL_ABUS_CONNECT_QUERY_STRUCT &query(static_cast<UTL_ABUS_CONNECT_QUERY_STRUCT &>(value));

  // Validate the path. We will do the validation here since this is a
  // Read property and the Validate method is not called.
  if (query.Path != SYS_PATH_INSTRUMENT) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified",
                    *(propMgr->GetCurrentPins()), NO_SITES,
                    "Path", query.Path, __FILE__, __LINE__);
    return;
  }

  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef((isUds) ? 1 : GANGED_BY_2);

  // The instrument supports 3 connections (ABUS, CALBUS LF, and CALBUS).
  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int channel((*pinItr).GetBoardChannel());
    int pinIndex((*pinItr).GetPinIndex());
    SITE site((*pinItr).GetSite());
    //unsigned &connectionNum(query.ConnectionNum[site][pinIndex]);
    UnsignedS1DRef connectionPoints(query.ConnectionPoints[site][pinIndex]);
    UnsignedS1DRef connectionID(query.ConnectionID[site][pinIndex]);

    // Since Abus - Abus is preferred.  Abus connections listed first. assuming channel > 0
    // no abus connection for uds unganged because subchannels are shorted together
    // getGangMultiplier is valid only for master rsrcs (slave rsrcs always return 1)
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
    int midpoint((isUds) ? 2 : 1);
    if (((isUds && gangMultiplier != gangMultiplierDef) || !isUds) && channel <= (midpoint * gangMultiplierDef)) {
      switch (query.Mode) {
      case SYS_VI_MODE_LOCAL:
        query.ConnectionNum[site][pinIndex] = 3;
        connectionPoints[0] = (channel <= midpoint) ? UTL_ABUS_1: UTL_ABUS_3;
        connectionID[0]     = PADPS1_ABUS_CONNECTION_ABUS_LOCAL;
        connectionPoints[1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
        connectionID[1]     = PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
        connectionPoints[2] = UTL_CALBUS_HF;
        connectionID[2]     = PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HF;
//std::cout<<"S"<<site<<" idx"<<pinIndex<<" c"<<channel<<" LOCAL"<<std::endl;
        break;
      case SYS_VI_MODE_REMOTE:
        query.ConnectionNum[site][pinIndex] = 1;
        connectionPoints[0] = (channel <= midpoint) ? UTL_ABUS_12: UTL_ABUS_34;
        connectionID[0]     = PADPS1_ABUS_CONNECTION_ABUS_REMOTE;
//std::cout<<"S"<<site<<" idx"<<pinIndex<<" c"<<channel<<" REMOTE"<<std::endl;
        break;
      case SYS_VI_MODE_REMOTE_HIZ:
        query.ConnectionNum[site][pinIndex] = 1;
        connectionPoints[0] = (channel <= midpoint) ? UTL_ABUS_12: UTL_ABUS_34;
        connectionID[0]     = PADPS1_ABUS_CONNECTION_ABUS_REMOTE_HIZ;
//std::cout<<"S"<<site<<" idx"<<pinIndex<<" c"<<channel<<" REMOTE_HIZ"<<std::endl;
        break;
      case SYS_VI_MODE_VM:
        query.ConnectionNum[site][pinIndex] = 1;
        connectionPoints[0] = (channel <= midpoint) ? UTL_ABUS_2: UTL_ABUS_4;
        connectionID[0]     = PADPS1_ABUS_CONNECTION_ABUS_VM;
//std::cout<<"S"<<site<<" idx"<<pinIndex<<" c"<<channel<<" VM"<<std::endl;
        break;
      default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Invalid connect mode specified",
                        *(propMgr->GetCurrentPins()), NO_SITES,
                        "Mode", query.Mode, __FILE__, __LINE__);
      }
    }
    // uds unganged and apps channels other than 1 or 2 can only use cal bus and support only local
    else {
      switch (query.Mode) {
      case SYS_VI_MODE_LOCAL:
        query.ConnectionNum[site][pinIndex] = 2;
        connectionPoints[0] = UTL_CALBUS_HF | UTL_CALBUS_LF;
        connectionID[0]     = PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
        connectionPoints[1] = UTL_CALBUS_HF;
        connectionID[1]     = PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HF;
//std::cout<<"S"<<site<<" idx"<<pinIndex<<" c"<<channel<<" LOCAL"<<std::endl;
        break;
      default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Invalid connect mode; only valid in channels 1 and 2",
                        *(propMgr->GetCurrentPins()), NO_SITES,
                        "Mode", query.Mode, __FILE__, __LINE__);
      }
    }        
  }
//std::cout<<"ABUS_CONNECT_QUERY::Read: end"<<std::endl;
}

void PADPS1_PR_ABUS_CONNECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
#ifdef HW_DEBUG
  std::cout<<"\nABUS_CONNECT_SETUP::Write: begin"<<std::endl;
#endif
  UTL_ABUS_CONNECT_SETUP_STRUCT const &val(static_cast<UTL_ABUS_CONNECT_SETUP_STRUCT const &>(value));

  // no validate since it's done in prior call to PADPS1_PR_ABUS_CONNECT_QUERY::Read
  double settlingTime(0.0);
  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef(isUds ? 1 : GANGED_BY_2);
  int const chanMask((isUds) ? 0x1 : 0x3);
  switch (val.Task) {
  case UTL_ABUS_CONNECT_TASK: {
    utl_IPinMLIter pinItr;
    utl_IRUnsignedM1DIter idItr(val.ConnectionID, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      int const slot((*pinItr).GetBoardSlot());
      Cosmos::BitMask slotInstances((isUds) ? "0-7" : "0-3");
      int const instancesPerSlot((isUds) ? MAX_RESOURCES_PER_BOARD_PADPS1 : MAX_CHANNELS_PER_BOARD_PADPS1);
      slotInstances.shift(((inst-1) / instancesPerSlot) * instancesPerSlot + 1);

      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      Core::Resource rsrcGanged(rsrcItemMaster);
Core::RegisterBus &rbus(rsrcGanged.getRegisterBus());
rbus.tracerMark("PADPS1_PR_ABUS_CONNECT_SETUP::Write UTL_ABUS_CONNECT_TASK begin");
      expandGangedRrcs(rsrcGanged);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        VI_GATE_STATE const gateState(prConnectSetup->prGateState->GetCache(inst));
        VI_SWITCH_MODE const switchMode(prConnectSetup->prSwitchMode->GetCache(inst));
        bool isGatedOn(VI_SWITCH_AUTO == switchMode && VI_GATE_ON == gateState);
        int const rsrcRelId(rItr->getInstrRelativeId());

        // Stage 1: gate off
        if (isGatedOn) {
          WriteRegister(slot, GATEOFF, chanMask << rsrcRelId);
          Cosmos::MicroSecDelay::wait(PADPS1_GATE_DELAY);
        }

        // Stage 2: relays
        unsigned offset((rsrcRelId >> 1) << 1);
        STEPREG abusRelay(GetShadowedRegister(slot, AB_RELAY));
        STEPREG caRelay(GetShadowedRegister(slot, CA_RELAY));
        STEPREG diffRelay(GetShadowedRegister(slot, DIFF_RELAY));
        switch (*idItr) {
        case PADPS1_ABUS_CONNECTION_ABUS_LOCAL:
rbus.tracerMark("  PADPS1_ABUS_CONNECTION_ABUS_LOCAL");
          abusRelay &= ~((1 << offset) << 1); // open Sense
          abusRelay |=    1 << offset; // close Force
          diffRelay |= chanMask << rsrcRelId;
          WriteRegister(slot, AB_RELAY, abusRelay);
          WriteRegister(slot, DIFF_RELAY, diffRelay);
          prConnectSetup->prHSConnectMode->SetCache(inst, VI_MODE_LOCAL);
//std::cout<<(*rItr)<<" inst="<<inst<<" UTL_ABUS_CONNECT_TASK ABUS_LOCAL rsrcRelId="<<rsrcRelId<<" offset="<<offset<<" AB=0x"<<std::hex<<abusRelay<<" CA=0x"<<caRelay<<" DIFF=0x"<<diffRelay<<std::dec<<std::endl;
          break;
        case PADPS1_ABUS_CONNECTION_ABUS_REMOTE:
rbus.tracerMark("  PADPS1_ABUS_CONNECTION_ABUS_REMOTE");
          abusRelay |= (1 << offset) << 1; // close Sense
          abusRelay |=  1 << offset; // close Force
          diffRelay |= chanMask << rsrcRelId;
          WriteRegister(slot, AB_RELAY, abusRelay);
          WriteRegister(slot, DIFF_RELAY, diffRelay);
          prConnectSetup->prHSConnectMode->SetCache(inst, VI_MODE_REMOTE);
//std::cout<<(*rItr)<<" inst="<<inst<<" UTL_ABUS_CONNECT_TASK ABUS_REMOTE rsrcRelId="<<rsrcRelId<<" offset="<<offset<<" AB=0x"<<std::hex<<abusRelay<<" CA=0x"<<caRelay<<" DIFF=0x"<<diffRelay<<std::dec<<std::endl;
          break;
        case PADPS1_ABUS_CONNECTION_ABUS_REMOTE_HIZ:
rbus.tracerMark("  PADPS1_ABUS_CONNECTION_ABUS_REMOTE_HIZ");
          abusRelay |= (1 << offset) << 1; // close Sense
          abusRelay |=  1 << offset; // close Force
          diffRelay |= chanMask << rsrcRelId;
          WriteRegister(slot, AB_RELAY, abusRelay);
          WriteRegister(slot, DIFF_RELAY, diffRelay);
          prConnectSetup->prHSConnectMode->SetCache(inst, VI_MODE_REMOTE_HIZ);
//std::cout<<(*rItr)<<" inst="<<inst<<" UTL_ABUS_CONNECT_TASK ABUS_REMOTE_HIZ rsrcRelId="<<rsrcRelId<<" offset="<<offset<<" AB=0x"<<std::hex<<abusRelay<<" CA=0x"<<caRelay<<" DIFF=0x"<<diffRelay<<std::dec<<std::endl;
          break;
        case PADPS1_ABUS_CONNECTION_ABUS_VM:
rbus.tracerMark("  PADPS1_ABUS_CONNECTION_ABUS_VM");
          abusRelay |=  (1 << offset) << 1; // close Sense
          abusRelay &= ~(1 << offset); // open Force
          diffRelay &= ~(chanMask << rsrcRelId);
          WriteRegister(slot, AB_RELAY, abusRelay);
          WriteRegister(slot, DIFF_RELAY, diffRelay);
          prConnectSetup->prHSConnectMode->SetCache(inst, VI_MODE_VM);
//std::cout<<(*rItr)<<" inst="<<inst<<" UTL_ABUS_CONNECT_TASK ABUS_VM rsrcRelId="<<rsrcRelId<<" offset="<<offset<<" AB=0x"<<std::hex<<abusRelay<<" CA=0x"<<caRelay<<" DIFF=0x"<<diffRelay<<std::dec<<std::endl;
          break;
        case PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HFLF: {
rbus.tracerMark("  PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HFLF");
          SetBits(slot, AB_RELAY, AB_RELAY_CALBUS); // calbus LF to local gnd

          // Connect to CAL HF path:
          caRelay |= chanMask << rsrcRelId;
          WriteRegister(slot, CA_RELAY, caRelay);

          // Accumulate the settling time:
          computeConnectSettlingTime(PADPS1_CONNECTION_FORCE_SENSE, CONNECT_ON, settlingTime);
          prConnectSetup->prHSConnectMode->SetCache(inst, VI_MODE_LOCAL);
//std::cout<<(*rItr)<<" inst="<<inst<<" UTL_ABUS_CONNECT_TASK CALBUS_LOCAL_HFLF rsrcRelId="<<rsrcRelId<<" AB=0x"<<std::hex<<abusRelay<<" CA=0x"<<caRelay<<" DIFF=0x"<<diffRelay<<std::dec<<" slotInstances="<<slotInstances<<std::endl;
          break;
        }
        case PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HF:
rbus.tracerMark("  PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HF");
          caRelay |= chanMask << rsrcRelId;
          WriteRegister(slot, CA_RELAY, caRelay);
          prConnectSetup->prHSConnectMode->SetCache(inst, VI_MODE_LOCAL);
//std::cout<<(*rItr)<<" inst="<<inst<<" UTL_ABUS_CONNECT_TASK CALBUS_LOCAL_HF rsrcRelId="<<rsrcRelId<<" AB=0x"<<std::hex<<abusRelay<<" CA=0x"<<caRelay<<" DIFF=0x"<<diffRelay<<std::dec<<std::endl;
          break;
        }
        // Stage 3: gate on
        if (isGatedOn) {
          Cosmos::MicroSecDelay::wait(PADPS1_CONNECT_DELAY);
          WriteRegister(slot, GATEON, chanMask << rsrcRelId);
          Cosmos::MicroSecDelay::wait(PADPS1_GATE_DELAY);
        }
        // Update more cache:
        prConnectSetup->prConnectPath->SetCache(inst, VI_TO_ABUS);
        // Accumulate the settling time:
        computeConnectSettlingTime(PADPS1_CONNECTION_ABUS, CONNECT_ON, settlingTime);
      }
rbus.tracerMark("PADPS1_PR_ABUS_CONNECT_SETUP::Write end");
    }
    break;
  }
  case UTL_ABUS_DISCONNECT_TASK: {
    // Call the disconnect property:
    int numPins(pins.GetNumPins());
    VIConnectPathM1D pathM1D(numPins, prConnectSetup->prConnectPath->GetInitValue());
    VIConnectModeM1D modeM1D(numPins, prConnectSetup->prHSConnectMode->GetInitValue());
    propMgr->WriteProperty(VI_PR_CONNECT_SETUP, pins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));

    // Disconnect from cal bus:
    utl_IPinMLIter pinItr;
    utl_IRUnsignedM1DIter idItr(val.ConnectionID, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst((*pinItr).GetInstance());
      int const slot((*pinItr).GetBoardSlot());
      Cosmos::BitMask slotInstances((isUds) ? "0-7" : "0-3");
      int const instancesPerSlot((isUds) ? MAX_RESOURCES_PER_BOARD_PADPS1 : MAX_CHANNELS_PER_BOARD_PADPS1);
      slotInstances.shift(((inst-1) / instancesPerSlot) * instancesPerSlot + 1);

      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      Core::Resource rsrcGanged(rsrcItemMaster);
Core::RegisterBus &rbus(rsrcGanged.getRegisterBus());
rbus.tracerMark("PADPS1_PR_ABUS_CONNECT_SETUP::Write UTL_ABUS_DISCONNECT_TASK begin");
      expandGangedRrcs(rsrcGanged);
      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
        int const rsrcRelId(rItr->getInstrRelativeId());

        STEPREG caRelay(GetShadowedRegister(slot, CA_RELAY));
        switch (*idItr) {
        case PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
rbus.tracerMark("  PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HFLF");
          // Switch DZ to remote:
          ClearBits(slot, AB_RELAY, AB_RELAY_CALBUS); // calbus LF not to local gnd

          // Accumulate the settling time:
          computeConnectSettlingTime(PADPS1_CONNECTION_FORCE_SENSE, CONNECT_OFF, settlingTime);

          // Disconnect the CAL HF path. The HSmode and path cache were
          // updated by the disconnect property above.
          caRelay &= ~(chanMask << rsrcRelId);
          WriteRegister(slot, CA_RELAY, caRelay);

          // Accumulate the settling time:
          computeConnectSettlingTime(PADPS1_CONNECTION_ABUS, CONNECT_OFF, settlingTime);
//std::cout<<(*rItr)<<" inst="<<inst<<" UTL_ABUS_DISCONNECT_TASK CALBUS_LOCAL_HF rsrcRelId="<<rsrcRelId<<" CA=0x"<<std::hex<<caRelay<<std::dec<<" slotInstances="<<slotInstances<<std::endl;
          break;
        case PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HF:
rbus.tracerMark("  PADPS1_ABUS_CONNECTION_CALBUS_LOCAL_HF");
          // Disconnect for CAL HF. The HSmode and path cache were updated by the disconnect property above.
          caRelay &= ~(chanMask << rsrcRelId);
          WriteRegister(slot, CA_RELAY, caRelay);

          // Accumulate the settling time:
          computeConnectSettlingTime(PADPS1_CONNECTION_ABUS, CONNECT_OFF, settlingTime);
//std::cout<<(*rItr)<<" inst="<<inst<<" UTL_ABUS_DISCONNECT_TASK CALBUS_LOCAL_HF rsrcRelId="<<rsrcRelId<<" CA=0x"<<std::hex<<caRelay<<std::dec<<std::endl;
          break;
        case PADPS1_ABUS_CONNECTION_ABUS_LOCAL:
        case PADPS1_ABUS_CONNECTION_ABUS_REMOTE:
        case PADPS1_ABUS_CONNECTION_ABUS_REMOTE_HIZ:
        case PADPS1_ABUS_CONNECTION_ABUS_VM: {
rbus.tracerMark("  PADPS1_ABUS_CONNECTION_ABUS_*");
          STEPREG abusRelay(GetShadowedRegister(slot, AB_RELAY));
          STEPREG diffRelay(GetShadowedRegister(slot, DIFF_RELAY));
          unsigned offset((rsrcRelId >> 1) << 1);
          abusRelay &= ~((1 << offset) << 1); // open Sense
          abusRelay &= ~(1 << offset); // open Force
          diffRelay |= chanMask << rsrcRelId;
          WriteRegister(slot, AB_RELAY, abusRelay);
          WriteRegister(slot, DIFF_RELAY, diffRelay);
//std::cout<<(*rItr)<<" inst="<<inst<<" UTL_ABUS_DISCONNECT_TASK ABUS_* rsrcRelId="<<rsrcRelId<<" offset="<<offset<<" AB=0x"<<std::hex<<abusRelay<<" DIFF=0x"<<diffRelay<<std::dec<<std::endl;
          break;
        }
        }
      }
rbus.tracerMark("PADPS1_PR_ABUS_CONNECT_SETUP::Write end");
    }
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported ABUS connect task",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }
  if (settlingTime != 0.0)
    delayMgr->QueueSystemDelay(settlingTime);
#ifdef HW_DEBUG
  readHwState(DBG_CONNECT, "ABUS_CONNECT_SETUP::Write:", pins);
  std::cout<<"ABUS_CONNECT_SETUP::Write: end, settlingTime="<<settlingTime<<std::endl;
#endif
}

////////////////////////////////////////////////////////////////////////////////
// begin wait
////////////////////////////////////////////////////////////////////////////////

class PADPS1_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
{
public:
  PADPS1_PR_WAIT_FOR_CHARGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, bool value) :
    UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxRsrcPerBucket, value) {
    }

  void Read(utl_IPinML const &pins, BoolM1D &value) {
    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter vItr(value, pinItr);
    for (pinItr = pins.Begin() ; ! pinItr.End() ; ++pinItr)
      *vItr = false;
  }
};

class PADPS1_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:
  PADPS1_PR_WAIT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, PADPS1_PR_UNSIGNED_PM1D *prAccumMeasureSamples, PADPS1_PR_TIMEOUT *prTimeout) :
    UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxRsrcPerBucket, false),
    prAccumMeasureSamples(prAccumMeasureSamples), prTimeout(prTimeout) {
  }

  void Read(utl_IPinML const &pins, BoolM1D &value) {
    Cosmos::CpuTickTime startRef; // start time reference for all pins
    double const durationMax(prTimeout->GetCache());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    bool const isSim(hwc.isSimMode());

    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter itr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      unsigned const samples(prAccumMeasureSamples->GetCache((*pinItr).GetInstance()));
      Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
      expandGangedRrcs(rsrcGanged);
      bool isTimedout(false);
      // rsrcGanged all all in the same slot thus setbus only once per pin
      Core::Register &reg(hwc.getRegister());
      Core::RegisterBus &rbus(rsrcGanged.getRegisterBus());
      reg.setRegisterBus(rbus);
      // determine isTimedout per user pin index, thus per ganged rsrcs
      for (Core::RsrcItemIter rItr(rsrcGanged); !isTimedout && !rItr.atEnd(); ++rItr) {
        unsigned const func(PAR_FIFO_SAMPLES_1 + rItr->getInstrRelativeId());
        unsigned hwsize((reg.read(func) & PAR_FIFO_SAMPLES_1_COUNT) >> PAR_FIFO_SAMPLES_1_COUNT_OFFSET);
        if (isSim)
          hwsize = samples;
        double duration(Cosmos::CpuTickTime().time(startRef));
        while (hwsize < samples && duration < durationMax) {
          reg.waitForTag(rbus.getTag(PADPS1_USTIMEOUT_LSB));
          hwsize = (reg.read(func) & PAR_FIFO_SAMPLES_1_COUNT) >> PAR_FIFO_SAMPLES_1_COUNT_OFFSET;
          // will not be in here if sim so no need to adjust hwsize
          duration = Cosmos::CpuTickTime().time(startRef);
        }
        // at this time, either hwsize == samples or it timed out
        isTimedout = hwsize < samples;
      }
      *itr = isTimedout;
    }
  }

private:
  PADPS1_PR_UNSIGNED_PM1D *prAccumMeasureSamples;
  PADPS1_PR_TIMEOUT *prTimeout;
};
////////////////////////////////////////////////////////////////////////////////
// end wait
////////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
// begin PinType section
///////////////////////////////////////////////////////////////////////////////
struct PinTypeInfo
{
  utl_IPinML pins;
  int const gangMultiplier;
  double const iccMax;

  PinTypeInfo(utl_IPinML const &pins, int gangMultiplier, double iccMax) :
    pins(pins), gangMultiplier(gangMultiplier), iccMax(iccMax) {
  }
};
typedef std::list<PinTypeInfo> PinTypeInfoList;
namespace {
  PinTypeInfoList pinTypeInfos;
}

class PADPS1_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
{
public:
  PADPS1_PIN_TYPE_INTERPRETER(UTL_DRIVER *driver, int hwType,
                              PADPS1_PR_CONFIG_SETUP *prConfigSetup,
                              PADPS1_PR_FLOAT_PM1D *prCompensationVCLoad) :
    VI_PIN_TYPE_INTERPRETER(driver, hwType),
    prConfigSetup(prConfigSetup), prCompensationVCLoad(prCompensationVCLoad) {
  }

  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  bool SetParallel(utl_IPinML const &pins, int gangMultiplier, double iccMax, double &csMax);

private:
  PADPS1_PR_CONFIG_SETUP *prConfigSetup;
  PADPS1_PR_FLOAT_PM1D *prCompensationVCLoad;
} *prPinType;

void PADPS1_PIN_TYPE_INTERPRETER::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // The base class needs to be called first in order to initialize the constraints tracking infrastructure
  VI_PIN_TYPE_INTERPRETER::Write(pins, value);

  UTLPinTypeStruct const &val(static_cast<UTLPinTypeStruct const &>(value));
  if (val.DoReset) { // cleanup for new configuration
    // ungang all rsrcs; get ready for new PinTypes
    for (Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr)
      WriteRegister(sItr.getSlotId(), ISHARE_INTERNAL, 0x0);
    // TODO any wait required?
    pinTypeInfos.clear();

    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    prConfigSetup->rsrcMasterGangStatic = rMgr.getNullResource();
    prConfigSetup->rsrcMasterGangDynamic = rMgr.getNullResource();
    rsrcMasterGang = rMgr.getNullResource();
    rsrcMasterAll = rMgr.getNullResource();
    rsrcGangAll = rMgr.getNullResource();
    rsrcGangMap.clear();
    for (int multiplier(GANGED_BY_2); multiplier < GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE; multiplier += 2)
      gangInstancesByMultiplier[multiplier].clear();
#ifdef PADPS1_DEBUG_GANG
  std::cout<<"PinTypeInterpreter DoReset "<<(*propMgr->GetCurrentPins())<<std::endl;
#endif
  }
  else {
    UTLPinType pinType(val.PinTypeObjID);
    if (!pinType.Valid())
      return;

    int gangMultiplier((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
    FloatS iccMax(PADPS1_MAX_CURRENT_LO * gangMultiplier);
    if (PINTYPE_VI_PIN == pinType.GetBasicType()) {
      UTLVIPinType pinTypeVi(pinType.GetVIPinType());
      if (pinTypeVi.Valid() && pinTypeVi.CheckControlFlag(UTLVIPinType::AllowGanging)) {
        iccMax = pinTypeVi.GetMaxAbsoluteCurrent();
        if (iccMax != UTL_VOID) // user defined current
          gangMultiplier = static_cast<int>(ceil((fabs(iccMax.GetScalarValue()) - PADPS1_DOUBLE_LSB) / PADPS1_MAX_CURRENT_LO));
      }
    }

    double csMax(0.0);
    if (!SetParallel(pins, gangMultiplier, iccMax, csMax)) {
      pinType.SetResolveError();
#ifdef PADPS1_DEBUG_GANG
std::cout<<"PinTypeInterpreter Fail gangMultiplier="<<gangMultiplier<<' '<<(*propMgr->GetCurrentPins())<<std::endl;
#endif
    }
    else {
    // save the pintype/ganging information to be used 
    // to restore in case of dut power cycle
    pinTypeInfos.push_back(PinTypeInfo(pins, gangMultiplier, iccMax));
    pinType.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, -csMax, csMax); // update pin type constraints
#ifdef PADPS1_DEBUG_GANG
std::cout<<"PinTypeInterpreter Pass gangMultiplier="<<gangMultiplier<<' '<<(*propMgr->GetCurrentPins())<<std::endl;
#endif
    }
  }
}

bool PADPS1_PIN_TYPE_INTERPRETER::SetParallel(utl_IPinML const &pins, int gangMultiplier, double iccMax, double &csMax)
{
  bool isPass(true);
  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int const gangMultiplierDef((isUds) ? 1 : GANGED_BY_2);

  // check for error condition, can't supply requested current
  if (gangMultiplier <= 0 || gangMultiplier > GANGED_RESOURCES_MAX) {
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "PADPS1 requested ganged current out of range",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    "Value", FloatS(iccMax),
                    "Max constraint", FloatS(PADPS1_CONFIGI_MAX),
                    __FILE__, __LINE__);
    isPass = false;
  }

  // adjust multiplier to hw supported ratio
  if      (gangMultiplier > GANGED_BY_6) gangMultiplier = GANGED_BY_8;
  else if (gangMultiplier > GANGED_BY_4) gangMultiplier = GANGED_BY_6;
  else if (gangMultiplier > GANGED_BY_2) gangMultiplier = GANGED_BY_4;
  else if (!isUds) gangMultiplier = GANGED_BY_2;

  Core::SitelessHwResource lrsrcMasterAll(rsrcMasterAll); // local rsrcs, update store rsrcs only after passing validation
  Core::SitelessHwResource lrsrcMasterFail; // local rsrcs, store rsrcs failing validation
  Core::SitelessHwResource lrsrcGangAll(rsrcGangAll); // local rsrcs, update store rsrcs only after passing validation
  utl_IPinMLIter pinItr;
  // validate improper usage
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    int const rsrcRelId(rsrcItemMaster.getInstrRelativeId());
    if (rsrcRelId % gangMultiplier ||
        (GANGED_BY_6 == gangMultiplier && rsrcRelId >= gangMultiplier)) { // not the master channel of the group
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Channel usage error - Channel is not a master channel of ganged group or ganged current request exceeds maximum allowed",
                      *pinItr,
                      "Request Current", FloatS(iccMax),
                      "Max constraint", FloatS(PADPS1_MAX_CURRENT_LO * gangMultiplier),
                      __FILE__, __LINE__);
      isPass = false;
    }
    else if (gangMultiplierDef < gangMultiplier) {
      int const rsrcItemId(rsrcItemMaster.getRsrcNum()); // valid only for master channel
      Cosmos::BitMask gangMask((gangMultiplier == GANGED_BY_8) ? "0-7" :
                               (gangMultiplier == GANGED_BY_6) ? "0-5" :
                               (gangMultiplier == GANGED_BY_4) ? "0-3" : "0-1");
      gangMask.shift(rsrcItemId);
      Core::Resource gangRsrc(prConfigSetup->createGangResourceGroup(rsrcItemMaster.getName(), gangMask, gangMultiplier));
      gangMask.clear();
      if (lrsrcGangAll.hasIntersect(gangRsrc)) {
        // new rsrcs in this call have same gangMultiplier so ok to only check against rsrcMasterGang
        gangRsrc &= rsrcMasterGang; // its' now the gangRsrcMasters
        for (Core::RsrcItemIter rItr(gangRsrc); !rItr.atEnd(); ++rItr)
          if (gangMultiplier != getGangMultiplier(rItr.getResourceItem()))
            gangMask += rItr.getInstrRelativeId() / gangMultiplierDef;
      }
      if (gangMask.any()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Channel usage error - channel(s) already used by another pin with a different ganging",
                        *pinItr,
                        "Channel(s)", StringS(gangMask.str().c_str()),
                        __FILE__, __LINE__);
        isPass = false;
      }
      else
        lrsrcGangAll += gangRsrc;
    }
    if (isPass)
      lrsrcMasterAll += rsrcItemMaster;
    else
      lrsrcMasterFail += rsrcItemMaster;
  }
  rsrcMasterAll += lrsrcMasterAll;
  rsrcGangAll += lrsrcGangAll;
  if (gangMultiplierDef < gangMultiplier)
    // rsrcMasterGangStatic filled in only for gangMultiplier > gangMultiplierDef
    prConfigSetup->rsrcMasterGangStatic += lrsrcGangAll;

  double const ciSinkDef(prConfigSetup->prClampISink->GetInitValue()); // unganged default value
  double const ciSrcDef(prConfigSetup->prClampISrc->GetInitValue()); // unganged default value
  double const irangeDef(prConfigSetup->prMeasureIRange->GetInitValue()); // unganged default value
  double const cLoadDef(prCompensationVCLoad->GetInitValue()); // unganged default value

  // adjust init of gang related caches
  GangRegister gangReg;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
    if (lrsrcMasterFail.hasIntersect(rsrcItemMaster)) // pin fails validation: skip
      continue;

    int const inst((*pinItr).GetInstance());

    prConfigSetup->prConfigI->SetCache(inst, PADPS1_MAX_CURRENT_LO * gangMultiplier); // consider as a range thus not caching user constraints iccMax (<= PADPS1_MAX_CURRENT_LO * gangMultiplier)
    prConfigSetup->prClampISink->SetCache(inst, ciSinkDef * gangMultiplier);
    prConfigSetup->prClampISrc->SetCache(inst, ciSrcDef * gangMultiplier);
    double const irange(irangeDef * gangMultiplier);
    prConfigSetup->prForceIRange->SetCache(inst, irange);
    prConfigSetup->prMeasureIRange->SetCache(inst, irange);
    prCompensationVCLoad->SetCache(inst, cLoadDef * gangMultiplier);

    // fill gang map
    if (1 < gangMultiplier) {
      int const rsrcItemId(rsrcItemMaster.getRsrcNum());
      Cosmos::BitMask gangMask((gangMultiplier == GANGED_BY_8) ? "0-7" :
                               (gangMultiplier == GANGED_BY_6) ? "0-5" :
                               (gangMultiplier == GANGED_BY_4) ? "0-3" : "0-1");
      gangMask.shift(rsrcItemId);
      rsrcGangMap.insert(RsrcGangMap::value_type(rsrcItemId, prConfigSetup->createGangResourceGroup(rsrcItemMaster.getName(), gangMask, gangMultiplier)));
      // no need to check for intersect with rsrcMasterGang, already validated above
      rsrcMasterGang += rsrcItemMaster;

      if (isUds)
        gangMask.shift(inst - rsrcItemId);
      else {
        gangMask.clear();
        gangMask = ((gangMultiplier == GANGED_BY_8) ? "0-3" :
                    (gangMultiplier == GANGED_BY_6) ? "0-2" :
                    (gangMultiplier == GANGED_BY_4) ? "0-1" : "0");
        gangMask.shift(inst);
      }
      gangInstancesByMultiplier[gangMultiplier] |= gangMask;
      gangReg.insert(rsrcItemMaster.getSlotId(), gangMultiplier, rsrcItemMaster.getInstrRelativeId());
    }
  }
  gangReg.write();

  csMax = PADPS1_MAX_CURRENT_LO * gangMultiplier;
#ifdef PADPS1_DEBUG_GANG
  std::cout<<"PinTypeInterpreter gangMultiplier="<<gangMultiplier<<' '<<(*propMgr->GetCurrentPins())<<std::endl;
  std::cout<<"rsrcMasterAll="<<rsrcMasterAll<<std::endl;
  std::cout<<"rsrcMasterGangStatic="<<prConfigSetup->rsrcMasterGangStatic<<std::endl;
  std::cout<<"rsrcMasterGang="<<rsrcMasterGang<<std::endl;
  std::cout<<"rsrcGangAll="<<rsrcGangAll<<std::endl;
  if (rsrcMasterGang.any()) {
    std::cout<<"RsrcGangMap size="<<rsrcGangMap.size()<<std::endl;
    for (RsrcGangMap::const_iterator gtr(rsrcGangMap.begin()), gEnd(rsrcGangMap.end()); gtr != gEnd; ++gtr)
      std::cout<<" ["<<std::setw(5)<<gtr->first<<"]="<<gtr->second<<std::endl;
  }
  for (int multiplier(2); multiplier < GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE; multiplier += 2)
    std::cout<<" gangInstancesByMultiplier["<<multiplier<<"]="<<gangInstancesByMultiplier[multiplier]<<std::endl;
  std::cout<<std::endl;
#endif
  return isPass;
}
////////////////////////////////////////////////////////////////////////////////
// end PinType section
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Miscellaneous properties:
////////////////////////////////////////////////////////////////////////////////
class PADPS1_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
public:
  PADPS1_PR_ALARM_STATUS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
    UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {
  }

  void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
  {
    UTL_VI_READALARM_STRUCT &val(static_cast<UTL_VI_READALARM_STRUCT &>(value));
    //TODO handle val.AlarmsToClear
    val.Alarms = VI_ALARM_NONE;

    int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
    utl_IPinMLIter pinItr;
    utl_IRWIntM1DIter vItr(val.Alarms, pinItr);

    // The method will temporally hold read back values of ALARM and MELTDOWN registers
    // in pairs pair<STEPREG, STEPREG> for each slot referred by pins:
    // map<slot, pair<ALARM, MELTDOWN> >
    map<int, pair<STEPREG, STEPREG> > alarmRegValues;

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int slot = (*pinItr).GetBoardSlot();
      if (alarmRegValues.find(slot) == alarmRegValues.end()) {
        STEPREG boardCsrValue;
        ReadRegister(slot, BOARD_CSR, &boardCsrValue);

        if (boardCsrValue & BOARD_CSR_BOARD_RESET) { // board is not in reset
          if (boardCsrValue & BOARD_CSR_ALARM_CLEAR)
            //clamps alarm flag is set
            ReadRegister(slot, ALARM, &alarmRegValues[slot].first);

          if (boardCsrValue & BOARD_CSR_CLR_TEMP_ERR)
            // temperature alarm flag is set
            ReadRegister(slot, MELTDOWN, &alarmRegValues[slot].second);

          // clear alarms
          if (boardCsrValue & (BOARD_CSR_CLR_TEMP_ERR | BOARD_CSR_ALARM_CLEAR)) {
            WriteRegister(slot, BOARD_CSR, BOARD_CSR_CLR_TEMP_ERR | BOARD_CSR_ALARM_CLEAR | BOARD_CSR_ALARM_EN);
            WriteRegister(slot, BOARD_CSR, BOARD_CSR_ALARM_EN);
          }
        }
      }

      Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
      double const gangMultiplier(getGangMultiplier(rsrcItemMaster));
      Core::Resource rsrcGanged(rsrcItemMaster);
      expandGangedRrcs(rsrcGanged);

      for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr += gangMultiplierDef) {
        int const slot(rItr->getSlotId());
        int const rsrcRelId(rItr->getInstrRelativeId());
        int alarms = 0x0;
        for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
          if ((alarmRegValues[slot].first >> ((rsrcRelId + gdx) * 2 + 0)) & 1)
            alarms |= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP;

          if ((alarmRegValues[slot].first >> ((rsrcRelId + gdx) * 2 + 1)) & 1)
            alarms |= VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP;

          if ((alarmRegValues[slot].second >> (rsrcRelId + gdx)) & 1)
            alarms |= VI_ALARM_TEMP;
        }
        *vItr = alarms;
      }
    }
  }
};

bool PADPS1_PR_RAILSV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const&value) const
{
  UTL_VI_RAILS_SETUP_STRUCT const &val(static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value));
  // Catch calls from unsupported API's
  if (UTL_AUTO_RAILS_TASK == val.Task) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (PADPS1/EnableAutomaticRails)", UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Task", IntS(val.Task),
                    __FILE__, __LINE__);
    return false;
  }
  return true;
}
////////////////////////////////////////////////////////////////////////////////
// end Miscellaneous properties:
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Driver class Methods
////////////////////////////////////////////////////////////////////////////////
namespace {
  // PADPS1 is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class PADPS1Factory : public UTL_DRIVER_MANAGER::PluginFactory<PADPS1_DRIVER> {
  public:
    PADPS1Factory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<PADPS1_DRIVER>(DRIVER_NAME) {
//      propMgr = getPropertyManager();
    }
    ~PADPS1Factory() {}
  };
  PADPS1Factory myFac; // Out load-time instantiator.
}

// Constructor
PADPS1_DRIVER::PADPS1_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // register all supported hardware types
  hwType = RegisterHardwareType(UTL_HWTYPE_PADPS1);
}

PADPS1_DRIVER::~PADPS1_DRIVER()
{
  if (&indexerDef != indexerBoard) {
    delete indexerBoard;
    indexerBoard = &indexerDef;
  }
}

void PADPS1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // Determine tester type.
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("Xseries"))
    return; // no tester type found (when no user_config)

  // BoardIDs is defined in the driver base class.
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_XS_BOARD_NAME_PADPS1);
}

// Driver Initialization
void PADPS1_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // Determine tester type.
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());
  int maxRsrcPerBucket(UTL_PADPS1_MAX_CHANNELS);
  if (isUds)
    maxRsrcPerBucket <<= 1;

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptor
    int const maxRsrcPerChannel((isUds) ? 2 : 1); // apps: VI_[1..4], diag: VI[1..4]_[A,B]
    UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_HWTYPE_PADPS1, MAX_CHANNELS_PER_BOARD_PADPS1, maxRsrcPerChannel, RESOURCE_CHANNEL_OFFSET, EVc_AnalogPin, PINTYPE_VI_PIN));
    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.BoardName    = UTL_XS_BOARD_NAME_PADPS1;
    boardInfo.PartNumber   = "974-1647";
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    rsrc->AddHardwareType(hwType, boardInfo);
    rsrc->SetPrefix("VI");
    if (isUds) {
      std::vector<std::string> suffixes;
      suffixes.push_back("A");
      suffixes.push_back("B");
      rsrc->SetSuffixes(suffixes);
    }
    RegisterResource(rsrc);
#ifdef PADPS1_DEBUG
for (int inst(0); inst < maxRsrcPerBucket; ++inst) {
  int slot, channel;
  char const *name(rsrc->GetResourceNameFromInstance(inst));
  Core::Resource tbRsrc(name);
  if (tbRsrc.empty())
    continue;
  int resi(rsrc->GetResource(inst));
  int resn(rsrc->GetResource(name));
  rsrc->GetSlotAndChannel(resi, slot, channel);
  std::cout<<std::setw(3)<<(inst+1)<<": "<<resi;
  if (resi!=resn)
    std::cout<<'='<<resn;
  std::cout<<std::setw(12)<<name<<" : "<<std::setw(3)<<slot<<'.'<<channel;
  std::cout<<std::setw(5)<<tbRsrc.getSlotId()<<'.'<<tbRsrc.getInstrRelativeId()<<' '<<tbRsrc<<std::endl;
}
#endif
  }

  Core::Resource padps1Rsrcs(UTL_HWTYPE_PADPS1);
  indexerBoard = new PADPS1PinIndexer(padps1Rsrcs.getInstrTypeInfo());

  // Properties that perform a read need the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS until the method can be re-implemented to avoid
  // performing the read so that bus sequences will not be precluded from using the property with PADPS1 resources.
  // Because PADPS1 is an XSeries only instrument (using stepbus), there is no Status Poller (no CPI) and UTL_PROPERTY_THREAD_SAFE cannot be turned on.
  // Thus at this time there is no need to lock all global variables with mutex.

  // local caches
  UTL_PROPERTY_FLOAT_PM1D *prCompensationTime(new UTL_PROPERTY_FLOAT_PM1D(PADPS1_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, CompensationTimes[COMPENSATION_TIME_5KUS].dval));
  PADPS1_PR_UNSIGNED_PM1D *prAccumMeasureSamples(new PADPS1_PR_UNSIGNED_PM1D(PADPS1_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_ACCUM_MEASURE_SAMPLES_MIN, PADPS1_ACCUM_MEASURE_SAMPLES_MAX, PADPS1_ACCUM_MEASURE_SAMPLES_DEF));
  UTL_PROPERTY_FLOAT_PM1D *prLastMIGang(0);
  if (isUds) 
    prLastMIGang = new UTL_PROPERTY_FLOAT_PM1D(PADPS1_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, PADPS1_MEASURE_INVALID_DEF);

  // Config
  PADPS1_PR_FLOAT_PM1D *prConfigV(new PADPS1_PR_FLOAT_PM1D(VI_PR_CONFIG_V, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_MIN_VOLTAGE_HI, PADPS1_MAX_VOLTAGE_HI, PADPS1_MAX_VOLTAGE_LO));
  RegisterProperty(prConfigV);
  // prConfigI is gang aware but is used as cache only. Cache is set by calling SetCache(int instance, gangedvalue), thus it's fine for property isGang to be false.
  PADPS1_PR_FLOAT_PM1D *prConfigI(new PADPS1_PR_FLOAT_PM1D(VI_PR_CONFIG_I, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_CONFIGI_MIN, PADPS1_CONFIGI_MAX, PADPS1_MAX_CURRENT_LO));
  RegisterProperty(prConfigI);
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE>(VI_PR_CONFIG_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE), 0, VI_CONFIG_CONTINUOUS, indexerDef, {VI_CONFIG_CONTINUOUS, VI_CONFIG_PULSED}));
  // PADPS1_PR_CONFIG_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)

  // Connect
  PADPS1_PR_CONNECT_PATH *prConnectPath(new PADPS1_PR_CONNECT_PATH(VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_DISCONNECTED, indexerDef, {VI_DISCONNECTED, VI_TO_DUT}));
  RegisterProperty(prConnectPath);
  PADPS1_PR_CONNECT_MODE *prHSConnectMode(new PADPS1_PR_CONNECT_MODE(VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_MODE_LOCAL, indexerDef, {VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_REMOTE_HIZ, VI_MODE_VM}));
  RegisterProperty(prHSConnectMode);
  PADPS1_PR_CONNECT_MODE *prLSConnectMode(new PADPS1_PR_CONNECT_MODE(VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_MODE_REMOTE, *indexerBoard, {VI_MODE_LOCAL, VI_MODE_REMOTE}));
  RegisterProperty(prLSConnectMode);
  PADPS1_PR_SWITCH_MODE *prSwitchMode(new PADPS1_PR_SWITCH_MODE(VI_PR_SWITCH_MODE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_SWITCH_AUTO, indexerDef, {VI_SWITCH_AUTO, VI_SWITCH_HOT}));
  RegisterProperty(prSwitchMode);
  // PADPS1_PR_GATE_STATE depends on prForceVSetup which is global to avoid circular dependency
  PADPS1_PR_GATE_STATE *prGateState(new PADPS1_PR_GATE_STATE(VI_PR_GATE_STATE, UTL_PROPERTY_WRITE_ONLY, maxRsrcPerBucket, VI_GATE_OFF_LOZ, indexerDef, {VI_GATE_ON, VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ}));
  RegisterProperty(prGateState);

  // Trigger
  PADPS1_PR_CONNECT_STATE *prMeasTrigStateStart(new PADPS1_PR_CONNECT_STATE(VI_PR_MEASURE_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, CONNECT_OFF, indexerDef, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prMeasTrigStateStart);
  PADPS1_PR_CONNECT_STATE *prMeasTrigStateStep(new PADPS1_PR_CONNECT_STATE(VI_PR_MEASURE_TRIGGER_STATUS_STEP, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, CONNECT_OFF, indexerDef, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prMeasTrigStateStep);
  UTL_PROPERTY_STRING_PM1D *prMeasTrigSyncRefStart(new UTL_PROPERTY_STRING_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_START, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, ""));
  RegisterProperty(prMeasTrigSyncRefStart);
  UTL_PROPERTY_STRING_PM1D *prMeasTrigSyncRefStep(new UTL_PROPERTY_STRING_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, ""));
  RegisterProperty(prMeasTrigSyncRefStep);
  PADPS1_PR_INT_PM1D *prMeasTrigSyncLineStart(new PADPS1_PR_INT_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_SYNCLINE_MIN, PADPS1_SYNCLINE_MAX, PADPS1_SYNCLINE_DEF));
  RegisterProperty(prMeasTrigSyncLineStart);
  PADPS1_PR_INT_PM1D *prMeasTrigSyncLineStep(new PADPS1_PR_INT_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP , UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_SYNCLINE_MIN, PADPS1_SYNCLINE_MAX, PADPS1_SYNCLINE_DEF));
  RegisterProperty(prMeasTrigSyncLineStep);
  PADPS1_PR_TRIGGER_CONNECT *prTriggerSetup(new PADPS1_PR_TRIGGER_CONNECT(VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_WRITE_ONLY, prMeasTrigStateStart, prMeasTrigStateStep, prMeasTrigSyncRefStart, prMeasTrigSyncRefStep, prMeasTrigSyncLineStart, prMeasTrigSyncLineStep));
  RegisterProperty(prTriggerSetup);

  // Clamps
  PADPS1_PR_FLOAT_PM1D *prClampISink(new PADPS1_PR_FLOAT_PM1D(VI_PR_ICLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket, PADPS1_CLAMPI_SINK_MIN, PADPS1_CLAMPI_SINK_MAX, PADPS1_CLAMPI_SINK_DEF, true));
  RegisterProperty(prClampISink);
  PADPS1_PR_FLOAT_PM1D *prClampISrc(new PADPS1_PR_FLOAT_PM1D(VI_PR_ICLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket, PADPS1_CLAMPI_SRC_MIN, PADPS1_CLAMPI_SRC_MAX, PADPS1_CLAMPI_SRC_DEF, true));
  RegisterProperty(prClampISrc);
  PADPS1_PR_FLOAT_PM1D *prClampVMin(new PADPS1_PR_FLOAT_PM1D(VI_PR_VCLAMP_MIN, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_CLAMPV_MIN_MIN, PADPS1_CLAMPV_MIN_MAX, PADPS1_CLAMPV_MIN_MIN));
  RegisterProperty(prClampVMin);
  PADPS1_PR_FLOAT_PM1D *prClampVMax(new PADPS1_PR_FLOAT_PM1D(VI_PR_VCLAMP_MAX, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_CLAMPV_MAX_MIN, PADPS1_CLAMPV_MAX_MAX, PADPS1_CLAMPV_MAX_DEF));
  RegisterProperty(prClampVMax);

  // Force
  PADPS1_PR_FORCE_TYPE *prForceType(new PADPS1_PR_FORCE_TYPE(VI_PR_FORCE_TYPE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_FORCE_V, indexerDef, {VI_FORCE_V, VI_FORCE_I}));
  RegisterProperty(prForceType);
  PADPS1_PR_FLOAT_PM1D *prForceV(new PADPS1_PR_FLOAT_PM1D(VI_PR_VFORCE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_MIN_VOLTAGE_HI, PADPS1_MAX_VOLTAGE_HI, PADPS1_DEFAULT_VOLTAGE)); // default to 0V
  RegisterProperty(prForceV);
  PADPS1_PR_FLOAT_PM1D *prForceVRange(new PADPS1_PR_FLOAT_PM1D(VI_PR_VFORCE_RANGE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_MIN_VOLTAGE_HI, PADPS1_MAX_VOLTAGE_HI, PADPS1_MAX_VOLTAGE_LO)); // default to 8V
  RegisterProperty(prForceVRange);
  //TODO correct init and min/max?
  PADPS1_PR_FLOAT_PM1D *prForceI(new PADPS1_PR_FLOAT_PM1D(VI_PR_IFORCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket, -PADPS1_MAX_IRANGE, PADPS1_MAX_IRANGE, PADPS1_MIN_IRANGE, true));
  RegisterProperty(prForceI);
  //TODO correct init and min/max? need to update in pin interpreter?
  PADPS1_PR_FLOAT_PM1D *prForceIRange(new PADPS1_PR_FLOAT_PM1D(VI_PR_IFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket, -PADPS1_MAX_IRANGE, PADPS1_MAX_IRANGE, PADPS1_MAX_IRANGE, true));
  RegisterProperty(prForceIRange);

  // Measure
  RegisterProperty(new PADPS1_PR_MEASURE_METHOD(VI_PR_MEASURE_METHOD, UTL_PROPERTY_CACHE_ONLY, MEASURE_PARALLEL, {MEASURE_PARALLEL, MEASURE_SERIAL}));
  UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, PADPS1_MEASURE_INVALID_DEF));
  RegisterProperty(prMeasureInvalid);

  PADPS1_PR_FLOAT_PM1D *prMeasureVRange(new PADPS1_PR_FLOAT_PM1D(VI_PR_MEASURE_VRANGE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_MIN_VOLTAGE_HI, PADPS1_MAX_VOLTAGE_HI, PADPS1_MAX_VRANGE)); // default to 16V
  RegisterProperty(prMeasureVRange);
  PADPS1_PR_FLOAT_PM1D *prMeasureIRange(new PADPS1_PR_FLOAT_PM1D(VI_PR_MEASURE_IRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket, -PADPS1_MAX_IRANGE, PADPS1_MAX_IRANGE, PADPS1_MAX_IRANGE, true));
  RegisterProperty(prMeasureIRange);
  PADPS1_PR_MEASURE_TYPE *prMeasureType(new PADPS1_PR_MEASURE_TYPE(VI_PR_MEASURE_TYPE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_MEASURE_I, indexerDef, {VI_MEASURE_I, VI_MEASURE_V}));
  RegisterProperty(prMeasureType);
  PADPS1_PR_MEASURE_MODE *prMeasureMode(new PADPS1_PR_MEASURE_MODE(VI_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_MEASURE_AVERAGE, indexerDef, {VI_MEASURE_SAMPLES, VI_MEASURE_AVERAGE}));
  RegisterProperty(prMeasureMode);
  RegisterProperty(new UTL_PROPERTY_UNSIGNED_PM1D(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, PADPS1_MEASURE_AVGCOUNT_DEF));
  PADPS1_PR_UNSIGNED_PM1D *prMeasureSamples(new PADPS1_PR_UNSIGNED_PM1D(VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_MEASURE_SAMPLES_MIN, PADPS1_MEASURE_SAMPLES_MAX, PADPS1_MEASURE_SAMPLES_DEF));
  RegisterProperty(prMeasureSamples);
  PADPS1_PR_FLOAT_PM1D *prMeasureSamplePeriod(new PADPS1_PR_FLOAT_PM1D(VI_PR_MEASURE_DELAY, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_MEASURE_SAMPLE_PERIOD_MIN, PADPS1_MEASURE_SAMPLE_PERIOD_MAX, PADPS1_MEASURE_SAMPLE_PERIOD_DEF));
  RegisterProperty(prMeasureSamplePeriod);
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>(VI_PR_MEASURE_FILTER_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, VI_FILTER_BYPASS, indexerDef, {VI_FILTER_BYPASS, VI_FILTER_LOW_PASS}));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_MEASURE_FILTER_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, PADPS1_MEASURE_FILTER_FREQ_DEF));
  UTL_PROPERTY_DESCRIPTION usageFlags(static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE));
  RegisterProperty(new PADPS1_PR_READ_MEASURE_COUNT(VI_PR_READ_MEASURE_COUNT, usageFlags, 0));
  // PADPS1_PR_MEASURE_SETUP, PADPS1_PR_READ_MEASURE_[AVERAGE/SAMPLES] registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)

  // Ripple - none

  // Ammeter & Load Compensation
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>(VI_PR_COMPENSATIONV_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, VI_COMP_MIN_OVERSHOOT, indexerDef, {VI_COMP_MIN_RISE_TIME, VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT}));
  // prCompensationVCLoad is gang aware but is used as cache only. Cache is set by calling SetCache(int instance, gangedvalue), thus it's fine for property isGang to be false.
  PADPS1_PR_FLOAT_PM1D *prCompensationVCLoad(new PADPS1_PR_FLOAT_PM1D(VI_PR_COMPENSATIONV_CLOAD, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_COMP_MIN, PADPS1_COMP_MAX, PADPS1_COMP_DEF));
  RegisterProperty(prCompensationVCLoad);
  RegisterProperty(new PADPS1_PR_FLOAT_PM1D(VI_PR_BANDWIDTH_T1, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, PADPS1_COMP_MIN, PADPS1_COMP_MAX, PADPS1_COMP_DEF));
  PADPS1_PR_FLOAT_PM1D *prBandwidthT2(new PADPS1_PR_FLOAT_PM1D(VI_PR_BANDWIDTH_T2, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_COMP_MIN, PADPS1_COMP_MAX, PADPS1_COMP_DEF));
  RegisterProperty(prBandwidthT2);
  PADPS1_PR_FLOAT_PM1D *prBandwidthG(new PADPS1_PR_FLOAT_PM1D(VI_PR_BANDWIDTH_GAIN, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_COMP_MIN, PADPS1_COMP_MAX, PADPS1_COMP_DEF));
  RegisterProperty(prBandwidthG);
  PADPS1_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup(new PADPS1_PR_BANDWIDTH_FACTORS_SETUP(VI_PR_BANDWIDTH_FACTORS_SETUP, UTL_PROPERTY_WRITE_ONLY, prBandwidthT2, prBandwidthG, prCompensationTime));
  RegisterProperty(prBandwidthFactorsSetup);
  PADPS1_PR_BANDWIDTHV_SETUP *prBandwidthVSetup(new PADPS1_PR_BANDWIDTHV_SETUP(VI_PR_BANDWIDTHV_SETUP, UTL_PROPERTY_WRITE_ONLY, prCompensationVCLoad, prBandwidthFactorsSetup, prForceType, prMeasureIRange));
  RegisterProperty(prBandwidthVSetup);
  PADPS1_PR_DEFAULT_BANDWIDTH* prDefaultBandwidth = new PADPS1_PR_DEFAULT_BANDWIDTH(VI_PR_DEFAULT_BANDWIDTH, UTL_PROPERTY_WITHOUT_VALIDATE, prCompensationVCLoad, prBandwidthFactorsSetup, prForceType);
  RegisterProperty(prDefaultBandwidth);

  // Waveform - none
  // Transient Detect - none

  // Miscellaneous
  // intentionally noop Write() to prevent the user from updating the cache
  PADPS1_PR_ACCURACY *prAccuracy(new PADPS1_PR_ACCURACY(VI_PR_ACCURACY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, VI_ACCURACY_HIGH, indexerDef, {VI_ACCURACY_HIGH, VI_ACCURACY_LOW}));
  RegisterProperty(prAccuracy);
  PADPS1_PR_FLOAT_PM1D *prVrailMin(new PADPS1_PR_FLOAT_PM1D(VI_PR_VRAIL_MIN, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_RAILV_MIN_LO, PADPS1_RAILV_MIN_HI, PADPS1_RAILV_MIN_LO));
  RegisterProperty(prVrailMin);
  PADPS1_PR_FLOAT_PM1D *prVrailMax(new PADPS1_PR_FLOAT_PM1D(VI_PR_VRAIL_MAX, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PADPS1_RAILV_MAX_LO, PADPS1_RAILV_MAX_HI, PADPS1_RAILV_MAX_LO));
  RegisterProperty(prVrailMax);
  RegisterProperty(new PADPS1_PR_RAILSV_SETUP(VI_PR_RAILSV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new PADPS1_PR_ALARM_STATUS(VI_PR_ALARM_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_DUTY_CYCLE_CREDIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), 0, 1.0));
  PADPS1_PR_TIMEOUT *prTimeout(new PADPS1_PR_TIMEOUT(VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY, PADPS1_TIMEOUT_MIN, PADPS1_TIMEOUT_MAX, PADPS1_TIMEOUT_DEF));
  RegisterProperty(prTimeout);
  RegisterProperty(new PADPS1_PR_WAIT(VI_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxRsrcPerBucket, prAccumMeasureSamples, prTimeout));
  RegisterProperty(new PADPS1_PR_WAIT_FOR_CHARGE(VI_PR_WAIT_FOR_CHARGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, false));

  // PADPS1_PR_CONNECT_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  PADPS1_PR_CONNECT_SETUP *prConnectSetup(new PADPS1_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY, prConnectPath, prHSConnectMode, prLSConnectMode, prGateState, prSwitchMode));
  RegisterProperty(prConnectSetup);
  RegisterProperty(new PADPS1_PR_ABUS_CONNECT_QUERY(VI_PR_ABUS_CONNECT_QUERY, UTL_PROPERTY_READ_ONLY));
  PADPS1_PR_ABUS_CONNECT_SETUP *prAbusConnectSetup(new PADPS1_PR_ABUS_CONNECT_SETUP(VI_PR_ABUS_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), prConnectSetup));
  RegisterProperty(prAbusConnectSetup);

  // PADPS1_PR_CONFIG_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  PADPS1_PR_CONFIG_SETUP *prConfigSetup(new PADPS1_PR_CONFIG_SETUP(VI_PR_CONFIG_SETUP, UTL_PROPERTY_WRITE_ONLY, prConfigV, prConfigI, prConnectPath, prGateState, prClampISink, prClampISrc, prForceI, prForceIRange, prMeasureIRange, prVrailMin, prVrailMax));
  RegisterProperty(prConfigSetup);

  // PADPS1_PR_MEASURE_SETUP, PADPS1_PR_READ_MEASURE_[AVERAGE/SAMPLES] registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  PADPS1_PR_MEASURE_SETUP *prMeasureSetup(new PADPS1_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY, prMeasureType, prMeasureMode, prMeasureVRange, prMeasureIRange, prForceIRange, prMeasureSamplePeriod, prMeasureSamples, prTriggerSetup, prBandwidthVSetup, prAccumMeasureSamples));
  RegisterProperty(prMeasureSetup);

  PADPS1_PR_MEASURE_CLEAR *prMeasureClear(new PADPS1_PR_MEASURE_CLEAR(VI_PR_MEASURE_CLEAR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE), prAccumMeasureSamples));
  RegisterProperty(prMeasureClear);

  // PADPS1_PR_FORCE[V/I]_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  // prForceVSetup, prForceISetup must be global because of circular dependency with prGateState
  prForceVSetup = new PADPS1_PR_FORCEV_SETUP(VI_PR_FORCEV_SETUP, UTL_PROPERTY_WRITE_ONLY, prForceType, prForceV, prForceVRange, prClampISink, prClampISrc, prGateState, prMeasureIRange, prBandwidthFactorsSetup, prVrailMax, prVrailMin);
  RegisterProperty(prForceVSetup);
  prForceISetup = new PADPS1_PR_FORCEI_SETUP(VI_PR_FORCEI_SETUP, UTL_PROPERTY_WRITE_ONLY, prForceType, prForceI, prForceIRange, prClampVMin, prClampVMax, prVrailMax, prVrailMin, prBandwidthFactorsSetup, prMeasureSetup);
  RegisterProperty(prForceISetup);

  RegisterProperty(new PADPS1_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), prMeasureSetup, prMeasureInvalid, prLastMIGang));
  RegisterProperty(new PADPS1_PR_READ_MEASURE_AVERAGE(VI_PR_READ_MEASURE_AVERAGE, usageFlags, 0, prMeasureSetup, prMeasureInvalid, prTimeout, prLastMIGang));
  RegisterProperty(new PADPS1_PR_READ_MEASURE_SAMPLES(VI_PR_READ_MEASURE_SAMPLES, usageFlags, prMeasureSetup, prMeasureInvalid, prTimeout));

  // Initialize
  RegisterProperty(new PADPS1_PR_INITIALIZE(VI_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), prConfigSetup, prConnectSetup, prAbusConnectSetup, prForceVSetup, prForceISetup, prMeasureSetup, prCompensationVCLoad, prAccuracy, prVrailMax, prMeasureInvalid, prMeasureClear, prDefaultBandwidth, prTimeout));

  // Levels object and pin type support
  RegisterProperty(new VI_LEVELS_INTERPRETER(this, hwType));
  RegisterProperty(prPinType = new PADPS1_PIN_TYPE_INTERPRETER(this, hwType, prConfigSetup, prCompensationVCLoad));
  RegisterProperty(new VI_MCL_EXECUTIVE(this, hwType));

  // DCV properties. Register at the end since it may depend on apps properties
  if (isUds) {
    RegisterProperty((new PADPS1_PR_MEASURE_SETUP_DIAG(VI_PR_MEASURE_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY, prMeasureType, prMeasureMode, prMeasureVRange, prMeasureIRange, prForceIRange, prMeasureSamplePeriod, prMeasureSamples, prTriggerSetup, prBandwidthVSetup, prAccumMeasureSamples)));
    RegisterProperty(new PADPS1_PR_READ_MEASURE_GANGED_DIAG(VI_PR_READ_MEASURE_GANGED_DIAG, usageFlags, prLastMIGang, prMeasureInvalid));
  }

  propMgr = GetPropertyManager();
  delayMgr = GetDelayManager();

  // Register the GDT:
  RegisterGDTInstrument (new PADPS1_GDT_Instrument(hwType));
}

void PADPS1_DRIVER::InitializeEntirePropertyCache()
{
  for (short idx(GetPropertiesNum()); --idx >= 0; )
    if (GetProperty(idx))
      GetProperty(idx)->InitializeCache();
}

// Events processing:
void PADPS1_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    // hw already inited with config fullreset
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    InitializeEntirePropertyCache();
#if 0
    hcovi->AllBoardInit();
#endif
    break;
  case UTL_DRIVER_EVENT_POWER_CYCLED:
    InitializeEntirePropertyCache();
#if 0
    hcovi->AllBoardInit();
#endif

    // after initializing, restore ganging/pintype setup
    for (PinTypeInfoList::const_iterator ptr(pinTypeInfos.begin()), pEnd(pinTypeInfos.end()); ptr!= pEnd; ++ptr) {
      double csMax(0.0);
      prPinType->SetParallel(ptr->pins, ptr->gangMultiplier, ptr->iccMax, csMax);
    }
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    // after this event, PackageTool invokes PADPS1_PIN_TYPE_INTERPRETER::Write() with DoReset set
    // which forces resetting/clearing the ganged channel info
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: { // = EOT
#ifdef HW_DEBUG
    std::cout<<"\nPADPS1_DRIVER::ProcessEvent::UTL_DRIVER_EVENT_END_OF_TEST"<<std::endl;
#endif
    PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
    if (allPins.Valid()) {
      Cosmos::BitMask loadedSites;
      for (UTL::SiteIter siteIter = UTL::LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
        // Unison SITE is a one based enum (SITE_1 == 1, SITE_2 == 2, etc),
        // SPR167020: Testerbus site is one based bitmask
        loadedSites += (*siteIter);
      }
      Core::SiteHelper siteHelper;
      siteHelper.changeSites(loadedSites);
      utl_IPinML iPins(UTL_GetInternalPinML(allPins));
      iPins.SetFilter(GetHardwareType());
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
      // TODO need init hw here?

      // The idriver is called with no discernible resources, so operate on all known PADPS1 resources from testerbus area
      Core::TesterBus::ErrorStatus estat;
      for (Core::InstrItemRsrcIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
        Core::Instrument &instr(itr.getInstrument());
        Core::HWContext::ResourcePusher push(hwc, *itr);
        instr.fastReset(hwc);
        instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
      }
      // Temp. code, till checkAndClearStatus() is called from system driver
      // Build the error message for reporting ErrorStatus
      bool hasError = false;
      std::ostringstream ostr;
      for (Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
        for (Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
          hasError = true;
          if (sitr->first < 0) ostr <<" System: 0x";
          else ostr <<" Slot[" << sitr->first << "]: 0x";
          ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
        }
      }
      if (hasError) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, ostr.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }
    }
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: {
#ifdef HW_DEBUG
    std::cout<<"\nPADPS1_DRIVER::ProcessEvent::UTL_DRIVER_EVENT_PROGRAM_POST_LOAD"<<std::endl;
#endif
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    bool const isSim(hwc.isSimMode());
    if (isSim) {
      int const gangMultiplierDef((UTL_DRIVER_MANAGER::IsUDSProgram()) ? 1 : GANGED_BY_2);
      PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
      if (allPins.Valid()) {
        Cosmos::BitMask loadedSites;
        for (UTL::SiteIter siteIter = UTL::LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
          // Unison SITE is a one based enum (SITE_1 == 1, SITE_2 == 2, etc),
          // SPR167020: Testerbus site is one based bitmask
          loadedSites += (*siteIter);
        }
        Core::SiteHelper siteHelper;
        siteHelper.changeSites(loadedSites);
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.SetFilter(GetHardwareType());
        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
          int inst((*pinItr).GetInstance());
          Core::ResourceItem const &rsrcItemMaster(pinItr->GetTesterBusResourceItem());
          Core::Resource rsrcGanged(rsrcItemMaster);
          expandGangedRrcs(rsrcGanged);
          for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); rItr+=gangMultiplierDef, ++inst) {
            Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
            int const slot(rsrcItem.getSlotId());
            int const rsrcRelId(rsrcItem.getInstrRelativeId());
#ifdef HW_DEBUG
            STEPREG idpromReg(0);
            ReadRegister(slot, IDPROM, &idpromReg);
            std::cout<<"    slot="<<slot<<" IdpromRev="<<((idpromReg&IDPROM_FPGA_REV)>>IDPROM_FPGA_REV_OFFSET)<<std::endl;
            double const cisink(PADPS1_CLAMPI_SINK_DEF);
            double const cisrc(PADPS1_CLAMPI_SRC_DEF);
            unsigned icisinkData(convertDouble2Int(-cisink, CI_LSB) & CLAMPDAC_1_4_DATA);
            unsigned icisrcData(convertDouble2Int(cisrc, CI_LSB) & CLAMPDAC_1_4_DATA);
#endif
            for (int gdx(0); gdx < gangMultiplierDef; ++gdx) {
#ifdef HW_DEBUG
              unsigned rdx(rsrcRelId + gdx);
              unsigned icisink((((((rdx << 1) + 0) % MAX_RESOURCES_PER_BOARD_PADPS1) << CLAMPDAC_1_4_REG_SEL_OFFSET) & CLAMPDAC_1_4_REG_SEL) | icisinkData);
              unsigned icisrc ((((((rdx << 1) + 1) % MAX_RESOURCES_PER_BOARD_PADPS1) << CLAMPDAC_1_4_REG_SEL_OFFSET) & CLAMPDAC_1_4_REG_SEL) | icisrcData);
              negClampDacs[slot][rdx] = icisink;
              std::cout << "    cisink=" << cisink << std::hex << ", icisink=0x" << icisink << ", negClampDacs[" << slot << "][" << rdx << "]=0x" << negClampDacs[slot][rdx] << std::dec << std::endl;
              posClampDacs[slot][rdx] = icisrc;
              std::cout << "    cisrc=" << cisrc << std::hex << ", icisrc=0x" << icisrc << ", posClampDacs[" << slot << "][" << rdx << "]=0x" << posClampDacs[slot][rdx] << std::dec << std::endl;
#endif
              fifoMtagRegs[slot][rsrcRelId + gdx].push(0x5 << PAR_CSR_1_MRANGE_OFFSET); // 1A default measure irange
            }  // for gdx
          }  // for rItr
        }  // for pinItr 
      }  // if (allPins.Valid())
    }  // if isSim
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_START:
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  default:
    break;
  }
}

// GDT Initialize
void PADPS1_GDT_Instrument::InitializeSpecific(void)
{
  RegisterPanel(DRIVER_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_PADPS1_Link", "padps1.xml", UTL_HWTYPE_PADPS1, GetHardwareType()));

  // Load force type enum
  LoadEnum(VI_GDT_PR_FORCE_TYPE, 0, "VI_FORCE_V", VI_FORCE_V);
  LoadEnum(VI_GDT_PR_FORCE_TYPE, 1, "VI_FORCE_I", VI_FORCE_I);

  // Load connect path enum
  LoadEnum(VI_GDT_PR_CONNECT_PATH, 0, "VI_TO_DUT",       VI_TO_DUT);  
  LoadEnum(VI_GDT_PR_CONNECT_PATH, 1, "VI_TO_ABUS",      VI_TO_ABUS);
  LoadEnum(VI_GDT_PR_CONNECT_PATH, 2, "VI_DISCONNECTED", UTL::VI_DISCONNECTED);

  // Load  connect mode HS enum
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL",      VI_MODE_LOCAL);
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE",     VI_MODE_REMOTE);
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 2, "VI_MODE_REMOTE_HIZ", VI_MODE_REMOTE_HIZ);
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 3, "VI_MODE_VM",         VI_MODE_VM);

  // Load connect LS mode enums
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL",  VI_MODE_LOCAL);
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE);

  // Load gate state enum
  LoadEnum(VI_GDT_PR_GATE_STATE, 0, "VI_GATE_ON",      VI_GATE_ON);
  LoadEnum(VI_GDT_PR_GATE_STATE, 1, "VI_GATE_OFF_LOZ", VI_GATE_OFF_LOZ);  
  LoadEnum(VI_GDT_PR_GATE_STATE, 2, "VI_GATE_OFF_HIZ", VI_GATE_OFF_HIZ);

  //  Load switch mode enum
  LoadEnum(VI_GDT_PR_SWITCH_MODE, 0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO);
  LoadEnum(VI_GDT_PR_SWITCH_MODE, 1, "VI_SWITCH_HOT",  VI_SWITCH_HOT);

  // Load measure types
  LoadEnum(VI_GDT_PR_MEASURE_TYPE, 0, "VI_MEASURE_UNDEFINED", VI_MEASURE_UNDEFINED);
  LoadEnum(VI_GDT_PR_MEASURE_TYPE, 1, "VI_MEASURE_V",         VI_MEASURE_V);
  LoadEnum(VI_GDT_PR_MEASURE_TYPE, 2, "VI_MEASURE_I",         VI_MEASURE_I);

  // Load measure method enum
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 0, "MEASURE_PARALLEL", MEASURE_PARALLEL);
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 1, "MEASURE_SERIAL",   MEASURE_SERIAL);

  // Load filter type enum
  LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 0, "VI_FILTER_BYPASS", VI_FILTER_BYPASS);

  // Load compensation type enum
  LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 0, "VI_COMP_MIN_SETTLING_TIME", VI_COMP_MIN_SETTLING_TIME);
  LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 1, "VI_COMP_MIN_OVERSHOOT",     VI_COMP_MIN_OVERSHOOT);
}
