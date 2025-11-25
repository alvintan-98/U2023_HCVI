/*************************************************************************\
* (c) Copyright 2024-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UnisonDriver.h"
#include "vi100_tmu.h"
#include "vi100_tmu_gdt.h"
#include "target_name.h" // for BUILD_ID
#include "config/phx_vi100/VI100Globals.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "support_lib/vi100/config/vi100ChannelGangSupport.h"
#include "support_lib/vi100/config/vi100BasicTable.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "BaseObjSupport.h"
#include "UTL_OA_Profiler.h"
#include <cmath>

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::VI100_TMU;
using namespace LTXC::VI100_SUP_LIB;
using namespace SEG1::VIC;

#define UTL_ERR_UNSUPPORTED_API UTL_ERR_INVALID_PARAMETER

namespace {
    //---------------------------------------------------------------------------------------
    // External pointers
    UTL_PROPERTY_MANAGER *propMgr(nullptr);
    UTL_DRIVER *vi_driver(nullptr);

    //---------------------------------------------------------------------------------------
    // Constant variable
    const double VI100_UTL_FAIL_VALUE  = UTL_FAIL_VALUE; //UTL_FAIL_VALUE is an external const variable of double.

    constexpr  TMU_CONNECT_PATH        VI100_CONNECT_PATH_DFLT               =  TMU_DIRECT_TO_DUT;
    constexpr  TM_RESULT               VI100_TEST_STATE_DFLT                 =  TM_PASS;
    constexpr  TMU_TRIGGER_TYPE        VI100_TRIGGER_TYPE_DFLT               =  TMU_TRIGGER_IMMEDIATE;
    constexpr  TMU_EDGE_TYPE           VI100_EDGE_TYPE_DFLT                  =  TMU_RISING_EDGE;
    constexpr  TMU_DIGITIZE_MODE       VI100_DIGITIZE_MODE_DFLT              =  TMU_DIGITIZE_ABSOLUTE;
    constexpr  TMU_MEASURE_TYPE        VI100_MEASURE_TYPE_DFLT               =  TMU_MEASURE_RISE_TIME;
    constexpr  TMU_MEASURE_MODE        VI100_MEASURE_MODE_DFLT               =  TMU_MEASURE_VOLTAGE;
    constexpr  TMU_COMPARATOR          VI100_START_COMPARATOR_DFLT           =  TMU_CMP_LOW;
    constexpr  TMU_COMPARATOR          VI100_STOP_COMPARATOR_DFLT            =  TMU_CMP_HIGH;
    constexpr  TMU_EDGE_TYPE           VI100_START_EDGE_DFLT                 =  TMU_RISING_EDGE;
    constexpr  TMU_EDGE_TYPE           VI100_STOP_EDGE_DFLT                  =  TMU_RISING_EDGE;
    constexpr  TMU_TRIGGER_MODE        VI100_MEASURE_TRIGGER_MODE_DFLT       =  TMU_TRIGGER_NOW;
    constexpr  TMU_MUX_MODE            VI100_MUX_MODE_DFLT                   =  TMU_NON_MUXED;
    constexpr  TMU_CMP_STATE           VI100_CMP_VSTATE_DFLT                 =  TMU_CMP_STATE_LOW;
    constexpr  TMU_CMP_STATE           VI100_CMP_ISTATE_DFLT                 =  TMU_CMP_STATE_LOW;
    constexpr  TMU_STATUS              VI100_READ_STATUS_DFLT                =  TMU_STATUS_MEASURING;
    constexpr  unsigned                VI100_DIGITAL_FREQ_COUNT_MIN          =  0;
    constexpr  unsigned                VI100_DIGITAL_FREQ_COUNT_MAX          =  0xFFFF;
    constexpr  unsigned                VI100_DIGITAL_FREQ_COUNT_DFLT         =  1000;
    constexpr  double                  VI100_TRIGGER_TIME_DELAY_MIN          =  0.0;
    constexpr  double                  VI100_TRIGGER_TIME_DELAY_MAX          =  1.275e-4; // 255*500ns
    constexpr  double                  VI100_TRIGGER_TIME_DELAY_DFLT         =  VI100_TRIGGER_TIME_DELAY_MIN;
    constexpr  char                    VI100_TRIGGER_SYNC_DFLT[]             =  "";
    constexpr  unsigned                VI100_TRIGGER_EVENT_DELAY_MIN         =  0;
    constexpr  unsigned                VI100_TRIGGER_EVENT_DELAY_MAX         =  511;
    constexpr  unsigned                VI100_TRIGGER_EVENT_DELAY_DFLT        =  VI100_TRIGGER_EVENT_DELAY_MIN;
    constexpr  bool                    VI100_TIMEOUT_BOOL_DFLT               =  false;
    constexpr  double                  VI100_TIMEOUT_MIN                     =  0.0;
    constexpr  double                  VI100_TIMEOUT_MAX                     =  120.0;
    constexpr  double                  VI100_TIMEOUT_DFLT                    =  1.0;
    constexpr  unsigned                VI100_SAMPLES_MIN                     =  1;
    constexpr  unsigned                VI100_SAMPLES_MAX                     =  512;
    constexpr  unsigned                VI100_SAMPLES_DFLT                    =  1;
    constexpr  double                  VI100_READ_RESOLUTION_MIN             =  0;
    constexpr  double                  VI100_READ_RESOLUTION_DFLT            =  VI100_READ_RESOLUTION_MIN;
    constexpr  double                  VI100_READ_GATE_TIME_MIN              =  0;
    constexpr  double                  VI100_READ_GATE_TIME_MAX              =  static_cast<unsigned>(TM_FREQ_GATE_GATE) * TM_FREQ_GATE_GATE_LSB; // 2^24 - 1 = 0xFFFFFF
    constexpr  double                  VI100_READ_GATE_TIME_DFLT             =  VI100_READ_GATE_TIME_MIN;
    constexpr  double                  VI100_READ_AVERAGE_DFLT               =  0.0;
    constexpr  double                  VI100_RANGE_VMAX_MIN                  =  0.0;
    constexpr  double                  VI100_RANGE_VMAX_MAX                  =  100.0;
    constexpr  double                  VI100_RANGE_VMAX_DFLT                 =  100.0;
    constexpr  double                  VI100_RANGE_VMIN_MIN                  =  -45.0;
    constexpr  double                  VI100_RANGE_VMIN_MAX                  =  0.0;
    constexpr  double                  VI100_RANGE_VMIN_DFLT                 =  -45.0;
    constexpr  double                  VI100_RANGE_IMAX_MIN                  =  0.0;
    constexpr  double                  VI100_RANGE_IMAX_MAX                  =  500.0e-3;
    constexpr  double                  VI100_RANGE_IMAX_DFLT                 =  500.0e-3;
    constexpr  double                  VI100_RANGE_IMIN_MIN                  =  -500.0e-3;
    constexpr  double                  VI100_RANGE_IMIN_MAX                  =  0.0;
    constexpr  double                  VI100_RANGE_IMIN_DFLT                 =  -500.0e-3;
    constexpr  double                  VI100_VOH_MIN                         =  -45.0;
    constexpr  double                  VI100_VOH_MAX                         =  100.0;
    constexpr  double                  VI100_VOH_DFLT                        =  0.0;
    constexpr  double                  VI100_VOH_HYST_MIN                    =  0.05;
    constexpr  double                  VI100_VOH_HYST_MAX                    =  0.05;
    constexpr  double                  VI100_VOH_HYST_DFLT                   =  0.05;
    constexpr  double                  VI100_VOL_MIN                         =  -45.0;
    constexpr  double                  VI100_VOL_MAX                         =  100.0;
    constexpr  double                  VI100_VOL_DFLT                        =  0.0;
    constexpr  double                  VI100_VOL_HYST_MIN                    =  0.05;
    constexpr  double                  VI100_VOL_HYST_MAX                    =  0.05;
    constexpr  double                  VI100_VOL_HYST_DFLT                   =  0.05;
    constexpr  double                  VI100_IOH_MIN                         =  -500.0e-3;
    constexpr  double                  VI100_IOH_MAX                         =  500.0e-3;
    constexpr  double                  VI100_IOH_DFLT                        =  0.0;
    constexpr  double                  VI100_IOH_HYST_MIN                    =  0.0;
    constexpr  double                  VI100_IOH_HYST_MAX                    =  0.0;
    constexpr  double                  VI100_IOH_HYST_DFLT                   =  0.0;
    constexpr  double                  VI100_IOL_MIN                         =  -500.0e-3;
    constexpr  double                  VI100_IOL_MAX                         =  500.0e-3;
    constexpr  double                  VI100_IOL_DFLT                        =  0.0;
    constexpr  double                  VI100_IOL_HYST_MIN                    =  0.0;
    constexpr  double                  VI100_IOL_HYST_MAX                    =  0.0;
    constexpr  double                  VI100_IOL_HYST_DFLT                   =  0.0;

    constexpr  unsigned                TM_TSU_MODE_REC_CHR                   =  1; // 1: Start recording on DUT rising through VOH, DUT above VOH
    constexpr  unsigned                TM_TSU_MODE_REC_CHF                   =  2; // 2: Start recording on DUT falling through VOH, DUT below VOH
    constexpr  unsigned                TM_TSU_MODE_REC_CLF                   =  3; // 3: Start recording on DUT falling through VOL, DUT below VOL
    constexpr  unsigned                TM_TSU_MODE_REC_CLR                   =  4; // 4: Start recording on DUT rising through VOL, DUT above VOL

    constexpr  double                  VI100_TMU_FREQUENCY_DFLT              =  10e3;

    //---------------------------------------------------------------------------------------
    // Forward declarations
    //---------------------------------------------------------------------------------------
    class VI100_TMU_PR_CMP_ISTATE;
    class VI100_TMU_PR_CMP_VSTATE;
    class VI100_TMU_PR_CONNECT_PATH;
    class VI100_TMU_PR_CONNECT_SETUP;
    class VI100_TMU_PR_DIGITAL_FREQ_COUNT;
    class VI100_TMU_PR_DIGITIZE_MODE;
    class VI100_TMU_PR_ILEVELS_SETUP;
    class VI100_TMU_PR_INITIALIZE;
    class VI100_TMU_PR_INVALID_MEASURE_VALUE;
    class VI100_TMU_PR_MEASURE_MODE;
    class VI100_TMU_PR_START_EDGE;
    class VI100_TMU_PR_STOP_EDGE;
    class VI100_TMU_PR_START_COMPARATOR;
    class VI100_TMU_PR_STOP_COMPARATOR;
    class VI100_TMU_PR_IOH;
    class VI100_TMU_PR_IOH_HYST;
    class VI100_TMU_PR_IOL;
    class VI100_TMU_PR_IOL_HYST;
    class VI100_TMU_PR_MEASURE_COUNT_SETUP;
    class VI100_TMU_PR_MEASUREDELAY_REF_PGID;
    class VI100_TMU_PR_MEASURE_SETUP;
    class VI100_TMU_PR_MEASURE_TRIGGER_MODE;
    class VI100_TMU_PR_MEASURE_TYPE;
    class VI100_TMU_PR_MUX_MODE;
    class VI100_TMU_PR_RANGE_IMAX;
    class VI100_TMU_PR_RANGE_IMIN;
    class VI100_TMU_PR_RANGE_VMAX;
    class VI100_TMU_PR_RANGE_VMIN;
    class VI100_TMU_PR_READ_AVERAGE;
    class VI100_TMU_PR_READ_RESOLUTION;
    class VI100_TMU_PR_READ_SAMPLES;
    class VI100_TMU_PR_READ_STATUS;
    class VI100_TMU_PR_SAMPLES;
    class VI100_TMU_PR_START;
    class VI100_TMU_PR_TEST_CMP_SETUP;
    class VI100_TMU_PR_TEST_STATE;
    class VI100_TMU_PR_TIMEOUT;
    class VI100_TMU_PR_TIMEOUT_BOOL;
    class VI100_TMU_PR_TRIGGER_DELAY_SETUP;
    class VI100_TMU_PR_TRIGGER_EDGE;
    class VI100_TMU_PR_TRIGGER_EVENT_DELAY;
    class VI100_TMU_PR_TRIGGER_SETUP;
    class VI100_TMU_PR_TRIGGER_SYNC;
    class VI100_TMU_PR_TRIGGER_SYNC_LINE;
    class VI100_TMU_PR_TRIGGER_TIME_DELAY;
    class VI100_TMU_PR_TRIGGER_TYPE;
    class VI100_TMU_PR_VLEVELS_SETUP;
    class VI100_TMU_PR_VOH;
    class VI100_TMU_PR_VOH_HYST;
    class VI100_TMU_PR_VOL;
    class VI100_TMU_PR_VOL_HYST;
    class VI100_TMU_PR_READ_GATE_TIME;

    //---------------------------------------------------------------------------------------
    // VI100 is a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    //---------------------------------------------------------------------------------------
    class VI100_TMUFactory : public UTL_DRIVER_MANAGER::PluginFactory<VI100_TMU_DRIVER>
    {
    public:
        VI100_TMUFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<VI100_TMU_DRIVER>(LTXC::VI100_TMU::DRIVER_NAME)
        {
            propMgr = getPropertyManager();
        }
        virtual ~VI100_TMUFactory() {}
    };
    VI100_TMUFactory myFac; // Our load-time instantiator. Replaces the extern C get_driver interface.


    //-------------------------------------------------------------------------------
    // Helper functions
    //-------------------------------------------------------------------------------
    bool IsScalar (const BasicVar& rV) { return rV.GetDataConfig() == SV_SCALAR_S; }

    class UsedChannelRecord {
        public:
            UsedChannelRecord() : usedChannel(BasicTableInfo::GetInstance().GetMaxSlotNum() + 1, 0) {}

            // true: means insert successfully, false: channel is already used
            inline bool insert(const Core::ResourceItem& rsrcItem, uint32_t& slotId, uint32_t& chnId1Base) {
                slotId = rsrcItem.getSlotId();
                chnId1Base = VI100ConfigSupport::getRelChannelId(rsrcItem);
                int chnId = chnId1Base - 1;

                if (usedChannel[slotId][chnId])
                    return false; //is set,.... report error or continue;
                else {
                    usedChannel[slotId][chnId] = 1;
                    return true;
                }
            }
            inline bool insert(const Core::ResourceItem& rsrcItem) {
                int chnId0Base = VI100ConfigSupport::getRelChannelId(rsrcItem) - 1;
                if (usedChannel[rsrcItem.getSlotId()][chnId0Base])
                    return false; //is set,.... report error or continue;
                else {
                    usedChannel[rsrcItem.getSlotId()][chnId0Base] = 1;
                    return true;
                }
            }

        private:
            std::vector<std::bitset<MAX_CHANNELS_PER_BOARD_32>> usedChannel;
    };

    enum : int { RngValMVISz = 7 };

    struct {
        unsigned const mvRng;           // FCM_CSR:MV_RNG
        double const   vMeasureRange;   // hw promoted measure voltage range
        double const   lsb;             // DIG_MV_DATA:LSB
        double const   vNegMeasureRange;
    } rangeValuesMV[RngValMVISz] = {
        { 0,  1.25,   DIG_MV_DATA_DATA_LSB_arr[0], 1.25  },
        { 1,  2.5,    DIG_MV_DATA_DATA_LSB_arr[1], 2.5   },
        { 2,  5.0,    DIG_MV_DATA_DATA_LSB_arr[2], 5.0   },
        { 3,  10.0,   DIG_MV_DATA_DATA_LSB_arr[3], 10.0  },
        { 4,  25.0,   DIG_MV_DATA_DATA_LSB_arr[4], 25.0  },
        { 5,  50.0,   DIG_MV_DATA_DATA_LSB_arr[5], -45.0 },
        { 6,  100.0,  DIG_MV_DATA_DATA_LSB_arr[6], -45.0 }
    };

    struct {
        unsigned const iRng;           // FCM_CSR:IRNG
        double const   iMeasureRange;  // hw promoted measure current range
        double const   lsb;            // DIG_MI_DATA:LSB
    } rangeValuesMI[RngValMVISz] = {
        { 0,  500.0e-9,   DIG_MI_DATA_DATA_LSB_arr[0]  },
        { 1,  5.0e-6,     DIG_MI_DATA_DATA_LSB_arr[1]  },
        { 2,  50.0e-6,    DIG_MI_DATA_DATA_LSB_arr[2]  },
        { 3,  500.0e-6,   DIG_MI_DATA_DATA_LSB_arr[3]  },
        { 4,  5.0e-3,     DIG_MI_DATA_DATA_LSB_arr[4]  },
        { 5,  50.0e-3,    DIG_MI_DATA_DATA_LSB_arr[5]  },
        { 6,  500.0e-3,   DIG_MI_DATA_DATA_LSB_arr[6]  }
    };

    template <int SIGN_BIT_NDX>
    constexpr int32_t ExtendDacSignedBit (int32_t val) {
        static_assert(SIGN_BIT_NDX <= 30, "");
        enum : int32_t {SIGN_MASK = 1 << SIGN_BIT_NDX};
        return
            SIGN_MASK & val ?
            val | ~((SIGN_MASK << 1)- 1) :
            val &  ((SIGN_MASK << 1)- 1) ;
    }

    class TmuRegxTable: public N_BasicTableDerivative::AbsChnIdTable<uint32_t> {
    public:
        TmuRegxTable()
            : N_BasicTableDerivative::AbsChnIdTable<uint32_t>(0)
        {   }
    };

    static TmuRegxTable tm_cmpH_regTable;
    static TmuRegxTable tm_cmpL_regTable;

    class HandleCMPHCMPL {
    public:
        // Write TM_CMPH, TM_CMPL
        static void updateCMPHCMPLreg(Core::Register &reg, Core::ResourceItem const &rsrcItem, const TMU_MEASURE_MODE meas_mode, const double meas_range, const double cmpH, const double cmpL) {
            auto convert2scomp = [=](double val, double lsb) -> unsigned {
                unsigned result = static_cast<unsigned>(std::lround(fabs(val/lsb)));

                unsigned int max = std::pow(2, 16) - 1;
                if (result > max)
                    result = max;

                // convert to 2's complement
                if (val < 0 && lsb > 0){
                    result = ((~result) & max) + 1;
                }
                return result;
            };

            auto rangeVIdx = [=](double range) -> unsigned {
                unsigned index(RngValMVISz); // value of 7 ignored by FW from FS_VIC_FPGA_0.28draft.docx
                for (auto rv : rangeValuesMV) {
                    if (rv.vMeasureRange == range) {
                        index = rv.mvRng;
                        break;
                    }
                }
                return index;
            };

            auto rangeIIdx = [=](double range) -> unsigned {
                unsigned index(RngValMVISz); // value of 7 ignored by FW from FS_VIC_FPGA_0.28draft.docx
                for (auto rv : rangeValuesMI) {
                    if (rv.iMeasureRange == range) {
                        index = rv.iRng;
                        break;
                    }
                }
                return index;
            };

            // const unsigned fcmCsrVal = reg.read(FCM_CSR);
            //range index
            // const unsigned rangeIdx = (meas_mode == TMU_MEASURE_VOLTAGE) ? ((fcmCsrVal & FCM_CSR_MV_RNG) >> FCM_CSR_MV_RNG_OFFSET) : ((fcmCsrVal & FCM_CSR_IRNG) >> FCM_CSR_IRNG_OFFSET);
            const unsigned rangeIdx = (meas_mode == TMU_MEASURE_VOLTAGE) ? rangeVIdx(meas_range) : rangeIIdx(meas_range);
            const unsigned valH = (meas_mode == TMU_MEASURE_VOLTAGE) ? convert2scomp(cmpH, rangeValuesMV[rangeIdx].lsb) : convert2scomp(cmpH, rangeValuesMI[rangeIdx].lsb);
            const unsigned valL = (meas_mode == TMU_MEASURE_VOLTAGE) ? convert2scomp(cmpL, rangeValuesMV[rangeIdx].lsb) : convert2scomp(cmpL, rangeValuesMI[rangeIdx].lsb);
            const uint32_t mvmi = (meas_mode == TMU_MEASURE_VOLTAGE) ? 0 : 1;
            const unsigned data_cmpH = TM_CMPH_MVMI_WE | (mvmi << TM_CMPH_MVMI_OFFSET) | TM_CMPH_VAL_WE | (valH << TM_CMPH_VAL_OFFSET);
            const unsigned data_cmpL = TM_CMPL_MVMI_WE | (mvmi << TM_CMPL_MVMI_OFFSET) | TM_CMPL_VAL_WE | (valL << TM_CMPL_VAL_OFFSET);

            if (tm_cmpH_regTable[rsrcItem] != data_cmpH) {
                reg.write(TM_CMPH, data_cmpH);
                tm_cmpH_regTable[rsrcItem] = data_cmpH;
            }
            if (tm_cmpL_regTable[rsrcItem] != data_cmpL) {
                reg.write(TM_CMPL, data_cmpL);
                tm_cmpL_regTable[rsrcItem] = data_cmpL;
            }
        }

        static void ReadCompareState(Core::Register &reg, const utl_IPinML& pins, TMUCMPStateM1D& invalue) {
            Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
            // Read TM_CMP_STAT to get the compare results
            // the task should be done segment by segment.
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                utl_IPinMLIter piter;
                utl_IRWEnumM1DIter viter(invalue, piter);
                utl_IPinML segPins(pins);
                segPins.FilterToTesterBusRsrc(*segItr);

                reg.setResource(segItr.getFirstResourceItem());
                const unsigned cmpStat = reg.read(TM_CMP_STAT);

                for (piter = segPins.Begin() ; !piter.End() ; ++piter) {
                    const utl_PinSRec &pinSRec = *piter;
                    const unsigned channel = pinSRec.GetBoardChannel() % PHX_VI100::MAX_CHANNELS_PER_SEGMENT; //zero base
                    const unsigned offset = channel << 1;
                    const unsigned mask_h = 0b10 << offset;
                    const unsigned mask_l = 0b01 << offset;
                    const bool cmpStateH(cmpStat & mask_h);
                    const bool cmpStateL(cmpStat & mask_l);
                    // In this case the input level is between the set CPOH and CPOL levels
                    // where CPOH set level > CPOL set level
                    if (cmpStateH && cmpStateL)
                        *viter = TMU_CMP_STATE_FLOAT;
                    // In this case the input level is above the set CPOH and CPOL levels
                    else if (cmpStateH)
                        *viter = TMU_CMP_STATE_HIGH;
                    // In this case the input level is below the set CPOH and CPOL levels
                    else if (cmpStateL)
                        *viter = TMU_CMP_STATE_LOW;
                    // In this case the input level is between the set CPOH and CPOL levels
                    // where CPOL set level > CPOH set level
                    // This is a not standard option since logically CPOH should be greater then CPOL
                    // However, this is not an invalid configuration
                    else
                        *viter = TMU_CMP_STATE_FLOAT;
                }
            }
        }

        static void ReadCompareState(Core::Register &reg, const utl_IPinML& pins, TMU_CMP_STATE requiredState, TMResultM1D& result) {
            Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
            // Read TM_CMP_STAT to get the compare results
            // the task should be done segment by segment.
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                utl_IPinMLIter piter;
                utl_IRWEnumM1DIter resultIter(result, piter);
                TMU_CMP_STATE currentState;
                utl_IPinML segPins(pins);
                segPins.FilterToTesterBusRsrc(*segItr);

                reg.setResource(segItr.getFirstResourceItem());
                const unsigned cmpStat = reg.read(TM_CMP_STAT);

                for (piter = segPins.Begin() ; !piter.End() ; ++piter) {
                    const utl_PinSRec &pinSRec = *piter;
                    const unsigned channel = pinSRec.GetBoardChannel() % PHX_VI100::MAX_CHANNELS_PER_SEGMENT; //zero base
                    const unsigned offset = channel << 1;
                    const unsigned mask_h = 0b10 << offset;
                    const unsigned mask_l = 0b01 << offset;
                    const bool cmpStateH(cmpStat & mask_h);
                    const bool cmpStateL(cmpStat & mask_l);
                    // In this case the input level is between the set CPOH and CPOL levels
                    // where CPOH set level > CPOL set level
                    if (cmpStateH && cmpStateL)
                        currentState = TMU_CMP_STATE_FLOAT;
                    // In this case the input level is above the set CPOH and CPOL levels
                    else if (cmpStateH)
                        currentState = TMU_CMP_STATE_HIGH;
                    // In this case the input level is below the set CPOH and CPOL levels
                    else if (cmpStateL)
                        currentState = TMU_CMP_STATE_LOW;
                    // In this case the input level is between the set CPOH and CPOL levels
                    // where CPOL set level > CPOH set level
                    // This is a not standard option since logically CPOH should be greater then CPOL
                    // However, this is not an invalid configuration
                    else
                        currentState = TMU_CMP_STATE_FLOAT;

                    *resultIter = (requiredState == currentState) ? TM_PASS : TM_FAIL;
                }
            }
        }

        // Leave this function for debugging
        static void Print_VI_ADC_DATA(Core::ResourceItem const &rsrcItem)
        {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());

            //Get VI_ADC_DATA
            reg.setResource(rsrcItem);
            const unsigned viAdcDataVal = reg.read(VI_ADC_DATA);
            const unsigned fcmCsrVal    = reg.read(FCM_CSR);
            enum {SIGN_BIT_NDX = 15};
            double measuredvalue(0.0);

            {
                //range index
                const unsigned mvRngNdx = (fcmCsrVal & FCM_CSR_MV_RNG) >> FCM_CSR_MV_RNG_OFFSET;
                //measured value
                const unsigned dacVdata = (viAdcDataVal & VI_ADC_DATA_VDATA) >> VI_ADC_DATA_VDATA_OFFSET;
                const int32_t vDac = ExtendDacSignedBit<SIGN_BIT_NDX>(dacVdata);
                measuredvalue = -1 * vDac * rangeValuesMV[mvRngNdx].lsb;
                std::cout << "vDac: " << vDac << ", rangeValuesMV[mvRngNdx].lsb: " << rangeValuesMV[mvRngNdx].lsb << std::endl;
                std::cout << "measuredvalue: " << measuredvalue << std::endl;
            }
            {
                //range index
                const unsigned miRngNdx = (fcmCsrVal & FCM_CSR_IRNG) >> FCM_CSR_IRNG_OFFSET  ;
                //measured value
                const unsigned dacIdata = (viAdcDataVal & VI_ADC_DATA_IDATA) >> VI_ADC_DATA_IDATA_OFFSET;
                const int32_t iDac = ExtendDacSignedBit<SIGN_BIT_NDX>(dacIdata);
                measuredvalue = iDac * rangeValuesMI[miRngNdx].lsb;
                std::cout << "iDac: " << iDac << ", rangeValuesMI[miRngNdx].lsb: " << rangeValuesMI[miRngNdx].lsb << std::endl;
                std::cout << "measuredvalue: " << measuredvalue << std::endl;
            }
        }
    };

    // -------------------------------------------------------------------------------
    // If running Diags then replace the UTL_ERR_CODE with UTL_ERR_GENERIC_WARNING (non-blocking generic)
    // for blocking error codes.
    // Do not want diags to stop waiting for an error response. Let diags run without user intervention.
    // -------------------------------------------------------------------------------
    UTL_ERR_CODE ChangeErrorCodeForDiags(const UTL_ERR_CODE &currentErrCode)
    {
        UTL_ERR_CODE returnCode(currentErrCode);
        if  (UTL_DRIVER_MANAGER::IsUDSProgram()) {
            // look for blocking errors and return non-blocking
            // Cannot get here EUT. Verified by running DCV.
            if (currentErrCode == UTL_ERR_GENERIC_CRITICAL) {
                returnCode = UTL_ERR_GENERIC_WARNING;
            }
        }
        return returnCode;
    }

    // -------------------------------------------------------------------------------
    // If running Diags then replace the UTL_ERR_CODE with UTL_ERR_GENERIC_WARNING (non-blocking generic)
    // -------------------------------------------------------------------------------
    static uint32_t calculateNumEvents(TMU_MEASURE_TYPE mtype, uint32_t samples, uint32_t delay)
    {
        switch (mtype)
        {
            case TMU_MEASURE_FREQUENCY:
            case TMU_MEASURE_PERIOD:
                // Frequency and period results always need 2 events
                // Last event of the previous result is the first event of the next result
                // Time between these samples determines the Frequency/period
                // Event delay is ignored
                samples = samples + 1;
                break;

            case TMU_MEASURE_RISE_TIME:
            case TMU_MEASURE_FALL_TIME:
            case TMU_MEASURE_PULSE_WIDTH:
                // Each of these modes need 2 samples per result
                samples = samples << 1;
                delay = delay << 1;
                break;

            case TMU_MEASURE_DUTY_CYCLE:
                // Duty cycle needs 3 events per result
                // the last event of the previous result is
                // the first sample of the next result
                samples = (samples << 1) + 1;
                delay = delay << 1;
                break;

            case TMU_MEASURE_DELAY:
            case TMU_MEASURE_DIGITIZED:
            default:
                // delay measurements are single event based
                break;
        }

        return samples + delay;
    }

    bool CheckNoGanged(const utl_IPinML& pins, const char *errMsg) {
        DO_PROFILE(Profiler p ("CheckNoGanged"));

        if (ChannelGangMgr::GetReference().IsNoGangAtAll()) return true;

        bool ret = true;
        for (auto piter = pins.Begin(); !piter.End(); ++piter) {
            if (ChannelGangMgr::GetReference().GetGangMultiplier(piter->GetTesterBusResourceItem()) > 1) {
                ret = false;
                UTL_ReportError (ChangeErrorCodeForDiags(UTL_ERR_INVALID_PIN),
                                 errMsg,
                                 *piter, UTL_VOID, __FILE__, __LINE__);
            }
        }
        return ret;
    }

    class Events: public std::vector<std::pair<unsigned int, double>>
    {
        public:
        enum
        {
            CLF = 1,
            CLR = 2,
            CHF = 4,
            CHR = 8,
        };
        void dump(uint32_t filter = 0) const
        {
            uint32_t numEvents = size();
            printf("%12s%12s%12s%12s%12s%12s\n", "N", "CHR", "CHF", "CLR", "CLF", "Time");
            printf("%12s", "-");
            if (filter & Events::CHR)
                printf("%12s", "===");
            else
                printf("%12s", "---");
            if (filter & Events::CHF)
                printf("%12s", "===");
            else
                printf("%12s", "---");
            if (filter & Events::CLR)
                printf("%12s", "===");
            else
                printf("%12s", "---");
            if (filter & Events::CLF)
                printf("%12s", "===");
            else
                printf("%12s", "---");
            printf("%12s\n", "----");

            for (uint32_t eventNo = 0; eventNo < numEvents; eventNo++)
            {
                printf("%12d", eventNo);
                int events = at(eventNo).first;
                double time = at(eventNo).second;

                if (events & Events::CHR)
                    printf("%12.8f", time);
                else
                    printf("%12s", "-");

                if (events & Events::CHF)
                    printf("%12.8f", time);
                else
                    printf("%12s", "-");

                if (events & Events::CLR)
                    printf("%12.8f", time);
                else
                    printf("%12s", "-");

                if (events & Events::CLF)
                    printf("%12.8f", time);
                else
                    printf("%12s", "-");

                printf("%12.6f\n", time);
            }
            printf("\n");
        }
    };

class MeasureResultHandler{
    public:
    ////////////////////////////////////////////////////////////////////////////////
    // Retrieve dataSize timeStamps (records) of capture data beginning from TSU memory startAddr.
    // and separates event type (CHR, CHF, CLF, CLR) from timeStamp value
    // Uses DMA if useDma is true.
    //
    // In case dataSize greater than data stored in the TSU memory getTSUMemData will return
    // available data and put their count to the dataSize
    // TM_TSU_MEM
    ////////////////////////////////////////////////////////////////////////////////
    static void getTSUMemData(Core::Register &reg, const uint32_t numEvents, Events& events)
    {
        std::vector<uint32_t> buffer;

        buffer.resize(numEvents);
        events.resize(numEvents);

        if (propMgr->GetSimulation()) {
            for (uint32_t i = 0; i < numEvents; i++)
                buffer[i] = 0;
        }
        else {
            reg.write(TM_TSU_PTR, 0 << TM_TSU_PTR_ADR_OFFSET);

            if (numEvents > 3) {
                Cosmos::ArrayOfInt data((int*) buffer.data(), numEvents, false);
                reg.dmaRead(TM_TSU_MEM, data);
            }
            else {
                for (uint32_t i = 0; i < numEvents; i++)
                    buffer[i] = reg.read(TM_TSU_MEM);
            }
        }

        uint32_t i = 0;
        uint32_t n = 0 ;
        int64_t prevRawTimeStamp = 0;
        int64_t baseTimeStamp = 0;

        do  {
            uint32_t temp = buffer[i];
            int64_t rawTimeStamp = buffer[i] & TM_TSU_MEM_DAT;

            if (rawTimeStamp < prevRawTimeStamp)
                baseTimeStamp += TM_TSU_MEM_DAT+1;
            prevRawTimeStamp = rawTimeStamp;
            rawTimeStamp += baseTimeStamp;

            double timeStamp = rawTimeStamp * TM_TSU_STMP_DAT_LSB;

            if ((temp & TM_TSU_MEM_CHF) && n < numEvents) {
                events[n].first = Events::CHF;
                events[n].second = timeStamp;
                n += 1;
            }
            if ((temp & TM_TSU_MEM_CLF) && n < numEvents) {
                events[n].first = Events::CLF;
                events[n].second = timeStamp;
                n += 1;
            }
            if ((temp & TM_TSU_MEM_CLR) && n < numEvents)  {
                events[n].first = Events::CLR;
                events[n].second = timeStamp;
                n += 1;
            }
            if ((temp & TM_TSU_MEM_CHR) && n < numEvents) {
                events[n].first = Events::CHR;
                events[n].second = timeStamp;
                n += 1;
            }
            i += 1;

        } while (n < numEvents && i < numEvents);
    }

    static void HandleInterval(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
    {
        const bool do_samples = (NULL != p_results);
        const bool do_average = (NULL != p_avgvalue);

        ////////////////////////////////////////////////////////////////////////////
        const unsigned int numEvents = events.size();
        unsigned int eventNo = firstEventNo;
        unsigned int sampleNo = 0;
        double average = 0;

        while (eventNo < numEvents && sampleNo < numSamples) {
            uint32_t numValidStamps = 0;
            double firstStamp = 0;
            double secondStamp = 0;

            while (eventNo < numEvents)  {
                if (events[eventNo].first & event1)  {
                    firstStamp = events[eventNo].second;
                    numValidStamps++;
                    break;
                }
                eventNo++;
            }

            while (eventNo < numEvents) {
                if (events[eventNo].first & event2)  {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }

            if (numValidStamps == 2) {
                double delta = secondStamp - firstStamp;

                if (sampleNo < numSamples) {
                    if (do_samples) p_results[sampleNo] = delta;
                    if (do_average) average += delta;

                    sampleNo++;
                }
            }
        }

        uint32_t invalidSampleNo = sampleNo;
        if (do_samples)  {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }

        if (do_average) {
            sampleNo = invalidSampleNo;
            if (sampleNo > 0)
                *p_avgvalue = average / sampleNo;
            else
                *p_avgvalue = invalidValue;
        }
    }

    static void HandleDelay(const Events& events, const Events& events_RefPin, uint32_t firstEventNo, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
    {
        const bool do_samples = (NULL != p_results);
        const bool do_average = (NULL != p_avgvalue);

        ////////////////////////////////////////////////////////////////////////////
        const unsigned int numEvents = events.size();
        unsigned int eventNo = firstEventNo;
        unsigned int sampleNo = 0;
        double average = 0;

        while (eventNo < numEvents && sampleNo < numSamples) {
            double delta = events[eventNo].second - events_RefPin[eventNo].second;
            eventNo++;

            if (sampleNo < numSamples)  {
                if (do_samples) p_results[sampleNo] = delta;
                if (do_average) average += delta;

                sampleNo++;
            }
        }

        uint32_t invalidSampleNo = sampleNo;

        if (do_samples) {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }

        if (do_average)  {
            sampleNo = invalidSampleNo;
            if (sampleNo > 0)
                *p_avgvalue = average / sampleNo;
            else
                *p_avgvalue = invalidValue;
        }
    }

    static void HandleDutyCycle(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
    {
        const bool do_samples = (NULL != p_results);
        const bool do_average = (NULL != p_avgvalue);

        ////////////////////////////////////////////////////////////////////////////
        const unsigned int numEvents = events.size();
        unsigned int eventNo = firstEventNo;
        unsigned int sampleNo = 0;
        double average = 0;
        double firstStamp = 0;
        uint32_t numValidStamps = 0;

        while (eventNo < numEvents) {
            if (events[eventNo].first & event1)  {
                firstStamp = events[eventNo].second;
                numValidStamps++;
                eventNo++;
                break;
            }
            eventNo++;
        }

        while (eventNo < numEvents && sampleNo < numSamples) {
            double secondStamp = 0;
            double thirdStamp = 0;

            while (eventNo < numEvents) {
                if (events[eventNo].first & event2) {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }

            while (eventNo < numEvents)  {
                if (events[eventNo].first & event1)  {
                    thirdStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }

            if (numValidStamps == 3) {
                double delta1 = secondStamp - firstStamp;
                double delta2 = thirdStamp - firstStamp;

                firstStamp = thirdStamp;
                numValidStamps = 1;

                if (delta2) {
                    double dutyCycle = (delta1 / delta2)*100;

                    if (sampleNo < numSamples) {
                        if (do_samples) p_results[sampleNo] = dutyCycle;
                        if (do_average) average += dutyCycle;

                        sampleNo++;
                    }
                }
            }
        }

        uint32_t invalidSampleNo = sampleNo;
        if (do_samples)  {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }

        if (do_average) {
            sampleNo = invalidSampleNo;
            if (sampleNo > 0)
                *p_avgvalue = average / sampleNo;
            else
                *p_avgvalue = invalidValue;
        }
    }

    static void HandleDigitize(const Events& events, uint32_t firstEventNo, uint32_t event1, uint32_t event2, bool isRelative, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
    {
        const bool do_samples = (NULL != p_results);
        const bool do_average = (NULL != p_avgvalue);

        ////////////////////////////////////////////////////////////////////////////
        const unsigned int numEvents = events.size();
        unsigned int eventNo = firstEventNo;
        unsigned int sampleNo = 0;
        double average = 0;
        double firstStamp = 0;
        uint32_t numValidStamps = 0;

        while (eventNo < numEvents) {
            if (events[eventNo].first & (event1 | event2))  {
                firstStamp = events[eventNo].second;
                break;
            }
            eventNo++;
        }

        while (eventNo < numEvents && sampleNo < numSamples) {

            double secondStamp = 0;

            while (eventNo < numEvents) {
                if (events[eventNo].first & (event1 | event2)) {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }

            if (numValidStamps == 1) {
                numValidStamps = 0;

                double delta = secondStamp - firstStamp;

                if (isRelative) firstStamp = secondStamp;

                if (sampleNo < numSamples) {
                    if (do_samples) p_results[sampleNo] = delta;
                    if (do_average) average += delta;

                    sampleNo++;
                }
            }
        }

        uint32_t invalidSampleNo = sampleNo;
        if (do_samples) {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }

        if (do_average)  {
            sampleNo = invalidSampleNo;
            if (sampleNo > 0)
                *p_avgvalue = average / sampleNo;
            else
                *p_avgvalue = invalidValue;
        }
    }

    static void HandleFrequency(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
    {
        const bool do_samples = (NULL != p_results);
        const bool do_average = (NULL != p_avgvalue);

        ////////////////////////////////////////////////////////////////////////////
        const unsigned int numEvents = events.size();
        unsigned int eventNo = firstEventNo;
        unsigned int sampleNo = 0;
        double average = 0;
        double firstStamp = 0;
        uint32_t numValidStamps = 0;

        while (eventNo < numEvents) {
            if (events[eventNo].first & event1) {
                firstStamp = events[eventNo].second;
                numValidStamps++;
                eventNo++;
                break;
            }
            eventNo++;
        }

        while (eventNo < numEvents && sampleNo < numSamples) {
            double secondStamp = 0;

            while (eventNo < numEvents)  {
                if (events[eventNo].first & event1)  {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }

            if (numValidStamps == 2)  {
                double delta = secondStamp - firstStamp;

                if (delta) {
                    delta = 1. / delta;

                    firstStamp = secondStamp;
                    numValidStamps--;

                    if (sampleNo < numSamples) {
                        if (do_samples) p_results[sampleNo] = delta;
                        if (do_average) average += delta;

                        sampleNo++;
                    }
                }
            }
        }

        uint32_t invalidSampleNo = sampleNo;
        if (do_samples) {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }

        if (do_average)  {
            sampleNo = invalidSampleNo;
            if (sampleNo > 0)
                *p_avgvalue = average / sampleNo;
            else
                *p_avgvalue = invalidValue;
        }
    }

    static void HandlePeriod(const Events& events, uint32_t firstEventNo, uint32_t event1, double* p_results, double* p_avgvalue, uint32_t numSamples, double invalidValue)
    {
        const bool do_samples = (NULL != p_results);
        const bool do_average = (NULL != p_avgvalue);

        ////////////////////////////////////////////////////////////////////////////
        const unsigned int numEvents = events.size();
        unsigned int eventNo = firstEventNo;
        unsigned int sampleNo = 0;
        double average = 0;
        double firstStamp = 0;
        uint32_t numValidStamps = 0;

        while (eventNo < numEvents)  {
            if (events[eventNo].first & event1)  {
                firstStamp = events[eventNo].second;
                numValidStamps++;
                eventNo++;
            break;
            }
            eventNo++;
        }

        while (eventNo < numEvents && sampleNo < numSamples)  {
            double secondStamp = 0;

            while (eventNo < numEvents)  {
                if (events[eventNo].first & event1) {
                    secondStamp = events[eventNo].second;
                    numValidStamps++;
                    eventNo++;
                    break;
                }
                eventNo++;
            }

            if (numValidStamps == 2) {
                double delta = secondStamp - firstStamp;
                firstStamp = secondStamp;
                numValidStamps--;
                if (sampleNo < numSamples) {
                    if (do_samples) p_results[sampleNo] = delta;
                    if (do_average) average += delta;

                    sampleNo++;
                }
            }
        }

        uint32_t invalidSampleNo = sampleNo;
        if (do_samples) {
            sampleNo = invalidSampleNo;
            while (sampleNo < numSamples) {
                p_results[sampleNo] = invalidValue;
                sampleNo++;
            }
        }

        if (do_average)  {
            sampleNo = invalidSampleNo;
            if (sampleNo > 0)
                *p_avgvalue = average / sampleNo;
            else
                *p_avgvalue = invalidValue;
        }
    }

    static uint32_t convertToTsuEvent(TMU_EDGE_TYPE edgeType, TMU_COMPARATOR comparator)
    {
        uint32_t event = 0;
        if (edgeType == TMU_RISING_EDGE)  {
            if (comparator == TMU_CMP_HIGH)
                event = Events::CHR;
            else
                event = Events::CLR;
        }
        else {
            if (comparator == TMU_CMP_HIGH)
                event = Events::CHF;
            else
                event = Events::CLF;
        }
        return event;
    }
};

    //-------------------------------------------------------------------------------
    // Property classes
    //-------------------------------------------------------------------------------

class VI100_TMU_PR_CMP_ISTATE: public UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>
{
public:
    VI100_TMU_PR_CMP_ISTATE (const VI100_TMU_PR_CMP_ISTATE&) = delete;
    VI100_TMU_PR_CMP_ISTATE& operator = (const VI100_TMU_PR_CMP_ISTATE&) = delete;
    ~VI100_TMU_PR_CMP_ISTATE () = default;

    VI100_TMU_PR_CMP_ISTATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TMU_CMP_STATE defaultValue)
        : UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE> (propertyId , usageFlags, maxChannels, defaultValue)
    {
        AddConstraint(TMU_CMP_STATE_LOW  ); ///< the input signal is below both the Vol and Voh levels
        AddConstraint(TMU_CMP_STATE_HIGH ); ///< the input signal is above both the Voh and Vol levels
        AddConstraint(TMU_CMP_STATE_FLOAT); ///< the input signal is above the Vol level and below the Voh level
    }

    void Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_IOH *PrTmuIoh = nullptr;
        VI100_TMU_PR_IOL *PrTmuIol = nullptr;
    } pr;
};

class VI100_TMU_PR_CMP_VSTATE: public UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>
{
public:
    VI100_TMU_PR_CMP_VSTATE (const VI100_TMU_PR_CMP_VSTATE&) = delete;
    VI100_TMU_PR_CMP_VSTATE& operator = (const VI100_TMU_PR_CMP_VSTATE&) = delete;
    ~VI100_TMU_PR_CMP_VSTATE () = default;

    VI100_TMU_PR_CMP_VSTATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TMU_CMP_STATE defaultValue)
        : UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE> (propertyId , usageFlags, maxChannels, defaultValue)
    {
        AddConstraint(TMU_CMP_STATE_LOW  ); ///< the input signal is below both the Vol and Voh levels
        AddConstraint(TMU_CMP_STATE_HIGH ); ///< the input signal is above both the Voh and Vol levels
        AddConstraint(TMU_CMP_STATE_FLOAT); ///< the input signal is above the Vol level and below the Voh level
    }

    void Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_VOH *PrTmuVoh = nullptr;
        VI100_TMU_PR_VOL *PrTmuVol = nullptr;
    } pr;
};

class VI100_TMU_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_CONNECT_PATH>
{
public:
    VI100_TMU_PR_CONNECT_PATH (const VI100_TMU_PR_CONNECT_PATH&) = delete;
    VI100_TMU_PR_CONNECT_PATH& operator = (const VI100_TMU_PR_CONNECT_PATH&) = delete;
    ~VI100_TMU_PR_CONNECT_PATH () = default;

    VI100_TMU_PR_CONNECT_PATH (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, UTL::TMU_CONNECT_PATH defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_CONNECT_PATH> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_DIRECT_TO_DUT);
    }
};

class VI100_TMU_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VI100_TMU_PR_CONNECT_SETUP (const VI100_TMU_PR_CONNECT_SETUP&) = delete;
    VI100_TMU_PR_CONNECT_SETUP& operator = (const VI100_TMU_PR_CONNECT_SETUP&) = delete;
    ~VI100_TMU_PR_CONNECT_SETUP () = default;

    VI100_TMU_PR_CONNECT_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
private:
    bool ValidateImpl (const utl_IPinML& pins,   const UTL_GENERIC_STRUCT& value) const;
};

class VI100_TMU_PR_DIGITAL_FREQ_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VI100_TMU_PR_DIGITAL_FREQ_COUNT (const VI100_TMU_PR_DIGITAL_FREQ_COUNT&) = delete;
    VI100_TMU_PR_DIGITAL_FREQ_COUNT& operator = (const VI100_TMU_PR_DIGITAL_FREQ_COUNT&) = delete;
    ~VI100_TMU_PR_DIGITAL_FREQ_COUNT () = default;

    VI100_TMU_PR_DIGITAL_FREQ_COUNT (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, unsigned defaultValue)
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId, usageFlags, maxChannels, defaultValue)
    { }

    void Read (const utl_IPinML& pins,   UnsignedM1D& invalue) override;
};

class VI100_TMU_PR_DIGITIZE_MODE: public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_DIGITIZE_MODE>
{
public:
    VI100_TMU_PR_DIGITIZE_MODE (const VI100_TMU_PR_DIGITIZE_MODE&) = delete;
    VI100_TMU_PR_DIGITIZE_MODE& operator = (const VI100_TMU_PR_DIGITIZE_MODE&) = delete;
    ~VI100_TMU_PR_DIGITIZE_MODE () = default;

    VI100_TMU_PR_DIGITIZE_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, UTL::TMU_DIGITIZE_MODE defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_DIGITIZE_MODE> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_DIGITIZE_ABSOLUTE);   ///< measurements returned reflect the total elapsed time since the first event.
        AddConstraint(TMU_DIGITIZE_RELATIVE);   ///< measurements returned reflect the elapsed time since the previous event.
    }
};

class VI100_TMU_PR_ILEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VI100_TMU_PR_ILEVELS_SETUP (const VI100_TMU_PR_ILEVELS_SETUP&) = delete;
    VI100_TMU_PR_ILEVELS_SETUP& operator = (const VI100_TMU_PR_ILEVELS_SETUP&) = delete;
    ~VI100_TMU_PR_ILEVELS_SETUP () = default;

    VI100_TMU_PR_ILEVELS_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    { }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_IOH *PrTmuIoh = nullptr;
        VI100_TMU_PR_IOL *PrTmuIol = nullptr;
    } pr;
};

class VI100_TMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    VI100_TMU_PR_INITIALIZE (const VI100_TMU_PR_INITIALIZE&) = delete;
    VI100_TMU_PR_INITIALIZE& operator = (const VI100_TMU_PR_INITIALIZE&) = delete;
    ~VI100_TMU_PR_INITIALIZE () = default;

    VI100_TMU_PR_INITIALIZE ( TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    { }

    bool Validate (const utl_IPinML& pins, const int& value) const override;
    void Write (const utl_IPinML& pins, const int& value) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_DIGITIZE_MODE         *PrTmuDigitizeMode        = nullptr;
        VI100_TMU_PR_INVALID_MEASURE_VALUE *PrTmuMeasureInvalid      = nullptr;
        VI100_TMU_PR_IOH                   *PrTmuIoh                 = nullptr;
        VI100_TMU_PR_IOL                   *PrTmuIol                 = nullptr;
        VI100_TMU_PR_MEASURE_TYPE          *PrTmuMeasureType         = nullptr;
        VI100_TMU_PR_SAMPLES               *PrTmuSamples             = nullptr;
        VI100_TMU_PR_START_COMPARATOR      *PrTmuStartComparator     = nullptr;
        VI100_TMU_PR_START_EDGE            *PrTmuStartEdge           = nullptr;
        VI100_TMU_PR_STOP_COMPARATOR       *PrTmuStopComparator      = nullptr;
        VI100_TMU_PR_STOP_EDGE             *PrTmuStopEdge            = nullptr;
        VI100_TMU_PR_TEST_STATE            *PrTmuTestState           = nullptr;
        VI100_TMU_PR_TIMEOUT               *PrTmuTimeout             = nullptr;
        VI100_TMU_PR_TRIGGER_EDGE          *PrTmuTriggerEdge         = nullptr;
        VI100_TMU_PR_TRIGGER_EVENT_DELAY   *PrTmuTriggerEventDelay   = nullptr;
        VI100_TMU_PR_TRIGGER_SYNC          *PrTmuTriggerSync         = nullptr;
        VI100_TMU_PR_TRIGGER_SYNC_LINE     *PrTmuTriggerSyncLine     = nullptr;
        VI100_TMU_PR_TRIGGER_TIME_DELAY    *PrTmuTriggerTimeDelay    = nullptr;
        VI100_TMU_PR_TRIGGER_TYPE          *PrTmuTriggerType         = nullptr;
        VI100_TMU_PR_VOH                   *PrTmuVoh                 = nullptr;
        VI100_TMU_PR_VOL                   *PrTmuVol                 = nullptr;
        VI100_TMU_PR_MEASURE_MODE          *PrTmuMeasureMode         = nullptr;
        VI100_TMU_PR_DIGITAL_FREQ_COUNT    *PrTmuPulseCount          = nullptr;
        VI100_TMU_PR_READ_RESOLUTION       *PrTmuResolution          = nullptr;
        VI100_TMU_PR_READ_GATE_TIME        *PrTmuGateTime            = nullptr;
    } pr;
};

class VI100_TMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_INVALID_MEASURE_VALUE (const VI100_TMU_PR_INVALID_MEASURE_VALUE&) = delete;
    VI100_TMU_PR_INVALID_MEASURE_VALUE& operator = (const VI100_TMU_PR_INVALID_MEASURE_VALUE&) = delete;
    ~VI100_TMU_PR_INVALID_MEASURE_VALUE () = default;

    VI100_TMU_PR_INVALID_MEASURE_VALUE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D(propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }
};

class VI100_TMU_PR_IOH: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_IOH (const VI100_TMU_PR_IOH&) = delete;
    VI100_TMU_PR_IOH& operator = (const VI100_TMU_PR_IOH&) = delete;
    ~VI100_TMU_PR_IOH () = default;

    VI100_TMU_PR_IOH (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue , numMuxPaths)
    { }


    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_IOH_MIN;
        max = VI100_IOH_MAX;
    }
};

class VI100_TMU_PR_IOH_HYST: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_IOH_HYST (const VI100_TMU_PR_IOH_HYST&) = delete;
    VI100_TMU_PR_IOH_HYST& operator = (const VI100_TMU_PR_IOH_HYST&) = delete;
    ~VI100_TMU_PR_IOH_HYST () = default;

    VI100_TMU_PR_IOH_HYST (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_IOH_HYST_MIN;
        max = VI100_IOH_HYST_MAX;
    }
};

class VI100_TMU_PR_IOL: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_IOL (const VI100_TMU_PR_IOL&) = delete;
    VI100_TMU_PR_IOL& operator = (const VI100_TMU_PR_IOL&) = delete;
    ~VI100_TMU_PR_IOL () = default;

    VI100_TMU_PR_IOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }


    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_IOL_MIN;
        max = VI100_IOL_MAX;
    }
};

class VI100_TMU_PR_IOL_HYST: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_IOL_HYST (const VI100_TMU_PR_IOL_HYST&) = delete;
    VI100_TMU_PR_IOL_HYST& operator = (const VI100_TMU_PR_IOL_HYST&) = delete;
    ~VI100_TMU_PR_IOL_HYST () = default;

    VI100_TMU_PR_IOL_HYST (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_IOL_HYST_MIN;
        max = VI100_IOL_HYST_MAX;
    }
};

class VI100_TMU_PR_MEASURE_COUNT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VI100_TMU_PR_MEASURE_COUNT_SETUP (const VI100_TMU_PR_MEASURE_COUNT_SETUP&) = delete;
    VI100_TMU_PR_MEASURE_COUNT_SETUP& operator = (const VI100_TMU_PR_MEASURE_COUNT_SETUP&) = delete;
    ~VI100_TMU_PR_MEASURE_COUNT_SETUP () = default;

    VI100_TMU_PR_MEASURE_COUNT_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    { }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

private:
    friend void VI100_TMU_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode);
    struct
    {
        VI100_TMU_PR_MEASURE_MODE *PrTmuMeasureMode = nullptr;
        VI100_TMU_PR_VOH          *PrTmuVoh         = nullptr;
        VI100_TMU_PR_VOL          *PrTmuVol         = nullptr;
        VI100_TMU_PR_IOH          *PrTmuIoh         = nullptr;
        VI100_TMU_PR_IOL          *PrTmuIol         = nullptr;
        VI100_TMU_PR_MEASURE_TYPE *PrTmuMeasureType = nullptr;
        VI100_TMU_PR_TRIGGER_TYPE *PrTmuTriggerType = nullptr;
        VI100_TMU_PR_TRIGGER_EDGE *PrTmuTriggerEdge = nullptr;
    } pr;
};

class VI100_TMU_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MEASURE_MODE>
{
public:
    VI100_TMU_PR_MEASURE_MODE (const VI100_TMU_PR_MEASURE_MODE&) = delete;
    VI100_TMU_PR_MEASURE_MODE& operator = (const VI100_TMU_PR_MEASURE_MODE&) = delete;
    ~VI100_TMU_PR_MEASURE_MODE () = default;

    VI100_TMU_PR_MEASURE_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, UTL::TMU_MEASURE_MODE defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MEASURE_MODE> (propertyId , usageFlags , maxChannels,  defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_MEASURE_VOLTAGE);
        AddConstraint(TMU_MEASURE_CURRENT);
    }

    bool Validate (const utl_IPinML& pins, const TMUMeasureModeM1D& value) const override;
    void Write (const utl_IPinML& pins, const TMUMeasureModeM1D& value) override;
};

class VI100_TMU_PR_MEASUREDELAY_REF_PGID: public UTL_PROPERTY_INT_MUX_PM1D
{
public:
    VI100_TMU_PR_MEASUREDELAY_REF_PGID(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, unsigned numMuxPaths) :
            UTL_PROPERTY_INT_MUX_PM1D(propertyId, usageFlags, maxChannels, -2, numMuxPaths)
    {
    }
};

class VI100_TMU_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VI100_TMU_PR_MEASURE_SETUP (const VI100_TMU_PR_MEASURE_SETUP&) = delete;
    VI100_TMU_PR_MEASURE_SETUP& operator = (const VI100_TMU_PR_MEASURE_SETUP&) = delete;
    ~VI100_TMU_PR_MEASURE_SETUP () = default;

    VI100_TMU_PR_MEASURE_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    { }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

private:
    friend void VI100_TMU_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode);
    struct
    {
        VI100_TMU_PR_SAMPLES               *PrTmuSamples             = nullptr;
        VI100_TMU_PR_MEASURE_TYPE          *PrTmuMeasureType         = nullptr;
        VI100_TMU_PR_START_COMPARATOR      *PrTmuStartComparator     = nullptr;
        VI100_TMU_PR_START_EDGE            *PrTmuStartEdge           = nullptr;
        VI100_TMU_PR_STOP_COMPARATOR       *PrTmuStopComparator      = nullptr;
        VI100_TMU_PR_STOP_EDGE             *PrTmuStopEdge            = nullptr;
        VI100_TMU_PR_MEASUREDELAY_REF_PGID *PrTmuMeasureDelayRefPgid = nullptr;
        VI100_TMU_PR_DIGITIZE_MODE         *PrTmuDigitizeMode        = nullptr;
    } pr;
};

class VI100_TMU_PR_MEASURE_TRIGGER_MODE: public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_TRIGGER_MODE>
{
public:
    VI100_TMU_PR_MEASURE_TRIGGER_MODE (const VI100_TMU_PR_MEASURE_TRIGGER_MODE&) = delete;
    VI100_TMU_PR_MEASURE_TRIGGER_MODE& operator = (const VI100_TMU_PR_MEASURE_TRIGGER_MODE&) = delete;
    ~VI100_TMU_PR_MEASURE_TRIGGER_MODE () = default;

    VI100_TMU_PR_MEASURE_TRIGGER_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, UTL::TMU_TRIGGER_MODE defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_TRIGGER_MODE> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_TRIGGER_NOW  );          ///< Trigger immediately.
        AddConstraint(TMU_TRIGGER_START);          ///< Start upon trigger.
    }

    bool Validate(const utl_IPinML& pins, const TMUTriggerModeM1D& value) const override
    {
        return UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_TRIGGER_MODE>::Validate(pins, value) &
               CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_MEASURE_TRIGGER_MODE)");
    }
};

class VI100_TMU_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MEASURE_TYPE>
{
public:
    VI100_TMU_PR_MEASURE_TYPE (const VI100_TMU_PR_MEASURE_TYPE&) = delete;
    VI100_TMU_PR_MEASURE_TYPE& operator = (const VI100_TMU_PR_MEASURE_TYPE&) = delete;
    ~VI100_TMU_PR_MEASURE_TYPE () = default;

    VI100_TMU_PR_MEASURE_TYPE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, UTL::TMU_MEASURE_TYPE defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MEASURE_TYPE> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_MEASURE_FREQUENCY        );  ///< Measure frequency of the signal
        AddConstraint(TMU_MEASURE_DUTY_CYCLE       );  ///< Measure duty-cycle of the signal
        AddConstraint(TMU_MEASURE_PERIOD           );  ///< Measure period of the signal
        AddConstraint(TMU_MEASURE_DELAY            );  ///< Measure propagation delay of the signal
        AddConstraint(TMU_MEASURE_RISE_TIME        );  ///< Measure rise-time of the signal
        AddConstraint(TMU_MEASURE_FALL_TIME        );  ///< Measure fall-time of the signal
        AddConstraint(TMU_MEASURE_DIGITIZED        );  ///< Measure digitized event timing of the signal
        AddConstraint(TMU_MEASURE_PULSE_WIDTH      );  ///< Measure pulse-width of the signal
        AddConstraint(TMU_MEASURE_FREQUENCY_COUNTER);  ///< Measure the signal frequency using counter
    }
};

class VI100_TMU_PR_MUX_MODE: public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MUX_MODE>
{
public:
    VI100_TMU_PR_MUX_MODE (const VI100_TMU_PR_MUX_MODE&) = delete;
    VI100_TMU_PR_MUX_MODE& operator = (const VI100_TMU_PR_MUX_MODE&) = delete;
    ~VI100_TMU_PR_MUX_MODE () = default;

    VI100_TMU_PR_MUX_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, UTL::TMU_MUX_MODE defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MUX_MODE> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_NON_MUXED);
        AddConstraint(TMU_DUAL_MUXED);
    }
};

class VI100_TMU_PR_RANGE_IMAX: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_RANGE_IMAX (const VI100_TMU_PR_RANGE_IMAX&) = delete;
    VI100_TMU_PR_RANGE_IMAX& operator = (const VI100_TMU_PR_RANGE_IMAX&) = delete;
    ~VI100_TMU_PR_RANGE_IMAX () = default;

    VI100_TMU_PR_RANGE_IMAX (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const override;
    void Read (const utl_IPinML& pins, FloatM1D& invalue) override;
};

class VI100_TMU_PR_RANGE_IMIN: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_RANGE_IMIN (const VI100_TMU_PR_RANGE_IMIN&) = delete;
    VI100_TMU_PR_RANGE_IMIN& operator = (const VI100_TMU_PR_RANGE_IMIN&) = delete;
    ~VI100_TMU_PR_RANGE_IMIN () = default;

    VI100_TMU_PR_RANGE_IMIN (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const override;
    void Read (const utl_IPinML& pins, FloatM1D& invalue) override;
};

class VI100_TMU_PR_RANGE_VMAX: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_RANGE_VMAX (const VI100_TMU_PR_RANGE_VMAX&) = delete;
    VI100_TMU_PR_RANGE_VMAX& operator = (const VI100_TMU_PR_RANGE_VMAX&) = delete;
    ~VI100_TMU_PR_RANGE_VMAX () = default;

    VI100_TMU_PR_RANGE_VMAX (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (double& mini, double& maxi) const override
    {
        mini = VI100_RANGE_VMAX_MIN;
        maxi = VI100_RANGE_VMAX_MAX;
    }
    void Read (const utl_IPinML& pins, FloatM1D& invalue) override;
};

class VI100_TMU_PR_RANGE_VMIN: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_RANGE_VMIN (const VI100_TMU_PR_RANGE_VMIN&) = delete;
    VI100_TMU_PR_RANGE_VMIN& operator = (const VI100_TMU_PR_RANGE_VMIN&) = delete;
    ~VI100_TMU_PR_RANGE_VMIN () = default;

    VI100_TMU_PR_RANGE_VMIN (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (double& mini, double& maxi) const override
    {
        mini = VI100_RANGE_VMIN_MIN;
        maxi = VI100_RANGE_VMIN_MAX;
    }
    void Read (const utl_IPinML& pins, FloatM1D& invalue) override;
};

class VI100_TMU_PR_READ_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VI100_TMU_PR_READ_AVERAGE (const VI100_TMU_PR_READ_AVERAGE&) = delete;
    VI100_TMU_PR_READ_AVERAGE& operator = (const VI100_TMU_PR_READ_AVERAGE&) = delete;
    ~VI100_TMU_PR_READ_AVERAGE () = default;

    VI100_TMU_PR_READ_AVERAGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxChannels, defaultValue)
    { }

    void Read (const utl_IPinML& pins, FloatM1D& value) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_MEASURE_TYPE          *PrTmuMeasureType         = nullptr;
        VI100_TMU_PR_SAMPLES               *PrTmuSamples             = nullptr;
        VI100_TMU_PR_TRIGGER_EVENT_DELAY   *PrTmuTriggerEventDelay   = nullptr;
        VI100_TMU_PR_INVALID_MEASURE_VALUE *PrTmuMeasureInvalid      = nullptr;
        VI100_TMU_PR_MEASUREDELAY_REF_PGID *PrTmuMeasureDelayRefPgid = nullptr;
        VI100_TMU_PR_START_COMPARATOR      *PrTmuStartComparator     = nullptr;
        VI100_TMU_PR_START_EDGE            *PrTmuStartEdge           = nullptr;
        VI100_TMU_PR_STOP_COMPARATOR       *PrTmuStopComparator      = nullptr;
        VI100_TMU_PR_STOP_EDGE             *PrTmuStopEdge            = nullptr;
        VI100_TMU_PR_DIGITIZE_MODE         *PrTmuDigitizeMode        = nullptr;
    } pr;
};

class VI100_TMU_PR_READ_RESOLUTION: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VI100_TMU_PR_READ_RESOLUTION (const VI100_TMU_PR_READ_RESOLUTION&) = delete;
    VI100_TMU_PR_READ_RESOLUTION& operator = (const VI100_TMU_PR_READ_RESOLUTION&) = delete;
    ~VI100_TMU_PR_READ_RESOLUTION () = default;

    VI100_TMU_PR_READ_RESOLUTION (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, defaultValue)
    { }

    void Read (const utl_IPinML& pins,   FloatM1D& invalue) override;
};

class VI100_TMU_PR_READ_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D
{
public:
    VI100_TMU_PR_READ_SAMPLES (const VI100_TMU_PR_READ_SAMPLES&) = delete;
    VI100_TMU_PR_READ_SAMPLES& operator = (const VI100_TMU_PR_READ_SAMPLES&) = delete;
    ~VI100_TMU_PR_READ_SAMPLES () = default;

    VI100_TMU_PR_READ_SAMPLES (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_FLOAT_PM2D (propertyId , usageFlags)
    { }

    void Read (const utl_IPinML& pins, FloatM2D& value) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_MEASURE_TYPE          *PrTmuMeasureType         = nullptr;
        VI100_TMU_PR_SAMPLES               *PrTmuSamples             = nullptr;
        VI100_TMU_PR_TRIGGER_EVENT_DELAY   *PrTmuTriggerEventDelay   = nullptr;
        VI100_TMU_PR_INVALID_MEASURE_VALUE *PrTmuMeasureInvalid      = nullptr;
        VI100_TMU_PR_MEASUREDELAY_REF_PGID *PrTmuMeasureDelayRefPgid = nullptr;
        VI100_TMU_PR_START_COMPARATOR      *PrTmuStartComparator     = nullptr;
        VI100_TMU_PR_START_EDGE            *PrTmuStartEdge           = nullptr;
        VI100_TMU_PR_STOP_COMPARATOR       *PrTmuStopComparator      = nullptr;
        VI100_TMU_PR_STOP_EDGE             *PrTmuStopEdge            = nullptr;
        VI100_TMU_PR_DIGITIZE_MODE         *PrTmuDigitizeMode        = nullptr;
    } pr;
};

class VI100_TMU_PR_READ_STATUS: public UTL_PROPERTY_ENUM_PM1D<TMU_STATUS>
{
public:
    VI100_TMU_PR_READ_STATUS (const VI100_TMU_PR_READ_STATUS&) = delete;
    VI100_TMU_PR_READ_STATUS& operator = (const VI100_TMU_PR_READ_STATUS&) = delete;
    ~VI100_TMU_PR_READ_STATUS () = default;

    VI100_TMU_PR_READ_STATUS (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TMU_STATUS defaultValue)
        : UTL_PROPERTY_ENUM_PM1D<TMU_STATUS> (propertyId , usageFlags , maxChannels, defaultValue)
    {
        AddConstraint(TMU_STATUS_IDLE     );   ///< TMU is not measuring and there is no error condition
        AddConstraint(TMU_STATUS_BUSY     );   ///< TMU is either armed or making a measurement
        AddConstraint(TMU_STATUS_MEASURING);   ///< TMU trigger has occurred and a measurement is being made
        AddConstraint(TMU_STATUS_OVERFLOW );   ///< set if the last measurement had an overflow
    }

    void Read (const utl_IPinML& pins, TMUStatusM1D& value) override;
private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_MEASURE_TYPE *PrTmuMeasureType = nullptr;
    } pr;
};

class VI100_TMU_PR_SAMPLES: public UTL_PROPERTY_UNSIGNED_MUX_PM1D
{
public:
    VI100_TMU_PR_SAMPLES (const VI100_TMU_PR_SAMPLES&) = delete;
    VI100_TMU_PR_SAMPLES& operator = (const VI100_TMU_PR_SAMPLES&) = delete;
    ~VI100_TMU_PR_SAMPLES () = default;

    VI100_TMU_PR_SAMPLES (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, unsigned defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_UNSIGNED_MUX_PM1D (propertyId , usageFlags , maxChannels,  defaultValue, numMuxPaths)
    { };

    void GetConstraints (unsigned int& min, unsigned int& max) const override
    {
        min = VI100_SAMPLES_MIN;
        max = VI100_SAMPLES_MAX;
    }
};

class VI100_TMU_PR_START: public UTL_PROPERTY_INT_PINML
{
public:
    VI100_TMU_PR_START (const VI100_TMU_PR_START&) = delete;
    VI100_TMU_PR_START& operator = (const VI100_TMU_PR_START&) = delete;
    ~VI100_TMU_PR_START () = default;

    VI100_TMU_PR_START ( TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    { }

    void Write (const utl_IPinML& pins, const int& value) override;
    bool validate(const utl_IPinML& pins, TMU_TRIGGER_TYPE& trigType, int& syncLine);
    void setup(const utl_IPinML& pins, Core::Resource& rsrcALL);
    void start(const utl_IPinML& pins, TMU_TRIGGER_TYPE trigType, int syncLine, const Core::Resource& rsrcALL);

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_MEASURE_TYPE *PrTmuMeasureType = nullptr;
        VI100_TMU_PR_TRIGGER_TYPE *PrTmuTriggerType = nullptr;
        VI100_TMU_PR_SAMPLES *PrTmuSamples = nullptr;
        VI100_TMU_PR_TRIGGER_EVENT_DELAY *PrTmuTriggerEventDelay = nullptr;
        VI100_TMU_PR_START_EDGE *PrTmuStartEdge = nullptr;
        VI100_TMU_PR_STOP_EDGE *PrTmuStopEdge = nullptr;
        VI100_TMU_PR_MEASURE_MODE *PrTmuMeasureMode = nullptr;
        VI100_TMU_PR_VOH *PrTmuVoh = nullptr;
        VI100_TMU_PR_VOL *PrTmuVol = nullptr;
        VI100_TMU_PR_IOH *PrTmuIoh = nullptr;
        VI100_TMU_PR_IOL *PrTmuIol = nullptr;
        VI100_TMU_PR_START_COMPARATOR *PrTmuStartComparator = nullptr;
        VI100_TMU_PR_STOP_COMPARATOR *PrTmuStopComparator = nullptr;
        VI100_TMU_PR_MEASUREDELAY_REF_PGID *PrTmuMeasureDelayRefPgid = nullptr;
        VI100_TMU_PR_TRIGGER_SYNC_LINE *PrTmuTriggerSyncLine = nullptr;
    } pr;
};

class VI100_TMU_PR_START_COMPARATOR: public UTL_PROPERTY_ENUM_MUX_PM1D<TMU_COMPARATOR>
{
public:
    VI100_TMU_PR_START_COMPARATOR (const VI100_TMU_PR_START_COMPARATOR&) = delete;
    VI100_TMU_PR_START_COMPARATOR& operator = (const VI100_TMU_PR_START_COMPARATOR&) = delete;
    ~VI100_TMU_PR_START_COMPARATOR () = default;

    VI100_TMU_PR_START_COMPARATOR (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TMU_COMPARATOR defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<TMU_COMPARATOR> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_CMP_HIGH); ///< Use high voltage comparator (VOH)
        AddConstraint(TMU_CMP_LOW ); ///< Use low voltage comparator (VOL)
    }
};

class VI100_TMU_PR_START_EDGE: public UTL_PROPERTY_ENUM_MUX_PM1D<TMU_EDGE_TYPE>
{
public:
    VI100_TMU_PR_START_EDGE (const VI100_TMU_PR_START_EDGE&) = delete;
    VI100_TMU_PR_START_EDGE& operator = (const VI100_TMU_PR_START_EDGE&) = delete;
    ~VI100_TMU_PR_START_EDGE () = default;

    VI100_TMU_PR_START_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TMU_EDGE_TYPE defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<TMU_EDGE_TYPE> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_RISING_EDGE );
        AddConstraint(TMU_FALLING_EDGE);
    }
};

class VI100_TMU_PR_STOP_COMPARATOR: public UTL_PROPERTY_ENUM_MUX_PM1D<TMU_COMPARATOR>
{
public:
    VI100_TMU_PR_STOP_COMPARATOR (const VI100_TMU_PR_STOP_COMPARATOR&) = delete;
    VI100_TMU_PR_STOP_COMPARATOR& operator = (const VI100_TMU_PR_STOP_COMPARATOR&) = delete;
    ~VI100_TMU_PR_STOP_COMPARATOR () = default;

    VI100_TMU_PR_STOP_COMPARATOR (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TMU_COMPARATOR defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<TMU_COMPARATOR> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_CMP_HIGH); ///< Use high voltage comparator (VOH)
        AddConstraint(TMU_CMP_LOW ); ///< Use low voltage comparator (VOL)
    }
};

class VI100_TMU_PR_STOP_EDGE: public UTL_PROPERTY_ENUM_MUX_PM1D<TMU_EDGE_TYPE>
{
public:
    VI100_TMU_PR_STOP_EDGE (const VI100_TMU_PR_STOP_EDGE&) = delete;
    VI100_TMU_PR_STOP_EDGE& operator = (const VI100_TMU_PR_STOP_EDGE&) = delete;
    ~VI100_TMU_PR_STOP_EDGE () = default;

    VI100_TMU_PR_STOP_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TMU_EDGE_TYPE defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<TMU_EDGE_TYPE> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_RISING_EDGE );
        AddConstraint(TMU_FALLING_EDGE);
    }
};

class VI100_TMU_PR_TEST_CMP_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VI100_TMU_PR_TEST_CMP_SETUP (const VI100_TMU_PR_TEST_CMP_SETUP&) = delete;
    VI100_TMU_PR_TEST_CMP_SETUP& operator = (const VI100_TMU_PR_TEST_CMP_SETUP&) = delete;
    ~VI100_TMU_PR_TEST_CMP_SETUP () = default;

    VI100_TMU_PR_TEST_CMP_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    { }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_VOH *PrTmuVoh = nullptr;
        VI100_TMU_PR_VOL *PrTmuVol = nullptr;
        VI100_TMU_PR_IOH *PrTmuIoh = nullptr;
        VI100_TMU_PR_IOL *PrTmuIol = nullptr;
        VI100_TMU_PR_TEST_STATE *PrTmuTestState     = nullptr;
        VI100_TMU_PR_MEASURE_MODE *PrTmuMeasureMode = nullptr;
    } pr;
};

class VI100_TMU_PR_TEST_STATE: public UTL_PROPERTY_ENUM_MUX_PM1D<TM_RESULT>
{
public:
    VI100_TMU_PR_TEST_STATE (const VI100_TMU_PR_TEST_STATE&) = delete;
    VI100_TMU_PR_TEST_STATE& operator = (const VI100_TMU_PR_TEST_STATE&) = delete;
    ~VI100_TMU_PR_TEST_STATE () = default;

    VI100_TMU_PR_TEST_STATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TM_RESULT defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<TM_RESULT> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TM_PASS      );             ///< Test passed.
        AddConstraint(TM_FAIL      );             ///< Test failed.
    }
};

class VI100_TMU_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    VI100_TMU_PR_TIMEOUT (const VI100_TMU_PR_TIMEOUT&) = delete;
    VI100_TMU_PR_TIMEOUT& operator = (const VI100_TMU_PR_TIMEOUT&) = delete;
    ~VI100_TMU_PR_TIMEOUT () = default;

    VI100_TMU_PR_TIMEOUT (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, double defaultValue)
        : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags, defaultValue)
    { }

    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_TIMEOUT_MIN;
        max = VI100_TIMEOUT_MAX;
    }
};

class VI100_TMU_PR_TIMEOUT_BOOL: public UTL_PROPERTY_BOOL_PM1D
{
public:
    VI100_TMU_PR_TIMEOUT_BOOL (const VI100_TMU_PR_TIMEOUT_BOOL&) = delete;
    VI100_TMU_PR_TIMEOUT_BOOL& operator = (const VI100_TMU_PR_TIMEOUT_BOOL&) = delete;
    ~VI100_TMU_PR_TIMEOUT_BOOL () = default;

    VI100_TMU_PR_TIMEOUT_BOOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, bool defaultValue)
            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, defaultValue)
    { }

    void Read (const utl_IPinML& pins, BoolM1D& value) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_TIMEOUT                *PrTmuTimeout             = nullptr;
        VI100_TMU_PR_MEASURE_TYPE           *PrTmuMeasureType         = nullptr;
        VI100_TMU_PR_MEASUREDELAY_REF_PGID  *PrTmuMeasureDelayRefPgid = nullptr;
    } pr;
};

class VI100_TMU_PR_TRIGGER_DELAY_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VI100_TMU_PR_TRIGGER_DELAY_SETUP (const VI100_TMU_PR_TRIGGER_DELAY_SETUP&) = delete;
    VI100_TMU_PR_TRIGGER_DELAY_SETUP& operator = (const VI100_TMU_PR_TRIGGER_DELAY_SETUP&) = delete;
    ~VI100_TMU_PR_TRIGGER_DELAY_SETUP () = default;

    VI100_TMU_PR_TRIGGER_DELAY_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    { }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_TRIGGER_EVENT_DELAY    *PrTmuTriggerEventDelay = nullptr;
        VI100_TMU_PR_TRIGGER_TIME_DELAY     *PrTmuTriggerTimeDelay  = nullptr;
    } pr;
};

class VI100_TMU_PR_TRIGGER_EDGE: public UTL_PROPERTY_ENUM_MUX_PM1D<TMU_EDGE_TYPE>
{
public:
    VI100_TMU_PR_TRIGGER_EDGE (const VI100_TMU_PR_TRIGGER_EDGE&) = delete;
    VI100_TMU_PR_TRIGGER_EDGE& operator = (const VI100_TMU_PR_TRIGGER_EDGE&) = delete;
    ~VI100_TMU_PR_TRIGGER_EDGE () = default;

    VI100_TMU_PR_TRIGGER_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TMU_EDGE_TYPE defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<TMU_EDGE_TYPE> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_RISING_EDGE );
        AddConstraint(TMU_FALLING_EDGE);
    }
};

class VI100_TMU_PR_TRIGGER_EVENT_DELAY: public UTL_PROPERTY_UNSIGNED_MUX_PM1D
{
public:
    VI100_TMU_PR_TRIGGER_EVENT_DELAY (const VI100_TMU_PR_TRIGGER_EVENT_DELAY&) = delete;
    VI100_TMU_PR_TRIGGER_EVENT_DELAY& operator = (const VI100_TMU_PR_TRIGGER_EVENT_DELAY&) = delete;
    ~VI100_TMU_PR_TRIGGER_EVENT_DELAY () = default;

    VI100_TMU_PR_TRIGGER_EVENT_DELAY (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, unsigned defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_UNSIGNED_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (unsigned int & min, unsigned int & max) const override
    {
        min = VI100_TRIGGER_EVENT_DELAY_MIN;
        max = VI100_TRIGGER_EVENT_DELAY_MAX;
    }
};

class VI100_TMU_PR_TRIGGER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VI100_TMU_PR_TRIGGER_SETUP (const VI100_TMU_PR_TRIGGER_SETUP&) = delete;
    VI100_TMU_PR_TRIGGER_SETUP& operator = (const VI100_TMU_PR_TRIGGER_SETUP&) = delete;
    ~VI100_TMU_PR_TRIGGER_SETUP () = default;

    VI100_TMU_PR_TRIGGER_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    { }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;


private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_TRIGGER_TYPE *PrTmuTriggerType = nullptr;
        VI100_TMU_PR_TRIGGER_EDGE *PrTmuTriggerEdge = nullptr;
        VI100_TMU_PR_TRIGGER_SYNC *PrTmuTriggerSync = nullptr;
        VI100_TMU_PR_TRIGGER_SYNC_LINE *PrTmuTriggerSyncLine = nullptr;
    } pr;
};

class VI100_TMU_PR_TRIGGER_SYNC: public UTL_PROPERTY_STRING_MUX_PM1D
{
public:
    VI100_TMU_PR_TRIGGER_SYNC (const VI100_TMU_PR_TRIGGER_SYNC&) = delete;
    VI100_TMU_PR_TRIGGER_SYNC& operator = (const VI100_TMU_PR_TRIGGER_SYNC&) = delete;
    ~VI100_TMU_PR_TRIGGER_SYNC () = default;

    VI100_TMU_PR_TRIGGER_SYNC (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, const char * defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_STRING_MUX_PM1D (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    { }
};

class VI100_TMU_PR_TRIGGER_SYNC_LINE: public UTL_PROPERTY_INT_MUX_PM1D
{
public:
    VI100_TMU_PR_TRIGGER_SYNC_LINE (const VI100_TMU_PR_TRIGGER_SYNC_LINE&) = delete;
    VI100_TMU_PR_TRIGGER_SYNC_LINE& operator = (const VI100_TMU_PR_TRIGGER_SYNC_LINE&) = delete;
    ~VI100_TMU_PR_TRIGGER_SYNC_LINE () = default;
    VI100_TMU_PR_TRIGGER_SYNC_LINE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, unsigned numMuxPaths) :
            UTL_PROPERTY_INT_MUX_PM1D (propertyId, usageFlags, maxChannels, 0, numMuxPaths)
    { }
};

class VI100_TMU_PR_TRIGGER_TIME_DELAY: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_TRIGGER_TIME_DELAY (const VI100_TMU_PR_TRIGGER_TIME_DELAY&) = delete;
    VI100_TMU_PR_TRIGGER_TIME_DELAY& operator = (const VI100_TMU_PR_TRIGGER_TIME_DELAY&) = delete;
    ~VI100_TMU_PR_TRIGGER_TIME_DELAY () = default;

    VI100_TMU_PR_TRIGGER_TIME_DELAY (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_TRIGGER_TIME_DELAY_MIN;
        max = VI100_TRIGGER_TIME_DELAY_MAX;
    }
};

class VI100_TMU_PR_TRIGGER_TYPE: public UTL_PROPERTY_ENUM_MUX_PM1D<TMU_TRIGGER_TYPE>
{
public:
    VI100_TMU_PR_TRIGGER_TYPE (const VI100_TMU_PR_TRIGGER_TYPE&) = delete;
    VI100_TMU_PR_TRIGGER_TYPE& operator = (const VI100_TMU_PR_TRIGGER_TYPE&) = delete;
    ~VI100_TMU_PR_TRIGGER_TYPE () = default;

    VI100_TMU_PR_TRIGGER_TYPE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TMU_TRIGGER_TYPE defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_ENUM_MUX_PM1D<TMU_TRIGGER_TYPE> (propertyId , usageFlags , maxChannels, defaultValue, numMuxPaths)
    {
        AddConstraint(TMU_TRIGGER_IMMEDIATE );
        AddConstraint(TMU_TRIGGER_ON_PIN    );  ///< The trigger is connected to an instrument pin
        AddConstraint(TMU_TRIGGER_ON_SYNCREF);  ///< The trigger is connected to a Sync Reference
    }
};

class VI100_TMU_PR_VLEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VI100_TMU_PR_VLEVELS_SETUP (const VI100_TMU_PR_VLEVELS_SETUP&) = delete;
    VI100_TMU_PR_VLEVELS_SETUP& operator = (const VI100_TMU_PR_VLEVELS_SETUP&) = delete;
    ~VI100_TMU_PR_VLEVELS_SETUP () = default;

    VI100_TMU_PR_VLEVELS_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    { }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

private:
    friend class ::VI100_TMU_DRIVER;
    struct
    {
        VI100_TMU_PR_VOH *PrTmuVoh = nullptr;
        VI100_TMU_PR_VOL *PrTmuVol = nullptr;
    } pr;
};

class VI100_TMU_PR_VOH: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_VOH (const VI100_TMU_PR_VOH&) = delete;
    VI100_TMU_PR_VOH& operator = (const VI100_TMU_PR_VOH&) = delete;
    ~VI100_TMU_PR_VOH () = default;

    VI100_TMU_PR_VOH (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }


    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_VOH_MIN;
        max = VI100_VOH_MAX;
    }
};

class VI100_TMU_PR_VOH_HYST: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_VOH_HYST (const VI100_TMU_PR_VOH_HYST&) = delete;
    VI100_TMU_PR_VOH_HYST& operator = (const VI100_TMU_PR_VOH_HYST&) = delete;
    ~VI100_TMU_PR_VOH_HYST () = default;

    VI100_TMU_PR_VOH_HYST (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_VOH_HYST_MIN;
        max = VI100_VOH_HYST_MAX;
    }
};

class VI100_TMU_PR_VOL: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_VOL (const VI100_TMU_PR_VOL&) = delete;
    VI100_TMU_PR_VOL& operator = (const VI100_TMU_PR_VOL&) = delete;
    ~VI100_TMU_PR_VOL () = default;

    VI100_TMU_PR_VOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }


    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_VOL_MIN;
        max = VI100_VOL_MAX;
    }
};

class VI100_TMU_PR_VOL_HYST: public UTL_PROPERTY_FLOAT_MUX_PM1D
{
public:
    VI100_TMU_PR_VOL_HYST (const VI100_TMU_PR_VOL_HYST&) = delete;
    VI100_TMU_PR_VOL_HYST& operator = (const VI100_TMU_PR_VOL_HYST&) = delete;
    ~VI100_TMU_PR_VOL_HYST () = default;

    VI100_TMU_PR_VOL_HYST (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue, unsigned numMuxPaths)
        : UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, usageFlags, maxChannels, defaultValue, numMuxPaths)
    { }

    void GetConstraints (double& min, double& max) const override
    {
        min = VI100_VOL_HYST_MIN;
        max = VI100_VOL_HYST_MAX;
    }
};

class VI100_TMU_PR_READ_GATE_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VI100_TMU_PR_READ_GATE_TIME (const VI100_TMU_PR_READ_GATE_TIME&) = delete;
    VI100_TMU_PR_READ_GATE_TIME& operator = (const VI100_TMU_PR_READ_GATE_TIME&) = delete;
    ~VI100_TMU_PR_READ_GATE_TIME () = default;

    VI100_TMU_PR_READ_GATE_TIME (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double defaultValue)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, defaultValue)
    { }

    void Read (const utl_IPinML& pins, FloatM1D& invalue) override;
};



} // end of anonymous namespace

//---------------------------------------------------------------------------------------
// VI100_TMU_DRIVER
//---------------------------------------------------------------------------------------
int VI100_TMU_DRIVER::hwType16(0);
int VI100_TMU_DRIVER::hwType32(0);

//---------------------------------------------------------------------------------------
// Constructor
VI100_TMU_DRIVER::VI100_TMU_DRIVER()
  : UTL_DRIVER(LTXC::VI100_TMU::DRIVER_NAME, LTXC::VI100_TMU::GENERIC_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // register all supported hardware types
    hwType16 = RegisterHardwareType(UTL_PHX_HWTYPE_VI100_16, UTL_PHX_FAMILY_NAME_VI100);
    hwType32 = RegisterHardwareType(UTL_PHX_HWTYPE_VI100_32, UTL_PHX_FAMILY_NAME_VI100);
}

VI100_TMU_DRIVER::~VI100_TMU_DRIVER()
{
}

//---------------------------------------------------------------------------------------
// BoardIDs - sets flag to 'unload' driver if "PHX_VI100" board does not exist
void VI100_TMU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST& crate_board_info, bool& OkayToUnload)
{
    OkayToUnload = true;
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string boardName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (boardName.empty() || boardName.compare("PHX"))
        return; // no tester type found (when no user_config) or unsupported tester type
    // BoardIDs is defined in the driver base class
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_VI100_16);
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_VI100_32);
}

//-------------------------------------------------------------------------------
// Driver Initialization
void VI100_TMU_DRIVER::Initialize( UTL_DRIVER_MODE mode)
{
    // Find the max supported VI100 channels
    LTXC::Core::Resource vi100Rsrcs(UTL_PHX_HWTYPE_VI100);
    const     int  numVI100Rsrc(vi100Rsrcs.getArraySize());
    const     int  maxResources(numVI100Rsrc); // when config driver is available this should be defined.
    constexpr unsigned  numMuxPaths(NUM_RESOURCES_PER_CHANNEL);
    constexpr unsigned  numMuxSegs(MAX_RESOURCES_PER_SEGMENT);

    //-------------------------------------------------------------------------------
    // Property modes
    UTL_PROPERTY_DESCRIPTION  CACHE                      =  UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_WRITE  |  UTL_PROPERTY_WITHOUT_READ                                 |  UTL_PROPERTY_WITHOUT_VALIDATE                                                                                                                |  UTL_PROPERTY_WITHOUT_GLOBAL_SS );
    // UTL_PROPERTY_DESCRIPTION  CACHE_NC_CONSTRAINTS       =  UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_WRITE  |  UTL_PROPERTY_WITHOUT_READ                                 |  UTL_PROPERTY_WITHOUT_VALIDATE  |  UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS                                                                  |  UTL_PROPERTY_WITHOUT_GLOBAL_SS );
    UTL_PROPERTY_DESCRIPTION  CACHE_VALID                =  UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_WRITE  |  UTL_PROPERTY_WITHOUT_READ                                                                                                                                                                                 |  UTL_PROPERTY_WITHOUT_GLOBAL_SS );
    UTL_PROPERTY_DESCRIPTION  READ                       =  UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_WRITE                                |  UTL_PROPERTY_WITHOUT_CACHE  |  UTL_PROPERTY_WITHOUT_VALIDATE                                                                                                                |  UTL_PROPERTY_WITHOUT_GLOBAL_SS );
    UTL_PROPERTY_DESCRIPTION  READ_CACHE                 =  UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_WRITE                                                               |  UTL_PROPERTY_WITHOUT_VALIDATE                                                                                                                |  UTL_PROPERTY_WITHOUT_GLOBAL_SS );
    UTL_PROPERTY_DESCRIPTION  READ_NC_CONSTRAINTS        =  UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_WRITE                                |  UTL_PROPERTY_WITHOUT_CACHE  |  UTL_PROPERTY_WITHOUT_VALIDATE  |  UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS                                                                  |  UTL_PROPERTY_WITHOUT_GLOBAL_SS );
    UTL_PROPERTY_DESCRIPTION  WRITE                      =  UTL_PROPERTY_DESCRIPTION (                                UTL_PROPERTY_WITHOUT_READ  |  UTL_PROPERTY_WITHOUT_CACHE  |  UTL_PROPERTY_WITHOUT_VALIDATE                                                                                                                |  UTL_PROPERTY_WITHOUT_GLOBAL_SS );
    UTL_PROPERTY_DESCRIPTION  WRITE_VALID                =  UTL_PROPERTY_DESCRIPTION (                                UTL_PROPERTY_WITHOUT_READ  |  UTL_PROPERTY_WITHOUT_CACHE                                                                                                                                                  |  UTL_PROPERTY_WITHOUT_GLOBAL_SS );
    UTL_PROPERTY_DESCRIPTION  WRITE_VALID_CACHE          =  UTL_PROPERTY_DESCRIPTION (                                UTL_PROPERTY_WITHOUT_READ                                                                                                                                                                                 |  UTL_PROPERTY_WITHOUT_GLOBAL_SS );

    // Instantiate and register CACHE properties
    // keep alignment within groups of properties
    VI100_TMU_PR_CONNECT_PATH           *PrTmuConnectPath         =  new  VI100_TMU_PR_CONNECT_PATH           (TMU_PR_CONNECT_PATH,           CACHE                 ,  maxResources,      VI100_CONNECT_PATH_DFLT          , numMuxPaths);
    VI100_TMU_PR_CONNECT_SETUP          *PrTmuConnectSetup        =  new  VI100_TMU_PR_CONNECT_SETUP          (TMU_PR_CONNECT_SETUP,          CACHE_VALID);
    VI100_TMU_PR_DIGITIZE_MODE          *PrTmuDigitizeMode        =  new  VI100_TMU_PR_DIGITIZE_MODE          (TMU_PR_DIGITIZE_MODE,          CACHE_VALID           ,  maxResources,      VI100_DIGITIZE_MODE_DFLT         , numMuxPaths);
    VI100_TMU_PR_INVALID_MEASURE_VALUE  *PrTmuMeasureInvalid      =  new  VI100_TMU_PR_INVALID_MEASURE_VALUE  (TMU_PR_INVALID_MEASURE_VALUE,  CACHE                 ,  maxResources,      VI100_UTL_FAIL_VALUE             , numMuxPaths);
    VI100_TMU_PR_IOH                    *PrTmuIoh                 =  new  VI100_TMU_PR_IOH                    (TMU_PR_IOH,                    CACHE_VALID           ,  maxResources,      VI100_IOH_DFLT                   , numMuxPaths);
    VI100_TMU_PR_IOH_HYST               *PrTmuIohHyst             =  new  VI100_TMU_PR_IOH_HYST               (TMU_PR_IOH_HYST,               CACHE_VALID           ,  maxResources,      VI100_IOH_HYST_DFLT              , numMuxPaths);
    VI100_TMU_PR_IOL                    *PrTmuIol                 =  new  VI100_TMU_PR_IOL                    (TMU_PR_IOL,                    CACHE_VALID           ,  maxResources,      VI100_IOL_DFLT                   , numMuxPaths);
    VI100_TMU_PR_IOL_HYST               *PrTmuIolHyst             =  new  VI100_TMU_PR_IOL_HYST               (TMU_PR_IOL_HYST,               CACHE_VALID           ,  maxResources,      VI100_IOL_HYST_DFLT              , numMuxPaths);
    VI100_TMU_PR_MEASURE_TRIGGER_MODE   *PrTmuMeasureTriggerMode  =  new  VI100_TMU_PR_MEASURE_TRIGGER_MODE   (TMU_PR_MEASURE_TRIGGER_MODE,   CACHE_VALID           ,  maxResources,      VI100_MEASURE_TRIGGER_MODE_DFLT  , numMuxPaths);
    VI100_TMU_PR_MEASURE_TYPE           *PrTmuMeasureType         =  new  VI100_TMU_PR_MEASURE_TYPE           (TMU_PR_MEASURE_TYPE,           CACHE_VALID           ,  maxResources,      VI100_MEASURE_TYPE_DFLT          , numMuxPaths);
    VI100_TMU_PR_MEASUREDELAY_REF_PGID  *PrTmuMeasureDelayRefPgid =  new  VI100_TMU_PR_MEASUREDELAY_REF_PGID  ((TMU_PR) 0,                    CACHE                 ,  maxResources,                                         numMuxPaths);
    VI100_TMU_PR_MUX_MODE               *PrTmuMuxMode             =  new  VI100_TMU_PR_MUX_MODE               (TMU_PR_MUX_MODE,               CACHE_VALID           ,  maxResources,      VI100_MUX_MODE_DFLT              , numMuxPaths);
    VI100_TMU_PR_SAMPLES                *PrTmuSamples             =  new  VI100_TMU_PR_SAMPLES                (TMU_PR_SAMPLES,                CACHE_VALID           ,  maxResources,      VI100_SAMPLES_DFLT               , numMuxPaths);
    VI100_TMU_PR_START_COMPARATOR       *PrTmuStartComparator     =  new  VI100_TMU_PR_START_COMPARATOR       (TMU_PR_START_COMPARATOR,       CACHE_VALID           ,  maxResources,      VI100_START_COMPARATOR_DFLT      , numMuxPaths);
    VI100_TMU_PR_START_EDGE             *PrTmuStartEdge           =  new  VI100_TMU_PR_START_EDGE             (TMU_PR_START_EDGE,             CACHE_VALID           ,  maxResources,      VI100_START_EDGE_DFLT            , numMuxPaths);
    VI100_TMU_PR_STOP_COMPARATOR        *PrTmuStopComparator      =  new  VI100_TMU_PR_STOP_COMPARATOR        (TMU_PR_STOP_COMPARATOR,        CACHE_VALID           ,  maxResources,      VI100_STOP_COMPARATOR_DFLT       , numMuxPaths);
    VI100_TMU_PR_STOP_EDGE              *PrTmuStopEdge            =  new  VI100_TMU_PR_STOP_EDGE              (TMU_PR_STOP_EDGE,              CACHE_VALID           ,  maxResources,      VI100_STOP_EDGE_DFLT             , numMuxPaths);
    VI100_TMU_PR_TEST_STATE             *PrTmuTestState           =  new  VI100_TMU_PR_TEST_STATE             (TMU_PR_TEST_STATE,             CACHE_VALID           ,  maxResources,      VI100_TEST_STATE_DFLT            , numMuxPaths);
    VI100_TMU_PR_TIMEOUT                *PrTmuTimeout             =  new  VI100_TMU_PR_TIMEOUT                (TMU_PR_TIMEOUT,                CACHE_VALID           ,                     VI100_TIMEOUT_DFLT                            );
    VI100_TMU_PR_TRIGGER_EDGE           *PrTmuTriggerEdge         =  new  VI100_TMU_PR_TRIGGER_EDGE           (TMU_PR_TRIGGER_EDGE,           CACHE_VALID           ,  maxResources,      VI100_EDGE_TYPE_DFLT             , numMuxPaths);
    VI100_TMU_PR_TRIGGER_EVENT_DELAY    *PrTmuTriggerEventDelay   =  new  VI100_TMU_PR_TRIGGER_EVENT_DELAY    (TMU_PR_TRIGGER_EVENT_DELAY,    CACHE_VALID           ,  maxResources,      VI100_TRIGGER_EVENT_DELAY_DFLT   , numMuxPaths);
    VI100_TMU_PR_TRIGGER_SYNC           *PrTmuTriggerSync         =  new  VI100_TMU_PR_TRIGGER_SYNC           (TMU_PR_TRIGGER_SYNC,           CACHE_VALID           ,  maxResources,      VI100_TRIGGER_SYNC_DFLT          ,  numMuxSegs);
    VI100_TMU_PR_TRIGGER_SYNC_LINE      *PrTmuTriggerSyncLine     =  new  VI100_TMU_PR_TRIGGER_SYNC_LINE      (TMU_PR_TRIGGER_SYNC_LINE,      CACHE                 ,  maxResources,                                          numMuxSegs);
    VI100_TMU_PR_TRIGGER_TIME_DELAY     *PrTmuTriggerTimeDelay    =  new  VI100_TMU_PR_TRIGGER_TIME_DELAY     (TMU_PR_TRIGGER_TIME_DELAY,     CACHE_VALID           ,  maxResources,      VI100_TRIGGER_TIME_DELAY_DFLT    , numMuxPaths);
    VI100_TMU_PR_TRIGGER_TYPE           *PrTmuTriggerType         =  new  VI100_TMU_PR_TRIGGER_TYPE           (TMU_PR_TRIGGER_TYPE,           CACHE_VALID           ,  maxResources,      VI100_TRIGGER_TYPE_DFLT          , numMuxPaths);
    VI100_TMU_PR_VOH                    *PrTmuVoh                 =  new  VI100_TMU_PR_VOH                    (TMU_PR_VOH,                    CACHE_VALID           ,  maxResources,      VI100_VOH_DFLT                   , numMuxPaths);
    VI100_TMU_PR_VOH_HYST               *PrTmuVohHyst             =  new  VI100_TMU_PR_VOH_HYST               (TMU_PR_VOH_HYST,               CACHE_VALID           ,  maxResources,      VI100_VOH_HYST_DFLT              , numMuxPaths);
    VI100_TMU_PR_VOL                    *PrTmuVol                 =  new  VI100_TMU_PR_VOL                    (TMU_PR_VOL,                    CACHE_VALID           ,  maxResources,      VI100_VOL_DFLT                   , numMuxPaths);
    VI100_TMU_PR_VOL_HYST               *PrTmuVolHyst             =  new  VI100_TMU_PR_VOL_HYST               (TMU_PR_VOL_HYST,               CACHE_VALID           ,  maxResources,      VI100_VOL_HYST_DFLT              , numMuxPaths);

    RegisterProperty(PrTmuConnectPath        );
    RegisterProperty(PrTmuConnectSetup       );
    RegisterProperty(PrTmuDigitizeMode       );
    RegisterProperty(PrTmuMeasureInvalid     );
    RegisterProperty(PrTmuIoh                );
    RegisterProperty(PrTmuIohHyst            );
    RegisterProperty(PrTmuIol                );
    RegisterProperty(PrTmuIolHyst            );
    RegisterProperty(PrTmuMeasureTriggerMode );
    RegisterProperty(PrTmuMeasureType        );
    // RegisterProperty(PrTmuMeasureDelayRefPgid); // No need to register it
    RegisterProperty(PrTmuMuxMode            );
    RegisterProperty(PrTmuSamples            );
    RegisterProperty(PrTmuStartComparator    );
    RegisterProperty(PrTmuStartEdge          );
    RegisterProperty(PrTmuStopComparator     );
    RegisterProperty(PrTmuStopEdge           );
    RegisterProperty(PrTmuTestState          );
    RegisterProperty(PrTmuTimeout            );
    RegisterProperty(PrTmuTriggerEdge        );
    RegisterProperty(PrTmuTriggerEventDelay  );
    RegisterProperty(PrTmuTriggerSync        );
    RegisterProperty(PrTmuTriggerTimeDelay   );
    RegisterProperty(PrTmuTriggerType        );
    RegisterProperty(PrTmuVoh                );
    RegisterProperty(PrTmuVohHyst            );
    RegisterProperty(PrTmuVol                );
    RegisterProperty(PrTmuVolHyst            );



    // Instantiate and register WRITE properties
    VI100_TMU_PR_ILEVELS_SETUP         *PrTmuILevelSetup         =  new  VI100_TMU_PR_ILEVELS_SETUP        (TMU_PR_ILEVELS_SETUP,        WRITE_VALID_CACHE                                                        );
    VI100_TMU_PR_INITIALIZE            *PrTmuInitialize          =  new  VI100_TMU_PR_INITIALIZE           (TMU_PR_INITIALIZE,           WRITE_VALID                                                              );
    VI100_TMU_PR_MEASURE_COUNT_SETUP   *PrTmuMeasureCountSetup   =  new  VI100_TMU_PR_MEASURE_COUNT_SETUP  (TMU_PR_MEASURE_COUNT_SETUP,  WRITE_VALID_CACHE                                                        );
    VI100_TMU_PR_MEASURE_MODE          *PrTmuMeasureMode         =  new  VI100_TMU_PR_MEASURE_MODE         (TMU_PR_MEASURE_MODE,         WRITE_VALID_CACHE  , maxResources, VI100_MEASURE_MODE_DFLT,   numMuxPaths);
    VI100_TMU_PR_MEASURE_SETUP         *PrTmuMeasureSetup        =  new  VI100_TMU_PR_MEASURE_SETUP        (TMU_PR_MEASURE_SETUP,        WRITE_VALID_CACHE                                                        );
    VI100_TMU_PR_START                 *PrTmuStart               =  new  VI100_TMU_PR_START                (TMU_PR_START,                WRITE                                                                    );
    VI100_TMU_PR_TEST_CMP_SETUP        *PrTmuTestCmpSetup        =  new  VI100_TMU_PR_TEST_CMP_SETUP       (TMU_PR_TEST_CMP_SETUP,       WRITE_VALID                                                              );
    VI100_TMU_PR_TRIGGER_DELAY_SETUP   *PrTmuTriggerDelaySetup   =  new  VI100_TMU_PR_TRIGGER_DELAY_SETUP  (TMU_PR_TRIGGER_DELAY_SETUP,  WRITE_VALID_CACHE                                                        );
    VI100_TMU_PR_TRIGGER_SETUP         *PrTmuTriggerSetup        =  new  VI100_TMU_PR_TRIGGER_SETUP        (TMU_PR_TRIGGER_SETUP,        WRITE_VALID_CACHE                                                        );
    VI100_TMU_PR_VLEVELS_SETUP         *PrTmuVLevelSetup         =  new  VI100_TMU_PR_VLEVELS_SETUP        (TMU_PR_VLEVELS_SETUP,        WRITE_VALID_CACHE                                                        );

    RegisterProperty(PrTmuILevelSetup       );
    RegisterProperty(PrTmuInitialize        );
    RegisterProperty(PrTmuMeasureCountSetup );
    RegisterProperty(PrTmuMeasureMode       );
    RegisterProperty(PrTmuMeasureSetup      );
    RegisterProperty(PrTmuStart             );
    RegisterProperty(PrTmuTestCmpSetup      );
    RegisterProperty(PrTmuTriggerDelaySetup );
    RegisterProperty(PrTmuTriggerSetup      );
    RegisterProperty(PrTmuVLevelSetup       );

    // Instantiate and register READ properties
    VI100_TMU_PR_RANGE_IMAX          *PrTmuRangeIMax   =  new  VI100_TMU_PR_RANGE_IMAX          (TMU_PR_RANGE_IMAX,          READ_NC_CONSTRAINTS, maxResources, VI100_RANGE_IMAX_DFLT,        numMuxPaths);
    VI100_TMU_PR_RANGE_IMIN          *PrTmuRangeIMin   =  new  VI100_TMU_PR_RANGE_IMIN          (TMU_PR_RANGE_IMIN,          READ_NC_CONSTRAINTS, maxResources, VI100_RANGE_IMIN_DFLT,        numMuxPaths);
    VI100_TMU_PR_RANGE_VMAX          *PrTmuRangeVMax   =  new  VI100_TMU_PR_RANGE_VMAX          (TMU_PR_RANGE_VMAX,          READ               , maxResources, VI100_RANGE_VMAX_DFLT,        numMuxPaths);
    VI100_TMU_PR_RANGE_VMIN          *PrTmuRangeVMin   =  new  VI100_TMU_PR_RANGE_VMIN          (TMU_PR_RANGE_VMIN,          READ               , maxResources, VI100_RANGE_VMIN_DFLT,        numMuxPaths);
    VI100_TMU_PR_CMP_ISTATE          *PrTmuCmpIstate   =  new  VI100_TMU_PR_CMP_ISTATE          (TMU_PR_CMP_ISTATE,          READ               , maxResources, VI100_CMP_ISTATE_DFLT                    );
    VI100_TMU_PR_CMP_VSTATE          *PrTmuCmpVstate   =  new  VI100_TMU_PR_CMP_VSTATE          (TMU_PR_CMP_VSTATE,          READ               , maxResources, VI100_CMP_VSTATE_DFLT                    );
    VI100_TMU_PR_DIGITAL_FREQ_COUNT  *PrTmuPulseCount  =  new  VI100_TMU_PR_DIGITAL_FREQ_COUNT  (TMU_PR_DIGITAL_FREQ_COUNT,  READ               , maxResources, VI100_DIGITAL_FREQ_COUNT_DFLT            );
    VI100_TMU_PR_READ_AVERAGE        *PrTmuReadAverage =  new  VI100_TMU_PR_READ_AVERAGE        (TMU_PR_READ_AVERAGE,        READ_CACHE         , maxResources, VI100_READ_AVERAGE_DFLT                  );
    VI100_TMU_PR_READ_RESOLUTION     *PrTmuResolution  =  new  VI100_TMU_PR_READ_RESOLUTION     (TMU_PR_READ_RESOLUTION,     READ               , maxResources, VI100_READ_RESOLUTION_DFLT               );
    VI100_TMU_PR_READ_SAMPLES        *PrTmuReadSamples =  new  VI100_TMU_PR_READ_SAMPLES        (TMU_PR_READ_SAMPLES,        READ                                                                        );
    VI100_TMU_PR_READ_STATUS         *PrTmuReadStatus  =  new  VI100_TMU_PR_READ_STATUS         (TMU_PR_READ_STATUS,         READ               , maxResources, VI100_READ_STATUS_DFLT                   );
    VI100_TMU_PR_TIMEOUT_BOOL        *PrTmuTimeOutBool =  new  VI100_TMU_PR_TIMEOUT_BOOL        (TMU_PR_TIMEOUT_BOOL,        READ               , maxResources, VI100_TIMEOUT_BOOL_DFLT                  );
    VI100_TMU_PR_READ_GATE_TIME      *PrTmuGateTime    =  new  VI100_TMU_PR_READ_GATE_TIME      (TMU_READ_GATE_TIME,         READ               , maxResources, VI100_READ_GATE_TIME_DFLT                );

    RegisterProperty(PrTmuRangeIMax   );
    RegisterProperty(PrTmuRangeIMin   );
    RegisterProperty(PrTmuRangeVMax   );
    RegisterProperty(PrTmuRangeVMin   );
    RegisterProperty(PrTmuCmpIstate   );
    RegisterProperty(PrTmuCmpVstate   );
    RegisterProperty(PrTmuPulseCount  );
    RegisterProperty(PrTmuReadAverage );
    RegisterProperty(PrTmuResolution  );
    RegisterProperty(PrTmuReadSamples );
    RegisterProperty(PrTmuReadStatus  );
    RegisterProperty(PrTmuTimeOutBool );
    RegisterProperty(PrTmuGateTime    );

    //-------------------------------------------------------------------------------
    // Update private property pointers
    //-------------------------------------------------------------------------------
    PrTmuILevelSetup->pr.PrTmuIoh                       = PrTmuIoh;
    PrTmuILevelSetup->pr.PrTmuIol                       = PrTmuIol;
    PrTmuVLevelSetup->pr.PrTmuVoh                       = PrTmuVoh;
    PrTmuVLevelSetup->pr.PrTmuVol                       = PrTmuVol;
    PrTmuCmpIstate->pr.PrTmuIoh                         = PrTmuIoh;
    PrTmuCmpIstate->pr.PrTmuIol                         = PrTmuIol;
    PrTmuCmpVstate->pr.PrTmuVoh                         = PrTmuVoh;
    PrTmuCmpVstate->pr.PrTmuVol                         = PrTmuVol;
    PrTmuTestCmpSetup->pr.PrTmuMeasureMode              = PrTmuMeasureMode;
    PrTmuTestCmpSetup->pr.PrTmuTestState                = PrTmuTestState;
    PrTmuTestCmpSetup->pr.PrTmuIoh                      = PrTmuIoh;
    PrTmuTestCmpSetup->pr.PrTmuIol                      = PrTmuIol;
    PrTmuTestCmpSetup->pr.PrTmuVoh                      = PrTmuVoh;
    PrTmuTestCmpSetup->pr.PrTmuVol                      = PrTmuVol;
    PrTmuReadStatus->pr.PrTmuMeasureType                = PrTmuMeasureType;
    PrTmuStart->pr.PrTmuMeasureType                     = PrTmuMeasureType;
    PrTmuStart->pr.PrTmuTriggerType                     = PrTmuTriggerType;
    PrTmuStart->pr.PrTmuSamples                         = PrTmuSamples;
    PrTmuStart->pr.PrTmuTriggerEventDelay               = PrTmuTriggerEventDelay;
    PrTmuStart->pr.PrTmuStartEdge                       = PrTmuStartEdge;
    PrTmuStart->pr.PrTmuStopEdge                        = PrTmuStopEdge;
    PrTmuStart->pr.PrTmuMeasureMode                     = PrTmuMeasureMode;
    PrTmuStart->pr.PrTmuVoh                             = PrTmuVoh;
    PrTmuStart->pr.PrTmuVol                             = PrTmuVol;
    PrTmuStart->pr.PrTmuIoh                             = PrTmuIoh;
    PrTmuStart->pr.PrTmuIol                             = PrTmuIol;
    PrTmuStart->pr.PrTmuStartComparator                 = PrTmuStartComparator;
    PrTmuStart->pr.PrTmuStopComparator                  = PrTmuStopComparator;
    PrTmuStart->pr.PrTmuMeasureDelayRefPgid             = PrTmuMeasureDelayRefPgid;
    PrTmuStart->pr.PrTmuTriggerSyncLine                 = PrTmuTriggerSyncLine;
    PrTmuMeasureSetup->pr.PrTmuSamples                  = PrTmuSamples;
    PrTmuMeasureSetup->pr.PrTmuMeasureType              = PrTmuMeasureType;
    PrTmuMeasureSetup->pr.PrTmuStartComparator          = PrTmuStartComparator;
    PrTmuMeasureSetup->pr.PrTmuStartEdge                = PrTmuStartEdge;
    PrTmuMeasureSetup->pr.PrTmuStopComparator           = PrTmuStopComparator;
    PrTmuMeasureSetup->pr.PrTmuStopEdge                 = PrTmuStopEdge;
    PrTmuMeasureSetup->pr.PrTmuMeasureDelayRefPgid      = PrTmuMeasureDelayRefPgid;
    PrTmuMeasureSetup->pr.PrTmuDigitizeMode             = PrTmuDigitizeMode;
    PrTmuReadAverage->pr.PrTmuMeasureType               = PrTmuMeasureType;
    PrTmuReadAverage->pr.PrTmuSamples                   = PrTmuSamples;
    PrTmuReadAverage->pr.PrTmuTriggerEventDelay         = PrTmuTriggerEventDelay;
    PrTmuReadAverage->pr.PrTmuMeasureInvalid            = PrTmuMeasureInvalid;
    PrTmuReadAverage->pr.PrTmuMeasureDelayRefPgid       = PrTmuMeasureDelayRefPgid;
    PrTmuReadAverage->pr.PrTmuStartComparator           = PrTmuStartComparator;
    PrTmuReadAverage->pr.PrTmuStartEdge                 = PrTmuStartEdge;
    PrTmuReadAverage->pr.PrTmuStopComparator            = PrTmuStopComparator;
    PrTmuReadAverage->pr.PrTmuStopEdge                  = PrTmuStopEdge;
    PrTmuReadAverage->pr.PrTmuDigitizeMode              = PrTmuDigitizeMode;
    PrTmuReadSamples->pr.PrTmuMeasureType               = PrTmuMeasureType;
    PrTmuReadSamples->pr.PrTmuSamples                   = PrTmuSamples;
    PrTmuReadSamples->pr.PrTmuTriggerEventDelay         = PrTmuTriggerEventDelay;
    PrTmuReadSamples->pr.PrTmuMeasureInvalid            = PrTmuMeasureInvalid;
    PrTmuReadSamples->pr.PrTmuMeasureDelayRefPgid       = PrTmuMeasureDelayRefPgid;
    PrTmuReadSamples->pr.PrTmuStartComparator           = PrTmuStartComparator;
    PrTmuReadSamples->pr.PrTmuStartEdge                 = PrTmuStartEdge;
    PrTmuReadSamples->pr.PrTmuStopComparator            = PrTmuStopComparator;
    PrTmuReadSamples->pr.PrTmuStopEdge                  = PrTmuStopEdge;
    PrTmuReadSamples->pr.PrTmuDigitizeMode              = PrTmuDigitizeMode;
    PrTmuTimeOutBool->pr.PrTmuTimeout                   = PrTmuTimeout;
    PrTmuTimeOutBool->pr.PrTmuMeasureType               = PrTmuMeasureType;
    PrTmuTimeOutBool->pr.PrTmuMeasureDelayRefPgid       = PrTmuMeasureDelayRefPgid;
    PrTmuTriggerSetup->pr.PrTmuTriggerType              = PrTmuTriggerType;
    PrTmuTriggerSetup->pr.PrTmuTriggerEdge              = PrTmuTriggerEdge;
    PrTmuTriggerSetup->pr.PrTmuTriggerSync              = PrTmuTriggerSync;
    PrTmuTriggerSetup->pr.PrTmuTriggerSyncLine          = PrTmuTriggerSyncLine;
    PrTmuTriggerDelaySetup->pr.PrTmuTriggerEventDelay   = PrTmuTriggerEventDelay;
    PrTmuTriggerDelaySetup->pr.PrTmuTriggerTimeDelay    = PrTmuTriggerTimeDelay;
    PrTmuMeasureCountSetup->pr.PrTmuMeasureMode         = PrTmuMeasureMode;
    PrTmuMeasureCountSetup->pr.PrTmuVoh                 = PrTmuVoh;
    PrTmuMeasureCountSetup->pr.PrTmuVol                 = PrTmuVol;
    PrTmuMeasureCountSetup->pr.PrTmuIoh                 = PrTmuIoh;
    PrTmuMeasureCountSetup->pr.PrTmuIol                 = PrTmuIol;
    PrTmuMeasureCountSetup->pr.PrTmuMeasureType         = PrTmuMeasureType;
    PrTmuMeasureCountSetup->pr.PrTmuTriggerType         = PrTmuTriggerType;
    PrTmuMeasureCountSetup->pr.PrTmuTriggerEdge         = PrTmuTriggerEdge;
    PrTmuInitialize->pr.PrTmuDigitizeMode               = PrTmuDigitizeMode;
    PrTmuInitialize->pr.PrTmuMeasureInvalid             = PrTmuMeasureInvalid;
    PrTmuInitialize->pr.PrTmuIoh                        = PrTmuIoh;
    PrTmuInitialize->pr.PrTmuIol                        = PrTmuIol;
    PrTmuInitialize->pr.PrTmuMeasureType                = PrTmuMeasureType;
    PrTmuInitialize->pr.PrTmuSamples                    = PrTmuSamples;
    PrTmuInitialize->pr.PrTmuStartComparator            = PrTmuStartComparator;
    PrTmuInitialize->pr.PrTmuStartEdge                  = PrTmuStartEdge;
    PrTmuInitialize->pr.PrTmuStopComparator             = PrTmuStopComparator;
    PrTmuInitialize->pr.PrTmuStopEdge                   = PrTmuStopEdge;
    PrTmuInitialize->pr.PrTmuTestState                  = PrTmuTestState;
    PrTmuInitialize->pr.PrTmuTimeout                    = PrTmuTimeout;
    PrTmuInitialize->pr.PrTmuTriggerEdge                = PrTmuTriggerEdge;
    PrTmuInitialize->pr.PrTmuTriggerEventDelay          = PrTmuTriggerEventDelay;
    PrTmuInitialize->pr.PrTmuTriggerSync                = PrTmuTriggerSync;
    PrTmuInitialize->pr.PrTmuTriggerSyncLine            = PrTmuTriggerSyncLine;
    PrTmuInitialize->pr.PrTmuTriggerTimeDelay           = PrTmuTriggerTimeDelay;
    PrTmuInitialize->pr.PrTmuTriggerType                = PrTmuTriggerType;
    PrTmuInitialize->pr.PrTmuVoh                        = PrTmuVoh;
    PrTmuInitialize->pr.PrTmuVol                        = PrTmuVol;
    PrTmuInitialize->pr.PrTmuMeasureMode                = PrTmuMeasureMode;
    PrTmuInitialize->pr.PrTmuPulseCount                 = PrTmuPulseCount;
    PrTmuInitialize->pr.PrTmuResolution                 = PrTmuResolution;
    PrTmuInitialize->pr.PrTmuGateTime                   = PrTmuGateTime;

    RegisterGDTInstrument(new VI100_TMU_GDT_Instrument(*propMgr, hwType16));
    RegisterGDTInstrument(new VI100_TMU_GDT_Instrument(*propMgr, hwType32));
}

//---------------------------------------------------------------------------------------
// Events processing:
void VI100_TMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event) {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        break; // hw already inited with config fullreset
    case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
        vi_driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(LTXC::VI100_VI::DRIVER_NAME);
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    case UTL_DRIVER_EVENT_RESET_TEST:  // = reset from optool
        InitializeEntirePropertyCache();
        break;
    case UTL_DRIVER_EVENT_POWER_CYCLED:
        InitializeEntirePropertyCache(); // Don't need to update cache when UTLRT is going away.
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        // FIXME future sprint: Use Config Driver to initialize the board before going away.
        break;

    default:
        break;
    }
}

//---------------------------------------------------------------------------------------
void VI100_TMU_DRIVER::InitializeEntirePropertyCache()
{
    // initialize all property caches to match the hardware
    for (short idx(GetPropertiesNum()); --idx >= 0;) {
        UTL_PROPERTY* p(GetProperty(idx));
        if (p) {
            p->InitializeCache();
        }
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_CMP_ISTATE
//-------------------------------------------------------------------------------
void VI100_TMU_PR_CMP_ISTATE::Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    Profiler p ("VI100_TMU_PR_CMP_ISTATE::Read");
    bool validationResult = CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_CMP_ISTATE)");
    if (!validationResult) return;
    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureIRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_IRANGE));

    // validation MeausreIRange
    for (utl_IPinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr) {
        const utl_PinSRec &pinSRec = *pItr;
        int instance(pinSRec.GetInstance());
        if (PrVi100ViMeasureIRange != nullptr) {
            double irange_max = PrVi100ViMeasureIRange->GetCache(instance);
            const double cmpHVal = pr.PrTmuIoh->GetCache(instance);
            const double cmpLVal = pr.PrTmuIol->GetCache(instance);
            if (cmpHVal > irange_max || cmpHVal < -irange_max) {
                std::ostringstream errmsg("");
                errmsg << "IOH value outside of current VI MIrange (" << irange_max << "A). (VI100/VI100_TMU_PR_CMP_ISTATE)";
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), FloatS(cmpHVal), __FILE__, __LINE__);
                validationResult = false;
            }
            if (cmpLVal > irange_max || cmpLVal < -irange_max) {
                std::ostringstream errmsg("");
                errmsg << "IOL value outside of current VI MIrange (" << irange_max << "A). (VI100/VI100_TMU_PR_CMP_ISTATE)";
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), FloatS(cmpLVal), __FILE__, __LINE__);
                validationResult = false;
            }
        }
    }
    if (!validationResult) return;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    UsedChannelRecord chUseTracker;

    // last one wins so use RBegin and check IsRedundant to keep last one wins order for writing hw and setting cache.
    // Update Ioh/Iol data to TMU_CMPH, TMU_CMPL
    for (utl_IPinMLIter pItr = pins.RBegin(); !pItr.End(); --pItr) {
        const utl_PinSRec &pinSRec = *pItr;
        int instance(pinSRec.GetInstance());
        Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());
        reg.setResource(rsrcItem);

        if (!chUseTracker.insert(rsrcItem)) continue;
        // write TM_CMPH, TM_CMPL
        if (PrVi100ViMeasureIRange != nullptr) {
            double irange_max = PrVi100ViMeasureIRange->GetCache(instance);
            HandleCMPHCMPL::updateCMPHCMPLreg(reg, rsrcItem, TMU_MEASURE_CURRENT, irange_max, pr.PrTmuIoh->GetCache(instance), pr.PrTmuIol->GetCache(instance));
        }
    }

    HandleCMPHCMPL::ReadCompareState(reg, pins, invalue);
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_CMP_VSTATE
//-------------------------------------------------------------------------------
void VI100_TMU_PR_CMP_VSTATE::Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    Profiler p ("VI100_TMU_PR_CMP_VSTATE::Read");
    bool validationResult = CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_CMP_VSTATE)");
    if (!validationResult) return;
    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureVRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_VRANGE));

    // validation MeausreVRange
    for (utl_IPinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr) {
        const utl_PinSRec &pinSRec = *pItr;
        int instance(pinSRec.GetInstance());
        if (PrVi100ViMeasureVRange != nullptr) {
            double vrange_max = PrVi100ViMeasureVRange->GetCache(instance);
            const double cmpHVal = pr.PrTmuVoh->GetCache(instance);
            const double cmpLVal = pr.PrTmuVol->GetCache(instance);
            if ((fabs(cmpHVal) > fabs(vrange_max)) || (fabs(cmpLVal) > fabs(vrange_max))) {
                std::ostringstream errmsg("");
                errmsg << "VOH/VOL value outside of current VI MVrange (" << vrange_max << "V). (VI100/VI100_TMU_PR_CMP_VSTATE)";
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), UTL_VOID, __FILE__, __LINE__);
                validationResult = false;
            }
        }
    }
    if (!validationResult) return;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    UsedChannelRecord chUseTracker;

    // last one wins so use RBegin and check IsRedundant to keep last one wins order for writing hw and setting cache.
    // Update Ioh/Iol data to TMU_CMPH, TMU_CMPL
    for (utl_IPinMLIter pItr = pins.RBegin(); !pItr.End(); --pItr) {
        const utl_PinSRec &pinSRec = *pItr;
        int instance(pinSRec.GetInstance());
        Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());
        reg.setResource(rsrcItem);

        if (!chUseTracker.insert(rsrcItem)) continue;
        // write TM_CMPH, TM_CMPL
        if (PrVi100ViMeasureVRange != nullptr) {
            double vrange_max = PrVi100ViMeasureVRange->GetCache(instance);
            HandleCMPHCMPL::updateCMPHCMPLreg(reg, rsrcItem, TMU_MEASURE_VOLTAGE, vrange_max, pr.PrTmuVoh->GetCache(instance), pr.PrTmuVol->GetCache(instance));
        }
    }

    HandleCMPHCMPL::ReadCompareState(reg, pins, invalue);
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_CONNECT_SETUP
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    Profiler p ("VI100_TMU_PR_CONNECT_SETUP::Validate");
    return CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_CONNECT_SETUP)") &
           ValidateImpl(pins, value);
}

void VI100_TMU_PR_CONNECT_SETUP::Write (const utl_IPinML&, const UTL_GENERIC_STRUCT&)
{
    Profiler p ("VI100_TMU_PR_CONNECT_SETUP::Write");
}

bool VI100_TMU_PR_CONNECT_SETUP::ValidateImpl (const utl_IPinML& pins,  const UTL_GENERIC_STRUCT& value) const
{
    DO_PROFILE(Profiler p ("VI100_TMU_PR_CONNECT_SETUP::ValidateImpl"));

    bool validationResult = false;

    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    std::stringstream s;
    switch (st.Task)
    {
        case UTL_TMU_DISCONNECT_TASK:
            validationResult = true;
            break;

        case UTL_TMU_CONNECT_TASK:
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "UTL_TMU_CONNECT_TASK not supported (VI100 TMU CONNECT_SETUP Validate)",
                        NO_SITES,
                        IntS(st.Task),
                        __FILE__, __LINE__);
            break;

        default:
            // unreachable: no access from tmu.cpp
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "Unsupported API (VI100 TMU CONNECT_SETUP Validate)",
                        NO_SITES,
                        IntS(st.Task),
                        __FILE__, __LINE__);
            break;
    }

    return validationResult;
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_DIGITAL_FREQ_COUNT
//-------------------------------------------------------------------------------
void VI100_TMU_PR_DIGITAL_FREQ_COUNT::Read (const utl_IPinML& pins, UnsignedM1D& invalue)
{
    Profiler p ("VI100_TMU_PR_DIGITAL_FREQ_COUNT::Read");

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_DIGITAL_FREQ_COUNT)"))
        return;

    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter viter(invalue, piter);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        reg.setResource(piter->GetTesterBusResourceItem());
        uint32_t regVal = reg.read(TM_FREQ_CTR);
        uint32_t pulseCount = (regVal & TM_FREQ_CTR_OVF) ? 0xFFFF : ((regVal & TM_FREQ_CTR_CTR) >> TM_FREQ_CTR_CTR_OFFSET);
        (*viter) = pulseCount;
    }

    if (propMgr->GetSimulation())
    {
        for (piter = pins.Begin(); !piter.End(); piter++)
            *viter = 0;
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_ILEVELS_SETUP
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_ILEVELS_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    Profiler p ("VI100_TMU_PR_ILEVELS_SETUP::Validate");

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_ILEVELS_SETUP)"))
        return false;

    const UTL_TMU_ILEVELS_STRUCT& st = static_cast<const UTL_TMU_ILEVELS_STRUCT&>(value);

    if((st.IohHysteresis != UTL_VOID) || (st.IolHysteresis != UTL_VOID))
    {
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "Setting of hysteresis is not supported (VI100/TMU_ILEVELS_SETUP)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    switch(st.Task)
    {
    case UTL_TMU_IOH_TASK:
        return propMgr->ValidateProperty(TMU_PR_IOH, pins, st.IohLevel);

    case UTL_TMU_IOL_TASK:
        return propMgr->ValidateProperty(TMU_PR_IOL, pins, st.IolLevel);

    case UTL_TMU_IOHIOL_TASK:
        return
            propMgr->ValidateProperty(TMU_PR_IOH, pins, st.IohLevel) &&
            propMgr->ValidateProperty(TMU_PR_IOL, pins, st.IolLevel);

    default:
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "Unsupported API (VI100/TMU_ILEVELS_SETUP)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }
}

void VI100_TMU_PR_ILEVELS_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Profiler p ("VI100_TMU_PR_ILEVELS_SETUP::Write");
    const UTL_TMU_ILEVELS_STRUCT& st = static_cast<const UTL_TMU_ILEVELS_STRUCT&>(value);

    utl_IPinMLIter piter;

    switch (st.Task)
    {
        case UTL_TMU_IOH_TASK:
        {
            bool isScalar(IsScalar(st.IohLevel));
            utl_IRFloatM1DIter iohIter = isScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(st.IohLevel, piter);
            double iohL(isScalar ? st.IohLevel.GetScalarValue() : 0.0);
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();

                if (!isScalar) iohL = (*iohIter);
                pr.PrTmuIoh->SetCache(instance, iohL);
            }
        }
            break;
        case UTL_TMU_IOL_TASK:
        {
            bool isScalar(IsScalar(st.IolLevel));
            utl_IRFloatM1DIter iolIter = isScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(st.IolLevel, piter);
            double iolL(isScalar ? st.IolLevel.GetScalarValue() : 0.0);
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();

                if (!isScalar) iolL = (*iolIter);
                pr.PrTmuIol->SetCache(instance, iolL);
            }
        }
            break;
        case UTL_TMU_IOHIOL_TASK:
        {
            bool isScalar(IsScalar(st.IohLevel) && IsScalar(st.IolLevel));
            utl_IRFloatM1DIter iohIter = isScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(st.IohLevel, piter);
            utl_IRFloatM1DIter iolIter = isScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(st.IolLevel, piter);
            double iohL(isScalar ? st.IohLevel.GetScalarValue() : 0.0);
            double iolL(isScalar ? st.IolLevel.GetScalarValue() : 0.0);
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();

                if (!isScalar) {iohL = (*iohIter); iolL = (*iolIter);}
                pr.PrTmuIoh->SetCache(instance, iohL);
                pr.PrTmuIol->SetCache(instance, iolL);
            }
        }
            break;
        default:
            break;
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_VLEVELS_SETUP
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_VLEVELS_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    Profiler p ("VI100_TMU_PR_VLEVELS_SETUP::Validate");

    const UTL_TMU_VLEVELS_STRUCT& st = static_cast<const UTL_TMU_VLEVELS_STRUCT&>(value);

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_VLEVELS_SETUP)"))
        return false;

    if((st.VohHysteresis != UTL_VOID) || (st.VolHysteresis != UTL_VOID))
    {
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "Setting of hysteresis is not supported (VI100/TMU_VLEVELS_SETUP)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    switch(st.Task)
    {
    case UTL_TMU_VOH_TASK:
        return propMgr->ValidateProperty(TMU_PR_VOH, pins, st.VohLevel);

    case UTL_TMU_VOL_TASK:
        return propMgr->ValidateProperty(TMU_PR_VOL, pins, st.VolLevel);

    case UTL_TMU_VOHVOL_TASK:
        return
            propMgr->ValidateProperty(TMU_PR_VOH, pins, st.VohLevel) &&
            propMgr->ValidateProperty(TMU_PR_VOL, pins, st.VolLevel);

    default:
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "Unsupported API (VI100/TMU_VLEVELS_SETUP)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }
}

void VI100_TMU_PR_VLEVELS_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Profiler p ("VI100_TMU_PR_VLEVELS_SETUP::Write");
    const UTL_TMU_VLEVELS_STRUCT& st = static_cast<const UTL_TMU_VLEVELS_STRUCT&>(value);

    utl_IPinMLIter piter;

    switch (st.Task)
    {
        case UTL_TMU_VOH_TASK:
        {
            bool isScalar(IsScalar(st.VohLevel));
            utl_IRFloatM1DIter vohIter = isScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(st.VohLevel, piter);
            double vohL(isScalar ? st.VohLevel.GetScalarValue() : 0.0);
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                if (!isScalar) vohL = (*vohIter);

                pr.PrTmuVoh->SetCache(instance, vohL);
            }
        }
            break;
        case UTL_TMU_VOL_TASK:
        {
            bool isScalar(IsScalar(st.VolLevel));
            utl_IRFloatM1DIter volIter = isScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(st.VolLevel, piter);
            double volL(isScalar ? st.VolLevel.GetScalarValue() : 0.0);
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                if (!isScalar) volL = (*volIter);

                pr.PrTmuVol->SetCache(instance, volL);
            }
        }
            break;
        case UTL_TMU_VOHVOL_TASK:
        {
            bool isScalar(IsScalar(st.VohLevel) && IsScalar(st.VolLevel));
            utl_IRFloatM1DIter vohIter = isScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(st.VohLevel, piter);
            utl_IRFloatM1DIter volIter = isScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(st.VolLevel, piter);
            double vohL(isScalar ? st.VohLevel.GetScalarValue() : 0.0);
            double volL(isScalar ? st.VolLevel.GetScalarValue() : 0.0);
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                if (!isScalar) {vohL = (*vohIter); volL = (*volIter);}

                pr.PrTmuVoh->SetCache(instance, vohL);
                pr.PrTmuVol->SetCache(instance, volL);
            }
        }
            break;
        default:
            break;
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_INITIALIZE
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_INITIALIZE::Validate (const utl_IPinML& pins, const int& value) const
{
    return CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_INITIALIZE)");
}

void VI100_TMU_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value)
{
    Profiler p ("VI100_TMU_PR_INITIALIZE::Write");

    // reset all registers
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource &rsrc(pins.GetFilteredTesterBusResource());

    const unsigned data_freq_csr_clr = TM_FREQ_CSR_EN_WE;
    const unsigned data_freq_ctr_clr = TM_FREQ_CTR_EN_WE | TM_FREQ_CTR_CMP_WE | (1 << TM_FREQ_CTR_CMP_OFFSET);
    const unsigned data_tsu_csr_clr = TM_TSU_CSR_EN_WE | TM_TSU_CSR_TRG_WE;
    // Set TM_TSU_MODE_REQS to 0 to clear BSY bit
    const unsigned data_tsu_mode_clr = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE;
    const unsigned data_cmph_clr = TM_CMPH_MVMI_WE | TM_CMPH_VAL_WE;
    const unsigned data_cmpl_clr = TM_CMPL_MVMI_WE | TM_CMPL_VAL_WE;

    for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);

        reg.write(TM_FREQ_CSR, data_freq_csr_clr);
        reg.write(TM_FREQ_GATE, 0x0);
        reg.write(TM_FREQ_CTR, data_freq_ctr_clr);
        reg.write(TM_GATE_DLY, 0x0);

        reg.write(TM_TSU_CSR, data_tsu_csr_clr);
        reg.write(TM_TSU_MODE, data_tsu_mode_clr);

        reg.write(TM_CMPH, data_cmph_clr);
        reg.write(TM_CMPL, data_cmpl_clr);

        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segIter);
        for (utl_IPinMLIter piter = segPins.Begin() ; !piter.End() ; ++piter) {
            const utl_PinSRec &pinSRec = *piter;
            Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());
            tm_cmpH_regTable[rsrcItem] = data_cmph_clr;
            tm_cmpL_regTable[rsrcItem] = data_cmpl_clr;
        }
    }

    // reset all caches
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        pr.PrTmuDigitizeMode->SetCache(instance, pr.PrTmuDigitizeMode->GetInitValue());
        pr.PrTmuMeasureInvalid->SetCache(instance, pr.PrTmuMeasureInvalid->GetInitValue());
        pr.PrTmuIoh->SetCache(instance, pr.PrTmuIoh->GetInitValue());
        pr.PrTmuIol->SetCache(instance, pr.PrTmuIol->GetInitValue());
        pr.PrTmuMeasureType->SetCache(instance, pr.PrTmuMeasureType->GetInitValue());
        pr.PrTmuSamples->SetCache(instance, pr.PrTmuSamples->GetInitValue());
        pr.PrTmuStartComparator->SetCache(instance, pr.PrTmuStartComparator->GetInitValue());
        pr.PrTmuStartEdge->SetCache(instance, pr.PrTmuStartEdge->GetInitValue());
        pr.PrTmuStopComparator->SetCache(instance, pr.PrTmuStopComparator->GetInitValue());
        pr.PrTmuStopEdge->SetCache(instance, pr.PrTmuStopEdge->GetInitValue());
        pr.PrTmuTriggerEdge->SetCache(instance, pr.PrTmuTriggerEdge->GetInitValue());
        pr.PrTmuTriggerEventDelay->SetCache(instance, pr.PrTmuTriggerEventDelay->GetInitValue());
        pr.PrTmuTriggerTimeDelay->SetCache(instance, pr.PrTmuTriggerTimeDelay->GetInitValue());
        pr.PrTmuTriggerType->SetCache(instance, pr.PrTmuTriggerType->GetInitValue());
        pr.PrTmuVoh->SetCache(instance, pr.PrTmuVoh->GetInitValue());
        pr.PrTmuVol->SetCache(instance, pr.PrTmuVol->GetInitValue());
        pr.PrTmuMeasureMode->SetCache(instance, pr.PrTmuMeasureMode->GetInitValue());
        pr.PrTmuPulseCount->SetCache(instance, pr.PrTmuPulseCount->GetInitValue());
        pr.PrTmuResolution->SetCache(instance, pr.PrTmuResolution->GetInitValue());
        pr.PrTmuGateTime->SetCache(instance, pr.PrTmuGateTime->GetInitValue());
        // VI100_TMU_PR_TRIGGER_SYNC has a segment mux
        pr.PrTmuTriggerSync->SetCache(instance, pr.PrTmuTriggerSync->GetInitValue());
    }
    propMgr->WriteProperty(TMU_PR_TIMEOUT, FloatS(VI100_TIMEOUT_DFLT));
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_MEASURE_COUNT_SETUP
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_MEASURE_COUNT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    Profiler p ("VI100_TMU_PR_MEASURE_COUNT_SETUP::Validate");
    bool validationResult = CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_MEASURE_COUNT_SETUP)");
    if (!validationResult) return false;
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;
    TMUTriggerTypeM1D trigTypeM1D;

    switch(st.Task)
    {
        case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            if (!pr.PrTmuTriggerType->GetScalar(pins, trigTypeM1D))
            {
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                                "Different trigger types set for measure pins (VI100/VI100_TMU_PR_MEASURE_COUNT_SETUP)",
                                NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                validationResult = false;
            }
            else if (trigTypeM1D.GetScalarValue() != TMU_TRIGGER_IMMEDIATE)
            {
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                                "MeasureFrequencyByCount only supports TMU_TRIGGER_IMMEDIATE (VI100/VI100_TMU_PR_MEASURE_COUNT_SETUP)",
                                NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                validationResult = false;
            }
            break;

        case UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            UTL_ReportError(
                    ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                    "Synchronous measurements are not supported (VI100_TMU_PR_MEASURE_COUNT_SETUP)",
                    NO_SITES, IntS(st.Task), __FILE__, __LINE__);
            validationResult = false;
            break;

        default:
            // unreachable: no access by tmu.cpp
            UTL_ReportError(
                    ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                    "Unsupported API (VI100_TMU_PR_MEASURE_COUNT_SETUP)",
                    NO_SITES, IntS(st.Task), __FILE__, __LINE__);
            validationResult = false;
            break;
    }

    return validationResult;
}

void VI100_TMU_PR_MEASURE_COUNT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Profiler p ("VI100_TMU_PR_MEASURE_COUNT_SETUP::Write");

    // prepare data (gateTime) for writing to Time Measurement Frequency counter gate time register TM_FREQ_CTR
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter expIter(st.Expected, piter);
    utl_IRUnsignedM1DIter pulseIter(st.PulseCount, piter);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureVRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_VRANGE));
    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureIRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_IRANGE));

    // calculate the maximum gate time needed to cover all channels
    // this is needed because we only have 1 gate timer per one segment.
    double maxFrequency = 0;
    double gateTime = 0;
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        const utl_PinSRec &pinSRec = *piter;
        int instance(pinSRec.GetInstance());

        Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());
        reg.setResource(rsrcItem);

        ////////////////////////////////////////////////////////////////////////
        // write TM_CMPH, TM_CMPL
        const TMU_MEASURE_MODE meas_mode = pr.PrTmuMeasureMode->GetCache(instance);
        const double cmpHVal = (meas_mode == TMU_MEASURE_VOLTAGE) ? pr.PrTmuVoh->GetCache(instance) : pr.PrTmuIoh->GetCache(instance);
        const double cmpLVal = (meas_mode == TMU_MEASURE_VOLTAGE) ? pr.PrTmuVol->GetCache(instance) : pr.PrTmuIol->GetCache(instance);
        double range_max(0);
        if (meas_mode == TMU_MEASURE_VOLTAGE && PrVi100ViMeasureVRange != nullptr)
            range_max = PrVi100ViMeasureVRange->GetCache(instance);
        else if (meas_mode == TMU_MEASURE_CURRENT && PrVi100ViMeasureIRange != nullptr)
            range_max = PrVi100ViMeasureIRange->GetCache(instance);
        HandleCMPHCMPL::updateCMPHCMPLreg(reg, rsrcItem, meas_mode, range_max, cmpHVal, cmpLVal);

        // Gate Time Calculations: maxFrequency and maximum value of desired gateTime.
        double frequency = *expIter;
        unsigned int pulseCount = *pulseIter;

        if (pulseCount == 0 || frequency <= 0)
        {
            pulseCount = VI100_DIGITAL_FREQ_COUNT_DFLT;
            frequency = VI100_TMU_FREQUENCY_DFLT;
        }

        gateTime = std::max(pulseCount / frequency, gateTime);
        maxFrequency = std::max(maxFrequency, frequency);

        ////////////////////////////////////////////////////////////////////////
        // Update caches
        pr.PrTmuMeasureType->SetCache(instance, TMU_MEASURE_FREQUENCY_COUNTER);

        ////////////////////////////////////////////////////////////////////////
        // Per pin setup
        TMUEdgeTypeS triggerEdge = pr.PrTmuTriggerEdge->GetCache(instance);
        uint32_t data = TM_FREQ_CTR_EN_WE | (1 << TM_FREQ_CTR_EN_OFFSET);
        data |= TM_FREQ_CTR_CMP_WE | ((triggerEdge == TMU_RISING_EDGE ? 1 : 0) << TM_FREQ_CTR_CMP_OFFSET);
        reg.write(TM_FREQ_CTR, data);
    }

    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

    // clipping gate time
    gateTime = std::min(gateTime, std::min(VI100_READ_GATE_TIME_MAX, VI100_DIGITAL_FREQ_COUNT_MAX / maxFrequency));
    for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);

        const uint32_t gate = std::trunc(gateTime / TM_FREQ_GATE_GATE_LSB);
        reg.write(TM_FREQ_GATE, gate);

        const uint32_t data = TM_FREQ_CSR_EN_WE | (2 << TM_FREQ_CSR_EN_OFFSET);
        reg.write(TM_FREQ_CSR, data);
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_MEASURE_MODE
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_MEASURE_MODE::Validate (const utl_IPinML& pins, const TMUMeasureModeM1D& value) const
{
    return UTL_PROPERTY_ENUM_MUX_PM1D<UTL::TMU_MEASURE_MODE>::Validate(pins, value) &
           CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_MEASURE_MODE)");
}

void VI100_TMU_PR_MEASURE_MODE::Write (const utl_IPinML& pins, const TMUMeasureModeM1D& value)
{
    Profiler p ("VI100_TMU_PR_MEASURE_MODE::Write");

    utl_IPinMLIter piter;
    utl_IREnumM1DIter modeIter(value, piter);
    const bool isScalar(IsScalar(value));
    TMU_MEASURE_MODE mode(isScalar ? value.GetScalarValue() : VI100_MEASURE_MODE_DFLT);
    UsedChannelRecord chUseTracker;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    // last one wins so use RBegin and check IsRedundant to keep last one wins order for writing hw and setting cache.
    for (piter = pins.RBegin(); !piter.End(); --piter) {
        const utl_PinSRec &pinSRec = *piter;
        int instance(pinSRec.GetInstance());

        Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

        if (!chUseTracker.insert(rsrcItem)) continue;
        if (!isScalar) mode = static_cast<TMU_MEASURE_MODE>(*modeIter);

        const uint32_t mvmi = (mode == TMU_MEASURE_VOLTAGE) ? 0 : 1;
        reg.setResource(rsrcItem);
        reg.write(TM_CMPH, TM_CMPH_MVMI_WE | (mvmi << TM_CMPH_MVMI_OFFSET));
        reg.write(TM_CMPL, TM_CMPL_MVMI_WE | (mvmi << TM_CMPL_MVMI_OFFSET));

        SetCache(instance, mode);
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_MEASURE_SETUP
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    Profiler p ("VI100_TMU_PR_MEASURE_SETUP::Validate");
    bool result = CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_MEASURE_SETUP)");
    if (!result) return false;
    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;
    utl_IPinMLIter piter;
    int numpins = pins.GetNumPins();

    switch (st.Task)
    {
        ////////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK: //
        case UTL_TMU_MEASURE_RISETIME_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK: //
        case UTL_TMU_MEASURE_FALLTIME_TASK: //
            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_PERIOD_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK: //
        case UTL_TMU_MEASURE_FREQUENCY_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK: //

            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.StartEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, TMUEdgeTypeM1D(numpins, (TMU_EDGE_TYPE) st.StartEdge));

        break;
            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK: //
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK: //

            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.StartEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, TMUEdgeTypeM1D(numpins, TMUEdgeTypeM(st.StartEdge)));
            if (st.StartComparator.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_COMPARATOR, pins, TMUComparatorM1D(numpins, TMUComparatorM(st.StartComparator)));
            if (st.StopComparator.Valid()) result &= propMgr->ValidateProperty(TMU_PR_STOP_COMPARATOR, pins, TMUComparatorM1D(numpins, TMUComparatorM(st.StopComparator)));

        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK: //
        case UTL_TMU_MEASURE_DELAY_TASK: //
        {
            if (pins.GetAllTypes().GetNumHWTypes() != pins.GetHWTypes().GetNumHWTypes())
            {
                const utl_HWAttr otherHWTypes = pins.GetAllTypes() - pins.GetHWTypes();
                utl_IPinML allPins = UTL_GetInternalPinML(*propMgr->GetCurrentPins());
                allPins.SetFilter(otherHWTypes);
                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                {
                    utl_IPinMLIter piter = allPins.Begin(*siter);
                    for (; !piter.End(); ++piter)
                    {
                        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                                        "This API does not support a pin list that composed of multiple instrument types. The pin is not VI100 pin",
                                        piter->GetPinName(), piter->GetSite(), piter->GetPinName(), __FILE__, __LINE__);
                    }
                }
            }

            static const utl_HWAttr vi100HwAttr(std::vector<int>{VI100_TMU_DRIVER::GetHardwareType16(), VI100_TMU_DRIVER::GetHardwareType32()});
            PinML refPinsPinML = st.RefPins;
            utl_IPinML refpins = UTL_GetInternalPinML(refPinsPinML);
            uint32_t numRefPins = refpins.GetNumPins();
            refpins.SetFilter(vi100HwAttr);

            if (refpins.GetAllTypes() != pins.GetHWTypes())
            {
                const utl_HWAttr otherHWTypes = refpins.GetAllTypes() - pins.GetHWTypes();
                utl_IPinML allRefPins = UTL_GetInternalPinML(refPinsPinML);
                allRefPins.SetFilter(otherHWTypes);
                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                {
                    utl_IPinMLIter piter = allRefPins.Begin(*siter);
                    for (; !piter.End(); ++piter)
                    {
                        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                                        "This API does not support a pin list that composed of multiple instrument types. The pin is not VI100 pin",
                                        piter->GetPinName(), piter->GetSite(), piter->GetPinName(), __FILE__, __LINE__);
                    }
                }
            }

            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.StopEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_STOP_EDGE, pins, TMUEdgeTypeM1D(numpins, TMUEdgeTypeM(st.StopEdge)));
            if (st.StopComparator.Valid()) result &= propMgr->ValidateProperty(TMU_PR_STOP_COMPARATOR, pins, TMUComparatorM1D(numpins, TMUComparatorM(st.StopComparator)));

            if (!st.RefPins.Valid())
            {
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PIN), "Unknown or invalid reference pin. ", *propMgr->GetCurrentPins(), NO_SITES, st.RefPins, __FILE__, __LINE__);
                result = false;
            }

            if (st.StartEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_EDGE, refpins, TMUEdgeTypeM1D(numRefPins, TMUEdgeTypeM(st.StartEdge)));
            if (st.StartComparator.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_COMPARATOR, refpins, TMUComparatorM1D(numRefPins, TMUComparatorM(st.StartComparator)));

            if (pins.GetNumPins() != st.RefPins.GetNumPins())
            {
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), "Number of pins in the pin selection does not match the number of refPins provided", *propMgr->GetCurrentPins(), NO_SITES, st.RefPins, __FILE__, __LINE__);
                result = false;
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_DUTYCYCLE_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK: //

            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.StartEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, TMUEdgeTypeM1D(numpins, (TMU_EDGE_TYPE) st.StartEdge));

        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:  //
        case UTL_TMU_MEASURE_DIGITIZE_TASK:  //

            if (st.Samples.Valid()) result &= propMgr->ValidateProperty(TMU_PR_SAMPLES, pins, st.Samples);
            if (st.StartEdge.Valid()) result &= propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, TMUEdgeTypeM1D(numpins, (TMU_EDGE_TYPE) st.StartEdge));
            if (st.Mode.Valid()) result &= propMgr->ValidateProperty(TMU_PR_DIGITIZE_MODE, pins, TMUDigitizeModeM1D(numpins, TMU_DIGITIZE_MODE(st.Mode)));

        break;

            ////////////////////////////////////////////////////////////////////
        default:
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), "Unsupported TMU.SetMeasure", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            result = false;
        break;
    }
    return result;
}

void VI100_TMU_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Profiler p ("VI100_TMU_PR_MEASURE_SETUP::Write");
    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;
    int numPins = pins.GetNumPins();

    utl_IPinMLIter piter;

    if (st.Samples.Valid())
        pr.PrTmuSamples->SetCache(pins, st.Samples);
    else
        pr.PrTmuSamples->SetCache(pins, UnsignedM1D(numPins, 1));

    switch (st.Task)
    {
        ////////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK: //
        case UTL_TMU_MEASURE_RISETIME_TASK: //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                pr.PrTmuMeasureType->SetCache(instance, st.Type);

                pr.PrTmuStartComparator->SetCache(instance, TMU_CMP_LOW);
                pr.PrTmuStartEdge->SetCache(instance, TMU_RISING_EDGE);

                pr.PrTmuStopComparator->SetCache(instance, TMU_CMP_HIGH);
                pr.PrTmuStopEdge->SetCache(instance, TMU_RISING_EDGE);
            }
        }

        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK: //
        case UTL_TMU_MEASURE_FALLTIME_TASK: //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                pr.PrTmuMeasureType->SetCache(instance, st.Type);

                pr.PrTmuStartComparator->SetCache(instance, TMU_CMP_HIGH);
                pr.PrTmuStartEdge->SetCache(instance, TMU_FALLING_EDGE);

                pr.PrTmuStopComparator->SetCache(instance, TMU_CMP_LOW);
                pr.PrTmuStopEdge->SetCache(instance, TMU_FALLING_EDGE);
            }
        }

        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK: //
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:  //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();

                pr.PrTmuMeasureType->SetCache(instance, st.Type);

                pr.PrTmuStartComparator->SetCache(instance, st.StartComparator);
                pr.PrTmuStartEdge->SetCache(instance, st.StartEdge);

                pr.PrTmuStopComparator->SetCache(instance, st.StopComparator);
                if (st.StartEdge == TMU_RISING_EDGE)
                    pr.PrTmuStopEdge->SetCache(instance, TMU_FALLING_EDGE);
                else
                    pr.PrTmuStopEdge->SetCache(instance, TMU_RISING_EDGE);
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_DELAY_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:  //
        {
            static const utl_HWAttr vi100HwAttr(std::vector<int>{VI100_TMU_DRIVER::GetHardwareType16(), VI100_TMU_DRIVER::GetHardwareType32()});
            utl_IPinML refPins;
            refPins = UTL_GetInternalPinML(st.RefPins);
            refPins.SetFilter(vi100HwAttr);

            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                utl_IPinMLIter pinIter = pins.Begin(*siter);
                utl_IPinMLIter refIter = refPins.Begin(*siter);

                for (; !pinIter.End() && !refIter.End(); ++pinIter, ++refIter)
                {
                    int pinInstance = pinIter->GetInstance();
                    int refInstance = refIter->GetInstance();
                    const int refPgId = refIter->GetPgid();

                    pr.PrTmuMeasureType->SetCache(pinInstance, st.Type);
                    pr.PrTmuMeasureType->SetCache(refInstance, st.Type);

                    pr.PrTmuStopEdge->SetCache(pinInstance, st.StopEdge);
                    pr.PrTmuStopComparator->SetCache(pinInstance, st.StopComparator);
                    pr.PrTmuStartEdge->SetCache(refInstance, st.StartEdge);
                    pr.PrTmuStartComparator->SetCache(refInstance, st.StartComparator);
                    pr.PrTmuMeasureDelayRefPgid->SetCache(pinInstance, refPgId);
                }
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_FREQUENCY_TASK:  //
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK: //
        case UTL_TMU_MEASURE_PERIOD_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK: //
        {
            utl_IPinMLIter piter;

            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                pr.PrTmuMeasureType->SetCache(instance, st.Type);
                pr.PrTmuStartEdge->SetCache(instance, st.StartEdge);
                pr.PrTmuStartComparator->SetCache(instance, TMU_CMP_HIGH);
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_DUTYCYCLE_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK: //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();

                pr.PrTmuMeasureType->SetCache(instance, st.Type);

                pr.PrTmuStartEdge->SetCache(instance, st.StartEdge);
                pr.PrTmuStartComparator->SetCache(instance, TMU_CMP_HIGH);
                pr.PrTmuStopEdge->SetCache(instance, st.StartEdge);
                pr.PrTmuStopComparator->SetCache(instance, TMU_CMP_HIGH);
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        case UTL_TMU_MEASURE_DIGITIZE_TASK: //
        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK: //
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();

                pr.PrTmuMeasureType->SetCache(instance, st.Type);

                pr.PrTmuDigitizeMode->SetCache(instance, st.Mode);
                pr.PrTmuStartEdge->SetCache(instance, st.StartEdge);
                pr.PrTmuStartComparator->SetCache(instance, TMU_CMP_HIGH);

                if (st.StartEdge == TMU_RISING_EDGE)
                    pr.PrTmuStopEdge->SetCache(instance, TMU_FALLING_EDGE);
                else
                    pr.PrTmuStopEdge->SetCache(instance, TMU_RISING_EDGE);

                pr.PrTmuStopComparator->SetCache(instance, TMU_CMP_HIGH);
            }
        }
        break;

            ////////////////////////////////////////////////////////////////////
        default:
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), "Unsupported TMU Measure Type (TMU.Set Measure)", NO_SITES, st.Type, __FILE__, __LINE__);
        break;
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_RANGE_IMAX
//-------------------------------------------------------------------------------
void VI100_TMU_PR_RANGE_IMAX::GetConstraints (const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const
{
    if (ChannelGangMgr::GetReference().IsNoGangAtAll()) {
        mini = VI100_RANGE_IMAX_MIN;
        maxi = VI100_RANGE_IMAX_MAX;
    }
    else {
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter minItr(mini, pinItr);
        utl_IRWFloatM1DIter maxItr(maxi, pinItr);
        for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
            int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(pinItr->GetTesterBusResourceItem());
            *minItr = VI100_RANGE_IMAX_MIN * gangFactor;
            *maxItr = VI100_RANGE_IMAX_MAX * gangFactor;
        }
    }
}

void VI100_TMU_PR_RANGE_IMAX::Read (const utl_IPinML& pins, FloatM1D& invalue)
{
    Profiler p ("VI100_TMU_PR_RANGE_IMAX::Read");

    if (ChannelGangMgr::GetReference().IsNoGangAtAll()) {
        invalue = VI100_RANGE_IMAX_DFLT;
    }
    else {
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter invalueIter(invalue, pinItr);
        for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
            int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(pinItr->GetTesterBusResourceItem());
            *invalueIter = VI100_RANGE_IMAX_DFLT * gangFactor;
        }
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_RANGE_IMIN
//-------------------------------------------------------------------------------
void VI100_TMU_PR_RANGE_IMIN::GetConstraints (const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const
{
    if (ChannelGangMgr::GetReference().IsNoGangAtAll()) {
        mini = VI100_RANGE_IMIN_MIN;
        maxi = VI100_RANGE_IMIN_MAX;
    }
    else {
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter minItr(mini, pinItr);
        utl_IRWFloatM1DIter maxItr(maxi, pinItr);
        for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
            int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(pinItr->GetTesterBusResourceItem());
            *minItr = VI100_RANGE_IMIN_MIN * gangFactor;
            *maxItr = VI100_RANGE_IMIN_MAX * gangFactor;
        }
    }
}

void VI100_TMU_PR_RANGE_IMIN::Read (const utl_IPinML& pins, FloatM1D& invalue)
{
    Profiler p ("VI100_TMU_PR_RANGE_IMIN::Read");

    if (ChannelGangMgr::GetReference().IsNoGangAtAll()) {
        invalue = VI100_RANGE_IMIN_DFLT;
    }
    else {
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter invalueIter(invalue, pinItr);
        for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
            int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(pinItr->GetTesterBusResourceItem());
            *invalueIter = VI100_RANGE_IMIN_DFLT * gangFactor;
        }
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_RANGE_VMAX
//-------------------------------------------------------------------------------
void VI100_TMU_PR_RANGE_VMAX::Read (const utl_IPinML& pins, FloatM1D& invalue)
{
    Profiler p ("VI100_TMU_PR_RANGE_VMAX::Read");

    invalue = VI100_RANGE_VMAX_DFLT;
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_RANGE_VMIN
//-------------------------------------------------------------------------------
void VI100_TMU_PR_RANGE_VMIN::Read (const utl_IPinML& pins, FloatM1D& invalue)
{
    Profiler p ("VI100_TMU_PR_RANGE_VMIN::Read");

    invalue = VI100_RANGE_VMIN_DFLT;
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_READ_AVERAGE
//-------------------------------------------------------------------------------
void VI100_TMU_PR_READ_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
{
    Profiler p ("VI100_TMU_PR_READ_AVERAGE::Read");

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_READ_AVERAGE)"))
        return;

    // Resource filters
    // We need to handle TSU and TMU results separately
    LTXC::Core::Resource resources_TSU;
    LTXC::Core::Resource resources_TMU;
    LTXC::Core::Resource resources_ALL;

    TMUMeasureTypeM1D measTypeM1D;
    TMU_MEASURE_TYPE measType = static_cast<TMU_MEASURE_TYPE>(-1);

    if (pr.PrTmuMeasureType->GetScalar(pins, measTypeM1D)) measType = measTypeM1D.GetScalarValue();

    //If non-scalar or measuretype = TMU_MEASURE_DELAY
    if (measType == static_cast<TMU_MEASURE_TYPE>(-1) || measType == TMU_MEASURE_DELAY) {
        for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {
            const int instance = piter->GetInstance();
            if (TMU_MEASURE_FREQUENCY_COUNTER == pr.PrTmuMeasureType->GetCache(instance)) {
                resources_TMU |= piter->GetTesterBusResourceItem();
            }
            else {
                resources_TSU |= piter->GetTesterBusResourceItem();

                if (TMU_MEASURE_DELAY == pr.PrTmuMeasureType->GetCache(instance)) {
                    int pgid = pr.PrTmuMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                    if (srec.Valid()) {
                        resources_TSU |= srec.GetTesterBusResourceItem();
                    }
                }
            }
        }
    }
    else if (measType == TMU_MEASURE_FREQUENCY_COUNTER) {
        resources_TMU = pins.GetFilteredTesterBusResource();
    }
    else {
        resources_TSU = pins.GetFilteredTesterBusResource();
    }
    resources_ALL = resources_TMU;
    resources_ALL |= resources_TSU;

    // Wait and Clear Status
    BoolM1D timeout(pins.GetNumPins());
    propMgr->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, timeout);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter segiter(resources_TSU); !segiter.atEnd(); ++segiter)
    {
        reg.setResource(*segiter);
        reg.write(TM_TSU_MODE, TM_TSU_MODE_C_WE);
        reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement
    }

    ////////////////////////////////////////////////////////////////////////////

    // User resets test program from the OpTool
    if (!UTL_DRIVER_MANAGER::NotInReset()) return;

    // get the results for TMU based measurements
    if (0 < resources_TMU.getNumResourceItems())
    {
        const Core::Resource& rsrc(pins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            utl_IPinMLIter piter;
            utl_IRWFloatM1DIter viter(value, piter);
            utl_IRBoolM1DIter titer(timeout, piter);

            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segItr);

            // Set resource once per segment
            reg.setResource(segItr.getFirstResourceItem());
            // Read TM_FREQ_GATE once per segment
            const double gateTime = (static_cast<unsigned>(reg.read(TM_FREQ_GATE)) * TM_FREQ_GATE_GATE_LSB); // getGateTime

            for (piter = segPins.Begin(); !piter.End(); ++piter)
            {
                Core::Resource const pinRsrc((*piter).GetTesterBusResourceItem());
                const int instance = (*piter).GetInstance();
                const double invalidValue = pr.PrTmuMeasureInvalid->GetCache(instance);

                reg.setResource(pinRsrc);
                const uint32_t regVal = reg.read(TM_FREQ_CTR);
                const uint32_t pulseCount = (regVal & TM_FREQ_CTR_OVF) ? 0xFFFF : ((regVal & TM_FREQ_CTR_CTR) >> TM_FREQ_CTR_CTR_OFFSET);
                if (*titer) {
                    *viter = invalidValue;
                    SetCache(instance, invalidValue);
                    continue;
                }
                else if (pulseCount == 0xFFFF) {
                    *viter = invalidValue;
                }
                else {
                    *viter = pulseCount / gateTime;
                }
                SetCache(instance, *viter);
            }
        }
    }

    // get the results for TSU based measurements
    if (0 < resources_TSU.getNumResourceItems()) {
        // Handle measuring results for each measure type
        Events events;
        Events refEvents;

        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(value, piter);
        utl_IRWBoolM1DIter titer(timeout, piter);

        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            Core::Resource const pinRsrc(piter->GetTesterBusResourceItem());
            const int instance = piter->GetInstance();

            const TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) pr.PrTmuMeasureType->GetCache(instance);
            const uint32_t numSamples = pr.PrTmuSamples->GetCache(instance);
            const uint32_t eventDelay = pr.PrTmuTriggerEventDelay->GetCache(instance);
            const uint32_t numEvents = calculateNumEvents(measureType, numSamples, eventDelay);
            const uint32_t firstEventNo = calculateNumEvents(measureType, 0, eventDelay);
            const double invalidValue = pr.PrTmuMeasureInvalid->GetCache(instance);

            reg.setResource(pinRsrc);

            uint32_t event1;
            uint32_t event2;

            // Timeout Error
            if (*titer)
            {
                *viter = invalidValue;
                SetCache(instance, invalidValue);
                continue;
            }

            // Get TSU_MEM data
            MeasureResultHandler::getTSUMemData(reg, numEvents, events);

            switch (measureType)
            {
                case TMU_MEASURE_RISE_TIME:
                {
                    event1 = Events::CLR;
                    event2 = Events::CHR;
                    MeasureResultHandler::HandleInterval(events, firstEventNo, event1, event2, NULL, viter, numSamples, invalidValue);
                    // events.dump();
                }
                break;

                case TMU_MEASURE_FALL_TIME:
                {
                    event1 = Events::CHF;
                    event2 = Events::CLF;
                    MeasureResultHandler::HandleInterval(events, firstEventNo, event1, event2, NULL, viter, numSamples, invalidValue);
                    // events.dump();
                }
                break;

                case TMU_MEASURE_DELAY:
                {
                    int pgid = pr.PrTmuMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                    reg.setResource(srec.GetTesterBusResourceItem());

                    MeasureResultHandler::getTSUMemData(reg, numEvents, refEvents);
                    MeasureResultHandler::HandleDelay(events, refEvents, firstEventNo, NULL, viter, numSamples, invalidValue);
                    // events.dump();
                    // refEvents.dump();
                }
                break;

                case TMU_MEASURE_PULSE_WIDTH:
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                    TMU_COMPARATOR startComparator = (TMU_COMPARATOR) pr.PrTmuStartComparator->GetCache(instance);
                    TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) pr.PrTmuStopEdge->GetCache(instance);
                    TMU_COMPARATOR stopComparator = (TMU_COMPARATOR) pr.PrTmuStopComparator->GetCache(instance);

                    event1 = MeasureResultHandler::convertToTsuEvent(startEdge, startComparator);
                    event2 = MeasureResultHandler::convertToTsuEvent(stopEdge, stopComparator);
                    MeasureResultHandler::HandleInterval(events, firstEventNo, event1, event2, NULL, viter, numSamples, invalidValue);
                    // events.dump();
                }
                break;

                case TMU_MEASURE_DUTY_CYCLE: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                    event1 = (startEdge == TMU_RISING_EDGE) ? Events::CHR : Events::CLF;
                    event2 = (startEdge == TMU_RISING_EDGE) ? Events::CHF : Events::CLR;
                    MeasureResultHandler::HandleDutyCycle(events, 0, event1, event2, NULL, viter, numSamples, invalidValue);
                    // events.dump();
                }
                break;

                case TMU_MEASURE_DIGITIZED:
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                    TMU_DIGITIZE_MODE digMode = (TMU_DIGITIZE_MODE) pr.PrTmuDigitizeMode->GetCache(instance);
                    event1 = (startEdge == TMU_RISING_EDGE) ? Events::CHR : Events::CHF;
                    event2 = (startEdge == TMU_RISING_EDGE) ? Events::CHF : Events::CHR;
                    MeasureResultHandler::HandleDigitize(events, 0, event1, event2, digMode != TMU_DIGITIZE_ABSOLUTE, NULL, viter, numSamples, invalidValue);
                    // events.dump();
                }
                break;

                case TMU_MEASURE_FREQUENCY: //
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                    event1 = (startEdge == TMU_RISING_EDGE) ? Events::CHR : Events::CHF;
                    MeasureResultHandler::HandleFrequency(events, 0, event1, NULL, viter, numSamples, invalidValue);
                    // events.dump();
                }
                break;

                case TMU_MEASURE_PERIOD:
                {
                    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                    event1 = (startEdge == TMU_RISING_EDGE) ? Events::CHR : Events::CHF;
                    MeasureResultHandler::HandlePeriod(events, 0, event1, NULL, viter, numSamples, invalidValue);
                    // events.dump();
                }
                break;

                case TMU_MEASURE_FREQUENCY_COUNTER: // Handled above
                default:
                break;
            }

            SetCache(instance, *viter);
        }
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_READ_RESOLUTION
//-------------------------------------------------------------------------------
void VI100_TMU_PR_READ_RESOLUTION::Read (const utl_IPinML& pins, FloatM1D& invalue)
{
    Profiler p ("VI100_TMU_PR_READ_RESOLUTION::Read");

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_READ_RESOLUTION)"))
        return;


    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource &rsrc(pins.GetFilteredTesterBusResource());

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(invalue, piter);

        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        reg.setResource(segItr.getFirstResourceItem());

        // Read TM_FREQ_GATE once per segment and compute resolution
        const double gateTime = (static_cast<unsigned>(reg.read(TM_FREQ_GATE)) * TM_FREQ_GATE_GATE_LSB);
        const double resolution = (gateTime > 0) ? (1. / gateTime) : NAN;

        for (piter = segPins.Begin(); !piter.End(); ++piter) {
            (*viter) = resolution;
        }
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_READ_SAMPLES
//-------------------------------------------------------------------------------
void VI100_TMU_PR_READ_SAMPLES::Read (const utl_IPinML& pins, FloatM2D& value)
{
    Profiler p ("VI100_TMU_PR_READ_SAMPLES::Read");

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_READ_SAMPLES)"))
        return;

    // Resource filters
    LTXC::Core::Resource resources_ALL;
    TMUMeasureTypeM1D measTypeM1D;
    TMU_MEASURE_TYPE measType = static_cast<TMU_MEASURE_TYPE>(-1);

    if (pr.PrTmuMeasureType->GetScalar(pins, measTypeM1D)) measType = measTypeM1D.GetScalarValue();

    //If non-scalar or measuretype = TMU_MEASURE_DELAY
    if (measType == static_cast<TMU_MEASURE_TYPE>(-1) || measType == TMU_MEASURE_DELAY) {
        for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {
            const int instance = piter->GetInstance();
            resources_ALL |= piter->GetTesterBusResourceItem();

            if (TMU_MEASURE_DELAY == pr.PrTmuMeasureType->GetCache(instance)) {
                int pgid = pr.PrTmuMeasureDelayRefPgid->GetCache(instance);
                utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                if (srec.Valid()) {
                    resources_ALL |= srec.GetTesterBusResourceItem();
                }
            }
        }
    }
    else {
        resources_ALL = pins.GetFilteredTesterBusResource();
    }

    // Wait and Clear Status
    BoolM1D timeout(pins.GetNumPins());
    propMgr->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, timeout);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter segiter(resources_ALL); !segiter.atEnd(); ++segiter)
    {
        reg.setResource(*segiter);
        reg.write(TM_TSU_MODE, TM_TSU_MODE_C_WE);
        reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE); // stopTSUMeasurement
    }

    ////////////////////////////////////////////////////////////////////////////

    // User resets test program from the OpTool
    if (!UTL_DRIVER_MANAGER::NotInReset()) return;

    uint32_t results_dim = value.GetSize(1);
    Events events;
    Events refEvents;

    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter titer(timeout, piter);

    SITE prevSite(MAX_SUPPORTED_SITES);
    double *start, *stop;

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        Core::Resource pinRsrc((*piter).GetTesterBusResourceItem());
        SITE site(piter->GetSite());
        if (site != prevSite) {
            FloatS2DRef tmpRef(value[site]);
            tmpRef.GetPointers(start, stop);
            prevSite = site;
        }
        const int instance = (*piter).GetInstance();

        const TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) pr.PrTmuMeasureType->GetCache(instance);
        const uint32_t numSamples = pr.PrTmuSamples->GetCache(instance);
        const uint32_t eventDelay = pr.PrTmuTriggerEventDelay->GetCache(instance);
        const uint32_t numEvents = calculateNumEvents(measureType, numSamples, eventDelay);
        const uint32_t firstEventNo = calculateNumEvents(measureType, 0, eventDelay);
        const double invalidValue = pr.PrTmuMeasureInvalid->GetCache(instance);

        reg.setResource(pinRsrc);

        double* p_res;
        p_res = start + (results_dim * (*piter).GetPinIndex());

        uint32_t event1;
        uint32_t event2;

        if (*titer)
        {
            for (uint32_t resultNo = 0; resultNo < results_dim; resultNo++)
            {
                p_res[resultNo] = invalidValue;
            }
            continue;
        }

        // Get TSU_MEM data
        MeasureResultHandler::getTSUMemData(reg, numEvents, events);
        switch (measureType)
        {
            case TMU_MEASURE_RISE_TIME:
            {
                event1 = Events::CLR;
                event2 = Events::CHR;
                MeasureResultHandler::HandleInterval(events, firstEventNo, event1, event2, p_res, NULL, numSamples, invalidValue);
            }
            break;

            case TMU_MEASURE_FALL_TIME:
            {
                event1 = Events::CHF;
                event2 = Events::CLF;
                MeasureResultHandler::HandleInterval(events, firstEventNo, event1, event2, p_res, NULL, numSamples, invalidValue);
            }
            break;

            case TMU_MEASURE_DELAY:
            {
                int pgid = pr.PrTmuMeasureDelayRefPgid->GetCache(instance);
                utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                reg.setResource(srec.GetTesterBusResourceItem());

                MeasureResultHandler::getTSUMemData(reg, numEvents, refEvents);
                MeasureResultHandler::HandleDelay(events, refEvents, firstEventNo, p_res, NULL, numSamples, invalidValue);
            }
            break;

            case TMU_MEASURE_PULSE_WIDTH:
            {
                TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                TMU_COMPARATOR startComparator = (TMU_COMPARATOR) pr.PrTmuStartComparator->GetCache(instance);
                TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) pr.PrTmuStopEdge->GetCache(instance);
                TMU_COMPARATOR stopComparator = (TMU_COMPARATOR) pr.PrTmuStopComparator->GetCache(instance);

                event1 = MeasureResultHandler::convertToTsuEvent(startEdge, startComparator);
                event2 = MeasureResultHandler::convertToTsuEvent(stopEdge, stopComparator);
                MeasureResultHandler::HandleInterval(events, firstEventNo, event1, event2, p_res, NULL, numSamples, invalidValue);
            }
            break;

            case TMU_MEASURE_DUTY_CYCLE:
            {
                TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                event1 = (startEdge == TMU_RISING_EDGE) ? Events::CHR : Events::CLF;
                event2 = (startEdge == TMU_RISING_EDGE) ? Events::CHF : Events::CLR;
                MeasureResultHandler::HandleDutyCycle(events, 0, event1, event2, p_res, NULL, numSamples, invalidValue);
            }
            break;

            case TMU_MEASURE_DIGITIZED:
            {
                TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                TMU_DIGITIZE_MODE digMode = (TMU_DIGITIZE_MODE) pr.PrTmuDigitizeMode->GetCache(instance);
                event1 = (startEdge == TMU_RISING_EDGE) ? Events::CHR : Events::CHF;
                event2 = (startEdge == TMU_RISING_EDGE) ? Events::CHF : Events::CHR;
                MeasureResultHandler::HandleDigitize(events, firstEventNo, event1, event2, digMode != TMU_DIGITIZE_ABSOLUTE, p_res, NULL, numSamples, invalidValue);
                // events.dump(Events::CHR|Events::CHF|Events::CLR|Events::CLF);
            }
            break;

            case TMU_MEASURE_FREQUENCY:
            {
                TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                event1 = (startEdge == TMU_RISING_EDGE) ? Events::CHR : Events::CHF;
                MeasureResultHandler::HandleFrequency(events, 0, event1, p_res, NULL, numSamples, invalidValue);
            }
            break;

            case TMU_MEASURE_PERIOD:
            {
                TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                event1 = (startEdge == TMU_RISING_EDGE) ? Events::CHR : Events::CHF;
                MeasureResultHandler::HandlePeriod(events, 0, event1, p_res, NULL, numSamples, invalidValue);
            }
            break;

            case TMU_MEASURE_FREQUENCY_COUNTER: // Handled above
            default:
            break;
        }
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_READ_STATUS
//-------------------------------------------------------------------------------
void VI100_TMU_PR_READ_STATUS::Read (const utl_IPinML& pins, TMUStatusM1D& value)
{
    Profiler p ("VI100_TMU_PR_READ_STATUS::Read");

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_READ_STATUS)"))
        return;

    if (pins.GetNumPins() > value.GetSize(0))
    {
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "Results array is not large enough to hold all the results from the pin selection.", *propMgr->GetCurrentPins(), NO_SITES, IntS(value.GetSize(0)), __FILE__, __LINE__);
        return;
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource& rsrc(pins.GetFilteredTesterBusResource());

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        utl_IPinMLIter pItr;
        utl_IRWEnumM1DIter viter(value, pItr);

        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);

        // Set resource once per segment
        reg.setResource(segItr.getFirstResourceItem());
        // Read segment-level registers
        uint32_t tmuFreqCsr = reg.read(TM_FREQ_CSR);
        uint32_t tsuCsr = reg.read(TM_TSU_CSR);

        for (pItr = segPins.Begin(); !pItr.End(); ++pItr)
        {
            int instance = pItr->GetInstance();
            reg.setResource((*pItr).GetTesterBusResourceItem());

            TMU_STATUS tmuStatus(TMU_STATUS_IDLE);

            // TMU
            if (TMU_MEASURE_FREQUENCY_COUNTER == pr.PrTmuMeasureType->GetCache(instance))
            {
                uint32_t tmuFreqCtr = reg.read(TM_FREQ_CTR);

                if (tmuFreqCsr & TM_FREQ_CSR_BSY)
                    tmuStatus = (tmuFreqCtr & TM_FREQ_CSR_BSY) ? TMU_STATUS_OVERFLOW : TMU_STATUS_MEASURING;
            }
            // TSU
            else
            {
                uint32_t tsuMode = reg.read(TM_TSU_MODE);
                uint32_t tsu_ptr_data = reg.read(TM_TSU_PTR);

                uint32_t numSamples = (tsu_ptr_data & TM_TSU_PTR_ADR) >> TM_TSU_PTR_ADR_OFFSET;
                uint32_t maxSamlpes = (tsuMode & TM_TSU_MODE_REQS) >> TM_TSU_MODE_REQS_OFFSET;

                if ((numSamples < maxSamlpes) && (tsuCsr & TM_TSU_CSR_BSY))
                    tmuStatus = TMU_STATUS_MEASURING;
            }

            (*viter) = tmuStatus;
        }
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_START
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_START::validate(const utl_IPinML& pins, TMU_TRIGGER_TYPE& trigType, int& syncLine)
{
    DO_PROFILE(Profiler p ("VI100_TMU_PR_START::validate"));

    TMUTriggerTypeM1D trigTypeM1D;
    IntM1D syncLineM1D;
    bool validationResult = true;

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_START)"))
        return false;

    if (!pr.PrTmuTriggerType->GetScalar(pins, trigTypeM1D))
    {
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "Different trigger types set for measure pins (VI100/VI100_TMU_PR_START)",
                        NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
        return false;
    }
    trigType = trigTypeM1D.GetScalarValue();

    if (trigType == TMU_TRIGGER_ON_SYNCREF)
    {
        if (!pr.PrTmuTriggerSyncLine->GetScalar(pins, syncLineM1D))
        {
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                            "Different sync lines set for measure pins (VI100/VI100_TMU_PR_START)",
                            NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
            return false;
        }
        syncLine = syncLineM1D.GetScalarValue();
    }

    // last one wins so use RBegin and check IsRedundant to keep last one wins order for writing hw and setting cache.
    utl_IPinMLIter pItr = pins.RBegin();
    UsedChannelRecord chUseTracker;

    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureVRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_VRANGE));
    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureIRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_IRANGE));

    for (; !pItr.End(); --pItr)
    {
        const utl_PinSRec &pinSRec = *pItr;
        int instance(pinSRec.GetInstance());

        Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

        if (!chUseTracker.insert(rsrcItem)) continue;

        const TMU_MEASURE_TYPE measType = pr.PrTmuMeasureType->GetCache(instance);
        const uint32_t numSamples = pr.PrTmuSamples->GetCache(instance);
        const uint32_t eventDelay = pr.PrTmuTriggerEventDelay->GetCache(instance);
        const uint32_t numEvents = calculateNumEvents(measType, numSamples, eventDelay);
        const TMU_MEASURE_MODE meas_mode = pr.PrTmuMeasureMode->GetCache(instance);

        if (!(VI100_SAMPLES_MIN <= numEvents && numEvents <= VI100_SAMPLES_MAX))
        {
            auto numSamplesMax = [=]() -> uint32_t{
                switch (measType)
                {
                    case TMU_MEASURE_FREQUENCY:
                    case TMU_MEASURE_PERIOD:
                        return VI100_SAMPLES_MAX - 1;

                    case TMU_MEASURE_DIGITIZED:
                    case TMU_MEASURE_DELAY:
                        return VI100_SAMPLES_MAX;

                    case TMU_MEASURE_DUTY_CYCLE:
                        return (VI100_SAMPLES_MAX >> 1) - 1;

                    case TMU_MEASURE_PULSE_WIDTH:
                    case TMU_MEASURE_RISE_TIME:
                    case TMU_MEASURE_FALL_TIME:
                        return (VI100_SAMPLES_MAX >> 1);

                    default:
                        break;
                }
                return VI100_SAMPLES_MAX;
            };
            std::ostringstream errmsg("");
            errmsg << "Sum of Sample count and TriggerEventDelay outside allowed range. (VI100/VI100_TMU_PR_START)";
            errmsg << " Measure = " << TMUMeasureTypeS(measType);
            errmsg << ", Samples = " << numSamples;
            errmsg << ", Delay   = " << eventDelay;
            errmsg << ", Minimum = " << VI100_SAMPLES_MIN;
            errmsg << ", Maximum = " << numSamplesMax();

            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), UnsignedS(eventDelay + numSamples), __FILE__, __LINE__);
            validationResult = false;
        }

        // check voh/vol/ioh/iol is within the measure range
        if (meas_mode == TMU_MEASURE_VOLTAGE && PrVi100ViMeasureVRange != nullptr) {
            double vrange_max = PrVi100ViMeasureVRange->GetCache(instance);
            const double cmpHVal = pr.PrTmuVoh->GetCache(instance);
            const double cmpLVal = pr.PrTmuVol->GetCache(instance);
            if (fabs(cmpHVal) > fabs(vrange_max) || fabs(cmpLVal) > fabs(vrange_max) ) {
                std::ostringstream errmsg("");
                errmsg << "VOH/VOL value outside of current VI MVrange (" << vrange_max << "V). (VI100/VI100_TMU_PR_START)";
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), UTL_VOID, __FILE__, __LINE__);
                validationResult = false;
            }
        }
        else if (meas_mode == TMU_MEASURE_CURRENT && PrVi100ViMeasureIRange != nullptr) {
            double irange_max = PrVi100ViMeasureIRange->GetCache(instance);
            const double cmpHVal = pr.PrTmuIoh->GetCache(instance);
            const double cmpLVal = pr.PrTmuIol->GetCache(instance);
            if (cmpHVal > irange_max || cmpHVal < -irange_max) {
                std::ostringstream errmsg("");
                errmsg << "IOH value outside of current VI MIrange (" << irange_max << "A). (VI100/VI100_TMU_PR_START)";
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), FloatS(cmpHVal), __FILE__, __LINE__);
                validationResult = false;
            }
            if (cmpLVal > irange_max || cmpLVal < -irange_max) {
                std::ostringstream errmsg("");
                errmsg << "IOL value outside of current VI MIrange (" << irange_max << "A). (VI100/VI100_TMU_PR_START)";
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), FloatS(cmpLVal), __FILE__, __LINE__);
                validationResult = false;
            }
        }

        if (measType == TMU_MEASURE_DELAY) {
            int pgid = pr.PrTmuMeasureDelayRefPgid->GetCache(instance);
            utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, pItr->GetSite());
            int refInstance = srec.GetInstance();

            if (!srec.Valid())
            {
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PIN), "Unknown or invalid reference pin, ", pItr->GetPinName(), pItr->GetSite(), UTL_VOID, __FILE__, __LINE__);
                validationResult = false;
            }
            // check if refpin trigger type is same with majorpin trigger type
            if (pr.PrTmuTriggerType->GetCache(refInstance) != trigType)
            {
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                                "Different trigger types set for measure refpins (VI100/VI100_TMU_PR_START)",
                                NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
                validationResult = false;
            }
        }
    }

    return validationResult;
}

void VI100_TMU_PR_START::setup(const utl_IPinML& pins, Core::Resource& rsrcALL)
{
    DO_PROFILE(Profiler p ("VI100_TMU_PR_START::setup"));

    // last one wins so use RBegin and check IsRedundant to keep last one wins order for writing hw and setting cache.
    utl_IPinMLIter pItr = pins.RBegin();
    UsedChannelRecord chUseTracker;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    // Setup TSU for measuring Period and Frequency : TM_TSU_MODE
    auto setupFreqPeriodMeasure = [&](const TMUEdgeTypeS startEdge) -> uint32_t{
        // CHR, CHF, CLF, CLR fields
        return (startEdge == TMU_RISING_EDGE) ? (1 << TM_TSU_MODE_CHR_OFFSET) : (1 << TM_TSU_MODE_CHF_OFFSET);
    };

    // Setup TSU for measuring Duty Cycle : TM_TSU_MODE
    auto setupDutyCycleMeasure = [&](const TMUEdgeTypeS startEdge) -> uint32_t{
        uint32_t data_s(0);
        if (startEdge == TMU_RISING_EDGE)  {
            data_s |= (1 << TM_TSU_MODE_CHR_OFFSET) | (1 << TM_TSU_MODE_CHF_OFFSET);
            data_s |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);
        }
        else  {
            data_s |= (1 << TM_TSU_MODE_CLF_OFFSET) | (1 << TM_TSU_MODE_CLR_OFFSET);
            data_s |= (TM_TSU_MODE_REC_CLF << TM_TSU_MODE_REC_OFFSET);
        }
        return data_s;
    };

    // Setup TSU for measuring RiseTime : TM_TSU_MODE
    auto setupRiseFallTimeMeasure = [&](const TMU_MEASURE_TYPE measureType) -> uint32_t{
        uint32_t data_s(0);
        // CHR, CLR, and REC fields
        if (measureType == TMU_MEASURE_RISE_TIME)  {
            data_s |= (1 << TM_TSU_MODE_CLR_OFFSET) | (1 << TM_TSU_MODE_CHR_OFFSET);
            data_s |= (TM_TSU_MODE_REC_CLR << TM_TSU_MODE_REC_OFFSET);
        }
        else  {
            data_s |= (1 << TM_TSU_MODE_CHF_OFFSET) | (1 << TM_TSU_MODE_CLF_OFFSET);
            data_s |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);
        }
        return data_s;
    };

    // Setup TSU for measuring Digitize : TM_TSU_MODE
    auto setupDigitizeMeasure = [&](const TMUEdgeTypeS startEdge) -> uint32_t {
        // CHR, CHF fields
        uint32_t data_s = (1 << TM_TSU_MODE_CHR_OFFSET) | (1 << TM_TSU_MODE_CHF_OFFSET);
        // REC field
        data_s |= (startEdge == TMU_RISING_EDGE) ? (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET) : (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);
        return data_s;
    };

    // Setup TSU for measuring PulseWidth : TM_TSU_MODE
    auto setupPulseWidthMeasure = [&](const TMUEdgeTypeS startEdge, const TMU_COMPARATOR startCmp, const TMU_COMPARATOR stopCmp) ->uint32_t {
        uint32_t data_s(0);
        // CHR, CHF, CLF, CLR, and REC fields
        if (startEdge == TMU_RISING_EDGE)  {
            if (startCmp == TMU_CMP_HIGH)  {
                data_s |= (1 << TM_TSU_MODE_CHR_OFFSET);
                data_s |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);
            }
            else  {
                data_s |= (1 << TM_TSU_MODE_CLR_OFFSET);
                data_s |= (TM_TSU_MODE_REC_CLR << TM_TSU_MODE_REC_OFFSET);
            }

            if (stopCmp == TMU_CMP_HIGH) {
                data_s |= (1 << TM_TSU_MODE_CHF_OFFSET);
            }
            else  {
                data_s |= (1 << TM_TSU_MODE_CLF_OFFSET);
            }
        }
        else  {
            if (startCmp == TMU_CMP_HIGH)  {
                data_s |= (1 << TM_TSU_MODE_CHF_OFFSET);
                data_s |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);
            }
            else  {
                data_s |= (1 << TM_TSU_MODE_CLF_OFFSET);
                data_s |= (TM_TSU_MODE_REC_CLF << TM_TSU_MODE_REC_OFFSET);
            }

            if (stopCmp == TMU_CMP_HIGH) {
                data_s |= (1 << TM_TSU_MODE_CHR_OFFSET);
            }
            else  {
                data_s |= (1 << TM_TSU_MODE_CLR_OFFSET);
            }
        }
        return data_s;
    };

    // Setup TSU for measuring Delay : TM_TSU_MODE
    auto setupDelayMeasure = [&](const TMUEdgeTypeS edge, const TMU_COMPARATOR cmp) -> uint32_t{
        uint32_t data_s = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE;
        if (edge == TMU_RISING_EDGE)  {
            if (cmp == TMU_CMP_HIGH)  {
                data_s |= (1 << TM_TSU_MODE_CHR_OFFSET);
                data_s |= (TM_TSU_MODE_REC_CHR << TM_TSU_MODE_REC_OFFSET);
            }
            else  {
                data_s |= (1 << TM_TSU_MODE_CLR_OFFSET);
                data_s |= (TM_TSU_MODE_REC_CLR << TM_TSU_MODE_REC_OFFSET);
            }
        }
        else {
            if (cmp == TMU_CMP_HIGH)  {
                data_s |= (1 << TM_TSU_MODE_CHF_OFFSET);
                data_s |= (TM_TSU_MODE_REC_CHF << TM_TSU_MODE_REC_OFFSET);
            }
            else {
                data_s |= (1 << TM_TSU_MODE_CLF_OFFSET);
                data_s |= (TM_TSU_MODE_REC_CLF << TM_TSU_MODE_REC_OFFSET);
            }
        }
        return data_s;
    };

    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureVRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_VRANGE));
    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureIRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_IRANGE));

    for (; !pItr.End(); --pItr)
    {
        const utl_PinSRec &pinSRec = *pItr;
        int instance(pinSRec.GetInstance());

        Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

        if (!chUseTracker.insert(rsrcItem)) continue;

        const TMU_MEASURE_TYPE measType = pr.PrTmuMeasureType->GetCache(instance);
        const uint32_t numSamples = pr.PrTmuSamples->GetCache(instance);
        const uint32_t eventDelay = pr.PrTmuTriggerEventDelay->GetCache(instance);
        const uint32_t numEvents = calculateNumEvents(measType, numSamples, eventDelay);
        const TMU_MEASURE_MODE meas_mode = pr.PrTmuMeasureMode->GetCache(instance);
        const double cmpHVal = (meas_mode == TMU_MEASURE_VOLTAGE) ? pr.PrTmuVoh->GetCache(instance) : pr.PrTmuIoh->GetCache(instance);
        const double cmpLVal = (meas_mode == TMU_MEASURE_VOLTAGE) ? pr.PrTmuVol->GetCache(instance) : pr.PrTmuIol->GetCache(instance);

        rsrcALL |= rsrcItem;
        reg.setResource(rsrcItem);

        // write TM_CMPH, TM_CMPL
        double range_max(0);
        if (meas_mode == TMU_MEASURE_VOLTAGE && PrVi100ViMeasureVRange != nullptr)
            range_max = PrVi100ViMeasureVRange->GetCache(instance);
        else if (meas_mode == TMU_MEASURE_CURRENT && PrVi100ViMeasureIRange != nullptr)
            range_max = PrVi100ViMeasureIRange->GetCache(instance);
        HandleCMPHCMPL::updateCMPHCMPLreg(reg, rsrcItem, meas_mode, range_max, cmpHVal, cmpLVal);

        // stopTSUMeasurement
        reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE);
        uint32_t data = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE;
        uint32_t refdata(0);

        switch (measType)
        {
            case TMU_MEASURE_FREQUENCY:
            case TMU_MEASURE_PERIOD:
            {
                const TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                data |= setupFreqPeriodMeasure(startEdge);
            }
            break;

            case TMU_MEASURE_DUTY_CYCLE:
            {
                TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                data |= setupDutyCycleMeasure(startEdge);
            }
            break;

            case TMU_MEASURE_DELAY:
            {
                TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) pr.PrTmuStopEdge->GetCache(instance);
                TMU_COMPARATOR stopCmp = (TMU_COMPARATOR) pr.PrTmuStopComparator->GetCache(instance);
                data |= setupDelayMeasure(stopEdge, stopCmp);
            }
            break;

            case TMU_MEASURE_RISE_TIME:
            {
                data |= setupRiseFallTimeMeasure(TMU_MEASURE_RISE_TIME);
            }
            break;

            case TMU_MEASURE_FALL_TIME:
            {
                data |= setupRiseFallTimeMeasure(TMU_MEASURE_FALL_TIME);
            }
            break;

            case TMU_MEASURE_DIGITIZED:
            {
                TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                data |= setupDigitizeMeasure(startEdge);
            }
            break;

            case TMU_MEASURE_PULSE_WIDTH:
            {
                TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(instance);
                TMU_COMPARATOR startCmp = (TMU_COMPARATOR) pr.PrTmuStartComparator->GetCache(instance);
                TMU_COMPARATOR stopCmp = (TMU_COMPARATOR) pr.PrTmuStopComparator->GetCache(instance);
                data |= setupPulseWidthMeasure(startEdge, startCmp, stopCmp);
            }
            break;

            case TMU_MEASURE_FREQUENCY_COUNTER:
            default:
                break;
        };

        // update REQS field
        data |= (numEvents << TM_TSU_MODE_REQS_OFFSET);
        reg.write(TM_TSU_MODE, data);
        // Handle MeasureDelay RefPin
        if (measType == TMU_MEASURE_DELAY) {
            int pgid = pr.PrTmuMeasureDelayRefPgid->GetCache(instance);
            utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, pItr->GetSite());
            int refInstance = srec.GetInstance();
            Core::ResourceItem const& refrsrc = srec.GetTesterBusResourceItem();

            rsrcALL |= refrsrc;
            reg.setResource(refrsrc);
            // write TM_CMPH, TM_CMPL
            const double refcmpHVal = (meas_mode == TMU_MEASURE_VOLTAGE) ? pr.PrTmuVoh->GetCache(refInstance) : pr.PrTmuIoh->GetCache(refInstance);
            const double refcmpLVal = (meas_mode == TMU_MEASURE_VOLTAGE) ? pr.PrTmuVol->GetCache(refInstance) : pr.PrTmuIol->GetCache(refInstance);
            HandleCMPHCMPL::updateCMPHCMPLreg(reg, refrsrc, meas_mode, range_max, refcmpHVal, refcmpLVal);
            // write TM_TSU_CSR
            reg.write(TM_TSU_CSR, TM_TSU_CSR_EN_WE);
            refdata = TM_TSU_MODE_C_WE | TM_TSU_MODE_REQS_WE | TM_TSU_MODE_REC_WE;

            TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) pr.PrTmuStartEdge->GetCache(refInstance);
            TMU_COMPARATOR startCmp = (TMU_COMPARATOR) pr.PrTmuStartComparator->GetCache(refInstance);
            refdata |= setupDelayMeasure(startEdge, startCmp);
            refdata |= (numEvents << TM_TSU_MODE_REQS_OFFSET);
            reg.write(TM_TSU_MODE, refdata);
        }
    }
}

void VI100_TMU_PR_START::start(const utl_IPinML& pins, TMU_TRIGGER_TYPE trigType, int syncLine, const Core::Resource& rsrcALL)
{
    DO_PROFILE(Profiler p ("VI100_TMU_PR_START::start"));

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    auto startTSUMeasurement = [&]() {
        uint32_t csrData = TM_TSU_CSR_EN_WE;
        uint32_t enField = 0; // defaults to disable, stop counter and recording

        switch (trigType)  {
        case TMU_TRIGGER_IMMEDIATE:
            enField = 4;
            break;

        case TMU_TRIGGER_ON_SYNCREF:
            enField = 3;
            csrData |= TM_TSU_CSR_TRG_WE | (syncLine << TM_TSU_CSR_TRG_OFFSET);
            break;

        default:
            break;
        }

        csrData |= (enField << TM_TSU_CSR_EN_OFFSET);
        reg.write(TM_TSU_CSR, csrData);
    };

    for (Core::SegmentRsrcIter segIter(rsrcALL); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);
        startTSUMeasurement();
    }
}

void VI100_TMU_PR_START::Write (const utl_IPinML& pins, const int& value)
{
    Profiler p ("VI100_TMU_PR_START::Write");
    TMU_TRIGGER_TYPE trigType(static_cast<TMU_TRIGGER_TYPE>(-1));
    int syncLine(0);
    Core::Resource rsrcAll;

    if (validate(pins, trigType, syncLine))
    {
        setup(pins, rsrcAll);
        start(pins, trigType, syncLine, rsrcAll);
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_TEST_CMP_SETUP
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_TEST_CMP_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    return CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_TEST_CMP_SETUP)");
}

void VI100_TMU_PR_TEST_CMP_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Profiler p ("VI100_TMU_PR_TEST_CMP_SETUP::Write");
    const UTL_TMU_TEST_CMP_STRUCT& st = static_cast<const UTL_TMU_TEST_CMP_STRUCT&>(value);

    TMU_MEASURE_MODE meas_mode;
    TMResultM1D passFail(pins.GetNumPins());

    switch (st.Type)
    {
        case TMU_CMP_VOLTAGE:  meas_mode = TMU_MEASURE_VOLTAGE;   break;
        case TMU_CMP_CURRENT:  meas_mode = TMU_MEASURE_CURRENT;   break;
        default:
            // unreachable: no access from tmu.cpp
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                            " Unsupported Compare Type (VI100/VI100_TMU_PR_TEST_CMP_SETUP)",
                            *propMgr->GetCurrentPins(),
                            NO_SITES, st.Type, __FILE__, __LINE__);
            return;
    }

    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureVRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_VRANGE));
    UTL_PROPERTY_FLOAT_MUX_PM1D* PrVi100ViMeasureIRange = (vi_driver == nullptr) ? nullptr: dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(vi_driver->GetProperty(VI_PR_MEASURE_IRANGE));

    // validation MeausreRange
    bool validationResult(true);
    for (utl_IPinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr) {
        const utl_PinSRec &pinSRec = *pItr;
        int instance(pinSRec.GetInstance());
        // check voh/vol/ioh/iol is within the measure range
        if (meas_mode == TMU_MEASURE_VOLTAGE && PrVi100ViMeasureVRange != nullptr) {
            double vrange_max = PrVi100ViMeasureVRange->GetCache(instance);
            const double cmpHVal = pr.PrTmuVoh->GetCache(instance);
            const double cmpLVal = pr.PrTmuVol->GetCache(instance);
            if (fabs(cmpHVal) > fabs(vrange_max) || fabs(cmpLVal) > fabs(vrange_max) ) {
                std::ostringstream errmsg("");
                errmsg << "VOH/VOL value outside of current VI MVrange (" << vrange_max << "V). (VI100/VI100_TMU_PR_TEST_CMP_SETUP)";
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), UTL_VOID, __FILE__, __LINE__);
                validationResult = false;
            }
        }
        else if (meas_mode == TMU_MEASURE_CURRENT && PrVi100ViMeasureIRange != nullptr) {
            double irange_max = PrVi100ViMeasureIRange->GetCache(instance);
            const double cmpHVal = pr.PrTmuIoh->GetCache(instance);
            const double cmpLVal = pr.PrTmuIol->GetCache(instance);
            if (cmpHVal > irange_max || cmpHVal < -irange_max) {
                std::ostringstream errmsg("");
                errmsg << "IOH value outside of current VI MIrange (" << irange_max << "A). (VI100/VI100_TMU_PR_TEST_CMP_SETUP)";
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), FloatS(cmpHVal), __FILE__, __LINE__);
                validationResult = false;
            }
            if (cmpLVal > irange_max || cmpLVal < -irange_max) {
                std::ostringstream errmsg("");
                errmsg << "IOL value outside of current VI MIrange (" << irange_max << "A). (VI100/VI100_TMU_PR_TEST_CMP_SETUP)";
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), errmsg.str().c_str(), pItr->GetPinName(), pItr->GetSite(), FloatS(cmpLVal), __FILE__, __LINE__);
                validationResult = false;
            }
        }
    }
    if (!validationResult) return;

    // set the measure mode
    pr.PrTmuMeasureMode->Write(pins, TMUMeasureModeM1D(pins.GetNumPins(), meas_mode));

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    UsedChannelRecord chUseTracker;

    for (utl_IPinMLIter pItr = pins.RBegin(); !pItr.End(); --pItr) {
        const utl_PinSRec &pinSRec = *pItr;
        int instance(pinSRec.GetInstance());
        Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

        if (!chUseTracker.insert(rsrcItem)) continue;

        if (meas_mode == TMU_MEASURE_VOLTAGE && PrVi100ViMeasureVRange != nullptr) {
            // write TM_CMPH, TM_CMPL
            double vrange_max = PrVi100ViMeasureVRange->GetCache(instance);
            HandleCMPHCMPL::updateCMPHCMPLreg(reg, rsrcItem, TMU_MEASURE_VOLTAGE, vrange_max, pr.PrTmuVoh->GetCache(instance), pr.PrTmuVol->GetCache(instance));
        }
        else if (meas_mode == TMU_MEASURE_CURRENT && PrVi100ViMeasureIRange != nullptr) {
            // write TM_CMPH, TM_CMPL
            double irange_max = PrVi100ViMeasureIRange->GetCache(instance);
            HandleCMPHCMPL::updateCMPHCMPLreg(reg, rsrcItem, TMU_MEASURE_CURRENT, irange_max, pr.PrTmuIoh->GetCache(instance), pr.PrTmuIol->GetCache(instance));
        }
    }
    // store the result
    if (propMgr->GetSimulation())
        passFail = TMResultM1D(pins.GetNumPins(), TM_PASS);
    else
        HandleCMPHCMPL::ReadCompareState(reg, pins, st.State, passFail);

    pr.PrTmuTestState->SetCache(pins, passFail);
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_TIMEOUT_BOOL
//-------------------------------------------------------------------------------
void VI100_TMU_PR_TIMEOUT_BOOL::Read (const utl_IPinML& pins, BoolM1D& value)
{
    Profiler p ("VI100_TMU_PR_TIMEOUT_BOOL::Read");

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_TIMEOUT_BOOL)"))
        return;

    ////////////////////////////////////////////////////////////////////////////////
    // getTSUStatus  : TM_TSU_MODE
    // returns      TMU_STATUS_IDLE,        - TM_TSU_MODE.BUSY = 0          TM_TSU_MODE.MAX = 0
    //              TMU_STATUS_BUSY,        - TM_TSU_MODE.BUSY = 1          TM_TSU_MODE.MAX = 0
    //              TMU_STATUS_MEASURING,   - TM_TSU_MODE.BUSY = 0          TM_TSU_MODE.MAX = 1
    //              TMU_STATUS_OVERFLOW     - not applicable for the TSU
    ////////////////////////////////////////////////////////////////////////////////
    auto getTSUStatus = [=](Core::Register &reg) -> TMU_STATUS {
        TMU_STATUS tsuStatus = TMU_STATUS_BUSY;
        uint32_t tsu_mode_data = reg.read(TM_TSU_MODE);
        uint32_t tsu_ptr_data = reg.read(TM_TSU_PTR);
        bool bBusy = (tsu_mode_data & TM_TSU_MODE_BUSY);
        bool bMax = (tsu_mode_data & TM_TSU_MODE_MAX);
        uint32_t addr = (tsu_ptr_data & TM_TSU_PTR_ADR) >> TM_TSU_PTR_ADR_OFFSET;
        uint32_t reqs = (tsu_mode_data & TM_TSU_MODE_REQS) >> TM_TSU_MODE_REQS_OFFSET;
        bMax = (addr+1 >= reqs);

        if (bBusy == false)  {
            if (bMax == true)  {
                tsuStatus = TMU_STATUS_IDLE;
            }
        }

        return tsuStatus;
    };

    ////////////////////////////////////////////////////////////////////////////////
    // getTMUStatus : TM_FREQ_CSR, TM_FREQ_CTR
    // returns      TMU_STATUS_IDLE,        - TM_FREQ_CSR.EN = 0
    //              TMU_STATUS_BUSY,        - TM_FREQ_CSR.BSY = 1
    //              TMU_STATUS_MEASURING,   - TM_FREQ_CSR.BSY = 0
    //              TMU_STATUS_OVERFLOW     - TM_FREQ_CTR.OVF = 0
    ////////////////////////////////////////////////////////////////////////////////
    auto getTMUStatus = [=](Core::Register &reg) -> TMU_STATUS {
        TMU_STATUS tmuStatus = TMU_STATUS_IDLE;
        uint32_t data = reg.read(TM_FREQ_CSR);
        uint32_t nEn = data & TM_FREQ_CSR_EN;
        uint32_t nBusy = data & TM_FREQ_CSR_BSY;

        if (nEn && nBusy)  {
            tmuStatus = TMU_STATUS_BUSY;
        }

        return tmuStatus;
    };

    utl_IPinMLIter pinItr;
    value = propMgr->GetSimulation() ? false : true;
    utl_IRWBoolM1DIter viter(value, pinItr);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    const double timeOutValue = pr.PrTmuTimeout->GetCache();
    std::map<int, bool> segTmuBsyMap; // <Uid, segmentBsy>
    struct timeval timeValue;
    double savedTime = 0.0;
    double fElapsed = 0.0;

    if (gettimeofday(&timeValue, NULL) == 0)
        savedTime = (double) timeValue.tv_sec + ((double) timeValue.tv_usec * 1e-6);

    while (value.AnyEqual(true) && fElapsed < timeOutValue) {
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            if (!(*viter)) continue;

            int instance = pinItr->GetInstance();
            const Core::ResourceItem &rsrcItem = pinItr->GetTesterBusResourceItem();
            TMU_MEASURE_TYPE measureType = (TMU_MEASURE_TYPE) pr.PrTmuMeasureType->GetCache(instance);

            switch (measureType)
            {
                // Handle TSU
                case TMU_MEASURE_PULSE_WIDTH:
                case TMU_MEASURE_DUTY_CYCLE:
                case TMU_MEASURE_DIGITIZED:
                case TMU_MEASURE_FREQUENCY:
                case TMU_MEASURE_PERIOD:
                case TMU_MEASURE_RISE_TIME:
                case TMU_MEASURE_FALL_TIME:
                    reg.setResource(rsrcItem);
                    *viter = getTSUStatus(reg) == TMU_STATUS_BUSY;
                break;

                case TMU_MEASURE_DELAY:
                {
                    reg.setResource(rsrcItem);
                    bool timeout1 = getTSUStatus(reg) == TMU_STATUS_BUSY;

                    int pgid = pr.PrTmuMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, pinItr->GetSite());

                    instance = srec.GetInstance();
                    reg.setResource(srec.GetTesterBusResourceItem());

                    bool timeout2 = getTSUStatus(reg) == TMU_STATUS_BUSY;
                    *viter = timeout1 | timeout2;
                }
                break;

                // Handle TMU
                case TMU_MEASURE_FREQUENCY_COUNTER:
                {
                    const int uid = rsrcItem.getRegisterBus().getUid();
                    auto it = segTmuBsyMap.find(uid);
                    if (it == segTmuBsyMap.end()) {
                        reg.setResource(rsrcItem);
                        *viter = getTMUStatus(reg) == TMU_STATUS_BUSY;
                        segTmuBsyMap[uid] = *viter;
                    }
                    else{
                        *viter = it->second;
                    }
                }
                break;
            }
        }
        segTmuBsyMap.clear();

        if (gettimeofday(&timeValue, NULL) == 0)
            fElapsed = (double) timeValue.tv_sec + ((double) timeValue.tv_usec * 1e-6) - savedTime;
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_TRIGGER_DELAY_SETUP
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_TRIGGER_DELAY_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    Profiler p ("VI100_TMU_PR_TRIGGER_DELAY_SETUP::Validate");
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_TRIGGER_DELAY_SETUP)"))
        return false;

    switch (st.Task)
    {
        case UTL_TMU_TIME_DELAY_TASK:
            return propMgr->ValidateProperty(TMU_PR_TRIGGER_TIME_DELAY, pins, st.TimeDelay);
        break;

        case UTL_TMU_EVENT_DELAY_TASK:
            return propMgr->ValidateProperty(TMU_PR_TRIGGER_EVENT_DELAY, pins, st.EventDelay);
        break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (VI100_TMU_PR_TRIGGER_DELAY_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        break;
    }
    return true;
}

void VI100_TMU_PR_TRIGGER_DELAY_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Profiler p ("VI100_TMU_PR_TRIGGER_DELAY_SETUP::Write");
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;
    utl_IPinMLIter pinItr;
    switch (st.Task)
    {
        case UTL_TMU_TIME_DELAY_TASK:
        {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            utl_IRFloatM1DIter time_iter (st.TimeDelay, pinItr);
            UsedChannelRecord chUseTracker;
            // last one wins so use RBegin and check IsRedundant to keep last one wins order for writing hw and setting cache.
            for (pinItr = pins.RBegin(); !pinItr.End(); --pinItr)
            {
                const utl_PinSRec &pinSRec = *pinItr;
                int instance(pinSRec.GetInstance());
                Core::ResourceItem const &rsrcItem(pinSRec.GetTesterBusResourceItem());

                if (!chUseTracker.insert(rsrcItem)) continue;

                pr.PrTmuTriggerTimeDelay->SetCache(instance, *time_iter);
                unsigned dlyCnt = std::ceil(*time_iter / TM_GATE_DLY_DLY_LSB);
                reg.setResource(rsrcItem);
                reg.write(TM_GATE_DLY, dlyCnt);
            }
        }
            break;

        case UTL_TMU_EVENT_DELAY_TASK:
        {
            utl_IRUnsignedM1DIter event_iter (st.EventDelay, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            {
                int instance = (*pinItr).GetInstance();
                pr.PrTmuTriggerEventDelay->SetCache(instance, *event_iter);
            }
        }
            break;

        default:
            break;
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_TRIGGER_SETUP
//-------------------------------------------------------------------------------
bool VI100_TMU_PR_TRIGGER_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    Profiler p ("VI100_TMU_PR_TRIGGER_SETUP::Validate");
    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_TRIGGER_SETUP)"))
        return false;

    if (st.Task == UTL_TMU_TRIGGER_TASK)
    {
        if (st.Type == TMU_TRIGGER_ON_PIN ||
            !propMgr->ValidateProperty(TMU_PR_TRIGGER_TYPE, pins, TMUTriggerTypeM1D(pins.GetNumPins(), TMUTriggerTypeM(st.Type)))) {
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "Unsupported TMU Trigger Type (VI100_TMU_PR_TRIGGER_SETUP Validate)",
                        NO_SITES,
                        IntS(st.Type),
                        __FILE__, __LINE__);
            return false;
        }
        if (!propMgr->ValidateProperty(TMU_PR_TRIGGER_EDGE, pins, TMUEdgeTypeM1D(pins.GetNumPins(), TMUEdgeTypeM(st.Edge)))) {
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "Unsupported TMU Trigger Edge (VI100_TMU_PR_TRIGGER_SETUP Validate)",
                        NO_SITES,
                        IntS(st.Edge),
                        __FILE__, __LINE__);
            return false;
        }
    }
    else
    {
        // UTL_TMU_TRIGGER_ON_SYNC_TASK
        if (st.Type != TMU_TRIGGER_ON_SYNCREF) {
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                        "Incorrect trigger type (VI100/VI100_TMU_PR_TRIGGER_SETUP)",
                        NO_SITES, *propMgr->GetCurrentPins(), __FILE__, __LINE__);
            return false;
        }
    }
    return true;
}

void VI100_TMU_PR_TRIGGER_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Profiler p ("VI100_TMU_PR_TRIGGER_SETUP::Write");
    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;

    auto WriteTypeImmediate = [&]() {
        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            int instance = (*piter).GetInstance();
            pr.PrTmuTriggerType->SetCache(instance, TMU_TRIGGER_IMMEDIATE);
            pr.PrTmuTriggerEdge->SetCache(instance, st.Edge);
            pr.PrTmuTriggerSync->SetCache(instance, pr.PrTmuTriggerSync->GetInitValue());
        }
    };

    auto WriteTypeOnSyncRef = [&]() {
        utl_IPinMLIter piter;
        utl_IRIntM1DIter syncLineItr(st.SyncRefLine, piter);
        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            int instance = (*piter).GetInstance();
            pr.PrTmuTriggerType->SetCache(instance, TMU_TRIGGER_ON_SYNCREF);
            pr.PrTmuTriggerSync->SetCache(instance, st.SyncRef);
            pr.PrTmuTriggerSyncLine->SetCache(instance, *syncLineItr);
        }
    };

    switch (st.Type)
    {
        case TMU_TRIGGER_IMMEDIATE:
            WriteTypeImmediate();
            break;

        case TMU_TRIGGER_ON_SYNCREF:
            WriteTypeOnSyncRef();
            break;

        default:
            break;
    }
}

//-------------------------------------------------------------------------------
// VI100_TMU_PR_READ_GATE_TIME
//-------------------------------------------------------------------------------
void VI100_TMU_PR_READ_GATE_TIME::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    Profiler p("VI100_TMU_PR_READ_GATE_TIME::Read");

    if (!CheckNoGanged(pins, "Ganged pin is illegal (VI100/VI100_TMU_PR_READ_GATE_TIME)"))
        return;

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register& reg(hwc.getRegister());
    const Core::Resource& rsrc(pins.GetFilteredTesterBusResource());

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(invalue, piter);

        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);

        reg.setResource(segItr.getFirstResourceItem());
        const double gateTime = (static_cast<unsigned>(reg.read(TM_FREQ_GATE)) * TM_FREQ_GATE_GATE_LSB);  // ReadGateTime

        for (piter = segPins.Begin(); !piter.End(); ++piter) {
            (*viter) = gateTime;
        }
    }
}
