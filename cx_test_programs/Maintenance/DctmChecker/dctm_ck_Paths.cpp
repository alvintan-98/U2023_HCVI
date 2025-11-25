
//******************************************************************************
//
//  Module : dctm_ck_Paths.cxx
//  Purpose: Source file for dctm_ck_method
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "dctm_ck.h"  
#include "DctmDutIOTest.h"    // Contains external declaration of Dut IO test
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"
#include "system/diag/SYSTEMDiag.h"

//bool Dctmck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB);
//bool DCTMXck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB);

extern bool g_sysPhx;

using namespace DCV;
using UTL::SYSTEMDIAG;

//------------------------------------------------------------------------------
// Method:          DCPaths_IORelayConnections
// Description:     Checks relays for opens and shorts.
// Preconditions:   BoardInit
// Inputs:          None
// Return:          true=pass, false=fail
// Notes:
//                  tstGrpIndex: D_IOPathRelayTestGroup
//                  -----------  ----------------------
//                            0:  DCPaths_BackplaneRelayConnections
//                            1:  DCPaths_SpecialtyIORelayConnections
//                            2:  DCPaths_AnalogBusRelayConnections
//                            3:  DCPaths_OnboardRelayConnections
//                            4:  DCPaths_CalBusRelayConnections
//                            5:  DCPaths_CrossChannelRelayConnections
//------------------------------------------------------------------------------

bool dctm_ck::DCPaths_IORelayConnections()
{
    DiagCriteriaFlt dlogF;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter  
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    int parameterRangeNum = 0;                          // 0 = no range
    int numRelaysBackplane = 0;                         // number of relays in Backplane I/O test
//    int numRelaysSpecialty = 0;                         // number of relays in Specialty I/O test
    int numRelaysAnalogBus = 0;                         // number of relays in AnalogBus I/O test
    int numRelaysOnboard = 0;                           // number of relays in Onboard I/O test
    int numRelaysCalBus = 0;                            // number of relays in CalBus I/O test
    int numRelaysCrossChannel = 0;                      // number of relays in CrossChannel I/O test
    int numRelayTestGroups = 0;                         // number of relay test groups
    unsigned long long getRelays;                       // Status of relays that are set in the software
    unsigned long long dctmAbusRelay;                   // Holds ABus relay bit value - dependent on the channel number selected
    EV_String abusRelayNameString = "";                 // DCTM relay name that connects the OVI to the Abus - channel dependent
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    EV_String pmuNameString = "";                       // Name of the Ovi Channel to use that connects to the ABus
    EV_String crossChannelEvenPathRelayNameString = ""; // Cross Channel path relay names in Ch2 or Ch4
    double measurePmuV;                                 // measured OVI voltage
//    unsigned short d16;
    double openTargetV;
	if(g_sysPhx){
		openTargetV = 5.3;                           // relay open target voltage
	} else {
		openTargetV = 1.0;                           // relay open target voltage
	}
    double toleranceV = 0.8;                           // relay open tolerance
    double closedTargetV = 0.0;                         // relay closed target voltage
    double closed_toleranceV = 0.22;                     // relay closed tolerance

    // Test Relay in Test Path structure

    struct TestRelayInTestPathStruct
    {
        unsigned long long Relay;           // test relay control
        const char *RelayName;              // name string of test relay
        unsigned long long PathRelays;      // set of relays in test path
        const char *PathRelayNames;         // names of relays in test path string
    };

    // IO Path Test Relay group structure

    struct IOPathRelayTestGroup
    {
        D_IOPATH_TEST_RELAY_GROUP GroupType;            // test path relay group
        const char *TestName;                           // name string of test relay
        TestRelayInTestPathStruct *TestRelayInTestPath; // pointer to table of TestRelayInTestPath structure
        int NumberOfRelaysInTest;                       // number of relays in test
    };

    // Backplane table of Test Relay value and name string mapped to Test Path Relay values and names string

    static TestRelayInTestPathStruct D_BackplaneTestRelayInTestPath[] = 
    {
        { DCTM_DC_CONN_RELAY_BMH_DMHD,      "BMH_DMHD, DMHD_GRD",   D_TEST_PATH_BP_BMH_DMHD_DMHD_GRD,  D_TEST_STRG_BP_BMH_DMHD_DMHD_GRD },
        { DCTM_DC_CONN_RELAY_BMH_DMHD,      "DMGH_BUF",             D_TEST_PATH_BP_DMGH_BUF,           D_TEST_STRG_BP_DMGH_BUF },
        { DCTM_DC_CONN_RELAY_BMH_DMHD,      "BMH_DMGH",             D_TEST_PATH_BP_BMH_DMGH,           D_TEST_STRG_BP_BMH_DMGH },
        { DCTM_DC_CONN_RELAY_BML_DMLD,      "BML_DMLD, DMLD_GRD",   D_TEST_PATH_BP_BML_DMLD_DMLD_GRD,  D_TEST_STRG_BP_BML_DMLD_DMLD_GRD },
        { DCTM_DC_CONN_RELAY_BML_DMLD,      "DMGL_BUF",             D_TEST_PATH_BP_DMGL_BUF,           D_TEST_STRG_BP_DMGL_BUF },
        { DCTM_DC_CONN_RELAY_BML_DMLD,      "BML_DMGL",             D_TEST_PATH_BP_BML_DMGL,           D_TEST_STRG_BP_BML_DMGL },
        { DCTM_DC_CONN_RELAY_DSHF_BHF,      "DSHF_BHF",             D_TEST_PATH_BP_DSHF_BHF,           D_TEST_STRG_BP_DSHF_BHF },
        { DCTM_DC_CONN_RELAY_DSLF_BLF,      "DSLF_BLF",             D_TEST_PATH_BP_DSLF_BLF,           D_TEST_STRG_BP_DSLF_BLF },
        { DCTM_DC_CONN_RELAY_AB_BMH,        "AB_BMH",               D_TEST_PATH_BP_AB_BMH,             D_TEST_STRG_BP_AB_BMH },
        { DCTM_DC_CONN_RELAY_AB_BML,        "AB_BML",               D_TEST_PATH_BP_AB_BML,             D_TEST_STRG_BP_AB_BML },
        { DCTM_DC_CONN_RELAY_AB_BHF,        "AB_BHF",               D_TEST_PATH_BP_AB_BHF,             D_TEST_STRG_BP_AB_BHF },
        { DCTM_DC_CONN_RELAY_AB_BLF,        "AB_BLF",               D_TEST_PATH_BP_AB_BLF,             D_TEST_STRG_BP_AB_BLF }

    };

    // Analog Bus table of Test Relay value and name string mapped to Test Path Relay values and names string
    static TestRelayInTestPathStruct D_AnalogBusTestRelayInTestPath[] = 
    {
        { DCTM_DC_CONN_RELAY_BRD_AB1_AB12,  "AB1_AB12",       D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS },
        { DCTM_DC_CONN_RELAY_BRD_AB2_AB12,  "AB2_AB12",       D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS },
        { DCTM_DC_CONN_RELAY_BRD_AB1_AB2,   "AB1_AB2",        D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS },
        { DCTM_DC_CONN_RELAY_BRD_AB2_HPML,   "AB2_HPML",      D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS },
        { DCTM_DC_CONN_RELAY_BRD_AB1_HPMH,   "AB1_HPMH",      D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS },
        { DCTM_DC_CONN_RELAY_BRD_AB3_AB34,  "AB3_AB34",       D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS },
        { DCTM_DC_CONN_RELAY_BRD_AB4_AB34,  "AB4_AB34",       D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS },
        { DCTM_DC_CONN_RELAY_BRD_AB3_AB4,   "AB3_AB4",        D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS },
        { DCTM_DC_CONN_RELAY_BRD_AB4_HPML,   "AB4_HPML",      D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS },
        { DCTM_DC_CONN_RELAY_BRD_AB3_HPMH,   "AB3_HPMH",      D_TEST_PATH_ABUS,        D_TEST_STRG_ABUS }
    };


    // Onboard table of Test Relay value and name string mapped to Test Path Relay values and names string
    static TestRelayInTestPathStruct D_OnboardTestRelayInTestPath[] = 
    {
        { DCTM_DC_CONN_RELAY_DMHD_DMHP,     "DMHD_DMHP",    D_TEST_PATH_OB_DMHD_DMHP,        D_TEST_STRG_OB_DMHD_DMHP },
        { DCTM_DC_CONN_RELAY_DMHP_DMLP,     "DMHP_DMLP",    D_TEST_PATH_OB_DMHP_DMLP,        D_TEST_STRG_OB_DMHP_DMLP },
        { DCTM_DC_CONN_RELAY_DMLD_DMLP,     "DMLD_DMLP",    D_TEST_PATH_OB_DMLD_DMLP,        D_TEST_STRG_OB_DMLD_DMLP },
        { DCTM_DC_CONN_RELAY_DMHD_DMLD,     "DMHD_DMLD",    D_TEST_PATH_OB_DMHD_DMLD,        D_TEST_STRG_OB_DMHD_DMLD },
        { DCTM_DC_CONN_RELAY_DMLP_GND,      "DMLP_GND",     D_TEST_PATH_OB_DMLP_GND,         D_TEST_STRG_OB_DMLP_GND  },
        { DCTM_DC_CONN_RELAY_DSLS_DMLP,     "DSLS_DMLP",    D_TEST_PATH_OB_DSLS_DMLP,        D_TEST_STRG_OB_DSLS_DMLP },
        { DCTM_DC_CONN_RELAY_DSHS_DMHP,     "DSHS_DMHP",    D_TEST_PATH_OB_DSHS_DMHP,        D_TEST_STRG_OB_DSHS_DMHP },
        { DCTM_DC_CONN_RELAY_DSHS_DMLD,     "DSHS_DMLD",    D_TEST_PATH_OB_DSHS_DMLD,        D_TEST_STRG_OB_DSHS_DMLD },
        { DCTM_DC_CONN_RELAY_DSLS_DMHD,     "DSLS_DMHD",    D_TEST_PATH_OB_DSLS_DMHD,        D_TEST_STRG_OB_DSLS_DMHD },
        { DCTM_DC_CONN_RELAY_DSCM_DMHD,     "DSCM_DMHD",    D_TEST_PATH_OB_DSCM_DMHD,        D_TEST_STRG_OB_DSCM_DMHD },
        { DCTM_DC_CONN_RELAY_DSCM_DMLD,     "DSCM_DMLD",    D_TEST_PATH_OB_DSCM_DMLD,        D_TEST_STRG_OB_DSCM_DMLD },

        { DCTM_DC_CONN_RELAY_DSHF_DSHS,     "DSHF_DSHS",    D_TEST_PATH_OB_DSHF_DSHS,        D_TEST_STRG_OB_DSHF_DSHS }, // DCTM Output voltage is measured, PMU Isource not used
        { DCTM_DC_CONN_RELAY_DSLF_DSLS,     "DSLF_DSLS",    D_TEST_PATH_OB_DSLF_DSLS,        D_TEST_STRG_OB_DSLF_DSLS }, // DCTM Output voltage is measured, PMU Isource not used
        
        { DCTM_DC_CONN_RELAY_DSLF_DSLS,     "DSLF_DSLS",    D_TEST_PATH_OB_DSLF_DSLS,        D_TEST_STRG_OB_DSLF_DSLS },
        { DCTM_DC_CONN_RELAY_HPMH_DSHS,     "HPMH_DSHS",    D_TEST_PATH_OB_HPMH_DSHS,        D_TEST_STRG_OB_HPMH_DSHS },
        { DCTM_DC_CONN_RELAY_HPML_DSLS,     "HPML_DSLS",    D_TEST_PATH_OB_HPML_DSLS,        D_TEST_STRG_OB_HPML_DSLS },
        { DCTM_DC_CONN_RELAY_HPMH_DMHD,     "HPMH_DMHD",    D_TEST_PATH_OB_HPMH_DMHD,        D_TEST_STRG_OB_HPMH_DMHD },
        { DCTM_DC_CONN_RELAY_HPML_DMLD,     "HPML_DMLD",    D_TEST_PATH_OB_HPML_DMLD,        D_TEST_STRG_OB_HPML_DMLD },
        { DCTM_DC_CONN_RELAY_BRD_HPML_GND,  "HPML_GND",     D_TEST_PATH_OB_HPML_GND,         D_TEST_STRG_OB_HPML_GND  },
        { DCTM_DC_CONN_RELAY_BRD_CAL_HPMH,  "CAL_HPMH",     D_TEST_PATH_OB_CAL_HPMH,         D_TEST_STRG_OB_CAL_HPMH  },
        { DCTM_DC_CONN_RELAY_BRD_CAL_HPML,  "CAL_HPML",     D_TEST_PATH_OB_CAL_HPML,         D_TEST_STRG_OB_CAL_HPML  }
    };


    // CalBus table of Test Relay value and name string mapped to Test Path Relay values and names string
    static TestRelayInTestPathStruct D_CalBusTestRelayInTestPath[] = 
    {
        { DCTM_DC_CONN_RELAY_BRD_34401_FH,  "34401_FH",     D_TEST_PATH_CAL_34401_FH,           D_TEST_STRG_CAL_34401_FH },
        { DCTM_DC_CONN_RELAY_BRD_34401_FL,  "34401_FL",     D_TEST_PATH_CAL_34401_FL,           D_TEST_STRG_CAL_34401_FL }

    };

    // CrossChannel table of Test Relay value and name string mapped to Test Path Relay values and names string
    // Note Cross Channel test relay is controlled by odd channel while some of test path is in even channel
    static TestRelayInTestPathStruct D_CrossChannelTestRelayInTestPath[] = 
    {
        { DCTM_DC_CONN_RELAY_DSHS_DMHD,     "DSHS_DMHD",    D_TEST_PATH_CROSS_DSHS_DMHD,    D_TEST_STRG_CROSS_DSHS_DMHD },
        { DCTM_DC_CONN_RELAY_DSLS_DMLD,     "DSLS_DMLD",    D_TEST_PATH_CROSS_DSLS_DMLD,    D_TEST_STRG_CROSS_DSHS_DMHD }
    };

    // Use sizeof to eliminate static enums
    numRelaysBackplane        = sizeof(D_BackplaneTestRelayInTestPath) / sizeof(D_BackplaneTestRelayInTestPath[0]);         // number of relays in Backplane I/O test
    numRelaysAnalogBus        = sizeof(D_AnalogBusTestRelayInTestPath) / sizeof(D_AnalogBusTestRelayInTestPath[0]);         // number of relays in AnalogBus I/O test
    numRelaysOnboard          = sizeof(D_OnboardTestRelayInTestPath) / sizeof(D_OnboardTestRelayInTestPath[0]);             // number of relays in Onboard I/O test
    numRelaysCalBus           = sizeof(D_CalBusTestRelayInTestPath) / sizeof(D_CalBusTestRelayInTestPath[0]);               // number of relays in CalBus I/O test
    numRelaysCrossChannel     = sizeof(D_CrossChannelTestRelayInTestPath) / sizeof(D_CrossChannelTestRelayInTestPath[0]);   // number of relays in CrossChannel I/O test

    // IO Path Test Relay group table
    static IOPathRelayTestGroup D_IOPathRelayTestGroup[] = 
    {
        { D_IOPATH_BACKPLANE_TEST_RELAY_GROUP,      "DCPaths_BackplaneRelayConnections",    D_BackplaneTestRelayInTestPath,     numRelaysBackplane },
        { D_IOPATH_ANALOG_BUS_TEST_RELAY_GROUP,     "DCPaths_AnalogBusRelayConnections",    D_AnalogBusTestRelayInTestPath,     numRelaysAnalogBus },
        { D_IOPATH_ONBOARD_TEST_RELAY_GROUP,        "DCPaths_OnboardRelayConnections",      D_OnboardTestRelayInTestPath,       numRelaysOnboard },
        { D_IOPATH_CAL_BUS_TEST_RELAY_GROUP,        "DCPaths_CalBusRelayConnections",       D_CalBusTestRelayInTestPath,        numRelaysCalBus },
        { D_IOPATH_CROSS_CHANNEL_TEST_RELAY_GROUP,  "DCPaths_CrossChannelRelayConnections", D_CrossChannelTestRelayInTestPath,  numRelaysCrossChannel }
    };

    // Use sizeof to eliminate static enums
    numRelayTestGroups = sizeof(D_IOPathRelayTestGroup) / sizeof(D_IOPathRelayTestGroup[0]);      // number of relay test groups

    // Intialize for the board being tested
    LB_TYPE LoadBoardType = DcvLoadboardInterface::GetLoadboardType();
    //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 
int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
int pmu_num_chans = g_pmu->get_pmu_info()->num_channels;
    
    pDctmDriver->BoardInit(Test_SlotNum);
	pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

    // Iterate over each of the test groups
    for (int tstGrpIndex = 0; tstGrpIndex < numRelayTestGroups; tstGrpIndex++)
    {
        // tstGrpIndex: D_IOPathRelayTestGroup
        // -----------  ----------------------
        //          0:  DCPaths_BackplaneRelayConnections
        //          1:  DCPaths_AnalogBusRelayConnections
        //          2:  DCPaths_OnboardRelayConnections
        //          3:  DCPaths_CalBusRelayConnections
        //          4:  DCPaths_CrossChannelRelayConnections

        // Use odd channels as reference channel for Cross Channel relay tests

        if ((D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_CROSS_CHANNEL_TEST_RELAY_GROUP) &&
            (Test_ChanNum == 2 || Test_ChanNum == 4)) continue;

        pDlog->DefineTest(D_IOPathRelayTestGroup[tstGrpIndex].TestName,  (char *)"912-1123-00F00",
                          Test_SlotNum, Test_ChanNum, (char *)"_CHX", (char *)"_CH");

        if (IsUserSelectedTest())
        {
            pDlog->DataLogTestTitle();
	    PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
	    if(g_sysPhx)
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
            else
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
            // Connect OVI to ABus for Backplane and Analog Bus test groups
            if ((D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_BACKPLANE_TEST_RELAY_GROUP))
            {
                // For Dctm Chan1 or Chan2 select Ovi Chan1 and connect Abus1 

                if (Test_ChanNum == 1 || Test_ChanNum == 2)
                {
                    pmu_chan = 1;
                    pmuNameString =  "Pmu1 ";
                    dctmAbusRelay = (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2);
                    abusRelayNameString =  "AB1_AB12, AB1_AB2";
                    
                    if(g_sysPhx){
                      ///Connect to Calbus
                      pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH);

                      g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
                    }
                    else{
                      //Connect OVI to Analog Bus
                      g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
                      g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1);
                      //PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, false, false);
                    }
                }

                // For Dctm Chan3 or Chan4 select Ovi Chan2 and connect to Abus3
                else if (Test_ChanNum == 3 || Test_ChanNum == 4)
                {
                    pmuNameString =  "Pmu1 ";
                    dctmAbusRelay = DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4;
                    abusRelayNameString =  "AB3_AB34, AB3_AB4";

                    //Connect OVI to Analog Bus
                    if (pmu_num_chans > 1)
                    {
                        pmu_chan = 2;
                        pmuNameString =  "Pmu2 ";
                    }
                    
                    if(g_sysPhx){
                      ///Connect to Calbus
                      pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH);
                      g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
                    }
                    else{
                      g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
                      g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, Test_ChanNum > 2 ? 3 : 1);
                    }
                }
            } 
            else if ((D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_ANALOG_BUS_TEST_RELAY_GROUP))
            {
                switch (Test_ChanNum)
                {
                case 1:
                    //Connect to AB1 with (Pmu1)
                    pmu_chan = 1;
                    pmuNameString =  "Pmu1 ";
                    dctmAbusRelay = D_ABUS_PATH_CHAN1;
                    abusRelayNameString =  D_ABUS_STRG_CHAN1;
                    if(g_sysPhx){
                      ///Connect to Calbus
                      pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH);
                      g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
                    }
                    else{
                      g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
                      g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1);
                    }
                    break;
                case 2:
                    //Connect to AB2 with (Pmu1)
                    pmu_chan = 1;
                    pmuNameString =  "Pmu1 ";
                    dctmAbusRelay = D_ABUS_PATH_CHAN2;
                    abusRelayNameString =  D_ABUS_STRG_CHAN2;
                    if(g_sysPhx){
                      ///Connect to Calbus
                      pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2);
                      g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
                    }
                    else{
                      g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
                      g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 2);
                    }
                    break;
                case 3:
                    //Connect to AB3 with Pmu1(Pmu2 if pmu_num_chans > 1 )
                    pmu_chan = 1;
                    pmuNameString =  "Pmu1 ";
                    if (pmu_num_chans > 1)
                    {
                        pmu_chan = 2;
                        pmuNameString =  "Pmu2 ";
                    }
                    dctmAbusRelay = D_ABUS_PATH_CHAN3;
                    abusRelayNameString =  D_ABUS_STRG_CHAN3;
                    if(g_sysPhx){
                      ///Connect to Calbus
                      pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH);
                      g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
                    }
                    else{
                      g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
                      g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 3);
                    }
                    break;
                case 4:
                    //Connect to AB4 with Pmu1(Pmu2 if pmu_num_chans > 1 )
                    pmu_chan = 1;
                    pmuNameString =  "Pmu1 ";
                    if (pmu_num_chans > 1)
                    {
                        pmu_chan = 2;
                        pmuNameString =  "Pmu2 ";
                    }
                    dctmAbusRelay = D_ABUS_PATH_CHAN4;
                    abusRelayNameString =  D_ABUS_STRG_CHAN4;
                    if(g_sysPhx){
                      ///Connect to Calbus
                      pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_AB4);
                      g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
                      SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
                    }
                    else{
                      g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
                      g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 4);
                    }
                    break;
                default:
                    break;
                }
            } 
            else if ((D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_ONBOARD_TEST_RELAY_GROUP))
            {
                pmu_chan = 1;
                pmuNameString =  "Pmu1 ";
                //dctmAbusRelay = (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2);
                //abusRelayNameString =  "AB1_AB12, AB1_AB2";
                dctmAbusRelay = 0;
                abusRelayNameString =  "";
                
                if(g_sysPhx){
                  ///Connect to Calbus
                  pDctmDriver -> ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH  );
                  g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
                  SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
                  SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
                }
                else{
                  //Connect PMU to Analog Bus
                  g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
                  g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1);
                }
            } 
            else // For all other test groups select Ovi Chan1 and CalBus (D_IOPATH_CAL_BUS_TEST_RELAY_GROUP and D_IOPATH_CROSS_CHANNEL_TEST_RELAY_GROUP)

            {
                pmu_chan = 1;
                pmuNameString =  "Pmu1 ";

                dctmAbusRelay = 0;
                abusRelayNameString =  "";

                // Connect OVI to CAL Bus
                g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);

                if (D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_CROSS_CHANNEL_TEST_RELAY_GROUP) crossChannelEvenPathRelayNameString = "DSLS_DMLP, DMHP_DMLP, DSHS_DMHP, DMLP_GND, BMH_DMHD, BML_DMLD";
            }

            if (UserSelected_FactoryTestMode) printf("pmu_num_chans=%i, pmu_chan=%i\n", pmu_num_chans, pmu_chan);


            ////////// Relay test //////////

            // Iterate over each of the relays in the test group
            for (int tstRlyIndex = 0; tstRlyIndex < D_IOPathRelayTestGroup[tstGrpIndex].NumberOfRelaysInTest; tstRlyIndex++)
            {
                getRelays = 0;                       // Relays that are set in the software

                // Skip ABus tests that are not applicable
                if ((D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_ANALOG_BUS_TEST_RELAY_GROUP))
                {
                    // Skip this relays in Phoenix system. DCTMx to backplane analog bus is not supported
                    if ((g_sysPhx) &&
                        (
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB1_AB12) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB2_AB12) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB3_AB34) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB4_AB34))
                        ) continue;
                        
                    // Skip if not these relay tests for channel 1
                    if ((Test_ChanNum == 1) &&
                        !(
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB1_AB12) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB1_AB2) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB2_HPML))
                        ) continue;

                    // Skip if not these relay tests for channel 2
                    if ((Test_ChanNum == 2) &&
                        !(
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB2_AB12) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB1_AB2) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB1_HPMH))
                        ) continue;

                    // Skip if not these relay tests for channel 3
                    if ((Test_ChanNum == 3) &&
                        !(
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB3_AB34) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB3_AB4) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB4_HPML))
                        ) continue;

                    // Skip if not these relay tests for channel 4
                    if ((Test_ChanNum == 4) &&
                        !(
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB4_AB34) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB3_AB4) ||
                          (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB3_HPMH))
                        ) continue;
                }


                // Skip these relay tests if there is a loadboard present
                if (((D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_DSHF_DSHS) ||
                      (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_DSLF_DSLS) ||
                      (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_DSHS_DMLD)) &&
                    (LoadBoardType != LB_NONE)) continue;

                // this is where we skip additional tests depending on board version
				if ((DctmBoardVersionNumber < 2) &&
                    ((D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB1_AB2) ||
                       (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB3_AB4) ||
                       (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB2_HPML) ||
                       (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB3_HPMH) ||
                       (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB4_HPML) ||
                       (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_CAL_HPMH) ||
                       (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_CAL_HPML)
                                          )
                    ) continue;

					if(g_sysPhx && ((strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGH_BUF") == 0) ||
                     (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGL_BUF") == 0) ||
                     (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BMH_DMGH") == 0) ||
                     (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BML_DMGL") == 0) )
					 )continue;
                g_pmu->close_local_ground_sense(Test_SlotNum);


                // Relay closed test description
                descriptionString = "";
                descriptionString.concatSprintf("Test %s relay CLOSED", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);

                // Define Flt Parameter -------------------RELAY CLOSED------------------------
                if (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BMH_DMGH") == 0) pDlog->DefineParameter(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName,
                                                                                                                                                    parameterRangeNum, 10.0, "V", between, 9.3, 10.7, descriptionString.getSafeString(),
                                                                                                                                                    D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);

                else if (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BML_DMGL") == 0) pDlog->DefineParameter(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName,
                                                                                                                                                         parameterRangeNum, 10.0, "V", between, 9.3, 10.7, descriptionString.getSafeString(),
                                                                                                                                                         D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);

                else pDlog->DefineParameter(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName,
                                             parameterRangeNum, closedTargetV, "V", between, closedTargetV - closed_toleranceV,
                                             closedTargetV + closed_toleranceV, descriptionString.getSafeString(),
                                             D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);


                // Set the DCTM output to 0V
                pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);


                /////////////////////////////////
                // CLOSE DCTM test path relays
                /////////////////////////////////
                if (UserSelected_FactoryTestMode == true) pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);

                pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, dctmAbusRelay | D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelays);
                
                //Open OnBoard GLB_Abus-to-BackPlane Relay connections and connect AB1_HPMH to connect GLB_ABus HF to CalBus HF 
                if(g_sysPhx){
                    pDctmDriver->DisconnectDC(Test_SlotNum, Test_ChanNum, DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB2_AB12
                    | DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB4_AB34);
                    pDctmDriver -> ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH  );
                }
                // Guard Relays
				//
				if ((strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGH_BUF") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGL_BUF") == 0))
                {
                    pDctmDriver->SetDCMsrSignalInversion(Test_SlotNum, Test_ChanNum, DCTM_DMSR_INVERSION_LO, DCTM_DMSR_INVERSION_LO);
                } else if (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BMH_DMGH") == 0)
                {
                    pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0x6E, (unsigned short)0xC000); // TODO: replace when driver api becomes available
                                                                                                                          //pDctmDriver->ReadRegister( Test_SlotNum, Test_ChanNum, (unsigned short)0x6E, &acIoConnReg);
                                                                                                                          //dlogF.printf( "Slot %i, Chan %i, acIoConnReg[6e]: 0x%x\n", Test_SlotNum, Test_ChanNum, acIoConnReg );
                } else if (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BML_DMGL") == 0)
                {
                    pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0x6E, (unsigned short)0x3000); // TODO: replace when driver api becomes available
                                                                                                                          //pDctmDriver->ReadRegister( Test_SlotNum, Test_ChanNum, (unsigned short)0x6E, &acIoConnReg);
                                                                                                                          //dlogF.printf( "Slot %i, Chan %i, acIoConnReg[6e]: 0x%x\n", Test_SlotNum, Test_ChanNum, acIoConnReg );
                }


                if (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BML_DMLD) pDctmDriver->DisconnectDC(Test_SlotNum, Test_ChanNum, DCTM_DC_CONN_RELAY_DSLF_BLF);

                // Connect Cross Channel test path relays on the even channels

                if (D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_CROSS_CHANNEL_TEST_RELAY_GROUP) pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum + 1, D_TEST_PATH_CROSS_CHAN_EVEN_GND);

                // Apply the test current

                if (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB3_HPMH)
                {
                    // drive OVI channel 1 to 0 volts for a current sink
                    // drive OVI channel 2 to 0.1 mA

                    //pOviDriver ->  SetVoltage(OviSlot, OVI_CHAN1, 0, 0.001, -0.001);
                    //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                    //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                    //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                    g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                    g_pmu->gate_on(Test_SlotNum, pmu_chan);

					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                } else if (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_BRD_AB4_HPML)
                {
                    //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                    //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                    g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                    g_pmu->gate_on(Test_SlotNum, pmu_chan);

					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                }

                // Guard Relays
                else if ((strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BMH_DMGH") == 0) ||
                         (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BML_DMGL") == 0) ||
                         (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGH_BUF") == 0) ||
                         (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGL_BUF") == 0))
                {
                    //pOviDriver -> SetCurrent(OviSlot, oviChannel, 0.000010, 12, -12, OVI_RANGE_50UA);
                    //pOviDriver -> GateOn(OviSlot, oviChannel);
                    g_pmu->force(Test_SlotNum, pmu_chan, 12.0, 12.0, 0.000010, 50.0e-6, DcvPmu::ForceCurrent);
                    g_pmu->gate_on(Test_SlotNum, pmu_chan);

					pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum); // allow extra settling time for lower current
                } else
                {
                    //pOviDriver -> SetCurrent(OviSlot, oviChannel, 0.0001, 1, -1, OVI_RANGE_5MA);
                    //pOviDriver -> GateOn(OviSlot, oviChannel);
                    g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.000010, 5.0e-3, DcvPmu::ForceCurrent);
                    g_pmu->gate_on(Test_SlotNum, pmu_chan);

					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                }
                if (UserSelected_FactoryTestMode == true) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);

                // ----------------------------------------Measure Voltage---------------------
g_pmu->set_measure_mode_voltage(Test_SlotNum, pmu_chan, 16.0);


g_pmu->measure_average(Test_SlotNum, pmu_chan, 100, 10e-6, &measurePmuV);

                // Status of relays in software

                getRelays = dctmAbusRelay | D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelays;

                // Break relay closed measurement
                if ((strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BMH_DMGH") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BML_DMGL") == 0))
                {
                    breakString = "";
                    breakString.concatSprintf("Test limit 10.0V +/-1.0V for %s relay CLOSED in path.\n", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);
                    breakString.concatSprintf(" Measured %fV with %s set to 10.0 uA with 12V clamp.\n", measurePmuV, pmuNameString.getSafeString());
                    breakString.concatSprintf(" Channel %d test path relays %s.\n", Test_ChanNum, abusRelayNameString.getSafeString());
                    breakString.concatSprintf("            %s.\n", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelayNames);
                    breakString.concatSprintf("    Relays set in Checker: %016llX\n", getRelays);
                } else
                {
                    breakString = "";
                    breakString.concatSprintf("Test limit 0.0V +/-0.2V for %s relay CLOSED in path.\n", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);
                    breakString.concatSprintf(" Measured %fV with %s set to 0.1mA with 1V clamp.\n", measurePmuV, pmuNameString.getSafeString());
                    breakString.concatSprintf(" Channel %d test path relays %s.\n", Test_ChanNum, abusRelayNameString.getSafeString());
                    breakString.concatSprintf("            %s.\n", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelayNames);
                    breakString.concatSprintf("    Relays set in Checker: %016llX\n", getRelays);
                }

                // Cross Channel test path relay names on the even channels
                if (D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_CROSS_CHANNEL_TEST_RELAY_GROUP)
                {
                    breakString.concatSprintf("\n Channel %d path relays %s\n", Test_ChanNum + 1, crossChannelEvenPathRelayNameString.getSafeString());

                    getRelays = D_TEST_PATH_CROSS_CHAN_EVEN_GND;
                    breakString.concatSprintf("    Relays set in Checker: %016llX\n", getRelays);
                }

                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail(measurePmuV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); 
                rtnBool &= dlgBool;

                pDlog->BreakWhenSelected(breakString.getSafeString());

                // Remove the test current
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                // Relay open test description
                descriptionString = "";
                descriptionString.concatSprintf("Test %s relay OPEN", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);

                // Define Flt Parameter -------------------RELAY OPEN------------------------

                // Guard Relays
                if ((strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BMH_DMGH") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BML_DMGL") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGH_BUF") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGL_BUF") == 0)) pDlog->DefineParameter(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName,
                                             parameterRangeNum, 12.0, "V", between, 11.0, 13.0, descriptionString.getSafeString(),
                                             D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);

                else pDlog->DefineParameter(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName,
                                             parameterRangeNum, openTargetV, "V", between, openTargetV - toleranceV,
                                             openTargetV + toleranceV, descriptionString.getSafeString(),
                                             D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);

                // Set DCTM Output to 0V for everything except DSHF_DSHS and DSLF_DSLS tests
                if( (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_DSHF_DSHS) ||
                    (D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay == DCTM_DC_CONN_RELAY_DSLF_DSLS)    )
                {
                    // Sense is grounded, Force tries to go Positive but is clamped by 6 diodes(6x0.6V=3.6V) or the PMU clamp value
                    pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.1);
                }
                else
                {
                    pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);
                }


                ////////////////////////////////////////
                // OPEN relay and apply the test current
                ////////////////////////////////////////
                if (UserSelected_FactoryTestMode == true) pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);
                // Guard relays
                if ((strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGH_BUF") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGL_BUF") == 0))
                {
                    pDctmDriver->SetDCMsrSignalInversion(Test_SlotNum, Test_ChanNum, DCTM_DMSR_INVERSION_HI, DCTM_DMSR_INVERSION_HI);
                } else if (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BMH_DMGH") == 0)
                {
                    pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0x6E, (unsigned short)0x8000); // TODO: replace when driver api becomes available
                                                                                                                          //pDctmDriver->ReadRegister( Test_SlotNum, Test_ChanNum, (unsigned short)0x6E, &acIoConnReg);
                                                                                                                          //dlogF.printf( "Slot %i, Chan %i, acIoConnReg[6e]: 0x%x\n", Test_SlotNum, Test_ChanNum, acIoConnReg );
                } else if (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BML_DMGL") == 0)
                {
                    pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0x6E, (unsigned short)0x2000); // TODO: replace when driver api becomes available
                                                                                                                          //pDctmDriver->ReadRegister( Test_SlotNum, Test_ChanNum, (unsigned short)0x6E, &acIoConnReg);
                                                                                                                          //dlogF.printf( "Slot %i, Chan %i, acIoConnReg[6e]: 0x%x\n", Test_SlotNum, Test_ChanNum, acIoConnReg );
                } else 
                {
                    //pDctmDriver->DisconnectDC(Test_SlotNum, Test_ChanNum, D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay);
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmAbusRelay | D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelays );

					if(!g_sysPhx)
						pDctmDriver->ConnectDC(    Test_SlotNum, Test_ChanNum, ( dctmAbusRelay | D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelays) & ~D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay);
					if (((strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BMH_DMHD, DMHD_GRD") == 0 ) || 
						(strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "AB_BMH") == 0 ) )&& g_sysPhx){
						pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0x65, (unsigned short)0x8);
					}

                }

                if (UserSelected_FactoryTestMode == true) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);

                g_pmu->gate_on(Test_SlotNum, pmu_chan);

				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // ---------------------------------------Measure Voltage-------------------

                g_pmu->set_measure_mode_voltage(Test_SlotNum, pmu_chan, 16.0);
g_pmu->measure(Test_SlotNum, pmu_chan, &measurePmuV);

                // Relays set in checker
                getRelays = ((D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].Relay) ^ (dctmAbusRelay | D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelays));

                // Break relay open measurement
                if ((strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BMH_DMGH") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "BML_DMGL") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGH_BUF") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGL_BUF") == 0))
                {
                    breakString = "";
                    breakString.concatSprintf("Test limit 12.0V +/-1.0V for %s relay CLOSED in path.\n", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);
                    breakString.concatSprintf(" Measured %fV with %s set to 10.0 uA with 12V clamp.\n", measurePmuV, pmuNameString.getSafeString());
                    breakString.concatSprintf(" Channel %d test path relays %s.\n", Test_ChanNum, abusRelayNameString.getSafeString());
                    breakString.concatSprintf("            %s.\n", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelayNames);
                    breakString.concatSprintf("    Relays set in Checker: %016llX\n", getRelays);
                } else
                {
                    breakString = "";
                    breakString.concatSprintf("Test limit 1 +/-0.15V %s relay OPEN in path.\n", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName);
                    breakString.concatSprintf(" Measured %fV with %s set to 0.1mA with 1V clamp.\n", measurePmuV, pmuNameString.getSafeString());
                    breakString.concatSprintf(" Channel %d test path relays %s.\n", Test_ChanNum, abusRelayNameString.getSafeString());
                    breakString.concatSprintf("            %s.\n", D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelayNames);
                    breakString.concatSprintf("    Relays set in Checker: %016llX\n", getRelays);
                }

                // Cross Channel relays also need connection between the even and odd channels
                if (D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_CROSS_CHANNEL_TEST_RELAY_GROUP)
                {
                    breakString.concatSprintf("\n Channel %d path relays %s\n", Test_ChanNum + 1, crossChannelEvenPathRelayNameString.getSafeString());
                    getRelays = D_TEST_PATH_CROSS_CHAN_EVEN_GND;

                    breakString.concatSprintf("    Relays set in Checker: %016llX\n", getRelays);
                }

                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail(measurePmuV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); 
                rtnBool &= dlgBool;

                pDlog->BreakWhenSelected(breakString.getSafeString());

                // Remove the test current
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                // Open Guard Relays
                if ((strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGH_BUF") == 0) ||
                    (strcmp(D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].RelayName, "DMGL_BUF") == 0)) pDctmDriver->SetDCMsrSignalInversion(Test_SlotNum, Test_ChanNum, DCTM_DMSR_INVERSION_DEFAULT, DCTM_DMSR_INVERSION_DEFAULT);

                // Open Test Path relays
                pDctmDriver->DisconnectDC(Test_SlotNum, Test_ChanNum, dctmAbusRelay | D_IOPathRelayTestGroup[tstGrpIndex].TestRelayInTestPath[tstRlyIndex].PathRelays);

                // Open Cross Channel path relays on the even channels
                if (D_IOPathRelayTestGroup[tstGrpIndex].GroupType == D_IOPATH_CROSS_CHANNEL_TEST_RELAY_GROUP) pDctmDriver->DisconnectDC(Test_SlotNum, Test_ChanNum + 1, D_TEST_PATH_CROSS_CHAN_EVEN_GND);

                // Open OVI Local Ground Sense relay except for these DCTM relay tests
                g_pmu->open_local_ground_sense(Test_SlotNum);
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Check each time through the loop to determine if the user has pressed Reset

                if (HasUserRequestedReset() == true) break;

            } // end for (int tstRlyIndex = 0; tstRlyIndex < D_IOPathRelayTestGroup[tstGrpIndex].NumberOfRelaysInTest; tstRlyIndex++)

            ////////// End relay test //////////

            // Disconnect force and sense relays for Ovi Channel 
            g_pmu->disconnect_force(Test_SlotNum, pmu_chan);

            // open ABus connections
            g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1);
            if (pmu_num_chans > 1)
            {
                g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 3);
            }

            // Return the Board to the Init Condition and remove all AC and DC connections
            pDctmDriver->SetDefault(Test_SlotNum);
            //pOviDriver->BoardInit(OviSlot);
            g_pmu->init(Test_SlotNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

	    if(g_sysPhx)
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
            else
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
              
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, false);
            pDlog->DataLogTestEnd(rtnBool);

        } // end if( IsUserSelectedTest() )

    } // end for (int tstGrpIndex = 0; tstGrpIndex < D_IOPATH_TEST_GROUP_NUM; tstGrpIndex++)

    return (rtnBool);

} // dctm_ck::DCPaths_IORelayConnections() */

bool dctm_ck::Paths_DUTIO()
{
    bool rtnBool;

    // Perform only if selected
    pDlog->DefineTest((char *)"Paths_DUTIO", (char *)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *)"_CHX", (char *)"_CH");
    if (IsUserSelectedTest())
    {
        // Dlog Header
        //pDlog -> DataLogTestTitle();
        tester->DLogTestTitle("dctm_ck: Paths_DUTIO");
		if(!g_sysPhx){
			rtnBool = Dctmck_DutIO_Paths_Test(Test_SlotNum, Test_ChanNum, CurrentLoadBoardType);
		}else {
			rtnBool = DCTMXck_DutIO_Paths_Test(Test_SlotNum, Test_ChanNum, CurrentLoadBoardType);
		}
        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )

    return (rtnBool);
} // dctm_ck::Paths_DUTIO() */

bool dctm_ck::ACPaths_ShuntRelayConnections()
{
  bool rtnBool;
  double pmu_voltage;
  int i;
  int numTestRelays;
  EV_String descriptString = "";
  EV_String breakString = "";

  struct abus_relays
  {
    unsigned long long relay; 
    unsigned long long path;   
    const char *relay_name;
    const char *ACPathRelayNames;
    const char *DCPathRelayNames;
  };

  struct abus_relays abr12[] =
  {
    { DCTM_AC_CONN_BRD_AB1,   (DCTM_AC_CONN_BRD_AB1 | DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_BRD_AB12), "C3_ABUS1",          "C3_ABUS1, C3_ABUS2, C3_ABUS1_ABUS2",   "AB1_AB12, AB2_HPML, HPML_GND" },
    { DCTM_AC_CONN_BRD_AB2,   (DCTM_AC_CONN_BRD_AB1 | DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_BRD_AB12), "C3_ABUS2",          "C3_ABUS1, C3_ABUS2, C3_ABUS1_ABUS2",   "AB1_AB12, AB2_HPML, HPML_GND" },
    { DCTM_AC_CONN_BRD_AB12,  (DCTM_AC_CONN_BRD_AB1 | DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_BRD_AB12), "C3_ABUS1_ABUS2",    "C3_ABUS1, C3_ABUS2, C3_ABUS1_ABUS2",   "AB1_AB12, AB2_HPML, HPML_GND" }
  };

  struct abus_relays abr34[] =
  {
    { DCTM_AC_CONN_BRD_AB3,   (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_BRD_AB4 | DCTM_AC_CONN_BRD_AB34),  "C3_ABUS3",         "C3_ABUS3, C3_ABUS4, C3_ABUS3_ABUS4",   "AB1_AB12, AB1_HPMH, AB_HPMH, AB4_HPML, HPML_GND" },
    { DCTM_AC_CONN_BRD_AB4,   (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_BRD_AB4 | DCTM_AC_CONN_BRD_AB34),  "C3_ABUS4",         "C3_ABUS3, C3_ABUS4, C3_ABUS3_ABUS4",   "AB1_AB12, AB1_HPMH, AB_HPMH, AB4_HPML, HPML_GND" },
    { DCTM_AC_CONN_BRD_AB34,  (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_BRD_AB4 | DCTM_AC_CONN_BRD_AB34),  "C3_ABUS3_ABUS4",   "C3_ABUS3, C3_ABUS4, C3_ABUS3_ABUS4",   "AB1_AB12, AB1_HPMH, AB_HPMH, AB4_HPML, HPML_GND" }
  };

  rtnBool = true;

    if (actm_present == 0) return (rtnBool);

    pDlog->DefineTest((char *)"ACPaths_ShuntRelayConnections", (char *)"912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *)"_CHX", (char *)"_CH");

    if (IsUserSelectedTest())
    {
        pDlog->DataLogTestTitle();

        int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
        
        if(g_sysPhx){
          g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
          
          PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
          PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);    
         }
         else{
          g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
          //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
	 } 

        
        // -------------------- CLOSE RELAYS ------------------
        g_pmu->close_local_ground_sense(Test_SlotNum);
        if(g_sysPhx){
          pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_HPMH |  DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND) );
        }
        else{
          g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 1);
          pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 |  DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND) );
        }
          
        pDctmDriver->ConnectAC(Test_SlotNum, 1, abr12[0].path);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        i = 0;
        numTestRelays = sizeof(abr12) / sizeof(abus_relays);
		

    do
    {
      descriptString = "";
      descriptString.concatSprintf("%s Relay Closed", abr12[i].relay_name);
            pDlog->DefineParameter(abr12[i].relay_name, 0, 0.0, "V", between, -0.1, +0.1, descriptString.getSafeString(), "");
            g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
            g_pmu->gate_on(Test_SlotNum, pmu_chan);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
            g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

            // -------------------- OPEN RELAY ------------------
            breakString = descriptString;
            breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
            breakString.concatSprintf(" AC board test path relays %s.\n", abr12[i].ACPathRelayNames);
            breakString.concatSprintf(" DC board test path relays %s.\n", abr12[i].DCPathRelayNames);
            pDlog->BreakWhenSelected(breakString.getSafeString());
            //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
            g_pmu->gate_off(Test_SlotNum, pmu_chan);

      descriptString = "";
      descriptString.concatSprintf("%s Relay OPEN", abr12[i].relay_name);
			if(!g_sysPhx)
            	pDlog->DefineParameter(abr12[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
            else
				pDlog->DefineParameter(abr12[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
            pDctmDriver->DisconnectAC(Test_SlotNum, 1, abr12[i].relay);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
            g_pmu->gate_on(Test_SlotNum, pmu_chan);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO); 

            // -------------------- CLOSE RELAYS ------------------
            breakString = descriptString;
            breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
            breakString.concatSprintf(" AC board test path relays %s.\n", abr12[i].ACPathRelayNames);
            breakString.concatSprintf(" DC board test path relays %s.\n", abr12[i].DCPathRelayNames);
            pDlog->BreakWhenSelected(breakString.getSafeString());
            g_pmu->gate_off(Test_SlotNum, pmu_chan);
            pDctmDriver->ConnectAC(Test_SlotNum, 1, abr12[i].relay);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
            i++;
        }
        while (i < numTestRelays);

        g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0, 5.0e-3, DcvPmu::ForceCurrent);
        if(g_sysPhx){
          g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8
        }
        else{
          g_pmu->disconnect_force(Test_SlotNum, pmu_chan);
        }
         
        pDctmDriver->DisconnectAC(Test_SlotNum, 1, abr12[0].path);

        if(g_sysPhx){
          pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_HPMH |  DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND) );

		  pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

          g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8

          // -------------------- CLOSE RELAYS ------------------
          g_pmu->close_local_ground_sense(Test_SlotNum);

          pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB4_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND)  );
        }
        else{
          pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 |  DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND) );
          g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 1);
		  pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
          g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL

          // -------------------- CLOSE RELAYS ------------------
          g_pmu->close_local_ground_sense(Test_SlotNum);
          g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 1);
          pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 |  DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB4_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND)  );
        }
        
        pDctmDriver->ConnectAC(Test_SlotNum, 1, abr34[0].path);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        i = 0;
        numTestRelays = sizeof(abr34) / sizeof(abus_relays);
    do
    {
        descriptString = "";
        descriptString.concatSprintf("%s Relay Closed", abr34[i].relay_name);
            pDlog->DefineParameter(abr34[i].relay_name, 0, 0.0, "V", between, -0.1, +0.1, descriptString.getSafeString(), "");
            g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
            g_pmu->gate_on(Test_SlotNum, pmu_chan);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmu_chan, 1.0);
            g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

            breakString = descriptString;
            breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
            breakString.concatSprintf(" AC board test path relays %s.\n", abr34[i].ACPathRelayNames);
            breakString.concatSprintf(" DC board test path relays %s.\n", abr34[i].DCPathRelayNames);
            pDlog->BreakWhenSelected(breakString.getSafeString());
            //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
            g_pmu->gate_off(Test_SlotNum, pmu_chan);

        descriptString = "";
        descriptString.concatSprintf("%s Relay OPEN", abr34[i].relay_name);

			if(!g_sysPhx)
            	pDlog->DefineParameter(abr34[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
            else
				pDlog->DefineParameter(abr34[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
            pDctmDriver->DisconnectAC(Test_SlotNum, 1, abr34[i].relay);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
            g_pmu->gate_on(Test_SlotNum, pmu_chan);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

            breakString = descriptString;
            breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
            breakString.concatSprintf(" AC board test path relays %s.\n", abr34[i].ACPathRelayNames);
            breakString.concatSprintf(" DC board test path relays %s.\n", abr34[i].DCPathRelayNames);
            pDlog->BreakWhenSelected(breakString.getSafeString());
            g_pmu->gate_off(Test_SlotNum, pmu_chan);
            pDctmDriver->ConnectAC(Test_SlotNum, 1, abr34[i].relay);

			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
            i++;
        }
        while (i < numTestRelays);

        g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0, 5.0e-3, DcvPmu::ForceCurrent);
        if(g_sysPhx){

          g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8
          g_pmu->open_local_ground_sense(Test_SlotNum);
          pDctmDriver->DisconnectAC(Test_SlotNum, 1, abr34[0].path);
          pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB4_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND) );
          
          PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, false);
        }
        else{
          g_pmu->disconnect_force(Test_SlotNum, pmu_chan);
          g_pmu->open_local_ground_sense(Test_SlotNum);
          pDctmDriver->DisconnectAC(Test_SlotNum, 1, abr34[0].path);
          pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 |  DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB4_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND) );

        }
        
        g_pmu->init(Test_SlotNum); 
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        pDlog->DataLogTestEnd(rtnBool);

    // Return the Board to the Init Condition and remove all AC and DC connections
        pDctmDriver->SetDefault(Test_SlotNum);
	pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
  }

    return (rtnBool);
}

bool dctm_ck::ACPaths_AnalogBusRelayConnections()
{
  bool rtnBool;
  double pmu_voltage;
  EV_String descriptString = "";
  EV_String breakString = "";
  EV_String acABUSRelayNames = "";
  EV_String dcABUSRelayNames = "";
//  char char_buf[DCTM_INFO_STRING_LEN];
//  char DCPathRelayNames[DCTM_INFO_STRING_LEN];  //TODO: maybe change to string class
  int i;
  int numTestRelays;

  struct abus_relays
  {
    unsigned long long relay; 
    unsigned long long path;   
    const char *relay_name;
    const char *ACPathRelayNames;
    //const char *DCPathRelayNames;
  };

  static struct abus_relays absrh[] =
  {
        { DCTM_AC_CONN_FH_DUT,(DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_AB13),   "ASRC_OUT_H",   "ASRC_OUT_H, ASRC_ABUS_H" }
        ,
        { DCTM_AC_CONN_FH_AB13,(DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_AB13),  "ASRC_ABUS_H",  "ASRC_OUT_H, ASRC_ABUS_H" }
  };

  static struct abus_relays absrl[] =
  {
        { DCTM_AC_CONN_FL_DUT,(DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FL_AB24),   "ASRC_OUT_L",   "ASRC_OUT_L, ASRC_ABUS_L" }
        ,
        { DCTM_AC_CONN_FL_AB24,(DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FL_AB24),   "ASRC_ABUS_L",  "ASRC_OUT_L, ASRC_ABUS_L" }
        ,
        { DCTM_AC_CONN_CM_DUT,(DCTM_AC_CONN_CM_DUT | DCTM_AC_CONN_FL_AB24),   "ASRC_CMOUT",   "ASRC_CMOUT, ASRC_ABUS_L" }
  };

  static struct abus_relays abmrh[] =
  {
        { DCTM_AC_CONN_MH_DUT,(DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_MH_AB24 | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_MUX_GND),  "AMTR_DUT_H",   "AMTR_DUT_H, AMTR_ABUS_H, AMTR_GND_H, A_FE_OV" }
        ,
        { DCTM_AC_CONN_MH_AB24,(DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_MH_AB24 | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_MUX_GND),  "AMTR_ABUS_H",  "AMTR_DUT_H, AMTR_ABUS_H, AMTR_GND_H, A_FE_OV" }
        ,
        { DCTM_AC_CONN_MH_MUX,(DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_MH_AB24 | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_MUX_GND),  "AMTR_GND_H",   "AMTR_DUT_H, AMTR_ABUS_H, AMTR_GND_H, A_FE_OV" }
  };

  static struct abus_relays abmrl[] =
  {
        { DCTM_AC_CONN_ML_DUT,(DCTM_AC_CONN_ML_DUT | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND),  "AMTR_DUT_L",   "AMTR_DUT_L, AMTR_ABUS_L, AMTR_GND_L, A_FE_OV" }
        ,
        { DCTM_AC_CONN_ML_AB13,(DCTM_AC_CONN_ML_DUT | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND),  "AMTR_ABUS_L",  "AMTR_DUT_L, AMTR_ABUS_L, AMTR_GND_L, A_FE_OV" }
        ,
        { DCTM_AC_CONN_ML_MUX,(DCTM_AC_CONN_ML_DUT | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND),  "AMTR_GND_L",   "AMTR_DUT_L, AMTR_ABUS_L, AMTR_GND_L, A_FE_OV" }
  };

  static struct abus_relays muxas[] =
  {
        { DCTM_AC_CONN_MUX_GND,(DCTM_AC_CONN_MUX_GND | DCTM_AC_CONN_ML_DUT | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_ML_MUX),  "A_FE_OV",      "AMTR_DUT_L, AMTR_ABUS_L, AMTR_GND_L, A_FE_OV" }
        ,
        { DCTM_AC_CONN_MUX_CM,(DCTM_AC_CONN_MUX_CM | DCTM_AC_CONN_ML_DUT | DCTM_AC_CONN_ML_AB13 | DCTM_AC_CONN_ML_MUX),   "AMTR_CMIN",    "AMTR_DUT_L, AMTR_ABUS_L, AMTR_GND_L, AMTR_CMIN" }
        ,
    };

    rtnBool = true;

    if (actm_present == 0) return (rtnBool);

    pDlog->DefineTest((char *)"ACPaths_AnalogBusRelayConnections", (char *)"912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *)"_CHX", (char *)"_CH");

    if (IsUserSelectedTest())
    {
        pDlog->DataLogTestTitle();
//			if (g_sysPhx)
//				PhxXAdapterUtils::PhxWriteReg(0x104, Test_SlotNum, 1, 0x1f2aa);

    if (Test_ChanNum == 1 || Test_ChanNum == 2)
    {


        


int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
			g_pmu->init(Test_SlotNum);
      // test the AC source high ABUS relays for channels 1 and 2
      //pOviDriver -> ConnectAnalog(OviSlot, OVI_CHAN1, OVI_LOCAL);
            if(g_sysPhx)
            {
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
                
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
              
            }
            else{
              g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
              g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1);
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
            }
      //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
            g_pmu->close_local_ground_sense(Test_SlotNum);
      dcABUSRelayNames = "GLB_BKPL_R_AB1, GLB_R_AB1_AB2";
            if(g_sysPhx)
              pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
            else
              pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
      acABUSRelayNames = "C3_ABUS1";
            pDctmDriver->ConnectAC(Test_SlotNum, 1, (DCTM_AC_CONN_BRD_AB1));
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
            pDctmDriver->SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 1000.0, 0.0, 0.0, 0.0);
            pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);
            pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum);

            i = 0;
            numTestRelays = sizeof(absrh) / sizeof(abus_relays);
            do
            {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, absrh[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay Closed", absrh[i].relay_name);
                pDlog->DefineParameter(absrh[i].relay_name, 0, 0.0, "V", between, -0.1, 0.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", absrh[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, absrh[i].relay);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay OPEN", absrh[i].relay_name);
				if (!g_sysPhx)
	                pDlog->DefineParameter(absrh[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
				else
	                pDlog->DefineParameter(absrh[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", absrh[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, absrh[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

                i++;
            }
            while (i < numTestRelays);

            pDctmDriver->DisconnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB1);
            acABUSRelayNames = "C3_ABUS2";
            pDctmDriver->ConnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB2);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      // test the AC source low ABUS relays for channels 1 and 2

      i = 0;
            numTestRelays = sizeof(absrl) / sizeof(abus_relays);
      do
      {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, absrl[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        descriptString = "";
        descriptString.concatSprintf("%s Relay Closed", absrl[i].relay_name);
                pDlog->DefineParameter(absrl[i].relay_name, 0, 0.0, "V", between, -0.1, 0.1, descriptString.getSafeString(), "");
        //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", absrl[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, absrl[i].relay);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay OPEN", absrl[i].relay_name);
				if (!g_sysPhx)
                	pDlog->DefineParameter(absrl[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
				else
                	pDlog->DefineParameter(absrl[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", absrl[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, absrl[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

                i++;
            }
            while (i < numTestRelays);

            pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);

      // test the AC meter high ABUS relays for channels 1 and 2

            pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
      dcABUSRelayNames = "GLB_BKPL_R_AB1";
            if (!g_sysPhx)
              pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12));
            pDctmDriver->DisconnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB2);
      acABUSRelayNames = "C3_ABUS1";
            pDctmDriver->ConnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB1);

      i = 0;
            numTestRelays = sizeof(abmrh) / sizeof(abus_relays);
      do
      {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, abmrh[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        descriptString = "";
        descriptString.concatSprintf("%s Relay Closed", abmrh[i].relay_name);
                pDlog->DefineParameter(abmrh[i].relay_name, 0, 0.0, "V", between, -0.2, 0.2, descriptString.getSafeString(), "");
        //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", abmrh[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, abmrh[i].relay);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay OPEN", abmrh[i].relay_name);
				if (!g_sysPhx)
                	pDlog->DefineParameter(abmrh[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
				else
                	pDlog->DefineParameter(abmrh[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", abmrh[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, abmrh[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

                i++;
            }
            while (i < numTestRelays);

            pDctmDriver->DisconnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB1);
            pDctmDriver->ConnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB2);
            acABUSRelayNames = "C3_ABUS2";
            if (g_sysPhx)
              pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
            else
              pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
      dcABUSRelayNames = "GLB_BKPL_R_AB1, GLB_R_AB1_AB2";
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      // test the AC meter low ABUS relays for channels 1 and 2

      i = 0;
            numTestRelays = sizeof(abmrl) / sizeof(abus_relays);
      do
      {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, abmrl[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        descriptString = "";
        descriptString.concatSprintf("%s Relay Closed", abmrl[i].relay_name);
                pDlog->DefineParameter(abmrl[i].relay_name, 0, 0.0, "V", between, -0.2, 0.2, descriptString.getSafeString(), "");
        //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", abmrl[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, abmrl[i].relay);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay OPEN", abmrl[i].relay_name);
				if (!g_sysPhx)
                	pDlog->DefineParameter(abmrl[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
				else
                	pDlog->DefineParameter(abmrl[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", abmrl[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, abmrl[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

                i++;
            }
            while (i < numTestRelays);

      // test the AC meter MUX_GND AND MUX_CM paths for channels 1 and 2

      i = 0;
            numTestRelays = sizeof(muxas) / sizeof(abus_relays);
      do
      {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, muxas[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        descriptString = "";
        descriptString.concatSprintf("%s Analog Switch Closed", muxas[i].relay_name);
                pDlog->DefineParameter(muxas[i].relay_name, 0, 0.0, "V", between, -0.2, 0.2, descriptString.getSafeString(), "");
        //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver -> GateOn(OviSlot, OVI_CHAN1);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN1);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN1");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", muxas[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, muxas[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);


                i++;
            }
            while (i < numTestRelays);

            pDctmDriver->DisconnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB1);
            pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
            if(g_sysPhx){
              //pOviDriver -> Disconnect(OviSlot, OVI_CHAN1);
              g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8
                
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, false);
              
            }
            else{
              //pOviDriver -> Disconnect(OviSlot, OVI_CHAN1);
              g_pmu->disconnect_force(Test_SlotNum, pmu_chan);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
              g_pmu->open_local_ground_sense(Test_SlotNum);
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
            }
            
			g_pmu->init(Test_SlotNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        } else if (Test_ChanNum == 3 || Test_ChanNum == 4)
    {
      // test the AC source high ABUS relays for channels 3 and 4

            int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
            if(g_sysPhx)
            {
              //pOviDriver -> ConnectAnalog(OviSlot, OVI_CHAN2, OVI_LOCAL);
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
                
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
              
            }
            else{
              //pOviDriver -> ConnectAnalog(OviSlot, OVI_CHAN2, OVI_LOCAL);
              g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
              g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1);
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
            }
            
      //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
            g_pmu->close_local_ground_sense(Test_SlotNum);
      dcABUSRelayNames = "GLB_BKPL_R_AB3, GLB_R_AB3_AB4";
      //pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4));
            if(!g_sysPhx)
              pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 |  DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_AB4)  );
            else
              pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_AB4)  );
      acABUSRelayNames = "C3_ABUS3";
            pDctmDriver->ConnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB3);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
            pDctmDriver->SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 1000.0, 0.0, 0.0, 0.0);
            pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);
            pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum);

            i = 0;
            numTestRelays = sizeof(absrh) / sizeof(abus_relays);
            do
            {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, absrh[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay Closed", absrh[i].relay_name);
                pDlog->DefineParameter(absrh[i].relay_name, 0, 0.0, "V", between, -0.1, 0.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN2);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", absrh[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, absrh[i].relay);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay OPEN", absrh[i].relay_name);
				if (!g_sysPhx)
                	pDlog->DefineParameter(absrh[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
                else
					pDlog->DefineParameter(absrh[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN2);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", absrh[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, absrh[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

                i++;
            }
            while (i < numTestRelays);

            pDctmDriver->DisconnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB3);
            acABUSRelayNames = "C3_ABUS4";
            pDctmDriver->ConnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB4);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      // test the AC source low ABUS relays for channels 3 and 4

      i = 0;
            numTestRelays = sizeof(absrl) / sizeof(abus_relays);
      do
      {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, absrl[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        descriptString = "";
        descriptString.concatSprintf("%s Relay Closed", absrl[i].relay_name);
                pDlog->DefineParameter(absrl[i].relay_name, 0, 0.0, "V", between, -0.1, 0.1, descriptString.getSafeString(), "");
        //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN2);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", absrl[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, absrl[i].relay);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay OPEN", absrl[i].relay_name);
				if (!g_sysPhx)
                	pDlog->DefineParameter(absrl[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
                else
					pDlog->DefineParameter(absrl[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN2);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", absrl[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, absrl[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

                i++;
            }
            while (i < numTestRelays);

            pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);

      // test the AC meter high ABUS relays for channels 3 and 4

            pDctmDriver->DisconnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB4);
      acABUSRelayNames = "C3_ABUS3";
            pDctmDriver->ConnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB3);

      i = 0;
            numTestRelays = sizeof(abmrh) / sizeof(abus_relays);
      do
      {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, abmrh[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        descriptString = "";
        descriptString.concatSprintf("%s Relay Closed", abmrh[i].relay_name);
                pDlog->DefineParameter(abmrh[i].relay_name, 0, 0.0, "V", between, -0.2, 0.2, descriptString.getSafeString(), "");
        //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN2);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", abmrh[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, abmrh[i].relay);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay OPEN", abmrh[i].relay_name);
				if (!g_sysPhx)
                	pDlog->DefineParameter(abmrh[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
                else
					pDlog->DefineParameter(abmrh[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN2);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", abmrh[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, abmrh[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

                i++;
            }
            while (i < numTestRelays);

            pDctmDriver->DisconnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB3);
            acABUSRelayNames = "C3_ABUS4";
            pDctmDriver->ConnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB4);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      // test the AC meter low ABUS relays for channels 3 and 4

      i = 0;
            numTestRelays = sizeof(abmrl) / sizeof(abus_relays);
      do
      {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, abmrl[i].path);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        descriptString = "";
        descriptString.concatSprintf("%s Relay Closed", abmrl[i].relay_name);
                pDlog->DefineParameter(abmrl[i].relay_name, 0, 0.0, "V", between, -0.2, 0.2, descriptString.getSafeString(), "");
        //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN2);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", abmrl[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);

                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, abmrl[i].relay);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                descriptString = "";
                descriptString.concatSprintf("%s Relay OPEN", abmrl[i].relay_name);
				if (!g_sysPhx)
                	pDlog->DefineParameter(abmrl[i].relay_name, 0, 1.0, "V", between, 0.85, 1.15, descriptString.getSafeString(), "");
                else
					pDlog->DefineParameter(abmrl[i].relay_name, 0, 5.3, "V", between, 4.5, 6.1, descriptString.getSafeString(), "");
                //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
                //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN2);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", abmrl[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, abmrl[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

                i++;
            }
            while (i < numTestRelays);

      // test the AC meter MUX_GND AND MUX_CM paths for channels 3 and 4

      i = 0;
            numTestRelays = sizeof(muxas) / sizeof(abus_relays);
      do
      {
                pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, muxas[i].path);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        descriptString = "";
        descriptString.concatSprintf("%s Analog Switch Closed", muxas[i].relay_name);
                pDlog->DefineParameter(muxas[i].relay_name, 0, 0.0, "V", between, -0.2, 0.2, descriptString.getSafeString(), "");
        //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN2, 0.0001, 1, -1, OVI_RANGE_5MA);
                g_pmu->force(Test_SlotNum, pmu_chan, 1.0, 1.0, 0.0001, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver -> GateOn(OviSlot, OVI_CHAN2);
                g_pmu->gate_on(Test_SlotNum, pmu_chan);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //pmu_voltage = pOviDriver -> MeasureVoltage(OviSlot, OVI_CHAN2);
                g_pmu->measure(Test_SlotNum, pmu_chan, &pmu_voltage);
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail(pmu_voltage, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  

                breakString = descriptString;
                breakString.concatSprintf("\n Measured %fV with %s set to 100.0 uA with 1V clamp.\n", pmu_voltage, "OVI_CHAN2");
                breakString.concatSprintf(" AC board test path relays %s, %s.\n", muxas[i].ACPathRelayNames, acABUSRelayNames.getSafeString());
                breakString.concatSprintf(" DC board test path relays %s.\n", dcABUSRelayNames.getSafeString());
                pDlog->BreakWhenSelected(breakString.getSafeString());
                //pOviDriver -> GateOff(OviSlot, OVI_CHAN2);
                g_pmu->gate_off(Test_SlotNum, pmu_chan);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, muxas[i].path);
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

                i++;
            }
            while (i < numTestRelays);

            pDctmDriver->DisconnectAC(Test_SlotNum, 1, DCTM_AC_CONN_BRD_AB3);
            //pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4));
            pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 |  DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_AB4)  );
            if(g_sysPhx){
              //pOviDriver -> Disconnect(OviSlot, OVI_CHAN2);
              g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8
                
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, false);
            }
            else{
              //pOviDriver -> Disconnect(OviSlot, OVI_CHAN2);
              g_pmu->disconnect_force(Test_SlotNum, pmu_chan);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
            }
            //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
            g_pmu->open_local_ground_sense(Test_SlotNum);
			g_pmu->init(Test_SlotNum);
			///PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
        }

        pDlog->DataLogTestEnd(rtnBool);

        // Return the Board to the Init Condition and remove all AC and DC connections
        pDctmDriver->SetDefault(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
    }

    return (rtnBool);
}

bool dctm_ck::ACPaths_NullRelayConnections()
{
  DiagCriteriaFlt dlogF;
  STISTATUS stiStat = STISTATUS_OK; 
  bool rtnBool;
//  char char_buf[DCTM_INFO_STRING_LEN];  //TODO: maybe change to string class
  EV_String descriptString = "";
  EV_String breakString = "";
  int i;
  const int numTestRelays = 2;
  const int dctmACDataLen = 100;            // Number of points to capture
  double dctmACDataArray[dctmACDataLen];    // Array to capture data into
  double meter_voltage;
  double meter_scale = 10.0;    // Need to scale meter because we are not using SetACMsrConfiguration

  struct null_relays
  {
    unsigned long long relay; 
    unsigned long long path;   
    const char *relay_name;
    const char *ACPathRelayNames;
  };

  static struct null_relays nr[numTestRelays] =
  {
        { DCTM_AC_CONN_FH_NH,(DCTM_AC_CONN_FH_NH | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND | DCTM_AC_CONN_FH_DUT),  "ASRC_OUT_MTR_H",   "ASRC_OUT_MTR_H, AMTR_GND_H, AMTR_GND_L, A_FE_OV, ASRC_OUT_H" }
        ,
        { DCTM_AC_CONN_FL_NL,(DCTM_AC_CONN_FL_NL | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND | DCTM_AC_CONN_FL_DUT),  "ASRC_OUT_MTR_L",   "ASRC_OUT_MTR_H, AMTR_GND_H, AMTR_GND_L, A_FE_OV, ASRC_OUT_L" }
  };

  static struct null_relays dr[numTestRelays] =
  {
        { DCTM_AC_CONN_MH_DIRECT,(DCTM_AC_CONN_FH_NH | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND | DCTM_AC_CONN_FH_DUT),  "AMTR_DIRECTH", "AMTR_DIRECTH, ASRC_OUT_MTR_H, AMTR_GND_H, AMTR_GND_L, A_FE_OV, ASRC_OUT_H" }
        ,
        { DCTM_AC_CONN_ML_DIRECT,(DCTM_AC_CONN_FL_NL | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND | DCTM_AC_CONN_FL_DUT),  "AMTR_DIRECTL", "AMTR_DIRECTL, ASRC_OUT_MTR_H, AMTR_GND_H, AMTR_GND_L, A_FE_OV, ASRC_OUT_L" }
  };

  static struct null_relays br[numTestRelays] =
  {
        { DCTM_AC_CONN_MH_BTSTRP,(DCTM_AC_CONN_MH_BTSTRP | DCTM_AC_CONN_MH_DIRECT | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND),   "AMTR_BTSTRPH", "AMTR_BTSTRPH, AMTR_DIRECTH, AMTR_GND_H, AMTR_GND_L, A_FE_OV" }
        ,
        { DCTM_AC_CONN_ML_BTSTRP,(DCTM_AC_CONN_ML_BTSTRP | DCTM_AC_CONN_ML_DIRECT | DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND),   "AMTR_BTSTRPL", "AMTR_BTSTRPL, AMTR_DIRECTL, AMTR_GND_H, AMTR_GND_L, A_FE_OV" }
  };

  rtnBool = true;

    if (actm_present == 0) return (rtnBool);

    pDlog->DefineTest((char *)"ACPaths_NullRelayConnections", (char *)"912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *)"_CHX", (char *)"_CH");

    if (IsUserSelectedTest())
    {
        pDlog->DataLogTestTitle();

         // Return the Board to the Init Condition and remove all AC and DC connections
         pDctmDriver->SetDefault(Test_SlotNum);

    // test bootstrap meter high relays

        pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, br[0].path);
        pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_MH_DIRECT);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

    descriptString = "";
    descriptString.concatSprintf("%s  Relay Closed", br[0].relay_name);
        pDlog->DefineParameter(br[0].relay_name, 0, 0.0, "V", between, -0.05, 0.05, descriptString.getSafeString(), "");

        pDctmDriver->SetACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataLen);
        pDctmDriver->StartACMsr(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        stiStat = pDctmDriver->ReadACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataArray);
        if (stiStat == STISTATUS_WARNING)
        {
            dlogF.printf("Fail: STISTATUS_WARNING");
            rtnBool = false;
        } else if (stiStat == STISTATUS_ERROR)
        {
            dlogF.printf("Fail: STISTATUS_ERROR");
            rtnBool = false;
        }
        meter_voltage = ArrayAverage(dctmACDataArray, dctmACDataLen); 
        pDctmDriver->StopACMsr(Test_SlotNum, Test_ChanNum);

        rtnBool &= pDlog->DataLogParameterAndBreakOnFail(meter_voltage / meter_scale, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  
        breakString = descriptString;
        breakString.concatSprintf("\nTest bootstrap meter relay %s.\n", br[0].relay_name);
        breakString.concatSprintf(" First close AC board test path relays %s,\n then open AMTR_DIRECTH.\n", br[0].ACPathRelayNames);
        breakString.concatSprintf(" Measured %fV with AC Meter.\n", meter_voltage / meter_scale);
        breakString.concatSprintf("Note: If bootstrap meter relay %s is not closed,\n Op amp will slam and test will fail.\n", br[0].relay_name);
        breakString.concatSprintf(" The +/-direction of Op amp slam is undefined.\n");
        pDlog->BreakWhenSelected(breakString.getSafeString());

        pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_MH_DIRECT);

    // test bootstrap meter low relays

        pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, br[1].path);
        pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_ML_DIRECT);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

    descriptString = "";
    descriptString.concatSprintf("%s  Relay Closed", br[1].relay_name);
        pDlog->DefineParameter(br[1].relay_name, 0, 0.0, "V", between, -0.05, 0.05, descriptString.getSafeString(), "");

        pDctmDriver->SetACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataLen);
        pDctmDriver->StartACMsr(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        stiStat = pDctmDriver->ReadACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataArray);
        if (stiStat == STISTATUS_WARNING)
        {
            dlogF.printf("Fail: STISTATUS_WARNING");
            rtnBool = false;
        } else if (stiStat == STISTATUS_ERROR)
        {
            dlogF.printf("Fail: STISTATUS_ERROR");
            rtnBool = false;
        }
        meter_voltage = ArrayAverage(dctmACDataArray, dctmACDataLen);
        pDctmDriver->StopACMsr(Test_SlotNum, Test_ChanNum);
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail(meter_voltage / meter_scale, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  
        breakString = descriptString;
        breakString.concatSprintf("\nTest bootstrap meter relay %s.\n", br[1].relay_name);
        breakString.concatSprintf(" First close AC board test path relays %s,\n then open AMTR_DIRECTL.\n", br[1].ACPathRelayNames);
        breakString.concatSprintf(" Measured %fV with AC Meter.\n", meter_voltage / meter_scale);
        breakString.concatSprintf("Note: If bootstrap meter relay %s is not closed,\n Op amp will slam and test will fail.\n", br[1].relay_name);
        breakString.concatSprintf(" The +/-direction of Op amp slam is undefined.\n");
        pDlog->BreakWhenSelected(breakString.getSafeString());
        pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_ML_DIRECT);

    // test null meter relays

    i = 0;
    do
    {
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, nr[i].path);
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_MH_DIRECT | DCTM_AC_CONN_ML_DIRECT));
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      descriptString = "";
      descriptString.concatSprintf("%s  Relay Closed", nr[i].relay_name);
            pDlog->DefineParameter(nr[i].relay_name, 0, 1.0, "V", between, 0.5, 1.5, descriptString.getSafeString(), "");

            pDctmDriver->SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 1000.0, 0.0, 0.0, -1.0);
            pDctmDriver->SetACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataLen);
			pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);

            pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            pDctmDriver->StartACMsr(Test_SlotNum, Test_ChanNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            stiStat = pDctmDriver->ReadACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataArray);
            if (stiStat == STISTATUS_WARNING)
            {
                dlogF.printf("Fail: STISTATUS_WARNING");
                rtnBool = false;
            } else if (stiStat == STISTATUS_ERROR)
            {
                dlogF.printf("Fail: STISTATUS_ERROR");
                rtnBool = false;
            }
            meter_voltage = ArrayAverage(dctmACDataArray, dctmACDataLen);
            pDctmDriver->StopACMsr(Test_SlotNum, Test_ChanNum);


            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(meter_voltage / meter_scale, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  
            breakString = descriptString;
            breakString.concatSprintf("\nTest null meter relay %s.\n", nr[i].relay_name);
            breakString.concatSprintf(" Close AC board test path relays %s,\n then open AMTR_DIRECTH & AMTR_DIRECTL relays.\n", nr[i].ACPathRelayNames);
            breakString.concatSprintf(" AC Source set to -1.0Vdc. Measured %fV with AC Meter.\n", meter_voltage / meter_scale);
            pDlog->BreakWhenSelected(breakString.getSafeString());
            pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);

            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, nr[i].relay);
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_MH_DIRECT | DCTM_AC_CONN_ML_DIRECT));
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      descriptString = "";
      descriptString.concatSprintf("%s  Relay OPEN", nr[i].relay_name);
            pDlog->DefineParameter(nr[i].relay_name, 0, 0.0, "V", between, -0.05, 0.05, descriptString.getSafeString(), "");

            pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            pDctmDriver->StartACMsr(Test_SlotNum, Test_ChanNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            stiStat = pDctmDriver->ReadACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataArray);
            if (stiStat == STISTATUS_WARNING)
            {
                dlogF.printf("Fail: STISTATUS_WARNING");
                rtnBool = false;
            } else if (stiStat == STISTATUS_ERROR)
            {
                dlogF.printf("Fail: STISTATUS_ERROR");
                rtnBool = false;
            }
            meter_voltage = ArrayAverage(dctmACDataArray, dctmACDataLen);
            pDctmDriver->StopACMsr(Test_SlotNum, Test_ChanNum);

            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(meter_voltage / meter_scale, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  
            breakString = descriptString;
            breakString.concatSprintf("\nTest null meter relay %s.\n", nr[i].relay_name);
            breakString.concatSprintf(" Close AC board test path relays %s,\n then open %s, AMTR_DIRECTH, AMTR_DIRECTL relays.\n", nr[i].ACPathRelayNames, nr[i].relay_name);
            breakString.concatSprintf(" AC Source set to -1.0Vdc. Measured %fV with AC Meter.\n", meter_voltage / meter_scale);
            pDlog->BreakWhenSelected(breakString.getSafeString());

            pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, nr[i].path);
            i++;
        }
        while (i < numTestRelays);

    // test direct meter relays

    i = 0;

    do
    {
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, dr[i].path);
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, dr[i].relay);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      descriptString = "";
      descriptString.concatSprintf("%s  Relay Closed", dr[i].relay_name);
            pDlog->DefineParameter(dr[i].relay_name, 0, 0.0, "V", between, -0.05, 0.05, descriptString.getSafeString(), "");

            pDctmDriver->SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 1000.0, 0.0, 0.0, -1.0);
            pDctmDriver->SetACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataLen);
            pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            pDctmDriver->StartACMsr(Test_SlotNum, Test_ChanNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            stiStat = pDctmDriver->ReadACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataArray);
            if (stiStat == STISTATUS_WARNING)
            {
                dlogF.printf("Fail: STISTATUS_WARNING");
                rtnBool = false;
            } else if (stiStat == STISTATUS_ERROR)
            {
                dlogF.printf("Fail: STISTATUS_ERROR");
                rtnBool = false;
            }
            meter_voltage = ArrayAverage(dctmACDataArray, dctmACDataLen);
            pDctmDriver->StopACMsr(Test_SlotNum, Test_ChanNum);

            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(meter_voltage / meter_scale, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  
            breakString = descriptString;
            breakString.concatSprintf("\nTest direct meter relay %s.\n", dr[i].relay_name);
            breakString.concatSprintf(" Close AC board test path relays %s.\n", dr[i].ACPathRelayNames);
            breakString.concatSprintf(" AC Source set to -1.0Vdc. Measured %fV with AC Meter.\n", meter_voltage / meter_scale);
            pDlog->BreakWhenSelected(breakString.getSafeString());

            pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, dr[i].relay);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      descriptString = "";
      descriptString.concatSprintf("%s  Relay OPEN", dr[i].relay_name);
            pDlog->DefineParameter(dr[i].relay_name, 0, 1.0, "V", between, 0.5, 1.5, descriptString.getSafeString(), "");

            pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            pDctmDriver->StartACMsr(Test_SlotNum, Test_ChanNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            stiStat = pDctmDriver->ReadACMsrCapture(Test_SlotNum, Test_ChanNum, dctmACDataArray);
            if (stiStat == STISTATUS_WARNING)
            {
                dlogF.printf("Fail: STISTATUS_WARNING");
                rtnBool = false;
            } else if (stiStat == STISTATUS_ERROR)
            {
                dlogF.printf("Fail: STISTATUS_ERROR");
                rtnBool = false;
            }
            meter_voltage = ArrayAverage(dctmACDataArray, dctmACDataLen);
            pDctmDriver->StopACMsr(Test_SlotNum, Test_ChanNum);

            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(meter_voltage / meter_scale, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);  
            breakString = descriptString;
            breakString.concatSprintf("\nTest direct meter relay %s.\n", dr[i].relay_name);
            breakString.concatSprintf(" Close AC board test path relays %s,\n then open %s.\n", dr[i].ACPathRelayNames, dr[i].relay_name);
            breakString.concatSprintf(" AC Source set to -1.0Vdc. Measured %fV with AC Meter.\n", meter_voltage / meter_scale);
            pDlog->BreakWhenSelected(breakString.getSafeString());

            pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, dr[i].path);

            i++;
        }
        while (i < numTestRelays);

        pDlog->DataLogTestEnd(rtnBool);

        // Return the Board to the Init Condition and remove all AC and DC connections
        pDctmDriver->SetDefault(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

    }

    return (rtnBool);
}


