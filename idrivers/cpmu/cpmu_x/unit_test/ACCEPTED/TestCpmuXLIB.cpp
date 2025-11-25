//-----------------------------------------------------------------------------
// TestCpmuXLib.cpp
//-----------------------------------------------------------------------------

#include <Unison.h>
#include <PinSupport.h>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include "UTLErrorHandler.hxx"
#include <mtplib/mtp_client.hxx>
#include "UTLDriverManager.h"
#include "UTLDriver.h"
#include <time.h> // for nanosleep

#define DEBUG_FLAG false
#define BREAK_FLAG false

#define TEMPFLAG true

#define dcout if (DEBUG_FLAG) cout
#define dbreak(a) if (BREAK_FLAG) EV_BreakPoint(a); 

#define ValidateWorking false
#define MultipinConnectWorking false
#define ConstraintsWorking false

extern void EV_BreakPoint(const char *);

// ================================================================================
//
//  Stuff to support the code taken from the DCTest HUT
//
// ================================================================================
const double Marg 			= 0.15;
const double UpperMargin 	= 1 + Marg;
const double LowerMargin 	= 1 - Marg;
const double Precision 		= 1e-7;

// This is the input resistance of the digitizer assuming all ranges are
// disconnected upon initialization. 
// It's a 3db pad with 294 Ohm || (294 Ohm + 17 Ohm) 
const double DIGRin = 151.13;

// This is the output resistance of the AWG:
const double AWGRout = 50;

// ================================================================================



//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

bool isSimulating() {
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
    return UTLDriverManager->GetDriver("cpmu")->GetPropertyManager()->GetSimulation();
}



void dump_setup(PinML pinM)
    {
    int pinnum = pinM.GetNumPins();

    VIForceTypeM1D forceType;
    FloatM1D forceV(pinnum, 0.0);
    FloatM1D forceVR(pinnum, 0.0);
    FloatM1D forceI(pinnum, 0.0);
    FloatM1D forceIR(pinnum, 0.0);
    FloatM1D clampImax(pinnum, 0.0);
    FloatM1D clampImin (pinnum, 0.0);
    FloatM1D clampVmax (pinnum, 0.0);
    FloatM1D clampVmin (pinnum, 0.0);
    ConnectStateM1D cstate(pinnum, CONNECT_OFF);

    VIForceTypeS ft = VI_FORCE_V;
    VIForceControlS fc =    VI_FORCE_ENABLE;
        
    printf("######################  DUMP SETUP ###########################\n");

    forceType = CPMU.GetForceType(pinM);
    dcout << "CPMU.GetForceType = : " << forceType <<endl; 
    forceV  = CPMU.GetForceV       (pinM);
    dcout << "CPMU.GetForceV = : " << forceV <<endl; 
    forceVR = CPMU.GetForceVRange  (pinM);
    dcout << "GetForceVRange = : " << forceVR <<endl; 
    forceI  = CPMU.GetForceI       (pinM);
    dcout << "CPMU.GetForceI = : " << forceI <<endl; 
    forceIR = CPMU.GetForceIRange  (pinM);
    dcout << "CPMU.GetForceIRange = : " << forceIR <<endl; 
    clampImax = CPMU.GetClampImax    (pinM);
    dcout << "CPMU.GetClampImax = : " << clampImax <<endl; 
    clampImin = CPMU.GetClampImin    (pinM);
    dcout << "CPMU.GetClampImin = : " << clampImin <<endl; 
    clampVmax = CPMU.GetClampVmax    (pinM);
    dcout << "CPMU.GetClampVmax = : " << clampVmax <<endl; 
    clampVmin = CPMU.GetClampVmin    (pinM);
    dcout << "CPMU.GetClampVmin = : " << clampVmin <<endl; 
    cstate = CPMU.GetConnectState(pinM);
    dcout << "CPMU.GetConnectState = : " << cstate <<endl; 
    }

//-----------------------------------------------------------------------------
// TESTS - run in simulation only
//-----------------------------------------------------------------------------
TEST (PinValidityTest)
{
    PinML pinML = "dig1"; //digital chan 1,2
    if (DEBUG_FLAG)
        pinML.Print();
    CHECK(pinML.Valid());
}

TEST (ErrorsTest)
    {
    dbreak("ErrorsTest");

    PinM pinM = "dig1";
    PinML pin2ML = "dig1+dig2";
    PinM oviPin = "Ovi1";
    FloatM1D valM1D;

    dcout << "\n---------- Error Tests --------------------" << endl;
    
    //============================================================
    // Incorrect pin type
    //============================================================
    
    // Incorrect pin type
    CPMU.Connect(oviPin);
    
    //============================================================
    // Incorrect Force Value
    //============================================================
    
    // Over voltage
    valM1D = 17.0;
    CPMU.ForceV(pinM, valM1D);
    
    CPMU.ForceV(pin2ML, valM1D);
    
    //============================================================
    // Over current
    //============================================================
    valM1D = 1.5;
    CPMU.ForceI(pinM, valM1D);
    
    CPMU.ForceI(pin2ML, valM1D);
    
    //============================================================
    // Over current/voltage clamps
    //============================================================
    
    CPMU.Force    (pinM, VI_FORCE_V, 25.5,  32.0, 2.0);
    
    CPMU.Force    (pinM, VI_FORCE_I, 2.3, 5.0, 24, -24);
    
    dcout << "\n---------- End Error Tests --------------------" << endl;
    }

TEST (ConnectTestCPMU)
    {
    dcout << "\n\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;
    dcout << "%%%%%%%%%%%% Connect Test   %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;
    dcout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;

    PinM DigPins, OviPins, AwgPins, DHsbPins;

    DigPins = "dig1";
    OviPins = "Ovi1";
//     AwgPins = "awg1";
    DHsbPins = "dhsb1";

    FloatM1D res;
    FloatM   state;
    
    cout << "Checking CPMU using dig pins " << DigPins << endl;
    dcout << "Checking CPMU using dig pins " << DigPins << endl;
    
    dbreak("ConnectTestCPMU");

    SYS.DisconnectAll();

    CPMU.Initialize(DigPins);  
    DIGITAL.Initialize(DigPins);
    CPMU.InitializeMeasure (DigPins);

    CPMU.SetMeasureDelay(DigPins, 10 usec);
    CPMU.SetMeasureSamples(DigPins, 1);

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetDriveMode(DigPins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetLoadMode(DigPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetVohVol (DigPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetIohIol (DigPins, -0.005, 0.005, 2); 
    DIGITAL.SetVchVcl (DigPins, 6, -2); 
    CPMU.SetClampsV(DigPins, 1.75, -1.75);
    CPMU.ForceI(DigPins, 500 uA); // Put it in FI-MV mode with some small current
    
    IO.Print(IO.Stdout, "CPMU.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);\n");
    CPMU.Connect(DigPins);
    
    CPMU.Gate(DigPins, VI_GATE_ON);
    TIME.Wait(0.1);

    CPMU.MeasureVAverage(DigPins, res, 1.0);
    dcout << "Checking CPMU" << res << " against 1.0" << endl;
    CHECK_CLOSE (1.0, res, 0.1);

    // After Disconnect measurement should be around the V clamps

    CPMU.Disconnect(DigPins);
    CPMU.MeasureVAverage(DigPins, res, 1.75);
    dcout << "Checking " << res << " against 1.75" << endl;
    CHECK_CLOSE (1.75, res, 0.1);


//     AwgPins = "awg1";

//     // Now try it with the awghsb
//     SYS.DisconnectAll();
//     cout << "Connecting awg1: AWGHSB1AP" << endl;
//     CPMU.Connect(AwgPins);

//     // Set the AWGHSB to something the OVI can measure.


//     CPMU.Disconnect(AwgPins);

//     // Now measure with it disconnected.





//     // Now the DigHsb
//     SYS.DisconnectAll();

//     CPMU.Connect(DHsbPins);
//     CPMU.Disconnect(DHsbPins);


    }



#if MultipinConnectWorking 
//Multiple pins not supported in ABUS connect

TEST (ConnectTestMLOVI_FX1)
    {
    dbreak("ConnectTestOVI_FX1");

    PinML DigGrpPins;
    PinM  iPins;
    cout << "\n\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n\n" << endl;

    FloatM1D res;
    
    ////////////////////////////////////////////////////////////////////
    // Check using PinMLs
    ////////////////////////////////////////////////////////////////////
    
    DigGrpPins = "dig1+dig2";

    cout << "Checking CPMU using dig pins " << DigGrpPins << endl;
    
    //    VI.Initialize(TestPins);  // Attempt to fix 2nd run issue
    CPMU.Initialize(DigGrpPins);  
    DIGITAL.Initialize(DigGrpPins);

    CPMU.SetMeasureDelay(DigGrpPins, 5.04e-6);
    CPMU.SetMeasureSamples(DigGrpPins, 1);

    DIGITAL.Connect(DigGrpPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(DigGrpPins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetLoadMode(DigGrpPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (DigGrpPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetVohVol (DigGrpPins, 1, -1); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetIohIol (DigGrpPins, -0.005, 0.005, 2); 
    DIGITAL.SetVchVcl (DigGrpPins, 6, -2); 
    CPMU.SetClampsV(DigGrpPins, 1.75, -1.75);
    CPMU.ForceI(DigGrpPins, .0005); // Put it in FI-MV mode with some small current
    CPMU.SetMeasureVRange(DigGrpPins, 2 V);
    
    IO.Print(IO.Stdout, "CPMU.Connect (DigGrpPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);\n");
    //    CPMU.Connect(DigGrpPins);
    iPins = DigGrpPins[0];
    CPMU.Connect(iPins);
    
    CPMU.Gate(DigGrpPins, VI_GATE_ON);
    CPMU.InitializeMeasure (DigGrpPins);
    TIME.Wait(0.5);

    CPMU.MeasureVAverage(DigGrpPins, res, 1.0);
    dcout << "Checking CPMU" << res << " against 1.0" << endl;
    CHECK_CLOSE (1.0, res, 0.1);
    
    CPMU.Disconnect(DigGrpPins);
    
    // After Disconnect measurement should be around the V clamps

    CPMU.MeasureVAverage(DigGrpPins, res, 1.75);
    dcout << "Checking " << res << " against 1.75" << endl;
    CHECK_CLOSE (1.75, res, 0.1);
    }
#endif


TEST (MeasureVTest)
    {
    dbreak("MeasureVTest");

    dcout << "\n\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;
    dcout << "%%%%%%%%%%%% Measure V Test %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;
    dcout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;

    PinM DigPins;
    PinML OviPins;
    DigPins  = "dig1";
    OviPins = "Ovi1";
    FloatM1D res;
    FloatM1D resM1D(6, 0.0);
    int numpins = 1;

    FloatM                force (5 uA);
    FloatM                cmax ( 1.75);
    FloatM                cmin (-1.75);
    FloatS                sdelay (2 msec);
    FloatM                mrange (0.0);
    UnsignedM             nsamples (1);
    FloatM                mdelay (10 usec);

    FloatM                digV (1 V);
    FloatM                digI (5 mA);

    FloatM                accuracy(0.02);

    CPMU.Initialize(DigPins);  
    DIGITAL.Initialize(DigPins);

    CPMU.SetMeasureDelay(DigPins, 5.04e-6);
    CPMU.SetMeasureSamples(DigPins, 1);

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(DigPins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetLoadMode(DigPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (DigPins, digV, -digV); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetVohVol (DigPins, digV, -digV); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetIohIol (DigPins, -digI, digI, 2.0); 
    DIGITAL.SetVchVcl (DigPins, 6, -2); 
    CPMU.SetClampsV(DigPins, cmax, cmin);
    CPMU.ForceI(DigPins, force); // Put it in FI-MV mode with some small current
    CPMU.SetMeasureVRange(DigPins, 2 V);
    
    IO.Print(IO.Stdout, "CPMU.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);\n");
    CPMU.Connect(DigPins);
    
    // MEASURE 1 AVERAGE

    CPMU.Gate(DigPins, VI_GATE_ON);
    CPMU.InitializeMeasure (DigPins);
    TIME.Wait(0.1);

    CPMU.MeasureVAverage(DigPins, res, digV);
    dcout << "Measure average 1 - Checking" << res << " against "<< digV << endl;
    CHECK_CLOSE (digV, res, digV * accuracy);
    TIME.Wait(0.1);

    dbreak("MeasureVAverage 1"); 

    //  MEASURE 6 AVERAGE

    CPMU.InitializeMeasure (DigPins);
    CPMU.SetMeasureSamples(DigPins, 6);
    CPMU.SetMeasureDelay(DigPins, 10 usec);
    TIME.Wait(0.1);

    CPMU.MeasureVAverage(DigPins, res, digV);
    dcout << "Measure Average 6 - Checking" << res << " against " << digV << endl;
    CHECK_CLOSE (digV, res, digV * accuracy);
    TIME.Wait(0.1);

    // MEASURE 6 SAMPLES

    CPMU.MeasureVSamples(DigPins, resM1D, digV);
    dcout << "Measure Samples 6 - Checking" << resM1D << " against " << digV << endl;
    CHECK_CLOSE (digV, res, digV*accuracy);
    TIME.Wait(0.1);

    // After Disconnect measurement should be around the V clamps

    CPMU.Disconnect(DigPins);
    
    CPMU.MeasureVAverage(DigPins, res, cmax);
    dcout << "Checking " << res << " against " << cmax << endl;
    CHECK_CLOSE (cmax, res, cmax * accuracy);


    }



TEST (MeasureStmt)
    {
    dbreak("MeasureStatement");

    dcout << "\n\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;
    dcout << "%%%%%%%%%%%% Measure Statement %%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;
    dcout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;

    PinML DigPins;
    PinML OviPins;
    DigPins  = "dig1";
    OviPins = "Ovi1";
    FloatM1D res;
    FloatM1D resM1D(6, 0.0);
    FloatM2D resM2D(3, 6, 0.0);
    FloatM2D simM2D(3, 6, 1.1);
    int numpins = 1;


    VIForceMeasureTypeS   mtype (VI_FORCE_I_MEASURE_V);
    MeasureMethodS        mmethod (MEASURE_PARALLEL);
    FloatM1D              force (numpins, 5 uA);
    FloatM1D              force2 (2, 5 uA);
    FloatM1D              force3 (3, 5 uA);
    FloatM1D              cmax (numpins,  1.75);
    FloatM1D              cmin (numpins, -1.75);
    FloatM1D              cmax2 (2,  1.75);
    FloatM1D              cmin2 (2, -1.75);
    FloatM1D              cmax3 (3,  1.2);
    FloatM1D              cmin3 (3, -1.75);
    VIConnectSequenceS    cseq (VI_NO_BREAK);
    FloatS                sdelay (2 msec);
    FloatM1D              mrange (numpins, 2.0);
    FloatM1D              mrange2 (2, 2.0);
    FloatM1D              mrange3 (3, 2.0);
    VIMeasureModeS        mmode ( VI_MEASURE_AVERAGE);
    UnsignedM1D           nsamples (numpins, 1);
    UnsignedM1D           nsamples2 (2, 1);
    UnsignedM1D           nsamples3 (3, 1);
    FloatM1D              mdelay (numpins, 10 usec);
    FloatM1D              mdelay2 (2, 10 usec);
    FloatM1D              mdelay3 (3, 10 usec);

    FloatM1D              digV (numpins, 1 V);
    FloatM1D              digVs (1, 2 V);
    FloatM1D              digI (numpins, 5 mA);
    FloatM1D              VRef (numpins, 2 V);

    FloatM1D              accuracy(numpins, 0.02);

    // Now do the same thing using the Measure/Read syntax
    FloatM1D MInvalidM1D(1, 3.333);

    MInvalidM1D = 5.555;
    DigPins  = "dig97"; 
    CPMU.SetInvalidMeasureValue(DigPins, MInvalidM1D);

    MInvalidM1D = 4.444;
    DigPins  = "dig1";  
    CPMU.SetInvalidMeasureValue(DigPins, MInvalidM1D);

    MInvalidM1D = 6.666;
    DigPins  = "dig129";
    CPMU.SetInvalidMeasureValue(DigPins, MInvalidM1D);

    // Set up all the digital pins to fv 1v

    DigPins = "dig1+dig2+dig5+dig97+dig129";

    CPMU.Initialize(DigPins);  
    DIGITAL.Initialize(DigPins);

    CPMU.SetMeasureDelay(DigPins, 5.04e-6);
    CPMU.SetMeasureSamples(DigPins, 1);

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(DigPins, DIGITAL_DRV_MODE_HIGH);

    numpins = DigPins.GetNumPins();
    digV.Resize(numpins, SV_CONTENT_LOSE);
    
    for (int i = 0 ; i < numpins ; i++)
        {
        FloatM tmp(1.0 + (i * 0.1));
        digV.SetValue(i,tmp);
        }

    digI.Resize(numpins, SV_CONTENT_LOSE);
    VRef.Resize(numpins, SV_CONTENT_LOSE);
    digI = 5 mA;
    VRef = 2 V;

    DIGITAL.SetLoadMode(DigPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (DigPins, digV, -digV); 
    DIGITAL.SetVohVol (DigPins, digV, -digV); 
    DIGITAL.SetIohIol (DigPins, -digI, digI, VRef); 
    DIGITAL.SetVchVcl (DigPins, 6, -2); 

//     // Voh is what will be measured so set it to a different value for each pin;
//     DigPins  = "dig1";  // Just a test chan 0 and 165
//     digVs = 1.1 V;
//     DIGITAL.SetVohVol (DigPins, digVs, -digVs); 

//     DigPins  = "dig5";  // Just a test chan 0 and 165
//     digVs = 1.3 V;
//     DIGITAL.SetVohVol (DigPins, digVs, -digVs); 

//     DigPins  = "dig97";  // Just a test chan 0 and 165
//     digVs = 1.5 V;
//     DIGITAL.SetVohVol (DigPins, digVs, -digVs); 

//     DigPins  = "dig129";  // Just a test chan 0 and 165
//     digVs = 1.0 V;
//     DIGITAL.SetVohVol (DigPins, digVs, -digVs); 

////////////////////////////////////////////////////////////////////////////////

    DigPins  = "dig1";  // Just a test chan 0 and 165
    cout << "\n\n =================> dig1 <=====================\n" << endl;

    dbreak ("dig1 measure");
    SYS.DisconnectAll();
    resM1D.Resize(DigPins.GetNumPins(), SV_CONTENT_LOSE);
    resM1D = 0.0;
    CPMU.ClearMeasurements(DigPins);  // Clears OVI and stored values.

    dbreak ("dig1:     CPMU.Measure( DigPins, mtype, mmethod, force, cmax, cmin,");
    CPMU.Measure( DigPins, mtype, mmethod, force, cmax, cmin,
                  cseq, sdelay, mrange, mmode, nsamples, mdelay );


    dbreak (" dig1   CPMU.ReadMeasureAverage( DigPins, resM1D, digV)");
    CPMU.ReadMeasureAverage( DigPins, resM1D, digV);
    
    cout << "dig1 Measure results: " << resM1D << " Expecting: " << digV << endl;
    
    // Now do the same thing using the Measure/Read syntax
    
    dbreak ("dig5 measure");
    cout << "\n\n =================> dig5 <=====================\n" << endl;
    DigPins  = "dig5";  // Channels 5 and 6 should force Site loop
    SYS.DisconnectAll();
    CPMU.ClearMeasurements(DigPins);  // Clears OVI and stored values.
    dbreak ("dig5:     CPMU.Measure( DigPins, mtype, mmethod, force, cmax, cmin,");

    cmax = 1.2 V;
    cmin = -1.2 V;
    CPMU.Measure( DigPins, mtype, mmethod, force, cmax, cmin,
                  cseq, sdelay, mrange, mmode, nsamples, mdelay );

    resM1D.Resize(DigPins.GetNumPins(), SV_CONTENT_LOSE);
    resM1D = 0.0;

    dbreak ("dig5:     CPMU.ReadMeasureAverage( DigPins, res, digV);");
    CPMU.ReadMeasureAverage( DigPins, res, digV);
    cout << " Measure dig5 " << resM1D << "Should be: " << cmax << endl;

   
    dbreak ("dig97 measure");
    cout << "\n\n =================> dig97 <=====================\n" << endl;
    DigPins  = "dig97";  // Channels 8 and 129 should not force Site loop
    SYS.DisconnectAll();
    resM1D = 0.0;
    dbreak ("dig97:     CPMU.ForceI(DigPins, force);");
    CPMU.ForceI(DigPins, force);
    dbreak ("dig97:     CPMU.Measure( DigPins, mtype, mmethod, force, cmax, cmin,");
    CPMU.Measure( DigPins, mtype, mmethod, force, cmax, cmin,
                  cseq, sdelay, mrange, mmode, nsamples, mdelay );

    resM1D.Resize(DigPins.GetNumPins(), SV_CONTENT_LOSE);
    dbreak ("dig97:     CPMU.ReadMeasureAverage( DigPins, resM1D, digV);");
    CPMU.ReadMeasureAverage( DigPins, resM1D, digV);
    cout << " Measure dig97 " << resM1D << endl;


    // Channels 5 and 6  and 168 and 180 should force site loop and 2nd pins
    // should join in.
    dbreak ("dig5 + dig129 measure");
    cout << "\n\n =================> dig5 + dig129 <=====================\n" << endl;
    DigPins  = "dig5 + dig129";  

    SYS.DisconnectAll();
    CPMU.Gate(DigPins, VI_GATE_ON);
    dbreak ("dig5 + dig129:     CPMU.ForceV(DigPins, force2);");
    CPMU.ForceV(DigPins, force2);
    dbreak ("dig5 + dig129:     CPMU.Measure( DigPins, mtype, mmethod, force2, cmax2, cmin2,");
    CPMU.Measure( DigPins, mtype, mmethod, force2, cmax2, cmin2,
                  cseq, sdelay, mrange2, mmode, nsamples2, mdelay2 );

    numpins = DigPins.GetNumPins();
    resM1D.Resize(numpins, SV_CONTENT_LOSE);
    digV.Resize(numpins, SV_CONTENT_LOSE);
    digV = 0 V;

    dbreak ("dig5 + dig129:     CPMU.ReadMeasureAverage( DigPins, resM1D, digV);");
    CPMU.ReadMeasureAverage( DigPins, resM1D, digV);
    cout << " Measure dig5  + dig129 " << resM1D << endl;

    // Channels 5, 6, 8, 97, 98 and 129 should force site loop and 3rd pins
    // should join first group
    dbreak ("dig5 + dig97 + dig129 measure");
    cout << "\n\n =================> dig5 + dig97 + dig129 <=====================\n" << endl;
    DigPins  = "dig5 + dig97 + dig129";  

    SYS.DisconnectAll();
    CPMU.Gate(DigPins, VI_GATE_ON);
    dbreak ("dig5 + dig97 + dig129:     CPMU.ForceV(DigPins, force3);");
    CPMU.ForceV(DigPins, force3);
    dbreak ("dig5 + dig97 + dig129:     CPMU.Measure( DigPins, mtype, mmethod, force3, cmax3, cmin3,");

    FloatM tmpCmax(1.2);
    cmax3.SetValue(0, tmpCmax);
    cmax3.SetValue(1, FloatM(1.45 V));
    cmax3.SetValue(2, FloatM(1.6 V));
    CPMU.Measure( DigPins, mtype, mmethod, force3, cmax3, cmin3,
                  cseq, sdelay, mrange3, mmode, nsamples3, mdelay3 );

    numpins = DigPins.GetNumPins();
    resM1D.Resize(numpins, SV_CONTENT_LOSE);
    digV.Resize(numpins, SV_CONTENT_LOSE);
    digV = 0 V;

    dbreak ("dig5 + dig97 + dig129:     CPMU.ReadMeasureAverage( DigPins, resM1D, digV);");
    CPMU.ReadMeasureAverage( DigPins, resM1D, digV);
    cout << " Measure dig5 + dig97 + dig129 " << resM1D << endl;

    }

TEST (MeasureITest)
    {
    dbreak("MeasureITest");

    dcout << "\n\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;
    dcout << "%%%%%%%%%%%% Measure I Test %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;
    dcout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl;

    PinM DigPins;
    DigPins  = "dig1";
    PinM OviPins;
    OviPins  = "Ovi1";
    FloatM1D res;
    FloatM1D resM1D(6, 0.0);
    FloatM digV (1 V);
    FloatM digI (10 uA);
    FloatM cpmuVclamps (1.75 V);
    FloatM cpmuIclamps (7 mA);
 
    VIForceMeasureTypeM   mtype (VI_FORCE_V_MEASURE_I);
    MeasureMethodS        mmethod (MEASURE_PARALLEL);
    FloatM                force (0.9 V);
    FloatM                cmax (7 mA);
    FloatM                cmin (-7 mA);
    VIConnectSequenceM    cseq (VI_BREAK_BEFORE_MAKE);
    FloatS                sdelay (2 msec);
    FloatM                mrange (0.0);
    VIMeasureModeM        mmode ( VI_MEASURE_AVERAGE);
    UnsignedM             nsamples (1);
    FloatM                mdelay (10 usec);
    FloatM                accuracy (0.004);

    SYS.DisconnectAll();
    CPMU.Initialize(DigPins);  
    DIGITAL.Initialize(DigPins);

    CPMU.SetMeasureDelay(DigPins, 5.04e-6);
    CPMU.SetMeasureSamples(DigPins, 1);

    DIGITAL.Connect(DigPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(DigPins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetLoadMode(DigPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (DigPins, digV, -digV); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetVohVol (DigPins, digV, -digV); //low is -1V - that's what we will measure with OVI
    DIGITAL.SetIohIol (DigPins, -digI, digI, 2); 
    DIGITAL.SetVchVcl (DigPins, 6, -2); 
    CPMU.SetClampsV(DigPins, cpmuVclamps, -cpmuVclamps);
    CPMU.ForceI(DigPins, .0005); // Put it in FI-MV mode with some small current
    CPMU.SetMeasureVRange(DigPins, 2 V);
    
    dcout <<"CPMU.Connect (DigPins, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED, TestPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);\n" << endl;
    CPMU.Connect(DigPins);
    
    CPMU.Gate(DigPins, VI_GATE_ON);
    CPMU.InitializeMeasure (DigPins);
    TIME.Wait(0.1);

    // Measuring V first just to make sure connect etc is right.

    CPMU.MeasureVAverage(DigPins, res, 1.0);
    dcout << "Measure average 1 - Checking" << res << " against 1.0" << endl;
    CHECK_CLOSE (1.0, res, 0.1);


    dbreak("MeasureI"); 

   // Switch to Force V measure I
    CPMU.Gate(DigPins, VI_GATE_OFF_LOZ);
    CPMU.InitializeMeasure (DigPins);
    CPMU.ForceV(DigPins, 1.10 V); // Put it in FV-MI mode
    CPMU.SetMeasureDelay(DigPins, 20 usec);
    CPMU.SetMeasureSamples(DigPins, 1);
    CPMU.SetClampsI(DigPins, 0.007, -0.007);
    CPMU.SetMeasureIRange(DigPins, 2 mA);
    CPMU.Gate(DigPins, VI_GATE_ON);
    TIME.Wait(0.5);

    res = 0.0;
    CPMU.MeasureIAverage(DigPins, res, 1.9 mA);
    dcout << "Measure I average 1 - Checking" << res << " against 1.9 mA" << endl;
    CHECK_CLOSE (1.9 mA, res, accuracy);

    CPMU.ForceV(DigPins, 0.90 V); // Put it in FV-MI mode
    TIME.Wait(0.1);

    res = 0.0;
    CPMU.MeasureIAverage(DigPins, res, -1.9 mA);
    dcout << "Measure I average 1 - Checking" << res << " against -1.9 mA" << endl;
    CHECK_CLOSE (-1.9 mA, res, accuracy);

    // MEASURE 6 SAMPLES

    CPMU.SetMeasureSamples(DigPins, 6);
    CPMU.MeasureISamples(DigPins, resM1D, -1.95 mA);
    dcout << "Measure I Samples 6 - Checking" << resM1D << " against 1.9 mA " << endl;
    CHECK_CLOSE (-1.9 mA, resM1D,  0.2 mA);
    TIME.Wait(0.1);

    // Now do the same thing using the Measure/Read syntax

    CPMU.Measure( DigPins, VI_FORCE_V_MEASURE_I, MEASURE_PARALLEL, force, cmax, cmin,
                  VI_MAKE_BEFORE_BREAK, 2 msec, 5 mA, VI_MEASURE_AVERAGE, nsamples, mdelay );
    CPMU.ReadMeasureAverage( DigPins, res, -1.95 mA);
    dcout << "Read Measure average 1 - Checking" << res << " against " << -1.95 mA << endl;
    CHECK_CLOSE (-1.9 mA, res, 0.2 mA );
    TIME.Wait(0.1);
    nsamples = 6;

    CPMU.Measure( DigPins, VI_FORCE_V_MEASURE_I, MEASURE_PARALLEL, force, cmax, cmin,
                  VI_MAKE_BEFORE_BREAK, 2 msec, 5 mA, VI_MEASURE_AVERAGE, nsamples, mdelay );
    CPMU.ReadMeasureAverage( DigPins, res, -1.95 mA);
    dcout << "Read Measure average 6 - Checking" << res << " against " << -1.95 mA << endl;
    CHECK_CLOSE (-1.9 mA, res, 0.2 mA);
    TIME.Wait(0.1);


    // Need to submit an SPR to fix this

//     CPMU.Measure( DigPins, VI_FORCE_V_MEASURE_I, MEASURE_PARALLEL, force, cmax, cmin,
//                   VI_MAKE_BEFORE_BREAK, 2 msec, 5 mA, VI_MEASURE_AVERAGE, nsamples, mdelay );
//     CPMU.ReadMeasureSamples( DigPins, resM1D, -1.95 mA);
//     dcout << "Read Measure samples 6 - Checking" << resM1D << " against " << -1.95 mA << endl;
//     CHECK_CLOSE (-1.9 mA, resM1D, 0.2 mA);
//     TIME.Wait(0.1);

    CPMU.Disconnect(DigPins);
    
    // After Disconnect measurement should be 0

    CPMU.MeasureIAverage(DigPins, res, 0);
    dcout << "Checking " << res << " against 0" << endl;
    CHECK_CLOSE (0, res, 0.0001);
    }

TEST (ConnectGetSet)
    {
    dbreak("ConnectGetSet");

    PinM pinM = "dig1";
    PinML pin2ML = "dig1+dig2";
    PinM oviPin = "Ovi1";

    SYSConnectPathS OVIPath, DIGPath;
    SYSConnectModeS OVIMode, DIGMode;

    ConnectStateM1D cstate(1, CONNECT_OFF);

    SYS.DisconnectAll();
    
    // Assign Path values
    OVIPath = SYS_PATH_INSTRUMENT;
    DIGPath = SYS_PATH_DUT;

    // Assign Mode values
    OVIMode = SYS_VI_MODE_LOCAL;
    DIGMode = SYS_DIGITAL_MODE_SE_SHORTED;

    dcout << " Connecting ... " << pinM << endl;
    CPMU.Connect(pinM);
    cstate = CPMU.GetConnectState(pinM);
    CHECK (cstate == CONNECT_ON);
    dcout << "Connect state (should be connected):  " << cstate << "  " << pinM << endl;

    CPMU.Disconnect(pinM);
    cstate = CPMU.GetConnectState(pinM);
    CHECK(cstate == CONNECT_OFF);
    dcout << "Connect state (should be disconnected):  " << cstate << "  " << pinM << endl;


    if (MultipinConnectWorking)
        {
        dcout << " Connecting ... " << pin2ML << endl;
        CPMU.Connect(pin2ML);
        dcout << " Done Connecting.... \n" << endl;
        
        cstate = CPMU.GetConnectState(pin2ML);
        CHECK (cstate == CONNECT_ON);
        dcout << "Connect state (should be connected):  " << cstate << "  " << pin2ML << endl;
        
        CPMU.Disconnect(pin2ML);
        
        cstate = CPMU.GetConnectState(pin2ML);
        CHECK(cstate == CONNECT_OFF);
        dcout << "Connect state (should be disconnected):  " << cstate << "  " << pin2ML << endl;
        }
    }




TEST(GateGetSet)
    {
    dbreak("GateGetSet");
    
    if( isSimulating() ) 
        {
        PinM pinM = "dig1";
        PinML pinML = "dig1";
        PinML pinML2 = "dig1+dig2";
        VIGateStateM1D resM1D, res2M1D;
        VIGateStateM1D gateM1D(1, VI_GATE_ON);
        VIGateStateM1D gate2M1D(pinML2.GetNumPins(), VI_GATE_ON);
        
        dcout << "\n\nCPMU [GateGetSet]: Testing pins: " << pinML << endl;
        CPMU.Gate(pinML, gateM1D);
        resM1D = CPMU.GetGateState(pinML);
        dcout << "Checking " << resM1D << " against " << gateM1D << endl;
        CHECK(resM1D == gateM1D);

        // pin name testing
        CPMU.Gate(pinM, gateM1D);
        resM1D = CPMU.GetGateState(pinM);
        dcout << "Checking " << resM1D << " against " << gateM1D << endl;
        CHECK(resM1D == gateM1D);

        //multisite checking
        gate2M1D[SITE_1] = VI_GATE_OFF_LOZ;
        CPMU.Gate(pinML2, gate2M1D);
        res2M1D = CPMU.GetGateState(pinML2);
        dcout << "Checking " << res2M1D << " against " << gate2M1D << endl;
        CHECK(res2M1D == gate2M1D);
        
        gate2M1D = VI_GATE_OFF_LOZ;
        CPMU.Gate(pinML2, gate2M1D);
        res2M1D = CPMU.GetGateState(pinML2);
        dcout << "Checking " << res2M1D << " against " << gate2M1D << endl;
        CHECK(res2M1D == gate2M1D);
        
        //multipin testing
        gate2M1D = VI_GATE_ON;
        CPMU.Gate(pinML2, gate2M1D);
        res2M1D = CPMU.GetGateState(pinML2);
        dcout << "Checking " << res2M1D << " against " << gate2M1D << endl;
        CHECK(res2M1D == gate2M1D);
        
        gate2M1D = VI_GATE_OFF_LOZ;
        CPMU.Gate(pinML2, gate2M1D);
        res2M1D = CPMU.GetGateState(pinML2);
        dcout << "Checking " << res2M1D << " against " << gate2M1D << endl;
        CHECK(res2M1D == gate2M1D);
        }
    }



TEST(SwitchModeGetSet)
    {
    dbreak("SwitchModeGetSet");
    
    PinML pinML = "dig1"; //digital chan 1,194,3 and 195
    dcout << "\n\nCPMU [SwitchModeGetSet]: Testing pins: " << pinML << endl;
    VISwitchModeM1D switchModeM1D(1, VI_SWITCH_AUTO);
    CPMU.SetSwitchMode(pinML, switchModeM1D);
    VISwitchModeM1D resM1D = CPMU.GetSwitchMode(pinML);
    dcout << "Checking " << resM1D << " against " << switchModeM1D << endl;
    CHECK(resM1D == switchModeM1D);
    
    switchModeM1D = VI_SWITCH_HOT;
    CPMU.SetSwitchMode(pinML, switchModeM1D);
    resM1D = CPMU.GetSwitchMode(pinML);
    dcout << "Checking " << resM1D << " against " << switchModeM1D << endl;
    CHECK(switchModeM1D == resM1D);
    }


TEST(ConstraintsGet)
    {
    dbreak("ConstraintsGet");
    
    PinML pinML = "Ovi1"; //digital chan 1,194,3 and 195
    PinML cpinML = "dig1";
    PinML cpin3ML = "dig3";
    
    int pinnum = pinML.GetNumPins();
    FloatS1D minFloat(pinnum), maxFloat(pinnum), testFloat(pinnum);
    UnsignedS1D minUnsigned(pinnum), maxUnsigned(pinnum);
    UnsignedS1D minInt(pinnum), maxInt(pinnum);
    FloatS MaxV(16.0);
    FloatS MinV(-16.0);
    FloatS TolV(0.001);
    FloatS testAcc(0.0001);
    
    dcout << "\n\nCPMU [ConstraintsGet]: Testing pins: " << pinML << endl;
    
    
    VI.GetConstraints (pinML, VI_CONSTR_VFORCE, maxFloat, minFloat);
    dcout << "\n\nVI_CONSTR_VFORCE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  16);
    CHECK (minFloat == -16);
    
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_VFORCE, maxFloat, minFloat);
    dcout << "CPMU_CONSTR_VFORCE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  16);
    CHECK (minFloat == -16);
    
    CPMU.GetConstraints (cpin3ML, CPMU_CONSTR_VFORCE, maxFloat, minFloat);
    dcout << "CPMU3_CONSTR_VFORCE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1);
    CHECK (minFloat == -0.9);
    

    VI.GetConstraints (pinML, VI_CONSTR_IFORCE, maxFloat, minFloat);
    dcout << "\n\nVI_CONSTR_IFORCE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);
    
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_IFORCE, maxFloat, minFloat);
    dcout << "CPMU_CONSTR_IFORCE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);
    
    CPMU.GetConstraints (cpin3ML, CPMU_CONSTR_IFORCE, maxFloat, minFloat);
    dcout << "CPMU3_CONSTR_IFORCE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1.23 mA);
    CHECK (minFloat == -3.45 mA);
    

    VI.GetConstraints (pinML, VI_CONSTR_VCLAMP_MIN, maxFloat, minFloat);
    dcout << "\n\nVI_CONSTR_VCLAMP_MIN: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);
    
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_VCLAMP_MIN, maxFloat, minFloat);
    dcout << "CPMU_CONSTR_VCLAMP_MIN: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  16 V);
    CHECK (minFloat == -16 V);
    
    CPMU.GetConstraints (cpin3ML, CPMU_CONSTR_VCLAMP_MIN, maxFloat, minFloat);
    dcout << "CPMU3_CONSTR_VCLAMP_MIN: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1);
    CHECK (minFloat == -0.9);
    

    VI.GetConstraints (pinML, VI_CONSTR_VCLAMP_MAX, maxFloat, minFloat);
    dcout << "\n\nVI_CONSTR_VCLAMP_MAX: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);
    
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_VCLAMP_MAX, maxFloat, minFloat);
    dcout << "CPMU_CONSTR_VCLAMP_MAX: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);
    
    CPMU.GetConstraints (cpin3ML, CPMU_CONSTR_VCLAMP_MAX, maxFloat, minFloat);
    dcout << "CPMU3_CONSTR_VCLAMP_MAX: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1);
    CHECK (minFloat == -0.9);
    
    
    VI.GetConstraints (pinML, VI_CONSTR_ICLAMP_MIN, maxFloat, minFloat);
    dcout << "\n\nVI_CONSTR_ICLAMP_MIN: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);
    
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_ICLAMP_MIN, maxFloat, minFloat);
    dcout << "CPMU_CONSTR_ICLAMP_MIN: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  0.0);
    CHECK (minFloat == -1.0);
    
    CPMU.GetConstraints (cpin3ML, CPMU_CONSTR_ICLAMP_MIN, maxFloat, minFloat);
    dcout << "CPMU3_CONSTR_ICLAMP_MIN: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat == 0.0);
    CHECK (minFloat == -3.45 mA);
    
    
    VI.GetConstraints (pinML, VI_CONSTR_ICLAMP_MAX, maxFloat, minFloat);
    dcout << "\n\nVI_CONSTR_ICLAMP_MAX: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);
    
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_ICLAMP_MAX, maxFloat, minFloat);
    dcout << "CPMU_CONSTR_ICLAMP_MAX: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == 0.0);
    
    CPMU.GetConstraints (cpin3ML, CPMU_CONSTR_ICLAMP_MAX, maxFloat, minFloat);
    dcout << "CPMU3_CONSTR_ICLAMP_MAX: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1.23 mA);
    CHECK (minFloat == 0.0);
    

    VI.GetConstraints (pinML, VI_CONSTR_VMEASURE, maxFloat, minFloat);
    dcout << "\n\nVI_CONSTR_VMEASURE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_VMEASURE, maxFloat, minFloat);
    dcout << "CPMU_CONSTR_VMEASURE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);
    
    VI.GetConstraints (pinML, VI_CONSTR_IMEASURE, maxFloat, minFloat);
    dcout << "\n\nVI_CONSTR_IMEASURE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_IMEASURE, maxFloat, minFloat);
    dcout << "CPMU_CONSTR_IMEASURE: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);
    
    VI.GetConstraints (pinML, VI_CONSTR_MEASURE_SAMPLES, maxUnsigned, minUnsigned);
    dcout << "\n\nVI_CONSTR_MEASURE_SAMPLES: \tMax   " << maxUnsigned << "   \tMin " << minUnsigned << endl;
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_MEASURE_SAMPLES, maxUnsigned, minUnsigned);
    dcout << "CPMU_CONSTR_MEASURE_SAMPLES: \tMax   " << maxUnsigned << "   \tMin " << minUnsigned << endl;
    CHECK (maxUnsigned ==  4096);
    CHECK (minUnsigned == 1);
    
    VI.GetConstraints (pinML, VI_CONSTR_MEASURE_DELAY, maxFloat, minFloat);
    dcout << "\n\nVI_CONSTR_MEASURE_DELAY: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    CPMU.GetConstraints (cpinML, CPMU_CONSTR_MEASURE_DELAY, maxFloat, minFloat);
    dcout << "CPMU_CONSTR_MEASURE_DELAY: \tMax   " << maxFloat << "   \tMin " << minFloat << endl;
    testFloat = 0.0078678;
    testAcc = 0.00001;
    CHECK_CLOSE (maxFloat, testFloat, testAcc);
    testFloat = 5.04e-06;
    testAcc = 1.0e-7;
    CHECK_CLOSE (minFloat, testFloat, testAcc);
    }


TEST(ForceVGetSet)
    {
    dbreak("ForceVGetSet");
    
    PinML pinML = "dig1"; 
    PinML pin3ML = "dig3"; 
    FloatM1D valM1D(1, 2.12);
    FloatM1D rngM1D(1, 12.12);
    dcout << "\n\nCPMU [ForceVGetSet]: Testing pins: " << pinML << endl;
    
    CPMU.ForceV(pinML, valM1D);
    
    //Get force V
    FloatM1D resM1D = CPMU.GetForceV(pinML);
    dcout << "Checking " << resM1D << " against " << valM1D << endl;
    CHECK(resM1D == valM1D);
    
    //Get force Range
    resM1D = CPMU.GetForceVRange(pinML);
    dcout << "force V range: " << resM1D <<endl; 
    dcout << "Checking " << resM1D << " against 16 " << endl;
    CHECK(resM1D == 16);
    
    dcout << "============ multisite =================\n" << endl;
    
    // multisite testing
    valM1D = 1.0;
    valM1D[SITE_1] = 1.3;
    
    CPMU.ForceV(pinML, valM1D);
    resM1D = CPMU.GetForceV(pinML);
    dcout << "Checking " << resM1D << " against " << valM1D << endl;
    CHECK(resM1D == valM1D);
    
    //Get force Range
    resM1D = CPMU.GetForceVRange(pinML);
    dcout << "Checking " << resM1D << " against 16 " << endl;
    CHECK(resM1D == 16);
    
    dcout << "============ User Constraints =================\n" << endl;

    // There are no checks here, only that the appropriate error messages get
    // generated.

    valM1D = 12.12;
    CPMU.ForceV(pin3ML, valM1D);
    
    valM1D = .23 V;  // Within range
    CPMU.ForceV(pin3ML, valM1D);

    CPMU.ForceV(pin3ML, valM1D, rngM1D);

    valM1D = -1.12;
    CPMU.ForceV(pin3ML, valM1D);
    
    valM1D = -0.23 V;  // Within range
    CPMU.ForceV(pin3ML, valM1D);

    rngM1D = -1 V;
    CPMU.ForceV(pin3ML, valM1D, rngM1D);
    }


TEST(ForceIGetSet)
    {
    dbreak("ForceIGetSet");
    
    // Checking Force I
    PinML pinML = "dig1";
    PinML pin3ML = "dig3";
    PinML opinML = "Ovi1"; //ovi chan 1,2
    int pinnum = pinML.GetNumPins();
    FloatM1D vcminM1D(pinnum, -1.0 V);
    FloatM1D vcmaxM1D(pinnum, 6.0 V);
    FloatM1D valM1D(pinnum,  0.4 mA);
    FloatM1D resM1D(pinnum, 0.0);
    FloatM1D rangeM1D(pinnum, 0.025);
    
    dcout << "\n\n****************************************\n" << endl;
    dcout << "CPMU [ForceIGetSet]: Testing pins:" << pinML << endl;
    
    CPMU.SetClampsV(pinML, vcmaxM1D, vcminM1D);
    CPMU.ForceI(pinML, valM1D);
    
    //Get force I
    resM1D = CPMU.GetForceI(pinML);
    dcout << "Checking " << resM1D << " against " << valM1D << endl;
    CHECK(resM1D == valM1D);
    
    // Checking Force I with range
    
    resM1D = CPMU.GetForceIRange(pinML);
    dcout << "force I range: " << resM1D <<endl; 
    dcout << "Checking " << resM1D << " against 0.5ma " << endl;
    CHECK(resM1D == 0.0005);
    
    valM1D = 0.020;
    dcout << "Forcing I with range\n" << endl;
    CPMU.ForceI(pinML, valM1D, rangeM1D);
    //Get force I
    resM1D = CPMU.GetForceI(pinML);
    dcout << "Checking " << resM1D << " against " << valM1D << endl;
    CHECK(resM1D == valM1D);
    
    rangeM1D = 0.05;
    //Get force Range
    resM1D = CPMU.GetForceIRange(pinML);
    dcout << "force I range: " << resM1D <<endl; 
    dcout << "Checking " << resM1D << " against " << rangeM1D << endl;
    CHECK(resM1D == rangeM1D);
    
    //multivalue testing
    valM1D = 0.2;
    valM1D[SITE_1] = 0.1;
    CPMU.ForceI(pinML, valM1D);
    resM1D = CPMU.GetForceI(pinML);
    dcout << "force I: " << resM1D <<endl; 
    dcout << resM1D <<endl; 
    CHECK(resM1D == valM1D);
    //Get force Range
    resM1D = CPMU.GetForceIRange(pinML);
    dcout << "force I range: " << resM1D <<endl; 
    CHECK(resM1D == 1.0);
    
    dcout << "============ User Constraints =================\n" << endl;

    // There are no checks here, only that the appropriate error messages get
    // generated.

    valM1D = 2 mA;
    CPMU.ForceI(pin3ML, valM1D);
    
    valM1D = 1 mA;  // Within range
    CPMU.ForceI(pin3ML, valM1D);

    rangeM1D = 3 mA;
    CPMU.ForceI(pin3ML, valM1D, rangeM1D);

    valM1D = -4 mA;
    CPMU.ForceI(pin3ML, valM1D);
    
    valM1D = -1 mA;  // Within range
    CPMU.ForceI(pin3ML, valM1D);

    rangeM1D = -3.55 mA;
    CPMU.ForceI(pin3ML, valM1D, rangeM1D);
    }


TEST(ForceClampsSetGet)
    {
    dbreak("ForceClampsSetGet");
    
    PinML pinM = "dig1"; 
    PinML pin3M = "dig3"; 
    VIForceTypeM1D forceType;
    BoolM1D ClampsSet(1, NO);
    FloatM1D forceV, forceVR, forceI, forceIR, clampImax, clampImin, clampVmax, clampVmin;
    
    dcout << "\n\nCPMU[ForceClampsSetGet]: Testing pins: " << pinM << endl;
    
    // Clamps get limited by measure range, so set measure range first.
    //        CPMU.Force(pinM, VI_FORCE_V, FORCEV, FORCEV, 0.05, 2.0, 2.0,VI_FORCE_APPLY); 
    
    int pinnum = pinM.GetNumPins();
    
    FloatM1D vfrc(pinnum, 1.72);
    FloatM1D vc(pinnum, 1.0);
    FloatM1D mr(pinnum, 0.05);
    FloatM1D ic(pinnum, 0.02);
    FloatM1D ifrc(pinnum, 0.0032);
    FloatM1D vmax (pinnum, 0.0);
    FloatM1D vmin (pinnum, 0.0);
    FloatM1D imax (pinnum, 0.0);
    FloatM1D imin (pinnum, 0.0);
    FloatM1D vrng (pinnum, 16.0 V);
    FloatM1D irng (pinnum, 5 mA);
    VIForceTypeS ft = VI_FORCE_V;
    VIForceControlS fc =    VI_FORCE_ENABLE;
    
    CPMU.Force(pinM, ft, vfrc, vfrc, mr, ic, -ic, fc);
    
    dcout << "Set vclamps to 2.0 iclamps to 0.02 because of validate issue\n" << endl;
    vmax = 2 V;
    vmin = -2 V;
    CPMU.SetClampsV  (pinM, vmax, vmin);
    
    imax = 20 mA;
    imin = -20 mA;
    CPMU.SetClampsI  (pinM, imax, imin);
    
    CHECK (CPMU.GetForceType(pinM) == VI_FORCE_V);// From previous test ?
    CHECK (CPMU.GetForceV(pinM)  == vfrc);         // From previous test ?
    CHECK (CPMU.GetForceVRange(pinM) == vrng);        // From previous test ?
    CHECK (CPMU.GetClampImax(pinM) == imax);
    CHECK (CPMU.GetClampImin(pinM) == imin);
    CHECK (CPMU.GetClampVmax(pinM) == vmax);
    CHECK (CPMU.GetClampVmin(pinM) == vmin);
    
    ifrc = 0.2 mA;
    irng = 0.5 mA;
    vc = 1.3 V;
    vmax = vc;
    vmin = -vc;
    
    if (DEBUG_FLAG)
        cout << "ForceI " << ifrc << " , range :" << irng << endl;
    
    CPMU.Force (pinM, VI_FORCE_I, ifrc, ifrc, vc);
    
    CHECK (CPMU.GetForceType(pinM) == VI_FORCE_I);// From previous test ?
    CHECK (CPMU.GetForceV(pinM)  == vfrc);         // From previous test ?
    CHECK (CPMU.GetForceVRange(pinM) == vrng);        // From previous test ?
    CHECK (CPMU.GetForceI(pinM) == ifrc);
    CHECK (CPMU.GetForceIRange(pinM) == irng);
    CHECK (CPMU.GetClampImax(pinM) == imax);
    CHECK (CPMU.GetClampImin(pinM) == imin);
    CHECK (CPMU.GetClampVmax(pinM) == vmax);
    CHECK (CPMU.GetClampVmin(pinM) == vmin);
    
    if (DEBUG_FLAG)
        printf("\n ForceV, val = 5.5, range 12.0, iclamp 0.0004\n");
    vfrc = 5.5 V;
    ic = 10 mA;
    imax = ic;
    imin = -ic;
    
    CPMU.Force    (pinM, VI_FORCE_V, vfrc,  vfrc, ic);
    
    CHECK (CPMU.GetForceType(pinM) == VI_FORCE_V);// From previous test ?
    CHECK (CPMU.GetForceV(pinM)  == vfrc);         // From previous test ?
    CHECK (CPMU.GetForceVRange(pinM) == vrng);        // From previous test ?
    CHECK (CPMU.GetForceI(pinM) == ifrc);
    CHECK (CPMU.GetForceIRange(pinM) == irng);
    CHECK (CPMU.GetClampImax(pinM) == imax);
    CHECK (CPMU.GetClampImin(pinM) == imin);
    CHECK (CPMU.GetClampVmax(pinM) == vmax);
    CHECK (CPMU.GetClampVmin(pinM) == vmin);
    
    if (DEBUG_FLAG)
        printf("\n ForceI, val = 0.023, range 0.05, vclamp 4\n");
    ifrc = 2.3 mA;
    irng = 5 mA;
    vmax = 4 V;
    vmin = -1.7;
    
    CPMU.Force    (pinM, VI_FORCE_I, ifrc, ifrc, vmax, vmin);
    
    CHECK (CPMU.GetForceType(pinM) == VI_FORCE_I);// From previous test ?
    CHECK (CPMU.GetForceV(pinM)  == vfrc);         // From previous test ?
    CHECK (CPMU.GetForceVRange(pinM) == vrng);        // From previous test ?
    CHECK (CPMU.GetForceI(pinM) == ifrc);
    CHECK (CPMU.GetForceIRange(pinM) == irng);
    CHECK (CPMU.GetClampImax(pinM) == imax);
    CHECK (CPMU.GetClampImin(pinM) == imin);
    CHECK (CPMU.GetClampVmax(pinM) == vmax);
    CHECK (CPMU.GetClampVmin(pinM) == vmin);
    
    if (DEBUG_FLAG)
        printf("\n SetClampsV, 5.2, -1.6\n");
    
    vmax = 5.2 V;
    vmin = -1.6 V;
    CPMU.SetClampsV   (pinM, vmax, vmin);
    
    CHECK (CPMU.GetForceType(pinM) == VI_FORCE_I);// From previous test ?
    CHECK (CPMU.GetForceV(pinM)  == vfrc);         // From previous test ?
    CHECK (CPMU.GetForceVRange(pinM) == vrng);        // From previous test ?
    CHECK (CPMU.GetForceI(pinM) == ifrc);
    CHECK (CPMU.GetForceIRange(pinM) == irng);
    CHECK (CPMU.GetClampImax(pinM) == imax);
    CHECK (CPMU.GetClampImin(pinM) == imin);
    CHECK (CPMU.GetClampVmax(pinM) == vmax);
    CHECK (CPMU.GetClampVmin(pinM) == vmin);
    
    if (DEBUG_FLAG)
        printf("\n ForceI, val = 0.014, range 0.014\n");
    ifrc = 14 mA;
    irng = 50 mA;
    CPMU.ForceI   (pinM, ifrc, ifrc);
    CHECK (CPMU.GetForceType(pinM) == VI_FORCE_I);// From previous test ?
    CHECK (CPMU.GetForceV(pinM)  == vfrc);         // From previous test ?
    CHECK (CPMU.GetForceVRange(pinM) == vrng);        // From previous test ?
    CHECK (CPMU.GetForceI(pinM) == ifrc);
    CHECK (CPMU.GetForceIRange(pinM) == irng);
    CHECK (CPMU.GetClampImax(pinM) == imax);
    CHECK (CPMU.GetClampImin(pinM) == imin);
    CHECK (CPMU.GetClampVmax(pinM) == vmax);
    CHECK (CPMU.GetClampVmin(pinM) == vmin);
    
    if (DEBUG_FLAG)
        printf("\n ForceV, val = 6.8\n");
    vfrc = 6.8 V;
    CPMU.ForceV   (pinM, vfrc);
    
    CHECK (CPMU.GetForceType(pinM) == VI_FORCE_V);// From previous test ?
    CHECK (CPMU.GetForceV(pinM)  == vfrc);         // From previous test ?
    CHECK (CPMU.GetForceVRange(pinM) == vrng);        // From previous test ?
    CHECK (CPMU.GetForceI(pinM) == ifrc);
    CHECK (CPMU.GetForceIRange(pinM) == irng);
    CHECK (CPMU.GetClampImax(pinM) == imax);
    CHECK (CPMU.GetClampImin(pinM) == imin);
    CHECK (CPMU.GetClampVmax(pinM) == vmax);
    CHECK (CPMU.GetClampVmin(pinM) == vmin);
    
    if (DEBUG_FLAG)
        printf("\n ForceI, val = 0.42\n");
    ifrc = 4.2 mA;
    irng = 5 mA;
    CPMU.ForceI   (pinM, ifrc);
    
    CHECK (CPMU.GetForceType(pinM) == VI_FORCE_I);// From previous test ?
    CHECK (CPMU.GetForceV(pinM)  == vfrc);         // From previous test ?
    CHECK (CPMU.GetForceVRange(pinM) == vrng);        // From previous test ?
    CHECK (CPMU.GetForceI(pinM) == ifrc);
    CHECK (CPMU.GetForceIRange(pinM) == irng);
    CHECK (CPMU.GetClampImax(pinM) == imax);
    CHECK (CPMU.GetClampImin(pinM) == imin);
    CHECK (CPMU.GetClampVmax(pinM) == vmax);
    CHECK (CPMU.GetClampVmin(pinM) == vmin);

    dcout << "============ User Constraints =================\n" << endl;

    // There are no checks here, only that the appropriate error messages get
    // generated.

    vmax = 0.9 V;     // Legal
    vmin = -1.0 V;    // Illegal
    CPMU.SetClampsV   (pin3M, vmax, vmin);
    CPMU.Force    (pinM, VI_FORCE_I, ifrc, ifrc, vmax, vmin);
    
    vmax = 2.9 V;     // Illegal
    vmin = -0.8 V;    // Legal
    CPMU.SetClampsV   (pin3M, vmax, vmin);
    CPMU.Force    (pinM, VI_FORCE_I, ifrc, ifrc, vmax, vmin);
    
    vmax = 2.9 V;     // Illegal
    vmin = -1.0 V;    // Illegal
    CPMU.SetClampsV   (pin3M, vmax, vmin);
    CPMU.Force    (pinM, VI_FORCE_I, ifrc, ifrc, vmax, vmin);
    

    imax = 1.1 mA;     // Legal
    imin = -4.0 mA ;    // Illegal
    CPMU.SetClampsI   (pin3M, imax, imin);
    CPMU.Force    (pinM, VI_FORCE_I, ifrc, ifrc, imax, imin);
    
    imax = 2.9 mA;     // Illegal
    imin = -0.8 mA;    // Legal
    CPMU.SetClampsI   (pin3M, imax, imin);
    CPMU.Force    (pinM, VI_FORCE_I, ifrc, ifrc, imax, imin);
    
    imax = 2.9 mA;     // Illegal
    imin = -4.0 mA;    // Illegal
    CPMU.SetClampsI   (pin3M, imax, imin);
    CPMU.Force    (pinM, VI_FORCE_I, ifrc, ifrc, imax, imin);
    
    }


#if MultipinConnectWorking

TEST(ForceClampsSetGetML)
    {   // Measure sets and gets to verify properties.
    dbreak("ForceClampsSetGetML");
    
    // No hardware required.
    PinML pinM   = "dig1_194";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    
    BoolM1D x50 = CPMU.SetClampsI  (pinM, 0.004);
    BoolM1D x51 = CPMU.SetClampsI  (pinM, 0.04, -0.04);
    BoolM1D x52 = CPMU.SetClampsV  (pinM, 2.0, -2.0);
    VIForceTypeM1D forceType = CPMU.GetForceType(pinM);
    FloatM1D forceV  = CPMU.GetForceV       (pinM);
    FloatM1D forceVR = CPMU.GetForceVRange  (pinM);
    FloatM1D forceI  = CPMU.GetForceI       (pinM);
    FloatM1D forceIR = CPMU.GetForceIRange  (pinM);
    FloatM1D clampImax = CPMU.GetClampImax    (pinM);
    FloatM1D clampImin = CPMU.GetClampImin    (pinM);
    FloatM1D clampVmax = CPMU.GetClampVmax    (pinM);
    FloatM1D clampVmin = CPMU.GetClampVmin    (pinM);
    CHECK (forceType == VI_FORCE_I);// From previouse test ?
    CHECK (forceV  == 6.8);         // From previouse test ?
    CHECK (forceVR == 16.0);        // From previouse test ?
    CHECK (forceI  == 0.42);        // From previouse test ?
    CHECK (forceIR == 1.0);         // From previouse test ?
    CHECK (clampImax == 0.04);
    CHECK (clampImin == -0.04);
    CHECK (clampVmax == 2.0);
    CHECK (clampVmin == -2.0);

    CPMU.ForceI   (pinM, 0.44, 0.50);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampImax = CPMU.GetClampImax    (pinM);
    clampImin = CPMU.GetClampImin    (pinM);
    clampVmax = CPMU.GetClampVmax    (pinM);
    clampVmin = CPMU.GetClampVmin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampImax == 0.04);
    CHECK (clampImin == -0.04);
    CHECK (clampVmax == 2.0);
    CHECK (clampVmin == -2.0);

    // Force Execute
    CPMU.Force    (pinM, VI_FORCE_V, 5.5,  12.0, 0.0004);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampImax = CPMU.GetClampImax    (pinM);
    clampImin = CPMU.GetClampImin    (pinM);
    clampVmax = CPMU.GetClampVmax    (pinM);
    clampVmin = CPMU.GetClampVmin    (pinM);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 5.5);
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);     // From previouse test ?
    CHECK (forceIR == 1.0);
    CHECK (clampImax == 0.0004);
    CHECK (clampImin == -0.0004);
    CHECK (clampVmax == 2.0);
    CHECK (clampVmin == -2.0);

    CPMU.Force    (pinM, VI_FORCE_I, 0.023, 0.05, 4, -4);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampImax = CPMU.GetClampImax    (pinM);
    clampImin = CPMU.GetClampImin    (pinM);
    clampVmax = CPMU.GetClampVmax    (pinM);
    clampVmin = CPMU.GetClampVmin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 5.5);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampImax == 0.0004);
    CHECK (clampImin == -0.0004);
    CHECK (clampVmax == 4.0);
    CHECK (clampVmin == -4.0);

    CPMU.ForceV   (pinM, 6.6,  13.0);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampImax = CPMU.GetClampImax    (pinM);
    clampImin = CPMU.GetClampImin    (pinM);
    clampVmax = CPMU.GetClampVmax    (pinM);
    clampVmin = CPMU.GetClampVmin    (pinM);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampImax == 0.0004);
    CHECK (clampImin == -0.0004);
    CHECK (clampVmax == 4.0);
    CHECK (clampVmin == -4.0);

    CPMU.ForceI   (pinM, 0.44, 0.44);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampImax = CPMU.GetClampImax    (pinM);
    clampImin = CPMU.GetClampImin    (pinM);
    clampVmax = CPMU.GetClampVmax    (pinM);
    clampVmin = CPMU.GetClampVmin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampImax == 0.0004);
    CHECK (clampImin == -0.0004);
    CHECK (clampVmax == 4.0);
    CHECK (clampVmin == -4.0);

    CPMU.ForceV   (pinM, 6.8);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampImax = CPMU.GetClampImax    (pinM);
    clampImin = CPMU.GetClampImin    (pinM);
    clampVmax = CPMU.GetClampVmax    (pinM);
    clampVmin = CPMU.GetClampVmin    (pinM);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampImax == 0.0004);
    CHECK (clampImin == -0.0004);
    CHECK (clampVmax == 4.0);
    CHECK (clampVmin == -4.0);

    CPMU.ForceI   (pinM, 0.42);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampImax = CPMU.GetClampImax    (pinM);
    clampImin = CPMU.GetClampImin    (pinM);
    clampVmax = CPMU.GetClampVmax    (pinM);
    clampVmin = CPMU.GetClampVmin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.42);
    CHECK (forceIR == 1.0);
    CHECK (clampImax == 0.0004);
    CHECK (clampImin == -0.0004);
    CHECK (clampVmax == 4.0);
    CHECK (clampVmin == -4.0);

}
#endif


TEST(MeasureInvalidGetSet)
    {
    dbreak("MeasureInvalidGetSet");
    
    PinML pinML = "dig1";
    FloatM1D MInvalidM1D(1, 3.333);
    
    dcout << "\n\nCPMU [MeasureInvalidGetSet]: Testing pins: " << pinML << endl;
    
    CPMU.SetInvalidMeasureValue(pinML, MInvalidM1D);
    FloatM1D resM1D = CPMU.GetInvalidMeasureValue(pinML);
    dcout << "Checking " << resM1D << " against " << MInvalidM1D << endl;
    CHECK(resM1D == MInvalidM1D);
    
    //multisite testing
    MInvalidM1D = 4.333;
    MInvalidM1D[SITE_1] = 4.444;
    CPMU.SetInvalidMeasureValue(pinML, MInvalidM1D);
    resM1D = CPMU.GetInvalidMeasureValue(pinML);
    dcout << "Checking " << resM1D << " against " << MInvalidM1D << endl;
    CHECK(resM1D == MInvalidM1D);
    }


TEST(MeasureVRangeGetSet)
    {
    dbreak("MeasureVRangeGetSet");
    
    PinML pinML = "dig1";
    FloatM1D MVRangeM1D(1, 3.333);
    
    dcout << "\n\nCPMU [MeasureVRangeGetSet]: Testing pins: " << pinML << endl;
    
    CPMU.SetMeasureVRange(pinML, MVRangeM1D);
    FloatM1D resM1D = CPMU.GetMeasureVRange(pinML);
    dcout << "Checking " << resM1D << " against " << 16 V << endl;
    CHECK(resM1D == 16 );
    
    //multisite testing
    MVRangeM1D = 4.222;
    MVRangeM1D[SITE_1] = 4.444;
    CPMU.SetMeasureVRange(pinML, MVRangeM1D);
    resM1D = CPMU.GetMeasureVRange(pinML);
    dcout << "Checking " << resM1D << " against " << 16 V << endl;
    CHECK(resM1D == 16 );
    }

TEST(MeasureIRangeGetSet)
    {
    dbreak("MeasureIRangeGetSet");
    
    PinML pinML = "dig1";
    FloatM1D MIRangeM1D(1, 0.00333);
    FloatM1D valM1D(1, 2.12);
    
    CPMU.ForceV(pinML, valM1D);
    
    dcout << "\n\nCPMU [MeasureIRangeGetSet]: Testing pins: " << pinML << endl;

    
    CPMU.SetMeasureIRange(pinML, MIRangeM1D);
    FloatM1D resM1D = CPMU.GetMeasureIRange(pinML);
    dcout << "Checking " << resM1D << " against " << 5 mA << endl;
    CHECK(resM1D == 5 mA);
    
    //multisite testing
    MIRangeM1D = 0.00333;
    MIRangeM1D[SITE_1] = 0.00444;
    CPMU.SetMeasureIRange(pinML, MIRangeM1D);
    resM1D = CPMU.GetMeasureIRange(pinML);
    dcout << "Checking " << resM1D << " against " << 5 mA << endl;
    CHECK(resM1D == 5 mA);
    }


TEST(MeasureSamplesGetSet)
    {
    dbreak("MeasureSamplesGetSet");
    
    PinML pinML = "dig1";
    UnsignedM1D MSamplesM1D(1, 33);
    
    dcout << "\n\nCPMU [MeasureSamplesGetSet]: Testing pins: " << pinML << endl;
    
    CPMU.SetMeasureSamples(pinML, MSamplesM1D);
    UnsignedM1D resM1D = CPMU.GetMeasureSamples(pinML);
    dcout << "Checking " << resM1D << " against " << MSamplesM1D << endl;
    CHECK(resM1D == MSamplesM1D);
    
    //multisite testing
    MSamplesM1D = 33;
    MSamplesM1D[SITE_1] = 44;
    CPMU.SetMeasureSamples(pinML, MSamplesM1D);
    resM1D = CPMU.GetMeasureSamples(pinML);
    dcout << "Checking " << resM1D << " against " << MSamplesM1D << endl;
    CHECK(resM1D == MSamplesM1D);
    }

TEST(MeasureDelayGetSet)
    {
    dbreak("MeasureDelayGetSet");
    
    PinML pinML = "dig1";
    FloatM1D MDelayM1D(1, 0.00333);
    
    dcout << "\n\nCPMU [MeasureDelayGetSet]: Testing pins: " << pinML << endl;
    
    CPMU.SetMeasureDelay(pinML, MDelayM1D);
    FloatM1D resM1D = CPMU.GetMeasureDelay(pinML);
    dcout << "Checking " << resM1D << " against " << MDelayM1D << endl;
    CHECK(resM1D == MDelayM1D);
    
    //multisite testing
    MDelayM1D = 0.00343;
    MDelayM1D[SITE_1] = 0.00444;
    CPMU.SetMeasureDelay(pinML, MDelayM1D);
    resM1D = CPMU.GetMeasureDelay(pinML);
    dcout << "Checking " << resM1D << " against " << MDelayM1D << endl;
    CHECK(resM1D == MDelayM1D);
    
    // Set the delay to UTL_VOID
    FloatM1D MDelay2M1D(1, UTL_VOID);
    MDelayM1D = 0.00000504;                      // Minimum delay
    CPMU.SetMeasureDelay(pinML, MDelay2M1D);
    resM1D = CPMU.GetMeasureDelay(pinML);
    
    // UTL_VOID should set to minimum delay
    dcout << "Checking " << resM1D << " against " << MDelayM1D << endl;
    CHECK(resM1D == MDelayM1D);
    }


TEST(MeasureMethodGetSet)
    {
    dbreak("MeasureMethodGetSet");
    
    PinML pinML = "dig1";
    
    cout << "\n\nCPMU [MeasureMethodGetSet]: Testing pins: " << pinML << endl;
    
    MeasureMethodS MMethodS(MEASURE_SERIAL);
    CPMU.SetMeasureMethod(MMethodS);
    MeasureMethodS resS = CPMU.GetMeasureMethod();
    dcout << "Checking " << resS << " against " << MMethodS << endl;
    CHECK(resS == MMethodS);
    
    MMethodS = MEASURE_PARALLEL;
    CPMU.SetMeasureMethod(MMethodS);
    resS = CPMU.GetMeasureMethod();
    dcout << "Checking " << resS << " against " << MMethodS << endl;
    CHECK(resS == MMethodS);
    }


TEST(MeasureInitGetSet)
    {
    dbreak("MeasureInitGetSet");
    
    PinML pinML = "dig1";
    FloatM1D MInitM1D(1, 0.00000504);
    
    dcout << "\n\nCPMU [MeasureInitGetSet]: Testing pins: " << pinML << endl;
    
    CPMU.InitializeMeasure(pinML);
    
    FloatM1D resM1D = CPMU.GetInvalidMeasureValue(pinML);
    dcout << "Invalid Measure Value = " << resM1D << endl;
    CHECK (resM1D == 8589934592.0);
    
    resM1D = CPMU.GetMeasureVRange(pinML);
    dcout << "Measure V Range = " << resM1D << endl;
    CHECK (resM1D == 16 V);
    
    resM1D = CPMU.GetMeasureIRange(pinML);
    dcout << "Measure I Range = " << resM1D << endl;
    CHECK (resM1D == 1.0);
    
    resM1D = CPMU.GetMeasureSamples(pinML);
    dcout << "Measure Samples = " << resM1D << endl;
    CHECK (resM1D == 1.0);
    
    resM1D = CPMU.GetMeasureDelay(pinML);
    dcout << "Measure Delay = " << resM1D << endl;
    dcout << "Checking " << resM1D << " against " << MInitM1D << endl;
    CHECK_CLOSE (resM1D, MInitM1D, 0.0000005);
    
    MeasureMethodS resS = CPMU.GetMeasureMethod();
    dcout << "Measure Method = " << resS << endl;
    CHECK (resS == MEASURE_PARALLEL);
    
    VIMeasureTypeM1D resMT = CPMU.GetMeasureType(pinML);
    dcout << "Measure Type = " << resMT << endl;
    
    VIMeasureModeM1D resMM = CPMU.GetMeasureMode(pinML);
    dcout << "Measure Mode = " << resMM << endl;
    }


TEST(MeasureSetGet)
    {
    dbreak("MeasureSetGet");
    
    // Measure sets and gets to verify properties.
    
    PinML pinM = "dig1"; 
    VIForceTypeM1D forceType;
    BoolM1D ClampsSet(1, NO);
    int pinnum = pinM.GetNumPins();
    
    FloatM1D resM1D(pinnum);
    FloatM1D simM1D(pinnum, 1.1);
    
    const FloatM1D vfrc(pinnum, 2.12);
    const FloatM1D vc(pinnum, 2.0);
    const FloatM1D mr(pinnum, 0.05);
    const FloatM1D ic(pinnum, 20 mA);
    const FloatM1D ifrc(pinnum, 0.0032);
    VIForceTypeS ft = VI_FORCE_V;
    VIForceControlS fc =    VI_FORCE_ENABLE;
    
    dcout << "\n\nCPMU[MeasureSetGet]: Testing pins: " << pinM << endl;
    dcout << "Force to set the measure range.\n" << endl;
    CPMU.Force(pinM, ft, vfrc, vfrc, mr, ic, -ic, fc);
    
    dcout << "Set vclamps to 2.0 iclamps to 0.04\n" << endl;
    CPMU.SetClampsV  (pinM, 2.0, -2.0);
    CPMU.SetClampsI  (pinM, 20 mA);
    
    CPMU.ClearMeasurements (pinM);
    
    CPMU.MeasureVAverage(pinM, resM1D, simM1D);
    
    dcout << "MeasureVAverage value " << resM1D << "Sim value: " << simM1D << endl;
    
    
    CPMU.ClearMeasurements (pinM);
    
    UnsignedM num_samples = 10;
    
    CPMU.SetMeasureSamples (pinM, num_samples);
    
    FloatM2D resM2D(pinnum, 10, 0.0);
    
    CPMU.MeasureVSamples(pinM, resM2D, simM1D);
    
    dcout << "MeasureVSamples value " << resM2D << "Sim value: " << simM1D << endl;
    
    // MEASURE I
    
    CPMU.ClearMeasurements (pinM);
    
    CPMU.MeasureIAverage(pinM, resM1D, simM1D);
    
    dcout << "MeasureIAverage value " << resM1D << "Sim value: " << simM1D << endl;
    
    
    CPMU.ClearMeasurements (pinM);
    
    resM1D = CPMU.GetMeasureSamples(pinM);
    
    CPMU.SetMeasureSamples (pinM, num_samples);
    
    resM2D = 0.0;
    
    CPMU.MeasureISamples(pinM, resM2D, simM1D);
    
    dcout << "MeasureISamples value " << resM2D << "Sim value: " << simM1D << endl;
    }



TEST(MeasureReadSetGet)
    {
    dbreak("MeasureReadSetGet");
    
    // Measure sets and gets to verify properties.
    // No hardware required.
    //    PinM pinM = "dig1_194";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinM = "dig1"; //digital chan 1,2,3 and 4
    BoolM1D ClampsSet(1, NO);
    
    int pinnum = pinM.GetNumPins();
    
    FloatM1D simM1D(pinnum, 1.1);
    
    FloatM1D    vfrc(pinnum, 1.93);
    FloatM1D    vc(pinnum, 2.0);
    FloatM1D    mr(pinnum, 0.05);
    FloatM1D    ic(pinnum, 2 mA);
    FloatM1D    ifrc(pinnum, 0.0032);
    FloatM1D    mdly(pinnum, 0.00002);
    FloatS    sdly = 0.00002;
    UnsignedM1D samples (pinnum, 10);
    
    VIForceMeasureTypeS fmt     (VI_FORCE_V_MEASURE_I);
    //MeasureMethodS        mm    = MEASURE_SERIAL;
    MeasureMethodS        mm    = MEASURE_PARALLEL;
    VIConnectSequenceS  cs      (VI_MAKE_BEFORE_BREAK);
    VIForceControlS       fc    = VI_FORCE_ENABLE;
    VIMeasureModeS      mmode   (VI_MEASURE_AVERAGE);
    
    
    dcout << "\n\nCPMU[MeasureReadSetGet]: Testing pins: " << pinM << endl;
    
    CPMU.Measure(pinM,      /* pin         */ 
                 fmt,       /* force type  */
                 mm,        /* meas method */ 
                 vfrc,      /* force value */ 
                 ic,        /* max i clamp */ 
                 -ic,       /* min i clamp */ 
                 cs,        /* conn seq    */ 
                 sdly,      /* Settling    */
                 mr,        /* meas i rng  */
                 mmode,     /* meas mode   */ 
                 samples,   /* samples     */
                 mdly);     /* Meas delay  */
    
    
    // Check everything we just set up
    VIMeasureTypeM1D resMT = CPMU.GetMeasureType(pinM);
    dcout << "\tCPMU.GetMeasureType = " << resMT << endl;
    CHECK (resMT == VI_MEASURE_I);
    
    VIForceTypeM1D forceType = CPMU.GetForceType(pinM);
    dcout << "\tCPMU.GetForceType = " << forceType << endl;
    CHECK (forceType == VI_FORCE_V);
    
    MeasureMethodS resMM = CPMU.GetMeasureMethod();
    dcout << "\tCPMU.GetMeasureMethod = " << resMM << endl;
    CHECK (resMM == MEASURE_PARALLEL);
    
    mm    = MEASURE_PARALLEL;
    CPMU.SetMeasureMethod(mm);
    resMM = CPMU.GetMeasureMethod();
    dcout << "\tCPMU.GetMeasureMethod = " << resMM << endl;
    CHECK (resMM == MEASURE_PARALLEL);

    FloatM1D forceV  = CPMU.GetForceV       (pinM);
    dcout << "\tCPMU.GetForceV = : " << forceV <<endl; 
    CHECK (forceV == 1.93);
    
    FloatM1D clampImax = CPMU.GetClampImax    (pinM);
    dcout << "\tCPMU.GetClampImax = : " << clampImax <<endl; 
    CHECK (clampImax == 2 mA);
    
    FloatM1D clampImin = CPMU.GetClampImin    (pinM);
    dcout << "\tCPMU.GetClampImin = : " << clampImin <<endl; 
    CHECK (clampImin == -2 mA);
    
    FloatM1D resM1D = CPMU.GetMeasureIRange(pinM);
    dcout << "\tCPMU.GetMeasureIRange = : " << resM1D <<endl; 
    CHECK (resM1D == 0.05);
    
    VIMeasureModeM1D resMMode = CPMU.GetMeasureMode(pinM);
    dcout << "\tCPMU.GetMeasureMode = : " << resMMode <<endl; 
    CHECK (resMMode == VI_MEASURE_AVERAGE);
    
    UnsignedM1D resMS = CPMU.GetMeasureSamples(pinM);
    dcout << "\tCPMU.GetMeasureSamples = : " << resMS <<endl; 
    CHECK (resMS == 10);
    
    FloatM1D resMD = CPMU.GetMeasureDelay(pinM);
    dcout << "\tCPMU.GetMeasureDelay = : " << resM1D <<endl; 
    CHECK (resMD == 0.00002);
    
    dcout << "\t------------------------------------------\n\n\n" << endl;
    
    mm    = MEASURE_SERIAL;
    CPMU.SetMeasureMethod(mm);
    resMM = CPMU.GetMeasureMethod();
    dcout << "\tCPMU.GetMeasureMethod = " << resMM << endl;
    CHECK (resMM == MEASURE_SERIAL);
    
    mm    = MEASURE_PARALLEL;
    CPMU.SetMeasureMethod(mm);
    resMM = CPMU.GetMeasureMethod();
    dcout << "\tCPMU.GetMeasureMethod = " << resMM << endl;
    CHECK (resMM == MEASURE_PARALLEL);
    
    mm    = MEASURE_SERIAL;
    CPMU.SetMeasureMethod(mm);
    resMM = CPMU.GetMeasureMethod();
    dcout << "\tCPMU.GetMeasureMethod = " << resMM << endl;
    CHECK (resMM == MEASURE_SERIAL);
    
    dcout << "\t------------------------------------------\n\n\n" << endl;
    
    
    CPMU.ClearMeasurements (pinM);
    
    
    vc =  1.0;
    mr =  2.0;
    ifrc = 0.0054;
    mdly =  0.000015;
    sdly = 0.000021;
    samples = 12;
    
    fmt  = VI_FORCE_I_MEASURE_V;
    mm   = MEASURE_SERIAL;
    cs   = VI_BREAK_BEFORE_MAKE;
    mmode = VI_MEASURE_SAMPLES;
    
    CPMU.Measure(pinM,      /* pin         */ 
                 fmt,       /* force type  */
                 mm,        /* meas method */ 
                 ifrc,      /* force value */ 
                 vc,        /* max v clamp */ 
                 -vc,       /* min v clamp */ 
                 cs,        /* conn seq    */ 
                 sdly,      /* Settling    */
                 mr,        /* meas v rng  */
                 mmode,     /* meas mode   */ 
                 samples,   /* samples     */
                 mdly);     /* Meas delay  */
    
    
    // Check everything we just set up
    resMT = CPMU.GetMeasureType(pinM);
    dcout << "\tCPMU.GetMeasureType = " << resMT << endl;
    CHECK (resMT == VI_MEASURE_V);
    
    forceType = CPMU.GetForceType(pinM);
    dcout << "\tCPMU.GetForceType = " << forceType << endl;
    CHECK (forceType == VI_FORCE_I);
    
    resMM = CPMU.GetMeasureMethod();
    dcout << "\tCPMU.GetMeasureMethod = " << resMM << endl;
    CHECK (resMM == MEASURE_SERIAL);
    
    FloatM1D forceI  = CPMU.GetForceI       (pinM);
    dcout << "\tCPMU.GetForceI = : " << forceI <<endl; 
    CHECK (forceI == 0.0054);
    
    FloatM1D clampVmax = CPMU.GetClampVmax    (pinM);
    dcout << "\tCPMU.GetClampVmax = : " << clampVmax <<endl; 
    CHECK (clampVmax == 1.0);
    
    FloatM1D clampVmin = CPMU.GetClampVmin    (pinM);
    dcout << "\tCPMU.GetClampVmin = : " << clampVmin <<endl; 
    CHECK (clampVmin == -1.0);
    
    resM1D = CPMU.GetMeasureVRange(pinM);
    dcout << "\tCPMU.GetMeasureVRange = : " << resM1D <<endl; 
    CHECK (resM1D == 16.0);
    
    resMMode = CPMU.GetMeasureMode(pinM);
    dcout << "\tCPMU.GetMeasureMode = : " << resMMode <<endl; 
    CHECK (resMMode == VI_MEASURE_SAMPLES);
    
    resMS = CPMU.GetMeasureSamples(pinM);
    dcout << "\tCPMU.GetMeasureSamples = : " << resMS <<endl; 
    CHECK (resMS == 12);
    
    resMD = CPMU.GetMeasureDelay(pinM);
    dcout << "\tCPMU.GetMeasureDelay = : " << resM1D <<endl; 
    CHECK (resMD == 0.000015);
    
    
    dcout << "\t------------------------------------------\n\n\n" << endl;
    
    
    mm    = MEASURE_SERIAL;
    CPMU.SetMeasureMethod(mm);
    resMM = CPMU.GetMeasureMethod();
    dcout << "\tCPMU.GetMeasureMethod = " << resMM << endl;
    CHECK (resMM == MEASURE_SERIAL);
    
    dcout << "\t------------------------------------------\n\n\n" << endl;
    
    
   
    }


TEST(FIMV_MSRB) 
    {
    printf ("\nFIMV MSRB test...\n");

    PinML 	test_pins("msrb_pins");  // DigHSB pins
    PinML 	load_pins("srcb_pins");  // AwgHSB pins
    PinML 	test_pinsa("pinDIGBP");
    PinML 	test_pinsb("pinDIGBN");

    int 	num_pins = test_pins.GetNumPins();
    Sites saved_sites;
    FloatM1D measurements(num_pins, 0.0), tmeas(num_pins, 0.0);
    SITE site;

    SYS.DisconnectAll();
    
    cout << "Set up the load" << endl;

    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    {
    	exp_values.SetValue (i, vdrop * (i+1));  
    	frc_values.SetValue (i, vdrop * (i+1) / AWGRout);  
    }    

    cout << "Force Values: " << frc_values << endl;
    cout << "Exp Values  : " << exp_values << endl;

    FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

// 	DCTEST.Setup (test_pins, VI_FORCE_I, 
//     			  frc_values, UTL_VOID, 
//     			  VI_MEASURE_V, exp_values * UpperMargin,
//                   FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
//                   exp_values * UpperMargin, exp_values * LowerMargin);
    CPMU.InitializeMeasure(test_pins);
    CPMU.SetClampsV(test_pins, FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V));
    CPMU.SetMeasureMethod(MEASURE_SERIAL);
    CPMU.SetMeasureDelay(test_pins, 2 msec);
    CPMU.SetMeasureSamples(test_pins, 1);
    CPMU.Gate(test_pins, VI_GATE_ON);

    saved_sites = ActiveSites;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)
        {
        site = *siter;
        RunTime.SetActiveSites (site);


        CPMU.ForceI(test_pins, frc_values);
        CPMU.Connect(test_pinsa);

        //     DCTEST.Measure (test_pins, MEASURE_PARALLEL,
        //     				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
        //                     2 msec, UTL_VOID, 1, measurements, exp_values);                  
        
        CPMU.MeasureVAverage(test_pins, tmeas, exp_values);
        measurements[*siter][0] = tmeas [*siter][0];

        
        CPMU.Disconnect(test_pinsa);
        CPMU.Connect(test_pinsb);

        //     DCTEST.Measure (test_pins, MEASURE_PARALLEL,
        //     				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
        //                     2 msec, UTL_VOID, 1, measurements, exp_values);                  
        
        CPMU.MeasureVAverage(test_pins, tmeas, exp_values);
        measurements[*siter][1] = tmeas [*siter][1];
        CPMU.Disconnect(test_pinsb);
        }

    RunTime.SetActiveSites (saved_sites);

    cout << "Meas Results: " << measurements << endl;


    CHECK_CLOSE(exp_values, measurements, tolerance);
    DSP.Disconnect (test_pins, DSP_TO_DUT);
    
    }
