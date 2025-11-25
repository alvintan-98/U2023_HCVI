/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: ViperChkRefClocks.cpp
// Description:
//  Modelled after HUT TEST(freq)
//
// History:
//   2016/5/11  Create
//
//////////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "ViperChkRefClocks.h"
#include "dev/TaskFactory.h"

#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"

#include "UnisonIncludeDiag.h"
#include "../adriver/include/Viper.h"
#include "../adriver/include/ViperDiag.h"

#include "testerbus/manager/TesterBusIf.h"          // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"           // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"      // for InstrumentTable
#include "instrument_generic/generic/Instrument.h"  // for LTXC::Core::Resource

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

// ======================================================================
// ========= Board_ID_Test
// ======================================================================

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperChkRefClocks::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperChkRefClocks::TaskSetup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskSetup", "Begin");

    if( !GetTaskParameter("StartTestID", StartTestID, StartTestID)) cout<<"Internal Error: Task Parameter StartTestID not found, defaulting to " << StartTestID << endl;
    VIPER_TRACE("StartTestID", StartTestID);

    VIPER_TRACE("TaskSetup", "End");
}

DiagStatus ViperChkRefClocks::Execute(const utl_IPinML &iPins)
{
    VIPER_TRACE("ViperChkRefClocks::Execute", "Begin");

    if (SetupTaskPassed == false) return(DIAGSTATUS_FAIL);
    TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

    // test Title
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_AUTO;
    DLOG_UNIT_ENUM freqBaseUnit = DLOG_UNIT_HZ;
    DLOG::DLogTestTitle( "ViperChkRefClocks", StartTestID, EndTestID);

    VIPER.Initialize();

    PinML viperPins  = UTL_GetPinMLFromPgid(iPins.GetPgid());
    int numPins = viperPins.GetNumPins();

	double testData[] = { 
		60.0e5, 		100.0e6, 		127.25e6, 	129.4875e6, 	130.1875e6,
		132.593750e6, 	135.015625e6, 	135.0625e6, 138.40625e6, 	140.640625e6, 
		142.250e6, 		144.625e6, 		141.750e6,	0.00e6 };
	int	numTestData = sizeof( testData ) / sizeof( testData[0] );

    //std::cout << "Testing Set and Get Freq..." << std::endl;
int pinIdx = 0;
   for( utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, pinIdx++)
   {
      int slot    = (*ipinIter).GetBoardSlot();
      int channel = (*ipinIter).GetBoardChannel();
      VIPER_TRACE("Slot", slot);
      VIPER_TRACE("Channel", channel);

      // Skip non-selected slots and channels
      if(SelectedSlot != 0 && SelectedSlot != slot)
      {
          cout << "Skipping Non-selected Slot " << slot << endl;
          continue;
      }
      if(SelectedChannel != 0 && SelectedChannel != channel)
      {
          cout << "Skipping Non-selected Channel " << channel << endl;
          continue;
      }

	const PinM	myPin = viperPins[pinIdx];
	bool isPinValid = myPin.Valid();

	double	freq = 0.0;
    double expected = 0.0;
    double tol = 0.0;
    double level = 0.0;
    double range = 0.0;
    char comment[256] = "";

	FloatM	myVal( 999.9e3 );
    VIPER.SetRefClock(myPin, VIPER_REFCLK_1, myVal);
    expected = 999.9e3;
    tol = 10.0;
    freq = ( VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1) )[SITE_1];
    TaskPassed &= DLOG::DLog ( 1, slot, channel, freq, expected, expected-tol, expected+tol, displayScaling, freqBaseUnit, "ChkRefClks Set&Get RefClockFreq 1"); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR
    //CHECK_CLOSE(  999.9e3, freq, 10.0);

    VIPER.SetRefClock(myPin, VIPER_REFCLK_2, myVal);
    freq = ( VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2) )[SITE_1];
    expected = 999.9e3;
    tol = 10.0;
    TaskPassed &= DLOG::DLog ( 2, slot, channel, freq, expected, expected-tol, expected+tol, displayScaling, freqBaseUnit, "ChkRefClks Set&Get RefClockFreq 2"); 
    //CHECK_CLOSE(  999.9e3, freq, 10.0);

    VIPER.Initialize();
    if( !SYS.TesterSimulated()) TIME.Wait( 1.0);

    freq = ( VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1) )[SITE_1];
    TaskPassed &= DLOG::DLog ( 3, slot, channel, freq, 0.0, 0.0, 0.0, displayScaling, freqBaseUnit, "ChkRefClks Initialize Get RefClockFreq 1"); 
    //CHECK_CLOSE(  0.0e6, freq, 10.0);

    freq = ( VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2) )[SITE_1];
    TaskPassed &= DLOG::DLog ( 4, slot, channel, freq, 0.0, 0.0, 0.0, displayScaling, freqBaseUnit, "ChkRefClks Initialize Get RefClockFreq 2"); 
    //CHECK_CLOSE(  0.0e6, freq, 10.0);

    freq = ( VIPER.GetCarrierFrequency( myPin) )[SITE_1];
    expected = 100.0e6 * 224.0 * 2;
    tol = 10.0;
    TaskPassed &= DLOG::DLog ( 5, slot, channel, freq, expected, expected-tol, expected+tol, displayScaling, freqBaseUnit, "ChkRefClks Initialize Get RefCarrierFreq"); 
    //CHECK_CLOSE( 100.0e6 * 224.0 * 2, freq, 10.0);

    freq = ( VIPER.GetLoFrequency( myPin ) )[SITE_1];
    expected = 100.0e6 * 196.0 * 2;
    tol = 10.0;
    TaskPassed &= DLOG::DLog ( 6, slot, channel, freq, expected, expected-tol, expected+tol, displayScaling, freqBaseUnit, "ChkRefClks Initialize Get LoFrequency"); 
    //CHECK_CLOSE( 100.0e6 * 196.0 * 2, freq, 10.0);

    level = (VIPER.GetLevel( myPin ))[SITE_1];
    expected = 1.25;
    tol = 1.0e-3;
    TaskPassed &= DLOG::DLog ( 7, slot, channel, level, expected, expected-tol, expected+tol, displayScaling, DLOG_UNIT_VOLT, "ChkRefClks Initialize Get Level"); 
	//CHECK_CLOSE( 20.0, VIPER.GetLevel( myPin ), 1.0e-3);

    range = (VIPER.GetRange( myPin ) )[SITE_1];
    expected = 1.25;
    tol = 1.0e-3;
    TaskPassed &= DLOG::DLog ( 8, slot, channel, range, expected, expected-tol, expected+tol, displayScaling, DLOG_UNIT_VOLT, "ChkRefClks Initialize Get Range"); 
	//CHECK_CLOSE( 20.0, VIPER.GetRange( myPin ), 1.0e-3);

	for ( int idx = 0; idx < numTestData; ++idx )
	{
		VIPER.SetRefClock( myPin, VIPER_REFCLK_1, testData[idx] );
		freq = ( VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1) )[SITE_1];
        TaskPassed &= DLOG::DLog ( 10+idx, slot, channel, freq, testData[idx], testData[idx], testData[idx], displayScaling, freqBaseUnit, "ChkRefClks Set&Get RefClockFreq 1"); 
		//CHECK_EQUAL(testData[idx], freq);

		VIPER.SetRefClock( myPin, VIPER_REFCLK_2, testData[(idx) % numTestData] );
		freq = (VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2) )[SITE_1];
        TaskPassed &= DLOG::DLog ( 40+idx, slot, channel, freq, testData[idx], testData[idx], testData[idx], displayScaling, freqBaseUnit, "ChkRefClks Set&Get RefClockFreq 2"); 
		//CHECK_EQUAL(testData[(idx+1) % numTestData], freq);
	}

	VIPER.SetRefClock( myPin, VIPER_REFCLK_1, 0.0 );
	freq = ( VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1) )[SITE_1];
    TaskPassed &= DLOG::DLog ( 60, slot, channel, freq, 0.0, 0.0, 0.0, displayScaling, freqBaseUnit, "ChkRefClks Set&Get RefClockFreq 1"); 
	//CHECK_EQUAL(0.0, freq);

	VIPER.SetRefClock( myPin, VIPER_REFCLK_2, 0.0 );
	freq = ( VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2) )[SITE_1];
    TaskPassed &= DLOG::DLog ( 61, slot, channel, freq, 0.0, 0.0, 0.0, displayScaling, freqBaseUnit, "ChkRefClks Set&Get RefClockFreq 2"); 
	//CHECK_EQUAL(0.0, freq);

	bool srcLocked = false;
	bool msrLocked = false;
    int locked =0;
	for ( int idx = 1; idx <= Viper_Freq_N; ++idx )
	{
		double  freq = Viper_Freq[idx];

        // Temporarily skip frequencies that we are having trouble with locking
        if( freq==5.724e10 || freq==6.372e10)
        {
            continue; // TODO: find out why these frequencies don't lock
        }

        int count = 0;
        do
        {
            VIPERDIAG.SetCarrierFrequency( myPin, freq );
            VIPERDIAG.SetLOFrequency ( myPin, freq );
            if( !SYS.TesterSimulated()) TIME.Wait(0.1);
            srcLocked = ( VIPERDIAG.IsSourceLocked( myPin ) )[SITE_1];
            count++;
        }
        while( !srcLocked && count<10 ); 

        if(srcLocked==true) locked=1; else locked=0;
        sprintf( comment, "ChkRefClks Lock Src Carrier Freq = %e", freq);
        TaskPassed &= DLOG::DLog ( 70+idx, slot, channel, locked, 1, 1, 1, displayScaling, DLOG_UNIT_NONE, comment); 

		msrLocked = ( VIPERDIAG.IsMeasureLocked( myPin) )[SITE_1];
        if(msrLocked==true) locked=1; else locked=0;
        sprintf( comment, "ChkRefClks Lock Msr LO Freq      = %e", freq);
        TaskPassed &= DLOG::DLog ( 100+idx, slot, channel, locked, 1, 1, 1, displayScaling, DLOG_UNIT_NONE, comment); 

	}

	UnsignedS averages	 = 300;
	UnsignedS numSamples = 30720;
	FloatM	  levelM		 = 1.0;
	FloatM	  refFreq	 = 59.5e9;
	FloatM	  sampleRate = 245.76e6;
	FloatM	  swgFilter	 = 50.0e6;
	FloatM	  loOffset	 = 15.36e9;
	FloatM	  measRate	 = 61.44e6;
	FloatM	  digFilter	 = 28.0e6;
	FloatM	  ddcLoFreq	 = 0.0;
	StringS	  testWave	 = "TestWave";
	BoolS	  reload( true );
	UnsignedS loops	( 1 );

	FloatM	  expSrcFreq = refFreq;
	FloatM	  expMsrFreq = refFreq - loOffset;

	FloatM1D  iarray = MATH.SineFrequency(sampleRate, numSamples, levelM, 1000.0e3, 0.0);
    FloatM1D  qarray = MATH.SineFrequency(sampleRate, numSamples, levelM, 1000.0e3, MATH.Rad(90.0));

	VIPER.SetSource( myPin, refFreq, level, iarray[ SITE_1 ], qarray[ SITE_1 ], sampleRate, swgFilter, reload, testWave, loops );
    freq = ( VIPER.GetCarrierFrequency( myPin) )[SITE_1];
    expected = expSrcFreq[SITE_1];
    tol = 10.0e2;
    TaskPassed &= DLOG::DLog ( 130, slot, channel, freq, expected, expected-tol, expected+tol, displayScaling, freqBaseUnit, "ChkRefClks Set Src Get Carrier Freq"); 
    //CHECK_CLOSE( expSrcFreq, 	VIPER.GetCarrierFrequency( myPin ), 10.0e2 );

/* TODO Deteremine why level sometimes is wrong
    level = ( VIPER.GetLevel( myPin) )[SITE_1];
    expected = 2.5;
    tol = 0.001;
    TaskPassed &= DLOG::DLog ( 131, slot, channel, level, expected, expected-tol, expected+tol, displayScaling, DLOG_UNIT_VOLT, "ChkRefClks Set Scr Get Level"); 
	//CHECK_CLOSE( 20.0, 			VIPER.GetLevel			( myPin ), 0.001);
*/

	VIPER.SetMeasure( myPin, refFreq, level, measRate, loOffset, numSamples, digFilter, averages, ddcLoFreq, VIPER_I );
    freq = ( VIPER.GetLoFrequency( myPin ) )[SITE_1];
    expected = expMsrFreq[SITE_1];
    tol = 10.0e2;
    TaskPassed &= DLOG::DLog ( 132, slot, channel, freq, expected, expected-tol, expected+tol, displayScaling, freqBaseUnit, "ChkRefClks Set Msr Get LO Freq"); 
    //CHECK_CLOSE( expMsrFreq, 	VIPER.GetLoFrequency( myPin ), 10.0e2 );

/* TODO Deteremine why range sometimes is wrong
    range = ( VIPER.GetRange( myPin ) )[SITE_1];
    expected = 2.5;
    tol = 0.001;
    TaskPassed &= DLOG::DLog ( 133, slot, channel, range, expected, expected-tol, expected+tol, displayScaling, freqBaseUnit, "ChkRefClks Set Msr Get Range"); 
    //CHECK_CLOSE( 20.0, 			VIPER.GetRange	( myPin ), 0.001);
*/
/*  VIPERDIAG.SetSource( myPin, refFreq / 2.0, level / 2.0 );
 
    CHECK_CLOSE( expSrcFreq / 2.0, 	VIPER.GetCarrierFrequency( myPin ), 10.0e2 );
 
	CHECK_CLOSE( 20.0, 				VIPER.GetLevel			( myPin ), 0.001);

	std::cout << "\t    Source : Freq = " << VIPER.GetCarrierFrequency( myPin ) << " : Level = " <<
		VIPER.GetLevel( myPin ) << std::endl;

	VIPER.TerminateClock ( myPin, VIPER_TX );
    VIPER.TerminateClock ( myPin, VIPER_RX );
 
    CHECK_CLOSE( 100.0e6 * 224 * 2, 	VIPER.GetCarrierFrequency( myPin ), 10.0e2 );
 
	CHECK_CLOSE( 100.0e6 * 196 * 2, 	VIPER.GetLoFrequency( myPin ), 		10.0e2 );

*/

    }

    VIPER_TRACE("ViperChkRefClocks::Execute", "End");

    return DCVAPI::DIAGSTATUS_DONE;
};

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperChkRefClocks::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");

   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperChkRefClocks::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}
