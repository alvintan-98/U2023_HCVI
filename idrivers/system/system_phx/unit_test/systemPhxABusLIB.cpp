///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestSystemPhxABusLIB.cpp
//
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Include Files
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

#define   NUM_SAMPLES            (100)

//#include <EVO_SyncReference.hxx>


//#define DEBUG_ABUS
//#define DEBUG_GDT

#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str)
#endif

//#define DEBUG_TEST

#define NUM_POINTS  (10000)

PinML awghsbPinML;
PinML dighsbPinML;

namespace {
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // return true is on simulator
    bool isSim() {
	static bool isSim = dvrMgr->isSimulator();
	return isSim;
    }

}

//-------------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//-------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------
TEST(Pins)
{
    
#ifdef DEBUG_ABUS
  // display test
    printf("##### Pins ########################################################\n");
#endif
    dighsbPinML = "dighsbPin";
    CHECK(dighsbPinML.Valid());

    awghsbPinML = "awghsbPin";
    CHECK(awghsbPinML.Valid());
}

FloatM RunStaticDCTest (float staticDC)
{
    DSP.Initialize(awghsbPinML);
    DSP.Initialize(dighsbPinML);

    ////////////////////////////////////
    // CONNECTION
    ///////////////////////////////////

    EV_BreakPoint("Connect");
    SYS.Connect (awghsbPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE,
		 dighsbPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE);

    DSP.SetStaticDCOutput (awghsbPinML, FloatM(staticDC));

    // wait 100ms
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

    ///////////////////////////////////
    // set up dighsb
    ///////////////////////////////////
    DSP.DisableLowSamplingMode(dighsbPinML);
    DSP.DefineWaveform        ("MeasureWave", dighsbPinML);
    DSP.SetSampleRate         ("MeasureWave", 10e6);
    DSP.SetPoints             ("MeasureWave", NUM_POINTS);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, 50e6);
    DSP.SetRange              ("MeasureWave", 1.5);
    DSP.Select                ("MeasureWave", dighsbPinML);

    DSP.SetOffsetMode         (dighsbPinML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset   (dighsbPinML, 0.0);

    DSP.Prepare               ();
    DSP.Start                 (dighsbPinML);

    DSP.SetTimeout(10);
    DSP.Wait(dighsbPinML);
    
    ////////////////////////////////////
    // Read back measure
    ////////////////////////////////////
    FloatM2D simData (dighsbPinML.GetNumPins(), NUM_POINTS);
    FloatM2D waveData(dighsbPinML.GetNumPins(), NUM_POINTS);

    DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);
    
    FloatM averageM;
    for (int pinIndex=0; pinIndex<dighsbPinML.GetNumPins(); pinIndex++)
    {
        for (int site=0; site<ActiveSites.GetNumSites(); site++)
        {
            SITE            siteIndex = (SITE)(site+1);
            const FloatS1D& data1     = waveData[siteIndex][pinIndex];

#ifdef DEBUG_TEST
	    printf("minVal %f   maxVal %f   avgVal %f\n", (float)MATH.Min(data1), (float)MATH.Max(data1), (float)MATH.Average(data1));
#endif

      if(isSim())
        averageM[siteIndex] = staticDC;
      else 
        averageM[siteIndex] = MATH.Average(data1);
            
	}
    }

    /////////////////////////////////////
    // clean up
    /////////////////////////////////////
    DSP.Stop(awghsbPinML+dighsbPinML);
    EV_BreakPoint("Disconnect");

    SYS.Disconnect (awghsbPinML, dighsbPinML);

    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();

    return averageM;
}

TEST(ABUSTest)
{
    // display test
#ifdef DEBUG_ABUS
    printf("##### ABus test AWG to DIG HSB #####################################\n");
#endif
    
    FloatM averageM;
    float  errMargin = 0.15;    

#ifdef DEBUG_ABUS
    printf("----- static DC:0.6V   -------------------------------------------\n");
#endif

    averageM = RunStaticDCTest(0.6);
    CHECK_CLOSE(0.6, averageM, 0.6*errMargin);

#ifdef DEBUG_ABUS
    printf("----- static DC:.80V   -------------------------------------------\n");
#endif
    averageM = RunStaticDCTest(0.80);
    CHECK_CLOSE(0.80, averageM, 0.80*errMargin);

}
