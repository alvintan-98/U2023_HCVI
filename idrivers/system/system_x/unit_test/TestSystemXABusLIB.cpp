///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestSystemXLibHUT.cpp
//
// HUT for SystemX (requires real hardware, cannot be used with simulated tester)
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Include Files
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

// StepTech Legacy IDrivers
//#include "IDrivers/IDrivers/IDriver.h"

#define   NUM_SAMPLES            (100)


using namespace std;

#define OLD_DEBUG false

//#define DEBUG_GDT

#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str)
#endif

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST (ConnectTestFX1_FX1)
    {
    PinM TestPins, DigPins1, DigPins2, DigPins3, DigPins4;
    PinML DigPins124, DigPins12, DigPins34, DigPins1234, DigPinsErr;
    

    TestPins = "Ovi1";
    DigPins1 = "dig1";
    DigPins2 = "dig2";
    DigPins3 = "dig3";
    DigPins4 = "dig4";
    //    DigPins124 = "dig1+dig2+dig4";
    DigPins124 = "dig_1_2_4";
    DigPins12 = "dig_1_2";
    DigPins34 = "dig_3_4";
    DigPins1234 = "dig_1_2_3_4";
    DigPinsErr = "dig_err_4";  // Reverse slots from other PinMs


    FloatM1D res;

    FloatM      LLim;
    FloatM      ULim;
    FloatM      LLimE;
    FloatM      ULimE;
    FloatM      Vout;
    FloatM      Vin;
    BoolM       TestFail;
    TMResultM   Result;

    LLimE    = ("Site(0.9V,0.9V)");
    ULimE    = ("Site(1.15V,1.15V)");
    LLim    = ("Site(0.9V,2.4V)");
    ULim    = ("Site(1.15V,2.6V)");
    Vin     = ("Site(1.0V,2.5V)");
    FloatM Irange("Site(20e-3A,20e-6A)");

    if (OLD_DEBUG)
        std::cout <<  "ConnectTestFX1_FX1  ======================" << std::endl;
    SYS.DisconnectAll();

    VI.Initialize(DigPins1);
    VI.Initialize(DigPins2);
    VI.Initialize(DigPins4);

    VI.Connect      ( DigPins1 , VI_TO_DUT , VI_MODE_LOCAL );
    VI.SetClampsI   ( DigPins1 , 1.5e-3 , -1.5e-3 );
    VI.SetMeasureIRange(DigPins1, Irange);
    VI.ForceV       ( DigPins1 , Vin );
    VI.Gate         ( DigPins1 , VI_GATE_ON );

    VI.Connect      ( DigPins2 , VI_TO_DUT , VI_MODE_LOCAL );
    VI.SetClampsV   ( DigPins2 , 6.0 , -1.0 );
    VI.ForceI       ( DigPins2 , 1.0e-9 );
    VI.Gate         ( DigPins2 , VI_GATE_ON );

    VI.Connect      ( DigPins3 , VI_TO_DUT , VI_MODE_LOCAL );
    VI.SetClampsV   ( DigPins3 , 6.0 , -1.0 );
    VI.ForceI       ( DigPins3 , 1.0e-9 );
    VI.Gate         ( DigPins3 , VI_GATE_ON );

    VI.Connect      ( DigPins4 , VI_TO_DUT , VI_MODE_LOCAL );
    VI.SetClampsV   ( DigPins4 , 6.0 , -1.0 );
    VI.ForceI       ( DigPins4 , 1.0e-9 );
    VI.Gate         ( DigPins4 , VI_GATE_ON );

//    SYS.Connect     ( DigPins1 , SYS_PATH_INSTRUMENT , SYS_VI_MODE_REMOTE ,
//                      DigPins2 , SYS_PATH_DUT        , SYS_DIGITAL_MODE_SE_SHORTED );
//     SYS.Connect     ( DigPins1 , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED ,
//                       DigPins4 , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED );

//     SYS.Connect     ( DigPins4 , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED ,
//                       DigPins2 , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED );

    SYS.Connect     ( DigPins4 , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED ,
                      DigPins12 , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED );

    TIME.Wait(10e-3);

    VI.InitializeMeasure    (DigPins2);
    VI.SetMeasureVRange     (DigPins2, 6);
    VI.SetMeasureSamples    (DigPins2, 10);
    VI.SetMeasureDelay      (DigPins2, 10e-6);
    VI.MeasureVAverage      (DigPins2, Vout, 0);

    if (OLD_DEBUG)
        std::cout <<  "#1 ConnectTestFX1_FX1  " << Vout << " LLIm: " << LLim << " ULIm: " << ULim << std::endl;

    EV_BreakPoint("ConnectTestFX1_FX1_Measure");

    CHECK(Vout < ULim);
    CHECK(Vout > LLim);

    SYS.DisconnectAll();

    SYS.Connect     ( DigPins12 , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED ,
                      DigPins34 , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED );

    VI.MeasureVAverage      (DigPins2, Vout, 0);

    if (OLD_DEBUG)
        std::cout <<  "#2 ConnectTestFX1_FX1 Pinlist  " << Vout << " LLIm: " << LLim << " ULIm: " << ULim << std::endl;

    EV_BreakPoint("ConnectTestFX1_FX1_Measure");

    CHECK(Vout < ULim);
    CHECK(Vout > LLim);

    SYS.DisconnectAll();

    SYS.Connect     ( DigPins12 , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED ,
                      DigPinsErr , SYS_PATH_DUT , SYS_DIGITAL_MODE_SE_SHORTED );

    VI.MeasureVAverage      (DigPins2, Vout, 0);

    if (OLD_DEBUG)
        std::cout <<  "#3 ConnectTestFX1_FX1 Pinlist  " << Vout << " LLIm: " << LLimE << " ULIm: " << ULimE << std::endl;

    EV_BreakPoint("ConnectTestFX1_FX1_Measure");

    CHECK(Vout < ULimE);
    CHECK(Vout > LLimE);

    VI.Gate         ( DigPins1234 , VI_GATE_OFF_LOZ );
    VI.Disconnect   ( DigPins1234 );
    SYS.DisconnectAll();

    if (OLD_DEBUG)
        std::cout <<  "#4 ConnectTestFX1_FX1  ======================" << Result << std::endl;
}


TEST (ConnectTestOVI_FX1)
    {
    PinM TestPins;
    PinM DigPins;
    
    ////////////////////   Connect OVI 1,2 to FX1 0,16

    TestPins = "Ovi1";
    DigPins  = "dig1";
    FloatM1D res;
    
    VI.Initialize(TestPins);  // Attempt to fix 2nd run issue
    DIGITAL.Initialize(DigPins);

    VI.SetMeasureDelay(TestPins, 5.04e-6);
    VI.SetMeasureSamples(TestPins, 1);

    VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(DigPins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetLoadMode(DigPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetVohVol (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetIohIol (DigPins, 0.0, 0.005, 2); 
    DIGITAL.SetVchVcl (DigPins, 6, -2); 
    VI.SetClampsV(TestPins, 4, -4);
    VI.ForceI(TestPins, .0005); // Put it in FI-MV mode with some small current
    
    if (OLD_DEBUG)
        IO.Print(IO.Stdout, "SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);\n");
    SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);
	
    EV_BreakPoint("SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE)");
	
    ConnectStateM1D state = SYS.GetConnectState(PinML("Ovi3+Ovi1"));
    CHECK (state[0] == CONNECT_OFF);
    CHECK (state[1] == CONNECT_ON);

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    
    VI.Gate(TestPins, VI_GATE_ON);
    VI.InitializeMeasure (TestPins);
    TIME.Wait(0.2);
    VI.MeasureVAverage(TestPins, res, 1.0);
    
    CHECK_CLOSE (1.0, res, 0.1);
    
    if (OLD_DEBUG)
        IO.Print (IO.Stdout, "Digital Result was %f\n", res);
    
    SYS.Disconnect(DigPins, TestPins);
    EV_BreakPoint("SYS.Disconnect (DigPins, TestPins)");

    state = SYS.GetConnectState(PinML("Ovi3+Ovi1"));
    CHECK (state == CONNECT_OFF);
    
    // After Disconnect measurement should be around the V clamps

    VI.MeasureVAverage(TestPins, res, 4.0);
    
    CHECK_CLOSE (4.0, res, 0.5);
    
    if (OLD_DEBUG)
        IO.Print (IO.Stdout, "Digital Disconnect Result was %f\n", res);


    ////////////////////   Connect OVI 1,2 to FX1 1,16

    TestPins = "Ovi1";
    DigPins  = "dig2";
    
    VI.SetMeasureDelay(TestPins, 5.04e-6);
    VI.SetMeasureSamples(TestPins, 1);

    VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(DigPins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetLoadMode(DigPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetVohVol (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetIohIol (DigPins, 0.0, 0.005, 2); 
    DIGITAL.SetVchVcl (DigPins, 6, -2); 
    VI.SetClampsV(TestPins, 4, -4);
    VI.ForceI(TestPins, .0005); // Put it in FI-MV mode with some small current
    
    if (OLD_DEBUG)
        IO.Print(IO.Stdout, "SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);\n");
    SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

    EV_BreakPoint("SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)");

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    
    VI.Gate(TestPins, VI_GATE_ON);
    VI.InitializeMeasure (TestPins);
    TIME.Wait(0.1);
    VI.MeasureVAverage(TestPins, res, 1.0);
    
    CHECK_CLOSE (1.0, res, 0.15);
    
    if (OLD_DEBUG)
        IO.Print (IO.Stdout, "Digital Result was %f\n", res);
    
    SYS.Disconnect(DigPins, TestPins);
    EV_BreakPoint("SYS.Disconnect (DigPins, TestPins)");


    ////////////////////   Connect OVI 1,2 to FX1 3,55

    TestPins = "Ovi1";
    DigPins  = "dig3";
    
    VI.SetMeasureDelay(TestPins, 5.04e-6);
    VI.SetMeasureSamples(TestPins, 1);

    VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(DigPins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetLoadMode(DigPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetVohVol (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetIohIol (DigPins, 0.0, 0.005, 2); 
    DIGITAL.SetVchVcl (DigPins, 6, -2); 
    VI.SetClampsV(TestPins, 4, -4);
    VI.ForceI(TestPins, .0005); // Put it in FI-MV mode with some small current
    
    if (OLD_DEBUG)
        IO.Print(IO.Stdout, "SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);\n");
    SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);
    EV_BreakPoint("SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE)");

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    
    VI.Gate(TestPins, VI_GATE_ON);
    VI.InitializeMeasure (TestPins);
    TIME.Wait(0.1);
    VI.MeasureVAverage(TestPins, res, 1.0);
    
    CHECK_CLOSE (1.0, res, 0.1);
    
    if (OLD_DEBUG)
        IO.Print (IO.Stdout, "Digital Result was %f\n", res);
    
    SYS.Disconnect(DigPins, TestPins);
    EV_BreakPoint("SYS.Disconnect (DigPins, TestPins)");

    ////////////////////   Connect OVI 41,42 to FX1 0,16

    TestPins = "Ovi5";
    DigPins  = "dig1";
    
    VI.SetMeasureDelay(TestPins, 5.04e-6);
    VI.SetMeasureSamples(TestPins, 1);

    VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(DigPins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetLoadMode(DigPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetVohVol (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetIohIol (DigPins, 0.0, 0.005, 2); 
    DIGITAL.SetVchVcl (DigPins, 6, -2); 
    VI.SetClampsV(TestPins, 4, -4);
    VI.ForceI(TestPins, .0005); // Put it in FI-MV mode with some small current
    
    if (OLD_DEBUG)
        IO.Print(IO.Stdout, "SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);\n");
    SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);
    EV_BreakPoint("SYS.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE)");
    
    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    
    VI.Gate(TestPins, VI_GATE_ON);
    VI.InitializeMeasure (TestPins);
    TIME.Wait(0.1);
    VI.MeasureVAverage(TestPins, res, 1.0);
    
    CHECK_CLOSE (1.0, res, 0.1);
    
    if (OLD_DEBUG)
        IO.Print (IO.Stdout, "Digital Result was %f\n", res);

    VI.Gate         ( TestPins, VI_GATE_OFF_LOZ);
    VI.Gate         ( DigPins , VI_GATE_OFF_LOZ );
    
    SYS.Disconnect(DigPins, TestPins);
    EV_BreakPoint("SYS.Disconnect (DigPins, TestPins)");
}


TEST (ConnectABUS_OVI)
    {
    PinML MeasPins;
    PinML SrcPins;

    FloatM1D res;
    FloatM2D res2d;
    FloatM SimVal(-1);


    //  OVI1,2 connected to OVI17,18

    MeasPins = "Ovi1";
    SrcPins  = "Ovi5";

    VI.Initialize(MeasPins);  // Attempt to fix 2nd run issue
    VI.Initialize(SrcPins);  // Attempt to fix 2nd run issue

    VI.SetMeasureDelay(MeasPins, 5.04e-6);
    VI.SetMeasureSamples(MeasPins, 1);

    VI.Connect(SrcPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect(MeasPins, VI_TO_DUT, VI_MODE_REMOTE);

    if (OLD_DEBUG)
        IO.Print(IO.Stdout,"SYS.Connect (SrcPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, MeasPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);\n");
    SYS.Connect (SrcPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, MeasPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);
    EV_BreakPoint("SYS.Connect (SrcPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, MeasPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE)");

    VI.SetMeasureIRange (SrcPins, 0.01);
    VI.SetClampsI(SrcPins,.0050);  
    VI.SetClampsV(MeasPins, 4.5, -4.5);
    VI.ForceI(MeasPins, .0005); // Put it in FI-MV mode with some small current

    VI.ForceV(SrcPins, 2.35);

    VI.Gate(MeasPins, VI_GATE_ON);
    VI.Gate(SrcPins, VI_GATE_ON);

    TIME.Wait(0.1);

    VI.MeasureVAverage(MeasPins, res, 2.35);
    if (OLD_DEBUG)
        IO.Print (IO.Stdout, "OVI Result2 was %f should be 2.35\n", res);

    CHECK_CLOSE (2.35, res, 0.1);

    SYS.Disconnect(SrcPins, MeasPins);
    EV_BreakPoint("SYS.Disconnect (SrcPins, MeasPins)");

    // After Disconnect measurement should be around the V clamps

    VI.MeasureVAverage(MeasPins, res, 4.5);
    if (OLD_DEBUG)
        IO.Print (IO.Stdout, "OVI Disconnect Result2 was %f should be 4.5\n", res);

    CHECK_CLOSE (4.5, res, 0.5);

    //  OVI1,2 connected to OVI41,42  Across crate

    MeasPins = "Ovi1";
    SrcPins  = "Ovi5";

    VI.SetMeasureDelay(MeasPins, 5.04e-6);
    VI.SetMeasureSamples(MeasPins, 1);

    VI.Connect(SrcPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect(MeasPins, VI_TO_DUT, VI_MODE_REMOTE);

    if (OLD_DEBUG)
        IO.Print(IO.Stdout,"SYS.Connect (SrcPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, MeasPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);\n");
    SYS.Connect (SrcPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, MeasPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);
    EV_BreakPoint("SYS.Connect (SrcPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, MeasPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE)");

    VI.SetMeasureIRange (SrcPins, 0.01);
    VI.SetClampsI(SrcPins,.0050);  
    VI.SetClampsV(MeasPins, 4.5, -4.5);
    VI.ForceI(MeasPins, .0005); // Put it in FI-MV mode with some small current

    VI.ForceV(SrcPins, 2.35);

    VI.Gate(MeasPins, VI_GATE_ON);
    VI.Gate(SrcPins, VI_GATE_ON);

    TIME.Wait(0.1);

    VI.MeasureVAverage(MeasPins, res, 2.35);

    if (OLD_DEBUG)
        IO.Print (IO.Stdout, "OVI Result2 was %f should be 2.35\n", res);

    CHECK_CLOSE (2.35, res, 0.1);

    SYS.Disconnect(SrcPins, MeasPins);
    EV_BreakPoint("SYS.Disconnect (SrcPins, MeasPins)");

    }

TEST (ConnectABUS_Ripple)
    {
    PinML MeasPins;
    PinML SrcPins;
    
    FloatM1D res;
    FloatM2D res2d;
    FloatM SimVal(-1);
     
   //  OVI1,2 connected to OVI17,18
    
    MeasPins = "Ovi1";
    SrcPins  = "Ovi5";
    
    VI.Initialize(MeasPins);  // Attempt to fix 2nd run issue
    VI.Initialize(SrcPins);  // Attempt to fix 2nd run issue

    Sites save_sites = ActiveSites;

    RunTime.SetActiveSites (SITE_2);

    VI.ConnectRipple( MeasPins , VI_RIPPLE_TO_ABUS_DIFF , VI_RIPPLE_INVERTED );
    VI.SetMeasureDelay(MeasPins, 5.04e-6);
    VI.SetMeasureSamples(MeasPins, 1);

    VI.Connect(SrcPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Connect(MeasPins, VI_TO_DUT, VI_MODE_LOCAL);

    if (OLD_DEBUG)
        IO.Print(IO.Stdout,"SYS.Connect (SrcPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, MeasPins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF);\n");
    SYS.Connect (SrcPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, MeasPins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF);
    EV_BreakPoint("SYS.Connect (SrcPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, MeasPins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF)");

    VI.SetMeasureIRange (SrcPins, 0.01);
    VI.SetClampsI(SrcPins,.0050);  
    VI.SetClampsV(MeasPins, 4.5, -4.5);
 
    VI.ForceV(MeasPins, 1.3); 
    VI.ForceV(SrcPins, 1.5);

    VI.Gate(MeasPins, VI_GATE_ON);
    VI.Gate(SrcPins, VI_GATE_ON);

    TIME.Wait(0.1);

    VI.MeasureVAverage(MeasPins, res, 3.7);
    if (OLD_DEBUG)
        cout << "Result" << res << endl;
    if (OLD_DEBUG)
        IO.Print (IO.Stdout, "Ripple Result was %f should be 3.7\n", res);

    CHECK_CLOSE (3.7, res, 0.1);

    SYS.Disconnect(SrcPins, MeasPins);
    EV_BreakPoint("SYS.Disconnect (SrcPins, MeasPins)");

    RunTime.SetActiveSites (save_sites);
    }



