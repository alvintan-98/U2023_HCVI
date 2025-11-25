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
	LicenseRestriction(int num_speed_keys, int num_tx_lane_keys, int num_rx_lane_keys, int num_tx_jitter_keys, int num_tx_offset_keys, int num_tx_mem_keys, int num_rx_mem_keys)
	{
            IMPORT_UT_CONTEXT();
            FILE *fp = fopen("license_restrictions.xml", "w");
            if (fp != NULL) {
                fprintf(fp, "<?xml version=\"1.0\"?>\n");      
                fprintf(fp, "<root>\n");
                fprintf(fp, "	<feature name=\"HS-F4G\" count=\"%d\"/>\n", num_speed_keys);
                fprintf(fp, "	<feature name=\"HS-TX-LANE\" count=\"%d\"/>\n", num_tx_lane_keys);
                fprintf(fp, "	<feature name=\"HS-RX-LANE\" count=\"%d\"/>\n", num_rx_lane_keys);
                fprintf(fp, "	<feature name=\"HS-TX-JITTER\" count=\"%d\"/>\n", num_tx_jitter_keys);
                fprintf(fp, "	<feature name=\"HS-TX-OFFSET\" count=\"%d\"/>\n", num_tx_offset_keys);
                fprintf(fp, "	<feature name=\"HSI1X-TX-M8G\" count=\"%d\"/>\n", num_tx_mem_keys);
                fprintf(fp, "	<feature name=\"HSI1X-RX-M1M\" count=\"%d\"/>\n", num_rx_mem_keys);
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

#if 1
TEST(JitterLicense)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing JitterLicense                   " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    int numSpeedLicenseKeys = RunTime.GetCheckedOutLicenses("HS-F4G");
    int numTxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-LANE");
    int numRxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-RX-LANE");
    int numTxJitterLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-JITTER");
    int numTxOffsetLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-OFFSET");
    int numTxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-TX-M8G");
    int numRxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-RX-M1M");

    { // SW License Fail
        // Load LicenseRestriction File with zero license for all features
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_License_8_lanes", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_License_8_lanes") );
        }

        UnitTestSetupObjects baseSetup ("PSetupLicense_2G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupLicense_2G");
        CHECK(prbsSetup.Valid());

        // will produce error message for lack of 24 (8 TX lanes x 3 LoadedSites) Jitter Licenses
        SERDES.SetJitterMode("AllPins", SERDES_JT_MODE_ON);  

        // restricting the number of ActiveSites should have no effect in number of licenses needed
        // should produce error message for lack of 24 (8 TX lanes x 3 LoadedSites) instead of 16 (8 TX lanes x 2 ActiveSites) Jitter Licenses
        Sites origSites(ActiveSites);
        RunTime.SetActiveSites(SITE_1+SITE_2);
        SERDES.SetJitterMode("AllPins", SERDES_JT_MODE_ON);

        // restore ActiveSites 
        RunTime.SetActiveSites(origSites);
        SERDES.SetJitterMode("AllPins", SERDES_JT_MODE_ON);  
    }

    { // SW License Pass
        // Load LicenseRestriction File with 24 (8 TX lanes x 3 LoadedSites) Jitter licenses
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys+24, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        SERDES.SetJitterMode("AllPins", SERDES_JT_MODE_ON);  
    }
}
#endif

//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------

#if 1
TEST(DriveOffsetLicense)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing DriveOffsetLicense              " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    int numSpeedLicenseKeys = RunTime.GetCheckedOutLicenses("HS-F4G");
    int numTxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-LANE");
    int numRxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-RX-LANE");
    int numTxJitterLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-JITTER");
    int numTxOffsetLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-OFFSET");
    int numTxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-TX-M8G");
    int numRxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-RX-M1M");

    { // SW License Fail
        // Load LicenseRestriction File with zero license for all features
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_License_8_lanes", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_License_8_lanes") );
        }

        UnitTestSetupObjects baseSetup ("PSetupLicense_2G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupLicense_2G");
        CHECK(prbsSetup.Valid());

        // will produce error message for lack of 24 (8 lanes x 3 LoadedSites) Offset Licenses
        SERDES.SetDriveOffset("AllPins", 149.0e-9);  

        // restricting the number of ActiveSites should have no effect in number of licenses needed
        // should produce error message for lack of 24 (8 lanes x 3 LoadedSites) instead of 16 (4 lanes x 2 ActiveSites) Offset Licenses
        Sites origSites(ActiveSites);
        RunTime.SetActiveSites(SITE_1+SITE_2);
        SERDES.SetDriveOffset("AllPins", 149.0e-9);

        // restore ActiveSites 
        RunTime.SetActiveSites(origSites);
        SERDES.SetDriveOffset("AllPins", 149.0e-9);  
    }

    { // SW License Pass

        UnitTestSetupObjects baseSetup ("PSetupLicense_2G");

        // Load LicenseRestriction File with 24 (8 lanes x 3 LoadedSites) Offset licenses
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys+24, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        SERDES.SetDriveOffset("AllPins", 149.0e-9);  
    }
}
#endif

#if 1
TEST(LaneLicense)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing LaneLicense                     " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    int numSpeedLicenseKeys = RunTime.GetCheckedOutLicenses("HS-F4G");
    int numTxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-LANE");
    int numRxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-RX-LANE");
    int numTxJitterLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-JITTER");
    int numTxOffsetLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-OFFSET");
    int numTxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-TX-M8G");
    int numRxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-RX-M1M");

    { // SW License Fail
        // Load LicenseRestriction File with zero TX Lane licenses and zero RX Lane licenses
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // loadboard with 16 lanes usage
        // will produce error message for lack of 48 (16 TX lanes x 3 LoadedSites) TX Lane licenses and 42 (14 RX lanes x 3 LoadedSites) RX Lane licenses
        Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_License_16_lanes", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_License_16_lanes") );
        }

        UnitTestSetupObjects baseSetup ("PSetupLicense_2G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupLicense_2G");
        CHECK(prbsSetup.Valid());
    }

    {
        // Lane license check is performed during PROGRAM_PINMAP event.  Setting the adapterboard same as current one will skip this event.
        // To work around this issue, we are forcing a dummy and then the actual load board
        Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_Empty", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_Empty") );
        }
    }

    { // SW License Pass
        // Load LicenseRestriction File with 48 (16 TX lanes x 3 LoadedSites) TX Lane licenses and 42 (14 RX lanes x 3 LoadedSites) RX Lane licenses
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys+48, numRxLaneLicenseKeys+42, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // loadboard with 16 lanes usage
        Loadboard* lb2 = (Loadboard *)TR_FindSymbol("my_lb_License_16_lanes", EV_LOADBOARD);
        CHECK(lb2 != NULL);
        if (lb2 != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb2);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_License_16_lanes") );
        }
    }
}
#endif

#if 1
TEST(SpeedLicense)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing SpeedLicense                    " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    int numSpeedLicenseKeys = RunTime.GetCheckedOutLicenses("HS-F4G");
    int numTxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-LANE");
    int numRxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-RX-LANE");
    int numTxJitterLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-JITTER");
    int numTxOffsetLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-OFFSET");
    int numTxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-TX-M8G");
    int numRxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-RX-M1M");

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_License_16_lanes", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_License_16_lanes") );
    }

    { // SW License Pass
        // Load LicenseRestriction File with zero Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_2G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_2G");
        CHECK(prbsSetup.Valid());
    }

    { // SW License Fail
        // Load LicenseRestriction File with zero Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // will produce error message for lack of 3 (1 x 3 boards) Speed licenses
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_above2G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_above2G");
        CHECK(prbsSetup.Valid());
    }

    { // SW License Pass
        // Load LicenseRestriction File with 3 Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys+3, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // need 3 (1 x 3 boards) Speed licenses
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_above2G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_above2G");
        CHECK(prbsSetup.Valid());
    }


    { // SW License Pass
        // Load LicenseRestriction File with 3 Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys+3, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // need 3 (1 x 3 boards) Speed licenses
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_4G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_4G");
        CHECK(prbsSetup.Valid());
    }

    { // SW License Fail
        // Load LicenseRestriction File with 3 Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys+3, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // will produce error message for lack of 6 (2 x 3 boards) Speed licenses
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_above4G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_above4G");
        CHECK(prbsSetup.Valid());
    }

    { // SW License Pass
        // Load LicenseRestriction File with 6 Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys+6, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // need 8 (2 x 3 boards) Speed licenses
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_above4G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_above4G");
        CHECK(prbsSetup.Valid());
    }


    { // SW License Pass
        // Load LicenseRestriction File with 6 Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys+6, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // need 8 (2 x 4 boards) Speed licenses
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_8G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_8G");
        CHECK(prbsSetup.Valid());
    }

    { // SW License Fail
        // Load LicenseRestriction File with 6 Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys+6, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // will produce error message for lack of 9 (3 x 3 boards) Speed licenses
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_above8G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_above8G");
        CHECK(prbsSetup.Valid());
    }

    { // SW License Pass
        // Load LicenseRestriction File with 9 Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys+9, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        // need 9 (3 x 3 boards) Speed licenses
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_above8G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_above8G");
        CHECK(prbsSetup.Valid());
    }

}
#endif

#if 1
TEST(SpeedLicense2)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing SpeedLicense 2                  " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    int numSpeedLicenseKeys = RunTime.GetCheckedOutLicenses("HS-F4G");
    int numTxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-LANE");
    int numRxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-RX-LANE");
    int numTxJitterLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-JITTER");
    int numTxOffsetLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-OFFSET");
    int numTxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-TX-M8G");
    int numRxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-RX-M1M");

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_Speed_License", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_Speed_License") );
    }

    { // SW License Fail
        // Load LicenseRestriction File with 9 (already checked out by previous test) Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        {
            // will produce error message for lack of 15 (3 x 3 boards + 2 x 3 boards) Speed licenses
            UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_12G");
            CHECK(baseSetup.Valid());
            UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_12G");
            CHECK(prbsSetup.Valid());
        }

        // restricting the number of ActiveSites should have no effect in number of licenses needed
        // should produce error message for lack of 15 (3 x 3 boards + 2 x 3 boards) instead of 5 (3 x 1 board + 2 x 1 board) Speed Licenses
        Sites origSites(ActiveSites);
        RunTime.SetActiveSites(SITE_1+SITE_2);

        {
            // will produce error message for lack of 15 (3 x 3 boards + 2 x 3 boards) Speed licenses
            UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_12G");
            CHECK(baseSetup.Valid());
            UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_12G");
            CHECK(prbsSetup.Valid());
        }

        // restore ActiveSites 
        RunTime.SetActiveSites(origSites);
    }

    { // SW License Pass
        // Load LicenseRestriction File with 15 (3 x 3 boards + 2 x 3 boards) Speed license
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys+15, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_12G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_12G");
        CHECK(prbsSetup.Valid());
    }
}
#endif

#if 1
TEST(HwSpeedLicense)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing HwSpeedLicense                  " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_Speed_License", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_Speed_License") );
    }

    { // HW License Pass
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_above2G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_above2G");
        CHECK(prbsSetup.Valid());
    }


    { // HW License Pass
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_4G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_4G");
        CHECK(prbsSetup.Valid());
    }

    { // HW License Fail
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_above4G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_above4G");
        CHECK(prbsSetup.Valid());
    }

    { // HW License Fail
        UnitTestSetupObjects baseSetup ("PSetupSpeedLicense_above8G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupSpeedLicense_above8G");
        CHECK(prbsSetup.Valid());
    }
}
#endif

#if 1
TEST(MemoryLicense)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing MemoryLicense                   " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    int numSpeedLicenseKeys = RunTime.GetCheckedOutLicenses("HS-F4G");
    int numTxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-LANE");
    int numRxLaneLicenseKeys = RunTime.GetCheckedOutLicenses("HS-RX-LANE");
    int numTxJitterLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-JITTER");
    int numTxOffsetLicenseKeys = RunTime.GetCheckedOutLicenses("HS-TX-OFFSET");
    int numTxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-TX-M8G");
    int numRxMemoryLicenseKeys = RunTime.GetCheckedOutLicenses("HSI1X-RX-M1M");

    // Memory Allocation in Simulator does not reflect memory allocation in HW. 
    // --- HW - There are 2 separate memory for TX (8G) and RX (1M), and the usage is tracked independently.
    //        - e.g. If a board uses 512 TX momory, TX usage = 512; RX usage = 0;
    // --- Simulator - The memory usage for TX and RX are not differentiated and the usage is not tracked independently.
    //        - e.g. If a board uses 512 TX momory, TX usage = 512; RX usage = 512;

    DatasetStruct TxPat_40b("Drive",   "SRAM", "", "COUNT 24, RPT INF");
    UnsignedS1D dpat1b40(6);
    dpat1b40[0] = 0x9adc69a2; // Lower bits 31-0
    dpat1b40[1] = 0x28308136; // Upper bits 39-32
    dpat1b40[2] = 0x12345678; // Lower bits 31-0
    dpat1b40[3] = 0xab432157; // Upper bits 39-32
    dpat1b40[4] = 0xa2b3c4d5; // Lower bits 31-0
    dpat1b40[5] = 0xf6071829; // Upper bits 39-32
    StringS1D pinstr(0);

    { // SW License Fail
        // Load LicenseRestriction File with zero license for all features
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys, numRxMemoryLicenseKeys); 

        Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_Memory_License", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_Memory_License") );
        }

        UnitTestSetupObjects baseSetup ("PSetupLicense_2G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupLicense_2G");
        CHECK(prbsSetup.Valid());

        SERDES.DeleteAllWaveforms();

        SERDES.DefineDataset("port1_T1_Com_Pat36b", "port1_T1p", TxPat_40b, dpat1b40, pinstr);
        SERDES.DefineDataset("port1_T2_Com_Pat36b", "port1_T2p", TxPat_40b, dpat1b40, pinstr);
        SERDES.DefineDataset("port1_T3_Com_Pat36b", "port1_T3p", TxPat_40b, dpat1b40, pinstr);

        SERDES.DefineSequence("SeqTX_port1_T1", "port1_T1p", SERDES_DISPARITY_NONE, 36);
        SERDES.AddDataset("SeqTX_port1_T1", "port1_T1_Com_Pat36b");
        SERDES.EndSequence("SeqTX_port1_T1");

        SERDES.DefineSequence("SeqTX_port1_T2", "port1_T2p", SERDES_DISPARITY_NONE, 40);
        SERDES.AddDataset("SeqTX_port1_T2", "port1_T2_Com_Pat36b");
        SERDES.EndSequence("SeqTX_port1_T2");

        SERDES.DefineSequence("SeqTX_port1_T3", "port1_T3p", SERDES_DISPARITY_NONE, 44);
        SERDES.AddDataset("SeqTX_port1_T3", "port1_T3_Com_Pat36b");
        SERDES.EndSequence("SeqTX_port1_T3");

        SERDES.Select("SeqTX_port1_T1");
        SERDES.Select("SeqTX_port1_T2");
        SERDES.Select("SeqTX_port1_T3");

        // will produce error message for lack of 9 Memory Licenses
        SERDES.Prepare();

        // restricting the number of ActiveSites should have no effect in number of licenses needed
        // should produce error message for lack of 9 Memory Licenses

        SERDES.DeleteAllWaveforms();

        SERDES.DefineDataset("port1_T1_Com_Pat36b", "port1_T1p", TxPat_40b, dpat1b40, pinstr);
        SERDES.DefineDataset("port1_T2_Com_Pat36b", "port1_T2p", TxPat_40b, dpat1b40, pinstr);
        SERDES.DefineDataset("port1_T3_Com_Pat36b", "port1_T3p", TxPat_40b, dpat1b40, pinstr);

        SERDES.DefineSequence("SeqTX_port1_T1", "port1_T1p", SERDES_DISPARITY_NONE, 36);
        SERDES.AddDataset("SeqTX_port1_T1", "port1_T1_Com_Pat36b");
        SERDES.EndSequence("SeqTX_port1_T1");

        SERDES.DefineSequence("SeqTX_port1_T2", "port1_T2p", SERDES_DISPARITY_NONE, 40);
        SERDES.AddDataset("SeqTX_port1_T2", "port1_T2_Com_Pat36b");
        SERDES.EndSequence("SeqTX_port1_T2");

        SERDES.DefineSequence("SeqTX_port1_T3", "port1_T3p", SERDES_DISPARITY_NONE, 44);
        SERDES.AddDataset("SeqTX_port1_T3", "port1_T3_Com_Pat36b");
        SERDES.EndSequence("SeqTX_port1_T3");

        Sites origSites(ActiveSites);
        RunTime.SetActiveSites(SITE_1+SITE_2);

        SERDES.Select("SeqTX_port1_T1");
        SERDES.Select("SeqTX_port1_T2");
        SERDES.Select("SeqTX_port1_T3");
        SERDES.Prepare();

        // restore ActiveSites 
        RunTime.SetActiveSites(origSites);

        SERDES.DeleteAllWaveforms();
    }

    { // SW License Pass
        // Load LicenseRestriction File with 6 Memory licenses
        LicenseRestriction licenseRestriction(numSpeedLicenseKeys, numTxLaneLicenseKeys, numRxLaneLicenseKeys, numTxJitterLicenseKeys, numTxOffsetLicenseKeys, numTxMemoryLicenseKeys+6, numRxMemoryLicenseKeys+6); 

        Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb_Memory_License", EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK( EV_CURTP->GetActiveLoadboard()->GetName() == std::string("my_lb_Memory_License") );
        }

        UnitTestSetupObjects baseSetup ("PSetupLicense_2G");
        CHECK(baseSetup.Valid());
        UTL::PatternSetup prbsSetup ("PSetupLicense_2G");
        CHECK(prbsSetup.Valid());

        SERDES.DeleteAllWaveforms();

        SERDES.DefineDataset("port1_T1_Com_Pat36b", "port1_T1p", TxPat_40b, dpat1b40, pinstr);
        SERDES.DefineDataset("port1_T2_Com_Pat36b", "port1_T2p", TxPat_40b, dpat1b40, pinstr);
        SERDES.DefineDataset("port1_T3_Com_Pat36b", "port1_T3p", TxPat_40b, dpat1b40, pinstr);

        SERDES.DefineSequence("SeqTX_port1_T1", "port1_T1p", SERDES_DISPARITY_NONE, 36);
        SERDES.AddDataset("SeqTX_port1_T1", "port1_T1_Com_Pat36b");
        SERDES.EndSequence("SeqTX_port1_T1");

        SERDES.DefineSequence("SeqTX_port1_T2", "port1_T2p", SERDES_DISPARITY_NONE, 40);
        SERDES.AddDataset("SeqTX_port1_T2", "port1_T2_Com_Pat36b");
        SERDES.EndSequence("SeqTX_port1_T2");

        SERDES.DefineSequence("SeqTX_port1_T3", "port1_T3p", SERDES_DISPARITY_NONE, 44);
        SERDES.AddDataset("SeqTX_port1_T3", "port1_T3_Com_Pat36b");
        SERDES.EndSequence("SeqTX_port1_T3");

        SERDES.Select("SeqTX_port1_T1");
        SERDES.Select("SeqTX_port1_T2");
        SERDES.Prepare();

        //This section should be enabled after the code for SERDES.DeleteWaveform() to release memory is implemented

/*      
        // Delete one waveform to accommodate 3rd waveform
        SERDES.DeleteSequence("SeqTX_port1_T2");
        SERDES.DeleteWaveform("port1_T2_Com_Pat36b");

        SERDES.Select("SeqTX_port1_T1");
        SERDES.Select("SeqTX_port1_T3");
 
        SERDES.Prepare();
*/

        SERDES.DeleteAllWaveforms();
    }
}
#endif

