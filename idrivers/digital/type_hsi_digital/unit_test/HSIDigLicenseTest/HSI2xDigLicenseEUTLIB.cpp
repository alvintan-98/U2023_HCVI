//-----------------------------------------------------------------------------
// HSI2xLicenseEUTLIB.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

#include "stgcore/licensing/client/Licensing.h"
#include <RunTimeData.hxx>


// **************************************************************************************************************** //
// HS-F4G       = upto 2G is free
// HS-TX-LANE   = 8 lanes per board are free
// HS-RX-LANE   = 8 lanes per board are free
// HS-TX-JITTER = No freebees
// HS-TX-OFFSET = No freebees
// HSI1X-TX-M8G = No freebees
// HSI1X-RX-M1M = No freebees
// Number of Licenses needed is always calculated for LoadedSites
// Memory Allocation in Simulator does not reflect memory allocation in HW. 
// --- HW - There are 2 separate memory for TX (8G) and RX (1M), and the usage is tracked independently.
//        - e.g. If a board uses 512 TX momory, TX usage = 512; RX usage = 0;
// --- Simulator - The memory usage for TX and RX are not differentiated and the usage is not tracked independently.
//        - e.g. If a board uses 512 TX momory, TX usage = 512; RX usage = 512;
// **************************************************************************************************************** //


namespace {

    class LicenseRestriction {
    public:
	LicenseRestriction(int num_speed_keys, 
                           int num_driveOffset_keys,
                           int num_JitterMode_keys,
                           int num_tx_lane_keys, 
                           int num_tx_mem_keys)
	{
            IMPORT_UT_CONTEXT();
            FILE *fp = fopen("license_restrictions.xml", "w");
            if (fp != NULL) {
                fprintf(fp, "<?xml version=\"1.0\"?>\n");      
                fprintf(fp, "<root>\n");
                fprintf(fp, "	<feature name=\"HS-TX-JITTER\" count=\"%d\"/>\n", num_JitterMode_keys);
                fprintf(fp, "	<feature name=\"HS-TX-OFFSET\" count=\"%d\"/>\n", num_driveOffset_keys);
                fprintf(fp, "	<feature name=\"HS-F4G\" count=\"%d\"/>\n", num_speed_keys);
                fprintf(fp, "	<feature name=\"HS-TX-LANE\" count=\"%d\"/>\n", num_tx_lane_keys);
                fprintf(fp, "	<feature name=\"HSI1X-TX-M8G\" count=\"%d\"/>\n", num_tx_mem_keys);
                fprintf(fp, "</root>\n");
                fclose(fp);
                
                // Load the new FNE license restriction file:
                try
                {
                    stgcore::Licensing::LoadLicenseRestrictions("./");
                }
                catch(std::exception &e)
                {
                    std::cout << "Exception for LTXC::Licensing::LoadLicenseRestrictions() " << e.what() << std::endl;
                    CHECK(false);
                }
            }
	}
	
	~LicenseRestriction()
	{
	    system("/bin/rm -f license_restrictions.xml");
	}
    };

};

//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------

TEST(MemoryAndDriveOffsetLicenseFail)
{
    std::cout << std::endl << "--------------------------------------------" << std::endl;
    std::cout              << "Testing Memory and DriveOffset License Fail                  " << std::endl;
    std::cout              << "--------------------------------------------" << std::endl;

    int numSpeedLicenseKeys = 0;
    int numDriveOffsetLicenseKeys = 0;
    int numJitterModeLicenseKeys = 0;
    int numTxLaneLicenseKeys = 0;
    int numTxMemoryLicenseKeys = 0;
    PinML pins("AllPins");



    { 
        // Fail
        // 1 TX memory  License requried, 0 TX memory Licenses availabile
        // 8 TX DriveOffset licenses requried, 0 TX memory Licenses availabile
        // 0 Lane Licenses requried  (8 lanes/board are free)

        numDriveOffsetLicenseKeys = 0;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 

        // loadboard with 8 lanes usage, uses 4 TX memory licenses, will fail TX Memory Licenses
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_License_8_lanes_1Slot", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_8_lanes_1Slot") );
        }
        
        // 8 TX DriveOffset licenses requried, 0 TX memory Licenses availabile
        UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid()) {
            
            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);
            
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            
            DIGITAL.SetTimeout(20);
            TMResultM resultM;
            
            // 1 TX memory  License requried, 0 TX memory Licenses availabile
            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);
            
            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }
    }


    {   
        // Fail:  
        // 1 TX nenory License requried, 0 TX memory Licenses availabile
        // 8 TX DriveOffset licenses requried, 8 TX memory Licenses availabile
        numDriveOffsetLicenseKeys = 8;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 

        UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid()) {
            
            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);
            
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            
            DIGITAL.SetTimeout(20);
            TMResultM resultM;
            
            // 1 TX nenory License requried, 0 TX memory Licenses availabile
            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);
            
            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }
    }




     {
        // Lane license check is performed during PROGRAM_PINMAP event.  Setting the adapterboard same as current one will skip this event.
        // To work around this issue, we are forcing a dummy and then the actual load board
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_Empty", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_Empty") );
        }
    }

    { 
        // Fail 
        // 4 TX Memroy licenses required, 0 TX memory Licenses, 
        // 32 TX DriveOffset licenses requried, 8 TX memory Licenses availabile
        // 0 Lane Licenses requried  (8 lanes/board are free)
        
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


     // loadboard with 8 lanes usage, uses 4 TX memory licenses, will fail TX Memory Licenses
     Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_License_8_lanes", EV_LOADBOARD);
     CHECK(lb != NULL);
     if (lb != NULL) {
         EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_8_lanes") );
     }

        
     // 32 TX DriveOffset licenses requried, 0 TX memory Licenses availabile
     UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
     CHECK(setupObjects.Valid());
     if (setupObjects.Valid()) {
            
         SERDES.Connect(pins, SERDES_DCL_TO_DUT);
         
         SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
         SERDES.SetVswing(pins, 0.6);
         
         PatternSetup setup1 = RunTime.GetActivePatternSetup();
         
         DIGITAL.SetTimeout(20);
         TMResultM resultM;
         
         // 4 TX Memroy licenses required, 0 TX memory Licenses, 
         (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);
         
         SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
         ev_RunTime.Zap(TRUE);
     }
    }
}


TEST(LaneAndDriveOffsetLicense)
{
    std::cout << std::endl << "-----------------------------------------" << std::endl;
    std::cout              << "Testing Lane and DriveOffset License Fail             " << std::endl;
    std::cout              << "-----------------------------------------" << std::endl;

    int numSpeedLicenseKeys = 0; 
    int numDriveOffsetLicenseKeys =8;
    int numJitterModeLicenseKeys = 0;
    int numTxLaneLicenseKeys = 0;
    int numTxMemoryLicenseKeys = 4;  // this check is only for lane licenses, allocate 4 mem licenses to allow lane checks to be done
    PinML pins("AllHSIPatternPins");
    PinML gxPins("AllGXPatternPins");

    { 
        // FAIL driveOffset: 
        // 32 driveOffset licenses required, 8 driveOffset licenses available

        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


        // loadboard with 8 lanes usage, error 32 DriveOffset Keys required, 8 available
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_License_8_lanes", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_8_lanes") );
        }

        // 32 driveOffset licenses required, 8 driveOffset licenses available
	UnitTestSetupObjects setupObjects("TestGroup_Mixed", "DCMask", "SerdesLevels", "PatSetupMixed");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            //            DIGITAL.Connect(gxPins, DIGITAL_DCL_TO_DUT);
            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            // should fail driveOffset only, Memory keys should pass
            (void)DIGITAL.TestPattern("BurstMixed", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    { 
        // FAIL: 
        // 32 driveOffset licenses required, 8 driveOffset licenses available

        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


        // loadboard with 8 lanes usage, error 32 DriveOffset Keys required, 8 available
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_License_8_lanes", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_8_lanes") );
        }

        // 32 driveOffset licenses required, 8 driveOffset licenses available
	UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

     {
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_Empty", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_Empty") );
        }
    }


     { 
         // Fail: 
         // 32 DriveOffset licenses required, 0 lane licenses availabile
         // 32 Lane licenses required, 8 Lane licenses availabile


        // loadboard with 32 lanes usage, 8 Lane licenses availabile
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_License_32_lanes", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            // loadboard with 32 lanes usage, 8 Lane licenses availabile
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_32_lanes") );
        }

         // 32 DriveOffset licenses required, 0 lane licenses availabile
	UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    {
        // Lane license check is performed during PROGRAM_PINMAP event.  Setting the adapterboard same as current one will skip this event.
        // To work around this issue, we are forcing a dummy and then the actual load board
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_Empty", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_Empty") );
        }
    }

    { // Pass:32 driveOffset licenses required, 32 driveOffset licenses available
        numDriveOffsetLicenseKeys = 32;
        numTxLaneLicenseKeys = 32;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 

        // loadboard with 32 lanes usage
        Loadboard* lb2 = (Loadboard *)TR_FindSymbol("lb_License_32_lanes", EV_LOADBOARD);
        CHECK(lb2 != NULL);
        if (lb2 != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb2);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_32_lanes") );
        }

	UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }
}



TEST(JitterLicense)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing JitterLicense                     " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    int numSpeedLicenseKeys = 0; 
    int numDriveOffsetLicenseKeys = 32;
    int numJitterModeLicenseKeys = 0;
    int numTxLaneLicenseKeys = 0;
    int numTxMemoryLicenseKeys = 4;  // this check is only for lane licenses, allocate 4 mem licenses to allow lane checks to be done
    PinML pins("AllPins");
    PinML jitterPins("P000");


    { // Fail: 0 lane licenses available, 8 licenses required
        // Load LicenseRestriction File with zero TX Jitter Lane licenses 
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


        // loadboard with 8 Jitter lanes usage
        // will  produce error message 0 licenses available
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_License_8_lanes_1Slot", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_8_lanes_1Slot") );
        }

	UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);
            SERDES.SetJitterMode(pins, SERDES_JT_MODE_ON, "RJ");

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

     {
        // Jitter license check is performed during PROGRAM_PINMAP event.  Setting the adapterboard same as current one will skip this event.
        // To work around this issue, we are forcing a dummy and then the actual load board
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_Empty", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_Empty") );
        }
    }


     { // Fail: 32 Jitter lane licenses required, 0 Jitter lane licenses availabile


        // loadboard with 32 jitter lanes usage, 0 Lane licenses availabile
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_License_32_lanes", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_32_lanes") );
        }

	UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);
            SERDES.SetJitterMode(pins, SERDES_JT_MODE_ON, "RJ");

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

     { // Fail: 4 jitter lane licenses required, 0 jitter lane licenses availabile


        // loadboard with 32 lanes, 4 lanes using jitter, 0 Lane licenses availabile
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_License_32_lanes", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_32_lanes") );
        }

	UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            
            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);
            SERDES.SetJitterMode(jitterPins, SERDES_JT_MODE_ON, "RJ");

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    {
        // Jitter license check is performed during PROGRAM_PINMAP event.  Setting the adapterboard same as current one will skip this event.
        // To work around this issue, we are forcing a dummy and then the actual load board
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_Empty", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_Empty") );
        }
    }

    { // Pass:32 jitter lanes licenses required, 32 jitter lane licenses available
        // Load LicenseRestriction File with 32 TX Lane licenses
        numJitterModeLicenseKeys = 32;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              32, 
                                              numTxMemoryLicenseKeys); 

        // loadboard with 32 jitter lanes usage
        Loadboard* lb2 = (Loadboard *)TR_FindSymbol("lb_License_32_lanes", EV_LOADBOARD);
        CHECK(lb2 != NULL);
        if (lb2 != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb2);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_32_lanes") );
        }

	UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);
            SERDES.SetJitterMode(pins, SERDES_JT_MODE_ON, "RJ");

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    {
        // Jitter license check is performed during PROGRAM_PINMAP event.  Setting the adapterboard same as current one will skip this event.
        // To work around this issue, we are forcing a dummy and then the actual load board
        Loadboard* lb = (Loadboard *)TR_FindSymbol("lb_Empty", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_Empty") );
        }
    }

    { // Pass:8 jitter lanes licenses required, 8 jitter lane licenses available
        // Load LicenseRestriction File with 32 TX Lane licenses
        numJitterModeLicenseKeys = 8;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              32, 
                                              numTxMemoryLicenseKeys); 

        // loadboard with 8 lanes jitter usage
        Loadboard* lb2 = (Loadboard *)TR_FindSymbol("lb_License_8_lanes_1Slot", EV_LOADBOARD);
        CHECK(lb2 != NULL);
        if (lb2 != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb2);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_8_lanes_1Slot") );
        }

	UnitTestSetupObjects setupObjects("TG_Test1", "DCMask", "SerdesLevels", "PatSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);
            SERDES.SetJitterMode(pins, SERDES_JT_MODE_ON, "RJ");

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("Burst1", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

}


TEST(SpeedLicense)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing SpeedLicense                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    int numSpeedLicenseKeys = 0; 
    int numDriveOffsetLicenseKeys = 32;
    int numJitterModeLicenseKeys = 8;
    int numTxLaneLicenseKeys = 32;
    int numTxMemoryLicenseKeys = 4;  // this check is only for lane licenses, allocate 4 mem licenses to allow lane checks to be done


    { // Pass: 2Mz, 0 speed keys required , 0 speed keys available
        // Load LicenseRestriction File with 32 TX Lane licenses
        numJitterModeLicenseKeys = 8;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 

        // loadboard with 8 lanes jitter usage
        Loadboard* lb2 = (Loadboard *)TR_FindSymbol("lb_License_32_lanes_1Slot", EV_LOADBOARD);
        CHECK(lb2 != NULL);
        if (lb2 != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb2);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("lb_License_32_lanes_1Slot") );
        }

        PinML pins("AllHSIPatternPinsHS");

	UnitTestSetupObjects setupObjects("TG_Test2Ghz", "DCMask", "SerdesLevels", "PatSetupHS");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("BurstHS", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    { // Fail: 4Gz, 1 speed keys required , 0 speed keys available
        numJitterModeLicenseKeys = 8;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


        PinML pins("AllHSIPatternPinsHS");

	UnitTestSetupObjects setupObjects("TG_Test4Ghz", "DCMask", "SerdesLevels", "PatSetupHS");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("BurstHS", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    { // Pass: 4Gz, 1 speed keys required , 1 speed keys available
        numSpeedLicenseKeys = 1;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


        PinML pins("AllHSIPatternPinsHS");

	UnitTestSetupObjects setupObjects("TG_Test4Ghz", "DCMask", "SerdesLevels", "PatSetupHS");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("BurstHS", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    { // Fail: 8Gz, 2 speed keys required , 1 speed keys available
        numSpeedLicenseKeys = 1;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


        PinML pins("AllHSIPatternPinsHS");

	UnitTestSetupObjects setupObjects("TG_Test8Ghz", "DCMask", "SerdesLevels", "PatSetupHS");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("BurstHS", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    { // Pass: 8Gz, 2 speed keys required , 2 speed keys available
        numSpeedLicenseKeys = 2;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


        PinML pins("AllHSIPatternPinsHS");

	UnitTestSetupObjects setupObjects("TG_Test8Ghz", "DCMask", "SerdesLevels", "PatSetupHS");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("BurstHS", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    { // Fail: 12Gz, 3 speed keys required , 2 speed keys available
        numSpeedLicenseKeys = 2;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


        PinML pins("AllHSIPatternPinsHS");

	UnitTestSetupObjects setupObjects("TG_Test12Ghz", "DCMask", "SerdesLevels", "PatSetupHS");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("BurstHS", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

    { // Pass: 12Gz, 3 speed keys required , 3 speed keys available
        numSpeedLicenseKeys = 3;
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, 
                                              numDriveOffsetLicenseKeys,
                                              numJitterModeLicenseKeys,
                                              numTxLaneLicenseKeys, 
                                              numTxMemoryLicenseKeys); 


        PinML pins("AllHSIPatternPinsHS");

	UnitTestSetupObjects setupObjects("TG_Test12Ghz", "DCMask", "SerdesLevels", "PatSetupHS");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;

            (void)DIGITAL.TestPattern("BurstHS", true, TM_PASS);

            SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
            ev_RunTime.Zap(TRUE);
        }

    }

}








