//-----------------------------------------------------------------------------
// TestCbitLib.cpp
//-----------------------------------------------------------------------------

#include <Unison.h>
#include <dev/PinSupport.h>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include "UTLErrorHandler.hxx"
#include <mtplib/mtp_client.hxx>
#include "dev/UTLDriverManager.h"
#include "dev/UTLDriver.h"
#include <time.h> // for nanosleep

//enVision:"bl8:R14.0.0.B1.SJ0609D:S3.6"; /* 5.7 */
/*
PinType null_pt {
    Type = NullPin;
}

PinType cpmu_pt {
    Type = Norm;
    Direction = Bidirect;
    Mode = NoTerm;
    Mux = False;
}

AdapterBoard my_lb {
    Pin { 
        Name = dig1_194; 
        XCoord = (480,0); 
        Shape = 16; 
        PinType = cpmu_pt;

        Connection[0] {
            TesterCh[1] = 1; 
            TesterCh[2] = 194; 
        }
    }
    Pin { 
        Name = dig3_195; 
        XCoord = (480,0); 
        Shape = 16; 
        PinType = cpmu_pt;

        Connection[0] {
            TesterCh[1] = 3; 
            TesterCh[2] = 195; 
        }
    }	
    MaxSite = 2;
}

PinGroup digPinGroup
{
    Group = Expr { String = "dig1_194+dig3_195"; }
}

TestProg my_test {
    ParamCheck = 1;
    AdapterBoard = my_lb;
}

*/

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

bool isSimulating() {
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
    return UTLDriverManager->GetDriver("cpmu")->GetPropertyManager()->GetSimulation();
}

//-----------------------------------------------------------------------------
// TESTS - run in simulation only
//-----------------------------------------------------------------------------
TEST (PinValidityTest)
{
    PinML pinML = "digPinGroup"; //digital chan 1,2,3 and 4
    pinML.Print();
    CHECK(pinML.Valid());
    PinM pinM = "dig1_194";
    pinM.Print();
    CHECK(pinM.ValidPin());

}

TEST(GateGetSet)
{
    if( isSimulating() ) 
    {
        PinML pinML = "digPinGroup"; //digital chan 1,2,3 and 4
        printf("CPMU: Testing pins: ");
        pinML.Print();
        VIGateStateM1D gateM1D(2, VI_GATE_ON);
        CPMU.Gate(pinML, gateM1D);
        VIGateStateM1D resM1D = CPMU.GetGateState(pinML);
        cout << resM1D <<endl; 
        CHECK(resM1D == gateM1D);
        //multivalue testing
        gateM1D[SITE_1] = VI_GATE_ON;
        gateM1D[SITE_2] = VI_GATE_OFF_LOZ;
        CPMU.Gate(pinML, gateM1D);
        resM1D = CPMU.GetGateState(pinML);
        cout << resM1D <<endl; 
        CHECK(resM1D == gateM1D);

        PinM pinM = "dig1_194";
        printf("CPMU: Testing pins: ");
        pinM.Print();
        VIGateStateM gateM(VI_GATE_ON);
        CPMU.Gate(pinM, gateM);
        VIGateStateM resM = CPMU.GetGateState(pinM);
        cout << resM <<endl; 
        CHECK(resM == gateM);
        //multivalue testing
        gateM[SITE_1] = VI_GATE_ON;
        gateM[SITE_2] = VI_GATE_OFF_LOZ;
        CPMU.Gate(pinM, gateM);
        resM = CPMU.GetGateState(pinM);
        cout << resM <<endl; 
        CHECK(resM == gateM);
        
    }
}

TEST(SwitchModeGetSet)
{
    if( isSimulating() ) 
    {
        PinML pinML = "digPinGroup"; //digital chan 1,2,3 and 4
        printf("CPMU: Testing pins: ");
        pinML.Print();
        VISwitchModeM1D switchModeM1D(2, VI_SWITCH_AUTO);
        CPMU.SetSwitchMode(pinML, switchModeM1D);
        VISwitchModeM1D resM1D = CPMU.GetSwitchMode(pinML);
        cout << resM1D <<endl; 
        CHECK(resM1D == switchModeM1D);
        //multivalue testing
        switchModeM1D[SITE_1] = VI_SWITCH_AUTO;
        switchModeM1D[SITE_2] = VI_SWITCH_HOT;
        CPMU.SetSwitchMode(pinML, switchModeM1D);
        resM1D = CPMU.GetSwitchMode(pinML);
        cout << resM1D <<endl; 
        CHECK(switchModeM1D == resM1D);

        PinM pinM = "dig1_194";
        printf("CPMU: Testing pins: ");
        pinM.Print();
        VISwitchModeM switchModeM(VI_SWITCH_AUTO);
        CPMU.SetSwitchMode(pinM, switchModeM);
        VISwitchModeM resM = CPMU.GetSwitchMode(pinM);
        cout << resM <<endl; 
        CHECK(resM == switchModeM);
        //multivalue testing
        switchModeM[SITE_1] = VI_SWITCH_AUTO;
        switchModeM[SITE_2] = VI_SWITCH_HOT;
        CPMU.SetSwitchMode(pinM, switchModeM);
        resM = CPMU.GetSwitchMode(pinM);
        cout << resM <<endl; 
        CHECK(resM == switchModeM);
        
    }
}
TEST(ConstraintsGet)
{
    PinML pinML   = "digPinGroup";

    FloatS1D minFloat, maxFloat;
    UnsignedS1D minUnsigned, maxUnsigned;
    UnsignedS1D minInt, maxInt;

    VI.GetConstraints (pinML, VI_CONSTR_VFORCE, maxFloat, minFloat);
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);

    VI.GetConstraints (pinML, VI_CONSTR_IFORCE, maxFloat, minFloat);
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);

    VI.GetConstraints (pinML, VI_CONSTR_VFORCE, maxFloat, minFloat);
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);

    VI.GetConstraints (pinML, VI_CONSTR_IFORCE, maxFloat, minFloat);
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);

    VI.GetConstraints (pinML, VI_CONSTR_VCLAMP_MIN, maxFloat, minFloat);
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);

    VI.GetConstraints (pinML, VI_CONSTR_VCLAMP_MAX, maxFloat, minFloat);
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);

#if 0
    VI.GetConstraints (pinML, VI_CONSTR_ICLAMP_RANGE, maxFloat, minFloat);
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);
#endif

    VI.GetConstraints (pinML, VI_CONSTR_ICLAMP_MIN, maxFloat, minFloat);
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);

    VI.GetConstraints (pinML, VI_CONSTR_ICLAMP_MAX, maxFloat, minFloat);
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);
#if 0

    VI.GetConstraints (pinML, VI_CONSTR_ICLAMP_RANGE, maxFloat, minFloat);
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);
#endif
}

TEST(ForceVGetSet)
{
    if( isSimulating() ) 
    {
        PinML pinML = "digPinGroup"; //digital chan 1,2,3 and 4
        printf("CPMU: Testing pins: ");
        pinML.Print();
        FloatM1D valM1D(2, 2.0);
        CPMU.ForceV(pinML, valM1D);
        //Get force V
        FloatM1D resM1D = CPMU.GetForceV(pinML);
        cout << "force V: " << resM1D <<endl; 
        cout << resM1D <<endl; 
        CHECK(resM1D == valM1D);
        //Get force Range
        resM1D = CPMU.GetForceVRange(pinML);
        cout << "force V range: " << resM1D <<endl; 
        CHECK(resM1D == 16);
        //multivalue testing
        valM1D[SITE_1] = 1.0;
        valM1D[SITE_2] = 2.0;
        CPMU.ForceV(pinML, valM1D);
        resM1D = CPMU.GetForceV(pinML);
        cout << "force V: " << resM1D <<endl; 
        cout << resM1D <<endl; 
        CHECK(resM1D == valM1D);
        //Get force Range
        resM1D = CPMU.GetForceVRange(pinML);
        cout << "force V range: " << resM1D <<endl; 
        CHECK(resM1D == 16);

        PinM pinM = "dig1_194";
        printf("CPMU: Testing pins: ");
        pinM.Print();
        FloatM valM(2.5);
        CPMU.ForceV(pinM, valM);
        FloatM resM = CPMU.GetForceV(pinM);
        cout << "force V: " << resM <<endl; 
        cout << resM <<endl; 
        CHECK(resM == valM);
        //Get force range
        resM = CPMU.GetForceVRange(pinM);
        cout << "force V Range: " << resM <<endl; 
        cout << resM <<endl; 
        CHECK(resM == 16);
        //multivalue testing
        valM[SITE_1] = 1.5;
        valM[SITE_2] = 2.5;
        CPMU.ForceV(pinM, valM);
        resM = CPMU.GetForceV(pinM);
        cout << resM <<endl; 
        CHECK(resM == valM);
        //Get force range
        resM = CPMU.GetForceVRange(pinM);
        cout << "force V Range: " << resM <<endl; 
        cout << resM <<endl; 
        CHECK(resM == 16); 
    }
}
TEST(ForceIGetSet)
{
    if( isSimulating() ) 
    {
        PinML pinML = "digPinGroup"; //digital chan 1,2,3 and 4
        printf("CPMU: Testing pins: ");
        pinML.Print();
        FloatM1D rangeM1D(2, 0.1);
        FloatM1D valM1D(2, 0.25);
        CPMU.ForceI(pinML, valM1D, rangeM1D);
        //Get force V
        FloatM1D resM1D = CPMU.GetForceI(pinML);
        cout << "force I: " << resM1D <<endl; 
        cout << resM1D <<endl; 
        CHECK(resM1D == valM1D);
    
        //Get force Range
        resM1D = CPMU.GetForceIRange(pinML);
        cout << "force I range: " << resM1D <<endl; 
        CHECK(resM1D == 1.0);
        //multivalue testing
        valM1D[SITE_1] = 0.1;
        valM1D[SITE_2] = 0.2;
        CPMU.ForceI(pinML, valM1D);
        resM1D = CPMU.GetForceI(pinML);
        cout << "force I: " << resM1D <<endl; 
        cout << resM1D <<endl; 
        CHECK(resM1D == valM1D);
        //Get force Range
        resM1D = CPMU.GetForceIRange(pinML);
        cout << "force I range: " << resM1D <<endl; 
        CHECK(resM1D == 1.0);

        PinM pinM = "dig1_194";
        printf("CPMU: Testing pins: ");
        pinM.Print();
        FloatM valM(0.2);
        CPMU.ForceI(pinM, valM);
        FloatM resM = CPMU.GetForceI(pinM);
        cout << "force I: " << resM <<endl; 
        cout << resM <<endl; 
        CHECK(resM == valM);
        //Get force range
        resM = CPMU.GetForceIRange(pinM);
        cout << "force I Range: " << resM <<endl; 
        cout << resM <<endl; 
        CHECK(resM == 1.0);
        //multivalue testing
        valM[SITE_1] = 0.1;
        valM[SITE_2] = 0.2;
        CPMU.ForceI(pinM, valM);
        resM = CPMU.GetForceI(pinM);
        cout << "force I: " << endl; 
        cout << resM <<endl; 
        CHECK(resM == valM);
        //Get force range
        resM = CPMU.GetForceIRange(pinM);
        cout << "force I Range: " << endl; 
        cout << resM <<endl; 
        CHECK(resM == 1.0); 
        
    }
}

TEST(ForceClampsSetGetM)
{   // Measure sets and gets to verify properties.
    // No hardware required.
    PinM pinM = "dig1_194";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 

//    BoolM r1 = CPMU.SetClampsI  (pinb1c12, 0.004);
//    BoolM r2 = CPMU.SetClampsI  (pinb1c12, 0.04, -0.04);
    BoolM r3 = CPMU.SetClampsV  (pinM, 2.0, -2.0);
}
#if 0
    VIForceTypeM forceType = CPMU.GetForceType(pinM);
    FloatM forceV  = CPMU.GetForceV       (pinM);
    FloatM forceVR = CPMU.GetForceVRange  (pinM);
    FloatM forceI  = CPMU.GetForceI       (pinM);
    FloatM forceIR = CPMU.GetForceIRange  (pinM);
    FloatM clampIMax = CPMU.GetClampIMax    (pinM);
    FloatM clampIMin = CPMU.GetClampIMin    (pinM);
    FloatM clampVMax = CPMU.GetClampVMax    (pinM);
    FloatM clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_V);// From previouse test ?
    CHECK (forceV  == 3.5);         // From previouse test ?
    CHECK (forceVR == 16.0);        // From previouse test ?
    CHECK (forceI  == 0.0);         // Initial values
    CHECK (forceIR == 0.0005);      // Initial values
    CHECK (clampIMax == 0.04);
    CHECK (clampIMin == -0.04);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    CPMU.ForceI   (pinM, 0.44, 0.50);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 3.5);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.04);
    CHECK (clampIMin == -0.04);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    // Force Execute
    CPMU.Force    (pinM, VI_FORCE_V, 5.5,  12.0, 0.0004);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 5.5);
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);     // From previouse test ?
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    CPMU.Force    (pinM, VI_FORCE_I, 0.023, 0.05, 4, -4);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 5.5);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    CPMU.ForceV   (pinM, 6.6,  13.0);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    CPMU.ForceI   (pinM, 0.44, 0.44);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    CPMU.ForceV   (pinM, 6.8);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    CPMU.ForceI   (pinM, 0.42);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.42);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

}

TEST(ForceClampsSetGetML)
{   // Measure sets and gets to verify properties.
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
    FloatM1D clampIMax = CPMU.GetClampIMax    (pinM);
    FloatM1D clampIMin = CPMU.GetClampIMin    (pinM);
    FloatM1D clampVMax = CPMU.GetClampVMax    (pinM);
    FloatM1D clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_I);// From previouse test ?
    CHECK (forceV  == 6.8);         // From previouse test ?
    CHECK (forceVR == 16.0);        // From previouse test ?
    CHECK (forceI  == 0.42);        // From previouse test ?
    CHECK (forceIR == 1.0);         // From previouse test ?
    CHECK (clampIMax == 0.04);
    CHECK (clampIMin == -0.04);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    CPMU.ForceI   (pinM, 0.44, 0.50);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.04);
    CHECK (clampIMin == -0.04);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    // Force Execute
    CPMU.Force    (pinM, VI_FORCE_V, 5.5,  12.0, 0.0004);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 5.5);
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);     // From previouse test ?
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    CPMU.Force    (pinM, VI_FORCE_I, 0.023, 0.05, 4, -4);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 5.5);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    CPMU.ForceV   (pinM, 6.6,  13.0);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    CPMU.ForceI   (pinM, 0.44, 0.44);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    CPMU.ForceV   (pinM, 6.8);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    CPMU.ForceI   (pinM, 0.42);
    forceType = CPMU.GetForceType(pinM);
    forceV  = CPMU.GetForceV       (pinM);
    forceVR = CPMU.GetForceVRange  (pinM);
    forceI  = CPMU.GetForceI       (pinM);
    forceIR = CPMU.GetForceIRange  (pinM);
    clampIMax = CPMU.GetClampIMax    (pinM);
    clampIMin = CPMU.GetClampIMin    (pinM);
    clampVMax = CPMU.GetClampVMax    (pinM);
    clampVMin = CPMU.GetClampVMin    (pinM);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.42);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

}
#endif

