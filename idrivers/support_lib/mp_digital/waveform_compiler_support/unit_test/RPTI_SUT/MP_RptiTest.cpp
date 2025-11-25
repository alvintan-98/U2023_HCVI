////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Jeff Hanson
// Module:  MP_RptiTest.cpp
//
// History: Date      Name      Comments
//          --------  ----      -------------------------------------------------
//          20140102    JH      Initial creation
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include <UTL_ModelInterface.h>
#include "MP_WFCompiler.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "UTLDigitalSupport.h"
#include "phx_digital/phx_event_folder_manager.h"
#include "utl_PinML.h"
#include "MP_ResourceAllocator.h"
//#include "port_support/PortRsrcIter.h"
//#include <dev/UTLDigitalSupport.h>

using namespace LTXC;
using namespace LTXC::MP;
//using namespace LTXC::PHX_MP1::SEG1::PAT;


// ***************************************************************************** 
// MP_RptiTest.ut
// This unit test is designed to verify aspects of the MP_WFCompiler independent of the rest of the software structure. This is accomplished by
// calling the MP_WFCompiler::ProcessEvent method in the same manner that the generic software does in normal usage.
//
// The test environment is done with 64 DUT pins:
// ***************************************************************************** 

const char *SetupNames[] = {
    "PatternSetup_A_SE"           // 0
};

// global structures for all WFCompilers
std::set<std::string> WFCNames;

// ***************************************************************************** 
// These methods will load the MP TranslationTables.

static int FindMPHardwareType()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    int num_hwt = RM -> GetHardwareTypeNum();
    for (int ii = 0; ii < num_hwt; ii++) {
         const char *hwt_name = RM -> GetHardwareTypeName(ii);
         if ((hwt_name != NULL) && (strcmp(hwt_name, "MP1") == 0))
             return ii;
    }
    return -1;
}

void mp_LoadTT()
{
    MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
    int mp_hwt = FindMPHardwareType();
    if (mp_hwt >= 0) {
        double start = ev_GetTime();
        WCM -> Config(mp_hwt);
        double stop = ev_GetTime();
        fprintf(stdout, "MP Config & TranslationTable generation took %fs\n", stop - start);
    }
}


TEST(WFC_RPTITest)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_RPTITest - Repeat Indirect  " << endl;
    cout << "---------------------------------------" << endl;

    UTL::PatternSetup usetup("PatternSetup_A_SE");
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_SE");
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();         // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1("PatternSetup_A_SE");
        CHECK(setup1.Valid());
        // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
        MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);

            char buff[1024];
            sprintf(buff, "%s.debug_dump", "PatternSetup_A_SE");
            FILE *fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);

            cout << "----------------------------------------------" << endl;
            cout << "    Modifying RPTI values ..." << endl;
            cout << "----------------------------------------------" << endl;
            //-----------------------------------------
            // Modifying the Assigments table ...
            //   With 1024 locations used ...
            //     1. modify a value to a new value.  Result is 1024 used.
            //     2. eliminate a value.  Result is 1023 used.
            //     4. modify existing RPTI to be a different used RPTI value.  Result is 1023 used
            //     8. Error check for more than 1024 used (Todo:  Jeff)
            //   With 1023 locations used ...
            //     3. add a new RPTI value to a vacated location.  Result is 1024 used.
            //     5. eliminate another value.  Result is 1022 used.
            //   With 1022 locations used ...
            //     6. eliminate a value with multiple uses.  Result is 1022 used.
            //     7. Add another new RPTI value.  Result is 1023 used.
            //
            // NOTE:  Due to this being an SUT, we can't use the DIGITAL API's to modify the
            //        Repeat values.  So we will not expect to be in sync with the pattern translator
            //        and so not call the process events.  Also, the values for RPTI originally
            //        came from the PatterLV and are adjusted for hardware, ie. they are
            //        2 less then the user values.  So when we modify a repeat value directly
            //        we need to take in to account the off by 2.
            //-----------------------------------------


            MP::NSResourceAllocator *RA = MP::RsrcAllocManager::Instance()->GetResourceAllocator(wfc1.GetPatternNameSpace().GetID());
            CHECK(RA !=NULL);
            CHECK_EQUAL(1, RA->GetNumSlices());
			// std::cout << "RA->GetNumSlices() = " << RA->GetNumSlices() << std::endl;

            UTLDigitalSliceIter sit = wfc1.GetDigitalSliceIter();
            for (sit.Begin(); !sit.End(); ++sit) {
                MP::NSResourceAllocatorSlice *RAS = RA->GetSlice(*sit);
                CHECK(RAS != NULL);
                CHECK(RAS->GetPins().Valid() != false );
                {
                    const std::map<unsigned int, int> &globalRptIAddr = RAS->GetRPTIAddr();
                    int numRepeats = globalRptIAddr.size();
                    CHECK (numRepeats == 1024);
                    CHECK_EQUAL (1024, numRepeats);
                }

                //-----------------------------------------------------------------------------------------------------------------
                // 1.  Modify existing RPTI to be a new RPTI value
                //cout << "    Modifying existing value to a new value" << endl;
                RAS->ModifyRPTI( wfc_id, 2002048, 2000028);
                {
                    const std::map<unsigned int, int> &globalRptIAddr = RAS->GetRPTIAddr();
                    int numRepeats = globalRptIAddr.size();
                    CHECK (numRepeats == 1024);
                    CHECK_EQUAL (1024, numRepeats);
                }

                //-----------------------------------------------------------------------------------------------------------------
                // 2.  Eliminate RPTI value
                //cout << "    Eliminate a value" << endl;
                RAS->ModifyRPTI( wfc_id, 0, 2000008);
                {
                    const std::map<unsigned int, int> &globalRptIAddr = RAS->GetRPTIAddr();
                    int numRepeats = globalRptIAddr.size();
                    CHECK (numRepeats == 1023);
                    CHECK_EQUAL (1023, numRepeats);
                }

                //-----------------------------------------------------------------------------------------------------------------
                // 3.  Add new RPTI value to a vacated location
                //cout << "    Add new value." << endl;
                RAS->ModifyRPTI( wfc_id, 2002049, 0);
                {
                    const std::map<unsigned int, int> &globalRptIAddr = RAS->GetRPTIAddr();
                    int numRepeats = globalRptIAddr.size();
                    CHECK (numRepeats == 1024);
                    CHECK_EQUAL (1024, numRepeats);
                }

                //-----------------------------------------------------------------------------------------------------------------
                // 4.  Modify existing RPTI to be a different used RPTI value
                //cout << "    Modifying existing value to a different existing value" << endl;
                RAS->ModifyRPTI( wfc_id, 2000030, 2000029);
                {
                    const std::map<unsigned int, int> &globalRptIAddr = RAS->GetRPTIAddr();
                    int numRepeats = globalRptIAddr.size();
                    CHECK (numRepeats == 1023);
                    CHECK_EQUAL (1023, numRepeats);
                }

                //-----------------------------------------------------------------------------------------------------------------
                // 5.  Eliminate another value to be unused
                //cout << "    Eliminate another value" << endl;
                RAS->ModifyRPTI( wfc_id, 0, 2000009);
                {
                    const std::map<unsigned int, int> &globalRptIAddr = RAS->GetRPTIAddr();
                    int numRepeats = globalRptIAddr.size();
                    CHECK (numRepeats == 1022);
                    CHECK_EQUAL (1022, numRepeats);
                }

                //-----------------------------------------------------------------------------------------------------------------
                // 6.  eliminate a value with multiple uses.
                //cout << "    Change the usage of an existing multiple used value." << endl;
                RAS->ModifyRPTI( wfc_id, 0, 2000005);
                {
                    const std::map<unsigned int, int> &globalRptIAddr = RAS->GetRPTIAddr();
                    int numRepeats = globalRptIAddr.size();
                    CHECK (numRepeats == 1022);
                    CHECK_EQUAL (1022, numRepeats);
                }

                //-----------------------------------------------------------------------------------------------------------------
                // 7.  Add another new RPTI value.  Uses one of previously vacated locations.
                //cout << "    Add another new value." << endl;
                RAS->ModifyRPTI( wfc_id, 2002050, 0);
                {
                    const std::map<unsigned int, int> &globalRptIAddr = RAS->GetRPTIAddr();
                    int numRepeats = globalRptIAddr.size();
                    CHECK (numRepeats == 1023);
                    CHECK_EQUAL (1023, numRepeats);
                }
            }

            char buff1[1024];
            sprintf(buff1, "%s.debug_dump", "PatternSetup_A_SE_After_Modify_RPTI");
            FILE *fp1 = fopen(buff1, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp1)) == true);
            fclose(fp1);

        }
    }
}
// ***************************************************************************** 

bool SetupForTests()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    // if (UTLWFCompiler::SupportedTester()) {             // UTLWFCompiler is supported on FX1 only
    if (1) {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);

        for (int ii = 0; ii < (sizeof(SetupNames) / sizeof(SetupNames[0])); ii++) {
            EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii], EV_PAT_SETUP);
#if 1
	    if (setup != NULL)
	        setup -> ClearPatterns();		// causes PatternTranslate to happen
#endif
        }
        mp_LoadTT();					// Load MP Translation Tables
	// Setup default event folder for Msync
        PhxEventFolderMgr::Instance()->CreateSysEvtFolder(-1);
        PhxEventFolderMgr::Instance()->RegisterSysEvtFolder(-1);
        SetUnitTestCheckAdvisory(true);
    }

    return true;
}

bool PresetupPattern()
{
    // if (UTLWFCompiler::SupportedTester()) {             // UTLWFCompiler is supported on FX1 only
    if (1) {

        CompilePatterns("MP_Rpti.una", "MP", "-subr");

	EVM_PinModes::InitializeEnum();
    }
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("MP_Rpti.una", PresetupPattern, SetupForTests);



