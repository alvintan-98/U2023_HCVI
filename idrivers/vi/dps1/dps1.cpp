/*************************************************************************\
* (c) Copyright 2015-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* DPS1x VI Physical driver                                                *
\*************************************************************************/

#include "dps1.h"
#include <cmath>
#include <map>
#include "utl_PinML.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "config/phx_dps1/DPS1CalData.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"
#include "target_name.h" // for BUILD_ID
#include "dev/UTLDriverSupport.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLViDiagSupport.h"
#include "dps1_vi_gdt.h"

//#define DPS1_DEBUG
//#define DPS1_DEBUG_ALARMS
//#define DPS1_DEBUG_CAPTURE
//#define DPS1_DEBUG_DAC_V_COR
//#define DPS1_DEBUG_POWER
//#define DPS1_DEBUG_POWER_FAULT
//#define DPS1_DEBUG_START_MEAS_DELAY
//#define DPS1_DEBUG_TIME

#if defined(DPS1_DEBUG) || defined(DPS1_DEBUG_CAPTURE)
#include <iomanip>
#endif

#if defined(DPS1_DEBUG_TIME)
#include "cosmlib/numeric/EngValue.h"
#endif

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;

namespace {
#define DEBUG_FLAG false
//#define USE_DPS16_ISINK_DISABLE
#define DPS1_USE_XDB_POWER_FACTORS

  UTL_PROPERTY_MANAGER *propMgr(NULL);
  UTL_DELAY_MANAGER *delayMgr(UTL_DELAY_MANAGER::GetDelayManager());

  int GetExtraMeasConfigDelayInMicroSec(unsigned index) {
    if ((index == DPS1::RANGEI_20uA) || (index == DPS1::RANGEI_20mA)) {
      // post delay to register write of MEAS_CONFIG for stable measurement
      // apply this delay unconditionally
      // 135us (FW) + 453us (measured extra delay for MIRange=20uA, forceV=0.05V) * 1.1 (10% tolerance) = 633.3us
      return 633;
    } else if (index == DPS1::RANGEI_200uA) {
      // post delay to register write of MEAS_CONFIG for stable measurement
      // apply this delay unconditionally
      // 135us (FW) + 164us (measured extra delay for MIRange=200uA, experimental results with 10 loops) * 1.1 (10% tolerance) = 315.4us
      return 315;
    }
    return 0;
  }

  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  // post settling addition delay and timeout with the register status poller
  void appendBusyStatus(
    Core::Register &reg,
    const std::string &statItem,
    Core::HwStatus::Condition status,
    int timeout,   // in case hardware is stuck
    int usDelay = 0) // additional delay if needed, default to 0us
  {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HwStatus::TagPtr settlingTag(reg.getTag(usDelay));
    if (!Core::TesterBusIf().isSimMode()) {
      settlingTag->append(Core::HwStatus::Event(reg.getStatusItem(statItem), status), timeout);
    }
    hwc.usDelay() |= settlingTag.get(); // add the register bit to the HwContext::usDelay but don't wait here
  }

  int const RESOURCE_CHANNEL_OFFSET(1);
  int const DPS1_VALUE_FROM_VI_GENERIC_CALL(1);
  int const DPS1_ALL_MEAS_PROPERTIES(2);
  int const DPS1_PD_RST_DELAY(5000);  // amount of time to allow after performing a reset of the power fault detection circuitry (5ms)
  double const PI(4.0 * atan(1.0));
  double const DPS1_DOUBLE_LSB(1e-12); // tolerance for double value (16 digits)
  // Define timeout values for the various items in terms of the max expected H/W time to do the action
  //  + a guardband amount of time to avoid false positive timeout errors
  int const DPS1_POWER_CALC_TIME(static_cast<int>(ceil((20.0 / 50.0e6) * 1e6)));  // rounded up value to 1uS
  int const usTimeoutMaxCBitSWBusy(22);  // 22us
  int const usTimeoutMaxMeasTypeBusy(20);  // 20us
  int const usTimeoutMaxMeasFiltCfgBusy(100); // slowest frequency Filter settling time
  // Meas Config Busy depends on power calculation/validity determination time + time to serialize data to the channels + overhead + settling time
  int const usTimeoutMaxMeasCfgBusy(DPS1_POWER_CALC_TIME + (5 * MAX_RESOURCES_PER_BOARD_DPS1) + 3 + 148); // 148.0 = slowest ADC Filter time (10 tau) + (worst case of CBIT Switch Busy, ADC Meas Type Busy, ADC MIRange Busy) + guardband(10% of 135us)
  int const DPS1_ADC_IO_TIME((1.0 * MAX_RESOURCES_PER_BOARD_DPS1) + usTimeoutMaxMeasCfgBusy + 4);  // time for an input range change to show up on the output = (1us MUX switching time per ch) + settling time + (4us ADC sample time)
  double const DPS1_VDAC_NUM_CODES(65536.0);
  int const DPS1_DAC_CAL_CORRECT_TIME(static_cast<int>(ceil((20.0 / 50.0e6) * 1e6)));  // rounded up value to 1uS (per step loop)
  int const DPS1_DAC_UPDATE_TIME(static_cast<int>(ceil(((20.0 / 50.0e6) + (20.0 / 50.0e6) + (36.0 / 12.5e6)) * 1e6)));  // Power Calculation (~20 cycles @ 50MHz) + Cal Correct Time (~20 cycles @ 50MHz) + Send Data to DAC Time (36 cycles @ 12.5MHz) converted to microseconds
  int const DPS1_DAC_SLEW_RATE(20);  // 20uS per stepping of DAC output by the F/W
  int const DPS1_DAC_CODES_PER_STEP(DAC_V_SLEW_VAL_RESET);  // For the 6V force voltage range
  int const DPS1_SEND_DAC_DATA_MAX_TIME(static_cast<int>(ceil(((4.0 + (4.0 + 16.0 + 12.0)) / 12.5e6) * 1e6)) + DPS1_DAC_SLEW_RATE);  // ~4 clocks of overhead + (4 bits addr + 16 bits data + 12 bits pad) @ 12.5MHz in microseconds
  int const DPS1_SLEW_RATE_MAX_DURATION(static_cast<int>(ceil(DPS1_VDAC_NUM_CODES / DPS1_DAC_CODES_PER_STEP) * DPS1_SEND_DAC_DATA_MAX_TIME));
  int const DPS1_DAC_SETTLE_TIME(8);  // AD5065 Output Voltage Settling Time Spec (max = 8us)
  int const usTimeoutMaxPowerCalcBusy(static_cast<int>(ceil(((20.0 * 5 * MAX_RESOURCES_PER_BOARD_DPS1) / 50.0e6) * 1e6))); // (~20 cycles @ 50MHz) + guardband(recalc time for all 5 factors for all channels)
  int const usTimeoutMaxIDacBusy(static_cast<int>(ceil((usTimeoutMaxPowerCalcBusy + DPS1_DAC_CAL_CORRECT_TIME + DPS1_SEND_DAC_DATA_MAX_TIME + DPS1_DAC_SETTLE_TIME) * 1.5)));
  int const usTimeoutMaxVDacBusy(usTimeoutMaxIDacBusy + static_cast<int>(ceil(DPS1_SLEW_RATE_MAX_DURATION * 1.5)));
  int const usTimeoutMaxAdcBusy(SAMP_INT_VAL * (SAMP_SIZE_VAL+1) * (AVG_SIZE_VAL+1)); // For CPU/Start Trigger operation: (DPS1_MEASURE_SAMPLE_PERIOD_MAX * DPS1_MEASURE_SAMPLES_MAX * DPS1_MEASURE_AVGCOUNT_MAX)
  int const usTimeoutMaxAdcIRngBusy(static_cast<int>(ceil((usTimeoutMaxPowerCalcBusy + DPS1_ADC_IO_TIME) * 1.5)));
  int const usTimeoutMaxKDacBusy(7 * MAX_RESOURCES_PER_BOARD_DPS1); // (5us per SPI transaction includes overhead and DAC settlng time) + guardband(time for KDAC change for all channels)
  int const usTimeoutMaxGangCfgBusy(static_cast<int>(ceil((500 + 200) * 1.5))); // AQY221N2SX T_on(max=500us), T_off(max=200us); guardband(50%)
  int const usTimeoutMaxOutConBusy(2 * MAX_RESOURCES_PER_BOARD_DPS1); // (2us = single channel PowerCalcBusy + MAX4533C T_on(max=1000ns)) + guardband(time for serially changing all channels)

  // Pin/Cache indexer for the DiamondX DPS1 instrument.
  // The default UTL_Resource has 16 instances per board
  // but some cache are really per board
  // This object handles this mapping. 
  class DPS1PinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
  public:
    DPS1PinIndexer(Core::InstrumentTypeInfo const &tInfo, int itemsPerInstr = 1): typeInfo(tInfo), itemsPerInstr(itemsPerInstr) {}
    ~DPS1PinIndexer() {}

    virtual int GetPinInstance(utl_PinSRec const &pinSRec) const {
//std::cout<<"DPS1PinIndexer"<<itemsPerInstr<<"::GetPinInstance "<<(pinSRec.GetTesterBusResourceItem().getInstrInfo().getInstanceIndex() * itemsPerInstr)<< " vs "<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetPinInstance(pinSRec)<<std::endl;
      return pinSRec.GetTesterBusResourceItem().getInstrInfo().getInstanceIndex() * itemsPerInstr;
    }

    int GetNumInstances(int numInstances) const {
//std::cout<<"DPS1PinIndexer"<<itemsPerInstr<<"::GetNumInstances("<<numInstances<<") "<<(typeInfo.getInstrumentList().size() * itemsPerInstr)<< " vs "<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetNumInstances(numInstances)<<std::endl;
      return typeInfo.getInstrumentList().size() * itemsPerInstr; // Num Cache items is NumBoards * itemsPerInstr.
    }

  private:
    Core::InstrumentTypeInfo const &typeInfo;
    int itemsPerInstr;

    DPS1PinIndexer(DPS1PinIndexer const &) = delete;
    DPS1PinIndexer &operator=(DPS1PinIndexer const &) = delete;
  };
  // returns a per-pin indexer
  UTL_PROPERTY_PINBASE_INDEXER const &indexerDef(UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
  // a per-board indexer
  UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard(&indexerDef);

  class TerminateMeasure: public Phoenix::CpiStatusCleaner {
  public:
    TerminateMeasure() : Phoenix::CpiStatusCleaner() {}
    virtual ~TerminateMeasure() {}

    void clean(Core::Register &reg, std::string const &name) {
      if ( (std::string::npos != name.find("MEAS_BUSY")) || (std::string::npos != name.find("MEAS_ARMED")) ) {
        reg.write(MEAS_CSR, MEAS_CSR_ABORT | MEAS_CSR_HWTRIG_EN_WE); // Abort the current measurement and disable receiving further H/W triggers
        // TODO - As per FPGA FS, determine where to put the wait up to 1280nS for this abort to complete.
      }
    }

    private:
      TerminateMeasure(TerminateMeasure const &) = delete;
      TerminateMeasure &operator=(TerminateMeasure const &) = delete;
  };

  struct LsbValue {
    double const coeff[Core::InstrCal::COEFF_GO_MAX]; // int 2 double conversion coeffs: [0]=Offset, [1]=Gain
    double const resistor;
  };

  struct RangeValue {
    int const index; // index
    double const dval; // double value
    unsigned const ival; // register value
    LsbValue const lsb;
  };
  double const ResistorDef(1.0);

  RangeValue const rangeValuesCI {DPS1::RANGEI_8A, 8.0, 0, {{0.0, 122.0722e-6}, ResistorDef}}; // index, dval & ival unused

  RangeValue const rangeValuesFV[DPS1::RANGEFV_MAX] {
    {DPS1::RANGEFV_1_5V, 1.5, 0x1, {{0.0, (93.0e-6 / 4.0)}, ResistorDef}},
    {DPS1::RANGEFV_6V,   6.0, MEAS_CONFIG_MEAS_VRNG_RESET, {{0.0, 93.0e-6}, ResistorDef}}
  };

  // extracted from DPS16 (same circuitry)
  // the bit weight of the ADC is delta v / (2 ^ numberOfBits)
  // in our case delta v = (12.5 - -2.5).
  // NumberOfBits is the number of bits the ADC has. in this case 16 bits.
  double const AdcVMin(-2.5);
  double const AdcIGain(19.769); // Igain as it flows to the ADC
  double const AdcVGain((12.5 - AdcVMin) / 65536.0);

  RangeValue const rangeValuesMV[DPS1::RANGEMV_MAX] {
    {DPS1::RANGEMV_4V, 4.0, MEAS_CONFIG_MEAS_VRNG_RESET, {{AdcVMin / 2.0, AdcVGain / 2.0}, ResistorDef}},
    {DPS1::RANGEMV_8V, 8.0, 0x1, {{AdcVMin, AdcVGain}, ResistorDef}}
  };
  RangeValue const rangeValuesMI[DPS1::RANGEI_MAX] {
    {DPS1::RANGEI_20uA,   20e-6, 0x6, {{AdcVMin, AdcVGain}, AdcIGain * 10000.0}},
    {DPS1::RANGEI_200uA, 200e-6, 0x5, {{AdcVMin, AdcVGain}, AdcIGain * 1000.0}},
    {DPS1::RANGEI_2mA,     2e-3, 0x4, {{AdcVMin, AdcVGain}, AdcIGain * 100.0}},
    {DPS1::RANGEI_20mA,   20e-3, 0x3, {{AdcVMin, AdcVGain}, AdcIGain * 10.0}},
    {DPS1::RANGEI_200mA, 200e-3, 0x2, {{AdcVMin, AdcVGain}, AdcIGain * 1.0}},
    {DPS1::RANGEI_2A,      2.0,  MEAS_CONFIG_MEAS_IRNG_RESET, {{AdcVMin, AdcVGain}, AdcIGain * 0.1}},
    {DPS1::RANGEI_8A,      8.0,  0x0, {{AdcVMin, AdcVGain}, AdcIGain * 2.5 * 0.01}} // extra gain
  };

  double applyCalCoeffs(double value, Cosmos::ConstArrayOfDouble const &calCoeff) {
    return calCoeff[Core::InstrCal::COEFF_C0] + (calCoeff[Core::InstrCal::COEFF_C1] * value);
  }

  unsigned int convertDouble2Int(double fval, LsbValue const &lsb) {
    return static_cast<unsigned int>(static_cast<int>(((fval - lsb.coeff[Core::InstrCal::COEFF_C0]) / lsb.coeff[Core::InstrCal::COEFF_C1]) + 0.5));
  }

  double convertInt2Double(uint32_t ival, LsbValue const &lsb) {
    return lsb.coeff[Core::InstrCal::COEFF_C0] + (ival * lsb.coeff[Core::InstrCal::COEFF_C1]);
  }

  // extracted from DPS16 (same circuitry)
  // If we are measuring current, we need to calculate the current value from the measured voltage.
  // V = IGR where G is the gain
  // therefore I = V /GR
  // I = V / (adcCurrrentInputGain * R)
  double convertCaptureInt2Double(uint32_t ival, double numSamples, LsbValue const &lsb) {
    double result(ival / numSamples);
    result *= lsb.coeff[Core::InstrCal::COEFF_C1];
    result += (Core::TesterBusIf().isSimMode()) ? 0.0 : lsb.coeff[Core::InstrCal::COEFF_C0];
    result /= lsb.resistor; // resistor = AdcIGain * R for Irange only
    return result;
  }

  // ********** Idriver Property helpers **********
  VI_PR DPS1_PR_LOCAL(static_cast<VI_PR>(-1));

  // Access to all global variables must be thread locked
  Core::SitelessHwResource rsrcDps16Compa;

  struct RsrcUsageInfo {
    int pgid;        // the Pgid that resulted in the allocation of the associated resource
    int gangFactor;  // the gangFactor associated with the allocated resource
    UTL::SITE site;  // the site of the pgid that resulted in the allocation of the associated resource
    bool allowDynamicGanging;
  };
  typedef std::map<int, RsrcUsageInfo> RsrcUsedMap; // <resID, RsrcUsageInfo>
  RsrcUsedMap rsrcUsedMap;  // map of each resource that is allocated via the Adapterboard defintion and dynamic ganging

  // TODO PTE on various design
  // 1. store gangBy2MasterRsrc, gangBy4MasterRsrc and gangBy8MasterRsrc and dynamically create ganged rsrcgrp
  // 2. store rsrcMasterGang (faster check ?) and map<master resID, ganged rsrcgrp> (may consume a lot of space due to map per resId thus per pin per site)
  // 3. store rsrcMasterGang (faster check ?) and map<master relRsrcID, ganged rsrcgrp across segments> with & segItr (save space)
  Core::SitelessHwResource rsrcMasterGang;  // for VI PinType DPS1x master channels that have been ganged with one or more other channels, this is the collection of those master resources.
  Core::SitelessHwResource rsrcMasterAll; // contains rsrcMasterGang and all VI PinType DPS1x independent (unganged) rsrcs. A resource that is not in this collection is not mapped to a pin or it is a slave channel.
  GangRsrcMap gangRsrcMap;  // mapping of master channels with their associated ganged resources. A resource that is not in this map is not part of ganging, i.e. independent pin/channel or not mapped to a pin
  unsigned const GANGED_CHANNELS_MAX(8);
  unsigned const GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE(GANGED_CHANNELS_MAX + 1);
#if 0
  unsigned const GANG_CFG_SET_BY1_ALL(GANG_CFG_SET_D15 | GANG_CFG_SET_D14 | GANG_CFG_SET_D13 | GANG_CFG_SET_D12 |
                                      GANG_CFG_SET_D11 | GANG_CFG_SET_D10 | GANG_CFG_SET_D9  | GANG_CFG_SET_D8  |
                                      GANG_CFG_SET_D7  | GANG_CFG_SET_D6  | GANG_CFG_SET_D5  | GANG_CFG_SET_D4  |
                                      GANG_CFG_SET_D3  | GANG_CFG_SET_D2  | GANG_CFG_SET_D1  | GANG_CFG_SET_D0);
#endif
  // determine the gang factor for the specified master resource
  int getGangMultiplier(Core::ResourceItem const &rsrcItem) {
    std::lock_guard<std::recursive_mutex> lock(mtx());
#ifdef DPS1_DEBUG_TIME
    int mult1(0), mult2(0);
	Cosmos::CpuTickTime time0;
    mult1 = (rsrcMasterGang.hasIntersect(rsrcItem)) ? gangRsrcMap[rsrcItem.getRsrcNum()].getNumResourceItems() : 1;
	Cosmos::CpuTickTime time1;
    GangRsrcMap::const_iterator itr(gangRsrcMap.find(rsrcItem.getRsrcNum()));
    mult2 = (itr != gangRsrcMap.end()) ? itr->second.getNumResourceItems() : 1;
	Cosmos::CpuTickTime time2;
    std::cout<<mult1<<"="<<mult2<<" time1us="<<(time1.time(time0)*1e6)<<" time2us="<<(time2.time(time1)*1e6)<<std::endl;
#endif
    return (rsrcMasterGang.hasIntersect(rsrcItem)) ? gangRsrcMap[rsrcItem.getRsrcNum()].getNumResourceItems() : 1;
  }

  // expand (in place) the passed in master rsrcs with the associated ganged rsrcs
  void expandGangedRrcs(Core::Resource &rsrc) {
    Core::Resource rsrcMaster(rsrc);
    std::lock_guard<std::recursive_mutex> lock(mtx());
    GangRsrcMap::const_iterator const &gEnd(gangRsrcMap.end());
    for (Core::RsrcItemIter rItr(rsrcMaster); !rItr.atEnd(); ++rItr) {
      GangRsrcMap::const_iterator gtr(gangRsrcMap.find(rItr.getIterId()));
      if (gtr != gEnd)
        rsrc += gtr->second;
    }
  }

  // fill the rsrcGangedList array with the passed in master rsrcs and their associated ganged rsrcs
  // Thus rsrcGangedList[1] will contain the rsrc's of unganged items, rsrcGangedList[2] will contain the rsrc's of ganged by 2 items,
  //      rcrsGangedList[4] will contain the rsrc's of ganged by 4 items and rsrcGangedList[8] will contain the rsrc's of ganged by 8 items.
  void getGangedRrcsByMultiplier(Core::Resource const &rsrcMaster, Core::Resource rsrcGangedList[GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE]) {
    std::lock_guard<std::recursive_mutex> lock(mtx());
    GangRsrcMap::const_iterator const &gEnd(gangRsrcMap.end());
    for (Core::RsrcItemIter rItr(rsrcMaster); !rItr.atEnd(); ++rItr) {
      GangRsrcMap::const_iterator gtr(gangRsrcMap.find(rItr.getIterId()));
      if (gtr != gEnd)
        rsrcGangedList[gtr->second.getNumResourceItems()] += gtr->second;
      else
        rsrcGangedList[1] += *rItr;
    }
  }

  // Connect

  typedef UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> DPS1_PR_CONNECT_PATH;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> DPS1_PR_CONNECT_MODE;

  class DPS1_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML {
  public:
    DPS1_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DPS1_PR_CONNECT_PATH *prConnectPath);

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    DPS1_PR_CONNECT_PATH  *prConnectPath;

  private:
    enum CRITERIA_ID {
      CRITERIA_ID_CONNECT_PATH,
    };
    UTL_SERIALIZE_CRITERIA criteria;

    bool anySlavePins(utl_IPinML const &pins, const char* from) const;
  };
  
  class DPS1_PR_SURETEST_SUPPORT : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
      DPS1_PR_SURETEST_SUPPORT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DPS1_PR_CONNECT_PATH *prConnectPath)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), prConnectPath(prConnectPath) {}
      bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
      void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
      DPS1_PR_CONNECT_PATH *prConnectPath;
  };

  class DPS1_PR_GATE_STATE : public UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>
  {
  public:
    DPS1_PR_GATE_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, VI_GATE_STATE init,
                       UTL_PROPERTY *prForceV, UTL_PROPERTY *prForceVRange,
                       UTL_PROPERTY_PINBASE_INDEXER const &idxer = indexerDef, std::vector<VI_GATE_STATE> const &&constraints = std::vector<VI_GATE_STATE>());

    bool Validate(utl_IPinML const &pins, VIGateStateM1D const &value) const;
    void Write(utl_IPinML const &pins, VIGateStateM1D const &value);

  private:
    enum CRITERIA_ID {
      CRITERIA_ID_GATE_STATE,
      CRITERIA_ID_FV_VALUE,
      CRITERIA_ID_FV_RANGE
    };
    UTL_SERIALIZE_CRITERIA criteria;
  };

  // Trigger

  class DPS1_PR_TRIGGER_STATE : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
  {
  public:
    DPS1_PR_TRIGGER_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, CONNECT_STATE init, UTL_PROPERTY_PINBASE_INDEXER const &idxer = indexerDef) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(propertyId, usageFlags, maxRsrcPerBucket, init, idxer) {
    }

    void Get(const utl_IPinML& pins, EnumM1D<CONNECT_STATE>& value)
    {
      std::unique_lock<std::recursive_mutex> lock(mtx());
      bool const isDps16Compa(rsrcDps16Compa.hasIntersect(pins.GetFilteredTesterBusResource()));
      lock.unlock();
      if (isDps16Compa) {
        UTL_ReportError(UTL_ERR_INVALID_PIN,
                        "DPS1 pins marked as DPS16 compatible can not be used with external triggering",
                        *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), __FILE__, __LINE__);
      } else {
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>::Get(pins, value);
      }
    }
  };

  class DPS1_PR_TRIGGER_SYNCREF : public UTL_PROPERTY_STRING_PM1D
  {
  public:
    DPS1_PR_TRIGGER_SYNCREF(int property_id, UTL_PROPERTY_DESCRIPTION description, int maxRsrcPerBucket, StringS init, UTL_PROPERTY_PINBASE_INDEXER const &idxer = indexerDef) :
      UTL_PROPERTY_STRING_PM1D(property_id, description, maxRsrcPerBucket, init, idxer) {
    }

    void Get(const utl_IPinML& pins, StringM1D& value)
    {
      std::unique_lock<std::recursive_mutex> lock(mtx());
      bool const isDps16Compa(rsrcDps16Compa.hasIntersect(pins.GetFilteredTesterBusResource()));
      lock.unlock();
      if (isDps16Compa) {
        UTL_ReportError(UTL_ERR_INVALID_PIN,
                        "DPS1 pins marked as DPS16 compatible can not be used with external triggering",
                        *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), __FILE__, __LINE__);
      } else {
        UTL_PROPERTY_STRING_PM1D::Get(pins, value);
      }
    }
  };

  class DPS1_PR_TRIGGER_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_PR_TRIGGER_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                          DPS1_PR_TRIGGER_STATE   *prMeasTrigStateStart,    DPS1_PR_TRIGGER_STATE   *prMeasTrigStateStep,
                          DPS1_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStart,  DPS1_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStep,
                          DPS1_PR_INT_PM1D        *prMeasTrigSyncLineStart, DPS1_PR_INT_PM1D        *prMeasTrigSyncLineStep
                          )
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
      prMeasTrigStateStart(prMeasTrigStateStart),       prMeasTrigStateStep(prMeasTrigStateStep),
      prMeasTrigSyncRefStart(prMeasTrigSyncRefStart),   prMeasTrigSyncRefStep(prMeasTrigSyncRefStep),
      prMeasTrigSyncLineStart(prMeasTrigSyncLineStart), prMeasTrigSyncLineStep(prMeasTrigSyncLineStep) {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    DPS1_PR_TRIGGER_STATE   *prMeasTrigStateStart;
    DPS1_PR_TRIGGER_STATE   *prMeasTrigStateStep;
    DPS1_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStart;
    DPS1_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStep;
    DPS1_PR_INT_PM1D        *prMeasTrigSyncLineStart;
    DPS1_PR_INT_PM1D        *prMeasTrigSyncLineStep;

  private:
    bool validateSyncRefLine(utl_IPinML const &pins, IntM1D const &syncRefLine) const;
  };

  int const DPS1_SYNCLINE_MIN(0);
  int const DPS1_SYNCLINE_MAX(7);
  int const DPS1_SYNCLINE_DEF(DPS1_SYNCLINE_MIN);

  // Clamps

  unsigned int const DAC_DIRTY_FORCEV(0xFFFF);
  unsigned int const DAC_DIRTY_FORCEV_OFFSET(0);
  unsigned int const DAC_DIRTY_CLAMPI(0xFFFF0000);
  unsigned int const DAC_DIRTY_CLAMPI_OFFSET(16);
  double const DPS1_CLAMPI_SINK_MIN(-0.6); // -100mA (+ -500mA if FV < FSense)
  double const DPS16_CLAMPI_SINK_MIN(-0.1);
  double const DPS1_CLAMPI_SINK_MAX(0.0);
  double const DPS1_CLAMPI_SINK_DEF(DPS1_CLAMPI_SINK_MIN);
  double const DPS16_CLAMPI_SINK_DEF(DPS16_CLAMPI_SINK_MIN);
  double const DPS1_CLAMPI_SRC_MIN(0); // sw min
  double const DPS1_CLAMPI_SRC_DEF(10.0e-3); // 10mA
  double const DPS1_CLAMPI_SRC_MIN_HW(convertInt2Double(convertDouble2Int(DPS1_CLAMPI_SRC_DEF, rangeValuesCI.lsb), rangeValuesCI.lsb));
  double const DPS1_CLAMPI_SRC_MAX(8.0);
  double const DPS16_CLAMPI_SRC_MAX(2.0);
  double const DPS1_CONFIGI_MAX(DPS1_CLAMPI_SRC_MAX * GANGED_CHANNELS_MAX);
  double const DPS16_CONFIGI_MAX(DPS16_CLAMPI_SRC_MAX * GANGED_CHANNELS_MAX);

  // Force
  class DPS1_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                      DPS1_PR_GATE_STATE *prGateState,
                      DPS1_PR_FLOAT_PM1D *prForceV,
                      DPS1_PR_FLOAT_PM1D *prForceVRange,
                      DPS1_PR_FLOAT_PM1D_IF *prClampISrc,
                      DPS1_PR_FLOAT_PM1D_IF *prMeasureIRange,
                      UTL_PROPERTY_FLOAT_PM1D *prGangIfactor);

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    int writeForce(Core::Register &reg, Core::Resource const &rsrc, double const force, double const forceOld, double const hwrange, double const hwrangeOld);
    void promoteRangeV(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const;
    void promoteRangeI(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const;
    RangeValue const &getHwRangeI(double range) const;
    void writeIrange(utl_IPinML const &pins, FloatM1D const &iRange, bool isPromoted = false);
    double promoteClampI(double rangei, double cisrc) const;
    void writeClampI(Core::Register &reg, Core::Resource const &rsrc, double cisrc);

    DPS1_PR_GATE_STATE    *prGateState;
    DPS1_PR_FLOAT_PM1D    *prForceV;
    DPS1_PR_FLOAT_PM1D    *prForceVRange;
    DPS1_PR_FLOAT_PM1D_IF *prClampISrc;
    UTL_PROPERTY_FLOAT_PM1D *prGangIfactor;

  protected:
    unsigned int getVslewTime(int const deltaDacCodes, double const hwrange);

  private:
    enum CRITERIA_ID_FV {
      CRITERIA_ID_FV_GATE,
      CRITERIA_ID_FV_VALUE,
      CRITERIA_ID_FV_VALUE_CACHE,
      CRITERIA_ID_FV_RANGE,
      CRITERIA_ID_FV_RANGE_CACHE,
      CRITERIA_ID_FV_CLAMPI_SRC,
      CRITERIA_ID_FV_CLAMPI_SRC_CACHE,
      CRITERIA_ID_FV_MI_RANGE,
      CRITERIA_ID_FV_GANG_IFACTOR,
    };
    UTL_SERIALIZE_CRITERIA criteriaFV;
    // criteria ID must start with index 0 within a criteria
    enum CRITERIA_ID_CI {
      CRITERIA_ID_CI_CLAMPI_SRC,
      CRITERIA_ID_CI_CLAMPI_SRC_CACHE,
      CRITERIA_ID_CI_MI_RANGE,
      CRITERIA_ID_CI_MI_RANGE_CACHE,
      CRITERIA_ID_CI_FV_RANGE,
      CRITERIA_ID_CI_GANG_IFACTOR   
    };
    UTL_SERIALIZE_CRITERIA criteriaCI;

    DPS1_PR_FLOAT_PM1D_IF *prMeasureIRange;

    RangeValue const &getHwRangeV(double range) const;
    double const getForceVLsb(double range) const;
  };
  typedef UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> DPS1_PR_FORCE_TYPE;

  // prforceVSetup must be global because of circular dependency with prGateState
  DPS1_FORCEV_SETUP *prforceVSetup(0);

  double const DPS1_FORCEV_MIN(0.0);
  double const DPS1_FORCEV_MAX_LI(6.0); // low current mode
  double const DPS1_FORCEV_MAX_HI(1.5); // high current mode
  double const DPS1_FORCEV_MAX(DPS1_FORCEV_MAX_LI); // validate against LI only
  double const DPS1_FORCEV_DEF(DPS1_FORCEV_MIN);
  double const DPS1_FORCEV_RANGE_DEF(rangeValuesFV[DPS1::RANGEFV_6V].dval);  // For Dps16Compa or unganged pins. Native ganged pins default to 1.5V range if the voltage constaint is <= 1.5v.

  //-----------------------------------------------------------------------------------------------------
  //---------------------------                    Force I                    ---------------------------
  //-----------------------------------------------------------------------------------------------------

  class DPS1_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML
  // This property implements the force current setup. For DPS it only indicates that
  // the voltage clamps have not been programmed. It does nothing else. This allows the
  // pin type object to pass down clamps.
  {
  public:
    DPS1_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
    {
      UTL_VI_FORCEI_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEI_SETUP_STRUCT const &>(value));

      if (UTL_VI_SET_VCLAMPS_TASK == val.Task)
        return true;

      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Unsupported Task - DPS1 does not support forcing current", UTL_VOID, NO_SITES,
        "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
      return false;
    }

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
    {}
  };

  // Measure

  typedef std::map<int, const char*> InvalidMeasTypeMap; // <VI_MEASURE_TYPE, "VI_MEASURE_TYPE">
  typedef UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> DPS1_PR_MEASURE_TYPE;
  typedef UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE> DPS1_PR_MEASURE_MODE;

  class DPS1_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
  {
  public:
    DPS1_PR_MEASURE_METHOD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, UTL::MEASURE_METHOD init, std::vector<UTL::MEASURE_METHOD> const &&constraints = std::vector<UTL::MEASURE_METHOD>()) :
      UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>(propertyId, usageFlags, init) {
      for ( auto itr(constraints.begin()), iEnd(constraints.end()); itr != iEnd; ++itr )
        AddConstraint(*itr);
    }
  };

  class DPS1_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                          DPS1_PR_MEASURE_METHOD *prMeasureMethod,
                          DPS1_PR_MEASURE_TYPE   *prMeasureType,
                          DPS1_PR_MEASURE_MODE   *prMeasureMode,
                          DPS1_PR_FLOAT_PM1D     *prMeasureVRange,
                          DPS1_PR_FLOAT_PM1D_IF  *prMeasureIRange,
                          DPS1_PR_FLOAT_PM1D_IF  *prMeasureSamplePeriod,
                          UTL_PROPERTY           *prMeasureFilterFreq,
                          DPS1_PR_TRIGGER_SETUP  *prTriggerSetup,
                          DPS1_PR_FLOAT_PM1D_IF  *prConfigI);

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

    RangeValue const &getHwfilter(double hwFco) const;
    RangeValue const &getHwRangeV(double range) const;
    void promoteRangeV(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const;
    void writePeriod(utl_IPinML const &pins, FloatM1D const &delay);
    void writeSamples(utl_IPinML const &pins, UnsignedM1D const &samples);
    void writeSamplesAverageCount(utl_IPinML const &pins, UnsignedM1D const &samplesAverageCount);

    DPS1_PR_MEASURE_METHOD *prMeasureMethod;
    DPS1_PR_MEASURE_TYPE   *prMeasureType;
    DPS1_PR_MEASURE_MODE   *prMeasureMode;
    DPS1_PR_FLOAT_PM1D     *prMeasureVRange;
    DPS1_PR_FLOAT_PM1D_IF  *prMeasureIRange;
    DPS1_PR_FLOAT_PM1D_IF  *prMeasureSamplePeriod;
    DPS1_PR_TRIGGER_SETUP  *prTriggerSetup;
    DPS1_PR_FLOAT_PM1D_IF  *prConfigI;

  private:
    InvalidMeasTypeMap invalidMeasTypeMap;

    // criteria ID must start with index 0 within a criteria
    enum CRITERIA_ID {
      CRITERIA_ID_MEASURE_VRANGE = 0,
      CRITERIA_ID_MEASURE_FILTER_FREQ = 0
    };
    UTL_SERIALIZE_CRITERIA criteriaVrng;
    UTL_SERIALIZE_CRITERIA criteriaFilter;

    void promoteFilter(utl_IPinML const &pins, FloatM1D &hwFco, FloatM1D const &fcoM1D) const;

    bool validateMeasureType(VIMeasureTypeS const &mtype) const;
    bool validateMeasureIRange(utl_IPinML const &pins, FloatM1D const &hwRange, FloatM1D const &rangeM1D) const;
    bool validateSamples(utl_IPinML const &pins, UnsignedM1D const &samples) const;
    bool validatePeriod(utl_IPinML const &pins, FloatM1D const &delay) const;
    bool validateSamplesAverageCount(utl_IPinML const &pins, UnsignedM1D const &samplesAverageCount) const;
    void writeVrange(utl_IPinML const &pins, FloatM1D const &vRange);
  };

  class DPS1_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
  {
  public:
    DPS1_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DPS1_PR_TRIGGER_SETUP *prTriggerSetup) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags), prTriggerSetup(prTriggerSetup) {
    }

    void Write(utl_IPinML const &pins, int const &value);

  private:
    DPS1_PR_TRIGGER_SETUP *prTriggerSetup;
  };

  class DPS1_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    DPS1_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
      UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxRsrcPerBucket, 0) {
    }

    void Read(utl_IPinML const &pins, UnsignedM1D &value);

  private:
  };

  class DPS1_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    DPS1_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, DPS1_PR_MEASURE_SETUP *prmeasureSetup,
        UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid, UTL_PROPERTY_FLOAT_PM1D *prLastMIGang = 0)
     :  UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxRsrcPerBucket, 0.0),
        prmeasureSetup(prmeasureSetup), prMeasureInvalid(prMeasureInvalid), prLastMIGang(prLastMIGang) {
    }

    void Read(utl_IPinML const &pins, FloatM1D &value);

  private:
    DPS1_PR_MEASURE_SETUP   *prmeasureSetup;
    UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
    UTL_PROPERTY_FLOAT_PM1D *prLastMIGang;
  };

  class DPS1_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D
  {
  public:
    DPS1_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DPS1_PR_MEASURE_SETUP *prmeasureSetup, UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid) :
      UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags), prmeasureSetup(prmeasureSetup), prMeasureInvalid(prMeasureInvalid) {
    }

    void Read(utl_IPinML const &pins, FloatM2D &value);

  private:
    DPS1_PR_MEASURE_SETUP *prmeasureSetup;
    UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
  };

  class DPS1_PR_READ_MEASURE_GANGED_DIAG: public UTL_PROPERTY_FLOAT_PM2D
  {
  public:
    DPS1_PR_READ_MEASURE_GANGED_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, UTL_PROPERTY_FLOAT_PM1D *prLastMIGang, UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid) :
      UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags), prLastMIGang(prLastMIGang), prMeasureInvalid(prMeasureInvalid) {
    }

    void Read(utl_IPinML const &pins, FloatM2D &value);

  private:
    UTL_PROPERTY_FLOAT_PM1D *prLastMIGang;
    UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
  };

  DPS1_PR_UNSIGNED_PM1D *prMeasureAvgCount(0);
  DPS1_PR_UNSIGNED_PM1D *prMeasureSamples(0);
  typedef UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> DPS1_PR_MEASURE_FILTER_TYPE;

  unsigned int const MEAS_CONFIG_MEAS_SRC_V(0x1 << MEAS_CONFIG_MEAS_SRC_VI_OFFSET);
  double const DPS1_MEASURE_INVALID_DEF(UTL_FAIL_VALUE);
  double const DPS1_MEASURE_VRANGE_MIN(0.0);
  double const DPS1_MEASURE_VRANGE_MAX(rangeValuesMV[DPS1::RANGEMV_8V].dval);
  double const DPS1_MEASURE_VRANGE_DEF(DPS1_MEASURE_VRANGE_MAX);
  double const DPS1_MEASURE_IRANGE_MIN(0.0);
  double const DPS1_MEASURE_IRANGE_MAX(rangeValuesMI[DPS1::RANGEI_8A].dval);
  double const DPS16_MEASURE_IRANGE_MAX(rangeValuesMI[DPS1::RANGEI_2A].dval);
  double const DPS1_MEASURE_IRANGE_DEF(DPS16_MEASURE_IRANGE_MAX);
  double const DPS16_MEASURE_IRANGE_DEF(DPS16_MEASURE_IRANGE_MAX);
  unsigned int const DPS1_MEASURE_AVGCOUNT_MIN(1);
  unsigned int const DPS1_MEASURE_AVGCOUNT_MAX(256);
  unsigned int const DPS1_MEASURE_AVGCOUNT_DEF(DPS1_MEASURE_AVGCOUNT_MIN);
  unsigned int const DPS1_MEASURE_SAMPLES_MIN(1);
  unsigned int const DPS1_MEASURE_SAMPLES_MAX(4096);
  unsigned int const DPS1_MEASURE_SAMPLES_DEF(DPS1_MEASURE_SAMPLES_MIN);
  double const DPS1_MEASURE_SAMPLE_PERIOD_LSB(1.0e-6);
  double const DPS16_MEASURE_SAMPLE_PERIOD_LSB(10.0e-6);
  double const DPS1_MEASURE_SAMPLE_PERIOD_MIN(4.0e-6); // OK hardcode because it's multiple of LSB
  double const DPS16_MEASURE_SAMPLE_PERIOD_MIN(10.0e-6); // OK hardcode because it's multiple of LSB
  double const DPS1_MEASURE_SAMPLE_PERIOD_MAX(2.047e-3); // OK hardcode because it's multiple of LSB
  double const DPS16_MEASURE_SAMPLE_PERIOD_MAX(0.1e-3); // 100us, OK hardcode because it's multiple of LSB
  double const DPS1_MEASURE_SAMPLE_PERIOD_DEF(DPS1_MEASURE_SAMPLE_PERIOD_MIN);
  double const DPS16_MEASURE_SAMPLE_PERIOD_DEF(DPS16_MEASURE_SAMPLE_PERIOD_MIN);
  double const DPS1_MEASURE_TRIGGER_DELAY_MIN(0.0);
  double const DPS1_MEASURE_TRIGGER_DELAY_MAX(0.0);
  // DPS1 measure filters
  enum {
    DPS1_MF_SLOW = 0,
    DPS1_MF_MED,
    DPS1_MF_FAST,
    DPS1_MF_BYPASS,
    DPS1_NUM_MEASURE_FILTERS  // This must be the last entry of this enum list
  };
  double const DPS1_FILTER_CAP(390.0e-12);
  double const DPS1_ADC_NYQUIST_FREQ(250.0e3);  // any requested filter freq above this is effectively a bypass condition
  double const DPS1_BYPASS_FILTER_Fco(1.0/(2.0 * PI * 1.03e3 * DPS1_FILTER_CAP));  // R=1.03K =(1.3K // 6.19K // 24.9K)
  double const DPS1_FAST_FILTER_Fco(1.0/(2.0 * PI * 1.24e3 * DPS1_FILTER_CAP));    // R=1.24K =(1.3K // 24.9K)
  double const DPS1_MED_FILTER_Fco(1.0/(2.0 * PI * 4.97e3 * DPS1_FILTER_CAP));     // R=4.97K =(6.19K // 24.9K)
  double const DPS1_SLOW_FILTER_Fco(1.0/(2.0 * PI * 24.9e3 * DPS1_FILTER_CAP));    // R=(24.9K)
  double const DPS1_MEASURE_FILTER_FREQ_TOLERANCE(1.0e-10);
  double const DPS1_MEASURE_FILTER_FREQ_MIN(0.0);  // The minimum valid filter frequency value that the user can request
  double const DPS1_MEASURE_FILTER_FREQ_MAX(DBL_MAX);  // The maximum valid filter frequency value that the user can request
  double const DPS1_MEASURE_FILTER_FREQ_DEF(DPS1_BYPASS_FILTER_Fco);  // The default filter frequency value (ref. VI.Initialize)

  RangeValue const rangeValuesMF[DPS1_NUM_MEASURE_FILTERS] {
    {DPS1_MF_SLOW,   DPS1_SLOW_FILTER_Fco,   0x3, {{0.0, 1.0}, ResistorDef}},
    {DPS1_MF_MED,    DPS1_MED_FILTER_Fco,    0x0, {{0.0, 1.0}, ResistorDef}},
    {DPS1_MF_FAST,   DPS1_FAST_FILTER_Fco,   0x2, {{0.0, 1.0}, ResistorDef}},
    {DPS1_MF_BYPASS, DPS1_BYPASS_FILTER_Fco, 0x1, {{0.0, 1.0}, ResistorDef}}
  };

  class DPS1_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:
#if defined(DPS1_USE_MEAS_INIT_CRITERIA)  // TODO
    enum MeasInitSegmentCriteria
     {
        CRITERIA_ID_MEAS_MODE,
        CRITERIA_ID_MEAS_SAMPLES,
        CRITERIA_ID_MEAS_AVGCOUNT,
//      CRITERIA_ID_MEAS_DELAY_DPS1,
//      CRITERIA_ID_MEAS_DELAY_DPS16,
        MEAS_INIT_NUM_SEGMENT_CRITERIA
     };
    enum MeasInitPinCriteria
     {
        CRITERIA_ID_MEAS_TYPE = MEAS_INIT_NUM_SEGMENT_CRITERIA,
        CRITERIA_ID_MEAS_IRANGE,
        CRITERIA_ID_MEAS_VRANGE,
        CRITERIA_ID_MEAS_FILTER_FREQ,
        CRITERIA_ID_MEAS_INVALID_VALUE,
        CRITERIA_ID_CLAMPI_SRC,
     };

    UTL_SERIALIZE_CRITERIA MeasInitCriteria;
#endif
    DPS1_PR_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        DPS1_PR_MEASURE_CLEAR *prMeasureClear, DPS1_PR_MEASURE_SETUP *prMeasureSetup, DPS1_PR_FLOAT_PM1D *prMeasureFilterFreq,
        UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid, UTL_PROPERTY_FLOAT_PM1D *prLastMIGang = 0)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags),
        prMeasureClear(prMeasureClear), prMeasureSetup(prMeasureSetup), prMeasureFilterFreq(prMeasureFilterFreq), prMeasureInvalid(prMeasureInvalid),
        prLastMIGang(prLastMIGang)
    {
#if defined(DPS1_USE_MEAS_INIT_CRITERIA)  // TODO
      // Configure the serialization criteria for InitializeMeasure
      MeasInitCriteria.AddInt      (CRITERIA_ID_MEAS_MODE,          UTL_CRITERION_CONSTANT, prMeasureSetup->prMeasureMode,     VI_MEASURE_AVERAGE);
      MeasInitCriteria.AddUnsigned (CRITERIA_ID_MEAS_SAMPLES,       UTL_CRITERION_CONSTANT, prMeasureSetup->prMeasureSamples,  DPS1_MEASURE_SAMPLES_DEF);
      MeasInitCriteria.AddUnsigned (CRITERIA_ID_MEAS_AVGCOUNT,      UTL_CRITERION_CONSTANT, prMeasureSetup->prMeasureAvgCount, DPS1_MEASURE_AVGCOUNT_DEF);
//    MeasInitCriteria.AddDouble   (CRITERIA_ID_MEAS_DELAY_DPS1,    UTL_CRITERION_SCALAR,   prMeasureSetup->prMeasureDelay,    DPS1_MEASURE_SAMPLE_PERIOD_DEF);
//    MeasInitCriteria.AddDouble   (CRITERIA_ID_MEAS_DELAY_DPS16,   UTL_CRITERION_SCALAR,   prMeasureSetup->prMeasureDelay,    DPS16_MEASURE_SAMPLE_PERIOD_DEF);
      MeasInitCriteria.AddInt      (CRITERIA_ID_MEAS_TYPE,          UTL_CRITERION_CONSTANT, prMeasureSetup->prMeasureType,     VI_MEASURE_I);
      MeasInitCriteria.AddDouble   (CRITERIA_ID_MEAS_IRANGE,        UTL_CRITERION_CONSTANT, prMeasureSetup->prMeasureIRange,   DPS1_MEASURE_IRANGE_DEF);
      MeasInitCriteria.AddDouble   (CRITERIA_ID_MEAS_VRANGE,        UTL_CRITERION_CONSTANT, prMeasureSetup->prMeasureVRange,   DPS1_MEASURE_VRANGE_DEF);
      MeasInitCriteria.AddDouble   (CRITERIA_ID_MEAS_FILTER_FREQ,   UTL_CRITERION_CONSTANT, prMeasureFilterFreq,               DPS1_MEASURE_FILTER_FREQ_DEF);
      MeasInitCriteria.AddDouble   (CRITERIA_ID_MEAS_INVALID_VALUE, UTL_CRITERION_CONSTANT, prMeasureInvalid,                  DPS1_MEASURE_INVALID_DEF);
      MeasInitCriteria.AddDouble   (CRITERIA_ID_CLAMPI_SRC,         UTL_CRITERION_SCALAR,   prforceVSetup->prClampISrc);
#endif
    }
    void Write(utl_IPinML const &pins, int const &value);

    DPS1_PR_MEASURE_CLEAR   *prMeasureClear;
    DPS1_PR_MEASURE_SETUP   *prMeasureSetup;
    DPS1_PR_FLOAT_PM1D      *prMeasureFilterFreq;
    UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid;
    UTL_PROPERTY_FLOAT_PM1D *prLastMIGang;
  };

  // Ammeter & Load Compensation

  double const DPS1_VCLOAD_MIN(0.0);
  double const DPS1_VCLOAD_MAX(100.0e-6);
  double const DPS16_VCLOAD_MIN(0.0);
  double const DPS16_VCLOAD_MAX(10.0e-6);
  double const DPS1_VCLOAD_DEF(DPS1_VCLOAD_MIN);
  double const DPS16_VCLOAD_DEF(DPS16_VCLOAD_MIN);

  typedef UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE> DPS1_PR_COMPENSATIONV_TYPE;

  class DPS1_PR_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_PR_BANDWIDTHV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DPS1_PR_FLOAT_PM1D_IF *prCompensationVCLoad, DPS1_PR_COMPENSATIONV_TYPE *prCompensationVType)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), prCompensationVCLoad(prCompensationVCLoad), prCompensationVType(prCompensationVType) {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
    {
      UTL_VI_BANDWIDTH_SETUP_STRUCT const &val(static_cast<UTL_VI_BANDWIDTH_SETUP_STRUCT const &>(value));

      if (UTL_VI_BANDWIDTHV_TASK == val.Task) {
        bool isPass(propMgr->ValidateProperty(VI_PR_COMPENSATIONV_TYPE, pins, val.CompensationType));
        isPass &= propMgr->ValidateProperty(VI_PR_COMPENSATIONV_CLOAD, pins, val.Load);
        if ( isPass )
          return true;
      } else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
          "Unsupported Task for DPS1", UTL_VOID, NO_SITES,
          "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
      }

      return false;
    }

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
    {
      UTL_VI_BANDWIDTH_SETUP_STRUCT const &val(static_cast<UTL_VI_BANDWIDTH_SETUP_STRUCT const &>(value));

      if (UTL_VI_BANDWIDTHV_TASK == val.Task) {
        prCompensationVCLoad->SetCache(pins, val.Load);
      } else {
        // validate guarantees never here
        if ( DEBUG_FLAG ) std::cout<<"VI_PR_BANDWIDTHV_SETUP Write called for DPS1 with unsupported task = "<<val.Task<<std::endl;
      }
    }

  private:
    DPS1_PR_FLOAT_PM1D_IF *prCompensationVCLoad;
    DPS1_PR_COMPENSATIONV_TYPE  *prCompensationVType;
  };

  // Miscellaneous Instructions

  class DPS1_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_PR_ALARM_STATUS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {
    }

    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT& value);
  };

  class DPS1_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual bool Validate ( const utl_IPinML& pins,   const UTL_GENERIC_STRUCT& value ) const;
    //virtual void Write    ( const utl_IPinML& pins,   const UTL_GENERIC_STRUCT& value );
  };

  class DPS1_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
      DPS1_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, bool val)
          : UTL_PROPERTY_BOOL_PM1D((int)propertyId, usageFlags, maxRsrcPerBucket, val ) {}
      virtual void Read (const utl_IPinML& pins, BoolM1D& value);
  };

  class DPS1_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
  {
  public:
    DPS1_PR_TIMEOUT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, double mini, double maxi, double init) :
      UTL_PROPERTY_FLOAT_S(propertyId, usageFlags, init),
      _min(mini), _max(maxi) {
    }
    void GetConstraints(double &mini, double &maxi) const {
      mini = _min; maxi = _max;
    }

  private:
    double _min, _max;
  };
  DPS1_PR_TIMEOUT *prTimeout(0);

  double const DPS1_TIMEOUT_MIN(0.0);
  double const DPS1_TIMEOUT_MAX(120.0); // no max, comply with all other idrivers
  double const DPS1_TIMEOUT_DEF(1.0); // default 1s in UTL

  class DPS1_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    DPS1_PR_WAIT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
      UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxRsrcPerBucket, false) {
    }

    void Read(utl_IPinML const &pins, BoolM1D &value);
  };

  // Kelvin Alarm Threshold support

  class DPS1_PR_KELVIN_ALARM_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_PR_KELVIN_ALARM_SETUP(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DPS1_PR_FLOAT_PM1D *prKelvinAlarmThreshold) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), prKelvinAlarmThreshold(prKelvinAlarmThreshold) {
      //criteria.AddDouble(CRITERIA_ID_V_THRESHOLD, UTL_CRITERION_SCALAR, this);
      criteria.AddDouble(CRITERIA_ID_V_THRESHOLD, UTL_CRITERION_SCALAR, prKelvinAlarmThreshold);
    }

    bool Validate( utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value ) const;
    void Write( utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  private:
    DPS1_PR_FLOAT_PM1D *prKelvinAlarmThreshold;
    enum CRITERIA_ID {
      CRITERIA_ID_V_THRESHOLD,
    };
    UTL_SERIALIZE_CRITERIA criteria;
  };

  double const DPS1_KELVIN_ALARM_THRESHOLD_MIN(0.0);
  double const DPS1_KELVIN_ALARM_THRESHOLD_MAX(0.288);
  double const DPS1_KELVIN_ALARM_THRESHOLD_DEF(DPS1_KELVIN_ALARM_THRESHOLD_MAX);
  unsigned const DPS1_KDAC_CODE_MIN(0x4Cu);
  unsigned const DPS1_KDAC_CODE_MAX(0xFFu);
  unsigned const DPS1_KDAC_CODE_DEF(DPS1_KDAC_CODE_MAX);
  // From DPS1 PPS:
  //  DPS1_KELVIN_ALARM_THRESHOLD_MIN <= Vdiff_fh_sh <= DPS1_KELVIN_ALARM_THRESHOLD_MAX
  //  KDAC_V_OUT = 1.215 V + (10.0 * Vdiff_fh_sh)
  //  KDAC_CODE = (KDAC_V_OUT * KDAC_NUM_CODES) / KDAC_V_REF
  // Thus:
  //  KDAC_CODE = (((10.0 * Vdiff_fh_sh) + 1.215) * KDAC_NUM_CODES) / KDAC_V_REF
  double const KDAC_V_GAIN(10.0);
  double const KDAC_V_MIN(1.215);
  double const KDAC_V_REF(4.096); 
  unsigned const KDAC_NUM_CODES(256);
  double const KdacGain((KDAC_V_GAIN * KDAC_NUM_CODES) / KDAC_V_REF);
  double const KdacOffset((KDAC_V_MIN * KDAC_NUM_CODES) / KDAC_V_REF);
  const struct LsbValue DPS1_KDAC_LsbValue = {{KdacOffset, KdacGain}, ResistorDef};

  // Board Temperature support (Used by GDT)

  class DPS1_PR_READ_BOARD_TEMPERATURE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    DPS1_PR_READ_BOARD_TEMPERATURE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket) :
      UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxRsrcPerBucket, 0.0) {
    }

    void Read(utl_IPinML const &pins, FloatM1D &value);

  private:
  };

  // Software Power Monitor (SWPM) Support

  enum DPS1_SWPM_TASK {
    DPS1_SWPM_TASK_CONNECT,
    DPS1_SWPM_TASK_DISCONNECT,
    DPS1_SWPM_TASK_GATE,
    DPS1_SWPM_TASK_FV,      // Force V
    DPS1_SWPM_TASK_FV_ISRC, // Force V and ClampImax
    DPS1_SWPM_TASK_ISRC,    // ClampImax
    DPS1_SWPM_TASK_MIRANGE
  };

  struct DPS1_SWPM_TASK_INFO {
    enum DPS1_SWPM_TASK   Task;

    // info used by CheckValidPowerResults() - unused elements should be set to UTL_VOID
    VIGateStateM1D const& GateState;  // used for DPS1_SWPM_TASK_GATE
    FloatM1D const&       VForce;     // used for DPS1_SWPM_TASK_FV and DPS1_SWPM_TASK_FV_ISRC
    FloatM1D const&       VRange;     // used for DPS1_SWPM_TASK_FV and DPS1_SWPM_TASK_FV_ISRC
    FloatM1D const&       ClampImax;  // used for DPS1_SWPM_TASK_FV_ISRC and DPS1_SWPM_TASK_ISRC
    FloatM1D const&       MIRange;    // used for DPS1_SWPM_TASK_MIRANGE

    // info used by UpdatePowerUsed() - unused elements should be set to UTL_VOID
    FloatS const& voltage;  // used for DPS1_SWPM_TASK_FV and DPS1_SWPM_TASK_FV_ISRC
    FloatS const& fvrange;  // used for DPS1_SWPM_TASK_FV
    FloatS const& cisrc;    // used for DPS1_SWPM_TASK_FV_ISRC and DPS1_SWPM_TASK_ISRC
    FloatS const& mirange;  // used for DPS1_SWPM_TASK_FV_ISRC and DPS1_SWPM_TASK_ISRC

    /// Constructor
    DPS1_SWPM_TASK_INFO (DPS1_SWPM_TASK task,
        const VIGateStateM1D& gateState,
        const FloatM1D& vForce,
        const FloatM1D& vRange,
        const FloatM1D& clampImax,
        const FloatM1D& mIRange,
        const FloatS& voltage,
        const FloatS& fvrange,
        const FloatS& cisrc,
        const FloatS& mirange)
      :
        Task( task ),
        GateState( gateState ),
        VForce( vForce ),
        VRange( vRange ),
        ClampImax( clampImax ),
        MIRange( mIRange ),
        voltage( voltage ),
        fvrange( fvrange ),
        cisrc( cisrc ),
        mirange( mirange )
      {}
  };

  class DPS1_SW_POWER_MONITOR
  {
  public:
    DPS1_SW_POWER_MONITOR(DPS1_PR_CONNECT_SETUP   *prConnectSetup,
                          DPS1_PR_GATE_STATE    *prGateState,      DPS1_PR_FLOAT_PM1D      *prForceV,
                          DPS1_PR_FLOAT_PM1D_IF *prClampISrc,      DPS1_PR_FLOAT_PM1D_IF   *prMeasureIRange,
                          DPS1_PR_FLOAT_PM1D    *prBoardPowerUsed, UTL_PROPERTY_FLOAT_PM1D *prChanPowerUsed) :
      prConnectSetup(prConnectSetup), prGateState(prGateState), prForceV(prForceV),
      prClampISrc(prClampISrc), prMeasureIRange(prMeasureIRange),
      prBoardPowerUsed(prBoardPowerUsed), prChanPowerUsed(prChanPowerUsed) {}

    void   Reset()
    {
#ifdef DPS1_DEBUG
      std::cout << "> DPS1_SW_POWER_MONITOR::Reset()" << std::endl;
#endif
      prBoardPowerUsed->InitializeCache();
      prChanPowerUsed->InitializeCache();

      PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
      if (allPins.Valid()) {
        Core::SiteHelper siteHelper(Core::ResourceManager::Reference().getLoadedSites()); // will cause testerbus LoadedSites to be used for the duration of this scope
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.DisableInvalidPins();
        iPins.SetFilter(DPS1_DRIVER::GetHardwareType(UTL_PHX_HWTYPE_DPS1));
        SetPowerOverloadInterlock(iPins, true);
      }
    }
    void   Reset(utl_IPinML const &pins);
    void   SetLowPowerState(utl_IPinML const &segPins, bool const isDps16Compa);
    void   SetPowerOverloadInterlock(utl_IPinML const &pins, bool const enable);
    void   UpdatePowerUsed(utl_IPinML const &pins, bool const powerFault = false);
    void   UpdateBoardPowerUsed(utl_IPinMLIter const &pinItr, double const pwrUsed);
    void   UpdateChanPowerUsed(utl_IPinMLIter const &pinItr, int const gangFactor, double const pwrUsed);
    bool   CheckValidPowerResults(utl_IPinML const &pins, DPS1_SWPM_TASK_INFO const& taskInfo);
    void   UpdatePowerUsed(Core::Resource const &rsrcGanged, DPS1_SWPM_TASK_INFO const& taskInfo);
    double GetBoardPowerUsed(utl_IPinMLIter const &pinItr);
    double GetChanPowerUsed(utl_IPinMLIter const &pinItr);
    uint32_t CalcFWSimChanPowerUsed(double const mirange, double const cisrc, double const vforce, uint64_t& addend);
    uint32_t GetFWSimChanPowerUsed(int const masterInst, Core::ResourceItem const &rsrcItem, int& gangFactor, uint64_t& addend);

  private:
    //double getPres(double mirangeUnganged) const;
    Cosmos::BitMask slotPwrOverloadInterlockBypassMsk;

    DPS1_PR_CONNECT_SETUP   *prConnectSetup;
    DPS1_PR_GATE_STATE      *prGateState;
    DPS1_PR_FLOAT_PM1D      *prForceV;
    DPS1_PR_FLOAT_PM1D_IF   *prClampISrc;
    DPS1_PR_FLOAT_PM1D_IF   *prMeasureIRange;
    DPS1_PR_FLOAT_PM1D      *prBoardPowerUsed;
    UTL_PROPERTY_FLOAT_PM1D *prChanPowerUsed;

    DPS1_SW_POWER_MONITOR(DPS1_SW_POWER_MONITOR const &) = delete;
    DPS1_SW_POWER_MONITOR &operator=(DPS1_SW_POWER_MONITOR const &) = delete;
  };
  DPS1_SW_POWER_MONITOR *pSwPowerMonitor(0);  // global due to circular dependencies

  double const DPS1_DAC_V_REF_1P5V_LSB (rangeValuesFV[DPS1::RANGEFV_1_5V].lsb.coeff[Core::InstrCal::COEFF_C1]);
  double const DPS1_DAC_V_REF_6V_LSB   (rangeValuesFV[DPS1::RANGEFV_6V].lsb.coeff[Core::InstrCal::COEFF_C1]);
  double const DPS1_DAC_I_REF_LSB      (rangeValuesCI.lsb.coeff[Core::InstrCal::COEFF_C1]);  // This also applies to the DAC_I_ADJ value
#ifdef DPS1_USE_XDB_POWER_FACTORS
  double const DPS1_VOH_VAL_LSB       (VOH_VAL_LSB);
  double const DPS1_PRES_8A_VAL_LSB   (PRES_8A_VAL_LSB);
  double const DPS1_PRES_2A_VAL_LSB   (PRES_2A_VAL_LSB);
  double const DPS1_PRES_LT2A_VAL_LSB (PRES_LT2A_VAL_LSB);
  int const DPS1_DAC_I_ADJ_VAL_RESET  (DAC_I_ADJ_VAL_RESET);
  int const DPS1_VOH_VAL_RESET        (VOH_VAL_RESET);
  int const DPS1_PRES_8A_VAL_RESET    (PRES_8A_VAL_RESET);
  int const DPS1_PRES_2A_VAL_RESET    (PRES_2A_VAL_RESET);
  int const DPS1_PRES_LT2A_VAL_RESET  (PRES_LT2A_VAL_RESET);
  int const DPS1_PWR_LIMIT_VAL_RESET  (PWR_LIMIT_PWR_LIMIT_RESET);
#else
  double const DPS1_VOH_VAL_LSB        (DPS1_DAC_V_REF_6V_LSB);
  double const DPS1_PRES_8A_VAL_LSB    (DPS1_DAC_V_REF_6V_LSB);
  double const DPS1_PRES_2A_VAL_LSB    (DPS1_DAC_V_REF_6V_LSB);
  double const DPS1_PRES_LT2A_VAL_LSB  (DPS1_DAC_V_REF_6V_LSB);
  int const DPS1_DAC_I_ADJ_VAL_RESET   (0x05C3);
  int const DPS1_VOH_VAL_RESET         (0x1F81);
  int const DPS1_PRES_8A_VAL_RESET     (0x0143);
  int const DPS1_PRES_2A_VAL_RESET     (0x0576);
  int const DPS1_PRES_LT2A_VAL_RESET   (0x2FE2);
  int const DPS1_PWR_LIMIT_VAL_RESET   (0x39828DFC);
#endif
  double const DPS1_48V_MAX_POWER(240.0);
  double const DPS1_QUIESCENT_POWER(49.5);
  double const DPS1_DC_POWER_CONVERTER_EFFICIENCY(0.92);
  double const DPS1_NOMINAL_POWER_LIMIT((DPS1_48V_MAX_POWER - DPS1_QUIESCENT_POWER) * DPS1_DC_POWER_CONVERTER_EFFICIENCY);
  double const DPS1_POWER_LSB(DPS1_DAC_I_REF_LSB * DPS1_DAC_V_REF_6V_LSB * 16);  // Number of Watts per LSB
  uint32_t const DPS1_SW_POWER_LIMIT(static_cast<uint32_t>(ceil(DPS1_NOMINAL_POWER_LIMIT / DPS1_POWER_LSB)));  // See FPGA FS for this formula
  RangeValue const rangeValuesPowerVOH      { 0, 0.0, 0, {{0.0, DPS1_VOH_VAL_LSB}, ResistorDef}};       // index, dval & ival unused
  RangeValue const rangeValuesPowerPres8A   { 0, 0.0, 0, {{0.0, DPS1_PRES_8A_VAL_LSB}, ResistorDef}};   // index, dval & ival unused
  RangeValue const rangeValuesPowerPres2A   { 0, 0.0, 0, {{0.0, DPS1_PRES_2A_VAL_LSB}, ResistorDef}};   // index, dval & ival unused
  RangeValue const rangeValuesPowerPresLT2A { 0, 0.0, 0, {{0.0, DPS1_PRES_LT2A_VAL_LSB}, ResistorDef}}; // index, dval & ival unused
  RangeValue const rangeValuesPower         { 0, 0.0, 0, {{0.0, DPS1_POWER_LSB}, ResistorDef}};         // index, dval & ival unused
  double const DPS1_IQ(convertInt2Double(DPS1_DAC_I_ADJ_VAL_RESET, rangeValuesCI.lsb));
  double const DPS1_VOH(convertInt2Double(DPS1_VOH_VAL_RESET, rangeValuesPowerVOH.lsb));
  double const DPS1_PRES_8A(convertInt2Double(DPS1_PRES_8A_VAL_RESET, rangeValuesPowerPres8A.lsb));
  double const DPS1_PRES_2A(convertInt2Double(DPS1_PRES_2A_VAL_RESET, rangeValuesPowerPres2A.lsb));
  double const DPS1_PRES_LT2A(convertInt2Double(DPS1_PRES_LT2A_VAL_RESET, rangeValuesPowerPresLT2A.lsb));

  class DPS1_PR_OVERPOWER_SETUP_DIAG : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_PR_OVERPOWER_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {
    }

 //   bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:
  };

  // Board & Channel Power support (Used by GDT)

  class DPS1_PR_READ_POWER: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_PR_READ_POWER(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {
    }

    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT& value);

  private:
  };

  double const DPS1_MIN_POWER_LIMIT(convertInt2Double(0, rangeValuesPower.lsb));
#ifdef DPS1_USE_XDB_POWER_FACTORS
  double const DPS1_POWER_LIMIT(convertInt2Double(DPS1_PWR_LIMIT_VAL_RESET, rangeValuesPower.lsb));
#else
  double const DPS1_POWER_LIMIT(convertInt2Double(DPS1_SW_POWER_LIMIT, rangeValuesPower.lsb));
#endif
  double const DPS1_MAX_POWER_LIMIT(convertInt2Double(PWR_LIMIT_PWR_LIMIT, rangeValuesPower.lsb));  // TODO - should this be based on DPS1_PWR_LIMIT_VAL_RESET + guardband?

  // Initialize

  class DPS1_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:
    DPS1_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        DPS1_PR_ALARM_STATUS  *prAlarmStatus, DPS1_PR_CONNECT_SETUP *prConnectSetup, DPS1_PR_FLOAT_PM1D_IF      *prCompensationVCLoad,
        DPS1_PR_FLOAT_PM1D_IF *prClampISrc,   DPS1_PR_GATE_STATE    *prGateState,    DPS1_PR_MEASURE_INITIALIZE *prMeasureInitialize,
        DPS1_PR_KELVIN_ALARM_SETUP *prKelvinAlarm, DPS1_PR_FLOAT_PM1D *prConfigV)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags),
        prAlarmStatus(prAlarmStatus), prConnectSetup(prConnectSetup), prCompensationVCLoad(prCompensationVCLoad),
        prClampISrc(prClampISrc), prGateState(prGateState), prMeasureInitialize(prMeasureInitialize), prKelvinAlarm(prKelvinAlarm), prConfigV(prConfigV) {}

    void Write(utl_IPinML const &pins, int const &value);

  private:
    DPS1_PR_ALARM_STATUS        *prAlarmStatus;
    DPS1_PR_CONNECT_SETUP       *prConnectSetup;
    DPS1_PR_FLOAT_PM1D_IF       *prCompensationVCLoad;
    DPS1_PR_FLOAT_PM1D_IF       *prClampISrc;
    DPS1_PR_GATE_STATE          *prGateState;
    DPS1_PR_MEASURE_INITIALIZE  *prMeasureInitialize;
    DPS1_PR_KELVIN_ALARM_SETUP  *prKelvinAlarm;
    DPS1_PR_FLOAT_PM1D          *prConfigV;
  };

  // PinType
  class DPS1_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
  {
  public:
    DPS1_PIN_TYPE_INTERPRETER(UTL_DRIVER *driver, int hwType, int maxRsrcPerBucket,
                              DPS1_PR_FLOAT_PM1D    *prConfigV,
                              UTL_PROPERTY_FLOAT_PM1D *prConfigVabd,
                              DPS1_PR_FLOAT_PM1D_IF *prConfigI,
                              UTL_PROPERTY_FLOAT_PM1D *prConfigIabd,
                              DPS1_PR_FLOAT_PM1D_IF *prClampISink,
                              DPS1_PR_FLOAT_PM1D_IF *prClampISrc,
                              DPS1_PR_FLOAT_PM1D_IF *prMeasureIRange,
                              DPS1_PR_FLOAT_PM1D_IF *prMeasureSamplePeriod,
                              DPS1_PR_FLOAT_PM1D_IF *prCompensationVCLoad,
                              UTL_PROPERTY_FLOAT_PM1D *prGangIfactor,
                              UTL_PROPERTY_FLOAT_PM1D *prUngangedMaxIhw) :
      VI_PIN_TYPE_INTERPRETER(driver, hwType),
      prConfigV(prConfigV), prConfigVabd(prConfigVabd), prConfigI(prConfigI), prConfigIabd(prConfigIabd), prClampISink(prClampISink), prClampISrc(prClampISrc),
      prMeasureIRange(prMeasureIRange), prMeasureSamplePeriod(prMeasureSamplePeriod), prCompensationVCLoad(prCompensationVCLoad), prGangIfactor(prGangIfactor),
      prUngangedMaxIhw(prUngangedMaxIhw) {
    }
    ~DPS1_PIN_TYPE_INTERPRETER() {
    }

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  private:
    Core::SitelessHwResource rsrcDps1Native;
    DPS1_PR_FLOAT_PM1D    *prConfigV;
    UTL_PROPERTY_FLOAT_PM1D *prConfigVabd;
    DPS1_PR_FLOAT_PM1D_IF *prConfigI;
    UTL_PROPERTY_FLOAT_PM1D *prConfigIabd;
    DPS1_PR_FLOAT_PM1D_IF *prClampISink;
    DPS1_PR_FLOAT_PM1D_IF *prClampISrc;
    DPS1_PR_FLOAT_PM1D_IF *prMeasureIRange;
    DPS1_PR_FLOAT_PM1D_IF *prMeasureSamplePeriod;
    DPS1_PR_FLOAT_PM1D_IF *prCompensationVCLoad;
    UTL_PROPERTY_FLOAT_PM1D *prGangIfactor;
    UTL_PROPERTY_FLOAT_PM1D *prUngangedMaxIhw;

    DPS1_PIN_TYPE_INTERPRETER(DPS1_PIN_TYPE_INTERPRETER const &) = delete;
    DPS1_PIN_TYPE_INTERPRETER &operator=(DPS1_PIN_TYPE_INTERPRETER const &) = delete;
  };

  // Config

  class DPS1_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DPS1_PR_CONFIG_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        DPS1_PR_CONNECT_PATH  *prConnectPath, DPS1_PR_GATE_STATE      *prGateState,    DPS1_PR_FLOAT_PM1D    *prConfigV,            UTL_PROPERTY_FLOAT_PM1D *prConfigVabd,
        DPS1_PR_FLOAT_PM1D_IF *prConfigI,     UTL_PROPERTY_FLOAT_PM1D *prConfigIabd,   DPS1_PR_FLOAT_PM1D_IF *prClampISink,         DPS1_PR_FLOAT_PM1D_IF   *prClampISrc,
        DPS1_PR_FLOAT_PM1D    *prForceVRange, DPS1_PR_MEASURE_SETUP   *prmeasureSetup, DPS1_PR_FLOAT_PM1D_IF *prCompensationVCLoad, UTL_PROPERTY_FLOAT_PM1D *prGangIfactor,
        UTL_PROPERTY_FLOAT_PM1D *prUngangedMaxIhw)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), prConnectPath(prConnectPath), prGateState(prGateState), prConfigV(prConfigV), prConfigVabd(prConfigVabd),
        prConfigI(prConfigI), prConfigIabd(prConfigIabd), prClampISink(prClampISink), prClampISrc(prClampISrc), prForceVRange(prForceVRange),
        prmeasureSetup(prmeasureSetup), prCompensationVCLoad(prCompensationVCLoad), prGangIfactor(prGangIfactor), prUngangedMaxIhw(prUngangedMaxIhw)
    {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  private:
    DPS1_PR_CONNECT_PATH  *prConnectPath;
    DPS1_PR_GATE_STATE    *prGateState;
    DPS1_PR_FLOAT_PM1D    *prConfigV;
    UTL_PROPERTY_FLOAT_PM1D *prConfigVabd;
    DPS1_PR_FLOAT_PM1D_IF *prConfigI;
    UTL_PROPERTY_FLOAT_PM1D *prConfigIabd;
    DPS1_PR_FLOAT_PM1D_IF *prClampISink;
    DPS1_PR_FLOAT_PM1D_IF *prClampISrc;
    DPS1_PR_FLOAT_PM1D    *prForceVRange;
    DPS1_PR_MEASURE_SETUP *prmeasureSetup;
    DPS1_PR_FLOAT_PM1D_IF *prCompensationVCLoad;
    UTL_PROPERTY_FLOAT_PM1D *prGangIfactor;
    UTL_PROPERTY_FLOAT_PM1D *prUngangedMaxIhw;

    bool validatePin(utl_IPinMLIter const &pinItr, const enum UTL_VI_CONFIG_SETUP_TASK task, int const gangFactor, RsrcUsedMap const &lrsrcUsedMap) const;
    void setHWState(Core::Register &reg, Core::Resource const &rsrc, double cisrc, double mirange);
  };
}

int DPS1_DRIVER::hwTypeNative(0);
int DPS1_DRIVER::hwTypeDps16Compa(0);

// Singleton pattern for thread safety and destruction safety:
std::recursive_mutex &GetMtx() { return mtx(); }
LTXC::Core::SitelessHwResource &GetRsrcDps16Compa() { return rsrcDps16Compa; }
LTXC::Core::SitelessHwResource &GetRsrcMasterGang() { return rsrcMasterGang; }
int GetGangMultiplier(LTXC::Core::ResourceItem const &rsrcItem) { return getGangMultiplier(rsrcItem); }
GangRsrcMap &GetGangRsrcMap() { return gangRsrcMap; }

int DPS1_DRIVER::GetHardwareType(char const* hwTypeName)
{
  if ( NULL != hwTypeName ) {
    if ( 0 == strcmp(hwTypeName, LTXC::UTL_PHX_HWTYPE_DPS1) )
      return hwTypeNative;
    else if ( 0 == strcmp(hwTypeName, LTXC::UTL_PHX_HWTYPE_DPS1_AS_DPS16) )
      return hwTypeDps16Compa;
  }
  return(-1);
}

//**************************************************************************************************
namespace {
  // DPS1 is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class DPS1Factory : public UTL_DRIVER_MANAGER::PluginFactory<DPS1_DRIVER> {
  public:
    DPS1Factory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<DPS1_DRIVER>(DPS1_VI::DRIVER_NAME) {
      propMgr = getPropertyManager();
    }
    ~DPS1Factory() {}
  };
  DPS1Factory myFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************

// constructor creates single object
DPS1_DRIVER::DPS1_DRIVER() :
  UTL_DRIVER(DPS1_VI::DRIVER_NAME, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // register all supported hardware types
  if(const char* env_p = std::getenv("UPDATE_TEST"))
  {
      std::cout << "DPS1 UPDATED" << std::endl;
  }
  hwTypeNative = RegisterHardwareType(UTL_PHX_HWTYPE_DPS1);
  hwTypeDps16Compa = RegisterHardwareType(UTL_PHX_HWTYPE_DPS1_AS_DPS16);
#ifdef DPS1_DEBUG
  std::cout << "DPS1_DRIVER::hwTypeNative = " << hwTypeNative << ", DPS1_DRIVER::hwTypeDps16Compa = " << hwTypeDps16Compa << std::endl;
#endif
}

DPS1_DRIVER::~DPS1_DRIVER()
{
  if (&indexerDef != indexerBoard) {
    delete indexerBoard;
    indexerBoard = &indexerDef;
  }
}

void DPS1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string boardName(Core::TesterBusIf().getSystemConfiguratorName());
  if (boardName.empty() || boardName.compare("PHX"))
    return; // no tester type found (when no user_config)
  // BoardIDs is defined in the driver base class.
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_DPS1);
}

void DPS1_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // Determine tester type.
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  bool const isUds(UTL_DRIVER_MANAGER::IsUDSProgram());

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.BoardName    = UTL_PHX_BOARD_NAME_DPS1;
    boardInfo.PartNumber   = "979-1652";
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;

    // Register the resource descriptors
    // - for Diagnostics, do not register any resources for the DPS16 Compatible support
    int const numViHwTypesToHandle(isUds ? 1 : 2);
    for ( int item(0); item < numViHwTypesToHandle; ++item ) {
      int const hwType((0 == item) ? hwTypeNative : hwTypeDps16Compa);
      boardInfo.HardwareType = hwType;
      UTL_RESOURCE_DESCRIPTOR *rsrcs(new UTL_RESOURCE_ANALOG_DESCRIPTOR((0 == item) ? UTL_PHX_HWTYPE_DPS1 : UTL_PHX_HWTYPE_DPS1_AS_DPS16,
                                                                       MAX_RESOURCES_PER_BOARD_DPS1, 1, RESOURCE_CHANNEL_OFFSET, EVc_AnalogPin, PINTYPE_VI_PIN));
      rsrcs->AddHardwareType(hwType, boardInfo);
      rsrcs->SetPrefix("VI");
      RegisterResource(rsrcs);
    }
  }

  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int const maxRsrcPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD_DPS1);
  Core::Resource dps1Rsrcs(UTL_PHX_HWTYPE_DPS1);
  indexerBoard = new DPS1PinIndexer(dps1Rsrcs.getInstrTypeInfo());

  // Properties that perform a read need the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS until the method can be re-implemented to avoid
  // performing the read so that bus sequences will not be precluded from using the property with DPS1 resources. Methods that depend
  // on Status Poller reads are allowed to be used in bus sequences.

  // criteria for a property to be UTL_PROPERTY_THREAD_SAFE:
  //  - default is not thread safe
  //  - thread safe only for properties that modify hardware with (potentially) at least 2 register accesses
  // Thus not thread safe for noop props, sw only props (cache only...), one reg access props

#if 0
// UTL_PROPERTY_THREAD_SAFE can not be used for properties that use indexerBoard until SPR 155663 is fixed.
// UTL_PROPERTY_THREAD_SAFE can not be used for properties that use UTL_SERIALIZER until the root cause of SPR 166884 is fixed.
#define USE_THREAD_SAFE  UTL_PROPERTY_THREAD_SAFE
#else
#define USE_THREAD_SAFE  UTL_PROPERTY_NORMAL
#endif

  // local caches
  UTL_PROPERTY_FLOAT_PM1D *prChanPowerUsed(new UTL_PROPERTY_FLOAT_PM1D(DPS1_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, 0.0));  // unganged value ala PWR_CH register
  DPS1_PR_FLOAT_PM1D *prBoardPowerUsed(new DPS1_PR_FLOAT_PM1D(DPS1_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, 0, DPS1_MIN_POWER_LIMIT, DPS1_MAX_POWER_LIMIT, DPS1_MIN_POWER_LIMIT, *indexerBoard));
  // local cache of pintype constraints after pin type interpreter processing of adapterboard info
  UTL_PROPERTY_FLOAT_PM1D *prConfigIabd(new UTL_PROPERTY_FLOAT_PM1D(DPS1_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, DPS1_CLAMPI_SRC_MAX));
  UTL_PROPERTY_FLOAT_PM1D *prConfigVabd(new UTL_PROPERTY_FLOAT_PM1D(DPS1_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, DPS1_FORCEV_MAX));
  // local cache of max current per channel used to determine the number of channels to be ganged together
  UTL_PROPERTY_FLOAT_PM1D *prGangIfactor(new UTL_PROPERTY_FLOAT_PM1D(DPS1_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, DPS1_CLAMPI_SRC_MAX));
  UTL_PROPERTY_FLOAT_PM1D *prUngangedMaxIhw(new UTL_PROPERTY_FLOAT_PM1D(DPS1_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, DPS1_CLAMPI_SRC_MAX));
  UTL_PROPERTY_FLOAT_PM1D *prLastMIGang(0);
  if (isUds)
    prLastMIGang = new UTL_PROPERTY_FLOAT_PM1D(DPS1_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, DPS1_MEASURE_INVALID_DEF);

  // Config
  // These are basically cache-only properties. There are no user APIs that call CONFIG_I, CONFIG_V or CONFIG_MODE directly.
  // prConfigI is gang aware but is used as cache only. Cache is typically set once only in DPS1_PIN_TYPE_INTERPRETER, thus property should not depend on gang.
  // Note that the cache can also get updated from a dynamic ganging request that comes through the DPS1_PR_CONFIG_SETUP.
  DPS1_PR_FLOAT_PM1D_IF *prConfigI(new DPS1_PR_FLOAT_PM1D_IF(VI_PR_CONFIG_I, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket,
                                                             DPS1_CLAMPI_SRC_MIN, DPS1_CLAMPI_SRC_MAX, // dps1
                                                             DPS1_CLAMPI_SRC_MIN, DPS16_CLAMPI_SRC_MAX, // dps16
                                                             DPS1_CLAMPI_SRC_MAX, DPS16_CLAMPI_SRC_MAX, indexerDef, false, true));
  RegisterProperty(prConfigI);
  DPS1_PR_FLOAT_PM1D *prConfigV(new DPS1_PR_FLOAT_PM1D(VI_PR_CONFIG_V, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxRsrcPerBucket, DPS1_FORCEV_MIN, DPS1_FORCEV_MAX, DPS1_FORCEV_MAX));
  RegisterProperty(prConfigV);
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE>(VI_PR_CONFIG_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE), 0, VI_CONFIG_CONTINUOUS, *indexerBoard, {VI_CONFIG_CONTINUOUS, VI_CONFIG_PULSED}));
  // VI_PR_CONFIG_SETUP registered after all other dependent properties that it uses.

  // Connect
  // These are cache-only properties. There are no user APIs that call CONNECT_PATH or CONNECT_MODE directly.
  DPS1_PR_CONNECT_PATH *prConnectPath(new DPS1_PR_CONNECT_PATH(VI_PR_CONNECT_PATH, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxRsrcPerBucket, VI_DISCONNECTED, indexerDef, {VI_TO_DUT, VI_DISCONNECTED}));
  RegisterProperty(prConnectPath);
  RegisterProperty(new DPS1_PR_CONNECT_MODE(VI_PR_HS_CONNECT_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, VI_MODE_REMOTE, indexerDef, {VI_MODE_REMOTE}));
  RegisterProperty(new DPS1_PR_CONNECT_MODE(VI_PR_LS_CONNECT_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE), 0, VI_MODE_REMOTE, indexerDef, {VI_MODE_REMOTE}));
  DPS1_PR_CONNECT_SETUP *prConnectSetup(new DPS1_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | USE_THREAD_SAFE), prConnectPath));
  RegisterProperty(prConnectSetup);
  RegisterProperty(new DPS1_PR_SURETEST_SUPPORT(VI_PR_SURETEST_SUPPORT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE), prConnectPath));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE>(VI_PR_SWITCH_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE), 0, VI_SWITCH_HOT, *indexerBoard, {VI_SWITCH_AUTO, VI_SWITCH_HOT}));

  // Trigger
  DPS1_PR_TRIGGER_STATE *prMtrigStateStart(new DPS1_PR_TRIGGER_STATE(VI_PR_MEASURE_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, CONNECT_OFF, *indexerBoard));
  RegisterProperty(prMtrigStateStart);
  DPS1_PR_TRIGGER_STATE *prMtrigStateStep(new DPS1_PR_TRIGGER_STATE(VI_PR_MEASURE_TRIGGER_STATUS_STEP,  UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, CONNECT_OFF, *indexerBoard));
  RegisterProperty(prMtrigStateStep);
  DPS1_PR_TRIGGER_SYNCREF *prMtrigSyncRefStart(new DPS1_PR_TRIGGER_SYNCREF(VI_PR_MEASURE_TRIGGER_SYNCREF_START, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, "", *indexerBoard));
  RegisterProperty(prMtrigSyncRefStart);
  DPS1_PR_TRIGGER_SYNCREF *prMtrigSyncRefStep(new DPS1_PR_TRIGGER_SYNCREF(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,  UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, "", *indexerBoard));
  RegisterProperty(prMtrigSyncRefStep);
  DPS1_PR_INT_PM1D *prMtrigSyncLineStart(new DPS1_PR_INT_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, DPS1_SYNCLINE_MIN, DPS1_SYNCLINE_MAX, DPS1_SYNCLINE_DEF, *indexerBoard));
  RegisterProperty(prMtrigSyncLineStart);
  DPS1_PR_INT_PM1D *prMtrigSyncLineStep(new DPS1_PR_INT_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP , UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, DPS1_SYNCLINE_MIN, DPS1_SYNCLINE_MAX, DPS1_SYNCLINE_DEF, *indexerBoard));
  RegisterProperty(prMtrigSyncLineStep);
  DPS1_PR_TRIGGER_SETUP *prTriggerSetup(new DPS1_PR_TRIGGER_SETUP(VI_PR_TRIGGER_CONNECT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | USE_THREAD_SAFE),
                                                                  prMtrigStateStart, prMtrigStateStep, prMtrigSyncRefStart, prMtrigSyncRefStep, prMtrigSyncLineStart, prMtrigSyncLineStep));
  RegisterProperty(prTriggerSetup);

  // Clamps
  // TODO - prClampISink is gang aware but is used as cache only. Cache is set once only in DPS1_PIN_TYPE_INTERPRETER, thus property should not depend on gang.
  DPS1_PR_FLOAT_PM1D_IF *prClampISink(new DPS1_PR_FLOAT_PM1D_IF(VI_PR_ICLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket,
                                                                DPS1_CLAMPI_SINK_MIN, DPS1_CLAMPI_SINK_MAX, // dps1
                                                                DPS16_CLAMPI_SINK_MIN, DPS1_CLAMPI_SINK_MAX, // dps16
                                                                DPS1_CLAMPI_SINK_DEF, DPS16_CLAMPI_SINK_DEF,
                                                                indexerDef, true));
  RegisterProperty(prClampISink);
  DPS1_PR_FLOAT_PM1D_IF *prClampISrc(new DPS1_PR_FLOAT_PM1D_IF(VI_PR_ICLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket,
                                                               DPS1_CLAMPI_SRC_MIN, DPS1_CLAMPI_SRC_MAX, // dps1
                                                               DPS1_CLAMPI_SRC_MIN, DPS16_CLAMPI_SRC_MAX, // dps16
                                                               DPS1_CLAMPI_SRC_DEF, DPS1_CLAMPI_SRC_DEF,
                                                               indexerDef, true));
  RegisterProperty(prClampISrc);
  // DPS1x has no VCLAMPs, but these properties was added so that we can test the pin type parameters (as noop)
  RegisterProperty(new DPS1_PR_FLOAT_PM1D(VI_PR_VCLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, DPS1_FORCEV_MIN, DPS1_FORCEV_MIN, DPS1_FORCEV_MIN));
  RegisterProperty(new DPS1_PR_FLOAT_PM1D(VI_PR_VCLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, DPS1_FORCEV_MIN, DPS1_FORCEV_MAX, DPS1_FORCEV_MIN));

  // Force
  RegisterProperty(new DPS1_PR_FORCEI_SETUP(VI_PR_FORCEI_SETUP, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty(new DPS1_PR_FORCE_TYPE(VI_PR_FORCE_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, VI_FORCE_V));
  DPS1_PR_FLOAT_PM1D *prForceV(new DPS1_PR_FLOAT_PM1D(VI_PR_VFORCE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, DPS1_FORCEV_MIN, DPS1_FORCEV_MAX, DPS1_FORCEV_DEF));
  RegisterProperty(prForceV);
  DPS1_PR_FLOAT_PM1D *prForceVRange(new DPS1_PR_FLOAT_PM1D(VI_PR_VFORCE_RANGE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, DPS1_FORCEV_MIN, DPS1_FORCEV_MAX, DPS1_FORCEV_RANGE_DEF));
  RegisterProperty(prForceVRange);

  // VI_PR_GATE_STATE registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  DPS1_PR_GATE_STATE *prGateState(new DPS1_PR_GATE_STATE(VI_PR_GATE_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | USE_THREAD_SAFE),
                                                         maxRsrcPerBucket, VI_GATE_OFF_LOZ, prForceV, prForceVRange, indexerDef, {VI_GATE_ON, VI_GATE_OFF_LOZ}));
  RegisterProperty(prGateState);

  // Measure
  DPS1_PR_MEASURE_METHOD *prMeasureMethod(new DPS1_PR_MEASURE_METHOD(VI_PR_MEASURE_METHOD, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), MEASURE_PARALLEL, {MEASURE_PARALLEL, MEASURE_SERIAL}));
  RegisterProperty(prMeasureMethod);
  UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, DPS1_MEASURE_INVALID_DEF));
  RegisterProperty(prMeasureInvalid);
  DPS1_PR_FLOAT_PM1D *prMeasureVRange(new DPS1_PR_FLOAT_PM1D(VI_PR_MEASURE_VRANGE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, DPS1_MEASURE_VRANGE_MIN, DPS1_MEASURE_VRANGE_MAX, DPS1_MEASURE_VRANGE_DEF));
  RegisterProperty(prMeasureVRange);

  DPS1_PR_FLOAT_PM1D_IF *prMeasureIRange(new DPS1_PR_FLOAT_PM1D_IF(VI_PR_MEASURE_IRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket,
                                                                   DPS1_MEASURE_IRANGE_MIN, DPS1_MEASURE_IRANGE_MAX, // dps1
                                                                   DPS1_MEASURE_IRANGE_MIN, DPS16_MEASURE_IRANGE_MAX, // dps16
                                                                   DPS1_MEASURE_IRANGE_DEF, DPS16_MEASURE_IRANGE_DEF,
                                                                   indexerDef, true));
  RegisterProperty(prMeasureIRange);
  DPS1_PR_MEASURE_CLEAR *prMeasureClear(new DPS1_PR_MEASURE_CLEAR(VI_PR_MEASURE_CLEAR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | USE_THREAD_SAFE), prTriggerSetup));
  RegisterProperty(prMeasureClear);
  DPS1_PR_MEASURE_TYPE *prMeasureType(new DPS1_PR_MEASURE_TYPE(VI_PR_MEASURE_TYPE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_MEASURE_I, indexerDef, {VI_MEASURE_I, VI_MEASURE_V}));
  RegisterProperty(prMeasureType);
  DPS1_PR_MEASURE_MODE *prMeasureMode(new DPS1_PR_MEASURE_MODE(VI_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_MEASURE_AVERAGE, *indexerBoard, {VI_MEASURE_SAMPLES, VI_MEASURE_AVERAGE}));
  RegisterProperty(prMeasureMode);
  RegisterProperty(prMeasureAvgCount = new DPS1_PR_UNSIGNED_PM1D(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, DPS1_MEASURE_AVGCOUNT_MIN, DPS1_MEASURE_AVGCOUNT_MAX, DPS1_MEASURE_AVGCOUNT_DEF, *indexerBoard));
  RegisterProperty(prMeasureSamples = new DPS1_PR_UNSIGNED_PM1D(VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, DPS1_MEASURE_SAMPLES_MIN, DPS1_MEASURE_SAMPLES_MAX, DPS1_MEASURE_SAMPLES_DEF, *indexerBoard));
  DPS1_PR_FLOAT_PM1D_IF *prMeasureSamplePeriod(new DPS1_PR_FLOAT_PM1D_IF(VI_PR_MEASURE_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket,
                                                                         DPS1_MEASURE_SAMPLE_PERIOD_MIN, DPS1_MEASURE_SAMPLE_PERIOD_MAX, // dps1
                                                                         DPS16_MEASURE_SAMPLE_PERIOD_MIN, DPS16_MEASURE_SAMPLE_PERIOD_MAX, // dps16
                                                                         DPS1_MEASURE_SAMPLE_PERIOD_DEF, DPS16_MEASURE_SAMPLE_PERIOD_DEF, *indexerBoard));
  RegisterProperty(prMeasureSamplePeriod);
  RegisterProperty(new DPS1_PR_MEASURE_FILTER_TYPE(VI_PR_MEASURE_FILTER_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, VI_FILTER_LOW_PASS, indexerDef, {VI_FILTER_BYPASS, VI_FILTER_LOW_PASS}));
  DPS1_PR_FLOAT_PM1D *prMeasureFilterFreq(new DPS1_PR_FLOAT_PM1D(VI_PR_MEASURE_FILTER_FREQUENCY, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, DPS1_MEASURE_FILTER_FREQ_MIN, DPS1_MEASURE_FILTER_FREQ_MAX, DPS1_MEASURE_FILTER_FREQ_DEF));
  RegisterProperty(prMeasureFilterFreq);
  // prforceVSetup must be global because of circular dependency with prGateState
  prforceVSetup = new DPS1_FORCEV_SETUP(VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | USE_THREAD_SAFE),
                                        prGateState, prForceV, prForceVRange, prClampISrc, prMeasureIRange, prGangIfactor);
  RegisterProperty(prforceVSetup);
  // VI_PR_MEASURE_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  DPS1_PR_MEASURE_SETUP *prmeasureSetup(new DPS1_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | USE_THREAD_SAFE),
                                                                  prMeasureMethod, prMeasureType, prMeasureMode, prMeasureVRange, prMeasureIRange, prMeasureSamplePeriod, prMeasureFilterFreq, prTriggerSetup, prConfigI));
  RegisterProperty(prmeasureSetup);
  // TODO - Confirm  UTL_PROPERTY_THREAD_SAFE usage for DPS1_PR_MEASURE_INITIALIZE
  DPS1_PR_MEASURE_INITIALIZE *prMeasureInitialize(new DPS1_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | USE_THREAD_SAFE),
                                                                                 prMeasureClear, prmeasureSetup, prMeasureFilterFreq, prMeasureInvalid, prLastMIGang));
  RegisterProperty(prMeasureInitialize);
  UTL_PROPERTY_DESCRIPTION usageFlags(static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE));
  RegisterProperty(new DPS1_PR_READ_MEASURE_COUNT(VI_PR_READ_MEASURE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(usageFlags | USE_THREAD_SAFE), 0));
#ifndef DPS1_DEBUG_CAPTURE
  UTL_PROPERTY_DESCRIPTION readUsageFlags(static_cast<UTL_PROPERTY_DESCRIPTION>(usageFlags | UTL_PROPERTY_THREAD_SAFE));
#else
  UTL_PROPERTY_DESCRIPTION readUsageFlags(usageFlags);
#endif
  RegisterProperty(new DPS1_PR_READ_MEASURE_AVERAGE(VI_PR_READ_MEASURE_AVERAGE, readUsageFlags, 0, prmeasureSetup, prMeasureInvalid, prLastMIGang));
  RegisterProperty(new DPS1_PR_READ_MEASURE_SAMPLES(VI_PR_READ_MEASURE_SAMPLES, readUsageFlags, prmeasureSetup, prMeasureInvalid));

  // Ripple - none

  // Ammeter & Load Compensation
  RegisterProperty(new UTL_PROPERTY_INT_PINML(VI_PR_DEFAULT_BANDWIDTH, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  // prCompensationVCLoad is gang aware but is used as cache only. Cache is set in DPS1_PIN_TYPE_INTERPRETER and by user. Property should not depend on gang.
  DPS1_PR_FLOAT_PM1D_IF *prCompensationVCLoad(new DPS1_PR_FLOAT_PM1D_IF(VI_PR_COMPENSATIONV_CLOAD, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket,
                                                                        DPS1_VCLOAD_MIN,  DPS1_VCLOAD_MAX, // dps1
                                                                        DPS16_VCLOAD_MIN, DPS16_VCLOAD_MAX, // dps16
                                                                        DPS1_VCLOAD_DEF,  DPS16_VCLOAD_DEF,
                                                                        indexerDef, true));
  RegisterProperty(prCompensationVCLoad);
  DPS1_PR_COMPENSATIONV_TYPE *prCompensationVType(new DPS1_PR_COMPENSATIONV_TYPE(VI_PR_COMPENSATIONV_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, VI_COMP_MIN_OVERSHOOT, *indexerBoard, {VI_COMP_MIN_RISE_TIME, VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT}));
  RegisterProperty(prCompensationVType);
  RegisterProperty(new DPS1_PR_BANDWIDTHV_SETUP(VI_PR_BANDWIDTHV_SETUP, UTL_PROPERTY_WRITE_ONLY, prCompensationVCLoad, prCompensationVType));

  // Waveform - none
  // Transient Detect - none

  // Miscellaneous Instructions
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>(VI_PR_ACCURACY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, VI_ACCURACY_HIGH, *indexerBoard, {VI_ACCURACY_HIGH, VI_ACCURACY_LOW}));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_VRAIL_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, DPS1_FORCEV_MAX));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_VRAIL_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, DPS1_FORCEV_MIN));
  // TODO - Debug why ReadAlarms() crashes when UTL_PROPERTY_THREAD_SAFE is specified
  DPS1_PR_ALARM_STATUS *prAlarmStatus(new DPS1_PR_ALARM_STATUS(VI_PR_ALARM_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE /*| USE_THREAD_SAFE*/)));
  RegisterProperty(prAlarmStatus);
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_DUTY_CYCLE_CREDIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), 0, 1.0));
  RegisterProperty(new DPS1_PR_RAILSV_SETUP(VI_PR_RAILSV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(prTimeout = new DPS1_PR_TIMEOUT(VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY, DPS1_TIMEOUT_MIN, DPS1_TIMEOUT_MAX, DPS1_TIMEOUT_DEF));
  RegisterProperty(new DPS1_PR_WAIT(VI_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxRsrcPerBucket));
  RegisterProperty(new DPS1_PR_WAIT_FOR_CHARGE(VI_PR_WAIT_FOR_CHARGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, false));
  DPS1_PR_FLOAT_PM1D *prKelvinAlarmThreshold(new DPS1_PR_FLOAT_PM1D(VI_PR_KELVIN_ALARM_THRESHOLD, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, DPS1_KELVIN_ALARM_THRESHOLD_MIN, DPS1_KELVIN_ALARM_THRESHOLD_MAX, DPS1_KELVIN_ALARM_THRESHOLD_DEF));
  RegisterProperty(prKelvinAlarmThreshold);
  DPS1_PR_KELVIN_ALARM_SETUP *prKelvinAlarm(new DPS1_PR_KELVIN_ALARM_SETUP(VI_PR_KELVIN_ALARM_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | USE_THREAD_SAFE), prKelvinAlarmThreshold));
  RegisterProperty(prKelvinAlarm);
  RegisterProperty(new DPS1_PR_READ_BOARD_TEMPERATURE(VI_PR_READ_TEMPERATURE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0));
  RegisterProperty(new DPS1_PR_READ_POWER(VI_PR_READ_POWER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));

  // Levels object and pin type support
  // Note - commented out the registration of the Levels Interpreter, Pin Type Interpreter and MCL Executive for the hwTypeDps16Compa since investigation showed they were not needed.
	//        Those lines were not deleted so that subsequent reading of the code would realize that these items were considered.
  RegisterProperty(new VI_LEVELS_INTERPRETER(this, hwTypeNative));
//RegisterProperty(new VI_LEVELS_INTERPRETER(this, hwTypeDps16Compa));
  DPS1_PIN_TYPE_INTERPRETER *prPinTypeNative(new DPS1_PIN_TYPE_INTERPRETER(this, hwTypeNative, maxRsrcPerBucket, prConfigV, prConfigVabd, prConfigI, prConfigIabd, prClampISink, prClampISrc, prMeasureIRange, prMeasureSamplePeriod, prCompensationVCLoad, prGangIfactor, prUngangedMaxIhw));
  RegisterProperty(prPinTypeNative);
//DPS1_PIN_TYPE_INTERPRETER *prPinTypeDps16Compa(new DPS1_PIN_TYPE_INTERPRETER(this, hwTypeDps16Compa, maxRsrcPerBucket, prConfigV, prConfigVabd, prConfigI, prConfigIabd, prClampISink, prClampISrc, prMeasureIRange, prMeasureSamplePeriod, prCompensationVCLoad, prGangIfactor, prUngangedMaxIhw));
//RegisterProperty(prPinTypeDps16Compa);
  RegisterProperty(new VI_MCL_EXECUTIVE(this, hwTypeNative));
//RegisterProperty(new VI_MCL_EXECUTIVE(this, hwTypeDps16Compa));

  // Initialize
  RegisterProperty(new DPS1_PR_INITIALIZE(VI_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | USE_THREAD_SAFE),
                                          prAlarmStatus, prConnectSetup, prCompensationVCLoad, prClampISrc, prGateState, prMeasureInitialize, prKelvinAlarm, prConfigV));

  // TODO - Debug why Config Setup related API's sometimes crash when UTL_PROPERTY_THREAD_SAFE is specified
  RegisterProperty(new DPS1_PR_CONFIG_SETUP(VI_PR_CONFIG_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ /*| USE_THREAD_SAFE*/),
                                            prConnectPath, prGateState, prConfigV, prConfigVabd, prConfigI, prConfigIabd, prClampISink, prClampISrc, prForceVRange, prmeasureSetup, prCompensationVCLoad, prGangIfactor, prUngangedMaxIhw));

  // DCV properties. Register at the end since it may depend on apps properties
  if (isUds) {
    RegisterProperty(new DPS1_PR_READ_MEASURE_GANGED_DIAG(VI_PR_READ_MEASURE_GANGED_DIAG, usageFlags, prLastMIGang, prMeasureInvalid));
    RegisterProperty(new DPS1_PR_OVERPOWER_SETUP_DIAG(VI_PR_OVERPOWER_SETUP_DIAG, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE /*| USE_THREAD_SAFE*/)));
  }

  // DeviceSetup intialization should be done after all other properties are registed.
  initDeviceSetup(maxRsrcPerBucket * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());

  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new DPS1_VI_GDT_Instrument(*propMgr, hwTypeNative));
  if (!isUds)
    RegisterGDTInstrument(new DPS1_VI_GDT_Instrument(*propMgr, hwTypeDps16Compa));

  // Create the S/W Power Monitor
  pSwPowerMonitor = new DPS1_SW_POWER_MONITOR(prConnectSetup, prGateState, prForceV, prClampISrc, prMeasureIRange, prBoardPowerUsed, prChanPowerUsed);
}

void DPS1_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
#ifdef DPS1_DEBUG
  std::cout << "@ DPS1_DRIVER::ProcessEvent(" << event << ")" << std::endl;
#endif

  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    break; // hw already inited with config fullreset
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP: {
    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;) {
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    }
    // dps16 compatible and gang related caches will be initialized again in pin type interpreter
    // because it is called after UTL_DRIVER_EVENT_PROGRAM_PINMAP event
    // Do not init in post load because it is called after user Onload code

    // Reset internal properties
    pSwPowerMonitor->Reset();

    // Initialize Hardware
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource const allDps1(UTL_PHX_HWTYPE_DPS1);  // at this point UTL_PHX_HWTYPE_DPS1_AS_DPS16 has no associated resources
    Core::HWContext::ResourcePusher push(hwc, allDps1);
    // TODO need init hw here to sync with cache init?
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: { // = EOT
    if ( UTL_DRIVER_MANAGER::IsExtendedValidation() ) {
      PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
      if (allPins.Valid()) {
        Core::SiteHelper siteHelper(Core::ResourceManager::Reference().getLoadedSites()); // will cause testerbus LoadedSites to be used for the duration of this scope
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.DisableInvalidPins();
        iPins.SetFilter(GetHardwareType(UTL_PHX_HWTYPE_DPS1));
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
        Cosmos::BitMask slotPwrFaultMsk;

        // The idriver is called with no discernible resources, so operate on all known DPS1 resources from testerbus area
        Core::TesterBus::ErrorStatus estat;
        for (Core::InstrItemRsrcIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
          Core::Instrument &instr(itr.getInstrument());
#ifdef DPS1_DEBUG
          std::cout << "  @EOT DPS1_DRIVER Check & Clear Status Slot[" << instr.getSlotId() << "]" << std::endl;
#endif
          Core::HWContext::ResourcePusher push(hwc, *itr);
          instr.fastReset(hwc);
          instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
        }
        // Temp. code, till checkAndClearStatus() is called from system driver
        // Build the error message for reporting ErrorStatus
        bool hasError(false);
        std::ostringstream ostr;
        for (Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
          for (Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
            hasError = true;
            if (sitr->first < 0) ostr <<" System: 0x";
            else ostr <<" Slot[" << sitr->first << "]: 0x";
            ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
            if ( std::string::npos != mitr->second.find("PWR_SENSE") ) {
              // flag that this slot had a power fault and the caches for the pins associated with it need to be updated to match the hardware state
              slotPwrFaultMsk += sitr->first;
            }
          }
        }

        if (hasError) {
          if ( slotPwrFaultMsk.any() ) {
            utl_IPinML segPins(iPins);
            for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
              if ( slotPwrFaultMsk[segItr.getSlotId()] ) {
                segPins.FilterToTesterBusRsrc(*segItr);
                pSwPowerMonitor->UpdatePowerUsed(segPins, true);
              }
            }
          }

          // UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, ostr.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          std::cout << ostr.str().c_str() << std::endl;
        }
      }
    }
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
    break;

  case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED: {
    UTL_ErrorValueList errors;
#ifdef DPS1_DEBUG_TIME
    Cosmos::CpuTickTime time0;
#endif
    PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
    if ( allPins.Valid() ) {
      utl_IPinML iPins(UTL_GetInternalPinML(allPins));
      iPins.DisableInvalidPins();
      iPins.SetFilter(GetHardwareType(UTL_PHX_HWTYPE_DPS1));
      // Sync Power Monitor cached values (Chan & Board Power Used) from current values
      pSwPowerMonitor->UpdatePowerUsed(iPins);
      if ( true /* UTL_DRIVER_MANAGER::IsExtendedValidation() */ ) {
        std::unique_lock<std::recursive_mutex> lock(mtx());
        Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
        lock.unlock();
        // Check whether an overpower limit or fault condition occurred during the execution of the sequence.
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        double const pwrLimit(DPS1_POWER_LIMIT);
        bool needPwrFaultResetDelay(false);
        utl_IPinML segPins(iPins);
        for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
#ifdef DPS1_DEBUG_POWER_FAULT
          std::cout << "  @End of Sequence Execution, DPS1_DRIVER Power Check Slot[" << segItr.getSlotId() << "]" << std::endl;
#endif
          //reg.setResource(segItr.getFirstResourceItem()); // use single rsrcItem for speed
          Core::RegisterBus &regBus((*segItr).getRegisterBus());
          Core::HwStatus::ItemPtr pwr_alarm_ptr(regBus.getStatusItem("POWER_ALARM").get());
          bool pwr_alarm(pwr_alarm_ptr->isSet());
          Core::HwStatus::ItemPtr pwr_fault_ptr(regBus.getStatusItem("POWER_ERROR").get());
          bool pwr_fault(pwr_fault_ptr->isSet());
          segPins.FilterToTesterBusRsrc(*segItr);
          double const boardPowerUsed(pSwPowerMonitor->GetBoardPowerUsed(segPins.Begin()));
          if ( !pwr_alarm && hwc.isSimMode() && (pwrLimit < boardPowerUsed) ) {
            pwr_alarm = true;
          }
          if ( pwr_alarm || pwr_fault ) {
            std::ostringstream ostrSlot;
            ostrSlot << "Slot[/*" << segItr.getSlotId() << "*/]";
            StringS condition;
            if ( pwr_alarm && pwr_fault )
              condition = "GATE_ALARM & POWER_LIMIT_ALARM";
            else if ( pwr_alarm )
              condition = "POWER_LIMIT_ALARM";
            else
              condition = "GATE_ALARM";  // equivalent to PWR_SENSE reported by DPS1Board::checkAndClearStatus()
            errors.push_back(UTL_ErrorValueInfo(ostrSlot.str().c_str(), condition));
            bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(segItr.getFirstResourceItem()));
            pSwPowerMonitor->SetLowPowerState(segPins, isDps16Compa);
            if ( pwr_fault ) {
              reg.write(PWR_CSR, PWR_CSR_PD_RST);
              hwc.usDelay() |= reg.getTag(DPS1_PD_RST_DELAY).get();  // queue a 5ms wait
              needPwrFaultResetDelay = true;
            }
          }
        }
        if ( needPwrFaultResetDelay )
          hwc.usDelay().wait();  // allow 5ms to elapse from the time of the last PWR_CSR_PD_RST
      }
    }
#ifdef DPS1_DEBUG_TIME
    Cosmos::CpuTickTime time1;
    std::cout<<"NOTE => Check Power & Sync Power Monitor time(us) = " << (time1.time(time0)*1e6) << std::endl;
#endif
    if ( !errors.empty() ) {
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Abnormal power condition during execution of SEQ recording", NO_SITES, errors, __FILE__, __LINE__);
    }
    break;
  }
  case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
  case UTL_DRIVER_MESSAGE_SYNCBUS_FREE:
  case UTL_DRIVER_EVENT_POST_INITIALIZE:
  default:
    break;
  }
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Initialize                 ---------------------------
//-----------------------------------------------------------------------------------------------------

void DPS1_PR_INITIALIZE::Write(utl_IPinML const &pins, int const &value)
{
  int numPins(pins.GetNumPins());
  BoolM1D success(numPins);

  // Initialize the measurement subsystem - this may affect pins other than the specified pins
  // since various measurement elements are shared by all the pins on a board
  prMeasureInitialize->Write(pins, DPS1_ALL_MEAS_PROPERTIES);

  // Place the selected pins into Disconnected state (should be safe since we are switching a FET not a mechanical relay)
  prConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, VIConnectPathM1D(numPins, VI_DISCONNECTED), UTL_VOID, UTL_VOID));

  // Place the specified pins into GATE_OFF_LOZ state
  prGateState->Write(pins, VIGateStateM1D(numPins, VI_GATE_OFF_LOZ));

  // Set the Kelvin Alarm Threshold to its default value for each of the selected pins
  prKelvinAlarm->Write(pins, UTL_VI_KELVIN_ALARM_SETUP_STRUCT(UTL_SET_KELVIN_ALARM_THRESHOLD_TASK, FloatM1D(numPins, DPS1_KELVIN_ALARM_THRESHOLD_DEF), success));

  // Place the selected pins back to their default Compensation, Force Voltage, Range and IClamp values
  FloatM1D cLoad(numPins);
  const FloatM1D magnitude(numPins, DPS1_FORCEV_DEF);
  FloatM1D range(numPins);
  FloatM1D clampmax(numPins);
  FloatM1D clampmin(numPins);
  // adjust with dps16Compa and gang multiplier
  std::unique_lock<std::recursive_mutex> lock(mtx());
  Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
  lock.unlock();
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter cLoadItr(cLoad, pinItr);
  utl_IRWFloatM1DIter vrangeItr(range, pinItr);
  utl_IRWFloatM1DIter clampmaxItr(clampmax, pinItr);
  utl_IRWFloatM1DIter clampminItr(clampmin, pinItr);
  double const cLoadDefDps1 (prCompensationVCLoad->GetInitValue());
  double const cLoadDefDps16(prCompensationVCLoad->GetInitValue2());
  double const clampmaxDefDps1 (prClampISrc->GetInitValue());
  double const clampmaxDefDps16(prClampISrc->GetInitValue2());
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
    bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
    double const gangMultiplier(getGangMultiplier(rsrcItem));
    *vrangeItr = (!isDps16Compa && (prConfigV->GetCache(pinItr->GetInstance()) <= DPS1_FORCEV_MAX_HI)) ? DPS1_FORCEV_MAX_HI : DPS1_FORCEV_MAX;
    *cLoadItr = ((isDps16Compa) ? cLoadDefDps16 : cLoadDefDps1) * gangMultiplier;
    *clampmaxItr = ((isDps16Compa) ? clampmaxDefDps16 : clampmaxDefDps1) * gangMultiplier;
    *clampminItr = -*clampmaxItr;
  }
  prCompensationVCLoad->SetCache(pins, cLoad);
  prforceVSetup->Write(pins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, magnitude, range, clampmax, clampmin));
  // prClampISink is not user modifiable thus no need to reset

  // Reset the S/W Power Monitor for the boards associated with the specified pins (reduces accumulation of error for Board Power usage)
  pSwPowerMonitor->Reset(pins);

  // Clear any remaining alarms
  IntM1D alarmsM1D(numPins);
  IntS alarmsToClear(VI_ALARM_ALLBITS);
  UTL_VI_READALARM_STRUCT alarmStruct(alarmsToClear, alarmsM1D);
  prAlarmStatus->Read(pins, alarmStruct);
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Config                     ---------------------------
//-----------------------------------------------------------------------------------------------------

bool DPS1_PR_CONFIG_SETUP::validatePin(utl_IPinMLIter const &pinItr, const enum UTL_VI_CONFIG_SETUP_TASK task, int const gangFactor, RsrcUsedMap const &lrsrcUsedMap) const
{
  // Check DPS1x Native pins for validity
  // report an error if the pin is invalid for Dynamic Ganging
  const char *taskName((UTL_VI_SET_CONFIG_INDEPENDENT_TASK == task) ? "SetConfigIndependent" : "SetConfig");
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  std::ostringstream msg;
  UTL_ErrorValueList errors;

  if ( UTL_VI_SET_CONFIG_INDEPENDENT_TASK != task ) {
    unsigned pinTypeID((*pinItr).GetPinTypeID());
    if ( utl_PinSRec::MaxPinTypeID <= pinTypeID ) {
      msg << taskName << " - Invalid Pin Type specified";
      UTL_ReportError(UTL_ERR_INVALID_PIN, msg.str().c_str(), *pinItr, "Pin Type", UnsignedS(pinTypeID), __FILE__, __LINE__);
    } else {
      UTLPinTypeStruct ptStruct(pinTypeID);
      UTLPinType       pinType(ptStruct.PinTypeObjID);
      PintypeTypeS     basicPinType(pinType.GetBasicType());
      if ( PINTYPE_VI_PIN != basicPinType ) {
        msg << taskName << " - Invalid Pin Type specified, VI Pin is required";
        UTL_ReportError(UTL_ERR_INVALID_PIN, msg.str().c_str(), *pinItr, "Basic Pin Type", basicPinType, __FILE__, __LINE__);
      } else {
        UTLVIPinType pinTypeVi(pinType.GetVIPinType());
        if ( !pinTypeVi.Valid() ) {
          msg << taskName << " - Invalid VI Pin Type specified";
          UTL_ReportError(UTL_ERR_INVALID_PIN, msg.str().c_str(), *pinItr, errors, __FILE__, __LINE__);
        }
        else if ( 0 != (rsrcItem.getInstrRelativeId() % gangFactor) ) { // If the specified pin is not a valid master pin, then report an error
          msg << taskName << " - Detected an invalid master channel";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), *pinItr, "Gang Factor", IntS(gangFactor), __FILE__, __LINE__);
        }
        else if (pinTypeVi.CheckControlFlag(UTLVIPinType::AllowGanging)) {
          FloatS vMax(DPS1_FORCEV_MAX);
          Expression expr(pinType.GetMaxAbsExpr(PINTYPE_VOLTAGE));  // the max of abs(Min.PinVoltage) and abs(Max.PinVoltage)
          if ( expr.Valid() ) {
            vMax = expr.GetFloatValue().GetScalarValue();
            if ( vMax == UTL_VOID ) { // no user defined max voltage constraint for the pin type
              vMax = DPS1_FORCEV_MAX;
            }
          }
          double iccMaxHwDps1(((vMax != UTL_VOID) && (vMax.GetScalarValue() <= DPS1_FORCEV_MAX_HI)) ? DPS1_CLAMPI_SRC_MAX : DPS16_CLAMPI_SRC_MAX);
          FloatS iccMax(pinTypeVi.GetMaxAbsoluteCurrent());
          if ( (iccMax != UTL_VOID) && (iccMaxHwDps1 < iccMax.GetScalarValue()) ) { // user defined a current constraint
            // this pin is ganged from package tool; not valid to use with Dynamic Ganging
            msg << taskName << " - Invalid pin for dynamic ganging specified. Pin ganged by PackageTool.";
            UTL_ReportError(UTL_ERR_INVALID_PIN, msg.str().c_str(), *pinItr, errors, __FILE__, __LINE__);
          }
        }
      }
    }
  }
  if ( 0 == msg.tellp() ) {
    // SetConfigIndependent: Check the state of the specified pin (only the master resource ganged to it)
    // - If the specified pin is ganged via the Adapterboard definition, then report an error
    // - If the specified pin (and by implication slave resources ganged to it) is not gated off and disconnected, then report an error
    // SetConfig - Check the state of the specified pin and the resources to be ganged to it
    // - If the specified resources are not enabled for ganging or are ganged via the Adapterboard definition, then report an error
    // - If the necessary slave resources are not independent, then report an error
    // - If the specified pin and resources to be ganged to it are not gated off and disconnected, then report an error
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcMasterGang(rsrcMasterGang);
    lock.unlock();
    int rsrcCheckCount((UTL_VI_SET_CONFIG_INDEPENDENT_TASK == task) ? 1 : gangFactor);
    int const masterResId(rsrcItem.getRsrcNum());
    //int const masterInst(indexerDef.GetPinInstance(utl_PinSRec::Lookup(rsrcItem)));  // PTE - less efficient
    int const masterInst(pinItr->GetInstance());
    Cosmos::BitMask rsrcMask("0");
    rsrcMask.shift(masterResId);
    for ( int resId(masterResId), ii(0); ii < rsrcCheckCount; ++ii, ++resId, rsrcMask.shift(1) ) {
      RsrcUsedMap::const_iterator it = lrsrcUsedMap.find(resId);
      if ( it != lrsrcUsedMap.end() ) {
        RsrcUsageInfo const *pRUI = &(it->second);
        if (!pRUI->allowDynamicGanging ) {
          if ( masterResId == resId ) {
            msg << taskName << " - Invalid pin for dynamic ganging specified. Pin ganged by PackageTool.";
            UTL_ReportError(UTL_ERR_INVALID_PIN, msg.str().c_str(), *pinItr, errors, __FILE__, __LINE__);
          } else {
            msg << taskName << " - dynamic ganging failed. ";
            if (lrsrcMasterGang.hasIntersect(rsrcMask))
              msg << "A required resource is already used by a pin ganged by PackageTool.";
            else
              msg << "PinType of a required resource does not have ganging enabled.";
            PinML other_pin(UTL_GetPinMLFromPgid(pRUI->pgid));
            errors.push_back(UTL_ErrorValueInfo("Other Pin", other_pin.GetName()));
            errors.push_back(UTL_ErrorValueInfo("Site", IntS(pRUI->site)));
            UTL_ReportError(UTL_ERR_INVALID_PIN, msg.str().c_str(), *pinItr, errors, __FILE__, __LINE__);
          }
          break;
        }
        if ( (UTL_VI_SET_CONFIG_INDEPENDENT_TASK != task) && (1 != pRUI->gangFactor) ) {
          msg << taskName << " - dynamic ganging failed. Channel usage error = channel already used by another pin with a different ganging";
          PinML other_pin(UTL_GetPinMLFromPgid(pRUI->pgid));
          errors.push_back(UTL_ErrorValueInfo("Other Pin", other_pin.GetName()));
          errors.push_back(UTL_ErrorValueInfo("Site", IntS(pRUI->site)));
          errors.push_back(UTL_ErrorValueInfo("Gang Factor", IntS(pRUI->gangFactor)));
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), *pinItr, errors, __FILE__, __LINE__);
          break;
        }

        // If the needed resource is not gated off and disconnected, then report an error
        int const inst(masterInst + ii);
        int err(0);

        if ( VI_GATE_ON == prGateState->GetCache(inst) )
          err |= 1;

        if ( VI_TO_DUT == prConnectPath->GetCache(inst) )
          err |= 2;

        if ( err ) {
          const char *errCondition[] = {
              "",
              " - requires gated off condition",
              " - requires disconnected condition",
              " - requires gated off & disconnected condition"
          };
          PinML other_pin(UTL_GetPinMLFromPgid(pRUI->pgid));
          msg << taskName << errCondition[err];
          if ( masterResId != resId ) {
            errors.push_back(UTL_ErrorValueInfo("Other Pin", other_pin.GetName()));
            errors.push_back(UTL_ErrorValueInfo("Site", IntS(pRUI->site)));
          }
          UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(), *pinItr, errors, __FILE__, __LINE__);
        }
        if ( 0 != msg.tellp() )
          break;
      }
    }
  }
  return(0 == msg.tellp());
}

// NOTE: For Dps16Compa pins, DPS16 compatible behavior is
// [1] to validate the passed in voltage, current and config mode parameters (as applicable) but no other preconditions.
// [2] to not dynamically change the ganging (write method is a no-op for these pins)

bool DPS1_PR_CONFIG_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
#ifdef DPS1_DEBUG
  std::cout<<"DPS1_PR_CONFIG_SETUP::Validate() Pins " << *propMgr->GetCurrentPins() << std::endl;
#endif
  bool isPass(true);
  UTL_VI_CONFIG_SETUP_STRUCT const &val(static_cast<UTL_VI_CONFIG_SETUP_STRUCT const &>(value));
  std::unique_lock<std::recursive_mutex> lock(mtx());
  RsrcUsedMap lrsrcUsedMap(rsrcUsedMap);
  Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
  lock.unlock();
  utl_IPinMLIter pinItr;

  // perform all validations that don't depend on a prior condition that failed
  switch (val.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK: {
#ifdef DPS1_DEBUG
    std::cout<<"  Task : UTL_VI_SET_CONFIG_INDEPENDENT_TASK" << std::endl;
#endif
    // Check that the pins are in a valid state for the requested operation
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
#ifdef DPS1_DEBUG
      std::cout << "   Pin : " << pinItr->GetPinName() << ", Pgid[" << pinItr->GetPgid() << "], Site[" << pinItr->GetSite()
                << "], Instance[" << pinItr->GetInstance() << "], RsrcItemId[" << rsrcItem.getRsrcNum() << "], Slot[" << pinItr->GetBoardSlot()
                << "], InstrRelativeId[" << rsrcItem.getInstrRelativeId() << "]" << std::endl;
#endif
      if ( !lrsrcDps16Compa.hasIntersect(rsrcItem) ) { // If the specified pin is Dps16Compa, then nothing else needs to be done
        int gangFactor(getGangMultiplier(rsrcItem));
        if ( 1 < gangFactor ) { // If the specified pin is already independent, then nothing to do
          // Check the state of the specified pin (only the master resource ganged to it)
          // - If the specified pin is ganged via the Adapterboard definition, then report an error
          // - If the specified pin (and by association slave resources ganged to it) is not gated off and disconnected, then report an error
          isPass &= validatePin(pinItr, val.Task, gangFactor, lrsrcUsedMap);
        }
      }
    }
    break;
  }
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
    VIConfigModeM1D configMode(pins.GetNumPins(), val.Config);
    isPass &= propMgr->ValidateProperty(VI_PR_CONFIG_MODE, pins, configMode);
    // intentionally fall through to the code in the following case
  }
  case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
#ifdef DPS1_DEBUG
    std::cout<<"  Task : UTL_VI_SET_CONFIG_TASK" << std::endl;
#endif
    FloatM1D maxV(pins.GetNumPins(), val.MaxV);
    FloatM1D maxI(pins.GetNumPins(), val.MaxI);
    utl_IRFloatM1DIter vItr(maxV, pinItr);
    utl_IRFloatM1DIter iItr(maxI, pinItr);
    // Validate the passed in voltage & current; Check that the pins are in a valid state for the requested operation
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
#ifdef DPS1_DEBUG
      std::cout << "   Pin : " << pinItr->GetPinName() << ", Pgid[" << pinItr->GetPgid() << "], Site[" << pinItr->GetSite()
                << "], Instance[" << pinItr->GetInstance() << "], RsrcItemId[" << rsrcItem.getRsrcNum() << "], Slot[" << pinItr->GetBoardSlot()
                << "], InstrRelativeId[" << rsrcItem.getInstrRelativeId() << "]" << std::endl;
#endif
      if ( (*vItr < DPS1_FORCEV_MIN) || (DPS1_FORCEV_MAX < *vItr) ) {
        isPass = false;  // TODO - Determine why pin info is not being displayed in the error message
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", *pinItr, "Property", prConfigV->GetName(),
                        "Value", FloatS(*vItr), "Min", FloatS(DPS1_FORCEV_MIN), "Max", FloatS(DPS1_FORCEV_MAX), __FILE__, __LINE__);
      }
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
      double const iMax(isDps16Compa ? DPS16_CONFIGI_MAX : DPS1_CONFIGI_MAX);
      if ( (*iItr < DPS1_CLAMPI_SRC_MIN) || (iMax < *iItr) ) {
        isPass = false;  // TODO - Determine why pin info is not being displayed in the error message
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", *pinItr, "Property", prConfigI->GetName(),
                        "Value", FloatS(*iItr), "Min", FloatS(DPS1_CLAMPI_SRC_MIN), "Max", FloatS(iMax), __FILE__, __LINE__);
      }
      if ( isPass && !isDps16Compa ) { // If the specified pin is Dps16Compa, then nothing else needs to be done
        int const gangFactorOld(getGangMultiplier(rsrcItem));
        double iccMaxHwDps1(((*vItr <= DPS1_FORCEV_MAX_HI)) ? DPS1_CLAMPI_SRC_MAX : DPS16_CLAMPI_SRC_MAX);
        int gangFactorNew(max(1, static_cast<int>(ceil((*iItr) / iccMaxHwDps1))));
        // adjust multiplier to hw supported ratio
        if ( GANGED_CHANNELS_MAX < gangFactorNew ) {
          isPass = false;
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "DPS1 requested ganged current out of range due to max voltage",
                *pinItr, "Value", FloatS(*iItr), "Max I constraint", FloatS(iccMaxHwDps1 * GANGED_CHANNELS_MAX), __FILE__, __LINE__);
        } else if ( 4 < gangFactorNew ) {
          gangFactorNew = GANGED_CHANNELS_MAX;
        } else if ( 2 < gangFactorNew ) {
          gangFactorNew = 4;
        }

        if ( isPass && (gangFactorOld != gangFactorNew) ) { // If the specified pin is already ganged in the desired manner, then nothing to do
          if ( 1 != gangFactorOld ) {
            isPass = false;
            UTL_ReportError(UTL_ERR_INVALID_SETUP, "SetConfig - requires pin to be in independent (unganged) state", *pinItr, "Gang Factor", IntS(gangFactorOld), __FILE__, __LINE__);
          } else {
            // Check the state of the specified pin and the resources to be ganged to it
            // - If their Pin Type is incorrect, then report an error
            // - If the specified resources are not enabled for ganging or are ganged via the Adapterboard definition, then report an error
            // - If the specified pin is not a valid master pin for the ganging, then report an error
            // - If the specified pin and resources to be ganged to it are not gated off and disconnected, then report an error
            isPass &= validatePin(pinItr, val.Task, gangFactorNew, lrsrcUsedMap);
            if ( isPass ) {
              // update the local copy of the resource usage info for the resources that will be used by this pin
              for ( int resId(rsrcItem.getRsrcNum()), ii(0); ii < gangFactorNew; ++ii, ++resId ) {
                RsrcUsedMap::iterator it = lrsrcUsedMap.find(resId);
                if ( it == lrsrcUsedMap.end() ) {
                  RsrcUsageInfo rui = { pinItr->GetPgid(), gangFactorNew, pinItr->GetSite(), true };
                  lrsrcUsedMap.insert(RsrcUsedMap::value_type(resId, rui));
                } else {
                  // Change the gangFactor associated with the resource
                  RsrcUsageInfo *pRUI = &(it->second);
#ifdef DPS1_DEBUG
                  PinML other_pin(UTL_GetPinMLFromPgid(pRUI->pgid));
                  std::cout << "    Update gangFactor for rsrc : " << resId << ", Pin[" << other_pin.GetName()
                            << "], Site[" << pRUI->site << "], Gang Factor[Old=" << pRUI->gangFactor << ", New=" << gangFactorNew
                            << "], AllowDynamicGanging[" << pRUI->allowDynamicGanging << "]" << std::endl;
 #endif
                  pRUI->gangFactor = gangFactorNew;
                }
              }
            }
          }
        }
      }
    }
    break;
  }
  default :
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Unsupported Task (VI.SetConfig or VI.SetConfigIndependent) for DPS1",
        *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    isPass = false;
  }
  return isPass;
}

void DPS1_PR_CONFIG_SETUP::setHWState(Core::Register &reg, Core::Resource const &rsrc, double cisrc, double mirange)
{
  reg.setResource(rsrc);
  prforceVSetup->writeClampI(reg, rsrc, prforceVSetup->promoteClampI(mirange, cisrc));
  //status.append(reg, usTimeoutMaxIDacBusy);  // 157.5

  // N.B. Keep this in sync with DPS1_PR_MEASURE_SETUP::writeIrange()
  RangeValue const &rval(prforceVSetup->getHwRangeI(mirange));
  int const extraMeasConfigDelay = GetExtraMeasConfigDelayInMicroSec(rval.index);
  reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_IRNG_WE | ((rval.ival << MEAS_CONFIG_MEAS_IRNG_OFFSET) & MEAS_CONFIG_MEAS_IRNG));
  if (extraMeasConfigDelay > 0.0) {
      appendBusyStatus(reg, "MEAS_BUSY", Core::HwStatus::IsClear, usTimeoutMaxAdcIRngBusy, extraMeasConfigDelay);
  }
  // update the appropriate sense line paths
  unsigned regVal(DPS_CTRL_IDDQ_EN_WE | DPS_CTRL_HRNG_FET_SW_WE);
  if ((DPS1::RANGEI_200uA == rval.index) || (DPS1::RANGEI_2mA == rval.index))
    regVal |= DPS_CTRL_IDDQ_EN;
  if ((DPS1::RANGEI_20uA != rval.index) && (DPS1::RANGEI_200uA != rval.index) && (DPS1::RANGEI_2mA != rval.index))
    regVal |= DPS_CTRL_HRNG_FET_SW;
  reg.write(DPS_CTRL, regVal);
  //status.append(reg, usTimeoutMaxAdcIRngBusy);  // 169.575
}

void DPS1_PR_CONFIG_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_VI_CONFIG_SETUP_STRUCT const &val(static_cast<UTL_VI_CONFIG_SETUP_STRUCT const &>(value));
  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Phoenix::CpiStatusPooler status(hwc, "GANG_SW_BUSY");
  Core::Resource statusRsrc;
  Core::Register &reg(hwc.getRegister());
  utl_IPinMLIter pinItr;

  double const cLoadDefDps1 (prCompensationVCLoad->GetInitValue()); // unganged default value
  double const clampISinkDefDps1 (prClampISink->GetInitValue()); // unganged default value
  double const clampISrcDefDps1 (prClampISrc->GetInitValue()); // unganged default value
  double const irangeDefDps1 (prmeasureSetup->prMeasureIRange->GetInitValue()); // unganged default value

#ifdef DPS1_DEBUG
  std::cout<<"DPS1_PR_CONFIG_SETUP::Write() Pins " << *propMgr->GetCurrentPins() << std::endl;
#endif
  switch (val.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK: {
#ifdef DPS1_DEBUG
    std::cout<<"  Task : UTL_VI_SET_CONFIG_INDEPENDENT_TASK" << std::endl;
#endif
    unsigned const gangBy2select[] = { GANG_CFG_CLR_D16, GANG_CFG_CLR_D17, GANG_CFG_CLR_D18, GANG_CFG_CLR_D19,
                                       GANG_CFG_CLR_D20, GANG_CFG_CLR_D21, GANG_CFG_CLR_D22, GANG_CFG_CLR_D23 };
    unsigned const gangBy4select[] = { GANG_CFG_CLR_D24, GANG_CFG_CLR_D25, GANG_CFG_CLR_D26, GANG_CFG_CLR_D27 };
    unsigned const gangBy8select[] = { GANG_CFG_CLR_D28, GANG_CFG_CLR_D29 };

    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    Core::SitelessHwResource lrsrcMasterGang(rsrcMasterGang);
    Core::SitelessHwResource lrsrcIndependent(rsrcMasterAll);
    lock.unlock();
    lrsrcMasterGang -= rsrc;
    lrsrcIndependent -= lrsrcMasterGang;

    for ( Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr ) {
      Core::ResourceItem const &segRsrc(segItr.getFirstResourceItem());
      if (lrsrcDps16Compa.hasIntersect(segRsrc)) continue;  // No-Op for Dps16Compa items
      Core::Resource rsrcGanged;
      unsigned regValGangCfgClr(0);
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      for ( pinItr = segPins.Begin(); !pinItr.End(); ++pinItr ) {
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        int const gangFactor(getGangMultiplier(rsrcItem));
        if ( 1 == gangFactor ) continue; // If the specified pin is already suitably ganged, then nothing else to do
#ifdef DPS1_DEBUG
        std::cout << "   Pin : " << pinItr->GetPinName() << ", Pgid[" << pinItr->GetPgid() << "], Site[" << pinItr->GetSite()
                        << "], Instance[" << pinItr->GetInstance() << "], RsrcItemId[" << rsrcItem.getRsrcNum() << "], Slot[" << pinItr->GetBoardSlot()
                        << "], InstrRelativeId[" << rsrcItem.getInstrRelativeId() << "]" << std::endl;
#endif

        int const masterResId(rsrcItem.getRsrcNum());
        int const masterInst(pinItr->GetInstance());
        int const chan(rsrcItem.getInstrRelativeId());
        int const idx(chan / gangFactor);
        const char* gangMaskStr(NULL);

        // The Force V Range of these ganged channel resources should already be the same and an acceptable value once they are unganged
        // Prepare to set the hardware of the channel resources to be unganged back to their default Isrc and MeasureIrange state
        Core::Resource rsrc(rsrcItem);
        expandGangedRrcs(rsrc);
        rsrcGanged += rsrc;

        // fill register data to be used for configuring the gang switches
        if ( 8 == gangFactor ) {
          gangMaskStr = "0-7";
          regValGangCfgClr |= gangBy8select[idx];
        } else if ( 4 == gangFactor ) {
          gangMaskStr = "0-3";
          regValGangCfgClr |= gangBy4select[idx];
        } else {
          gangMaskStr = "0-1";
          regValGangCfgClr |= gangBy2select[idx];
        }
        // Cleanup gang map
#if 0  // N.B. Can't delete a resource group
        Cosmos::BitMask gangMask(gangMaskStr);
        gangMask.shift(masterResId);
        std::ostringstream gangRsrcName;
        gangRsrcName << rsrcItem.getName() << "_GangBy" << gangFactor;
        // rMgr.growResourceGroup(gangRsrcName.str(), gangMask);
#endif
        lock.lock();
        GangRsrcMap::iterator it = gangRsrcMap.find(masterResId);
        if ( it != gangRsrcMap.end() )
          gangRsrcMap.erase(it);
        rsrcMasterGang -= rsrcItem;
        //rsrcMasterAll - no need to remove the resource from this collection since it also contains the resources for independent pins
        lock.unlock();

        Cosmos::BitMask rsrcMask("0");
        rsrcMask.shift(masterResId);
        for ( int resId(masterResId), inst(masterInst), ii(0); ii < gangFactor; ++ii, ++resId, ++inst, rsrcMask.shift(1) ) {
          lock.lock();
          RsrcUsedMap::iterator itr(rsrcUsedMap.find(resId));
          RsrcUsedMap::const_iterator const &iEnd(rsrcUsedMap.end());
          lock.unlock();
          if (itr != iEnd) {
            // Identify resources that are associated with pins from the Adapterboard that were originally independent pins (unganged)
            if ( lrsrcIndependent.hasIntersect(rsrcMask) ) {
              //prGangIfactor->SetCache(inst, prUngangedMaxIhw->GetCache(inst));
              prConfigV->SetCache(inst, prConfigVabd->GetCache(inst));
              prConfigI->SetCache(inst, prConfigIabd->GetCache(inst));
              prCompensationVCLoad->SetCache(inst, cLoadDefDps1);
              prClampISink->SetCache(inst, clampISinkDefDps1);
              prClampISrc->SetCache(inst, clampISrcDefDps1);
              prmeasureSetup->prMeasureIRange->SetCache(inst, irangeDefDps1);
              // Change the gangFactor associated with the resource
              RsrcUsageInfo *pRUI = &(itr->second);
              //pRUI->pgid = ?;  // How to restore the original pgid that caused this resource to be allocated
              //pRUI->site = ?;  // How to restore the original site that caused this resource to be allocated
              pRUI->gangFactor = 1;
            } else {
              // only delete/erase the rsrcUsedMap entry for resources that were not originally mapped in the Adapterboard
              // i.e. rsrcUsedMap entries that were inserted by the Dynamic Gang request
              lock.lock();
              rsrcUsedMap.erase(itr);
              lock.unlock();
            }
          }
        }

        double const csMax(prUngangedMaxIhw->GetCache(masterInst));
        unsigned pinTypeID(pinItr->GetPinTypeID());
        UTLPinTypeStruct ptStruct(pinTypeID);
        UTLPinType       pinType(ptStruct.PinTypeObjID);
        pinType.UpdateHWConstraint(pinItr->GetHardwareType(), PINTYPE_CURRENT, DPS1_CLAMPI_SRC_MIN, csMax); // update pin type constraints
      }

      if ( rsrcGanged.any() ) {
        // Set the hardware of the channel resources to be unganged back to their default Isrc (10mA) and MeasureIrange (2A) state
        setHWState(reg, rsrcGanged, clampISrcDefDps1, irangeDefDps1);
      }

      if ( regValGangCfgClr ) {
        reg.setResource(segRsrc);
#ifdef DPS1_DEBUG
        std::cout << "Slot[" << segItr.getSlotId() << "] <= GANG_CFG_CLR=0x" << std::setw(8) << std::hex << std::setfill('0') << regValGangCfgClr << std::dec << std::endl;
#endif
        reg.write(GANG_CFG_CLR, regValGangCfgClr);
        status.append(reg, usTimeoutMaxGangCfgBusy);  // 1050
        statusRsrc += segRsrc;
      }
    }

    if ( statusRsrc.any() ) {
      Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(statusRsrc)); // segRsrcTimedOut has same lifetime as status
      if ( segRsrcTimedOut.any() ) {
        std::ostringstream msg;
        msg << "Timeout waiting for gang control for resources " << segRsrcTimedOut;
        COSMOS_THROW(Cosmos::RuntimeError, "Gang timeout", msg.str());
      }
    }
    break;
  }
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
  case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
#ifdef DPS1_DEBUG
    std::cout<<"  Task : UTL_VI_SET_CONFIG_TASK" << std::endl;
#endif
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    lock.unlock();
    FloatM1D maxV(pins.GetNumPins(), val.MaxV);
    FloatM1D maxI(pins.GetNumPins(), val.MaxI);
    utl_IRFloatM1DIter vItr(maxV, pinItr);
    utl_IRFloatM1DIter iItr(maxI, pinItr);

    double const fvrange[] = { rangeValuesFV[DPS1::RANGEFV_1_5V].dval, rangeValuesFV[DPS1::RANGEFV_6V].dval };

    unsigned const gangBy2select[] = { GANG_CFG_SET_D16, GANG_CFG_SET_D17, GANG_CFG_SET_D18, GANG_CFG_SET_D19,
                                       GANG_CFG_SET_D20, GANG_CFG_SET_D21, GANG_CFG_SET_D22, GANG_CFG_SET_D23 };
    unsigned const gangBy4select[] = { GANG_CFG_SET_D24, GANG_CFG_SET_D25, GANG_CFG_SET_D26, GANG_CFG_SET_D27 };
    unsigned const gangBy8select[] = { GANG_CFG_SET_D28, GANG_CFG_SET_D29 };

    for ( Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr ) {
      Core::ResourceItem const &segRsrc(segItr.getFirstResourceItem());
      if (lrsrcDps16Compa.hasIntersect(segRsrc)) continue;  // No-Op for Dps16Compa items
      Core::Resource rsrcGangedHI;
      Core::Resource rsrcGangedLI;
      Core::Resource rsrcGangedI;
      unsigned regValGangCfgSet(0);
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      for ( pinItr = segPins.Begin(); !pinItr.End(); ++pinItr ) {
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        int const gangFactorOld(getGangMultiplier(rsrcItem));
        int const fvrangeSelect((*vItr <= DPS1_FORCEV_MAX_HI) ? 0 : 1);
        double const iccMaxHwDps1(((*vItr <= DPS1_FORCEV_MAX_HI)) ? DPS1_CLAMPI_SRC_MAX : DPS16_CLAMPI_SRC_MAX);
        int gangFactorNew(max(1, static_cast<int>(ceil((*iItr) / iccMaxHwDps1))));
        // adjust multiplier to hw supported ratio
        if      ( 4 < gangFactorNew ) gangFactorNew = GANGED_CHANNELS_MAX;
        else if ( 2 < gangFactorNew ) gangFactorNew = 4;
        if ( gangFactorOld == gangFactorNew ) continue; // If the specified pin is already suitably ganged, then nothing else to do
#ifdef DPS1_DEBUG
        std::cout << "   Pin : " << pinItr->GetPinName() << ", Pgid[" << pinItr->GetPgid() << "], Site[" << pinItr->GetSite()
                        << "], Instance[" << pinItr->GetInstance() << "], RsrcItemId[" << rsrcItem.getRsrcNum() << "], Slot[" << pinItr->GetBoardSlot()
                        << "], InstrRelativeId[" << rsrcItem.getInstrRelativeId() << "]" << std::endl;
#endif
        int const masterResId(rsrcItem.getRsrcNum());
        int const masterInst(pinItr->GetInstance());
        int const chan(rsrcItem.getInstrRelativeId());
        int const idx(chan / gangFactorNew);
        const char* gangMaskStr(NULL);

        // fill register data to be used for configuring the gang switches
        if ( 8 == gangFactorNew ) {
          gangMaskStr = "0-7";
          regValGangCfgSet |= gangBy8select[idx];
        } else if ( 4 == gangFactorNew ) {
          gangMaskStr = "0-3";
          regValGangCfgSet |= gangBy4select[idx];
        } else {
          gangMaskStr = "0-1";
          regValGangCfgSet |= gangBy2select[idx];
        }
        // Update gang map
        Cosmos::BitMask gangMask(gangMaskStr);
        gangMask.shift(masterResId);
        std::ostringstream gangRsrcName;
        gangRsrcName << rsrcItem.getName() << "_GangBy" << gangFactorNew;
        rMgr.growResourceGroup(gangRsrcName.str(), gangMask);
        lock.lock();
        gangRsrcMap.insert(GangRsrcMap::value_type(masterResId, Core::Resource(gangRsrcName.str())));
        rsrcMasterGang += rsrcItem;
        //rsrcMasterAll - no need to add the resource to this collection since it already contained the resources for independent pins
        lock.unlock();

        bool needForceVRangeUpdate(false);
        bool needIsrcMIRangeUpdate(false);
        RsrcUsageInfo rui = { pinItr->GetPgid(), gangFactorNew, pinItr->GetSite(), true };
        for ( int resId(masterResId), inst(masterInst), ii(0); ii < gangFactorNew; ++ii, ++resId, ++inst ) {
          if ( prForceVRange->GetCache(inst) != fvrange[fvrangeSelect] ) {
            needForceVRangeUpdate = true;
            prForceVRange->SetCache(inst, fvrange[fvrangeSelect]);
          }
          if ( !needIsrcMIRangeUpdate &&
               ((irangeDefDps1 != prmeasureSetup->prMeasureIRange->GetCache(inst)) || (clampISrcDefDps1 < prClampISrc->GetCache(inst))) ) {
            needIsrcMIRangeUpdate = true;
          }
          lock.lock();
          RsrcUsedMap::iterator itr = rsrcUsedMap.find(resId);
          if (itr == rsrcUsedMap.end()) {
            rsrcUsedMap.insert(RsrcUsedMap::value_type(resId, rui));
          } else {
            RsrcUsageInfo &pRUI(itr->second);
            pRUI.pgid = rui.pgid;
            pRUI.gangFactor = rui.gangFactor;
            pRUI.site = rui.site;
            if (!pRUI.allowDynamicGanging)
              COSMOS_THROW(Cosmos::RuntimeError, "SetConfig", "RsrcUsageInfo allowDynamicGanging not set");
            //pRUI.allowDynamicGanging = rui.allowDynamicGanging;
          }
          lock.unlock();
        }

        if ( needForceVRangeUpdate || needIsrcMIRangeUpdate ) {
          Core::Resource rsrc(rsrcItem);
          expandGangedRrcs(rsrc);
          if ( needForceVRangeUpdate ) {
            // Set the Force V Range of this pins resources to be the same
            if ( 0 == fvrangeSelect )
              rsrcGangedHI += rsrc;
            else
              rsrcGangedLI += rsrc;
          }
          if ( needIsrcMIRangeUpdate ) {
            // Set this pins resources to be ganged to their default Isrc (10mA) and MeasureIrange (2A) state
            rsrcGangedI += rsrc;
          }
        }

        prConfigV->SetCache(masterInst, *vItr);
        prConfigI->SetCache(masterInst, *iItr);
        prGangIfactor->SetCache(masterInst, iccMaxHwDps1);
        double const csMax(iccMaxHwDps1 * gangFactorNew);
        prCompensationVCLoad->SetCache(masterInst, cLoadDefDps1 * gangFactorNew);
        prClampISink->SetCache(masterInst, clampISinkDefDps1 * gangFactorNew);
        prClampISrc->SetCache(masterInst, clampISrcDefDps1 * gangFactorNew);
        prmeasureSetup->prMeasureIRange->SetCache(masterInst, irangeDefDps1 * gangFactorNew);

        unsigned pinTypeID(pinItr->GetPinTypeID());
        UTLPinTypeStruct ptStruct(pinTypeID);
        UTLPinType       pinType(ptStruct.PinTypeObjID);
        pinType.UpdateHWConstraint(pinItr->GetHardwareType(), PINTYPE_CURRENT, DPS1_MEASURE_IRANGE_MIN, csMax); // update pin type constraints
      }

      if ( rsrcGangedI.any() ) {
        // Set the hardware of the channel resources to be ganged to their default Isrc (10mA) and MeasureIrange (2A) state
        setHWState(reg, rsrcGangedI, clampISrcDefDps1, irangeDefDps1);
      }

      if ( rsrcGangedHI.any() ) {
        reg.setResource(rsrcGangedHI);
        int usTimeout(prforceVSetup->writeForce(reg, rsrcGangedHI, 0.0, 0.0, fvrange[0], fvrange[1]));
      }

      if ( rsrcGangedLI.any() ) {
        reg.setResource(rsrcGangedLI);
        int usTimeout(prforceVSetup->writeForce(reg, rsrcGangedLI, 0.0, 0.0, fvrange[1], fvrange[0]));
      }

      if ( regValGangCfgSet ) {
        reg.setResource(segRsrc);
#ifdef DPS1_DEBUG
        std::cout << "Slot[" << segItr.getSlotId() << "] <= GANG_CFG_SET=0x" << std::setw(8) << std::hex << std::setfill('0') << regValGangCfgSet << std::dec << std::endl;
#endif
        reg.write(GANG_CFG_SET, regValGangCfgSet); // priority to highest gang multiplier
        status.append(reg, usTimeoutMaxGangCfgBusy);  // 1050
        statusRsrc += segRsrc;
      }
    }
    if ( statusRsrc.any() ) {
      Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(statusRsrc)); // segRsrcTimedOut has same lifetime as status
      if ( segRsrcTimedOut.any() ) {
        std::ostringstream msg;
        msg << "Timeout waiting for gang control for resources " << segRsrcTimedOut;
        COSMOS_THROW(Cosmos::RuntimeError, "Gang timeout", msg.str());
      }
    }
    break;
  }
  default:
    // validate guarantees never here
    if ( DEBUG_FLAG ) std::cout<<"VI_PR_CONFIG_SETUP Write called for DPS1 with unsupported task = "<<val.Task<<std::endl;
  }

#ifdef DPS1_DEBUG
  std::lock_guard<std::recursive_mutex> lock(mtx());
  std::cout<<"rsrcMasterAll="<<rsrcMasterAll<<std::endl;
  std::cout<<"rsrcMasterGang="<<rsrcMasterGang<<std::endl;
  if ( rsrcMasterGang.any() ) {
    std::cout<<"GangRsrcMap size="<<gangRsrcMap.size()<<std::endl;
    for (GangRsrcMap::const_iterator gtr(gangRsrcMap.begin()), gEnd(gangRsrcMap.end()); gtr != gEnd; ++gtr)
      std::cout<<" ["<<std::setw(5)<<gtr->first<<"]="<<gtr->second<<std::endl;
  }
  std::cout<<std::endl;
#endif
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Connect & Gate             ---------------------------
//-----------------------------------------------------------------------------------------------------


bool DPS1_PR_SURETEST_SUPPORT::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
{
    const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
        {
            VIConnectPathM1D ppmuPath(pins.GetNumPins());
            prConnectPath->Get(pins, ppmuPath);
            if (ppmuPath.AnyEqual(VI_DISCONNECTED))
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DPS1 pins must be connected prior to DCMeasure.");
                return false;
            }
        }
            break;

        case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
            break;
    
        default:
        {
            std::ostringstream s;
            s << "DPS1" << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
            return false;
    }
    return true;
}

void DPS1_PR_SURETEST_SUPPORT::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
}

DPS1_PR_CONNECT_SETUP::DPS1_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DPS1_PR_CONNECT_PATH *prConnectPath) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), prConnectPath(prConnectPath)
{
  criteria.AddInt(CRITERIA_ID_CONNECT_PATH, UTL_CRITERION_SCALAR, prConnectPath);
}

bool DPS1_PR_CONNECT_SETUP::anySlavePins(utl_IPinML const &pins, const char* from) const
{
  std::unique_lock<std::recursive_mutex> lock(mtx());
  Core::SitelessHwResource const lrsrcMasterGang(rsrcMasterGang);
  RsrcUsedMap::const_iterator const &iEnd(rsrcUsedMap.end());
  lock.unlock();
  bool slaveFound(false);
  for ( utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
    if ( !lrsrcMasterGang.hasIntersect(rsrcItem) ) {
      lock.lock();
      RsrcUsedMap::const_iterator itr(rsrcUsedMap.find(rsrcItem.getRsrcNum()));
      lock.unlock();
      if (itr != iEnd) {
        RsrcUsageInfo const *pRUI = &(itr->second);
        if ( 1 != pRUI->gangFactor ) {
          slaveFound = true;
          UTL_ErrorValueList errors;
          std::ostringstream msg;
          msg << from << " - Detected a slave channel";
          UTL_ReportError(UTL_ERR_INVALID_PIN, msg.str().c_str(), *pinItr, errors, __FILE__, __LINE__);
        }
      }
    }
  }

  return(slaveFound);
}

bool DPS1_PR_CONNECT_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_CONNECT_STRUCT const &val(static_cast<UTL_VI_CONNECT_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK:
    // nothing else from the UTL_VI_CONNECT_STRUCT needs to be validated
    if ( anySlavePins(pins, "Disconnect()") )
      return false;
    break;
  case UTL_VI_CONNECT_TASK: {
    // atomic validation
    // perform all validations, even if one fails
#if 0
    std::cout << "val.Path = " << val.Path << std::endl;
    std::cout << "val.HSMode = " << val.HSMode << std::endl;
#endif
#if 0
    std::cout << "ValidateProperty(VI_PR_CONNECT_PATH) "    << (propMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, val.Path)) << std::endl;
    std::cout << "ValidateProperty(VI_PR_HS_CONNECT_MODE) " << (propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, val.HSMode)) << std::endl;
#endif
    bool isPass(true);
    if ( val.Path.AnyEqual(VI_TO_ABUS) ) {
      isPass = false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
          "VI.Connect() - DPS1 does not support VI_TO_ABUS", UTL_VOID, NO_SITES,
          propMgr->GetPropertyName(VI_PR_CONNECT_PATH), __FILE__, __LINE__);
    } else if ( val.Path.AnyEqual(VI_LOOPBACK) ) {
      isPass = false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
          "VI.Connect() - DPS1 does not support VI_LOOPBACK", UTL_VOID, NO_SITES,
          propMgr->GetPropertyName(VI_PR_CONNECT_PATH), __FILE__, __LINE__);
    } else {
      isPass &= propMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, val.Path);
    }
    if ( val.HSMode.AnyEqual(VI_MODE_LOCAL) ) {
      isPass = false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
          "VI.Connect() - DPS1 does not support VI_MODE_LOCAL", UTL_VOID, NO_SITES,
          propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), __FILE__, __LINE__);
    } else if ( val.HSMode.AnyEqual(VI_MODE_REMOTE_HIZ) ) {
      isPass = false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
          "VI.Connect() - DPS1 does not support VI_MODE_REMOTE_HIZ", UTL_VOID, NO_SITES,
          propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), __FILE__, __LINE__);
    } else if ( val.HSMode.AnyEqual(VI_MODE_VM) ) {
      isPass = false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
          "VI.Connect() - DPS1 does not support VI_MODE_VM", UTL_VOID, NO_SITES,
          propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), __FILE__, __LINE__);
    } else if ( val.HSMode.AnyEqual(VI_MODE_THROUGH) ) {
      isPass = false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
          "VI.Connect() - DPS1 does not support VI_MODE_THROUGH", UTL_VOID, NO_SITES,
          propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), __FILE__, __LINE__);
    } else {
      isPass &= propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, val.HSMode);
    }
#ifdef DPS1_DEBUG_TIME
    // Determine the overhead of validation for invalid master channels specified by the caller
    Cosmos::CpuTickTime time0;
#endif
    isPass &= !anySlavePins(pins, "Connect()");
#ifdef DPS1_DEBUG_TIME
    Cosmos::CpuTickTime time1;
    std::cout<<"NOTE => Invalid master channel validation overhead time(us) = " << (time1.time(time0)*1e6) << std::endl;
#endif
//    if ( isPass ) {
//      // inter-dependent validation
//      DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_CONNECT, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
//      isPass &= pSwPowerMonitor->CheckValidPowerResults(pins, taskInfo);
//    }
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_CONNECT_DZ_TASK: {
    //std::cout << "ValidateProperty(UTL_VI_CONNECT_DZ_TASK:VI_PR_LS_CONNECT_MODE) - val.LSMode = " << val.LSMode << std::endl;
    bool isPass(propMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, val.LSMode));
    if (!isPass)
      return false;
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Unsupported Task (VI.Connect, VI.Disconnect or VI.ConnectDZ) for DPS1",
        *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

void DPS1_PR_CONNECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_VI_CONNECT_STRUCT const &val(static_cast<UTL_VI_CONNECT_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK:
  // no break -- same code as CONNECT.
  case UTL_VI_CONNECT_TASK: {
//    DPS1_SWPM_TASK_INFO taskInfo((UTL_VI_CONNECT_TASK == val.Task) ? DPS1_SWPM_TASK_CONNECT : DPS1_SWPM_TASK_DISCONNECT,
//        UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Phoenix::CpiStatusPooler status(hwc, "CONNECT_BUSY");
    Core::Resource statusRsrc;
    UTL_SERIALIZER serializer(pins, criteria);
    serializer.SetInt(CRITERIA_ID_CONNECT_PATH, val.Path);
    UTL_SERIALIZER_PHX_ITER itr(serializer);
    for (itr.Begin(); !itr.End(); ++itr) {
      // serializer guarantees all rsrcs in loop are within the same segment.
      Core::Register &reg(itr.GetRegister());
      Core::Resource rsrcGanged(itr.GetResource());
      expandGangedRrcs(rsrcGanged);
      reg.setResource(rsrcGanged);
      statusRsrc += rsrcGanged;
      unsigned regVal(DPS_CTRL_OUTPUT_CONNECT_WE);
      // GetNew gets the user-requested value.  GetOld gets the cache value.
      VI_CONNECT_PATH const path(static_cast<VI_CONNECT_PATH>(itr.GetNewIntValue(CRITERIA_ID_CONNECT_PATH)));
      if ( VI_TO_DUT == path )
        regVal |= DPS_CTRL_OUTPUT_CONNECT;
      reg.write(DPS_CTRL, regVal);
      status.append(reg, usTimeoutMaxOutConBusy);
//      pSwPowerMonitor->UpdatePowerUsed(rsrcGanged, taskInfo);
    }  // for itr

    // Wait for connect busy to de-assert
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(statusRsrc)); // segRsrcTimedOut has same lifetime as status
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for Connect / Disconnect for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "Connect timeout", msg.str());
    }
    break;
  }
  case UTL_VI_CONNECT_DZ_TASK: {
    //std::cout << "=> Write(UTL_VI_CONNECT_DZ_TASK)" << std::endl;
    // No-Op, Nothing to do
    break;
  }
  default: // validate guarantees never here
    if ( DEBUG_FLAG ) std::cout<<"VI_PR_CONNECT_SETUP Write called for DPS1 with unsupported task = "<<val.Task<<std::endl;
    break;
  }
}

DPS1_PR_GATE_STATE::DPS1_PR_GATE_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, VI_GATE_STATE init,
  UTL_PROPERTY *prForceV, UTL_PROPERTY *prForceVRange, UTL_PROPERTY_PINBASE_INDEXER const &idxer, std::vector<VI_GATE_STATE> const &&constraints) :
  UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>(propertyId, usageFlags, maxRsrcPerBucket, init, idxer, std::move(constraints))
{
  criteria.AddInt(CRITERIA_ID_GATE_STATE,  UTL_CRITERION_SCALAR, this);
  criteria.AddDouble(CRITERIA_ID_FV_VALUE, UTL_CRITERION_SCALAR, prForceV);
  criteria.AddDouble(CRITERIA_ID_FV_RANGE, UTL_CRITERION_SCALAR, prForceVRange);
}

bool DPS1_PR_GATE_STATE::Validate (utl_IPinML const &pins, VIGateStateM1D const &value) const
{
  if ( value.AnyEqual(VI_GATE_OFF_HIZ) ) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "DPS1 does not support VI_GATE_OFF_HIZ", UTL_VOID, NO_SITES,
        "Property", GetName(), __FILE__, __LINE__);
    return false;
  } else {
    // let base class catch any other invalid values
    if ( !UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>::Validate(pins, value) )
      return false;
  }
  // inter-dependent validation
  DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_GATE, value, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
  return pSwPowerMonitor->CheckValidPowerResults(pins, taskInfo);
}

void DPS1_PR_GATE_STATE::Write (utl_IPinML const &pins, VIGateStateM1D const &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,DAC_RNG_BUSY");
  Core::Resource statusRsrc;

  UTL_SERIALIZER serializer(pins, criteria);
  serializer.SetInt(CRITERIA_ID_GATE_STATE, value);
  UTL_SERIALIZER_PHX_ITER itr(serializer);
  for (itr.Begin(); !itr.End(); ++itr) {
    // serializer guarantees all rsrcs in loop are within the same segment
    VI_GATE_STATE const gateState(static_cast<VI_GATE_STATE>(itr.GetNewIntValue(CRITERIA_ID_GATE_STATE)));

    double force(0.0), forceOld(0.0);
    if ( VI_GATE_ON == gateState ) {
      // set the hardware to force the cached voltage value
      force = itr.GetOldDoubleValue(CRITERIA_ID_FV_VALUE);
    } else {
      // set the hardware to force 0V without changing the cached voltage value or range
      forceOld = itr.GetOldDoubleValue(CRITERIA_ID_FV_VALUE);
    }
    double const fvrange(itr.GetOldDoubleValue(CRITERIA_ID_FV_RANGE));
#if 0
    VI_GATE_STATE const activeGateState(static_cast<VI_GATE_STATE>(itr.GetOldIntValue(CRITERIA_ID_GATE_STATE)));
    std::cout << itr.GetResource() << " Gate(New,Old)=(" << gateState << "," << activeGateState << ")"
                                   << " Force(New,Old)=(" << force << "," << forceOld << ")"
                                   << " Range(New,Old)=(" << fvrange << ")"
                                   <<  std::endl;
#endif
    if ( force != forceOld ) {
      Core::Register &reg(itr.GetRegister());
      Core::Resource rsrcGanged(itr.GetResource());
      expandGangedRrcs(rsrcGanged);
      reg.setResource(rsrcGanged);
      int usTimeout(prforceVSetup->writeForce(reg, rsrcGanged, force, forceOld, fvrange, fvrange));
      if ( 0 < usTimeout ) {
        statusRsrc += rsrcGanged;
        status.append(reg, usTimeout);
      }
      FloatS voltage(force);
      FloatS vrange(fvrange);
      DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_FV, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, voltage, vrange, UTL_VOID, UTL_VOID);
      pSwPowerMonitor->UpdatePowerUsed(rsrcGanged, taskInfo);
    }
  }

  if ( statusRsrc.any() ) {
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(statusRsrc)); // segRsrcTimedOut has same lifetime as status
    if ( segRsrcTimedOut.any() ) {
      std::ostringstream msg;
      msg << "Gate timeout waiting for force settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
    }
  }
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Trigger                 ---------------------------
//-----------------------------------------------------------------------------------------------------

bool DPS1_PR_TRIGGER_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
  VITriggerTypeS const &type(val.Type);

  switch ( val.Task ) {
  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK: {
    // call all validates even if one fails
    bool isPass(true);
    bool invalidSetup(false);  // true if invalid setup was already reported

    std::unique_lock<std::recursive_mutex> lock(mtx());
    bool const isDps16Compa(rsrcDps16Compa.hasIntersect(pins.GetFilteredTesterBusResource()));
    lock.unlock();
    if (isDps16Compa) {
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "DPS1 pins marked as DPS16 compatible can not be used with external triggering",
                      *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), "Task", IntS(val.Task), "Type", type, __FILE__, __LINE__);
      isPass = false;
    }

    // SyncRef was validated in the VI generic layer
    //StringM1D syncRef(pins.GetNumPins(), StringM(val.SyncRef));
    if ( DEBUG_FLAG ) std::cout << "DPS1_PR_TRIGGER_SETUP Validate for SyncLines: " << val.SyncRefLine << std::endl;

    if ( VI_TRIGGER_START == type ) {
      //isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START,      pins, syncRef);
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, pins, val.SyncRefLine);
    } else if ( VI_TRIGGER_STEP == type ) {
      //isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,       pins, syncRef);
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,  pins, val.SyncRefLine);
    } else {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Invalid Trigger Type",
                      *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), "Task", IntS(val.Task), "Type", type, __FILE__, __LINE__);
      isPass = false;
    }
    isPass &= validateSyncRefLine(pins, val.SyncRefLine);

    // Report an error if the measurement engine is not idle
    for ( LTXC::Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      //Core::Resource const &rsrc(segItr.getFirstResourceItem()); // use single rsrcItem for speed
      LTXC::Core::RegisterBus &regBus((*segItr).getRegisterBus());

      LTXC::Core::HwStatus::ItemPtr meas_busy_ptr(regBus.getStatusItem("MEAS_BUSY").get());
      bool meas_busy(meas_busy_ptr->isSet());

      LTXC::Core::HwStatus::ItemPtr meas_armed_ptr(regBus.getStatusItem("MEAS_ARMED").get());
      bool meas_armed(meas_armed_ptr->isSet());

      if ( !invalidSetup && (meas_busy || meas_armed) ) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Can not change trigger setup when measure engine is armed or busy",
                        *propMgr->GetCurrentPins(), NO_SITES, "Slot", IntS(segItr.getSlotId()), "Property", GetName(),
                        "Task", IntS(val.Task), "Type", type, __FILE__, __LINE__);
        isPass = false;
        invalidSetup = true;
      }
    }
    if ( !isPass ) {
      return false;
    }
    break;
  }
  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK: {
    // call all validates even if one fails
    bool isPass(true);
    bool invalidTT(false);  // true if invalid trigger type was already reported
    bool invalidSetup(false);  // true if invalid setup was already reported

    // atomic validation
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    lock.unlock();
    for ( LTXC::Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      Core::Resource const &rsrc(segItr.getFirstResourceItem()); // use single rsrcItem for speed
      if ( !lrsrcDps16Compa.hasIntersect(rsrc) ) {
        if ( !invalidTT && (VI_TRIGGER_START != type) && (VI_TRIGGER_STEP != type) ) {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                          "Invalid Trigger Type",
                          *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), "Task", IntS(val.Task),
                          "Type", type, __FILE__, __LINE__);
          isPass = false;
          invalidTT = true;
        }
      }

      // Report an error if the measurement engine is not idle
      LTXC::Core::RegisterBus &regBus((*segItr).getRegisterBus());

      LTXC::Core::HwStatus::ItemPtr meas_busy_ptr(regBus.getStatusItem("MEAS_BUSY").get());
      bool meas_busy(meas_busy_ptr->isSet());

      LTXC::Core::HwStatus::ItemPtr meas_armed_ptr(regBus.getStatusItem("MEAS_ARMED").get());
      bool meas_armed(meas_armed_ptr->isSet());

      if ( !invalidSetup && (meas_busy || meas_armed) ) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Can not change trigger setup when measure engine is armed or busy",
                        *propMgr->GetCurrentPins(), NO_SITES, "Slot", IntS(segItr.getSlotId()), "Property", GetName(),
                        "Task", IntS(val.Task), "Type", type, __FILE__, __LINE__);
        isPass = false;
        invalidSetup = true;
      }
    }
    if ( !isPass ) {
      return false;
    }
    break;
  }
  case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
    // DPS16 compatible behavior No-Op (do not report an error when a request to disconnect a source trigger is made)
    break;
  case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported Task for DPS1", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

bool DPS1_PR_TRIGGER_SETUP::validateSyncRefLine(utl_IPinML const &pins, IntM1D const &value) const
{
  Core::Resource rsrcStore;
  typedef std::map<int, int> ValByRsrcMap; // <resID, value>
  ValByRsrcMap valStore;
  utl_IPinMLIter pinItr;
  utl_IRIntM1DIter valItr(value, pinItr);
  for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    int const val(*valItr);
    int inst(indexerBoard->GetPinInstance(*pinItr));
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());

    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    int const segId(segRsrcId.getMask().first());
    if ( rsrcStore.hasIntersect(segRsrcId) && valStore.count(segId) && (valStore.at(segId) != val) ) {
      std::ostringstream msg;
      msg << "All pins to be measured per DPS1 instrument slot must use the same SyncRefLine. SyncRefLine /*"
          << val << "*/ for resource " << rsrc.getName() << " does not match SyncRefLine /*"
          << valStore.at(segId) << "*/ in segment /*" << rsrcStore.getFirstResourceItem().getRegisterBus().getName() << "*/";
      UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(),
                      *propMgr->GetCurrentPins(), NO_SITES, GetName(), value, __FILE__, __LINE__);
      return false;
    }
    else if ( rsrcStore.hasIntersect(segRsrcId) )
      continue;
    else {
      rsrcStore +=segRsrcId;
      valStore.insert(ValByRsrcMap::value_type(segId, val));
    }
  }
  return true;
}

void DPS1_PR_TRIGGER_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
  //VITriggerTypeS const &type(val.Type);
  bool const isTypeStart(VI_TRIGGER_START == val.Type);

  switch ( val.Task ) {
  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK: {
    // If here syncRef is always set
    // syncRef and SyncRefLine are guaranteed to be valid by caller
    StringS const &syncRef(val.SyncRef);
    utl_IPinMLIter pinItr;
    utl_IRIntM1DIter syncLineItr(val.SyncRefLine, pinItr);

    if ( isTypeStart ) {
      // loop per pin is ok here, hw still is written once per board thanks to cache updated with indexerBoard
      for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
        int const inst(indexerBoard->GetPinInstance(*pinItr));
        int const syncLine(*syncLineItr);
        // detect if any value needs to be modified
        if ( !prMeasTrigStateStart->IsRedundant(inst, CONNECT_ON) ||
             !prMeasTrigSyncRefStart->IsRedundant(inst, syncRef) ||
             !prMeasTrigSyncLineStart->IsRedundant(inst, syncLine) ) {
          Core::Register &reg(hwc.getRegister());
          reg.setResource(pinItr->GetTesterBusResourceItem());
          reg.write(MEAS_CSR, (MEAS_CSR_MEAS_TRIG_MODE_WE | MEAS_CSR_HWTRIG_EN_WE));  // Start Trigger Mode, H/W Trig disabled (until Start cmd is issued)
          reg.write(TRG_SRC_SEL, (TRG_SRC_SEL_TRG_WE | ((syncLine << TRG_SRC_SEL_TRG_OFFSET) & TRG_SRC_SEL_TRG)));

          // Need to update the start and step cache AFTER a successful write to the hw (step gets updated in case trigger was changed from step to start)
          prMeasTrigStateStart->SetCache(inst, CONNECT_ON);
          prMeasTrigStateStep->SetCache(inst, CONNECT_OFF);
          prMeasTrigSyncRefStart->SetCache(inst, syncRef);
          prMeasTrigSyncRefStep->SetCache(inst, "");
          prMeasTrigSyncLineStart->SetCache(inst, syncLine);
          prMeasTrigSyncLineStep->SetCache(inst, syncLine);
        }
      }
    } else { // VI_TRIGGER_STEP
      // loop per pin is ok here, hw still is written once per board thanks to cache updated with indexerBoard
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst(indexerBoard->GetPinInstance(*pinItr));
        int const syncLine(*syncLineItr);
        // detect if any value needs to be modified
        if ( !prMeasTrigStateStep->IsRedundant(inst, CONNECT_ON) ||
             !prMeasTrigSyncRefStep->IsRedundant(inst, syncRef) ||
             !prMeasTrigSyncLineStep->IsRedundant(inst, syncLine) ) {
          Core::Register &reg(hwc.getRegister());
          reg.setResource(pinItr->GetTesterBusResourceItem());
          reg.write(MEAS_CSR, (MEAS_CSR_MEAS_TRIG_MODE_WE | MEAS_CSR_MEAS_TRIG_MODE | MEAS_CSR_HWTRIG_EN_WE));  // Step Trigger Mode, H/W Trig disabled (until Start cmd is issued)
          reg.write(TRG_SRC_SEL, (TRG_SRC_SEL_TRG_WE | ((syncLine << TRG_SRC_SEL_TRG_OFFSET) & TRG_SRC_SEL_TRG)));

          // Need to update the start and step cache AFTER a successful write to the hw (start gets updated in case trigger was changed from start to step)
          prMeasTrigStateStart->SetCache(inst, CONNECT_OFF);
          prMeasTrigStateStep->SetCache(inst, CONNECT_ON);
          prMeasTrigSyncRefStart->SetCache(inst, "");
          prMeasTrigSyncRefStep->SetCache(inst, syncRef);
          prMeasTrigSyncLineStart->SetCache(inst, syncLine);
          prMeasTrigSyncLineStep->SetCache(inst, syncLine);
        }
      }
    }
    break;
  }
  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK: {
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    lock.unlock();
    // Triggers are a per segment feature
    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      Core::Resource const &rsrc(segItr.getFirstResourceItem());
      // No-Op for pins marked as DPS16 behavior
      if ( !lrsrcDps16Compa.hasIntersect(rsrc) ) {
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        utl_IPinMLIter pinItr;
        pinItr = segPins.Begin();
        int const seg_inst(indexerBoard->GetPinInstance(*pinItr)); // for attributes that are per seg
        DPS1_PR_TRIGGER_STATE   *prMeasTrigState(isTypeStart ? prMeasTrigStateStart : prMeasTrigStateStep);
        DPS1_PR_TRIGGER_SYNCREF *prMeasTrigSyncRef(isTypeStart ? prMeasTrigSyncRefStart : prMeasTrigSyncRefStep);
        DPS1_PR_INT_PM1D        *prMeasTrigSyncLine(isTypeStart ? prMeasTrigSyncLineStart : prMeasTrigSyncLineStep);

        // Skip if already in disconnected state
        if ( !prMeasTrigState->IsRedundant(seg_inst, CONNECT_OFF) ||
             !prMeasTrigSyncRef->IsRedundant(seg_inst, "") ) {
          Core::Register &reg(hwc.getRegister());
          reg.setResource(rsrc);
          reg.write(MEAS_CSR, (MEAS_CSR_MEAS_TRIG_MODE_WE | MEAS_CSR_HWTRIG_EN_WE));
          reg.write(TRG_SRC_SEL, (TRG_SRC_SEL_TRG_WE | ((TRG_SRC_SEL_TRG_RESET << TRG_SRC_SEL_TRG_OFFSET) & TRG_SRC_SEL_TRG)));

          // Need to update the cache AFTER a successful write to the hw
          prMeasTrigState->SetCache(seg_inst, CONNECT_OFF);
          prMeasTrigSyncRef->SetCache(seg_inst, "");
          prMeasTrigSyncLine->SetCache(seg_inst, DPS1_SYNCLINE_DEF);
        }
      }
    }
    break;
  }
  case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
    // DPS16 compatible behavior No-Op (do not report an error when a request to disconnect a source trigger is made)
    break;
  case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
  default:
    // validate guarantees never here
    if ( DEBUG_FLAG ) std::cout<<"VI_PR_TRIGGER_CONNECT Write called for DPS1 with unsupported task = "<<val.Task<<std::endl;
    break;
  }
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Clamp & Force              ---------------------------
//-----------------------------------------------------------------------------------------------------

DPS1_FORCEV_SETUP::DPS1_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DPS1_PR_GATE_STATE *prGateState, DPS1_PR_FLOAT_PM1D *prForceV,
  DPS1_PR_FLOAT_PM1D *prForceVRange, DPS1_PR_FLOAT_PM1D_IF *prClampISrc, DPS1_PR_FLOAT_PM1D_IF *prMeasureIRange, UTL_PROPERTY_FLOAT_PM1D *prGangIfactor) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
  prGateState(prGateState), prForceV(prForceV), prForceVRange(prForceVRange), prClampISrc(prClampISrc), prMeasureIRange(prMeasureIRange), prGangIfactor(prGangIfactor)
{
  // UTL_VI_FORCEV_TASK, UTL_VI_FORCEV_WITH_RANGE_TASK & UTL_VI_FORCEV_WITH_CLAMPS_TASK
  criteriaFV.AddInt(CRITERIA_ID_FV_GATE,            UTL_CRITERION_SCALAR, prGateState);
  criteriaFV.AddDouble(CRITERIA_ID_FV_VALUE,        UTL_CRITERION_SCALAR, prForceV);
  criteriaFV.AddDouble(CRITERIA_ID_FV_VALUE_CACHE,  UTL_CRITERION_SCALAR, prForceV);
  criteriaFV.AddDouble(CRITERIA_ID_FV_RANGE,        UTL_CRITERION_SCALAR, prForceVRange);
  criteriaFV.AddDouble(CRITERIA_ID_FV_RANGE_CACHE,  UTL_CRITERION_SCALAR, prForceVRange);
  criteriaFV.AddDouble(CRITERIA_ID_FV_CLAMPI_SRC,   UTL_CRITERION_SCALAR, prClampISrc);
  criteriaFV.AddDouble(CRITERIA_ID_FV_CLAMPI_SRC_CACHE, UTL_CRITERION_SCALAR, prClampISrc);
  criteriaFV.AddDouble(CRITERIA_ID_FV_MI_RANGE,     UTL_CRITERION_SCALAR, prMeasureIRange);
  criteriaFV.AddDouble(CRITERIA_ID_FV_GANG_IFACTOR, UTL_CRITERION_SCALAR, prGangIfactor);
  // UTL_VI_SET_ICLAMPS_TASK & UTL_VI_MEASURE_IRANGE_TASK
  criteriaCI.AddDouble(CRITERIA_ID_CI_CLAMPI_SRC,   UTL_CRITERION_SCALAR, prClampISrc);
  criteriaCI.AddDouble(CRITERIA_ID_CI_CLAMPI_SRC_CACHE, UTL_CRITERION_SCALAR, prClampISrc);
  criteriaCI.AddDouble(CRITERIA_ID_CI_MI_RANGE,     UTL_CRITERION_SCALAR, prMeasureIRange);
  criteriaCI.AddDouble(CRITERIA_ID_CI_MI_RANGE_CACHE, UTL_CRITERION_SCALAR, prMeasureIRange);
  criteriaCI.AddDouble(CRITERIA_ID_CI_FV_RANGE,     UTL_CRITERION_SCALAR, prForceVRange);
  criteriaCI.AddDouble(CRITERIA_ID_CI_GANG_IFACTOR, UTL_CRITERION_SCALAR, prGangIfactor);
}

bool DPS1_FORCEV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_FORCEV_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));
  bool isPass(true);
  switch ( val.Task ) {
  case UTL_VI_FORCEV_TASK: // for this task, val.Vrange is identical to val.Vforce
  case UTL_VI_FORCEV_WITH_RANGE_TASK:
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    // atomic validation
    // call all appropriate validates even if one fails
    //tmankuly SPR 165452
    //isPass = propMgr->ValidateProperty(VI_PR_VFORCE, pins, val.Vforce);
    isPass = prForceV->Validate(pins,val.Vforce);
    
    if ( UTL_VI_FORCEV_TASK != val.Task )
      //tmankuly SPR 165452
      //isPass &= propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, val.Vrange);
      isPass &= prForceVRange->Validate(pins,val.Vrange);
    
    if ( val.Iclampmax != UTL_VOID )
      //tmankuly SPR 165452
      //isPass &= propMgr->ValidateProperty(VI_PR_ICLAMP_MAX, pins, val.Iclampmax);
      isPass &= prClampISrc->Validate(pins,val.Iclampmax);

    if ( isPass && (UTL_VI_FORCEV_TASK != val.Task) ) {
      // inter-dependent validation
      utl_IPinMLIter pinItr;
      utl_IRFloatM1DIter forceItr(val.Vforce, pinItr);
      utl_IRFloatM1DIter rangeItr(val.Vrange, pinItr);
      for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
        double const force(fabs(*forceItr));
        double const range(fabs(*rangeItr));
        // validate force against user constrained range
        if ((force - range) > getHwRangeV(range).lsb.coeff[Core::InstrCal::COEFF_C1]) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
              *pinItr,
              propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(*forceItr),
              propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*rangeItr),
              "Min constraint", FloatS(DPS1_FORCEV_MIN),
              "Max constraint", FloatS(range),
              __FILE__, __LINE__);
          isPass = false;
          break;
        }
      }
    }
    if ( isPass ) {
      // promote user fvrange to hw range
      FloatM1D hwRange(pins.GetNumPins());
      promoteRangeV(pins, hwRange, val.Vrange);
      DPS1_SWPM_TASK_INFO taskInfo((UTL_VI_FORCEV_WITH_CLAMPS_TASK == val.Task) ? DPS1_SWPM_TASK_FV_ISRC : DPS1_SWPM_TASK_FV,
    	  UTL_VOID, val.Vforce, hwRange, val.Iclampmax, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
      isPass = pSwPowerMonitor->CheckValidPowerResults(pins, taskInfo);
    }
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK: {
    // atomic validation
    isPass = propMgr->ValidateProperty(VI_PR_ICLAMP_MAX, pins, val.Iclampmax);
    if ( isPass ) {
      // inter-dependent validation
      DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_ISRC, UTL_VOID, UTL_VOID, UTL_VOID, val.Iclampmax, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
      isPass = pSwPowerMonitor->CheckValidPowerResults(pins, taskInfo);
    }
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported Task (VI.Force, VI.ForceV or VI.SetClampsI) for DPS1", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    isPass = false;
  }
  return isPass;
}

void DPS1_FORCEV_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  UTL_VI_FORCEV_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_FORCEV_TASK: // force within range per pin thus still need to take into account ranges
  case UTL_VI_FORCEV_WITH_RANGE_TASK:
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    // promote to hw range
    FloatM1D hwRange(pins.GetNumPins());
    promoteRangeV(pins, hwRange, val.Vrange);

    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    lock.unlock();
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,DAC_RNG_BUSY");
    Core::Resource statusRsrc;
    UTL_SERIALIZER serializer(pins, criteriaFV);
    serializer.SetDouble(CRITERIA_ID_FV_VALUE, val.Vforce);
    serializer.SetDouble(CRITERIA_ID_FV_RANGE, hwRange);
    if ( UTL_VI_FORCEV_WITH_CLAMPS_TASK == val.Task )
      serializer.SetDouble(CRITERIA_ID_FV_CLAMPI_SRC, val.Iclampmax);
    UTL_SERIALIZER_PHX_ITER itr(serializer);

    for (itr.Begin(); !itr.End(); ++itr) {
      // serializer guarantees all rsrcs in loop are within the same segment
      Core::Register &reg(itr.GetRegister());
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(itr.GetResource().getFirstResourceItem()));
      double const fvrangeNew(itr.GetNewDoubleValue(CRITERIA_ID_FV_RANGE));
      double const fvrangeOld(itr.GetOldDoubleValue(CRITERIA_ID_FV_RANGE_CACHE));
      double const gangIfactor(itr.GetOldDoubleValue(CRITERIA_ID_FV_GANG_IFACTOR));
      double const rangeiGanged(itr.GetOldDoubleValue(CRITERIA_ID_FV_MI_RANGE));
      double const cisrcGangedOld(itr.GetOldDoubleValue(CRITERIA_ID_FV_CLAMPI_SRC_CACHE));
      double const cisrcGanged((UTL_VI_FORCEV_WITH_CLAMPS_TASK == val.Task) ? itr.GetNewDoubleValue(CRITERIA_ID_FV_CLAMPI_SRC) : cisrcGangedOld);

      double fvNew(itr.GetNewDoubleValue(CRITERIA_ID_FV_VALUE));
      double fvOld(itr.GetOldDoubleValue(CRITERIA_ID_FV_VALUE_CACHE));
      if (VI_GATE_ON != itr.GetOldIntValue(CRITERIA_ID_FV_GATE))
        fvNew = fvOld = 0.0;

      Core::Resource rsrcGangedList[GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE];
      getGangedRrcsByMultiplier(itr.GetResource(), rsrcGangedList);
      for (int multiplier(1); multiplier < GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE; multiplier <<= 1) {
        Core::Resource const &rsrcGanged(rsrcGangedList[multiplier]);
        if (rsrcGanged.any()) {
          // The iclamp is limited to 2A if any of the following conditions are true:
          // - DPS16 compatible pin,
          // - DPS1 pin ganged based on 2A per channel
          // - 6v force range is selected
          double const vrangeIsrcLimit((isDps16Compa || ((1 < multiplier) && (DPS16_CLAMPI_SRC_MAX == gangIfactor)) ||
                                       (DPS1_FORCEV_MAX_LI == fvrangeNew)) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
          double const vrangeIsrcLimitOld((isDps16Compa || ((1 < multiplier) && (DPS16_CLAMPI_SRC_MAX == gangIfactor)) ||
                                          (DPS1_FORCEV_MAX_LI == fvrangeOld)) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
          double const rangei(rangeiGanged / multiplier); // hw rangemi
          double const cisrchw(promoteClampI(min(rangei, vrangeIsrcLimit), cisrcGanged / multiplier));
          double const cisrchwOld(promoteClampI(min(rangei, vrangeIsrcLimitOld), cisrcGangedOld / multiplier));

          // Order of operations is based on changes in FV, FVR and Isrc to avoid clamp alarms as much as possible
          // while still trying to abide by the 2A clamp limit in the 6v range
          reg.setResource(rsrcGanged);

          if ( ((cisrchwOld < cisrchw) && (fvrangeOld <= fvrangeNew)) ||
               ((cisrchw < cisrchwOld) && ((fvOld < fvNew) || ((fvOld == fvNew) && (fvrangeOld <= fvrangeNew)))) ) {
            // handle clamp adjustment before changing the fv settings
            statusRsrc += rsrcGanged;
            writeClampI(reg, rsrcGanged, cisrchw);
            status.append(reg, usTimeoutMaxIDacBusy);
          }

          int usTimeout(writeForce(reg, rsrcGanged, fvNew, fvOld, fvrangeNew, fvrangeOld));

          if (0 != usTimeout) {
            statusRsrc += rsrcGanged;
            status.append(reg, usTimeout);
          }

          if ( ((fvrangeNew < fvrangeOld) && ((cisrchwOld < cisrchw) || ((cisrchw < cisrchwOld) && (fvOld == fvNew)))) ||
               ((cisrchw < cisrchwOld) && (fvNew < fvOld)) ) {
            // handle clamp adjustment after changing the fv settings
            statusRsrc += rsrcGanged;
            writeClampI(reg, rsrcGanged, cisrchw);
            status.append(reg, usTimeoutMaxIDacBusy);
          }

          if ( (fvOld != fvNew) || (cisrchwOld != cisrchw) ) {
            FloatS vforce(fvNew);
            FloatS clampImax(cisrchw);
            FloatS mirange(rangei);
            DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_FV_ISRC, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, vforce, UTL_VOID, clampImax, mirange);
            pSwPowerMonitor->UpdatePowerUsed(rsrcGanged, taskInfo);
          }
        }
      }
    }
    if ( statusRsrc.any() ) {
      Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(statusRsrc)); // segRsrcTimedOut has same lifetime as status
      if (segRsrcTimedOut.any()) {
        std::ostringstream msg;
        msg << "Timeout waiting for force, clamp or force range settling times for resources " << segRsrcTimedOut;
        COSMOS_THROW(Cosmos::RuntimeError, "DAC or DAC_RNG timeout", msg.str());
      }
    }
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK: {
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    lock.unlock();
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY");
    Core::Resource statusRsrc;
    UTL_SERIALIZER serializer(pins, criteriaCI);
    serializer.SetDouble(CRITERIA_ID_CI_CLAMPI_SRC, val.Iclampmax);
    UTL_SERIALIZER_PHX_ITER itr(serializer);
    for (itr.Begin(); !itr.End(); ++itr) {
      // serializer guarantees all rsrcs in loop are within the same segment
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(itr.GetResource().getFirstResourceItem()));
      double const fvrange(itr.GetOldDoubleValue(CRITERIA_ID_CI_FV_RANGE));
      double const gangIfactor(itr.GetOldDoubleValue(CRITERIA_ID_CI_GANG_IFACTOR));
      double const rangeiGanged(itr.GetOldDoubleValue(CRITERIA_ID_CI_MI_RANGE_CACHE));
      double const cisrcGanged(itr.GetNewDoubleValue(CRITERIA_ID_CI_CLAMPI_SRC));
      double const cisrcGangedOld(itr.GetOldDoubleValue(CRITERIA_ID_CI_CLAMPI_SRC_CACHE));
      Core::Resource rsrcGangedList[GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE];
      getGangedRrcsByMultiplier(itr.GetResource(), rsrcGangedList);
      for (int multiplier(1); multiplier < GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE; multiplier <<= 1) {
        Core::Resource const &rsrcGanged(rsrcGangedList[multiplier]);
        if (rsrcGanged.any()) {
          // The iclamp is limited to 2A if any of the following conditions are true:
          // - DPS16 compatible pin,
          // - DPS1 pin ganged based on 2A per channel
          // - 6v force range is selected
          double const vrangeIsrcLimit((isDps16Compa || ((1 < multiplier) && (DPS16_CLAMPI_SRC_MAX == gangIfactor)) ||
                                       (DPS1_FORCEV_MAX_LI == fvrange)) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
          double const rangei(rangeiGanged / multiplier); // hw rangemi
          double const ilimit(min(rangei, vrangeIsrcLimit));
          double const cisrchw(promoteClampI(ilimit, cisrcGanged / multiplier));
          double const cisrchwOld(promoteClampI(ilimit, cisrcGangedOld / multiplier));
          if (cisrchwOld != cisrchw) {
            Core::Register &reg(itr.GetRegister());
            reg.setResource(rsrcGanged);
            statusRsrc += rsrcGanged;
            writeClampI(reg, rsrcGanged, cisrchw);
            status.append(reg, usTimeoutMaxIDacBusy);

            FloatS clampImax(cisrchw);
            FloatS mirange(rangei);
            DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_ISRC, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, clampImax, mirange);
            pSwPowerMonitor->UpdatePowerUsed(rsrcGanged, taskInfo);
          }
        }
      }
    }
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(statusRsrc)); // segRsrcTimedOut has same lifetime as status
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for clamp settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
    }
    break;
  }
  default:
    // validate guarantees never here
    if ( DEBUG_FLAG ) std::cout<<"VI_PR_FORCEV_SETUP Write called for DPS1 with unsupported task = "<<val.Task<<std::endl;
    break;
  }
}

unsigned int DPS1_FORCEV_SETUP::getVslewTime(int const deltaDacCodes, double const hwrange)
{
  unsigned int vSlewTime(0);
  if ( 0 != deltaDacCodes ) {
    // Calculate the number of microseconds it should take for the firmware to slew the DAC output by the specified number of DAC codes
    unsigned int const ddc_abs((deltaDacCodes < 0) ? abs(deltaDacCodes) : deltaDacCodes);
    double const stepSize((hwrange <= rangeValuesFV[DPS1::RANGEFV_1_5V].dval) ? (DPS1_DAC_CODES_PER_STEP * 4) : DPS1_DAC_CODES_PER_STEP);  // SPR 164387
    unsigned int const steps(static_cast<unsigned int>(static_cast<int>(ceil(ddc_abs / stepSize))));
    vSlewTime = static_cast<unsigned int>((steps * (DPS1_DAC_CAL_CORRECT_TIME + DPS1_SEND_DAC_DATA_MAX_TIME)) + 0.5);
  }
  if ( DEBUG_FLAG ) {
    std::cout << " => DAC Slew time(us) = " << vSlewTime << std::endl;
  }
  return(vSlewTime);
}

int DPS1_FORCEV_SETUP::writeForce(Core::Register &reg, Core::Resource const &rsrc, double const force, double const forceOld, double const hwrange, double const hwrangeOld)
{
  int usTimeout(0);
  if (rsrc.any()) {
    bool const isForceModified(forceOld != force);
    // Note that any range change requires a subsequent dac update to get the correct cal factors to be applied by the firmware
    bool const isRangeModified(hwrangeOld != hwrange);
    if (isForceModified || isRangeModified) {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Phoenix::CpiStatusPooler status(hwc, "DAC_SER_ACT");
      Core::HwStatus::ItemPtr power_alarm_ptr(reg.getStatusItem("POWER_ALARM").get());
      if ( power_alarm_ptr->isClear() ) {
        // wait for DAC_SER_ACT to be de-asserted
        // segRsrcTimedOut has same lifetime as status
        // Timeout is based on usTimeoutMaxVDacBusy since it is the worst case time for the DAC Serializer in the F/W to be busy
        // Each channel has a DAC serializer that is shared for the dual DAC (AD5065) - 1 DAC for V, 1 DAC for I
        // TODO - For possible PTE improvement, don't use DAC_SER_ACT from STATUS register which covers all channels, use DAC_SER_ACT from targeted channels DAC_CSR register
        Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, usTimeoutMaxVDacBusy));
        if (segRsrcTimedOut.any()) {
          std::ostringstream msg;
          msg << "writeForce: Waiting for DAC idle for resources " << segRsrcTimedOut;
          COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
        }
        reg.setResource(rsrc); // restore setup to talk to all originally intended channels
      }
      unsigned const slewControlDisable(DAC_V_SLEW_EN_WE);
      unsigned slewControlEnable(DAC_V_SLEW_EN_WE | DAC_V_SLEW_EN);

      RangeValue const &rval(getHwRangeV(hwrange));
      unsigned dac_vref_new(convertDouble2Int(force, rval.lsb));
      unsigned dac_vref_regdata(DAC_V_REF_VAL_WE | ((dac_vref_new << DAC_V_REF_VAL_OFFSET) & DAC_V_REF_VAL));
      RangeValue const &rvalOld(!isRangeModified ? rval : getHwRangeV(hwrangeOld));
      unsigned dac_vref_old(convertDouble2Int(forceOld, rvalOld.lsb));
      unsigned dac_vref_oldForce_newRange(convertDouble2Int(forceOld, rval.lsb));
      unsigned dac_vref_newForce_oldRange(convertDouble2Int(force, rvalOld.lsb));

      unsigned int usTicks_a(static_cast<unsigned int>(static_cast<int>(ceil(DPS1_VDAC_NUM_CODES / DPS1_DAC_CODES_PER_STEP) * (DPS1_POWER_CALC_TIME + DPS1_DAC_CAL_CORRECT_TIME + DPS1_SEND_DAC_DATA_MAX_TIME))));
      unsigned int usTicks_b(static_cast<unsigned int>((DPS1_DAC_CAL_CORRECT_TIME + DPS1_SEND_DAC_DATA_MAX_TIME) + 0.5));
      unsigned usMaxDacUpdateTime(ceil(1.1 * usTicks_a));  // use a 10% guardband
      unsigned usMaxDacDirtyTime(ceil(1.1 * usTicks_b));
      unsigned int slewTime_us(0);

      if ( hwrangeOld < hwrange ) {
        // Moving from 1.5V range to 6V range
        slewControlEnable |= (DAC_V_SLEW_VAL_WE | ((DAC_V_SLEW_VAL_RESET << DAC_V_SLEW_VAL_OFFSET) & DAC_V_SLEW_VAL));  // set the slew rate for the 6V range
        if ( dac_vref_oldForce_newRange != dac_vref_old ) {
          reg.write(DAC_V_SLEW, slewControlDisable);
          reg.write(DAC_V_REF, (DAC_V_REF_VAL_WE | ((dac_vref_oldForce_newRange << DAC_V_REF_VAL_OFFSET) & DAC_V_REF_VAL)));
          // Wait for DAC to receive the just written DAC value before changing the range to minimize transients
          // wait for DAC_SER_ACT to be de-asserted
          // TODO - For possible PTE improvement, don't use DAC_SER_ACT from STATUS register which covers all channels, use DAC_SER_ACT from targeted channels DAC_CSR register
          Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, usMaxDacUpdateTime));
          if (segRsrcTimedOut.any()) {
            std::ostringstream msg;
            msg << "writeForce(pre-range increase): Waiting for DAC idle for resources " << segRsrcTimedOut;
            COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
          }
          reg.setResource(rsrc); // restore setup to talk to all originally intended channels
        }
        reg.write(DAC_CSR, DAC_CSR_DAC_RNG_WE | ((rval.ival << DAC_CSR_DAC_RNG_OFFSET) & DAC_CSR_DAC_RNG));
        reg.write(DAC_V_SLEW, slewControlEnable);
        reg.write(DAC_V_REF, dac_vref_regdata);
        slewTime_us = getVslewTime(dac_vref_new - dac_vref_oldForce_newRange, hwrange);
      } else if ( hwrange < hwrangeOld ) {
        // Moving from 6V range to 1.5V range
        if ( dac_vref_newForce_oldRange != dac_vref_old ) {
          slewControlEnable |= (DAC_V_SLEW_VAL_WE | ((DAC_V_SLEW_VAL_RESET << DAC_V_SLEW_VAL_OFFSET) & DAC_V_SLEW_VAL));  // set the slew rate for the 6V range
          reg.write(DAC_V_SLEW, slewControlEnable);
          // slew to new DAC code in the old range
          reg.write(DAC_V_REF, (DAC_V_REF_VAL_WE | ((dac_vref_newForce_oldRange << DAC_V_REF_VAL_OFFSET) & DAC_V_REF_VAL)));
          // Wait for previous DAC update to complete before disabling slew due to potential for firmware to change range before the slew completed
          // wait for DAC_SER_ACT to be de-asserted
          // TODO - For possible PTE improvement, don't use DAC_SER_ACT from STATUS register which covers all channels, use DAC_SER_ACT from targeted channels DAC_CSR register
          Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, usMaxDacUpdateTime));
          if (segRsrcTimedOut.any()) {
            std::ostringstream msg;
            msg << "writeForce(pre-range decrease): Waiting for DAC idle for resources " << segRsrcTimedOut;
            COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
          }
          reg.setResource(rsrc); // restore setup to talk to all originally intended channels
        }
        reg.write(DAC_V_SLEW, slewControlDisable);
        reg.write(DAC_CSR, DAC_CSR_DAC_RNG_WE | ((rval.ival << DAC_CSR_DAC_RNG_OFFSET) & DAC_CSR_DAC_RNG));
        reg.write(DAC_V_REF, dac_vref_regdata);
        // Wait for DAC to receive the just written DAC value before re-enabling slew due to potential for firmware to perform slew on the previous DAC update request
        // TODO - For possible PTE improvement, don't use DAC_SER_ACT from STATUS register which covers all channels, use DAC_SER_ACT from targeted channels DAC_CSR register
        Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, usMaxDacDirtyTime));
        if (segRsrcTimedOut.any()) {
          std::ostringstream msg;
          msg << "writeForce(post-range decrease): Waiting for DAC idle for resources " << segRsrcTimedOut;
          COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
        }
        reg.setResource(rsrc); // restore setup to talk to all originally intended channels
      } else {
        // Range is not changing
        unsigned const slewRate((hwrange <= rangeValuesFV[DPS1::RANGEFV_1_5V].dval) ? (DAC_V_SLEW_VAL_RESET << 2) : DAC_V_SLEW_VAL_RESET);
        slewControlEnable |= (DAC_V_SLEW_VAL_WE | ((slewRate << DAC_V_SLEW_VAL_OFFSET) & DAC_V_SLEW_VAL));
        reg.write(DAC_V_SLEW, slewControlEnable);
        reg.write(DAC_V_REF, dac_vref_regdata);
        slewTime_us = getVslewTime(dac_vref_new - dac_vref_old, hwrange);
      }

#ifdef DPS1_DEBUG_DAC_V_COR
      std::cout << "Force[" << force << "] Range[" << hwrange << "] DAC_V_COR Code[0x";
      reg.setResource(rsrc.getFirstResourceItem());
      if ( 0 < slewTime_us )
    	  hwc.usDelay().wait(reg.getTag(slewTime_us).get());
      unsigned dac_v_cor(reg.read(DAC_V_COR));
      std::cout << std::setw(4) << std::hex << std::setfill('0') << dac_v_cor << std::dec << "]" << std::endl;
      reg.setResource(rsrc); // restore setup to talk to all originally intended channels
#endif

      usTimeout = usTimeoutMaxVDacBusy;
    }
    // Note: the isink will bleed off voltage in the following conditions
    // ((force < forceOld) || ((force == forceOld) && (hwrangeOld < hwrange))
    // The amount of time for the second condition might be negligible (TBD)
    // This bleed off time should be handled by callers of this method since this method may be in a loop
    // and we only need a single wait for the worst case bleed off time
  }
  return usTimeout;
}

RangeValue const &DPS1_FORCEV_SETUP::getHwRangeV(double range) const
{
  return rangeValuesFV[(range <= rangeValuesFV[DPS1::RANGEFV_1_5V].dval) ? DPS1::RANGEFV_1_5V : DPS1::RANGEFV_6V];
}

// dps16 compatibility: 6V range only
// dps1 native: if (rangev <= 1.5V) then 1.5V else 6V
void DPS1_FORCEV_SETUP::promoteRangeV(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const
{
  std::unique_lock<std::recursive_mutex> lock(mtx());
  Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
  lock.unlock();
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter rangeItr(rangeM1D, pinItr);
  utl_IRWFloatM1DIter hwRangeItr(hwRange, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
    *hwRangeItr = rangeValuesFV[((!lrsrcDps16Compa.hasIntersect(rsrcItem)) &&
                                 (fabs(*rangeItr) <= rangeValuesFV[DPS1::RANGEFV_1_5V].dval)) ?
                                DPS1::RANGEFV_1_5V : DPS1::RANGEFV_6V].dval;
  }
}

// in DPS1_PR_FORCEV_SETUP instead of DPS1_PR_MEASURE_SETUP to avoid circular dependency and also because irange applies to both CI and MI
// promote user (ganged) irange to hw (ganged) irange
void DPS1_FORCEV_SETUP::promoteRangeI(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const
{
  std::unique_lock<std::recursive_mutex> lock(mtx());
  Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
  lock.unlock();
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter rangeItr(rangeM1D, pinItr);
  utl_IRWFloatM1DIter hwRangeItr(hwRange, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
    double const gangMultiplier(getGangMultiplier(rsrcItem));
    double const range(fabs(*rangeItr) / gangMultiplier);
    *hwRangeItr = rangeValuesMI[(lrsrcDps16Compa.hasIntersect(rsrcItem)) ?
                                ((range <= rangeValuesMI[DPS1::RANGEI_200uA].dval) ? DPS1::RANGEI_200uA :
                                 (range <= rangeValuesMI[DPS1::RANGEI_2mA  ].dval) ? DPS1::RANGEI_2mA :
                                 (range <= rangeValuesMI[DPS1::RANGEI_200mA].dval) ? DPS1::RANGEI_200mA :
                                 DPS1::RANGEI_2A) :
                                ((range <= rangeValuesMI[DPS1::RANGEI_20uA ].dval) ? DPS1::RANGEI_20uA :
                                 (range <= rangeValuesMI[DPS1::RANGEI_200uA].dval) ? DPS1::RANGEI_200uA :
                                 (range <= rangeValuesMI[DPS1::RANGEI_2mA  ].dval) ? DPS1::RANGEI_2mA :
                                 (range <= rangeValuesMI[DPS1::RANGEI_20mA ].dval) ? DPS1::RANGEI_20mA :
                                 (range <= rangeValuesMI[DPS1::RANGEI_200mA].dval) ? DPS1::RANGEI_200mA :
                                 (range <= rangeValuesMI[DPS1::RANGEI_2A   ].dval) ? DPS1::RANGEI_2A :
                                 DPS1::RANGEI_8A)].dval;
    *hwRangeItr *= gangMultiplier;
  }
}

// in DPS1_PR_FORCEV_SETUP instead of DPS1_PR_MEASURE_SETUP to avoid circular dependency and also because irange applies to both CI and MI
// range must be the non ganged value
RangeValue const &DPS1_FORCEV_SETUP::getHwRangeI(double range) const
{
#ifdef DPS1_DEBUG
  // PTE disable this check after all calling code has been verified
  if (rangeValuesMI[DPS1::RANGEI_8A].dval < range) // only for protection, should never be here
    COSMOS_THROW(Cosmos::RuntimeError, "Invalid range", "DPS1_FORCEV_SETUP::getHwRangeI(range) should be called with unganged range");
#endif
  return rangeValuesMI[(range <= rangeValuesMI[DPS1::RANGEI_20uA ].dval) ? DPS1::RANGEI_20uA :
                       (range <= rangeValuesMI[DPS1::RANGEI_200uA].dval) ? DPS1::RANGEI_200uA :
                       (range <= rangeValuesMI[DPS1::RANGEI_2mA  ].dval) ? DPS1::RANGEI_2mA :
                       (range <= rangeValuesMI[DPS1::RANGEI_20mA ].dval) ? DPS1::RANGEI_20mA :
                       (range <= rangeValuesMI[DPS1::RANGEI_200mA].dval) ? DPS1::RANGEI_200mA :
                       (range <= rangeValuesMI[DPS1::RANGEI_2A   ].dval) ? DPS1::RANGEI_2A :
                       DPS1::RANGEI_8A];
}

// in DPS1_PR_FORCEV_SETUP instead of DPS1_PR_MEASURE_SETUP to avoid circular dependency and also because irange applies to both CI and MI
void DPS1_FORCEV_SETUP::writeIrange(utl_IPinML const &pins, FloatM1D const &iRange, bool isPromoted)
{
  FloatM1D hwRange(pins.GetNumPins());
  if (isPromoted)
    hwRange = iRange;
  else
    promoteRangeI(pins, hwRange, iRange);

  std::unique_lock<std::recursive_mutex> lock(mtx());
  Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
  lock.unlock();
  // As per F/W, MIrange control is handled as last write wins, thus no interlock governing back-to-back writes to the MEAS_CONFIG register
  //Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  //Phoenix::CpiStatusPooler statusDac(hwc, "DAC_BUSY");
  //Phoenix::CpiStatusPooler status(hwc, "MEAS_CFG_BUSY");
  UTL_SERIALIZER serializer(pins, criteriaCI);
  serializer.SetDouble(CRITERIA_ID_CI_MI_RANGE, hwRange);
  UTL_SERIALIZER_PHX_ITER itr(serializer);
  for (itr.Begin(); !itr.End(); ++itr) {
    // serializer guarantees all rsrcs in loop are within the same segment
    Core::Resource statusDacRsrc;
    bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(itr.GetResource().getFirstResourceItem()));
    double const fvrange(itr.GetOldDoubleValue(CRITERIA_ID_CI_FV_RANGE));
    double const gangIfactor(itr.GetOldDoubleValue(CRITERIA_ID_CI_GANG_IFACTOR));
    double const rangeiGanged(itr.GetNewDoubleValue(CRITERIA_ID_CI_MI_RANGE));
    double const rangeiGangedOld(itr.GetOldDoubleValue(CRITERIA_ID_CI_MI_RANGE_CACHE));
    double const cisrcGanged(itr.GetOldDoubleValue(CRITERIA_ID_CI_CLAMPI_SRC_CACHE));
    Core::Resource rsrcGangedList[GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE];
    getGangedRrcsByMultiplier(itr.GetResource(), rsrcGangedList);
    for (int multiplier(1); multiplier < GANGED_RSRC_BY_MULTIPLIER_ARRAY_SIZE; multiplier <<= 1) {
      Core::Resource const &rsrcGanged(rsrcGangedList[multiplier]);
      if (rsrcGanged.any()) {
        RangeValue const &rval(getHwRangeI(rangeiGanged / multiplier));
        double const rangeiOld(rangeiGangedOld / multiplier); // cached hw rangei
        if (rangeiOld != rval.dval) {
          // Determine the clamp value that should result with respect to this range change
          // The iclamp is limited to 2A if any of the following conditions are true:
          // - DPS16 compatible pin,
          // - DPS1 pin ganged based on 2A per channel
          // - 6v force range is selected
          double const vrangeIsrcLimit((isDps16Compa || ((1 < multiplier) && (DPS16_CLAMPI_SRC_MAX == gangIfactor)) ||
                                       (DPS1_FORCEV_MAX_LI == fvrange)) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
          double const cisrc(cisrcGanged / multiplier);
          double const cisrchw(promoteClampI(min(rval.dval, vrangeIsrcLimit), cisrc));
          double const cisrchwOld(promoteClampI(min(rangeiOld, vrangeIsrcLimit), cisrc));
          int const extraMeasConfigDelay(GetExtraMeasConfigDelayInMicroSec(rval.index));

          Core::Register &reg(itr.GetRegister());
          reg.setResource(rsrcGanged);

          // If range is increasing, update range then clamps; else update clamps then range
          if ( rangeiOld < rval.dval ) {
            reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_IRNG_WE | ((rval.ival << MEAS_CONFIG_MEAS_IRNG_OFFSET) & MEAS_CONFIG_MEAS_IRNG));
            if (extraMeasConfigDelay > 0.0) {
                appendBusyStatus(reg, "MEAS_BUSY", Core::HwStatus::IsClear, usTimeoutMaxAdcIRngBusy, extraMeasConfigDelay);
            }

            // connect some sense line path
            unsigned regVal(DPS_CTRL_IDDQ_EN_WE | DPS_CTRL_HRNG_FET_SW_WE);
            if ((DPS1::RANGEI_200uA == rval.index) || (DPS1::RANGEI_2mA == rval.index))
              regVal |= DPS_CTRL_IDDQ_EN;
            if ((DPS1::RANGEI_20uA != rval.index) && (DPS1::RANGEI_200uA != rval.index) && (DPS1::RANGEI_2mA != rval.index))
              regVal |= DPS_CTRL_HRNG_FET_SW;
            reg.write(DPS_CTRL, regVal);

            //status.append(reg, usTimeoutMaxAdcIRngBusy);

            // update clampi if clampi was limited by rangei or fvrange
            if (cisrchwOld != cisrchw) {
              writeClampI(reg, rsrcGanged, cisrchw);
              //statusDac.append(reg, usTimeoutMaxIDacBusy);
              //statusDacRsrc += rsrcGanged;
            }
          } else {
            // update clampi if clampi was limited by rangei or fvrange
            if (cisrchwOld != cisrchw) {
              writeClampI(reg, rsrcGanged, cisrchw);
              //statusDac.append(reg, usTimeoutMaxIDacBusy);
              //statusDacRsrc += rsrcGanged;
            }

            reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_IRNG_WE | ((rval.ival << MEAS_CONFIG_MEAS_IRNG_OFFSET) & MEAS_CONFIG_MEAS_IRNG));
            if (extraMeasConfigDelay > 0.0) {
                appendBusyStatus(reg, "MEAS_BUSY", Core::HwStatus::IsClear, usTimeoutMaxAdcIRngBusy, extraMeasConfigDelay);
            }

            // connect some sense line path
            unsigned regVal(DPS_CTRL_IDDQ_EN_WE | DPS_CTRL_HRNG_FET_SW_WE);
            if ((DPS1::RANGEI_200uA == rval.index) || (DPS1::RANGEI_2mA == rval.index))
              regVal |= DPS_CTRL_IDDQ_EN;
            if ((DPS1::RANGEI_20uA != rval.index) && (DPS1::RANGEI_200uA != rval.index) && (DPS1::RANGEI_2mA != rval.index))
              regVal |= DPS_CTRL_HRNG_FET_SW;
            reg.write(DPS_CTRL, regVal);

            //status.append(reg, usTimeoutMaxAdcIRngBusy);
          }

          FloatS clampImax(cisrchw);
          FloatS mirange(rval.dval);
          DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_ISRC, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, clampImax, mirange);
          pSwPowerMonitor->UpdatePowerUsed(rsrcGanged, taskInfo);
        }
      }
    }
#if 0
    // TODO revisit in PTE: possible to put this out of loop with proper cache update handling?
    // i.e. store map of rsrc, bitmask of instances and dval
    if (statusDacRsrc.any()) {
      Core::Resource const &segRsrcTimedOut(statusDac.waitAndCheckTimeout(statusDacRsrc)); // segRsrcTimedOut has same lifetime as statusDac
      if (segRsrcTimedOut.any()) {
        std::ostringstream msg;
        msg << "Timeout waiting for clamp settling times for resources " << segRsrcTimedOut;
        COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
      }
    }
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(itr.GetResource())); // segRsrcTimedOut has same lifetime as status
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for measure current range settling time for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "MEAS_RNG timeout", msg.str());
    }
#endif
    // serializer stores the promoted hw value into the property cache
    // GDT shows the promoted hw value
    // MIrange (queued in firmware) settling delay is accounted for in the handling of start measurement requests
  }
}

// rangei and cisrc are the non ganged values
double DPS1_FORCEV_SETUP::promoteClampI(double rangei, double cisrc) const
{
#ifdef DPS1_DEBUG
  // PTE disable this check after all calling code has been verified
  if ((rangeValuesMI[DPS1::RANGEI_8A].dval < rangei) || (rangeValuesCI.dval < cisrc)) // only for protection, should never be here
    COSMOS_THROW(Cosmos::RuntimeError, "Invalid rangei or cisrc", "DPS1_FORCEV_SETUP::promoteClampI(rangei,cisrc) should be called with unganged rangei or cisrc");
#endif
  if (rangei < cisrc)
    cisrc = rangei;
  if (cisrc < DPS1_CLAMPI_SRC_MIN_HW)
    cisrc = DPS1_CLAMPI_SRC_MIN_HW;
  return cisrc;
}

// caller is responsible to set resource
// caller is responsible to handle status pooler after the IDAC is written
// cisrc is the non ganged value
void DPS1_FORCEV_SETUP::writeClampI(Core::Register &reg, Core::Resource const &rsrc, double cisrc)
{
#ifdef DPS1_DEBUG
  // PTE disable this check after all calling code has been verified
  if (rangeValuesCI.dval < cisrc) // only for protection, should never be here
    COSMOS_THROW(Cosmos::RuntimeError, "Invalid cisrc", "DPS1_FORCEV_SETUP::writeClampI(cisrc) should be called with unganged cisrc");
  if (cisrc < DPS1_CLAMPI_SRC_MIN_HW) // only for protection, should never be here
    COSMOS_THROW(Cosmos::RuntimeError, "Invalid cisrc", "DPS1_FORCEV_SETUP::writeClampI(cisrc) should be called with DPS1_CLAMPI_SRC_MIN_HW <= cisrc");
#endif
  if (rsrc.any()) {
    Core::HwStatus::ItemPtr power_alarm_ptr(reg.getStatusItem("POWER_ALARM").get());
    if ( power_alarm_ptr->isClear() ) {
      // wait for DAC_SER_ACT to be de-asserted
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Phoenix::CpiStatusPooler status(hwc, "DAC_SER_ACT");
      // segRsrcTimedOut has same lifetime as status
      // Timeout is based on usTimeoutMaxVDacBusy since it is the worst case time for the DAC Serializer in the F/W to be busy
      // Each channel has a DAC serializer that is shared for the dual DAC (AD5065) - 1 DAC for V, 1 DAC for I
      // TODO - For possible PTE improvement, don't use DAC_SER_ACT from STATUS register which covers all channels, use DAC_SER_ACT from targeted channels DAC_CSR register
      Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, usTimeoutMaxVDacBusy));
      if (segRsrcTimedOut.any()) {
        std::ostringstream msg;
        msg << "writeClampI: Waiting for DAC idle for resources " << segRsrcTimedOut;
        COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
      }
      reg.setResource(rsrc); // restore setup to talk to all originally intended channels
    }
    // same user value, hw calcoeffs per pin
    reg.write(DAC_I_REF, (DAC_I_REF_VAL_WE | ((convertDouble2Int(cisrc, rangeValuesCI.lsb) << DAC_I_REF_VAL_OFFSET) & DAC_I_REF_VAL)));
  }
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Measure                    ---------------------------
//-----------------------------------------------------------------------------------------------------

DPS1_PR_MEASURE_SETUP::DPS1_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DPS1_PR_MEASURE_METHOD *prMeasureMethod,
  DPS1_PR_MEASURE_TYPE *prMeasureType, DPS1_PR_MEASURE_MODE *prMeasureMode, DPS1_PR_FLOAT_PM1D *prMeasureVRange, DPS1_PR_FLOAT_PM1D_IF *prMeasureIRange,
  DPS1_PR_FLOAT_PM1D_IF *prMeasureSamplePeriod, UTL_PROPERTY *prMeasureFilterFreq, DPS1_PR_TRIGGER_SETUP *prTriggerSetup, DPS1_PR_FLOAT_PM1D_IF *prConfigI) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
  prMeasureMethod(prMeasureMethod),
  prMeasureType(prMeasureType), prMeasureMode(prMeasureMode),
  prMeasureVRange(prMeasureVRange), prMeasureIRange(prMeasureIRange),
  prMeasureSamplePeriod(prMeasureSamplePeriod),
  prTriggerSetup(prTriggerSetup), prConfigI(prConfigI)
{
  // UTL_VI_MEASURE_VRANGE_TASK
  criteriaVrng.AddDouble(CRITERIA_ID_MEASURE_VRANGE, UTL_CRITERION_SCALAR, prMeasureVRange);
  // UTL_VI_MEASURE_IRANGE_TASK: see DPS1_FORCEV_SETUP::writeIrange
  // UTL_VI_MEASURE_FILTER_TASK
  criteriaFilter.AddDouble(CRITERIA_ID_MEASURE_FILTER_FREQ, UTL_CRITERION_SCALAR, prMeasureFilterFreq);

  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_UNDEFINED,               "VI_MEASURE_UNDEFINED"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_VDIFF,                   "VI_MEASURE_VDIFF"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_V_I,                     "VI_MEASURE_V_I"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_RAIL_MAX,                "VI_MEASURE_RAIL_MAX"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_RAIL_MIN,                "VI_MEASURE_RAIL_MIN"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_MS_HS,                   "VI_MEASURE_MS_HS"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_MS_LS,                   "VI_MEASURE_MS_LS"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_VCHARGE,                 "VI_MEASURE_VCHARGE"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_GROUND,                  "VI_MEASURE_GROUND"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_THEVENIN,                "VI_MEASURE_THEVENIN"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_MS_DIFF,                 "VI_MEASURE_MS_DIFF"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_V_SEQUENTIAL_CONTINUITY, "VI_MEASURE_V_SEQUENTIAL_CONTINUITY"));
  invalidMeasTypeMap.insert(std::make_pair(VI_MEASURE_V_SEQUENTIAL_LEAKAGE,    "VI_MEASURE_V_SEQUENTIAL_LEAKAGE"));
}

bool DPS1_PR_MEASURE_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_MEASURE_SETUP_STRUCT const &val(static_cast<UTL_VI_MEASURE_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_MEASURE_START_TASK: {
    // atomic validation
    // call all validates even if one fails
    bool isPass(validateMeasureType(val.MeasType));
    if ( isPass )
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, VIMeasureTypeM1D(pins.GetNumPins(), VIMeasureTypeM(val.MeasType)));
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, val.MeasMode);
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, val.Samples);
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, val.Delay);
    isPass &= propMgr->ValidateProperty((val.MeasType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE, pins, val.Range);
    if (val.SamplesAverageCount != UTL_VOID)
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, val.SamplesAverageCount);

    // inter-dependent validation
    isPass &= validateSamples(pins, val.Samples);
    isPass &= validatePeriod(pins, val.Delay);
    if (val.SamplesAverageCount != UTL_VOID)
      isPass &= validateSamplesAverageCount(pins, val.SamplesAverageCount);
    if ( isPass && (val.MeasType == VI_MEASURE_I) ) {
      FloatM1D hwRange(pins.GetNumPins());
      prforceVSetup->promoteRangeI(pins, hwRange, val.Range);
      isPass &= validateMeasureIRange(pins, hwRange, val.Range);
      if ( isPass ) {
        DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_MIRANGE, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, hwRange, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
        isPass &= pSwPowerMonitor->CheckValidPowerResults(pins, taskInfo);
      }
    }
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_ATOMIC_MEASURE_START_TASK: {
    // atomic validation
    // call all validates even if one fails
    bool isPass(validateMeasureType(val.MeasType));
    if ( isPass )
      isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, VIMeasureTypeM1D(pins.GetNumPins(), VIMeasureTypeM(val.MeasType)));
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, val.MeasMode);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_TASK: {
    // atomic validation
    bool isPass(propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, val.Samples));
    // inter-dependent validation
    isPass &= validateSamples(pins, val.Samples);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_MEASURE_DELAY_TASK: {
    // atomic validation
    bool isPass(propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, val.Delay));
    // inter-dependent validation
    isPass &= validatePeriod(pins, val.Delay);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK: {
    if ( UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() ) {
      const char *taskName((UTL_VI_MEASURE_IAVERAGE_TASK == val.Task) ? "IAverage" :
                           (UTL_VI_MEASURE_VAVERAGE_TASK == val.Task) ? "VAverage" :
                           (UTL_VI_MEASURE_ISAMPLES_TASK == val.Task) ? "ISamples" : "VSamples");
      std::ostringstream msg;
      msg << "Measure" << taskName << " not supported in bus sequences.";
      UTL_ErrorValueList errors;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES, errors, __FILE__, __LINE__);
      return false;
    }
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK: {
    // atomic validation
    bool isPass(propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, val.SamplesAverageCount));
    isPass &= validateSamplesAverageCount(pins, val.SamplesAverageCount);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_MEASURE_VRANGE_TASK:
    // atomic validation
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, val.Range))
      return false;
    // inter-dependent validation
    break;
  case UTL_VI_MEASURE_IRANGE_TASK: {
    // atomic validation
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, val.Range))
      return false;
    // inter-dependent validation
    FloatM1D hwRange(pins.GetNumPins());
    prforceVSetup->promoteRangeI(pins, hwRange, val.Range);
    bool isPass(validateMeasureIRange(pins, hwRange, val.Range));
    if ( isPass ) {
      DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_MIRANGE, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, hwRange, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
      isPass &= pSwPowerMonitor->CheckValidPowerResults(pins, taskInfo);
    }
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_MEASURE_FILTER_TASK: {
    // atomic validation
    // call all validates even if one fails
    VIFilterTypeM1D filtType( pins.GetNumPins(), VIFilterTypeM(val.FilterType) );
    bool isPass(propMgr->ValidateProperty(VI_PR_MEASURE_FILTER_TYPE, pins, filtType));
    isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_FILTER_FREQUENCY, pins, val.FilterFrequency);
    if (!isPass)
      return false;
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported Task (VI.Measure*, VI.SetMeasure*, VI.StartMeasure) for DPS1", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  if ( (UTL_VI_MEASURE_IAVERAGE_TASK != val.Task) && (UTL_VI_MEASURE_VAVERAGE_TASK != val.Task) &&
       (UTL_VI_MEASURE_ISAMPLES_TASK != val.Task) && (UTL_VI_MEASURE_VSAMPLES_TASK != val.Task) ) {
    //  Report an error if the measure engine is not idle and a measure setup change (type, mode, period, samples, samplesAverageCount, range, filter) was requested
    //  - Note that SetInvalidMeasureValue and SetMeasureMethod are associated with cache only properties (without validation).
    //    Hence no error gets reported if a request to perform these actions occurs while the measure engine is not idle.
    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      //Core::Resource const &rsrc(segItr.getFirstResourceItem()); // use single rsrcItem for speed
      Core::RegisterBus &regBus((*segItr).getRegisterBus());

      Core::HwStatus::ItemPtr meas_busy_ptr(regBus.getStatusItem("MEAS_BUSY").get());
      bool meas_busy(meas_busy_ptr->isSet());

      Core::HwStatus::ItemPtr meas_armed_ptr(regBus.getStatusItem("MEAS_ARMED").get());
      bool meas_armed(meas_armed_ptr->isSet());

      if ( meas_busy || meas_armed ) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
            "Can not change measurement setup while a measurement is armed or busy",
            *propMgr->GetCurrentPins(), NO_SITES, "Slot", IntS(segItr.getSlotId()),
            "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
        return false;
      }
    }
  }
  return true;
}

void DPS1_PR_MEASURE_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  // code to investigate measurement start time w.r.t. ADC input settled time
  double startMeasDelay(0.0);
#ifdef DPS1_DEBUG_START_MEAS_DELAY
  char *tmp(getenv("DPS1_START_MEAS_DELAY"));
  if ( NULL != tmp ) {
    startMeasDelay = ('\0' == *tmp) ? 1.0e-6 : strtod(tmp, NULL);
  }
#endif

  // measure trigger/samples/avgCnt rules are described in http://pdeng.ltx.com/projects/UTL/Worksheets/VIMeasureModels.xls
  VI_MEASURE_TYPE measType(VI_MEASURE_V);
  bool const isSim(Core::TesterBusIf().isSimMode());
  UTL_VI_MEASURE_SETUP_STRUCT const &val(static_cast<UTL_VI_MEASURE_SETUP_STRUCT const &>(value));

  switch (val.Task) {
  case UTL_VI_MEASURE_START_TASK:
    // write new params
    if (val.Samples != UTL_VOID)
      writeSamples(pins, val.Samples);
    if (val.Delay != UTL_VOID)
      writePeriod(pins, val.Delay);
    if (val.SamplesAverageCount != UTL_VOID)
      writeSamplesAverageCount(pins, val.SamplesAverageCount); // cache in any case
    if (val.MeasType == VI_MEASURE_V)
      writeVrange(pins, val.Range);
    else if (val.MeasType == VI_MEASURE_I)
      prforceVSetup->writeIrange(pins, val.Range);

    // continue on to atomic meas where params were not changed
  case UTL_VI_ATOMIC_MEASURE_START_TASK: {
    measType = val.MeasType;

    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,MEAS_CFG_BUSY");
    //Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, usTimeoutMaxVDacBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for DAC or switch settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC or MEAS_CONFIG timeout", msg.str());
    }

    utl_IPinMLIter pinItr;
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      // modeItr is declared here, but not incremented.  This is the simplest
      // way to obtain a VI_MEASURE_MODE scalar from a VIMeasureModeM1D.  DPS1
      // requires all channels to operate in the same measure mode.
      utl_IREnumM1DIter modeItr(val.MeasMode, pinItr);
      pinItr = segPins.Begin();
      int const inst(indexerBoard->GetPinInstance(*pinItr)); // all params are per seg
      VI_MEASURE_MODE mode(static_cast<VI_MEASURE_MODE>(*modeItr));
      unsigned const samples(prMeasureSamples->GetCache(inst));
      unsigned const avgcount(prMeasureAvgCount->GetCache(inst));

      // Set measure type -- this is a per-channel setting (expanded to include ganged affiliates).
      // TODO - PTE improvement by only changing the ADC input select if it needs to be changed
      Core::Resource rsrcGanged(*segItr); // MEAS_CONFIG is per pin thus use rsrcgrp
      expandGangedRrcs(rsrcGanged);
      reg.setResource(rsrcGanged);
      if (VI_MEASURE_I == measType)
        reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_SRC_VI_WE);
      else
        reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_SRC_VI_WE | MEAS_CONFIG_MEAS_SRC_V);

      // Initialize the ADC capture pointer.
      reg.write(ADC_WPTR, ADC_WPTR_ADR_WE);

      // TODO _ Make this Wait for the MEAS_CONFIG change to complete common code fxn to share with MeasureXxx tasks
      Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called priorly
      Core::HwStatus::ItemPtr busy(reg.getStatusItem("MEAS_CFG_BUSY"));
      if ( !isSim )
        tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), usTimeoutMaxMeasCfgBusy);
      reg.waitForTag(tag);
      if ( busy->isSet() ) {
        std::ostringstream msg;
        msg << "Timeout waiting for Measurement Type switch for resources " << rsrcGanged;
        COSMOS_THROW(Cosmos::RuntimeError, "Measurement setup timeout", msg.str());
      }
      // code to investigate measurement start time w.r.t. ADC input settled time
      if ( 0.0 < startMeasDelay ) {
        delayMgr->Wait(startMeasDelay);
      }
      unsigned meas_csr_regData(MEAS_CSR_MEAS_ERR | MEAS_CSR_OF | MEAS_CSR_TRIG_ERR | MEAS_CSR_HWTRIG_EN_WE | MEAS_CSR_ARM);
      if (CONNECT_ON == prTriggerSetup->prMeasTrigStateStep->GetCache(inst)) { // step trigger
        meas_csr_regData |= (MEAS_CSR_MEAS_TRIG_MODE_WE | MEAS_CSR_MEAS_TRIG_MODE | MEAS_CSR_HWTRIG_EN);
        reg.write(MEAS_CSR, meas_csr_regData); // clear errors & arm ext trigger
      } else {
        // start or S/W trigger
        if ((VI_MEASURE_AVERAGE == mode) && (samples <= DPS1_MEASURE_AVGCOUNT_MAX)) { // use hw accum
          reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE | ((SAMP_SIZE_VAL_RESET << SAMP_SIZE_VAL_OFFSET) & SAMP_SIZE_VAL));
          if ( DPS1_MEASURE_SAMPLES_MIN != samples )
            prMeasureSamples->SetCacheDirty(inst);
          reg.write(AVG_SIZE, AVG_SIZE_VAL_WE | (((samples - DPS1_MEASURE_AVGCOUNT_MIN) << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL));
          if ( avgcount != samples )
            prMeasureAvgCount->SetCacheDirty(inst);
        }
        else {
          // If # samples exceeds hdw capability (256), set hardware averaging to 1,
          // and accumulate all samples in memory for later CPU averaging.
          reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE | (((samples - DPS1_MEASURE_SAMPLES_MIN) << SAMP_SIZE_VAL_OFFSET) & SAMP_SIZE_VAL));
          reg.write(AVG_SIZE, AVG_SIZE_VAL_WE | ((AVG_SIZE_VAL_RESET << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL));
          if ( DPS1_MEASURE_AVGCOUNT_MIN != avgcount )
            prMeasureAvgCount->SetCacheDirty(inst);
        }

        // This will arm the ADC for measurement, or in the case of software trigger, it will actually begin the measurement.
        if (CONNECT_ON == prTriggerSetup->prMeasTrigStateStart->GetCache(inst)) { // start trigger
          meas_csr_regData |= (MEAS_CSR_MEAS_TRIG_MODE_WE | MEAS_CSR_HWTRIG_EN);
          reg.write(MEAS_CSR, meas_csr_regData); // clear errors & arm ext trigger
        } else { // soft trigger
          meas_csr_regData |= MEAS_CSR_SWTRIG;
          reg.write(MEAS_CSR, meas_csr_regData); // clear errors, arm and S/W trigger
        }
      }
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        prMeasureType->SetCache(prMeasureType->GetIndexer().GetPinInstance(*pinItr), measType); // per pin
      prMeasureMode->SetCache(inst, mode);
    }
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_TASK:
    writeSamples(pins, val.Samples);
    break;
  case UTL_VI_MEASURE_DELAY_TASK:
    writePeriod(pins, val.Delay);
    break;
  case UTL_VI_MEASURE_IAVERAGE_TASK:
    measType = VI_MEASURE_I;
    // continue to next UTL_VI_MEASURE_VAVERAGE_TASK
  case UTL_VI_MEASURE_VAVERAGE_TASK: {
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,MEAS_CFG_BUSY");
    //Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, usTimeoutMaxVDacBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for DAC or switch settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC or MEAS_CONFIG timeout", msg.str());
    }

    // Ignore whether support for MEASURE_SERIAL can be meaningfully accomplished using the DPS1 H/W architecture that measures all channels in parallel
    // As per Todor, don't support the serial measure method. just ignore it without reporting an error.
    UTL::MEASURE_METHOD method(prMeasureMethod->GetCache());
    utl_IPinMLIter pinItr;
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      int const inst(indexerBoard->GetPinInstance(*pinItr)); // per seg
      unsigned const samples(prMeasureSamples->GetCache(inst)); // per seg

      // Set measure type -- this is a per-channel setting (expanded to include ganged affiliates).
      // TODO - PTE improvement by only changing the ADC input select if it needs to be changed
      Core::Resource rsrcGanged(*segItr); // MEAS_CONFIG is per pin thus use rsrcgrp
      expandGangedRrcs(rsrcGanged);
      reg.setResource(rsrcGanged);
      if (VI_MEASURE_I == measType)
        reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_SRC_VI_WE);
      else
        reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_SRC_VI_WE | MEAS_CONFIG_MEAS_SRC_V);

      // Initialize the ADC capture pointer.
      reg.write(ADC_WPTR, ADC_WPTR_ADR_WE);

      if (samples <= DPS1_MEASURE_AVGCOUNT_MAX) { // use hw accum
        reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE | ((SAMP_SIZE_VAL_RESET << SAMP_SIZE_VAL_OFFSET) & SAMP_SIZE_VAL));
        reg.write(AVG_SIZE, AVG_SIZE_VAL_WE | (((samples - DPS1_MEASURE_AVGCOUNT_MIN) << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL));
      }
      else { // use sw avg
        // TODO could be enhanced to use hw/sw accum to perform avg, for now make it simple
        reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE | (((samples - DPS1_MEASURE_SAMPLES_MIN) << SAMP_SIZE_VAL_OFFSET) & SAMP_SIZE_VAL));
        reg.write(AVG_SIZE, AVG_SIZE_VAL_WE | ((AVG_SIZE_VAL_RESET << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL));
      }

      // TODO _ Make this Wait for the MEAS_CONFIG change to complete common code fxn to share with StartMeasure and MeasureXSamples tasks
      Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called priorly
      Core::HwStatus::ItemPtr busy(reg.getStatusItem("MEAS_CFG_BUSY"));
      if ( !isSim )
        tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), usTimeoutMaxMeasCfgBusy);
      reg.waitForTag(tag);
      if ( busy->isSet() ) {
        std::ostringstream msg;
        msg << "Timeout waiting for Measurement Type switch for resources " << *segItr;
        COSMOS_THROW(Cosmos::RuntimeError, "Measurement setup timeout", msg.str());
      }
      reg.write(MEAS_CSR, MEAS_CSR_MEAS_ERR | MEAS_CSR_OF | MEAS_CSR_TRIG_ERR | MEAS_CSR_MEAS_TRIG_MODE_WE | MEAS_CSR_HWTRIG_EN_WE | MEAS_CSR_SWTRIG | MEAS_CSR_ARM); // clear errors, arm and S/W trigger
      // MEAS_BUSY status pooler is tracked in Read

      prMeasureMode->SetCache(inst, VI_MEASURE_AVERAGE); // per seg
    }
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
      prMeasureType->SetCache(prMeasureType->GetIndexer().GetPinInstance(*pinItr), measType); // per pin
    break;
  }
  case UTL_VI_MEASURE_ISAMPLES_TASK:
    measType = VI_MEASURE_I;
    // continue to next UTL_VI_MEASURE_VAVERAGE_TASK
  case UTL_VI_MEASURE_VSAMPLES_TASK: {
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,MEAS_CFG_BUSY");
    //Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, usTimeoutMaxVDacBusy));
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for DAC or switch settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC or MEAS_CONFIG timeout", msg.str());
    }

    // Ignore whether support for MEASURE_SERIAL can be meaningfully accomplished using the DPS1 H/W architecture that measures all channels in parallel
    // As per Todor, don't support the serial measure method. just ignore it without reporting an error.
    UTL::MEASURE_METHOD method(prMeasureMethod->GetCache());
    utl_IPinMLIter pinItr;
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      int const inst(prMeasureSamples->GetIndexer().GetPinInstance(*pinItr)); // per seg
      unsigned const samples(prMeasureSamples->GetCache(inst)); // per seg

      // Set measure type -- this is a per-channel setting (expanded to include ganged affiliates).
      // TODO - PTE improvement by only changing the ADC input select if it needs to be changed
      Core::Resource rsrcGanged(*segItr); // MEAS_CONFIG is per pin thus use rsrcgrp
      expandGangedRrcs(rsrcGanged);
      reg.setResource(rsrcGanged);
      if (VI_MEASURE_I == measType)
        reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_SRC_VI_WE);
      else
        reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_SRC_VI_WE | MEAS_CONFIG_MEAS_SRC_V);

      // Initialize the ADC capture pointer.
      reg.write(ADC_WPTR, ADC_WPTR_ADR_WE);

      // The SAMP_SIZE register specifies the number of samples to be captured
      // during a single measurement.  This value applies to all channels.
      // Each sample may be the average of a number of consecutive ADC
      // readings, or each sample may be a raw ADC reading, depending on the
      // value programmed in the AVG_SIZE register.  Accumulation is done in
      // the FPGA; the final division is done by software.
      reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE | (((samples - DPS1_MEASURE_SAMPLES_MIN) << SAMP_SIZE_VAL_OFFSET) & SAMP_SIZE_VAL));

      // This register specifies the number of consecutive ADC readings that
      // are to be accumulated to produce a sample.  The FPGA accumulates ADC
      // readings, and the software divides by the AVG_SIZE to generate the
      // actual averaged value.  However, if # samples > 256, the explanation
      // gets more complicated.  See the DPS1 FPGA functional spec.
      reg.write(AVG_SIZE, AVG_SIZE_VAL_WE | ((AVG_SIZE_VAL_RESET << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL));

      // TODO _ Make this Wait for the MEAS_CONFIG change to complete common code fxn to share with StartMeasure and MeasureXSamples tasks
      Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called priorly
      Core::HwStatus::ItemPtr busy(reg.getStatusItem("MEAS_CFG_BUSY"));
      if ( !isSim )
        tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), usTimeoutMaxMeasCfgBusy);
      reg.waitForTag(tag);
      if ( busy->isSet() ) {
        std::ostringstream msg;
        msg << "Timeout waiting for Measurement Type switch for resources " << *segItr;
        COSMOS_THROW(Cosmos::RuntimeError, "Measurement setup timeout", msg.str());
      }
      reg.write(MEAS_CSR, MEAS_CSR_MEAS_ERR | MEAS_CSR_OF | MEAS_CSR_TRIG_ERR | MEAS_CSR_MEAS_TRIG_MODE_WE | MEAS_CSR_HWTRIG_EN_WE | MEAS_CSR_SWTRIG | MEAS_CSR_ARM); // clear errors, arm and S/W trigger
      // MEAS_BUSY status pooler is tracked in Read

      prMeasureMode->SetCache(inst, VI_MEASURE_SAMPLES); // per seg
    }
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
      prMeasureType->SetCache(prMeasureType->GetIndexer().GetPinInstance(*pinItr), measType); // per pin
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
    writeSamplesAverageCount(pins, val.SamplesAverageCount);
    break;
  case UTL_VI_MEASURE_VRANGE_TASK:
    writeVrange(pins, val.Range);
    break;
  case UTL_VI_MEASURE_IRANGE_TASK:
    prforceVSetup->writeIrange(pins, val.Range);
    break;
  case UTL_VI_MEASURE_FILTER_TASK: {
    FloatM1D hwFilter(pins.GetNumPins());
    promoteFilter(pins, hwFilter, val.FilterFrequency);

    // As per F/W, Filter control is handled as last write wins, thus no interlock governing back-to-back writes to the MEAS_CONFIG register
    UTL_SERIALIZER serializer(pins, criteriaFilter);
    serializer.SetDouble(CRITERIA_ID_MEASURE_FILTER_FREQ, hwFilter);
    UTL_SERIALIZER_PHX_ITER itr(serializer); // if 2nd parameter to the constructor is true = sync with the HW for each segment
    for (itr.Begin(); !itr.End(); ++itr) {
      // serializer guarantees all rsrcs in loop are within the same segment
      RangeValue const &rval(getHwfilter(itr.GetNewDoubleValue(CRITERIA_ID_MEASURE_FILTER_FREQ)));
      Core::Register &reg(itr.GetRegister());
      // Select filter -- this is a per-channel setting (expanded to include ganged affiliates).
      Core::Resource rsrcGanged(itr.GetResource()); // MEAS_CONFIG is per pin thus use rsrcgrp
      expandGangedRrcs(rsrcGanged);
      reg.setResource(rsrcGanged);
      reg.write(MEAS_CONFIG, MEAS_CONFIG_ADC_IFILT_WE | ((rval.ival << MEAS_CONFIG_ADC_IFILT_OFFSET) & MEAS_CONFIG_ADC_IFILT));
      // serializer stores the promoted hw Fco value into the property cache
      // GDT shows the promoted hw value
      // Filter (queued in firmware) settling delay is accounted for in the handling of start measurement requests
#if 0
      Core::HwStatus::TagPtr tag(reg.getTag(0));
      Core::HwStatus::ItemPtr busy(reg.getStatusItem("MEAS_CFG_BUSY"));
      if ( !isSim )
        tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), usTimeoutMaxMeasFiltCfgBusy);
      reg.waitForTag(tag);
      if ( busy->isSet() ) {
        std::ostringstream msg;
        msg << "Timeout waiting for Measure Filter switch for resources " << itr.GetResource();
        COSMOS_THROW(Cosmos::RuntimeError, "Measure Filter timeout", msg.str());
      }
#endif
    }
    break;
  }
  default:
    // validate guarantees never here
    if ( DEBUG_FLAG ) std::cout<<"VI_PR_MEASURE_SETUP Write called for DPS1 with unsupported task = "<<val.Task<<std::endl;
    break;
  }
}

RangeValue const &DPS1_PR_MEASURE_SETUP::getHwRangeV(double range) const
{
  return rangeValuesMV[(range <= rangeValuesMV[DPS1::RANGEMV_4V].dval) ? DPS1::RANGEMV_4V : DPS1::RANGEMV_8V];
}

void DPS1_PR_MEASURE_SETUP::promoteRangeV(utl_IPinML const &pins, FloatM1D &hwRange, FloatM1D const &rangeM1D) const
{
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter rangeItr(rangeM1D, pinItr);
  utl_IRWFloatM1DIter hwRangeItr(hwRange, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    *hwRangeItr = rangeValuesMV[(fabs(*rangeItr) < (rangeValuesMV[DPS1::RANGEMV_4V].dval + DPS1_DOUBLE_LSB)) ?
                                DPS1::RANGEMV_4V : DPS1::RANGEMV_8V].dval;
}

RangeValue const &DPS1_PR_MEASURE_SETUP::getHwfilter(double hwfco) const
{
  return rangeValuesMF[(hwfco == rangeValuesMF[DPS1_MF_SLOW].dval) ? DPS1_MF_SLOW :
                       (hwfco == rangeValuesMF[DPS1_MF_MED ].dval) ? DPS1_MF_MED :
                       (hwfco == rangeValuesMF[DPS1_MF_SLOW].dval) ? DPS1_MF_SLOW :
                       DPS1_MF_BYPASS];
}

void DPS1_PR_MEASURE_SETUP::promoteFilter(utl_IPinML const &pins, FloatM1D &hwFco, FloatM1D const &fcoM1D) const
{
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter fcoItr(fcoM1D, pinItr);
  utl_IRWFloatM1DIter hwFcoItr(hwFco, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    double const fco(*fcoItr);
    //fco is hw dependent thus dps1 only fcos (no dps16 compatibility)
    *hwFcoItr = rangeValuesMF[((fco <= rangeValuesMF[DPS1_MF_SLOW].dval) ? DPS1_MF_SLOW :
                               (fco <= rangeValuesMF[DPS1_MF_MED ].dval) ? DPS1_MF_MED :
                               (fco <= rangeValuesMF[DPS1_MF_FAST].dval) ? DPS1_MF_FAST :
                               DPS1_MF_BYPASS)].dval;
  }
}

bool DPS1_PR_MEASURE_SETUP::validateMeasureType(VIMeasureTypeS const &mtype) const
{
  // Check the requested measure type against the list of defined but not supported measurement types
  InvalidMeasTypeMap::const_iterator mtr(invalidMeasTypeMap.find(mtype));
  if ( mtr != invalidMeasTypeMap.end() ) {
    std::ostringstream msg;
    msg << "DPS1 does not support the requested measurement type " << mtr->second;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), UTL_VOID, NO_SITES,
//        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), __FILE__, __LINE__);
        "Property", GetName(), __FILE__, __LINE__);
    return false;
  }

  return true;
}

bool DPS1_PR_MEASURE_SETUP::validateMeasureIRange(utl_IPinML const &pins, FloatM1D const &hwRange, FloatM1D const &rangeM1D) const
{
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter hwRangeItr(hwRange, pinItr);
  utl_IRFloatM1DIter rangeItr(rangeM1D, pinItr);
  for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    int const inst(indexerDef.GetPinInstance(*pinItr));
    // detect is any value is modified
    if ( prMeasureIRange->IsRedundant(inst, *hwRangeItr) )
      continue; // nothing has changed, nothing to do for this pin
    double const csMax(prConfigI->GetCache(inst));
    double const val(*rangeItr);
    if ( csMax < val ) {
      UTL_ErrorValueList errors;
      std::ostringstream msg;
      msg << "Measure current range value (" << val << ") must not exceed the constraint value (" << csMax << ")";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, msg.str().c_str(), *pinItr, errors, __FILE__, __LINE__);
      return false;
    }
  }
  return true;
}

bool DPS1_PR_MEASURE_SETUP::validateSamples(utl_IPinML const &pins, UnsignedM1D const &value) const
{
  Core::Resource rsrcStore;
  typedef std::map<int, unsigned> ValByRsrcMap; // <resID, value>
  ValByRsrcMap valStore;
  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    unsigned const val(*valItr);
    int inst(indexerBoard->GetPinInstance(*pinItr));
    // detect is any value is modified
    if (prMeasureSamples->IsRedundant(inst, val))
      continue; // nothing has changed, nothing to do for this pin
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());

    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    int const segId(segRsrcId.getMask().first());
    if (rsrcStore.hasIntersect(segRsrcId) && valStore.count(segId) && (valStore.at(segId) != val)) {
      std::ostringstream msg;
      msg << "Measure Samples value must be mutually exclusive per instrument segment. Measure Samples "
          << val << " for resource " << rsrc.getName() << " does not match measure samples "
          << valStore.at(segId) << " in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
      UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(),
                      *propMgr->GetCurrentPins(), NO_SITES, GetName(), value, __FILE__, __LINE__);
      return false;
    }
    else if (rsrcStore.hasIntersect(segRsrcId))
      continue;
    else {
      rsrcStore +=segRsrcId;
      valStore.insert(ValByRsrcMap::value_type(segId, val));
    }
  }
  return true;
}

void DPS1_PR_MEASURE_SETUP::writeSamples(utl_IPinML const &pins, UnsignedM1D const &value)
{
  Core::Resource rsrcStore;
  typedef std::map<int, unsigned> ValByRsrcMap; // <resID, value>
  ValByRsrcMap valStore;
  // warning: values are per segment; last SetMeasureXxx() wins
  // warning: SERIALIZER still crashing with boardIndexer so don't use it
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    unsigned const val(*valItr);
    int inst(indexerBoard->GetPinInstance(*pinItr));
    // detect is any value is modified
    if (prMeasureSamples->IsRedundant(inst, val))
      continue; // nothing has changed, nothing to do for this pin
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());

    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    int const segId(segRsrcId.getMask().first());
    if (rsrcStore.hasIntersect(segRsrcId) && valStore.count(segId) && (valStore.at(segId) != val)) {
      // validate guarantees we will never be here
      return;
    }
    else if (rsrcStore.hasIntersect(segRsrcId))
      continue;
    else {
      rsrcStore +=segRsrcId;
      valStore.insert(ValByRsrcMap::value_type(segId, val));
    }
    // hw register set at measure/startMeasure
    // to accomodate meas samples > hw avg max
    reg.setResource(rsrc);
    reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE | (((val - DPS1_MEASURE_SAMPLES_MIN) << SAMP_SIZE_VAL_OFFSET) & SAMP_SIZE_VAL));
    prMeasureSamples->SetCache(inst, val);
  }
}

bool DPS1_PR_MEASURE_SETUP::validatePeriod(utl_IPinML const &pins, FloatM1D const &value) const
{
  Core::Resource rsrcStore;
  typedef std::map<int, double> ValByRsrcMap; // <resID, value>
  ValByRsrcMap valStore;
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    double const val(*valItr);
    int inst(indexerBoard->GetPinInstance(*pinItr));
    // detect is any value is modified
    if (prMeasureSamplePeriod->IsRedundant(inst, val))
      continue; // nothing has changed, nothing to do for this pin
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    int const segId(segRsrcId.getMask().first());
    if (rsrcStore.hasIntersect(segRsrcId) && valStore.count(segId) && (valStore.at(segId) != val)) {
      std::ostringstream msg;
      msg << "Measure Delay value must be mutually exclusive per instrument segment. Measure Delay "
          << val << "s for resource " << rsrc.getName() << " does not match measure delay "
          << valStore.at(segId) << "s in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
      UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(),
                      *propMgr->GetCurrentPins(), NO_SITES, GetName(), value, __FILE__, __LINE__);
      return false;
    }
    else if (rsrcStore.hasIntersect(segRsrcId))
      continue;
    else {
      rsrcStore +=segRsrcId;
      valStore.insert(ValByRsrcMap::value_type(segId, val));
    }
  }
  return true;
}

void DPS1_PR_MEASURE_SETUP::writePeriod(utl_IPinML const &pins, FloatM1D const &value)
{
  std::unique_lock<std::recursive_mutex> lock(mtx());
  Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
  lock.unlock();
  LsbValue const lsb{{0.0, DPS1_MEASURE_SAMPLE_PERIOD_LSB}, ResistorDef};
  Core::Resource rsrcStore;
  typedef std::map<int, double> ValByRsrcMap; // <resID, value>
  ValByRsrcMap valStore;
  // warning: values are per segment; last SetMeasureXxx() wins
  // warning: SERIALIZER still crashing with boardIndexer so don't use it
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    // promote the user value to the appropriate resolution
    double const factor(lrsrcDps16Compa.hasIntersect(rsrc) ? DPS16_MEASURE_SAMPLE_PERIOD_LSB : DPS1_MEASURE_SAMPLE_PERIOD_LSB);
#if 0
    double p(*valItr);
    p += DPS1_DOUBLE_LSB;
    p /= factor;
    p += 0.5;
    unsigned int ticks(static_cast<unsigned int>(p));
    double hwPeriod(factor * ticks);
    unsigned hwRegVal(convertDouble2Int(hwPeriod, lsb));
#endif
    double const val(factor * static_cast<unsigned int>(static_cast<int>((((*valItr + DPS1_DOUBLE_LSB) / factor) + 0.5))));
    int inst(indexerBoard->GetPinInstance(*pinItr));
    // detect is any value is modified
    if (prMeasureSamplePeriod->IsRedundant(inst, val))
      continue; // nothing has changed, nothing to do for this pin
    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    int const segId(segRsrcId.getMask().first());
    if (rsrcStore.hasIntersect(segRsrcId) && valStore.count(segId) && (valStore.at(segId) != val)) {
      // validate guarantees we will never be here
      return;
    }
    else if (rsrcStore.hasIntersect(segRsrcId))
      continue;
    else {
      rsrcStore +=segRsrcId;
      valStore.insert(ValByRsrcMap::value_type(segId, val));
    }

    // val priorly validated against limit
    unsigned int regValue(convertDouble2Int(val, lsb));
    reg.setResource(rsrc);
    reg.write(SAMP_INT, (regValue << SAMP_INT_VAL_OFFSET) & SAMP_INT_VAL);
    prMeasureSamplePeriod->SetCache(inst, val);
  }
}

bool DPS1_PR_MEASURE_SETUP::validateSamplesAverageCount(utl_IPinML const &pins, UnsignedM1D const &value) const
{
  Core::Resource rsrcStore;
  typedef std::map<int, unsigned> ValByRsrcMap; // <resID, value>
  ValByRsrcMap valStore;
  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    unsigned const val(*valItr);
    int inst(indexerBoard->GetPinInstance(*pinItr));
    // detect is any value is modified
    if (prMeasureAvgCount->IsRedundant(inst, val))
      continue; // nothing has changed, nothing to do for this pin
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    int const segId(segRsrcId.getMask().first());
    if (rsrcStore.hasIntersect(segRsrcId) && valStore.count(segId) && (valStore.at(segId) != val)) {
      std::ostringstream msg;
      msg << "Measure Samples Average Count value must be mutually exclusive per instrument segment. Measure Samples Average Count "
          << val << " for resource " << rsrc.getName() << " does not match measure samples average count "
          << valStore.at(segId) << " in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
      UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(),
                      *propMgr->GetCurrentPins(), NO_SITES, GetName(), value, __FILE__, __LINE__);
      return false;
    }
    else if (rsrcStore.hasIntersect(segRsrcId))
      continue;
    else {
      rsrcStore +=segRsrcId;
      valStore.insert(ValByRsrcMap::value_type(segId, val));
    }
  }
  return true;
}

void DPS1_PR_MEASURE_SETUP::writeSamplesAverageCount(utl_IPinML const &pins, UnsignedM1D const &value)
{
  Core::Resource rsrcStore;
  typedef std::map<int, unsigned> ValByRsrcMap; // <resID, value>
  ValByRsrcMap valStore;
  // warning: values are per segment; last SetMeasureXxx() wins
  // warning: SERIALIZER still crashing with boardIndexer so don't use it
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    unsigned const val(*valItr);
    int inst(indexerBoard->GetPinInstance(*pinItr));
    // detect is any value is modified
    if (prMeasureAvgCount->IsRedundant(inst, val))
      continue; // nothing has changed, nothing to do for this pin
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    int const segId(segRsrcId.getMask().first());
    if (rsrcStore.hasIntersect(segRsrcId) && valStore.count(segId) && (valStore.at(segId) != val)) {
      // validate guarantees we will never be here
      return;
    }
    else if (rsrcStore.hasIntersect(segRsrcId))
      continue;
    else {
      rsrcStore +=segRsrcId;
      valStore.insert(ValByRsrcMap::value_type(segId, val));
    }
    // hw register set at measure/startMeasure
    // to accomodate meas samples > hw avg max
    reg.setResource(rsrc);
    reg.write(AVG_SIZE, AVG_SIZE_VAL_WE | (((val - DPS1_MEASURE_AVGCOUNT_MIN) << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL));
    prMeasureAvgCount->SetCache(inst, val);
  }
}

void DPS1_PR_MEASURE_SETUP::writeVrange(utl_IPinML const &pins, FloatM1D const &vRange)
{
    FloatM1D hwRange(pins.GetNumPins());
    promoteRangeV(pins, hwRange, vRange);

    UTL_SERIALIZER serializer(pins, criteriaVrng);
    serializer.SetDouble(CRITERIA_ID_MEASURE_VRANGE, hwRange);
    UTL_SERIALIZER_PHX_ITER itr(serializer);
    for (itr.Begin(); !itr.End(); ++itr) {
      // serializer guarantees all rsrcs in loop are within the same segment
      RangeValue const &rval(getHwRangeV(itr.GetNewDoubleValue(CRITERIA_ID_MEASURE_VRANGE)));
      Core::Register &reg(itr.GetRegister());
      // Select Voltage range -- this is a per-channel setting (expanded to include ganged affiliates).
      Core::Resource rsrcGanged(itr.GetResource()); // MEAS_CONFIG is per pin thus use rsrcgrp
      expandGangedRrcs(rsrcGanged);
      reg.setResource(rsrcGanged);
      reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_VRNG_WE | ((rval.ival << MEAS_CONFIG_MEAS_VRNG_OFFSET) & MEAS_CONFIG_MEAS_VRNG));
      // serializer stores the promoted hw value into the property cache
      // GDT shows the promoted hw value
    }
}

void DPS1_PR_MEASURE_CLEAR::Write(utl_IPinML const &pins, int const &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::Register &reg(hwc.getRegister());
  utl_IPinMLIter pinItr;

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Resource const &rsrc(segItr.getFirstResourceItem()); // use single rsrcItem for speed
    reg.setResource(rsrc);

    // Abort any in progress measurement
    // Disable any armed measurements
    // Bit bucket any captured values
    reg.write(MEAS_CSR, MEAS_CSR_ABORT | MEAS_CSR_HWTRIG_EN_WE);

    unsigned int regValue(0);

    // Place the external trigger controls and related cache only items back into their default state
    if ( DPS1_ALL_MEAS_PROPERTIES == value ) {
      // restore the hardware trigger select back to its default value
      reg.write(TRG_SRC_SEL, (TRG_SRC_SEL_TRG_WE | (TRG_SRC_SEL_TRG_RESET << TRG_SRC_SEL_TRG_OFFSET)));

      // TODO - Should restoration of start trigger mode be independent of external trigger usage?
      regValue |= (MEAS_CSR_MEAS_TRIG_MODE_WE | (MEAS_CSR_MEAS_TRIG_MODE_RESET << MEAS_CSR_MEAS_TRIG_MODE_OFFSET));

      // Place the external trigger control related cache values back into their default state
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      int const seg_inst(indexerBoard->GetPinInstance(*pinItr)); // for attributes that are per seg

      if ( !prTriggerSetup->prMeasTrigStateStart->IsRedundant(seg_inst, CONNECT_OFF) ) {
        prTriggerSetup->prMeasTrigStateStart->SetCache(seg_inst, CONNECT_OFF);
        prTriggerSetup->prMeasTrigSyncRefStart->SetCache(seg_inst, "");
        prTriggerSetup->prMeasTrigSyncLineStart->SetCache(seg_inst, DPS1_SYNCLINE_DEF);
      }
      if ( !prTriggerSetup->prMeasTrigStateStep->IsRedundant(seg_inst, CONNECT_OFF) ) {
        prTriggerSetup->prMeasTrigStateStep->SetCache(seg_inst, CONNECT_OFF);
        prTriggerSetup->prMeasTrigSyncRefStep->SetCache(seg_inst, "");
        prTriggerSetup->prMeasTrigSyncLineStep->SetCache(seg_inst, DPS1_SYNCLINE_DEF);
      }
    }

    // Clear any latched measurement errors: attribute update attempted during the capture, capture memory overflow or trigger error
    regValue |= (MEAS_CSR_MEAS_ERR | MEAS_CSR_OF | MEAS_CSR_TRIG_ERR);
    reg.write(MEAS_CSR, regValue);
  }
}

void DPS1_PR_MEASURE_INITIALIZE::Write(utl_IPinML const &pins, int const &value)
{
  // Can't change measurement attributes while a measurement is armed or active
  // So, Abort any in progress measurement
  //     Disable any armed measurements
  //     Bit bucket any captured values
  //     Clear any latched capture memory overflow or trigger error
  prMeasureClear->Write(pins, value);

  // Set attributes back to defaults
  double const periodDefDps1 (prMeasureSetup->prMeasureSamplePeriod->GetInitValue());
  double const periodDefDps16(prMeasureSetup->prMeasureSamplePeriod->GetInitValue2());
  double const irangeDefDps1 (prMeasureSetup->prMeasureIRange->GetInitValue()); // unganged default value
  double const irangeDefDps16(prMeasureSetup->prMeasureIRange->GetInitValue2()); // unganged default value

  UnsignedM1D samples(pins.GetNumPins(), DPS1_MEASURE_SAMPLES_DEF);
  prMeasureSetup->writeSamples(pins, samples);
  if ( DPS1_MEASURE_AVGCOUNT_DEF != DPS1_MEASURE_SAMPLES_DEF )
    samples = DPS1_MEASURE_AVGCOUNT_DEF;
  prMeasureSetup->writeSamplesAverageCount(pins, samples);

  std::unique_lock<std::recursive_mutex> lock(mtx());
  Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
  lock.unlock();
  utl_IPinMLIter pinItr;
  RangeValue const &vrange_rval(prMeasureSetup->getHwRangeV(DPS1_MEASURE_VRANGE_DEF));
  RangeValue const &mfilter_rval(prMeasureSetup->getHwfilter(DPS1_MEASURE_FILTER_FREQ_DEF));
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::Register &reg(hwc.getRegister());
  Phoenix::CpiStatusPooler adc_status(hwc, "MEAS_CFG_BUSY");
  Core::Resource adc_rsrc;
  Phoenix::CpiStatusPooler idac_status(hwc, "DAC_BUSY");
  Core::Resource idac_rsrc;

  for ( Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr ) {
    utl_IPinML segPins(pins);
    segPins.FilterToTesterBusRsrc(*segItr);
    Core::Resource const &rsrcItem(segItr.getFirstResourceItem());
    bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
    reg.setResource(rsrcItem);
    pinItr = segPins.Begin();
    int const seg_inst(indexerBoard->GetPinInstance(*pinItr)); // for attributes that are per seg

    if ( !prMeasureSetup->prMeasureMode->IsRedundant(seg_inst, VI_MEASURE_AVERAGE) ) {
      prMeasureSetup->prMeasureMode->SetCache(seg_inst, VI_MEASURE_AVERAGE);
    }

    prMeasureSetup->writePeriod(segPins, FloatM1D(segPins.GetNumPins(), (isDps16Compa) ? periodDefDps16 : periodDefDps1));

    for ( ; !pinItr.End(); ++pinItr ) {
      int const inst(pinItr->GetInstance());
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      double const gangMultiplier(getGangMultiplier(rsrcItem));
      Core::Resource rsrcGanged(rsrcItem);
      expandGangedRrcs(rsrcGanged);
      reg.setResource(rsrcGanged);  // Set reg to current ganged resource

      // Handle all attributes that are part of the MEAS_CONFIG register [Type, VRange, IRange, Filter]
      unsigned int regValue(0);

      if ( !prMeasureSetup->prMeasureType->IsRedundant(inst, VI_MEASURE_I) ) {
        regValue |= MEAS_CONFIG_MEAS_SRC_VI_WE | ((MEAS_CONFIG_MEAS_SRC_VI_RESET << MEAS_CONFIG_MEAS_SRC_VI_OFFSET) & MEAS_CONFIG_MEAS_SRC_VI);
        //reg.write(MEAS_CONFIG, MEAS_CONFIG_MEAS_SRC_VI_WE | ((MEAS_CONFIG_MEAS_SRC_VI_RESET << MEAS_CONFIG_MEAS_SRC_VI_OFFSET) & MEAS_CONFIG_MEAS_SRC_VI));
        prMeasureSetup->prMeasureType->SetCache(inst, VI_MEASURE_I);
      }
      if ( !prMeasureSetup->prMeasureVRange->IsRedundant(inst, vrange_rval.dval) ) {
        regValue |= (MEAS_CONFIG_MEAS_VRNG_WE | ((vrange_rval.ival << MEAS_CONFIG_MEAS_VRNG_OFFSET) & MEAS_CONFIG_MEAS_VRNG));
        //reg.write(MEAS_CONFIG, (MEAS_CONFIG_MEAS_VRNG_WE | ((vrange_rval.ival << MEAS_CONFIG_MEAS_VRNG_OFFSET) & MEAS_CONFIG_MEAS_VRNG)));
        prMeasureSetup->prMeasureVRange->SetCache(inst, vrange_rval.dval);
      }
      if ( !prMeasureFilterFreq->IsRedundant(inst, mfilter_rval.dval) ) {
        regValue |= (MEAS_CONFIG_ADC_IFILT_WE | ((mfilter_rval.ival << MEAS_CONFIG_ADC_IFILT_OFFSET) & MEAS_CONFIG_ADC_IFILT));
        //reg.write(MEAS_CONFIG, MEAS_CONFIG_ADC_IFILT_WE | (mfilter_rval.ival << MEAS_CONFIG_ADC_IFILT_OFFSET) & MEAS_CONFIG_ADC_IFILT);
        prMeasureFilterFreq->SetCache(inst, mfilter_rval.dval);
      }
      // TODO w.r.t. MeasureIRange support - Fix DAC & ADC busy handling
      RangeValue const &irange_rval(prforceVSetup->getHwRangeI((isDps16Compa) ? irangeDefDps16 : irangeDefDps1));
      double const rangeiOld(prMeasureSetup->prMeasureIRange->GetCache(inst) / gangMultiplier);
      double const cisrc(prforceVSetup->prClampISrc->GetCache(inst) / gangMultiplier);
      // The iclamp is limited to 2A if any of the following conditions are true:
      // - DPS16 compatible pin,
      // - DPS1 pin ganged based on 2A per channel
      // - 6v force range is selected
      double const vrangeIsrcLimit((isDps16Compa || ((1 < gangMultiplier) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(inst))) ||
                                   (DPS1_FORCEV_MAX_LI == prforceVSetup->prForceVRange->GetCache(inst))) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
      double const cisrchw(prforceVSetup->promoteClampI(min(irange_rval.dval, vrangeIsrcLimit), cisrc));
      double const cisrchwOld(prforceVSetup->promoteClampI(min(rangeiOld, vrangeIsrcLimit), cisrc));

      if ( rangeiOld != irange_rval.dval ) {
        regValue |= (MEAS_CONFIG_MEAS_IRNG_WE | ((irange_rval.ival << MEAS_CONFIG_MEAS_IRNG_OFFSET) & MEAS_CONFIG_MEAS_IRNG));
        //reg.write(MEAS_CONFIG, (MEAS_CONFIG_MEAS_IRNG_WE | ((irange_rval.ival << MEAS_CONFIG_MEAS_IRNG_OFFSET) & MEAS_CONFIG_MEAS_IRNG));
        prMeasureSetup->prMeasureIRange->SetCache(inst, irange_rval.dval * gangMultiplier);
      }

      if ( 0 != regValue ) {
        // If range is decreasing and clamps will change, update clamps then range.
        // If range is increasing and clamps will change, update range then clamps.
        if ( (irange_rval.dval < rangeiOld) && (cisrchwOld != cisrchw) ) {
          prforceVSetup->writeClampI(reg, rsrcGanged, cisrchw);
          idac_rsrc += rsrcGanged;
          idac_status.append(reg, usTimeoutMaxIDacBusy);
        }

        reg.write(MEAS_CONFIG, regValue);

        if ( regValue & MEAS_CONFIG_MEAS_IRNG_WE ) {
          int const extraMeasConfigDelay(GetExtraMeasConfigDelayInMicroSec(irange_rval.index));
          if (extraMeasConfigDelay > 0.0) {
              appendBusyStatus(reg, "MEAS_BUSY", Core::HwStatus::IsClear, usTimeoutMaxAdcIRngBusy, extraMeasConfigDelay);
          }

          // Handle sense line path changes
          RangeValue const &rval(prforceVSetup->getHwRangeI(rangeiOld));
          unsigned regVal(0);
          if ((DPS1::RANGEI_200uA == rval.index) || (DPS1::RANGEI_2mA == rval.index))
            regVal |= DPS_CTRL_IDDQ_EN_WE;
          if ((DPS1::RANGEI_20uA == rval.index) || (DPS1::RANGEI_200uA == rval.index) || (DPS1::RANGEI_2mA == rval.index))
            regVal |= DPS_CTRL_HRNG_FET_SW_WE | DPS_CTRL_HRNG_FET_SW;
          if ( 0 != regVal ) {
            reg.write(DPS_CTRL, regVal);
          }

          adc_rsrc += rsrcGanged;
          adc_status.append(reg, usTimeoutMaxAdcIRngBusy);
        }

        if ( (rangeiOld < irange_rval.dval) && (cisrchwOld != cisrchw) ) {
          prforceVSetup->writeClampI(reg, rsrcGanged, cisrchw);
          idac_rsrc += rsrcGanged;
          idac_status.append(reg, usTimeoutMaxIDacBusy);
        }

        FloatS clampImax(cisrchw);
        FloatS mirange(irange_rval.dval);
        DPS1_SWPM_TASK_INFO taskInfo(DPS1_SWPM_TASK_ISRC, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, clampImax, mirange);
        pSwPowerMonitor->UpdatePowerUsed(rsrcGanged, taskInfo);
      }

      if ( !prMeasureInvalid->IsRedundant(inst, DPS1_MEASURE_INVALID_DEF) ) {
        prMeasureInvalid->SetCache(inst, DPS1_MEASURE_INVALID_DEF);
      }

      if (prLastMIGang)
        if (!prLastMIGang->IsRedundant(inst, DPS1_MEASURE_INVALID_DEF))
          prLastMIGang->SetCache(inst, DPS1_MEASURE_INVALID_DEF);
    }
  }

  if ( idac_rsrc.any() ) {
    Core::Resource const &segRsrcTimedOut(idac_status.waitAndCheckTimeout(idac_rsrc)); // segRsrcTimedOut has same lifetime as idac_status
    if ( segRsrcTimedOut.any() ) {
      std::ostringstream msg;
      msg << "Timeout waiting for clamp settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
    }
  }
  if ( adc_rsrc.any() ) {
    Core::Resource const &segRsrcTimedOut(adc_status.waitAndCheckTimeout(adc_rsrc)); // segRsrcTimedOut has same lifetime as adc_status
    if ( segRsrcTimedOut.any() ) {
      std::ostringstream msg;
      msg << "Timeout waiting for measure current range settling time for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "MEAS_RNG timeout", msg.str());
    }
  }
}

void DPS1_PR_READ_MEASURE_COUNT::Read(utl_IPinML const &pins, UnsignedM1D &value)
{
  // Map key is segment ID.  Second is the sample count value for that segment.
  typedef std::map<int, unsigned> RegValueBySegIdMap;
  RegValueBySegIdMap samples;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    dmabuff.setResource(segItr.getFirstResourceItem());
    dmabuff.postRead(SAMP_CNT, samples[segItr.getRegisterBus().getUid()]);
    dmabuff.doDma();
    dmabuff.clear();
  }
  utl_IPinMLIter pinItr;
  utl_IRWUnsignedM1DIter cntItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    // calling Resource::getFirstResourceItem() which is not in ResourceItem
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    int const segId(rsrc.getFirstResourceItem().getRegisterBus().getUid());
    *cntItr = (samples[segId] & SAMP_CNT_VAL) >> SAMP_CNT_VAL_OFFSET;
  }
}

void DPS1_PR_WAIT::Read(utl_IPinML const &pins, BoolM1D &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY,MEAS_ARMED");
  Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, static_cast<int>(ceil(prTimeout->GetCache() * 1.0e6)))); // segRsrcTimedOut has same lifetime as status

  // value assumed to be cleared
  utl_IPinMLIter pinItr;
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    if (segRsrcTimedOut.hasIntersect(segItr.getRsrcId())) { // timed out
      utl_IRWBoolM1DIter itr(value, pinItr);
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr)
        *itr = true;
    }
  }
}

void DPS1_PR_READ_MEASURE_AVERAGE::Read(utl_IPinML const &pins, FloatM1D &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY,MEAS_ARMED", TerminateMeasure());
  Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, static_cast<int>(ceil(prTimeout->GetCache() * 1.0e6)))); // segRsrcTimedOut has same lifetime as status

#ifdef DPS1_DEBUG_CAPTURE
  char* tmp(getenv("HH_DEBUG_READ_MEASURE_AVERAGE"));
#endif

  // Ignore whether support for MEASURE_SERIAL can be meaningfully accomplished using the DPS1 H/W architecture that measures all channels in parallel
  // As per Todor, don't support the serial measure method. just ignore it without reporting an error.
  //UTL::MEASURE_METHOD method(prmeasureSetup->prMeasureMethod->GetCache());

  utl_IPinMLIter pinItr;
  bool const isSim(Core::TesterBusIf().isSimMode());
  Cosmos::ArrayOfInt dataArr;
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    bool timeout(segRsrcTimedOut.hasIntersect(segItr.getRsrcId())); // if timed out: set to measure invalid
    reg.setResource(segItr.getFirstResourceItem());
    // TODO - PTE improvement? use MEAS_ERR bit mirrored in STATUS reg so status poller can be used for performance improvement
    unsigned meas_csr(reg.read(MEAS_CSR));
    bool meas_corrupted((meas_csr & MEAS_CSR_MEAS_ERR) == MEAS_CSR_MEAS_ERR);
    utl_IPinML segPins(pins);
    segPins.FilterToTesterBusRsrc(*segItr);
    if ( timeout || meas_corrupted ) { // timed out or meas corrupted: set to measure invalid
      utl_IRWFloatM1DIter itr(value, pinItr);
      for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr)
        *itr = prMeasureInvalid->GetCache(pinItr->GetInstance());
    } else {
      unsigned hwsize(reg.read(SAMP_CNT));
      if (isSim)
        hwsize = reg.read(SAMP_SIZE) + DPS1_MEASURE_SAMPLES_MIN;
      if (hwsize < DPS1_MEASURE_SAMPLES_MIN)
        continue;
      unsigned const hwRawSize(hwsize * MAX_RESOURCES_PER_BOARD_DPS1);

      pinItr = segPins.Begin();
      int const instanceBoard(indexerBoard->GetPinInstance(*pinItr));
      // mode, numsamples, avgcnt, sample rate aspects of capture setup are per segment
      // For DPS16 compatibility, doing capture samples followed by read measure average should report in the result the average of all the samples
      VI_MEASURE_MODE const measMode(prmeasureSetup->prMeasureMode->GetCache(instanceBoard));

      // retrieve capture
      if (hwRawSize > dataArr.size())
        dataArr.resize(hwRawSize);
      // Declaring 'rawdata' here without taking ownership allows re-use of
      // dataArr on each iteration of segItr, without allocating memory each
      // time.
      Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);

      // loop to recover from dma interrupt
      long long TryLimit = 3;
      for (int tryCount(TryLimit); tryCount > 0; ) {
          try {
              // Setup to read back in block mode.  Data for all channels are contained in the block.
              reg.setResource(segItr.getFirstResourceItem());
              reg.write(MDAT_P, MDAT_P_SIZE_WE | ((hwsize << MDAT_P_SIZE_OFFSET) & MDAT_P_SIZE) | MDAT_P_PTR_WE);
              reg.dmaRead(MDAT, rawData);
              tryCount = 0; // Good dma, terminate try loop.
          }
          catch (LTXC::Cosmos::DmaInterrupt& err) {
              if (--tryCount <= 0) {
                  err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                  throw err;
              }
          }
          Cosmos::BaseException::clearException();
      }

      //TODO no dma if less than TBD samples

      // fill in value
      unsigned const nSamples(prMeasureSamples->GetCache(instanceBoard));
      unsigned const avgCnt((VI_MEASURE_SAMPLES == measMode) ? DPS1_MEASURE_AVGCOUNT_MIN : (CONNECT_ON == prmeasureSetup->prTriggerSetup->prMeasTrigStateStep->GetCache(indexerBoard->GetPinInstance(*pinItr)))
          ? prMeasureAvgCount->GetCache(indexerBoard->GetPinInstance(*pinItr)) : ((nSamples <= DPS1_MEASURE_AVGCOUNT_MAX) ? nSamples : DPS1_MEASURE_AVGCOUNT_MIN));
      //unsigned const numSamples(prMeasureSamples->GetCache(instanceBoard) * avgCnt); // per seg
      unsigned const numSamples(hwsize * avgCnt); // per seg
      //TODO PTE potential speedup if use type/mode/range info in datai
      //instead of from cache (works only on real tester)
      DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(segItr.getInstrInfo()));

      utl_IRWFloatM1DIter itr(value, pinItr);
      for (; !pinItr.End(); ++pinItr) {
        int const instance(pinItr->GetInstance()); // per pin
        bool const isMv(VI_MEASURE_V == prmeasureSetup->prMeasureType->GetCache(instance));
        int const calDefIdx((isMv) ? DPS1::DPS1CalData::DPS_MV : DPS1::DPS1CalData::DPS_MI);
        Core::InstrCal::DArray const &calMx((isMv) ? calData.mv : calData.mi);
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        double const gangMultiplier(getGangMultiplier(rsrcItem));
        RangeValue const &rval((isMv) ? prmeasureSetup->getHwRangeV(prmeasureSetup->prMeasureVRange->GetCache(instance)) : prforceVSetup->getHwRangeI(prmeasureSetup->prMeasureIRange->GetCache(instance) / gangMultiplier));

        // Not all 16 channels may be represented in the pin list, but the
        // FPGA always stores the capture data at a fixed channel-relative
        // offset in the memory block.  idx points to the first capture datum
        // for the current channel (pin).
        *itr = 0.0;
        Core::Resource rsrcGanged(rsrcItem);
        int gangedInst(instance);
        if ( !isMv )  // process items that are ganged together for measure current not measure voltage
          expandGangedRrcs(rsrcGanged);
        for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ++rItr) {
          int rsrcRelId(rItr.getInstrRelativeId());
          Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[calDefIdx]) ? calMx.getDefault() : calMx.getElement()[rval.index][rsrcRelId].getDArray());
          int idx(rsrcRelId * hwsize);
          int datai(rawData[idx]);
          datai = (datai & MDAT_DAT) >> MDAT_DAT_OFFSET;
          if (hwsize != 1) // sw avg: need to accumulate
            for (int jdx(idx + hwsize - 1); jdx > idx; --jdx)
              datai += (static_cast<int>(rawData[jdx]) & MDAT_DAT) >> MDAT_DAT_OFFSET;
          // I would not have guessed this, but applying cal corrections once to
          // the average value yields the same answer as calibrating each raw
          // datum individually.  Of course, applying cal data once is faster,
          // so that's how we do it here.
          double valCal(applyCalCoeffs(convertCaptureInt2Double(datai, numSamples, rval.lsb), calCoeff));
          if (prLastMIGang && !isMv && (1 < gangMultiplier)) {
            // For DCV support, save the measured current value from the ganged resource
            prLastMIGang->SetCache(gangedInst++, valCal);
          }
          *itr += valCal;
#ifdef DPS1_DEBUG_CAPTURE
          if ( NULL != tmp ){ // generate debug output
            std::ostringstream stm;
            stm<<"S"<<pinItr->GetBoardSlot()<<"-"<<idx<<": hw=0x"<<std::hex<<rawData[idx]<<" accum=0x"<<datai<<std::dec<<" / "<<numSamples<<" = "<<valCal<<" -> "<<(*itr)<<" hwsize="<<hwsize<<" samples="<<prMeasureSamples->GetCache(indexerBoard->GetPinInstance(*pinItr))<<" avg="<<avgCnt<<" coeffs=("<<calCoeff[Core::InstrCal::COEFF_C0]<<","<<calCoeff[Core::InstrCal::COEFF_C1]<<"), gmult="<<gangMultiplier<<std::endl;
            segItr.getRegisterBus().tracerMark(stm.str());
            std::cout<<stm.str();
          }
#endif
        }
      }
    }
  }
}

void DPS1_PR_READ_MEASURE_SAMPLES::Read(utl_IPinML const &pins, FloatM2D &value)
{
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY,MEAS_ARMED", TerminateMeasure());
  Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, static_cast<int>(ceil(prTimeout->GetCache() * 1.0e6)))); // segRsrcTimedOut has same lifetime as status
#ifdef DPS1_DEBUG_CAPTURE
  char* tmp(getenv("HH_DEBUG_READ_MEASURE_SAMPLES"));
#endif

  // Ignore whether support for MEASURE_SERIAL can be meaningfully accomplished using the DPS1 H/W architecture that measures all channels in parallel
  // As per Todor, don't support the serial measure method. just ignore it without reporting an error.
  //UTL::MEASURE_METHOD method(prmeasureSetup->prMeasureMethod->GetCache());

  // Array dimensions are FloatM2D value[numPins][numSamples]
  unsigned numSamples(value.GetSize(1));

  utl_IPinMLIter pinItr;
  bool const isSim(Core::TesterBusIf().isSimMode());
  Cosmos::ArrayOfInt dataArr;
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) // generate debug output
  std::cout<<*segItr<<": numSamples="<< std::dec << numSamples;
#endif
    bool timeout(segRsrcTimedOut.hasIntersect(segItr.getRsrcId())); // if timed out: set to measure invalid
    reg.setResource(segItr.getFirstResourceItem());
    // TODO - PTE improvement? use MEAS_ERR bit mirrored in STATUS reg so status poller can be used for performance improvement
    unsigned meas_csr(reg.read(MEAS_CSR));
    bool meas_corrupted((meas_csr & MEAS_CSR_MEAS_ERR) == MEAS_CSR_MEAS_ERR);
    utl_IPinML segPins(pins);
    segPins.FilterToTesterBusRsrc(*segItr);
    pinItr = segPins.Begin();
    int const instanceBoard(indexerBoard->GetPinInstance(*pinItr)); // per seg
    if ( timeout || meas_corrupted ) { // timed out or meas corrupted: set to measure invalid
      unsigned const samples(prMeasureSamples->GetCache(instanceBoard)); // per seg
#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) { // generate debug output
  unsigned actCount(isSim ? 0 : reg.read(SAMP_CNT));
  std::cout<<" timeout samples="<<actCount<<" of "<<samples<<std::endl;
}
#endif
      for (; !pinItr.End(); ++pinItr) {
        double const measInvalid(prMeasureInvalid->GetCache(pinItr->GetInstance()));
        double *resultPtr, *resultEnd;
        FloatS2DRef tmpRef(value[pinItr->GetSite()]);
        tmpRef.GetPointers(resultPtr, resultEnd);
        resultPtr += pinItr->GetPinIndex() * numSamples;
        for (unsigned jdx(0); jdx < numSamples; ++jdx)
          resultPtr[jdx] = measInvalid;
      }
    } else {
      unsigned hwsize(reg.read(SAMP_CNT));  // Actual # of samples stored, a per-board qty
      if (isSim)
        hwsize = prMeasureSamples->GetCache(instanceBoard);
      if (hwsize < DPS1_MEASURE_SAMPLES_MIN)
        continue;

      // mode, numsamples, avgcnt, sample rate aspects of capture setup are per segment
      // For DPS16 compatibility, doing capture average followed by read measure samples should report in the result of the first sample the average of all the samples.
      // Any additional samples in the callers buffer will be (padded) filled with the Measure Invalid value.
      VI_MEASURE_MODE const measMode(prmeasureSetup->prMeasureMode->GetCache(instanceBoard));
      unsigned const avgCnt((CONNECT_ON == prmeasureSetup->prTriggerSetup->prMeasTrigStateStep->GetCache(instanceBoard)) ? prMeasureAvgCount->GetCache(instanceBoard) :
          ((VI_MEASURE_AVERAGE == measMode) && (hwsize <= DPS1_MEASURE_AVGCOUNT_MAX)) ? prMeasureSamples->GetCache(instanceBoard) : 1);

#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) // generate debug output
  std::cout<<" orighwsize="<<hwsize;
#endif
      if (numSamples < hwsize) // limit to user requested num samples
        hwsize = numSamples;
      unsigned const hwRawSize(hwsize * MAX_RESOURCES_PER_BOARD_DPS1);
#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) // generate debug output
  std::cout<<" hwsize="<<hwsize<<" hwRawSize="<<hwRawSize;
#endif
      // retrieve capture
      if (hwRawSize > dataArr.size())
        dataArr.resize(hwRawSize);
      Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);

      // loop to recover from dma interrupt
      long long TryLimit = 3;
      for (int tryCount(TryLimit); tryCount > 0; ) {
          try {
              // Read a block of size 'hwsize' for each channel, starting at address
              // 0.  Read data for all 16 channels; filtering for selected pins /
              // channels will be done later.
              reg.setResource(segItr.getFirstResourceItem());
              reg.write(MDAT_P, ((hwsize << MDAT_P_SIZE_OFFSET) & MDAT_P_SIZE) | MDAT_P_SIZE_WE | MDAT_P_PTR_WE | 0);
              reg.dmaRead(MDAT, rawData);
              tryCount = 0; // Good dma, terminate try loop.
          }
          catch (LTXC::Cosmos::DmaInterrupt& err) {
              if (--tryCount <= 0) {
                  err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                  throw err;
              }
          }
          Cosmos::BaseException::clearException();
      }
      

      // fill in value
      DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(segItr.getInstrInfo()));
      SITE site(MAX_SUPPORTED_SITES);
      double *resultPtr, *resultEnd;

      for (; !pinItr.End(); ++pinItr) {
        int const instance(pinItr->GetInstance()); // per pin
        bool const isMv(VI_MEASURE_V == prmeasureSetup->prMeasureType->GetCache(instance));
        int const calDefIdx((isMv) ? DPS1::DPS1CalData::DPS_MV : DPS1::DPS1CalData::DPS_MI);
        Core::InstrCal::DArray const &calMx((isMv) ? calData.mv : calData.mi);
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        double const gangMultiplier(getGangMultiplier(rsrcItem));
        RangeValue const &rval((isMv) ? prmeasureSetup->getHwRangeV(prmeasureSetup->prMeasureVRange->GetCache(instance)) : prforceVSetup->getHwRangeI(prmeasureSetup->prMeasureIRange->GetCache(instance) / gangMultiplier));
        unsigned jdxOffset(pinItr->GetPinIndex() * numSamples); // location of the pins data for the site in the users buffer
        unsigned jdx(jdxOffset); // which sample in the user buffer is being processed 

        SITE sitel(pinItr->GetSite());
        if (sitel != site) {
          FloatS2DRef tmpRef(value[sitel]);
          tmpRef.GetPointers(resultPtr, resultEnd);
          site = sitel;
#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) // generate debug output (displayed once per user pin)
  std::cout<<"\n avgCnt="<<avgCnt<<" jdxOffset="<<jdxOffset<<" site="<<sitel<<" slot="<<pinItr->GetBoardSlot()<<" mchan="<<(pinItr->GetBoardChannel()+1)<<" gmult="<<gangMultiplier<<" tmpRef("<<tmpRef.GetSize()<<","<<tmpRef.GetSize(1)<<","<<tmpRef.GetSize(2)<<") resultPtr="<<resultPtr<<" resultEnd="<<resultEnd;
#endif
        }
        Core::Resource rsrcGanged(rsrcItem);
        if ( !isMv )  // process items that are ganged together for measure current not measure voltage
          expandGangedRrcs(rsrcGanged);
        int ii(0); // which entry of the ganged resources is being processed

        for ( Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ++rItr, ++ii ) {
          int rsrcRelId(rItr.getInstrRelativeId());  // board-relative channel index
          Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[calDefIdx]) ? calMx.getDefault() : calMx.getElement()[rval.index][rsrcRelId].getDArray());
          jdx = jdxOffset; 
          for ( unsigned idxOffset(0), idx(rsrcRelId * hwsize); idxOffset < hwsize; ++idxOffset, ++idx, ++jdx ) {
            if ( 0 == ii ) resultPtr[jdx] = 0.0;
#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) // generate debug output
  std::cout<<"\n  idxOffset="<<idxOffset<<" "<<jdx<<","<<(&(resultPtr[jdx]));
#endif
            // Extract the sample data only from each memory word.  Mode, range,
            // etc. come from the property manager, because they are available
            // in hardware mode and also in sim.
            int datai((rawData[idx] & MDAT_DAT) >> MDAT_DAT_OFFSET);
            double valUncal(convertCaptureInt2Double(datai, avgCnt, rval.lsb));
            double valCal(applyCalCoeffs(valUncal, calCoeff));
            resultPtr[jdx] += valCal;
#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) { // generate debug output
  if ( 0 == ii )
    std::cout<<"  ";
  else
    std::cout<<"\n                             ";
  std::cout<<rsrcRelId<<": idx="<<idx<<" hw=0x"<<std::hex<<rawData[idx]<<" accum=0x"<<datai<<std::dec<<" ["<<valUncal
        <<" coeffs=("<<calCoeff[Core::InstrCal::COEFF_C0]<<","<<calCoeff[Core::InstrCal::COEFF_C1]<<") => "<<valCal<<"]";
}
#endif
          }
        }

        if ( VI_MEASURE_AVERAGE == measMode ) {
          // sum all samples for the pin
          double sum(0.0);
          jdx = jdxOffset;
          for ( unsigned idxOffset(0); idxOffset < hwsize; ++idxOffset, ++jdx )
            sum += resultPtr[jdx];
          double avg(sum / hwsize);
          resultPtr[jdxOffset] = avg;
          jdx = jdxOffset + 1;
        }

        if ( jdx < (jdxOffset + numSamples) ) {
          // padding
          double const measInvalid(prMeasureInvalid->GetCache(instance));
#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) // generate debug output
    std::cout<<"\n   pad="<<measInvalid<<" :";
#endif
          do {
#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) // generate debug output
  std::cout<<" "<<jdx<<","<<(&(resultPtr[jdx]));
#endif
            resultPtr[jdx] = measInvalid;
          } while ( ++jdx < (jdxOffset + numSamples) ); 
        }
      }
#ifdef DPS1_DEBUG_CAPTURE
if ( NULL != tmp ) // generate debug output
  std::cout<<std::endl;
#endif
    }
  }
}

void DPS1_PR_READ_MEASURE_GANGED_DIAG::Read(utl_IPinML const &pins, FloatM2D &value)
{
  // Array dimensions are FloatM2D value[numPins][numSamples]
  unsigned numSamples(value.GetSize(1));
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  utl_IPinMLIter pinItr;
  for ( Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr ) {
    utl_IPinML segPins(pins);
    segPins.FilterToTesterBusRsrc(*segItr);
    pinItr = segPins.Begin();
    for ( ; !pinItr.End(); ++pinItr ) {
      double *resultPtr, *resultEnd;
      FloatS2DRef tmpRef(value[pinItr->GetSite()]);
      tmpRef.GetPointers(resultPtr, resultEnd);
      resultPtr += pinItr->GetPinIndex() * numSamples;
      int instance(pinItr->GetInstance()); // per pin
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      unsigned const gangMultiplier(getGangMultiplier(rsrcItem));
      int jdxStop(min(gangMultiplier, numSamples));
      int jdx(0);
      for ( ; jdx < jdxStop; ++jdx ) {
        double const imeas(prLastMIGang->GetCache(instance++));
        resultPtr[jdx] = imeas;
      }
      if ( gangMultiplier < numSamples ) {
        // padding
        jdxStop = numSamples;
        for ( ; jdx < jdxStop; ++jdx ) {
          double const measInvalid(prMeasureInvalid->GetCache(instance++));
          resultPtr[jdx] = measInvalid;
        }
      }
    }
  }
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Miscellaneous              ---------------------------
//-----------------------------------------------------------------------------------------------------
// TODO - Cleanup integration/bringup oriented code
//#define TRACE_DEBUG_READ_ALARM_STATUS  // For debug usage (causes faked alarms to be generated), disable before delivery

void DPS1_PR_ALARM_STATUS::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT& value)
{
#ifdef DPS1_DEBUG_ALARMS
  char* tmp(getenv("HH_DEBUG_READ_ALARMS"));
#endif

#if defined(TRACE_DEBUG_READ_ALARM_STATUS)
  std::cout << "Enter ReadAlarms()" << std::endl;  int i(0); bool faked_iclamp_alarms(false);
#endif

  UTL_VI_READALARM_STRUCT const &val(static_cast<UTL_VI_READALARM_STRUCT const &>(value));
  int alarmToClear(val.AlarmsToClear);
  val.Alarms = VI_ALARM_NONE;

  std::unique_lock<std::recursive_mutex> lock(mtx());
  Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
  lock.unlock();
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  bool needPwrFaultResetDelay(false);
  utl_IPinMLIter pinItr;

  // set VI_ALARM_NONE for each active pin specified by the caller
  // For each segment that is used by the active pins
  //  if status register power overload or power sense err bit is set, then
  //     indicate VI_ALARM_GATE for each pin(resource) in the segment
  //     if power sense err bit is set and alarmToClear & VI_ALARM_GATE, then
  //        set current clamp to min value, disconnect and gate off for each specified pin(resource) in the segment
  //        reg.write(PWR_CSR, PWR_CSR_PD_RST);  // per segment not per resource
  //     if power overload bit is set and alarmToClear & VI_ALARM_GATE, then
  //        reg.write(PWR_CSR, PWR_CSR_PWR_OVLD_ALM_LATCHED);  // per segment not per resource
  //  if status register trigger err bit is set, then
  //     indicate VI_ALARM_TRIGGER for each pin(resource) in the segment
  //     if alarmToClear & VI_ALARM_TRIGGER, then
  //        reg.write(MEAS_CSR, MEAS_CSR_TRIG_ERR);  // per segment not per resource
  //  if meas_csr register measure overflow bit is set, then
  //     indicate VI_ALARM_MEASURE_OVERFLOW for each pin(resource) in the segment
  //     if alarmToClear & VI_ALARM_MEASURE_OVERFLOW, then
  //        reg.write(MEAS_CSR, MEAS_CSR_OF);  // per segment not per resource
  //  if status register kelvin alarm bit is set, then
  //     for each resource in the segment (not including resources ganged to master resource)
  //       if per resource(pin) DPS_CTRL_KELVIN_H_ERR is set, then
  //          indicate VI_ALARM_KELVIN_HIGH for the master resource(pin)
  //       if per resource(pin) DPS_CTRL_KELVIN_L_ERR is set, then
  //          indicate VI_ALARM_KELVIN_LOW for the master resource(pin)
  //  if status register iclamp alarm bit is set, then
  //     for each resource in the segment (including resources ganged to master resource)
  //       if per resource(pin) DAC_CSR_OVRCURRLATCH is set, then
  //          if resource is the master pin resource, then indicate VI_ALARM_CLAMP_MAX+VI_ALARM_CLAMP for the master resource(pin)
  //          if alarmToClear & VI_ALARM_CLAMP_MAX|VI_ALARM_CLAMP, then
  //             add resource to list of resources to be targeted for alarm clearing
  //     if alarm clearing list is not empty
  //        reg.write(DAC_CSR, DAC_CSR_OVRCURRLATCH) for the resources in the list

  for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
    Core::ResourceItem const &rsrcItem(segItr.getFirstResourceItem());  // use single rsrcItem for speed
    bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
    reg.setResource(rsrcItem);

#if defined(TRACE_DEBUG_READ_ALARM_STATUS)
    std::cout << "ReadAlarms() for segment[" << i++ << "] = "<< (*segItr) << std::endl;
#endif

    Core::HwStatus::ItemPtr power_alarm_ptr(reg.getStatusItem("POWER_ALARM").get());
    bool power_alarm(power_alarm_ptr->isSet());

    Core::HwStatus::ItemPtr gate_alarm_ptr(reg.getStatusItem("POWER_ERROR").get());
    bool gate_alarm(gate_alarm_ptr->isSet());

    Core::HwStatus::ItemPtr iclamp_alarm_ptr(reg.getStatusItem("ICLAMP_STATUS").get());
    bool iclamp_alarm(iclamp_alarm_ptr->isSet());

    Core::HwStatus::ItemPtr kelvin_alarm_ptr(reg.getStatusItem("KELVIN_STATUS").get());
    bool kelvin_alarm(kelvin_alarm_ptr->isSet());

    Core::HwStatus::ItemPtr trig_alarm_ptr(reg.getStatusItem("TRIGGER_STATUS").get());
    bool trig_alarm(trig_alarm_ptr->isSet());

    Core::HwStatus::ItemPtr meas_of_ptr(reg.getStatusItem("MEAS_OVERFLOW").get());
    bool meas_of_alarm(meas_of_ptr->isSet());  // measurement overflow occurred

#if defined(TRACE_DEBUG_READ_ALARM_STATUS)
    if ( !iclamp_alarm && !faked_iclamp_alarms ) {  // only fake iclamp alarms for 1 segment
      iclamp_alarm = true;
      faked_iclamp_alarms = true;
    }
    if ( !isDps16Compa ) {
      // only fake gate, kelvin and trig alarms for 1 segment (that is not a DPS16 compatible segment)
      if ( iclamp_alarm && faked_iclamp_alarms ) {
        trig_alarm = true;
        meas_of_alarm = true;
      } else {
        // fake gate & kelvin alarms on a different segment than the segment used to fake iclamp alarms
        power_alarm = true;
        gate_alarm = true;
        kelvin_alarm = true;
      }
    }
#endif

    if ( power_alarm || gate_alarm || iclamp_alarm || kelvin_alarm || trig_alarm || meas_of_alarm ) {
      if ( (power_alarm || gate_alarm) && (alarmToClear & VI_ALARM_GATE) ) {
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        pSwPowerMonitor->SetLowPowerState(segPins, isDps16Compa);
        reg.setResource(rsrcItem); // restore usage of a single rsrcItem for speed
        if ( gate_alarm ) {
          reg.write(PWR_CSR, PWR_CSR_PD_RST);
          hwc.usDelay() |= reg.getTag(DPS1_PD_RST_DELAY).get();  // queue a 5ms wait
          needPwrFaultResetDelay = true;
        }
        if ( power_alarm ) {
          reg.write(PWR_CSR, PWR_CSR_PWR_OVLD_ALM_LATCHED);
        }
      }
      unsigned meas_csr_clear_bits(0);
      if ( trig_alarm && (alarmToClear & VI_ALARM_TRIGGER) ) {
        meas_csr_clear_bits |= MEAS_CSR_TRIG_ERR;
      }
      if ( meas_of_alarm && (alarmToClear & VI_ALARM_MEASURE_OVERFLOW) ) {
        meas_csr_clear_bits |= MEAS_CSR_OF;
      }
      if ( meas_csr_clear_bits ) {
        reg.write(MEAS_CSR, meas_csr_clear_bits);
      }

      Core::Resource clampedResources; // collection of resources (including ganged elements) that have over current latch active
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      utl_IRWIntM1DIter alarmIter(val.Alarms, pinItr);

      for ( pinItr = segPins.Begin(); !pinItr.End(); ++pinItr ) {
        if ( power_alarm || gate_alarm ) {
#ifdef DPS1_DEBUG_ALARMS
          if ( NULL != tmp ) // generate debug output
            std::cout << pinItr->GetTesterBusResourceItem() << " |= VI_ALARM_GATE" << std::endl;
#endif
          (*alarmIter) |= static_cast<int>(VI_ALARM_GATE);
        }
        if ( trig_alarm ) {
#ifdef DPS1_DEBUG_ALARMS
          if ( NULL != tmp ) // generate debug output
            std::cout << pinItr->GetTesterBusResourceItem() << " |= VI_ALARM_TRIGGER" << std::endl;
#endif
          (*alarmIter) |= static_cast<int>(VI_ALARM_TRIGGER);
        }
        if ( meas_of_alarm ) {
#ifdef DPS1_DEBUG_ALARMS
          if ( NULL != tmp ) // generate debug output
            std::cout << pinItr->GetTesterBusResourceItem() << " |= VI_ALARM_MEASURE_OVERFLOW" << std::endl;
#endif
          (*alarmIter) |= static_cast<int>(VI_ALARM_MEASURE_OVERFLOW);
        }
        // Process iclamp & kelvin alarms last since they will change the resource mask
        if ( iclamp_alarm || kelvin_alarm ) {
          Core::Resource rsrcGanged(pinItr->GetTesterBusResourceItem());
          expandGangedRrcs(rsrcGanged);
          for (Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ++rItr) {
            Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
            reg.setResource(rsrcItem);  // Set reg to current resource

            if ( iclamp_alarm ) {
              unsigned dac_csr(reg.read(DAC_CSR));
#if defined(TRACE_DEBUG_READ_ALARM_STATUS)
              // flag over current on every other channel
              if ( (0 == (dac_csr & DAC_CSR_OVRCURRLATCH)) && (0 == (rsrcItem.getInstrRelativeId() & 1)) )
                dac_csr |= DAC_CSR_OVRCURRLATCH;
#endif
              if ( dac_csr & DAC_CSR_OVRCURRLATCH ) {
#ifdef DPS1_DEBUG_ALARMS
                if ( NULL != tmp ) { // generate debug output
                  std::cout << rsrcItem << " |= (VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP)";
                  if ( dac_csr & DAC_CSR_OVRCURRFLG )
                    std::cout << "; [Clamp is engaged]";
                  std::cout  << std::endl;
                }
#endif
                // Only report Clamp Alarms on the master channel (not on slave channels)
                if ( &rsrcItem == &pinItr->GetTesterBusResourceItem() )
                  (*alarmIter) |= static_cast<int>(VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP);
                clampedResources += rsrcItem;
              }
            }
            // Only report Kelvin Alarms on the master channel (not on slave channels)
            if ( kelvin_alarm && (&rsrcItem == &pinItr->GetTesterBusResourceItem()) ) {
              unsigned dps_ctrl(reg.read(DPS_CTRL));

#if defined(TRACE_DEBUG_READ_ALARM_STATUS)
              // flag kelvin states based on channel number
              if ( 0 == (dps_ctrl & (DPS_CTRL_KELVIN_H_ERR|DPS_CTRL_KELVIN_L_ERR)) ) {
                unsigned kstat((rsrcItem.getInstrRelativeId() / getGangMultiplier(rsrcItem)) % 4);
                dps_ctrl |= (kstat << DPS_CTRL_KELVIN_L_ERR_OFFSET);
              }
#endif
              if ( dps_ctrl & DPS_CTRL_KELVIN_H_ERR ) {
#ifdef DPS1_DEBUG_ALARMS
                if ( NULL != tmp ) // generate debug output
                  std::cout << rsrcItem << " |= VI_ALARM_KELVIN_HIGH" << std::endl;
#endif
                (*alarmIter) |= static_cast<int>(VI_ALARM_KELVIN_HIGH);
              }
              if ( dps_ctrl & DPS_CTRL_KELVIN_L_ERR ) {
#ifdef DPS1_DEBUG_ALARMS
                if ( NULL != tmp ) // generate debug output
                  std::cout << rsrcItem << " |= VI_ALARM_KELVIN_LOW" << std::endl;
#endif
                (*alarmIter) |= static_cast<int>(VI_ALARM_KELVIN_LOW);
              }
            }
          }
        }
      }

      if ( clampedResources.any() ) {
        if ( alarmToClear & (VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP)  ) {
          reg.setResource(clampedResources);
          reg.write(DAC_CSR, DAC_CSR_OVRCURRLATCH);
        }
      }
    }
  }
  if ( needPwrFaultResetDelay )
    hwc.usDelay().wait();  // allow 5ms to elapse from the time of the last PWR_CSR_PD_RST
}

DPS1_PR_RAILSV_SETUP::DPS1_PR_RAILSV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
  : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags)
{
}

bool DPS1_PR_RAILSV_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  UTL_VI_RAILS_SETUP_STRUCT const &val(static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value));

  // Catch calls from unsupported API's(EnableAutoRails); No-Op(SetRailsV)

  if ( UTL_AUTO_RAILS_TASK == val.Task ) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "DPS1 - Unsupported API (EnableAutoRails)", UTL_VOID, NO_SITES,
        "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }

  // No need to check any of the parameters
  return true;
}
#if 0
void DPS1_PR_RAILSV_SETUP::Write(const utl_IPinML& /*pins*/, const UTL_GENERIC_STRUCT& value)
{
    // Catch calls from unsupported API's
    UTL_VI_RAILS_SETUP_STRUCT const &val(static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value));

    if ( UTL_AUTO_RAILS_TASK == val.Task ) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "EnableAutoRails is not supported for DPS1",
            *propMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
}
#endif

void DPS1_PR_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value)
{
  utl_IPinMLIter piter;
  utl_IRWBoolM1DIter viter(value, piter);
  for ( piter = pins.Begin(); !piter.End(); ++piter ) {
    *viter = false;
  }
}

bool DPS1_PR_KELVIN_ALARM_SETUP::Validate( utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value ) const
{
  bool status(true);
  UTL_VI_KELVIN_ALARM_SETUP_STRUCT const &val(static_cast<UTL_VI_KELVIN_ALARM_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_SET_KELVIN_ALARM_THRESHOLD_TASK: {
    // atomic validation
    // Check all of the specified values for the DPS1 native pins.
    // Ignore DPS16Compa pins - Kelvin Alarm Threshold remains at the default for them
    // Only need to validate specified threshold against the min constraint for the DPS1 native pins.
    // A specified threshold that is greater than the max constraint will be
    // silently coerced to the max constraint (no error reported).
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    lock.unlock();
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter thresholdItr(val.Vthreshold, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));

      if ( !isDps16Compa ) {
        double const threshold(*thresholdItr);
        if ( threshold < DPS1_KELVIN_ALARM_THRESHOLD_MIN ) {
          status = false;
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "The specified kelvin alarm threshold voltage value is less than the min constraint",
                          *pinItr, propMgr->GetPropertyName(VI_PR_KELVIN_ALARM_THRESHOLD), FloatS(threshold),
                          "Min constraint", FloatS(DPS1_KELVIN_ALARM_THRESHOLD_MIN), __FILE__, __LINE__);
        }
      }
    }
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported Task (VI.SetKelvinAlarmThreshold) for DPS1", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    status = false;
  }

  return status;
}

void DPS1_PR_KELVIN_ALARM_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_VI_KELVIN_ALARM_SETUP_STRUCT const &val(static_cast<UTL_VI_KELVIN_ALARM_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_SET_KELVIN_ALARM_THRESHOLD_TASK: {
    // There is no need to set the KDAC for the slave channels (of ganged channels). The incomplete kelvin connections of
    // the internal hardware of ganged slaves makes it probable they will report false positives even when their
    // threshold is kept at its largest tolerence. The ReadAlarms() will skip the checking of the slaved channels.
    // So PTE benefits by not writing the KDAC of the slaved channels.
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    lock.unlock();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Phoenix::CpiStatusPooler status(hwc, "KDAC_BUSY");
#if 0  // PTE TODO - Determine if this incomplete optimization algorithm can be made to work
    UTL_SERIALIZER serializer(pins, criteria);
    serializer.SetDouble(CRITERIA_ID_V_THRESHOLD, val.Vthreshold);
    UTL_SERIALIZER_PHX_ITER itr(serializer);

    // TODO - tell the iterator not to automatically update the cache because DPS16 pins will not be touched
    for (itr.Begin(); !itr.End(); ++itr) {
      // serializer guarantees all rsrcs in loop are within the same segment
      Core::Resource statusRsrc(itr.GetResource());

      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(statusRsrc));

      if ( !isDps16Compa ) {
        // wait for SPI_CMD_BUSY to be de-asserted
        // segRsrcTimedOut has same lifetime as status
        Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(statusRsrc, usTimeoutMaxKDacBusy));
        if (segRsrcTimedOut.any()) {
          std::ostringstream msg;
          msg << "Waiting for KDAC SPI command completion for resources " << segRsrcTimedOut;
          COSMOS_THROW(Cosmos::RuntimeError, "KDAC timeout", msg.str());
        }

        Core::Register &reg(itr.GetRegister());
        reg.setResource(statusRsrc); // restore setup to talk to the originally selected resource for this segment
				
        double threshold(min(itr.GetNewDoubleValue(CRITERIA_ID_V_THRESHOLD), DPS1_KELVIN_ALARM_THRESHOLD_MAX));
        unsigned kdac_code((threshold * KdacGain) + KdacOffset);
        if ( kdac_code < DPS1_KDAC_CODE_MIN )
          kdac_code = DPS1_KDAC_CODE_MIN;
        else if ( DPS1_KDAC_CODE_MAX < kdac_code )
          kdac_code = DPS1_KDAC_CODE_MAX;
        double hwThreshold((kdac_code - KdacOffset) / KdacGain);
        if ( DEBUG_FLAG )
          std::cout << "Rsrc[" << statusRsrc << "] KDAC Code[0x"
               << std::setw(2) << std::hex << std::setfill('0') << kdac_code << std::dec
               << "] = Alarm Threshold " << hwThreshold << std::endl; 

        unsigned kdac_th_data(KDAC_TH_DAC_CODE_WE | ((kdac_code << KDAC_TH_DAC_CODE_OFFSET) & KDAC_TH_DAC_CODE));
        reg.write(KDAC_TH, kdac_th_data);

        //prKelvinAlarmThreshold->SetCache(inst, threshold);  // update the cache of the pins that had their KDAC value modified
        // TODO - Update the val.ReturnThresholdsProgrammed content for the pins that had their KDAC value modified
        // The success flag is based on the write to H/W actually was performed
        // not that the cached threshold was/is the requested value
        //*biter = true;
      }
    }
#else
    Core::Register &reg(hwc.getRegister());
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter thresholdItr(val.Vthreshold, pinItr);
    utl_IRWBoolM1DIter biter(val.ReturnThresholdsProgrammed, pinItr);

    for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));

      if ( !isDps16Compa ) {
        double threshold(min(*thresholdItr, DPS1_KELVIN_ALARM_THRESHOLD_MAX));
        //unsigned kdac_code(convertDouble2Int(threshold, DPS1_KDAC_LsbValue)); // This is not working correctly
        unsigned kdac_code((threshold * KdacGain) + KdacOffset);
        if ( kdac_code < DPS1_KDAC_CODE_MIN )
          kdac_code = DPS1_KDAC_CODE_MIN;
        else if ( DPS1_KDAC_CODE_MAX < kdac_code )
          kdac_code = DPS1_KDAC_CODE_MAX;
        double hwThreshold((kdac_code - KdacOffset) / KdacGain);

        int const inst(pinItr->GetInstance());
        if ( !prKelvinAlarmThreshold->IsRedundant(inst, threshold) ) {
          if ( DEBUG_FLAG )
            std::cout << "Rsrc[" << rsrcItem << "] KDAC Code[0x"
                 << std::setw(2) << std::hex << std::setfill('0') << kdac_code << std::dec
                 << "] = Alarm Threshold " << hwThreshold << std::endl;

          // wait for SPI_CMD_BUSY to be de-asserted
          Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrcItem, usTimeoutMaxKDacBusy));
          if (segRsrcTimedOut.any()) {
            std::ostringstream msg;
            msg << "Waiting for KDAC SPI command completion for resource " << segRsrcTimedOut;
            COSMOS_THROW(Cosmos::RuntimeError, "KDAC timeout", msg.str());
          }

          reg.setResource(rsrcItem);  // Set reg to current resource
          unsigned kdac_th_data(KDAC_TH_DAC_CODE_WE | ((kdac_code << KDAC_TH_DAC_CODE_OFFSET) & KDAC_TH_DAC_CODE));
          reg.write(KDAC_TH, kdac_th_data);
          prKelvinAlarmThreshold->SetCache(inst, threshold);

          // The success flag is based on the write to H/W actually was performed
          // not that the cached threshold was/is the requested value
          *biter = true;
        }
      }
    }
#endif
    break;
  }
  default:
    // validate guarantees never here
    if ( DEBUG_FLAG ) std::cout<<"VI_PR_KELVIN_ALARM_SETUP Write called for DPS1 with unsupported task = "<<val.Task<<std::endl;
    break;
  }
}

void DPS1_PR_READ_BOARD_TEMPERATURE::Read(utl_IPinML const &pins, FloatM1D &value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  utl_IPinMLIter pinItr;
  bool const sensor(true);  // true = sensor 1 hot (Outlet?), false = sensor 0 cold (Inlet?)

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getFirstResourceItem().getInstrument());
    Core::InstrumentBusSM &bus(instr.getBus());
    double tempC(bus.getTemp(hwc, sensor));

    // Transfer the temperature value to the pins:sites associated with this segment(board in slot)
    utl_IPinML segPins(pins);
    segPins.FilterToTesterBusRsrc(*segItr);
    utl_IRWFloatM1DIter viter(value, pinItr);
    for ( pinItr = segPins.Begin(); !pinItr.End(); ++pinItr ) {
      *viter = tempC;
    }
  }
}

void DPS1_SW_POWER_MONITOR::Reset(utl_IPinML const &pins)
{
  for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
    int seg_inst(indexerBoard->GetPinInstance(utl_PinSRec::Lookup(segItr.getFirstResourceItem())));
    prBoardPowerUsed->SetCache(seg_inst, DPS1_MIN_POWER_LIMIT);
  }
}

void DPS1_SW_POWER_MONITOR::SetLowPowerState(utl_IPinML const &segPins, bool const isDps16Compa)
{
  // set the pins indicated from a single segment to a low power state (for recovery from power alarm or fault)
  utl_IPinMLIter pinItr;
  int const numSegPins(segPins.GetNumPins());
  // Set Iclamp to default value for all channels
  double const clampmaxDefDps1 (prforceVSetup->prClampISrc->GetInitValue());
  double const clampmaxDefDps16(prforceVSetup->prClampISrc->GetInitValue2());
  FloatM1D clampMax(numSegPins);
  FloatM1D clampMin(numSegPins);
  utl_IRWFloatM1DIter clampmaxItr(clampMax, pinItr);
  utl_IRWFloatM1DIter clampminItr(clampMin, pinItr);
  for ( pinItr = segPins.Begin(); !pinItr.End(); ++pinItr) {
    Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
    double const gangMultiplier(getGangMultiplier(rsrcItem));
    *clampmaxItr = ((isDps16Compa) ? clampmaxDefDps16 : clampmaxDefDps1) * gangMultiplier;
    *clampminItr = -*clampmaxItr;
  }
  prforceVSetup->Write(segPins, UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_SET_ICLAMPS_TASK, UTL_VOID, UTL_VOID, clampMax, clampMin));
  // Disconnect all channels
  prConnectSetup->Write(segPins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, VIConnectPathM1D(numSegPins, VI_DISCONNECTED), UTL_VOID, UTL_VOID));
  // Gate Off all channels
  prforceVSetup->prGateState->Write(segPins, VIGateStateM1D(numSegPins, VI_GATE_OFF_LOZ));
}

void DPS1_SW_POWER_MONITOR::SetPowerOverloadInterlock(utl_IPinML const &pins, bool const enable)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::Register &reg(hwc.getRegister());

  Cosmos::BitMask lslotMask;

  for ( Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr ) {
    unsigned int const slotId(segItr.getSlotId());
    lslotMask += slotId; 
    reg.setResource(segItr.getFirstResourceItem()); // use single rsrcItem for speed
    if ( enable ) {
      // Enable F/W Power Calculation Interlock
      reg.write(PWR_CSR, (PWR_CSR_PWR_CAL_EN_WE | ((PWR_CSR_PWR_CAL_EN_RESET << PWR_CSR_PWR_CAL_EN_OFFSET) & PWR_CSR_PWR_CAL_EN)));
    } else {
      // Disable F/W Power Calculation Interlock
      reg.write(PWR_CSR, PWR_CSR_PWR_CAL_EN_WE);
    }
  }
  std::unique_lock<std::recursive_mutex> lock(mtx());
  if ( enable ) {
    // (disallow H/W updates that might cause an overpower condition)
    slotPwrOverloadInterlockBypassMsk -= lslotMask;
  } else {
    // (allow H/W updates even if it might cause an overpower condition)
    slotPwrOverloadInterlockBypassMsk += lslotMask;
  }
  lock.unlock();
}

void DPS1_SW_POWER_MONITOR::UpdatePowerUsed(utl_IPinML const &pins, bool const powerFault)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  utl_IPinML segPins(pins);
  utl_IPinMLIter pinItr;
  uint32_t rawPowerUsed(0);
  double pwrUsed(0.0);

  if ( powerFault ) {
    // A Power Fault occurred, resync the caches to match the hardware state resulting from actions in DPS1Board::checkAndClearStatus()
    for ( pinItr = segPins.Begin(); !pinItr.End(); ++pinItr ) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      int const gangFactor(getGangMultiplier(rsrcItem));
      int const inst(pinItr->GetInstance());
      prConnectSetup->prConnectPath->SetCache(inst, VI_DISCONNECTED);
      prforceVSetup->prForceV->SetCache(inst, DPS1_FORCEV_DEF);
      prforceVSetup->prGateState->SetCache(inst, VI_GATE_OFF_LOZ);
      prforceVSetup->prClampISrc->SetCache(inst, DPS1_CLAMPI_SRC_DEF * gangFactor);
    }
  }

  if ( hwc.isSimMode() ) {
    // Recalculate & update the cached values for the Chan & Board power used values from the cached values of mirange, vforce, cisrc, connect.
    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      segPins.FilterToTesterBusRsrc(*segItr);
      double boardPwrUsedFW(0.0);
      uint64_t accum(0);
      int gangFactor(1);
      // All unused VI resources will have 0 as their chan power used value (they default to disconnected state and stay there).
      for ( pinItr = segPins.Begin(); !pinItr.End(); ++pinItr ) {
        int const inst(pinItr->GetInstance());
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        uint64_t addend(0);
        rawPowerUsed = pSwPowerMonitor->GetFWSimChanPowerUsed(inst, rsrcItem, gangFactor, addend);
        // GetFWSimChanPowerUsed() return value includes any ganged channels
        if ( (PWR_LIMIT_PWR_LIMIT != rawPowerUsed) && (1 < gangFactor) )
          rawPowerUsed /= gangFactor;
        pwrUsed = convertInt2Double(rawPowerUsed, rangeValuesPower.lsb);
        UpdateChanPowerUsed(pinItr, gangFactor, pwrUsed);
        for ( int ii(0); ii < gangFactor; ++ii ) {
          accum += addend;
        }
      }
      uint64_t const sat(accum >> 35);
      if ( 0 < sat ) {
        boardPwrUsedFW = DPS1_MAX_POWER_LIMIT;
      } else {
        accum -= (sat << 35);
        accum >>= 3;
        boardPwrUsedFW = convertInt2Double(static_cast<uint32_t>(accum), rangeValuesPower.lsb);
      }
      UpdateBoardPowerUsed(segPins.Begin(), boardPwrUsedFW);
    }
  } else {
    // Update the cached values for the Board & Chan power used values from the actual firmware calculated values.
    Core::Register &reg(hwc.getRegister());
    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      segPins.FilterToTesterBusRsrc(*segItr);
      // All unused VI resources will have 0 as their chan power used value (they default to disconnected state and stay there).
      // N.B. this code is not concerned with unmapped channels in a non-default state due to peek-poke or other outside interference.
      for ( pinItr = segPins.Begin(); !pinItr.End(); ++pinItr ) {
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        reg.setResource(rsrcItem);
        if ( pinItr == segPins.Begin() ) {
          rawPowerUsed = reg.read(PWR_CALCULATED);
          pwrUsed = convertInt2Double(rawPowerUsed, rangeValuesPower.lsb);
          UpdateBoardPowerUsed(pinItr, pwrUsed);
        }
        rawPowerUsed = reg.read(PWR_CH);
        pwrUsed = convertInt2Double(rawPowerUsed, rangeValuesPower.lsb);
        UpdateChanPowerUsed(pinItr, getGangMultiplier(rsrcItem), pwrUsed);
      }
    }
  }
}

void DPS1_SW_POWER_MONITOR::UpdateBoardPowerUsed(utl_IPinMLIter const &pinItr, double const pwrUsed)
{
  int const inst(indexerBoard->GetPinInstance(*pinItr));
  // If needed, sync the S/W board power used cache value from the provided value
  if ( !prBoardPowerUsed->IsRedundant(inst, pwrUsed) ) {
    prBoardPowerUsed->SetCache(inst, pwrUsed);
  }
}

void DPS1_SW_POWER_MONITOR::UpdateChanPowerUsed(utl_IPinMLIter const &pinItr, int const gangFactor, double const pwrUsed)
{
  int const inst(pinItr->GetInstance());
  // If needed, sync the S/W chan power used cache value(s) from the provided value
  if ( !prChanPowerUsed->IsRedundant(inst, pwrUsed) ) {
    for ( int ii(0); ii < gangFactor; ++ii )
      prChanPowerUsed->SetCache((inst+ii), pwrUsed);
  }
}

bool DPS1_SW_POWER_MONITOR::CheckValidPowerResults(utl_IPinML const &pins, DPS1_SWPM_TASK_INFO const& taskInfo)
{
  bool isPass(true);
  UTL_ErrorValueList errors;
  double const pwrLimit(DPS1_POWER_LIMIT);
  uint64_t addend(0);

#ifdef DPS1_DEBUG_POWER
  std::cout << "CheckValidPowerResults for Pins (" << *propMgr->GetCurrentPins() << "); Task = " << taskInfo.Task << std::endl;
#endif

  switch ( taskInfo.Task ) {
//  case DPS1_SWPM_TASK_DISCONNECT :
//    // nothing to validate, always valid to allow disconnection
//    break;
//  case DPS1_SWPM_TASK_CONNECT : {
//    std::unique_lock<std::recursive_mutex> lock(mtx());
//    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
//    Cosmos::BitMask const lslotPwrOverloadInterlockBypassMsk(slotPwrOverloadInterlockBypassMsk);
//    lock.unlock();
//    utl_IPinMLIter pinItr;
//    utl_IPinML segPins(pins);
//    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
//      Core::Resource const &rsrcItem(segItr.getFirstResourceItem());
//      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
//      segPins.FilterToTesterBusRsrc(*segItr);
//      pinItr = segPins.Begin();
//      double boardPwrUsed(GetBoardPowerUsed(pinItr));
//      double deltaPwr(0.0);
//#ifdef DPS1_DEBUG_POWER
//  std::cout << "-> On Entry for Slot[" << pinItr->GetBoardSlot() << "] boardPwrUsed = " << boardPwrUsed << std::endl;
//#endif
//      for ( ; !pinItr.End(); ++pinItr ) {
//        int const masterInst(pinItr->GetInstance());
//        if ( VI_DISCONNECTED == prConnectSetup->prConnectPath->GetCache(masterInst) ) {
//          double chanPwrUsed(GetChanPowerUsed(pinItr));  // this should be 0 because chan is currently disconnected
//          Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
//          int const gangFactor(getGangMultiplier(rsrcItem));
//          double const vrangeIsrcLimit((isDps16Compa || ((1 < gangFactor) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(masterInst))) ||
//                                       (DPS1_FORCEV_MAX_LI == prforceVSetup->prForceVRange->GetCache(masterInst))) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
//          double mirange(prMeasureIRange->GetCache(masterInst) / gangFactor);
//          double cisrc(prforceVSetup->promoteClampI(min(mirange, vrangeIsrcLimit), prClampISrc->GetCache(masterInst) / gangFactor));
//          double vforce((VI_GATE_ON == prGateState->GetCache(masterInst)) ? prForceV->GetCache(masterInst) : 0.0);
//#ifdef DPS1_DEBUG_POWER
//  std::cout << "->          for " << rsrcItem << std::endl;
//  std::cout << "->          starting chanPwrUsed = " << chanPwrUsed << ", GangFactor[" << gangFactor << "], Gate[" << ((VI_GATE_ON == prGateState->GetCache(masterInst)) ? 1 : 0) << "],";
//#endif
//          chanPwrUsed = convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb);
//          deltaPwr += (chanPwrUsed * gangFactor);
//#ifdef DPS1_DEBUG_POWER
//  std::cout << " vrangeIsrcLimit[" << vrangeIsrcLimit << "], mirange[" << mirange << "]"
//            << ", cisrc[" << cisrc << "], vforce[" << vforce << "], addend[" << addend << "]"
//            << ", ending chanPwrUsed = " << chanPwrUsed << ", deltaPwr = " << deltaPwr << std::endl;
//#endif
//        }
//      }
//#ifdef DPS1_DEBUG_POWER
//  std::cout << "-> On Exit for Slot[" << segItr.getSlotId() << "] boardPwrUsed+deltaPwr = " << (boardPwrUsed + deltaPwr) << ", pwrLimit = " << pwrLimit
//            << ", margin = " << (pwrLimit - (boardPwrUsed + deltaPwr)) << std::endl;
//#endif
//      // Report an error if the connections would result in an overpower condition
//      if ( 0.0 != deltaPwr ) {
//        boardPwrUsed += deltaPwr;
//        if ( pwrLimit < boardPwrUsed ) {
//          unsigned int const slotId(segItr.getSlotId());
//          if ( !lslotPwrOverloadInterlockBypassMsk[slotId] ) {
//            errors.push_back(UTL_ErrorValueInfo("Overlimit by (W)", FloatS(boardPwrUsed-pwrLimit)));
//            UTL_ReportError(UTL_ERR_INVALID_SETUP, "Connect would result in overpower condition", NO_SITES, errors, __FILE__, __LINE__);
//            isPass = false;
//            break;
//          }
//        }
//      }
//    }
//    break;
//  }
  case DPS1_SWPM_TASK_GATE : {
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    Cosmos::BitMask const lslotPwrOverloadInterlockBypassMsk(slotPwrOverloadInterlockBypassMsk);
    lock.unlock();
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter gsItr(taskInfo.GateState, pinItr);
    utl_IPinML segPins(pins);
    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      Core::Resource const &rsrcItem(segItr.getFirstResourceItem());
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      double boardPwrUsed(GetBoardPowerUsed(pinItr));
      double deltaPwr(0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Entry for Slot[" << pinItr->GetBoardSlot() << "] boardPwrUsed = " << boardPwrUsed << std::endl;
#endif
      for ( ; !pinItr.End(); ++pinItr ) {
        int const masterInst(pinItr->GetInstance());
        if ( /*(VI_DISCONNECTED != prConnectSetup->prConnectPath->GetCache(masterInst)) && */ (*gsItr != prGateState->GetCache(masterInst)) ) {
          double chanPwrUsed(GetChanPowerUsed(pinItr));
          Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
          int const gangFactor(getGangMultiplier(rsrcItem));
          double const vrangeIsrcLimit((isDps16Compa || ((1 < gangFactor) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(masterInst))) ||
                                       (DPS1_FORCEV_MAX_LI == prforceVSetup->prForceVRange->GetCache(masterInst))) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
          double mirange(prMeasureIRange->GetCache(masterInst) / gangFactor);
          double cisrc(prforceVSetup->promoteClampI(min(mirange, vrangeIsrcLimit), prClampISrc->GetCache(masterInst) / gangFactor));
          double vforce((VI_GATE_ON == *gsItr) ? prForceV->GetCache(masterInst) : 0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "->          for " << rsrcItem << std::endl;
  std::cout << "->          starting chanPwrUsed = " << chanPwrUsed << ", GangFactor[" << gangFactor << "], Gate[" << ((VI_GATE_ON == *gsItr) ? 1 : 0) << "],";
#endif
          double pwrUsed(convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb));
          deltaPwr += ((pwrUsed - chanPwrUsed) * gangFactor);
#ifdef DPS1_DEBUG_POWER
  std::cout << " vrangeIsrcLimit[" << vrangeIsrcLimit << "], mirange[" << mirange << "]"
            << ", cisrc[" << cisrc << "], vforce[" << vforce << "], addend[" << addend << "]"
            << ", ending chanPwrUsed = " << pwrUsed << ", deltaPwr = " << deltaPwr << std::endl;
#endif
        }
      }
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Exit for Slot[" << segItr.getSlotId() << "] boardPwrUsed+deltaPwr = " << (boardPwrUsed + deltaPwr) << ", pwrLimit = " << pwrLimit
            << ", margin = " << (pwrLimit - (boardPwrUsed + deltaPwr)) << std::endl;
#endif
      // Report an error if the gate state changes would result in an overpower condition
      if ( 0.0 != deltaPwr ) {
        boardPwrUsed += deltaPwr;
        if ( pwrLimit < boardPwrUsed ) {
          unsigned int const slotId(segItr.getSlotId());
          if ( !lslotPwrOverloadInterlockBypassMsk[slotId] ) {
            errors.push_back(UTL_ErrorValueInfo("Overlimit by (W)", FloatS(boardPwrUsed-pwrLimit)));
            UTL_ReportError(UTL_ERR_INVALID_SETUP, "Gate would result in overpower condition", NO_SITES, errors, __FILE__, __LINE__);
            isPass = false;
            break;
          }
        }
      }
    }
    break;
  }
  case DPS1_SWPM_TASK_FV : { // Force V
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    Cosmos::BitMask const lslotPwrOverloadInterlockBypassMsk(slotPwrOverloadInterlockBypassMsk);
    lock.unlock();
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter fvItr(taskInfo.VForce, pinItr);
    utl_IRFloatM1DIter frItr(taskInfo.VRange, pinItr);
    utl_IPinML segPins(pins);
    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      Core::Resource const &rsrcItem(segItr.getFirstResourceItem());
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      double boardPwrUsed(GetBoardPowerUsed(pinItr));
      double deltaPwr(0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Entry for Slot[" << pinItr->GetBoardSlot() << "] boardPwrUsed = " << boardPwrUsed << std::endl;
#endif
      for ( ; !pinItr.End(); ++pinItr ) {
        int const masterInst(pinItr->GetInstance());
        if ( /*(VI_DISCONNECTED != prConnectSetup->prConnectPath->GetCache(masterInst)) && */ ((*frItr != prforceVSetup->prForceVRange->GetCache(masterInst)) ||
             ((VI_GATE_ON == prGateState->GetCache(masterInst)) && (*fvItr != prForceV->GetCache(masterInst)))) ) {
          double chanPwrUsed(GetChanPowerUsed(pinItr));
          Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
          int const gangFactor(getGangMultiplier(rsrcItem));
          double const vrangeIsrcLimit((isDps16Compa || ((1 < gangFactor) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(masterInst))) ||
                                       (DPS1_FORCEV_MAX_LI == *frItr)) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
          double mirange(prMeasureIRange->GetCache(masterInst) / gangFactor);
          double cisrc(prforceVSetup->promoteClampI(min(mirange, vrangeIsrcLimit), prClampISrc->GetCache(masterInst) / gangFactor));
          double vforce((VI_GATE_ON == prGateState->GetCache(masterInst)) ? *fvItr : 0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "->          for " << rsrcItem << std::endl;
  std::cout << "->          starting chanPwrUsed = " << chanPwrUsed << ", GangFactor[" << gangFactor << "], Gate[" << ((VI_GATE_ON == prGateState->GetCache(masterInst)) ? 1 : 0) << "],";
#endif
          double pwrUsed(convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb));
          deltaPwr += ((pwrUsed - chanPwrUsed) * gangFactor);
#ifdef DPS1_DEBUG_POWER
  std::cout << " vrangeIsrcLimit[" << vrangeIsrcLimit << "], mirange[" << mirange << "]"
            << ", cisrc[" << cisrc << "], vforce[" << vforce << "], addend[" << addend << "]"
            << ", ending chanPwrUsed = " << pwrUsed << ", deltaPwr = " << deltaPwr << std::endl;
#endif
        }
      }
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Exit for Slot[" << segItr.getSlotId() << "] boardPwrUsed+deltaPwr = " << (boardPwrUsed + deltaPwr) << ", pwrLimit = " << pwrLimit
            << ", margin = " << (pwrLimit - (boardPwrUsed + deltaPwr)) << std::endl;
#endif
      // Report an error if the voltage changes would result in an overpower condition
      if ( 0.0 != deltaPwr ) {
        boardPwrUsed += deltaPwr;
        if ( pwrLimit < boardPwrUsed ) {
          unsigned int const slotId(segItr.getSlotId());
          if ( !lslotPwrOverloadInterlockBypassMsk[slotId] ) {
            errors.push_back(UTL_ErrorValueInfo("Overlimit by (W)", FloatS(boardPwrUsed-pwrLimit)));
            UTL_ReportError(UTL_ERR_INVALID_SETUP, "Force voltage would result in overpower condition", NO_SITES, errors, __FILE__, __LINE__);
            isPass = false;
            break;
          }
        }
      }
    }
    break;
  }
  case DPS1_SWPM_TASK_FV_ISRC : { // Force V and ClampImax
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    Cosmos::BitMask const lslotPwrOverloadInterlockBypassMsk(slotPwrOverloadInterlockBypassMsk);
    lock.unlock();
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter fvItr(taskInfo.VForce, pinItr);
    utl_IRFloatM1DIter frItr(taskInfo.VRange, pinItr);
    utl_IRFloatM1DIter icItr(taskInfo.ClampImax, pinItr);
    utl_IPinML segPins(pins);
    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      Core::Resource const &rsrcItem(segItr.getFirstResourceItem());
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      double boardPwrUsed(GetBoardPowerUsed(pinItr));
      double deltaPwr(0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Entry for Slot[" << pinItr->GetBoardSlot() << "] boardPwrUsed = " << boardPwrUsed << std::endl;
#endif
      for ( ; !pinItr.End(); ++pinItr ) {
        int const masterInst(pinItr->GetInstance());
        if ( /*(VI_DISCONNECTED != prConnectSetup->prConnectPath->GetCache(masterInst)) && */ ((*frItr != prforceVSetup->prForceVRange->GetCache(masterInst)) ||
             ((VI_GATE_ON == prGateState->GetCache(masterInst)) && (*fvItr != prForceV->GetCache(masterInst))) ||
             (*icItr != prClampISrc->GetCache(masterInst))) ) {
          double chanPwrUsed(GetChanPowerUsed(pinItr));
          Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
          int const gangFactor(getGangMultiplier(rsrcItem));
          double const vrangeIsrcLimit((isDps16Compa || ((1 < gangFactor) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(masterInst))) ||
                                       (DPS1_FORCEV_MAX_LI == *frItr)) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
          double mirange(prMeasureIRange->GetCache(masterInst) / gangFactor);
          double cisrc(prforceVSetup->promoteClampI(min(mirange, vrangeIsrcLimit), *icItr / gangFactor));
          double vforce((VI_GATE_ON == prGateState->GetCache(masterInst)) ? *fvItr : 0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "->          for " << rsrcItem << std::endl;
  std::cout << "->          starting chanPwrUsed = " << chanPwrUsed << ", GangFactor[" << gangFactor << "], Gate[" << ((VI_GATE_ON == prGateState->GetCache(masterInst)) ? 1 : 0) << "],";
#endif
          double pwrUsed(convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb));
          deltaPwr += ((pwrUsed - chanPwrUsed) * gangFactor);
#ifdef DPS1_DEBUG_POWER
  std::cout << " vrangeIsrcLimit[" << vrangeIsrcLimit << "], mirange[" << mirange << "]"
            << ", cisrc[" << cisrc << "], vforce[" << vforce << "], addend[" << addend << "]"
            << ", ending chanPwrUsed = " << pwrUsed << ", deltaPwr = " << deltaPwr << std::endl;
#endif
        }
      }
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Exit for Slot[" << segItr.getSlotId() << "] boardPwrUsed+deltaPwr = " << (boardPwrUsed + deltaPwr) << ", pwrLimit = " << pwrLimit
            << ", margin = " << (pwrLimit - (boardPwrUsed + deltaPwr)) << std::endl;
#endif
      // Report an error if the voltage and current clamp changes would result in an overpower condition
      if ( 0.0 != deltaPwr ) {
        boardPwrUsed += deltaPwr;
        if ( pwrLimit < boardPwrUsed ) {
          unsigned int const slotId(segItr.getSlotId());
          if ( !lslotPwrOverloadInterlockBypassMsk[slotId] ) {
            errors.push_back(UTL_ErrorValueInfo("Overlimit by (W)", FloatS(boardPwrUsed-pwrLimit)));
            UTL_ReportError(UTL_ERR_INVALID_SETUP, "Force would result in overpower condition", NO_SITES, errors, __FILE__, __LINE__);
            isPass = false;
            break;
          }
        }
      }
    }
    break;
  }
  case DPS1_SWPM_TASK_ISRC : { // ClampImax
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    Cosmos::BitMask const lslotPwrOverloadInterlockBypassMsk(slotPwrOverloadInterlockBypassMsk);
    lock.unlock();
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter icItr(taskInfo.ClampImax, pinItr);
    utl_IPinML segPins(pins);
    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      Core::Resource const &rsrcItem(segItr.getFirstResourceItem());
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      double boardPwrUsed(GetBoardPowerUsed(pinItr));
      double deltaPwr(0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Entry for Slot[" << pinItr->GetBoardSlot() << "] boardPwrUsed = " << boardPwrUsed << std::endl;
#endif
      for ( ; !pinItr.End(); ++pinItr ) {
        int const masterInst(pinItr->GetInstance());
        if ( /*(VI_DISCONNECTED != prConnectSetup->prConnectPath->GetCache(masterInst)) && */ (*icItr != prClampISrc->GetCache(masterInst)) ) {
          double chanPwrUsed(GetChanPowerUsed(pinItr));
          Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
          int const gangFactor(getGangMultiplier(rsrcItem));
          double const vrangeIsrcLimit((isDps16Compa || ((1 < gangFactor) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(masterInst))) ||
                                       (DPS1_FORCEV_MAX_LI == prforceVSetup->prForceVRange->GetCache(masterInst))) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
          double mirange(prMeasureIRange->GetCache(masterInst) / gangFactor);
          double cisrc(prforceVSetup->promoteClampI(min(mirange, vrangeIsrcLimit), *icItr / gangFactor));
          double vforce((VI_GATE_ON == prGateState->GetCache(masterInst)) ? prForceV->GetCache(masterInst) : 0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "->          for " << rsrcItem << std::endl;
  std::cout << "->          starting chanPwrUsed = " << chanPwrUsed << ", GangFactor[" << gangFactor << "], Gate[" << ((VI_GATE_ON == prGateState->GetCache(masterInst)) ? 1 : 0) << "],";
#endif
          double pwrUsed(convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb));
          deltaPwr += ((pwrUsed - chanPwrUsed) * gangFactor);
#ifdef DPS1_DEBUG_POWER
  std::cout << " vrangeIsrcLimit[" << vrangeIsrcLimit << "], mirange[" << mirange << "]"
            << ", cisrc[" << cisrc << "], vforce[" << vforce << "], addend[" << addend << "]"
            << ", ending chanPwrUsed = " << pwrUsed << ", deltaPwr = " << deltaPwr << std::endl;
#endif
        }
      }
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Exit for Slot[" << segItr.getSlotId() << "] boardPwrUsed+deltaPwr = " << (boardPwrUsed + deltaPwr) << ", pwrLimit = " << pwrLimit
            << ", margin = " << (pwrLimit - (boardPwrUsed + deltaPwr)) << std::endl;
#endif
      // Report an error if the current clamp changes would result in an overpower condition
      if ( 0.0 != deltaPwr ) {
        boardPwrUsed += deltaPwr;
        if ( pwrLimit < boardPwrUsed ) {
          unsigned int const slotId(segItr.getSlotId());
          if ( !lslotPwrOverloadInterlockBypassMsk[slotId] ) {
            errors.push_back(UTL_ErrorValueInfo("Overlimit by (W)", FloatS(boardPwrUsed-pwrLimit)));
            UTL_ReportError(UTL_ERR_INVALID_SETUP, "Current clamp would result in overpower condition", NO_SITES, errors, __FILE__, __LINE__);
            isPass = false;
            break;
          }
        }
      }
    }
    break;
  }
  case DPS1_SWPM_TASK_MIRANGE : {
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource const lrsrcDps16Compa(rsrcDps16Compa);
    Cosmos::BitMask const lslotPwrOverloadInterlockBypassMsk(slotPwrOverloadInterlockBypassMsk);
    lock.unlock();
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter mirItr(taskInfo.MIRange, pinItr);
    utl_IPinML segPins(pins);
    for ( Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
      Core::Resource const &rsrcItem(segItr.getFirstResourceItem());
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      double boardPwrUsed(GetBoardPowerUsed(pinItr));
      double deltaPwr(0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Entry for Slot[" << pinItr->GetBoardSlot() << "] boardPwrUsed = " << boardPwrUsed << std::endl;
#endif
      for ( ; !pinItr.End(); ++pinItr ) {
        int const masterInst(pinItr->GetInstance());
        if ( /*(VI_DISCONNECTED != prConnectSetup->prConnectPath->GetCache(masterInst)) && */ (*mirItr != prMeasureIRange->GetCache(masterInst)) ) {
          double chanPwrUsed(GetChanPowerUsed(pinItr));
          Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
          int const gangFactor(getGangMultiplier(rsrcItem));
          double const vrangeIsrcLimit((isDps16Compa || ((1 < gangFactor) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(masterInst))) ||
                                       (DPS1_FORCEV_MAX_LI == prforceVSetup->prForceVRange->GetCache(masterInst))) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
          double mirange(*mirItr / gangFactor);
          double cisrc(prforceVSetup->promoteClampI(min(mirange, vrangeIsrcLimit), prClampISrc->GetCache(masterInst) / gangFactor));
          double vforce((VI_GATE_ON == prGateState->GetCache(masterInst)) ? prForceV->GetCache(masterInst) : 0.0);
#ifdef DPS1_DEBUG_POWER
  std::cout << "->          for " << rsrcItem << std::endl;
  std::cout << "->          starting chanPwrUsed = " << chanPwrUsed << ", GangFactor[" << gangFactor << "], Gate[" << ((VI_GATE_ON == prGateState->GetCache(masterInst)) ? 1 : 0) << "],";
#endif
          double pwrUsed(convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb));
          deltaPwr += ((pwrUsed - chanPwrUsed) * gangFactor);
#ifdef DPS1_DEBUG_POWER
  std::cout << " vrangeIsrcLimit[" << vrangeIsrcLimit << "], mirange[" << mirange << "]"
            << ", cisrc[" << cisrc << "], vforce[" << vforce << "], addend[" << addend << "]"
            << ", ending chanPwrUsed = " << pwrUsed << ", deltaPwr = " << deltaPwr << std::endl;
#endif
        }
      }
#ifdef DPS1_DEBUG_POWER
  std::cout << "-> On Exit for Slot[" << segItr.getSlotId() << "] boardPwrUsed+deltaPwr = " << (boardPwrUsed + deltaPwr) << ", pwrLimit = " << pwrLimit
            << ", margin = " << (pwrLimit - (boardPwrUsed + deltaPwr)) << std::endl;
#endif
      // Report an error if the measure irange changes would result in an overpower condition
      if ( 0.0 != deltaPwr ) {
        boardPwrUsed += deltaPwr;
        if ( pwrLimit < boardPwrUsed ) {
          unsigned int const slotId(segItr.getSlotId());
          if ( !lslotPwrOverloadInterlockBypassMsk[slotId] ) {
            errors.push_back(UTL_ErrorValueInfo("Overlimit by (W)", FloatS(boardPwrUsed-pwrLimit)));
            UTL_ReportError(UTL_ERR_INVALID_SETUP, "Measure IRange would result in overpower condition", NO_SITES, errors, __FILE__, __LINE__);
            isPass = false;
            break;
          }
        }
      }
    }
    break;
  }
  default :
    // report an error about the invalid parameter
    errors.push_back(UTL_ErrorValueInfo("Task", IntS(taskInfo.Task)));
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DPS1_SW_POWER_MONITOR::CheckValidPowerResults - Unsupported Task", NO_SITES, errors, __FILE__, __LINE__);
    isPass = false;
  }
  return(isPass);
}

void DPS1_SW_POWER_MONITOR::UpdatePowerUsed(Core::Resource const &rsrcGanged, DPS1_SWPM_TASK_INFO const& taskInfo)
{
#ifdef DPS1_DEBUG_POWER
  std::cout << "UpdatePowerUsed for resources (" << rsrcGanged << "); Task = " << taskInfo.Task << std::endl;
#endif
  // Ignore slave chans - their cache information for GateState, Isrc, MIRange & Vforce is not trustworthy

  uint64_t addend(0);

  switch ( taskInfo.Task ) {
  case DPS1_SWPM_TASK_DISCONNECT :
    std::cout<<"ERROR! => DPS1_SW_POWER_MONITOR::UpdatePowerUsed called with unsupported task = DPS1_SWPM_TASK_DISCONNECT"<<std::endl;
    break;
  case DPS1_SWPM_TASK_CONNECT : {
    std::cout<<"ERROR! => DPS1_SW_POWER_MONITOR::UpdatePowerUsed called with unsupported task = DPS1_SWPM_TASK_CONNECT"<<std::endl;
//    // The rsrcs are all from the same segment and are known to be changing to the state indicated by the Task
//    Core::ResourceItem const &rsrcItem(rsrcGanged.getFirstResourceItem());
//    std::unique_lock<std::recursive_mutex> lock(mtx());
//    bool const isDps16Compa(rsrcDps16Compa.hasIntersect(rsrcItem));
//    lock.unlock();
//    int seg_inst(indexerBoard->GetPinInstance(utl_PinSRec::Lookup(rsrcItem)));
//    double boardPwrUsed(prBoardPowerUsed->GetCache(seg_inst));
//#ifdef DPS1_DEBUG_POWER
//    //if ( boardPwrUsed < 0 )
//      std::cout << "=> Enter(boardPwrUsed = " << boardPwrUsed << ")" << std::endl;
//#endif
//    double deltaPwr(0.0);
//    for ( Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ) {
//      Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
//#ifdef DPS1_DEBUG_POWER
//      std::cout << ((DPS1_SWPM_TASK_DISCONNECT == taskInfo.Task) ? "  Disconnect" : "  Connect") << " resource (" << rsrcItem << ")" << std::endl;
//#endif
//      int const gangFactor(getGangMultiplier(rsrcItem));
//      int const inst(indexerDef.GetPinInstance(utl_PinSRec::Lookup(rsrcItem)));
//      double chanPwrUsed(prChanPowerUsed->GetCache(inst));
//      double pwrUsed(0.0);
//      if ( DPS1_SWPM_TASK_DISCONNECT == taskInfo.Task ) {
//        deltaPwr -= (chanPwrUsed * gangFactor);
//      } else {
//        double const vrangeIsrcLimit((isDps16Compa || ((1 < gangFactor) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(inst))) ||
//                                     (DPS1_FORCEV_MAX_LI == prforceVSetup->prForceVRange->GetCache(inst))) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
//        double mirange(prMeasureIRange->GetCache(inst) / gangFactor);
//        double cisrc(prforceVSetup->promoteClampI(min(mirange, vrangeIsrcLimit), prClampISrc->GetCache(inst) / gangFactor));
//        double vforce((VI_GATE_ON == prGateState->GetCache(inst)) ? prForceV->GetCache(inst) : 0.0);
//        pwrUsed = convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb);
//        deltaPwr += (pwrUsed * gangFactor);
//      }
//      for ( int i(0); i < gangFactor; ++i ) {
//        prChanPowerUsed->SetCache((inst + i), pwrUsed);
//        ++rItr;
//      }
//    }
//#ifdef DPS1_DEBUG_POWER
//    //if ( (boardPwrUsed + deltaPwr) < 0 )
//      std::cout << "=> Exit(boardpwrUsed = " << (boardPwrUsed+deltaPwr) << ")" << std::endl;
//#endif
//    boardPwrUsed += deltaPwr;
//    prBoardPowerUsed->SetCache(seg_inst, boardPwrUsed);
    break;
  }
  case DPS1_SWPM_TASK_GATE : {
    std::cout<<"ERROR! => DPS1_SW_POWER_MONITOR::UpdatePowerUsed called with unsupported task = DPS1_SWPM_TASK_GATE"<<std::endl;
    break;
  }
  case DPS1_SWPM_TASK_FV : { // Force V
    Core::ResourceItem const &rsrcItem(rsrcGanged.getFirstResourceItem());
    std::unique_lock<std::recursive_mutex> lock(mtx());
    bool const isDps16Compa(rsrcDps16Compa.hasIntersect(rsrcItem));
    lock.unlock();
    int seg_inst(indexerBoard->GetPinInstance(utl_PinSRec::Lookup(rsrcItem)));
    double boardPwrUsed(prBoardPowerUsed->GetCache(seg_inst));
#ifdef DPS1_DEBUG_POWER
    //if ( boardPwrUsed < 0 )
      std::cout << "=> Enter(boardPwrUsed = " << boardPwrUsed << ")" << std::endl;
#endif
    double deltaPwr(0.0);
    for ( Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ) {
      Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
      int const gangFactor(getGangMultiplier(rsrcItem));
      int const inst(indexerDef.GetPinInstance(utl_PinSRec::Lookup(rsrcItem)));
//      if ( VI_DISCONNECTED == prConnectSetup->prConnectPath->GetCache(inst) ) {
//        for ( int i(0); i < gangFactor; ++i ) {
//          ++rItr;  // skip over slaves
//        }
//        continue;
//      }
#ifdef DPS1_DEBUG_POWER
      std::cout << "  FV[" << taskInfo.voltage << "] FVRange[" << taskInfo.fvrange << "] resource (" << rsrcItem << ")" << std::endl;
#endif
      double const vrangeIsrcLimit((isDps16Compa || ((1 < gangFactor) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(inst))) ||
                                   (DPS1_FORCEV_MAX_LI == taskInfo.fvrange)) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
      double chanPwrUsed(prChanPowerUsed->GetCache(inst));
      double mirange(prMeasureIRange->GetCache(inst) / gangFactor);
      double cisrc(prforceVSetup->promoteClampI(min(mirange, vrangeIsrcLimit), prClampISrc->GetCache(inst) / gangFactor));
      double vforce(taskInfo.voltage);
      double pwrUsed(convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb));
      deltaPwr += ((pwrUsed - chanPwrUsed) * gangFactor);
      for ( int i(0); i < gangFactor; ++i ) {
        prChanPowerUsed->SetCache((inst + i), pwrUsed);
        ++rItr;
      }
    }
    if ( 0.0 != deltaPwr ) {
#ifdef DPS1_DEBUG_POWER
      //if ( (boardPwrUsed + deltaPwr) < 0 )
        std::cout << "=> Exit(boardpwrUsed = " << (boardPwrUsed+deltaPwr) << ")" << std::endl;
#endif
      boardPwrUsed += deltaPwr;
      prBoardPowerUsed->SetCache(seg_inst, boardPwrUsed);
    }
    break;
  }
  case DPS1_SWPM_TASK_FV_ISRC : { // Force V, ClampImax & MIRange provided by caller
    Core::ResourceItem const &frsrcItem(rsrcGanged.getFirstResourceItem());
    int const gangFactor(getGangMultiplier(frsrcItem));  // all resources in this invocation have the same gangFactor
    int seg_inst(indexerBoard->GetPinInstance(utl_PinSRec::Lookup(frsrcItem)));
    double boardPwrUsed(prBoardPowerUsed->GetCache(seg_inst));
#ifdef DPS1_DEBUG_POWER
    //if ( boardPwrUsed < 0 )
      std::cout << "=> Enter(boardPwrUsed = " << boardPwrUsed << ")" << std::endl;
#endif
    double deltaPwr(0.0);
    for ( Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ) {
      Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
      int const inst(indexerDef.GetPinInstance(utl_PinSRec::Lookup(rsrcItem)));
//      if ( VI_DISCONNECTED == prConnectSetup->prConnectPath->GetCache(inst) ) {
//        for ( int i(0); i < gangFactor; ++i ) {
//          ++rItr;  // skip over slaves
//        }
//        continue;
//      }
#ifdef DPS1_DEBUG_POWER
      std::cout << "  FV[" << taskInfo.voltage << "] Isrc[" << taskInfo.cisrc << "] MIrange[" << taskInfo.mirange << "] resource (" << rsrcItem << ")" << std::endl;
#endif
      double chanPwrUsed(prChanPowerUsed->GetCache(inst));
      double mirange(taskInfo.mirange);
      double cisrc(taskInfo.cisrc);
      double vforce(taskInfo.voltage);
      double pwrUsed(convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb));
      deltaPwr += ((pwrUsed - chanPwrUsed) * gangFactor);
      for ( int i(0); i < gangFactor; ++i ) {
        prChanPowerUsed->SetCache((inst + i), pwrUsed);
        ++rItr;
      }
    }
    if ( 0.0 != deltaPwr ) {
#ifdef DPS1_DEBUG_POWER
      //if ( (boardPwrUsed + deltaPwr) < 0 )
        std::cout << "=> Exit(boardpwrUsed = " << (boardPwrUsed+deltaPwr) << ")" << std::endl;
#endif
      boardPwrUsed += deltaPwr;
      prBoardPowerUsed->SetCache(seg_inst, boardPwrUsed);
    }
    break;
  }
  case DPS1_SWPM_TASK_ISRC : { // ClampImax & MIRange provided by caller
    Core::ResourceItem const &frsrcItem(rsrcGanged.getFirstResourceItem());
    int const gangFactor(getGangMultiplier(frsrcItem));  // all resources in this invocation have the same gangFactor
    int seg_inst(indexerBoard->GetPinInstance(utl_PinSRec::Lookup(frsrcItem)));
    double boardPwrUsed(prBoardPowerUsed->GetCache(seg_inst));
#ifdef DPS1_DEBUG_POWER
    //if ( boardPwrUsed < 0 )
      std::cout << "=> Enter(boardPwrUsed = " << boardPwrUsed << ")" << std::endl;
#endif
    double deltaPwr(0.0);
    for ( Core::RsrcItemIter rItr(rsrcGanged); !rItr.atEnd(); ) {
      Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
      int const inst(indexerDef.GetPinInstance(utl_PinSRec::Lookup(rsrcItem)));
//      if ( VI_DISCONNECTED == prConnectSetup->prConnectPath->GetCache(inst) ) {
//        for ( int i(0); i < gangFactor; ++i ) {
//          ++rItr;  // skip over slaves
//        }
//        continue;
//      }
#ifdef DPS1_DEBUG_POWER
      std::cout << "  Isrc[" << taskInfo.cisrc << "] MIrange[" << taskInfo.mirange << "] resource (" << rsrcItem << ")" << std::endl;
#endif
      double chanPwrUsed(prChanPowerUsed->GetCache(inst));
      double mirange(taskInfo.mirange);
      double cisrc(taskInfo.cisrc);
      double vforce((VI_GATE_ON == prGateState->GetCache(inst)) ? prForceV->GetCache(inst) : 0.0);
      double pwrUsed(convertInt2Double(CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend), rangeValuesPower.lsb));
      deltaPwr += ((pwrUsed - chanPwrUsed) * gangFactor);
      for ( int i(0); i < gangFactor; ++i ) {
        prChanPowerUsed->SetCache((inst + i), pwrUsed);
        ++rItr;
      }
    }
    if ( 0.0 != deltaPwr ) {
#ifdef DPS1_DEBUG_POWER
      //if ( (boardPwrUsed + deltaPwr) < 0 )
        std::cout << "=> Exit(boardpwrUsed = " << (boardPwrUsed+deltaPwr) << ")" << std::endl;
#endif
      boardPwrUsed += deltaPwr;
      prBoardPowerUsed->SetCache(seg_inst, boardPwrUsed);
    }
    break;
  }
  case DPS1_SWPM_TASK_MIRANGE : {
    std::cout<<"ERROR! => DPS1_SW_POWER_MONITOR::UpdatePowerUsed called with unsupported task = DPS1_SWPM_TASK_MIRANGE"<<std::endl;
    break;
  }
  default :
    // validate guarantees never here
    if ( DEBUG_FLAG ) std::cout<<"DPS1_SW_POWER_MONITOR::UpdatePowerUsed called with unsupported task = "<<taskInfo.Task<<std::endl;
    break;
  }
}

double DPS1_SW_POWER_MONITOR::GetBoardPowerUsed(utl_IPinMLIter const &pinItr)
{
  return(prBoardPowerUsed->GetCache(indexerBoard->GetPinInstance(*pinItr)));
}

double DPS1_SW_POWER_MONITOR::GetChanPowerUsed(utl_IPinMLIter const &pinItr)
{
  return(prChanPowerUsed->GetCache(pinItr->GetInstance()));
}

uint32_t DPS1_SW_POWER_MONITOR::CalcFWSimChanPowerUsed(double const mirange, double const cisrc, double const vforce, uint64_t& addend)
{
#ifdef DPS1_DEBUG
  // PTE disable this check after all calling code has been verified
  if ( (mirange < 0.0) || (rangeValuesMI[DPS1::RANGEI_8A].dval < mirange) ) // only for protection, should never be here
    COSMOS_THROW(Cosmos::RuntimeError, "Invalid mirange", "DPS1_SW_POWER_MONITOR::CalcFWSimChanPowerUsed()");
  if ((cisrc < DPS1_CLAMPI_SRC_MIN_HW) || (rangeValuesCI.dval < cisrc)) // only for protection, should never be here
    COSMOS_THROW(Cosmos::RuntimeError, "Invalid cisrc", "DPS1_SW_POWER_MONITOR::CalcFWSimChanPowerUsed()");
#endif
  uint32_t chanPwrUsed(0);  // the equivalent of the firmware register PWR_CH content

  // convert mirange to Rp (PRES_Xxx) register value for FW algorithm
  uint32_t const Rp((mirange < rangeValuesMI[DPS1::RANGEI_2A].dval) ? DPS1_PRES_LT2A_VAL_RESET :
                    (mirange < rangeValuesMI[DPS1::RANGEI_8A].dval) ? DPS1_PRES_2A_VAL_RESET : DPS1_PRES_8A_VAL_RESET);

  // convert cisrc to register value for FW algorithm
  uint32_t const Ic(convertDouble2Int(cisrc, rangeValuesCI.lsb));
  uint32_t const Iq(convertDouble2Int(DPS1_IQ, rangeValuesCI.lsb));

  // convert vforce to register value for FW algorithm
  // Note there is an occasional difference of 1 LSB in this vforce conversion w.r.t. the actual FW calculation
  // because we are not caring about the actual range associated with the vforce value.
  uint32_t const Vref(convertDouble2Int(vforce, rangeValuesFV[DPS1::RANGEFV_6V].lsb));

  // Execute the equivalent of the firmware algorithm
  uint32_t const Voh(DPS1_VOH_VAL_RESET << 13);
  uint64_t const mul1(Rp * Ic);
  uint64_t const add1(mul1 + Voh);
  uint64_t const add1s(add1 >> 14);
  uint64_t const carry((add1 >> 13) & 0x1);
  uint64_t const add2(add1s + (Vref >> 1) + carry);
  uint64_t const mul2(add2 * (Ic + Iq));
  addend = mul2;  // pass back the partial value to be accumulated in case board power is being calculated
  uint64_t const sat(mul2 >> 35);
  if ( 0 < sat ) {
    chanPwrUsed = PWR_LIMIT_PWR_LIMIT;
  } else {
    uint64_t tmp(mul2 - (sat << 35));
    tmp >>= 3;
    chanPwrUsed = static_cast<uint32_t>(tmp);
  }
  return(chanPwrUsed);
}

uint32_t DPS1_SW_POWER_MONITOR::GetFWSimChanPowerUsed(int const masterInst, Core::ResourceItem const &rsrcItem, int& gangFactor, uint64_t& addend)
{
  uint32_t chanPwrUsed(0);
  gangFactor = getGangMultiplier(rsrcItem);
//  if ( VI_DISCONNECTED != prConnectSetup->prConnectPath->GetCache(masterInst) ) {
    std::unique_lock<std::recursive_mutex> lock(mtx());
    bool const isDps16Compa(rsrcDps16Compa.hasIntersect(rsrcItem));
    lock.unlock();
    double const vrangeIsrcLimit((isDps16Compa || ((1 < gangFactor) && (DPS16_CLAMPI_SRC_MAX == prforceVSetup->prGangIfactor->GetCache(masterInst))) ||
                                 (DPS1_FORCEV_MAX_LI == prforceVSetup->prForceVRange->GetCache(masterInst))) ? DPS16_CLAMPI_SRC_MAX : DPS1_CLAMPI_SRC_MAX);
    double const mirange(prMeasureIRange->GetCache(masterInst) / gangFactor);
    double const cisrc(prforceVSetup->promoteClampI(min(mirange, vrangeIsrcLimit), prClampISrc->GetCache(masterInst) / gangFactor));
    double const vforce((VI_GATE_ON == prGateState->GetCache(masterInst)) ? prForceV->GetCache(masterInst) : 0.0);
    chanPwrUsed = CalcFWSimChanPowerUsed(mirange, cisrc, vforce, addend);
    if ( PWR_LIMIT_PWR_LIMIT != chanPwrUsed )
      chanPwrUsed *= gangFactor;
//  }
  return(chanPwrUsed);
}

#if 0
double DPS1_SW_POWER_MONITOR::getPres(double mirangeUnganged) const
{
#ifdef DPS1_DEBUG
  // PTE disable this check after all calling code has been verified
  if ( (mirangeUnganged < 0.0) || (rangeValuesMI[DPS1::RANGEI_8A].dval < mirangeUnganged) ) // only for protection, should never be here
    COSMOS_THROW(Cosmos::RuntimeError, "Invalid mirangeUnganged", "DPS1_SW_POWER_MONITOR::getPres(mirangeUnganged)");
#endif
  return((mirangeUnganged < rangeValuesMI[DPS1::RANGEI_2A].dval) ? DPS1_PRES_LT2A :
         (mirangeUnganged < rangeValuesMI[DPS1::RANGEI_8A].dval) ? DPS1_PRES_2A : DPS1_PRES_8A);

}
#endif

void DPS1_PR_OVERPOWER_SETUP_DIAG::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_VI_OVERPOWER_SETUP_STRUCT const &val(static_cast<UTL_VI_OVERPOWER_SETUP_STRUCT const &>(value));

  switch ( val.Task ) {
  case UTL_VI_OVERPOWER_INTERLOCK_TASK :
    pSwPowerMonitor->SetPowerOverloadInterlock(pins, val.Enable);
    break;
  default :
    if ( DEBUG_FLAG ) std::cout<<"VI_PR_OVERPOWER_SETUP_DIAG Write called for DPS1 with unsupported task = "<<val.Task<<std::endl;
    break;
  }
}

void DPS1_PR_READ_POWER::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT& value)
{
  UTL_VI_READ_POWER_STRUCT const &val(static_cast<UTL_VI_READ_POWER_STRUCT const &>(value));

  if ( (UTL_VI_READ_POWER_BOARD_INFO_TASK != val.Task) && (UTL_VI_READ_POWER_CHAN_INFO_TASK != val.Task) ) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Unsupported Task for DPS1", UTL_VOID, NO_SITES,
        "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return;
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::Register &reg(hwc.getRegister());
  utl_IPinMLIter pinItr;

  if (UTL_VI_READ_POWER_BOARD_INFO_TASK == val.Task) {
    utl_IPinML segPins(pins);
    for ( Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr ) {
      reg.setResource(segItr.getFirstResourceItem()); // use single rsrcItem for speed
      unsigned const rawPowerUsed(reg.read(PWR_CALCULATED));
      double pwrUsed(convertInt2Double(rawPowerUsed, rangeValuesPower.lsb));
      unsigned const rawPowerLimit(reg.read(PWR_LIMIT));
      double pwrLimit(convertInt2Double(rawPowerLimit, rangeValuesPower.lsb));
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();
      if ( hwc.isSimMode() ) {
        Core::SiteHelper siteHelper(Core::ResourceManager::Reference().getLoadedSites()); // will cause testerbus LoadedSites to be used for the duration of this scope
        // N.B. this code is not concerned with unmapped channels in a non-default state due to peek-poke or other outside interference.
        int const slot(segItr.getSlotId());
        Core::Resource slotRsrcs;
        for ( int chan(1); chan <= MAX_RESOURCES_PER_BOARD_DPS1; ++chan ) {
          std::ostringstream rsrcName;
          rsrcName << "Slot" << slot << ".VI_" << chan;
          const LTXC::Core::Resource rsrc(rsrcName.str());
          slotRsrcs += rsrc;
        }
        double boardPwrUsedFW(0.0);
        uint64_t accum(0);
        int gangFactor(1);
        for ( Core::RsrcItemIter rItr(slotRsrcs); !rItr.atEnd();  ) {
          Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
          int const masterInst(indexerDef.GetPinInstance(utl_PinSRec::Lookup(rsrcItem)));  // TODO PTE - can masterInst be determined more efficiently efficiently?
          uint64_t addend(0);
          uint32_t pwr_ch(pSwPowerMonitor->GetFWSimChanPowerUsed(masterInst, rsrcItem, gangFactor, addend));
          for ( int ii(0); ii < gangFactor; ++ii ) {
            accum += addend;
            ++rItr;
          }
        }
        uint64_t const sat(accum >> 35);
        if ( 0 < sat ) {
          boardPwrUsedFW = DPS1_MAX_POWER_LIMIT;
        } else {
          accum -= (sat << 35);
          accum >>= 3;
          boardPwrUsedFW = convertInt2Double(static_cast<uint32_t>(accum), rangeValuesPower.lsb);
        }
#if defined(DPS1_DEBUG_POWER)
        pwrUsed = pSwPowerMonitor->GetBoardPowerUsed(pinItr);
        if ( !DEBUG_FLAG ) {  // If DEBUG_FLAG is true, report the actual S/W power monitor calculated value
          // Since the precision of S/W board power used power calculations are different than firmware convert the S/W value to the firmware equivalent
          int32_t const iPwrUsed(static_cast<int32_t>(pwrUsed / DPS1_POWER_LSB));  // truncate, don't round up
          pwrUsed = iPwrUsed * DPS1_POWER_LSB;
        }
        double const diff(pwrUsed - boardPwrUsedFW);
        std::cout << "  Slot[" << std::setw(2) << std::setfill('0') << pinItr->GetBoardSlot() << "]";
        std::cout << " PowerUsed[SW,FW,diff] = [" << pwrUsed << ", " << boardPwrUsedFW << ", " << diff << "]" << std::endl;
#endif
        pwrUsed = boardPwrUsedFW;
        pwrLimit = DPS1_POWER_LIMIT;
      }
      // Handle sync of the S/W board power used cache value from the firmware value
      pSwPowerMonitor->UpdateBoardPowerUsed(pinItr, pwrUsed);

      // Transfer the requested power value(s) to the pins:sites associated with this segment(board in slot)
      utl_IRWFloatM1DIter pwrUsediter(val.PowerUsed, pinItr);
      utl_IRWFloatM1DIter pwrLimititer(val.PowerLimit, pinItr);
      for ( ; !pinItr.End(); ++pinItr ) {
        *pwrUsediter = pwrUsed;
        *pwrLimititer = pwrLimit;
      }
    }
  } else if (UTL_VI_READ_POWER_CHAN_INFO_TASK == val.Task) {
    utl_IRWFloatM1DIter pwrUsediter(val.PowerUsed, pinItr);
    for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      reg.setResource(rsrcItem);
      unsigned const rawPowerUsed(reg.read(PWR_CH));
      double pwrUsed(convertInt2Double(rawPowerUsed, rangeValuesPower.lsb));
      if ( hwc.isSimMode() ) {
        pwrUsed = pSwPowerMonitor->GetChanPowerUsed(pinItr);
      } else {
        // Handle sync of the S/W chan power used cache value(s) from the firmware value
        pSwPowerMonitor->UpdateChanPowerUsed(pinItr, getGangMultiplier(rsrcItem), pwrUsed);
      }
      *pwrUsediter = pwrUsed;
    }
  }
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Pin Interpreter            ---------------------------
//-----------------------------------------------------------------------------------------------------

void DPS1_PIN_TYPE_INTERPRETER::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // Note this method gets called once per unique pin type name, where __Type = VI and __Instrument contains the token "DPS1" or "DPS1d".
  // Some pins may be DPS1 native while others are DPS16 compatible (both using the same pin type name)
  UTLPinTypeStruct const &val(static_cast<UTLPinTypeStruct const &>(value));
#ifdef DPS1_DEBUG
  std::cout << "DPS1_PIN_TYPE_INTERPRETER::Write(DoReset="<<val.DoReset<<") HWtype: " << GetHWType() << ", Pins " << *propMgr->GetCurrentPins() << std::endl;
#endif
  // The base class needs to be called first in order to initialize the constraints tracking infrastructure
  VI_PIN_TYPE_INTERPRETER::Write(pins, value);

  if (val.DoReset) { // cleanup for new configuration
    // N.B. this code is written to clear all resource/gang info for all resources, not just the resources of the current call.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::Resource isinkRsrcDps16(rsrcDps16Compa);
    lock.unlock();
#ifdef USE_DPS16_ISINK_DISABLE
    if (isinkRsrcDps16.any()) {
      // Re-enable the 500mA current sink circuit for pins that were DPS16 compatible mode
      expandGangedRrcs(isinkRsrcDps16);
      for (Core::SegmentRsrcIter segItr(isinkRsrcDps16); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(DPS_CTRL, (DPS_CTRL_ISNK_DISABLE_WE | ((DPS_CTRL_ISNK_DISABLE_RESET << DPS_CTRL_ISNK_DISABLE_OFFSET) & DPS_CTRL_ISNK_DISABLE)));
      }
    }
#endif

    lock.lock();
    rsrcDps1Native.clear();
    rsrcDps16Compa.clear();
    rsrcMasterGang.clear();
    rsrcMasterAll.clear();
    rsrcUsedMap.clear();
    gangRsrcMap.clear();
    lock.unlock();

    // reset to no ganging
    unsigned const GANG_CFG_CLR_ALL_GANGED_CH = (GANG_CFG_CLR_D29 | GANG_CFG_CLR_D28 |
                             GANG_CFG_CLR_D27 | GANG_CFG_CLR_D26 | GANG_CFG_CLR_D25 | GANG_CFG_CLR_D24 |
                             GANG_CFG_CLR_D23 | GANG_CFG_CLR_D22 | GANG_CFG_CLR_D21 | GANG_CFG_CLR_D20 |
                             GANG_CFG_CLR_D19 | GANG_CFG_CLR_D18 | GANG_CFG_CLR_D17 | GANG_CFG_CLR_D16);
    Phoenix::CpiStatusPooler status(hwc, "GANG_SW_BUSY");
    Core::Resource statusRsrc;
    for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
      Core::ResourceItem const &segRsrc(segItr.getFirstResourceItem());
      reg.setResource(segRsrc);
#ifdef DPS1_DEBUG
      std::cout << "Slot[" << segItr.getSlotId() << "] <= GANG_CFG_CLR=0x"  << std::setw(8) << std::hex << std::setfill('0') << GANG_CFG_CLR_ALL_GANGED_CH << std::dec << std::endl;
#endif
      //reg.write(GANG_CFG_SET, GANG_CFG_SET_BY1_ALL); // gang by1 bits never modified nor cleared
      reg.write(GANG_CFG_CLR, GANG_CFG_CLR_ALL_GANGED_CH);
      status.append(reg, usTimeoutMaxGangCfgBusy);
      statusRsrc += segRsrc;
    }
    if (statusRsrc.any()) {
      Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(statusRsrc)); // segRsrcTimedOut has same lifetime as status
      if (segRsrcTimedOut.any()) {
        std::ostringstream msg;
        msg << "Timeout waiting for gang control for resources " << segRsrcTimedOut;
        COSMOS_THROW(Cosmos::RuntimeError, "Gang timeout", msg.str());
      }
    }
  }
  else {
    // confirm pin type objects are valid
    UTLPinType pinType(val.PinTypeObjID);
    if ( !pinType.Valid() || (PINTYPE_VI_PIN != pinType.GetBasicType()) ) {
      pinType.SetResolveError();
      return;
    }
    UTLVIPinType pinTypeVi(pinType.GetVIPinType());
    if ( !pinTypeVi.Valid() ) {
      pinType.SetResolveError();
      return;
    }
    // Validate a user specified voltage constraint
    FloatS vMax(UTL_VOID);
    Expression expr(pinType.GetMaxAbsExpr(PINTYPE_VOLTAGE));  // the max of abs(Min.PinVoltage) and abs(Max.PinVoltage)
    if ( expr.Valid() ) {
      vMax = expr.GetFloatValue().GetScalarValue();
      if ( vMax == UTL_VOID ) { // no user defined max voltage constraint for the pin type
        vMax = DPS1_FORCEV_MAX;
      } else if ( DPS1_FORCEV_MAX < vMax.GetScalarValue() ) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "DPS1 requested voltage constraint out of range",
            *propMgr->GetCurrentPins(), NO_SITES,  // TODO - Determine why pins are not being displayed in the error message
            "| Value | ", vMax,
            "Min constraint", FloatS(DPS1_FORCEV_MIN),
            "Max constraint", FloatS(DPS1_FORCEV_MAX),
            __FILE__, __LINE__);
        pinType.SetResolveError();
        return;
      }
    }

    UTL_ErrorValueList errors;
    bool isPass(true);
    std::unique_lock<std::recursive_mutex> lock(mtx());
    Core::SitelessHwResource lrsrcDps1Native(rsrcDps1Native), lrsrcDps16Compa(rsrcDps16Compa); // local rsrcs, update store rsrcs only after passing validation
    lock.unlock();

    utl_IPinMLIter pinItr;
    // pins is guaranteed to be of type VI and instrument DPS1, check for DPS16 compatible pins
    // Warning: the burden is on the user to ensure that the active adapterboard is valid:
    // all DPS1 pins of a slot must be either DPS1 (native mode) or DPS1d (DPS16 compatible mode)
    // validation is done below
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
      Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
      utl_PinM pin(utl_PinM::GetInternal(UTL_GetPinMFromPgid((*pinItr).GetPgid())));
#ifdef DPS1_DEBUG
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      std::cout <<"   Pin : " << pinItr->GetPinName() << ", Pgid[" << pinItr->GetPgid() << "], SegRsrcId[" << segRsrcId << "], Site[" << pinItr->GetSite()
                << "], Instance[" << pinItr->GetInstance() << "], RsrcItemId[" << rsrcItem.getRsrcNum() << "], Slot[" << pinItr->GetBoardSlot()
                << "], InstrRelativeId[" << rsrcItem.getInstrRelativeId() << "], InstrName[" << pin.GetInstrumentNames() << "]" << std::endl;
#endif
      if (std::string::npos != pin.GetInstrumentNames().find("DPS1d")) { // pin supports DPS1d - thus is DPS16 compatible
        // if "DPS1" instrument was also specified, report an error
        bool found_DPS1(false);
        std::string DPS1("DPS1");
        std::string s(pin.GetInstrumentNames());
        std::string delim(",");
        auto delimLength(delim.length());
        auto start(0U);
        auto end(s.find(delim));
        while ( std::string::npos != end ) {
          std::string token(s.substr(start, end - start));
          if ( 0 == token.compare(DPS1) ) {
            found_DPS1 = true;
            break;
          }
          start = end + delimLength;
          end = s.find(delim, start);
        }
        if ( !found_DPS1 ) {
          // check the final element in the Instrument Names
          std::string token(s.substr(start, end));
          if ( 0 == token.compare(DPS1) ) {
            found_DPS1 = true;
          }
        }
        if (found_DPS1) {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                          "Adapterboard Instruments information for a pin can not contain both DPS1 and DPS1d",
                          *pinItr, errors, __FILE__, __LINE__);
          isPass = false;
        } else if (lrsrcDps1Native.hasIntersect(rsrc)) {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                          "Pin in Slot is DPS16 compatible but other pins in Slot were already marked as DPS16 incompatible",
                          *pinItr, errors, __FILE__, __LINE__);
          isPass = false;
        } else if (!lrsrcDps16Compa.hasIntersect(rsrc)) {
          lrsrcDps16Compa += segRsrcId;
        }
      }
      else { // pin supports DPS1 only - thus is not DPS16 compatible
        if (lrsrcDps16Compa.hasIntersect(rsrc)) {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                          "Pin in Slot is not DPS16 compatible but other pins in Slot were already marked as DPS16 compatible",
                          *pinItr, errors, __FILE__, __LINE__);
          isPass = false;
        } else if (!lrsrcDps1Native.hasIntersect(rsrc)) {
          lrsrcDps1Native += segRsrcId;
        }
      }
    }
    if (!isPass) {
      pinType.SetResolveError();
      return;
    }

    Core::Resource const &rsrcAll(pins.GetFilteredTesterBusResource());
    bool hasDps1(lrsrcDps1Native.hasIntersect(rsrcAll));
    bool hasDps16(lrsrcDps16Compa.hasIntersect(rsrcAll));

    // determine gangMultipliers based on pin type voltage & current constraints
    // Note that auto-generated adapter board definitions, e.g. DCV programs, won't have ganging enabled or
    // user defined pin constraints for voltage or current
    int gangMultiplierDps1(1), gangMultiplierDps16(1);
    double iccMaxHwDps1(((vMax == UTL_VOID) || (vMax <= DPS1_FORCEV_MAX_HI)) ? DPS1_CLAMPI_SRC_MAX : DPS16_CLAMPI_SRC_MAX), iccMaxHwDps16(DPS16_CLAMPI_SRC_MAX);

    FloatS iccMax(pinTypeVi.GetMaxAbsoluteCurrent());
    if (iccMax != UTL_VOID) { // user defined current constraint
      gangMultiplierDps1 = max(1, static_cast<int>(ceil(iccMax.GetScalarValue() / iccMaxHwDps1)));
      gangMultiplierDps16 = max(1, static_cast<int>(ceil(iccMax.GetScalarValue() / iccMaxHwDps16)));
    }

    // check for error condition, can't supply requested current
    bool allowDynamicGanging(true);
    if (!pinTypeVi.CheckControlFlag(UTLVIPinType::AllowGanging)) {
      if (hasDps1 && (1 != gangMultiplierDps1)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "DPS1 requested current out of range - pin type does not allow ganging",
            *propMgr->GetCurrentPins(), NO_SITES,  // TODO - Determine why pins are not being displayed in the error message
            "Value", iccMax,
            "Max constraint", FloatS(iccMaxHwDps1),
            __FILE__, __LINE__);
        isPass = false;
      }
      if (hasDps16 && (1 != gangMultiplierDps16)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "DPS1 (DPS16 compatible) requested current out of range - pin type does not allow ganging",
            *propMgr->GetCurrentPins(), NO_SITES,  // TODO - Determine why pins are not being displayed in the error message
            "Value", iccMax,
            "Max constraint", FloatS(iccMaxHwDps16),
            __FILE__, __LINE__);
        isPass = false;
      }
    } else {
      if (hasDps1) {
        if (GANGED_CHANNELS_MAX < gangMultiplierDps1) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "DPS1 requested ganged current out of range",
              *propMgr->GetCurrentPins(), NO_SITES,  // TODO - Determine why pins are not being displayed in the error message
              "Value", iccMax,
              "Max constraint", FloatS(iccMaxHwDps1 * GANGED_CHANNELS_MAX),
              __FILE__, __LINE__);
          isPass = false;
        }
        else if (1 != gangMultiplierDps1)
          allowDynamicGanging = false;
      }
      if (hasDps16 && (GANGED_CHANNELS_MAX < gangMultiplierDps16)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "DPS1 (DPS16 compatible) requested ganged current out of range",
            *propMgr->GetCurrentPins(), NO_SITES,  // TODO - Determine why pins are not being displayed in the error message
            "Value", iccMax,
            "Max constraint", FloatS(DPS16_CONFIGI_MAX),
            __FILE__, __LINE__);
        isPass = false;
      }

      // adjust multiplier to hw supported ratio
      if      (4 < gangMultiplierDps1) gangMultiplierDps1 = GANGED_CHANNELS_MAX;
      else if (2 < gangMultiplierDps1) gangMultiplierDps1 = 4;
      if      (4 < gangMultiplierDps16) gangMultiplierDps16 = GANGED_CHANNELS_MAX;
      else if (2 < gangMultiplierDps16) gangMultiplierDps16 = 4;
    }
    if (!isPass) {
      pinType.SetResolveError();
      return;
    }

    lock.lock();
    Core::SitelessHwResource lrsrcMasterAll(rsrcMasterAll); // local rsrcs, update store rsrcs only after passing validation
    // TODO - PTE
    // Determine if it will be better to have a local map containing just the newly added resources (in addition to the
    // local lrsrcUsedMap containing all used resources) and then just adding the newly allocated resources to the persistent rsrcUsedMap
    // rather than the copying of the lrsrcUsedMap into the persistent rsrcUsedMap
    RsrcUsedMap lrsrcUsedMap(rsrcUsedMap);
    lock.unlock();

    // validate/report improper usage
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
      int const gangMultiplier((isDps16Compa) ? gangMultiplierDps16 : gangMultiplierDps1);
      if (rsrcItem.getInstrRelativeId() % gangMultiplier) { // not the first channel of the group
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Channel usage error - specified channel is not a valid master (first) channel for the ganged group",
                        *pinItr, "Gang Factor", IntS(gangMultiplier), __FILE__, __LINE__);
        isPass = false;
      } else {
        // validate all the resources that will be used by the pin
        int const masterResId(rsrcItem.getRsrcNum());
        bool valid(true);
        for ( int resId(masterResId), ii(0); ii < gangMultiplier; ++ii, ++resId ) {
          RsrcUsedMap::iterator it = lrsrcUsedMap.find(resId);
          if ( it != lrsrcUsedMap.end() ) {
            RsrcUsageInfo *pRUI = &(it->second);
            if ( gangMultiplier != pRUI->gangFactor ) {
              PinML other_pin(UTL_GetPinMLFromPgid(pRUI->pgid));
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                  "Channel usage error - channel already used by another pin with a different ganging",
                  *pinItr, "Other Pin", other_pin.GetName(), "Site", IntS(pRUI->site), __FILE__, __LINE__);
              isPass = false;
              valid = false;
              break;
            }
          }
        }

        if ( valid ) {
          lrsrcMasterAll += rsrcItem;
          for ( int resId(masterResId), ii(0); ii < gangMultiplier; ++ii, ++resId ) {
            RsrcUsedMap::iterator it = lrsrcUsedMap.find(resId);
            if ( it == lrsrcUsedMap.end() ) {
              RsrcUsageInfo rui = { pinItr->GetPgid(), gangMultiplier, pinItr->GetSite(), (!isDps16Compa && allowDynamicGanging) };
              lrsrcUsedMap.insert(RsrcUsedMap::value_type(resId, rui));
            }
          }
        }
      }
    }
    if (!isPass) {
      pinType.SetResolveError();
      return;
    }

    // update the global stores of the resources used
    lock.lock();
    rsrcMasterAll += lrsrcMasterAll;
    rsrcUsedMap = lrsrcUsedMap;
    rsrcDps1Native += lrsrcDps1Native;
    rsrcDps16Compa += lrsrcDps16Compa;
    lock.unlock();
    lrsrcDps16Compa &= pins.GetFilteredTesterBusResource();  // isolate just the DPS16 compatible mode pins from this pin type interpretation

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Phoenix::CpiStatusPooler status(hwc, "GANG_SW_BUSY");
    Core::Resource statusRsrc;
    Core::Register &reg(hwc.getRegister());

#ifdef USE_DPS16_ISINK_DISABLE
    if (lrsrcDps16Compa.any()) {
      // Disable the 500mA current sink circuit for pins that are DPS16 compatible mode
      Core::Resource isinkRsrcDps16(lrsrcDps16Compa);
      expandGangedRrcs(isinkRsrcDps16);
      for (Core::SegmentRsrcIter segItr(isinkRsrcDps16); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(DPS_CTRL, (DPS_CTRL_ISNK_DISABLE_WE | DPS_CTRL_ISNK_DISABLE));
      }
    }
#endif

    LsbValue const lsb{{0.0, DPS1_MEASURE_SAMPLE_PERIOD_LSB}, ResistorDef};
    double const measDelayDefDps1 (prMeasureSamplePeriod->GetInitValue()); // unganged default value
    double const measDelayDefDps16(prMeasureSamplePeriod->GetInitValue2()); // unganged default value
    double const cLoadDefDps1 (prCompensationVCLoad->GetInitValue()); // unganged default value
    double const cLoadDefDps16(prCompensationVCLoad->GetInitValue2()); // unganged default value
    double const clampISinkDefDps1 (prClampISink->GetInitValue()); // unganged default value
    double const clampISinkDefDps16(prClampISink->GetInitValue2()); // unganged default value
    double const clampISrcDefDps1 (prClampISrc->GetInitValue()); // unganged default value
    double const clampISrcDefDps16(prClampISrc->GetInitValue2()); // unganged default value
    double const irangeDefDps1 (prMeasureIRange->GetInitValue()); // unganged default value
    double const irangeDefDps16(prMeasureIRange->GetInitValue2()); // unganged default value

    double const fvrange[] = { rangeValuesFV[DPS1::RANGEFV_1_5V].dval, rangeValuesFV[DPS1::RANGEFV_6V].dval };

    unsigned const gangBy2select[] = { GANG_CFG_SET_D16, GANG_CFG_SET_D17, GANG_CFG_SET_D18, GANG_CFG_SET_D19,
                                       GANG_CFG_SET_D20, GANG_CFG_SET_D21, GANG_CFG_SET_D22, GANG_CFG_SET_D23 };
    unsigned const gangBy4select[] = { GANG_CFG_SET_D24, GANG_CFG_SET_D25, GANG_CFG_SET_D26, GANG_CFG_SET_D27 };
    unsigned const gangBy8select[] = { GANG_CFG_SET_D28, GANG_CFG_SET_D29 };

    // adjust init of dps16 compatible and gang related caches (see comment in UTL_DRIVER_EVENT_PROGRAM_PINMAP)
    if ( vMax == UTL_VOID )
      vMax = DPS1_FORCEV_MAX;
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
      Core::Resource rsrcFVRange;
      unsigned regValGangCfgSet(0);
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      pinItr = segPins.Begin();

      Core::ResourceItem const &segRsrc(segItr.getFirstResourceItem());
      reg.setResource(segRsrc);
      bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(segRsrc));
      double const ungangedMaxIhw(isDps16Compa ? iccMaxHwDps16 : iccMaxHwDps1);
      int const gangMultiplier(isDps16Compa ? gangMultiplierDps16 : gangMultiplierDps1);
      int const fvrangeSelect((!isDps16Compa && (vMax <= DPS1_FORCEV_MAX_HI)) ? 0 : 1);
      double const iMax((iccMax != UTL_VOID) ? iccMax.GetScalarValue() : ungangedMaxIhw);

      // Set the sample period to the correct default value for the needs of this segment
      // this property is per segment & does not depend on ganging
      double period(isDps16Compa ? measDelayDefDps16 : measDelayDefDps1);
      unsigned int regValue(convertDouble2Int(period, lsb));
      reg.write(SAMP_INT, (regValue << SAMP_INT_VAL_OFFSET) & SAMP_INT_VAL);
      prMeasureSamplePeriod->SetCache(indexerBoard->GetPinInstance(*pinItr), period);

      for ( ; !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance()); // 0 based
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());

        prConfigV->SetCache(inst, vMax);
        prConfigVabd->SetCache(inst, vMax);
        prConfigI->SetCache(inst, iMax);
        prConfigIabd->SetCache(inst, iMax);
        prGangIfactor->SetCache(inst, ungangedMaxIhw);
        prUngangedMaxIhw->SetCache(inst, ungangedMaxIhw);
        prCompensationVCLoad->SetCache(inst, (isDps16Compa ? cLoadDefDps16 : cLoadDefDps1) * gangMultiplier);
        prClampISink->SetCache(inst, (isDps16Compa ? clampISinkDefDps16 : clampISinkDefDps1) * gangMultiplier);
        prClampISrc->SetCache(inst, (isDps16Compa ? clampISrcDefDps16 : clampISrcDefDps1) * gangMultiplier);
        prMeasureIRange->SetCache(inst, (isDps16Compa ? irangeDefDps16 : irangeDefDps1) * gangMultiplier);

        if ( 1 < gangMultiplier ) {
          // fill register data to be used for configuring the gang switches
          // - the validity of the channel (rsrcRelId) and gangMultiplier was already validated above
          int idx(rsrcItem.getInstrRelativeId() / gangMultiplier);
          const char* gangMaskStr(NULL);
          if ( 8 == gangMultiplier ) {
            gangMaskStr = "0-7";
            regValGangCfgSet |= gangBy8select[idx];
          } else if ( 4 == gangMultiplier ) {
            gangMaskStr = "0-3";
            regValGangCfgSet |= gangBy4select[idx];
          } else {
            gangMaskStr = "0-1";
            regValGangCfgSet |= gangBy2select[idx];
          }
          // fill gang map
          Cosmos::BitMask gangMask(gangMaskStr);
          gangMask.shift(rsrcItem.getRsrcNum());
          std::ostringstream gangRsrcName;
          gangRsrcName << rsrcItem.getName();
          if (isDps16Compa)
            gangRsrcName << "_Dps16Compa";
          gangRsrcName << "_GangBy" << gangMultiplier;
          rMgr.growResourceGroup(gangRsrcName.str(), gangMask);
          lock.lock();
          gangRsrcMap.insert(GangRsrcMap::value_type(rsrcItem.getRsrcNum(), Core::Resource(gangRsrcName.str())));
          // no need to check for intersect with rsrcMasterGang, already validated above
          rsrcMasterGang += rsrcItem;
          lock.unlock();
        }

        // Prepare for setting the Force V Range of this pins resources to be the same
        Core::Resource rsrc(rsrcItem);
        expandGangedRrcs(rsrc);
        rsrcFVRange += rsrc;
      }

      if ( rsrcFVRange.any() ) {
        // Set the Force V Range of these resources to be the same
        reg.setResource(rsrcFVRange);
        int usTimeout(prforceVSetup->writeForce(reg, rsrcFVRange, 0.0, 0.0, fvrange[fvrangeSelect], fvrange[abs(fvrangeSelect-1)]));
      }

      if ( regValGangCfgSet ) {
#ifdef DPS1_DEBUG
        std::cout << "Slot[" << segItr.getSlotId()
                  << "] <= GANG_CFG_SET=0x" << std::setw(8) << std::hex << std::setfill('0') << regValGangCfgSet << std::dec << std::endl;
#endif
        reg.setResource(segRsrc);
        reg.write(GANG_CFG_SET, /*GANG_CFG_SET_BY1_ALL | */regValGangCfgSet); // priority to highest gang multiplier
        status.append(reg, usTimeoutMaxGangCfgBusy);
        statusRsrc += segRsrc;
      }
    }
    if (statusRsrc.any()) {
      Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(statusRsrc)); // segRsrcTimedOut has same lifetime as status
      if (segRsrcTimedOut.any()) {
        std::ostringstream msg;
        msg << "Timeout waiting for gang control for resources " << segRsrcTimedOut;
        COSMOS_THROW(Cosmos::RuntimeError, "Gang timeout", msg.str());
      }
    }

    double csMax(hasDps16 ? (iccMaxHwDps16 * gangMultiplierDps16) : (iccMaxHwDps1 * gangMultiplierDps1));
    pinType.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, DPS1_CLAMPI_SRC_MIN, csMax); // update pin type constraints
  }
#ifdef DPS1_DEBUG
  std::lock_guard<std::recursive_mutex> lock(mtx());
  std::cout<<"rsrcDps1Native="<<rsrcDps1Native<<std::endl;
  std::cout<<"rsrcDps16Compa="<<rsrcDps16Compa<<std::endl;
  std::cout<<"rsrcMasterAll="<<rsrcMasterAll<<std::endl;
  std::cout<<"rsrcMasterGang="<<rsrcMasterGang<<std::endl;
  if (rsrcMasterGang.any()) {
    std::cout<<"GangRsrcMap size="<<gangRsrcMap.size()<<std::endl;
    for (GangRsrcMap::const_iterator gtr(gangRsrcMap.begin()), gEnd(gangRsrcMap.end()); gtr != gEnd; ++gtr)
      std::cout<<" ["<<std::setw(5)<<gtr->first<<"]="<<gtr->second<<std::endl;
  }
  std::cout<<std::endl;
#endif
}
