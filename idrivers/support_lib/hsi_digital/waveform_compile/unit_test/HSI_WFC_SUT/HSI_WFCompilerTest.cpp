#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include <UTL_ModelInterface.h>
#include "HSI_WFCompiler.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "support_lib/phx_digital/phx_event_folder_manager.h"
#include "utl_PinML.h"
#include "dev/UTLDigitalSupport.h"
#include <UTL_ModelSupport.h>
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "config/phx_hsi1x/HeliosGlobals.h"

// Include valgrind.h so we can skip the gold file check if running on valgrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/valgrind.h"


using namespace LTXC;
using namespace LTXC::HSI;
using namespace LTXC::Core;
using namespace UTL;
using namespace std;
using namespace LTXC::Helios;
using Helios::SV3DResourceConverter;


// *****************************************************************************
// HSI_WFCompilerTest.ut
// This unit test is designed to verify the waveform compiler module for HSI2XD instrument. 
// 
// *****************************************************************************

const char *SetupNames[] = {
    "DIGSetup1",
    "DIGSetup2",
    "DIGSetup3",
    "MSDSetup1",
    "CustomSetup1",
    "DIGNegativeSetup1",
    "DIGNegativeSetup2",
    "DIGNegativeSetup3"
};
// global structures for all WFCompilers
std::set<std::string> WFCNames;

// ***************************************************************************** 
// DIGTest1 test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGSetup1
//      Namespace:              DIG1
//      Patterns:               Pat1.uno
//      WFTRef:                 WFT0
//      WaveformTables:         WFTable0
// ***************************************************************************** 

TEST(DIGTest1)
{
    cout << "---------------------------------------" << endl;
    cout << "  DIGTest1                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGSetup1", "MaskTiming");
    CHECK(setupObjects.Valid());
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 0;
    WFCNames.insert("DIGSetup1");
    UTL::PatternSetup setup1("DIGSetup1");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGSetup1");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_PINMODE_LOAD_EVENT) == true);

        // Check LowSpeed - PinConfig Row#0
        UTL::PinML pins("AllPins");

        UTL_PROPERTY_MANAGER *PM = NULL;
        UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM != NULL) {
            PM = DM -> GetPropertyManager("digital");
        }

        if (PM != NULL) {
            // Check via PM APIs
            DigitalDrvModeM1D  drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);

            PM->GetProperty(DIGITAL_PR_DRVMODE, pins, drvMode);

            CHECK(drvMode == DIGITAL_DRV_MODE_ON);
        }
	    
	    const char * patSetupName = "DIGSetup1";
            // TimingValidate
            char buff[128];
            FILE *save_stdout = stdout;
            sprintf(buff, "%s.validate_report", patSetupName);
            FILE *fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                CHECK(wfc -> ProcessEvent(UTL_WFC_VALIDATE_EVENT) == true);
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s.gold %s.validate_report", "HSI_ValidateReport", patSetupName);
                CHECK(system(buff) == 0);
            }

            // Resource Report
            sprintf(buff, "%s.resource_report", patSetupName);
            fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                PinML all_pins = UTL::PinML("AllPins");
                utl_IPinML iPinML = UTL_GetInternalPinML(all_pins);
                int pgid = iPinML.GetPgid();
                CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, pgid, 0));
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                CHECK(system(buff) == 0);
            }

            // DebugDump
            sprintf(buff, "%s.debug_dump", patSetupName);
            fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);

            UTLDigitalSliceIter sit = wfc1.GetDigitalSliceIter();
            for (sit.Begin(); !sit.End(); ++sit) {
                const HSI::WFCompilerSlice *wfc_slice = wfc -> GetWFCompilerSlice(*sit);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice() == *sit);
                    CHECK(wfc_slice -> GetDomainID() == 0);
                    CHECK(wfc_slice -> GetDataRatio() == (*sit).GetDataRatio());
                    PinML slice_pins = wfc_slice -> GetSlicePinML();
                    CHECK(slice_pins == wfc1.GetPins(*sit));  
		    int npins = slice_pins.GetNumPins();          
                    const std::vector<int> &sigids = WCM -> GetPgidToSignalIdVector();
                    for (int ii = 0; ii < npins; ii++) {
                        int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                        CHECK(wfc_slice -> IsValidPin(pgid) == true);
                        CHECK((pgid < sigids.size()) && (sigids[pgid] >= 0));                                
                    }
                    int ngroups = wfc_slice -> GetNumWFCGroups();
                    CHECK(ngroups == 1);
		 
	            for (int loop = 0; loop < 3; loop++) {
                        // Test period
                        for (int ii = 0; ii < ngroups; ii++) {
                            const HSI::WFCGroupData *wfc_group = wfc_slice -> GetWFCGroup(ii);
                            CHECK(wfc_group != NULL);
                            if (wfc_group != NULL) {
                                CHECK(wfc_group -> GetGroupName() == "WFT0");
                                int local_id = wfc_group -> GetLocalExprId();
                                CHECK(local_id >= 0);
				Expression per = wfc1.GetLocalExpression(local_id);
                                CHECK(per.Valid());
                            }
                        }
                        // Test marker
                        const LaneUsageArray &lane_usage = wfc_slice -> GetLaneUsage();
                        for (int ii = 0; ii < npins; ii++) {
                            int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                            int nagroups = wfc_slice -> GetNumAliasGroups(pgid);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const AliasGroup *agroup = wfc_slice -> GetAliasGroup(pgid, ag);
				CHECK(agroup != NULL);
                            }
                        }
                        if (loop == 0) {			    
            	            CHECK(WCM -> ProcessSSEvent(UTL_SS_CREATE, wfc_id) == true);
            	            CHECK(WCM -> ProcessSSEvent(UTL_SS_OPEN, wfc_id) == true);
		            patsetup -> LoadTiming();
            	            CHECK(WCM -> ProcessSSEvent(UTL_SS_CLOSE, wfc_id) == true);
                        }
                        else if (loop == 1) {		    // Execute the stored state
            	            CHECK(WCM->ProcessSSEvent(UTL_SS_EXECUTE, wfc_id) == true);
                        }
                        else if (loop == 2) 		    // Remove the stored state
	                    CHECK(WCM->ProcessSSEvent(UTL_SS_DELETE, wfc_id) == true);
		    }
                }
	    }
	}
    }
}


// ***************************************************************************** 
// DIGTest2 test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGSetup2
//      Namespace:              DIG2
//      Patterns:               Pat1a.uno
//      WFTRef(s):              WFT0 and WFT1
//      WaveformTable:          WFTable0
// ***************************************************************************** 

TEST(DIGTest2)
{
    cout << "---------------------------------------" << endl;
    cout << "  DIGTest2                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGSetup2", "MaskTiming");
    CHECK(setupObjects.Valid());
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 0;
    WFCNames.insert("DIGSetup2");
    UTL::PatternSetup setup1("DIGSetup2");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGSetup2");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_PINMODE_LOAD_EVENT) == true);
	    
        // Check LowSpeed - PinConfig Row#0
        UTL::PinML pins("AllPins");

        UTL_PROPERTY_MANAGER *PM = NULL;
        UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM != NULL) {
            PM = DM -> GetPropertyManager("digital");
        }

        if (PM != NULL) {
            // Check via PM APIs
            DigitalDrvModeM1D  drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);

            PM->GetProperty(DIGITAL_PR_DRVMODE, pins, drvMode);

            CHECK(drvMode == DIGITAL_DRV_MODE_ON);
        }

	    const char * patSetupName = "DIGSetup2";
            // TimingValidate
            char buff[128];
            FILE *save_stdout = stdout;
            sprintf(buff, "%s.validate_report", patSetupName);
            FILE *fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                CHECK(wfc -> ProcessEvent(UTL_WFC_VALIDATE_EVENT) == true);
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s.gold %s.validate_report", "HSI_ValidateReport", patSetupName);
                CHECK(system(buff) == 0);
            }

            // Resource Report
            sprintf(buff, "%s.resource_report", patSetupName);
            fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                PinML all_pins = UTL::PinML("AllPins");
                utl_IPinML iPinML = UTL_GetInternalPinML(all_pins);
                int pgid = iPinML.GetPgid();
                CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, pgid, 0));
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                CHECK(system(buff) == 0);
            }

            // DebugDump
            sprintf(buff, "%s.debug_dump", patSetupName);
            fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);

            UTLDigitalSliceIter sit = wfc1.GetDigitalSliceIter();
            for (sit.Begin(); !sit.End(); ++sit) {
                const HSI::WFCompilerSlice *wfc_slice = wfc -> GetWFCompilerSlice(*sit);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice() == *sit);
                    CHECK(wfc_slice -> GetDomainID() == 0);
                    CHECK(wfc_slice -> GetDataRatio() == (*sit).GetDataRatio());
                    PinML slice_pins = wfc_slice -> GetSlicePinML();
                    CHECK(slice_pins == wfc1.GetPins(*sit));  
		    int npins = slice_pins.GetNumPins();          
                    int ngroups = wfc_slice -> GetNumWFCGroups();
                    CHECK(ngroups == 2);
		 
	            for (int loop = 0; loop < 3; loop++) {
                        // Test period 
                        for (int ii = 0; ii < ngroups; ii++) {
                            const HSI::WFCGroupData *wfc_group = wfc_slice -> GetWFCGroup(ii);
                            CHECK(wfc_group != NULL);
                            if (wfc_group != NULL) {
			        if (ii == 0)
                                    CHECK(wfc_group -> GetGroupName() == "WFT0");
				else
				    CHECK(wfc_group -> GetGroupName() == "WFT1");
                                int local_id = wfc_group -> GetLocalExprId();
                                CHECK(local_id >= 0);
				Expression per = wfc1.GetLocalExpression(local_id);
                                CHECK(per.Valid());
                            }
                        }
                        if (loop == 0) {			    
            	            CHECK(WCM -> ProcessSSEvent(UTL_SS_CREATE, wfc_id) == true);
            	            CHECK(WCM -> ProcessSSEvent(UTL_SS_OPEN, wfc_id) == true);
		            patsetup -> LoadTiming();
            	            CHECK(WCM -> ProcessSSEvent(UTL_SS_CLOSE, wfc_id) == true);
                        }
                        else if (loop == 1) {		    // Execute the stored state
            	            CHECK(WCM->ProcessSSEvent(UTL_SS_EXECUTE, wfc_id) == true);
                        }
                        else if (loop == 2) 		    // Remove the stored state
	                    CHECK(WCM->ProcessSSEvent(UTL_SS_DELETE, wfc_id) == true);
		    }
                }
	    }
	}
    }
}

// ***************************************************************************** 
// MSDTest1 test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_MSDMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           MSDSetup1
//      Namespace:              MSD
//      Patterns:               Pat2.uno
//      WaveformTables:         WFTable1
// ***************************************************************************** 

TEST(MSDTest1)
{
    cout << "---------------------------------------" << endl;
    cout << "  MSDTest1                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("MSDSetup1", "MaskTiming");
    CHECK(setupObjects.Valid());
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 0;
    WFCNames.insert("MSDSetup1");
    UTL::PatternSetup setup1("MSDSetup1");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("MSDSetup1");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
	}
    }
}

// ***************************************************************************** 
// DriveOffset test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGSetup3
//      Namespace:              DIG1
//      Patterns:               Pat1.uno
//      WaveformTables:         WFTDrvOffSet
// ***************************************************************************** 

TEST(DriveOffset)
{
    cout << "---------------------------------------" << endl;
    cout << "  DriveOffsetTest                      " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGSetup3", "MaskTiming");
    CHECK(setupObjects.Valid());
    EV_CURTP -> SetSSFlag(FALSE);
    WFCNames.insert("DIGSetup3");
    UTL::PatternSetup setup1("DIGSetup3");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGSetup3");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    UTLDigitalSetupSupport ds1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
	    EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();			// causes timing callback to happen
	    
	    //Verify marker timings programmed in waveform table	    
	    PinML txpins = "AllTXPPins";	    
	    FloatM1D expValue(txpins.GetNumPins(), 0e-9);
	    double t0_drv = 0e-9;
	    double t0_per = 1e-9;
	    expValue.SetValue(1, t0_drv + (t0_per * 0.03));
	    expValue.SetValue(2, t0_drv + (t0_per * 0.06));
	    expValue.SetValue(3, t0_drv + (t0_per * 0.09));
	    expValue.SetValue(4, t0_drv + (t0_per * 0.12));
	    expValue.SetValue(5, t0_drv + (t0_per * 0.15));
	    expValue.SetValue(6, t0_drv + (t0_per * 0.18));
	    expValue.SetValue(7, t0_drv + (t0_per * 0.21));
	    expValue.SetValue(8, t0_drv + (t0_per * 0.24));
	    expValue.SetValue(9, t0_drv + (t0_per * 0.27));
	    expValue.SetValue(10, t0_drv + (t0_per * 0.30));
	    expValue.SetValue(11, t0_drv + (t0_per * 0.33));
	    expValue.SetValue(12, t0_drv + (t0_per * 0.36));
	    expValue.SetValue(13, t0_drv + (t0_per * 0.39));
	    expValue.SetValue(14, t0_drv + (t0_per * 0.42));
	    expValue.SetValue(15, t0_drv + (t0_per * 0.45));
	    expValue.SetValue(16, t0_drv + (t0_per * 0.48));
	    expValue.SetValue(17, t0_drv + (t0_per * 0.51));
	    expValue.SetValue(18, t0_drv + (t0_per * 0.54));
	    expValue.SetValue(19, t0_drv + (t0_per * 0.57));
	    expValue.SetValue(20, t0_drv + (t0_per * 0.60));
	    expValue.SetValue(21, t0_drv + (t0_per * 0.63));
	    expValue.SetValue(22, t0_drv + (t0_per * 0.66));
	    expValue.SetValue(23, t0_drv + (t0_per * 0.69));
	    expValue.SetValue(24, t0_drv + (t0_per * 0.72));
	    expValue.SetValue(25, t0_drv + (t0_per * 0.75));
	    expValue.SetValue(26, t0_drv + (t0_per * 0.78));
	    expValue.SetValue(27, t0_drv + (t0_per * 0.81));
	    expValue.SetValue(28, t0_drv + (t0_per * 0.84));
	    expValue.SetValue(29, t0_drv + (t0_per * 0.87));
	    expValue.SetValue(30, t0_drv + (t0_per * 0.90));
	    expValue.SetValue(31, t0_drv + (t0_per * 0.93));
	    
	    FloatM1D actualValue(txpins.GetNumPins(), 0e-9);
	    actualValue = WCM -> GetMarkerTiming(txpins);
	    CHECK_CLOSE(actualValue, expValue, 1e-12);
	    
	    //Verify AdjustTiming
	    PinML pins("TX1P");
	    FloatM1D expVal(pins.GetNumPins(), 0e-9);
	    expVal.SetValue(0, t0_drv + (t0_per * 0.30));	    	    
	    ds1.AdjustTiming(pins, "WFTDrvOffSet.WTR0.Drive.Data", t0_drv + (t0_per * 0.30));
	    
	    FloatM1D actVal(pins.GetNumPins(), 0e-9);
	    actVal = WCM -> GetMarkerTiming(pins);
	    CHECK_CLOSE(actVal,expVal, 1e-12);


	}
    }
}

// ***************************************************************************** 
// DataRate test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGSetup3
//      Namespace:              DIG1
//      Patterns:               Pat1.uno
//      WaveformTables:         WFTDrvOffSet
// ***************************************************************************** 

TEST(DataRate)
{
    cout << "---------------------------------------" << endl;
    cout << "  DataRate Test                        " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGSetup3", "MaskTiming");
    CHECK(setupObjects.Valid());
    EV_CURTP -> SetSSFlag(FALSE);
    WFCNames.insert("DIGSetup3");
    UTL::PatternSetup setup1("DIGSetup3");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGSetup3");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    UTLDigitalSetupSupport ds1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
	    EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();			// causes timing callback to happen
	    
	    //Verify data rate programmed in pattern setup waveform table	    


	}
    }
}

// ***************************************************************************** 
// CustomTest1 test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              CustomMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           CustomSetup1
//      Namespace:              Custom
//      Patterns:               Pat3.uno
//      WaveformTables:         WFTable2
// ***************************************************************************** 

TEST(CustomTest1)
{
    cout << "---------------------------------------" << endl;
    cout << "  CustomTest1                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("CustomSetup1", "MaskTiming");
    CHECK(setupObjects.Valid());
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 0;
    WFCNames.insert("CustomSetup1");
    UTL::PatternSetup setup1("CustomSetup1");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("CustomSetup1");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
	}
    }
}

// ***************************************************************************** 
// PinModes test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGSetup1
//      Namespace:              DIG1
//      Patterns:               Pat1.uno
//      WFTRef:                 WFT0
//      WaveformTables:         WFTable0
// ***************************************************************************** 

TEST(PinModes)
{
    cout << "---------------------------------------" << endl;
    cout << "  PinModes                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGSetup1", "MaskTiming");
    CHECK(setupObjects.Valid());
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 0;
    WFCNames.insert("DIGSetup1");
    UTL::PatternSetup setup1("DIGSetup1");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGSetup1");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
	        CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
	        CHECK(wfc -> ProcessEvent(UTL_WFC_PINMODE_LOAD_EVENT) == true);

            // Check LowSpeed - PinConfig Row#0CustomSetup2
            UTL::PinML pins("AllPins");

            UTL_PROPERTY_MANAGER *PM = NULL;
            UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
            if (DM != NULL) {
                PM = DM -> GetPropertyManager("digital");
            }

            if (PM != NULL) {
                // Check via PM APIs
                DigitalDrvModeM1D  drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);

                PM->GetProperty(DIGITAL_PR_DRVMODE, pins, drvMode);

                CHECK(drvMode == DIGITAL_DRV_MODE_ON);
            }

            patsetup->SetPinModesRowCell(0, -1, EV_PM_DRIVE, "Drv:DriveLow");

            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);

            if (PM != NULL) {
                // Check via PM APIs
                DigitalDrvModeM1D  drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);

                PM->GetProperty(DIGITAL_PR_DRVMODE, pins, drvMode);

                CHECK(drvMode == DIGITAL_DRV_MODE_LOW);
            }

            patsetup->SetPinModesRowCell(0, -1, EV_PM_DRIVE, "Drv:DriveHigh");

            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);

            if (PM != NULL) {
                // Check via PM APIs
                DigitalDrvModeM1D  drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);

                PM->GetProperty(DIGITAL_PR_DRVMODE, pins, drvMode);

                CHECK(drvMode == DIGITAL_DRV_MODE_HIGH);
            }

            patsetup->SetPinModesRowCell(0, -1, EV_PM_DRIVE, "Drv:Pattern");

            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);

            if (PM != NULL) {
                // Check via PM APIs
                DigitalDrvModeM1D  drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);

                PM->GetProperty(DIGITAL_PR_DRVMODE, pins, drvMode);

                CHECK(drvMode == DIGITAL_DRV_MODE_ON);
            }

            patsetup->SetPinModesRowCell(0, -1, EV_PM_DRIVE, "Drv:DriveOn"); //restore back to original contents of .una file
        }
    }
} 

// ***************************************************************************** 
// PinModesSubRows test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGSetup1
//      Namespace:              DIG1
//      Patterns:               Pat1.uno
//      WFTRef:                 WFT0
//      WaveformTables:         WFTable0
// ***************************************************************************** 

TEST(PinModesSubRows)
{
    cout << "---------------------------------------" << endl;
    cout << "  PinModesSubRows                      " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGSetup1", "MaskTiming");
    CHECK(setupObjects.Valid());
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 0;
    WFCNames.insert("DIGSetup1");
    UTL::PatternSetup setup1("DIGSetup1");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGSetup1");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
	        CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
	        CHECK(wfc -> ProcessEvent(UTL_WFC_PINMODE_LOAD_EVENT) == true);

            UTL::PinML TXP("TX1P");
            UTL::PinML TXN("TX1N");
            UTL::PinML TXP2("TX2P");

            UTL_PROPERTY_MANAGER *PM = NULL;
            UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
            if (DM != NULL) {
                PM = DM -> GetPropertyManager("digital");
            }

            if (PM != NULL) {
                // Check via PM APIs
                DigitalDrvModeM1D  drvModeP(1, DIGITAL_DRV_MODE_OFF);
                DigitalDrvModeM1D  drvModeN(1, DIGITAL_DRV_MODE_OFF);
                DigitalDrvModeM1D  drvModeP2(1, DIGITAL_DRV_MODE_OFF);

                PM->GetProperty(DIGITAL_PR_DRVMODE, TXP, drvModeP);
                PM->GetProperty(DIGITAL_PR_DRVMODE, TXN, drvModeN);
                PM->GetProperty(DIGITAL_PR_DRVMODE, TXP2, drvModeP2);

                CHECK(drvModeP == DIGITAL_DRV_MODE_ON);
                CHECK(drvModeN == DIGITAL_DRV_MODE_ON);
                CHECK(drvModeP2 == DIGITAL_DRV_MODE_ON);
            }

            patsetup->SetPinModesRowCell(0, 0, EV_PM_DRIVE, "Drv:DriveLow");      // (0, 0) hardcoded to AllPins pin list and resolves to pin TX1P
            patsetup->SetPinModesRowCell(0, 32, EV_PM_DRIVE, "Drv:DriveLow");     // (0, 32) hardcoded to AllPins pin list and resolves to pin TX1N

            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);

            if (PM != NULL) {
                // Check via PM APIs
                DigitalDrvModeM1D  drvModeP(1, DIGITAL_DRV_MODE_OFF);
                DigitalDrvModeM1D  drvModeN(1, DIGITAL_DRV_MODE_OFF);
                DigitalDrvModeM1D  drvModeP2(1, DIGITAL_DRV_MODE_OFF);

                PM->GetProperty(DIGITAL_PR_DRVMODE, TXP, drvModeP);
                PM->GetProperty(DIGITAL_PR_DRVMODE, TXN, drvModeN);
                PM->GetProperty(DIGITAL_PR_DRVMODE, TXP2, drvModeP2);

                CHECK(drvModeP == DIGITAL_DRV_MODE_LOW);
                CHECK(drvModeN == DIGITAL_DRV_MODE_LOW);
                CHECK(drvModeP2 == DIGITAL_DRV_MODE_ON);
            }

            patsetup->SetPinModesRowCell(0, 0, EV_PM_DRIVE, "Drv:DriveOn");    //restore to contents of .una file
            patsetup->SetPinModesRowCell(0, 32, EV_PM_DRIVE, "Drv:DriveOn");
        }
    }
} 

// ***************************************************************************** 
// NegativeTest1 test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGNegativeSetup1
//      Namespace:              DIG1
//      Patterns:               Pat1.uno
//      WaveformTables:         WFTable0
// ***************************************************************************** 

TEST(NegativeTest1)
{
    cout << "---------------------------------------" << endl;
    cout << "  NegativeTest1                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGNegativeSetup1", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("DIGNegativeSetup1");
    UTL::PatternSetup setup1("DIGNegativeSetup1");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGNegativeSetup1");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false); // Invalid pattern setup settings negative testing
        }
    }
}

// ***************************************************************************** 
// NegativeTest2 test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGNegativeSetup2
//      Namespace:              DIG1
//      Patterns:               Pat1.uno
//      WaveformTables:         WFTable_Err1/_Err2/_Err3
// ***************************************************************************** 

TEST(NegativeTest2)
{
    cout << "---------------------------------------" << endl;
    cout << "  NegativeTest2                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGNegativeSetup2", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("DIGNegativeSetup2");
    UTL::PatternSetup setup1("DIGNegativeSetup2");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGNegativeSetup2");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
	    
	    // Invalid drive RZ format 
            patsetup -> SetWaveformTable(0, 0, "WFTable_Err1");          
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);           
            patsetup -> SetWaveformTable(0, 0, "WFTable0");               // Restore
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
	    
	    // Invalid drive RO format 
            patsetup -> SetWaveformTable(0, 0, "WFTable_Err2");          
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);           
            patsetup -> SetWaveformTable(0, 0, "WFTable0");               // Restore
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
	    
	    // Missing period expression
            patsetup -> SetWaveformTable(0, 0, "WFTable_Err3");          
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);           
            patsetup -> SetWaveformTable(0, 0, "WFTable0");               // Restore
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);    
	    
	    // Invalid compare format( not needed as pattern doesn't comppile for L,H,X)
            /*patsetup -> SetWaveformTable(0, 0, "WFTable_Err4");          
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);           
            patsetup -> SetWaveformTable(0, 0, "WFTable0");               // Restore
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);*/   
	    
        }
    }
}
// ***************************************************************************** 
// NegativeTest3 test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGNegativeSetup3
//      Namespace:              DIG3
//      Patterns:               Pat4.uno
//      WaveformTables:         WFTable0, WFTable3
// ***************************************************************************** 

TEST(NegativeTest3)
{
    cout << "---------------------------------------" << endl;
    cout << "  NegativeTest3                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGNegativeSetup3", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("DIGNegativeSetup3");
    UTL::PatternSetup setup1("DIGNegativeSetup3");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGNegativeSetup3");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false); // Multiple waveform tables usage
        }
    }
}
// ***************************************************************************** 
// NegativeTest4 test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           DIGNegativeSetup4
//      Namespace:              DIG1
//      Patterns:               Pat1.uno
//      WaveformTables:         WFTable0
// ***************************************************************************** 

TEST(NegativeTest4)
{
    cout << "---------------------------------------" << endl;
    cout << "  NegativeTest4                        " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("DIGNegativeSetup4", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("DIGNegativeSetup4");
    UTL::PatternSetup setup1("DIGNegativeSetup4");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("DIGNegativeSetup4");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the HSI WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false); // One pin in a differential pair missing & mixed negative and postivie channels

        }
    }
}


// ***************************************************************************** 
// NegativeClkRef50 test
//      Adapterboard:           HSI2xSTDAdapterBoard
//      AliasMaps:              LTXC_DigMap
//      FormatSet:              LTXC_Formats
//      PatternSetup:           MTDSetupAutoComputeBasePeriod
//      Namespace:              MTD1
//      Patterns:               MTDPat1.uno
//      WaveformTables:         WaveformTableMTD
//
// This test is to ensure the system does not produces an error message when the 
// ClockREF-50 is programmed to something other than 50MHz. 
//
// ***************************************************************************** 

TEST(PostiveClkRef50)
{
    cout << "---------------------------------------" << endl;
    cout << "  PostiveClkRef50                      " << endl;
    cout << "---------------------------------------" << endl;

    UTL_GateModelDriverCalls(false);
    UnitTestSetupObjects setupObjects("MTDSetupAutoComputeBasePeriod");  // ensure no error is raised when using MasterClock != 50MHz
    CHECK(setupObjects.Valid());
}


// ***************************************************************************** 
// This test needs to the be the last test. If adding a new PatternSetup to
// this suite, please add it above this test.

TEST(DestructorTest)
{
    cout << "---------------------------------------" << endl;
    cout << "  DestructorTest                       " << endl;
    cout << "---------------------------------------" << endl;

    HSI::WFCompilerManager *WCM = HSI::WFCompilerManager::Instance();
    for (std::set<std::string>::iterator psItr = WFCNames.begin(); psItr != WFCNames.end(); ++psItr) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol((*psItr).c_str());
        CHECK(patsetup != NULL);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
            HSI::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id, false);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                delete wfc;
                CHECK(WCM -> GetWFCompiler(wfc_id, false) == NULL);
            }
        }
    }
}



bool SetupForTests()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("HSI2xSTDAdapterBoard", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);

        int ii;
        for (ii = 0; ii < (sizeof(SetupNames) / sizeof(SetupNames[0])); ii++) {
            EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii], EV_PAT_SETUP);
            if (setup != NULL)
                setup -> ClearPatterns();               // causes PatternTranslate to happen
        }
        SetUnitTestCheckAdvisory(true);
    }

    return true;
}
bool PresetupPattern()
{
    {
        CompilePatterns("HSI_WFCompilerTest.una", "HSI");
        EVM_PinModes::InitializeEnum();
    }
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("HSI_WFCompilerTest.una", PresetupPattern, SetupForTests);
            
