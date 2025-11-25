// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Sandeep Sharma 
// Module: EVe_DCTest.hxx
// Created: Sept 08, 2003
// Description:
//
// History:
//    09-08-03  ss  Initial version
//    10-08-03  glm Added validate_test_digital_dc function
//    10-12-05  ss  Added support Serial testing.

#ifndef EVE_DCTest_HXX
#define EVE_DCTest_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>


extern tr_float_t EVt_simulated_user_result;  // TestMethod user's simulated result

#define EV_DLOG_PIN_CACHE_SIZE 512

struct DCTest_Dlog_Pgid{
    EV_Pgid pgid;
    float lo_lim;
    float hi_lim;
    float force_val;
    ev_dctest_unit meas_unit;
    int resource_used; // Flag for resource behind the pin - 1 for PPMU, 2 for PMU, 3 for Analog Pin
    int cached_tch;
};

class EVe_DCTest
    : public EVe_BaseEtic
{
public:
    enum Action_E
    {
    TEST,
    VALIDATE,
    IS_PMU
    };
  
    enum Setup_E
    {
        DC_TEST_SETUP,
        DC_REF_SETUP
    };

    EVe_DCTest(Action_E action,
               EV_Pgid pin_def,
	       int averages,
	       tr_float_t delay,
	       ev_RTLS_on_off state,
	       ev_RTLS_meas_method method,
	       ev_RTLS_expected expect,
	       const ev_MinorId& minor_id,
	       const char *source_file,
	       unsigned32 line_num);

    const char* ActionStr() const;
#if TPA
    void MakePpmuMeasurementNormal(EV_Pgid pin_def, int NumOfTch, evTestCh *TchArray, float Delay, ev_RTLS_on_off St);
    void MakePpmuMeasurementSerial(EV_Pgid pin_def, int NumOfTch, evTestCh *TchArray, float Delay, ev_RTLS_on_off St);
#endif

    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    virtual ev_RTLS_types EticType() const;
    virtual void  FormatBreakBefore(char *, int) const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const;
    virtual boolean AllSitesPassed() const;
#if !TPA
    void    SetSiteResult(boolean result, ev_SiteNumber site = ev_AllSites);
    void    SetTestType(ev_dctest_unit test_type);
    ev_dctest_unit   GetTestType() const;
#endif

private:
    Action_E Action;
    EV_Pgid PinDef;
    volatile int TCSetupNum;
    Setup_E TCSetupType;
    volatile boolean TCSetupReqDone;
    volatile boolean TCSetupWaiting;
    ev_dctest_unit TestType;
    int Averages;
    float Delay;
    ev_RTLS_on_off State;
    ev_RTLS_meas_method MeasMethod;
    ev_RTLS_expected Expect;
    char LogMsg[128];
    ev_multi_boolean Result;
    volatile boolean TPADone;  // ETIC Driver execution complete
    float MeasVal[ev_LAST_AP+1]; // to include Analog pins
    boolean ResultAttr[ev_LAST_AP+1];// to include  Analog pins
    int MeasResource[ev_LAST_AP+1]; // TRUE if PPMU
    EV_Pgid DlogPgid[ev_LAST_AP+1];  // Datalog PGID for tester channel
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site
    float EVe_simulated_user_result;  // for TPA server to return in simulation mode  
    volatile EVe_TMSCommBlock Data;   // Used to send Array Data to TPA
    boolean DlogOFF; // datalog flag : TRUE if datalog is OFF

    // The dlog_pgid array, which was local to the DataLog() method, is now part of the
    // class so that it can be shared with the UpdateTestSummary() method.  This eliminates
    // the need to collect the same information twice...
    DCTest_Dlog_Pgid dlog_pgid[EV_DLOG_PIN_CACHE_SIZE];  
    int num_dlog_pgid;
    boolean DlogPgidDataCollected;
    void CollectDlogPgidData();

    boolean Pmu_Used;
    bool DisableVoltageClampFixes;

    virtual void TriggerAfterHook() const;
    virtual void BreakAfterHook() const;
    virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultFloat(EV_Pgid pgid, ev_multi_float& result) const;
    virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultAttr(EV_Pgid pgid, ev_multi_boolean& m_boolean) const;
    ETIC_DECLARATIONS(EVe_DCTest);
};

#if !TPA

#endif//#if !TPA
#endif
