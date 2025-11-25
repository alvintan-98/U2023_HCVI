////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Panopulos (jpanopul)
// Module:      Breakpoint.cpp
// Created:     Tuesday June 30, 2009
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/30/09       Initial implementation, jpanopul_UTL_125949
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <unit_test/LtxSutMacros.h>
#include <UTL_Breakpoint.h>
#include <object_load.hxx>
#include <TestProg.hxx>
#include "include/Breakpoint.h"

const char utl_breakpoint_name[4][10] = {"Break1", "Break2", "Break3", "Break4"};
const int num_utl_breakpoint_name = 4;
const char utl_breakpoint_insert[5][10] = {"Break1", "Break2","newBreak", "Break3", "Break4"};
const char utl_breakpoint_change[4][10] = {"Break1", "Break2", "Break13", "Break4"};
TEST(BreakpointTesting)
{
    int ii = 0;
    UTL_Breakpoint *bptr = new(BASE_SHMINFO) UTL_Breakpoint("bpcontainer");
    CHECK (bptr != NULL);
    if (bptr == NULL) return;

    for (ii = 0; ii < num_utl_breakpoint_name; ii++) {
	bptr->AddBreakpoint(utl_breakpoint_name[ii]);
    }
    CHECK_EQUAL (num_utl_breakpoint_name, bptr->NumBPNames());
    for (ii = 0; ii < num_utl_breakpoint_name; ii++) {
	CHECK_EQUAL (utl_breakpoint_name[ii], bptr->GetBPName(ii));
    }
    bptr->InsertBreakpoint("newBreak", 2);
    CHECK_EQUAL (num_utl_breakpoint_name+1, bptr->NumBPNames());
    for (ii = 0; ii < num_utl_breakpoint_name + 1; ii++) {
	CHECK_EQUAL (utl_breakpoint_insert[ii], bptr->GetBPName(ii));
    }

    bptr->DeleteBreakpoint(2);
    CHECK_EQUAL (num_utl_breakpoint_name, bptr->NumBPNames());
    for (ii = 0; ii < num_utl_breakpoint_name; ii++) {
    	CHECK_EQUAL (utl_breakpoint_name[ii], bptr->GetBPName(ii));
    }

    bptr->SetBPName("Break13", 2);
    CHECK_EQUAL (num_utl_breakpoint_name, bptr->NumBPNames());
    for (ii = 0; ii < num_utl_breakpoint_name; ii++) {
    	CHECK_EQUAL (utl_breakpoint_change[ii], bptr->GetBPName(ii));
    }
    

   CHECK( true );
}

TEST(BreakpointtAsciiTest)
{
    int ii = 0;
    UTL_Breakpoint *bptr = new(BASE_SHMINFO) UTL_Breakpoint("bpcontainerascii");
    CHECK (bptr != NULL);
    if (bptr == NULL) return; 

    for (ii = 0; ii < num_utl_breakpoint_name; ii++) {
	bptr->AddBreakpoint(utl_breakpoint_name[ii]);
    }

    FILE *BPOutput = fopen("BreakpointTest.uno", "w");
    CHECK(BPOutput != NULL);
    if (BPOutput == NULL) return;

    ObjectProcess::StandAloneSaving("BreakpointTest.uno", bptr, true);


    bptr->Rename("bpcontainerRenamed");
    CHECK_EQUAL("bpcontainerRenamed", bptr->GetName());

    bool loadStatus = UTLoadEvoFile("BreakpointTest.uno");
    bptr = (UTL_Breakpoint *)TR_FindSymbol("bpcontainerascii", EV_BREAKPOINT);
    CHECK(bptr != NULL);

    if (bptr == NULL) return;

    CHECK_EQUAL("bpcontainerascii", bptr->GetName());
    CHECK_EQUAL (num_utl_breakpoint_name, bptr->NumBPNames());
    for (ii = 0; ii < num_utl_breakpoint_name; ii++) {
	CHECK_EQUAL (utl_breakpoint_name[ii], bptr->GetBPName(ii));
    }

}


TEST(BreakpointExecuteTesting)
{
    int ii = 0;
    UTL_Breakpoint *bptr = new(BASE_SHMINFO) UTL_Breakpoint("bpcontainerExecute");
    CHECK (bptr != NULL);
    if (bptr == NULL) return;

    for (ii = 0; ii < num_utl_breakpoint_name; ii++) {
	bptr->AddBreakpoint(utl_breakpoint_name[ii]);
    }

    // Send the breakpoints to BreakpointCore to make them active
    bptr->Execute();

    // verify BreakpointCore has the names.
    UTL_BreakpointCore *bcore = EV_CURTP->GetBreakpointCore();
    CHECK (bcore != NULL);
    if (bcore == NULL) return;

    // BreakpointCore has the OnFail breakpoint inserted by default in slot 0.
    int num_names = bcore->GetNumNames();
    CHECK_EQUAL (num_utl_breakpoint_name+1, num_names);  // Add OnFail
    CHECK_EQUAL ("OnFail", bcore->GetIdName(0)); // check ONFail in slot 0.
    for (int ii=1; ii<num_names; ii++) {
	CHECK_EQUAL (utl_breakpoint_name[ii-1],bcore->GetIdName(ii));
    }
}

SIMPLE_RUN_ALL()

//==============================================================================
