/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "hcviProperties.h"
#include "hcviCommonSupport.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "dev/VarSites.h" ///vobs/vars/include/dev/VarSites.h
#include "cosmlib/numeric/EngValue.h"

#define USE_MULTITHREAD_READ_MEASURE_SAMPLES
#define USE_MULTITHREAD_READ_MEASURE_AVERAGE

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

constexpr bool SAMSG_SuppressJimmyTODO = true;
extern bool LtxUnitTestProgram;

namespace LTXC {
  namespace PHX_HCVI {
    namespace PLACEHOLDER {
      // TODO: contents are not finalized.
      //   Eventually, the content of the namespace should be cleared and itself will be gone.
      // This namespace is used to hold placeholder classes or functions that are not yet implemented.
      // It helps to avoid compilation errors due to missing definitions in the current context.
      const Core::Resource HCVI_EMPTY_RESOURCE {};
      using UserPin = Core::Resource; //only one resource item
      using FwChn   = Core::Resource; //only one resource item
      using FwChnLst= Core::Resource; //one or more items

      bool isSim() { return Core::TesterBus::TesterItf::isSimMode(); }

      class TriggerDiscardTracker {
      public:
        struct TriggerInfo {
          unsigned triggerId; //0 is invalid
          FwChnLst fwLst; //all triggered fw channels
          VI_MEASURE_TYPE measType;
          FwChn    vRelevantRsrc; //the MV channel in fwLst. It could be empty.
          unsigned reqSampleCnt; //user-requested sample count
          bool accumOptim;

          bool isValid() const { return triggerId != 0; }
          void setInvalid() { triggerId = 0; accumOptim = false; }
          static const TriggerInfo& invalidObject() {
            static const TriggerInfo instance = {0};
            return instance;
          }
        };

        struct CaptureInfo {
          unsigned triggerId; //0 is invalid
          UserPin  userPin;

          bool isValid() const { return triggerId != 0; }
          void setInvalid() { triggerId = 0; }
          static const CaptureInfo& invalidObject() {
            static const CaptureInfo instance = {0};
            return instance;
          }
        };

        static const TriggerDiscardTracker& getInstance() {
          return getInstanceNC();
        }
        static TriggerDiscardTracker& getInstanceNC() {
          static TriggerDiscardTracker instance;
          return instance;
        }
        Core::Resource getTriggeredFwRsrcs(const utl_IPinML& pins) const {
          Core::Resource rsrc;
          for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
            const Core::ResourceItem& rItem(piter->GetTesterBusResourceItem());
            const auto& info(tableUser2Fw[rItem]);
            if (info.isValid())
                rsrc += info.fwLst;
          }
          return rsrc;
        }
        //true: triggered and capture result is good
        //false: otherwise
        bool isGoodCaptureReslt(const Core::ResourceItem& userPin, const char **pszMsg = nullptr) const {
          DO_PROFILE(Profiler p ("TriggerDiscardTracker::IsGoodCaptureReslt"));
          const auto& triggerInfo = tableUser2Fw[userPin];
          if (!triggerInfo.isValid()) {
            if (pszMsg) *pszMsg = "not triggered yet";
            return false;
          }

          for(Core::RsrcItemIter rItr(triggerInfo.fwLst); !rItr.atEnd(); ++rItr) {
            const auto& captureInfo = tableFw2User[rItr.getFirstResourceItem()];
            //corrupted (discarded)
            if (!captureInfo.isValid()) {
              if (pszMsg) *pszMsg = "capture results corrupted";
              return false;
            }
            //inconsistent (not the first capture in the fw channel)
            if (captureInfo.triggerId != triggerInfo.triggerId) {
              if (pszMsg) *pszMsg = "capture results inconsistent";
              return false;
            }
          }

          if (pszMsg) *pszMsg = "complete";
          return true;
        }
        const TriggerInfo& getTriggerInfo(const Core::ResourceItem& userPin) const {
          const auto& userInfo = tableUser2Fw[userPin];
          if (userInfo.isValid()) return userInfo;
          else return TriggerInfo::invalidObject();
        }
        void discardUserPins(const utl_IPinML& pins) {
          for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
            auto &userInfo(tableUser2Fw[pinItr->GetTesterBusResourceItem()]);
            if (userInfo.isValid()) {
              for(Core::RsrcItemIter rItr(userInfo.fwLst); !rItr.atEnd(); ++rItr)
                tableFw2User[rItr.getFirstResourceItem()].setInvalid();
              userInfo.setInvalid();
            }
          }
        }
        void trigger(const Core::ResourceItem &userPin, const FwChnLst &fwLst, VI_MEASURE_TYPE measType, const FwChn& vRelevantRsrc, unsigned id, unsigned reqSampleCnt) {
          auto &userInfo(tableUser2Fw[userPin]);
          userInfo = TriggerInfo(id, fwLst, measType, vRelevantRsrc, reqSampleCnt, userInfo.accumOptim);
          for (Core::RsrcItemIter rItr(fwLst); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem &rItem(rItr.getFirstResourceItem());
            auto &fwInfo(tableFw2User[rItem]);
            fwInfo = CaptureInfo(id, userPin);
          }
        }
        void SetAccuOptimization(const Core::ResourceItem& userPin, bool v) {
          tableUser2Fw[userPin].accumOptim = v;
        }

      private:
        class Table_User2Fw : public N_BasicTableDerivative::AbsChnIdTable<TriggerInfo> {
        public:
          Table_User2Fw() : AbsChnIdTable(TriggerInfo::invalidObject()) {}
        } tableUser2Fw;

        class Table_Fw2User : public N_BasicTableDerivative::AbsChnIdTable<CaptureInfo> {
        public:
          Table_Fw2User() : AbsChnIdTable(CaptureInfo::invalidObject()) {}
        } tableFw2User;

        TriggerDiscardTracker() = default;
        ~TriggerDiscardTracker() = default;
        TriggerDiscardTracker(const TriggerDiscardTracker&) = delete;
        TriggerDiscardTracker& operator=(const TriggerDiscardTracker&) = delete;
      } const *pDummyTriggerDiscardTracker = &TriggerDiscardTracker::getInstance(); //just be used to instantiate the singleton object. Before the initialization process of BasicTable objects, all the objects should be constructed.;

      class BrutalAbortCapture {
      public:
        BrutalAbortCapture() = default;


        BrutalAbortCapture(std::string&& extraErrMsg)
          : extraErrMsg(extraErrMsg)
        {}

        BrutalAbortCapture(const std::string& extraErrMsg)
          : extraErrMsg(extraErrMsg)
        {}

        BrutalAbortCapture& enableUpdateSampleCnt(uint32_t val) {
          sampleCntRegVal = val;
          setSampleCnt = true;
          return *this;
        }

        void writeRegForAbortAndClear(Core::Register &reg, const Core::ResourceItem& rItem, bool clearSampleCnt = true) const {
          reg.setResource(rItem);
          if (reg.getStatusItem(CAPTURE_BSY_ITEMS[rsrcItem2RelativeChannel(rItem) % NUM_CHANNELS_PER_SEGMENT_HCVI])->isSet()) {
            reg.write(DIG_CSR, DIG_CSR_ARM_WE | DIG_CSR_EN_WE | DIG_CSR_TR_WE);
          }

          if (clearSampleCnt) { // clear sample count should be called when CAPTURE_BSY is not busy
            unsigned digCsrSampleCntVal(DIG_CSR_CLR_SAMPLE_CNT);
            if (setSampleCnt) {
              digCsrSampleCntVal |= (DIG_CSR_COUNT_WE | ((sampleCntRegVal << DIG_CSR_COUNT_OFFSET) & DIG_CSR_COUNT));
            }
            reg.write(DIG_CSR, digCsrSampleCntVal);
          }
        }

        void checkCaptureAbort(Core::Register &reg, const Core::Resource& rsrcs) const {
          Core::Resource busyRsrcs = detectAllCaptureBusyRsrcs(rsrcs);

          if (busyRsrcs.any()) {
            std::ostringstream stm;
            stm << "The channels failed to abort measurement " << extraErrMsg << ".";
            for (Core::RsrcItemIter rItr(busyRsrcs); !rItr.atEnd(); ++rItr) {
              const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
              stm << FmtStrBuffer("\n  Slot %d Channel %d.",
                                  rsrcItem.getSlotId(),
                                  rsrcItem2RelativeChannel(rsrcItem) + 1 //1-based
                                  );
            }
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL),
                            stm.str().c_str(),
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
          }
        }

        Core::Resource executeAbort(const utl_IPinML& pins, bool clearSampleCnt = true) const {
          Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
          Core::Register &reg(hwc.getRegister());
          UsedChannelRecord usedChannelRecord;
          for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
            const int instance = pinItr->GetInstance();
            if (!usedChannelRecord.insert(instance)) continue;

            const Core::ResourceItem &masterItem(pinItr->GetTesterBusResourceItem());
            if (!ChannelGangMgr::getReference().isGanged(masterItem)) {
              writeRegForAbortAndClear(reg, masterItem, clearSampleCnt);
            }
            else {
              Core::Resource expandedRsrc;
              ChannelGangMgr::getReference().expandRsrc(expandedRsrc, masterItem);
              for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) {
                writeRegForAbortAndClear(reg, rItr.getFirstResourceItem(), clearSampleCnt);
              }
            }
          }
          return HCVI_EMPTY_RESOURCE;
        }

        Core::Resource executeAbort(Core::Resource const &rsrc, bool clearSampleCnt = true) const {
          Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
          Core::Register &reg(hwc.getRegister());
          for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
            writeRegForAbortAndClear(reg, rItr.getFirstResourceItem(), clearSampleCnt);
          }
          return HCVI_EMPTY_RESOURCE;
        }

      protected:
        void updateSampleCnt(Core::Register &reg, const Core::Resource& rsrc) const;

      protected:
        int32_t sampleCntRegVal = 0;
        bool setSampleCnt = false;
        std::string extraErrMsg;
      };

      Core::Resource detectAllAwgBusyRsrcs(const Core::Resource& rsrcs) {
        return HCVI_EMPTY_RESOURCE;
      }

      void writeRegisterThroughSegmentIter(const Core::Resource& rsrc, Core::Register &reg, const XDB::REG_ADDR_TYPE regAddr, unsigned regVal)
      {
        if (rsrc.empty()) return;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          reg.setResource(*segItr);
          reg.write(regAddr, regVal);
        }
      }
    } // namespace PLACEHOLDER
    //using namespace PLACEHOLDER; Do NOT use the namespace. The intent of the namespace is to provide the notifcation about the code within it which is not finalized.

    Core::Resource detectAllCaptureBusyRsrcs(const Core::Resource& rsrcs) {
      if (Core::TesterBus::TesterItf::isSimMode())
        return Core::Resource{};
      
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      Core::Resource busyRsrcs;
      
      for (Core::SegmentRsrcIter segItr(rsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
          int segChn0Base = rsrcItem2RelativeChannel(rsrcItem) % NUM_CHANNELS_PER_SEGMENT_HCVI;
          if (reg.getStatusItem(CAPTURE_BSY_ITEMS[segChn0Base])->isSet())
            busyRsrcs += rsrcItem;
        }
      }
      return busyRsrcs;
    }

    Core::Resource waitForCaptureBusy(const Core::Resource& rsrcs, const int usTimeout) {
      DO_PROFILE(Profiler p ("WaitForCaptureBusy"));

      if (rsrcs.empty()) return PLACEHOLDER::HCVI_EMPTY_RESOURCE;

      //on tester
      const std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register  &reg(hwc.getRegister());
      Core::Resource busyRsrcs = rsrcs;

      //update the busy information by erasing the non-busy ones.
      auto checkAndUpdateBusyRsrcs = [&busyRsrcs, &reg, &usTimeout]() -> void {
        Core::Resource doneRsrcs;

        for (Core::SegmentRsrcIter segItr(busyRsrcs); !segItr.atEnd(); ++segItr) {
          reg.setResource(*segItr);
          for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
            int segChn0Base = rsrcItem2RelativeChannel(rsrcItem) % NUM_CHANNELS_PER_SEGMENT_HCVI;
            if (reg.getStatusItem(CAPTURE_BSY_ITEMS[segChn0Base])->isClear())
              doneRsrcs += rsrcItem;
          }
        }
        busyRsrcs -= doneRsrcs;
      };

      auto calculateElapsedTime = [&begin]() -> int {
        const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::microseconds>(now - begin).count();
      };

      //pre-check
      checkAndUpdateBusyRsrcs();
      if (busyRsrcs.empty() || usTimeout == 0) return busyRsrcs;

      //loop-check periodically until expiration
      int usInterval = 10;
      int usRemain = usTimeout - calculateElapsedTime();
      bool bPostCheckDoneAfterExpiration = false;
      while (busyRsrcs.any() && usRemain > 0) {
        hwc.usDelay().wait(usInterval);
        usRemain = usTimeout - calculateElapsedTime();
        checkAndUpdateBusyRsrcs();

        if (usRemain <= 0) {
          bPostCheckDoneAfterExpiration = true;
          break;
        }
        usRemain = usTimeout - calculateElapsedTime();
      }

      if (busyRsrcs.empty())
        return PLACEHOLDER::HCVI_EMPTY_RESOURCE;

      //post-check if it isn't done yet.
      if (!bPostCheckDoneAfterExpiration)
        checkAndUpdateBusyRsrcs();

      return busyRsrcs;
    }


  } // namespace PHX_HCVI
} // namespace LTXC

namespace {
  double   constexpr HCVI_INVALID_MEASURE_VALUE_USER_PROGRAM_ON_SIM(0.0);
  double   constexpr DIG_STEP_LSB(10e-9);
  double   constexpr VIC_RTC_TICK(500.0e-9);
  double   constexpr EPSILON(1e-12);
  unsigned constexpr HCVI_MAX_MEASURE_SAMPLES(262144);
  static_assert(HCVI_MAX_MEASURE_SAMPLES == (DIG_CSR_COUNT >> DIG_CSR_COUNT_OFFSET) + 1, "");
  static_assert(DIG_MV_DATA_SMP_OVF_UNF == DIG_MI_DATA_SMP_OVF_UNF, ""); //SMP_OVF_UNF is the same bit for MV and MI.
  unsigned constexpr SAMPLE_OVF_UNF_BIT = DIG_MV_DATA_SMP_OVF_UNF;
  unsigned constexpr HCVI_MAX_MEASURE_SAMPLES_AVGCOUNT(2048);
  unsigned constexpr HCVI_MAX_SAMPLES_FW_ACCUMULATION(HCVI_MAX_MEASURE_SAMPLES_AVGCOUNT);
  VI_MEASURE_TYPE constexpr HCVI_MEASURE_TYPES[] = {VI_MEASURE_V, VI_MEASURE_I, VI_MEASURE_V_I};
  bool skipSmpOvfUnfCheck = false;

  //the index of this array is CH_FMODE::I_RANGE
  double constexpr MI_LSBs[] = {
    DIG_MI_DATA_DATA_LSB_arr[0], //5uA
    DIG_MI_DATA_DATA_LSB_arr[1], //50uA
    DIG_MI_DATA_DATA_LSB_arr[2], //500uA
    DIG_MI_DATA_DATA_LSB_arr[3], //5mA
    DIG_MI_DATA_DATA_LSB_arr[4], //50mA
    DIG_MI_DATA_DATA_LSB_arr[5], //500mA
    DIG_MI_DATA_DATA_LSB_arr[6], //5A
    DIG_MI_DATA_DATA_LSB_arr[7], //30A
  };

  //the index of this array is CH_MMODE::MEAS_GAIN
  double constexpr MV_LSBs[] = {
    DIG_MV_DATA_DATA_LSB_arr[6], //60V
    DIG_MV_DATA_DATA_LSB_arr[5], //25V
    DIG_MV_DATA_DATA_LSB_arr[4], //10V
    DIG_MV_DATA_DATA_LSB_arr[3], //5V
    0.0                        , //N.C.
    DIG_MV_DATA_DATA_LSB_arr[0], //100mV
    DIG_MV_DATA_DATA_LSB_arr[1], //1V
    DIG_MV_DATA_DATA_LSB_arr[2], //2.5V
  };

  constexpr double getMVLsbByRegVal(int mvRngNdx) { return MV_LSBs[mvRngNdx]; }
  constexpr double getMILsbByRegVal(int miRngNdx) { return MI_LSBs[miRngNdx]; }
  double getMVLsbByUserVal(double mv) { return getMVLsbByRegVal(HwMVRangeInfo(mv).getRegVal()); }
  double getMILsbByUserVal(double mi, int gangFactor) { return getMILsbByRegVal(HwIRangeInfo(mi, gangFactor).getRegVal()); }

  bool isScalarSV (const BasicVar& rV) { return rV.GetDataConfig() == SV_SCALAR_S; }

  template <typename T1, size_t SZ, typename T2>
  constexpr bool isInArray(T1 (&arr)[SZ], const T2& val) {
    for (auto& elem: arr)
      if (elem == val)
        return true;
    return false;
  }

  static_assert(isInArray(HCVI_MEASURE_TYPES, VI_MEASURE_V), "");

  consteval unsigned getMaskLsb(unsigned mask) {
    return mask & ~(mask-1);
  }

  consteval unsigned getMaskMsb(unsigned mask) {
    unsigned tmp;
    while ( (tmp = mask & ~getMaskLsb(mask)) )
      mask = tmp;
    return mask;
  }

  static_assert(getMaskLsb(1 << 10) == 1u << 10, "");
  static_assert(getMaskLsb(1 << 31) == 1u << 31, "");
  static_assert(getMaskLsb(0) == 0, "");
  static_assert(getMaskLsb(0b101 << 9) == 1u << 9, "");
  static_assert(getMaskMsb(1 << 10) == 1u << 10, "");
  static_assert(getMaskMsb(1 << 31) == 1u << 31, "");
  static_assert(getMaskMsb(0) == 0, "");
  static_assert(getMaskMsb(0b101 << 9) == 1u << (9+2), "");

  constexpr int extendMiDacSignedBit(unsigned dac) {
    static_assert(getMaskLsb(DIG_MI_DATA_DATA) == 0x01, "the code assumes that the Lsb of the mask is 0x01");
    static_assert(getMaskMsb(DIG_MI_DATA_DATA) < (1u << (sizeof(int) * CHAR_BIT - 1)), "the code assumes that the field is less than an integer");
    const unsigned signMask = ~(( getMaskMsb(DIG_MI_DATA_DATA) << 1 ) - 1);
    return (getMaskMsb(DIG_MI_DATA_DATA) & dac) ? static_cast<int>(signMask | dac) : static_cast<int>(dac);
  }

  constexpr int extendMvDacSignedBit(unsigned dac) {
    static_assert(DIG_MI_DATA_DATA == DIG_MV_DATA_DATA, "");
    return extendMiDacSignedBit(dac);
  }

  static_assert(getMaskMsb(DIG_MI_DATA_DATA) == 1u << 29, "");
  static_assert(getMaskMsb(DIG_MV_DATA_DATA) == 1u << 29, "");
  static_assert(extendMiDacSignedBit(static_cast<unsigned>(-123) & DIG_MV_DATA_DATA) == -123, "");
  static_assert(extendMiDacSignedBit(DIG_MI_DATA_DATA) == -1, "");
  static_assert(extendMiDacSignedBit(0x1234) == 0x1234, "");

  class AtomicMeasTable: public N_BasicTableDerivative::AbsChnIdTable<bool> {
  public:
    AtomicMeasTable()
      : N_BasicTableDerivative::AbsChnIdTable<bool>(false)
    { }
  } static atomicMeasTable;

  //singleton
  class DigIdCodec {
  public:
    static DigIdCodec& getReference() {
      static DigIdCodec instance;
      return instance;
    }

    // data to FW.
    union Data {
      uint64_t value;
      struct {
        //identical to FW value
        uint64_t measType: 3;      //DIG_CSR.EN
        uint64_t ndxVRng : 3;      //FCM_CSR.MV_RNG
        uint64_t ndxIRng : 3;      //FCM_CSR.IRNG
        //SW value
        uint64_t avgCount : 13;    //DIG_AVG.COUNT + 1
        uint64_t sampleCount : 19; //DIG_CSR.COUNT. If DIG_CSR.COUNT = 0, this field should be 2^18. Otherwise, this field is equal to DIG_CSR.COUNT
      };
    };

    //the parameters are those value passing to FW.
    uint32_t encode(int segUid, unsigned char measType, unsigned char ndxVRng, unsigned char ndxIRng, unsigned avgCount, unsigned sampleCount) {
      auto& mapData2Id = segTableData2Id[segUid];
      //fix up the FW value to SW value.
      avgCount += 1;
      if (sampleCount == 0)
        sampleCount = HCVI_MAX_MEASURE_SAMPLES;

      Data data = genData(measType, ndxVRng, ndxIRng, avgCount, sampleCount);
      auto iteF = mapData2Id.find(data.value);
      if (iteF != mapData2Id.end()) {
        //printf("@@DBG encode(exist): id 0x%X, value 0x%lX %ld\n", iteF->second, iteF->first, Data{iteF->first}.sampleCount);
        return iteF->second;
      } else {
        auto& id = segTableId[segUid];
        auto& mapId2Data = segTableId2Data[segUid];
        uint32_t ret = id;
        mapData2Id[data.value] = id;
        mapId2Data[id] = data.value;
        //printf("@@DBG encode(new): id 0x%X, value 0x%lX %ld\n", ret, data.value, data.sampleCount);
        id = (id + 1) & (DIG_ID_ID);
        return ret;
      }
    }

    Data decode(int segUid, uint32_t id, bool *success = nullptr) const {
      auto& mapId2Data = segTableId2Data[segUid];
      auto iteF = mapId2Data.find(id & DIG_ID_ID);
      if (iteF == mapId2Data.end()) {
        if (success) *success = false;
        return {0};
      } else {
        if (success) *success = true;
        Data ret = {0};
        ret.value = iteF->second;
        //printf("@@DBG decode: id 0x%X, value 0x%lX %ld\n", id & DIG_ID_ID, ret.value, ret.sampleCount);
        return ret;
      }
    }

  private:
    DigIdCodec(const DigIdCodec&) = delete;
    DigIdCodec(DigIdCodec&& ) = delete;
    DigIdCodec() = default;

    Data genData(unsigned char measType, unsigned char ndxVRng, unsigned char ndxIRng, unsigned avgCount, unsigned sampleCount) const {
      Data ret = {0};
      ret.measType= measType;
      ret.ndxVRng = ndxVRng;
      ret.ndxIRng = ndxIRng;
      ret.avgCount = avgCount;
      ret.sampleCount = sampleCount;
      return ret;
    }

    N_BasicTableDerivative::SegUidTable<std::map<uint32_t, uint64_t>> segTableId2Data;
    N_BasicTableDerivative::SegUidTable<std::map<uint64_t, uint32_t>> segTableData2Id;
    N_BasicTableDerivative::SegUidTable<uint32_t>                     segTableId;
  } const *pDummyDigIdCodec = &DigIdCodec::getReference(); //just be used to instantiate the singleton object. Before the initialization process of BasicTable objects, all the objects should be constructed.;

  class SegMeasReader {
  public:
    static void setProperties(UTL_PROPERTY_FLOAT_MUX_PM1D                 const *lprInvalidMeasureValue       ,
                              UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> const *lprMeasureType               ,
                              HCVI_PR_FLOAT_MUX_PM1D                      const *lprMeasureIRange             ,
                              HCVI_PR_FLOAT_MUX_PM1D                      const *lprMeasureVRange             ,
                              HCVI_PR_UNSIGNED_MUX_PM1D                   const *lprMeasureSamples            ,
                              HCVI_PR_UNSIGNED_MUX_PM1D                   const *lprMeasureSamplesAverageCount) {
      prInvalidMeasureValue        = lprInvalidMeasureValue       ;
      prMeasureType                = lprMeasureType               ;
      prMeasureIRange              = lprMeasureIRange             ;
      prMeasureVRange              = lprMeasureVRange             ;
      prMeasureSamples             = lprMeasureSamples            ;
      prMeasureSamplesAverageCount = lprMeasureSamplesAverageCount;
    }

    SegMeasReader(uint32_t fwChnMaxDepth, uint32_t userReqNumWords = 0)
      : fwChnMaxDepth(fwChnMaxDepth), userReqNumWords(userReqNumWords), mapInfo(NUM_CHANNELS_PER_BOARD_HCVI + 1, MeasChnInfo{}) {}

    //return the max SAMPLE_CNT of input pins
    uint32_t read(const utl_IPinML& segPins, Core::HWContext &hwc, Core::Register &reg, bool *isAccuOptmz = nullptr);

    // Info for fw channels
    struct FwChnInfo {
      uint32_t numSamples;
      uint32_t avgCount;
      VI_MEASURE_TYPE type;
      double lsbV;
      double lsbI;

      void updateByDigId(const int segUid, const uint32_t digId);
    };

    using FwChnInfoMap = std::map<uint32_t, FwChnInfo>; //key: chn1Base

    // Info for user pins
    // concern MASTER or INDEPENDENT channels only.
    struct MeasChnInfo {
      //capture results are complete or broken.
      bool           bComplete;
      //all related fw resources
      Core::Resource fwRsrcs;
      Core::Resource vRelevantRsrc; //MV rsrc. It could be empty.
      uint32_t chn1Base  ;    //1-based channel number
      int      gangFactor;
      double   invalidValue;
      uint32_t numSamples;    //the number of sample "pairs". ex: V V V, I I I, and V I V I V I are all 3.
      VI_MEASURE_TYPE type;   //user-requested measure type
      uint32_t avgCount;
      double   lsbV;
      double   lsbI;

      //1-base
      bool isInGangConfiguration(unsigned chn) const {
        auto const& vectOffset = ChannelGangMgr::getGangOffsetList(gangFactor);
        for (auto offset: vectOffset)
          if (chn == offset + chn1Base) return true;
        return false;
      }

      static MeasChnInfo createIncompleteInfo(const Core::Resource &fwRsrcs, uint32_t pinChannel, int gangFactor, double invalidValue) {
        return  MeasChnInfo {
          false,
          fwRsrcs,
          PLACEHOLDER::HCVI_EMPTY_RESOURCE,
          pinChannel,
          gangFactor,
          invalidValue,
          0,
        };
      }
    };

    uint32_t                               getNumWordsOfReadback() const { return numWordsOfReadback; }
    uint32_t                               getUserReqNumWords() const { return userReqNumWords; }
    uint32_t                               getMaxChnDepth() const { return fwChnMaxDepth; }
    const std::vector<MeasChnInfo>&        getMeasChnInfoMap() const {return mapInfo; }
    const FwChnInfoMap&                    getFwChnInfoArr() const { return mapFwChnInfo; }
    uint32_t                               get_RDSIZE() const { return numWordsOfReadback; }
    const Cosmos::ArrayOfInt&              getDataArr() const { return dataArr; }  //the content is 31-bit integer. The caller would extend it to 32 bits if need.

    uint32_t getNumSamplesOfReadback(const MeasChnInfo& info) const  {
      if (numWordsOfReadback == 0)
        return 0;

      uint32_t numWordsPerSample = 1;
      for (Core::RsrcItemIter rItr(info.fwRsrcs); !rItr.atEnd(); ++rItr) {
        Core::ResourceItem const &rsrcItem = rItr.getFirstResourceItem();
        const uint32_t fwChn1Base = rsrcItem2RelativeChannel(rsrcItem) + 1;
        auto iteF = mapFwChnInfo.find(fwChn1Base);
        if (iteF == mapFwChnInfo.end()) continue;
        if (iteF->second.type == VI_MEASURE_V_I)
          numWordsPerSample = 2;
      }

      //don't count the header
      uint32_t validNumSamples = (numWordsOfReadback - 1) / numWordsPerSample;
      return validNumSamples < info.numSamples ? validNumSamples : info.numSamples;
    }

  protected:
    bool cleanAtomicMeasure(const utl_IPinML& segPins);
    void updateMeasInfoByDigId(const utl_IPinML& segPins, Core::HWContext &hwc, Core::Register &reg);
    void updateMeasInfoByCacheForOptmize(const utl_IPinML& segPins);
    void updateMeasInfoZeroSampleCount(const utl_IPinML& segPins);
    void readFromDdr        (const utl_IPinML& segPins, Core::HWContext &hwc, Core::Register &reg);
    void readFromAccumulator(const utl_IPinML& segPins, Core::HWContext &hwc, Core::Register &reg);
    void updateNumWordsOfReadback(bool setToZero = false);
    int  toSegChn1Base(int chn1Base) const { return (chn1Base - 1) % NUM_CHANNELS_PER_SEGMENT_HCVI + 1; }

  private:
    Core::Resource                  allFwRsrcs; //the related fw resources of the user pins
    std::map<uint32_t, uint32_t>    mapRegSampleCnt; //key: fw channel (1-base), value: SAMPLE_CNT
    std::vector<MeasChnInfo>        mapInfo; //key: channel (1-base)
    FwChnInfoMap                    mapFwChnInfo;
    Cosmos::ArrayOfInt              dataArr; //the data layout is identical to DDR memory layout. See above.
    const uint32_t                  fwChnMaxDepth;
    const uint32_t                  userReqNumWords; // 0 for ignoring. Otherwise, the size of return FloatM2D.
    uint32_t                        numWordsOfReadback = 0;

    static UTL_PROPERTY_FLOAT_MUX_PM1D                 const *prInvalidMeasureValue       ;
    static UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> const *prMeasureType               ;
    static HCVI_PR_FLOAT_MUX_PM1D                      const *prMeasureIRange             ;
    static HCVI_PR_FLOAT_MUX_PM1D                      const *prMeasureVRange             ;
    static HCVI_PR_UNSIGNED_MUX_PM1D                   const *prMeasureSamples            ;
    static HCVI_PR_UNSIGNED_MUX_PM1D                   const *prMeasureSamplesAverageCount;
  };

  UTL_PROPERTY_FLOAT_MUX_PM1D                 const *SegMeasReader::prInvalidMeasureValue        = nullptr;
  UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> const *SegMeasReader::prMeasureType                = nullptr;
  HCVI_PR_FLOAT_MUX_PM1D                      const *SegMeasReader::prMeasureIRange              = nullptr;
  HCVI_PR_FLOAT_MUX_PM1D                      const *SegMeasReader::prMeasureVRange              = nullptr;
  HCVI_PR_UNSIGNED_MUX_PM1D                   const *SegMeasReader::prMeasureSamples             = nullptr;
  HCVI_PR_UNSIGNED_MUX_PM1D                   const *SegMeasReader::prMeasureSamplesAverageCount = nullptr;


  void SegMeasReader::FwChnInfo::updateByDigId(const int segUid, const uint32_t digId) {
    auto const data  = DigIdCodec::getReference().decode(segUid, digId & DIG_ID_ID);
    type       = (data.measType & 0b011) == 0b011 ? VI_MEASURE_V_I :
      (data.measType & 0b011) == 0b010 ? VI_MEASURE_V   :
      (data.measType & 0b111) == 0b001 ? VI_MEASURE_I   :
      VI_MEASURE_UNDEFINED;

    numSamples = data.sampleCount;
    avgCount   = data.avgCount;
    lsbV = getMVLsbByRegVal(data.ndxVRng);
    lsbI = getMILsbByRegVal(data.ndxIRng);
  }

  bool SegMeasReader::cleanAtomicMeasure(const utl_IPinML& segPins) {
    bool isAtomic = true;
    bool usedChn[NUM_CHANNELS_PER_BOARD_HCVI] = {false};
    for (utl_IPinMLIter piter = segPins.Begin() ; !piter.End() ; ++piter) {
      const Core::ResourceItem& rsrcItem = piter->GetTesterBusResourceItem();
      const int ch = rsrcItem2RelativeChannel(rsrcItem); //0 based
      if (usedChn[ch]) continue;
      usedChn[ch] = true;
      isAtomic &= atomicMeasTable[rsrcItem];
      atomicMeasTable[rsrcItem] = false;
    }

    return isAtomic;
  }

  void SegMeasReader::updateMeasInfoByCacheForOptmize(const utl_IPinML& segPins) {
    UsedChannelRecord chUseTracker;
    for (utl_IPinMLIter piter = segPins.Begin() ; !piter.End() ; ++piter) {
      const utl_PinSRec &pinSRec = *piter;
      const int instance(pinSRec.GetInstance());
      Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

      if (!chUseTracker.insert(rsrcItem))
        continue;

      const uint32_t chn1Base    = rsrcItem2RelativeChannel(rsrcItem) + 1;
      const int gangFactor       = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
      const double invalidValue  = (PLACEHOLDER::isSim() && !LtxUnitTestProgram) ? HCVI_INVALID_MEASURE_VALUE_USER_PROGRAM_ON_SIM : prInvalidMeasureValue->GetCache(instance);

      const auto& triggerInfo = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggerInfo(rsrcItem);
      const Core::Resource& fwRsrcs = triggerInfo.fwLst;
      bool bComplete = PLACEHOLDER::TriggerDiscardTracker::getInstance().isGoodCaptureReslt(rsrcItem);

      if (!bComplete) {
        MeasChnInfo &&info = MeasChnInfo::createIncompleteInfo(fwRsrcs, chn1Base, gangFactor, invalidValue);
        mapInfo[chn1Base] = info;
        continue;
      }

      const VI_MEASURE_TYPE type = prMeasureType->GetCache(instance);
      const double lsbV = getMVLsbByUserVal(prMeasureVRange->GetCache(instance));
      const double lsbI = getMILsbByUserVal(prMeasureIRange->GetCache(instance), gangFactor);

      //optimization happened (a, b) => (1, a * b)
      const uint32_t avgCount    = prMeasureSamplesAverageCount->GetCache(instance) * prMeasureSamples->GetCache(instance);
      const uint32_t numSamples  = 1;

      const MeasChnInfo& info = {
        true,
        fwRsrcs,
        triggerInfo.vRelevantRsrc,
        chn1Base,
        gangFactor,
        invalidValue,
        numSamples,
        type,
        avgCount,
        lsbV,
        lsbI
      };
      mapInfo[chn1Base] = info;

      for (Core::RsrcItemIter rItr(fwRsrcs); !rItr.atEnd(); ++rItr) {
        const uint32_t fwChn1Base = rsrcItem2RelativeChannel(rItr.getFirstResourceItem()) + 1;
        FwChnInfo& fwChnInfo = mapFwChnInfo[fwChn1Base];
        fwChnInfo.numSamples = info.numSamples;
        fwChnInfo.avgCount   = info.avgCount;
        fwChnInfo.lsbV       = info.lsbV;
        fwChnInfo.lsbI       = info.lsbI;
      }
    }
  }

  void SegMeasReader::updateMeasInfoZeroSampleCount(const utl_IPinML& segPins) {
    UsedChannelRecord chUseTracker;
    for (utl_IPinMLIter piter = segPins.Begin() ; !piter.End() ; ++piter) {
      const utl_PinSRec &pinSRec = *piter;
      const int instance(pinSRec.GetInstance());
      Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

      if (!chUseTracker.insert(rsrcItem))
        continue;

      const uint32_t chn1Base    = rsrcItem2RelativeChannel(rsrcItem) + 1;
      const int gangFactor       = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
      const double invalidValue  = (PLACEHOLDER::isSim() && !LtxUnitTestProgram) ? HCVI_INVALID_MEASURE_VALUE_USER_PROGRAM_ON_SIM : prInvalidMeasureValue->GetCache(instance);
      const Core::Resource& fwRsrcs = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggerInfo(rsrcItem).fwLst;

      MeasChnInfo &&info = MeasChnInfo::createIncompleteInfo(fwRsrcs, chn1Base, gangFactor, invalidValue);
      mapInfo[chn1Base] = info;
    }
  }

  void SegMeasReader::updateMeasInfoByDigId(const utl_IPinML &segPins, Core::HWContext &hwc, Core::Register &reg) {

    //Read the DIG_ID of each fw channel first.
    Core::Resource const &rsrc(segPins.GetFilteredTesterBusResource());
    Core::SegmentRsrcIter segItr(rsrc);
    reg.setResource(segItr.getFirstResourceItem());
    constexpr uint32_t idSz = 1u;
    const uint32_t maxChn1Base = mapRegSampleCnt.rbegin()->first;
    Cosmos::ArrayOfInt digIdArr( toSegChn1Base(maxChn1Base) * idSz);

    //read DIG_ID from DDR memory. Loop to recover from dma interrupt
    if (PLACEHOLDER::isSim()) {
      for (Core::RsrcItemIter rItr(allFwRsrcs); !rItr.atEnd(); ++rItr) {
        Core::ResourceItem const &rsrcItem = rItr.getFirstResourceItem();

        const uint32_t chn1Base = rsrcItem2RelativeChannel(rsrcItem) + 1;
        if (mapRegSampleCnt[chn1Base] == 0) continue;

        const int segChn0Base = toSegChn1Base(chn1Base) - 1;
        reg.setResource(rsrcItem);
        digIdArr[segChn0Base] = reg.read(DIG_ID) & DIG_ID_ID;

      }
    }

    else {
      constexpr int tryLimit = 3;
      for (int i = 0; i < tryLimit; ++i) {
        try {
          //read capture data: it's necessary to set 0 to DDRDAT_P for specifying RDSIZE
          reg.write(RDSIZE, RDSIZE_ENABLE_WE | RDSIZE_ENABLE |
                    RDSIZE_VAL_WE    | (idSz & RDSIZE_VAL) << RDSIZE_VAL_OFFSET);
          reg.write(DDRDAT_P, DDRDAT_P_ADR_RESET << DDRDAT_P_ADR_OFFSET);
          reg.dmaRead(DDRDAT, digIdArr);
          Cosmos::BaseException::clearException();
          break;
        }
        catch (LTXC::Cosmos::DmaInterrupt& err) {
          if (i == tryLimit - 1) {
            err.prependDetail("DmaInterupt retried "+std::to_string(tryLimit)+" times", true);
            throw err;
          }
        }
      }
    }

    for (auto const& val: mapRegSampleCnt) {
      if (val.second == 0) continue;
      const uint32_t chn1Base = val.first;
      const uint32_t segChn0Base = toSegChn1Base(chn1Base) - 1;
      const uint32_t digId = digIdArr[segChn0Base];
      const int segUid(segItr.getRegisterBus().getUid());
      mapFwChnInfo[chn1Base].updateByDigId(segUid, digId);
    }

    UsedChannelRecord chUseTracker;
    for (utl_IPinMLIter piter = segPins.Begin() ; !piter.End() ; ++piter) {
      const utl_PinSRec &pinSRec = *piter;
      const int instance(pinSRec.GetInstance());
      Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

      if (!chUseTracker.insert(rsrcItem))
        continue;

      const uint32_t chn1Base    = rsrcItem2RelativeChannel(rsrcItem) + 1;
      const int gangFactor       = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
      const double invalidValue  = (PLACEHOLDER::isSim() && !LtxUnitTestProgram) ? HCVI_INVALID_MEASURE_VALUE_USER_PROGRAM_ON_SIM : prInvalidMeasureValue->GetCache(instance);

      const auto& triggerInfo = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggerInfo(rsrcItem);
      const Core::Resource& fwRsrcs = triggerInfo.fwLst;
      bool bComplete = PLACEHOLDER::TriggerDiscardTracker::getInstance().isGoodCaptureReslt(rsrcItem);

      //Broken capture results
      if (!bComplete) {
        MeasChnInfo &&info = MeasChnInfo::createIncompleteInfo(fwRsrcs, chn1Base, gangFactor, invalidValue);
        mapInfo[chn1Base] = info;
        continue;
      }

      MeasChnInfo infoResult = {
        true,
        fwRsrcs,
        triggerInfo.vRelevantRsrc,
        chn1Base,
        gangFactor,
        invalidValue,
        std::numeric_limits<uint32_t>::max(),
        triggerInfo.measType,
      };

      //iterate all fwRsrcs to get the minimal sample count
      //get the lsbI from vIrrelevantRsrc
      //get the lsbV from vRelevantRsrc
      std::vector<uint32_t> vRelevantChn;    //0 or 1 element
      std::vector<uint32_t> vIrrelevantChns; //0 or many elements.
      for (Core::RsrcItemIter rItr(fwRsrcs); !rItr.atEnd(); ++rItr) {
        const uint32_t fwChn1Base = rsrcItem2RelativeChannel(rItr.getFirstResourceItem()) + 1;
        const FwChnInfo& fwChnInfo = mapFwChnInfo[fwChn1Base];
        infoResult.numSamples = std::min(fwChnInfo.numSamples, infoResult.numSamples);

        if (*rItr == triggerInfo.vRelevantRsrc)
          vRelevantChn.push_back(fwChn1Base);
        else
          vIrrelevantChns.push_back(fwChn1Base);
      }

      //it may be V_I, V, VDIFF or I_VDIFF. However, the lsbI in I_VDIFF might not relevant to this user pin.
      //lsbI will be updated later if vIrrelevantChn is not empty.
      if (vRelevantChn.size()) {
        const FwChnInfo& fwChnInfo = mapFwChnInfo[vRelevantChn.front()];
        infoResult.lsbV = fwChnInfo.lsbV;
        infoResult.lsbI = fwChnInfo.lsbI;
        infoResult.avgCount = fwChnInfo.avgCount;
      }
      if (vIrrelevantChns.size()) {
        const FwChnInfo& fwChnInfo = mapFwChnInfo[vIrrelevantChns.front()];
        infoResult.lsbI = fwChnInfo.lsbI;
        infoResult.avgCount = fwChnInfo.avgCount;
      }

      mapInfo[chn1Base] = infoResult;
    } //end of pin-loop
  }

  void SegMeasReader::updateNumWordsOfReadback(bool setToZero) {
    if (setToZero) {
      numWordsOfReadback = 0;
      return;
    }

    uint32_t maxFwChnNumWords = 0;

    for (auto &item: mapFwChnInfo) {
      const auto& info = item.second;
      maxFwChnNumWords = std::max(maxFwChnNumWords, info.numSamples * ((info.type == VI_MEASURE_V_I) ? 2 : 1));
    }

    maxFwChnNumWords += 1; //DIG_ID header
    //select the min
    numWordsOfReadback = std::min(maxFwChnNumWords, fwChnMaxDepth);
    if (userReqNumWords != 0)
      numWordsOfReadback = std::min(userReqNumWords + 1, numWordsOfReadback);
  }

  void SegMeasReader::readFromDdr(const utl_IPinML& segPins, Core::HWContext &hwc, Core::Register &reg) {
    //get the segment resource.
    Core::Resource const &rsrc(segPins.GetFilteredTesterBusResource());
    Core::SegmentRsrcIter segItr(rsrc);
    reg.setResource(segItr.getFirstResourceItem());

    constexpr int doNotUseRdSize = 0;
    auto funDmaRead = [&reg](Cosmos::ArrayOfInt& readArr, int rdSize, int ddrOffset = 0) -> void {
      //read measurement data from DDR memory. Loop to recover from dma interrupt
      constexpr int tryLimit = 3;
      constexpr unsigned disableRDSIZE = RDSIZE_ENABLE_WE | (RDSIZE_ENABLE_RESET << RDSIZE_ENABLE_OFFSET) | RDSIZE_VAL_WE | (RDSIZE_VAL_RESET << RDSIZE_VAL_RESET);
      constexpr unsigned enableRDSIZE  = RDSIZE_ENABLE_WE | RDSIZE_ENABLE;
      const unsigned valRdSize = (rdSize == 0) ? disableRDSIZE : (enableRDSIZE  | RDSIZE_VAL_WE | (rdSize & RDSIZE_VAL) << RDSIZE_VAL_OFFSET);
      if (rdSize != 0)
        ddrOffset = 0; //read capture data: it's necessary to set 0 to DDRDAT_P for specifying RDSIZE

      for (int i = 0; i < tryLimit; ++i) {
        try {
          //read capture data: it's necessary to set 0 to DDRDAT_P for specifying RDSIZE
          reg.write(RDSIZE, valRdSize);
          reg.write(DDRDAT_P, (ddrOffset & DDRDAT_P_ADR) << DDRDAT_P_ADR_OFFSET);
          reg.dmaRead(DDRDAT, readArr);
          Cosmos::BaseException::clearException();
          break;
        }
        catch (LTXC::Cosmos::DmaInterrupt& err) {
          if (i == tryLimit - 1) {
            err.prependDetail("DmaInterupt retried "+std::to_string(tryLimit)+" times", true);
            throw err;
          }
        }
      }
    };

    if (PLACEHOLDER::isSim() || mapFwChnInfo.size() != 1) {
      funDmaRead(dataArr, get_RDSIZE());
    }

    //read the only one channel seperately.
    else {
      const unsigned segChn0Base = toSegChn1Base(mapFwChnInfo.cbegin()->first) - 1;
      const unsigned ddrOffset = segChn0Base * fwChnMaxDepth;
      Cosmos::ArrayOfInt dataReadRef(dataArr.getBuffer() + segChn0Base * get_RDSIZE(), numWordsOfReadback, false); //reference array
      funDmaRead(dataReadRef, doNotUseRdSize, ddrOffset);
    }
  }

  void SegMeasReader::readFromAccumulator(const utl_IPinML& segPins, Core::HWContext &hwc, Core::Register &reg) {
    UsedChannelRecord chUseTracker;
    for (utl_IPinMLIter piter = segPins.Begin() ; !piter.End() ; ++piter) {
      const utl_PinSRec &pinSRec = *piter;
      Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

      if (!chUseTracker.insert(rsrcItem))
        continue;

      const int channel = rsrcItem2RelativeChannel(rsrcItem) + 1;
      auto const& info = mapInfo[channel];

      if (info.numSamples == 0) continue;

      //Facilitate accessing 1D dataArr with 2D approach.
      const uint32_t fwRDSIZE = get_RDSIZE();
      int (*pdataArr)[fwRDSIZE] = (int (*)[fwRDSIZE])dataArr.getBuffer();

      //index 0: insert 0 as dummy DIG_ID
      for (Core::RsrcItemIter rItr(info.fwRsrcs); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& fwRsrcItem = rItr.getFirstResourceItem();
        const int fwChn1Base = rsrcItem2RelativeChannel(fwRsrcItem) + 1;
        const int segChn0Base = toSegChn1Base(fwChn1Base) - 1;
        pdataArr[segChn0Base][0] = 0;
      }

      //leave the garbage data as contents
      if (!info.bComplete)
        continue;

      //index 1: MV
      if (info.type == VI_MEASURE_V) {
        const Core::ResourceItem& fwRsrcItem = info.vRelevantRsrc.getFirstResourceItem();
        const int fwChn1Base = rsrcItem2RelativeChannel(fwRsrcItem) + 1;
        const int segChn0Base = toSegChn1Base(fwChn1Base) - 1;
        FwChnInfo& fwChnInfo = mapFwChnInfo[fwChn1Base];
        reg.setResource(fwRsrcItem);
        pdataArr[segChn0Base][1] = reg.read(DIG_MV_DATA) & DIG_MV_DATA_DATA;
        fwChnInfo.lsbV = info.lsbV;
        fwChnInfo.type = info.type;
      }
      //index 1: MI
      else if (info.type == VI_MEASURE_I) {
        for (Core::RsrcItemIter rItr(info.fwRsrcs); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem& fwRsrcItem = rItr.getFirstResourceItem();
          const int fwChn1Base = rsrcItem2RelativeChannel(fwRsrcItem) + 1;
          const int segChn0Base = toSegChn1Base(fwChn1Base) - 1;
          FwChnInfo& fwChnInfo = mapFwChnInfo[fwChn1Base];
          reg.setResource(fwRsrcItem);
          pdataArr[segChn0Base][1] = reg.read(DIG_MI_DATA) & DIG_MI_DATA_DATA;
          fwChnInfo.lsbI = info.lsbI;
          fwChnInfo.type = info.type;
        }
      }
      //VI_MEASURE_V_I cannot happen in accumulator optimization!
    }
  }

  uint32_t SegMeasReader::read(const utl_IPinML& segPins, Core::HWContext &hwc, Core::Register &reg, bool *isAccuOptmz) {

    //reset
    if (isAccuOptmz) *isAccuOptmz = false;
    //mapInfo.clear();
    dataArr.clear();
    allFwRsrcs.clear();

    uint32_t maxRegSampleCount = 0;
    unsigned maxChnNum = 0;
    const bool isAtomic = cleanAtomicMeasure(segPins);
    allFwRsrcs = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggeredFwRsrcs(segPins);

    //1st loop, read measure information and calculate RDSIZE
    for (Core::RsrcItemIter rItr(allFwRsrcs); !rItr.atEnd(); ++rItr) {
      Core::ResourceItem const &rsrcItem = rItr.getFirstResourceItem();

      reg.setResource(rsrcItem);
      const uint32_t chn1Base    = rsrcItem2RelativeChannel(rsrcItem) + 1;
      const uint32_t numSamples  = reg.read(SAMPLE_CNT) & SAMPLE_CNT_VAL;
      maxRegSampleCount = std::max(maxRegSampleCount, numSamples);
      mapRegSampleCnt[chn1Base] = numSamples;
      maxChnNum = std::max(maxChnNum, chn1Base);
    }

    if (maxRegSampleCount == 0) {
      updateMeasInfoZeroSampleCount(segPins);
      updateNumWordsOfReadback(true); //set to zero
      return 0;
    }

    //update the info of each channel by cache or DIG_ID
    if (isAtomic && maxRegSampleCount == 1) {
      updateMeasInfoByCacheForOptmize(segPins);
    }
    else {
      updateMeasInfoByDigId(segPins, hwc, reg);
    }

    updateNumWordsOfReadback();

    //resize space for dmaRead
    const unsigned maxSegChnNum = toSegChn1Base(maxChnNum);
    dataArr.resize(numWordsOfReadback * maxSegChnNum);

    //optimization
    //readFromAccumulator takes 45us for 16 RegRead
    //readFromDdr takes 18us for 1 reg.dmaRead and 2 reg.write
    //if the number of channels to be read is less than half of a segment it is faster to read the accumulated value from the register
    //and if the number of channels to be read is half of the segment or more it is faster to read the accumulated value from the DDR.
    bool isAccumulatorAdoptForAtomic(PLACEHOLDER::isSim() || (!PLACEHOLDER::isSim() && mapFwChnInfo.size() < 8));
    if (maxRegSampleCount == 1 && isAccumulatorAdoptForAtomic && isAtomic) {
      if (isAccuOptmz) *isAccuOptmz = true;
      readFromAccumulator(segPins, hwc, reg);
    }
    else
      readFromDdr(segPins, hwc, reg);

    return maxRegSampleCount;
  }

  class MTSegReadbackSamples: public Cosmos::FutureData {
  public:
    static void setProperties(HCVI_PR_TIMEOUT                                   *lprTimeout            ,
                              UTL_PROPERTY_FLOAT_MUX_PM1D                 const *lprInvalidMeasureValue,
                              UTL_PROPERTY_FLOAT_MUX_PM1D                       *lprLastMeasureVValue  ,
                              UTL_PROPERTY_FLOAT_MUX_PM1D                       *lprLastMeasureIValue  )
    {
      prTimeout             = lprTimeout            ;
      prInvalidMeasureValue = lprInvalidMeasureValue;
      prLastMeasureVValue   = lprLastMeasureVValue  ;
      prLastMeasureIValue   = lprLastMeasureIValue  ;
    }

    MTSegReadbackSamples(const utl_IPinML                                 &allPins,
                         const std::vector<std::pair<double *, double *>> &vectResultPtrs,
                         const Core::Resource                             &segRsrcs,
                         const int                                         resultNumSamples,
                         bool                                              childThread = true)
    : eState(childThread ? eINIT : eREADY)
    , atomicState(eState)
    , segPins(allPins)
    , vectResultPtrs(vectResultPtrs)
    , segRsrcs(segRsrcs)
    , resultNumSamples(resultNumSamples) // results.GetSize(1) (results is the FloatM2D return array, the value)
    , parentHwc(Core::HWContext::getCurrentThreadHWContext())
    , sitesParent(parentHwc.getSites())
    {
      segPins.FilterToTesterBusRsrc(segRsrcs);
    }

    void UserCode() override;

    //called by the main thread
    void SetReadyToRun() {
      eState = eREADY;
      atomicState.store(eState, std::memory_order_relaxed); //no synchronization is required.
      atomicState.notify_one();
    }

    //called by the main thread
    void SetAbortIfNotRun() {
      if (eState != eREADY) {
        eState = eABORT;
        atomicState.store(eState, std::memory_order_relaxed); //no synchronization is required.
        atomicState.notify_one();
      }
    }

    void CheckForErrors() {
      if (hasException()) {
        if (getBaseException() != NULL)
          UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
          UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else
          UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in MTSegReadbackSamples");
      }
    }

    ~MTSegReadbackSamples() override = default;

  private:
    enum EState {eINIT, eREADY, eABORT};
    EState              eState;      //accessed by main thread only
    std::atomic<EState> atomicState; //cross threads
    utl_IPinML segPins;
    // the underlying pointers of the FloatM2D results, which is from results[site].GetPointers(&begin, &end)
    const std::vector<std::pair<double *, double *>>& vectResultPtrs; // beginning ptr: vectResultPtrs[site].first, end ptr: vectResultPtrs[site].second
    const Core::Resource segRsrcs; // the concerned resources
    const int resultNumSamples;    // results.GetSize(1) (results is the FloatM2D return array, the value)
    Core::HWContext& parentHwc;
    const Cosmos::BitMask sitesParent;

    static HCVI_PR_TIMEOUT                                   *prTimeout                   ;
    static UTL_PROPERTY_FLOAT_MUX_PM1D                 const *prInvalidMeasureValue       ;
    static UTL_PROPERTY_FLOAT_MUX_PM1D                       *prLastMeasureVValue         ;
    static UTL_PROPERTY_FLOAT_MUX_PM1D                       *prLastMeasureIValue         ;
  };

  HCVI_PR_TIMEOUT                    *MTSegReadbackSamples::prTimeout              = nullptr;
  UTL_PROPERTY_FLOAT_MUX_PM1D  const *MTSegReadbackSamples::prInvalidMeasureValue  = nullptr;
  UTL_PROPERTY_FLOAT_MUX_PM1D        *MTSegReadbackSamples::prLastMeasureVValue    = nullptr;
  UTL_PROPERTY_FLOAT_MUX_PM1D        *MTSegReadbackSamples::prLastMeasureIValue    = nullptr;

  void MTSegReadbackSamples::UserCode() {
    DO_PROFILE(Profiler p ("MTSegReadbackSamples::UserCode"));

    //make sure the sites are identical to the parent hwc
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const bool runningInParent(&hwc == &parentHwc);
    if (!runningInParent) {
      hwc.usDelay().clear();      // Clear any remnants from threads delay.
      if (sitesParent != hwc.getSites())
        Core::ResourceManager::Reference().setCurrThreadSiteMask(sitesParent);
    }

    //blocked until atomicState is not equal to eINIT
    atomicState.wait(eINIT, std::memory_order_relaxed);
    // while (atomicState.load(std::memory_order_relaxed) == eINIT)
    //     ;
    if (atomicState.load(std::memory_order_acquire) == eABORT)
      return;

    // prepare variables
    Core::Register &reg(hwc.getRegister());
    Core::Resource const& triggerPortARsrcs = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggeredFwRsrcs(segPins);
    Core::Resource const& timedoutPortARsrcs = waitForCaptureBusy(triggerPortARsrcs, static_cast<int>(prTimeout->GetCache() * 1.0e6));

    utl_IPinMLIter      piter;

    //check if timed out
    bool timeout(timedoutPortARsrcs.hasIntersect(segRsrcs));
    if (timeout && PLACEHOLDER::isSim())
      timeout = false;
    if (timeout) {
      PLACEHOLDER::BrutalAbortCapture("(HCVI/VI_PR_READ_MEASURE_SAMPLES)").executeAbort(segPins, false);
      PLACEHOLDER::BrutalAbortCapture("(HCVI/VI_PR_READ_MEASURE_SAMPLES)").checkCaptureAbort(reg, segRsrcs);
      const int numSamples = resultNumSamples;

      for (piter = segPins.Begin() ; !piter.End() ; ++piter) {
        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
          std::ostringstream stm;
          stm << "Time-out because busy at capturing (HCVI/VI_PR_READ_MEASURE_SAMPLES)\n"
              << "Return values set to invalid values\n";
          UTL_ReportExtValidationWarning(stm.str().c_str());
        }

        // fill in invalid data if the return array is initialized.
        const int instance(piter->GetInstance());
        const double invalidValue  = (PLACEHOLDER::isSim() && !LtxUnitTestProgram) ? HCVI_INVALID_MEASURE_VALUE_USER_PROGRAM_ON_SIM : prInvalidMeasureValue->GetCache(instance);
        SITE site(piter->GetSite());

        double *ptr = vectResultPtrs[site].first + piter->GetPinIndex() * numSamples;
        for (int i = 0; i < numSamples; ++i) {
          *ptr = invalidValue;
          ++ptr;
        }
      }
      return;
    }

    Core::ResourceItem const &firstRsrcItem(segRsrcs.getFirstResourceItem());
    reg.setResource(firstRsrcItem);
    const uint32_t fwChnMaxDepth = DDR_CH_OFFSET_OFFSET_RESET >> DDR_CH_OFFSET_OFFSET_OFFSET;

    //read the measure results from DDR
    SegMeasReader measReader(fwChnMaxDepth, resultNumSamples);
    auto& mapInfo = measReader.getMeasChnInfoMap();
    auto& mapFwChnInfo = measReader.getFwChnInfoArr();
    auto& dataArr = measReader.getDataArr();
    bool isAccuOptmz = false; //is accumulator optimization?
    measReader.read(segPins, hwc, reg, &isAccuOptmz);
    const uint32_t fwRDSIZE = measReader.get_RDSIZE();
    const uint32_t userReqNumWords = measReader.getUserReqNumWords();

    //check overflow/underflow
    reg.setResource(firstRsrcItem);

    //fill in return array
    std::vector<const utl_PinSRec*> completeChn(NUM_CHANNELS_PER_BOARD_HCVI, &utl_PinSRec::NullPinSRec());//key: chn0Base, value: piter
    for (piter = segPins.Begin() ; !piter.End() ; ++piter) {
      Core::ResourceItem const &rsrcItem(piter->GetTesterBusResourceItem());
      const int instance = piter->GetInstance();
      const int channel = rsrcItem2RelativeChannel(rsrcItem) + 1;
      const int chn0Base = channel - 1;
      const auto& info = mapInfo[channel];

      SITE site(piter->GetSite());
      double *valPtr = vectResultPtrs[site].first;
      const unsigned S2DNdxOffset = piter->GetPinIndex() * userReqNumWords;

      auto checkTriggerError = [&reg](const Core::ResourceItem& rsrcItem) -> bool {
        reg.setResource(rsrcItem);
        return reg.read(SAMPLE_CNT) & SAMPLE_CNT_DIG_TR_ERR;
      };

      auto fillInvalidValue = [&valPtr, &S2DNdxOffset, &info](unsigned beg, unsigned end, unsigned step) {
        for (unsigned i = beg; i < end; i += step)
          valPtr[S2DNdxOffset + i] = info.invalidValue;
      };

      auto policy = [](unsigned userNdx, bool bUserMVMI, bool bFwMVMI) -> unsigned {
        if (bUserMVMI == bFwMVMI) return userNdx + 1;
        else if (bUserMVMI && !bFwMVMI) return (userNdx >> 1) + 1;
        else return (userNdx << 1) + 1;
      };

      auto isMVMI = [](VI_MEASURE_TYPE type) -> bool {
        return type == VI_MEASURE_I_VDIFF || type == VI_MEASURE_V_I;
      };

      auto fillValueVX = [isMVMI, policy, &mapFwChnInfo, &dataArr, &valPtr, &S2DNdxOffset, &info, &fwRDSIZE] (unsigned beg, unsigned end, unsigned step) -> double {
        //Facilitate accessing 1D dataArr with 2D approach.
        int (*pdataArr)[fwRDSIZE] = (int (*)[fwRDSIZE])dataArr.getBuffer();
        const Core::ResourceItem& fwRsrcItem = info.vRelevantRsrc.getFirstResourceItem();
        const int fwChn0Base = rsrcItem2RelativeChannel(fwRsrcItem);
        const int segChn0Base = fwChn0Base % NUM_CHANNELS_PER_SEGMENT_HCVI;
        const auto& fwInfo = mapFwChnInfo.find(fwChn0Base + 1)->second;
        double val = 0.0;
        const bool bUserMVMI = isMVMI(info.type);
        const bool bFwMVMI   = isMVMI(fwInfo.type);
        for (unsigned i = beg; i < end; i += step) {
          unsigned ndx = policy(i, bUserMVMI, bFwMVMI);
          int32_t dac = pdataArr[segChn0Base][ndx];
          val = valPtr[S2DNdxOffset + i] = !skipSmpOvfUnfCheck && (dac & SAMPLE_OVF_UNF_BIT) ?
            info.invalidValue :
            extendMvDacSignedBit(dac) * info.lsbV / info.avgCount;
        }
        return val;
      };

      auto fillValueIX = [isMVMI, policy, &mapFwChnInfo, &dataArr, &valPtr, &S2DNdxOffset, &info, &fwRDSIZE] (unsigned beg, unsigned end, unsigned step) -> double {
        //Facilitate accessing 1D dataArr with 2D approach.
        int (*pdataArr)[fwRDSIZE] = (int (*)[fwRDSIZE])dataArr.getBuffer();
        double val = 0.0;
        std::vector<int> vectIFwChn0Base;
        std::vector<int> vectFwMVMI;
        for (Core::RsrcItemIter rItr(info.fwRsrcs); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem& fwRsrcItem = rItr.getFirstResourceItem();
          const int fwChn0Base = rsrcItem2RelativeChannel(fwRsrcItem);
          const auto& fwInfo = mapFwChnInfo.find(fwChn0Base + 1)->second;
          if (fwInfo.type == VI_MEASURE_V || fwInfo.type == VI_MEASURE_VDIFF) continue;
          if (!info.isInGangConfiguration(fwChn0Base + 1)) continue;
          vectIFwChn0Base.push_back(fwChn0Base);
          vectFwMVMI.push_back(isMVMI(fwInfo.type));
        }

        const bool bUserMVMI = isMVMI(info.type);
        for (unsigned i = beg; i < end; i += step) {
          bool smpOvfUnf = false;
          int64_t dacI = 0; // need 31 + 2 bits space. The dac is 31-bit length and the max gang factor is 4 (2-bit).
          for (unsigned iFw = 0; iFw < vectIFwChn0Base.size(); ++iFw) {
            unsigned ndx = policy(i, bUserMVMI, vectFwMVMI[iFw]);
            const int segChn0Base = vectIFwChn0Base[iFw] % NUM_CHANNELS_PER_SEGMENT_HCVI;
            int32_t  dac = pdataArr[segChn0Base][ndx];
            if (!skipSmpOvfUnfCheck && (dac & SAMPLE_OVF_UNF_BIT)) {
              smpOvfUnf = true;
              break;
            }
            dacI += extendMiDacSignedBit(dac);
          }
          val = valPtr[S2DNdxOffset + i] = smpOvfUnf ? info.invalidValue : dacI * info.lsbI / info.avgCount;
        }
        return val;
      };

      //if a duplicate channel, just copy the saved result.
      // auto dupInfo = completeChn[chn0Base];
      // if (dupInfo != &utl_PinSRec::NullPinSRec()) {
      //     auto& piterFrom = dupInfo;
      //     SITE siteFrom(piterFrom->GetSite());
      //     FloatS1DRef tmpRefFrom(results[siteFrom]);
      //     *viter = tmpRefFrom[piterFrom->GetPinIndex()];

      //     continue;
      // }
      // else {
      //     completeChn[chn0Base] = piter;
      // }
      auto dupInfo = completeChn[chn0Base];
      if (dupInfo != &utl_PinSRec::NullPinSRec()) {
        auto& piterFrom = dupInfo;
        SITE siteFrom(piterFrom->GetSite());
        const double *valPtrFrom = vectResultPtrs[siteFrom].first;
        const unsigned S2DNdxOffsetFrom = piterFrom->GetPinIndex() * userReqNumWords;
        for (unsigned i = 0; i < userReqNumWords; ++i)
          valPtr[S2DNdxOffset + i] = valPtrFrom[S2DNdxOffsetFrom + i];
        continue;
      } else {
        completeChn[chn0Base] = piter;
      }

      //No sample
      if (info.numSamples == 0) {
        fillInvalidValue(0, userReqNumWords, 1);
        continue;
      }

      uint32_t trig = 0;
      const bool invalidAccuValInSim = PLACEHOLDER::isSim() && isAccuOptmz; //in sim, the content of accumulators are garbage.
      const uint32_t reqNumSamples = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggerInfo(rsrcItem).reqSampleCnt;
      const uint32_t conceredNumSamples = std::min(reqNumSamples, measReader.getNumSamplesOfReadback(info));

      for (Core::RsrcItemIter rItr(info.fwRsrcs); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& fwRsrcItem = rItr.getFirstResourceItem();
        const int fwChn0Base = rsrcItem2RelativeChannel(fwRsrcItem);
        if (checkTriggerError(fwRsrcItem)) trig |= 1 << fwChn0Base;
      }

      //corrupted data
      if (!info.bComplete) {
        fillInvalidValue(0, userReqNumWords, 1);
        continue;
      }

      if (info.type == VI_MEASURE_V) {
        double lastValV = info.invalidValue;
        if (invalidAccuValInSim) {
          fillInvalidValue(0, userReqNumWords, 1);
        } else if (trig) {
          fillInvalidValue(0, userReqNumWords, 1);
        } else {
          lastValV = fillValueVX(0, conceredNumSamples, 1);
          fillInvalidValue(conceredNumSamples, userReqNumWords, 1); //padding if need
        }
        prLastMeasureVValue->SetCache(instance, lastValV);
      }
      else if (info.type == VI_MEASURE_I) {
        double lastValI = info.invalidValue;
        if (invalidAccuValInSim || trig) {
          fillInvalidValue(0, userReqNumWords, 1);
        } else {
          lastValI = fillValueIX(0, conceredNumSamples, 1);
          fillInvalidValue(conceredNumSamples, userReqNumWords, 1); //padding if need
        }
        if (lastValI != prLastMeasureIValue->GetCache(instance))
          prLastMeasureIValue->SetCache(instance, lastValI);
      }
      else if (info.type == VI_MEASURE_V_I) {
        double lastValV = info.invalidValue;
        double lastValI = info.invalidValue;
        //MV
        if (invalidAccuValInSim || trig) {
          fillInvalidValue(0, userReqNumWords, 2);
        } else {
          lastValV = fillValueVX(0, conceredNumSamples << 1, 2);
          fillInvalidValue(conceredNumSamples << 1, userReqNumWords, 2); //padding if need
        }
        prLastMeasureVValue->SetCache(instance, lastValV);

        //MI
        if (invalidAccuValInSim || trig) {
          fillInvalidValue(1, userReqNumWords, 2);
        } else {
          lastValI = fillValueIX(1, conceredNumSamples << 1, 2);
          fillInvalidValue((conceredNumSamples << 1) + 1, userReqNumWords, 2); //padding if need
        }
        prLastMeasureIValue->SetCache(instance, lastValI);
      }
      else {}
    }

    // *pend = std::chrono::steady_clock::now();
  }

  class MTSegReadbackAverage: public Cosmos::FutureData {
  public:
    static void setProperties(HCVI_PR_TIMEOUT                                   *lprTimeout            ,
                              UTL_PROPERTY_FLOAT_MUX_PM1D                 const *lprInvalidMeasureValue,
                              UTL_PROPERTY_FLOAT_MUX_PM1D                       *lprLastMeasureVValue  ,
                              UTL_PROPERTY_FLOAT_MUX_PM1D                       *lprLastMeasureIValue  )
    {
      prTimeout             = lprTimeout            ;
      prInvalidMeasureValue = lprInvalidMeasureValue;
      prLastMeasureVValue   = lprLastMeasureVValue  ;
      prLastMeasureIValue   = lprLastMeasureIValue  ;
    }

    MTSegReadbackAverage(const utl_IPinML                                 &allPins,
                         const std::vector<std::pair<double *, double *>> &vectResultPtrs,
                         const Core::Resource                             &segRsrcs,
                         bool                                              childThread = true)
      : eState(childThread ? eINIT : eREADY)
      , atomicState(eState)
      , segPins(allPins)
      , vectResultPtrs(vectResultPtrs)
      , segRsrcs(segRsrcs)
      , parentHwc(Core::HWContext::getCurrentThreadHWContext())
      , sitesParent(parentHwc.getSites())
    {
      segPins.FilterToTesterBusRsrc(segRsrcs);
    }

    void UserCode() override;

    //called by the main thread
    void SetReadyToRun() {
      eState = eREADY;
      atomicState.store(eState, std::memory_order_relaxed); //no synchronization is required.
      atomicState.notify_one();
    }

    //called by the main thread
    void SetAbortIfNotRun() {
      if (eState != eREADY) {
        eState = eABORT;
        atomicState.store(eState, std::memory_order_relaxed); //no synchronization is required.
        atomicState.notify_one();
      }
    }

    void CheckForErrors() {
      if (hasException()) {
        if (getBaseException() != NULL)
          UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
          UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else
          UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in MTSegReadbackAverage");
      }
    }

    ~MTSegReadbackAverage() override = default;

  private:
    enum EState {eINIT, eREADY, eABORT};
    EState              eState;      //accessed by main thread only
    std::atomic<EState> atomicState; //cross threads
    utl_IPinML segPins;
    // the underlying pointers of the FloatM1D results, which is from results[site].GetPointers(&begin, &end)
    const std::vector<std::pair<double *, double *>>& vectResultPtrs; // beginning ptr: vectResultPtrs[site].first, end ptr: vectResultPtrs[site].second
    const Core::Resource segRsrcs; // the concerned resources
    Core::HWContext& parentHwc;
    const Cosmos::BitMask sitesParent;

    static HCVI_PR_TIMEOUT                                   *prTimeout                   ;
    static UTL_PROPERTY_FLOAT_MUX_PM1D                 const *prInvalidMeasureValue       ;
    static UTL_PROPERTY_FLOAT_MUX_PM1D                       *prLastMeasureVValue         ;
    static UTL_PROPERTY_FLOAT_MUX_PM1D                       *prLastMeasureIValue         ;
  };

  HCVI_PR_TIMEOUT                    *MTSegReadbackAverage::prTimeout              = nullptr;
  UTL_PROPERTY_FLOAT_MUX_PM1D  const *MTSegReadbackAverage::prInvalidMeasureValue  = nullptr;
  UTL_PROPERTY_FLOAT_MUX_PM1D        *MTSegReadbackAverage::prLastMeasureVValue    = nullptr;
  UTL_PROPERTY_FLOAT_MUX_PM1D        *MTSegReadbackAverage::prLastMeasureIValue    = nullptr;

  void MTSegReadbackAverage::UserCode() {
    DO_PROFILE(Profiler p ("MTSegReadbackAverage::UserCode"));

    //make sure the sites are identical to the parent hwc
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const bool runningInParent(&hwc == &parentHwc);
    if (!runningInParent) {
      hwc.usDelay().clear();      // Clear any remnants from threads delay.
      if (sitesParent != hwc.getSites())
        Core::ResourceManager::Reference().setCurrThreadSiteMask(sitesParent);
    }

    //blocked until atomicState is not equal to eINIT
    atomicState.wait(eINIT, std::memory_order_relaxed);
    // while (atomicState.load(std::memory_order_relaxed) == eINIT)
    //     ;
    if (atomicState.load(std::memory_order_acquire) == eABORT)
      return;

    // prepare variables
    Core::Register &reg(hwc.getRegister());
    Core::Resource const& triggerPortARsrcs = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggeredFwRsrcs(segPins);
    Core::Resource const& timedoutPortARsrcs = waitForCaptureBusy(triggerPortARsrcs, static_cast<int>(prTimeout->GetCache() * 1.0e6));

    utl_IPinMLIter      piter;

    auto getPinResultPtr = [this](const utl_PinSRec& pinSRec) -> double * {
      return vectResultPtrs[pinSRec.GetSite()].first + pinSRec.GetPinIndex();
    };

    //check if timed out
    bool timeout(timedoutPortARsrcs.hasIntersect(segRsrcs));
    if (timeout && PLACEHOLDER::isSim())
      timeout = false;
    if (timeout) {
      PLACEHOLDER::BrutalAbortCapture("(HCVI/VI_PR_READ_MEASURE_AVERAGE)").executeAbort(segPins, false);
      PLACEHOLDER::BrutalAbortCapture("(HCVI/VI_PR_READ_MEASURE_AVERAGE)").checkCaptureAbort(reg, segRsrcs);

      for (piter = segPins.Begin() ; !piter.End() ; ++piter) {
        const utl_PinSRec &pinSRec = *piter;
        const int instance(pinSRec.GetInstance());

        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
          std::ostringstream stm;
          stm << "Time-out because busy at capturing (HCVI/VI_PR_READ_MEASURE_AVERAGES)\n"
              << "Return values set to invalid values\n";
          UTL_ReportExtValidationWarning(stm.str().c_str());
        }

        // fill in invalid data if the return array is initialized.
        const double invalidValue  = (PLACEHOLDER::isSim() && !LtxUnitTestProgram) ? HCVI_INVALID_MEASURE_VALUE_USER_PROGRAM_ON_SIM : prInvalidMeasureValue->GetCache(instance);
        *getPinResultPtr(pinSRec) = invalidValue;

      }
      return;
    }

    Core::ResourceItem const &firstRsrcItem(segRsrcs.getFirstResourceItem());
    reg.setResource(firstRsrcItem);
    const uint32_t fwChnMaxDepth = DDR_CH_OFFSET_OFFSET_RESET >> DDR_CH_OFFSET_OFFSET_OFFSET;

    //read the measure results from DDR
    SegMeasReader measReader(fwChnMaxDepth);
    auto& mapInfo = measReader.getMeasChnInfoMap();
    auto& mapFwChnInfo = measReader.getFwChnInfoArr();
    auto& dataArr = measReader.getDataArr();
    bool isAccuOptmz; //is accumulator optimization?
    measReader.read(segPins, hwc, reg, &isAccuOptmz);
    const uint32_t fwRDSIZE = measReader.get_RDSIZE();

    //check overflow/underflow
    reg.setResource(firstRsrcItem);

    //fill in return array
    std::vector<const utl_PinSRec*> completeChn(NUM_CHANNELS_PER_BOARD_HCVI, &utl_PinSRec::NullPinSRec());//key: chn0Base, value: piter
    for (piter = segPins.Begin() ; !piter.End() ; ++piter) {
      const utl_PinSRec &pinSRec = *piter;
      double *pResult = getPinResultPtr(pinSRec);

      Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());
      const int chn1Base = rsrcItem2RelativeChannel(rsrcItem) + 1;
      const int chn0Base = chn1Base - 1;
      const auto& info = mapInfo[chn1Base];
      const int instance = piter->GetInstance();
      const uint32_t reqNumSamples = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggerInfo(rsrcItem).reqSampleCnt;
      const uint32_t concerendNumSamples = std::min(reqNumSamples, measReader.getNumSamplesOfReadback(info));

      //sample count: 19 bits;
      //dac: 30 bits;
      // so for a single channel, 64 bits are enough to store the sum of dac value.
      // the bool of the return is true if and only if OvfUnf happens.
      auto calChnDacSum = [&fwRDSIZE, &dataArr, concerendNumSamples](unsigned chn0Base, unsigned swBeginNdx, unsigned step) -> std::pair<int64_t, bool> {
        //Facilitate accessing 1D dataArr with 2D approach.
        int (*pdataArr)[fwRDSIZE] = (int (*)[fwRDSIZE])dataArr.getBuffer();
        int64_t dacSum = 0;
        const int segChn0Base = chn0Base % NUM_CHANNELS_PER_SEGMENT_HCVI;
        for (unsigned count = 0; count < concerendNumSamples; ++count) {
          //the mask for MV and MI are identical. it's OK to use the one function named MV for both cases.
          static_assert(DIG_MI_DATA_DATA == DIG_MV_DATA_DATA, "");
          const int dac = pdataArr[segChn0Base][swBeginNdx + 1 + step * count];
          if (!skipSmpOvfUnfCheck && (dac & SAMPLE_OVF_UNF_BIT))
            return {dacSum, true};
          dacSum += extendMvDacSignedBit(dac); //ignore the header
        }
        return {dacSum, false};
      };

      auto isMVMI = [](VI_MEASURE_TYPE type) -> bool {
        return type == VI_MEASURE_I_VDIFF || type == VI_MEASURE_V_I;
      };

      auto calAvgV = [isMVMI, &mapFwChnInfo, &calChnDacSum, &info, concerendNumSamples]() -> double {
        const Core::ResourceItem& fwRsrcItem = info.vRelevantRsrc.getFirstResourceItem();
        const int fwChn0Base = rsrcItem2RelativeChannel(fwRsrcItem);
        const auto& fwInfo = mapFwChnInfo.find(fwChn0Base + 1)->second;
        const bool bIsMVMI = isMVMI(fwInfo.type);

        auto calRes = calChnDacSum(fwChn0Base, 0, bIsMVMI ? 2 : 1);
        double ret = calRes.second ? info.invalidValue : (calRes.first * info.lsbV) / info.avgCount / concerendNumSamples;
        return ret;
      };

      auto calAvgI = [isMVMI, &mapFwChnInfo, &calChnDacSum, &info, concerendNumSamples]() -> double {
        std::vector<int> vectIFwChn0Base;
        std::vector<int> vectFwMVMI;
        for (Core::RsrcItemIter rItr(info.fwRsrcs); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem& fwRsrcItem = rItr.getFirstResourceItem();
          const int fwChn0Base = rsrcItem2RelativeChannel(fwRsrcItem);
          const auto& fwInfo = mapFwChnInfo.find(fwChn0Base + 1)->second;
          if (fwInfo.type == VI_MEASURE_V) continue;
          if (!info.isInGangConfiguration(fwChn0Base + 1)) continue;
          vectIFwChn0Base.push_back(fwChn0Base);
          vectFwMVMI.push_back(isMVMI(fwInfo.type));
        }

        int64_t dacSum = 0;
        for (unsigned iFw = 0; iFw < vectIFwChn0Base.size(); ++iFw) {
          std::pair<int64_t, bool> calRes;
          if (vectFwMVMI[iFw])
            calRes = calChnDacSum(vectIFwChn0Base[iFw], 1, 2);
          else
            calRes = calChnDacSum(vectIFwChn0Base[iFw], 0, 1);
          //OvfUnf detected. No more work
          if (calRes.second) return info.invalidValue;
          dacSum += calRes.first;
        }
        const double ret = (dacSum * info.lsbI) / info.avgCount /  concerendNumSamples;
        return ret;
      };
      auto checkTriggerError = [&reg](const Core::ResourceItem& rsrcItem) -> bool {
        reg.setResource(rsrcItem);
        return reg.read(SAMPLE_CNT) & SAMPLE_CNT_DIG_TR_ERR;
      };

      //if a duplicate channel, just copy the saved result.
      auto dupInfo = completeChn[chn0Base];
      if (dupInfo != &utl_PinSRec::NullPinSRec()) {
        auto& piterFrom = dupInfo;
        *pResult = *getPinResultPtr(*piterFrom);
        continue;
      } else {
        completeChn[chn0Base] = piter;
      }

      //No sample
      if (info.numSamples == 0) {
        *pResult = info.invalidValue;
        continue;
      }

      //channel used as index should be 0-base.
      //if overflow or underflow, set the content to invalid value.
      uint32_t trig = false;
      const bool invalidAccuValInSim = PLACEHOLDER::isSim() && isAccuOptmz; //in sim, the content of accumulators are garbage.

      //detect overpower
      for (Core::RsrcItemIter rItr(info.fwRsrcs); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& fwRsrcItem = rItr.getFirstResourceItem();
        const int fwChn0Base = rsrcItem2RelativeChannel(fwRsrcItem);
        if (checkTriggerError(fwRsrcItem)) trig |= 1 << fwChn0Base;
      }

      //corrupted data
      if (!info.bComplete) {
        *pResult = info.invalidValue;
        continue;
      }

      if (info.type == VI_MEASURE_V) {
        double avg = 0.0;
        if (invalidAccuValInSim || trig)
          avg = info.invalidValue;
        else
          avg = calAvgV();

        prLastMeasureVValue->SetCache(instance, avg);
        *pResult = avg;
      } else if (info.type == VI_MEASURE_I) {
        double avg = 0.0;
        if (invalidAccuValInSim || trig)
          avg = info.invalidValue;
        else
          avg = calAvgI();

        prLastMeasureIValue->SetCache(instance, avg);
        *pResult = avg;
      }
      // an MV comes first and then an MI follows. Once either avgV or avgI is invalid, the return is invalid value.
      else if (info.type == VI_MEASURE_V_I) {
        double avgV = 0.0, avgI = 0.0;
        bool isInvalid = false;

        //MV
        if (invalidAccuValInSim || trig) {
          isInvalid |= true;
          avgV = info.invalidValue;
        } else
          avgV = calAvgV();

        prLastMeasureVValue->SetCache(instance, avgV);

        //MI
        if (invalidAccuValInSim || trig) {
          isInvalid |= true;
          avgI = info.invalidValue;
        } else
          avgI = calAvgI();

        prLastMeasureIValue->SetCache(instance, avgI);

        *pResult = isInvalid ? info.invalidValue : avgV * avgI;
      }
      else { }
    }
  }

} //end of namespace

namespace LTXC {
  namespace PHX_HCVI {
    void MeasureHelperInterface::setProperties(UTL_PROPERTY_FLOAT_MUX_PM1D                 const *prInvalidMeasureValue       ,
                                               UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> const *prMeasureType               ,
                                               HCVI_PR_FLOAT_MUX_PM1D                      const *prMeasureIRange             ,
                                               HCVI_PR_FLOAT_MUX_PM1D                      const *prMeasureVRange             ,
                                               HCVI_PR_UNSIGNED_MUX_PM1D                   const *prMeasureSamples            ,
                                               HCVI_PR_UNSIGNED_MUX_PM1D                   const *prMeasureSamplesAverageCount,
                                               HCVI_PR_TIMEOUT                                   *prTimeout                   ,
                                               UTL_PROPERTY_FLOAT_MUX_PM1D                       *prLastMeasureVValue         ,
                                               UTL_PROPERTY_FLOAT_MUX_PM1D                       *prLastMeasureIValue         )
    {
      SegMeasReader::setProperties(prInvalidMeasureValue       ,
                                   prMeasureType               ,
                                   prMeasureIRange             ,
                                   prMeasureVRange             ,
                                   prMeasureSamples            ,
                                   prMeasureSamplesAverageCount);

      MTSegReadbackSamples::setProperties(prTimeout            ,
                                          prInvalidMeasureValue,
                                          prLastMeasureVValue  ,
                                          prLastMeasureIValue  );

      MTSegReadbackAverage::setProperties(prTimeout            ,
                                          prInvalidMeasureValue,
                                          prLastMeasureVValue  ,
                                          prLastMeasureIValue  );
    }

  }
}

HCVI_PR_MEASURE_INITIALIZE::HCVI_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_INT_PINML(propertyId, description),
  prMgr(nullptr),
  prForceVRange(nullptr),
  prForceIRange(nullptr),
  prMeasureVRange(nullptr),
  prMeasureIRange(nullptr),
  prInvalidMeasureValue(nullptr),
  prMeasureSamples(nullptr),
  prMeasureSamplesAverageCount(nullptr),
  prMeasureDelay(nullptr),
  prMeasureMode(nullptr),
  prAccuracy(nullptr),
  prMeasureType(nullptr),
  prLastMeasureVValue(nullptr),
  prLastMeasureIValue(nullptr),
  prHSConnectMode(nullptr)
{
    // Intentionally left blank
}

bool HCVI_PR_MEASURE_INITIALIZE::Validate(const utl_IPinML& pins, int const &value) const
{
  Profiler p ("HCVI_PR_MEASURE_INITIALIZE::Validate");

  ExitState retState;
  retState += checkNoSlave(pins, "Slave pin is illegal (HCVI/VI_PR_MEASURE_INITIALIZE)");

  auto CheckAwgIdleForAny = [&pins, this]() -> bool {
    Core::Resource const &rsrcs = pins.GetFilteredTesterBusResource();
    Core::Resource busyRsrcs = PLACEHOLDER::detectAllAwgBusyRsrcs(rsrcs);
    Core::Resource concernedRsrc(rsrcs);
    concernedRsrc &= busyRsrcs;

    if (concernedRsrc.empty()) {
        return true;
    }

    unsigned numError(0);
    StringS activePinsStr;
    for (utl_IPinMLIter pinIter(pins.Begin()); !pinIter.End(); ++pinIter) {
      const utl_PinSRec &pinSRec = *pinIter;
      // skip irrelevant pin
      const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());
      if (concernedRsrc.isExclusive(rsrcItem)) continue;

        // illegal - report user pin index
        if (numError) {
            activePinsStr += ", ";
        }

        activePinsStr += rsrcItem.getName().c_str();
        ++numError;
    }

    bool ret(true);
    if (numError) {
      ret = false;
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                      "Cannot do InitializeMeasure on a pin that is used by an active waveform.",
                      *prMgr->GetCurrentPins(), NO_SITES,
                      "Active pin resources", activePinsStr,
                      __FILE__, __LINE__);
    }
    return ret;
  };

  retState += CheckAwgIdleForAny();

  return retState.isNoError();
}

void HCVI_PR_MEASURE_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
  Profiler p ("HCVI_PR_MEASURE_INITIALIZE::Write");
  // TODO: Check if required
  // ConBsySegTableChk conBsySegTable; // Need to clear ConBsySegTableChk for writeRegisterThroughSegmentIter

  // Needs to set the following back to default values:
  // MEASURE_TYPE - VI_MEASURE_V
  // MEASURE_MODE - VI_MEASURE_AVERAGE
  // Num User Samples (DIG_CSR) - 1
  // MEASURE_DELAY (DIG_STEP) - 500.0e-9
  // Measure Trigger Delay (DIG_START) - 0.0
  // Invalid Measure Value - UTL_FAIL_VALUE
  // Measure VRange (CH_MMODE) - Set to Force VRange
  // Measure IRange (CH_FMODE) - Set to Force IRange
  // Enable Capture (DIG_CSR) - 0 (no capture enabled)
  // Accuracy - VI_ACCURACY_HIGH
  // Sample Avg Count (DIG_AVG) - 1
  // Last Measure Values cache - UTL_VOID_VALUE
  // SAMPLE_CNT (DIG_CSR) - cleared

  UsedChannelRecord usedChannelRecord;
  std::map<unsigned, Core::Resource> chFmodeMap;  // <CH_FMODE value, resources>
  std::map<unsigned, Core::Resource> chMmodeMap;  // <CH_MMODE value, resources>
  Core::Resource allHwRsrc;                       // All resources to program default values in hw.

  bool rsrcChanged(false);
  for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
    const utl_PinSRec &pinSRec = *piter;
    int instance(pinSRec.GetInstance());
    int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(pinSRec.GetTesterBusResourceItem());

    if (usedChannelRecord.insert(instance)) {

      Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

      // Get Force VRange and IRange, set measure ranges to these values.
      const HwMVRangeInfo mvrng(prForceVRange->GetCache(instance));
      const HwIRangeInfo  irng (prForceIRange->GetCache(instance), gangFactor);

      // FIXME explore ways to avoid writing registers for this ResourceItem that already have the correct value written.

      Core::Resource rsrcAll;
      ChannelGangMgr::getReference().expandRsrc(rsrcAll, rsrcItem);
      rsrcChanged = true;

      // Populate maps with register values based on Force Ranges, not write FI range register under VI_MODE_VM
      unsigned fmodeVal;
      int portAInstance(instance), portBInstance(instance), portABInstance(instance);
      getRelativePortsInstance(instance, portAInstance, portBInstance, portABInstance);
      if (prHSConnectMode->GetCache(portAInstance) != VI_MODE_VM && prHSConnectMode->GetCache(portBInstance) != VI_MODE_VM && prHSConnectMode->GetCache(portABInstance) != VI_MODE_VM) {
        fmodeVal = CH_FMODE_I_RANGE_WE | ((irng.getRegVal() << CH_FMODE_I_RANGE_OFFSET) & CH_FMODE_I_RANGE);
        chFmodeMap[fmodeVal] += rsrcAll;
      }

      unsigned mmodeVal = CH_MMODE_MEAS_GAIN_WE | ((mvrng.getRegVal() << CH_MMODE_MEAS_GAIN_OFFSET) & CH_MMODE_MEAS_GAIN);
      chMmodeMap[mmodeVal] += rsrcAll;

      allHwRsrc += rsrcAll;

      if (!prMeasureType->IsRedundant(instance, prMeasureType->GetInitValue()))
        prMeasureType->SetCache(instance, prMeasureType->GetInitValue());
      if (!prMeasureMode->IsRedundant(instance, prMeasureMode->GetInitValue()))
        prMeasureMode->SetCache(instance, prMeasureMode->GetInitValue());
      if (!prMeasureVRange->IsRedundant(instance, mvrng.getRange()))
        prMeasureVRange->SetCache(instance, mvrng.getRange()); // Set value based on ForceVRange
      if (!prMeasureIRange->IsRedundant(instance, irng.getGangRange()))
        prMeasureIRange->SetCache(instance, irng.getGangRange()); // Set value based on ForceIRange
      if (!prMeasureDelay->IsRedundant(instance, prMeasureDelay->GetInitValue()))
        prMeasureDelay->SetCache(instance, prMeasureDelay->GetInitValue());
      if (!prInvalidMeasureValue->IsRedundant(instance, prInvalidMeasureValue->GetInitValue()))
        prInvalidMeasureValue->SetCache(instance, prInvalidMeasureValue->GetInitValue());
      if (!prMeasureSamples->IsRedundant(instance, prMeasureSamples->GetInitValue()))
        prMeasureSamples->SetCache(instance, prMeasureSamples->GetInitValue());
      if (!prMeasureSamplesAverageCount->IsRedundant(instance, prMeasureSamplesAverageCount->GetInitValue()))
        prMeasureSamplesAverageCount->SetCache(instance, prMeasureSamplesAverageCount->GetInitValue());
      if (!prAccuracy->IsRedundant(instance, prAccuracy->GetInitValue()))
        prAccuracy->SetCache(instance, prAccuracy->GetInitValue());
      if (!prLastMeasureVValue->IsRedundant(instance, prLastMeasureVValue->GetInitValue()))
        prLastMeasureVValue->SetCache(instance, prLastMeasureVValue->GetInitValue());
      if (!prLastMeasureIValue->IsRedundant(instance, prLastMeasureIValue->GetInitValue()))
        prLastMeasureIValue->SetCache(instance, prLastMeasureIValue->GetInitValue());
    }
  }

  if (rsrcChanged) {
    unsigned userSamples(prMeasureSamples->GetInitValue());
    unsigned digStepDelay(0);  // default MEASURE_DELAY is 0 for register value.
    unsigned digStartDelay(0); // default MEASURE_TRIGGER_DELAY is 0 for register value.
    unsigned digAverageValue(prMeasureSamplesAverageCount->GetInitValue() - 1);  // in hw it is 0-based.

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    // Do this first to abort any active capture (no capture enabled is written)
    //Abort and set the sample count for the user pins
    PLACEHOLDER::BrutalAbortCapture("HCVI/VI_MEASURE_INITIALIZE").enableUpdateSampleCnt(userSamples).executeAbort(allHwRsrc);
    //Abort the triggered fw channel which is not related to the user pin.
    //For example, if user pin is ch2, it should abort ch1 also if prior measurement is MVD with testPin = ch2 and refPin = ch1.
    Core::Resource additionalAbortRsrcs = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggeredFwRsrcs(pins);

    additionalAbortRsrcs -= allHwRsrc;
    if (additionalAbortRsrcs.any())
      PLACEHOLDER::BrutalAbortCapture("HCVI/VI_MEASURE_CLEAR").executeAbort(additionalAbortRsrcs);
    PLACEHOLDER::TriggerDiscardTracker::getInstanceNC().discardUserPins(pins);

    unsigned digStepVal(DIG_STEP_DLY_WE | ((digStepDelay << DIG_STEP_DLY_OFFSET) & DIG_STEP_DLY));
    PLACEHOLDER::writeRegisterThroughSegmentIter(allHwRsrc, reg, DIG_STEP, digStepVal);

    unsigned digStartVal((digStartDelay << DIG_START_DLY_OFFSET) & DIG_START_DLY);
    PLACEHOLDER::writeRegisterThroughSegmentIter(allHwRsrc, reg, DIG_START, digStartVal);

    unsigned digAvgVal((digAverageValue << DIG_AVG_COUNT_OFFSET) & DIG_AVG_COUNT);
    PLACEHOLDER::writeRegisterThroughSegmentIter(allHwRsrc, reg, DIG_AVG, digAvgVal);

    // Write the per-range values from the maps
    for (auto const& [val, rsrc] : chFmodeMap) {
      PLACEHOLDER::writeRegisterThroughSegmentIter(rsrc, reg, CH_FMODE, val);
    }

    for (auto const& [val, rsrc] : chMmodeMap) {
      PLACEHOLDER::writeRegisterThroughSegmentIter(rsrc, reg, CH_MMODE, val);
    }
  }
}

void HCVI_PR_MEASURE_INITIALIZE::setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                                               HCVI_PR_FLOAT_MUX_PM1D *lprForceVRange,
                                               HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                                               HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                               HCVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                               UTL_PROPERTY_FLOAT_MUX_PM1D *lprInvalidMeasureValue,
                                               HCVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamples,
                                               HCVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamplesAverageCount,
                                               HCVI_PR_FLOAT_MUX_PM1D *lprMeasureDelay,
                                               UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_MODE> *lprMeasureMode,
                                               UTL_PROPERTY_ENUM_MUX_PM1D<VI_ACCURACY_MODE> *lprAccuracy,
                                               UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *lprMeasureType,
                                               UTL_PROPERTY_FLOAT_MUX_PM1D *lprLastMeasureVValue,
                                               UTL_PROPERTY_FLOAT_MUX_PM1D *lprLastMeasureIValue,
                                               HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode)
{
  prMgr = lprMgr;
  prForceVRange = lprForceVRange;
  prForceIRange = lprForceIRange;
  prMeasureVRange = lprMeasureVRange;
  prMeasureIRange = lprMeasureIRange;
  prInvalidMeasureValue = lprInvalidMeasureValue;
  prMeasureSamples = lprMeasureSamples;
  prMeasureSamplesAverageCount = lprMeasureSamplesAverageCount;
  prMeasureDelay = lprMeasureDelay;
  prMeasureMode = lprMeasureMode;
  prAccuracy = lprAccuracy;
  prMeasureType = lprMeasureType;
  prLastMeasureVValue = lprLastMeasureVValue;
  prLastMeasureIValue = lprLastMeasureIValue;
  prHSConnectMode = lprHSConnectMode;
}

HCVI_PR_MEASURE_CLEAR::HCVI_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_INT_PINML(propertyId, description)
{
    // Intentionally left blank
}

bool HCVI_PR_MEASURE_CLEAR::Validate(const utl_IPinML& pins, int const &value) const
{
  bool ret(true);
  ret += checkNoSlave(pins, "Slave pin is illegal (HCVI/HCVI_PR_MEASURE_CLEAR)");

  return ret;
}

void HCVI_PR_MEASURE_CLEAR::Write(utl_IPinML const &pins, int const &value)
{
  Profiler profiler("HCVI_PR_MEASURE_CLEAR::Write");
  PLACEHOLDER::BrutalAbortCapture("HCVI/VI_MEASURE_CLEAR").executeAbort(pins);
  PLACEHOLDER::TriggerDiscardTracker::getInstanceNC().discardUserPins(pins);
}

HCVI_PR_READ_MEASURE_COUNT::HCVI_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int initVal, int numRsrcPerChannel):
  UTL_PROPERTY_UNSIGNED_MUX_PM1D(propertyId, description, numRsrcPerBucket, initVal, numRsrcPerChannel)
{
    // Intentionally left blank
}

bool HCVI_PR_READ_MEASURE_COUNT::ValidatePins(const utl_IPinML& pins) const
{
  DO_PROFILE(Profiler p ("HCVI_PR_READ_MEASURE_COUNT::ValidatePins"));
  ExitState retState;
  retState += checkNoSlave(pins, "Slave pin is illegal (HCVI/VI_PR_READ_MEASURE_COUNT)");
  // TODO: if needed
  // if (UTL_DRIVER_MANAGER::IsExtendedValidation())
  //   CheckIsOnlyOnePortOfChannel(pins, "HCVI_PR_READ_MEASURE_SAMPLES", false);

  return retState.isNoError();
}

void HCVI_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results)
{
  Profiler p ("HCVI_PR_READ_MEASURE_COUNT::Read");

  // Slave pins are illegal.
  if (!ValidatePins(pins)) return;

  std::map<unsigned, unsigned> mapCountToChannel; // [channel key]=count
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  utl_IPinMLIter piter;
  utl_IRWUnsignedM1DIter viter(results, piter);
  for (piter = pins.Begin() ; !piter.End() ; ++piter) {
    Core::ResourceItem const &rsrcItem(piter->GetTesterBusResourceItem());
    const int instance = piter->GetInstance();
    const unsigned key = instance / NUM_RESOURCES_PER_CHANNEL_HCVI;

    if (auto itr(mapCountToChannel.find(key)); itr != mapCountToChannel.end()) {
      *viter = itr->second;
    } else {
      reg.setResource(rsrcItem);
      unsigned const regVal = reg.read(SAMPLE_CNT);
      unsigned const value = (regVal & SAMPLE_CNT_DIG_TR_ERR) ? GetInitValue() : (regVal & SAMPLE_CNT_VAL) >> SAMPLE_CNT_VAL_OFFSET;
      *viter = value;
      mapCountToChannel[key] = value;
    }
  }
}

//-------------------------------------------------------------------------------
// HCVI_PR_MEASURE_SETUP
//-------------------------------------------------------------------------------
HCVI_PR_MEASURE_SETUP::HCVI_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prMgr(nullptr),
  prMeasureIRange(nullptr),
  prMeasureVRange(nullptr),
  prForceType(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prClampVMin(nullptr),
  prClampVMax(nullptr),
  prForceIRange(nullptr),
  prForceVSetup(nullptr),
  prInvalidMeasureValue(nullptr),
  prMeasureSamples(nullptr),
  prMeasureSamplesAverageCount(nullptr),
  prMeasureDelay(nullptr),
  prMeasureType(nullptr),
  prMeasureMode(nullptr),
  prMeasureTriggerStatusStart(nullptr),
  prMeasureTriggerStatusStep(nullptr),
  prMeasureTrigSyncrefLineStart(nullptr),
  prMeasureTrigSyncrefLineStep(nullptr),
  prConnectSetup(nullptr),
  prRailsMode(nullptr)
{
    // Intentionally left blank
}

void HCVI_PR_MEASURE_SETUP::setProperties(UTL_PROPERTY_MANAGER const                   *lprMgr                        ,
                                          HCVI_PR_FLOAT_MUX_PM1D                       *lprMeasureIRange              ,
                                          HCVI_PR_FLOAT_MUX_PM1D                       *lprMeasureVRange              ,
                                          UTL_PROPERTY_ENUM_MUX_PM1D<VI_ACCURACY_MODE> *lprAccuracy                   ,
                                          HCVI_PR_FORCE_TYPE const                     *lprForceType                  ,
                                          HCVI_PR_FLOAT_MUX_PM1D const                 *lprClampIMin                  ,
                                          HCVI_PR_FLOAT_MUX_PM1D const                 *lprClampIMax                  ,
                                          HCVI_PR_FLOAT_MUX_PM1D const                 *lprClampVMin                  ,
                                          HCVI_PR_FLOAT_MUX_PM1D const                 *lprClampVMax                  ,
                                          HCVI_PR_FLOAT_MUX_PM1D                       *lprForceIRange                ,
                                          HCVI_PR_FORCEV_SETUP                         *lprForceVSetup                ,
                                          UTL_PROPERTY_FLOAT_MUX_PM1D                  *lprInvalidMeasureValue        ,
                                          UTL_PROPERTY_FLOAT_MUX_PM1D                  *lprLastMeasureVValue          ,
                                          UTL_PROPERTY_FLOAT_MUX_PM1D                  *lprLastMeasureIValue          ,
                                          HCVI_PR_UNSIGNED_MUX_PM1D                    *lprMeasureSamples             ,
                                          HCVI_PR_UNSIGNED_MUX_PM1D                    *lprMeasureSamplesAverageCount ,
                                          HCVI_PR_FLOAT_MUX_PM1D                       *lprMeasureDelay               ,
                                          UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE>  *lprMeasureType                ,
                                          UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_MODE>  *lprMeasureMode                ,
                                          HCVI_PR_TRIGGER_STATUS const                 *lprMeasureTriggerStatusStart  ,
                                          HCVI_PR_TRIGGER_STATUS const                 *lprMeasureTriggerStatusStep   ,
                                          UTL_PROPERTY_INT_MUX_PM1D const              *lprMeasureTrigSyncrefLineStart,
                                          UTL_PROPERTY_INT_MUX_PM1D const              *lprMeasureTrigSyncrefLineStep ,
                                          HCVI_PR_CONNECT_SETUP const                  *lprConnectSetup               ,
                                          HCVI_PR_RAILS_MODE const                     *lprRailsMode                  ,
                                          HCVI_PR_GATE_STATE const                     *lprGateState                  ,
                                          HCVI_PR_HS_CONNECT_MODE const                *lprHsConnectMode              )
{
  prMgr                         = lprMgr                        ;
  prMeasureIRange               = lprMeasureIRange              ;
  prMeasureVRange               = lprMeasureVRange              ;
  prAccuracy                    = lprAccuracy                   ;
  prForceType                   = lprForceType                  ;
  prClampIMin                   = lprClampIMin                  ;
  prClampIMax                   = lprClampIMax                  ;
  prClampVMin                   = lprClampVMin                  ;
  prClampVMax                   = lprClampVMax                  ;
  prForceIRange                 = lprForceIRange                ;
  prForceVSetup                 = lprForceVSetup                ;
  prInvalidMeasureValue         = lprInvalidMeasureValue        ;
  prLastMeasureVValue           = lprLastMeasureVValue          ;
  prLastMeasureIValue           = lprLastMeasureIValue          ;
  prMeasureSamples              = lprMeasureSamples             ;
  prMeasureSamplesAverageCount  = lprMeasureSamplesAverageCount ;
  prMeasureDelay                = lprMeasureDelay               ;
  prMeasureType                 = lprMeasureType                ;
  prMeasureMode                 = lprMeasureMode                ;
  prMeasureTriggerStatusStart   = lprMeasureTriggerStatusStart  ;
  prMeasureTriggerStatusStep    = lprMeasureTriggerStatusStep   ;
  prMeasureTrigSyncrefLineStart = lprMeasureTrigSyncrefLineStart;
  prMeasureTrigSyncrefLineStep  = lprMeasureTrigSyncrefLineStep ;
  prConnectSetup                = lprConnectSetup               ;
  prRailsMode                   = lprRailsMode                  ;
  prGateState                   = lprGateState                  ;
  prHsConnectMode               = lprHsConnectMode              ;
}

void HCVI_PR_MEASURE_SETUP::abortCapture(const utl_IPinML& userPins)
{
    DO_PROFILE(Profiler p ("HCVI_PR_MEASURE_SETUP::abortCapture"));

    // Check if a segment has an active capture and if so send the active capture
    // resources a request to abort capturing and then report an error if any of those
    // resources failed to abort the capture

    const unsigned userSamples = prMeasureSamples->GetInitValue();
    PLACEHOLDER::BrutalAbortCapture("HCVI/VI_MEASURE_SETUP").enableUpdateSampleCnt(userSamples).executeAbort(userPins);
    PLACEHOLDER::TriggerDiscardTracker::getInstanceNC().discardUserPins(userPins);
}

void HCVI_PR_MEASURE_SETUP::init(Core::HWContext &hwc)
{
  // This method is to reset the registers and caches relevant to connect activities.
  // list of registers
  // DIG_CSR, DIG_STEP, DIG_START, DIG_AVG, CH_MMODE
  Core::Register &reg(hwc.getRegister());
  const HwMVRangeInfo rangeMVdef(prMeasureVRange->GetInitValue());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);
    reg.setResource(segRsrc);
    reg.write(DIG_CSR, DIG_CSR_ARM_WE   |
                       DIG_CSR_EN_WE    |
                       DIG_CSR_TR_WE    |
                       DIG_CSR_COUNT_WE | (DIG_CSR_COUNT & (DIG_CSR_COUNT_RESET << DIG_CSR_COUNT_OFFSET)));
    reg.write(DIG_STEP, DIG_STEP_DLY_WE | ((DIG_STEP_DLY_RESET << DIG_STEP_DLY_OFFSET) & DIG_STEP_DLY) | DIG_STEP_STEP_WE);
    reg.write(DIG_START, (DIG_START_DLY_RESET << DIG_START_DLY_OFFSET) & DIG_START_DLY);
    reg.write(DIG_AVG, (DIG_AVG_COUNT_RESET << DIG_AVG_COUNT_OFFSET) & DIG_AVG_COUNT);
    reg.write(CH_MMODE, CH_MMODE_MEAS_GAIN_WE | (rangeMVdef.getRegVal() << CH_MMODE_MEAS_GAIN_OFFSET));
    // TODO: consider ganging for MeasureIRange
    for (Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
      const Core::ResourceItem &rItem(rItr->getFirstResourceItem());
      const int gangFactor(ChannelGangMgr::getReference().getGangMultiplier(rItem));
      const int instance(getInstanceFromRsrcItem(rItem));
      prMeasureIRange->SetCache(instance, prMeasureIRange->GetInitValue() * gangFactor); //IClamps should be within MIRange.
      prMeasureVRange->SetCache(instance, prMeasureVRange->GetInitValue());
      prInvalidMeasureValue->SetCache(instance, prInvalidMeasureValue->GetInitValue());
      prMeasureSamples->SetCache(instance, prMeasureSamples->GetInitValue());
      prMeasureSamplesAverageCount->SetCache(instance, prMeasureSamplesAverageCount->GetInitValue());
      prMeasureType->SetCache(instance, prMeasureType->GetInitValue());
      prMeasureMode->SetCache(instance, prMeasureMode->GetInitValue());
      prMeasureDelay->SetCache(instance, prMeasureDelay->GetInitValue());

      prAccuracy->SetCache(instance, prAccuracy->GetInitValue());
      prLastMeasureVValue->SetCache(instance, prLastMeasureVValue->GetInitValue());
      prLastMeasureIValue->SetCache(instance, prLastMeasureIValue->GetInitValue());
    }
  }
}

bool HCVI_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  Profiler p ("HCVI_PR_MEASURE_SETUP::Validate");
  const UTL_VI_MEASURE_SETUP_STRUCT& st = static_cast<const UTL_VI_MEASURE_SETUP_STRUCT&>(value);

  auto checkMeasureType = [this, &st]() -> bool {
    if (st.MeasType != UTL_VOID && !isInArray(HCVI_MEASURE_TYPES, st.MeasType)) {
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                      "Unsupported Measure Type (HCVI/VI_PR_MEASURE_SETUP)",
                      *prMgr->GetCurrentPins(), NO_SITES,
                      "Measure Type", st.MeasType,
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  auto checkClampsIwithinGivenMeasureIRange = [this, &st, &pins]() -> bool {
    bool bRet = true;
    UsedChannelRecord usedChannelRecord;
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter viter(st.Range, pinIter);
    for (pinIter = pins.RBegin(); !pinIter.End(); --pinIter) {
      const int instance = pinIter->GetInstance();
      if (!usedChannelRecord.insert(instance)) continue;

      if (prForceType->GetCache(instance) == VI_FORCE_V) {
        const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();
        const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
        const double userIRange = *viter;
        const double promotedMIRange = HwIRangeInfo(userIRange, gangFactor).getGangRange();
        const double clampIMax = prClampIMax->GetCache(instance);
        const double clampIMin = prClampIMin->GetCache(instance);
        if (promotedMIRange < std::max(clampIMax, -clampIMin)) {
          std::ostringstream stm;
          stm << "Measure IRange must be equal or greater than Active IClamp absolute values in force voltage mode (HCVI/VI_PR_MEASURE_SETUP)";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", (*pinIter).GetPinName()));
          errors.push_back(UTL_ErrorValueInfo("Measure IRange", FloatS(userIRange)));
          errors.push_back(UTL_ErrorValueInfo("IClampMax(ISrc)", FloatS(clampIMax)));
          errors.push_back(UTL_ErrorValueInfo("IClampMin(ISnk)", FloatS(clampIMin)));
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);

          bRet = false;
          continue;
        }
      }
    }
    return bRet;
  };

  auto checkClampsVwithinGivenMeasureVRange = [this, &st, &pins]() -> bool {
    bool bRet = true;
    UsedChannelRecord usedChannelRecord;
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter viter(st.Range, pinIter);
    for (pinIter = pins.RBegin(); !pinIter.End(); --pinIter) {
      const int instance = pinIter->GetInstance();
      if (!usedChannelRecord.insert(instance)) continue;

      if (prForceType->GetCache(instance) == VI_FORCE_I) {
        const double userVRange = *viter;
        const double promotedMVRange = HwMVRangeInfo(userVRange).getRange();
        const double clampVMax = prClampVMax->GetCache(instance);
        const double clampVMin = prClampVMin->GetCache(instance);
        if (promotedMVRange < std::max(clampVMax, -clampVMin)) {
          std::ostringstream stm;
          stm << "Measure VRange must be equal or greater than Active VClamp absolute values in force current mode (HCVI/VI_PR_MEASURE_SETUP)";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", (*pinIter).GetPinName()));
          errors.push_back(UTL_ErrorValueInfo("Measure VRange", FloatS(userVRange)));
          errors.push_back(UTL_ErrorValueInfo("VClampMax", FloatS(clampVMax)));
          errors.push_back(UTL_ErrorValueInfo("VClampMin", FloatS(clampVMin)));
          UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);

          bRet = false;
          continue;
        }
      }
    }
    return bRet;
  };

  auto checkMeasureIRangeIn30AMode = [this, &st, &pins]() -> bool {
    bool bRet = true;
    UsedChannelRecord usedChannelRecord;
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter viter(st.Range, pinIter);
    for (pinIter = pins.RBegin(); !pinIter.End(); --pinIter) {
      const int instance = pinIter->GetInstance();
      if (!usedChannelRecord.insert(instance)) continue;

      const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();
      const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
      const double userIRange = *viter;
      const double promotedMIRange = HwIRangeInfo(userIRange, gangFactor).getRange();
      if (promotedMIRange == rangesFI[FI_RANGE_30A].dval) {
        bRet &= check30AmodeAvailable(pinIter, prConnectSetup, prRailsMode);
      }
    }
    return bRet;
  };

  auto checkGateStateForMeasureSetup = [this, &pins]() {
    Core::Resource const &rsrcs = pins.GetFilteredTesterBusResource();
    StringS gatePinStr;
    std::ostringstream ssCacheGate;
    unsigned numError(0);

    for (Core::RsrcItemIter rItr(rsrcs); !rItr.atEnd(); ++rItr) {
      const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
      const int& instance(getInstanceFromRsrcItem(rsrcItem));
      VI_GATE_STATE cacheGate(prGateState->GetCache(instance));
      VI_CONNECT_MODE cacheConnectMode(prHsConnectMode->GetCache(instance));

      // If connect to VI_MODE_VM, the gate state will be force to VI_GATE_OFF_HIZ
      if (cacheConnectMode == VI_MODE_VM) continue;

      if (VI_GATE_ON != cacheGate) {
        if (numError) {
          gatePinStr +=  ", ";    // separate existing message
          ssCacheGate << ", ";    // separate existing message
        }
        gatePinStr += rsrcItem.getName().c_str();
        switch (cacheGate) {
        case VI_GATE_OFF_HIZ: ssCacheGate << "VI_GATE_OFF_HIZ"; break;
        case VI_GATE_OFF_LOZ: ssCacheGate << "VI_GATE_OFF_LOZ"; break;
        default:              ssCacheGate << "Not Supported";   break;
        }
        ++numError;
      }
    }

    if (numError) {
      std::ostringstream stm;
      stm << std::endl << "Starting a measurement that is not GATE_ON for the pin."
          << std::endl << "Not GATE_ON pin resources: " << gatePinStr
          << std::endl << "Existing gate state: " << ssCacheGate.str();
      getFlowInfo(stm);
      UTL_ReportExtValidationWarning(stm.str().c_str());
    }
  };

  auto extendedValidationForMeasDelay = [this, &pins](FloatM1D const &userSetDelay = UTL_VOID, UnsignedM1D const &avgCount = UTL_VOID) {
    bool hasUserDelay(userSetDelay != UTL_VOID);
    bool hasAvgCount(avgCount != UTL_VOID);
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter userSetDelayItr;
    utl_IRUnsignedM1DIter avgCountItr;
    if (hasUserDelay) {
      userSetDelayItr.Install(userSetDelay);
      userSetDelayItr.Install(pinItr);
    }
    if (hasAvgCount) {
      avgCountItr.Install(avgCount);
      avgCountItr.Install(pinItr);
    }

    unsigned numError(0);
    std::ostringstream ssPins;
    std::ostringstream ssSlot;
    std::ostringstream ssChannel;
    std::ostringstream ssMinRequiredDelay;
    std::ostringstream ssUserDelay;
    std::ostringstream ssPromotedDelay;

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      const int instance(pinItr->GetInstance());
      const double minRequiredDelay((hasAvgCount ? *avgCountItr : prMeasureSamplesAverageCount->GetCache(instance)) * VIC_RTC_TICK);
      const double userSetDelay(hasUserDelay ? *userSetDelayItr : prMeasureDelay->GetCache(instance));
      if (userSetDelay < minRequiredDelay) {
        if (numError) {
          ssPins            << ", "; // separate existing message
          ssSlot            << ", "; // separate existing message
          ssChannel         << ", "; // separate existing message
          ssMinRequiredDelay<< ", "; // separate existing message
          ssUserDelay       << ", "; // separate existing message
          ssPromotedDelay   << ", "; // separate existing message
        }
        ssPins << pinItr->GetPinName();
        ssSlot << pinItr->GetBoardSlot();
        ssChannel << pinItr->GetBoardChannel();
        ssMinRequiredDelay << Cosmos::SecondsValue(minRequiredDelay);
        ssUserDelay << Cosmos::SecondsValue(userSetDelay);
        ssPromotedDelay << Cosmos::SecondsValue(minRequiredDelay);
        ++numError;
      }
    }

    if (numError) {
      std::ostringstream stm;
      stm << "The measure delay values are not enough for measurements." << std::endl 
          << "Pins: " << ssPins.str() << std::endl 
          << "Slots: " << ssSlot.str() << std::endl 
          << "Channels: " << ssChannel.str() << std::endl 
          << "The measure delays should be equal to or greater than " << ssMinRequiredDelay.str() << std::endl 
          << "User set measure delays: " << ssUserDelay.str() << std::endl 
          << "The measure delays will be promoted to " << ssPromotedDelay.str() << std::endl;
      getFlowInfo(stm);
      UTL_ReportExtValidationWarning(stm.str().c_str());
    }
  };

  ExitState retState;
  retState += checkNoSlave(pins, "Slave pin is illegal (HCVI/VI_PR_MEASURE_SETUP)");
  retState += checkMeasureType();

  switch (st.Task) {
  case UTL_VI_MEASURE_FILTER_TASK:
    break;
  case UTL_VI_MEASURE_DELAY_TASK: {
    // M1dPortABChecker<> delayChecker(st.Delay, "measure delay");
    // retState += checkPortsHaveTheSameValue(pins, {&delayChecker});
    retState += prMeasureDelay->Validate(pins, st.Delay);
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_TASK: {
    // M1dPortABChecker<> samplesChecker(st.Samples, "measure samples");
    // retState += checkPortsHaveTheSameValue(pins, {&samplesChecker});
    retState += prMeasureSamples->Validate(pins, st.Samples);
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK: {
    // M1dPortABChecker<> samplesAvgCountChecker(st.SamplesAverageCount, "measure samples average count");
    // retState += checkPortsHaveTheSameValue(pins, {&samplesAvgCountChecker});
    retState += prMeasureSamplesAverageCount->Validate(pins, st.SamplesAverageCount);
    break;
  }

  case UTL_VI_MEASURE_VRANGE_TASK: {
    // M1dPortABChecker<> mvrangeChecker(st.Range, "measure vrange", PROMOTE_TYPE::MV_RANGE);
    // retState += checkPortsHaveTheSameValue(pins, {&mvrangeChecker});
    retState += prMeasureVRange->Validate(pins, st.Range);
    retState += checkClampsVwithinGivenMeasureVRange();
    //TODO: add capture busy for V related measurements
    break;
  }
  //MeasureIRange only applies to FV channels. Do NOT validate against FV channels.
  case UTL_VI_MEASURE_IRANGE_TASK: {
    // M1dPortABChecker<> irangeChecker(st.Range, "measure irange", PROMOTE_TYPE::IRANGE);
    // retState += checkPortsHaveTheSameValue(pins, {&irangeChecker});
    retState += prMeasureIRange->Validate(pins, st.Range);
    retState += checkClampsIwithinGivenMeasureIRange();
    retState += checkMeasureIRangeIn30AMode();
    //TODO: add capture busy for I related measurements
    break;
  }
    //VI.MeasureIAverage()
  case UTL_VI_MEASURE_IAVERAGE_TASK:
    //VI.MeasureVAverage()
  case UTL_VI_MEASURE_VAVERAGE_TASK:
    //VI.MeasureISamples()
  case UTL_VI_MEASURE_ISAMPLES_TASK:
    //VI.MeasureVSamples()
  case UTL_VI_MEASURE_VSAMPLES_TASK:
    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
      checkGateStateForMeasureSetup();
      extendedValidationForMeasDelay();
    }
    break;
    //VI.StartMeasure() with 6/7 parameters
  case UTL_VI_MEASURE_START_TASK: {
    retState += prMeasureDelay->Validate(pins, st.Delay);
    retState += prMeasureSamples->Validate(pins, st.Samples);
    retState += st.SamplesAverageCount != UTL_VOID ? prMeasureSamplesAverageCount->Validate(pins, st.SamplesAverageCount) : true;
    if (st.MeasType == VI_MEASURE_I) {
      retState += prMeasureIRange->Validate(pins, st.Range);
      retState += checkClampsIwithinGivenMeasureIRange();
      retState += checkMeasureIRangeIn30AMode();
      // There's an error message from the generic layer stating the MeasureIRange is ignored in FI mode in extendedValidation.
      // Duplicate the error message here for StartMeasure.
      if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        utl_IPinMLIter piter(pins.Begin());
        utl_IRFloatM1DIter viter(st.Range, piter);
        for (; !piter.End(); ++piter) {
          const int instance(piter->GetInstance());
          if (prForceType->GetCache(instance) == VI_FORCE_I) {
            const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(piter->GetTesterBusResourceItem());
            HwIRangeInfo measIRangeInfo(*viter, gangFactor);
            if (fabs(measIRangeInfo.getGangRange() - prForceIRange->GetCache(instance)) > EPSILON) {
              std::ostringstream stm;
              stm << "HCVI_PR_MEASURE_SETUP::Validate() for task UTL_VI_MEASURE_START_TASK.\n"
                  << "pin " << (*piter).GetPinName() << "\n"
                  << "Changing the measure range in force current mode will be ignored for instruments that share the range circuitry between force and measure.",
              UTL_ReportExtValidationWarning(stm.str().c_str());
              break;
            }
          }
        }
      }
    }
    else if (st.MeasType == VI_MEASURE_V) {
      retState += prMeasureVRange->Validate(pins, st.Range);
      retState += checkClampsVwithinGivenMeasureVRange();
    }
  }
    //VI.StartMeasure() with 3 parameters
  case UTL_VI_ATOMIC_MEASURE_START_TASK: {
    retState += prMeasureMode->Validate(pins, st.MeasMode);
    // TODO check awg busy
    for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
      const Core::ResourceItem &rItem(pinItr->GetTesterBusResourceItem());
      const auto &triggerInfo = PLACEHOLDER::TriggerDiscardTracker::getInstance().getTriggerInfo(rItem);
      if (triggerInfo.triggerId != 0) {
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                        "VI.ClearMeasurements() should be called before VI.StartMeasure()",
                        *pinItr,
                        UTL_VOID,
                        __FILE__, __LINE__);
        retState += false;
      }
    }
    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
      extendedValidationForMeasDelay((st.Delay != UTL_VOID ? st.Delay : UTL_VOID), (st.SamplesAverageCount != UTL_VOID ? st.SamplesAverageCount : UTL_VOID));
    }
    break;
  }
  default:
    UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), "Unsupported Task (HCVI/VI_MEASURE_SETUP)",
                    NO_SITES, IntS(st.Task), __FILE__, __LINE__);
    return false; // should never reach here
  }
  return retState.isNoError();
}

void HCVI_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Profiler p ("HCVI_PR_MEASURE_SETUP::Write");
  const UTL_VI_MEASURE_SETUP_STRUCT& st = static_cast<const UTL_VI_MEASURE_SETUP_STRUCT&>(value);

  auto setMeasAtomic = [this, &pins](bool val = true) -> void {
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
      atomicMeasTable[piter->GetTesterBusResourceItem()] = val;
  };

  auto writeMeasRegister = [](Core::Register &reg, const Core::ResourceItem &rItem, VI_MEASURE_TYPE measType, VI_MEASURE_MODE measMode, unsigned samples, unsigned numAvgSamples, double measDelay, double vrange, double irange, bool startTrig, bool stepTrig, unsigned trValue) {
    reg.setResource(rItem);
    // DIG_STEP
    {
      // if measureDelay < 500ns then write 0
      // (measureDelay - 500ns) / 10ns  if >= 0.5 then round up.
      unsigned delayVal(0);
      if (measDelay > VIC_RTC_TICK) {
        delayVal = round((measDelay - VIC_RTC_TICK) / DIG_STEP_LSB);
        // std::cout << "measureDelay: " << measDelay <<" delayVal: " << delayVal << " VIC_RTC_TICK: " << VIC_RTC_TICK << " DIG_STEP_LSB: " << DIG_STEP_LSB << std::endl;
      }
      constexpr unsigned digStartTrig(DIG_STEP_STEP_RESET), digStepTrig(1);
      const unsigned digStepVal(DIG_STEP_DLY_WE  | (delayVal << DIG_STEP_DLY_OFFSET) |
                                DIG_STEP_STEP_WE | ((stepTrig ? digStepTrig : digStartTrig) << DIG_STEP_STEP_OFFSET));
      reg.write(DIG_STEP, digStepVal);
    }
    //DIG_AVG
    {
      reg.write(DIG_AVG, (numAvgSamples - 1) << DIG_AVG_COUNT_OFFSET);
    }
    //Clear DIG_MV_DATA and DIG_MI_DATA OvfUnf
    {
      reg.write(DIG_MV_DATA, DIG_MV_DATA_OVF_UNF);
      reg.write(DIG_MI_DATA, DIG_MI_DATA_OVF_UNF);

    }
    //DIG_CSR and DIG_ID
    {
      constexpr unsigned armValue(1);
      constexpr unsigned captureModeMI(1), captureModeMV(2), captureModeMV_I(3);
      const unsigned treValue(startTrig | stepTrig); // trigger type
      const unsigned sampleCnt (HCVI_MAX_MEASURE_SAMPLES == samples ? 0 : samples); // zero for DIG_CSR.COUNT means 2^18 samples
      const unsigned captureMode = (measType == VI_MEASURE_I) ? captureModeMI :
                                   (measType == VI_MEASURE_V) ? captureModeMV : captureModeMV_I;

      const int segUid(rItem.getRegisterBus().getUid());
      const uint32_t digIdVal = DigIdCodec::getReference().encode(segUid, captureMode, HwMVRangeInfo(vrange).getRegVal(), HwIRangeInfo(irange).getRegVal(), numAvgSamples - 1, sampleCnt);
      reg.write(DIG_ID, digIdVal);

      const unsigned digCsrVal(DIG_CSR_ARM_WE   |  ((armValue    << DIG_CSR_ARM_OFFSET  ) & DIG_CSR_ARM  ) |
                               DIG_CSR_EN_WE    |  ((captureMode << DIG_CSR_EN_OFFSET   ) & DIG_CSR_EN   ) |
                               DIG_CSR_TR_WE    |  ((treValue    << DIG_CSR_TRE_OFFSET  ) & DIG_CSR_TRE  ) |
                                                   ((trValue     << DIG_CSR_TR_OFFSET   ) & DIG_CSR_TR   ) |
                               DIG_CSR_COUNT_WE |  ((sampleCnt   << DIG_CSR_COUNT_OFFSET) & DIG_CSR_COUNT) );
      reg.write(DIG_CSR, digCsrVal);
    }
  };

  auto measureSetup = [&writeMeasRegister](Core::Register &reg, const Core::ResourceItem &rItem, VI_MEASURE_TYPE measType, VI_MEASURE_MODE measMode, unsigned samples, unsigned numAvgSamples, double measDelay, double vrange, double irange, bool isAccuOptimized, bool startTrig = false, bool stepTrig = false, unsigned trValue = DIG_CSR_TR_RESET) {
    if (ChannelGangMgr::getReference().isGanged(rItem) && measType != VI_MEASURE_V) {
      Core::Resource rsrc;
      ChannelGangMgr::getReference().expandRsrc(rsrc, rItem);
      for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        writeMeasRegister(reg, rItr.getFirstResourceItem(), measType, measMode, samples, numAvgSamples, measDelay, vrange, irange, startTrig, stepTrig, trValue);
      }
      const Core::Resource mvRsrc = (measType == VI_MEASURE_V_I) ? rItem : PLACEHOLDER::HCVI_EMPTY_RESOURCE;
      PLACEHOLDER::TriggerDiscardTracker::getInstanceNC().trigger(rItem, rsrc, measType, mvRsrc, 1, samples);
    }
    else {
      writeMeasRegister(reg, rItem, measType, measMode, samples, numAvgSamples, measDelay, vrange, irange, startTrig, stepTrig, trValue);
      PLACEHOLDER::TriggerDiscardTracker::getInstanceNC().trigger(rItem, rItem, measType, rItem, 1, samples);
    }
    PLACEHOLDER::TriggerDiscardTracker::getInstanceNC().SetAccuOptimization(rItem, isAccuOptimized);
  };

  setMeasAtomic(false);

  switch (st.Task) {
  case UTL_VI_MEASURE_DELAY_TASK:
    prMeasureDelay->SetCache(pins, st.Delay);
    break;
  case UTL_VI_MEASURE_SAMPLES_TASK:
    prMeasureSamples->SetCache(pins, st.Samples);
    break;
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
    prMeasureSamplesAverageCount->SetCache(pins, st.SamplesAverageCount);
    break;

  case UTL_VI_MEASURE_VRANGE_TASK: {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    if (isScalarSV(st.Range)) {
      HwMVRangeInfo rangeInfo(st.Range.GetScalarValue());
      const Core::Resource& allRsrcs = pins.GetFilteredTesterBusResource();

      for (Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(CH_MMODE, CH_MMODE_MEAS_GAIN_WE | rangeInfo.getRegVal() << CH_MMODE_MEAS_GAIN_OFFSET);
        hwc.usDelay().wait(reg.getTag(0).get()); // TODO: Workaround to fulush CH_FMODE_I_RANGE write. Wait for FW's reply to fix the 1st incorrect sample issue.
      }
      prMeasureVRange->SetCache(pins, FloatM1D(pins.GetNumPins(), rangeInfo.getRange()));
    }

    else {
      UsedChannelRecord usedChannelRecord;
      utl_IPinMLIter pinIter;
      utl_IRFloatM1DIter viter(st.Range, pinIter);

      for (pinIter = pins.RBegin(); !pinIter.End(); --pinIter) {
        const int instance = pinIter->GetInstance();
        if (!usedChannelRecord.insert(instance)) continue;

        const double userMVRange = *viter;
        HwMVRangeInfo rangeInfo(userMVRange);
        const double promotedMVRange = rangeInfo.getRange();
        if (!prMeasureVRange->IsRedundant(instance, promotedMVRange)) {
          prMeasureVRange->SetCache(instance, promotedMVRange);
          reg.setResource(pinIter->GetTesterBusResourceItem());
          reg.write(CH_MMODE, CH_MMODE_MEAS_GAIN_WE | rangeInfo.getRegVal() << CH_MMODE_MEAS_GAIN_OFFSET);
          hwc.usDelay().wait(reg.getTag(0).get()); // TODO: Workaround to fulush CH_FMODE_I_RANGE write. Wait for FW's reply to fix the 1st incorrect sample issue.
        }
      }
    }
    break;
  }
  //MeasureIRange only applies to FV channels. Do NOT validate against FV channels.
  case UTL_VI_MEASURE_IRANGE_TASK: {
    UsedChannelRecord usedChannelRecord;
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter viter(st.Range, pinIter);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    for (pinIter = pins.RBegin(); !pinIter.End(); --pinIter) {
      const int instance = pinIter->GetInstance();
      if (!usedChannelRecord.insert(instance)) continue;

      //Online help and generic layer: only apply to the channels in FV mode.
      if (prForceType->GetCache(instance) == VI_FORCE_V) {
        const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();
        const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(rsrcItem);
        const double userIRange = *viter;
        const double promotedMIRange = HwIRangeInfo(userIRange, gangFactor).getGangRange();

        if (!prMeasureIRange->IsRedundant(instance, promotedMIRange)) {
          //TODO: register writes for ganging
          //update FW for clampI dac and irange
          reg.setResource(rsrcItem);
          prForceVSetup->updateFwClampIwithNewMeasureIRange(promotedMIRange, reg, instance);
          //update cache
          prMeasureIRange->SetCache(instance, promotedMIRange);
          prForceIRange->SetCache(instance, promotedMIRange);
        }
      }
    }
    break;
  }
    //VI.MeasureIAverage()
  case UTL_VI_MEASURE_IAVERAGE_TASK:
    //VI.MeasureVAverage()
  case UTL_VI_MEASURE_VAVERAGE_TASK:
    //VI.MeasureISamples()
  case UTL_VI_MEASURE_ISAMPLES_TASK:
    //VI.MeasureVSamples()
  case UTL_VI_MEASURE_VSAMPLES_TASK: {
    setMeasAtomic();
    //TODO: only the essential code is implemented. If need more, refer to VI100 idriver.
    UsedChannelRecord usedChannelRecord;
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter viter(st.Range, pinIter);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    const VI_MEASURE_MODE measMode = (st.Task == UTL_VI_MEASURE_IAVERAGE_TASK || st.Task == UTL_VI_MEASURE_VAVERAGE_TASK) ? VI_MEASURE_AVERAGE : VI_MEASURE_SAMPLES;
    const VI_MEASURE_TYPE measType = (st.Task == UTL_VI_MEASURE_IAVERAGE_TASK || st.Task == UTL_VI_MEASURE_ISAMPLES_TASK) ? VI_MEASURE_I : VI_MEASURE_V;

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
      const int instance = pinIter->GetInstance();
      if (!usedChannelRecord.insert(instance)) continue;

      const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();
      const double irange(prMeasureIRange->GetCache(instance));
      const double vrange(prMeasureVRange->GetCache(instance));
      double measureDelay(prMeasureDelay->GetCache(instance));
      unsigned samples(prMeasureSamples->GetCache(instance));
      unsigned numAvgSamples(prMeasureSamplesAverageCount->GetCache(instance));
      //try optimization
      bool isAccuOptimized(determineMeasureFactors(rsrcItem, measMode, samples, numAvgSamples, measureDelay));

      //write registers
      measureSetup(reg, rsrcItem, measType, measMode, samples, numAvgSamples, measureDelay, vrange, irange, isAccuOptimized);

      //update cache
      prMeasureMode->SetCache(instance, measMode);
      prMeasureType->SetCache(instance, measType);

    }
    break;
  }
    //VI.StartMeasure() with 3 parameters
  case UTL_VI_ATOMIC_MEASURE_START_TASK: {
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter modeItr(st.MeasMode, pinItr);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    UsedChannelRecord usedChannelRecord;
    const VI_MEASURE_TYPE measType(st.MeasType);
    for (pinItr = pins.RBegin(); !pinItr.End(); --pinItr) {
      const int instance = pinItr->GetInstance();
      if (!usedChannelRecord.insert(instance)) continue;

      const Core::ResourceItem &masterItem(pinItr->GetTesterBusResourceItem());
      // TODO promote measure delay
      const VI_MEASURE_MODE measMode(static_cast<VI_MEASURE_MODE>(*modeItr));
      const double vrange(prMeasureVRange->GetCache(instance));
      const double irange(prMeasureIRange->GetCache(instance));
      double measDelay(prMeasureDelay->GetCache(instance));
      unsigned samples(prMeasureSamples->GetCache(instance));
      unsigned numAvgSamples(prMeasureSamplesAverageCount->GetCache(instance));
      const bool startTrig(CONNECT_ON == prMeasureTriggerStatusStart->GetCache(instance));
      const bool stepTrig(CONNECT_ON == prMeasureTriggerStatusStep->GetCache(instance));
      const unsigned trValue(startTrig ? prMeasureTrigSyncrefLineStart->GetCache(instance):
                             stepTrig  ? prMeasureTrigSyncrefLineStep->GetCache(instance) : DIG_CSR_TR_RESET);
      bool isAccuOptimized(false);
      if (!stepTrig) { //try optimization
        isAccuOptimized = determineMeasureFactors(masterItem, measMode, samples, numAvgSamples, measDelay);
      }

      measureSetup(reg, masterItem, measType, measMode, samples, numAvgSamples, measDelay, vrange, irange, isAccuOptimized, startTrig, stepTrig, trValue);

      //update cache
      prMeasureMode->SetCache(instance, measMode);
      prMeasureType->SetCache(instance, measType);
    }
    break;
  }
    //VI.StartMeasure() with 6/7 parameters
  case UTL_VI_MEASURE_START_TASK: {
    utl_IPinMLIter        pinItr;
    utl_IREnumM1DIter     modeItr;
    utl_IRFloatM1DIter    rangeItr;
    utl_IRUnsignedM1DIter measSamplesItr;
    utl_IRFloatM1DIter    measDelayItr;
    utl_IRUnsignedM1DIter measAvgSampleCountItr;

    const VI_MEASURE_TYPE measType(st.MeasType);
    const bool hasAvgCnt(UTL_VOID != st.SamplesAverageCount);
    bool bIsAllScalar(false);
    VI_MEASURE_MODE measMode;
    double rangeValue(0.0);
    unsigned samples(0);
    double measDelay(0.0);
    unsigned numAvgSamples(0);

    if (isScalarSV(st.MeasMode) && (isScalarSV(st.Range) && isScalarSV(st.Samples) && isScalarSV(st.Delay) && hasAvgCnt && isScalarSV(st.SamplesAverageCount))) {
      bIsAllScalar = true;
      measMode = st.MeasMode.GetScalarValue();
      rangeValue = st.Range.GetScalarValue();
      samples = st.Samples.GetScalarValue();
      measDelay = st.Delay.GetScalarValue();
      numAvgSamples = st.SamplesAverageCount.GetScalarValue();
    }
    else {
      modeItr.Install(st.MeasMode);
      modeItr.Install(pinItr);
      rangeItr.Install(st.Range);
      rangeItr.Install(pinItr);
      measSamplesItr.Install(st.Samples);
      measSamplesItr.Install(pinItr);
      measDelayItr.Install(st.Delay);
      measDelayItr.Install(pinItr);
      if (hasAvgCnt) {
        measAvgSampleCountItr.Install(st.SamplesAverageCount);
        measAvgSampleCountItr.Install(pinItr);
      }
    }
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    UsedChannelRecord usedChannelRecord;
    for (pinItr = pins.RBegin(); !pinItr.End(); --pinItr) {
      const int instance = pinItr->GetInstance();
      if (!usedChannelRecord.insert(instance)) continue;

      const Core::ResourceItem &masterItem(pinItr->GetTesterBusResourceItem());
      // TODO promote measure delay
      if (!bIsAllScalar) {
        measMode = static_cast<VI_MEASURE_MODE>(*modeItr);
        rangeValue = *rangeItr;
        samples = *measSamplesItr;
        measDelay = *measDelayItr;
        numAvgSamples = (hasAvgCnt ? *measAvgSampleCountItr : prMeasureSamplesAverageCount->GetCache(instance));
      }

      const VI_FORCE_TYPE forceType(prForceType->GetCache(instance));
      double vrange(measType == VI_MEASURE_V || measType == VI_MEASURE_V_I ? rangeValue : prMeasureVRange->GetCache(instance));
      double irange(forceType == VI_FORCE_V && measType == VI_MEASURE_I ? rangeValue : prMeasureIRange->GetCache(instance));
      const int gangFactor(ChannelGangMgr::getReference().getGangMultiplier(masterItem));
      HwMVRangeInfo vrangeInfo(vrange);
      HwIRangeInfo irangeInfo(irange, gangFactor);
      const bool startTrig(CONNECT_ON == prMeasureTriggerStatusStart->GetCache(instance));
      const bool stepTrig(CONNECT_ON == prMeasureTriggerStatusStep->GetCache(instance));
      const unsigned trValue(startTrig ? prMeasureTrigSyncrefLineStart->GetCache(instance) :
                             stepTrig  ? prMeasureTrigSyncrefLineStep->GetCache(instance) : DIG_CSR_TR_RESET);

      auto measureSetupWithRange = [&](int instOfRsrcItem, const Core::ResourceItem &rItem) {
        if (measType == VI_MEASURE_V || measType == VI_MEASURE_V_I) {
          if (!prMeasureVRange->IsRedundant(instOfRsrcItem, vrangeInfo.getRange())) {
            reg.setResource(rItem);
            reg.write(CH_MMODE, CH_MMODE_MEAS_GAIN_WE | vrangeInfo.getRegVal() << CH_MMODE_MEAS_GAIN_OFFSET);
            hwc.usDelay().wait(reg.getTag(0).get()); //TODO: remove this flush when firmware fixes the 1st incorrect sample issue
            prMeasureVRange->SetCache(instOfRsrcItem, vrangeInfo.getRange());
          }
        }
        if (forceType == VI_FORCE_V && measType == VI_MEASURE_I) {
          // update iclamps value since I range is changed
          const double promotedMIRange = irangeInfo.getGangRange();
          if (!prMeasureIRange->IsRedundant(instOfRsrcItem, promotedMIRange)) {
            //update FW for clampI dac and irange
            reg.setResource(rItem);
            prForceVSetup->updateFwClampIwithNewMeasureIRange(promotedMIRange, reg, instOfRsrcItem);
            hwc.usDelay().wait(reg.getTag(10).get()); // TODO: Workaround to fulush CH_FMODE_I_RANGE write. Wait for FW's reply to fix the 1st incorrect sample issue.
            //update cache
            prMeasureIRange->SetCache(instOfRsrcItem, promotedMIRange);
            prForceIRange->SetCache(instOfRsrcItem, promotedMIRange);
          }
        }
        writeMeasRegister(reg, rItem, measType, measMode, samples, numAvgSamples, measDelay, vrangeInfo.getRange(), irangeInfo.getGangRange(), startTrig, stepTrig, trValue);
      };

      if (ChannelGangMgr::getReference().isGanged(masterItem) && measType != VI_MEASURE_V) {
        Core::Resource rsrc;
        ChannelGangMgr::getReference().expandRsrc(rsrc, masterItem);
        for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
          const int instOfRsrcItem(getInstanceFromRsrcItem(rItr.getFirstResourceItem()));
          const Core::ResourceItem &rsrcItem(rItr.getFirstResourceItem());
          measureSetupWithRange(instOfRsrcItem, rsrcItem);
        }
        const Core::Resource mvRsrc = (measType == VI_MEASURE_V_I) ? masterItem : PLACEHOLDER::HCVI_EMPTY_RESOURCE;
        PLACEHOLDER::TriggerDiscardTracker::getInstanceNC().trigger(masterItem, rsrc, measType, mvRsrc, 1, samples);
      }
      else {
        measureSetupWithRange(instance, masterItem);
        PLACEHOLDER::TriggerDiscardTracker::getInstanceNC().trigger(masterItem, masterItem, measType, masterItem, 1, samples);
      }

      prMeasureType->SetCache(instance, measType);
      prMeasureMode->SetCache(instance, measMode);
      prMeasureSamples->SetCache(instance, samples);
      if (hasAvgCnt) prMeasureSamplesAverageCount->SetCache(instance, numAvgSamples);
      prMeasureDelay->SetCache(instance, measDelay);
    }
    break;
  }
  default:
    break;
  }
}

bool HCVI_PR_MEASURE_SETUP::determineMeasureFactors(const Core::ResourceItem& measPinRsrcItem, const VI_MEASURE_MODE measMode, unsigned& samples, unsigned& avgCnt, double &measDelay, bool tryAccumOptim)
{
  // From VI100
  // FS 0.34===========================================================================================================
  // measureDelay should not less than samplesAvgCnt * 500ns
  // if (measDelay < (avgCnt * VIC_RTC_TICK))
  //     measDelay = avgCnt * VIC_RTC_TICK;
  // VI_MEASURE_AVERAGE && 1 < samples  && (samples * avgCnt) < = 2048 && (measure_delay - (avgCnt * 500ns)) <= 500ns
  bool isAccumOptim(false);
  if (tryAccumOptim                                          &&
      VI_MEASURE_AVERAGE == measMode                         &&
      samples > 1                                            &&
      (samples * avgCnt) <= HCVI_MAX_SAMPLES_FW_ACCUMULATION &&
      (measDelay - (avgCnt * VIC_RTC_TICK)) <= EPSILON + VIC_RTC_TICK) {
    avgCnt = samples * avgCnt;
    samples = 1;
    isAccumOptim = true;
  }
  return isAccumOptim;
}


HCVI_PR_READ_MEASURE_AVERAGE::HCVI_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int initVal):
  UTL_PROPERTY_FLOAT_PM1D(propertyId, description, numRsrcPerBucket, initVal)
{
    // Intentionally left blank
}

bool HCVI_PR_READ_MEASURE_AVERAGE::ValidatePins(const utl_IPinML& pins) const
{
  DO_PROFILE(Profiler p ("HCVI_PR_READ_MEASURE_AVERAGE::ValidatePins"));
  ExitState retState;
  retState += checkNoSlave(pins, "Slave pin is illegal (HCVI/VI_PR_READ_MEASURE_AVERAGE)");
  // TODO: if needed
  // if (UTL_DRIVER_MANAGER::IsExtendedValidation())
  //   CheckIsOnlyOnePortOfChannel(pins, "HCVI_PR_READ_MEASURE_AVERAGE", false);

  return retState.isNoError();
}

void HCVI_PR_READ_MEASURE_AVERAGE::Read(const utl_IPinML& pins, FloatM1D& results)
{
  Profiler p ("HCVI_PR_READ_MEASURE_AVERAGE::Read");
  // const std::chrono::steady_clock::time_point timeBase = std::chrono::steady_clock::now();

  // This property is called by the following APIs
  // MeasureVAverage, MeasureVdiffAverage, MeasureIAverage, ReadMeasureAverage, ReadMeasureGanged

  //allocate the storage for all loaded sites
  int nsites;
  const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
  std::vector<std::pair<double *, double *>> vectResultPtrs(sites[nsites - 1] + 1);
  //patch the pointers of active sites.
  sites = UTL_SiteInfo::GetActiveSites(nsites);
  for (int ii = 0; ii < nsites; ii++) {
    auto& p = vectResultPtrs[sites[ii]];
    results[sites[ii]].GetPointers(p.first, p.second);
  }

#ifdef USE_MULTITHREAD_READ_MEASURE_AVERAGE
  // the main thread take the first segment and the child threads take the other segments
  Cosmos::ManagedObjectVector<MTSegReadbackAverage> mgrChildThreads;

  // This is a dummy ptr for invoking the procedure of waitForDone and error handling of child threads when
  //   the variable is out of scope (RAII).
  std::shared_ptr<void> dummyPtrForRaii
    (nullptr,
     [&mgrChildThreads] (void *) -> void {
       if (mgrChildThreads.size()) {
         for (auto iteV = mgrChildThreads.begin(); iteV != mgrChildThreads.end(); ++iteV) {
           (*iteV)->SetAbortIfNotRun();
           Cosmos::MicroSecDelay delay = 60e6; //60 seconds
           if (!(*iteV)->waitForDone(delay)) {
             //timeout. The multithreaded code is still running in background.
             UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "VI.ReadMeasureAverage() with HCVI timed-out while reading measure results, please contact COHU tech support!",
                             UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
           }
           (*iteV)->CheckForErrors();
         }
       }
     });

  // Prepare the tasks
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::SegmentRsrcIter segItr(rsrc);
  // The main thread takes care the first segment.
  MTSegReadbackAverage mainThreadTask(pins, vectResultPtrs, *segItr, false);
  // Activate the child threads
  for (++segItr; !segItr.atEnd(); ++segItr) {
    mgrChildThreads.push_back(new MTSegReadbackAverage(pins, vectResultPtrs, *segItr));
    mgrChildThreads.back()->triggerExecution();
  }

  // Slave pins are illegal.
  if (!ValidatePins(pins)) return;

  // Wake up the child threads
  if (mgrChildThreads.size()) {
    for (auto iteV = mgrChildThreads.begin(); iteV != mgrChildThreads.end(); ++iteV) {
      (*iteV)->SetReadyToRun();
    }
  }

  mainThreadTask.UserCode();

  //the waitForDone() and other essential works will be done in releaseResource() through the deleter of dummyPtrForRaii
#else
  // Slave pins are illegal.
  if (!ValidatePins(pins)) return;

  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    MTSegReadbackAverage(pins, vectResultPtrs, *segItr, false).UserCode();
  }
#endif
}

HCVI_PR_READ_MEASURE_SAMPLES::HCVI_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_FLOAT_PM2D(propertyId, description)
{
    // Intentionally left blank
}

bool HCVI_PR_READ_MEASURE_SAMPLES::ValidatePins(const utl_IPinML& pins) const
{
  DO_PROFILE(Profiler p ("HCVI_PR_READ_MEASURE_SAMPLES::ValidatePins"));
  ExitState retState;
  retState += checkNoSlave(pins, "Slave pin is illegal (HCVI/VI_PR_READ_MEASURE_SAMPLES)");
  // TODO: if needed
  // if (UTL_DRIVER_MANAGER::IsExtendedValidation())
  //   CheckIsOnlyOnePortOfChannel(pins, "HCVI_PR_READ_MEASURE_SAMPLES", false);

  return retState.isNoError();
}


void HCVI_PR_READ_MEASURE_SAMPLES::Read(const utl_IPinML& pins, FloatM2D& results)
{
  Profiler p ("HCVI_PR_READ_MEASURE_SAMPLES::Read");

  //allocate the storage for all loaded sites
  int nsites;
  const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
  std::vector<std::pair<double *, double *>> vectResultPtrs(sites[nsites - 1] + 1);
  //patch the pointers of active sites.
  sites = UTL_SiteInfo::GetActiveSites(nsites);
  for (int ii = 0; ii < nsites; ii++) {
    auto& p = vectResultPtrs[sites[ii]];
    results[sites[ii]].GetPointers(p.first, p.second);
  }

#ifdef USE_MULTITHREAD_READ_MEASURE_SAMPLES

  // the main thread take the first segment and the child threads take the other segments
  Cosmos::ManagedObjectVector<MTSegReadbackSamples> mgrChildThreads;

  // This is a dummy ptr for invoking the procedure of waitForDone, error handling of child threads, and
  //   releasing the resources when it is out of scope (RAII).
  std::shared_ptr<void> dummyPtrForRaii
    (nullptr,
     [&mgrChildThreads] (void *) -> void {
       if (mgrChildThreads.size()) {
         for (auto iteV = mgrChildThreads.begin(); iteV != mgrChildThreads.end(); ++iteV) {
           (*iteV)->SetAbortIfNotRun();
           Cosmos::MicroSecDelay delay = 60e6; //60 sec
           if (!(*iteV)->waitForDone(delay)) {
             //timeout. The multithreaded code is still running in background.
             UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "VI.ReadMeasureSamples() with HCVI timed-out while reading measure results, please contact COHU tech support!",
                             UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
           }
           (*iteV)->CheckForErrors();
         }
       }
     });

  // Prepare the tasks
  const int resultNumSamples = results.GetSize(1);
  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  Core::SegmentRsrcIter segItr(rsrc);
  // The main thread takes care the first segment.
  MTSegReadbackSamples mainThreadTask(pins, vectResultPtrs, *segItr, resultNumSamples, false);
  // Activate the child threads
  for (++segItr; !segItr.atEnd(); ++segItr) {
    mgrChildThreads.push_back(new MTSegReadbackSamples(pins, vectResultPtrs, *segItr, resultNumSamples));
    mgrChildThreads.back()->triggerExecution();
  }

  // Slave pins are illegal.
  if (!ValidatePins(pins)) return;

  // Wake up the child threads
  if (mgrChildThreads.size()) {
    for (auto iteV = mgrChildThreads.begin(); iteV != mgrChildThreads.end(); ++iteV) {
      (*iteV)->SetReadyToRun();
    }
  }

  mainThreadTask.UserCode();

  //the waitForDone() and other essential works will be done in releaseResource() through the deleter of dummyPtrForRaii
#else
  // Slave pins are illegal.
  if (!ValidatePins(pins)) return;

  Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
  const int resultNumSamples = results.GetSize(1);
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    MTSegReadbackSamples(pins, vectResultPtrs, *segItr, resultNumSamples, false).UserCode();
  }
#endif
}
