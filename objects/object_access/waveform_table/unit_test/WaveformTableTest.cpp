////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTXC Corporation  2008-2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  WaveformTableTest.cpp
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <RunTimeData.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>


struct UT_WFC_INFO
{
      int subrows;
      int id;
      const char* alias;
      const char* tag;
      const char* pinml;
};

UT_WFC_INFO WaveformTable_1[] =
{
   { 
       8, 
       0, 
       "01L-", 
       "WSR1", 
       "PinML[8] = P008,P009,P010,P011,P012,P013,P014,P015", 
   },
   { 
       8, 
       1, 
       "01LH", 
       "WSR2", 
       "PinML[8] = P000,P001,P002,P003,P004,P005,P006,P007", 
   },
   { 
       16, 
       3, 
       "HMV", 
       "WSR3", 
       "PinML[16] = P016..P031", 
   }
};

UT_WFC_INFO WaveformTable_2[] =
{
};

UT_WFC_INFO Format_TS1[] =
{
   { 
       32, 
       35, 
       "01LHMVX", 
       "Row1", 
       "PinML[32] = P000..P031", 
   }
};

UT_WFC_INFO Event_TS1[] =
{
   { 
       32, 
       68, 
       "01LHMVX", 
       "Row1", 
       "PinML[32] = P000..P031", 
   }
};

UT_WFC_INFO WaveformTable_3[] =
{
   { 
       16, 
       101, 
       "01LH", 
       "Row1", 
       "PinML[16] = P016..P031", 
   },
   { 
       8, 
       102, 
       "01LH", 
       "Row2", 
       "PinML[8] = P008,P009,P010,P011,P012,P013,P014,P015", 
   }
};

UT_WFC_INFO WaveformTable_4[] =
{
   { 
       16, 
       127, 
       "01LH", 
       "Row1", 
       "AllBids: PinML[16] = P016..P031", 
   }
};

UT_WFC_INFO WaveformTable_5[] =
{
   { 
       8, 
       144, 
       "01LH", 
       "Row2", 
       "PinML[8] = P008,P009,P010,P011,P012,P013,P014,P015", 
   }
};


struct UT_WFT_INFO
{
      const char* name;
      FloatM      T0_Period;
      FloatM      T0_Freq;
      FloatM      C0_Period;
      FloatM      C0_Freq;
      int         num_rows;
      int         id;
      UT_WFC_INFO* row;
};

UT_WFT_INFO wft_info[] =
{
   { "WaveformTable_1",  50e-9, 20e6, 25e-9, 40e6, 3, 1, WaveformTable_1 },
   { "WaveformTable_2",  40e-9, 25e6, 25e-9, 40e6, 0, 2, WaveformTable_2 },
   { "Format_TS1",      100e-9, 10e6,  1e-3,  1e3, 1, 3, Format_TS1 },
   { "Event_TS1",       100e-9, 10e6,   0.0,  0.0, 1, 4, Event_TS1 },
   { "WaveformTable_3", 100e-9, 10e6,  1e-3,  1e3, 2, 5, WaveformTable_3 },
   { "WaveformTable_4", 100e-9, 10e6,  1e-3,  1e3, 1, 6, WaveformTable_4 },
   { "WaveformTable_5", 100e-9, 10e6,  1e-3,  1e3, 1, 7, WaveformTable_5 },
};

// TESTINT IMPLEMENTATION ******************************************************
TEST(WaveformTable)
{
   int numWft = 7;
   //for( int ii = 0; ii < numWft; ++ii )
   int ii = 5;
   {
      WaveformTable wft = WaveformTable::Find( wft_info[ii].name );
      CHECK( wft.Valid() );      
      CHECK_EQUAL( wft_info[ii].id, wft.GetIdentifier() );
      
      CHECK_CLOSE( wft_info[ii].T0_Period, wft.GetT0PeriodValue(), 1e-12 );
      CHECK_CLOSE( wft_info[ii].T0_Freq, wft.GetT0FrequencyValue(), 1e-12 );
      if(wft_info[ii].C0_Period != 0.0)
      {
        CHECK_CLOSE( wft_info[ii].C0_Period, wft.GetClockPeriodValue(0), 1e-12 );
        CHECK_CLOSE( wft_info[ii].C0_Freq, wft.GetClockFrequencyValue(0), 1e-12 );
      }

      CHECK_EQUAL( wft_info[ii].num_rows, wft.GetNumberOfRows() );

      for( int jj = 0; jj < wft_info[ii].num_rows; ++jj )
      {
         CHECK_EQUAL( wft_info[ii].row[jj].subrows, wft.GetNumberOfSubRows(jj));

         WaveformRowInfo wfcis = wft.GetRowInfo( jj );
         CHECK_EQUAL( wft_info[ii].row[jj].id, wfcis.Identifier);
         CHECK_EQUAL( wft_info[ii].row[jj].alias, (const char*)wfcis.Alias.GetText() );
         CHECK_EQUAL( wft_info[ii].row[jj].tag, (const char*)wfcis.Tag.GetText() );
         CHECK_EQUAL( wft_info[ii].row[jj].pinml, (const char*)wfcis.Pins.GetText() );

         // Drive and timing are tested in separate test 'GetEventExprsFormatBased' and 'GetEventExprsEventBased'
      }
   }
}

TEST(GetEventExprsFormatBased)
{
    WaveformTable wft = WaveformTable::Find( "WaveformTable_4" );
    CHECK( wft.Valid() );      
    if (!wft.Valid()) return;
    

    int main = 0;
    WaveformRowInfo wfcis = wft.GetRowInfo( main );

    CHECK_EQUAL(3,                     wfcis.DriveEvents.GetSize());
    CHECK_EQUAL(3,                     wfcis.DriveTiming.GetSize());
    CHECK_EQUAL(EDGE_DRIVE_PREVIOUS,   wfcis.DriveEvents[1]); // entry
    CHECK_CLOSE(0,                     wfcis.DriveTiming[1], 1e-12);
    CHECK_EQUAL(EDGE_DRIVE_DATA,       wfcis.DriveEvents[2]);
    CHECK_CLOSE(10e-9,                 wfcis.DriveTiming[2], 1e-12);

    CHECK_EQUAL(3,                     wfcis.CompareEvents.GetSize());
    CHECK_EQUAL(3,                     wfcis.CompareTiming.GetSize());
    CHECK_EQUAL(EDGE_DRIVE_OFF,        wfcis.CompareEvents[1]); // entry
    CHECK_CLOSE(0,                     wfcis.CompareTiming[1], 1e-12);
    CHECK_EQUAL(EDGE_STROBE_DATA,      wfcis.CompareEvents[2]);
    CHECK_CLOSE(50e-9,                 wfcis.CompareTiming[2], 1e-12);
    
    
    int sub = 0; // P016
    wfcis = wft.GetRowInfo( main, sub );

    CHECK_EQUAL(3,                     wfcis.DriveEvents.GetSize());
    CHECK_EQUAL(3,                     wfcis.DriveTiming.GetSize());
    CHECK_EQUAL(EDGE_DRIVE_PREVIOUS,   wfcis.DriveEvents[1]); // entry
    CHECK_CLOSE(0,                     wfcis.DriveTiming[1], 1e-12);
    CHECK_EQUAL(EDGE_DRIVE_DATA,       wfcis.DriveEvents[2]);
    CHECK_CLOSE(10e-9,                 wfcis.DriveTiming[2], 1e-12);

    CHECK_EQUAL(3,                     wfcis.CompareEvents.GetSize());
    CHECK_EQUAL(3,                     wfcis.CompareTiming.GetSize());
    CHECK_EQUAL(EDGE_DRIVE_OFF,        wfcis.CompareEvents[1]); // entry
    CHECK_CLOSE(10e-9,                 wfcis.CompareTiming[1], 1e-12);
    CHECK_EQUAL(EDGE_STROBE_HIGH,      wfcis.CompareEvents[2]);
    CHECK_CLOSE(25e-9,                 wfcis.CompareTiming[2], 1e-12);
    

    sub = 1; // P017
    wfcis = wft.GetRowInfo( main, sub );

    CHECK_EQUAL(3,                     wfcis.DriveEvents.GetSize());
    CHECK_EQUAL(3,                     wfcis.DriveTiming.GetSize());
    CHECK_EQUAL(EDGE_DRIVE_PREVIOUS,   wfcis.DriveEvents[1]); // entry
    CHECK_CLOSE(0,                     wfcis.DriveTiming[1], 1e-12);
    CHECK_EQUAL(EDGE_DRIVE_DATA,       wfcis.DriveEvents[2]);
    CHECK_CLOSE(10e-9,                 wfcis.DriveTiming[2], 1e-12);

    CHECK_EQUAL(3,                     wfcis.CompareEvents.GetSize());
    CHECK_EQUAL(3,                     wfcis.CompareTiming.GetSize());
    CHECK_EQUAL(EDGE_DRIVE_OFF,        wfcis.CompareEvents[1]); // entry
    CHECK_CLOSE(0,                     wfcis.CompareTiming[1], 1e-12);
    CHECK_EQUAL(EDGE_STROBE_DATA,      wfcis.CompareEvents[2]);
    CHECK_CLOSE(50e-9,                 wfcis.CompareTiming[2], 1e-12);
}

TEST(GetEventExprsEventBased)
{
    WaveformTable wft = WaveformTable::Find( "Event_TS1" );
    CHECK( wft.Valid() );      
    if (!wft.Valid()) return;
    

    int main = 0;
    WaveformRowInfo wfcis = wft.GetRowInfo( main );

    CHECK_EQUAL(3,                     wfcis.DriveEvents.GetSize());
    CHECK_EQUAL(3,                     wfcis.DriveTiming.GetSize());
    CHECK_EQUAL(EDGE_DRIVE_PREVIOUS,   wfcis.DriveEvents[1]); // entry
    CHECK_CLOSE(0,                     wfcis.DriveTiming[1], 1e-12);
    CHECK_EQUAL(EDGE_DRIVE_DATA,       wfcis.DriveEvents[2]);
    CHECK_CLOSE(10e-9,                 wfcis.DriveTiming[2], 1e-12);

    CHECK_EQUAL(3,                     wfcis.CompareEvents.GetSize());
    CHECK_EQUAL(3,                     wfcis.CompareTiming.GetSize());
    CHECK_EQUAL(EDGE_DRIVE_OFF,        wfcis.CompareEvents[1]); // entry
    CHECK_CLOSE(0,                     wfcis.CompareTiming[1], 1e-12);
    CHECK_EQUAL(EDGE_STROBE_DATA,      wfcis.CompareEvents[2]);
    CHECK_CLOSE(50e-9,                 wfcis.CompareTiming[2], 1e-12);
    
    
    int sub = 16; // P016
    wfcis = wft.GetRowInfo( main, sub );

    CHECK_EQUAL(3,                     wfcis.DriveEvents.GetSize());
    CHECK_EQUAL(3,                     wfcis.DriveTiming.GetSize());
    CHECK_EQUAL(EDGE_DRIVE_PREVIOUS,   wfcis.DriveEvents[1]); // entry
    CHECK_CLOSE(0,                     wfcis.DriveTiming[1], 1e-12);
    CHECK_EQUAL(EDGE_DRIVE_DATA,       wfcis.DriveEvents[2]);
    CHECK_CLOSE(10e-9,                 wfcis.DriveTiming[2], 1e-12);

    CHECK_EQUAL(2,                     wfcis.CompareEvents.GetSize());
    CHECK_EQUAL(2,                     wfcis.CompareTiming.GetSize());
    CHECK_EQUAL(EDGE_STROBE_DATA,      wfcis.CompareEvents[1]); // entry
    CHECK_CLOSE(60e-9,                 wfcis.CompareTiming[1], 1e-12);
}

// *****************************************************************************
bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    return true;
}

bool PresetupPattern()
{
	CompilePatterns("tc.una", "D96");
	return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc.una", PresetupPattern, SetupForTests);

//==============================================================================
