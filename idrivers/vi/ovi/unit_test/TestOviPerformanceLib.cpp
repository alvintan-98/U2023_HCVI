//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestOviPerformanceLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// This unit tests all the functionality of the ovi drivers.
// Requires a tester with at least 2 ovi boards, in order to pass.
// The TestOvi.uno file must be adjusted to match the ovi boards in the particular tester.
// 
// This is a 2 site program.
// 
// pinb1c12 are channels 1 and 2 of first board, connects with analog 1 and 3 respectively.
// 
// AdapterBoard my_lb {
//  Pin { Name = pinb1c12; XCoord = (480,0); Shape = 16; PinType = my_pt;
//         Connection[0] { TesterCh[1] = OVI1; TesterCh[2] = OVI2; }
//     }
///     MaxSite = 2;
// }
// 
// 2008-06-06 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#undef min
#undef max
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

using namespace LTXC;

//-----------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------
#define VOLTAGE_EPSILON 0.5 // uncalibrated - 
#define TRACE_MODE 0

//-----------------------------------------------------------------------------
// Support
//-----------------------------------------------------------------------------
bool UsingTester ()
{
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
    return ! UTLDriverManager->GetDriver("vi")->GetPropertyManager()->GetSimulation();
}
//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------
#if 0
TEST(ValidPins)
{
    if (UsingTester())
        printf ("\n--- Using tester ---\n\n");
    else
        printf ("\n--- Simulating tester ---\n\n");

    PinML pinb1c12   = "oviPin1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(pinb1c12.Valid());
}
#endif
#define ITERATIONS 10
#define slot 2
#if 0
TEST(InitCoverup)
{   // Starting up influence the time, just doing something.
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        ovi->GateOn(slot, 1);
        ovi->GateOff(slot, 1);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    printf ("Channel Gate On and Off initial to CX = %lf\n", xTime);
}

TEST(GateOnOffPerformanceDirect)
{
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        ovi->GateOn(slot, 1);
        ovi->GateOff(slot, 1);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    printf ("Channel Gate On and Off Direct to CX = %lf\n", xTime);
}

TEST(GateOnOffPerformance)
{
    PinM  pinb1c12M  = "oviPin1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c12ML = "oviPin2";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (VI.GetDebugTrace())
        printf ("\n--- GateOnOffPerformanceFast ---\n\n");

	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        VI.Gate (pinb1c12ML, VI_GATE_ON);
        VI.Gate (pinb1c12ML, VI_GATE_OFF_LOZ);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    xTime /= pinb1c12ML.GetNumPins();
//    xTime /= pinb1c12ML.GetNumSites();
    xTime /= 2;
    printf ("Channel Gate On and Off = %lf\n", xTime);
}

TEST(ConnectPerformanceDirect)
{
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        ovi->Connect(slot, 1, OVI_REMOTE);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    printf ("Channel Connect Direct to CX = %lf\n", xTime);
}

TEST(ConnectPerformance)
{
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

    PinM  pinb1c12M  = "oviPin1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c12ML = "oviPin3";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (VI.GetDebugTrace())
        printf ("\n--- GateOnOffPerformanceFast ---\n\n");

	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        VI.Connect(pinb1c12ML, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ConnectDZ(pinb1c12ML, VI_MODE_REMOTE);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    xTime /= pinb1c12ML.GetNumPins();
//    xTime /= pinb1c12ML.GetNumSites();
    xTime /= 2;
    printf ("Channel Connect = %lf\n", xTime);
}

TEST(DisconnectPerformanceDirect)
{
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        ovi->Disconnect(slot, 1);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    printf ("Channel Disconnect Direct to CX = %lf\n", xTime);
}

TEST(DisconnectPerformance)
{
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

    PinM  pinb1c12M  = "oviPin1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c12ML = "oviPin2";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (VI.GetDebugTrace())
        printf ("\n--- GateOnOffPerformanceFast ---\n\n");

	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        VI.Disconnect(pinb1c12ML);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    xTime /= pinb1c12ML.GetNumPins();
//    xTime /= pinb1c12ML.GetNumSites();
    xTime /= 2;
    printf ("Channel Disconnect = %lf\n", xTime);
}

TEST(ForcePerformanceDirect)
{
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    ovi->GateOn (2, 1);

	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        ovi->SetVoltage(slot, 1, 8.0, 0.002, -0.002);
        ovi->SetVoltage(slot, 1, 8.0, 0.02,  -0.02);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    xTime /= 2;
    ovi->GateOff (2, 1);
    printf ("Force Voltage Direct to CX = %lf\n", xTime);
}
#endif
TEST(ForcePerformance)
{
	Cosmos::CpuTickTime startTime;

    //PinM  pinb1c12M  = "oviPin1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c12ML = "oviPin2";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    //VI.SetDebugTrace (TRACE_MODE);
    //if (VI.GetDebugTrace())
    //    printf ("\n--- GateOnOffPerformanceFast ---\n\n");
    VI.Gate (pinb1c12ML, VI_GATE_ON);

    //startTime.tag();
    //for (int i = 0 ; i < ITERATIONS ; i++)
    //{
        VI.ForceV(pinb1c12ML, 7.0, 10.0);
        //VI.ForceV(pinb1c12ML, 8.0, 10.0);
    //}
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    xTime /= pinb1c12ML.GetNumPins();
//    xTime /= pinb1c12ML.GetNumSites();
    xTime /= 2;
    xTime /= 2; // Commands
    VI.Gate (pinb1c12ML, VI_GATE_OFF_LOZ);
    printf ("Force Voltage = %lf\n", xTime);
}
#if 0
TEST(ForcePerformanceFastDirect)
{   // Amounts to one register write per site.
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

    ovi->GateOn (2, 1);
    ovi->SetVoltage (2, 1, 6.0, 0.004, -0.004, VI_RANGE_AUTO);
	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        ovi->SetVoltage (2, 1, 6.0, 0.004, -0.004, VI_RANGE_AUTO);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    ovi->GateOff (2, 1);
    printf ("Force Voltage (Fast) Direct to CX = %lf\n", xTime);
}

TEST(ForcePerformanceFast)
{   // Amounts to one register write per site.

    PinM  pinb1c12M  = "oviPin1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c12ML = "oviPin2";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (VI.GetDebugTrace())
        printf ("\n--- ForcePerformanceFast ---\n\n");

    VI.Gate (pinb1c12ML, VI_GATE_ON);
    VI.ForceV (pinb1c12ML, 6.0, 10.0);
	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        VI.ForceV (pinb1c12ML, 6.0, 10.0);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    xTime /= pinb1c12ML.GetNumPins();
//    xTime /= pinb1c12ML.GetNumSites();
    xTime /= 2;
    VI.Gate (pinb1c12ML, VI_GATE_OFF_LOZ);
    printf ("Force Voltage (Fast) = %lf\n", xTime);
}

TEST(MeasurePerformanceDirect)
{
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

    ovi->GateOn (2, 1);
    double value;
	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        ovi->MeasureVoltage(slot, 1, &value);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    ovi->GateOff (2, 1);
    printf ("Measure Voltage Direct from CX = %lf, measured = %lf\n", xTime, value);
}

TEST(MeasurePerformance)
{
    PinM  pinb1c12M  = "oviPin1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c12ML = "oviPin2";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (VI.GetDebugTrace())
        printf ("\n--- GateOnOffPerformanceFast ---\n\n");

    VI.Gate (pinb1c12ML, VI_GATE_ON);
    FloatM value;
	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
         VI.MeasureVAverage(pinb1c12M,value,  5.0);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    xTime /= pinb1c12ML.GetNumPins();
//    xTime /= pinb1c12ML.GetNumSites();
    xTime /= 2;
    VI.Gate (pinb1c12ML, VI_GATE_OFF_LOZ);
    printf ("Measure Voltage = %lf, measured = %lf\n", xTime, (double) value[SITE_1]);
}

TEST(MeasurePerformanceArrayDirect)
{
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);

    ovi->GateOn (2, 1);
    double value[1024];
	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS/10 ; i++)
    {
        ovi->MeasureVoltage(slot, 1, value, 1024);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS/10;
    xTime -= (0.00000504 * 1024);
    ovi->GateOff (2, 1);
    printf ("Measure Voltage Array 1024 Direct from CX = %lf, measured = %lf\n", xTime, value[1000]);
    printf ("Measure Voltage Array 1 Direct from CX = %lf\n", xTime/1024);
}

TEST(MeasurePerformanceArray)
{
    PinM  pinb1c12M  = "oviPin1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c12ML = "oviPin2";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (VI.GetDebugTrace())
        printf ("\n--- GateOnOffPerformanceFast ---\n\n");

    VI.Gate (pinb1c12ML, VI_GATE_ON);
    VI.SetMeasureSamples (pinb1c12ML, 1024);
    FloatM1D measuredVoltageSamplesM;
	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS/10 ; i++)
    {
        measuredVoltageSamplesM = VI.MeasureVSamples (pinb1c12M, FloatM1D (2, 6.0));
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS/10;
    xTime /= pinb1c12ML.GetNumPins();
//    xTime /= pinb1c12ML.GetNumSites();
    xTime /= 2;
    xTime -= (0.00000504 * 1024);
    VI.Gate (pinb1c12ML, VI_GATE_OFF_LOZ);
    printf ("Measure Voltage Array 1024 = %lf, measured = %lf, %lf\n", xTime, measuredVoltageSamplesM[SITE_1][1000], measuredVoltageSamplesM[SITE_2][500]);
    printf ("Measure Voltage Array 1 = %lf\n", xTime/1024);
}

TEST(M1DPerformance)
{
    PinM  pinb1c12M  = "oviPin1";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c12ML = "oviPin2";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively.
    FloatM1D value;
    VI.SetDebugTrace (TRACE_MODE);
    if (VI.GetDebugTrace())
        printf ("\n--- GateOnOffPerformanceFast ---\n\n");

	Cosmos::CpuTickTime startTime;
    for (int i = 0 ; i < ITERATIONS ; i++)
    {
        value = FloatM1D (2, 6.0);
    }
    double xTime(Cosmos::CpuTickTime().time(startTime));
    xTime /= ITERATIONS;
    xTime /= pinb1c12ML.GetNumPins();
//    xTime /= pinb1c12ML.GetNumSites();
    xTime /= 2;
    printf ("M1D Float assignment = %lf\n", xTime);
}
#endif

