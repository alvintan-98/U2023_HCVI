////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Peter Reiter
// Module:  EV_ClockingTest.cpp
// Created: May 21, 2012
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h

#include <unit_test/LtxSutMacros.h>
#include <PatSetup.hxx>
#include <utl_PinML.h>
using namespace std;
using namespace Clocking;

const string psetup2 = "MPSA";
TEST (EV_Clocking)
{

}

//
// Test for the "zipper rows" APIs in the TimeSetData class
TEST(zipper)
{
    string myWftname = "MyWFTName";
    EV_Cpgid MyCpgid(0x1234);
    //
    // PAR UDIG TBD - EVO_TimeSet will be replaced by the new waveform table when it is availble
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup2.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;

    CHECK_EQUAL (psetup_obj -> HasAnyPrimaryPeriodDefined(), false);
    CHECK_EQUAL (psetup_obj -> GetClockPrimaryPeriod (Clocking::T0, 0), false);
    psetup_obj -> SetClockPrimaryPeriod (Clocking::T0, 0, true);
    CHECK_EQUAL (psetup_obj -> GetClockPrimaryPeriod (Clocking::T0, 0), true);
    CHECK_EQUAL (psetup_obj -> HasAnyPrimaryPeriodDefined(), true);
    CHECK_EQUAL (psetup_obj -> GetAutoComputeBasePeriod (), false); // setting primary period true makes this false
    psetup_obj -> SetAutoComputeBasePeriod (false);
    CHECK_EQUAL (psetup_obj -> GetAutoComputeBasePeriod (), false);
    CHECK_EQUAL (psetup_obj -> GetClockingDisplayMode (), true);
    CHECK_EQUAL (psetup_obj -> GetNumWaveformRefs (), 3);
    CHECK_EQUAL (psetup_obj -> GetWaveformRef (0), "TS01");
    CHECK_EQUAL (psetup_obj -> GetWaveformRef (1), "TS01_Scan");
    CHECK_EQUAL (psetup_obj -> GetWaveformRef (2), "TS01_Scan2");
    psetup_obj->SetClockingDisplayMode (true);
    CHECK_EQUAL (psetup_obj -> GetClockingDisplayMode (), true);

    int wf_index = 0; // should be WaveformRef TS01
    const char *first_waveset = "VLSI_TS01";
    const char *second_waveset = "VLSI_SCAN_TS01";
    const char *third_waveset = "VLSI_TS01_Extra";
    CHECK_EQUAL (psetup_obj -> GetNumWaveformTables (wf_index), 1);      // UNA file put 1 waveform table in there
    CHECK_EQUAL (psetup_obj -> GetWaveformTable (wf_index, 0), first_waveset);  // check table is TS01
    psetup_obj -> InsertWaveformTable (wf_index, 0);                     // insert a blank row at 0
    CHECK_EQUAL (psetup_obj -> GetNumWaveformTables (wf_index), 2);      // num rows is now 2
    CHECK (psetup_obj -> GetWaveformTable (wf_index, 0) == NULL);        // first row is now NULL
    CHECK_EQUAL (psetup_obj -> GetWaveformTable (wf_index, 1), first_waveset);  // second row is TS01
    CHECK_EQUAL (psetup_obj -> SetWaveformTable (wf_index, 0, second_waveset), true); // set the first row to TSet_SBC
    CHECK_EQUAL (psetup_obj -> GetWaveformTable (wf_index, 0), second_waveset); // first row is now TSet_SBC
    CHECK_EQUAL (psetup_obj -> RemoveWaveformTable (wf_index, 0, true), true);  // remove first row
    CHECK_EQUAL (psetup_obj -> GetNumWaveformTables (wf_index), 1);      // num rows is back to 1
    CHECK_EQUAL (psetup_obj -> GetWaveformTable (wf_index, 0), first_waveset);  // first waveform table is again TS01
    psetup_obj -> InsertWaveformTable (wf_index, 0);                     // insert a blank row at 0
    CHECK_EQUAL (psetup_obj -> SetWaveformTable (wf_index, 0, third_waveset), true); // set the first row to VLSI_TS01_Extra
    int extraPgid = utl_PinMCast(UTL::PinM("Extra")).GetPgid();
    CHECK_EQUAL (psetup_obj -> GetWaveformTableByPin (wf_index, extraPgid), third_waveset);
    CHECK_EQUAL (psetup_obj -> GetWaveformRefCellString (wf_index, Clocking::C1, EV_TS_USER, ev_ShowExpr), "tper*2");

    int new_wf_index = 3;
    psetup_obj -> SetWaveformRef (new_wf_index, "NewWFTRef"); // create a brand new row
    CHECK_EQUAL (psetup_obj -> GetNumWaveformTables (new_wf_index), 0);      // No waveform tables yet
    CHECK_EQUAL (psetup_obj -> SetWaveformTable (new_wf_index, 0, second_waveset), true); // set the first row to TSet_SBC
    CHECK_EQUAL (psetup_obj -> GetWaveformTable (new_wf_index, 0), second_waveset); // first row is now TSet_SBC
    CHECK_EQUAL (psetup_obj -> GetNumWaveformTables (new_wf_index), 1);      // Now there is 1 waveform table
    psetup_obj -> InsertWaveformTable (new_wf_index, 0);                     // insert a blank row at 0
    CHECK_EQUAL (psetup_obj -> SetWaveformTable (new_wf_index, 0, first_waveset), true); // set the first row to TSet_SBC
    CHECK_EQUAL (psetup_obj -> GetWaveformTable (new_wf_index, 0), first_waveset); // first row is now TSet_SBC
    CHECK_EQUAL (psetup_obj -> GetWaveformTable (new_wf_index, 1), second_waveset); // first row is now TSet_SBC
    CHECK_EQUAL (psetup_obj -> GetNumWaveformTables (new_wf_index), 2);      // Now there are 2 waveform tables
    
#if 0
   //-------------------------------------------------------------------------------------------------------------------
    // Clocking Workspace
    void SetClockingDisplayMode (bool val); // et/reset the Period/Freqeuncy display selection (Frequency = false, Period = true)
    bool GetClockingDisplayMode () const; // returns the current display setting of Frequency (false) or Period (true).
    // Timesets
    int GetNumWaveformRefs () const; // returns the number of WaveformRefs in the Clocking object
    bool SetWaveformRef (int wf_index, const char *wf_name); // set WaveformRef object with name 'wf_name' at 'wf_index' location.
    const char *GetWaveformRef (int wf_index); // get WaveformRef name 'wf_index' location.
    bool InsertWaveformRef (int wf_index); // insert a place holder for adding WaveformRef object at 'wf_index'.
    bool RemoveWaveformRef (int wf_index, bool doSqueeze = TRUE); // delete the WaveformRef row at the 'wf_index'.
    const char *GetWaveformRefCellString (int wf_index, Clocking::Clock clock, EV_TS_DisplayFields field, ev_ExprDisplayMode mode) const; // return the period expr
    bool SetWaveformRefClockUserString (int wf_index, Clocking::Clock clock, const char *user_value); // set the User Value with 'user_value' for WaveformRef object at 'wf_index'.

    int GetNumWaveformTables (int wf_index) const; // return the number of waveform tables on row wf_index
    bool SetWaveformTable (int wf_index, int table_index, const char *wf_table_name); // set the waveform table at index table_index, on row wf_index
    void InsertWaveformTable (int wf_index, int table_index); // insert a place holder for a waveform table at table_index on row wf_index
    bool RemoveWaveformTable (int wf_index, int table_index, bool doSqueeze = TRUE); // remove the waveform table at table_index on row wf_index
    const char *GetWaveformTable (int wf_index, int table_index) const;
    // Sync Timesets
    int GetNumSyncTimeSets () const; // returns the number of SyncTimeSets
    bool SetSyncTimeSet (int sync_ts_index, const char *sync_ts_name); // set SyncTimeSet object with name 'sync_ts_name'
    const char *GetSyncTimeSetName(int sync_ts_index) const;
    bool InsertSyncTimeSet (int sync_ts_index); // insert a place holder for adding SyncTimeSet object
    bool RemoveSyncTimeSet (int sync_ts_index, bool doSqueeze = TRUE); // delete the SyncTimeSet row
    const char *GetSyncTimeSetCellString (int sync_ts_index, EV_TS_DisplayFields field, ev_ExprDisplayMode mode) const; 
    bool SetSyncTimeSetA0UserString (int sync_ts_index, const char *user_value); // set the A0 User Value
    void SetA0PrimaryPeriod (int sync_ts_index, bool PP); // Set/Get the A0 PrimaryPeriod selection
    bool GetA0PrimaryPeriod (int sync_ts_index) const;
    // Instrument Rows
    int GetNumInstrumentRows () const; // returns the number of Instrument Rows
    bool InsertInstrumentRow (int row_index); // inserts a new row
    bool RemoveInstrumentRow (int row_index, bool doSqueeze = TRUE); // emoves an Instrument row from the container object
    bool SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, const char *string); // set the various fields using a string interface
    bool SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, bool value); // set field which support a boolean interface
    const char *GetInstrumentRowCell (int row_index, EV_IR_DataFields cell) const; // obtain the cell value using s string interface.
    bool GetInstrumentRowCellBool (int row_index, EV_IR_DataFields cell) const; // obtain the cell value which support a boolean interface

#endif
}

// *****************************************************************************
bool SetupForTests()
{
    return true;
}

bool PresetupPattern()
{
  CompilePatterns("tc.una", "D96");
  
  return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc.una", PresetupPattern, SetupForTests);

