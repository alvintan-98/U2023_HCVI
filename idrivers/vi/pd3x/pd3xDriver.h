#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
///////////////////////////////////////////////////////
// Digital physical driver for PD3x on Diamondx.
///////////////////////////////////////////////////////
#include "UTLDriver.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include <math.h>

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

namespace {

    typedef enum { patTrig, cpuTrig } TrigType; 
    class TrigRsrc{
    public:
        TrigType trigType;
        LTXC::Core::Resource const segRsrc;

        TrigRsrc(TrigType type, LTXC::Core::Resource const &rsrc) :
            trigType(type), segRsrc(rsrc) {}
    };
    typedef std::vector<TrigRsrc> TrigVec;

    // force voltage range
    const double FV_RANGE_12p5V(LTXC::PD3x::MAX_COMPLIANCE_MODE_12p5V);     // 12.5 V
    const double FV_RANGE_25V(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);         // 25 V

    // measure voltage ranges
    const double MV_RANGE_n2V(LTXC::PD3x::MIN_COMPLIANCE_MODE_25V);         // -2 V
    const double MV_RANGE_6p25V(6.25);                                      // 6.25 V
    const double MV_RANGE_12p5V(LTXC::PD3x::MAX_COMPLIANCE_MODE_12p5V);     // 12.5 V
    const double MV_RANGE_25V(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);         // 25 V

    const double MIN_MV_RANGE_n2V(LTXC::PD3x::MIN_COMPLIANCE_MODE_25V);     // -2 V
    const double MAX_MV_RANGE_n2V(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);     // 25 V
    const double MIN_MV_RANGE_6p25V(0.0);                                   // 0 V
    const double MAX_MV_RANGE_6p25V(MV_RANGE_6p25V);                        // 6.25 V
    const double MIN_MV_RANGE_12p5V(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V); // -12.5 V
    const double MAX_MV_RANGE_12p5V(LTXC::PD3x::MAX_COMPLIANCE_MODE_12p5V); // 12.5 V
    const double MIN_MV_RANGE_25V(0.0);                                     // 0 V
    const double MAX_MV_RANGE_25V(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);     // 25 V

    // force current range
    const double FI_RANGE_4mA(4e-3);             // 4 mA
    const double FI_RANGE_4mA_DIAG(4.32e-3);     // 4.32 mA for Mt. Evans

    // measure current range
    const double MI_RANGE_4uA(4e-6);             // 4 uA
    const double MI_RANGE_40uA(40e-6);           // 40 uA
    const double MI_RANGE_400uA(400e-6);         // 400 uA
    const double MI_RANGE_4mA(4e-3);             // 4 mA

    enum  {
        BIT_MI_RANGE_4uA   = 0,
        BIT_MI_RANGE_40uA  = 1,
        BIT_MI_RANGE_400uA = 2,
        BIT_MI_RANGE_4mA   = 3,
    };

    // TODO: put back this line and remove the next line when FW supports power consumption
    //const double ICLAMP_4mA (4.096e-3);          // 4.096 mA
    const double ICLAMP_2mA (2.048e-3);          // 2.048 mA

    const double MAX_VOLTAGE(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);     // 25 V    = max voltage for both compliance modes
    const double MIN_VOLTAGE(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V);   // -12.5 V = min voltage for both compliance modes
    const double MAX_VOLTAGE_CPM_25V(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);     // 25 V
    const double MIN_VOLTAGE_CPM_25V(LTXC::PD3x::MIN_COMPLIANCE_MODE_25V);     // -2 V
    const double MAX_VOLTAGE_CPM_12p5V(LTXC::PD3x::MAX_COMPLIANCE_MODE_12p5V); // 12.5 V
    const double MIN_VOLTAGE_CPM_12p5V(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V); // -12.5 V

    const double MAX_VFORCE(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);      // 25 V    = max vforce for both compliance modes
    const double MIN_VFORCE(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V);    // -12.5 V = min vforce for both compliance mdoes
    const double MAX_VFORCE_CPM_25V(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);     // 25 V
    const double MIN_VFORCE_CPM_25V(LTXC::PD3x::MIN_COMPLIANCE_MODE_25V);     // -2 V
    const double MAX_VFORCE_CPM_12p5V(LTXC::PD3x::MAX_COMPLIANCE_MODE_12p5V); // 12.5 V
    const double MIN_VFORCE_CPM_12p5V(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V); // -12.5 V
    // TODO: put back this line and remove the next line when FW supports power consumption
    //const double MAX_IFORCE(4e-3);                      // +4 mA
    const double MAX_IFORCE(2e-3);                      // +2 mA
    const double MIN_IFORCE(-MAX_IFORCE);               // -2 mA

    const double MAX_FV_RANGE(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);   // 25 V    = max fvrange for both compliance modes
    const double MIN_FV_RANGE(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V); // -12.5 V = min fvrange for both compliance modes
    const double MAX_FV_RANGE_CPM_25V(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);     // 25 V
    const double MIN_FV_RANGE_CPM_25V(LTXC::PD3x::MIN_COMPLIANCE_MODE_25V);     // -2 V
    const double MAX_FV_RANGE_CPM_12p5V(LTXC::PD3x::MAX_COMPLIANCE_MODE_12p5V); // 12.5 V
    const double MIN_FV_RANGE_CPM_12p5V(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V); // -12.5 V

    const double MAX_MV_RANGE(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);   // 25 V    = max mvrange for both compliance modes
    const double MIN_MV_RANGE(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V); // -12.5 V = min mvrange for both compliance modes
    const double MAX_MV_RANGE_CPM_25V(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);     // 25 V
    const double MIN_MV_RANGE_CPM_25V(LTXC::PD3x::MIN_COMPLIANCE_MODE_25V);     // -2 V
    const double MAX_MV_RANGE_CPM_12p5V(LTXC::PD3x::MAX_COMPLIANCE_MODE_12p5V); // 12.5 V
    const double MIN_MV_RANGE_CPM_12p5V(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V); // -12.5 V

    const double MAX_MI_RANGE(MI_RANGE_4mA);                // +4 mA
    const double MIN_MI_RANGE(-MI_RANGE_4mA);               // -4 mA
    const double MAX_FI_RANGE(FI_RANGE_4mA);                // +4 mA
    const double MIN_FI_RANGE(-FI_RANGE_4mA);               // -4 mA
    const double MAX_FI_RANGE_DIAG(FI_RANGE_4mA_DIAG);      // +4.32 mA
    const double MIN_FI_RANGE_DIAG(-FI_RANGE_4mA_DIAG);     // -4.32 mA

    const double MAX_VCLAMP(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);     // 25 V    = max vclamp for both compliance modes
    const double MIN_VCLAMP(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V);   // -12.5 V = min vclamp for both compliance modes
    const double MAX_VCLAMP_CPM_25V(LTXC::PD3x::MAX_COMPLIANCE_MODE_25V);     // 25 V
    const double MIN_VCLAMP_CPM_25V(LTXC::PD3x::MIN_COMPLIANCE_MODE_25V);     // -2 V
    const double MAX_VCLAMP_CPM_12p5V(LTXC::PD3x::MAX_COMPLIANCE_MODE_12p5V); // 12.5 V
    const double MIN_VCLAMP_CPM_12p5V(LTXC::PD3x::MIN_COMPLIANCE_MODE_12p5V); // -12.5 V

    // TODO: put back these two lines and remove the next two lines when FW supports power consumption
    //const double MAX_ICLAMP(ICLAMP_4mA);                              // +4.096 mA
    //const double MIN_ICLAMP(-ICLAMP_4mA);                             // -4.096 mA
    const double MAX_ICLAMP(ICLAMP_2mA);                              // +2.048 mA
    const double MIN_ICLAMP(-ICLAMP_2mA);                             // -2.048 mA
    const double MAX_ICLAMP_DIAG(4.32e-3);                            // +4.32 mA
    const double MIN_ICLAMP_DIAG(-MAX_ICLAMP_DIAG);                   // -4.32 mA
    const double MAX_ICLAMP_HI(MAX_ICLAMP);                           // +2.048 mA TODO: put back comment "+4.096 mA" when FW supports power consumption
    const double MAX_ICLAMP_LO(0.0);                                  // 0A
    const double MIN_ICLAMP_HI(0.0);                                  // 0A
    const double MIN_ICLAMP_LO(MIN_ICLAMP);                           // -2.048 mA TODO: put back comment "-4.096 mA" when FW supports power consumption
    const double DEF_VCLAMP_POS(MAX_VCLAMP);                          // 25 V
    const double DEF_VCLAMP_NEG(MIN_VCLAMP);                          // -12.5 V
    const double DEF_ICLAMP(2e-3);                                    // +2 mA, changed default from 4.096 mA to reduce power consumption
    const double DEF_VOLTAGE(0.0);                                    // 0 V
    const double DEF_CURRENT(10e-6);                                  // 10 uA
    const double DEF_FV_RANGE(LTXC::PD3x::MAX_COMPLIANCE_MODE_12p5V); // 12.5 V
    const double DEF_MV_RANGE(MV_RANGE_12p5V);                        // 12.5 V
    const double DEF_FI_RANGE(FI_RANGE_4mA);                          // 4 mA
    const double DEF_MI_RANGE(MI_RANGE_4mA);                          // 4 mA
    const double MIN_INIT(0.0);

    const double DEF_FILTER_FREQUENCY(0.0); //not supported

    const double MIN_TIMEOUT(0.0);
    const double MAX_TIMEOUT(120.0);
    const double DEF_TIMEOUT(1.0);

    const double DEF_DUTY_CYCLE_CREDIT(1.0);

    // TODO: remove this line when the Functional Spec is updated
    const double MV_RANGE_n2V_LSB(190.735e-6);  

    const double DataTolerence(1.0e-9);           // tolerence when compare float point value

    inline double getILsbWeight(double lsbVal, double iRange)
    {
        double lsb(lsbVal);
        if (iRange <= MI_RANGE_4uA)
            lsb *= 1.0;
        else if (iRange <= MI_RANGE_40uA)
            lsb *= 10.0;
        else if (iRange <= MI_RANGE_400uA)
            lsb *= 100.0;
        else if (iRange <= MI_RANGE_4mA)
            lsb *= 1000.0;
        return lsb;
    }

    // straight binary conversion from double to unsigned int
    inline unsigned int convertDouble2Int(double fval, double rangeLsb) {
        return static_cast<unsigned int>(static_cast<int>(round(fabs(fval)/rangeLsb)));
    }

    // two's complement conversion from double to unsigned int
    inline unsigned int convertDouble2Int(double val, double lsb, unsigned int usedBits)
    {
        unsigned int hwVal(round(fabs(val)/lsb));
        if (val < 0)
            hwVal = ~hwVal + 1;
        hwVal &= usedBits;
        return hwVal;
    }

    // straight binary conversion from long to double
    inline double convertInt2Double(long ival, double rangeLsb) {
        return (ival * rangeLsb);
    }

    // two's complement conversion from int to double 
    inline double convertSignInt2Double(int hwVal, double lsb, unsigned int usedBits)
    {
        unsigned int const signedBit((~usedBits >> 1) & usedBits);
        bool neg(false);
        if (hwVal & signedBit) {
            hwVal = ~hwVal + 1;
            neg = true;
        }
        double fVal((hwVal & usedBits) * lsb);
        if (neg)
            fVal = -fVal;
        return fVal;
    }

    // promote force voltage range
    inline bool promoteFVRange(
        LTXC::PD3x::ComplianceMode const & complianceMode,
        double const & range,
        double & actualRange)
    {
        bool status(true);
        if (complianceMode == LTXC::PD3x::COMPLIANCE_MODE_12p5V) {
                actualRange = MV_RANGE_12p5V;
        } else if (complianceMode == LTXC::PD3x::COMPLIANCE_MODE_25V) {
                actualRange = MV_RANGE_25V;
        } else {
            status = false; // this should not happen since compliance mode should be set
        }
        return status;
    }

    // promote current force or current clamp to 10uA if the absolute value of iForce/iClamp is less than 10uA
    inline double promoteIValue(double iValue)
    {
        double actualIValue(iValue);
        double const absIValue(fabs(iValue));
        if (absIValue < DEF_CURRENT) {
            if (iValue >= 0.0)
                actualIValue = DEF_CURRENT;
            else
                actualIValue = -DEF_CURRENT;
        }
        return actualIValue; 
    }

    // promote measure voltage range
    inline bool promoteMVRange(
        LTXC::PD3x::ComplianceMode const & complianceMode,
        double const & range,
        double & actualRange)
    {
        bool status(true);
        if (complianceMode == LTXC::PD3x::COMPLIANCE_MODE_12p5V) {
            if (range <= MAX_MV_RANGE_6p25V && range >= MIN_MV_RANGE_6p25V)
                actualRange = MV_RANGE_6p25V;
            else
                actualRange = MV_RANGE_12p5V;
        } else if (complianceMode == LTXC::PD3x::COMPLIANCE_MODE_25V) {
            if (range <= MAX_MV_RANGE_25V && range >= MIN_MV_RANGE_25V)
                actualRange = MV_RANGE_25V;
            else
                actualRange = MV_RANGE_n2V;
        } else {
            status = false; // this should not happen since compliance mode should be set
        }
        return status;
    }

    // promote measure current range
    inline void promoteMIRange(
        double const & range,
        double & actualRange)
    {
        double const rng(fabs(range) - DataTolerence);
        if (     rng <= MI_RANGE_4uA)
            actualRange = MI_RANGE_4uA;
        else if (rng <= MI_RANGE_40uA)
            actualRange = MI_RANGE_40uA;
        else if (rng <= MI_RANGE_400uA)
            actualRange = MI_RANGE_400uA;
        else if (rng <= MI_RANGE_4mA)
            actualRange = MI_RANGE_4mA;
    }

    inline unsigned int getMIRangeSelBit(const double & iRange)
    {
        unsigned int iRangeSel(BIT_MI_RANGE_4mA);
        if (iRange <= MI_RANGE_4uA)
            iRangeSel = BIT_MI_RANGE_4uA;
        else if (iRange <= MI_RANGE_40uA)
            iRangeSel = BIT_MI_RANGE_40uA;
        else if (iRange <= MI_RANGE_400uA)
            iRangeSel = BIT_MI_RANGE_400uA;
        else if (iRange <= MI_RANGE_4mA)
            iRangeSel = BIT_MI_RANGE_4mA;
        return iRangeSel;
    }

    double const DEF_MEASURE_INVALID(UTL_FAIL_VALUE);
    unsigned int const MIN_MEASURE_SAMPLES_AVGCOUNT(1);
    unsigned int const MAX_MEASURE_SAMPLES_AVGCOUNT(128);
    unsigned int const DEF_MEASURE_SAMPLES_AVGCOUNT(MIN_MEASURE_SAMPLES_AVGCOUNT);
    unsigned int const MIN_MEASURE_SAMPLES(1);
    unsigned int const MAX_MEASURE_SAMPLES(131072); // external memory increase to 128K
    unsigned int const MAX_INTERNAL_SAMPLES(128);
    unsigned int const DEF_MEASURE_SAMPLES(MIN_MEASURE_SAMPLES);
    // NOTE: For 40 channel mode, it will be 286 (or 2.86us).
    // For 80 channel mode, it will be 500 (or 5us).
    unsigned int const DEF_SAMPLE_INT_VAL(819); // 8.19us is a user default sample rate without license
    unsigned int const MIN_SAMPLE_INT_VAL_40_CHANNEL_MODE(286);
    unsigned int const MIN_SAMPLE_INT_VAL_80_CHANNEL_MODE(500); // 5us
    double const DEF_RESYNC_INT_DELAY(7.5e-6); // 1.5 times the default meas delay (SAMPLE_INT = 5us)
    double const DEF_TRIG_PROP_DELAY(2e-6);    // trigger prop delay (2us)
    double const MEASURE_SAMPLE_PERIOD_LSB = 10e-9;
    double const MIN_MEASURE_SAMPLE_PERIOD = convertInt2Double(MIN_SAMPLE_INT_VAL_40_CHANNEL_MODE, MEASURE_SAMPLE_PERIOD_LSB); // 2.86us
    double const MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS = convertInt2Double(MIN_SAMPLE_INT_VAL_80_CHANNEL_MODE, MEASURE_SAMPLE_PERIOD_LSB); // 5us
    double const MAX_MEASURE_SAMPLE_PERIOD(128e-6);                                // 128us
    double const MEASURE_SAMPLE_LSB(95.367e-6);
    double const MIN_MEASURE_MIN_DELAY(MIN_MEASURE_SAMPLE_PERIOD);                 // 2.86us
    double const MAX_MEASURE_MIN_DELAY(MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS);     // 5us
    double const MIN_MEASURE_DELAY(MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS);         // 5us
    double const MAX_MEASURE_DELAY(MAX_MEASURE_SAMPLE_PERIOD);                     // 128us
    double const MIN_MEASURE_DELAY_LICENSE_40_CHANNELS(MIN_MEASURE_MIN_DELAY);     // 2.86us
    double const MAX_MEASURE_DELAY_LICENSE_40_CHANNELS(4.12e-6);                   // 4.12us (= PD2x MIN_MEASURE_MIN_DELAY)
    double const MIN_MEASURE_DELAY_LICENSE_80_CHANNELS(MAX_MEASURE_MIN_DELAY);     // 5us
    double const MAX_MEASURE_DELAY_LICENSE_80_CHANNELS(8.19e-6);                   // 8.19us (= PD2x MAX_MEASURE_MIN_DELAY)
    double const DEF_MEASURE_MIN_DELAY(MAX_MEASURE_MIN_DELAY);                     // 5us
    double const DEF_MEASURE_SAMPLE_PERIOD(MAX_MEASURE_DELAY_LICENSE_80_CHANNELS); // 8.19us

    unsigned const HALF_VI_CHANNELS_PER_BOARD_PD3x(160);

    int const SYNCLINE_INVALID(-1);
    int const MIN_SYNCLINE(SYNCLINE_INVALID);
    int const MAX_SYNCLINE(9);
    int const DEF_SYNCLINE(SYNCLINE_INVALID);
    double const MIN_MEASURE_TRIGGER_DELAY(0.0);
    double const MAX_MEASURE_TRIGGER_DELAY(81.91e-6);
    double const DEF_MEASURE_TRIGGER_DELAY(MIN_MEASURE_TRIGGER_DELAY);
    double const MEASURE_TRIGGER_DELAY_LSB(10e-9);
};

class PD3x_DRIVER : public UTL_DRIVER
{
public:
    typedef std::set<int> pd3xSegmentsUsed;

    PD3x_DRIVER();
    virtual ~PD3x_DRIVER();

    void Initialize(UTL_DRIVER_MODE mode );
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    void ProcessEvent(UTL_DRIVER_EVENT event);

    static int GetHWTypePD3x() { return hwTypePD3x; }
    static utl_HWAttr& GetPD3xHWAttrFilter();

    static bool CheckLicense(const std::string feature, const int numLicenses);
    static pd3xSegmentsUsed getSegmentsUsed(const utl_IPinML& pins);
    static void updateHighAccuracySegmentsLicensed(pd3xSegmentsUsed segsUsed) { HighAccuracySegLicensed = segsUsed;}
    static void updateHighSpeedSegmentsLicensed(pd3xSegmentsUsed segsUsed) { HighSpeedSegLicensed = segsUsed; };
    static pd3xSegmentsUsed getHighSpeedLicensedSegs() { return HighSpeedSegLicensed; }
    static pd3xSegmentsUsed getHighAccuracyLicensedSegs() { return HighAccuracySegLicensed; }
    static int getNumHighAccuracySegmentsLicensed() { return HighAccuracySegLicensed.size(); }
    static int getNumHighSpeedSegmentsLicensed() { return HighSpeedSegLicensed.size(); }
    

private:
    static int hwTypePD3x;
    int maxChannels;

    static std::map<LTXC::Core::Resource, pd3xSegmentsUsed> RsrcToSegmentsUsed;
    static pd3xSegmentsUsed HighAccuracySegLicensed;
    static pd3xSegmentsUsed HighSpeedSegLicensed;

    void setDefaultCaches(const utl_IPinML & iPins);
    void handlePostLoad(int displayCheckAndClearStatus);
    void handleEndOfTest(int displayCheckAndClearStatus);    
    void handlePostUnload();
    void handleResetTest();
    void verifyAdapterBoard();
};



