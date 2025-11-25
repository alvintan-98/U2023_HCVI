////////////////////////////////////////////////////////////////////////////////
//
// LTX-Credence 2011, Todor Petrov
// HUT for the HCOVI driver
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include "Chicklet.h"
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

#define         FVMVTesting
#define         FVMVDiffTesting
#define         FVMVITesting
#define         FIMVITesting
#define         LocalTesting
#define         DelaySampleTesting
#define         TriggerTesting
#define         TimeoutTesting
#define         SerialTesting
#define         VMTesting
#define         SequenceTesting
#define         DCTestTesting
#define         ABUSTesting

#ifdef  WORKING_ON_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint( str )
#endif


// This HUT uses the UILB with the corresponding chicklet. The chicklet is 
// applicable to OVI, HCOVI, VI16, VI16B, and HVVI. It has the following load:
//
// 1S-3.9k-1F-3.9k-9S-3.9k-9F-470-Ground
//
// 1S and 1F are the sense and force terminals for channel 1.
// 9S and 9F are the sense and force terminals for channel 9.
//
// There are 8 such loads on the chicklet for the corresponding pairs of 
// channels 1-9, 2-10, 3-11, ... 8-16
//
// The resistors' power rating is 1/16W. This means we can get up to 15.6V @ 4mA
// on the 3.9k and 5.4V @ 11.5mA on the 470.
//
// This means up to 33.08V @ 4mA on the low channels and 5.4V @ 11.5mA on the high
// channels.
//
// Note that the ground sense of the VI16 board is connected to a 211mV 
// potential on the chicklet, which affects the output current in FV mode
//
// Note that the resistors seem to be 5% and the test accuracy should be worse
// than that for everything that depends on it - MI in FV mode, MV with clamps 
// on in FV mode, etc. 

// Load for pins 1..8:
//
const double LowPinsRload  = 2*3900 + 470;

// Load for pins 9..16:
//
const double HighPinsRload = 470;

// Ground sense voltage:
//
const double Vgs = 0.0; //      0.211;

struct test_values
{
        double  force; 
        double  force_range; 
    double      high_clamp; 
        double  low_clamp;
    double      measv_range; 
        double  measi_range; 
        double  measv_exp; 
        double  measv_accuracy; 
        double  measi_exp; 
        double  measi_accuracy;

    VICompensationTypeS comp;        
};

UTL::UTL_TIME UTL::TIME;

// Various accuracies in percent:
const double ACC1 = 0.05;
const double ACC2 = 0.15;
const double ACC3 = 0.25;
const double ACC4 = 0.50;
const double ACC5 = 0.80;

test_values FVMVTestValues[] = 
{
        {  1.9,         4,      5e-3,   -5e-3,  4,      5e-6,   1.9,    ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME}, //      Compensation value ignored
        { -1.9,         4,      5e-3,   -5e-3,  4,      5e-5,  -1.9,    ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
        {  3.9,         4,      5e-3,   -5e-3,  4,      5e-4,   3.9,    ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
        { -0.9,         4,      5e-3,   -5e-3,  4,      5e-3,  -0.9,    ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
        {  7.9,         8,      5e-2,   -5e-2,  8,      5e-2,   7.9,    ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
        { -1.9,         8,      5e-2,   -5e-2,  8,      5e-2,  -1.9,    ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
        {  7.9,         8,      5e-2,   -5e-2,  8,      5e-2,   7.9,    ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},

        {  1.9,         4,      5e-3,   -5e-3,  4,      5e-6,   1.9,    ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},             //      Compensation value valid
        { -1.9,         4,      5e-3,   -5e-3,  4,      5e-5,  -1.9,    ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
        {  3.9,         4,      5e-3,   -5e-3,  4,      5e-4,   3.9,    ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
        { -0.9,         4,      5e-3,   -5e-3,  4,      5e-3,  -0.9,    ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
        {  7.9,         8,      5e-2,   -5e-2,  8,      5e-2,   7.9,    ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
        { -1.9,         8,      5e-2,   -5e-2,  8,      5e-2,  -1.9,    ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
        {  7.9,         8,      5e-2,   -5e-2,  8,      5e-2,   7.9,    ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT}
};
const int       numFVMVTestValues =  sizeof( FVMVTestValues ) / sizeof( FVMVTestValues[ 0 ] );

struct diff_test_values
{
        double  force;
        double  force_range;
        double  ref_force;
        double  high_clamp;
        double  low_clamp;
        double  measv_range;
        double  measi_range;
        double  meas_exp;
        double  meas_accuracy;

    VICompensationTypeS comp;        
};

diff_test_values FVMVDiffTestValues[] = 
{
        {  0.9,         4,      -1,  0.1,   -0.1,   4,      5e-2,   1.9,    ACC2, VI_COMP_MIN_OVERSHOOT},
        {  3.9,         4,      -1,  0.1,   -0.1,   4,      5e-2,   4.9,    ACC2, VI_COMP_MIN_OVERSHOOT},
        {  6.9,         8,      -1,  0.1,   -0.1,   8,      5e-2,   7.9,    ACC2, VI_COMP_MIN_OVERSHOOT},
        {  7.9,     	8,  	-1,  0.1,   -0.1,   8,      5e-2,   8.9,    ACC2, VI_COMP_MIN_OVERSHOOT},
        { -0.9,         4,       1,  0.1,   -0.1,   4,      5e-2,  -1.9,    ACC2, VI_COMP_MIN_OVERSHOOT},
        { -1.9,         4,       1,  0.1,   -0.1,   4,      5e-2,  -2.9,    ACC2, VI_COMP_MIN_OVERSHOOT},
        { -0.9,         8,       1,  0.1,   -0.1,   8,      5e-2,  -1.9,    ACC2, VI_COMP_MIN_OVERSHOOT},
        { -1.9,     	8,   	 1,  0.1,   -0.1,   8,      5e-2,  -2.9,    ACC2, VI_COMP_MIN_OVERSHOOT}
};
const int       numFVMVDiffTestValues =  sizeof( FVMVDiffTestValues ) / sizeof( FVMVDiffTestValues[ 0 ] );

test_values FVMVILowPinsValues[] = 
{
        { 0.0250,       4,      5e-2,   -5e-2,  4, 5e-3,  0.0250, ACC3, 2.00e-5, ACC4, VI_COMP_MIN_SETTLING_TIME},      //      Compensation value ignored
        { 0.2500,       4,      5e-2,   -5e-2,  4, 5e-3,  0.2500, ACC2, 2.00e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
        { 2.5000,       4,      5e-2,   -5e-2,  4, 5e-3,  2.5000, ACC2, 2.00e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
        { 3.3000,       8,      5e-2,   -5e-2,  8, 5e-3,  3.3000, ACC2, 2.64e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
        { 4.0000,       8,      5e-1,   -5e-1,  8, 5e-2,  4.0000, ACC2, 3.20e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
// Removing the force values above 4V because they violate the F-S and GS-GND restrictions of +/-2V in the spec.
        
        //	{ 0.0250,       4,      5e-2,   -5e-2,  4, 5e-3,  0.0250, ACC3, 2.00e-5, ACC4, VI_COMP_MIN_OVERSHOOT},          //      Compensation value valid
        { 0.2500,       4,      5e-2,   -5e-2,  4, 5e-3,  0.2500, ACC2, 2.00e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
        { 2.5000,       4,      5e-2,   -5e-2,  4, 5e-3,  2.5000, ACC2, 2.00e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
        { 3.3000,       8,      5e-2,   -5e-2,  8, 5e-3,  3.3000, ACC2, 2.64e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
        { 4.0000,       8,      5e-1,   -5e-1,  8, 5e-2,  4.0000, ACC2, 3.20e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
// Removing the force values above 4V because they violate the F-S and GS-GND restrictions of +/-2V in the spec.

// Clamps I: Clamps can't really be tested, 
// because their accuracy is 50mA and the max load from the chicklet is 3+mA
// This is testing the range limiting the current measurement. Note that the current itself is not limited.
// Removing the force values above 4V because they violate the F-S and GS-GND restrictions of +/-2V in the spec.
        {  1.0331,  4,  4e-6,   -4e-6,  4, 5e-6,   1.0331, ACC2,  5.28e-6, ACC3, VI_COMP_MIN_SETTLING_TIME},    //      Compensation value ignored
        {  1.3310,  4,  4e-5,   -4e-5,  4, 5e-5,   1.3310, ACC2,  5.28e-5, ACC2, VI_COMP_MIN_SETTLING_TIME},
        {  4.0000,  8,  5e-6,   -5e-6,  4, 5e-4,   3.8000, ACC2,  5.28e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
        { -1.0331,  4,  4e-6,   -4e-6,  4, 5e-6,  -1.0331, ACC2, -5.28e-6, ACC3, VI_COMP_MIN_SETTLING_TIME},
        { -0.3310,  4,  4e-5,   -4e-5,  4, 5e-5,  -0.3310, ACC3, -5.28e-5, ACC2, VI_COMP_MIN_SETTLING_TIME},
        { -1.7100,  8,  4e-4,   -4e-4,  4, 5e-4,  -1.5400, ACC2, -5.28e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},

        {  1.0331,  4,  4e-6,   -4e-6,  4, 5e-6,   1.0331, ACC2,  5.28e-6, ACC3, VI_COMP_MIN_OVERSHOOT},                //      Compensation value valid
        {  1.3310,  4,  4e-5,   -4e-5,  4, 5e-5,   1.3310, ACC2,  5.28e-5, ACC2, VI_COMP_MIN_OVERSHOOT},
        {  4.0000,  8,  5e-6,   -5e-6,  4, 5e-4,   3.8000, ACC2,  5.28e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
        { -1.0331,  4,  4e-6,   -4e-6,  4, 5e-6,  -1.0331, ACC2, -5.28e-6, ACC3, VI_COMP_MIN_OVERSHOOT},
        { -0.3310,  4,  1e-6,   -1e-6,  4, 5e-5,  -0.3310, ACC2, -5.28e-5, ACC2, VI_COMP_MIN_OVERSHOOT},
        { -1.7100,  8,  4e-4,   -4e-6,  4, 5e-4,  -1.5400, ACC2, -5.28e-4, ACC2, VI_COMP_MIN_OVERSHOOT}
};
const int       numFVMVILowPinsValues =  sizeof( FVMVILowPinsValues ) / sizeof( FVMVILowPinsValues[ 0 ] );

#if 1
test_values FVMVIHighPinsValues[] = 
{
        { 4.0000,  8,   0.10,   -0.10,    8, 0.10,  4.0000, ACC2, 0.0032, ACC5, VI_COMP_MIN_SETTLING_TIME},     //      Compensation value ignored
        { 4.0000,  8,   0.10,   -0.10,    8, 0.10,  4.0000, ACC2, 0.0032, ACC5, VI_COMP_MIN_OVERSHOOT},         //      Compensation value valid

// Clamps I:
        { 6.4000,  8,   0.0115, -0.0115,  8, 0.10,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
        {-1.4000,  8,   0.0115, -0.0115,  8, 0.10, -5.4000, ACC2, -0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
        { 6.4000,  8,   0.0115, -0.0115,  8, 0.10,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_OVERSHOOT},
        {-1.4000,  8,   0.0115, -0.0115,  8, 0.10, -5.4000, ACC2, -0.0115, ACC2, VI_COMP_MIN_OVERSHOOT}
};
const int       numFVMVIHighPinsValues =  sizeof( FVMVIHighPinsValues ) / sizeof( FVMVIHighPinsValues[ 0 ] );
#endif

test_values FIMVILowPinsValues[] = 
{
// The 5mV measurement fails intermittently - commenting out.
//        {   4e-6,  5e-6,  4, -2.0,  4, 5e-6,  0.0050, ACC4,   4e-6, ACC4, VI_COMP_MIN_SETTLING_TIME},   //      Compensation value ignored
        {   4e-5,  5e-5,  4, -2.0,  4, 5e-5,  0.0500, ACC3,   4e-5, ACC3, VI_COMP_MIN_SETTLING_TIME},
        {   4e-4,  5e-4,  4, -2.0,  4, 5e-4,  0.5000, ACC2,   4e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
        { 1.0e-3,  5e-3,  8, -2.0,  8, 5e-3,  1.2500, ACC2, 1.0e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
// The 5mV measurement fails intermittently - commenting out.
//        {   4e-6,  5e-6,  4, -2.0,  4, 5e-6,  0.0050, ACC4,   4e-6, ACC4, VI_COMP_MIN_OVERSHOOT},               //      Compensation value valid
        {   4e-5,  5e-5,  4, -2.0,  4, 5e-5,  0.0500, ACC3,   4e-5, ACC3, VI_COMP_MIN_OVERSHOOT},
        {   4e-4,  5e-4,  4, -2.0,  4, 5e-4,  0.5000, ACC2,   4e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
        { 1.0e-3,  5e-3,  8, -2.0,  8, 5e-3,  1.2500, ACC2, 1.0e-3, ACC2, VI_COMP_MIN_OVERSHOOT},

// Clamps V - very inaccurate at the 2V range:
        {   5e-5,  5e-5,  0.3310, - 0.3310,  4, 5e-5,  0.0625, ACC3,   5e-5, ACC4, VI_COMP_MIN_SETTLING_TIME},
        {   5e-4,  5e-4,  3.3100, - 1.7000,  4, 5e-4,  0.6250, ACC2,   5e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
        { 1.2e-3,  5e-3,  1.2500, - 1.7000,  8, 5e-3,  1.4000, ACC2, 1.0e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
        {   2e-3,  5e-3,  8.0000, - 1.7000,  8, 5e-3,  2.5000, ACC2, 2.0e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
        {-  5e-5,  5e-5,  0.3310, - 0.3310,  4, 5e-5,- 0.0625, ACC3,-  5e-5, ACC4, VI_COMP_MIN_SETTLING_TIME},
        {-  5e-4,  5e-4,  3.3100, - 1.7000,  4, 5e-4,- 0.6250, ACC2,-  5e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
        {-1.1e-3,  5e-3,  6.6200, - 2.0000,  8, 5e-3,- 1.3700, ACC2,-1.1e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
        {-  2e-3,  5e-3,  8.0000, - 1.7000,  8, 5e-3,- 1.9000, ACC2,-1.5e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},

        {   5e-5,  5e-5,  0.3310, - 0.3310,  4, 5e-5,  0.0625, ACC3,   5e-5, ACC4, VI_COMP_MIN_OVERSHOOT},
        {   5e-4,  5e-4,  3.3100, - 1.7000,  4, 5e-4,  0.6250, ACC2,   5e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
        { 1.2e-3,  5e-3,  1.2500, - 1.7000,  8, 5e-3,  1.4000, ACC2, 1.0e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
        {   2e-3,  5e-3,  8.0000, - 1.7000,  8, 5e-3,  2.5000, ACC2, 2.0e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
        {-  5e-5,  5e-5,  0.3310, - 0.3310,  4, 5e-5,- 0.0625, ACC3,-  5e-5, ACC4, VI_COMP_MIN_OVERSHOOT},
        {-  5e-4,  5e-4,  3.3100, - 1.7000,  4, 5e-4,- 0.6250, ACC2,-  5e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
        {-1.1e-3,  5e-3,  6.6200, - 2.0000,  8, 5e-3,- 1.3700, ACC2,-1.1e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
        {-  2e-3,  5e-3,  8.0000, - 1.7000,  8, 5e-3,- 1.9000, ACC2,-1.5e-3, ACC3, VI_COMP_MIN_OVERSHOOT}
};
const int       numFIMVILowPinsValues =  sizeof( FIMVILowPinsValues ) / sizeof( FIMVILowPinsValues[ 0 ] );

#if 1
test_values FIMVIHighPinsValues[] = 
{
        { 0.0115, 0.10, 7, -2,  8, 0.10, 5.4000, ACC2, 0.0115, ACC4, VI_COMP_MIN_OVERSHOOT},
        { 0.0115, 0.10, 7, -2,  8, 0.10, 5.4000, ACC2, 0.0115, ACC4, VI_COMP_MIN_SETTLING_TIME},

// Clamps V:
        { 0.014, 0.10, 5.4000, -1.7000,  8, 0.10, 5.4000, ACC2, 0.0115, ACC4, VI_COMP_MIN_OVERSHOOT},
        {-0.014, 0.10, 5.4000, -1.7000,  8, 0.10,-5.4000, ACC2,-0.0115, ACC4, VI_COMP_MIN_OVERSHOOT},

        { 0.014, 0.10, 5.4000, -1.7000,  8, 0.10, 5.4000, ACC2, 0.0115, ACC4, VI_COMP_MIN_SETTLING_TIME},
        {-0.014, 0.10, 5.4000, -1.7000,  8, 0.10,-5.4000, ACC2,-0.0115, ACC4, VI_COMP_MIN_SETTLING_TIME}
};
const int       numFIMVIHighPinsValues =  sizeof( FIMVIHighPinsValues ) / sizeof( FIMVIHighPinsValues[ 0 ] );
#endif


//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974,  296, 0, 100) +  // UILB
                                             UT_LoadBoard(974, 1164, 0, 100))); // UILB2
}

TEST(ChickletOn)
{
        // Initialize chicklets
        //
    Chicklet*  pchick;  
    for (int crate = 0; crate < 4; crate++)
        {
        for (int crate_slot = 1; crate_slot <= 21; crate_slot++)
        {       
            pchick = new Chicklet(crate * 32 + crate_slot); 
            pchick->WritePort (0xFF); 
            delete pchick;
        }
        }

        // Set up test chicklet
        //
    PinML hcovipins("allhcovipins");
    utl_IPinMLIter piter;
    piter = UTL_GetInternalPinML(hcovipins).Begin();
    pchick = new Chicklet((*piter).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, OFF);  //This should turn on LED...
    delete pchick;

}

TEST(EnableExtendedMode) 
{
    PinML pins("allhcovipins");
    VI.SetRailsV (pins, 44 V, -4 V);
}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {1, 3}, {2, 4} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  std::cout << "HCOVI GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    std::cout << "HCOVI GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {1, 3, 2, 4};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    std::cout << "HCOVI GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}

#ifdef  FVMVTesting
#if 1
TEST(FVMVAverageAtomicSplit) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    printf ("\nFVMV average atomic split API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    FloatM1D    measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);

    /////////////////////////////////////////////
    //
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    //
    /////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVTestValues\n\n" );

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        
//		TIME.Wait( 1.5 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);  
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
                IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV average atomic split API test" );

}
#endif


#if 1
TEST(FVMVAverageAtomic) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    printf ("\nFVMV average atomic API test...\n");

    int                 idx;
    FloatM1D    measres;
    PinML               lowpins("lowhcovipins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVTestValues\n\n" );

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
                //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        
//		TIME.Wait( 1.5 msec );

        VI.MeasureVAverage (lowpins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV average atomic API test...\n");

}
#endif

#if 1
TEST(FVMVAverageComposite) 
//
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    printf ("\nFVMV average composite API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    FloatM1D    measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVTestValues\n\n" );

    VI.Gate    (lowpins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
                //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.Force (lowpins, VI_FORCE_V, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

//		TIME.Wait( 1.5 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measv_range, 1, 5.04 usec);        
                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV average composite API test...\n");

}
#endif

#if 1
TEST(FVMVSamplesAtomic) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    printf ("\nFVMV samples atomic API test...\n");

    int                 idx;
    FloatM2D    measres;
    PinML               lowpins("lowhcovipins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVTestValues\n\n" );

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
                //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);

//		TIME.Wait( 1.5 msec );

        VI.MeasureVSamples (lowpins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV samples atomic API test...\n");

}
#endif


#if 1
TEST(FVMVSamplesAtomicSplit) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    printf ("\nFVMV samples atomic split API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    FloatM2D    measres(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVTestValues\n\n" );

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        
//		TIME.Wait( 1.5 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV samples atomic split API test...\n");

}
#endif

#if 1
TEST(FVMVSamplesComposite) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    printf ("\nFVMV samples composite API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    FloatM2D    measres(lowpins.GetNumPins(), 10);
    UnsignedM1D meascount(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVTestValues\n\n" );

    VI.Gate    (lowpins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 11 uF);

        // The I range is needed here for the correct settling time calculation:
                //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.Force (lowpins, VI_FORCE_V, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

//		TIME.Wait( 1.5 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        UnsignedM meascountval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 10, 5.04 usec);        
                TIME.Wait (50.4 usec);
                VI.ReadMeasureCount (lowpins[piter], meascountval, 10);
                meascount.SetValue(piter, meascountval);
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp);
                measres.SetValue(piter, measval);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        CHECK_EQUAL(10, meascount);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV samples composite API test...\n");

}
#endif
#endif


#ifdef  FVMVDiffTesting
#if 1
TEST(FVMVDiffAverageAtomicSplit) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
    printf ("\nFVMVDiff average atomic split API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

    FloatM1D    measres(lowpins.GetNumPins());
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVDiffTestValues\n\n" );

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    CBIT.Close( cbitpins );

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;
                
        VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
                //
        VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (highpins, pvalues->ref_force);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        
		TIME.Wait( 1.5 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);        
                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->meas_exp), measres);
    }
    
    CBIT.Open( cbitpins );

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff average atomic split API test...\n");

}
#endif


#if 1
TEST(FVMVDiffAverageAtomic) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
    printf ("\nFVMVDiff average atomic API test...\n");

    int                 idx;
    FloatM1D    measres;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVDiffTestValues\n\n" );

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;
                
        VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
                //
        VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (highpins, pvalues->ref_force);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);

		TIME.Wait( 1.5 msec );

        VI.MeasureVdiffAverage (lowpins, highpins, measres, pvalues->meas_exp);

        CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->meas_exp), measres);
    }
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff average atomic API test...\n");

}
#endif

#if 1
TEST(FVMVDiffAverageComposite) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
    printf ("\nFVMVDiff average composite API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    FloatM1D    measres(lowpins.GetNumPins());
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;
                
        VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (highpins, pvalues->ref_force);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

		TIME.Wait( 1.5 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE,
                                     pvalues->measv_range, 1, 5.04 usec);        
                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->meas_exp), measres);
    }
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff average composite API test...\n");

}
#endif

#if 1
TEST(FVMVDiffSamplesAtomicSplit) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
    printf ("\nFVMVDiff samples atomic split API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               allpins(lowpins+highpins);
    FloatM2D    measres(lowpins.GetNumPins(), 10);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVDiffTestValues\n\n" );

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;
                
        VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (highpins, pvalues->ref_force);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        
		TIME.Wait( 1.5 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);        
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->meas_exp), measres);
    }
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff samples atomic split API test...\n");

}
#endif

#if 1
TEST(FVMVDiffSamplesAtomic) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
    printf ("\nFVMVDiff samples atomic API test...\n");

    int                 idx;
    FloatM2D    measres;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVDiffTestValues\n\n" );

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;
                
        VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (highpins, pvalues->ref_force);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);

		TIME.Wait( 1.5 msec );

        VI.MeasureVdiffSamples (lowpins, highpins, measres, pvalues->meas_exp);

        CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->meas_exp), measres);
    }
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff samples atomic API test...\n");

}
#endif


#if 1
TEST(FVMVDiffSamplesComposite) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
    printf ("\nFVMVDiff samples composite API test...\n");
        
    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    FloatM2D    measres(lowpins.GetNumPins(), 10);
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVDiffTestValues\n\n" );

    VI.Gate    (allpins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;
                
        VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV (highpins, pvalues->ref_force);
        VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

		TIME.Wait( 1.5 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, pvalues->measv_range, 10, 5.04 usec);        
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->meas_exp), measres);
    }
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff samples composite API test...\n");

}
#endif
#endif


#ifdef  FVMVITesting
#if 1
TEST(FVMVIAverageComposite) 
{
    printf ("\nFVMVI average composite API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

    FloatM1D    measresi(lowpins.GetNumPins());
    FloatM1D    measresv(lowpins.GetNumPins());
    test_values *pvalues;

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);

        CBIT.Close( cbitpins );

    // Low pins:
        //
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        pvalues = FVMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 1 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.Force (lowpins, VI_FORCE_V, pvalues->force - Vgs, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

        // The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        //
		TIME.Wait( 10 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE, pvalues->measi_range, 1, 5.04 usec);        

                TIME.Wait (10 msec);

                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measv_range, 1, 5.04 usec);        

                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);

                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));

        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV  :: ", FloatS(pvalues->measv_exp - Vgs), measresv);
        IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measresi);
    }

    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FVMVI average composite API test...\n");
}
#endif

#if 1
TEST(FVMVIAverageAtomicSplit) 
{
        printf ("\nFVMVI average atomic split API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    FloatM1D    measresi(lowpins.GetNumPins());
    FloatM1D    measresv(lowpins.GetNumPins());
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

        CBIT.Close( cbitpins );

    // Low pins:
        //
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        pvalues = FVMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 1 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.ForceV (lowpins, pvalues->force - Vgs, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);

        // The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        //
		TIME.Wait( 10 msec );

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);

                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);        

                TIME.Wait (10 msec);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        

                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);

                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV  :: ", FloatS(pvalues->measv_exp - Vgs), measresv);
        IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measresi);
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FVMVI average atomic split API test...\n");

}
#endif

#if 1
TEST(FVMVIAverageAtomic) 
{
    printf ("\nFVMVI average atomic API test...\n");

    int                 idx;
    FloatM1D    measresv;
    FloatM1D    measresi;
    IntM1D              alarms;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    CBIT.Close( cbitpins );

    // Low pins:
    //
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        pvalues = FVMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 1 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.ForceV (lowpins, pvalues->force - Vgs, pvalues->force_range);

        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);

        TIME.Wait( 15 msec );

        // Clear alarms:
        //
        VI.ReadAlarms (lowpins);

        // The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        //
        //      TIME.Wait( 15 msec );

        VI.MeasureIAverage (lowpins, measresi, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));

        VI.MeasureVAverage (lowpins, measresv, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV  :: ", FloatS(pvalues->measv_exp - Vgs), measresv);
        IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measresi);
            
        // Test alarms:
        //
        alarms = VI.ReadAlarms(lowpins);
		
		// Alarms cannot be tested reliably in the HUT because the 
		// clamp range is 1A and is +/-50mA accurate. The maximum current 
		// we can get through the load is 3.7mA.
#if 0
        if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {

            IO.Print (IO.Stdout, "Force: %8.3f V  :: ", FloatS( pvalues->force ) );
            IO.Print (IO.Stdout, "Expect: %8.3f V :: alarms %d\n", FloatS( pvalues->measv_exp ), alarms );

            //  Note :  Needs to be revisited. Very touchy
            //
            if (pvalues->force > pvalues->measv_exp)            
                CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
            else if (pvalues->force < pvalues->measv_exp)            
                CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);    
            else    
                CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);    
        }        
#endif
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FVMVI average atomic API test...\n");

}
#endif

#if 1
TEST(FVMVISamplesAtomic) 
{
    printf ("\nFVMVI samples atomic API test...\n");

    int                 idx;
    FloatM2D    measresv;
    FloatM2D    measresi;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    CBIT.Close( cbitpins );

    // Low pins:
    //
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        pvalues = FVMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 1 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.ForceV (lowpins, pvalues->force - Vgs, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);

        // The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        //
        TIME.Wait (25 msec);

        // Clear alarms:
        //
        VI.ReadAlarms (lowpins);

        VI.MeasureISamples (lowpins, measresi, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));

        VI.MeasureVSamples (lowpins, measresv, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

#if 0
        for ( int num = 0; num < lowpins.GetNumPins(); num++ )
        {
            IO.Print (IO.Stdout, "V Exp: %10.4fV, Meas: %10.4fV\n", FloatS(pvalues->measv_exp - Vgs), measresv[ num ]);
            IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measresi[ num ]);
        }
#endif
            
    }
    
    CBIT.Open( cbitpins );
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FVMVI samples atomic API test...\n");

}
#endif

#if 1
TEST(FVMVISamplesAtomicSplit) 
{
    printf ("\nFVMVI samples atomic split API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    FloatM2D    measresi(lowpins.GetNumPins(), 10);
    FloatM2D    measresv(lowpins.GetNumPins(), 10);
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    CBIT.Close( cbitpins );

    // Low pins:
    //
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        pvalues = FVMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 1 uF);

        // The I range is needed here for the correct settling time calculation:
                //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.ForceV (lowpins, pvalues->force - Vgs, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);

        // The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        //
        TIME.Wait (10 msec);

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);

                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        

                TIME.Wait (10 msec);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        

                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FVMVI samples atomic split API test...\n");

}
#endif

#if 1
TEST(FVMVISamplesComposite) 
{
    printf ("\nFVMVI samples composite API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    FloatM2D    measresi(lowpins.GetNumPins(), 10);
    FloatM2D    measresv(lowpins.GetNumPins(), 10);
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FVMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);

    CBIT.Close( cbitpins );

    // Low pins:
    //
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        pvalues = FVMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 1 uF);

        // The I range is needed here for the correct settling time calculation:
        //
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.Force (lowpins, VI_FORCE_V, pvalues->force - Vgs, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

        // The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        //
        TIME.Wait (10 msec);

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);

                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 10, 5.04 usec);        

                TIME.Wait (10 msec);

                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 10, 5.04 usec);        

                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FVMVI samples composite API test...\n");

}
#endif
#endif

#ifdef  FIMVITesting
#if 1
TEST(FIMVIAverageAtomicSplit) 
{
        printf ("\nFIMVI average atomic split API test...\n");

    int                 idx;
    FloatM1D    measres;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

    FloatM1D    measresi(lowpins.GetNumPins());
    FloatM1D    measresv(lowpins.GetNumPins());
    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FIMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    CBIT.Close( cbitpins );

    // Low pins:
    //
    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        pvalues = FIMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 11 uF);
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsV (lowpins, pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);

        // The queued delays in drivers do not apply to FI, hence this wait.
        //
        TIME.Wait (2 msec);

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);

                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);        

                TIME.Wait (5.04 usec);

                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        

                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);

                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

        IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA  ::  ", FloatS(pvalues->measi_exp), measresi);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp - Vgs), measresv);
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FIMVI average atomic split API test...\n");

}
#endif

#if 1
TEST(FIMVIAverageComposite) 
{
    printf ("\nFIMVI average composite API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    FloatM1D    measresi(lowpins.GetNumPins());
    FloatM1D    measresv(lowpins.GetNumPins());
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FIMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);

    CBIT.Close( cbitpins );

    // Low pins:
    //
    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        pvalues = FIMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 11 uF);

        // The V range is needed for the clamps.
        //
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.Force (lowpins, VI_FORCE_I, pvalues->force, pvalues->force_range, pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);

        // The queued delays in drivers do not apply to FI, hence this wait.
        //
        TIME.Wait (3 msec);

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);

                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE, pvalues->measi_range, 1, 5.04 usec);        

                TIME.Wait (5.04 usec);

                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measv_range, 1, 5.04 usec);        

                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);

                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp -Vgs);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp -Vgs, measresv, fabs((pvalues->measv_exp -Vgs) * pvalues->measv_accuracy));

        IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA  :: ", FloatS(pvalues->measi_exp), measresi);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp - Vgs), measresv);
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FIMVI average composite API test...\n");

}
#endif

#if 1
TEST(FIMVIAverageAtomic) 
{
        printf ("\nFIMVI average atomic API test...\n");

    int                 idx;
    FloatM1D    measresv;
    FloatM1D    measresi;
    IntM1D              alarms;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FIMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    CBIT.Close( cbitpins );

    // Low pins:
    //
    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        pvalues = FIMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 11 uF);
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsV (lowpins, pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);
        VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);

        // The queued delays in drivers do not apply to FI, hence this wait.
        //
        TIME.Wait (2 msec);

        // Clear alarms:
        //
        VI.ReadAlarms (lowpins);

        VI.MeasureIAverage (lowpins, measresi, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));

        VI.MeasureVAverage (lowpins, measresv, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

        IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA  :: ", FloatS(pvalues->measi_exp), measresi);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp - Vgs), measresv);
            
        // Test alarms:
        //
        alarms = VI.ReadAlarms(lowpins);

		// Alarms cannot be tested reliably in the HUT because the 
		// clamp range is 1A and is +/-50mA accurate. The maximum current 
		// we can get through the load is 3.7mA.
#if 0
        if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {

          IO.Print (IO.Stdout, "Force: %8.3f V  :: ", FloatS( pvalues->force ) );
          IO.Print (IO.Stdout, "V Expect: %8.3f V :: alarms %d\n", FloatS( pvalues->measv_exp ), alarms );

          if (pvalues->force > pvalues->measi_exp)            
              CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
          else if (pvalues->force < pvalues->measi_exp)            
              CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);    
          else    
              CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);    
        }        
#endif
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FIMVI average atomic API test...\n");

}
#endif


#if 1
TEST(FIMVISamplesAtomic) 
{
    printf ("\nFIMVI samples atomic API test...\n");

    int                 idx;
    FloatM2D    measres;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FIMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    CBIT.Close( cbitpins );

    // Low pins:
    //
    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        pvalues = FIMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 0.01 uF);
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsV (lowpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);

        // The queued delays in drivers do not apply to FI, hence this wait.
        //
        TIME.Wait (2 msec);

        VI.MeasureISamples (lowpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, fabs(pvalues->measi_exp * pvalues->measi_accuracy));

        VI.MeasureVSamples (lowpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FIMVI samples atomic API test...\n");

}
#endif

#if 1
TEST(FIMVISamplesAtomicSplit) 
{
    printf ("\nFIMVI samples atomic split API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    FloatM2D    measresi(lowpins.GetNumPins(), 10);
    FloatM2D    measresv(lowpins.GetNumPins(), 10);
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FIMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    CBIT.Close( cbitpins );

    // Low pins:
        //
    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        pvalues = FIMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 0.01 uF);
        VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsV (lowpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);

        // The queued delays in drivers do not apply to FI, hence this wait.
        //
        TIME.Wait (2 msec);

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);

                VI.ClearMeasurements (lowpins[piter]);          
                VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        

                TIME.Wait (50.4 usec);    

                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        

                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);

                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FIMVI samples atomic split API test...\n");
        
}
#endif

#if 1
TEST(FIMVISamplesComposite) 
{
    printf ("\nFIMVI samples composite API test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    FloatM2D    measresi(lowpins.GetNumPins(), 10);
    FloatM2D    measresv(lowpins.GetNumPins(), 10);
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

    //  IO.Print (IO.Stdout, "\n***** Data Set : FIMVILowPinsValues\n\n" );

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (lowpins, VI_GATE_ON);

    CBIT.Close( cbitpins );

    // Low pins:
    //
    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        pvalues = FIMVILowPinsValues + idx;

        VI.SetBandwidthV (lowpins, pvalues->comp, 0.01 uF);

        // The V range is needed for the clamps.
                //
        VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.Force (lowpins, VI_FORCE_I, pvalues->force, pvalues->force_range, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);

        // The queued delays in drivers do not apply to FI, hence this wait.
        //
        TIME.Wait (15 msec);

        // Need to serialize pins and sites that are on the same board:
        //
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
            {
                RunTime.SetActiveSites (*siter);

                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 10, 5.04 usec);        

                TIME.Wait (50.4 usec);    

                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 10, 5.04 usec);        

                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);

                        VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
    }
    
    CBIT.Open( cbitpins );

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

        EV_BreakPoint( "FIMVI samples composite API test...\n");

}
#endif
#endif

#ifdef  LocalTesting
TEST(LocalMode) 
{
        printf ("\nLocal mode and gate off test...\n");

    int                 idx;
    FloatM1D    measres1;
    FloatM1D    measres2;
    FloatM1D    measres3;
    FloatM1D    measres4;
    FloatM1D    measres5;
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

    test_values localValues = { 0.0010, 0.050, 7, -2,  8, 0.10, 2.650, ACC2, 0.0001, ACC2, VI_COMP_MIN_OVERSHOOT};
    test_values *pvalues = &localValues;

        CBIT.Close( cbitpins );

        //      IO.Print (IO.Stdout, "\n***** Data Set : FIMVIHighPinsValues\n\n" );

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ (highpins, VI_MODE_LOCAL);
    VI.Gate    (highpins, VI_GATE_ON);

    VI.SetMeasureSamples (highpins, 10);
    VI.SetMeasureDelay (highpins, 5.04 usec);
        VI.SetBandwidthV (highpins, pvalues->comp, 0.1 uF);

    // The V range is needed for the clamps.
        //
    VI.SetMeasureVRange (highpins, pvalues->measv_range);
    VI.Force (highpins, VI_FORCE_I, pvalues->force, pvalues->force_range, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
    TIME.Wait (10 msec);
    VI.MeasureVAverage (highpins, measres1, pvalues->measv_exp);

    VI.ConnectDZ  (highpins, VI_MODE_REMOTE);
    TIME.Wait (10 msec);
    VI.MeasureVAverage (highpins, measres2, pvalues->measv_exp);

    VI.Connect (highpins, VI_TO_DUT, VI_MODE_LOCAL);
    TIME.Wait (10 msec);
    VI.MeasureVAverage (highpins, measres3, 2.65);

    CBIT.Open( cbitpins );
    VI.Gate (highpins, VI_GATE_OFF_HIZ);
    TIME.Wait (10 msec);
    VI.MeasureVAverage (highpins, measres4, 0.76);

    VI.Gate (highpins, VI_GATE_OFF_LOZ);
    TIME.Wait (10 msec);
    VI.MeasureVAverage (highpins, measres5, 0.76);

    CHECK_CLOSE(pvalues->measv_exp, measres1, fabs( pvalues->measv_exp * pvalues->measv_accuracy ));
    CHECK_CLOSE(pvalues->measv_exp, measres2, fabs( pvalues->measv_exp * pvalues->measv_accuracy ));
    CHECK_CLOSE(pvalues->measv_exp, measres3, fabs( pvalues->measv_exp * pvalues->measv_accuracy ));
    CHECK_CLOSE(0.76, measres4, fabs( 0.76 * pvalues->measv_accuracy ));
    CHECK_CLOSE(0.76, measres5, fabs( 0.76 * pvalues->measv_accuracy ));
    
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres1);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres2);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres3);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(0.76), measres4);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(0.76), measres5);

    VI.Force (highpins, VI_FORCE_I, 0.0, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

    CBIT.Open( cbitpins );

    VI.Disconnect (highpins);

    EV_BreakPoint( "Local mode and gate off test...\n");

}
#endif


#ifdef  DelaySampleTesting
TEST(DelayAndSamples) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
        printf ("\nMeasure delay and samples test...\n");

    FloatM2D    measres;
    PinML               lowpins("lowhcovipins");

    VI.ForceV  (lowpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 4096);

        VI.SetBandwidthV (lowpins, VI_COMP_MIN_OVERSHOOT, 0.01 uF);
    VI.SetMeasureIRange (lowpins, 5 mA);
    VI.SetClampsI (lowpins, 5 mA, -5 mA);
        VI.ForceV (lowpins, 1 V);

        // Test min delay, max samples.
        //
    VI.SetMeasureVRange (lowpins, 2 V);
    TIME.StartTimer();
    VI.MeasureVSamples (lowpins, measres, 1 V);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
                CHECK(TIME.StopTimer() > 4096 * 5.04 usec);
    CHECK_CLOSE(1 V, measres, 200 mV);
    
        // Test max delay
        //
    VI.SetMeasureDelay (lowpins, 4.8642 msec);
    VI.SetMeasureSamples (lowpins, 100);
    measres.Resize(lowpins.GetNumPins(), 100);
    TIME.StartTimer();
    VI.MeasureVSamples (lowpins, measres, 1 V);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
                CHECK(TIME.StopTimer() > (100 * 4.8642 msec));
    CHECK_CLOSE(1 V, measres, 200 mV);


    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

        EV_BreakPoint( "Measure delay and samples test...\n");

}
#endif

#ifdef  TriggerTesting
#if 1
TEST(TriggersAtomicSplit) 
{
        printf ("\nTriggers atomic split API test...\n");

    PinML               pins("highhcovipins");
    PinM                trigpin("trigpin");
    PinML               cbitpins("allhcovicbitpins");

    FloatM2D    measresi(pins.GetNumPins(), 1000);
    FloatM2D    measresv(pins.GetNumPins(), 1000);
    test_values *pvalues;

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVIHighPinsValues\n\n" );

    VI.ForceV  (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (pins, VI_GATE_ON);
    VI.SetMeasureDelay (pins, 5.04 usec);
    VI.SetMeasureSamples (pins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

        CBIT.Close( cbitpins );

    pvalues = FVMVIHighPinsValues;

        VI.SetBandwidthV (pins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
    //
    VI.SetMeasureIRange (pins, pvalues->measi_range);
    VI.ForceV (pins, pvalues->force - Vgs, pvalues->force_range);
    VI.SetMeasureVRange (pins, pvalues->measv_range);
    VI.SetClampsI (pins, pvalues->high_clamp, pvalues->low_clamp);

    // The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
    //
        TIME.Wait (25 msec);

    // Test start trigger:
    //
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_START, "MySyncRef1");

    // Need to serialize pins and sites that are on the same board:
    //
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
        {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
        {
                RunTime.SetActiveSites (*siter);
                        VI.ClearMeasurements (pins[piter]);             
                VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
                VI.ReadMeasureCount (pins[piter], meascountval, 0);
                CHECK_EQUAL (0, meascountval);

                SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (pins[piter]);
                CHECK_EQUAL (false, timeoutstatus);
                VI.ReadMeasureCount (pins[piter], meascountval, 1000);
                CHECK_EQUAL (1000, meascountval);

                        VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        
                SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (pins[piter]);
                CHECK_EQUAL (false, timeoutstatus);
                VI.ReadMeasureCount (pins[piter], meascountval, 2000);
                CHECK_EQUAL (2000, meascountval);

                VI.ReadMeasureSamples (pins[piter], measval, pvalues->measi_exp);
            measresi.SetValue(piter, measval);
                VI.ReadMeasureSamples (pins[piter], measval, pvalues->measv_exp - Vgs);
            measresv.SetValue(piter, measval);
                }
        }
    RunTime.SetActiveSites (saved_sites);    

    CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
    CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

        // Test step trigger:
        //
    VI.SetMeasureSamples (pins, 10);
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_STEP, "MySyncRef1");

        // Need to serialize pins and sites that are on the same board:
        //
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
        {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
        {
                RunTime.SetActiveSites (*siter);
                        VI.ClearMeasurements (pins[piter]);             
                VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
            for (int idx = 1; idx <= 10; idx++)
            {
                        SYS.GenerateTrigger (trigpin);
                TIME.Wait (5.04 usec);
                        VI.ReadMeasureCount (pins[piter], meascountval, idx);
                        CHECK_EQUAL (idx, meascountval);
            }    

                        VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        
            for (int idx = 11; idx <= 20; idx++)
            {
                        SYS.GenerateTrigger (trigpin);
                TIME.Wait (5.04 usec);
                        VI.ReadMeasureCount (pins[piter], meascountval, idx);
                        CHECK_EQUAL (idx, meascountval);
            }    

                VI.ReadMeasureSamples (pins[piter], measval, pvalues->measi_exp);
            measresi.SetValue(piter, measval);
                VI.ReadMeasureSamples (pins[piter], measval, pvalues->measv_exp - Vgs);
            measresv.SetValue(piter, measval);
                }
        }
    RunTime.SetActiveSites (saved_sites);    
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    {
        CHECK_CLOSE(pvalues->measi_exp, measresi[piter].Slice(0,9), fabs(pvalues->measi_exp * pvalues->measi_accuracy));
            CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv[piter].Slice(0,9), fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

        if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
                CHECK_EQUAL(UTL_FAIL_VALUE, measresi[piter].Slice(10, 999));
                CHECK_EQUAL(UTL_FAIL_VALUE, measresv[piter].Slice(10, 999));
        }    
        }
    
        CBIT.Open( cbitpins );

    VI.Gate       (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_STEP);

        EV_BreakPoint( "Triggers atomic split API test...\n");

}
#endif

#if 1
TEST(TriggersCompositeSplit) 
{
        printf ("\nTriggers composite split API test...\n");

    PinML               pins("highhcovipins");
    PinM                trigpin("trigpin");
    PinML               cbitpins("allhcovicbitpins");

    FloatM2D    measresi(pins.GetNumPins(), 1000);
    FloatM2D    measresv(pins.GetNumPins(), 1000);
    test_values *pvalues;

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVIHighPinsValues\n\n" );

        CBIT.Close( cbitpins );

    VI.ForceV  (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (pins, VI_GATE_ON);
    VI.SetMeasureDelay (pins, 5.04 usec);
    VI.SetMeasureSamples (pins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVIHighPinsValues;

        VI.SetBandwidthV (pins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
        //
    VI.SetMeasureIRange (pins, pvalues->measi_range);
    VI.ForceV (pins, pvalues->force - Vgs, pvalues->force_range);
    VI.SetClampsI (pins, pvalues->high_clamp, pvalues->low_clamp);

        // The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
        //
        TIME.Wait (25 msec);

        // Test start trigger:
        //
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_START, "MySyncRef1");

        // Need to serialize pins and sites that are on the same board:
        //
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
        {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
        {
                RunTime.SetActiveSites (*siter);
                        VI.ClearMeasurements (pins[piter]);             
                        VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 1000, 5.04 usec);        
                VI.ReadMeasureCount (pins[piter], meascountval, 0);
                CHECK_EQUAL (0, meascountval);

                SYS.GenerateTrigger (trigpin);

            timeoutstatus = VI.Wait (pins[piter]);
                CHECK_EQUAL (false, timeoutstatus);

                VI.ReadMeasureCount (pins[piter], meascountval, 1000);
                CHECK_EQUAL (1000, meascountval);

                        VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 1000, 5.04 usec);        
                SYS.GenerateTrigger (trigpin);

            timeoutstatus = VI.Wait (pins[piter]);
                CHECK_EQUAL (false, timeoutstatus);

                VI.ReadMeasureCount (pins[piter], meascountval, 2000);
                CHECK_EQUAL (2000, meascountval);

                VI.ReadMeasureSamples (pins[piter], measval, pvalues->measi_exp);
            measresi.SetValue(piter, measval);

                VI.ReadMeasureSamples (pins[piter], measval, pvalues->measv_exp - Vgs);
            measresv.SetValue(piter, measval);
                }
        }
    RunTime.SetActiveSites (saved_sites);    

    CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
    CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

        // Test step trigger:
        //
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_STEP, "MySyncRef1");

        // Need to serialize pins and sites that are on the same board:
        //
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
        {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
        {
                RunTime.SetActiveSites (*siter);
                        VI.ClearMeasurements (pins[piter]);             
                        VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 10, 5.04 usec);        

            for (int idx = 1; idx <= 10; idx++)
            {
                        SYS.GenerateTrigger (trigpin);
                TIME.Wait (5.04 usec);
                        VI.ReadMeasureCount (pins[piter], meascountval, idx);
                        CHECK_EQUAL (idx, meascountval);
            }    

                        VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 10, 5.04 usec);        

            for (int idx = 11; idx <= 20; idx++)
            {
                        SYS.GenerateTrigger (trigpin);
                TIME.Wait (5.04 usec);
                        VI.ReadMeasureCount (pins[piter], meascountval, idx);
                        CHECK_EQUAL (idx, meascountval);
            }    

                VI.ReadMeasureSamples (pins[piter], measval, pvalues->measi_exp);
            measresi.SetValue(piter, measval);

                VI.ReadMeasureSamples (pins[piter], measval, pvalues->measv_exp - Vgs);
            measresv.SetValue(piter, measval);
                }
        }
    RunTime.SetActiveSites (saved_sites);    
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    {
        CHECK_CLOSE(pvalues->measi_exp, measresi[piter].Slice(0,9), fabs(pvalues->measi_exp * pvalues->measi_accuracy));
            CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv[piter].Slice(0,9), fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

        if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
                CHECK_EQUAL(UTL_FAIL_VALUE, measresi[piter].Slice(10, 999));
                CHECK_EQUAL(UTL_FAIL_VALUE, measresv[piter].Slice(10, 999));
        }    
        }
    
        CBIT.Open( cbitpins );

    VI.Gate       (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_STEP);

        EV_BreakPoint( "Triggers composite split API test...\n");

}
#endif

#if 1
TEST(VDiffTriggersAtomicSplit) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
        printf ("\nVDiff triggers atomic split API test...\n");

    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               allpins(lowpins+highpins);
    PinM                trigpin("trigpin");
    FloatM2D    measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVDiffTestValues\n\n" );

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVDiffTestValues;
        
    VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
        //
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

        // Test start trigger:
        //
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_START, "MySyncRef1");

    VI.SetMeasureVRange (lowpins, pvalues->measv_range);

        // Need to serialize pins and sites that are on the same board:
        //
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
        {
                RunTime.SetActiveSites (*siter);
                        VI.ClearMeasurements (lowpins[piter]);          
                        VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);        
                VI.ReadMeasureCount (lowpins[piter], meascountval, 0);
                CHECK_EQUAL (0, meascountval);

                SYS.GenerateTrigger (trigpin);

            timeoutstatus = VI.Wait (lowpins[piter]);
                CHECK_EQUAL (false, timeoutstatus);

                VI.ReadMeasureCount (lowpins[piter], meascountval, 1000);
                CHECK_EQUAL (1000, meascountval);

                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
            measres.SetValue(piter, measval);
                }
        }
    RunTime.SetActiveSites (saved_sites);    

    CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
    
        // Test step trigger:
        //
    VI.SetMeasureSamples (lowpins, 10);
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_STEP, "MySyncRef1");

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
        {
                RunTime.SetActiveSites (*siter);
                        VI.ClearMeasurements (lowpins[piter]);          
                        VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);        

            for (int idx = 1; idx <= 10; idx++)
            {
                        SYS.GenerateTrigger (trigpin);
                TIME.Wait (5.04 usec);
                        VI.ReadMeasureCount (lowpins[piter], meascountval, idx);
                        CHECK_EQUAL (idx, meascountval);
            }    

                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
            measres.SetValue(piter, measval);
                }
        }
    RunTime.SetActiveSites (saved_sites);    

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    {
        CHECK_CLOSE(pvalues->meas_exp, measres[piter].Slice(0,9), fabs(pvalues->meas_exp) * pvalues->meas_accuracy);

        if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
                    CHECK_EQUAL(UTL_FAIL_VALUE, measres[piter].Slice(10, 999));
        }
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
    VI.DisconnectMeasureTrigger (lowpins, VI_TRIGGER_STEP);

        EV_BreakPoint( "VDiff triggers atomic split API test...\n");

}
#endif

#if 1
TEST(VDiffTriggersComposite) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
        printf ("\nVDiff triggers composite API test...\n");

    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinM                trigpin("trigpin");
    PinML               allpins(lowpins+highpins);
    FloatM2D    measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVDiffTestValues\n\n" );

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVDiffTestValues;
        
    VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
        //
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

        // Test start trigger:
        //
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_START, "MySyncRef1");

        // Need to serialize pins and sites that are on the same board:
        //
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
        {
                RunTime.SetActiveSites (*siter);

                        VI.ClearMeasurements (lowpins[piter]);          
                        VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, pvalues->measv_range, 1000, 5.04 usec);        

                VI.ReadMeasureCount (lowpins[piter], meascountval, 0);
                CHECK_EQUAL (0, meascountval);

                SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (lowpins[piter]);
                CHECK_EQUAL (false, timeoutstatus);
                VI.ReadMeasureCount (lowpins[piter], meascountval, 1000);
                CHECK_EQUAL (1000, meascountval);

                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
            measres.SetValue(piter, measval);
                }
        }
    RunTime.SetActiveSites (saved_sites);    

    CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
    
        // Test step trigger:
        //
    VI.SetMeasureSamples (lowpins, 10);
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_STEP, "MySyncRef1");

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
        {
                RunTime.SetActiveSites (*siter);
                        VI.ClearMeasurements (lowpins[piter]);          
                        VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES,
                        pvalues->measv_range, 10, 5.04 usec);        
            for (int idx = 1; idx <= 10; idx++)
            {
                        SYS.GenerateTrigger (trigpin);
                TIME.Wait (5.04 usec);
                        VI.ReadMeasureCount (lowpins[piter], meascountval, idx);
                        CHECK_EQUAL (idx, meascountval);
            }    

                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
            measres.SetValue(piter, measval);
                }
        }
    RunTime.SetActiveSites (saved_sites);    

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    {
        CHECK_CLOSE(pvalues->meas_exp, measres[piter].Slice(0,9), fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
        if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
                {
                    CHECK_EQUAL(UTL_FAIL_VALUE, measres[piter].Slice(10, 999));
                }
        }
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
    VI.DisconnectMeasureTrigger (lowpins, VI_TRIGGER_STEP);

        EV_BreakPoint( "VDiff triggers composite API test...\n");

}
#endif
#endif

#ifdef  TimeoutTesting
TEST(Timeout) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
        printf ("\nTimeout test...\n");

    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinM                trigpin("trigpin");
    PinML               allpins(lowpins+highpins);
    FloatM2D    measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVDiffTestValues\n\n" );

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVDiffTestValues;
        
    VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
        //
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
        VI.SetTimeout (500 msec);
    
        // Test start trigger:
        //
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_START, "MySyncRef1");

        // Need to serialize pins and sites that are on the same board:
        //
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
        {
                RunTime.SetActiveSites (*siter);

                        VI.ClearMeasurements (lowpins[piter]);          
                        VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, pvalues->measv_range, 1000, 5.04 usec);        

                TIME.StartTimer();

            timeoutstatus = VI.Wait (lowpins[piter]);
                if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
            {
                                CHECK(TIME.StopTimer() > 500 msec);
                        CHECK_EQUAL (true, timeoutstatus);
                        }
            else
                        CHECK_EQUAL (false, timeoutstatus);
                
                VI.ReadMeasureSamples (lowpins[piter], measval, UTL_FAIL_VALUE);
            measres.SetValue(piter, measval);
                }
        }
    RunTime.SetActiveSites (saved_sites);    
    CHECK_EQUAL(UTL_FAIL_VALUE, measres);

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
    VI.DisconnectMeasureTrigger (lowpins, VI_TRIGGER_START);
        VI.SetTimeout (1 sec);

        EV_BreakPoint( "Timeout test...\n");

}
#endif

#ifdef  SerialTesting
#if 1
TEST(SerialAverageAtomic) 
{
        printf ("\nSerial average atomic API test...\n");

    int                 idx;
    FloatM1D    measresv;
    FloatM1D    measresi;
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVIHighPinsValues\n\n" );

        test_values localValues = { 4.000,  8, 0.10,   -0.10,    8, 0.10,  4.000, ACC2, 0.0032, ACC4, VI_COMP_MIN_OVERSHOOT};
    test_values *pvalues = &localValues;

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 10);
        VI.SetMeasureMethod (MEASURE_SERIAL);

        VI.SetBandwidthV (highpins, pvalues->comp, 0.01 uF);

        CBIT.Close( cbitpins );

    // The I range is needed here for the correct settling time calculation:
        //
    VI.SetMeasureIRange (highpins, pvalues->measi_range);
    VI.ForceV (highpins, pvalues->force - Vgs, pvalues->force_range);

    VI.SetMeasureVRange (highpins, pvalues->measv_range);
    VI.SetClampsI (highpins, pvalues->high_clamp, pvalues->low_clamp);

        // The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
        //
        TIME.Wait (25 msec);

    VI.MeasureIAverage (highpins, measresi, pvalues->measi_exp);
    CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));

    VI.MeasureVAverage (highpins, measresv, pvalues->measv_exp - Vgs);
    CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV  :: ", FloatS(pvalues->measv_exp - Vgs), measresv);
        IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measresi);

        CBIT.Open( cbitpins );

    VI.Gate       (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
        VI.SetMeasureMethod (MEASURE_PARALLEL);

        EV_BreakPoint( "Serial average atomic API test...\n");

}
#endif

#if 1
TEST(SerialSamplesAtomic) 
{
        printf ("\nSerial samples atomic API test...\n");

    int                 idx;
    FloatM2D    measres;
    PinML               highpins("highhcovipins");
    PinML               cbitpins("allhcovicbitpins");

    test_values *pvalues;

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVIHighPinsValues\n\n" );

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 10);
        VI.SetMeasureMethod (MEASURE_SERIAL);

        CBIT.Close( cbitpins );

    pvalues = FVMVIHighPinsValues;

        VI.SetBandwidthV (highpins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
        //
    VI.SetMeasureIRange (highpins, pvalues->measi_range);
    VI.ForceV (highpins, pvalues->force - Vgs, pvalues->force_range);
    VI.SetMeasureVRange (highpins, pvalues->measv_range);
    VI.SetClampsI (highpins, pvalues->high_clamp, pvalues->low_clamp);

        // The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
        //
        TIME.Wait (25 msec);

    VI.MeasureISamples (highpins, measres, pvalues->measi_exp);
    CHECK_CLOSE(pvalues->measi_exp, measres, fabs(pvalues->measi_exp * pvalues->measi_accuracy));

    VI.MeasureVSamples (highpins, measres, pvalues->measv_exp - Vgs);
    CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
        
        CBIT.Open( cbitpins );

    VI.Gate       (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
        VI.SetMeasureMethod (MEASURE_PARALLEL);

        EV_BreakPoint( "Serial samples atomic API test...\n");

}
#endif

#if 1
TEST(VDiffSerialAverageAtomic) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
        printf ("\nVDiff serial average atomic API test...\n");

    int                 idx;
    FloatM1D    measres;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

        //      IO.Print (IO.Stdout, "\n***** Data Set : FVMVDiffTestValues\n\n" );

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);
        VI.SetMeasureMethod (MEASURE_SERIAL);

    pvalues = FVMVDiffTestValues;
        
    VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
        //
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.MeasureVdiffAverage (lowpins, highpins, measres, pvalues->meas_exp);

    CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
        IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->meas_exp), measres);
        
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
        VI.SetMeasureMethod (MEASURE_PARALLEL);

        EV_BreakPoint( "VDiff serial average atomic API test...\n");

}
#endif

#if 1
TEST(VDiffSerialSamplesAtomic) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
        printf ("\nVDiff serial samples atomic API test...\n");

    int                 idx;
    FloatM2D    measres;
    PinML               lowpins("lowhcovipins");
    PinML               highpins("highhcovipins");
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

        //      IO.Print (IO.Stdout, "\t***** Data Set : FVMVDiffTestValues\n\n" );

    VI.ForceV  (allpins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);
        VI.SetMeasureMethod (MEASURE_SERIAL);

    pvalues = FVMVDiffTestValues;
        
    VI.SetBandwidthV (allpins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
        //
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.MeasureVdiffSamples (lowpins, highpins, measres, pvalues->meas_exp);

    CHECK_CLOSE(pvalues->meas_exp, measres, fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
        
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
        VI.SetMeasureMethod (MEASURE_PARALLEL);

        EV_BreakPoint( "VDiff serial samples atomic API test...\n");

}
#endif
#endif

#ifdef  VMTesting
TEST(VM) 
{
        printf ("\nVM  test...\n");

    int                 idx;
    FloatM1D    measres;
    PinML               allhcovipins ("allhcovipins");
    PinML               cbitpins("allhcovicbitpins");

        CBIT.Close( cbitpins );

    VI.ForceV   ( allhcovipins, 0 V);
    VI.Gate     ( allhcovipins, VI_GATE_OFF_LOZ );
    VI.ConnectDZ( allhcovipins, VI_MODE_LOCAL );
    VI.Connect  ( allhcovipins, VI_TO_DUT, VI_MODE_VM ); 

    VI.SetMeasureSamples( allhcovipins, 8 );
        VI.SetBandwidthV    ( allhcovipins, VI_COMP_MIN_SETTLING_TIME, 0.01 uF );

    // The I range is needed here for the correct settling time calculation:
        //
    VI.SetMeasureIRange( allhcovipins, 5 mA );
    VI.SetClampsI      ( allhcovipins, 5 mA, -5 mA );
    VI.SetMeasureVRange( allhcovipins, 3 V );

        VI.MeasureVAverage ( allhcovipins, measres, 0.0 );
        IO.Print (IO.Stdout, "Vout Meas: %8.3fV\n", measres);

        CHECK( measres < 1.0e-2 );
    
        CBIT.Open( cbitpins );

        VI.MeasureVAverage ( allhcovipins, measres, 0.4 );
        IO.Print (IO.Stdout, "Vout Meas: %8.3fV\n", measres);

        CHECK( measres > 3.0e-1 );
    
    VI.Gate      ( allhcovipins, VI_GATE_OFF_LOZ );
    VI.ForceV    ( allhcovipins, 0 V );
    VI.Disconnect( allhcovipins );

        EV_BreakPoint( "VM  test...\n");

}
#endif

#ifdef  ABUSTesting
TEST(ABUSConnection)
{
    printf ("\nTesting ABUS connection...\n");
    printf ("\n  ###  NOTE : Needs 'setenv LTX_GPIB_OPTIONS ignore_build_config' if run from a view!\n\n");

    PinM        hcovipin                ("pin3");
    PinM        hcovi2pin               ("pin4");
    PinM        hcoviABUSpin    ("pin1");
    PinM        hcovi2ABUSpin   ("pin2");
    PinM        dvmpin                  ("dvmpin");
    PinML       cbitpins("allhcovicbitpins");

        CBIT.Close( cbitpins );
    
    // Setup source:
        //
    PinML vsrcpins = PinML(hcovipin) + hcoviABUSpin;
    VI.ForceV                   (vsrcpins, 0 V);
    VI.SetBandwidthV    (vsrcpins, VI_COMP_MIN_OVERSHOOT, 0.01 uF);
    VI.SetMeasureIRange (hcovipin, 5 mA);
    VI.SetClampsI               (hcovipin, 5 mA);
    VI.SetMeasureIRange (hcoviABUSpin, 50 uA);
    VI.SetClampsI               (hcoviABUSpin, 50 uA);
    VI.Gate                     (vsrcpins, VI_GATE_ON);
    VI.ForceV                   (hcovipin, 5 V);

    PinML isrcpins = PinML(hcovi2pin) + hcovi2ABUSpin;
    VI.ForceI                   (hcovi2pin, 1 mA);
    VI.ForceI                   (hcovi2ABUSpin, 20 uA);
    VI.SetClampsV               (isrcpins, 6 V, -2 V);
    VI.Gate                     (isrcpins, VI_GATE_ON);

        // Setup measure
        //
    DMM.Initialize        (dvmpin);
    DMM.SetMeasureMode    (dvmpin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples (dvmpin, 10);
    
    Sites saved_sites = ActiveSites; 
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)   
    {
        RunTime.SetActiveSites (*siter);

                // Connect cal bus - pin to DVM -------------------------------------- 
                //
            SYS.Connect (hcovipin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmpin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
        
        VIConnectPathM connect_path = VI.GetConnectPath (hcovipin); 
        CHECK_EQUAL(VI_TO_ABUS, connect_path);
        VIConnectModeM connect_mode = VI.GetConnectMode (hcovipin); 
        CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
        connect_mode = VI.GetConnectDZMode (hcovipin); 
                CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
        
                // Do a DVM measure:
                //
        FloatM res;
        DMM.Measure (dvmpin, 6.0 V, 0.0001 V, res, 5 V);
        CHECK_CLOSE (5 V, res, 5 V * ACC2);
                IO.Print (IO.Stdout, "V Exp: %8.4fV,   Meas: %8.4fV\n", FloatS(5 V), res);
                
            SYS.Disconnect (hcovipin, dvmpin); 
        connect_path = VI.GetConnectPath (hcovipin); 
        CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
        connect_mode = VI.GetConnectDZMode (hcovipin); 
                CHECK_EQUAL(VI_MODE_REMOTE, connect_mode);

                // Measure disconnected:
                //
//      DMM.Measure (dvmpin, 1 V, 0.0001 V, res, 0 V);
//        CHECK_CLOSE (0 V, res, 0.2 V);
//              IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(0 V), res);

                // Cal bus: pin to pin local ----------------------------------------
                //
            SYS.Connect (hcovipin,   SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                             hcovi2pin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 
        
        connect_path = VI.GetConnectPath (hcovipin); 
        CHECK_EQUAL(VI_TO_ABUS, connect_path);
        connect_mode = VI.GetConnectMode (hcovipin); 
        CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

        connect_path = VI.GetConnectPath (hcovi2pin); 
        CHECK_EQUAL(VI_TO_ABUS, connect_path);
        connect_mode = VI.GetConnectMode (hcovi2pin); 
        CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

                TIME.Wait( 25 msec );

                // Do a measure:
                //
                VI.StartMeasure (hcovipin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 mA, 1, 5.04 usec);        
        VI.ReadMeasureAverage (hcovipin, res, -1 mA);
        CHECK_CLOSE (-1 mA, res, 1 mA * ACC2);
                IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(-1 mA), res);
                
        VI.Gate            (PinML(hcovi2pin)+hcovipin, VI_GATE_OFF_LOZ);
            SYS.Disconnect (hcovipin, hcovi2pin); 

        connect_path = VI.GetConnectPath (hcovipin); 
        CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
        connect_path = VI.GetConnectPath (hcovi2pin); 
        CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);

                TIME.Wait( 25 msec );

                // Measure disconnected:
                //
                VI.StartMeasure (hcovipin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 mA, 1, 5.04 usec);        
        VI.ReadMeasureAverage (hcovipin, res, 0 mA);
        CHECK_CLOSE (0 mA, res, 0.2 mA);
                IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(0 mA), res);

        // ABUS bus: pin to pin local ---------------------------------------
                //
            SYS.Connect (hcoviABUSpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                             hcovi2ABUSpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 

        connect_path = VI.GetConnectPath (hcoviABUSpin); 
        CHECK_EQUAL(VI_TO_ABUS, connect_path);
        connect_mode = VI.GetConnectMode (hcoviABUSpin); 
        CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

        connect_path = VI.GetConnectPath (hcovi2ABUSpin); 
        CHECK_EQUAL(VI_TO_ABUS, connect_path);
        connect_mode = VI.GetConnectMode (hcovi2ABUSpin); 
        CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

                TIME.Wait( 25 msec );

                // Do a measure:
                //
                VI.StartMeasure (hcoviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50 uA, 1, 5.04 usec);        
        VI.ReadMeasureAverage (hcoviABUSpin, res, -20 uA);
        CHECK_CLOSE (-20 uA, res, 20 uA * ACC3);
                IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(-20 uA), res);

            SYS.Disconnect (hcoviABUSpin, hcovi2ABUSpin); 

        connect_path = VI.GetConnectPath (hcoviABUSpin); 
        CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
        connect_path = VI.GetConnectPath (hcovi2ABUSpin); 
        CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);

                TIME.Wait( 25 msec );

                // Measure disconnected:
                //
                VI.StartMeasure (hcoviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50 uA, 1, 5.04 usec);        
        VI.ReadMeasureAverage (hcoviABUSpin, res, 0 mA);
        CHECK_CLOSE (0 mA, res, 0.2 mA);
                IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(0 mA), res);

#if 0
                // ABUS bus: pin to pin remote/vm ---------------------------------------
        // Note that for some reason the measured voltages don't make sense
        // and we will measure the current. That doesn't let us differentiate
        // from the LOCAL/LOCAL case, but it was tested manually that if one 
        // of the channels is in VM and the other in LOCAL, there is no current
        // flowing. We can't automate the latter, because the system driver
        // would issue a message that such a connection is not possible, because
        // the two channels can't meet on a common line.
                //
            SYS.Connect (hcoviABUSpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM, hcovi2ABUSpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE_HIZ); 

        connect_path = VI.GetConnectPath (hcoviABUSpin); 
        CHECK_EQUAL(VI_TO_ABUS, connect_path);
        connect_mode = VI.GetConnectMode (hcoviABUSpin); 
        CHECK_EQUAL(VI_MODE_VM, connect_mode);

        connect_path = VI.GetConnectPath (hcovi2ABUSpin); 
        CHECK_EQUAL(VI_TO_ABUS, connect_path);
        connect_mode = VI.GetConnectMode (hcovi2ABUSpin); 
        CHECK_EQUAL(VI_MODE_REMOTE_HIZ, connect_mode);

                TIME.Wait( 25 msec );

                // Do a measure:
                //
                VI.StartMeasure (hcoviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50 uA, 1, 5.04 usec);        
        VI.ReadMeasureAverage (hcoviABUSpin, res, -20 uA);
        CHECK_CLOSE (-20 uA, res, 20 uA * ACC3);
                IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(-20 uA), res);

        VI.Gate            (PinML(hcovi2ABUSpin)+hcoviABUSpin, VI_GATE_OFF_LOZ);
            SYS.Disconnect (hcoviABUSpin, hcovi2ABUSpin); 

        connect_path = VI.GetConnectPath (hcoviABUSpin); 
        CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
        connect_path = VI.GetConnectPath (hcovi2ABUSpin); 
        CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);

                TIME.Wait( 25 msec );

                // Measure disconnected:
                //
                VI.StartMeasure (hcoviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50 uA, 1, 5.04 usec);        
        VI.ReadMeasureAverage (hcoviABUSpin, res, 0 mA);
        CHECK_CLOSE (0 mA, res, 0.2 mA);
                IO.Print (IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(0 mA), res);
#endif
                
    }
    RunTime.SetActiveSites (saved_sites);    

        CBIT.Open( cbitpins );

        EV_BreakPoint( "Testing ABUS connection...\n");

}
#endif

#ifdef  SequenceTesting
TEST(FVMVSequence) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    printf ("\nFVMV sequence test...\n");

    int                 idx;
    PinML               lowpins("lowhcovipins");
    FloatM1D    measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV           ( lowpins, 0 V );
    VI.SetBandwidthV    (lowpins, VI_COMP_MIN_OVERSHOOT, 0);
    VI.SetMeasureIRange ( lowpins, 5 mA );
    VI.SetMeasureVRange ( lowpins, 8 V );
    VI.SetMeasureDelay  ( lowpins, 5.04 usec );
    VI.SetMeasureSamples( lowpins, 1);
    VI.SetClampsI       ( lowpins, 5 mA );
    VI.Disconnect       ( lowpins );  
    VI.Gate             ( lowpins, VI_GATE_ON );

        VI.ClearMeasurements (lowpins); 
    Sites saved_sites = ActiveSites; 
    SEQ.BeginRecording ("Ramp");
        double fv;
        for (fv = -1.75 V; fv <= 7.75 V; fv += 0.25 V)
        {
            for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
            {
                for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
                {
                    RunTime.SetActiveSites (*siter);
                    VI.ForceV (lowpins[piter], fv);
                    TIME.Wait(3 msec);
                    VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
                    // Wait for the ADC:
                    TIME.Wait(5.04 usec);
                }
            }
        }
    SEQ.EndRecording();
    RunTime.SetActiveSites (saved_sites);  
    
        // Check the cache before the execution:
        //
    FloatM1D force = VI.GetForceV (lowpins);
    CHECK_EQUAL(0 V, force);

    // Execute the sequence:
        //
    SEQ.Start("Ramp");
    SEQ.Wait();
      
        // Check if the cache has been updated with the last value of the ramp:
        //
    force = VI.GetForceV (lowpins);
    CHECK_CLOSE( 7.750 V, force, 0.005 );

        // Read and test the measurements:    
        //
    for (fv = -1.75 V; fv <= 7.75 V; fv += 0.25 V)
    {
        VI.ReadMeasureAverage (lowpins, measres, fv);
                CHECK_CLOSE (fv, measres, fabs( fv * ACC2 ) + 0.05 );
                IO.Print (IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(fv), measres);
    }    

        // Clean up:
        //
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

        EV_BreakPoint( "FVMV sequence test...\n");

}
#endif

#ifdef  DCTestTesting
TEST( FVMVDCtest ) 
{
        printf ( "\nFVMV DC test...\n" );

    PinML       dcPins( "pin1+pin3" );
    int         num_pins = dcPins.GetNumPins();
    
    // Setup an initial condition
    VI.SetBandwidthV (dcPins, VI_COMP_MIN_OVERSHOOT, 0);
    VI.ConnectDZ (dcPins, VI_MODE_REMOTE);
    VI.SetMeasureIRange ( dcPins, 5 mA );
    VI.ForceV ( dcPins, 0 V );
    VI.Connect (dcPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate ( dcPins, VI_GATE_ON );

        DCTEST.Setup ( dcPins, VI_FORCE_V, 4 V, 6 V, VI_MEASURE_V, 6 V, 5 mA, -5 mA, 4 V * (1 + ACC2), 4 V * (1 - ACC2) );

        // Test parallel: 
        //
        FloatM1D measurements;
    DCTEST.Measure ( dcPins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 0 sec, UTL_VOID, 1, measurements, 5 V );                  
        
        IO.Print ( IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS( 4 V ), measurements );
    CHECK( measurements > DCTEST.GetLowLimits( dcPins ) && measurements < DCTEST.GetHighLimits( dcPins ) );

        // Test serial: 
        //
    DCTEST.Measure ( dcPins, MEASURE_SERIAL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 0 sec, UTL_VOID, 1, measurements, 5 V );                  
        
        IO.Print ( IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS( 4 V ), measurements );
    CHECK( measurements > DCTEST.GetLowLimits( dcPins ) && measurements < DCTEST.GetHighLimits( dcPins ) );

    VI.ConnectDZ (dcPins, VI_MODE_REMOTE);

    VI.Gate ( dcPins, VI_GATE_OFF_LOZ );

    VI.Disconnect ( dcPins );

    // Test the info structure parameters:
        //
    DCTESTInfoStruct info = DCTEST.GetInfo ( dcPins );
    CHECK_EQUAL( VI_RESOURCE_LOCAL,     info.ResourceTypes );
    CHECK_EQUAL( VI_FORCE_V,            info.ForceTypes );
    CHECK_EQUAL( VI_MEASURE_V,          info.MeasureTypes );
    CHECK_EQUAL( VI_NO_BREAK,           info.Sequence );
    CHECK_CLOSE(  4 V,   info.ForceValues,    1 uV );
    CHECK_CLOSE(  6 V,   info.ForceRanges,    1 uV );
    CHECK_CLOSE(  6 V,   info.MeasureRanges,  1 uV );
    CHECK_CLOSE( -5 mA,  info.ClampMinValues, 1 uA );
    CHECK_CLOSE(  5 mA,  info.ClampMaxValues, 1 uA );
    CHECK_CLOSE(  0 sec, info.SettlingDelay,  1 usec );
    CHECK      ( info.MeasureDelays >= 0 );

        cout << "\n    #### DCTest : " << endl;
        cout << "\tResource Types : " << info.ResourceTypes  << endl;
        cout << "\tForce Types    : " << info.ForceTypes     << endl;
        cout << "\tMeasure Types  : " << info.MeasureTypes   << endl;
        cout << "\tSequence       : " << info.Sequence       << endl;
        cout << "\tForce Values   : " << info.ForceValues    << endl;
        cout << "\tForce Ranges   : " << info.ForceRanges    << endl;
        cout << "\tMeasure Ranges : " << info.MeasureRanges  << endl;
        cout << "\tMin Clamp      : " << info.ClampMinValues << endl;
        cout << "\tMax Clamp      : " << info.ClampMaxValues << endl;
        cout << "\tSettling Delay : " << info.SettlingDelay  << endl;
        cout << "\tMeasure Delays : " << info.MeasureDelays  << endl;

        EV_BreakPoint( "FVMV DC test...\n" );

}
#endif

TEST(ChickletOff)
{
    Chicklet*  pchick;  
    PinML hcovipins("allhcovipins");
    utl_IPinMLIter piter;
    piter = UTL_GetInternalPinML(hcovipins).Begin();
    pchick = new Chicklet((*piter).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, ON);  //This should turn off LED...
    delete pchick;

        printf( "\n" );
}

