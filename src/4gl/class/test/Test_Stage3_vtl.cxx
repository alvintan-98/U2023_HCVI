//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: Test_Stage3_vtl.cxx
// Created: Jun 19, 2007
// Description:
//   The practice of ifdef'ing virtual functions declarations for EXEC_LIB only
//   became a problem when we wanted to start putting common source code into EV_COM.
//   Depending on what code went in there the compiler would decide to put the
//   virtual function table pointer in there too, but it would not be correct if
//   there were virtual functions ifdef'd for EXEC_LIB.  So we decided that the
//   functions should always be declared and only their bodies should be ifdef'd
//   When doing this conversion for the test object, most of these functions were in
//   Test_Stage3.cxx and because the bulk of that file was ifdef'd for
//   PHASE_EXEC_LIB, it was cleaner to move all of the virtual functions and their
//   non-virtual wrappers into a new file. So I made this one.
//

#include <Test.hxx>

#if PHASE_EXEC_LIB

#include <RunTimeData.hxx>
#include <Profiler/Region_Timer.hxx>
#include <UTLProgramSection.h>
#include <UTL_ModelInterface.h>
#include <PWTResolver.h>
#include "dev/UTLProgramSectionSupport.h"
#include "UTL_UTest.h"
#endif

using namespace std;



/* The following methods moved from FlowWalk.cxx */
/* ***************************************************************************** */
/* Process the pre-load action on the Test */

/* ********************************************************************** */

void EVO_Test::
SubmitPWTObjectsForFlowNode (EVO_FlowNode* flowNode)
{
    SetVPtr ();
    SubmitPWTObjectsForFlowNode__vtl (flowNode);
}

//
// Submit this test to the PWT Resolver
void EVO_Test::
SubmitPWTObjectsForFlowNode__vtl (EVO_FlowNode* flowNode)
{
#if defined(PHASE_EXEC_LIB)
    Region_Timer rt( "EVO_Test::SubmitPWTObjectsForFlowNode", __FILE__, __LINE__, this );

    EVO_PatSetup *setup = NULL;
    EVO_SyncReference *syncTable = NULL;
    vector<EVO_Mask *> masks;

    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++)
    {
        int num_setups = GetNumOfSetupObjects((evt_object_type)zz);
        for (int ii = 0; ii < num_setups; ii++)
        {
            BaseSymbol *symb = GetSetupObject((evt_object_type)zz, ii);
            ev_type type = symb ? symb->GetType() : EV_NOTHING;
            if (type == EV_PAT_SETUP)
                setup = static_cast<EVO_PatSetup *>(symb);
            else if (type == EV_SYNC_REFERENCE)
                syncTable = static_cast<EVO_SyncReference *>(symb);
        }
    }
    int num_masks = Mask.LargestDefined() + 1;
    for (int ii = 0; ii < num_masks; ii++)
    {
        EVO_Mask *mask = static_cast<EVO_Mask *>(Mask[ii].dref());
        if (mask)
            masks.push_back(mask);
    }

    if (setup)
        PWTResolver::Instance()->Submit(setup, masks, flowNode, syncTable);

#endif
}

/* ********************************************************************** */

void EVO_Test::
PatternResync (boolean section)
{
    SetVPtr ();
    PatternResync__vtl (section);
}

/* ********************************************************************** */

void EVO_Test::
PatternResync__vtl (boolean section)
{
#if !defined(PHASE_EXEC_LIB)
  //section;
#else
    Region_Timer rt( "EVO_Test::PatternResync", __FILE__, __LINE__, this );
    if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
    if (section == FALSE) {
	SetTestSegmentContext ();
    }
    else {
	EnableTestSegmentContext ();
    }
    }
    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
	int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
	for (int ii = 0; ii < num_setups; ii++) {
	    BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
	    if (symb != NULL) {
		switch (symb -> GetType ()) {
		    case EV_PAT_SETUP:
		        ((EVO_PatSetup *) symb) -> ResyncPatterns ();
			break;
		    default:
		        break;
		}
	    }
	}
    }
    if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
    if (section == FALSE) {
	ReleaseTestSegmentContext ();
    }
    }
#endif
}

/* ********************************************************************** */

void EVO_Test::
SetupTestSegmentConfig ()
{
    SetVPtr ();
    SetupTestSegmentConfig__vtl ();
}

/* ********************************************************************** */

void EVO_Test::
SetupTestSegmentConfig__vtl ()
{
#ifdef PHASE_EXEC_LIB
    if (IsTestStatusSet (EVT_SegmentOutofDate)) {
	UTLProgramSection TestProgSec (GetProgramSectionId ());
	if (TestProgSec.Valid () == false) {
	    TestProgSec.AllocId ();
        TestProgSec.AddAdditionalUsage ();
        TestProgSec.SetType (UTLProgramSection::PST_TestGroup);
	    SetProgramSectionId (TestProgSec.GetId ());
	} // if (TestProgSec.Valid () == false)
	TestProgSec.RemoveAllSubSection ();

	SetSectionDomainId (EVr_INVALID_SEGCXT_ID);	// Defaults to invalid section
	//boolean domain_found = FALSE;
	boolean contains_msd = FALSE;
	int domain_id = -1;
	int concurrent_test_hack = 0;
	if (EV_CURTP -> HasConcurrentTestUsage () == FALSE) {
	    concurrent_test_hack = EVr_ENABLE_ALL_SEGCXT_ID;
	}
	for (int zz = EVT_ON_ENTRY; zz == EVT_ON_ENTRY; zz++) {
	    int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
	    for (int ii = 0; ii < num_setups; ii++) {
		BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
		if (symb != NULL) {
		    switch (symb -> GetType ()) {
			case EV_MSD_OBJ: {
			    EVO_MSD *Msd = (EVO_MSD *) symb;
			    Msd -> SetupSegmentConfig ();	// Ensure that SetupSegmentConfig () happens on the Msd
			    //domain_found = TRUE;
			    domain_id = Msd -> GetMSDId ();
			    contains_msd = TRUE;
			}
			break;
			case EV_PAT_SETUP: {
			    EVO_PatSetup *PatSetup = (EVO_PatSetup *) symb;
			    PatSetup -> SetupSegmentConfig ();	// Ensure that SetupSegmentConfig () happens on the PatSetup
			    //domain_found = TRUE;
			    domain_id = PatSetup -> GetPatSetupId ();
			    // Add DigitalProgramSection as child of Test ProgramSectionId
			    UTLProgramSection DigitalProgSec (PatSetup -> GetProgramSectionId ());
			    TestProgSec.AddSubSection (DigitalProgSec);
			    if (PatSetup -> HasStatus (EV_PS_HardwareMultisite) == true) {
				concurrent_test_hack = 0;
			    }
			}
			break;
			default:
			    break;
		    }
		}
		if (domain_id != -1) {
		    break;	// out of for (int ii = 0; ...) loop
		}
	    }
	    if (domain_id != -1) {
		break;	// out of for (int zz = EVT_ON_ENTRY; ...) loop
	    }
	}
	int test_domain_id = -1;
	if (domain_id != -1) {
	    SetSectionDomainId (domain_id);
	    /* Setup the TestId to SectionId assignment */
	    ev_TestSectionInfo TestSection;
	    TestSection.AddSectionId (domain_id);
	    test_domain_id = EV_CURTP -> GetTestDomainSetId (TestSection, TRUE);
	    SetTestDomainId (test_domain_id | concurrent_test_hack);
	    if (contains_msd == TRUE) {
		// Update the TestAbortPattern expression to 0 (for MSD)
		SetTestAbortPattern (0);
	    }
	}
	TestProgSec.SetIParam ("TestDomainId", test_domain_id);	// Save the test_domain_id at IParam[0]
	ResetTestStatus (EVT_SegmentOutofDate);
	UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, TestProgSec.GetId ());
    }
#endif
}

/* ********************************************************************** */

void EVO_Test::
ExecuteBlock(ev_BlockExecInfo &exec_info, const ev_SiteInfo& active_sites, ev_multi_int32 &cumulative_test_column_result)
{
    SetVPtr ();
    ExecuteBlock__vtl (exec_info, active_sites, cumulative_test_column_result);    
}

/* ********************************************************************** */

void EVO_Test::
ExecuteBlock__vtl(ev_BlockExecInfo&, const ev_SiteInfo&, ev_multi_int32&)
{
}

/* ********************************************************************** */
// diana, 3/2012, This function did not need to be virtual -- it was the exact same
// code for each of the different test types except concurrent test which can have
// its own non-virtual version since it is not called abstractly in that context.
// Even though it is not virtual anymore, I am going to go ahead and leave it in this 
// file.
void EVO_Test::
UpdateResult(const ev_SiteInfo& active_sites, const ev_multi_int32 &cumulative_test_column_result) 
{
#if !defined(PHASE_EXEC_LIB)
  //active_sites; cumulative_test_column_result;
#else
  // Now update the test result (either from Global Result Expression or from
  // Cumulative Test Column Result). 
  Expr *test_result = GetResultPtr ();
  Expr* globResult = GetGlobalResultExpr ();

  if (GetEntryPoint() == evm_BaseTestMethod::EXECUTE && 
      tr_sp -> reset_flag == EVs_RUN_MODE) {
    if (globResult != NULL) {
      // Set the overall test result from the global result expression
      test_result -> Jam ((*globResult), active_sites);
    }
    else if (test_result != NULL) {
      // otherwise set the overall test result from the cumulative block results
      test_result -> Jam (cumulative_test_column_result, active_sites);
    }
  }
#endif
}

/* ********************************************************************** */

void EVO_Test::
InitResults()
{
    SetVPtr ();
    InitResults__vtl ();    
}

/* ********************************************************************** */

void EVO_Test::
InitResults__vtl()
{
}
