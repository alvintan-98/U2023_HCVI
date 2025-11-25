///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestSystemXDmmLibHUT.cpp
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


using namespace std;

//#define DEBUG_GDT

#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str)
#endif

using namespace std;

//--------------------------------------------------------------------------------------------------------------------------
//
// Functional test for DMM
//
//--------------------------------------------------------------------------------------------------------------------------


BoolS IsTester(true);

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(DMM_145052)
    {
    printf("######## DMM_145052  #############################\n");

    PinM Dmm = "DmmPin";
    PinM OVI1 = "REG25";
    PinM OVI2 = "REG26";
    PinM cpin1 = "AbusDUTC1L1";
    PinM cpin2 = "AbusDUTC1L3";
    PinML cpins = cpin1 + cpin2;
    PinML viPins = OVI1 + OVI2;
    const FloatS tolerance = 0.05;
    const FloatM voltageValH = 1.35;
    const FloatM voltageValL = 0.00;
    FloatM result;
    FloatM loLimit;
    FloatM hiLimit;
    FloatM delta;
    StringS volts("V");
    DMMMeasureModeM mmode;
    
    printf("######## DMM_145-52  #############################\n");

    if (!Dmm.Valid())
        cout << "Dmm invalid" << endl;
    if (!OVI1.Valid())
        cout << "OVI1 invalid" << endl;
    if (!OVI2.Valid())
        cout << "OVI2 invalid" << endl;
    if (!cpin1.Valid())
        cout << "cpin1 invalid" << endl;
    if (!cpin2.Valid())
        cout << "cpin2 invalid" << endl;
    if (!cpins.Valid())
        cout << "cpins invalid" << endl;

    Sites savedSites = ActiveSites;
    SiteIter site_iter = savedSites.Begin();
    
    VI.Initialize (viPins);
    DMM.Initialize(Dmm);
    DMM.SetMeasureMode(Dmm,DMM_MODE_MEASURE_V);

    //Site Loop
    for(site_iter.Begin(); !site_iter.End(); ++site_iter)
        {
        RunTime.SetActiveSites(site_iter.GetValue());
//         cout << "\n\nDMM pin :" << Dmm.GetName() << "  DMM Channel :" << Dmm.GetChannelName(site_iter.GetValue()) << endl;
//         cout << "VI pin: " << OVI1.GetName() << "  VI Channel: " << OVI1.GetChannelName(site_iter.GetValue()) << endl;
        
        SYS.Connect (cpins, SYS_PATH_DUT, SYS_MODE_ABUS, Dmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V) ; 
        SYS.Connect (cpin1, SYS_PATH_DUT, SYS_MODE_ABUS, OVI1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 
        SYS.Connect (cpin2, SYS_PATH_DUT, SYS_MODE_ABUS, OVI2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 

        VI.SetClampsI (viPins, 0.0050);  
        VI.ForceV     (OVI1, voltageValL);
        VI.ForceV     (OVI2, voltageValH);
        VI.Gate       (viPins, VI_GATE_ON);

        DMM.Measure(Dmm, 5.0, 1e-3, result, 2.5);     

        CHECK_CLOSE ( voltageValH, result, voltageValH*tolerance );
//         cout << "Result of connect measure (1.35) " << result << endl;

        delta = voltageValH*tolerance;
        loLimit = voltageValH - delta;
        hiLimit = voltageValH + delta;
        DLOG.Value( Dmm, result, loLimit, hiLimit, volts, "DMM_145052");

        EV_BreakPoint("dvm to dut lines");

        SYS.DisconnectAll();
        }


    RunTime.SetActiveSites(savedSites);
}



TEST(DMM)
{
    printf("\n######## DMM Measure (Voltage & Current) #############################\n");

    PinM hp34401Pin("DmmPin");
    PinM viPin("OviPins");

    const FloatS tolerance = 0.05;
    FloatM resultM;
    FloatM simValM(0.1234567);
    FloatM loLimit;
    FloatM hiLimit;
    FloatM delta;
    StringS volts("V");
    StringS current("I");

    // pins are valid
    CHECK( hp34401Pin.Valid() );
    CHECK( viPin.Valid()   );

    DMM.Initialize(hp34401Pin);
    VI.Initialize (viPin);

    const FloatM voltageVal = 2.35;
    const FloatM currentVal = 2.35e-3;

    // Configure OVI to source 2.35V
    //    VI.SetMeasureIRange (viPin, 0.01);
    VI.SetClampsI (viPin, 0.0050);  
    VI.ForceV     (viPin, voltageVal);
    VI.Gate       (viPin, VI_GATE_ON);

    DLOG.Text(""); // Force a new DLOG header
    Sites savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {    
	RunTime.SetActiveSites (*siter);

	// --------------------------------
	//  SYS_DMM_MODE_MEASURE_V
	// --------------------------------
    
	SYS.Connect(viPin,      SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
		    hp34401Pin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);

	EV_BreakPoint("connect vi and dmm\n");

	TIME.Wait(0.1);

        // Configure DMM 
        DMM.SetMeasureMode    (hp34401Pin, DMM_MODE_MEASURE_V);
        DMM.SetMeasureSamples (hp34401Pin, 10);

	EV_BreakPoint("set mode and samples\n");

        simValM = voltageVal;
        delta = voltageVal*tolerance;
        loLimit = voltageVal - delta;
        hiLimit = voltageVal + delta;
        
        // Measure with range 5.0V
        DMM.Measure (hp34401Pin, FloatS(5.0), FloatS(0.0001), resultM, simValM);
        CHECK_CLOSE ( voltageVal, resultM, voltageVal*tolerance );
        DLOG.Value( hp34401Pin, resultM, loLimit, hiLimit, volts, "DMM Range 5.0 Res 0.0001");
        
	EV_BreakPoint("measure range=5.0 resolution=0.0001\n");

        // Measure with range 3.0V
        DMM.Measure (hp34401Pin, FloatS(3.0), FloatS(0.00001), resultM, simValM);
        CHECK_CLOSE ( voltageVal, resultM, voltageVal*tolerance );
        DLOG.Value( hp34401Pin, resultM, loLimit, hiLimit, volts, "DMM Range 3.0 Res 0.00001");
        
	EV_BreakPoint("measure range=3.0 resolution=0.00001\n");

        simValM = 1e10;

        // Measure with range 1.0V - should cause Overload (OVLD) condition and measures 9.9e37
        DMM.Measure (hp34401Pin, FloatS(1.0), FloatS(0.0001), resultM, simValM);
        CHECK ( resultM > 1e3 );
        
	EV_BreakPoint("measure range=1.0 resolution=0.0001\n");

        SYS.Disconnect(viPin, hp34401Pin);
        
	EV_BreakPoint("disconnect vi and dmm v\n");

        // --------------------------------
        //  SYS_DMM_MODE_MEASURE_I
        // --------------------------------
        
	simValM = currentVal;
    delta = currentVal*tolerance;
    loLimit = currentVal - delta;
    hiLimit = currentVal + delta;

        // Configure OVI to source 2.35 mA
        VI.ForceI     (viPin, currentVal);
        VI.Gate       (viPin, VI_GATE_ON);
        

        SYS.Connect(viPin,      SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
		    hp34401Pin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_I);
        
	EV_BreakPoint("connect vi and dmm I\n");

        // Configure for DMM for measure I
        DMM.SetMeasureMode    (hp34401Pin, DMM_MODE_MEASURE_I);
        DMM.SetMeasureSamples (hp34401Pin, 5);
        
	EV_BreakPoint("set mode and samples I\n");

        DMM.Measure (hp34401Pin, FloatS(0.010), FloatS(1e-6), resultM, simValM);
        CHECK_CLOSE ( currentVal, resultM, currentVal*tolerance );
        DLOG.Value( hp34401Pin, resultM, loLimit, hiLimit, current, "DMM Range 0.010 Res 1e-6");
        
	EV_BreakPoint("measure range=0.010 resolution=1e-6\n");

        DMM.Measure (hp34401Pin, FloatS(0.005), FloatS(1e-6), resultM, simValM);
        CHECK_CLOSE ( currentVal, resultM, currentVal*tolerance );
        DLOG.Value( hp34401Pin, resultM, loLimit, hiLimit, current, "DMM Range 0.005 Res 1e-6");
        
	EV_BreakPoint("measure range=0.005 resolution=1e-6\n");

        DMM.Measure (hp34401Pin, FloatS(0.01), FloatS(1e-6), resultM, simValM);
        CHECK_CLOSE ( currentVal, resultM, currentVal*tolerance );
        DLOG.Value( hp34401Pin, resultM, loLimit, hiLimit, current, "DMM Range 0.01 Res 1e-6");
        
	EV_BreakPoint("measure range=0.01 resolution=1e-6\n");

        DMM.Measure (hp34401Pin, FloatS(0.1), FloatS(1e-6), resultM, simValM);
        CHECK_CLOSE ( currentVal, resultM, currentVal*tolerance );
        DLOG.Value( hp34401Pin, resultM, loLimit, hiLimit, current, "DMM Range 0.1 Res 1e-6");
        
	EV_BreakPoint("measure range=0.1 resolution=1e-6\n");

        DMM.Measure (hp34401Pin, FloatS(1.0), FloatS(1e-6), resultM, simValM);
        CHECK_CLOSE ( currentVal, resultM, currentVal*tolerance );
        DLOG.Value( hp34401Pin, resultM, loLimit, hiLimit, current, "DMM Range 1.0 Res 1e-6");
        
	EV_BreakPoint("measure range=1.0 resolution=1e-6\n");

        SYS.Disconnect(viPin, hp34401Pin);

	EV_BreakPoint("disconnect vi and dmm\n");
    }

    RunTime.SetActiveSites(savedSites);
}

