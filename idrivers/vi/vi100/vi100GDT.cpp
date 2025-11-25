/*************************************************************************\
* (c) Copyright 2021-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "vi100GDT.h"
#include "config/phx_vi100/VI100Globals.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "evxa/EVXA.hxx"
#include <string.h>
#include <stdio.h>
#include <dlfcn.h>
#include <cmath> // for nextafter
#include <limits> // for infinity
#include <memory> // for unique_ptr
#include "vi100.h" // for diff. measure support methods on VI100_DRIVER
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/manager/TesterBusIf.h" // for sim mode
#include "XDB/Phoenix/derived/registers/PHX_VI100.h" // for sim support for diff. voltage measurements (DBG_SCRATCH, SAMPLE_CNT_VAL)
#include <bits/stdc++.h>
#include "UTLErrorHandlerSA.hxx"

using namespace UTL;
using namespace LTXC;

extern "C" {
    std::vector<UTL_DSP_WAVEFORM *> VI100GetLoadedWf(const Core::ResourceItem& rsrcItem);
    UTL_DSP_WAVEFORM * VI100GetPreparedWf(const utl_PinSRec& pinSRec);
    unsigned VI100GetConsumedRAM(const Core::ResourceItem& rsrcItem);
    //LoopCounts, SampleRate, Range, SynRef
    std::tuple<unsigned, double, double, StringS, double, double> VI100GetPreparedWfInfo(const utl_PinSRec& pinSRec, unsigned selectedIndex, unsigned selectedCount);
    //for LB_PRESET HVAUTHZD
    unsigned VI100GetAlarmUpdatedVicStat(const Core::ResourceItem& rsrcItem);
    //for differential measurement
    std::vector<std::pair<const Core::ResourceItem*, std::string>> VI100GetRefPinsList(const Core::ResourceItem& measPinRsrcItem);
    std::pair<const Core::ResourceItem*, std::string> VI100GetAppliedRefPin(const Core::ResourceItem& measPinRsrcItem);
    //for general measurement
    bool VI100IsAccumOptimized(const Core::ResourceItem& measPinRsrcItem);
    // Core::Resource VI100GetTriggeredFwRsrcs(const utl_PinSRec &ps);
}


namespace
{
    //---------------------------------------------------------------------------------------
    // Calculate and display elapsed time
    //---------------------------------------------------------------------------------------
    struct TimeIntervalUs {
        TimeIntervalUs(const char *pszV, bool enable = true) 
            : enable(enable)
            , strV(pszV)
            , begin (std::chrono::steady_clock::now())
        {
            if (!enable) return;
            printf("%s {begin...\n", pszV);
        }

        ~TimeIntervalUs() {
            if (!enable) return;
            std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
            std::cout << strV << " end} : " << std::chrono::duration_cast<std::chrono::microseconds> (end - begin).count() << "us" << std::endl;
        }

        const bool enable;
        const std::string strV;
        const std::chrono::steady_clock::time_point begin;
    };

    typedef boost::optional<double> MEASURE_VALUE;
    const MEASURE_VALUE NO_MEASUREMENT(boost::none);

    typedef std::map<int, MEASURE_VALUE> SiteToValue;
    const SiteToValue emptySiteToValueMap;

    enum VI100_VI_GDT_PR
    {
        VI100_VI_GDT_PR_SEQUENCE_NAME = VI_GDT_PR_NUMBER + 1,
        VI100_VI_GDT_PR_SEQUENCE_NUM_WAVELETS,

        // force
        VI100_VI_GDT_PR_FORCE_TYPE_CURRENT,

        //power
        VI100_VI_GDT_PR_BOARD_POWER_CONSUMPTION,
        VI100_VI_GDT_PR_POWER_QUADRANT_A,
        VI100_VI_GDT_PR_POWER_QUADRANT_B,
        VI100_VI_GDT_PR_POWER_QUADRANT_A_PERCENT,
        VI100_VI_GDT_PR_POWER_QUADRANT_B_PERCENT,

        // waveforms
        VI100_VI_GDT_PR_WAVEFORM_MEM_CONSUMED,
        VI100_VI_GDT_PR_WAVEFORM_RANGE,
        VI100_VI_GDT_PR_WAVEFORM_WAVEFORMTYPE,
        VI100_VI_GDT_PR_WAVEFORM_STARTLEVEL,
        VI100_VI_GDT_PR_WAVEFORM_STOPLEVEL,
        VI100_VI_GDT_PR_WAVEFORM_FORCETYPE,
        VI100_VI_GDT_PR_WAVEFORM_SAMPLES,
        VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFNAME,
        VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFRANGE,
        VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFRATE,
        VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFLOOP,
        VI100_VI_GDT_PR_WAVEFORM_PREPARED_WF_TRIGGER_CNT,
        VI100_VI_GDT_PR_WAVEFORM_PREPARED_REMAINING_WF_LOOP,
        VI100_VI_GDT_PR_WAVEFORM_PREPARED_REMAINING_WF_TRIGGER_CNT,
        VI100_VI_GDT_PR_WAVEFORM_DEFINED_NUMBERS,
        VI100_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX,
        VI100_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT,
        VI100_VI_GDT_PR_WAVEFORM_PREPARED_MINLEVEL,
        VI100_VI_GDT_PR_WAVEFORM_PREPARED_MAXLEVEL,
        VI100_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE,
        VI100_VI_GDT_PR_SINE_WAVEFORM_OFFSET,
        VI100_VI_GDT_PR_SINE_WAVEFORM_PHASE,
        VI100_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY,

        // triggers
        VI100_VI_GDT_PR_TRIGGER_PREPARED_SYNCREF,

        //Alarms
        VI100_VI_GDT_PR_ALARM_CHANNEL_POWER_OR_THERMAL_FAULT,
        //    alarm masks
        VI100_VI_GDT_PR_ALARM_MASK_CLAMPMAX    ,
        VI100_VI_GDT_PR_ALARM_MASK_CLAMPMIN    ,
        VI100_VI_GDT_PR_ALARM_MASK_OVERCURRENT ,
        VI100_VI_GDT_PR_ALARM_MASK_KELVIN_HI   ,
        VI100_VI_GDT_PR_ALARM_MASK_KELVIN_LO   ,
        VI100_VI_GDT_PR_ALARM_MASK_MEAS_OVF    ,
        VI100_VI_GDT_PR_ALARM_MASK_MEAS_UNF    ,
        VI100_VI_GDT_PR_ALARM_MASK_SRC_TRIGGER ,
        VI100_VI_GDT_PR_ALARM_MASK_MEAS_TRIGGER,
        VI100_VI_GDT_PR_ALARM_MASK_TEMPERATURE ,
        //    alarm detected 
        VI100_VI_GDT_PR_ALARM_DETECTED_CLAMPMAX    ,
        VI100_VI_GDT_PR_ALARM_DETECTED_CLAMPMIN    ,
        VI100_VI_GDT_PR_ALARM_DETECTED_OVERCURRENT ,
        VI100_VI_GDT_PR_ALARM_DETECTED_KELVIN_HI   ,
        VI100_VI_GDT_PR_ALARM_DETECTED_KELVIN_LO   ,
        VI100_VI_GDT_PR_ALARM_DETECTED_GATE        ,    
        VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_OVF    ,
        VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_UNF    ,
        VI100_VI_GDT_PR_ALARM_DETECTED_SRC_TRIGGER ,
        VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_TRIGGER,
        VI100_VI_GDT_PR_ALARM_DETECTED_TEMPERATURE ,
        //    alarm condition
        VI100_VI_GDT_PR_ALARM_CONDITION_CLAMPMAX    ,
        VI100_VI_GDT_PR_ALARM_CONDITION_CLAMPMIN    ,
        VI100_VI_GDT_PR_ALARM_CONDITION_GATE        ,    
        VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_OVF    ,
        VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_UNF    ,
        VI100_VI_GDT_PR_ALARM_CONDITION_SRC_TRIGGER ,
        VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_TRIGGER,
        VI100_VI_GDT_PR_ALARM_CONDITION_TEMPERATURE ,
        //     HVAUTHZD and LB_PRESENT
        // <name>LB_Presence_Status</name>
        // <name>HV_Authorized_Status</name>
        VI100_VI_GDT_PR_ALARM_STATUS_LB_PRESENT,
        VI100_VI_GDT_PR_ALARM_STATUS_HVAUTHZD,

        //    Kelvin test
    //    TestKelvin
    // 446:			<name>Kelvin_Iforce      </name>
    // 451:			<name>Kelvin_Rload       </name>
    // 456:			<name>Kelvin_Settling    </name>
    // 476:			<name>Kelvin_MV_HighLow  </name>
    // 466:			<name>Kelvin_MV_High     </name>
    // 461:			<name>Kelvin_HS_result   </name>
    // 471:			<name>Kelvin_LS_result   </name>
        VI100_VI_GDT_PR_ALARM_KELVIN_IVAL      ,
        VI100_VI_GDT_PR_ALARM_KELVIN_RVAL      ,
        VI100_VI_GDT_PR_ALARM_KELVIN_TVAL      ,
        VI100_VI_GDT_PR_ALARM_KELVIN_M1VAL     ,
        VI100_VI_GDT_PR_ALARM_KELVIN_M2VAL     ,
        VI100_VI_GDT_PR_ALARM_KELVIN_HS_STATUS ,
        VI100_VI_GDT_PR_ALARM_KELVIN_LS_STATUS ,
        VI100_VI_GDT_PR_ALARM_KELVIN_PATH      ,

        // measure
        VI100_VI_GDT_PR_MEASURE_POWER,
        VI_GDT_PR_MEASURE_SAMPLES_TO_AVERAGE,
        VI100_VI_GDT_PR_DIFF_MEAS_OTHER_CHAN,
        VI100_VI_GDT_PR_ACTIVE_REF_CHANNEL,
        VI100_VI_GDT_PR_VDIFF_MEAS,
        VI100_VI_GDT_PR_VDIFF_RANGE,
        
        VI100_VI_GDT_PR_MEASURE_INVALID,
        VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT,

        //  cal bus status
        VI100_VI_GDT_PR_LED_CALBUS_CONNECTION,

        // stale status for dirty caches
        VI100_VI_GDT_PR_LED_STALE_RAIL_MAX,
        VI100_VI_GDT_PR_LED_STALE_VFORCE,
        VI100_VI_GDT_PR_LED_STALE_VCLAMP_HI
    };

    enum VI100_VI_GDT_OP
    {
        VI100_VI_GDT_OP_WAVEFORM_PLOT = VI_GDT_OP_NUMBER + 1,
        VI100_VI_GDT_OP_PLOT_COMPLIANCE_CURVE,
        VI100_VI_GDT_OP_CLEAR_READ_ALARMS,
        VI100_VI_GDT_EXEC_KELVIN_TEST,
        VI_GDT_OP_MEASURE_PLOT_SAMPLES,
        VI100_VI_GDT_OP_PLOT_ADC_DATA,
        VI100_VI_GDT_OP_COLLECT_LOADED_WAVEFORM,
        VI_GDT_OP_COLLECT_REF_PINS,
    };

    enum VI100_VI_GDT_GRAPHIC_TAGS
    {
        VI100_VI_GDT_GTAG_QUADRANT_A_1_WATTS = 0,
        VI100_VI_GDT_GTAG_QUADRANT_A_2_WATTS,
        VI100_VI_GDT_GTAG_QUADRANT_A_3_WATTS,
        VI100_VI_GDT_GTAG_QUADRANT_A_4_WATTS,
        VI100_VI_GDT_GTAG_QUADRANT_A_1_PERCENT,
        VI100_VI_GDT_GTAG_QUADRANT_A_2_PERCENT,
        VI100_VI_GDT_GTAG_QUADRANT_A_3_PERCENT,
        VI100_VI_GDT_GTAG_QUADRANT_A_4_PERCENT,
        VI100_VI_GDT_GTAG_QUADRANT_B_1_WATTS,
        VI100_VI_GDT_GTAG_QUADRANT_B_2_WATTS,
        VI100_VI_GDT_GTAG_QUADRANT_B_3_WATTS,
        VI100_VI_GDT_GTAG_QUADRANT_B_4_WATTS,
        VI100_VI_GDT_GTAG_QUADRANT_B_1_PERCENT,
        VI100_VI_GDT_GTAG_QUADRANT_B_2_PERCENT,
        VI100_VI_GDT_GTAG_QUADRANT_B_3_PERCENT,
        VI100_VI_GDT_GTAG_QUADRANT_B_4_PERCENT,
        VI100_VI_GDT_NUM_GTAGS
    };

    constexpr auto       NOT_AVAILABLE("N/A");
    constexpr auto           READ_ONLY(false);
    constexpr auto           WRITEABLE(true);
    constexpr auto               VOLTS("V");
    constexpr auto             VOLTAGE("Voltage");
    constexpr auto             AMPERES("A");
    constexpr auto             CURRENT("Current");
    constexpr auto             SECONDS("s");
    constexpr auto        MILLISECONDS("ms");
    constexpr auto               WATTS("W");
    constexpr auto              FARADS("F");
    constexpr auto INVALID_REF_PIN_STR("Invalid Ref. Pin");
    constexpr auto        AVERAGE_MODE("Average");
    constexpr auto        SAMPLES_MODE("Sample");
    constexpr auto              QUAD_A('A');
    constexpr auto              QUAD_B('B');
    constexpr auto             PERCENT("%");

    constexpr auto VI100_DISCONNECTED(VI_MODE_VM + 1);

    
    enum RAILS_MODE
    {
        AUTO_RAILS_ENABLED = 3,
        RAILS_NA
    };

    UTL_GDT_PROPERTY* prGDT_MeasureResultVoltage(nullptr);
    // priority 2
    UTL_GDT_PROPERTY* prGDT_MeasureResultCurrent(nullptr);

    UTL_GDT_PROPERTY* prGDT_SimulatedValue(nullptr);

    template <class T>
    class PinToTypeMap
    {
    public:
        PinToTypeMap(const T& initialValue) : _map(), _initialValue(initialValue) {}

        T &operator [](PinM pin)
        {
            const int pgid(UTL_GetInternalPinML(pin).GetPgid());
            auto itr = _map.find(pgid);
            if (itr != _map.end()) return itr->second;

            return _map.insert(itr, std::pair<int, T>(pgid, _initialValue))->second;
        }
    private:
        PinToTypeMap& operator=(const PinToTypeMap &) = delete;
        PinToTypeMap (const PinToTypeMap &) = delete; 
        std::map<int, T> _map;
        T _initialValue;
    };

    const IntM defaultMeasureMode(VI_MEASURE_AVERAGE);
    const VIMeasureTypeM defaultMeasureType(VI_MEASURE_V);
    const FloatM invalidFloatM(UTL_VOID_VALUE), zeroFloatM(0);
    const int INITIAL_PIN_NUM(-1);
    PinToTypeMap<IntM>           measureModeMap(defaultMeasureMode);
    PinToTypeMap<VIMeasureTypeM> measureTypeMap(defaultMeasureType);
    PinToTypeMap<FloatM>         simValueMap(invalidFloatM);
    PinToTypeMap<FloatM>         invalidValueMap(invalidFloatM);
    PinToTypeMap<SiteToValue>    lastVoltageReading(emptySiteToValueMap);
    PinToTypeMap<SiteToValue>    lastCurrentReading(emptySiteToValueMap);
    PinToTypeMap<SiteToValue>    lastDiffVoltageReading(emptySiteToValueMap);
    PinToTypeMap<int>            pinToPinNumMap(INITIAL_PIN_NUM);
    
    const double initialFloatV(std::numeric_limits<float>::max() - 177);
    const int initialIntV(std::numeric_limits<int>::max() - 177);    
    TM_RESULT initialTMResult(static_cast<TM_RESULT>(-1));

    template <class T>
    struct Val_TimeStamp {
        T value;
        FloatM timeStamp;
    };

    struct KelvinTestCells {
        KelvinTestCells() 
            : IVal ({initialFloatV, 0})
            , rVal ({initialFloatV, 0})
            , tVal ({initialFloatV, 0})
            , M1Val(initialFloatV)
            , M2Val(initialFloatV)
            , HSStatus(initialTMResult)
            , LSStatus(initialTMResult)
            , PathVal({initialIntV, 0})
        {   }
            
        PinToTypeMap<Val_TimeStamp<FloatM>> IVal ;
        PinToTypeMap<Val_TimeStamp<FloatM>> rVal ;
        PinToTypeMap<Val_TimeStamp<FloatS>> tVal ;
        PinToTypeMap<FloatM> M1Val; 
        PinToTypeMap<FloatM> M2Val;
        PinToTypeMap<TMResultM> HSStatus;
        PinToTypeMap<TMResultM> LSStatus;
        PinToTypeMap<Val_TimeStamp<IntS>> PathVal;
    } kelvinTestCells;

    std::string getMyDirectory(void)
    {
        Dl_info dl_info;
        dladdr((void *)getMyDirectory, &dl_info);

        std::string directoryName(dl_info.dli_fname);
        size_t positionOfLastSlash = directoryName.rfind("/");
        directoryName.erase(positionOfLastSlash);

        return directoryName;
    }

    void launchVoltMeter(const std::string &registerName)
    {
        const std::string script("vi100_sniffer.py");
        const std::string directoryName(getMyDirectory());
        const std::string command(directoryName + "/" + script + " " + registerName + "&");
        system(command.c_str());
    }

    EVD_GDTGraphicTag *quadrantA1WattsGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantA2WattsGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantA3WattsGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantA4WattsGraphicTag(nullptr);

    EVD_GDTGraphicTag *quadrantA1PercentGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantA2PercentGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantA3PercentGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantA4PercentGraphicTag(nullptr);

    EVD_GDTGraphicTag *quadrantB1WattsGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantB2WattsGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantB3WattsGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantB4WattsGraphicTag(nullptr);

    EVD_GDTGraphicTag *quadrantB1PercentGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantB2PercentGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantB3PercentGraphicTag(nullptr);
    EVD_GDTGraphicTag *quadrantB4PercentGraphicTag(nullptr);
    struct GTagPair
    {
        GTagPair(EVD_GDTGraphicTag *tag1, EVD_GDTGraphicTag *tag2) : Tag1(tag1), Tag2(tag2)
        {

        }
        EVD_GDTGraphicTag *Tag1;
        EVD_GDTGraphicTag *Tag2;
    };
    typedef std::vector<GTagPair> GraphicTagPairVector;
    GraphicTagPairVector graphicTagsA{};
    GraphicTagPairVector graphicTagsB{};

    enum QUADRANT
    {
        QUADRANT_ONE = 0,
        QUADRANT_TWO = 1,
        QUADRANT_THREE = 2,
        QUADRANT_FOUR = 3
    };

    constexpr QUADRANT getQuadrant(const double voltage, const double current)
    {
        return
            voltage >= 0 && current >= 0 ?   QUADRANT_ONE:
            voltage  < 0 && current >= 0 ?   QUADRANT_TWO:
            voltage  < 0 && current < 0  ? QUADRANT_THREE:
                                            QUADRANT_FOUR;
    }

    void setQuadrant(const char whichVec, const QUADRANT quadrantToMakeVisible)
    {
        GraphicTagPairVector &vec((whichVec == QUAD_A) ? graphicTagsA : graphicTagsB);

        for (unsigned currentIndex(0); currentIndex < vec.size(); ++currentIndex)
        {
            if (currentIndex == quadrantToMakeVisible)
            {
                vec[currentIndex].Tag1->set_visible(0);
                vec[currentIndex].Tag2->set_visible(0);
            } else
            {
                vec[currentIndex].Tag1->set_visible(1);
                vec[currentIndex].Tag2->set_visible(1);
            }
        }
    }

    constexpr uint DEFAULT_PRECISION(3);
    const StringS stringFromFloat(const double floatVal, const int precision = DEFAULT_PRECISION, const char *units = VOLTS)
    {
        static std::stringstream strm;
        strm.str(""); // clear contents
#if 0
        strm.precision(precision); // e.g., precision of 3 -> 2.45V
#else
        strm.precision(10); // enforce at most 10 digits on floating point display
#endif
        strm << floatVal << units;
        return StringS(strm.str().c_str());
    }
    const StringS stringFrequency(const double val) {
        if (val >= 1.0e6) {
            return stringFromFloat(val * 1.0e-6, 9, "MHz");
        }
        else if (val >= 1.0e3) {
            return stringFromFloat(val * 1.0e-3, 6, "KHz");
        }

        return stringFromFloat(val, 6, "Hz");
    }

    bool isSim(false);

    PinML latestActivePins, previousActivePins;
    SITE  latestActiveSite;

    class RefPinsInfo {
    private:
        static RefPinsInfo& _GetInstance() {
            static RefPinsInfo instance;
            return instance;
        }

    public:
        RefPinsInfo(const RefPinsInfo&) = delete;
        RefPinsInfo& operator = (const RefPinsInfo&) = delete;

        static const RefPinsInfo& GetInstance() { return _GetInstance(); }
        static RefPinsInfo& GetInstanceNC() { return _GetInstance(); }

        using Lst = std::vector<std::pair<const Core::ResourceItem*, std::string>>;

        //most general usage:
        PinM GetRefPin(const PinM& measPin, const SITE site, bool &bSyncOut, const Core::ResourceItem** ppSelectedRefPinRsrcItemOut = nullptr) const{
            static PinM invalidPinM;
            bSyncOut = false;
            if (ppSelectedRefPinRsrcItemOut) *ppSelectedRefPinRsrcItemOut = nullptr;

            const utl_PinSRec& measPinSRec = UTL_GetPinRecFromPinM(measPin, site);
            const Core::ResourceItem& measPinRsrcItem = measPinSRec.GetTesterBusResourceItem();
            const std::string& selectedRefPinName = GetSelectedRefPinName(measPinRsrcItem);
            if (selectedRefPinName.empty()) {
                bSyncOut = false;
                return invalidPinM;
            }

            const Core::ResourceItem *pSelectedRefPinRsrcItem = RefPinsInfo::GetInstance().GetRefPinRsrcItem(selectedRefPinName);
            if (!pSelectedRefPinRsrcItem) {
                bSyncOut = false;
                return invalidPinM;
            }

            if (!RefPinsInfo::GetInstance().IsSyncWithInternalState(measPinRsrcItem)) {
                bSyncOut = false;
                return invalidPinM;
            }

            const PinM& refPin = GetPinMFromRsrcItem(*pSelectedRefPinRsrcItem);
            if (ppSelectedRefPinRsrcItemOut)
                *ppSelectedRefPinRsrcItemOut = pSelectedRefPinRsrcItem;
            bSyncOut = true;

            return refPin;
        }

        static void DisplayLst(const Lst& lst, const char *pszTitle) {
            printf("Dipslay RefPinsList: %s\n", pszTitle);
            for (auto &v: lst) {
                if (v.first)
                    std::cout << *v.first << ", " << v.second << std::endl;
                else
                    std::cout << "null RsrcItem" << ", " << v.second << std::endl;
            }
        }

        static void DisplayLst(const std::pair<const Core::ResourceItem*, std::string>& v, const char *pszTitle) {
            printf("Dipslay RefPinsList: %s\n", pszTitle);
            if (v.first)
                std::cout << *v.first << ", " << v.second << std::endl;
            else
                std::cout << "null RsrcItem" << ", " << v.second << std::endl;
        }

        const std::string& GetSelectedRefPinName(const Core::ResourceItem& measPinRsrcItem) const { 
            static const std::string emptyName;
            auto iteV = mapSelectedRefPinName.find(measPinRsrcItem.getRsrcNum());
            if (iteV == mapSelectedRefPinName.end()) 
                return emptyName;
            else
                return iteV->second;
        }

        std::string& GetSelectedRefPinName(const Core::ResourceItem& measPinRsrcItem) { 
            static const std::string emptyName;
            return mapSelectedRefPinName[measPinRsrcItem.getRsrcNum()];
        }

        static PinM GetPinMFromRsrcItem(const Core::ResourceItem &rsrcItem)
        {
            const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(rsrcItem));
            const int pgid(pinSRec.GetPgid());
            PinM pinM(UTL_GetPinMFromPgid(pgid));

            return pinM;
        }

        void UpdateRefPinsInfoFromDriver(const Core::ResourceItem& measPinRsrcItem) {
            lstRefPinsInfo = GetRefPinsInfoFromDriver(measPinRsrcItem);
        }

        static Lst GetRefPinsInfoFromDriver(const Core::ResourceItem& measPinRsrcItem) {
            return VI100GetRefPinsList(measPinRsrcItem);
        }

        const Lst& GetRefPinsInfo() const {
            return lstRefPinsInfo;
        }
        
        bool IsSyncWithInternalState(const Lst& outLst) const {
            if (outLst.size() != lstRefPinsInfo.size()) 
                return false;
            for (unsigned i = 0; i < lstRefPinsInfo.size(); ++i)
                if (lstRefPinsInfo[i] != outLst[i])
                    return false;
            return true;
        }

        bool IsSyncWithInternalState(const Core::ResourceItem &measPinRsrcItem) const {
            const auto& outLst = GetRefPinsInfoFromDriver(measPinRsrcItem);
            return IsSyncWithInternalState(outLst);
        }

        const Core::ResourceItem* GetRefPinRsrcItem(const std::string& strName) const {
            const Core::ResourceItem *pRefPinRsrcItem = nullptr;
            for (auto& info: lstRefPinsInfo) {
                if (strName == info.second) {
                    pRefPinRsrcItem = info.first;
                }
            }
            return pRefPinRsrcItem;
        }

        void Reset() {
            mapSelectedRefPinName.clear();
        }

        
    
    private:
        RefPinsInfo() = default;
        ~RefPinsInfo() = default;
        
        Lst lstRefPinsInfo; //used in the GDT

        std::map<int, std::string> mapSelectedRefPinName;

    };

    const StringS getFloatUnisonStr(const double &val, const char *unit);

    // try to convert user passed-in string to a double
    // if the conversion fails, we will assume it was "UTL_VOID", so we will return UTL_VOID_VALUE
    const double getSimVal(const StringS &simStr)
    {
        double returnVal(0);
        const std::string simStdStr(simStr);
        try
        {
            returnVal = std::stod(simStdStr);
        } catch (const std::logic_error &error)
        {
            returnVal = UTL_VOID_VALUE;
        };

        return returnVal;
    }

    class MTReadAlarms: public Cosmos::FutureData {
    protected:
        PinML pins;
        IntM1D alarmResult;

        ~MTReadAlarms() {

        }

    public:
        MTReadAlarms(PinML const &pins)
            : pins(pins)
            , alarmResult(pins.GetNumPins(), UTL_VOID)
        {   }

        void UserCode() override { 
            alarmResult = VI.ReadAlarms(pins, VI_ALARM_NONE);
        }

        const IntM1D& GetResult() const {
            return alarmResult;
        }

        void CheckForErrors()
        {
            if (hasException()) {
                if (getBaseException() != NULL)
                    UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
                else if (!getStdExceptionString().empty())
                    UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
                else 
                    UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in MTReadAlarms");
            }
        }
    };

    class GDTTimeoutRestore
    {
    public:
        GDTTimeoutRestore(const PinM &pin, const SITE site, const bool &isdiff, const bool &isoptimized)
        {
            const auto sampleCount(VI.GetMeasureSamples(pin)[site]);
            const auto avgCount(VI.GetSamplesAverageCount(pin)[site]);
            const auto delay(VI.GetMeasureDelay(pin)[site]);
            const auto new_acqtime = isdiff ?
                                LTXC::VI100_SUP_LIB::GetAcqTime(sampleCount, avgCount, delay, 125, isoptimized, false) :
                                LTXC::VI100_SUP_LIB::GetAcqTime(sampleCount, avgCount, delay, isoptimized, false);
            old_acqtime = VI.GetTimeout();
            if (new_acqtime > old_acqtime)
                VI.SetTimeout(new_acqtime);
        }

        GDTTimeoutRestore(const double &new_acqtime)
        {
            old_acqtime = VI.GetTimeout();
            if (new_acqtime > old_acqtime)
                VI.SetTimeout(new_acqtime);
        }

        ~GDTTimeoutRestore()
        {
            VI.SetTimeout(old_acqtime);
        }
    
    private:
        double old_acqtime;
    };
}

class VI100_GDT_Helper
{
public:
    VI100_GDT_Helper(VI100_GDT_Instrument &vi100GdtInstr) : _vi100GdtInstr(vi100GdtInstr) {}
    ~VI100_GDT_Helper() {};

    static VI100_GDT_Helper &instance(VI100_GDT_Instrument &vi100GdtInstr)
    {
        static std::unique_ptr<VI100_GDT_Helper> _instance(std::unique_ptr<VI100_GDT_Helper>(new VI100_GDT_Helper(vi100GdtInstr)));
        return *(_instance.get());
    }

    void updateMeasurements(const PinM &pin, const SITE site, const MEASURE_VALUE voltageMeasurement, const MEASURE_VALUE currentMeasurement = NO_MEASUREMENT, const MEASURE_VALUE vDiffMeasurement = NO_MEASUREMENT)
    {
        const int pinIndex(pinToPinNumMap[pin]);

        if (voltageMeasurement == NO_MEASUREMENT)
        {
            _vi100GdtInstr.SetPropertyValueStringS(VI_GDT_PR_MEASURE_VALUE, pinIndex, site, NOT_AVAILABLE);
            lastVoltageReading[pin][site].reset();
        } else
        {
            const double &voltage(*voltageMeasurement);
            const StringS voltageStr(stringFromFloat(voltage, 3, VOLTS));

            _vi100GdtInstr.SetPropertyValueStringS(VI_GDT_PR_MEASURE_VALUE, pinIndex, site, voltageStr);
            lastVoltageReading[pin][site] = voltage;
        }
        
        if (currentMeasurement == NO_MEASUREMENT)
        {
            _vi100GdtInstr.SetPropertyValueStringS(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT, pinIndex, site, NOT_AVAILABLE);
            lastCurrentReading[pin][site].reset();
        } else
        {
            const double &current(*currentMeasurement);
            const StringS currentStr(stringFromFloat(current, 3, AMPERES));

            _vi100GdtInstr.SetPropertyValueStringS(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT, pinIndex, site, currentStr);
            lastCurrentReading[pin][site] = current;
        }

        if (vDiffMeasurement == NO_MEASUREMENT)
        {
            _vi100GdtInstr.SetPropertyValueStringS(VI100_VI_GDT_PR_VDIFF_MEAS, pinIndex, site, NOT_AVAILABLE);
            lastDiffVoltageReading[pin][site].reset();
        } else
        {
            const double &diffVoltage(*vDiffMeasurement);
            const StringS diffVoltageStr(stringFromFloat(diffVoltage, 3, VOLTS));

            _vi100GdtInstr.SetPropertyValueStringS(VI100_VI_GDT_PR_VDIFF_MEAS, pinIndex, site, diffVoltageStr);
            lastDiffVoltageReading[pin][site] = diffVoltage;
        }
    }
private:
    VI100_GDT_Helper& operator=(const VI100_GDT_Helper &) = delete;
    VI100_GDT_Helper(const VI100_GDT_Helper &) = delete;

    VI100_GDT_Instrument &_vi100GdtInstr;
};

////////////////////////////////////////////////////////////////////////////////
//
VI100_GDT_Instrument::VI100_GDT_Instrument(UTL_PROPERTY_MANAGER const &viPropMgr, int hwType) :
                     UTL_GDT_INSTRUMENT(VI_GDT_NAME, hwType),
                     viPropMgr(viPropMgr),
                     _helper(VI100_GDT_Helper::instance(*this))
{
    isSim = Core::TesterBusIf().isSimMode();
    _hwType = hwType;
}

VI100_GDT_Instrument::~VI100_GDT_Instrument()
{
}

////////////////////////////////////////////////////////////////////////////////
//
int VI100_GDT_Instrument::Initialize()
{
    // alarms - all priority 4
    //    masks
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMAX    , new UTL_GDT_PROPERTY("ClampMaxAlarmMasked"       , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMIN    , new UTL_GDT_PROPERTY("ClampMinAlarmMasked"       , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_OVERCURRENT , new UTL_GDT_PROPERTY("OverCurrentAlarmMasked"    , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_HI   , new UTL_GDT_PROPERTY("KelvinHighAlarmMasked"     , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_LO   , new UTL_GDT_PROPERTY("KelvinLowAlarmMasked"      , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_MEAS_OVF    , new UTL_GDT_PROPERTY("MeasureOvfAlarmMasked"     , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_MEAS_UNF    , new UTL_GDT_PROPERTY("MeasureUnfAlarmMasked"     , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_SRC_TRIGGER , new UTL_GDT_PROPERTY("SourceTriggerAlarmMasked"  , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_MEAS_TRIGGER, new UTL_GDT_PROPERTY("MeasureTriggerAlarmMasked" , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_MASK_TEMPERATURE , new UTL_GDT_PROPERTY("TemperatureAlarmMasked"    , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , WRITEABLE , nullptr));
    //    detected led
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_CLAMPMAX    , new UTL_GDT_PROPERTY("ClampMaxDetected"            , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_CLAMPMIN    , new UTL_GDT_PROPERTY("ClampMinDetected"            , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_OVERCURRENT , new UTL_GDT_PROPERTY("OverCurrentDetected"         , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_KELVIN_HI   , new UTL_GDT_PROPERTY("KelvinHighDetected"          , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_KELVIN_LO   , new UTL_GDT_PROPERTY("KelvinLowDetected"           , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_GATE        , new UTL_GDT_PROPERTY("GateAlarmDetected"           , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_OVF    , new UTL_GDT_PROPERTY("MeasureOvfDetected"          , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_UNF    , new UTL_GDT_PROPERTY("MeasureUnfDetected"          , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_SRC_TRIGGER , new UTL_GDT_PROPERTY("SourceTriggerAlarmDetected"  , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_TRIGGER, new UTL_GDT_PROPERTY("MeasureTriggerAlarmDetected" , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_DETECTED_TEMPERATURE , new UTL_GDT_PROPERTY("TempAlarmDetected"           , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    //    conditions
    RegisterProperty(VI100_VI_GDT_PR_ALARM_CONDITION_CLAMPMAX     , new UTL_GDT_PROPERTY("Clamp_Max_Condition"        , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_CONDITION_CLAMPMIN     , new UTL_GDT_PROPERTY("Clamp_Min_Condition"        , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_CONDITION_GATE         , new UTL_GDT_PROPERTY("Gate_Condition"             , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_OVF     , new UTL_GDT_PROPERTY("Measure_Overflow_Condition" , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_UNF     , new UTL_GDT_PROPERTY("Measure_Underflow_Condition", GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_CONDITION_SRC_TRIGGER  , new UTL_GDT_PROPERTY("Trigger_Source_Condition"   , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_TRIGGER , new UTL_GDT_PROPERTY("Trigger_Measure_Condition"  , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_CONDITION_TEMPERATURE  , new UTL_GDT_PROPERTY("Temperature_Condition"      , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    //     status
        // <name>LB_Presence_Status</name>
        // <name>HV_Authorized_Status</name>
        // VI100_VI_GDT_PR_ALARM_STATUS_LB_PRESENT,
        // VI100_VI_GDT_PR_ALARM_STATUS_HVAUTHZD,
    RegisterProperty(VI100_VI_GDT_PR_ALARM_STATUS_LB_PRESENT, new UTL_GDT_PROPERTY("LB_Presence_Status"  , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_STATUS_HVAUTHZD  , new UTL_GDT_PROPERTY("HV_Authorized_Status", GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY , nullptr));
    //    TestKelvin
    RegisterProperty(VI100_VI_GDT_PR_ALARM_KELVIN_IVAL     , new UTL_GDT_PROPERTY("Kelvin_Iforce"     , GDT_PROPERTY_TYPE_STRING , AMPERES , WRITEABLE, nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_KELVIN_RVAL     , new UTL_GDT_PROPERTY("Kelvin_Rload"      , GDT_PROPERTY_TYPE_STRING , "Ohm"   , WRITEABLE, nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_KELVIN_TVAL     , new UTL_GDT_PROPERTY("Kelvin_Settling"   , GDT_PROPERTY_TYPE_STRING , SECONDS , WRITEABLE, nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_KELVIN_M1VAL    , new UTL_GDT_PROPERTY("Kelvin_MV_HighLow" , GDT_PROPERTY_TYPE_STRING , VOLTS   , READ_ONLY, nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_KELVIN_M2VAL    , new UTL_GDT_PROPERTY("Kelvin_MV_High"    , GDT_PROPERTY_TYPE_STRING , VOLTS   , READ_ONLY, nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_KELVIN_HS_STATUS, new UTL_GDT_PROPERTY("Kelvin_HS_result"  , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY, nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_KELVIN_LS_STATUS, new UTL_GDT_PROPERTY("Kelvin_LS_result"  , GDT_PROPERTY_TYPE_STRING , nullptr , READ_ONLY, nullptr));
    RegisterProperty(VI100_VI_GDT_PR_ALARM_KELVIN_PATH     , new UTL_GDT_PROPERTY("Kelvin_Path"       , GDT_PROPERTY_TYPE_ENUM   , nullptr , WRITEABLE, "Kelvin Test Path (Default, HighLow, High)"));

    //    button for operation
    RegisterOperation(VI100_VI_GDT_OP_CLEAR_READ_ALARMS, new UTL_GDT_OPERATION("Clear Alarms"));
    RegisterOperation(VI100_VI_GDT_EXEC_KELVIN_TEST    , new UTL_GDT_OPERATION("Execute Test Kelvin"));

    // priority 3 - reports error in DoOperation for the time-being
    // RegisterOperation(VI100_VI_GDT_OP_PLOT_COMPLIANCE_CURVE, new UTL_GDT_OPERATION("Plot Compliance Curve"));

    // priority 3
    RegisterProperty(VI100_VI_GDT_PR_BOARD_POWER_CONSUMPTION, new UTL_GDT_PROPERTY("Board Power Consumption", GDT_PROPERTY_TYPE_STRING, WATTS, READ_ONLY, "Power Consumption for Entire Board"));

    // priority 3
    RegisterProperty(        VI100_VI_GDT_PR_POWER_QUADRANT_A, new UTL_GDT_PROPERTY(                       "Power Quadrant A", GDT_PROPERTY_TYPE_STRING,   WATTS, READ_ONLY,          "Power Consumption for Quadrant A"));
    RegisterProperty(        VI100_VI_GDT_PR_POWER_QUADRANT_B, new UTL_GDT_PROPERTY(                       "Power Quadrant B", GDT_PROPERTY_TYPE_STRING,   WATTS, READ_ONLY,          "Power Consumption for Quadrant B"));
    RegisterProperty(VI100_VI_GDT_PR_POWER_QUADRANT_A_PERCENT, new UTL_GDT_PROPERTY("Channel Power Percent of Max Quadrant A", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Power Consumption for Quadrant A % of Max"));
    RegisterProperty(VI100_VI_GDT_PR_POWER_QUADRANT_B_PERCENT, new UTL_GDT_PROPERTY("Channel Power Percent of Max Quadrant B", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Power Consumption for Quadrant B % of Max"));

    // Force Panel:
    // VI.GetForceType - priority 1
    RegisterProperty(VI_GDT_PR_FORCE_TYPE, new UTL_GDT_PROPERTY("Force Voltage", GDT_PROPERTY_TYPE_BOOLEAN, nullptr, WRITEABLE, "Force Voltage"));
    RegisterProperty(VI100_VI_GDT_PR_FORCE_TYPE_CURRENT, new UTL_GDT_PROPERTY("Force Current", GDT_PROPERTY_TYPE_BOOLEAN, nullptr, WRITEABLE, "Force Current"));

    // VI.Force - priority 1
    RegisterProperty(VI_GDT_PR_VFORCE, new UTL_GDT_PROPERTY("Force Voltage Value", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, "Voltage Value to Force"));
    // VI.GetForceVRange - priority 1
    RegisterProperty(VI_GDT_PR_VFORCE_RANGE, new UTL_GDT_PROPERTY("Force Voltage Range", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, "Voltage Range to Force"));

    //VI.GetClampImax/Imin - priority 1
    RegisterProperty(VI_GDT_PR_ICLAMP_MAX, new UTL_GDT_PROPERTY("Maximum Current Clamp", GDT_PROPERTY_TYPE_DOUBLE, AMPERES, WRITEABLE, "Max Current Clamp"));
    RegisterProperty(VI_GDT_PR_ICLAMP_MIN, new UTL_GDT_PROPERTY("Minimum Current Clamp", GDT_PROPERTY_TYPE_DOUBLE, AMPERES, WRITEABLE, "Min Current Clamp"));
    
    //VI.GetForceI/GetForceIRange - priority 2
    RegisterProperty(VI_GDT_PR_IFORCE, new UTL_GDT_PROPERTY("Force Current Value", GDT_PROPERTY_TYPE_DOUBLE, AMPERES, WRITEABLE, "Current Value to Force"));
    RegisterProperty(VI_GDT_PR_IFORCE_RANGE, new UTL_GDT_PROPERTY("Force Current Range", GDT_PROPERTY_TYPE_DOUBLE, AMPERES, WRITEABLE, "Current Range"));

    //VI.GetClamVImax/Vmin - priority 1
    RegisterProperty(VI_GDT_PR_VCLAMP_MAX, new UTL_GDT_PROPERTY("Maximum Voltage Clamp", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, "Max Voltage Clamp"));
    RegisterProperty(VI_GDT_PR_VCLAMP_MIN, new UTL_GDT_PROPERTY("Minimum Voltage Clamp", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, "Min Voltage Clamp"));

    // Stale positive rail
    RegisterProperty(VI100_VI_GDT_PR_LED_STALE_RAIL_MAX , new UTL_GDT_PROPERTY("StaleRailMaxV", GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    // Stale Vforce
    RegisterProperty(VI100_VI_GDT_PR_LED_STALE_VFORCE   , new UTL_GDT_PROPERTY("StaleVforce"  , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));
    // Stale VclampHi
    RegisterProperty(VI100_VI_GDT_PR_LED_STALE_VCLAMP_HI, new UTL_GDT_PROPERTY("StaleVClampH" , GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));

 
    // VI.Connect
    // priority 1
    // FIXME - review
    RegisterProperty(VI_GDT_PR_CONNECT_MODE, new UTL_GDT_PROPERTY("High Side Connection Status", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "LOCAL, REMOTE, VM, DISCONNECTED"));

    // VI.ConnectDZ - priority 1
    // FIXME - review
    RegisterProperty(VI_GDT_PR_CONNECT_DZ_RELAY, new UTL_GDT_PROPERTY("Low Side Connection Status", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "LOCAL, REMOTE"));
    
    // CalBus detected led
    RegisterProperty(VI100_VI_GDT_PR_LED_CALBUS_CONNECTION, new UTL_GDT_PROPERTY("CalBusConnected", GDT_PROPERTY_TYPE_BOOLEAN , nullptr , READ_ONLY , nullptr));

    // VI.SetAmmeterCompensation - priority 1
    RegisterProperty(VI_GDT_PR_COMP_AMMETER, new UTL_GDT_PROPERTY("Ammeter Compensation", GDT_PROPERTY_TYPE_BOOLEAN, nullptr, WRITEABLE, nullptr));

    //VI.GetGateState - priority 1 : added back in
    RegisterProperty(VI_GDT_PR_GATE_STATE, new UTL_GDT_PROPERTY("Gate State", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "ON, OFF LO-Z, OFF HI-Z"));

    //VI.GetWaveformRange - priority 3
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_RANGE, new UTL_GDT_PROPERTY("Waveform Range", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Waveform Range of Current Waveform"));

    //VI.GetWaveformSampleRate - priority 3
    RegisterProperty(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, new UTL_GDT_PROPERTY("Sample Rate", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Sample Rate of Current Waveform"));

    //VI.GetWaveformSampleRate - priority 3
    RegisterProperty(VI_GDT_PR_WAVEFORM_LOOP_COUNT, new UTL_GDT_PROPERTY("Loop Count", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Loop Count of Current Waveform"));

    //no existing API - priority 3
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_MEM_CONSUMED, new UTL_GDT_PROPERTY("Memory Consumed", GDT_PROPERTY_TYPE_INT, nullptr, READ_ONLY, "Total Waveform Memory Consumed"));

    //VI.GetWaveform
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_WAVEFORMTYPE, new UTL_GDT_PROPERTY("Waveform Type"      , GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform Type"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_STARTLEVEL  , new UTL_GDT_PROPERTY("Waveform StartLevel", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform StartLevel"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_STOPLEVEL   , new UTL_GDT_PROPERTY("Waveform StopLevel" , GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform StopLevel"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_FORCETYPE   , new UTL_GDT_PROPERTY("Waveform ForceType" , GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform ForceType"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_SAMPLES     , new UTL_GDT_PROPERTY("Waveform Samples"   , GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform Samples"));

    // Sine Waveform attributes
    RegisterProperty(VI100_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE, new UTL_GDT_PROPERTY("Sine Amplitude", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Sine Waveform Amplitude"));
    RegisterProperty(VI100_VI_GDT_PR_SINE_WAVEFORM_OFFSET, new UTL_GDT_PROPERTY("Sine Offset", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Sine Waveform DC Offset"));
    RegisterProperty(VI100_VI_GDT_PR_SINE_WAVEFORM_PHASE, new UTL_GDT_PROPERTY("Sine Phase", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Sine Waveform Phase"));
    RegisterProperty(VI100_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY, new UTL_GDT_PROPERTY("Sine Frequency", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Sine Waveform Frequency"));

    //Get Preapred Waveform Information
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFNAME, new UTL_GDT_PROPERTY("Prepared Waveform Name", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform Name of Current Prepared Waveform"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFRANGE, new UTL_GDT_PROPERTY("Prepared Waveform Range", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform Range of Prepared Waveform"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFRATE, new UTL_GDT_PROPERTY("Prepared Sample Rate", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Sample Rate of Prepared Waveform"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFLOOP, new UTL_GDT_PROPERTY("Prepared Waveform Loop", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Loop Count of Prepared Waveform"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WF_TRIGGER_CNT, new UTL_GDT_PROPERTY("Prepared Waveform Trigger Count", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Expected Number of Triggers to Complete the Waveform Loops"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_PREPARED_REMAINING_WF_LOOP, new UTL_GDT_PROPERTY("Remaining Waveform Loop", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Remaining Loop Count of Prepared Waveform"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_PREPARED_REMAINING_WF_TRIGGER_CNT, new UTL_GDT_PROPERTY("Remaining Waveform Trigger Count", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Remaining Number of Triggers to Complete the Waveform Loops"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_PREPARED_MINLEVEL, new UTL_GDT_PROPERTY("Prepared Waveform Min Level", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Prepared Waveform Min Level"));
    RegisterProperty(VI100_VI_GDT_PR_WAVEFORM_PREPARED_MAXLEVEL, new UTL_GDT_PROPERTY("Prepared Waveform Max Level", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Prepared Waveform Max Level"));

    //Get Prepared Trigger Information
    RegisterProperty(VI100_VI_GDT_PR_TRIGGER_PREPARED_SYNCREF, new UTL_GDT_PROPERTY("Prepared SyncRef", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "SyncRef Name for Current Prepared Waveform"));

    // priority 3 - report errors in DoOperation for the time-being
    RegisterOperation(VI_GDT_OP_WAVEFORM_START, new UTL_GDT_OPERATION("Start Waveform"));
    RegisterOperation(VI_GDT_OP_WAVEFORM_STOP, new UTL_GDT_OPERATION("Stop Waveform"));
    RegisterOperation(VI_GDT_OP_WAVEFORM_LOAD, new UTL_GDT_OPERATION("Prepare Waveform")); // maps to Prepare Button
    RegisterOperation(VI100_VI_GDT_OP_COLLECT_LOADED_WAVEFORM, new UTL_GDT_OPERATION("Collect Loaded Waveform"));
    // RegisterOperation(VI100_VI_GDT_OP_WAVEFORM_PLOT, new UTL_GDT_OPERATION("Plot Waveform"));

    // priority 3: triggers
    RegisterProperty(VI_GDT_PR_SRC_TRIG_START_STATE, new UTL_GDT_PROPERTY("Start F. SyncRef", GDT_PROPERTY_TYPE_BOOLEAN, nullptr, WRITEABLE, "Enable/Disable Source Start Trigger"));
    RegisterProperty(VI_GDT_PR_SRC_TRIG_START_SYNCREF, new UTL_GDT_PROPERTY("Force Start SyncRef Name", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Source Start SyncRef Name"));
    RegisterProperty(VI_GDT_PR_SRC_TRIG_STEP_STATE, new UTL_GDT_PROPERTY("Step F. SyncRef", GDT_PROPERTY_TYPE_BOOLEAN, nullptr, WRITEABLE, "Enable/Disable Source Step Trigger"));
    RegisterProperty(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, new UTL_GDT_PROPERTY("Force Step SyncRef Name", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Source Step SyncRef Name"));

    //VI.GetWaveformNames - priority 3
    RegisterProperty (VI_GDT_PR_WAVEFORM_NAME, new UTL_GDT_PROPERTY ("Waveform Name", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "Waveform Selection"));    
    RegisterProperty (VI100_VI_GDT_PR_WAVEFORM_DEFINED_NUMBERS, new UTL_GDT_PROPERTY ("NumWfDefined", GDT_PROPERTY_TYPE_INT, nullptr, READ_ONLY, "Number of Waveforms defined for pin"));

    //VI.SelectWaveform
    RegisterProperty (VI100_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, new UTL_GDT_PROPERTY ("Waveform Start Index", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Starting Offset of Selected Waveform"));
    RegisterProperty (VI100_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, new UTL_GDT_PROPERTY ("Waveform Sample Count", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Number of Samples to Execute from Starting Offset"));

    //VI.GetBandwidth - priority 1
    // FIXME - nothing showing up
    RegisterProperty(VI_GDT_PR_COMP_BW_FREQ, new UTL_GDT_PROPERTY("Bandwidth Frequency", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, nullptr));

    //V.GetCompensationVType - priority 1
    RegisterProperty(VI_GDT_PR_COMP_BW_TYPE, new UTL_GDT_PROPERTY("Compensation Type", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, nullptr));

    //VI.GetCompensationVCload - priority 1
    RegisterProperty(VI_GDT_PR_COMP_BW_CLOAD, new UTL_GDT_PROPERTY("Capacitive Load", GDT_PROPERTY_TYPE_DOUBLE, FARADS, WRITEABLE, nullptr));

    //VI.GetRailVmax - priority 1
    RegisterProperty(VI_GDT_PR_RAILS_UPPER, new UTL_GDT_PROPERTY("Upper Rail", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, "Maximum Voltage"));

    //VI.GetRailVmin - priority 1
    RegisterProperty(VI_GDT_PR_RAILS_LOWER, new UTL_GDT_PROPERTY("Lower Rail", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, "Minimum Voltage"));

    //VI.GetRailsMode, GetAutoRailsState - priority 1
    RegisterProperty(VI_GDT_PR_RAILS_MODE, new UTL_GDT_PROPERTY("Rails Mode", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "POSITIVE, NEGATIVE, BALANCED, AUTO"));

    // Measure Panel
    //VI.GetMeasureType - priority 1
    RegisterProperty(VI_GDT_PR_MEASURE_TYPE, new UTL_GDT_PROPERTY("Measure Type", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "Measure Voltage or Current"));

    //VI.GetMeasureMode - priority 1
    RegisterProperty(VI_GDT_PR_MEASURE_MODE, new UTL_GDT_PROPERTY("Measure Mode", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "AVERAGE, SAMPLES"));

    //VI.GetMeasureVRange - priority 1
    RegisterProperty(VI_GDT_PR_MEASURE_VRANGE, new UTL_GDT_PROPERTY("Measure V Range", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, nullptr));

    //VI.GetMeasureIRange - priority 2
    RegisterProperty(VI_GDT_PR_MEASURE_IRANGE, new UTL_GDT_PROPERTY("Measure I Range", GDT_PROPERTY_TYPE_DOUBLE, AMPERES, WRITEABLE, nullptr));

    // inter-sample delay - priority 2
    RegisterProperty(VI_GDT_PR_MEASURE_DELAY, new UTL_GDT_PROPERTY("Inter-sample Delay", GDT_PROPERTY_TYPE_DOUBLE, SECONDS, WRITEABLE, "Time to Delay Between Samples"));

    //VI.GetMeasureSamples - priority 1
    RegisterProperty(VI_GDT_PR_MEASURE_SAMPLES, new UTL_GDT_PROPERTY("Samples Requested", GDT_PROPERTY_TYPE_UINT, nullptr, WRITEABLE, nullptr));

    //VI.ReadMeasureCount - priority 1
    RegisterProperty(VI_GDT_PR_MEASURE_COUNT, new UTL_GDT_PROPERTY("Samples Acquired", GDT_PROPERTY_TYPE_UINT, nullptr, READ_ONLY, nullptr));

    // SyncRefs - priority 3
    RegisterProperty(VI_GDT_PR_MEAS_TRIG_START_STATE, new UTL_GDT_PROPERTY("Start M. SyncRef", GDT_PROPERTY_TYPE_BOOLEAN, nullptr, WRITEABLE, "Enable/Disable Measure Start Trigger"));
    RegisterProperty(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, new UTL_GDT_PROPERTY("Meas. Start SyncRef Name", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Name of Measure Start SyncRef"));
    RegisterProperty(VI_GDT_PR_MEAS_TRIG_STEP_STATE, new UTL_GDT_PROPERTY("Step M. SyncRef", GDT_PROPERTY_TYPE_BOOLEAN, nullptr, WRITEABLE, "Enable/Disable Measure Step Trigger"));
    RegisterProperty(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, new UTL_GDT_PROPERTY("Meas. Step SyncRef Name", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Name of Measure Step SyncRef"));

    //VI.GetMeasureTriggerDelay - priority 3
    RegisterProperty(VI_GDT_PR_MEAS_TRIG_DELAY, new UTL_GDT_PROPERTY("Trigger Delay", GDT_PROPERTY_TYPE_DOUBLE, SECONDS, READ_ONLY, "Measure Trigger Delay"));

    // priority 2 - reports error in DoOperation for the time-being
    RegisterOperation(VI_GDT_OP_MEASURE_INITIALIZE, new UTL_GDT_OPERATION("Initialize Measure"));
    RegisterOperation(VI_GDT_OP_MEASURE_CLEAR, new UTL_GDT_OPERATION("Clear Measure"));

    // priority 3 - reports error in DoOperation for the time-being
    RegisterOperation(VI_GDT_OP_MEASURE_START, new UTL_GDT_OPERATION("Start Measure"));

    // priority 1
    RegisterOperation(VI_GDT_OP_MEASURE, new UTL_GDT_OPERATION("Meas. Immed."));

    // priority 3 - reports error in DoOperation for the time-being
    RegisterOperation(VI_GDT_OP_MEASURE_PLOT_SAMPLES, new UTL_GDT_OPERATION("Plot Meas. Samples"));

    // priority 1
    RegisterOperation(VI_GDT_OP_MEASURE_READ_AVE, new UTL_GDT_OPERATION("Read Meas. Averages"));

    // simulated value - priority 1
    RegisterProperty(VI_GDT_PR_MEASURE_SIMULATED_VALUE, prGDT_SimulatedValue = new UTL_GDT_PROPERTY("Simulated Value", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Value to be Read in Simulation"));

    // GetInvalidMeasureValue - invalid measure value - priority 1
    RegisterProperty(VI100_VI_GDT_PR_MEASURE_INVALID, new UTL_GDT_PROPERTY("Invalid Measure Value", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, "Value to be Returned for Measurements When They Fail"));

    //VI.MeasureVAverage (measure immediate) - priority 1
    RegisterProperty(VI_GDT_PR_MEASURE_VALUE, prGDT_MeasureResultVoltage = new UTL_GDT_PROPERTY("Measurement Voltage", GDT_PROPERTY_TYPE_STRING, VOLTS, !WRITEABLE, "Voltage Measurement Made"));
    prGDT_MeasureResultVoltage->set_unit_string(VOLTS);

    //VI.MeasureIAverage (measure immediate) - priority 2
    RegisterProperty(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT, prGDT_MeasureResultCurrent = new UTL_GDT_PROPERTY("Measurement Current", GDT_PROPERTY_TYPE_STRING, AMPERES, READ_ONLY, "Current Measurement Made"));
    prGDT_MeasureResultCurrent->set_unit_string(AMPERES);

    // measure power - priority 2
    RegisterProperty(VI100_VI_GDT_PR_MEASURE_POWER, new UTL_GDT_PROPERTY("Power Measurement", GDT_PROPERTY_TYPE_DOUBLE, WATTS, READ_ONLY, "Power Measurement in Watts"));

    // number of samples to average - priority 2, VI.GetSamplesAverageCount
    RegisterProperty(VI_GDT_PR_MEASURE_SAMPLES_TO_AVERAGE, new UTL_GDT_PROPERTY("Number of Samples to Average", GDT_PROPERTY_TYPE_UINT, nullptr, WRITEABLE, "Number of Samples to Average"));

    // GetAccuracy - priority 3
    RegisterProperty(VI_GDT_PR_ACCURACY, new UTL_GDT_PROPERTY("Accuracy", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "Accuracy"));

    // other differential channel in use - priority 3
    RegisterProperty(VI100_VI_GDT_PR_DIFF_MEAS_OTHER_CHAN, new UTL_GDT_PROPERTY("Other Differential Channel in Use", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "The Other Differential Channel in Use"));

    RegisterProperty(VI100_VI_GDT_PR_ACTIVE_REF_CHANNEL, new UTL_GDT_PROPERTY("Active Ref. Channel", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Active Differential Ref. Channel"));

    // collect other differential channel in use - priority 3
    RegisterOperation(VI_GDT_OP_COLLECT_REF_PINS, new UTL_GDT_OPERATION("Collect Ref. Pins"));

    // Vdiff measurement result - priority 3
    RegisterProperty(VI100_VI_GDT_PR_VDIFF_MEAS, new UTL_GDT_PROPERTY("Vdiff Measurement", GDT_PROPERTY_TYPE_STRING, VOLTS, READ_ONLY, "Differential Measurment in Volts"));

    // Vdiff range - priority 3
    RegisterProperty(VI100_VI_GDT_PR_VDIFF_RANGE, new UTL_GDT_PROPERTY("Vdiff Range", GDT_PROPERTY_TYPE_DOUBLE, VOLTS, WRITEABLE, "Differential Measurement Range in Volts"));

    RegisterProperty(VI_GDT_PR_SWITCH_MODE, new UTL_GDT_PROPERTY("Switch Mode", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "Switch Mode (AUTO/HOT)"));


    RegisterOperation(VI100_VI_GDT_OP_PLOT_ADC_DATA, new UTL_GDT_OPERATION("Plot ADC Data"));

    RegisterOperation(VI_GDT_OP_INITIALIZE, new UTL_GDT_OPERATION("Initialize"));

    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_A_1_WATTS, new EVD_GDTGraphicTag("Quadrant A Watts: 1", 0, 0));
    quadrantA1WattsGraphicTag = get_graphictag("Quadrant A Watts: 1");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_A_2_WATTS, new EVD_GDTGraphicTag("Quadrant A Watts: 2", 0, 0));
    quadrantA2WattsGraphicTag = get_graphictag("Quadrant A Watts: 2");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_A_3_WATTS, new EVD_GDTGraphicTag("Quadrant A Watts: 3", 0, 0));
    quadrantA3WattsGraphicTag = get_graphictag("Quadrant A Watts: 3");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_A_4_WATTS, new EVD_GDTGraphicTag("Quadrant A Watts: 4", 0, 0));
    quadrantA4WattsGraphicTag = get_graphictag("Quadrant A Watts: 4");

    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_A_1_PERCENT, new EVD_GDTGraphicTag("Quadrant A Percent: 1", 0, 0));
    quadrantA1PercentGraphicTag = get_graphictag("Quadrant A Percent: 1");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_A_2_PERCENT, new EVD_GDTGraphicTag("Quadrant A Percent: 2", 0, 0));
    quadrantA2PercentGraphicTag = get_graphictag("Quadrant A Percent: 2");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_A_3_PERCENT, new EVD_GDTGraphicTag("Quadrant A Percent: 3", 0, 0));
    quadrantA3PercentGraphicTag = get_graphictag("Quadrant A Percent: 3");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_A_4_PERCENT, new EVD_GDTGraphicTag("Quadrant A Percent: 4", 0, 0));
    quadrantA4PercentGraphicTag = get_graphictag("Quadrant A Percent: 4");

    graphicTagsA.emplace_back(GTagPair(quadrantA1WattsGraphicTag, quadrantA1PercentGraphicTag));
    graphicTagsA.emplace_back(GTagPair(quadrantA2WattsGraphicTag, quadrantA2PercentGraphicTag));
    graphicTagsA.emplace_back(GTagPair(quadrantA3WattsGraphicTag, quadrantA3PercentGraphicTag));
    graphicTagsA.emplace_back(GTagPair(quadrantA4WattsGraphicTag, quadrantA4PercentGraphicTag));

    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_B_1_WATTS, new EVD_GDTGraphicTag("Quadrant B Watts: 1", 0, 0));
    quadrantB1WattsGraphicTag = get_graphictag("Quadrant B Watts: 1");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_B_2_WATTS, new EVD_GDTGraphicTag("Quadrant B Watts: 2", 0, 0));
    quadrantB2WattsGraphicTag = get_graphictag("Quadrant B Watts: 2");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_B_3_WATTS, new EVD_GDTGraphicTag("Quadrant B Watts: 3", 0, 0));
    quadrantB3WattsGraphicTag = get_graphictag("Quadrant B Watts: 3");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_B_4_WATTS, new EVD_GDTGraphicTag("Quadrant B Watts: 4", 0, 0));
    quadrantB4WattsGraphicTag = get_graphictag("Quadrant B Watts: 4");

    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_B_1_PERCENT, new EVD_GDTGraphicTag("Quadrant B Percent: 1", 0, 0));
    quadrantB1PercentGraphicTag = get_graphictag("Quadrant B Percent: 1");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_B_2_PERCENT, new EVD_GDTGraphicTag("Quadrant B Percent: 2", 0, 0));
    quadrantB2PercentGraphicTag = get_graphictag("Quadrant B Percent: 2");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_B_3_PERCENT, new EVD_GDTGraphicTag("Quadrant B Percent: 3", 0, 0));
    quadrantB3PercentGraphicTag = get_graphictag("Quadrant B Percent: 3");
    insert_graphictag(VI100_VI_GDT_GTAG_QUADRANT_B_4_PERCENT, new EVD_GDTGraphicTag("Quadrant B Percent: 4", 0, 0));
    quadrantB4PercentGraphicTag = get_graphictag("Quadrant B Percent: 4");

    graphicTagsB.emplace_back(GTagPair(quadrantB1WattsGraphicTag, quadrantB1PercentGraphicTag));
    graphicTagsB.emplace_back(GTagPair(quadrantB2WattsGraphicTag, quadrantB2PercentGraphicTag));
    graphicTagsB.emplace_back(GTagPair(quadrantB3WattsGraphicTag, quadrantB3PercentGraphicTag));
    graphicTagsB.emplace_back(GTagPair(quadrantB4WattsGraphicTag, quadrantB4PercentGraphicTag));

    InitializeSpecific();  

    //VI.Connect - priority 1
    LoadEnum(VI_GDT_PR_CONNECT_MODE, 0, "VI_MODE_LOCAL", VI_MODE_LOCAL);
    LoadEnum(VI_GDT_PR_CONNECT_MODE, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE);
    LoadEnum(VI_GDT_PR_CONNECT_MODE, 2, "VI_MODE_VM", VI_MODE_VM);
    // need the VI_MODE_VM + 1 in VI100_DISCONNECTED used on the following line to avoid collision with the previous line's enum value
    LoadEnum(VI_GDT_PR_CONNECT_MODE, 3, "VI_DISCONNECTED", VI100_DISCONNECTED);

    //VI.ConnectDZ - priority 1
    LoadEnum(VI_GDT_PR_CONNECT_DZ_RELAY, 0, "VI_MODE_LOCAL", VI_MODE_LOCAL);
    LoadEnum(VI_GDT_PR_CONNECT_DZ_RELAY, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE);


    //VI.Gate - removed Gate support
    // Load gate state enum
    LoadEnum(VI_GDT_PR_GATE_STATE, 0, "VI_GATE_ON",      VI_GATE_ON);
    LoadEnum(VI_GDT_PR_GATE_STATE, 1, "VI_GATE_OFF_LOZ", VI_GATE_OFF_LOZ);
    LoadEnum(VI_GDT_PR_GATE_STATE, 2, "VI_GATE_OFF_HIZ", VI_GATE_OFF_HIZ); 

    //Bandwidth Frequency
    LoadEnum(VI_GDT_PR_COMP_BW_FREQ, 0, "5kHz", 0);
    LoadEnum(VI_GDT_PR_COMP_BW_FREQ, 1, "10kHz", 1);
    LoadEnum(VI_GDT_PR_COMP_BW_FREQ, 2, "20kHz", 2);
    LoadEnum(VI_GDT_PR_COMP_BW_FREQ, 3, "40kHz", 3);
    LoadEnum(VI_GDT_PR_COMP_BW_FREQ, 4, "80kHz", 4);
    LoadEnum(VI_GDT_PR_COMP_BW_FREQ, 5, "160kHz", 5);
    LoadEnum(VI_GDT_PR_COMP_BW_FREQ, 6, "320kHz", 6);
    LoadEnum(VI_GDT_PR_COMP_BW_FREQ, 7, "640kHz", 7);

    //VI.GetCompensationType - priority 1
    LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 0, "VI_COMP_MIN_RISE_TIME", VI_COMP_MIN_RISE_TIME);
    LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 1, "VI_COMP_MIN_SETTLING_TIME", VI_COMP_MIN_SETTLING_TIME);
    LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 2, "VI_COMP_MIN_OVERSHOOT", VI_COMP_MIN_OVERSHOOT);
    
    //VI.GetRailsMode, GetAutoRailsState - priority 1
    LoadEnum(VI_GDT_PR_RAILS_MODE, 0, "VI_RAILS_POSITIVE", VI_RAILS_POSITIVE);
    LoadEnum(VI_GDT_PR_RAILS_MODE, 1, "VI_RAILS_NEGATIVE", VI_RAILS_NEGATIVE);
    LoadEnum(VI_GDT_PR_RAILS_MODE, 2, "VI_RAILS_BALANCED", VI_RAILS_BALANCED);
    LoadEnum(VI_GDT_PR_RAILS_MODE, AUTO_RAILS_ENABLED, "VI_RAILS_AUTO_ENABLED", AUTO_RAILS_ENABLED);
    LoadEnum(VI_GDT_PR_RAILS_MODE, RAILS_NA, NOT_AVAILABLE, RAILS_NA);

    // Measure Panel:

    //VI.GetMeasureType - priority 1
    LoadEnum( VI_GDT_PR_MEASURE_TYPE, 0, "VI_MEASURE_I"      , VI_MEASURE_I      );
    LoadEnum( VI_GDT_PR_MEASURE_TYPE, 1, "VI_MEASURE_V"      , VI_MEASURE_V      );
    LoadEnum( VI_GDT_PR_MEASURE_TYPE, 2, "VI_MEASURE_VDIFF"  , VI_MEASURE_VDIFF  );
    LoadEnum( VI_GDT_PR_MEASURE_TYPE, 3, "VI_MEASURE_V_I"    , VI_MEASURE_V_I    );
    LoadEnum( VI_GDT_PR_MEASURE_TYPE, 4, "VI_MEASURE_I_VDIFF", VI_MEASURE_I_VDIFF);
    //VI.GetMeasureMode - priority 1
    LoadEnum(VI_GDT_PR_MEASURE_MODE, 0, "VI_MEASURE_AVERAGE", VI_MEASURE_AVERAGE);
    LoadEnum(VI_GDT_PR_MEASURE_MODE, 1, "VI_MEASURE_SAMPLES", VI_MEASURE_SAMPLES);

    // VI.GetAccuracy - priority 3
    LoadEnum(VI_GDT_PR_ACCURACY, 0, "High", VI_ACCURACY_HIGH);
    LoadEnum(VI_GDT_PR_ACCURACY, 1, "Low", VI_ACCURACY_LOW);

    // VI.GetSwitchMode
    LoadEnum(VI_GDT_PR_SWITCH_MODE, 0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO);
    LoadEnum(VI_GDT_PR_SWITCH_MODE, 1,  "VI_SWITCH_HOT", VI_SWITCH_HOT );

    // GetKelvinTestPath
    LoadEnum(VI100_VI_GDT_PR_ALARM_KELVIN_PATH, 0, "DEFAULT", VI_TEST_KELVIN_DEFAULT);
    LoadEnum(VI100_VI_GDT_PR_ALARM_KELVIN_PATH, 1, "HIGHLOW", VI_TEST_KELVIN_HIGHLOW);
    LoadEnum(VI100_VI_GDT_PR_ALARM_KELVIN_PATH, 2, "HIGH", VI_TEST_KELVIN_HIGH);

    // Waveform Panel:
    _selectedWfName = "";

    //
    RefPinsInfo::GetInstanceNC().Reset();

    return 0;
}

////////////////////////////////////////////////////////////////////////////////
//
void VI100_GDT_Instrument::InitializeSpecific()
{
    const std::string tabBaseName(_hwType == VI100_DRIVER::GetHardwareType16() ? LTXC::PHX_VI100::UTL_PHX_HWTYPE_VI100_16 :
                                                                                 LTXC::PHX_VI100::UTL_PHX_HWTYPE_VI100_32 );
    const std::string measureTabName(tabBaseName + " Measure");
    const std::string forceTabName(tabBaseName + " Force");
    RegisterPanel(VI100_VI::DRIVER_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_VI100_Measure_Link", "vi100GDTMeasure.xml", measureTabName.c_str(), GetHardwareType()));
    RegisterPanel(VI100_VI::DRIVER_NAME, VI_GDT_PANEL_SECONDARY, new UTL_GDT_PANEL("GDT_VI100_Force_Link", "vi100GDTForce.xml", forceTabName.c_str(), GetHardwareType()));
}

////////////////////////////////////////////////////////////////////////////////
//
void VI100_GDT_Instrument::GetProperties(PinML const &pins)
{
#define PROFILE_GETPROPERTIES
#ifdef PROFILE_GETPROPERTIES
    auto enableProfiler = []() -> bool {
        //using this rather than "access system call" for performance improvement.
        struct stat buffer;
        return (stat ("/tmp/vi100GDT_profile_getproperties", &buffer) == 0);
    };
    TimeIntervalUs profiler("---GetProperties()---", enableProfiler());
#endif

    const int numPins(pins.GetNumPins());
    IntM1D alarms(numPins);

#define USE_MT_FOR_READ_ALARMS
#ifdef USE_MT_FOR_READ_ALARMS
    //call VI.ReadAlarms() in another thread
    Cosmos::ManagedObjectVector<MTReadAlarms> mgrReadAlarms;
    MTReadAlarms* pReadAlarms = new MTReadAlarms(pins);
    mgrReadAlarms.push_back(pReadAlarms);
    pReadAlarms->triggerExecution();
    Cosmos::MicroSecDelay delay = 10000000; //10 sec
#else
    alarms = VI.ReadAlarms(pins, VI_ALARM_NONE);
#endif

    bool firstIteration(true);
    const Sites savedSites(ActiveSites);
    for (SiteIter siter(savedSites.Begin()); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo(0); pinNo < numPins; ++pinNo)
        {
            const PinM& pin(pins[pinNo]);
            pinToPinNumMap[pin] = pinNo;
            UpdateCommonSection(pin, pinNo, siteNo);
            UpdateMeasurePanel(pin, pinNo, siteNo, numPins, firstIteration);
            UpdateForcePanel(pin, pinNo, siteNo);
#ifndef USE_MT_FOR_READ_ALARMS
            UpdateAlarmProperties(pin, pinNo, siteNo, alarms);
#endif
            UpdateKelvinTestProperties(pin, pinNo, siteNo);
            firstIteration = false;
        }
    }

    UpdateStaleLEDs(pins); // update stale status for railMax, vforce and vclampHi

    const auto writeAttr = (_selectedWfName == "" ? READ_ONLY : WRITEABLE);
    SetPropertyEditable(VI100_VI_GDT_PR_WAVEFORM_RANGE, writeAttr);
    SetPropertyEditable(VI_GDT_PR_WAVEFORM_LOOP_COUNT , writeAttr);
    SetPropertyEditable(VI100_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, writeAttr);
    SetPropertyEditable(VI100_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, writeAttr);
    // Only need to apply READ_ONLY when _selectedWfName is empty, since VI_GDT_PR_WAVEFORM_SAMPLE_RATE editable is already considered in UpdateWaveformProperties
    if (_selectedWfName == "") {
        SetPropertyEditable(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, READ_ONLY);
    }
#ifdef USE_MT_FOR_READ_ALARMS
    if (!pReadAlarms->waitForDone(delay)) {
        //timeout. The multithreaded code is still running in another thread.
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] VI.ReadAlarms() timed-out.", UTL_VOID,
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    pReadAlarms->CheckForErrors(); //report any exception
    alarms = pReadAlarms->GetResult();

    for (SiteIter siter(savedSites.Begin()); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo(0); pinNo < numPins; ++pinNo)
        {
            const PinM& pin(pins[pinNo]);
            UpdateAlarmProperties(pin, pinNo, siteNo, alarms);
        }
    }
#endif

}

void VI100_GDT_Instrument::UpdateCommonSection(PinM const &pin, const int pinNo, const SITE siteNo)
{
    UpdateConnectionStateProperties(pin, pinNo, siteNo);
    UpdatePowerConsumptionProperties(pin, pinNo, siteNo);
}

void VI100_GDT_Instrument::UpdateBoardPowerConsumption(PinM const &pin, const int pinNo, const SITE siteNo)
{
    FloatM1D boardPowerUsed(1), boardPowerLimit(1);
    UTL_VI_READ_POWER_STRUCT boardPowerInfo(UTL_VI_READ_POWER_BOARD_INFO_TASK, boardPowerUsed, boardPowerLimit);

    viPropMgr.ReadProperty(VI_PR_READ_POWER, pin, boardPowerInfo);

    const StringS boardPowerStr(stringFromFloat(boardPowerUsed[siteNo][0], 3, WATTS));
    SetPropertyValueStringS(VI100_VI_GDT_PR_BOARD_POWER_CONSUMPTION, pinNo, siteNo, boardPowerStr);
}

namespace
{
    constexpr unsigned getPercentPrecision(const double val)
    {
        /* we want 1 decimal place, e.g.:
           0.5%
           5.1%
          13.6%
         100.0%
        */
        return (val <   1) ? 1:
               (val <  10) ? 2:
               (val < 100) ? 3:
                             4;
    }
}

void VI100_GDT_Instrument::UpdateChannelPowerConsumption(PinM const &pin, const int pinNo, const SITE siteNo)
{
    FloatM1D chanPowerUsedQuadrantA(1), chanPowerLimit(1), chanVoltageQuadrantA(1), chanCurrentQuadrantA(1);
    FloatM1D chanPowerUsedQuadrantB(1), chanVoltageQuadrantB(1), chanCurrentQuadrantB(1);
    /* Note: for the VI100 channel power info task, some of the member variables of UTL_VI_READ_POWER_STRUCT are used for different purposes than what their names imply.
       This was necessary to support the display of power usage for two different quadrants with minimal changes to the common UTLViSupport.h.
       If the usage of the structure here changes, or the structure members or constructor changes, vi100.cpp will need to be changed accordingly.
       UTL_VI_READ_POWER_STRUCT.PowerUsed  : is used for the per-channel used power in Quadrant A or B, depending on Task being QUAD_A_TASK or QUAD_B_TASK
       UTL_VI_READ_POWER_STRUCT.PowerLimit : is used for the max per-channel available power
       UTL_VI_READ_POWER_STRUCT.LastMV     : is used for the force voltage or voltage clamp used in the power calculation, depending on the force type and task
       UTL_VI_READ_POWER_STRUCT.LastMI     : is used for the force current or current clamp used in the power calculation, depending on the force type and task
    */
    UTL_VI_READ_POWER_STRUCT chanPowerInfoQuadrantA(UTL_VI_READ_POWER_CHAN_QUAD_A_TASK, chanPowerUsedQuadrantA, chanPowerLimit, chanVoltageQuadrantA, chanCurrentQuadrantA); // quadrant A
    UTL_VI_READ_POWER_STRUCT chanPowerInfoQuadrantB(UTL_VI_READ_POWER_CHAN_QUAD_B_TASK, chanPowerUsedQuadrantB, chanPowerLimit, chanVoltageQuadrantB, chanCurrentQuadrantB); // quadrant B
    viPropMgr.ReadProperty(VI_PR_READ_POWER, pin, chanPowerInfoQuadrantA);
    viPropMgr.ReadProperty(VI_PR_READ_POWER, pin, chanPowerInfoQuadrantB);

    const QUADRANT quadrantA(getQuadrant(chanVoltageQuadrantA[siteNo][0], chanCurrentQuadrantA[siteNo][0]));
    const QUADRANT quadrantB(getQuadrant(chanVoltageQuadrantB[siteNo][0], chanCurrentQuadrantB[siteNo][0]));

    setQuadrant(QUAD_A, quadrantA);
    setQuadrant(QUAD_B, quadrantB);

    const double chanPowerUsedQuadrantAForMe(chanPowerUsedQuadrantA[siteNo][0]);
    const bool chanAwattsHasOnesPlace(chanPowerUsedQuadrantAForMe >= 1);
    const uint precisionQuadA(chanAwattsHasOnesPlace ? 3 : 2);
    const StringS quadAChanPowerUsedStr(stringFromFloat(chanPowerUsedQuadrantAForMe, precisionQuadA, WATTS));
    SetPropertyValueStringS(VI100_VI_GDT_PR_POWER_QUADRANT_A, pinNo, siteNo, quadAChanPowerUsedStr);

    const double chanPowerUsedQuadrantBForMe(chanPowerUsedQuadrantB[siteNo][0]);
    const bool chanBwattsHasOnesPlace(chanPowerUsedQuadrantBForMe >= 1);
    const uint precisionQuadB(chanBwattsHasOnesPlace ? 3 : 2);
    const StringS quadBChanPowerUsedStr(stringFromFloat(chanPowerUsedQuadrantBForMe, precisionQuadB, WATTS));
    SetPropertyValueStringS(VI100_VI_GDT_PR_POWER_QUADRANT_B, pinNo, siteNo, quadBChanPowerUsedStr);

    const double chanPowerLimitForMe(chanPowerLimit[siteNo][0]);
    const double usedPercentQuadA(chanPowerUsedQuadrantAForMe / chanPowerLimitForMe * 100.0);
    const unsigned chanApercentPrecision(getPercentPrecision(usedPercentQuadA));
    const StringS chanAPercentStr(stringFromFloat(usedPercentQuadA, chanApercentPrecision, PERCENT));

    const double usedPercentQuadB(chanPowerUsedQuadrantBForMe / chanPowerLimitForMe * 100.0);
    const unsigned chanBpercentPrecision(getPercentPrecision(usedPercentQuadB));
    const StringS chanBPercentStr(stringFromFloat(usedPercentQuadB, chanBpercentPrecision, PERCENT));

    SetPropertyValueStringS(VI100_VI_GDT_PR_POWER_QUADRANT_A_PERCENT, pinNo, siteNo, chanAPercentStr);
    SetPropertyValueStringS(VI100_VI_GDT_PR_POWER_QUADRANT_B_PERCENT, pinNo, siteNo, chanBPercentStr);
}

void VI100_GDT_Instrument::UpdatePowerConsumptionProperties(PinM const &pin, const int pinNo, const SITE siteNo)
{
    UpdateBoardPowerConsumption(pin, pinNo, siteNo);
    UpdateChannelPowerConsumption(pin, pinNo, siteNo);

}

void VI100_GDT_Instrument::UpdateConnectionStateProperties(PinM const &pin, const int pinNo, const SITE siteNo)
{
    // high side open: priority 1
    if (PropertyExists(VI_GDT_PR_CONNECT_MODE))
    {
        const auto path(VI.GetConnectPath(pin)[siteNo]);
        if (path == VI_DISCONNECTED)
        {
            SetPropertyValueIntS(VI_GDT_PR_CONNECT_MODE, pinNo, siteNo, VI100_DISCONNECTED);
        } else
        {
            const auto highSideOpen(VI.GetConnectMode(pin)[siteNo]);
            SetPropertyValueIntS(VI_GDT_PR_CONNECT_MODE, pinNo, siteNo, highSideOpen);            
        } 

    }

    // low side open: priority 1
    if (PropertyExists(VI_GDT_PR_CONNECT_DZ_RELAY))
    {
        const auto lowSideOpen(VI.GetConnectDZMode(pin)[siteNo]);
        SetPropertyValueIntS(VI_GDT_PR_CONNECT_DZ_RELAY, pinNo, siteNo, lowSideOpen);
    }

    // Switch Mode (AUTO/HOT)
    if (PropertyExists(VI_GDT_PR_SWITCH_MODE))
    {
        const auto &mode(VI.GetSwitchMode(pin)[siteNo]);
        SetPropertyValueIntS(VI_GDT_PR_SWITCH_MODE, pinNo, siteNo, mode);
    }

    // CalBus status
    if (PropertyExists(VI100_VI_GDT_PR_LED_CALBUS_CONNECTION)) 
    {       
        bool calBusconnected(CONNECT_ON == SYS.GetConnectState(pin)[siteNo]);
        SetPropertyValueBoolS(VI100_VI_GDT_PR_LED_CALBUS_CONNECTION, pinNo, siteNo, calBusconnected); 
    }
}

void VI100_GDT_Instrument::UpdateMeasurePanel(PinM const &pin, const int pinNo, const SITE siteNo, const int &numPins, const bool firstIteration)
{
    // priority 1
    if (PropertyExists(VI_GDT_PR_MEASURE_TYPE))
    {
        measureTypeMap[pin][siteNo] = VI.GetMeasureType(pin)[siteNo];
        SetPropertyValueIntS(VI_GDT_PR_MEASURE_TYPE, pinNo, siteNo, static_cast<int>(measureTypeMap[pin][siteNo]));
    }

    // priority 1
    if (PropertyExists(VI_GDT_PR_MEASURE_MODE))
    {
        SetPropertyValueIntS(VI_GDT_PR_MEASURE_MODE, pinNo, siteNo, measureModeMap[pin][siteNo]);
    }

    {
        const auto &measureVRange(VI.GetMeasureVRange(pin)[siteNo]);

        constexpr auto isDiffVoltageRange = [](const double& measVRange) -> const bool {
            static std::set<double> diffVoltageRanges ({ 3.0, 6.0 });
            return ( diffVoltageRanges.count(measVRange) == 1 ) ? true : false;
        };

        if (isDiffVoltageRange(measureVRange) and PropertyExists(VI100_VI_GDT_PR_VDIFF_RANGE))
            SetPropertyValueFloatS(VI100_VI_GDT_PR_VDIFF_RANGE, pinNo, siteNo, measureVRange);
        else if (PropertyExists(VI_GDT_PR_MEASURE_VRANGE))
            SetPropertyValueFloatS(VI_GDT_PR_MEASURE_VRANGE, pinNo, siteNo, measureVRange);
    }

    // priority 2
    if (PropertyExists(VI_GDT_PR_MEASURE_IRANGE))
    {
        const auto measureIRange(VI.GetMeasureIRange(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_MEASURE_IRANGE, pinNo, siteNo, measureIRange);
    }

    // priority 2 inter-sample delay
    if (PropertyExists(VI_GDT_PR_MEASURE_DELAY))
    {
        const auto interSampleDelay(VI.GetMeasureDelay(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_MEASURE_DELAY, pinNo, siteNo, interSampleDelay);
    }

    // priority 1
    if (PropertyExists(VI_GDT_PR_MEASURE_SAMPLES))
    {
        const auto samplesRequested(VI.GetMeasureSamples(pin)[siteNo]);
        SetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_SAMPLES, pinNo, siteNo, samplesRequested);
    }

    // samples acquired: priority 1
    if (PropertyExists(VI_GDT_PR_MEASURE_COUNT))
    {
        UnsignedM1D measureCount(1);
        GDTTimeoutRestore timeoutRestore(pin, siteNo, (VI.GetMeasureType(pin)[siteNo] == VI_MEASURE_VDIFF || VI.GetMeasureType(pin)[siteNo] == VI_MEASURE_I_VDIFF), false);
        VI.Wait(pin); // wait for the measurement finish
        VI.ReadMeasureCount(pin, measureCount, measureCount);
        SetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_COUNT, pinNo, siteNo, measureCount[siteNo][0]);
    }

    UpdateSyncRefMeasureProperties(pin, pinNo, siteNo);

    UpdateMeasureResults(pin, pinNo, siteNo);

    UpdateDifferentialMeasurementProperties(pin, pinNo, siteNo, numPins, firstIteration);
}

namespace
{
    using std::string;
    using std::pair;
    using std::map;
    using std::vector;
    using Core::ResourceItem;
    using Core::ResourceManager;
    using Core::Resource;
    using Core::RsrcItemIter;

    // ResourceManager &rsrcMgr(ResourceManager::Reference());
    // RsrcItemRef nullRsrcItem(&(rsrcMgr.getNullResourceItem()));

}

void VI100_GDT_Instrument::getLastMeasure(PinM const &pin, const SITE site, FloatM1D &lastMV, FloatM1D &lastMI, FloatM1D &lastMVD)
{
    static FloatM1D dummyPowerLimit(1, 0.0), dummyPowerUsed(1, 0.0);

    if (isSim)
    {
        const double valueToFill((simValueMap[pin][site] == UTL_VOID_VALUE) ? 0.0 : simValueMap[pin][site]);
        lastMV [site][0] = valueToFill;
        lastMI [site][0] = valueToFill;
        lastMVD[site][0] = valueToFill;
    }
    else {
        UTL_VI_READ_POWER_STRUCT readPowerStruct(UTL_VI_READ_CHAN_LAST_MVMI_TASK, dummyPowerUsed, dummyPowerLimit, lastMV, lastMI, lastMVD);
        viPropMgr.ReadProperty(VI_PR_READ_POWER, pin, readPowerStruct);
    }
}

void VI100_GDT_Instrument::UpdateDifferentialMeasurementProperties(PinM const &pin, const int pinNo, const SITE siteNo, const int &numPins, const bool firstIteration)
{
    // priority 3 accuracy
    if (PropertyExists(VI_GDT_PR_ACCURACY))
    {
        const auto accuracy(VI.GetAccuracy(pin)[siteNo]);
        SetPropertyValueIntS(VI_GDT_PR_ACCURACY, pinNo, siteNo, accuracy);
    }

    // active RefPin
    if (PropertyExists(VI100_VI_GDT_PR_ACTIVE_REF_CHANNEL)) {
        const utl_IPinML &myIntPinML(UTL_GetInternalPinML(pin));
        const Resource &myRsrc(myIntPinML.GetFilteredTesterBusResource());
        const ResourceItem& myRsrcItem = myRsrc.getFirstResourceItem();
        const std::pair<const Core::ResourceItem*, std::string>& appliedRefPinInfo = VI100GetAppliedRefPin(myRsrcItem);
        const std::string& activeRefPinName = appliedRefPinInfo.second;

        if (activeRefPinName.size())
            SetPropertyValueStringS(VI100_VI_GDT_PR_ACTIVE_REF_CHANNEL, pinNo, siteNo, activeRefPinName.c_str());
        else
            SetPropertyValueStringS(VI100_VI_GDT_PR_ACTIVE_REF_CHANNEL, pinNo, siteNo, "N/A");
    }

    // other differential measure channel in use, once for first pin and site
    if (PropertyExists(VI100_VI_GDT_PR_DIFF_MEAS_OTHER_CHAN)) 
    {
        if (latestActivePins == pin && latestActiveSite == siteNo) {
            const utl_IPinML &myIntPinML(UTL_GetInternalPinML(pin));
            const Resource &myRsrc(myIntPinML.GetFilteredTesterBusResource());
            const ResourceItem& myRsrcItem = myRsrc.getFirstResourceItem();
            RefPinsInfo::GetInstanceNC().UpdateRefPinsInfoFromDriver(myRsrcItem);
            const RefPinsInfo::Lst& lstRefPinsInfo = RefPinsInfo::GetInstance().GetRefPinsInfo();
            // RefPinsInfo::DisplayLst(lstRefPinsInfo, "@collected lstRefPinsInfo");
            std::string selectedRefPinName = RefPinsInfo::GetInstance().GetSelectedRefPinName(myRsrcItem);

            int idx = 0;
            bool found = false;
            for (auto& v: lstRefPinsInfo) {
                LoadEnum(VI100_VI_GDT_PR_DIFF_MEAS_OTHER_CHAN, idx, v.second.c_str(), idx);
                if (!found && selectedRefPinName.size() && selectedRefPinName == v.second) 
                    found = true;
                ++idx;
            }
            if (!found) {
                SetPropertyValueStringS(VI100_VI_GDT_PR_DIFF_MEAS_OTHER_CHAN, pinNo, siteNo, ""); 
                RefPinsInfo::GetInstanceNC().GetSelectedRefPinName(myRsrcItem).clear();
            }
            else {
                SetPropertyValueStringS(VI100_VI_GDT_PR_DIFF_MEAS_OTHER_CHAN, pinNo, siteNo, selectedRefPinName.c_str()); 
                RefPinsInfo::GetInstanceNC().GetSelectedRefPinName(myRsrcItem) = selectedRefPinName;
            }
        }
    }

    //Do the same behavior with VI_GDT_PR_MEASURE_VALUE, don't update VI100_VI_GDT_PR_VDIFF_MEAS at GetProperties
    // if (PropertyExists(VI100_VI_GDT_PR_VDIFF_MEAS))
    // {
    //     static FloatM1D dummyLastMV(1, 0.0), dummyLastMI(1, 0.0);
    //     FloatM1D lastMVD(1, 0.0);
    //     getLastMeasure(pin, siteNo, dummyLastMV, dummyLastMI, lastMVD);

    //     // if lastMVD == UTL_VOID_VALUE set differential measurement to "N/A"
    //     if (lastMVD == UTL_VOID_VALUE)
    //     {
    //         SetPropertyValueStringS(VI100_VI_GDT_PR_VDIFF_MEAS, pinNo, siteNo, NOT_AVAILABLE);
    //     } else
    //     {
    //         const StringS diffVoltageResult(stringFromFloat(lastMVD[siteNo][0], 3, VOLTS));
    //         SetPropertyValueStringS(VI100_VI_GDT_PR_VDIFF_MEAS, pinNo, siteNo, diffVoltageResult);
    //     }
    // }
}

void VI100_GDT_Instrument::UpdateForcePanel(PinM const &pin, const int pinNo, const SITE siteNo)
{
    UpdateForceGeneralSection(pin, pinNo, siteNo);
    UpdateWaveformTriggerSelection(pin, pinNo, siteNo);
    UpdateForceBandwidthSection(pin, pinNo, siteNo);
    UpdateForceRailsSection(pin, pinNo, siteNo);
}

void VI100_GDT_Instrument::UpdateStaleLEDs(PinML const &pins)
{
    UTL_PROPERTY_MANAGER::StuffContext stuffer(&viPropMgr, 0, _hwType);
    utl_IPinML const ipins(UTL_GetInternalPinML(pins)); // pins and ipins should only contain vi100 resources
    if (PropertyExists(VI100_VI_GDT_PR_LED_STALE_RAIL_MAX))
    {
        BoolM1D railMaxDirtyM1D(ipins.GetNumPins());
        viPropMgr.GetPropertyInstance(VI_PR_VRAIL_MAX)->GetCacheDirty(ipins, railMaxDirtyM1D);
        SetPropertyValueBoolM1D(VI100_VI_GDT_PR_LED_STALE_RAIL_MAX, pins, railMaxDirtyM1D);
    }
    if (PropertyExists(VI100_VI_GDT_PR_LED_STALE_VFORCE))
    {
        BoolM1D vforceDirtyM1D(ipins.GetNumPins());
        viPropMgr.GetPropertyInstance(VI_PR_VFORCE)->GetCacheDirty(ipins, vforceDirtyM1D);
        SetPropertyValueBoolM1D(VI100_VI_GDT_PR_LED_STALE_VFORCE, pins, vforceDirtyM1D);
    }
    if (PropertyExists(VI100_VI_GDT_PR_LED_STALE_VCLAMP_HI))
    {
        BoolM1D vclampHiDirtyM1D(ipins.GetNumPins());
        viPropMgr.GetPropertyInstance(VI_PR_VCLAMP_MAX)->GetCacheDirty(ipins, vclampHiDirtyM1D);
        SetPropertyValueBoolM1D(VI100_VI_GDT_PR_LED_STALE_VCLAMP_HI, pins, vclampHiDirtyM1D);
    }
}

void VI100_GDT_Instrument::UpdateForceGeneralSection(PinM const &pin, const int pinNo, const SITE siteNo)
{
    // priority 1
    if (PropertyExists(VI_GDT_PR_COMP_AMMETER))
    {
        const auto ammeterCompensationState(VI.GetAmmeterCompensationState(pin)[siteNo]); // display the cached value from VI.SetAmmeterCompensationState(), but hw state is always disabled in FI mode
        SetPropertyValueBoolS(VI_GDT_PR_COMP_AMMETER, pinNo, siteNo, ammeterCompensationState);
    }

    // priority 1 : removed Gate support
    if (PropertyExists(VI_GDT_PR_GATE_STATE))
    {
        const auto gateState(VI.GetGateState(pin)[siteNo]);
        SetPropertyValueIntS(VI_GDT_PR_GATE_STATE, pinNo, siteNo, gateState);
    }

    // priority 1
    const auto forceType(VI.GetForceType(pin)[siteNo]);
    if (forceType == VI_FORCE_I)
    {
        SetPropertyValueBoolS(VI100_VI_GDT_PR_FORCE_TYPE_CURRENT, pinNo, siteNo, true); // current
        SetPropertyValueBoolS(VI_GDT_PR_FORCE_TYPE, pinNo, siteNo, false); // voltage
    } else
    {
        SetPropertyValueBoolS(VI100_VI_GDT_PR_FORCE_TYPE_CURRENT, pinNo, siteNo, false); // current
        SetPropertyValueBoolS(VI_GDT_PR_FORCE_TYPE, pinNo, siteNo, true); // voltage
    }

    // priority 1
    if (PropertyExists(VI_GDT_PR_VFORCE))
    {
        const auto forceVvalue(VI.GetForceV(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_VFORCE, pinNo, siteNo, forceVvalue);
    }

    // priority 1
    if (PropertyExists(VI_GDT_PR_VFORCE_RANGE))
    {
        const auto forceVrange(VI.GetForceVRange(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_VFORCE_RANGE, pinNo, siteNo, forceVrange);
    }

    // priority 1
    if (PropertyExists(VI_GDT_PR_ICLAMP_MAX))
    {
        const auto clampImax(VI.GetClampImax(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_ICLAMP_MAX, pinNo, siteNo, clampImax);
    }

    // priority 1
    if (PropertyExists(VI_GDT_PR_ICLAMP_MIN))
    {
        const auto clampImin(VI.GetClampImin(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_ICLAMP_MIN, pinNo, siteNo, clampImin);
    }

    // priority 2
    if (PropertyExists(VI_GDT_PR_IFORCE))
    {
        const auto forceIvalue(VI.GetForceI(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_IFORCE, pinNo, siteNo, forceIvalue);
    }

    // priority 2
    if (PropertyExists(VI_GDT_PR_IFORCE_RANGE))
    {
        const auto forceIrange(VI.GetForceIRange(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_IFORCE_RANGE, pinNo, siteNo, forceIrange);
    }

    // priority 2
    if (PropertyExists(VI_GDT_PR_VCLAMP_MAX))
    {
        const auto clampVmax(VI.GetClampVmax(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_VCLAMP_MAX, pinNo, siteNo, clampVmax);
    }

    // priority 2
    if (PropertyExists(VI_GDT_PR_VCLAMP_MIN))
    {
        const auto clampVmin(VI.GetClampVmin(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_VCLAMP_MIN, pinNo, siteNo, clampVmin);
    }

}

void VI100_GDT_Instrument::UpdateSyncRefSourceProperties(PinM const &pin, const int pinNo, const SITE siteNo)
{
    // priority 3: triggers
    const auto sourceStartOnOff(VI.GetSourceTriggerConnectState(pin, VI_TRIGGER_START));
    const auto sourceStartName(VI.GetSourceTriggerSyncRef(pin, VI_TRIGGER_START));
    const auto sourceStepOnOff(VI.GetSourceTriggerConnectState(pin, VI_TRIGGER_STEP));
    const auto sourceStepName(VI.GetSourceTriggerSyncRef(pin, VI_TRIGGER_STEP));

    SetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_START_STATE, pinNo, siteNo, sourceStartOnOff[siteNo]);
    SetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pinNo, siteNo, sourceStartName);
    SetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_STEP_STATE, pinNo, siteNo, sourceStepOnOff[siteNo]);
    SetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pinNo, siteNo, sourceStepName);
}

void VI100_GDT_Instrument::UpdateWaveformProperties(PinM const &pin, const int pinNo, const SITE siteNo)
{
    auto setPreparedWaveformBoxToDefault = [&pinNo, &siteNo, this] () {
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFNAME , pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFRANGE, pinNo, siteNo, NOT_AVAILABLE);
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFRATE , pinNo, siteNo, NOT_AVAILABLE);
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFLOOP , pinNo, siteNo, NOT_AVAILABLE);   
        SetPropertyValueStringS(VI100_VI_GDT_PR_TRIGGER_PREPARED_SYNCREF, pinNo, siteNo, "");       
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_MINLEVEL, pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_MAXLEVEL, pinNo, siteNo, "");
    };

    auto doClearLoadedWFList = [this]() {
        const StringS1D wfnameclrlist(0);
        LoadEnums(VI_GDT_PR_WAVEFORM_NAME, wfnameclrlist);
    };

    auto setLoadedWaveformBoxToDefault = [&pinNo, &siteNo, &doClearLoadedWFList, this] (bool clearLoadedWFList=false) {
        SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_RANGE, pinNo, siteNo, NOT_AVAILABLE);
        SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, pinNo, siteNo, NOT_AVAILABLE);   
        SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_LOOP_COUNT,  pinNo, siteNo, NOT_AVAILABLE);                
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_WAVEFORMTYPE, pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STARTLEVEL  , pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STOPLEVEL   , pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_FORCETYPE   , pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SAMPLES     , pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE, pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_OFFSET,    pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_PHASE,     pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY, pinNo, siteNo, "");        
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX      , pinNo, siteNo, "");
        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT       , pinNo, siteNo, "");
        SetPropertyValueIntS(VI100_VI_GDT_PR_WAVEFORM_DEFINED_NUMBERS, pinNo, siteNo, 0);

        if (clearLoadedWFList == true) {
            doClearLoadedWFList();
        }
    };

    if(PropertyExists(VI_GDT_PR_WAVEFORM_NAME)) {
        const utl_IPinML &myIntPinML(UTL_GetInternalPinML(pin));
        const Resource &myRsrc(myIntPinML.GetFilteredTesterBusResource());
        const ResourceItem &myRsrcItem = myRsrc.getFirstResourceItem();
        const utl_PinSRec& pinSRec = *myIntPinML.Begin();
        UTL_DSP_WAVEFORM *preparedwf = VI100GetPreparedWf(pinSRec);
        bool foundSelectedWf(false);

        // Loaded WF Box: show loaded waveform information
        if (latestActivePins != pin) {
            setLoadedWaveformBoxToDefault();
        }
        else {
            const auto loadedWfList = VI100GetLoadedWf(myRsrcItem);

            if (loadedWfList.size() == 0) {
                _selectedWfName = "";       
                setLoadedWaveformBoxToDefault(true);
                setPreparedWaveformBoxToDefault();
            }
            else {
                const unsigned consumed = VI100GetConsumedRAM(myRsrcItem);
                SetPropertyValueIntS(VI100_VI_GDT_PR_WAVEFORM_MEM_CONSUMED, pinNo, siteNo, consumed);

                //apply the prepared waveform as the selected one if user not choosed before
                if ((_selectedWfName == "") && (nullptr != preparedwf)){
                    _selectedWfName = preparedwf->GetName();
                }

                unsigned idx(0);
                UTL_DSP_WAVEFORM *selectedWfObj = nullptr;
                //clear it before loading the new one.
                doClearLoadedWFList();
                for (auto &wf : loadedWfList) {
                    LoadEnum(VI_GDT_PR_WAVEFORM_NAME, idx, wf->GetName(), idx);
                    if (_selectedWfName != "" && _selectedWfName == wf->GetName()) {
                        SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, pinNo, siteNo, _selectedWfName); 
                        foundSelectedWf = true;       
                        selectedWfObj = wf;
                    }
                    idx++;
                }            

                SetPropertyValueIntS(VI100_VI_GDT_PR_WAVEFORM_DEFINED_NUMBERS, pinNo, siteNo, loadedWfList.size());
     
                // cannot find the user selected waveform, clear loaded waveform box
                if (false == foundSelectedWf) {
                    _selectedWfName = "";
                    setLoadedWaveformBoxToDefault();
                } 
                else {
                    const auto forceType(VI.GetWaveformForceType(_selectedWfName));
                    const bool isForceV(VI.GetWaveformForceType(_selectedWfName) == VI_FORCE_V);
                    const auto waveformRange(selectedWfObj->GetIsRangeSetByUser() ? stringFromFloat(selectedWfObj->GetRange()[siteNo], 6, "") : StringS(NOT_AVAILABLE));
                    const auto waveformRate(selectedWfObj->GetSampleRate());
                    const auto waveformLoop(selectedWfObj->GetLoopCount());
                    const bool isSelectionUsed = selectedWfObj->GetIsSelectionUsed();
                    const unsigned wfSamples = VI.GetWaveformSamples(_selectedWfName)[siteNo];
                    const unsigned wfSelectedOffset = (isSelectionUsed) ? selectedWfObj->GetSelectionStartOffset()[siteNo] : UnsignedS(0);
                    const unsigned wfSelectedCount = (isSelectionUsed) ? selectedWfObj->GetSelectionCount()[siteNo] : UnsignedS(0);

                    // selected offset/samples is editable only if arbitrary waveform data available
                    // sample rate is fixed for sine waveform only
                    const VI_WAVEFORM_TYPE wfType = VI.GetWaveformType(_selectedWfName);                    
                    SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_RANGE, pinNo, siteNo, waveformRange); 
                    const auto isEditableSampleRate((wfType == VI_WAVEFORM_SINE) ? READ_ONLY : WRITEABLE);
                    SetPropertyEditable(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, isEditableSampleRate);
                    SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, pinNo, siteNo, stringFromFloat(waveformRate[siteNo], 6, "")); 
                    SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_LOOP_COUNT, pinNo, siteNo, stringFromFloat(waveformLoop[siteNo], 6, ""));
                    if (isSelectionUsed) {
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, pinNo, siteNo, stringFromFloat(wfSelectedOffset, 6, ""));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, pinNo, siteNo, stringFromFloat(wfSelectedCount, 5, ""));
                    }
                    else {
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, pinNo, siteNo, "");
                    }

                    switch (wfType) {
                    case VI_WAVEFORM_TRIANGLE: {
                        const auto startL(VI.GetTriangleWaveformStartLevel(_selectedWfName));
                        const auto stopL(VI.GetTriangleWaveformPeakLevel(_selectedWfName));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_WAVEFORMTYPE, pinNo, siteNo, "Triangle");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_FORCETYPE   , pinNo, siteNo, isForceV ? "VI_FORCE_V" : "VI_FORCE_I");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STARTLEVEL  , pinNo, siteNo, stringFromFloat(startL[siteNo], 3, isForceV ? VOLTS: AMPERES));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STOPLEVEL   , pinNo, siteNo, stringFromFloat(stopL[siteNo], 3, isForceV ? VOLTS: AMPERES));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SAMPLES     , pinNo, siteNo, stringFromFloat(wfSamples, 5, ""));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE,    pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_OFFSET,       pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_PHASE,        pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY,    pinNo, siteNo, "");                        
                        break;
                    }
                    case VI_WAVEFORM_RAMP: {
                        const auto startL(VI.GetRampWaveformStartLevel(_selectedWfName));
                        const auto stopL(VI.GetRampWaveformStopLevel(_selectedWfName));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_WAVEFORMTYPE , pinNo, siteNo, "Ramp");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_FORCETYPE    , pinNo, siteNo, isForceV ? "VI_FORCE_V" : "VI_FORCE_I");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STARTLEVEL   , pinNo, siteNo, stringFromFloat(startL[siteNo], 3, isForceV ? VOLTS: AMPERES));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STOPLEVEL    , pinNo, siteNo, stringFromFloat(stopL[siteNo], 3, isForceV ? VOLTS: AMPERES));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SAMPLES      , pinNo, siteNo, stringFromFloat(wfSamples, 5, ""));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE,    pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_OFFSET,       pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_PHASE,        pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY,    pinNo, siteNo, "");                              
                        break;
                    }
                    case VI_WAVEFORM_ARBITRARY : {
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_WAVEFORMTYPE , pinNo, siteNo, "Arbitrary");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_FORCETYPE    , pinNo, siteNo, isForceV ? "VI_FORCE_V" : "VI_FORCE_I");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STARTLEVEL   , pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STOPLEVEL    , pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SAMPLES      , pinNo, siteNo, stringFromFloat(wfSamples, 5, ""));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE,    pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_OFFSET,       pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_PHASE,        pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY,    pinNo, siteNo, "");
                        break;
                    }
                    case VI_WAVEFORM_SINE : {
                        const FloatM amplitude(VI.GetSineWaveformAmplitude(_selectedWfName));
                        const FloatM offset(VI.GetSineWaveformOffset(_selectedWfName));
                        const FloatM phase(VI.GetSineWaveformPhase(_selectedWfName));
                        const FloatM frequency(VI.GetSineWaveformFrequency(_selectedWfName));

                        SetPropertyEditable(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, READ_ONLY); // sine waveform fixed sample rate = frequency * samples
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_WAVEFORMTYPE , pinNo, siteNo, "Sine");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_FORCETYPE    , pinNo, siteNo, isForceV ? "VI_FORCE_V" : "VI_FORCE_I");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STARTLEVEL   , pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_STOPLEVEL    , pinNo, siteNo, "");
                        SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SAMPLES      , pinNo, siteNo, stringFromFloat(wfSamples, 5, ""));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE, pinNo, siteNo, stringFromFloat(amplitude[siteNo], 3, isForceV ? VOLTS: AMPERES));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_OFFSET,    pinNo, siteNo, stringFromFloat(offset[siteNo], 3, isForceV ? VOLTS: AMPERES));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_PHASE,     pinNo, siteNo, stringFromFloat(phase[siteNo], 3, "rad"));
                        SetPropertyValueStringS(VI100_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY, pinNo, siteNo, stringFrequency(frequency[siteNo]));
                        break;
                    }                    
                    default:
                        break;
                    }
                }   
            }
        }

        // Last Prepared Box: show prepared waveform information
        if (nullptr == preparedwf) {
            setPreparedWaveformBoxToDefault();
        }   
        else {
            const StringS preparedWfName(preparedwf->GetName());
            const bool isForceV(VI.GetWaveformForceType(preparedWfName) == VI_FORCE_V);            
            const bool isSelectionUsed = preparedwf->GetIsSelectionUsed();
            const unsigned wfSelectedOffset = (isSelectionUsed) ? preparedwf->GetSelectionStartOffset()[siteNo] : UnsignedS(0);
            const unsigned wfSelectedCount = (isSelectionUsed) ? preparedwf->GetSelectionCount()[siteNo] :UnsignedS(0);
            const auto preparedWfInfo(VI100GetPreparedWfInfo(pinSRec, wfSelectedOffset, wfSelectedCount));

            SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFNAME, pinNo, siteNo, preparedwf->GetName());      
            SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFRANGE, pinNo, siteNo, stringFromFloat(std::get<2>(preparedWfInfo), 6, "")); 
            SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFRATE, pinNo, siteNo, stringFromFloat(std::get<1>(preparedWfInfo), 6, "")); 
            SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_WFLOOP, pinNo, siteNo, stringFromFloat(std::get<0>(preparedWfInfo), 6, ""));     
            SetPropertyValueStringS(VI100_VI_GDT_PR_TRIGGER_PREPARED_SYNCREF, pinNo, siteNo, std::get<3>(preparedWfInfo)); 
            
            const double minLevel = std::get<4>(preparedWfInfo);
            const double maxLevel = std::get<5>(preparedWfInfo);
            if (minLevel != UTL_VOID_VALUE)
                SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_MINLEVEL, pinNo, siteNo, stringFromFloat(minLevel, 6, isForceV ? VOLTS: AMPERES));
            else
                SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_MINLEVEL, pinNo, siteNo, "");

            if (maxLevel != UTL_VOID_VALUE)
                SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_MAXLEVEL, pinNo, siteNo, stringFromFloat(maxLevel, 6, isForceV ? VOLTS: AMPERES));
            else
                SetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_PREPARED_MAXLEVEL, pinNo, siteNo, "");
        }
    }   
}

void VI100_GDT_Instrument::UpdateWaveformTriggerSelection(PinM const &pin, const int pinNo, const SITE siteNo)
{
    UpdateSyncRefSourceProperties(pin, pinNo, siteNo);
    UpdateWaveformProperties(pin, pinNo, siteNo);
}

namespace
{
    using std::numeric_limits;
    constexpr double bandwidthEnums[] = { 5e3, 10e3, 20e3, 40e3, 80e3, 160e3, 320e3, 640e3 };
    constexpr int NUMBER_OF_BANDWIDTHS = sizeof bandwidthEnums;
    constexpr int LAST_FORCE_VOLTAGE_BANDWIDTH(5);
    constexpr auto infinity(numeric_limits<double>::infinity());
    constexpr auto negativeInfinity(-numeric_limits<double>::infinity());
    int getBandwidthEnum(const double bandwidth, const bool forceVrestricted)
    {
        using std::nextafter;
        int resultValue(0);
        for (auto &bandwidthEnumItr : bandwidthEnums)
            if ((bandwidthEnumItr >= nextafter(bandwidth, negativeInfinity)) && (bandwidthEnumItr <= nextafter(bandwidth, infinity)))
                break;
            else ++resultValue;

        if (forceVrestricted && (resultValue > LAST_FORCE_VOLTAGE_BANDWIDTH)) resultValue = LAST_FORCE_VOLTAGE_BANDWIDTH;
        return resultValue;
    }

    FloatM getBandwidthFloatFromEnum(IntM& indexes, const bool isForceVoltageType)
    {
        FloatM result;

        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter(savedSites.Begin()); !siteIter.End(); ++siteIter)
        {
            const SITE siteNo(siteIter.GetValue());
            if ((isForceVoltageType && (indexes[siteNo] > LAST_FORCE_VOLTAGE_BANDWIDTH)) || (indexes[siteNo] >= NUMBER_OF_BANDWIDTHS))
            {
                indexes[siteNo] = LAST_FORCE_VOLTAGE_BANDWIDTH;
            }
            result[siteNo] = bandwidthEnums[indexes[siteNo]];
        }
        
        return result;
    }
}

// priority 1 from gdtApiMapping.xlsx
void VI100_GDT_Instrument::UpdateForceBandwidthSection(PinM const &pin, const int pinNo, const SITE siteNo)
{
    // update bandwidth frequency: priority 1
    if (PropertyExists(VI_GDT_PR_COMP_BW_FREQ))
    {
        const auto bandwidthFrequency(VI.GetBandwidth(pin)[siteNo]);
        const auto forceTypeIsVoltage(VI.GetForceType(pin)[siteNo] == VI_FORCE_V);
        const int bandwidthEnum(getBandwidthEnum(bandwidthFrequency, forceTypeIsVoltage));
        SetPropertyValueIntS(VI_GDT_PR_COMP_BW_FREQ, pinNo, siteNo, bandwidthEnum);
    }

    // update bandwidth compensation type: priority 1
    if (PropertyExists(VI_GDT_PR_COMP_BW_TYPE))
    {
        const auto bandwidthCompensationType(VI.GetCompensationVType(pin)[siteNo]);
        SetPropertyValueIntS(VI_GDT_PR_COMP_BW_TYPE, pinNo, siteNo, bandwidthCompensationType);
    }

    // update bandwidth capacitive load: priority 1
    if (PropertyExists(VI_GDT_PR_COMP_BW_CLOAD))
    {
        const auto bandwidthCapacitiveLoad(VI.GetCompensationVCload(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_COMP_BW_CLOAD, pinNo, siteNo, bandwidthCapacitiveLoad);
    }
}

void VI100_GDT_Instrument::UpdateForceRailsSection(PinM const &pin, const int pinNo, const SITE siteNo)
{
    // update upper rail: priority 1
    if (PropertyExists(VI_GDT_PR_RAILS_UPPER))
    {
        const auto upperRail(VI.GetRailVmax(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_RAILS_UPPER, pinNo, siteNo, upperRail);
    }

    // update lower rail: priority 1
    if (PropertyExists(VI_GDT_PR_RAILS_LOWER))
    {
        const auto lowerRail(VI.GetRailVmin(pin)[siteNo]);
        SetPropertyValueFloatS(VI_GDT_PR_RAILS_LOWER, pinNo, siteNo, lowerRail);
    }

    // update rails mode: priority 1
    if (PropertyExists(VI_GDT_PR_RAILS_MODE))
    {
        int railsMode(static_cast<int>(VI.GetRailsMode(pin)[siteNo]));
        const auto autoRailsState(VI.GetAutoRailsState(pin)[siteNo]);
        if (railsMode == UTL_VOID_VALUE)
            railsMode = static_cast<VIRailsModeS>(RAILS_NA);
        SetPropertyValueIntS(VI_GDT_PR_RAILS_MODE, pinNo, siteNo, autoRailsState == true ? AUTO_RAILS_ENABLED : static_cast<VIRailsModeS>(railsMode));
    }
}

void VI100_GDT_Instrument::UpdateKelvinTestProperties(PinM const &pin, const int pinNo, const SITE siteNo)
{
    //VI100_VI_GDT_PR_ALARM_KELVIN_IVAL     , "Kelvin_Iforce"     
    //VI100_VI_GDT_PR_ALARM_KELVIN_RVAL     , "Kelvin_Rload"     
    //VI100_VI_GDT_PR_ALARM_KELVIN_TVAL     , "Kelvin_Settling"     
    //VI100_VI_GDT_PR_ALARM_KELVIN_M1VAL    , "Kelvin_MV_HighLow"    
    //VI100_VI_GDT_PR_ALARM_KELVIN_M2VAL    , "Kelvin_MV_High"    
    //VI100_VI_GDT_PR_ALARM_KELVIN_HS_STATUS, "Kelvin_HS_result"
    //VI100_VI_GDT_PR_ALARM_KELVIN_LS_STATUS, "Kelvin_LS_result"
    auto GetStatusStr = [](const TM_RESULT& val) -> const StringS& {
        static const StringS& good("Good");
        static const StringS& bad("Bad");
        static const StringS& unknown("Unknown");
        return 
            val == TM_PASS ? good :
            val == TM_FAIL ? bad  :
                             unknown;
    };
    // Get From driver cache to compare
    constexpr int numPins = 1; //The number of pins is ONE in GDT operation.
    FloatM1D lastIforce(numPins);   // values returned to caller
    FloatM1D lastRload(numPins);
    FloatM1D lastSettlingDelay(numPins);
    VITestKelvinPathM1D lastTestKelvinPath(numPins);
    FloatM1D lastResultMVHighLow(numPins);
    FloatM1D lastResultMVHigh(numPins);
    TMResultM1D lastResultHigh(numPins);
    TMResultM1D lastResultLow(numPins);
    FloatM1D lastTimeStamp(numPins);

    bool userIVal(false), userRVal(false), userTVal(false), userPath(false);

    UTL_VI_READ_TEST_KELVIN_INFO_STRUCT readTestKelvinInfoStruct(lastIforce, lastRload, lastSettlingDelay, lastTestKelvinPath, lastResultMVHighLow, lastResultMVHigh, lastResultHigh, lastResultLow, lastTimeStamp);
    viPropMgr.ReadProperty(VI_PR_READ_TEST_KELVIN_INFO, pin, readTestKelvinInfoStruct);
    double lastKelvinTimeStamp(lastTimeStamp[siteNo][0]);

    // User input is newer
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_IVAL )) {
        Val_TimeStamp<FloatM> IValStruct = kelvinTestCells.IVal[pin];
        if (IValStruct.timeStamp[siteNo] >= lastKelvinTimeStamp) {
            userIVal = true;
            SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_IVAL , pinNo, siteNo, getFloatUnisonStr(IValStruct.value[siteNo], AMPERES));
        }
        else
            SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_IVAL , pinNo, siteNo, getFloatUnisonStr(lastIforce[siteNo][0], AMPERES));
    }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_RVAL )) {
        Val_TimeStamp<FloatM> RValStruct = kelvinTestCells.rVal[pin];
        if (RValStruct.timeStamp[siteNo] >= lastKelvinTimeStamp)  {
            userRVal = true;
            SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_RVAL , pinNo, siteNo, getFloatUnisonStr(RValStruct.value[siteNo], "Ohm")); 
        }
        else
            SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_RVAL , pinNo, siteNo, getFloatUnisonStr(lastRload[siteNo][0], "Ohm"));
    }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_TVAL )) {
         Val_TimeStamp<FloatS> TValStruct = kelvinTestCells.tVal[pin];
        if (TValStruct.timeStamp[siteNo] >= lastKelvinTimeStamp) {
            userTVal = true;
            SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_TVAL , pinNo, siteNo, getFloatUnisonStr(TValStruct.value, SECONDS));
        }
        else
            SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_TVAL , pinNo, siteNo, getFloatUnisonStr(lastSettlingDelay[siteNo][0], SECONDS));
    }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_PATH )) {
        int lastPath;
        Val_TimeStamp<IntS> pathValStruct = kelvinTestCells.PathVal[pin];
        userPath = (pathValStruct.timeStamp[siteNo] >= lastKelvinTimeStamp) ? true : false;
        lastPath = userPath ? pathValStruct.value : lastTestKelvinPath[siteNo][0];
        if (lastPath == VI_TEST_KELVIN_DEFAULT || lastPath == VI_TEST_KELVIN_HIGHLOW || lastPath == VI_TEST_KELVIN_HIGH)
            SetPropertyValueIntS(VI100_VI_GDT_PR_ALARM_KELVIN_PATH, pinNo, siteNo, lastPath); 
        else
            SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_PATH, pinNo, siteNo, "");
    }

    if (userIVal || userRVal || userTVal || userPath) {
        if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_M1VAL)) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_M1VAL, pinNo, siteNo, getFloatUnisonStr(kelvinTestCells.M1Val[pin][siteNo], VOLTS))  ; }
        if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_M2VAL)) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_M2VAL, pinNo, siteNo, getFloatUnisonStr(kelvinTestCells.M2Val[pin][siteNo], VOLTS))  ; }
        if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_HS_STATUS)) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_HS_STATUS, pinNo, siteNo, GetStatusStr(kelvinTestCells.HSStatus[pin][siteNo]))  ; }
        if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_LS_STATUS)) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_LS_STATUS, pinNo, siteNo, GetStatusStr(kelvinTestCells.LSStatus[pin][siteNo]))  ; }
    }
    else {
        if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_M1VAL)) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_M1VAL, pinNo, siteNo, getFloatUnisonStr(lastResultMVHighLow[siteNo][0], VOLTS))  ; }
        if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_M2VAL)) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_M2VAL, pinNo, siteNo, getFloatUnisonStr(lastResultMVHigh[siteNo][0], VOLTS))  ; }
        if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_HS_STATUS)) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_HS_STATUS, pinNo, siteNo, GetStatusStr(lastResultHigh[siteNo][0]))  ; }
        if (PropertyExists(VI100_VI_GDT_PR_ALARM_KELVIN_LS_STATUS)) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_KELVIN_LS_STATUS, pinNo, siteNo, GetStatusStr(lastResultLow[siteNo][0]))  ; }        
    }
}

void VI100_GDT_Instrument::UpdateAlarmProperties(PinM const &pin, const int pinNo, const SITE siteNo, const IntM1D& alarmVal)
{
    //alarm masking
    UnsignedM alarmMask;
    UnsignedM alarmUnmask;
    VI.ManageAlarms(pin, VI_ALARM_ACTION_GET_MASKING, alarmMask, alarmUnmask);
    const unsigned maskedVal = alarmMask[siteNo];
    const bool mask_CLAMP_MAX         = (maskedVal & VI_ALARM_CLAMP_MAX        ); 
    const bool mask_CLAMP_MIN         = (maskedVal & VI_ALARM_CLAMP_MIN        ); 
    const bool mask_OVERCURRENT       = (maskedVal & VI_ALARM_OVERCURRENT      ); 
    const bool mask_KELVIN_HIGH       = (maskedVal & VI_ALARM_KELVIN_HIGH      ); 
    const bool mask_KELVIN_LOW        = (maskedVal & VI_ALARM_KELVIN_LOW       ); 
    const bool mask_GATE              = (maskedVal & VI_ALARM_GATE             ); 
    const bool mask_MEASURE_OVERFLOW  = (maskedVal & VI_ALARM_MEASURE_OVERFLOW ); 
    const bool mask_MEASURE_UNDERFLOW = (maskedVal & VI_ALARM_MEASURE_UNDERFLOW); 
    const bool mask_SOURCE_TRIGGER    = (maskedVal & VI_ALARM_SOURCE_TRIGGER   ); 
    const bool mask_MEASURE_TRIGGER   = (maskedVal & VI_ALARM_MEASURE_TRIGGER  ); 
    const bool mask_TEMP              = (maskedVal & VI_ALARM_TEMP             ); 
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMAX    )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMAX    , pinNo, siteNo, mask_CLAMP_MAX        ); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMIN    )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMIN    , pinNo, siteNo, mask_CLAMP_MIN        ); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_OVERCURRENT )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_OVERCURRENT , pinNo, siteNo, mask_OVERCURRENT      ); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_HI   )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_HI   , pinNo, siteNo, mask_KELVIN_HIGH      ); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_LO   )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_LO   , pinNo, siteNo, mask_KELVIN_LOW       ); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_MEAS_OVF    )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_MEAS_OVF    , pinNo, siteNo, mask_MEASURE_OVERFLOW ); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_MEAS_UNF    )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_MEAS_UNF    , pinNo, siteNo, mask_MEASURE_UNDERFLOW); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_SRC_TRIGGER )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_SRC_TRIGGER , pinNo, siteNo, mask_SOURCE_TRIGGER   ); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_MEAS_TRIGGER)) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_MEAS_TRIGGER, pinNo, siteNo, mask_MEASURE_TRIGGER  ); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_MASK_TEMPERATURE )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_MASK_TEMPERATURE , pinNo, siteNo, mask_TEMP             ); }

    
    //alarm led: if masked, it's false;
    unsigned alarm = alarmVal[siteNo][pinNo];   
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_CLAMPMAX    )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_CLAMPMAX    , pinNo, siteNo, (!mask_CLAMP_MAX         ? (alarm & VI_ALARM_CLAMP_MAX         ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_CLAMPMIN    )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_CLAMPMIN    , pinNo, siteNo, (!mask_CLAMP_MIN         ? (alarm & VI_ALARM_CLAMP_MIN         ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_OVERCURRENT )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_OVERCURRENT , pinNo, siteNo, (!mask_OVERCURRENT       ? (alarm & VI_ALARM_OVERCURRENT       ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_KELVIN_HI   )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_KELVIN_HI   , pinNo, siteNo, (!mask_KELVIN_HIGH       ? (alarm & VI_ALARM_KELVIN_HIGH       ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_KELVIN_LO   )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_KELVIN_LO   , pinNo, siteNo, (!mask_KELVIN_LOW        ? (alarm & VI_ALARM_KELVIN_LOW        ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_GATE        )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_GATE        , pinNo, siteNo, (!mask_GATE              ? (alarm & VI_ALARM_GATE              ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_OVF    )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_OVF    , pinNo, siteNo, (!mask_MEASURE_OVERFLOW  ? (alarm & VI_ALARM_MEASURE_OVERFLOW  ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_UNF    )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_UNF    , pinNo, siteNo, (!mask_MEASURE_UNDERFLOW ? (alarm & VI_ALARM_MEASURE_UNDERFLOW ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_SRC_TRIGGER )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_SRC_TRIGGER , pinNo, siteNo, (!mask_SOURCE_TRIGGER    ? (alarm & VI_ALARM_SOURCE_TRIGGER    ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_TRIGGER)) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_MEAS_TRIGGER, pinNo, siteNo, (!mask_MEASURE_TRIGGER   ? (alarm & VI_ALARM_MEASURE_TRIGGER   ): false)); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_DETECTED_TEMPERATURE )) { SetPropertyValueBoolS(VI100_VI_GDT_PR_ALARM_DETECTED_TEMPERATURE , pinNo, siteNo, (!mask_TEMP              ? (alarm & VI_ALARM_TEMP              ): false)); }

    //alarm condition (dlog): if masked, it's false;
    static const StringM dlogEmpty = "";
    StringM dlog_CLAMP_MAX        ; 
    StringM dlog_CLAMP_MIN        ; 
    StringM dlog_GATE             ; 
    StringM dlog_MEASURE_OVERFLOW ; 
    StringM dlog_MEASURE_UNDERFLOW; 
    StringM dlog_SOURCE_TRIGGER   ; 
    StringM dlog_MEASURE_TRIGGER  ; 
    StringM dlog_TEMP             ; 
    if (!mask_CLAMP_MAX        ) VI.ManageAlarms(pin, VI_ALARM_ACTION_GET_DLOG_STR, VI_ALARM_CLAMP_MAX        , dlog_CLAMP_MAX        );
    if (!mask_CLAMP_MIN        ) VI.ManageAlarms(pin, VI_ALARM_ACTION_GET_DLOG_STR, VI_ALARM_CLAMP_MIN        , dlog_CLAMP_MIN        );
    if (!mask_GATE             ) VI.ManageAlarms(pin, VI_ALARM_ACTION_GET_DLOG_STR, VI_ALARM_GATE             , dlog_GATE             );
    if (!mask_MEASURE_OVERFLOW ) VI.ManageAlarms(pin, VI_ALARM_ACTION_GET_DLOG_STR, VI_ALARM_MEASURE_OVERFLOW , dlog_MEASURE_OVERFLOW );
    if (!mask_MEASURE_UNDERFLOW) VI.ManageAlarms(pin, VI_ALARM_ACTION_GET_DLOG_STR, VI_ALARM_MEASURE_UNDERFLOW, dlog_MEASURE_UNDERFLOW);
    if (!mask_SOURCE_TRIGGER   ) VI.ManageAlarms(pin, VI_ALARM_ACTION_GET_DLOG_STR, VI_ALARM_SOURCE_TRIGGER   , dlog_SOURCE_TRIGGER   );
    if (!mask_MEASURE_TRIGGER  ) VI.ManageAlarms(pin, VI_ALARM_ACTION_GET_DLOG_STR, VI_ALARM_MEASURE_TRIGGER  , dlog_MEASURE_TRIGGER  );
    if (!mask_TEMP             ) VI.ManageAlarms(pin, VI_ALARM_ACTION_GET_DLOG_STR, VI_ALARM_TEMP             , dlog_TEMP             );

    if (PropertyExists(VI100_VI_GDT_PR_ALARM_CONDITION_CLAMPMAX    )) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_CONDITION_CLAMPMAX    , pinNo, siteNo, dlog_CLAMP_MAX        [siteNo]); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_CONDITION_CLAMPMIN    )) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_CONDITION_CLAMPMIN    , pinNo, siteNo, dlog_CLAMP_MIN        [siteNo]); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_CONDITION_GATE        )) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_CONDITION_GATE        , pinNo, siteNo, dlog_GATE             [siteNo]); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_OVF    )) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_OVF    , pinNo, siteNo, dlog_MEASURE_OVERFLOW [siteNo]); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_UNF    )) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_UNF    , pinNo, siteNo, dlog_MEASURE_UNDERFLOW[siteNo]); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_CONDITION_SRC_TRIGGER )) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_CONDITION_SRC_TRIGGER , pinNo, siteNo, dlog_SOURCE_TRIGGER   [siteNo]); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_TRIGGER)) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_CONDITION_MEAS_TRIGGER, pinNo, siteNo, dlog_MEASURE_TRIGGER  [siteNo]); }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_CONDITION_TEMPERATURE )) {SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_CONDITION_TEMPERATURE , pinNo, siteNo, dlog_TEMP             [siteNo]); }

    //LB_PRESET and HVAUTHZD
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    const utl_IPinML &myIntPinML(UTL_GetInternalPinML(pin));
    const Resource &myRsrc(myIntPinML.GetFilteredTesterBusResource());
    const ResourceItem &myRsrcItem = myRsrc.getFirstResourceItem();
    const unsigned valVicStat = VI100GetAlarmUpdatedVicStat(myRsrcItem);
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_STATUS_LB_PRESENT)) {
        const char *pstrV = (valVicStat & VIC_STAT_LB_PRESENT) ? "LB Present" : "LB Not Present";
        SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_STATUS_LB_PRESENT , pinNo, siteNo, pstrV);
    }
    if (PropertyExists(VI100_VI_GDT_PR_ALARM_STATUS_HVAUTHZD)) {
        const char *pstrV = (valVicStat & VIC_STAT_HVAUTHZD) ? "HV Allowed" : "HV Not Allowed";
        SetPropertyValueStringS(VI100_VI_GDT_PR_ALARM_STATUS_HVAUTHZD , pinNo, siteNo, pstrV);
    }
    
}

namespace
{
    const bool isUtlVoid(const double &value)
    {
        using std::nextafter;
        static const auto oneOverUtlVoid( nextafter(UTL_VOID_VALUE, infinity) );
        static const auto oneUnderUtlVoid( nextafter(UTL_VOID_VALUE, negativeInfinity) );
        return ( value < oneOverUtlVoid ) && ( value > oneUnderUtlVoid );
    }



    // neccessary to convert UTL_VOID_VALUE to the StringS "UTL_VOID"
    const StringS getSimStr(const double &simValue, const VI_MEASURE_TYPE measureType)
    {
        StringS simValueStr("");
        if ( isUtlVoid(simValue) ) simValueStr = "UTL_VOID";
        else
        {
            if (measureType == VI_MEASURE_I) simValueStr = stringFromFloat(simValue, 3, AMPERES);
            else                             simValueStr = stringFromFloat(simValue, 3, VOLTS);
        }

        return simValueStr;
    }
    const StringS getFloatUnisonStr(const double &val, const char *unit)
    {
        StringS retStr("");
        if ( isUtlVoid(val) ) 
            retStr = "UTL_VOID";
        else if ( val == initialFloatV )
            retStr = "";
        else
            retStr = stringFromFloat(val, 3, unit);
        return retStr;
    }
}

void VI100_GDT_Instrument::UpdateMeasureResults(PinM const &pin, const int pinNo, const SITE siteNo)
{
    // priority 1
    if (PropertyExists(VI_GDT_PR_MEASURE_SIMULATED_VALUE))
    {
        SetPropertyValueStringS(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pinNo, siteNo, getSimStr( simValueMap[pin][siteNo], measureTypeMap[pin][siteNo] ) );
    }

    // priority 1
    if (PropertyExists(VI100_VI_GDT_PR_MEASURE_INVALID))
    {
        const auto invalidMeasure(VI.GetInvalidMeasureValue(pin));
        SetPropertyValueFloatS(VI100_VI_GDT_PR_MEASURE_INVALID, pinNo, siteNo, invalidMeasure[siteNo]);
    }

    // priority 2 "Number of Samples to Average"
    if (PropertyExists(VI_GDT_PR_MEASURE_SAMPLES_TO_AVERAGE))
    {
        const auto numberOfSamplesToAverage(VI.GetSamplesAverageCount(pin)[siteNo]);
        SetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_SAMPLES_TO_AVERAGE, pinNo, siteNo, numberOfSamplesToAverage);
    }

}

void VI100_GDT_Instrument::UpdateSyncRefMeasureProperties(PinM const &pin, const int pinNo, const SITE siteNo)
{
    // priority 3: triggers
    //const int numPins(pins.GetNumPins());

    const ConnectStateM measureStartOnOff(VI.GetMeasureTriggerConnectState(pin, VI_TRIGGER_START));
    const StringS       measureStartName (VI.GetMeasureTriggerSyncRef     (pin, VI_TRIGGER_START));
    const ConnectStateM measureStepOnOff (VI.GetMeasureTriggerConnectState(pin, VI_TRIGGER_STEP ));
    const StringS       measureStepName  (VI.GetMeasureTriggerSyncRef     (pin, VI_TRIGGER_STEP ));

    //const Sites savedSites(ActiveSites);
    /*for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        SITE siteNo = siter.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {     
            SetPropertyValueBoolS(VI100_VI_GDT_PR_MEAS_TRIG_START_STATE, pinNo, siteNo, measureStartOnOff[pinNo][siteNo]);
            SetPropertyValueStringS(VI100_VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pinNo, siteNo, measureStartName[pinNo]);
            SetPropertyValueBoolS(VI100_VI_GDT_PR_MEAS_TRIG_STEP_STATE, pinNo, siteNo, measureStepOnOff[pinNo][siteNo]);
            SetPropertyValueStringS(VI100_VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pinNo, siteNo, measureStepName[pinNo]);
        }              
    }*/
    SetPropertyValueBoolS  (VI_GDT_PR_MEAS_TRIG_START_STATE  , pinNo, siteNo, measureStartOnOff[siteNo]);
    SetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pinNo, siteNo, measureStartName         );
    SetPropertyValueBoolS  (VI_GDT_PR_MEAS_TRIG_STEP_STATE   , pinNo, siteNo, measureStepOnOff [siteNo]);
    SetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF , pinNo, siteNo, measureStepName          );

    //Measure Trigger Delay Not Support Yet
    // const auto triggerDelay(VI.GetMeasureTriggerDelay(pin)[siteNo]);
    SetPropertyValueFloatS(VI_GDT_PR_MEAS_TRIG_DELAY, pinNo, siteNo, 0);
}

////////////////////////////////////////////////////////////////////////////////
//
void VI100_GDT_Instrument::CheckProperties(PinM const &pin)
{
}

const bool VI100_GDT_Instrument::propertyExistsAndHasNewValue(const int propertyId, PinM const &pin)
{
    if (!PropertyExists(propertyId)) return false;

    return PropertyHasNewValue(propertyId, pin);
}

void VI100_GDT_Instrument::ApplyPropertiesTestKelvin(PinM const &pin)
{
    //Input
    //VI100_VI_GDT_PR_ALARM_KELVIN_IVAL     , "Kelvin_Iforce"     
    //VI100_VI_GDT_PR_ALARM_KELVIN_RVAL     , "Kelvin_Rload"     
    //VI100_VI_GDT_PR_ALARM_KELVIN_TVAL     , "Kelvin_Settling"     
    //VI100_VI_GDT_PR_ALARM_KELVIN_PATH     , "KelvinPath_val"
    //Output
    //VI100_VI_GDT_PR_ALARM_KELVIN_M1VAL    , "Kelvin_MV_HighLow"    
    //VI100_VI_GDT_PR_ALARM_KELVIN_M2VAL    , "Kelvin_MV_High"        
    //VI100_VI_GDT_PR_ALARM_KELVIN_HS_STATUS, "Kelvin_HS_result"
    //VI100_VI_GDT_PR_ALARM_KELVIN_LS_STATUS, "Kelvin_LS_result"
    const SITE site(ActiveSites.Begin().GetValue());
    bool kelvinInputChange(false);

    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    auto millisec = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();

    if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_KELVIN_IVAL , pin)) { 
        kelvinInputChange = true; 
        kelvinTestCells.IVal [pin].value[site] = getSimVal(GetPropertyValueStringM1D(VI100_VI_GDT_PR_ALARM_KELVIN_IVAL , pin)[0][site]); 
        kelvinTestCells.IVal [pin].timeStamp[site] = static_cast<double>(millisec);
    }
    if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_KELVIN_RVAL , pin)) { 
        kelvinInputChange = true; 
        kelvinTestCells.rVal [pin].value[site] = getSimVal(GetPropertyValueStringM1D(VI100_VI_GDT_PR_ALARM_KELVIN_RVAL , pin)[0][site]); 
        kelvinTestCells.rVal [pin].timeStamp[site] = static_cast<double>(millisec);
    }
    if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_KELVIN_TVAL , pin)) { 
        kelvinInputChange = true; 
        kelvinTestCells.tVal [pin].value = getSimVal(GetPropertyValueStringM1D(VI100_VI_GDT_PR_ALARM_KELVIN_TVAL , pin)[0][site]); 
        kelvinTestCells.tVal [pin].timeStamp[site] = static_cast<double>(millisec);
    }
    if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_KELVIN_PATH , pin)) {
        kelvinInputChange = true; 
        kelvinTestCells.PathVal [pin].value = GetPropertyValueIntM1D(VI100_VI_GDT_PR_ALARM_KELVIN_PATH, pin)[0][site]; 
        kelvinTestCells.PathVal [pin].timeStamp[site] = static_cast<double>(millisec);
    }
    if (kelvinInputChange) {
        kelvinTestCells.M1Val[pin][site] = initialFloatV;
        kelvinTestCells.M2Val[pin][site] = initialFloatV;
        kelvinTestCells.HSStatus[pin][site] = initialTMResult;
        kelvinTestCells.LSStatus[pin][site] = initialTMResult;
    }
}

void VI100_GDT_Instrument::ApplyPropertiesAlarm(PinM const &pin)
{
    //    alarm masks
    // VI100_VI_GDT_PR_ALARM_MASK_CLAMPMAX    ,VI_ALARM_CLAMP_MAX        
    // VI100_VI_GDT_PR_ALARM_MASK_CLAMPMIN    ,VI_ALARM_CLAMP_MIN        
    // VI100_VI_GDT_PR_ALARM_MASK_OVERCURRENT ,VI_ALARM_OVERCURRENT      
    // VI100_VI_GDT_PR_ALARM_MASK_KELVIN_HI   ,VI_ALARM_KELVIN_HIGH      
    // VI100_VI_GDT_PR_ALARM_MASK_KELVIN_LO   ,VI_ALARM_KELVIN_LOW       
    // VI100_VI_GDT_PR_ALARM_MASK_MEAS_OVF    ,VI_ALARM_MEASURE_OVERFLOW 
    // VI100_VI_GDT_PR_ALARM_MASK_MEAS_UNF    ,VI_ALARM_MEASURE_UNDERFLOW
    // VI100_VI_GDT_PR_ALARM_MASK_SRC_TRIGGER ,VI_ALARM_SOURCE_TRIGGER   
    // VI100_VI_GDT_PR_ALARM_MASK_MEAS_TRIGGER,VI_ALARM_MEASURE_TRIGGER  
    // VI100_VI_GDT_PR_ALARM_MASK_TEMPERATURE ,VI_ALARM_TEMP             
        
    static const UnsignedM alarmNonVal(static_cast<unsigned>(VI_ALARM_NONE));
    UnsignedM maskVal(static_cast<unsigned>(VI_ALARM_NONE));
    UnsignedM unmaskVal(static_cast<unsigned>(VI_ALARM_NONE));
    // if (propertyExistsAndHasNewValue(, pin)) { }
    // // VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask))

    const Sites savedSites(ActiveSites);
    for (SiteIter siteIter(savedSites.Begin()); !siteIter.End(); ++siteIter)
    {
        const SITE siteNo(siteIter.GetValue());

        //alarm masking
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMAX, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMAX, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_CLAMP_MAX; 
        }
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMIN, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_CLAMPMIN, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_CLAMP_MIN; 
        }
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_OVERCURRENT, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_OVERCURRENT, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_OVERCURRENT; 
        }
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_HI, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_HI, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_KELVIN_HIGH; 
        }
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_LO, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_KELVIN_LO, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_KELVIN_LOW; 
        }
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_MEAS_OVF, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_MEAS_OVF, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_MEASURE_OVERFLOW; 
        }
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_MEAS_UNF, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_MEAS_UNF, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_MEASURE_UNDERFLOW; 
        }    
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_SRC_TRIGGER, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_SRC_TRIGGER, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_SOURCE_TRIGGER; 
        }
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_MEAS_TRIGGER, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_MEAS_TRIGGER, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_MEASURE_TRIGGER; 
        }
        if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_ALARM_MASK_TEMPERATURE, pin)) {
            const bool v = GetPropertyValueBoolM1D(VI100_VI_GDT_PR_ALARM_MASK_TEMPERATURE, pin)[0][siteNo];
            (v ? maskVal[siteNo] : unmaskVal[siteNo]) |= VI_ALARM_TEMP; 
        }

    }

    if (maskVal != alarmNonVal || unmaskVal != alarmNonVal)
        VI.ManageAlarms(pin, VI_ALARM_ACTION_ALTER_MASKING, maskVal, unmaskVal);
}

void VI100_GDT_Instrument::ApplyPropertiesCommon(PinM const &pin)
{
    // priority 1: connection state high side
    if (propertyExistsAndHasNewValue(VI_GDT_PR_CONNECT_MODE, pin))
    {
        const auto mode(GetPropertyValueIntM1D(VI_GDT_PR_CONNECT_MODE, pin)[0]);
        if (mode.AnyEqual(VI100_DISCONNECTED)) VI.Disconnect(pin);
        else VI.Connect(pin, VI_TO_DUT, static_cast<VIConnectModeM>(mode));
    }

    // priority 1: connection state low side
    if (propertyExistsAndHasNewValue(VI_GDT_PR_CONNECT_DZ_RELAY, pin))
    {
        const auto mode(GetPropertyValueIntM1D(VI_GDT_PR_CONNECT_DZ_RELAY, pin)[0]);
        VI.ConnectDZ(pin, static_cast<VIConnectModeM>(mode));
    }

    // Switch Mode (AUTO/HOT)
    if (propertyExistsAndHasNewValue(VI_GDT_PR_SWITCH_MODE, pin))
    {
        const auto &newMode(static_cast<VISwitchModeM>(GetPropertyValueIntM1D(VI_GDT_PR_SWITCH_MODE, pin)[0]));
        VI.SetSwitchMode(pin, newMode);
    }
}

void VI100_GDT_Instrument::ApplyPropertiesMeasure(PinM const &pin)
{
    const SITE site(ActiveSites.Begin().GetValue());
    // priority 1: measure type
    if (propertyExistsAndHasNewValue(VI_GDT_PR_MEASURE_TYPE, pin))
    {
        // only exception, set the measure type directly in the property since there is no language call to do this otherwise
        VIMeasureTypeM measureType(GetPropertyValueIntS(VI_GDT_PR_MEASURE_TYPE, pin));
        measureTypeMap[pin][site] = measureType[site];
        VIMeasureTypeM1D measureTypeM1D(1, measureType);
        viPropMgr.WriteProperty(VI_PR_MEASURE_TYPE, pin, measureTypeM1D);
        prGDT_SimulatedValue->set_unit_string((measureType == VI_MEASURE_I) ? AMPERES : VOLTS);
    }

    // priority 1: measure mode
    if (propertyExistsAndHasNewValue(VI_GDT_PR_MEASURE_MODE, pin))
    {
        // TODO: call StartMeasure once it is implemented
        measureModeMap[pin] = GetPropertyValueIntM1D(VI_GDT_PR_MEASURE_MODE, pin)[0];
    }

    // priority 1: measure vrange
    if (propertyExistsAndHasNewValue(VI_GDT_PR_MEASURE_VRANGE, pin))
    {
        const auto &measureVrange(GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VRANGE, pin));
        VI.SetMeasureVRange(pin, measureVrange);
    }

    // priority 2: measure irange
    if (propertyExistsAndHasNewValue(VI_GDT_PR_MEASURE_IRANGE, pin))
    {
        const auto measureIrange(GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_IRANGE, pin));
        VI.SetMeasureIRange(pin, measureIrange);
    }

    // priority 2: inter-sample delay
    if (propertyExistsAndHasNewValue(VI_GDT_PR_MEASURE_DELAY, pin))
    {
        const auto interSampleDelay(GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_DELAY, pin));
        VI.SetMeasureDelay(pin, interSampleDelay);
    }

    // priority 1: measure samples
    if (propertyExistsAndHasNewValue(VI_GDT_PR_MEASURE_SAMPLES, pin))
    {
        const auto numberOfSamples(GetPropertyValueUnsignedM1D(VI_GDT_PR_MEASURE_SAMPLES, pin));
        VI.SetMeasureSamples(pin, numberOfSamples);
    }

    // priority 1: simulated value
    if (propertyExistsAndHasNewValue(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pin))
    {
        //simValueMap[pin] = GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pin)[0];
        StringS newSimStr = GetPropertyValueStringM1D(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pin)[0][site];
        simValueMap[pin][site] = getSimVal ( newSimStr );
    }

    // priority 1: invalid measure value
    if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_MEASURE_INVALID, pin))
    {
        const auto invalidMeasureValue(GetPropertyValueFloatM1D(VI100_VI_GDT_PR_MEASURE_INVALID, pin)[0]);
        invalidValueMap[pin] = invalidMeasureValue;
        VI.SetInvalidMeasureValue(pin, invalidMeasureValue);
    }

    // priority 2: Number of Samples to Average
    if (propertyExistsAndHasNewValue(VI_GDT_PR_MEASURE_SAMPLES_TO_AVERAGE, pin))
    {
        const auto numberOfSamplesToAverage(GetPropertyValueUnsignedM1D(VI_GDT_PR_MEASURE_SAMPLES_TO_AVERAGE, pin));
        VI.SetSamplesAverageCount(pin, numberOfSamplesToAverage);
    }

    // priority 3: Measure Trigger Delay
    // Measure Trigger Delay Not Support Yet
    // if (propertyExistsAndHasNewValue(VI_GDT_PR_MEAS_TRIG_DELAY, pin))
    // {
    //     const auto measTrigDelay(GetPropertyValueFloatM1D(VI_GDT_PR_MEAS_TRIG_DELAY, pin));
    //     VI.SetMeasureTriggerDelay(pin, measTrigDelay);
    // }

    //priority 3: Accuracy
    if (propertyExistsAndHasNewValue(VI_GDT_PR_ACCURACY, pin))
    {
        const auto accuracy(GetPropertyValueIntS(VI_GDT_PR_ACCURACY, pin));
        VI.SetAccuracy(pin, static_cast<VI_ACCURACY_MODE>(accuracy));
    }

    // priority 3: Measure Differential Reference Pin
    if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_DIFF_MEAS_OTHER_CHAN, pin))
    {
        //the pin is shown as actvie pin.

        const utl_IPinML &myIntPinML(UTL_GetInternalPinML(pin));
        const Resource &myRsrc(myIntPinML.GetFilteredTesterBusResource());
        const ResourceItem& myRsrcItem = myRsrc.getFirstResourceItem();

        if (pin != latestActivePins[0] || site != latestActiveSite || !RefPinsInfo::GetInstance().IsSyncWithInternalState(myRsrcItem)) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                            "[GDT] RefPin is out of sync. Please find RefPins first and then select one from the list as a RefPin", pin,
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);                                
        }

        else {
            RefPinsInfo::GetInstanceNC().GetSelectedRefPinName(myRsrcItem) = GetPropertyValueStringS(VI100_VI_GDT_PR_DIFF_MEAS_OTHER_CHAN, pin);
        }
    }

    // priority 3: Measure Vdiff Range
    if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_VDIFF_RANGE, pin))
    {
        bool bSync = false;
        const PinM& refPin = RefPinsInfo::GetInstance().GetRefPin(pin, site, bSync);
        if (!bSync) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                            "[GDT] RefPin is out of sync. Please find RefPins first and then select one from the list as a RefPin", pin,
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);                                
        }
        
        else {
            const auto &vDiffRange(GetPropertyValueFloatM1D(VI100_VI_GDT_PR_VDIFF_RANGE, pin)[0]);

            VI.SetMeasureVRange(pin, refPin, vDiffRange);
        }
    }

    // priority 3: triggers
    // MeasureMemory triggers
    if (PropertyExists(VI_GDT_PR_MEAS_TRIG_START_STATE) && PropertyExists(VI_GDT_PR_MEAS_TRIG_START_SYNCREF))
    {
        if (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin))
        {
            const auto tMeasState(GetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_START_STATE, pin));
            const auto tMeasSyncRef(GetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin));
            const auto empty_syncref(tMeasSyncRef.Length() < 1);

            if ( tMeasState && PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_STATE, pin) && empty_syncref )
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] Start Measure Trigger SyncRef name is not yet specified.", pin,
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }

            if ( !empty_syncref && (tMeasState || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin)) )
            {
                VI.ConnectMeasureTrigger(pin, VI_TRIGGER_START, tMeasSyncRef);
            } else
            {
                VI.DisconnectMeasureTrigger(pin, VI_TRIGGER_START);
            }
        }
    }

    // priority 3: triggers
    if (PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_STATE) && PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF))
    {
        if (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin))
        {
            const bool    tMeasState   = GetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin);
            const StringS tMeasSyncRef = GetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin);
            const bool   empty_syncref = (tMeasSyncRef.Length() < 1);

            if ( tMeasState && PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin) && empty_syncref )
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] Step Measure Trigger SyncRef name is not yet specified.", pin,
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }

            if ( !empty_syncref && (tMeasState || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin)) )
            {
                VI.ConnectMeasureTrigger(pin, VI_TRIGGER_STEP, tMeasSyncRef);
            } else
            {
                VI.DisconnectMeasureTrigger(pin, VI_TRIGGER_STEP);
            }
        }
    }
}

void VI100_GDT_Instrument::ApplyPropertiesForce(PinM const &pin)
{
    // priority 1: ammeter compensation
    if (propertyExistsAndHasNewValue(VI_GDT_PR_COMP_AMMETER, pin))
    {
        const auto ammeterCompensationState(GetPropertyValueBoolM1D(VI_GDT_PR_COMP_AMMETER, pin));
        VI.SetAmmeterCompensation(pin, ammeterCompensationState);
    }

    // priority 1: gate state : added back in
    if (propertyExistsAndHasNewValue(VI_GDT_PR_GATE_STATE, pin))
    {
        const auto gateState(VIGateStateM1D(1, static_cast<VIGateStateM>(GetPropertyValueIntM1D(VI_GDT_PR_GATE_STATE, pin)[0])));
        VI.Gate(pin, gateState);
    }

    // priority 1: VI.Force
    if (PropertyExists(VI_GDT_PR_FORCE_TYPE) && PropertyExists(VI100_VI_GDT_PR_FORCE_TYPE_CURRENT) && PropertyExists(VI_GDT_PR_VFORCE) && PropertyExists(VI_GDT_PR_VFORCE_RANGE) && PropertyExists(VI_GDT_PR_ICLAMP_MAX) && PropertyExists(VI_GDT_PR_ICLAMP_MIN) && PropertyExists(VI_GDT_PR_IFORCE) && PropertyExists(VI_GDT_PR_IFORCE_RANGE) && PropertyExists(VI_GDT_PR_VCLAMP_MAX) && PropertyExists(VI_GDT_PR_VCLAMP_MIN))
    {
        if (PropertyHasNewValue(VI_GDT_PR_FORCE_TYPE, pin) || PropertyHasNewValue(VI100_VI_GDT_PR_FORCE_TYPE_CURRENT, pin) || PropertyHasNewValue(VI_GDT_PR_VFORCE, pin) || PropertyHasNewValue(VI_GDT_PR_VFORCE_RANGE, pin) || PropertyHasNewValue(VI_GDT_PR_ICLAMP_MAX, pin) || PropertyHasNewValue(VI_GDT_PR_ICLAMP_MIN, pin) || PropertyHasNewValue(VI_GDT_PR_IFORCE, pin) || PropertyHasNewValue(VI_GDT_PR_IFORCE_RANGE, pin) || PropertyHasNewValue(VI_GDT_PR_VCLAMP_MAX, pin) || PropertyHasNewValue(VI_GDT_PR_VCLAMP_MIN, pin))
        {
            // forceType hard-coded to force voltage for priority 1
            const auto forceVoltage(GetPropertyValueBoolS(VI_GDT_PR_FORCE_TYPE, pin));
            const auto forceCurrent(GetPropertyValueBoolS(VI100_VI_GDT_PR_FORCE_TYPE_CURRENT, pin));
            VIForceTypeS forceType(VI_FORCE_V);
            if (forceCurrent && !forceVoltage)
                forceType = VI_FORCE_I;
            if ((!forceVoltage && !forceCurrent) || (forceVoltage && forceCurrent))
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] Must force only current or voltage", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }

            if (forceVoltage)
            {
                const auto forceVoltageValue(GetPropertyValueFloatM1D(VI_GDT_PR_VFORCE, pin)[0]);
                const auto forceVoltageRange(GetPropertyValueFloatM1D(VI_GDT_PR_VFORCE_RANGE, pin)[0]);
                const auto forceMaxClampValue(GetPropertyValueFloatM1D(VI_GDT_PR_ICLAMP_MAX, pin)[0]);
                const auto forceMinClampValue(GetPropertyValueFloatM1D(VI_GDT_PR_ICLAMP_MIN, pin)[0]);
                VI.Force(pin, forceType, forceVoltageValue, forceVoltageRange, forceMaxClampValue, forceMinClampValue);
            } else
            {
                const auto forceCurrentValue(GetPropertyValueFloatM1D(VI_GDT_PR_IFORCE, pin)[0]);
                const auto forceCurrentRange(GetPropertyValueFloatM1D(VI_GDT_PR_IFORCE_RANGE, pin)[0]);
                const auto forceMaxClampValue(GetPropertyValueFloatM1D(VI_GDT_PR_VCLAMP_MAX, pin)[0]);
                const auto forceMinClampValue(GetPropertyValueFloatM1D(VI_GDT_PR_VCLAMP_MIN, pin)[0]);
                VI.Force(pin, forceType, forceCurrentValue, forceCurrentRange, forceMaxClampValue, forceMinClampValue);   
            }
        }
    }

    // priority 1: bandwidth frequency
    if (propertyExistsAndHasNewValue(VI_GDT_PR_COMP_BW_FREQ, pin))
    {
        auto bandwidthFrequency(GetPropertyValueIntM1D(VI_GDT_PR_COMP_BW_FREQ, pin)[0]);
        const bool anyForceVoltageType(VI.GetForceType(pin).AnyEqual(VI_FORCE_V));
        VI.SetBandwidth(pin, getBandwidthFloatFromEnum(bandwidthFrequency, anyForceVoltageType));
    }

    // priority 1: bandwidth compensation type
    if (PropertyExists(VI_GDT_PR_COMP_BW_TYPE) && PropertyExists(VI_GDT_PR_COMP_BW_CLOAD))
    {
        if (PropertyHasNewValue(VI_GDT_PR_COMP_BW_TYPE, pin) || PropertyHasNewValue(VI_GDT_PR_COMP_BW_CLOAD, pin))
        {
            const auto bandwidthCompensationType(GetPropertyValueIntM1D(VI_GDT_PR_COMP_BW_TYPE, pin)[0]);
            const auto capacitiveLoad(GetPropertyValueFloatM1D(VI_GDT_PR_COMP_BW_CLOAD, pin)[0]);
            VI.SetBandwidthV(pin, static_cast<VICompensationTypeM>(bandwidthCompensationType), capacitiveLoad);
        }
    }

    // priority 1: SetRailsV
    if (PropertyExists(VI_GDT_PR_RAILS_UPPER) && PropertyExists(VI_GDT_PR_RAILS_LOWER) && PropertyExists(VI_GDT_PR_RAILS_MODE))
    {
        if (PropertyHasNewValue(VI_GDT_PR_RAILS_UPPER, pin) || PropertyHasNewValue(VI_GDT_PR_RAILS_LOWER, pin) || PropertyHasNewValue(VI_GDT_PR_RAILS_MODE, pin))
        {
            const auto upperRail(GetPropertyValueFloatM1D(VI_GDT_PR_RAILS_UPPER, pin)[0]);
            const auto lowerRail(GetPropertyValueFloatM1D(VI_GDT_PR_RAILS_LOWER, pin)[0]);
            const auto railsMode(GetPropertyValueIntM1D(VI_GDT_PR_RAILS_MODE, pin)[0]);
            if (railsMode.AnyEqual(AUTO_RAILS_ENABLED)) // novice mode
            {
                VI.EnableAutomaticRails(pin);
            }
            else if (railsMode.AnyEqual(RAILS_NA)) // expert mode, user specified N/A mode
            {
                VI.SetRailsV(pin, upperRail, lowerRail);
            }
            else // expert mode and user specified a mode
            {
                VI.SetRailsV(pin, upperRail, lowerRail, static_cast<VIRailsModeM>(railsMode));
            }
        }
    }

    // priority 3: triggers
    if (PropertyExists(VI_GDT_PR_SRC_TRIG_START_STATE) && PropertyExists(VI_GDT_PR_SRC_TRIG_START_SYNCREF))
    {
        if (PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin))
        {
            const auto tSourceState(GetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_START_STATE, pin));
            const auto tSourceSyncRef(GetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin));
            const auto empty_syncref(tSourceSyncRef.Length() < 1);

            if ( tSourceState && PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_STATE, pin) && empty_syncref )
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] Start Source Trigger SyncRef name is not yet specified.", pin,
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }

            if ( !empty_syncref && (tSourceState || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin)) )
            {
                VI.ConnectSourceTrigger(pin, VI_TRIGGER_START, tSourceSyncRef);
            } else
            {
                VI.DisconnectSourceTrigger(pin, VI_TRIGGER_START);
            }
        }
    }

    // priority 3: triggers
    if (PropertyExists(VI_GDT_PR_SRC_TRIG_STEP_STATE) && PropertyExists(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF))
    {
        if (PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin))
        {
            const auto tSourceState(GetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_STEP_STATE, pin));
            const auto tSourceSyncRef(GetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin));
            const auto empty_syncref(tSourceSyncRef.Length() < 1);

            if ( tSourceState && PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_STATE, pin) && empty_syncref )
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] Step Source Trigger SyncRef name is not yet specified.", pin,
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }

            if ( !empty_syncref && (tSourceState || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin)) )
            {
                VI.ConnectSourceTrigger(pin, VI_TRIGGER_STEP, tSourceSyncRef);
            } else
            {
                VI.DisconnectSourceTrigger(pin, VI_TRIGGER_STEP);
            }
        }
    }

    //waveforms
    if (propertyExistsAndHasNewValue(VI_GDT_PR_WAVEFORM_NAME, pin))
    {
        _selectedWfName = GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, pin);
    }    

    //waveform range
    if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_WAVEFORM_RANGE, pin))
    {
        if (_selectedWfName == "") {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name should not be empty", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }

        StringS wfRange = GetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_RANGE, pin);
        double wfrange(0);
        try
        {
            wfrange = std::stof(string(wfRange));
        } catch (const std::logic_error &error) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform range value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        };

        VI.SetWaveformRange(_selectedWfName, FloatM(wfrange));
    }    

    //waveform sample rate
    if (propertyExistsAndHasNewValue(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, pin))
    {
        if (_selectedWfName == "") {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name should not be empty", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }

        StringS wfSampleRate = GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, pin);
        double wfsamplerate(0);
        try
        {
            wfsamplerate = std::stof(string(wfSampleRate));
        } catch (const std::logic_error &error) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform sample rate value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        };

        VI.SetWaveformSampleRate(_selectedWfName, FloatM(wfsamplerate));
    }    

    //waveform loop count
    if (propertyExistsAndHasNewValue(VI_GDT_PR_WAVEFORM_LOOP_COUNT, pin))
    {
        if (_selectedWfName == "") {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform loop count should not be empty", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }

        StringS wfLoopCount = GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_LOOP_COUNT, pin);
        unsigned wfloopcnt(0);
        try
        {
            wfloopcnt = std::stoi(string(wfLoopCount));
        } catch (const std::logic_error &error) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform loop count value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        };

        VI.SetWaveformLoopCount(_selectedWfName, UnsignedM(wfloopcnt));
    }        

    // selected waveform start index & samples
    if (propertyExistsAndHasNewValue(VI100_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, pin) ||
        propertyExistsAndHasNewValue(VI100_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, pin)) {
        if (_selectedWfName == "") {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name should not be empty", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
        int wfSelectedOfst(0);
        int wfSelectedSmpl(0);
        const StringS wfSelectedOffset = GetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, pin);
        if (wfSelectedOffset != "") {
            try {
                wfSelectedOfst = std::stoi(std::string(wfSelectedOffset));
                if (wfSelectedOfst < 0) {
                    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform selected start index value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
            }
            catch (const std::logic_error &error) {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform selected start index value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            };
        }   
        const StringS wfSelectedSamples = GetPropertyValueStringS(VI100_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, pin);
        if (wfSelectedSamples != "") {
            try {
                wfSelectedSmpl = std::stoi(std::string(wfSelectedSamples));
                if (wfSelectedSmpl < 0) {
                    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform selected samples value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
            }
            catch (const std::logic_error &error) {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform selected samples value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            };
        }
        // only valid for arbitrary waveform (exclude converted sine waveform)
        VI.SelectWaveform(_selectedWfName, pin, wfSelectedOfst, wfSelectedSmpl);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void VI100_GDT_Instrument::ApplyProperties(PinM const &pin)
{
    ApplyPropertiesCommon(pin);
    ApplyPropertiesForce(pin);
    ApplyPropertiesMeasure(pin);
    ApplyPropertiesAlarm(pin);
    ApplyPropertiesTestKelvin(pin);
}


namespace {
    std::map<const std::string, int> plotNumbers;
    const char *testTool("TestTool");
    const int testToolLength(strlen(testTool));
    const std::string getVoltageOrCurrent(const int measureType, const bool singleCharacter = false)
    {
        std::string voltageOrCurrent(VOLTAGE);
        if (measureType == VI_MEASURE_I) // Current or I
        {
            if (singleCharacter) voltageOrCurrent = "I";
            else voltageOrCurrent = CURRENT;
        } else // Voltage or V
        {
            if (singleCharacter) voltageOrCurrent = VOLTS;
        }

        return voltageOrCurrent;
    }
    const std::string getSamplesOrAverage(const int measureMode, const bool singular = false)
    {
        std::string mode((measureMode == VI_MEASURE_SAMPLES) ? SAMPLES_MODE : AVERAGE_MODE);

        if (singular == false) mode += SECONDS;
        return mode;
    }
    const std::string waveformName(const int measureMode, const int measureType, const std::string& channelName)
    {
        std::string waveformName(channelName + " " + getVoltageOrCurrent(measureType));

        std::string mode(getSamplesOrAverage(measureMode));

        waveformName += " ";
        waveformName += mode;

        int &plotNumber = plotNumbers[waveformName];
        if (plotNumber == 0) plotNumber = 1;
        else plotNumber += 1;

        waveformName += " ";
        waveformName += std::to_string(plotNumber);
        return waveformName;
    }

    void launchTestTool()
    {
        char* argv[ 2 ] = { 0, 0 };
        argv[0] = new char[testToolLength + 1];
        strncpy(argv[0], testTool, testToolLength);
        argv[0][testToolLength] = '\0';
        EVXA::startTool(argv);
        delete argv[0];
    }

    void plot(const int measureMode, const int measureType, const FloatS1D &data, const int numberOfPoints, const std::string& channelName, const bool optimizedwarn = false, const bool quiet = false)
    {
        std::string waveName;

        if (optimizedwarn)
            waveName = "NOTICE: OPTIMIZATION! ONLY 1 VALID SAMPLE!";  
        else
            waveName = waveformName(measureMode, measureType, channelName);

        DataPlot plot(waveName.c_str());
        PlotAxisConfig PlotXAxisConfig;

        PlotXAxisConfig  = plot.GetAxisConfig(X_PLOT_AXIS, 0);
        PlotXAxisConfig.Label = getSamplesOrAverage(measureMode, true).c_str();
        PlotXAxisConfig.Min = (1 == numberOfPoints) ? -1 : 0;
        PlotXAxisConfig.Max = numberOfPoints;
        PlotXAxisConfig.Mode = PLOT_NO_AUTO_SCALE ;

        PlotAxisConfig PlotYAxisConfig;
        PlotYAxisConfig = plot.GetAxisConfig(Y_PLOT_AXIS, 0);
        PlotYAxisConfig.Label = getVoltageOrCurrent(measureType, true).c_str();

        const FloatS1D data_drawn = (1 == numberOfPoints) ? FloatS1D(1, data[0]) : data;
        const double minFromData(MATH.Min(data_drawn));
        const double maxFromData(MATH.Max(data_drawn));
        PlotYAxisConfig.Min = (minFromData < 0 ? minFromData * 1.01 : minFromData * 0.99);
        PlotYAxisConfig.Max = (maxFromData < 0 ? maxFromData * 0.99 : maxFromData * 1.01);
        plot.ConfigureAxis(X_PLOT_AXIS, 0, PlotXAxisConfig);
        plot.ConfigureAxis(Y_PLOT_AXIS, 0, PlotYAxisConfig);

        PlotWS workspace;
        plot.AddToFinder("WS1");
        workspace.AddPlot(plot); // add plot to workspace      
  
        plot.SetData(waveName.c_str(), data_drawn);

        if (1 == numberOfPoints) {
            UTL::PlotDataConfig cf1(SCATTER_PLOT, -1, 0, 0, 0, 0);
            plot.ConfigureData(waveName.c_str(),cf1);       
        }

        plot.SetView(PLOT_WAVE_VIEW);

        if (!quiet) launchTestTool();
    }

}

void VI100_GDT_Instrument::updatePowerMeasurement(const PinML &pins, const SITE site)
{
    const PinM &pin(pins[0]);
    double latestPower(0);

    const MEASURE_VALUE &voltageReading(lastVoltageReading[pin][site]), vDiffReading(lastDiffVoltageReading[pin][site]);
    const auto haveVoltage( voltageReading != NO_MEASUREMENT ), haveVdiff( vDiffReading != NO_MEASUREMENT );
    if ( !haveVoltage && !haveVdiff )
    {
        // do nothing, last measurement was current only
    } else
    {
        const auto &currentReading(lastCurrentReading[pin][site]);
        if ( currentReading == NO_MEASUREMENT )
        {
            // do nothing, last measurement was voltage (or diff voltage) only
        } else
        {
            const auto current(*currentReading);
            // last measurement was either V + I or Vdiff + I
            if ( haveVoltage )
            {
                const auto voltage(*voltageReading);
                latestPower = voltage * current;
            } else
            {
                const double vdiff(vDiffReading.get_value_or(0));
                latestPower = vdiff * current;
            }
        }
    }

    SetPropertyValueFloatM1D(VI100_VI_GDT_PR_MEASURE_POWER, pins, FloatM1D(1, latestPower));
}

namespace
{
    const FloatS simValueToPossibleUtlVoidSiteless(const FloatS &value)
    {
        if (value == UTL_VOID_VALUE) return UTL_VOID;

        return value;
    }

    const FloatM simValueToPossibleUtlVoid(const FloatS &value)
    {
        return FloatM(simValueToPossibleUtlVoidSiteless(value));
    }

    constexpr bool isCompoundMeas(const VI_MEASURE_TYPE &measType)
    {
        return measType == VI_MEASURE_V_I;
    }

    constexpr bool isDiffMeas(const VI_MEASURE_TYPE &measType)
    {
        return measType == VI_MEASURE_VDIFF;
    }

    constexpr bool isDiffCompoundMeas(const VI_MEASURE_TYPE &measType)
    {
        return measType == VI_MEASURE_I_VDIFF;
    }

    class Result
    {
    public:
        explicit Result(const size_t numSamples) : _data(numSamples), _size(numSamples) {};
        void setType(const int &type) { _type = type; };
        FloatS1D &data() { return _data; };
        const FloatS1D &data() const { return _data; }
        const int type() const { return _type; };
        const double getLast() const { return _data[_size - 1]; }
    private:
        Result& operator=(const Result &) = delete;
        FloatS1D _data;
        const size_t _size;
        int _type;
    };

    const vector<int> getMeasTypesFromSingleType(const VIMeasureTypeS &measType)
    {
        switch (measType)
        {
            case VI_MEASURE_V :
            case VI_MEASURE_I :
            case VI_MEASURE_VDIFF:
            {
                return { measType };
                break;
            }
            case VI_MEASURE_V_I:
            {
                return { VI_MEASURE_V, VI_MEASURE_I };
                break;
            }
            case VI_MEASURE_I_VDIFF:
            {
                return { VI_MEASURE_VDIFF, VI_MEASURE_I };
                break;
            }
            default:
                return { };
            
        }
        return { };
    }

    constexpr size_t getNumResults(const VI_MEASURE_TYPE &measType)
    {
        return ( isCompoundMeas(measType) || isDiffCompoundMeas(measType) )
                    ?
                        2
                        :
                            ( (measType == VI_MEASURE_V) || (measType == VI_MEASURE_I) || (measType == VI_MEASURE_VDIFF) )
                            ?
                                1
                                :
                                0;
    }

    class ResultsStore
    {
    public:
        class iterator {
        public:
            using iterator_category = std::forward_iterator_tag;
            using difference_type   = std::ptrdiff_t;
            using value_type        = Result;
            using pointer           = Result*;  // or also value_type*
            using reference         = Result&;  // or also value_type&
            iterator(pointer ptr): _ptr(ptr){};
            iterator operator++() { ++_ptr; return *this; }
            bool operator!=(const iterator & other) const { return _ptr != other._ptr; }
            const reference operator*() const { return *_ptr; }
        private:
            pointer _ptr;
        };
        explicit ResultsStore(const PinM &pin, const SITE site, const VIMeasureTypeS &measType, const int samplesRequested, const string &pinName, const FloatS &simValue)
            : _pin(pin)
            , _site(site)
            , _results(getNumResults(measType), Result(samplesRequested))
            , _pinName(pinName)
            , _type(measType)
            , _size(samplesRequested)
            , _simVal(simValue)
        {
            setTypes(measType);
            fill(); // call ReadMeasureSamples, collect data
        }

        iterator begin() { return iterator(&_results[0]); }
        iterator end()   { return iterator(&_results[_results.size()]); }

        void plot() const
        {
            constexpr static bool DONT_LAUNCH_TEST_TOOL(true);
            const utl_IPinML &myIntPinML(UTL_GetInternalPinML(_pin));
            const Resource &myRsrc(myIntPinML.GetFilteredTesterBusResource());
            const ResourceItem& myRsrcItem = myRsrc.getFirstResourceItem();
            const bool IsMeasureOpt(VI100IsAccumOptimized(myRsrcItem));
            for (auto & result : _results)
            {
                if (result.data() == UTL_FAIL_VALUE) {
                    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] Invalid Measure Value is not able to be plotted. Please specify a different value and then click the Plot button again.", _pin,
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);    
                    return;
                }
                else {          
                    if (IsMeasureOpt)
                        ::plot(VI_MEASURE_SAMPLES, result.type(), result.data(), 1, _pinName, true, DONT_LAUNCH_TEST_TOOL);
                    else
                        ::plot(VI_MEASURE_SAMPLES, result.type(), result.data(), _size, _pinName, false, DONT_LAUNCH_TEST_TOOL);
                }
            }
            launchTestTool();
        }

        Result &operator [](const int resultIndex)
        {
            return _results[resultIndex];
        }

        const Result &operator [](const int resultIndex) const
        {
            return _results[resultIndex];
        }

        // call ReadMeasureSamples with appropriately sized results
        void fill()
        {
            const FloatM simSample(_simVal);
            if ( isDiffCompoundMeas(_type) || isCompoundMeas(_type) )
            {
                FloatM1D samples;
                GDTTimeoutRestore timeoutRestore(_pin, _site, true, false);                
                VI.Wait(_pin);
                VI.ReadMeasureSamples(_pin, samples, simSample);
                deInterLeaveCompoundData(samples[_site]);
            } else
            {
                FloatM1D samples;
                GDTTimeoutRestore timeoutRestore(_pin, _site, false, false);
                VI.Wait(_pin);
                VI.ReadMeasureSamples(_pin, samples, simSample);
                _results[0].data() = samples[_site];
            }
        }
    private:
        ResultsStore& operator=(const ResultsStore &) = delete;
        ResultsStore (const ResultsStore &) = delete;
        const PinM &_pin;
        const SITE _site;
        vector<Result> _results;
        const string &_pinName;
        const VIMeasureTypeS &_type;
        const size_t _size;
        const FloatS &_simVal;

        void setTypes(const VIMeasureTypeS &measType)
        {
            const vector<int> types(getMeasTypesFromSingleType(measType));
            for (size_t index(0); index < _results.size(); ++index)
            {
                _results[index].setType(types[index]);
            }
        }

        // alternating V + I or Vdiff + I samples, so we need to untangle them from each other
        void deInterLeaveCompoundData(const FloatS1D &newSamples)
        {
            const size_t totalSamples(2*_size);
            FloatS1D &voltageSamples(_results[0].data()); // Vdiff or V
            FloatS1D &currentSamples(_results[1].data());
            for (size_t resultIndex(0); resultIndex < totalSamples; ++resultIndex)
            {
                if (resultIndex & 0x1)
                    currentSamples[resultIndex / 2] = newSamples[resultIndex];
                else
                    voltageSamples[resultIndex / 2] = newSamples[resultIndex];
            }
        }
    };
}

FloatM1D VI100_GDT_Instrument::doMeasureSamples(const PinML &pins, const SITE site, const int slot, const SAMPLE_TYPE &sampleType, const uint &numSamples, const FloatM &simValue)
{
    const PinM &pin(pins[0]);
    FloatM1D returnVal(1);
        
    if (sampleType == SAMPLES_VOLTAGE)
    {
        FloatM2D twoDimenResult(numSamples, 1), twoDimenSimValue(numSamples, 1, simValue);

        GDTTimeoutRestore timeoutRestore(pin, site, false, false);
        VI.MeasureVSamples(pins, twoDimenResult, twoDimenSimValue);

        const FloatM1D &result(twoDimenResult[site][0]);
        const MEASURE_VALUE resultForMe(result[site][0]);

        updateMeasurements(pin, site, resultForMe);

        returnVal = result;

    } 
    else if (sampleType == SAMPLES_CURRENT)
    {
        FloatM2D twoDimenResult(numSamples, 1), twoDimenSimValue(numSamples, 1, simValue);

        GDTTimeoutRestore timeoutRestore(pin, site, false, false);
        VI.MeasureISamples(pins, twoDimenResult, twoDimenSimValue);

        const FloatM1D &result(twoDimenResult[site][0]);
        const MEASURE_VALUE resultForMe(result[site][0]);

        updateMeasurements(pin, site, NO_MEASUREMENT, resultForMe);

        returnVal = result;

    } 
    else if (sampleType == SAMPLES_VDIFF)
    {
        bool bSync = false;
        const PinM& refPin = RefPinsInfo::GetInstance().GetRefPin(pin, site, bSync);
        if (!bSync) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                            "[GDT] RefPin is out of sync. Please find RefPins first and then select one from the list as a RefPin", pins,
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);                                
            return returnVal;
        }

        FloatM2D twoDimenResult(numSamples, 1), twoDimenSimValue(numSamples, 1, simValue);

        GDTTimeoutRestore timeoutRestore(pin, site, true, false);
        VI.MeasureVdiffSamples(pins, refPin, twoDimenResult, twoDimenSimValue);

        FloatM1D result(twoDimenResult[site][0]);
        const MEASURE_VALUE diffVoltageResultForMe(result[site][0]);
        
        updateMeasurements(pin, site, NO_MEASUREMENT, NO_MEASUREMENT, diffVoltageResultForMe);

        returnVal = result;
    }

    return returnVal;
}

void VI100_GDT_Instrument::doMeasureStart(const PinML &pins, const SITE site, const int slot, const VIMeasureTypeS measureType, const VIMeasureModeS measureMode)
{
    const PinM &pin(pins[0]);
    if (isDiffMeas(measureType) || isDiffCompoundMeas(measureType))
    {
        bool bSync = false;
        const PinM& refPin = RefPinsInfo::GetInstance().GetRefPin(pin, site, bSync);

        if (!bSync) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                            "[GDT] RefPin is out of sync. Please find RefPins first and then select one from the list as a RefPin", pins,
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);                                
        }
        else if (refPin.Valid()) {
            VI.StartMeasureDiff(pins, refPin, measureType, measureMode);
        }
    }
    else
    {
        VI.StartMeasure(pins, measureType, measureMode);
    }
}

void VI100_GDT_Instrument::doKelvinTest(PinML const &pins, const SITE& site)
{
    //VI100_VI_GDT_PR_ALARM_KELVIN_IVAL     
    //VI100_VI_GDT_PR_ALARM_KELVIN_RVAL     
    //VI100_VI_GDT_PR_ALARM_KELVIN_TVAL     
    //VI100_VI_GDT_PR_ALARM_KELVIN_PATH
    //VI100_VI_GDT_PR_ALARM_KELVIN_HS_STATUS
    //VI100_VI_GDT_PR_ALARM_KELVIN_LS_STATUS
    //VI100_VI_GDT_PR_ALARM_KELVIN_M1VAL    
    //VI100_VI_GDT_PR_ALARM_KELVIN_M2VAL    

    constexpr int numPins = 1; //The number of pins is ONE in GDT operation.
    const PinM& pin(pins[0]);

    VITestKelvinResultStruct results;
    results.TestResultHigh = TMResultM1D(numPins, initialTMResult);
    results.TestResultLow = TMResultM1D(numPins, initialTMResult);
    results.MeasureVoltage = FloatM2D(2, numPins, initialFloatV); 

    //input
    double fForce       = getSimVal(GetPropertyValueStringM1D(VI100_VI_GDT_PR_ALARM_KELVIN_IVAL , pin)[0][site]);
    double fRLoad       = getSimVal(GetPropertyValueStringM1D(VI100_VI_GDT_PR_ALARM_KELVIN_RVAL , pin)[0][site]);
    double fSettleTime  = getSimVal(GetPropertyValueStringM1D(VI100_VI_GDT_PR_ALARM_KELVIN_TVAL , pin)[0][site]);
    int    Path         = GetPropertyValueIntM1D(VI100_VI_GDT_PR_ALARM_KELVIN_PATH, pin)[0][site];

    FloatS   settleTime  (fSettleTime  );
    FloatM1D iForce      (numPins, fForce       );
    FloatM1D rLoad       (numPins, fRLoad       );
    VITestKelvinPathS PathS(Path         );
    if (fSettleTime   == UTL_VOID_VALUE || fSettleTime   == initialFloatV) settleTime   = UTL_VOID ;
    if (fForce        == UTL_VOID_VALUE || fForce        == initialFloatV) iForce       = UTL_VOID ;
    if (fRLoad        == UTL_VOID_VALUE || fRLoad        == initialFloatV) rLoad        = UTL_VOID ;
    if (Path != VI_TEST_KELVIN_DEFAULT && Path != VI_TEST_KELVIN_HIGHLOW && Path != VI_TEST_KELVIN_HIGH) PathS = UTL_VOID ;

    VI.TestKelvin(pins, results, UTL_VOID, iForce, rLoad, settleTime, PathS);
    //update to internal variables, which will be used to update the UI through UpdateKelvinTestProperties()
    kelvinTestCells.M2Val[pin][site]    = (results.MeasureVoltage[VI_TEST_KELVIN_HIGH])[0][site];
    kelvinTestCells.M1Val[pin][site]    = (results.MeasureVoltage[VI_TEST_KELVIN_HIGHLOW])[0][site];
    kelvinTestCells.HSStatus[pin][site] = results.TestResultHigh[0][site];
    kelvinTestCells.LSStatus[pin][site] = results.TestResultLow[0][site];
}

void VI100_GDT_Instrument::doReadMeasureAverage(const PinML &pins, const SITE site, FloatM1D &result)
{
    const PinM &pin(pins[0]);
    FloatM1D mySimOrInvalidValue(1, simValueToPossibleUtlVoid(simValueMap[pin][site]));
    if (!PropertyExists(VI_GDT_PR_MEASURE_SIMULATED_VALUE) && PropertyExists(VI100_VI_GDT_PR_MEASURE_INVALID))
    {
        mySimOrInvalidValue = invalidValueMap[pin];
    }

    const auto &myMeasureType(measureTypeMap[pin][site]);

    GDTTimeoutRestore timeoutRestore(pin, site, (isDiffMeas(myMeasureType) || isDiffCompoundMeas(myMeasureType)), false);
    VI.Wait(pins);
    VI.ReadMeasureAverage(pins, result, mySimOrInvalidValue);

    const MEASURE_VALUE resultForMe(result[site][0]);

    if (myMeasureType == VI_MEASURE_V && PropertyExists(VI_GDT_PR_MEASURE_VALUE))
    {
        updateMeasurements(pin, site, resultForMe);
    } 
    else if (myMeasureType == VI_MEASURE_I && PropertyExists(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT))
    {
        updateMeasurements(pin, site, NO_MEASUREMENT, resultForMe);
    } 
    else if (isDiffMeas(myMeasureType) && PropertyExists(VI100_VI_GDT_PR_VDIFF_MEAS))
    {
        updateMeasurements(pin, site, NO_MEASUREMENT, NO_MEASUREMENT, resultForMe);
    }
    else if (isDiffCompoundMeas(myMeasureType) && PropertyExists(VI100_VI_GDT_PR_VDIFF_MEAS) && PropertyExists(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT))
    {
        static FloatM1D dummyLastMV(1, 0.0);
        FloatM1D lastMVD(1, 0.0), lastMI(1, 0.0);
        getLastMeasure(pin, site, dummyLastMV, lastMI, lastMVD);

        const MEASURE_VALUE myLastMVD(lastMVD[site][0]), myLastMI(lastMI[site][0]);
        updateMeasurements(pin, site, NO_MEASUREMENT, myLastMI, myLastMVD);        
    }
    else if (isCompoundMeas(myMeasureType) && PropertyExists(VI_GDT_PR_MEASURE_VALUE) && PropertyExists(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT))
    {            
        static FloatM1D dummyLastMVD(1, 0.0);
        FloatM1D lastMV(1, 0.0), lastMI(1, 0.0);
        getLastMeasure(pin, site, lastMV, lastMI, dummyLastMVD);

        const MEASURE_VALUE myLastMV(lastMV[site][0]), myLastMI(lastMI[site][0]);
        updateMeasurements(pin, site, myLastMV, myLastMI);
    }
}

void VI100_GDT_Instrument::doMeasImmed(const PinML &pins, const SITE site, const int slot, const std::string &name)
{
    const PinM &pin(pins[0]);
    FloatM1D result(1, 0);
    if (!PropertyExists(VI_GDT_PR_MEASURE_TYPE) || !PropertyExists(VI_GDT_PR_MEASURE_SIMULATED_VALUE))
        return;
    const FloatM &simValue(simValueToPossibleUtlVoid(simValueMap[pin][site]));
    
    // priority 2
    const VIMeasureTypeS &myMeasureType(measureTypeMap[pin][site]);
    const VIMeasureModeS &myMeasureMode(static_cast<VIMeasureModeS>(measureModeMap[pin][site]));
    if ((myMeasureType == VI_MEASURE_I) && PropertyExists(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT))
    {
        if (myMeasureMode == VI_MEASURE_AVERAGE)
        {
            const FloatM1D simValueM1D(1, simValue);
            GDTTimeoutRestore timeoutRestore(pin, site, false, true);
            VI.MeasureIAverage(pins, result, simValueM1D);

            const MEASURE_VALUE resultForMe(result[site][0]);

            updateMeasurements(pin, site, NO_MEASUREMENT, resultForMe, NO_MEASUREMENT);
        } 
        else
        {
            const auto samplesRequested(VI.GetMeasureSamples(pin)[site]);

            result = doMeasureSamples(pins, site, slot, SAMPLES_CURRENT, samplesRequested, simValue);
        }
    } 
    else if ((myMeasureType == VI_MEASURE_V) && PropertyExists(VI_GDT_PR_MEASURE_VALUE))
    {
        if (myMeasureMode == VI_MEASURE_AVERAGE)
        {
            const FloatM1D simValueM1D(1, simValue);
            GDTTimeoutRestore timeoutRestore(pin, site, false, true);
            VI.MeasureVAverage(pins, result, simValueM1D);

            const MEASURE_VALUE resultForMe(result[site][0]);

            updateMeasurements(pin, site, resultForMe);
        } 
        else
        {
            const auto samplesRequested(VI.GetMeasureSamples(pin)[site]);

            result = doMeasureSamples(pins, site, slot, SAMPLES_VOLTAGE, samplesRequested, simValue);
        }
        
    } 
    else if (isDiffMeas(myMeasureType) && PropertyExists(VI100_VI_GDT_PR_VDIFF_MEAS))
    {
        if (myMeasureMode == VI_MEASURE_AVERAGE)
        {
            bool bSync = false;
            const PinM& refPin = RefPinsInfo::GetInstance().GetRefPin(pin, site, bSync);
            if (!bSync) {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                                "[GDT] RefPin is out of sync. Please find RefPins first and then select one from the list as a RefPin", pins,
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);                                
                return;
            }
            FloatM1D simValueM1D(1, simValue);

            GDTTimeoutRestore timeoutRestore(pin, site, true, true);
            VI.MeasureVdiffAverage(pin, refPin, result, simValueM1D);

            const MEASURE_VALUE resultForMe(result[site][0]);
            updateMeasurements(pin, site, NO_MEASUREMENT, NO_MEASUREMENT, resultForMe);
        } 
        else
        {
            const auto samplesRequested(VI.GetMeasureSamples(pin)[site]);
            result = doMeasureSamples(pins, site, slot, SAMPLES_VDIFF, samplesRequested, simValue);
        }
    } 
    else if (isDiffCompoundMeas(myMeasureType) && PropertyExists(VI100_VI_GDT_PR_VDIFF_MEAS))
    {
        //In order to have the same behavior with VI_MEASURE_V, VI_MEASURE_I, VI_MEASURE_VDIFF, call ClearMeasurements() before executing StartMeasure
        VI.ClearMeasurements(pin);

        if (myMeasureMode == VI_MEASURE_AVERAGE)
        {
            doMeasureStart(pins, site, slot, myMeasureType, myMeasureMode);
            doReadMeasureAverage(pins, site, result);
        } 
        else
        {
            const auto samplesRequested(VI.GetMeasureSamples(pin)[site]);
            doMeasureStart(pins, site, slot, myMeasureType, myMeasureMode);

            FloatS simValueS((simValue == UTL_VOID) ? UTL_VOID : simValue[site]);
            const ResultsStore results(pin, site, myMeasureType, samplesRequested, name, simValueS);
            const MEASURE_VALUE myLastMVD(results[0].getLast()), myLastMI(results[1].getLast());
            updateMeasurements(pin, site, NO_MEASUREMENT, myLastMI, myLastMVD);
        }
    } 
    else if ( isCompoundMeas(myMeasureType) && PropertyExists(VI_GDT_PR_MEASURE_VALUE) && PropertyExists(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT))
    {
        //In order to have the same behavior with VI_MEASURE_V, VI_MEASURE_I, VI_MEASURE_VDIFF, call ClearMeasurements() before executing StartMeasure
        VI.ClearMeasurements(pin);

        if (myMeasureMode == VI_MEASURE_AVERAGE)
        {
            doMeasureStart(pins, site, slot, myMeasureType, myMeasureMode);
            doReadMeasureAverage(pins, site, result);
        } 
        else
        {
            const auto samplesRequested(VI.GetMeasureSamples(pin)[site]);
            doMeasureStart(pins, site, slot, myMeasureType, myMeasureMode);
            
            FloatS simValueS((simValue == UTL_VOID) ? UTL_VOID : simValue[site]);
            ResultsStore results(pin, site, myMeasureType, samplesRequested, name, simValueS);
            const MEASURE_VALUE myLastMV(results[0].getLast()), myLastMI(results[1].getLast());
            updateMeasurements(pin, site, myLastMV, myLastMI, NO_MEASUREMENT);
        }
    }
}

void VI100_GDT_Instrument::updateMeasurements(const PinM &pin, const SITE site, const MEASURE_VALUE voltageMeasurement, const MEASURE_VALUE currentMeasurement, const MEASURE_VALUE vDiffMeasurement)
{
    const int pinIndex(pinToPinNumMap[pin]);

    if (voltageMeasurement == NO_MEASUREMENT)
    {
        SetPropertyValueStringS(VI_GDT_PR_MEASURE_VALUE, pinIndex, site, NOT_AVAILABLE);
        lastVoltageReading[pin][site].reset();
    } else
    {
        const double &voltage(*voltageMeasurement);
        const StringS voltageStr(stringFromFloat(voltage, 3, VOLTS));

        SetPropertyValueStringS(VI_GDT_PR_MEASURE_VALUE, pinIndex, site, voltageStr);
        lastVoltageReading[pin][site] = voltage;
    }
        
    if (currentMeasurement == NO_MEASUREMENT)
    {
        SetPropertyValueStringS(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT, pinIndex, site, NOT_AVAILABLE);
        lastCurrentReading[pin][site].reset();
    } else
    {
        const double &current(*currentMeasurement);
        const StringS currentStr(stringFromFloat(current, 3, AMPERES));

        SetPropertyValueStringS(VI100_VI_GDT_PR_MEASURE_VALUE_CURRENT, pinIndex, site, currentStr);
        lastCurrentReading[pin][site] = current;
    }

    if (vDiffMeasurement == NO_MEASUREMENT)
    {
        SetPropertyValueStringS(VI100_VI_GDT_PR_VDIFF_MEAS, pinIndex, site, NOT_AVAILABLE);
        lastDiffVoltageReading[pin][site].reset();
    } else
    {
        const double &diffVoltage(*vDiffMeasurement);
        const StringS diffVoltageStr(stringFromFloat(diffVoltage, 3, VOLTS));

        SetPropertyValueStringS(VI100_VI_GDT_PR_VDIFF_MEAS, pinIndex, site, diffVoltageStr);
        lastDiffVoltageReading[pin][site] = diffVoltage;
    }
}

////////////////////////////////////////////////////////////////////////////////
//

extern std::stack<void (*)()> utl_program_error_handler_stack;

namespace {

//RAII ensures the destructor is called even exception is thrown.
class GDTErrorHandlerWrapper {
public:
    int GetErrorNum() const { return errorNum; }
    GDTErrorHandlerWrapper() {
        errorNum = 0;
        oriHandler = utl_program_error_handler_stack.empty() ? nullptr : utl_program_error_handler_stack.top();
        UTL_InstallErrorHandler(VI100GDTErrorHandler);
    }
    ~GDTErrorHandlerWrapper() {
        UTL_UninstallErrorHandler();
    }

private:
    static void VI100GDTErrorHandler() {
        if (oriHandler)
            oriHandler();
        ++errorNum;
    }

private:
    static void (*oriHandler)();
    static int errorNum;;
};
void (*GDTErrorHandlerWrapper::oriHandler)() = nullptr;
int GDTErrorHandlerWrapper::errorNum = 0;

}

void VI100_GDT_Instrument::DoOperation(PinML const &pins, int operation)
{
    FloatM1D measureAverage(1, 0);
    const PinM &pin(pins[0]);
    const SITE site(ActiveSites.Begin().GetValue());
    const int slot(pin.GetSlotNumber()[site]);
    const std::string name(pin.GetChannelName(site));
    
    GDTErrorHandlerWrapper errHandlerWrapper;

    switch (operation)
    {
        // Read Meas. Averages
        case VI_GDT_OP_MEASURE_READ_AVE :
        {
            FloatM1D result(1);
            doReadMeasureAverage(pins, site, result);
            updatePowerMeasurement(pins, site);
            break;
        }

        // Measure Immediate
        case VI_GDT_OP_MEASURE :
        {   
            doMeasImmed(pins, site, slot, name);
            updatePowerMeasurement(pins, site);
            break;
        }

        /*case VI_GDT_PLOT_WAVEFORM:
            plot(pins, operation);
            break;*/
        case VI100_VI_GDT_EXEC_KELVIN_TEST:
            doKelvinTest(pins, site);
            break;
        case VI100_VI_GDT_OP_CLEAR_READ_ALARMS:
            VI.ReadAlarms(pins); 
            break;
        case VI_GDT_OP_INITIALIZE: // priority 2
            VI.Initialize(pin);
            break;
        case VI_GDT_OP_MEASURE_INITIALIZE:
            VI.InitializeMeasure(pin);
            prGDT_SimulatedValue->set_unit_string(VOLTS);
            break;
        case VI_GDT_OP_MEASURE_CLEAR: // priority 2
            VI.ClearMeasurements(pin);
            break;
        case VI_GDT_OP_MEASURE_START: // "Start Measure"
        {
            
            const VIMeasureTypeS &myMeasureType(measureTypeMap[pin][site]);
            const VIMeasureModeS &myMeasureMode(static_cast<VIMeasureModeS>(measureModeMap[pin][site]));

            doMeasureStart(pins, site, slot, myMeasureType, myMeasureMode);
            
            break;
        }
        case VI100_VI_GDT_OP_PLOT_ADC_DATA:
        {
            launchVoltMeter(name);
            break;
        }
        case VI_GDT_OP_MEASURE_PLOT_SAMPLES:
        {
            // call ReadMeasureSamples then plot the data
            /*const auto samplesRequested(VI.GetMeasureSamples(pin)[site]);
            FloatM mySimValue(simValueToPossibleUtlVoid(simValueMap[pin][site]));

            FloatM1D results, simResult(samplesRequested, mySimValue);
            VI.ReadMeasureSamples(pin, results, simResult);
            */
            const VIMeasureTypeS &myMeasureType(measureTypeMap[pin][site]);
            const auto samplesRequested(VI.GetMeasureSamples(pin)[site]);
            const FloatS mySimValue(simValueToPossibleUtlVoidSiteless(simValueMap[pin][site]));
            const ResultsStore results(pin, site, myMeasureType, samplesRequested, name, mySimValue);

            results.plot();
            break;
        }
        case VI_GDT_OP_WAVEFORM_START:
        {
            VI.StartWaveform(pins);
            break;
        }
        case VI_GDT_OP_WAVEFORM_STOP:
        {
            VI.StopWaveform(pins);
            break;
        }        
        case VI_GDT_OP_WAVEFORM_LOAD:
        {
            if (latestActivePins != pins) {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name is not yet specified. Collect the loaded waveforms first, and then specify one", pins,
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);                                
            }
            else if (_selectedWfName != "") {
                VI.SelectWaveform(_selectedWfName, pins);       
                VI.PrepareWaveform();
            }
            else {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name is not yet specified.", pins,
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);                
            }
            break;
        }
        case VI_GDT_OP_COLLECT_REF_PINS:
        {
            //construct the refpin information
            
        }
        case VI100_VI_GDT_OP_COLLECT_LOADED_WAVEFORM:
        {
            //the first time
            if (latestActivePins.GetNumPins() == 0) {
                latestActivePins = pins;
                latestActiveSite = site;
            }
            else {
                previousActivePins = latestActivePins;
                latestActivePins = pins;
                latestActiveSite = site;
            }
            break;
        }
        default:
            break;
    }
    if (errHandlerWrapper.GetErrorNum() == 0) //no error
        set_error_string("");
    return;
}
