/*****************************************************************
**                                                              **
**        LTX-Credence 2016                                     **
**        HUT for the HVVI driver                               **
**        This HUT used for both PHX and Xseries testers        **
**                                                              **
*****************************************************************/

#include <RunTimeData.hxx>
#include "Chicklet.h"
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

//////////////////////////////////////////////
//                                          //
//    CONTROL MACROS FOR TESTING OPTIONS    //
//                                          //
//////////////////////////////////////////////

#define         DebugMode
//#define         WORKING_ON_GDT
#ifdef  WORKING_ON_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint( str )
#endif

#define         ExtendedMode

#define         FVMVTesting
#define         FVMVDiffTesting
#define         FVMVITesting
#define         FIMVITesting

#define         LocalTesting
#define         DelaySampleTesting
#define         TriggerTesting
#define         TimeoutTesting
#define         SerialTesting

#define         SequenceTesting
#define         DCTestTesting
#define         SwitchModeTesting
#define         ABUSTesting
#define         RippleTesting
//#define       RippleTestingViaABUS        // temporarily commented
#define         RippleTestingViaDUT
//#define       VMTesting                   // does not have a path to make this possible
#define         TransientDetectTesting
#define         SmartMatrixTesting
//#define         WaitForChargeTesting      // This test executed manualy using scope and ViHvviWaitForCharge.una

/*************************************************************************************
** In case if HUT is running on PHX system                                          **
**                                                                                  **
** This HUT uses the Osprey SA_SQA Load Board (974-1574-00) for DMDx tester.        **
** The Load Board has the following loads for HVVIx:                                **
**                                                                                  **
** 1_A, 2_A, 3_A, 4_A, 6_A, 8_A - 20 kOhm 0.5 W (5_A, 7_A - NC)                     **
** 1_B, 2_B, 3_B, 4_B, 6_B, 8_B -  2 kOhm 0.5 W (5_B, 7_B - NC)                     **
** 1_C ... 8_C                  - 100 Ohm 4 W                                       **
** 1_D ... 8_D                  - 2.5 Ohm 60 W                                      **
** 1_Alt_A ... 8_Alt_A          - 400 Ohm 4 W                                       **
** 1_Alt_B ... 8_Alt_B          - connect to QTMPx                                  **
*************************************************************************************/

/*************************************************************************************
** In case if HUT is running on Xseries system                                      **
**                                                                                  **
** This HUT uses the UILB with the corresponding chicklet. The chicklet is          **
** applicable to OVI, HVVI, VI16, VI16B, and HVVI. It has the following load:       **
**                                                                                  **
** 1S-3.9k-1F-3.9k-9S-3.9k-9F-470-Ground                                            **
**                                                                                  **
** 1S and 1F are the sense and force terminals for channel 1.                       **
** 9S and 9F are the sense and force terminals for channel 9.                       **
**                                                                                  **
** There are 8 such loads on the chicklet for the corresponding pairs of            **
** channels 1-9, 2-10, 3-11, ... 8-16                                               **
**                                                                                  **
** The resistors' power rating is 1/16W. This means we can get up to 15.6V @ 4mA    **
** on the 3.9k and 5.4V @ 11.5mA on the 470.                                        **
**                                                                                  **
** This means up to 33.08V @ 4mA on the low channels and 5.4V @ 11.5mA on the high  **
** channels.                                                                        **
**                                                                                  **
** Note that the ground sense of the VI16 board is connected to a 211mV             **
** potential on the chicklet, which affects the output current in FV mode           **
**                                                                                  **
** Note that the resistors seem to be 5% and the test accuracy should be worse      **
** than that for everything that depends on it - MI in FV mode, MV with clamps      **
** on in FV mode, etc.                                                              **
*************************************************************************************/

// *? not used in both systems (from Xseries)
// Load for pins 1..8:
const double LowPinsRload  = 2*3900 + 470;

// Load for pins 9..16:
const double HighPinsRload = 470;
// ?*

// Increase the resolution of measurement near zero to avoid HUT failures
// when setting CHECK_CLOSE_GUARDBAND to 0.85
// The previous resolution was 0.5 and after applying guard band of 0.85, the limits were +/- 0.425
// The highest measurement near zero was +/- 0.48
// Use the new resolution of 0.8 and the limits are +/- 0.68. 
const double RESOLUTION_NEAR_ZERO = 0.8;

struct test_values
{
        double  force;
        double  forceRange;
        double  highClamp;
        double  lowClamp;
        double  measVRange;
        double  measIRange;
        double  measVExp;
        double  measVAccuracy;
        double  measIExp;
        double  measIAccuracy;
        double  bandwidth;
        bool    ammeter;
};

UTL::UTL_TIME UTL::TIME;

// Various accuracies in percent:
const double ACC1 = 0.10;
const double ACC2 = 0.15;
const double ACC3 = 0.25;
const double ACC4 = 0.50;
const double ACC5 = 0.80;

test_values FVMVTestValues[] =
{//          F     FR     HC      LC     VR     IR   VExp   VAcc  IExp  IAcc     BW    AmmC
        {  1.9,   2.5,  5e-3,  -5e-3,   5.0,  5e-6,   1.9,  ACC1,    0,    0,   6e3,  false },
        { -1.9,   2.5,  5e-3,  -5e-3,   5.0,  5e-5,  -1.9,  ACC1,    0,    0,   7e3,  false },
        {  3.9,   5.0,  5e-3,  -5e-3,   5.0,  5e-4,   3.9,  ACC1,    0,    0,   8e3,  false },
        { -0.9,   5.0,  5e-3,  -5e-3,   5.0,  5e-3,  -0.9,  ACC1,    0,    0,   9e3,  false },
        {  7.9,  10.0,  5e-2,  -5e-2,  10.0,  5e-2,   7.9,  ACC1,    0,    0,  10e3,  false },
        { -1.9,   5.0,  5e-2,  -5e-2,  10.0,  5e-2,  -1.9,  ACC1,    0,    0,  20e3,  false },
        {  7.9,  10.0,  5e-2,  -5e-2,  10.0,  5e-2,   7.9,  ACC1,    0,    0,  30e3,  false },

        { 12.0,  25.0,  5e-3,  -5e-3,  25.0,  5e-6,  12.0,  ACC1,    0,    0,   6e3,  true },
        {-12.0,  25.0,  5e-3,  -5e-3,  25.0,  5e-5, -12.0,  ACC1,    0,    0,   7e3,  true },
        { -3.0,  25.0,  5e-3,  -5e-3,  25.0,  5e-5,  -3.0,  ACC1,    0,    0,   7e3,  true },
        {  3.9,   5.0,  5e-3,  -5e-3,   5.0,  5e-4,   3.9,  ACC1,    0,    0,   8e3,  true },
        { -0.9,   5.0,  5e-3,  -5e-3,   5.0,  5e-3,  -0.9,  ACC1,    0,    0,   9e3,  true },
        {  9.5,  10.0,  5e-2,  -5e-2,  10.0,  5e-2,   9.5,  ACC1,    0,    0,  10e3,  true },
        { -1.9,   5.0,  5e-2,  -5e-2,  10.0,  5e-2,  -1.9,  ACC1,    0,    0,  20e3,  true },
        {  7.9,  10.0,  5e-2,  -5e-2,  10.0,  5e-2,   7.9,  ACC1,    0,    0,  30e3,  true }
};
const int numFVMVTestValues =  sizeof( FVMVTestValues ) / sizeof( FVMVTestValues[ 0 ] );

struct diff_test_values
{
        double  force;
        double  forceRange;
        double  refForce;
        double  highClamp;
        double  lowClamp;
        double  measVRange;
        double  measIRange;
        double  measExp;
        double  measAccuracy;
        double  bandwidth;
        bool    ammeter;
};

diff_test_values FVMVDiffTestValues[] =
{//          F     FR   Fref     HC      LC     VR     IR   VExp   VAcc     BW    AmmC
        {  0.9,   5.0,  -1.0,  0.05,  -0.05,   5.0,  5e-2,   1.9,  ACC1,   6e3,  false },
        {  3.9,   5.0,  -1.0,  0.05,  -0.05,   5.0,  5e-2,   4.9,  ACC1,   7e3,  false },
        {  6.9,  25.0,  -8.0,  0.05,  -0.05,  25.0,  5e-2,  14.9,  ACC1,   8e3,  true  },
        { 17.9,  25.0,  -5.1,  0.05,  -0.05,  25.0,  5e-2,  23.0,  ACC1,   9e3,  true  },
        {  7.5,  25.0,  -0.7,  0.05,  -0.05,  25.0,  5e-2,   8.2,  ACC1,   9e3,  true  },
        { -0.9,   2.5,   1.0,  0.05,  -0.05,   2.5,  5e-2,  -1.9,  ACC1,  10e3,  false },
        { -1.9,   5.0,   1.0,  0.05,  -0.05,   5.0,  5e-2,  -2.9,  ACC1,  20e3,  false },
        { -0.9,  10.0,   1.0,  0.05,  -0.05,  10.0,  5e-2,  -1.9,  ACC1,  30e3,  true  },
        { -1.9,  10.0,   1.0,  0.05,  -0.05,  10.0,  5e-2,  -2.9,  ACC1,  40e3,  true  }
};
const int numFVMVDiffTestValues = sizeof( FVMVDiffTestValues ) / sizeof( FVMVDiffTestValues[ 0 ] );

test_values FVMVILowPinsValues_DMDx[] =
{//             F     FR       HC        LC     VR     IR      VExp   VAcc       IExp   IAcc     BW    AmmC
        {   0.025,   5.0,    5e-3,    -5e-3,   5.0,  5e-3,    0.025,  ACC4,   6.25e-4,  ACC4,   6e3,  false },
        {   1.0,     5.0,    5e-3,    -5e-3,   5.0,  5e-3,    1.0,    ACC2,    2.5e-3,  ACC3,   7e3,  false },
        {   4.0,     5.0,    5e-2,    -5e-2,   5.0,  5e-2,    4.0,    ACC2,   10.0e-3,  ACC3,   8e3,  false },
        {   7.0,    10.0,    5e-2,    -5e-2,  10.0,  5e-2,    7.0,    ACC2,   17.5e-3,  ACC3,   9e3,  false },
        {  10.0,    10.0,    5e-2,    -5e-2,  10.0,  5e-2,   10.0,    ACC2,   25.0e-3,  ACC3,  10e3,  false },
        {  16.0,    25.0,    5e-2,    -5e-2,  25.0,  5e-2,   16.0,    ACC2,   40.0e-3,  ACC3,  20e3,  false },

        {  -6.0,    10.0,    5e-2,    -5e-2,  10.0,  5e-2,   -6.0,    ACC2,  -15.0e-3,  ACC3,   6e3,  true },
        {  -0.5,     5.0,    5e-3,    -5e-3,   5.0,  5e-3,   -0.5,    ACC3,  -1.25e-3,  ACC4,   7e3,  true },
        { -12.0,    25.0,    5e-2,    -5e-2,  25.0,  5e-2,  -12.0,    ACC2,  -30.0e-3,  ACC3,   8e3,  true },
        {   4.0,     5.0,    5e-2,    -5e-2,   5.0,  5e-2,    4.0,    ACC2,   10.0e-3,  ACC3,   9e3,  true },
        {  -1.0,     5.0,    5e-3,    -5e-3,   5.0,  5e-3,   -1.0,    ACC2,   -2.5e-3,  ACC3,  10e3,  true },

// Clamps I:
        {  1.0331,   5.0,    4e-6,    -4e-6,   5.0,  5e-6,   0.0000,  ACC2,   5.00e-6,  ACC3,   6e3,  false },
        {  1.3310,   5.0,    4e-5,    -4e-5,   5.0,  5e-5,   0.0000,  ACC2,   5.00e-5,  ACC2,   7e3,  false },
        {  4.3100,  10.0,    5e-6,    -5e-6,   5.0,  5e-4,   0.0000,  ACC2,   5.00e-4,  ACC2,   8e3,  false },
        {  6.6200,  10.0,    8e-6,    -8e-6,  10.0,  5e-3,   0.0000,  ACC2,   3.45e-3,  ACC2,   9e3,  false },
        {  7.2400,  10.0,  1.0e-4,  -1.0e-4,  10.0,  5e-3,   0.0000,  ACC2,   3.45e-3,  ACC2,  10e3,  false },
        { -1.0331,   5.0,    4e-6,    -4e-6,   5.0,  5e-6,  -0.0000,  ACC4,  -5.00e-6,  ACC4,  20e3,  false },
        { -0.3310,   5.0,    4e-5,    -4e-5,   5.0,  5e-5,  -0.0000,  ACC4,  -5.00e-5,  ACC4,  30e3,  false },
        { -1.7100,  10.0,    4e-5,    -4e-5,   5.0,  5e-4,  -0.0000,  ACC4,  -5.00e-4,  ACC4,  40e3,  false },
        { -0.6200,  10.0,    8e-5,    -8e-5,  10.0,  5e-3,  -0.0000,  ACC4,  -5.00e-4,  ACC4,  50e3,  false },
        { -1.2400,  10.0,  1.0e-4,  -1.0e-4,  10.0,  5e-3,  -0.0000,  ACC4,  -9.50e-4,  ACC4,  60e3,  false },

        {  1.0331,   5.0,    4e-6,    -4e-6,   5.0,  5e-6,   0.0000,  ACC4,   5.00e-6,  ACC4,   6e3,  true },
        {  1.3310,   5.0,    4e-5,    -4e-5,   5.0,  5e-5,   0.0000,  ACC4,   5.00e-5,  ACC4,   7e3,  true },
        {  4.3100,  10.0,    5e-6,    -5e-6,   5.0,  5e-4,   0.0000,  ACC4,   5.00e-4,  ACC4,   8e3,  true },
        {  7.6200,  10.0,    8e-5,    -8e-5,  10.0,  5e-3,   0.0000,  ACC4,   3.45e-3,  ACC4,   9e3,  true },
        {  7.2400,  10.0,  1.0e-5,  -1.0e-5,  10.0,  5e-3,   0.0000,  ACC4,   3.45e-3,  ACC4,  10e3,  true },
        { -1.0331,   5.0,    4e-6,    -4e-6,   5.0,  5e-6,  -0.0000,  ACC4,  -5.00e-6,  ACC4,  20e3,  true },
        { -1.3310,   5.0,    1e-6,    -1e-6,   5.0,  5e-5,  -0.0000,  ACC4,  -5.00e-5,  ACC4,  30e3,  true },
        { -1.7100,  10.0,    4e-4,    -4e-6,   5.0,  5e-4,  -0.0000,  ACC4,  -5.00e-4,  ACC4,  40e3,  true },
        { -0.6200,  10.0,    8e-5,    -8e-5,  10.0,  5e-3,  -0.0000,  ACC4,  -5.00e-4,  ACC4,  50e3,  true },
        { -1.2400,  10.0,  1.0e-4,  -1.0e-4,  10.0,  5e-3,  -0.0000,  ACC4,  -9.50e-4,  ACC4,  60e3,  true }
};
const int numFVMVILowPinsValues_DMDx = sizeof( FVMVILowPinsValues_DMDx ) / sizeof( FVMVILowPinsValues_DMDx[ 0 ] );

test_values FVMVILowPinsValues_XS[] =
{//             F     FR       HC        LC     VR     IR      VExp   VAcc       IExp   IAcc     BW    AmmC
        {  0.0331,   5.0,    5e-4,    -5e-2,   5.0,  5e-4,   0.0331,  ACC4,   8.00e-5,  ACC4,   6e3,  false },
        {  0.3310,   5.0,    5e-4,    -5e-2,   5.0,  5e-4,   0.3310,  ACC3,   3.00e-4,  ACC4,   7e3,  false },
        {  0.2500,   5.0,    5e-4,    -5e-2,   5.0,  5e-3,   0.2500,  ACC2,   2.50e-4,  ACC4,   8e3,  false },
        {  2.5000,   5.0,    5e-2,    -5e-2,   5.0,  5e-3,   2.5000,  ACC2,   1.85e-3,  ACC4,   9e3,  false },
        {  3.3000,  10.0,    5e-2,    -5e-2,  10.0,  5e-3,   3.3000,  ACC2,   2.35e-3,  ACC4,  10e3,  false },
        {  4.7500,  10.0,    5e-2,    -5e-2,  10.0,  5e-2,   4.7500,  ACC2,   3.25e-3,  ACC4,  20e3,  false },

        {  1.0250,   5.0,    5e-2,    -5e-2,   5.0,  5e-3,   1.0250,  ACC4,   8.40e-4,  ACC4,   6e3,  true },
        {  0.2500,   5.0,    5e-2,    -5e-2,   5.0,  5e-3,   0.2500,  ACC2,   2.50e-4,  ACC4,   7e3,  true },
        {  2.5000,   5.0,    5e-2,    -5e-2,   5.0,  5e-3,   2.5000,  ACC2,   1.85e-3,  ACC4,   8e3,  true },
        {  3.3000,  10.0,    5e-2,    -5e-2,  10.0,  5e-3,   3.3000,  ACC2,   2.35e-3,  ACC4,   9e3,  true },
        {  4.7500,  10.0,    5e-2,    -5e-2,  10.0,  5e-2,   4.7500,  ACC2,   3.25e-3,  ACC4,  10e3,  true },

// Clamps I:
        {  1.0331,   5.0,    4e-6,    -4e-6,   5.0,  5e-6,   0.0000,  ACC2,   5.00e-6,  ACC3,   6e3,  false },
        {  1.3310,   5.0,    4e-5,    -4e-5,   5.0,  5e-5,   0.0000,  ACC2,   5.00e-5,  ACC2,   7e3,  false },
        {  4.3100,  10.0,    5e-6,    -5e-6,   5.0,  5e-4,   0.0000,  ACC2,   5.00e-4,  ACC2,   8e3,  false },
        {  6.6200,  10.0,    8e-6,    -8e-6,  10.0,  5e-3,   0.0000,  ACC2,   3.45e-3,  ACC2,   9e3,  false },
        {  7.2400,  10.0,  1.0e-4,  -1.0e-4,  10.0,  5e-3,   0.0000,  ACC2,   3.45e-3,  ACC2,  10e3,  false },
        { -1.0331,   5.0,    4e-6,    -4e-6,   5.0,  5e-6,  -0.0000,  ACC4,  -5.00e-6,  ACC4,  20e3,  false },
        { -0.3310,   5.0,    4e-5,    -4e-5,   5.0,  5e-5,  -0.0000,  ACC4,  -5.00e-5,  ACC4,  30e3,  false },
        { -1.7100,  10.0,    4e-5,    -4e-5,   5.0,  5e-4,  -0.0000,  ACC4,  -5.00e-4,  ACC4,  40e3,  false },
        { -0.6200,  10.0,    8e-5,    -8e-5,  10.0,  5e-3,  -0.0000,  ACC4,  -5.00e-4,  ACC4,  50e3,  false },
        { -1.2400,  10.0,  1.0e-4,  -1.0e-4,  10.0,  5e-3,  -0.0000,  ACC4,  -9.50e-4,  ACC4,  60e3,  false },

        {  1.0331,   5.0,    4e-6,    -4e-6,   5.0,  5e-6,   0.0000,  ACC4,   5.00e-6,  ACC4,   6e3,  true },
        {  1.3310,   5.0,    4e-5,    -4e-5,   5.0,  5e-5,   0.0000,  ACC4,   5.00e-5,  ACC4,   7e3,  true },
        {  4.3100,  10.0,    5e-6,    -5e-6,   5.0,  5e-4,   0.0000,  ACC4,   5.00e-4,  ACC4,   8e3,  true },
        {  7.6200,  10.0,    8e-5,    -8e-5,  10.0,  5e-3,   0.0000,  ACC4,   3.45e-3,  ACC4,   9e3,  true },
        {  7.2400,  10.0,  1.0e-5,  -1.0e-5,  10.0,  5e-3,   0.0000,  ACC4,   3.45e-3,  ACC4,  10e3,  true },
        { -1.0331,   5.0,    4e-6,    -4e-6,   5.0,  5e-6,  -0.0000,  ACC4,  -5.00e-6,  ACC4,  20e3,  true },
        { -1.3310,   5.0,    1e-6,    -1e-6,   5.0,  5e-5,  -0.0000,  ACC4,  -5.00e-5,  ACC4,  30e3,  true },
        { -1.7100,  10.0,    4e-4,    -4e-6,   5.0,  5e-4,  -0.0000,  ACC4,  -5.00e-4,  ACC4,  40e3,  true },
        { -0.6200,  10.0,    8e-5,    -8e-5,  10.0,  5e-3,  -0.0000,  ACC4,  -5.00e-4,  ACC4,  50e3,  true },
        { -1.2400,  10.0,  1.0e-4,  -1.0e-4,  10.0,  5e-3,  -0.0000,  ACC4,  -9.50e-4,  ACC4,  60e3,  true }
};
const int numFVMVILowPinsValues_XS = sizeof( FVMVILowPinsValues_XS ) / sizeof( FVMVILowPinsValues_XS[ 0 ] );

test_values FVMVIHighPinsValues_DMDx[] =
{//            F     FR     HC        LC     VR     IR     VExp   VAcc      IExp   IAcc    BW    AmmC
        {   7.00,   8.0,  0.05,    -0.05,     8,  0.10,   7.000,  ACC2,   0.0175,  ACC2,  6e3,  false },
        {   7.00,   8.0,  0.05,    -0.05,     8,  0.10,   7.000,  ACC2,   0.0175,  ACC2,  6e3,  true },

// Clamps I:
        {   9.00,  10.0,  0.0175,  -0.0175,  10,  0.10,   7.000,  ACC2,   0.0175,  ACC2,  6e3,  false },
        { -10.00,  10.0,  0.0175,  -0.0175,  10,  0.10,  -7.000,  ACC2,  -0.0175,  ACC2,  6e3,  false },
        {   9.00,  10.0,  0.0175,  -0.0175,  10,  0.10,   7.000,  ACC2,   0.0175,  ACC2,  6e3,  true },
        { -10.00,  10.0,  0.0175,  -0.0175,  10,  0.10,  -7.000,  ACC2,  -0.0175,  ACC2,  6e3,  true }
};
const int numFVMVIHighPinsValues_DMDx = sizeof( FVMVIHighPinsValues_DMDx ) / sizeof( FVMVIHighPinsValues_DMDx[ 0 ] );

test_values FVMVIHighPinsValues_XS[] =
{//            F  FR     HC        LC    VR     IR      VExp   VAcc      IExp   IAcc    BW    AmmC
        { 5.4000,  8,  0.05,    -0.05,    8,  0.10,   5.4000,  ACC2,   0.0036,  ACC5,  6e3,  false },
        { 5.4000,  8,  0.05,    -0.05,    8,  0.10,   5.4000,  ACC2,   0.0036,  ACC5,  6e3,  true },

// Clamps I:
        { 6.4000,  8,  0.0115,  -0.0115,  8,  0.10,   5.4000,  ACC2,   0.0115,  ACC2,  6e3,  false },
        {-1.4000,  8,  0.0115,  -0.0115,  8,  0.10,  -5.4000,  ACC2,  -0.0115,  ACC2,  6e3,  false },
        { 6.4000,  8,  0.0115,  -0.0115,  8,  0.10,   5.4000,  ACC2,   0.0115,  ACC2,  6e3,  true },
        {-1.4000,  8,  0.0115,  -0.0115,  8,  0.10,  -5.4000,  ACC2,  -0.0115,  ACC2,  6e3,  true }
};
const int numFVMVIHighPinsValues_XS = sizeof( FVMVIHighPinsValues_XS ) / sizeof( FVMVIHighPinsValues_XS[ 0 ] );

test_values FIMVILowPinsValues_DMDx[] =
{//            F     FR   HC      LC     VR     IR       VExp   VAcc    IExp     IAcc    BW    AmmC
        {   1e-2,  5e-2,   5,   -2.0,   5.0,  5e-2,    4.0000,  ACC2,   1e-2,    ACC2,  6e3,  false },
        {   2e-2,  5e-2,  10,   -2.0,  10.0,  5e-2,    8.0000,  ACC2,   2e-2,    ACC2,  6e3,  false },
        {   3e-2,  5e-2,  25,   -2.0,  25.0,  5e-2,   12.0000,  ACC2,   3e-2,    ACC2,  6e3,  false },
        {   4e-2,  5e-2,  25,   -2.0,  25.0,  5e-2,   16.0000,  ACC2,   4e-2,    ACC2,  6e3,  false },
        {  -3e-2,  5e-2,   2,  -25.0,  25.0,  5e-2,  -12.0000,  ACC2,  -3e-2,    ACC2,  6e3,  false },

        {   1e-2,  5e-2,   5,   -2.0,   5.0,  5e-2,    4.0000,  ACC2,   1e-2,    ACC2,  6e3,  true },
        {   2e-2,  5e-2,  10,   -2.0,  10.0,  5e-2,    8.0000,  ACC2,   2e-2,    ACC2,  6e3,  true },
        {   3e-2,  5e-2,  25,   -2.0,  25.0,  5e-2,   12.0000,  ACC2,   3e-2,    ACC2,  6e3,  true },
        {   4e-2,  5e-2,  25,   -2.0,  25.0,  5e-2,   16.0000,  ACC2,   4e-2,    ACC2,  6e3,  true },
        {  -3e-2,  5e-2,   2,  -25.0,  25.0,  5e-2,  -12.0000,  ACC2,  -3e-2,    ACC2,  6e3,  true },

// Clamps V - very inaccurate at the 2V range:
        {   1e-2,  5e-2,   1,   -2.0,   5.0,  5e-2,    0.0000,  ACC2,   5e-3,    ACC3,  6e3,  false },
        {   2e-2,  5e-2,   4,   -2.0,  10.0,  5e-2,    0.0000,  ACC2,   1e-2,    ACC2,  6e3,  false },
        {   3e-2,  5e-2,   6,   -2.0,  25.0,  5e-2,    0.0000,  ACC2,   1.5e-2,  ACC2,  6e3,  false },
        {   4e-2,  5e-2,   8,   -2.0,  25.0,  5e-2,    0.0000,  ACC2,   2e-2,    ACC2,  6e3,  false },
        {  -3e-2,  5e-2,   2,   -6.0,  25.0,  5e-2,    0.0000,  ACC2,  -1.5e-2,  ACC2,  6e3,  false },

        {   1e-2,  5e-2,   1,   -2.0,   5.0,  5e-2,    0.0000,  ACC2,   5e-3,    ACC3,  6e3,  true },
        {   2e-2,  5e-2,   4,   -2.0,  10.0,  5e-2,    0.0000,  ACC2,   1e-2,    ACC2,  6e3,  true },
        {   3e-2,  5e-2,   6,   -2.0,  25.0,  5e-2,    0.0000,  ACC2,   1.5e-2,  ACC2,  6e3,  true },
        {   4e-2,  5e-2,   8,   -2.0,  25.0,  5e-2,    0.0000,  ACC2,   2e-2,    ACC2,  6e3,  true },
        {  -3e-2,  5e-2,   2,   -6.0,  25.0,  5e-2,    0.0000,  ACC2,  -1.5e-2,  ACC2,  6e3,  true },
};
const int numFIMVILowPinsValues_DMDx = sizeof( FIMVILowPinsValues_DMDx ) / sizeof( FIMVILowPinsValues_DMDx[ 0 ] );

test_values FIMVILowPinsValues_XS[] =
{//            F     FR   HC          LC        VR     IR      VExp   VAcc    IExp     IAcc    BW    AmmC
        {   1e-3,  5e-3,   5,       -2.0,      5.0,  5e-3,   2.0000,  ACC3,   1e-3,    ACC4,  6e3,  false },
        {   2e-3,  5e-3,   5,       -2.0,      5.0,  5e-3,   4.4000,  ACC3,   2e-3,    ACC3,  6e3,  false },
        {   3e-3,  5e-3,  10,       -2.0,     10.0,  5e-3,   6.9000,  ACC2,   3e-3,    ACC2,  6e3,  false },
        {   4e-3,  5e-3,  25,       -2.0,     25.0,  5e-4,   9.5000,  ACC2,   4e-3,    ACC2,  6e3,  false },

        {   1e-3,  5e-3,   5,       -2.0,      5.0,  5e-3,   2.0000,  ACC3,   1e-3,    ACC4,  6e3,  true },
        {   2e-3,  5e-3,   5,       -2.0,      5.0,  5e-3,   4.4000,  ACC3,   2e-3,    ACC3,  6e3,  true },
        {   3e-3,  5e-3,  10,       -2.0,     10.0,  5e-3,   6.9000,  ACC2,   3e-3,    ACC2,  6e3,  true },
        {   4e-3,  5e-3,  25,       -2.0,     25.0,  5e-4,   9.5000,  ACC2,   4e-3,    ACC2,  6e3,  true },

// Clamps V - very inaccurate at the 2V range:
        {   5e-4,  5e-4,   0.3100,  -0.7000,   5.0,  5e-4,   0.0000,  ACC2,   5e-4,    ACC3,  6e3,  false },
        { 1.2e-3,  5e-3,   0.2500,  -0.7000,  10.0,  5e-3,   0.0000,  ACC2,   1.0e-3,  ACC3,  6e3,  false },
        {   2e-3,  5e-3,   0.0000,  -0.7000,  10.0,  5e-3,   0.0000,  ACC2,   2.0e-3,  ACC3,  6e3,  false },
        {-  5e-4,  5e-4,   0.3100,  -0.7000,   5.0,  5e-4,  -0.0000,  ACC2,  -5e-4,    ACC3,  6e3,  false },
        {-1.1e-3,  5e-3,   0.6200,  -0.0000,  10.0,  5e-3,  -0.0000,  ACC2,  -1.1e-3,  ACC3,  6e3,  false },
        {  -2e-3,  5e-3,   0.0000,  -0.7000,  10.0,  5e-3,  -0.0000,  ACC2,  -2.0e-3,  ACC3,  6e3,  false },

        {   5e-4,  5e-4,   0.3100,  -0.7000,   5.0,  5e-4,   0.0000,  ACC2,   5e-4,    ACC3,  6e3,  true },
        { 1.2e-3,  5e-3,   0.2500,  -0.7000,  10.0,  5e-3,   0.0000,  ACC2,   1.0e-3,  ACC3,  6e3,  true },
        {   2e-3,  5e-3,   0.0000,  -0.7000,  10.0,  5e-3,   0.0000,  ACC2,   2.0e-3,  ACC3,  6e3,  true },
        {  -5e-4,  5e-4,   0.3100,  -0.7000,   5.0,  5e-4,  -0.0000,  ACC2,  -5e-4,    ACC3,  6e3,  true },
        {-1.1e-3,  5e-3,   0.6200,  -0.0000,  10.0,  5e-3,  -0.0000,  ACC2,  -1.1e-3,  ACC3,  6e3,  true },
        {  -2e-3,  5e-3,   0.0000,  -0.7000,  10.0,  5e-3,  -0.0000,  ACC2,  -2.0e-3,  ACC3,  6e3,  true }
};
const int numFIMVILowPinsValues_XS = sizeof( FIMVILowPinsValues_XS ) / sizeof( FIMVILowPinsValues_XS[ 0 ] );

test_values FIMVIHighPinsValues[] =
{//              F     FR  HC        LC       VR     IR      VExp   VAcc      IExp   IAcc    BW   AmmC
        {   0.0115,  0.10,  7,       -2,       8,  0.10,   5.4000,  ACC2,   0.0115,  ACC4,  6e3,  false },
        {   0.0115,  0.10,  7,       -2,       8,  0.10,   5.4000,  ACC2,   0.0115,  ACC4,  6e3,  true },

// Clamps V:
        {   0.014,   0.10,  5.4000,  -1.7000,  8,  0.10,   5.4000,  ACC2,   0.0115,  ACC4,  6e3,  false },
        {  -0.014,   0.10,  5.4000,  -1.7000,  8,  0.10,  -5.4000,  ACC2,  -0.0115,  ACC4,  6e3,  false },

        {   0.014,   0.10,  5.4000,  -1.7000,  8,  0.10,   5.4000,  ACC2,   0.0115,  ACC4,  6e3,  true },
        {  -0.014,   0.10,  5.4000,  -1.7000,  8,  0.10,  -5.4000,  ACC2,  -0.0115,  ACC4,  6e3,  true }
};
const int numFIMVIHighPinsValues = sizeof( FIMVIHighPinsValues ) / sizeof( FIMVIHighPinsValues[ 0 ] );


void ShowSettings ( const PinML &pins )
{
  IO.Print( IO.Stdout, "\n\t #####  HVVI Settings for Pins " );  cout << pins << endl;

  IO.Print( IO.Stdout, "\n\t        Connect Path : %d\n",   (IntM1D)VI.GetConnectPath( pins ) );
  IO.Print( IO.Stdout,   "\t        Connect Mode : %d\n",   (IntM1D)VI.GetConnectMode( pins ) );
  IO.Print( IO.Stdout,   "\t     Connect DZ Mode : %d\n",   (IntM1D)VI.GetConnectDZMode( pins ) );
  IO.Print( IO.Stdout,   "\t          Gate State : %d\n",   (IntM1D)VI.GetGateState( pins ) );
//  IO.Print( IO.Stdout, "\t          Gate Mode  : %d\n",   (IntM1D)VI.GetGateMode( pins ) );

  IO.Print( IO.Stdout,   "\t         Force Type  : %d\n",   (IntM1D)VI.GetForceType( pins ) );
  IO.Print( IO.Stdout,   "\t          Force V    : %.3f\n", VI.GetForceV( pins ) );
  IO.Print( IO.Stdout,   "\t       Force V Range : %.3f\n", VI.GetForceVRange( pins ) );
  IO.Print( IO.Stdout,   "\t          Force I    : %.4g\n", VI.GetForceI( pins ) );
  IO.Print( IO.Stdout,   "\t       Force I Range : %.4g\n", VI.GetForceIRange( pins ) );
  IO.Print( IO.Stdout,   "\t         V Clamp Max : %.3f\n", VI.GetClampVmax( pins ) );
  IO.Print( IO.Stdout,   "\t         V Clamp Min : %.3f\n", VI.GetClampVmin( pins ) );
  IO.Print( IO.Stdout,   "\t         I Clamp Max : %.4g\n", VI.GetClampImax( pins ) );
  IO.Print( IO.Stdout,   "\t         I Clamp Min : %.4g\n", VI.GetClampImin( pins ) );

  IO.Print( IO.Stdout,   "\t        Measure Type : %d\n",   (IntM1D)VI.GetMeasureType( pins ) );
  IO.Print( IO.Stdout,   "\t        Measure Mode : %d\n",   (IntM1D)VI.GetMeasureMode( pins ) );
  printf  (              "\t      Measure Method : %d\n", (int)VI.GetMeasureMethod() );
  IO.Print( IO.Stdout,   "\t     Measure V Range : %.3f\n", VI.GetMeasureVRange( pins ) );
  IO.Print( IO.Stdout,   "\t     Measure I Range : %.4g\n", VI.GetMeasureIRange( pins ) );
  IO.Print( IO.Stdout,   "\t     Measure Samples : %d\n",   (IntM1D)VI.GetMeasureSamples( pins ) );
  IO.Print( IO.Stdout,   "\t     Measure Delay   : %.4g\n", VI.GetMeasureDelay( pins ) );

  IO.Print( IO.Stdout,   "\t         Bandwidth   : %.3f\n", VI.GetBandwidth( pins ) );
  IO.Print( IO.Stdout,   "\t      Ammeter Comp   : %d\n\n", VI.GetAmmeterCompensationState( pins ) );

}

#include "manager/TesterBusIf.h"
namespace {

  enum SystemTypes {UNKNOWN_SYS = 0, PHX_SYS, XSERIES_SYS};

  SystemTypes getSystemType () {

    SystemTypes systemType = UNKNOWN_SYS;
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    if (testerType.empty())                     // No tester type found (when no user_config)
      return systemType;

    if (!testerType.compare("PHX")) {           // PHX tester
      systemType = PHX_SYS;
    } else if (!testerType.compare("Xseries")) { // Xseries tester
      systemType = XSERIES_SYS;
    }
    return systemType;
  }

  bool SetupEntryObject(const char *Name) {
    BaseSymbol *symb = TR_FindSymbol(Name);
    bool ret = false;
    if (symb != NULL) {
      switch(symb -> GetType()) {
      case EV_PAT_SETUP: {
        EVO_PatSetup *setup = (EVO_PatSetup *)symb;
        boolean stat = symb -> Execute();
        int cid = ev_RunTime.GetLastSpecCxt ();
        setup -> LoadTiming();
        ev_RunTime.RegisterPatSetup(setup);
        ret = true;
        break;
      }
      case EV_THREAD:
        break;
      case EV_SPEC:
        break;
      case EV_MASK:
        ((EVO_Mask *)symb) -> Setup();
        ret = true;
        break;
      case EV_LEVELS:
        symb -> Execute();
        ret = true;
        break;
      case EV_FLOWNODE:
        ev_RunTime.RegisterFlowNode((EVO_FlowNode *)symb);
        ((EVO_FlowNode *)symb) -> ExecSpec();
        ret = true;
        break;
      case EV_SYNC_REFERENCE:
        ret = ((EVO_SyncReference *) symb) -> Execute();
        break;
      }
    }
    return ret;
  }
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100) +  // Osprey
                                             UT_LoadBoard(974,  296, 0, 100) +  // UILB
                                             UT_LoadBoard(974, 1164, 0, 100))); // UILB2
}

TEST(ChickletOn)
{
  if (getSystemType() == XSERIES_SYS) {
// Initialize chicklets
    Chicklet*  pchick;
    for (int crate = 0; crate < 4; crate++) {
      for (int crate_slot = 1; crate_slot <= 21; crate_slot++) {
        pchick = new Chicklet(crate * 32 + crate_slot);
        pchick->WritePort (0xFF);
        delete pchick;
      }
    }

// Set up test chicklet
    PinML hvvipins("allhvvipins");
    utl_IPinMLIter piter;
    piter = UTL_GetInternalPinML(hvvipins).Begin();
    pchick = new Chicklet((*piter).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, OFF);  //This should turn on LED...
    delete pchick;
  }
}

#ifdef ExtendedMode
TEST(EnableExtendedMode)
{
    PinML pins("allhvvipins");
    VI.SetRailsV (pins, 44 V, -4 V);

    if (getSystemType() == PHX_SYS) {
      FloatS1D  Max_fvalue, Min_fvalue;
      VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue);
      CHECK_EQUAL( 102.0, Max_fvalue);
      CHECK_EQUAL(-102.0, Min_fvalue);
#ifdef DebugMode
      std::cout << "Upper voltage clamp range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;
#endif

      VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue);
      CHECK_EQUAL( 102.0, Max_fvalue);
      CHECK_EQUAL(-102.0, Min_fvalue);
#ifdef DebugMode
      std::cout << "Lower voltage clamp range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;
#endif

      VI.SetClampsV(pins, 102 V, -102 V);
      IntM1D  maxClamps = VI.GetClampVmax(pins);
      IntM1D  minClamps = VI.GetClampVmin(pins);
      CHECK_CLOSE( 102, maxClamps, 1.0e-3 );
      CHECK_CLOSE(-102, minClamps, 1.0e-3 );

      ShowSettings( pins );
    }
}
#endif

// Analog pins are one-based
TEST(AnalogPinBase)
{
  if (getSystemType() == XSERIES_SYS) {
    int pinIdx(0);
    int adapterChanExpect[2][2] = { {1, 3}, {2, 4} };
    PinM pin("pin1");
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
#ifdef DebugMode
    std::cout << "HVVI GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
#endif

    PinML pins("pin1+pin2");
    for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
      PinM pin(*pItr);
      IntM chans(pin.GetSlotChannel());
      CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
      CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
#ifdef DebugMode
      std::cout << "HVVI GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
#endif
    }

    int chanExpects[4] = {1, 3, 2, 4};
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    utl_IPinMLIter ipinItr;
    int chanId(0);
    for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
      int chan = (*ipinItr).GetBoardChannel();
      CHECK_EQUAL(chanExpects[chanId], chan);
#ifdef DebugMode
      std::cout << "HVVI GetBoardChannel, IPinML: chan = " << chan << std::endl;
#endif
    }
  }
}

#ifdef  FVMVTesting

TEST(FVMVAverageAtomicSplit)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
** This test should have no settling delays, i.e should rely on the built-in     **
** delay. It varies the current ranges because the posted delays depend on that. **
**********************************************************************************/
{
    printf ("\n FVMV average atomic split API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    PinML       lowpins("lowhvvipins");
    FloatM1D    measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (lowpins, 0 V);

    /////////////////////////////////////////////
    VI.Disconnect (lowpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!
    if (systemType == PHX_SYS) {
        MATRIX.Disconnect(lowpins, true);
    }
    /////////////////////////////////////////////

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:

        VI.SetMeasureIRange (lowpins, pvalues->measIRange);
        VI.SetClampsI (lowpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);
        VI.SetMeasureVRange (lowpins, pvalues->measVRange);

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (lowpins);
        VI.StartMeasure (lowpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage (lowpins, measres, pvalues->measVExp);

        CHECK_CLOSE(pvalues->measVExp, measres, fabs(pvalues->measVExp) * pvalues->measVAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measVExp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

        CHECK_CLOSE(pvalues->measVExp, measres, fabs(pvalues->measVExp) * pvalues->measVAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres);

      }
        EV_BreakPoint( " STOP!! " );
    }
    if (systemType == PHX_SYS) {
      ///////////////////////////////////////////
      // FVMV test for different voltage rails //
      ///////////////////////////////////////////
      const double vforce = 70 V;

      printf ("\n FVMV test for different voltage rails...\n");
      VI.ForceV (lowpins, 0 V);
      TIME.Wait (3 msec);
      VI.SetMeasureVRange (lowpins, 100 V);
      VI.SetMeasureIRange (lowpins, 5 mA);
      VI.SetClampsI (lowpins, 5 mA, -5 mA);

      VI.SetRailsV(lowpins, 40.0, -100.0, VI_RAILS_NEGATIVE); // set negative rails
      VI.ForceV (lowpins, -vforce);
      TIME.Wait (20 msec);

      VI.ClearMeasurements (lowpins);
      VI.StartMeasure (lowpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
      VI.ReadMeasureAverage (lowpins, measres, -vforce);
      CHECK_CLOSE(-vforce, measres, vforce * ACC1);
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(-vforce), measres);
      VI.ForceV (lowpins, 0 V);
      TIME.Wait (20 msec);

      VI.SetRailsV(lowpins, 100.0, -40.0, VI_RAILS_POSITIVE); // set positive rails
      VI.ForceV (lowpins, vforce);
      TIME.Wait (20 msec);

      VI.ClearMeasurements (lowpins);
      VI.StartMeasure (lowpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
      VI.ReadMeasureAverage (lowpins, measres, vforce);
      CHECK_CLOSE(vforce, measres, vforce * ACC1);
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(vforce), measres);
      VI.ForceV (lowpins, 0 V);
      TIME.Wait (20 msec);

      ///////////////////////////////////
      //      Measure rails test       //
      ///////////////////////////////////

      const double  EXP_RAIL_MAX = 120.0;
      const double  EXP_RAIL_MIN = -60.0;
      FloatM1D      meas_rail_max(lowpins.GetNumPins());
      FloatM1D      meas_rail_min(lowpins.GetNumPins());
      Sites         saved_sites = ActiveSites;
      FloatM        measval;

      printf ("\n Measure rails average atomic test...\n");
      VI.ForceV (lowpins, 0 V);
      VI.SetMeasureVRange (lowpins, 100 V);
      VI.SetMeasureDelay (lowpins, 5.04 usec);
      for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
      {
          for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
          {
              RunTime.SetActiveSites (*siter);
              VI.ClearMeasurements (lowpins[piter]);
              VI.StartMeasure (lowpins[piter], VI_MEASURE_RAIL_MAX, VI_MEASURE_AVERAGE);
              VI.ReadMeasureAverage (lowpins[piter], measval, EXP_RAIL_MAX);
              meas_rail_max.SetValue(piter, measval);
              TIME.Wait (100.0 usec);
              VI.StartMeasure (lowpins[piter], VI_MEASURE_RAIL_MIN, VI_MEASURE_AVERAGE);
              VI.ReadMeasureAverage (lowpins[piter], measval, EXP_RAIL_MIN);
              meas_rail_min.SetValue(piter, measval);
          }
      }
      RunTime.SetActiveSites (saved_sites);

      CHECK_CLOSE(EXP_RAIL_MAX, meas_rail_max, 2.0 V);
      IO.Print (IO.Stdout, " Rail Max Exp: %8.3f V, Meas: %8.3f V\n", FloatS(EXP_RAIL_MAX), meas_rail_max);
      CHECK_CLOSE(EXP_RAIL_MIN, meas_rail_min, 2.0 V);
      IO.Print (IO.Stdout, " Rail Min Exp: %8.3f V, Meas: %8.3f V\n", FloatS(EXP_RAIL_MIN), meas_rail_min);

      /////////////////////////////////////////
      //   Alarms reset by Initialize test   //
      /////////////////////////////////////////
      IntM1D    alarms;

      printf ("\n Alarms reset by Initialize API test...\n");
      VI.SetMeasureIRange (lowpins, 5 mA);
      VI.SetMeasureVRange (lowpins, 5 V);
      VI.SetClampsV       (lowpins, 2 V, -2 V);
      VI.ForceI           (lowpins, 2 mA, 5 mA);
      TIME.Wait (10 msec);
      VI.ReadAlarms       (lowpins);
      TIME.Wait (2 msec);

      alarms = VI.ReadAlarms(lowpins);
      IO.Print (IO.Stdout, " Expect: 5 :: Alarms %d\n", alarms);
      if ( ! UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      {
        CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
      }
      VI.ForceV (lowpins, 0 V);
      TIME.Wait (2 msec);
      VI.Initialize(lowpins);

      alarms = VI.ReadAlarms(lowpins);
      CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);

    } else { // systemType = XSERIES_SYS

      VI.Gate (lowpins, VI_GATE_OFF_LOZ);
      VI.ForceV (lowpins, 0 V);

    }

    EV_BreakPoint( "FVMV average atomic split API test" );
}

#if 1
TEST(FVMVAverageAtomic)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
** This test should have no settling delays, i.e should rely on the built-in     **
** delay. It varies the current ranges because the posted delays depend on that. **
**********************************************************************************/
{
    printf ("\n FVMV average atomic API test...\n");

    int         idx;
    FloatM1D    measres;
    PinML       lowpins("lowhvvipins");
    test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (lowpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (lowpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (lowpins, pvalues->measIRange);
        VI.SetClampsI (lowpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);
        VI.SetMeasureVRange (lowpins, pvalues->measVRange);

        VI.MeasureVAverage (lowpins, measres, pvalues->measVExp);
        CHECK_CLOSE(pvalues->measVExp, measres, fabs(pvalues->measVExp) * pvalues->measVAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV average atomic API test...\n");
}
#endif

#if 1
TEST(FVMVAverageComposite)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
** This test should have no settling delays, i.e should rely on the built-in     **
** delay. It varies the current ranges because the posted delays depend on that. **
**********************************************************************************/
{
    printf ("\n FVMV average composite API test...\n");

    SystemTypes systemType = getSystemType();
    int                 idx;
    PinML               lowpins("lowhvvipins");
    FloatM1D    measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (lowpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (lowpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (lowpins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (lowpins, pvalues->measIRange);
        VI.SetClampsI (lowpins, pvalues->highClamp, pvalues->lowClamp);
        VI.Force (lowpins, VI_FORCE_V, pvalues->force, pvalues->forceRange, pvalues->highClamp, pvalues->lowClamp);

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (lowpins);
        VI.StartMeasure (lowpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measVRange, 1, 5.04 usec);
        VI.ReadMeasureAverage (lowpins, measres, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measVRange, 1, 5.04 usec);
                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measVExp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        CHECK_CLOSE(pvalues->measVExp, measres, fabs(pvalues->measVExp) * pvalues->measVAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres);

        EV_BreakPoint( " STOP!! " );
    }

    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV average composite API test...\n");
}
#endif

#if 1
TEST(FVMVSamplesAtomic)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
** This test should have no settling delays, i.e should rely on the built-in     **
** delay. It varies the current ranges because the posted delays depend on that. **
**********************************************************************************/
{
    printf ("\n FVMV samples atomic API test...\n");

    int                 idx;
    FloatM2D    measres;
    PinML               lowpins("lowhvvipins");
    test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (lowpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (lowpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (lowpins, pvalues->measIRange);
        VI.SetClampsI (lowpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);
        VI.SetMeasureVRange (lowpins, pvalues->measVRange);

        VI.MeasureVSamples (lowpins, measres, pvalues->measVExp);
        CHECK_CLOSE(pvalues->measVExp, measres, fabs(pvalues->measVExp) * pvalues->measVAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV samples atomic API test...\n");
}
#endif

#if 1
TEST(FVMVSamplesAtomicSplit)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
** This test should have no settling delays, i.e should rely on the built-in     **
** delay. It varies the current ranges because the posted delays depend on that. **
**********************************************************************************/
{
    printf ("\n FVMV samples atomic split API test...\n");

    SystemTypes systemType = getSystemType();
    int                 idx;
    PinML               lowpins("lowhvvipins");
    FloatM2D    measres(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (lowpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (lowpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (lowpins, pvalues->measIRange);
        VI.SetClampsI (lowpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);
        VI.SetMeasureVRange (lowpins, pvalues->measVRange);

      if (systemType == PHX_SYS) {
        VI.ClearMeasurements (lowpins);
        VI.StartMeasure (lowpins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        VI.ReadMeasureSamples (lowpins, measres, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measVExp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        CHECK_CLOSE(pvalues->measVExp, measres, fabs(pvalues->measVExp) * pvalues->measVAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV samples atomic split API test...\n");
}
#endif

#if 1
TEST(FVMVSamplesComposite)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
** This test should have no settling delays, i.e should rely on the built-in     **
** delay. It varies the current ranges because the posted delays depend on that. **
**********************************************************************************/
{
    printf ("\n FVMV samples composite API test...\n");

    SystemTypes systemType = getSystemType();
    int                 idx;
    PinML               lowpins("lowhvvipins");
    FloatM2D    measres(lowpins.GetNumPins(), 10);
    UnsignedM1D meascount(lowpins.GetNumPins());
    test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (lowpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (lowpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (lowpins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (lowpins, pvalues->measIRange);
        VI.SetClampsI (lowpins, pvalues->highClamp, pvalues->lowClamp);
        VI.Force (lowpins, VI_FORCE_V, pvalues->force, pvalues->forceRange, pvalues->highClamp, pvalues->lowClamp);

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (lowpins);
        VI.StartMeasure (lowpins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measVRange, 10, 5.04 usec);
        TIME.Wait (50.4 usec);
        VI.ReadMeasureCount (lowpins, meascount, 10);
        VI.ReadMeasureSamples (lowpins, measres, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM1D measval;
        UnsignedM meascountval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measVRange, 10, 5.04 usec);
                TIME.Wait (50.4 usec);
                VI.ReadMeasureCount (lowpins[piter], meascountval, 10);
                meascount.SetValue(piter, meascountval);
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measVExp);
                measres.SetValue(piter, measval);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        CHECK_CLOSE(pvalues->measVExp, measres, fabs(pvalues->measVExp) * pvalues->measVAccuracy);
        CHECK_EQUAL(10, meascount);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);

    EV_BreakPoint( "FVMV samples composite API test...\n");
}
#endif
#endif

#ifdef  FVMVDiffTesting
TEST(FVMVDiffAverageAtomicSplit)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n FVMVDiff average atomic split API test...\n");

    int                 idx;
    PinML               lowpins("lowhvvipins");
    PinML               highpins("highhvvipins");

    FloatM1D            measres(lowpins.GetNumPins());
    PinML               allpins(lowpins+highpins);
    diff_test_values    *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:

        VI.SetMeasureIRange (allpins, pvalues->measIRange);
        VI.SetClampsI (allpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (highpins, pvalues->refForce);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);
        VI.SetMeasureVRange (lowpins, pvalues->measVRange);

        // Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites;
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measExp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

        VI.SetMeasureVRange (lowpins, pvalues->measVRange);
        CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);

        printf( " Bandwidth = %8.3f kHz ", pvalues->bandwidth * 1e-3 );
        IO.Print (IO.Stdout, "  :: V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( " FVMVDiff average atomic split API test...\n");
}

#if 1
TEST(FVMVDiffAverageAtomic)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n FVMVDiff average atomic API test...\n");

    int                 idx;
    FloatM1D    measres;
    PinML               lowpins("lowhvvipins");
    PinML               highpins("highhvvipins");
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (allpins, pvalues->measIRange);
        VI.SetClampsI (allpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (highpins, pvalues->refForce);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);
        VI.SetMeasureVRange (lowpins, pvalues->measVRange);

        VI.MeasureVdiffAverage (lowpins, highpins, measres, pvalues->measExp);
        CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff average atomic API test...\n");
}
#endif

#if 1
TEST(FVMVDiffAverageComposite)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n FVMVDiff average composite API test...\n");

    int                 idx;
    PinML               lowpins("lowhvvipins");
    PinML               highpins("highhvvipins");
    FloatM1D    measres(lowpins.GetNumPins());
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (allpins, pvalues->measIRange);
        VI.SetClampsI (allpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (highpins, pvalues->refForce);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);

        // Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites;
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE,
                                     pvalues->measVRange, 1, 5.04 usec);
                VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measExp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

        CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff average composite API test...\n");
}
#endif

#if 1
TEST(FVMVDiffSamplesAtomicSplit)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n FVMVDiff samples atomic split API test...\n");

    int                 idx;
    PinML               lowpins("lowhvvipins");
    PinML               highpins("highhvvipins");
    PinML               allpins(lowpins+highpins);
    FloatM2D    measres(lowpins.GetNumPins(), 10);
    diff_test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;

        VI.SetBandwidth           (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (allpins, pvalues->measIRange);
        VI.SetClampsI (allpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (highpins, pvalues->refForce);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);
        VI.SetMeasureVRange (lowpins, pvalues->measVRange);

        // Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites;
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measExp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

        CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff samples atomic split API test...\n");
}
#endif

#if 1
TEST(FVMVDiffSamplesAtomic)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n FVMVDiff samples atomic API test...\n");

    int                 idx;
    FloatM2D    measres;
    PinML               lowpins("lowhvvipins");
    PinML               highpins("highhvvipins");
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:

        VI.SetMeasureIRange (allpins, pvalues->measIRange);
        VI.SetMeasureVRange (lowpins, pvalues->measVRange);
        VI.SetClampsI (allpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (highpins, pvalues->refForce);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);

        VI.MeasureVdiffSamples (lowpins, highpins, measres, pvalues->measExp);
        CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff samples atomic API test...\n");
}
#endif

#if 1
TEST(FVMVDiffSamplesComposite)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n FVMVDiff samples composite API test...\n");

    int                 idx;
    PinML               lowpins("lowhvvipins");
    PinML               highpins("highhvvipins");
    FloatM2D    measres(lowpins.GetNumPins(), 10);
    PinML               allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate    (allpins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVDiffTestValues; idx++)
    {
        pvalues = FVMVDiffTestValues + idx;

        VI.SetBandwidth (lowpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (lowpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (allpins, pvalues->measIRange);
        VI.SetClampsI (allpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (highpins, pvalues->refForce);
        VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);

        // Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites;
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (lowpins[piter]);
                VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, pvalues->measVRange, 10, 5.04 usec);
                VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measExp);
                measres.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

        CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);
        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measExp), measres);

        EV_BreakPoint( " STOP!! " );
    }
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);

    EV_BreakPoint( "FVMVDiff samples composite API test...\n");
}
#endif
#endif

#ifdef  FVMVITesting
TEST(FVMVIAverageComposite)
{
    printf ("\n FVMVI average composite API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    PinML       testpins("highhvvipins");

    FloatM1D    measresi(testpins.GetNumPins());
    FloatM1D    measresv(testpins.GetNumPins());

    test_values *pvalues;
    int numFVMVILowPinsValues = numFVMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFVMVILowPinsValues = numFVMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

#ifdef DebugMode
    IO.Print (IO.Stdout, "\t ===>>> Alarms %d\n", VI.ReadAlarms(testpins) );
    IO.Print (IO.Stdout, "\t        Alarms %d\n", VI.ReadAlarms(testpins) );
    ShowSettings( testpins );
#endif

    VI.ForceV     (testpins, 0 V);
    VI.Connect    (testpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate       (testpins, VI_GATE_ON);

    // Low pins:
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FVMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FVMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.Force (testpins, VI_FORCE_V, pvalues->force, pvalues->forceRange, pvalues->highClamp, pvalues->lowClamp);

        // The following delay is needed because the load current slows down
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        TIME.Wait( 6 msec );

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (testpins);
        VI.StartMeasure (testpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, pvalues->measIRange, 1, 5.04 usec);
        VI.StartMeasure (testpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measVRange, 1, 5.04 usec);

        VI.ReadMeasureAverage (testpins, measresi, pvalues->measIExp);
        VI.ReadMeasureAverage (testpins, measresv, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM measval;
        for (int piter = 0; piter < testpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (testpins);
                VI.StartMeasure (testpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE, pvalues->measIRange, 1, 5.04 usec);
                VI.StartMeasure (testpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measVRange, 1, 5.04 usec);

                VI.ReadMeasureAverage (testpins[piter], measval, pvalues->measIExp);
                measresi.SetValue(piter, measval);
                VI.ReadMeasureAverage (testpins[piter], measval, pvalues->measVExp);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          CHECK_CLOSE(pvalues->measVExp, measresv, RESOLUTION_NEAR_ZERO );
          //  if clamped, voltage is less than expected
        } else {
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
        }

        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv);
        IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(pvalues->measIExp), measresi);
    }
    VI.ForceV     (testpins, 0 V);
    VI.Gate       (testpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (testpins);

    EV_BreakPoint( "FVMVI average composite API test...\n");
}

#if 1
TEST(FVMVIAverageAtomicSplit)
{
    printf ("\n FVMVI average atomic split API test...\n");

    SystemTypes systemType = getSystemType();
    PinML       testpins("highhvvipins");
    FloatM1D    measresi(testpins.GetNumPins());
    FloatM1D    measresv(testpins.GetNumPins());
    int         idx;

    test_values *pvalues;
    int numFVMVILowPinsValues = numFVMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFVMVILowPinsValues = numFVMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

#ifdef DebugMode
    IO.Print (IO.Stdout, "\t ===>>> After Init alarms %d\n", VI.ReadAlarms(testpins) );
    IO.Print (IO.Stdout, "\t        Alarms %d\n", VI.ReadAlarms(testpins) );
#endif

    VI.ForceV     (testpins, 0 V);
    VI.Connect    (testpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate       (testpins, VI_GATE_ON);
    VI.SetMeasureDelay  (testpins, 5.04 usec);
    VI.SetMeasureSamples(testpins, 1);

    // Low pins:
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FVMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FVMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.SetMeasureVRange (testpins, pvalues->measVRange);
        VI.SetClampsI       (testpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV           (testpins, pvalues->force, pvalues->forceRange);

        // The following delay is needed because the load current slows down
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        TIME.Wait( 6 msec );

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (testpins);
        VI.StartMeasure (testpins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        VI.StartMeasure (testpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

        VI.ReadMeasureAverage (testpins, measresi, pvalues->measIExp);
        VI.ReadMeasureAverage (testpins, measresv, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM measval;
        for (int piter = 0; piter < testpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (testpins);
                VI.StartMeasure (testpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);
                VI.StartMeasure (testpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);

                VI.ReadMeasureAverage (testpins[piter], measval, pvalues->measIExp);
                measresi.SetValue(piter, measval);
                VI.ReadMeasureAverage (testpins[piter], measval, pvalues->measVExp);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          CHECK_CLOSE(pvalues->measVExp, measresv, RESOLUTION_NEAR_ZERO );
          //  if clamped, voltage is less than expected
        } else {
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
        }

        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv);
        IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(pvalues->measIExp), measresi);

#ifdef DebugMode
    IO.Print (IO.Stdout, "\t ===>>> Alarms %d\n", VI.ReadAlarms(testpins) );
    IO.Print (IO.Stdout, "\t        Alarms %d\n", VI.ReadAlarms(testpins) );
#endif
    }
    VI.Gate       (testpins, VI_GATE_OFF_LOZ);
    VI.ForceV     (testpins, 0.0 );
    VI.Disconnect (testpins);

    EV_BreakPoint( "FVMVI average atomic split API test...\n");
}
#endif

#if 1
TEST(FVMVIAverageAtomic)
{
    printf ("\n FVMVI average atomic API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    FloatM1D    measresv;
    FloatM1D    measresi;
    IntM1D              alarms;
    PinML       testpins("highhvvipins");

    test_values *pvalues;
    int numFVMVILowPinsValues = numFVMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFVMVILowPinsValues = numFVMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

#ifdef DebugMode
    IO.Print (IO.Stdout, "\t ===>>> After Init alarms %d\n", VI.ReadAlarms(testpins) );
#endif

    VI.ForceV     (testpins, 0 V);
    VI.Connect    (testpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate       (testpins, VI_GATE_ON);
    VI.SetMeasureDelay (testpins, 5.04 usec);
    VI.SetMeasureSamples (testpins, 1);

    // Low pins:
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FVMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FVMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.SetMeasureVRange (testpins, pvalues->measVRange);
        VI.SetClampsI (testpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (testpins, pvalues->force, pvalues->forceRange);

        // The following delay is needed because the load current slows down
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        TIME.Wait( 6 msec );

        // Clear alarms:
        VI.ReadAlarms (testpins);

        VI.MeasureIAverage (testpins, measresi, pvalues->measIExp);
        VI.MeasureVAverage (testpins, measresv, pvalues->measVExp);

        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          CHECK_CLOSE(pvalues->measVExp, measresv, RESOLUTION_NEAR_ZERO );
          //  if clamped, voltage is less than expected
        } else {
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
        }


        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv);
        IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(pvalues->measIExp), measresi);

        // Test alarms:
        alarms = VI.ReadAlarms(testpins);
        if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
            IO.Print (IO.Stdout, " Force: %8.3f V  :: ", FloatS( pvalues->force ) );
            IO.Print (IO.Stdout, " Expect: %8.3f V :: alarms %d\n", FloatS( pvalues->measVExp ), alarms );

            //  Note :  Needs to be revisited. Very touchy
            if (pvalues->force > pvalues->measVExp) {
                CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
            } else if (pvalues->force < pvalues->measVExp) {
                CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
            } else {
                CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
            }
        }
    }
    VI.Gate           (testpins, VI_GATE_OFF_LOZ);
    VI.ForceV         (testpins, 0.0 );
    VI.Disconnect     (testpins);

    EV_BreakPoint( " FVMVI average atomic API test...\n");
}
#endif

#if 1
TEST(FVMVISamplesAtomic)
{
    printf ("\n FVMVI samples atomic API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    FloatM2D    measresv;
    FloatM2D    measresi;
    PinML       testpins("highhvvipins");

    test_values *pvalues;
    int numFVMVILowPinsValues = numFVMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFVMVILowPinsValues = numFVMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

    VI.ForceV     (testpins, 0 V);
    VI.Connect    (testpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate       (testpins, VI_GATE_ON);
    VI.SetMeasureDelay (testpins, 5.04 usec);
    VI.SetMeasureSamples (testpins, 10);

    // Low pins:
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FVMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FVMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.SetMeasureVRange (testpins, pvalues->measVRange);
        VI.SetClampsI (testpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (testpins, pvalues->force, pvalues->forceRange);

        // The following delay is needed because the load current slows down
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        TIME.Wait (6 msec);

        // Clear alarms:
        VI.ReadAlarms (testpins);
        VI.MeasureISamples (testpins, measresi, pvalues->measIExp);
        VI.MeasureVSamples (testpins, measresv, pvalues->measVExp);

        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          CHECK_CLOSE(pvalues->measVExp, measresv, RESOLUTION_NEAR_ZERO );
          //  if clamped, voltage is less than expected
        } else {
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
        }

        for ( int num = 0; num < testpins.GetNumPins(); num++ )
        {
            IO.Print (IO.Stdout, " V Exp: %10.4f V, Meas: %10.4f V\n", FloatS(pvalues->measVExp), measresv[ num ]);
            IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(pvalues->measIExp), measresi[ num ]);
        }
    }

    VI.Gate           (testpins, VI_GATE_OFF_LOZ);
    VI.ForceV         (testpins, 0.0 );
    VI.Disconnect     (testpins);

    EV_BreakPoint( "FVMVI samples atomic API test...\n");
}
#endif

#if 1
TEST(FVMVISamplesAtomicSplit)
{
    printf ("\n FVMVI samples atomic split API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    PinML       testpins("highhvvipins");

    FloatM2D    measresi(testpins.GetNumPins(), 10);
    FloatM2D    measresv(testpins.GetNumPins(), 10);

    test_values *pvalues;
    int numFVMVILowPinsValues = numFVMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFVMVILowPinsValues = numFVMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

    VI.ForceV     (testpins, 0 V);
    VI.Connect    (testpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate       (testpins, VI_GATE_ON);
    VI.SetMeasureDelay (testpins, 5.04 usec);
    VI.SetMeasureSamples (testpins, 10);

    // Low pins:
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FVMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FVMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.SetMeasureVRange (testpins, pvalues->measVRange);
        VI.SetClampsI (testpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceV (testpins, pvalues->force, pvalues->forceRange);

        // The following delay is needed because the load current slows down
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        TIME.Wait (6 msec);

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (testpins);
        VI.StartMeasure (testpins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        TIME.Wait (50.4 usec);
        VI.StartMeasure (testpins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

        VI.ReadMeasureSamples (testpins, measresi, pvalues->measIExp);
        VI.ReadMeasureSamples (testpins, measresv, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM1D measval;
        for (int piter = 0; piter < testpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (testpins[piter]);
                VI.StartMeasure (testpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);
                TIME.Wait (50.4 usec);
                VI.StartMeasure (testpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);

                VI.ReadMeasureSamples (testpins[piter], measval, pvalues->measIExp);
                measresi.SetValue(piter, measval);
                VI.ReadMeasureSamples (testpins[piter], measval, pvalues->measVExp);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          CHECK_CLOSE(pvalues->measVExp, measresv, RESOLUTION_NEAR_ZERO );
          //  if clamped, voltage is less than expected
        } else {
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
        }

    }
    VI.Gate           (testpins, VI_GATE_OFF_LOZ);
    VI.ForceV         (testpins, 0.0 );
    VI.Disconnect     (testpins);

    EV_BreakPoint( "FVMVI samples atomic split API test...\n");
}
#endif

#if 1
TEST(FVMVISamplesComposite)
{
    printf ("\n FVMVI samples composite API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    PinML       testpins("highhvvipins");

    FloatM2D    measresi(testpins.GetNumPins(), 10);
    FloatM2D    measresv(testpins.GetNumPins(), 10);

    test_values *pvalues;
    int numFVMVILowPinsValues = numFVMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFVMVILowPinsValues = numFVMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

    VI.ForceV     (testpins, 0 V);
    VI.Connect    (testpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate       (testpins, VI_GATE_ON);

    // Low pins:
    for (idx = 0; idx < numFVMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FVMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FVMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.Force (testpins, VI_FORCE_V, pvalues->force, pvalues->forceRange, pvalues->highClamp, pvalues->lowClamp);

        // The following delay is needed because the load current slows down
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
        TIME.Wait (6 msec);

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (testpins);
        VI.StartMeasure (testpins, VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measIRange, 10, 5.04 usec);
        TIME.Wait (50.4 usec);
        VI.StartMeasure (testpins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measVRange, 10, 5.04 usec);

        VI.ReadMeasureSamples (testpins, measresi, pvalues->measIExp);
        VI.ReadMeasureSamples (testpins, measresv, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM1D measval;
        for (int piter = 0; piter < testpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);

                VI.ClearMeasurements (testpins[piter]);
                VI.StartMeasure (testpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measIRange, 10, 5.04 usec);
                TIME.Wait (50.4 usec);

                VI.StartMeasure (testpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measVRange, 10, 5.04 usec);

                VI.ReadMeasureSamples (testpins[piter], measval, pvalues->measIExp);
                measresi.SetValue(piter, measval);

                VI.ReadMeasureSamples (testpins[piter], measval, pvalues->measVExp);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }
        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          CHECK_CLOSE(pvalues->measVExp, measresv, RESOLUTION_NEAR_ZERO );
          //  if clamped, voltage is less than expected
        } else {
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
        }

    }
    VI.Gate           (testpins, VI_GATE_OFF_LOZ);
    VI.ForceV         (testpins, 0.0 );
    VI.Disconnect     (testpins);

    EV_BreakPoint( "FVMVI samples composite API test...\n");
}
#endif
#endif

#ifdef  FIMVITesting
#if 1

TEST(FIMVIAverageAtomicSplit)
{
    printf ("\n FIMVI average atomic split API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    PinML       testpins("highhvvipins");

    FloatM1D    measresi(testpins.GetNumPins());
    FloatM1D    measresv(testpins.GetNumPins());

    test_values *pvalues;
    int numFIMVILowPinsValues = numFIMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFIMVILowPinsValues = numFIMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

#ifdef DebugMode
    IO.Print (IO.Stdout, "\t ===>>> After Init alarms %d\n", VI.ReadAlarms(testpins) );
    ShowSettings( testpins );
#endif

    VI.ForceI             (testpins, 0 A);
    VI.Connect            (testpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ          (testpins, VI_MODE_LOCAL);
    VI.Gate               (testpins, VI_GATE_ON);
    VI.SetMeasureDelay    (testpins, 5.04 usec);
    VI.SetMeasureSamples  (testpins, 1);

    // Low pins:
    //
    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FIMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FIMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.SetMeasureVRange (testpins, pvalues->measVRange);
        VI.SetClampsV       (testpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceI           (testpins, pvalues->force, pvalues->forceRange);
        TIME.Wait           (10 msec);
        VI.ReadAlarms       (testpins);

        // The queued delays in drivers do not apply to FI, hence this wait.

        TIME.Wait (2 msec);

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (testpins);
        VI.StartMeasure (testpins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        TIME.Wait (5.04 usec);
        VI.StartMeasure (testpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

        VI.ReadMeasureAverage (testpins, measresi, pvalues->measIExp);
        VI.ReadMeasureAverage (testpins, measresv, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM measval;
        for (int piter = 0; piter < testpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (testpins[piter]);
                VI.StartMeasure (testpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);
                TIME.Wait (5.04 usec);
                VI.StartMeasure (testpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);

                VI.ReadMeasureAverage (testpins[piter], measval, pvalues->measIExp);
                measresi.SetValue(piter, measval);
                VI.ReadMeasureAverage (testpins[piter], measval, pvalues->measVExp);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        IntM1D  alarms = VI.ReadAlarms( testpins );
        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          //  if clamped, difficult tp predict actual values so just check alarm states
          if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()) {
            if ( pvalues->force > 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
            } else if ( pvalues->force < 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
            } else {
              CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
            }
          }
        } else {
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
        }
        IO.Print (IO.Stdout, " V Exp: %10.6f V, Meas: %10.6f V  ::  ", FloatS(pvalues->measVExp), measresv);
        IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A  ::  ", FloatS(pvalues->measIExp), measresi);
        IO.Print (IO.Stdout, " Alarms %d\n", alarms );
    }
    VI.Gate         (testpins, VI_GATE_OFF_LOZ);
    VI.ForceI       (testpins, 0.0 );
    VI.Disconnect   (testpins);

    EV_BreakPoint( "FIMVI average atomic split API test...\n");

}
#endif

#if 1
TEST(FIMVIAverageComposite)
{
    printf ("\n FIMVI average composite API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    PinML       testpins("highhvvipins");

    FloatM1D    measresi(testpins.GetNumPins());
    FloatM1D    measresv(testpins.GetNumPins());

    test_values *pvalues;
    int numFIMVILowPinsValues = numFIMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFIMVILowPinsValues = numFIMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

    VI.ForceI     (testpins, 0 A, 5 mA );
    VI.Connect    (testpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ  (testpins, VI_MODE_LOCAL);
    VI.Gate       (testpins, VI_GATE_ON);

    // Low pins:

    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FIMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FIMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        VI.Force(testpins, VI_FORCE_I, pvalues->force, pvalues->forceRange, pvalues->highClamp, pvalues->lowClamp);
        TIME.Wait (10 msec);
        VI.ReadAlarms(testpins);

        // The queued delays in drivers do not apply to FI, hence this wait.

        TIME.Wait (2 msec);

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (testpins);
        VI.StartMeasure (testpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, pvalues->measIRange, 1, 5.04 usec);
        TIME.Wait (5.04 usec);
        VI.StartMeasure (testpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measVRange, 1, 5.04 usec);

        VI.ReadMeasureAverage (testpins, measresi, pvalues->measIExp);
        VI.ReadMeasureAverage (testpins, measresv, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM measval;
        for (int piter = 0; piter < testpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (testpins[piter]);
                VI.StartMeasure (testpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE, pvalues->measIRange, 1, 5.04 usec);
                TIME.Wait (5.04 usec);
                VI.StartMeasure (testpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measVRange, 1, 5.04 usec);

                VI.ReadMeasureAverage (testpins[piter], measval, pvalues->measIExp);
                measresi.SetValue(piter, measval);
                VI.ReadMeasureAverage (testpins[piter], measval, pvalues->measVExp);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        IntM1D  alarms = VI.ReadAlarms( testpins );
        if ( fabs( pvalues->measVExp ) < 0.05 )
        {
          //  if clamped, difficult tp predict actual values so just check alarm states
          if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()) {
            if ( pvalues->force > 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
            } else if ( pvalues->force < 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
            } else {
              CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
            }
          }
        } else {
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
        }
        IO.Print (IO.Stdout, " V Exp: %10.6f V, Meas: %10.6f V  ::  ", FloatS(pvalues->measVExp), measresv);
        IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A  ::  ", FloatS(pvalues->measIExp), measresi);
        IO.Print (IO.Stdout, " Alarms %d\n", alarms );
    }
    VI.Gate         (testpins, VI_GATE_OFF_LOZ);
    VI.ForceI       (testpins, 0.0 );
    VI.Disconnect   (testpins);

    EV_BreakPoint( "FIMVI average composite API test...\n");

}
#endif

#if 1
TEST(FIMVIAverageAtomic)
{
    printf ("\n FIMVI average atomic API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    FloatM1D    measresv;
    FloatM1D    measresi;
    IntM1D      alarms;
    PinML       testpins("highhvvipins");

    test_values *pvalues;
    int numFIMVILowPinsValues = numFIMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFIMVILowPinsValues = numFIMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

    VI.ForceI     (testpins, 0 A);
    VI.Connect    (testpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ  (testpins, VI_MODE_LOCAL);
    VI.Gate       (testpins, VI_GATE_ON);
    VI.SetMeasureDelay   (testpins, 5.04 usec);
    VI.SetMeasureSamples (testpins, 10);

    // Low pins:
    //
    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FIMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FIMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.SetMeasureVRange (testpins, pvalues->measVRange);
        VI.SetClampsV (testpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceI (testpins, pvalues->force, pvalues->forceRange);
        TIME.Wait (10 msec);
        VI.ReadAlarms( testpins );

        // The queued delays in drivers do not apply to FI, hence this wait.

        TIME.Wait (2 msec);

        // Clear alarms:

        VI.ReadAlarms (testpins);
        VI.MeasureIAverage (testpins, measresi, pvalues->measIExp);
        VI.MeasureVAverage (testpins, measresv, pvalues->measVExp);

        // Test alarms:

        alarms = VI.ReadAlarms(testpins);
        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          //  if clamped, difficult tp predict actual values so just check alarm states
          if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()) {
            if ( pvalues->force > 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
            } else if ( pvalues->force < 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
            } else {
              CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
            }
          }
        } else {
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
        }
        IO.Print (IO.Stdout, " V Exp: %10.6f V, Meas: %10.6f V  ::  ", FloatS(pvalues->measVExp), measresv);
        IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A  ::  ", FloatS(pvalues->measIExp), measresi);
        IO.Print (IO.Stdout, "Alarms %d\n", alarms );
    }

    VI.Gate         (testpins, VI_GATE_OFF_LOZ);
    VI.ForceI       (testpins, 0.0 );
    VI.Disconnect   (testpins);

    EV_BreakPoint( "FIMVI average atomic API test...\n");

}
#endif


#if 1
TEST(FIMVISamplesAtomic)
{
    printf ("\n FIMVI samples atomic API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    FloatM2D    measresv;
    FloatM2D    measresi;
    PinML       testpins("highhvvipins");

    test_values *pvalues;
    int numFIMVILowPinsValues = numFIMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFIMVILowPinsValues = numFIMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

    VI.ForceI       (testpins, 0 A);
    VI.Connect      (testpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ    (testpins, VI_MODE_LOCAL);
    VI.Gate         (testpins, VI_GATE_ON);
    VI.SetMeasureDelay  (testpins, 5.04 usec);
    VI.SetMeasureSamples(testpins, 10);

    // Low pins:

    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FIMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FIMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.SetMeasureVRange (testpins, pvalues->measVRange);
        VI.SetClampsV (testpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceI (testpins, pvalues->force, pvalues->forceRange);
        TIME.Wait (10 msec);
        VI.ReadAlarms( testpins );

        // The queued delays in drivers do not apply to FI, hence this wait.

        TIME.Wait (2 msec);

        VI.MeasureISamples (testpins, measresi, pvalues->measIExp);
        VI.MeasureVSamples (testpins, measresv, pvalues->measVExp);

        IntM1D  alarms = VI.ReadAlarms( testpins );
        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          //  if clamped, difficult tp predict actual values so just check alarm states
          if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()) {
            if ( pvalues->force > 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
            } else if ( pvalues->force < 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
            } else {
              CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
            }
          }
        } else {
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
        }

        VI.ReadAlarms(testpins);      //  clear any alarms
  }

    VI.Gate         (testpins, VI_GATE_OFF_LOZ);
    VI.ForceI       (testpins, 0.0 );
    VI.Disconnect   (testpins);

    EV_BreakPoint( "FIMVI samples atomic API test...\n");

}
#endif

#if 1
TEST(FIMVISamplesAtomicSplit)
{
    printf ("\n FIMVI samples atomic split API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    PinML       testpins("highhvvipins");

    FloatM2D    measresi(testpins.GetNumPins(), 10);
    FloatM2D    measresv(testpins.GetNumPins(), 10);

    test_values *pvalues;
    int numFIMVILowPinsValues = numFIMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFIMVILowPinsValues = numFIMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

    VI.ForceI       (testpins, 0 A);
    VI.Connect      (testpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ    (testpins, VI_MODE_LOCAL);
    VI.Gate         (testpins, VI_GATE_ON);
    VI.SetMeasureDelay  (testpins, 5.04 usec);
    VI.SetMeasureSamples(testpins, 10);

    // Low pins:

    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FIMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FIMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        VI.SetMeasureIRange (testpins, pvalues->measIRange);
        VI.SetMeasureVRange (testpins, pvalues->measVRange);
        VI.SetClampsV (testpins, pvalues->highClamp, pvalues->lowClamp);
        VI.ForceI (testpins, pvalues->force, pvalues->forceRange);
        TIME.Wait (10 msec);
        VI.ReadAlarms(testpins);

        // The queued delays in drivers do not apply to FI, hence this wait.

        TIME.Wait (2 msec);

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (testpins);
        VI.StartMeasure (testpins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        TIME.Wait (50.4 usec);
        VI.StartMeasure (testpins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

        VI.ReadMeasureSamples (testpins, measresi, pvalues->measIExp);
        VI.ReadMeasureSamples (testpins, measresv, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM1D measval;
        for (int piter = 0; piter < testpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);

                VI.ClearMeasurements (testpins[piter]);
                VI.StartMeasure (testpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);
                TIME.Wait (50.4 usec);
                VI.StartMeasure (testpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);

                VI.ReadMeasureSamples (testpins[piter], measval, pvalues->measIExp);
                measresi.SetValue(piter, measval);
                VI.ReadMeasureSamples (testpins[piter], measval, pvalues->measVExp);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        IntM1D  alarms = VI.ReadAlarms( testpins );
        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          //  if clamped, difficult tp predict actual values so just check alarm states
          if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()) {
            if ( pvalues->force > 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
            } else if ( pvalues->force < 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
            } else {
              CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
            }
          }
        } else {
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
        }
    }
    VI.Gate         (testpins, VI_GATE_OFF_LOZ);
    VI.ForceI       (testpins, 0.0 );
    VI.Disconnect   (testpins);

    EV_BreakPoint( "FIMVI samples atomic split API test...\n");

}
#endif

#if 1
TEST(FIMVISamplesComposite)
{
    printf ("\n FIMVI samples composite API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    PinML       testpins("highhvvipins");

    FloatM2D    measresi(testpins.GetNumPins(), 10);
    FloatM2D    measresv(testpins.GetNumPins(), 10);

    test_values *pvalues;
    int numFIMVILowPinsValues = numFIMVILowPinsValues_DMDx;

    if (systemType == XSERIES_SYS) {
      numFIMVILowPinsValues = numFIMVILowPinsValues_XS;
    }

    VI.Initialize(testpins);
    TIME.Wait( 2 msec );

    VI.ForceI       (testpins, 0 A);
    VI.Connect      (testpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ    (testpins, VI_MODE_LOCAL);
    VI.Gate         (testpins, VI_GATE_ON);
    VI.SetMeasureDelay  (testpins, 5.04 usec);
    VI.SetMeasureSamples(testpins, 10);

    // Low pins:

    for (idx = 0; idx < numFIMVILowPinsValues; idx++)
    {
        if (systemType == PHX_SYS) {
          pvalues = FIMVILowPinsValues_DMDx + idx;
        } else { // systemType = XSERIES_SYS
          pvalues = FIMVILowPinsValues_XS + idx;
        }

        VI.SetBandwidth (testpins, pvalues->bandwidth);
        VI.SetAmmeterCompensation (testpins, pvalues->ammeter);

        VI.Force (testpins, VI_FORCE_I, pvalues->force, pvalues->forceRange, pvalues->highClamp, pvalues->lowClamp);
        TIME.Wait (10 msec);
        VI.ReadAlarms(testpins);

        // The queued delays in drivers do not apply to FI, hence this wait.

        TIME.Wait (2 msec);

      if (systemType == PHX_SYS) {

        VI.ClearMeasurements (testpins);
        VI.StartMeasure (testpins, VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measIRange, 10, 5.04 usec);
        TIME.Wait (40.0 usec);
        VI.StartMeasure (testpins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measVRange, 10, 5.04 usec);

        VI.ReadMeasureSamples (testpins, measresi, pvalues->measIExp);
        VI.ReadMeasureSamples (testpins, measresv, pvalues->measVExp);

      } else { // systemType = XSERIES_SYS

        // Need to serialize pins and sites that are on the same board. Because the measurement unit on the board is shared for all channels.
        Sites saved_sites = ActiveSites;
        FloatM1D measval;
        for (int piter = 0; piter < testpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
                RunTime.SetActiveSites (*siter);
                VI.ClearMeasurements (testpins[piter]);
                VI.StartMeasure (testpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measIRange, 10, 5.04 usec);
                TIME.Wait (50.4 usec);
                VI.StartMeasure (testpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measVRange, 10, 5.04 usec);

                VI.ReadMeasureSamples (testpins[piter], measval, pvalues->measIExp);
                measresi.SetValue(piter, measval);
                VI.ReadMeasureSamples (testpins[piter], measval, pvalues->measVExp);
                measresv.SetValue(piter, measval);
            }
        }
        RunTime.SetActiveSites (saved_sites);

      }

        IntM1D  alarms = VI.ReadAlarms( testpins );
        if ( fabs( pvalues->measVExp ) < 0.05 ) {
          //  if clamped, difficult tp predict actual values so just check alarm states
          if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()) {
            if ( pvalues->force > 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
            } else if ( pvalues->force < 0.0 ) {
              CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
            } else {
              CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
            }
          }
        } else {
          CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
          CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
        }
    }
    VI.Gate         (testpins, VI_GATE_OFF_LOZ);
    VI.ForceI       (testpins, 0.0 );
    VI.Disconnect   (testpins);

    EV_BreakPoint( "FIMVI samples composite API test...\n");

}
#endif
#endif

#ifdef  LocalTesting
TEST(LocalMode)
{
    printf ("\n Local mode and gate off test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    FloatM1D    measres1;
    FloatM1D    measres2;
    FloatM1D    measres3;
    PinML       highpins("highhvvipins");

//                                FI      FR   HC  LC     VR    IR   VExp  VAcc   IExp   IAcc      BW  AmmC
    test_values localValues_DMDx = { 0.02,   0.05,  10, -2,  10.0, 0.05, 8.000, ACC2,  0.02,  ACC2, 30.0e3, true };
    test_values localValues_XS = { 0.0040, 0.050, 12, -2,  10.0, 0.10, 9.500, ACC2, 0.0040, ACC2, 30.0e3, true };

    test_values *pvalues = &localValues_DMDx;
    if (systemType == XSERIES_SYS) {
      pvalues = &localValues_XS;
    }

    VI.Initialize(highpins);
    TIME.Wait( 2 msec );

    VI.ForceV     (highpins, 0 V);
    VI.Connect    (highpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ  (highpins, VI_MODE_LOCAL);
    VI.Gate       (highpins, VI_GATE_ON);

    VI.SetMeasureSamples(highpins, 10);
    VI.SetMeasureDelay  (highpins, 5.04 usec);

    VI.SetBandwidth           (highpins, pvalues->bandwidth);
    VI.SetAmmeterCompensation (highpins, pvalues->ammeter);
    VI.ClearMeasurements      (highpins);

    VI.SetMeasureVRange (highpins, pvalues->measVRange);
    VI.Force            (highpins, VI_FORCE_I, pvalues->force, pvalues->forceRange, pvalues->highClamp, pvalues->lowClamp);
    TIME.Wait (8 msec);

    VI.MeasureVAverage (highpins, measres1, pvalues->measVExp);

    if (systemType == PHX_SYS) {

      VI.Gate   (highpins, VI_GATE_OFF_HIZ);
      TIME.Wait (40 msec);

      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres1);
      CHECK_CLOSE ( pvalues->measVExp, measres1, pvalues->measVExp * ACC2);

    } else { // systemType = XSERIES_SYS
//  ==== the SA_SQA Loadboard on DMDx does not allow to perform these checks ===
      VI.ConnectDZ        (highpins, VI_MODE_REMOTE);
      TIME.Wait (3 msec);
      VI.MeasureVAverage  (highpins, measres2, pvalues->measVExp - 1.0 );

      VI.ConnectDZ        (highpins, VI_MODE_LOCAL);
      TIME.Wait (3 msec);
      VI.MeasureVAverage  (highpins, measres3, pvalues->measVExp);


      VI.Gate   (highpins, VI_GATE_OFF_HIZ);
      TIME.Wait (40 msec);

      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres1);
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp - 0.5), measres2);
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measVExp), measres3);
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(0.0), measres1 - measres3);

      CHECK       ( ( measres1 - measres2 ) > 0.25 );   //  check for greater than a 250 mV dip
      CHECK_CLOSE (  0, measres1 - measres3, 50.0e-3);  //  check for recovery
//  ======================================================================
    }

    VI.Force  (highpins, VI_FORCE_I, 0.0, pvalues->forceRange, pvalues->highClamp, pvalues->lowClamp);

    VI.ConnectDZ  (highpins, VI_MODE_LOCAL);
    VI.Disconnect (highpins);

    EV_BreakPoint( "Local mode and gate off test...\n");

}
#endif

#ifdef  DelaySampleTesting
TEST(DelayAndSamples)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
** This test should have no settling delays, i.e should rely on the built-in     **
** delay. It varies the current ranges because the posted delays depend on that. **
**********************************************************************************/
{
    printf ("\n Measure delay and samples test...\n");

    FloatM2D    measres;
    PinML       lowpins("lowhvvipins");

    VI.Initialize(lowpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (lowpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (lowpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate             (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay  (lowpins, 5.04 usec);
    VI.SetMeasureSamples(lowpins, 4096);

    VI.SetBandwidth     (lowpins, 6e3);
    VI.SetAmmeterCompensation(lowpins, false);

    VI.SetMeasureIRange (lowpins, 5 mA);
    VI.SetClampsI       (lowpins, 5 mA, -5 mA);
    VI.ForceV           (lowpins, 1 V);

    TIME.Wait( 10 msec );       //  doesn't belong here

    // Test min delay, max samples.

    VI.SetMeasureVRange (lowpins, 2 V);
    TIME.StartTimer();

    VI.MeasureVSamples (lowpins, measres, 1 V);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
    {
      CHECK(TIME.StopTimer() > 4096 * 5.04 usec);
    }

    CHECK_CLOSE(1 V, measres, 200 mV);

    // Test max delay

    VI.SetMeasureDelay (lowpins, 4.8642 msec);
    VI.SetMeasureSamples (lowpins, 100);

    measres.Resize(lowpins.GetNumPins(), 100);
    TIME.StartTimer();

    VI.MeasureVSamples (lowpins, measres, 1 V);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
    {
      CHECK(TIME.StopTimer() > (100 * 4.8642 msec));
    }
    CHECK_CLOSE(1 V, measres, 200 mV);

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV     (lowpins, 0 V);
    VI.Disconnect (lowpins);

    printf ("\n\n");

    EV_BreakPoint( "Measure delay and samples test...\n");

}
#endif

#ifdef  TriggerTesting
TEST(TriggersAtomicSplit)
{
    printf ("\n Triggers atomic split API test...\n");

    SystemTypes systemType = getSystemType();
    PinML       pins("highhvvipins");
    PinM        trigpin("trigpin");

    FloatM2D    measresi(pins.GetNumPins(), 1000);
    FloatM2D    measresv(pins.GetNumPins(), 1000);
    test_values *pvalues;

    VI.Initialize(pins);
    TIME.Wait( 2 msec );

    VI.ForceV           (pins, 0 V);
    VI.Connect          (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate             (pins, VI_GATE_ON);
    VI.SetMeasureDelay  (pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 1000);

    if (systemType == PHX_SYS) {
      SetupEntryObject  ("MySyncTable");
    } else { // systemType = XSERIES_SYS
      UnitTestSetupObjects setupObjects("MySyncTable");
      CHECK(setupObjects.Valid());
    }
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    if (systemType == PHX_SYS) {
      pvalues = FVMVIHighPinsValues_DMDx;
    } else { // systemType = XSERIES_SYS
      pvalues = FVMVIHighPinsValues_XS;
    }

    VI.SetBandwidth (pins, pvalues->bandwidth);
    VI.SetAmmeterCompensation (pins, pvalues->ammeter);

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (pins, pvalues->measIRange);
    VI.SetMeasureVRange (pins, pvalues->measVRange);
    VI.SetClampsI (pins, pvalues->highClamp, pvalues->lowClamp);
    VI.ForceV (pins, pvalues->force, pvalues->forceRange);

    // The following delay is needed because the load current slows down
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.

    TIME.Wait (3 msec);

    // Test start trigger:

    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_START, "MySyncRef1");

    // Need to serialize pins and sites that are on the same board:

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

          VI.ReadMeasureSamples (pins[piter], measval, pvalues->measIExp);
          measresi.SetValue(piter, measval);
          VI.ReadMeasureSamples (pins[piter], measval, pvalues->measVExp);
          measresv.SetValue(piter, measval);

          IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv[ piter ].Slice( 0, 9 ));
          IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n",  FloatS(pvalues->measIExp), measresi[ piter ].Slice( 0, 9 ));
        }
    }
    RunTime.SetActiveSites (saved_sites);
    IO.Print (IO.Stdout, "\n");

    CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
    CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));

    // Test step trigger:

    VI.SetMeasureSamples (pins, 10);
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_STEP, "MySyncRef1");

    // Need to serialize pins and sites that are on the same board:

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

        VI.ReadMeasureSamples (pins[piter], measval, pvalues->measIExp);
        measresi.SetValue(piter, measval);
        VI.ReadMeasureSamples (pins[piter], measval, pvalues->measVExp);
        measresv.SetValue(piter, measval);

        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv[ piter ].Slice( 0, 9 ));
        IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n",  FloatS(pvalues->measIExp), measresi[ piter ].Slice( 0, 9 ));
      }
    }
    RunTime.SetActiveSites (saved_sites);
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    {
      CHECK_CLOSE(pvalues->measIExp, measresi[piter].Slice(0,9), fabs(pvalues->measIExp * pvalues->measIAccuracy));
      CHECK_CLOSE(pvalues->measVExp, measresv[piter].Slice(0,9), fabs((pvalues->measVExp) * pvalues->measVAccuracy));

      if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      {
        CHECK_EQUAL(UTL_FAIL_VALUE, measresi[piter].Slice(10, 999));
        CHECK_EQUAL(UTL_FAIL_VALUE, measresv[piter].Slice(10, 999));
      }
    }

    VI.Gate       (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_STEP);
    SYS.DisconnectSyncRef(trigpin);

    EV_BreakPoint( "Triggers atomic split API test...\n");

}

#if 1
TEST(TriggersCompositeSplit)
{
    printf ("\n Triggers composite split API test...\n");

    SystemTypes systemType = getSystemType();
    PinML       pins("highhvvipins");
    PinM        trigpin("trigpin");

    FloatM2D    measresi(pins.GetNumPins(), 1000);
    FloatM2D    measresv(pins.GetNumPins(), 1000);
    test_values *pvalues;

    VI.Initialize(pins);
    TIME.Wait( 2 msec );

    VI.ForceV           (pins, 0 V);
    VI.Connect          (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate             (pins, VI_GATE_ON);
    VI.SetMeasureDelay  (pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 1000);

    if (systemType == PHX_SYS) {
      SetupEntryObject ("MySyncTable");
    } else { // systemType = XSERIES_SYS
      UnitTestSetupObjects setupObjects("MySyncTable");
      CHECK(setupObjects.Valid());
    }
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    if (systemType == PHX_SYS) {
      pvalues = FVMVIHighPinsValues_DMDx;
    } else { // systemType = XSERIES_SYS
      pvalues = FVMVIHighPinsValues_XS;
    }

    VI.SetBandwidth           (pins, pvalues->bandwidth);
    VI.SetAmmeterCompensation (pins, pvalues->ammeter);

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (pins, pvalues->measIRange);
    VI.SetClampsI       (pins, pvalues->highClamp, pvalues->lowClamp);
    VI.ForceV           (pins, pvalues->force, pvalues->forceRange);

    // The following delay is needed because the load current slows down
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.

    TIME.Wait (6 msec);

    // Test start trigger:

    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_START, "MySyncRef1");

    // Need to serialize pins and sites that are on the same board:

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
        VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measIRange, 1000, 5.04 usec);
        VI.ReadMeasureCount (pins[piter], meascountval, 0);
        CHECK_EQUAL (0, meascountval);

        SYS.GenerateTrigger (trigpin);

        timeoutstatus = VI.Wait (pins[piter]);
        CHECK_EQUAL (false, timeoutstatus);

        VI.ReadMeasureCount (pins[piter], meascountval, 1000);
        CHECK_EQUAL (1000, meascountval);

        VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measVRange, 1000, 5.04 usec);
        SYS.GenerateTrigger (trigpin);

        timeoutstatus = VI.Wait (pins[piter]);
        CHECK_EQUAL (false, timeoutstatus);

        VI.ReadMeasureCount (pins[piter], meascountval, 2000);
        CHECK_EQUAL (2000, meascountval);

        VI.ReadMeasureSamples (pins[piter], measval, pvalues->measIExp);
        measresi.SetValue(piter, measval);

        VI.ReadMeasureSamples (pins[piter], measval, pvalues->measVExp);
        measresv.SetValue(piter, measval);

        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv[ piter ].Slice( 0, 9 ));
        IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n",  FloatS(pvalues->measIExp), measresi[ piter ].Slice( 0, 9 ));
      }
    }
    RunTime.SetActiveSites (saved_sites);
    IO.Print (IO.Stdout, "\n");

    CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
    CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));

    // Test step trigger:

    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_STEP, "MySyncRef1");

    // Need to serialize pins and sites that are on the same board:

    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    {
      for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
      {
        RunTime.SetActiveSites (*siter);
        VI.ClearMeasurements (pins[piter]);
        VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measIRange, 10, 5.04 usec);

        for (int idx = 1; idx <= 10; idx++)
        {
          SYS.GenerateTrigger (trigpin);
          TIME.Wait (5.04 usec);
          VI.ReadMeasureCount (pins[piter], meascountval, idx);
          CHECK_EQUAL (idx, meascountval);
        }

        VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measVRange, 10, 5.04 usec);

        for (int idx = 11; idx <= 20; idx++)
        {
          SYS.GenerateTrigger (trigpin);
          TIME.Wait (5.04 usec);
          VI.ReadMeasureCount (pins[piter], meascountval, idx);
          CHECK_EQUAL (idx, meascountval);
        }

        VI.ReadMeasureSamples (pins[piter], measval, pvalues->measIExp);
        measresi.SetValue(piter, measval);

        VI.ReadMeasureSamples (pins[piter], measval, pvalues->measVExp);
        measresv.SetValue(piter, measval);

        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv[ piter ].Slice( 0, 9 ));
        IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n",  FloatS(pvalues->measIExp), measresi[ piter ].Slice( 0, 9 ));
      }
    }
    RunTime.SetActiveSites (saved_sites);
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    {
      CHECK_CLOSE(pvalues->measIExp, measresi[piter].Slice(0,9), fabs(pvalues->measIExp * pvalues->measIAccuracy));
      CHECK_CLOSE(pvalues->measVExp, measresv[piter].Slice(0,9), fabs((pvalues->measVExp) * pvalues->measVAccuracy));

      if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      {
        CHECK_EQUAL(UTL_FAIL_VALUE, measresi[piter].Slice(10, 999));
        CHECK_EQUAL(UTL_FAIL_VALUE, measresv[piter].Slice(10, 999));
      }
    }

    VI.Gate                     (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect               (pins);
    VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_STEP);
    SYS.DisconnectSyncRef       (trigpin);

    EV_BreakPoint( "Triggers composite split API test...\n");

}
#endif

#if 1
TEST(VDiffTriggersAtomicSplit)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n VDiff triggers atomic split API test...\n");

    SystemTypes systemType = getSystemType();
    PinML       lowpins("lowhvvipins");
    PinML       highpins("highhvvipins");
    PinML       allpins(lowpins+highpins);
    PinM        trigpin("trigpin");
    FloatM2D    measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

    VI.Initialize(allpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate               (allpins, VI_GATE_ON);
    VI.SetMeasureDelay    (lowpins, 5.04 usec);
    VI.SetMeasureSamples  (lowpins, 1000);

    if (systemType == PHX_SYS) {
      SetupEntryObject  ("MySyncTable");
    } else { // systemType = XSERIES_SYS
      UnitTestSetupObjects setupObjects("MySyncTable");
      CHECK(setupObjects.Valid());
    }
    SYS.ConnectSyncRef  (trigpin, "MySyncRef1");

    pvalues = FVMVDiffTestValues;

    VI.SetBandwidth          (allpins, pvalues->bandwidth);
    VI.SetAmmeterCompensation(allpins, pvalues->ammeter);

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (allpins, pvalues->measIRange);
    VI.SetClampsI       (allpins, pvalues->highClamp, pvalues->lowClamp);
    VI.ForceV           (highpins, pvalues->refForce);
    VI.ForceV           (lowpins, pvalues->force, pvalues->forceRange);

    // Test start trigger:

    VI.ConnectMeasureTrigger(lowpins, VI_TRIGGER_START, "MySyncRef1");
    VI.SetMeasureVRange     (lowpins, pvalues->measVRange);

    // Need to serialize pins and sites that are on the same board:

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

        VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measExp);
        measres.SetValue(piter, measval);
      }
    }
    RunTime.SetActiveSites (saved_sites);

    CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);

    // Test step trigger:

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

        VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measExp);
        measres.SetValue(piter, measval);
      }
    }
    RunTime.SetActiveSites (saved_sites);

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    {
      CHECK_CLOSE(pvalues->measExp, measres[piter].Slice(0,9), fabs(pvalues->measExp) * pvalues->measAccuracy);

      if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        CHECK_EQUAL(UTL_FAIL_VALUE, measres[piter].Slice(10, 999));
    }

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
    VI.DisconnectMeasureTrigger (lowpins, VI_TRIGGER_STEP);
    SYS.DisconnectSyncRef(trigpin);

    EV_BreakPoint( "VDiff triggers atomic split API test...\n");

}
#endif

#if 1
TEST(VDiffTriggersComposite)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n VDiff triggers composite API test...\n");

    SystemTypes systemType = getSystemType();
    PinML       lowpins("lowhvvipins");
    PinML       highpins("highhvvipins");
    PinM        trigpin("trigpin");
    PinML       allpins(lowpins+highpins);
    FloatM2D    measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

    VI.Initialize(allpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate               (allpins, VI_GATE_ON);
    VI.SetMeasureDelay    (lowpins, 5.04 usec);
    VI.SetMeasureSamples  (lowpins, 1000);

    if (systemType == PHX_SYS) {
      SetupEntryObject ("MySyncTable");
    } else { // systemType = XSERIES_SYS
      UnitTestSetupObjects setupObjects("MySyncTable");
      CHECK(setupObjects.Valid());
    }
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVDiffTestValues;

    VI.SetBandwidth (allpins, pvalues->bandwidth);
    VI.SetAmmeterCompensation (allpins, pvalues->ammeter);

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (allpins, pvalues->measIRange);
    VI.SetClampsI (allpins, pvalues->highClamp, pvalues->lowClamp);
    VI.ForceV (highpins, pvalues->refForce);
    VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);

    // Test start trigger:

    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_START, "MySyncRef1");

    // Need to serialize pins and sites that are on the same board:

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
        VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, pvalues->measVRange, 1000, 5.04 usec);

        VI.ReadMeasureCount (lowpins[piter], meascountval, 0);
        CHECK_EQUAL (0, meascountval);

        SYS.GenerateTrigger (trigpin);
        timeoutstatus = VI.Wait (lowpins[piter]);
        CHECK_EQUAL (false, timeoutstatus);
        VI.ReadMeasureCount (lowpins[piter], meascountval, 1000);
        CHECK_EQUAL (1000, meascountval);

        VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measExp);
        measres.SetValue(piter, measval);
      }
    }
    RunTime.SetActiveSites (saved_sites);

    CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);

    // Test step trigger:

    VI.SetMeasureSamples (lowpins, 10);
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_STEP, "MySyncRef1");

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    {
      for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
      {
        RunTime.SetActiveSites (*siter);
        VI.ClearMeasurements (lowpins[piter]);
        VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, pvalues->measVRange, 10, 5.04 usec);
        for (int idx = 1; idx <= 10; idx++)
        {
          SYS.GenerateTrigger (trigpin);
          TIME.Wait (5.04 usec);
          VI.ReadMeasureCount (lowpins[piter], meascountval, idx);
          CHECK_EQUAL (idx, meascountval);
        }

        VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measExp);
        measres.SetValue(piter, measval);
      }
    }
    RunTime.SetActiveSites (saved_sites);

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    {
      CHECK_CLOSE(pvalues->measExp, measres[piter].Slice(0,9), fabs(pvalues->measExp) * pvalues->measAccuracy);
      if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      {
        CHECK_EQUAL(UTL_FAIL_VALUE, measres[piter].Slice(10, 999));
      }
    }

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
    VI.DisconnectMeasureTrigger (lowpins, VI_TRIGGER_STEP);
    SYS.DisconnectSyncRef(trigpin);

    EV_BreakPoint( "VDiff triggers composite API test...\n");
}
#endif
#endif

#ifdef  TimeoutTesting
TEST(Timeout)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n Timeout test...\n");

    SystemTypes systemType = getSystemType();
    PinML       lowpins("lowhvvipins");
    PinML       highpins("highhvvipins");
    PinM        trigpin("trigpin");
    PinML       allpins(lowpins+highpins);
    FloatM2D    measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

    pvalues = FVMVDiffTestValues;

    VI.Initialize(allpins);
    TIME.Wait( 2 msec );

    VI.SetBandwidth (allpins, pvalues->bandwidth);
    VI.SetAmmeterCompensation (allpins, pvalues->ammeter);

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate               (allpins, VI_GATE_ON);
    VI.SetMeasureDelay    (lowpins, 5.04 usec);
    VI.SetMeasureSamples  (lowpins, 1000);

    if (systemType == PHX_SYS) {
      SetupEntryObject ("MySyncTable");
    } else { // systemType = XSERIES_SYS
      UnitTestSetupObjects setupObjects("MySyncTable");
      CHECK(setupObjects.Valid());
    }
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (allpins, pvalues->measIRange);
    VI.SetClampsI (allpins, pvalues->highClamp, pvalues->lowClamp);
    VI.ForceV (highpins, pvalues->refForce);
    VI.ForceV (lowpins, pvalues->force, pvalues->forceRange);
    VI.SetTimeout (500 msec);

    // Test start trigger:

    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_START, "MySyncRef1");

    // Need to serialize pins and sites that are on the same board:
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
        VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, pvalues->measVRange, 1000, 5.04 usec);
        TIME.StartTimer();

        timeoutstatus = VI.Wait (lowpins[piter]);
        if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()) {
          CHECK(TIME.StopTimer() > 500 msec);
          CHECK_EQUAL (true, timeoutstatus);
        } else {
          CHECK_EQUAL (false, timeoutstatus);
        }

        VI.ReadMeasureSamples (lowpins[piter], measval, UTL_FAIL_VALUE);
        measres.SetValue(piter, measval);
      }
    }
    RunTime.SetActiveSites (saved_sites);
    CHECK_EQUAL(UTL_FAIL_VALUE, measres);

    VI.ClearMeasurements        (allpins);
    VI.Gate                     (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV                   (allpins, 0 V);
    VI.DisconnectMeasureTrigger (lowpins, VI_TRIGGER_START);
    VI.Disconnect               (lowpins);
    VI.SetTimeout               (1 sec);
    SYS.DisconnectSyncRef       (trigpin);

    EV_BreakPoint( "Timeout test...\n");

}
#endif

#ifdef  SerialTesting
#if 1
TEST(SerialAverageAtomic)
{
    printf ("\n Serial average atomic API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    FloatM1D    measresv;
    FloatM1D    measresi;
    PinML       highpins("highhvvipins");

    test_values localValues_DMDx = { 7.000,   10, 0.03,   -0.03,  10.0, 0.10,  7.0000, ACC2, 0.0175, ACC2, 6e3, true };
    test_values localValues_XS   = { 5.4000,  10, 0.01,   -0.01,  10.0, 0.10,  5.4000, ACC2, 0.0036, ACC3, 6e3, true };

    test_values *pvalues = &localValues_DMDx;
    if (systemType == XSERIES_SYS) {
      pvalues = &localValues_XS;
    }

    VI.Initialize(highpins);
    TIME.Wait( 2 msec );

    VI.ForceV           (highpins, 0 V);
    VI.Connect          (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate             (highpins, VI_GATE_ON);
    VI.SetMeasureDelay  (highpins, 5.04 usec);
    VI.SetMeasureSamples(highpins, 10);
    VI.SetMeasureMethod (MEASURE_SERIAL);
//    VI.SetMeasureMethod (MEASURE_PARALLEL);

    VI.SetBandwidth          (highpins, pvalues->bandwidth);
    VI.SetAmmeterCompensation(highpins, pvalues->ammeter);
    VI.ClearMeasurements     (highpins);

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (highpins, pvalues->measIRange);
    VI.SetMeasureVRange (highpins, pvalues->measVRange);
    VI.SetClampsI       (highpins, pvalues->highClamp, pvalues->lowClamp);
    VI.ForceV           (highpins, pvalues->force, pvalues->forceRange);

    // The following delay is needed because the load current slows down
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.

    TIME.Wait (3 msec);

    VI.MeasureIAverage (highpins, measresi, pvalues->measIExp);
    VI.MeasureVAverage (highpins, measresv, pvalues->measVExp);

    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv);
    IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(pvalues->measIExp), measresi);

    VI.MeasureIAverage (highpins, measresi, pvalues->measIExp);
    VI.MeasureVAverage (highpins, measresv, pvalues->measVExp);

    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv);
    IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(pvalues->measIExp), measresi);

    VI.MeasureIAverage (highpins, measresi, pvalues->measIExp);
    VI.MeasureVAverage (highpins, measresv, pvalues->measVExp);

    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv);
    IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(pvalues->measIExp), measresi);

    VI.MeasureIAverage (highpins, measresi, pvalues->measIExp);
    VI.MeasureVAverage (highpins, measresv, pvalues->measVExp);

    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv);
    IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(pvalues->measIExp), measresi);

    CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));
    CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));

    VI.Gate             (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect       (highpins);
    VI.SetMeasureMethod (MEASURE_PARALLEL);

    EV_BreakPoint( "Serial average atomic API test...\n");

}
#endif

#if 1
TEST(SerialSamplesAtomic)
{
    printf ("\n Serial samples atomic API test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    FloatM2D    measresv;
    FloatM2D    measresi;
    PinML       highpins("highhvvipins");

    test_values localValues_DMDx = { 7.000,   10, 0.03,   -0.03,  10.0, 0.10,  7.0000, ACC2, 0.0175, ACC2, 6e3, true };
    test_values localValues_XS   = { 5.4000,  10, 0.01,   -0.01,  10.0, 0.10,  5.4000, ACC2, 0.0036, ACC3, 6e3, true };

    test_values *pvalues = &localValues_DMDx;
    if (systemType == XSERIES_SYS) {
      pvalues = &localValues_XS;
    }

    VI.Initialize(highpins);
    TIME.Wait( 2 msec );

    VI.ForceV           (highpins, 0 V);
    VI.Connect          (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate             (highpins, VI_GATE_ON);
    VI.SetMeasureDelay  (highpins, 5.04 usec);
    VI.SetMeasureSamples(highpins, 10);
    VI.SetMeasureMethod (MEASURE_SERIAL);

//    pvalues = FVMVIHighPinsValues;

    VI.SetBandwidth          (highpins, pvalues->bandwidth);
    VI.SetAmmeterCompensation(highpins, pvalues->ammeter);
    VI.ClearMeasurements     (highpins);

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (highpins, pvalues->measIRange);
    VI.SetMeasureVRange (highpins, pvalues->measVRange);
    VI.SetClampsI       (highpins, pvalues->highClamp, pvalues->lowClamp);
    VI.ForceV           (highpins, pvalues->force, pvalues->forceRange);

    // The following delay is needed because the load current slows down
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.

    TIME.Wait (3 msec);

    VI.MeasureISamples (highpins, measresi, pvalues->measIExp);
    VI.MeasureVSamples (highpins, measresv, pvalues->measVExp);

    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V  :: ", FloatS(pvalues->measVExp), measresv);
    IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n",  FloatS(pvalues->measIExp), measresi);

    CHECK_CLOSE(pvalues->measIExp, measresi, fabs(pvalues->measIExp * pvalues->measIAccuracy));
    CHECK_CLOSE(pvalues->measVExp, measresv, fabs((pvalues->measVExp) * pvalues->measVAccuracy));

    VI.Gate             (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect       (highpins);
    VI.SetMeasureMethod (MEASURE_PARALLEL);

    EV_BreakPoint( "Serial samples atomic API test...\n");

}
#endif

#if 1
TEST(VDiffSerialAverageAtomic)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n VDiff serial average atomic API test...\n");

    int         idx;
    FloatM1D    measres;
    PinML       lowpins("lowhvvipins");
    PinML       highpins("highhvvipins");
    PinML       allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize(allpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate             (allpins, VI_GATE_ON);
    VI.SetMeasureDelay  (lowpins, 5.04 usec);
    VI.SetMeasureSamples(lowpins, 1);
    VI.SetMeasureMethod (MEASURE_SERIAL);

    pvalues = FVMVDiffTestValues;

    VI.SetBandwidth           (allpins, pvalues->bandwidth);
    VI.SetAmmeterCompensation (allpins, pvalues->ammeter);

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (allpins, pvalues->measIRange);
    VI.SetClampsI       (allpins, pvalues->highClamp, pvalues->lowClamp);
    VI.ForceV           (highpins, pvalues->refForce);
    VI.ForceV           (lowpins, pvalues->force, pvalues->forceRange);
    VI.SetMeasureVRange (lowpins, pvalues->measVRange);

    VI.MeasureVdiffAverage (lowpins, highpins, measres, pvalues->measExp);
    CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);
    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(pvalues->measExp), measres);

    VI.Gate             (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV           (allpins, 0 V);
    VI.SetMeasureMethod (MEASURE_PARALLEL);

    EV_BreakPoint( "VDiff serial average atomic API test...\n");

}
#endif

#if 1
TEST(VDiffSerialSamplesAtomic)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
**********************************************************************************/
{
    printf ("\n VDiff serial samples atomic API test...\n");

    int         idx;
    FloatM2D    measres;
    PinML       lowpins("lowhvvipins");
    PinML       highpins("highhvvipins");
    PinML       allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize(allpins);
    TIME.Wait( 2 msec );

    VI.ForceV  (allpins, 0 V);

    /////////////////////////////////////////////

    VI.Disconnect (allpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////

    VI.Gate             (allpins, VI_GATE_ON);
    VI.SetMeasureDelay  (lowpins, 5.04 usec);
    VI.SetMeasureSamples(lowpins, 10);
    VI.SetMeasureMethod (MEASURE_SERIAL);

    pvalues = FVMVDiffTestValues;

    VI.SetBandwidth           (allpins, pvalues->bandwidth);
    VI.SetAmmeterCompensation (allpins, pvalues->ammeter);

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (allpins, pvalues->measIRange);
    VI.SetClampsI       (allpins, pvalues->highClamp, pvalues->lowClamp);
    VI.ForceV           (highpins, pvalues->refForce);
    VI.ForceV           (lowpins, pvalues->force, pvalues->forceRange);

    VI.SetMeasureVRange     (lowpins, pvalues->measVRange);
    VI.MeasureVdiffSamples  (lowpins, highpins, measres, pvalues->measExp);
    CHECK_CLOSE(pvalues->measExp, measres, fabs(pvalues->measExp) * pvalues->measAccuracy);

    VI.Gate             (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV           (allpins, 0 V);
    VI.SetMeasureMethod (MEASURE_PARALLEL);

    EV_BreakPoint( "VDiff serial samples atomic API test...\n");

}
#endif
#endif

#ifdef  SwitchModeTesting
TEST(SwitchMode)
{
    PinML lowpins ("lowhvvipins");
    double time_gate_off, time_gate_on_auto, time_gate_on_hot;

    printf ("\n Connection switch mode test...\n");

    VI.Initialize (lowpins);
    TIME.Wait     (2 msec);
    VI.ForceV     (lowpins, 0 V);
    VI.Disconnect (lowpins);

    // Connection when gate off and auto switch mode
    VI.SetSwitchMode  (lowpins, VI_SWITCH_AUTO);
    VI.Gate           (lowpins, VI_GATE_OFF_LOZ);
    TIME.Wait         (1 msec);
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(lowpins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState (lowpins));
    TIME.StartTimer();
    VI.Connect  (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    TIME.Wait   (0.0);
    time_gate_off = TIME.StopTimer();
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState (lowpins));
    TIME.Wait     (2 msec);
    VI.Disconnect (lowpins);
    TIME.Wait     (2 msec);

    // Connection when gate on and auto switch mode
    VI.Gate   (lowpins, VI_GATE_ON);
    TIME.Wait (1 msec);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (lowpins));
    TIME.StartTimer();
    VI.Connect  (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    TIME.Wait   (0.0);
    time_gate_on_auto = TIME.StopTimer();
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (lowpins));
    TIME.Wait     (2 msec);
    VI.Disconnect (lowpins);
    TIME.Wait     (2 msec);

    // Connection when gate on and hot switch mode
    VI.SetSwitchMode  (lowpins, VI_SWITCH_HOT);
    VI.Gate           (lowpins, VI_GATE_ON);
    TIME.Wait         (1 msec);
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(lowpins));
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (lowpins));
    TIME.StartTimer();
    VI.Connect  (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    TIME.Wait   (0.0);
    time_gate_on_hot = TIME.StopTimer();
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (lowpins));
    TIME.Wait         (2 msec);
    VI.Disconnect     (lowpins);
    VI.Gate           (lowpins, VI_GATE_OFF_LOZ);
    VI.SetSwitchMode  (lowpins, VI_SWITCH_AUTO);

    // Check measured times
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
    {
      CHECK((time_gate_on_auto - time_gate_off) > 2 msec);
      CHECK((time_gate_on_auto - time_gate_on_hot) > 2 msec);
    }
    IO.Print (IO.Stdout,
        " The Connection time when: Gate off: %8.3f mS , Gate On and Auto switch mode: %8.3f mS , Gate On and Hot switch mode: %8.3f mS\n",
        FloatS(time_gate_off * 1000), FloatS(time_gate_on_auto * 1000), FloatS(time_gate_on_hot * 1000));

    EV_BreakPoint ("Connection switch mode test\n");
}
#endif

#ifdef  VMTesting
TEST(VM)
{
    printf ("\n VM  test...\n");

#if 1

    int         idx;
    FloatM1D    measres;
    PinML       lowpins ("lowhvvipins");
    PinML       highpins ("highhvvipins");

    VI.ForceV       (lowpins + highpins, 0 V);
    VI.Gate         (highpins, VI_GATE_OFF_LOZ);
    VI.Gate         (lowpins,  VI_GATE_ON);

    VI.ConnectDZ    (lowpins,  VI_MODE_REMOTE );
    VI.ConnectDZ    (highpins, VI_MODE_REMOTE );

    VI.Connect      (lowpins,  VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect      (highpins, VI_TO_DUT, VI_MODE_VM);

    VI.SetMeasureSamples(highpins, 1);

//    EV_BreakPoint( "VM  test...\n");

    VI.SetBandwidth          (lowpins + highpins, 10e3);
    VI.SetAmmeterCompensation(lowpins + highpins, false);

//    EV_BreakPoint( "VM  test...\n");

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange (lowpins, 5 mA);
    VI.SetClampsI       (lowpins, 5 mA, -5 mA);
    VI.ForceV           (lowpins, 5 V);

    EV_BreakPoint( "VM  test...\n");

    VI.SetMeasureVRange (highpins, 10 V);
    double vexp = 5.0 V / (2 * 3900 + 470) * (3900 + 470);
    VI.MeasureVAverage (highpins, measres, vexp);

    IO.Print (IO.Stdout, " Exp: %.3f V, Meas: %.3f V\n", FloatS(vexp), measres);
    CHECK_CLOSE(vexp, measres, vexp * ACC2);

    EV_BreakPoint( " VM  test...\n");

    VI.SetMeasureVRange (lowpins, 3 V);
    VI.MeasureVAverage (lowpins, measres, vexp);

    IO.Print (IO.Stdout, " Exp: %.3f V, Meas: %.3f V\n", FloatS(vexp), measres);
    CHECK_CLOSE(vexp, measres, vexp * ACC2);

    EV_BreakPoint( " VM  test...\n");

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV     (lowpins, 0 V);
    VI.Disconnect (lowpins + highpins);

#else

    int         idx;
    FloatM1D    measres;
    PinML       allhvvipins ("allhvvipins");

    VI.ForceV   ( allhvvipins, 0 V);
    VI.Gate     ( allhvvipins, VI_GATE_OFF_LOZ );
    VI.ConnectDZ( allhvvipins, VI_MODE_LOCAL );
    VI.Connect  ( allhvvipins, VI_TO_DUT, VI_MODE_VM );

    VI.SetMeasureSamples      (allhvvipins, 8 );
    VI.SetBandwidth           (allhvvipins, 6e3);
    VI.SetAmmeterCompensation (allhvvipins, false);

    // The I range is needed here for the correct settling time calculation:

    VI.SetMeasureIRange( allhvvipins, 5 mA );
    VI.SetClampsI      ( allhvvipins, 5 mA, -5 mA );
    VI.SetMeasureVRange( allhvvipins, 3 V );

    VI.MeasureVAverage ( allhvvipins, measres, 0.0 );
    IO.Print (IO.Stdout, " Vout Meas: %8.3f V\n", measres);

    CHECK( measres < 1.0e-2 );

    VI.MeasureVAverage ( allhvvipins, measres, 0.0 );
    IO.Print (IO.Stdout, " Vout Meas: %8.3f V\n", measres);

    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()) {
      CHECK( measres > 3.0e-1 );
    }

    VI.Gate       (allhvvipins, VI_GATE_OFF_LOZ);
    VI.ForceV     (allhvvipins, 0 V);
    VI.Disconnect (allhvvipins);

#endif

    EV_BreakPoint( " VM  test...\n");

}
#endif

TEST(VMConnection)
{
    printf ("\n VM Connection mode test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    FloatM1D    measres;
    PinM        pin_vm ("pin1");

    EV_BreakPoint( "VM Connection mode test...\n");

    VI.Connect  (pin_vm, VI_TO_DUT, VI_MODE_VM);
    if (systemType == PHX_SYS) {
      VI.Force    (pin_vm, VI_FORCE_I, 0.0002, 0.0005, 5, 2, 0.0, UTL_VOID);
    } else { // systemType = XSERIES_SYS
      VI.Force (pin_vm, VI_FORCE_I, 300e-6, 400e-6, 1.6, 1.6, 0.0, UTL_VOID);
    }

    VI.Gate (pin_vm, VI_GATE_ON);
    TIME.Wait(0.5);

    FloatM1D ResultArray;
    VI.ClearMeasurements (pin_vm);

    if (systemType == PHX_SYS) {

      VI.SetMeasureVRange (pin_vm, 5);
      VI.SetMeasureSamples (pin_vm, 4096 );
      VI.SetMeasureDelay (pin_vm, 10e-6 );
      VI.MeasureVSamples (pin_vm, ResultArray, 2.732);
      CHECK_CLOSE(3, ResultArray, 2.732 * ACC3); // take into account the voltage clamp offset: 1.6% of value + 0.7% of 100.0V = 0.732V

    } else { // systemType = XSERIES_SYS

      VI.SetMeasureVRange (pin_vm, 2.5);
      VI.SetMeasureSamples (pin_vm, 4096 );
      VI.SetMeasureDelay (pin_vm, 10*1.0e-6 );
      VI.MeasureVSamples (pin_vm, ResultArray, 0.6);
      CHECK_CLOSE(0.63, ResultArray, 0.63 * ACC2);

    }

    VI.Gate (pin_vm,VI_GATE_OFF_LOZ);
    VI.ForceV (pin_vm, 0 V);
    VI.Disconnect (pin_vm);

    EV_BreakPoint( "VM Connection mode test...\n");
}

#ifdef  ABUSTesting
TEST(ABUSConnection)
{
    printf ("\n Testing ABUS connection...\n");
    printf ("\n  ###  NOTE : This MIGHT need 'setenv LTX_GPIB_OPTIONS ignore_build_config' if run from a view!\n\n");

    SystemTypes systemType = getSystemType();
    PinM        hvvipin        ("pin3");
    PinM        hvvi2pin       ("pin4");
    PinM        hvviABUSpin    ("pin1");
    PinM        hvvi2ABUSpin   ("pin2");
    PinM        dvmpin         ("dvmpin");

    VI.Initialize(hvvipin);
    TIME.Wait( 2 msec );

    // Setup source:

    PinML vsrcpins = PinML(hvvipin) + hvviABUSpin;
    VI.ForceV                 (vsrcpins,  0 V);
    VI.SetBandwidth           (vsrcpins,  6e3);
    VI.SetAmmeterCompensation (vsrcpins,  false);

    VI.SetMeasureIRange      (hvvipin,      5 mA);
    VI.SetClampsI            (hvvipin,      5 mA);
    VI.SetMeasureIRange      (hvviABUSpin, 50 uA);
    VI.SetClampsI            (hvviABUSpin, 50 uA);
    VI.Gate                  (vsrcpins, VI_GATE_ON);
    VI.ForceV                (hvvipin,      5 V);

    PinML isrcpins = PinML(hvvi2pin) + hvvi2ABUSpin;
    VI.SetClampsV            (isrcpins, 6 V, -2 V);
    VI.ForceI                (hvvi2pin, 1 mA);
    VI.ForceI                (hvvi2ABUSpin, 20 uA);
    VI.Gate                  (isrcpins, VI_GATE_ON);

    // Setup measure

    DMM.Initialize        (dvmpin);
    DMM.SetMeasureMode    (dvmpin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples (dvmpin, 10);

    Sites saved_sites = ActiveSites;
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
    {
      RunTime.SetActiveSites (*siter);

    // Connect cal bus - pin to DVM --------------------------------------

      SYS.Connect (hvvipin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
      dvmpin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);

      VIConnectPathM connect_path = VI.GetConnectPath (hvvipin);
      CHECK_EQUAL(VI_TO_ABUS, connect_path);
      VIConnectModeM connect_mode = VI.GetConnectMode (hvvipin);
      CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
      connect_mode = VI.GetConnectDZMode (hvvipin);
      CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

    // Do a DVM measure:

      FloatM res;
      DMM.Measure (dvmpin, 6.0 V, 0.0001 V, res, 5 V);
      CHECK_CLOSE (5 V, res, 5 V * ACC2);
      IO.Print (IO.Stdout, " V Exp: %8.4f V,   Meas: %8.4f V\n", FloatS(5 V), res);

      SYS.Disconnect (hvvipin, dvmpin);
      connect_path = VI.GetConnectPath (hvvipin);
      CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
      connect_mode = VI.GetConnectDZMode (hvvipin);
      CHECK_EQUAL(VI_MODE_REMOTE, connect_mode);

    // Measure disconnected:

//      DMM.Measure (dvmpin, 1 V, 0.0001 V, res, 0 V);
//      CHECK_CLOSE (0 V, res, 0.2 V);
//      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(0 V), res);

    // Cal bus: pin to pin local ----------------------------------------

      SYS.Connect (hvvipin,   SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
      hvvi2pin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

      connect_path = VI.GetConnectPath (hvvipin);
      CHECK_EQUAL(VI_TO_ABUS, connect_path);
      connect_mode = VI.GetConnectMode (hvvipin);
      CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

      connect_path = VI.GetConnectPath (hvvi2pin);
      CHECK_EQUAL(VI_TO_ABUS, connect_path);
      connect_mode = VI.GetConnectMode (hvvi2pin);
      CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

      TIME.Wait( 10 msec );

    // Do a measure:

      VI.StartMeasure       (hvvipin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 mA, 1, 5.04 usec);
      VI.ReadMeasureAverage (hvvipin, res, -1 mA);
      CHECK_CLOSE (-1 mA, res, 1 mA * ACC2);
      IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(-1 mA), res);

      VI.Gate        (PinML(hvvi2pin)+hvvipin, VI_GATE_OFF_LOZ);
      SYS.Disconnect (hvvipin, hvvi2pin);

      connect_path = VI.GetConnectPath (hvvipin);
      CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
      connect_path = VI.GetConnectPath (hvvi2pin);
      CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
      VI.ClearMeasurements (hvvipin);

    // ABUS bus: pin to pin local ---------------------------------------

      SYS.Connect (hvviABUSpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                   hvvi2ABUSpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

      connect_path = VI.GetConnectPath (hvviABUSpin);
      CHECK_EQUAL(VI_TO_ABUS, connect_path);
      connect_mode = VI.GetConnectMode (hvviABUSpin);
      CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

      connect_path = VI.GetConnectPath (hvvi2ABUSpin);
      CHECK_EQUAL(VI_TO_ABUS, connect_path);
      connect_mode = VI.GetConnectMode (hvvi2ABUSpin);
      CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

      TIME.Wait( 5 msec );

    // Do a measure:

      VI.StartMeasure       (hvviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50 uA, 1, 5.04 usec);
      VI.ReadMeasureAverage (hvviABUSpin, res, -20 uA);
      CHECK_CLOSE (-20 uA, res, 20 uA * ACC3);
      IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(-20 uA), res);

      SYS.Disconnect (hvviABUSpin, hvvi2ABUSpin);

      connect_path = VI.GetConnectPath (hvviABUSpin);
      CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
      connect_path = VI.GetConnectPath (hvvi2ABUSpin);
      CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);

    // Measure disconnected:

      VI.StartMeasure       (hvviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50 uA, 1, 5.04 usec);
      VI.ReadMeasureAverage (hvviABUSpin, res, 0 mA);
      CHECK_CLOSE (0 mA, res, 0.2 mA);
      IO.Print (IO.Stdout, " I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(0 mA), res);
    }
    RunTime.SetActiveSites (saved_sites);

    if (systemType == PHX_SYS) {
      VI.Gate (vsrcpins, VI_GATE_OFF_LOZ);
      VI.Gate (isrcpins, VI_GATE_OFF_LOZ);
    }

    EV_BreakPoint( " Testing ABUS connection...\n");

}
#endif

#ifdef  SequenceTesting

TEST(FVMVSequence)
/**********************************************************************************
** This test should run DISCONNECTED, because it will otherwise blow up the      **
** chicklet resistors.                                                           **
** This test should have no settling delays, i.e should rely on the built-in     **
** delay. It varies the current ranges because the posted delays depend on that. **
**********************************************************************************/
{
    printf ("\n FVMV sequence test...\n");

    SystemTypes systemType = getSystemType();
    int         idx;
    PinML       lowpins("lowhvvipins");
    FloatM1D    measres(lowpins.GetNumPins());

    VI.Initialize( lowpins );
    TIME.Wait( 2 msec );

    VI.SetBandwidth           (lowpins, 10e3);
    VI.SetAmmeterCompensation (lowpins, false);

    VI.SetMeasureIRange ( lowpins, 5 mA );
    VI.SetMeasureVRange ( lowpins, 10 V );
    VI.SetMeasureDelay  ( lowpins, 5.04 usec );
    VI.SetMeasureSamples( lowpins, 1);
    VI.SetClampsI       ( lowpins, 5 mA );
    VI.SetClampsV       ( lowpins, 10 V, -10 V );
    VI.ForceV           ( lowpins, 0 V );
    /////////////////////////////////////////////

    VI.Disconnect       (lowpins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE CHICKLET!

    /////////////////////////////////////////////
    VI.Gate             ( lowpins, VI_GATE_ON );

    VI.ClearMeasurements (lowpins);
    Sites saved_sites = ActiveSites;

    if (systemType == PHX_SYS) {
      SEQ.SetTimeout (0.5);
    }

    SEQ.BeginRecording ("Ramp");

    double fv;
    if (systemType == PHX_SYS) {
      for (fv = -1.5 V; fv <= 7.5 V; fv += 0.5 V)
      {
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
          for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
          {
            RunTime.SetActiveSites (*siter);
            VI.ForceV (lowpins[piter], fv);

            SEQ.Wait  (100.0 usec);   //  doesn't belong here
            SEQ.Wait  (6.0 msec);     //  doesn't belong here

            VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);
            SEQ.Wait  (5.04 usec);    //  Wait for the ADC:
          }
        }
      }
    } else { // systemType = XSERIES_SYS
      for (fv = -1.75 V; fv <= 7.75 V; fv += 0.25 V)
      {
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
          for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
            {
              RunTime.SetActiveSites (*siter);
              VI.ForceV (lowpins[piter], fv);

              SEQ.Wait  (100.0 usec);   //  doesn't belong here
              SEQ.Wait  (20.0 msec);    //  doesn't belong here

              VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);
              SEQ.Wait  (5.04 usec);    //  Wait for the ADC:
            }
        }
      }
    }

    SEQ.EndRecording();
    RunTime.SetActiveSites (saved_sites);

    // Check the cache before the execution:

    FloatM1D force = VI.GetForceV (lowpins);
    CHECK_EQUAL(0 V, force);

    // Execute the sequence:

    SEQ.Start("Ramp");
    SEQ.Wait();

    // Check if the cache has been updated with the last value of the ramp:

    force = VI.GetForceV (lowpins);

    if (systemType == PHX_SYS) {
      CHECK_CLOSE( 7.50 V, force, 0.005 );

      // Read and test the measurements:

      for (fv = -1.5 V; fv <= 7.5 V; fv += 0.5 V)
      {
        VI.ReadMeasureAverage (lowpins, measres, fv);

        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(fv), measres);
        CHECK_CLOSE (fv, measres, fabs( fv * ACC1 ) + 0.05 );
      }
    } else { // systemType = XSERIES_SYS
      CHECK_CLOSE( 7.750 V, force, 0.005 );

      // Read and test the measurements:

      for (fv = -1.75 V; fv <= 7.75 V; fv += 0.25 V)
      {
        VI.ReadMeasureAverage (lowpins, measres, fv);

        IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS(fv), measres);
        CHECK_CLOSE (fv, measres, fabs( fv * ACC1 ) + 0.05 );
      }
    }

    // Clean up:

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV     (lowpins, 0.0 );
    VI.Disconnect (lowpins);

    EV_BreakPoint( "FVMV sequence test...\n");
}
#endif

#ifdef  DCTestTesting
TEST( FVMVDCtest )
{
    printf ( "\n FVMV DC test...\n" );

    SystemTypes systemType = getSystemType();
    PinML       dcPins( "pin1+pin3" );
    int         num_pins = dcPins.GetNumPins();

    VI.Initialize( dcPins );
    TIME.Wait( 2 msec );

    // Setup an initial condition

    VI.ConnectDZ        ( dcPins, VI_MODE_LOCAL);
    if (systemType == PHX_SYS) {
      VI.SetMeasureIRange ( dcPins, 50 mA );
    } else { // systemType = XSERIES_SYS
      VI.SetMeasureIRange ( dcPins, 5 mA );
    }
    VI.ForceV           ( dcPins, 0 V );
    VI.Connect          ( dcPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate             ( dcPins, VI_GATE_ON );
    if (systemType == PHX_SYS) {
      DCTEST.Setup        ( dcPins, VI_FORCE_V, 5 V, 10 V, VI_MEASURE_V, 10 V, 50 mA, -50 mA, 5 V * (1 + ACC2), 5 V * (1 - ACC2) );
    } else { // systemType = XSERIES_SYS
      DCTEST.Setup        ( dcPins, VI_FORCE_V, 5 V, 10 V, VI_MEASURE_V, 10 V,  5 mA,  -5 mA, 5 V * (1 + ACC2), 5 V * (1 - ACC2) );
    }

    // Test parallel:

    FloatM1D measurements;
    DCTEST.Measure ( dcPins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 10 msec, 0.4 msec, 1, measurements, 5 V );

    IO.Print ( IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS( 5 V ), measurements );
    IO.Print ( IO.Stdout, "            High Limits: %8.3f\n", DCTEST.GetHighLimits( dcPins ) );
    IO.Print ( IO.Stdout, "            Low  Limits: %8.3f\n", DCTEST.GetLowLimits( dcPins ) );
    CHECK( measurements > DCTEST.GetLowLimits( dcPins ) && measurements < DCTEST.GetHighLimits( dcPins ) );

    // Test serial:

    DCTEST.Measure ( dcPins, MEASURE_SERIAL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10 msec, 0.4 msec, 1, measurements, 5 V );

    IO.Print ( IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n", FloatS( 5 V ), measurements );
    IO.Print ( IO.Stdout, "            High Limits: %8.3f\n", DCTEST.GetHighLimits( dcPins ) );
    IO.Print ( IO.Stdout, "            Low  Limits: %8.3f\n", DCTEST.GetLowLimits( dcPins ) );
    CHECK( measurements > DCTEST.GetLowLimits( dcPins ) && measurements < DCTEST.GetHighLimits( dcPins ) );

    VI.ConnectDZ  ( dcPins, VI_MODE_REMOTE);
    VI.Gate       ( dcPins, VI_GATE_OFF_LOZ );
    VI.Disconnect ( dcPins );

    // Test the info structure parameters:

    DCTESTInfoStruct info = DCTEST.GetInfo ( dcPins );
    CHECK_EQUAL( VI_RESOURCE_LOCAL,     info.ResourceTypes );
    CHECK_EQUAL( VI_FORCE_V,            info.ForceTypes );
    CHECK_EQUAL( VI_MEASURE_V,          info.MeasureTypes );
    CHECK_EQUAL( VI_NO_BREAK,           info.Sequence );
    CHECK_CLOSE(   5 V,   info.ForceValues,    1 uV );
    CHECK_CLOSE(  10 V,   info.ForceRanges,    1 uV );
    CHECK_CLOSE(  10 V,   info.MeasureRanges,  1 uV );
    if (systemType == PHX_SYS) {
      CHECK_CLOSE( -50 mA,  info.ClampMinValues, 1 uA );
      CHECK_CLOSE(  50 mA,  info.ClampMaxValues, 1 uA );
    } else { // systemType = XSERIES_SYS
      CHECK_CLOSE(  -5 mA,  info.ClampMinValues, 1 uA );
      CHECK_CLOSE(   5 mA,  info.ClampMaxValues, 1 uA );
    }
    CHECK_CLOSE(  10 msec,info.SettlingDelay,  1 usec );
    CHECK      ( info.MeasureDelays >= 0 );

#ifdef DebugMode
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
#endif

    EV_BreakPoint( "FVMV DC test...\n" );
}
#endif

#ifdef  RippleTesting
TEST(RippleTest)
{
    printf ("\n Ripple tests ...\n\n");

    SystemTypes systemType = getSystemType();

  if (systemType == PHX_SYS) {

    PinML       lowpins( "lowhvvipins" );
    PinM        hvviPin( "pin1" );
    PinM        dspPin ( "dspPin" );
    PinM        dspPin2( "dspPin2" );

    FloatM      Rslt;
    FloatM      RsltSim;
    FloatM1D    measres;
    FloatM1D    measOffset5;
    FloatM1D    measOffset50;

    VIRippleConnectPathM    RipplePath;
    VIRippleModeM           RippleMode;
    FloatM                  RippleGain;
    FloatM                  ForceRange;
    VIMeasureTypeM          MeasureType;

    float outVals[] = { 0.0, 0.2, 0.4, 0.6, 0.8, 0.6, 0.4, 0.2, 0.0, -0.2, -0.4, -0.6, -0.8, -0.6, -0.4, -0.2, 0.0 };
    int   numVals = sizeof( outVals ) / sizeof( outVals[ 0 ] );
    int   idx;
    float expValue, outValue;

    //============================//
    //    Ripple Test via ABUS    //
    //============================//
  #ifdef  RippleTestingViaABUS
    printf (" Ripple tests via ABUS ...\n\n");

    VI.Initialize       (lowpins);
    VI.Disconnect       (lowpins);
    VI.DisconnectRipple (lowpins);
    TIME.Wait           (10 msec);
    EV_BreakPoint(" Initialized ...\n");

    VI.Gate             (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay  (lowpins, 5.04 usec);
    VI.SetMeasureSamples(lowpins, 1);

    SYS.Connect( dspPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF,
                hvviPin, SYS_PATH_RIPPLE,     SYS_VI_MODE_DIFF );

    DSP.SetResolution    (dspPin, DSP_RESOLUTION_HS);
    DSP.SetOffsetMode    (dspPin, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput(dspPin, 0 V);

    VI.SetBandwidth           (hvviPin, 5300 );
    VI.SetAmmeterCompensation (hvviPin, false );

    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (hvviPin, 0.05 );
    VI.SetRippleGain    (hvviPin, 50.0);
    VI.ConnectRipple    (hvviPin, VI_RIPPLE_TO_ABUS_DIFF,  VI_RIPPLE_INVERTED);
    VI.SetClampsI       (hvviPin, 0.05, -0.05 );
    VI.ForceV           (hvviPin, 0 V, 50.0 V );
    VI.SetMeasureVRange (hvviPin, 50.0 V );
    TIME.Wait( 6.0 msec );

    EV_BreakPoint( " SYS, DSP and VI setup  " );

    VI.MeasureVAverage (hvviPin, measres, 0.0);

    CHECK_CLOSE( 0 mV, measres, 0.75 );
    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  FloatS( 0 mV ), measres);

    printf( "\n ABUS Diff Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = -outValue * 50;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n ABUS Diff Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = -outValue * 5;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 5.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n ABUS Diff Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = -outValue * 50;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    printf( "\n ABUS Diff Non-Inverted : Ripple gain = 50.0\n" );
    VI.ConnectRipple  (hvviPin, VI_RIPPLE_TO_ABUS_DIFF,  VI_RIPPLE_NONINVERTED);
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = outValue * 50;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n ABUS Diff Non-Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = outValue * 5;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 5.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n ABUS Diff Non-Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = outValue * 50;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    printf( "\n ABUS SE Inverted : Ripple gain = 50.0\n" );
    VI.ConnectRipple  (hvviPin, VI_RIPPLE_TO_ABUS,  VI_RIPPLE_INVERTED);
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = outValue * 100;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n ABUS SE Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = outValue * 10;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 5.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n ABUS SE Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = outValue * 100;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    printf( "\n ABUS SE Non-Inverted : Ripple gain = 50.0\n" );
    VI.ConnectRipple  (hvviPin, VI_RIPPLE_TO_ABUS,  VI_RIPPLE_NONINVERTED);
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = -outValue * 100;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n ABUS SE Non-Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = -outValue * 10;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 5.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n ABUS SE Non-Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = -outValue * 100;
      DSP.SetStaticDCOutput(dspPin, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    DSP.SetStaticDCOutput(dspPin, 0 mV);
    TIME.Wait( 6.0 msec );
    VI.MeasureVAverage (hvviPin, measres, 0.0 );

    CHECK_CLOSE( 0 mV, measres, 0.75 );
    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  FloatS( 0 mV ), measres);
    printf( "\n" );

    VI.Gate         (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV       (hvviPin, 0 V);
    SYS.Disconnect  ( dspPin, hvviPin );

  #else
    printf (" *** Skipping Ripple tests via ABUS ***\n\n");
  #endif

    //===========================//
    //    Ripple Test via DUT    //
    //===========================//
  #ifdef  RippleTestingViaDUT
    printf (" Ripple tests via DUT ...\n\n");

    VI.Initialize       (lowpins);
    VI.Disconnect       (lowpins);
    VI.DisconnectRipple (lowpins);
    TIME.Wait           (10 msec);
    VI.ConnectDZ        (lowpins, VI_MODE_LOCAL);
    VI.Gate             (lowpins, VI_GATE_ON);
    TIME.Wait           (1.0 msec);

    VI.SetMeasureDelay  (lowpins, 5.04 usec);
    VI.SetMeasureSamples(lowpins, 1);
    VI.SetMeasureIRange (hvviPin, 0.05);
    VI.SetClampsI       (hvviPin, 0.05, -0.05);
    VI.ForceV           (hvviPin, 0 V, 50.0 V);
    VI.SetMeasureVRange (hvviPin, 50.0 V);
    VI.SetBandwidth     (hvviPin, 5300);
    VI.SetAmmeterCompensation (hvviPin, false);

    DSP.Connect           (dspPin2, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.ConnectDZ         (dspPin2, DSP_DZ_LOCAL);
    DSP.SetResolution     (dspPin2, DSP_RESOLUTION_HS);
    DSP.SetOffsetMode     (dspPin2, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (dspPin2, 0 V);

    ///////////////////////////////////

    //  perform one point calibration with ripple gain at 5

    VI.SetRippleGain  (hvviPin, 5.0);
    VI.ConnectRipple  (hvviPin, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_INVERTED);
    TIME.Wait         (6.0 msec);

    VI.MeasureVAverage (hvviPin, measres, 0.0);
    measOffset5 = measres;                        //  use for one point calibration - correct for offset
    measres    -= measOffset5;                    //  correct for offset with gain 5

    CHECK_CLOSE( 0 mV, measres, 0.01 );
    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V with Ripple Gain = 5.0\n",  FloatS( 0 mV ), measres);

    ///////////////////////////////////

    //  perform one point calibration with ripple gain at 50

    VI.SetRippleGain  (hvviPin, 50.0);
    VI.ConnectRipple  (hvviPin, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_INVERTED);
    TIME.Wait         (6.0 msec);

    VI.MeasureVAverage (hvviPin, measres, 0.0);
    measOffset50 = measres;                        //  use for one point calibration - correct for offset
    measres     -= measOffset50;                   //  correct for offset with gain 50

    CHECK_CLOSE( 0 mV, measres, 0.01 );
    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V with Ripple Gain = 50.0\n",  FloatS( 0 mV ), measres);
/*  SPR158000: Commented, because ripple input from DUT site works only in Single-Ended mode.
    printf( "\n Ripple_to_DUT Diff Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = outValue * 50;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres -= measOffset50;                  //  correct for offset with gain 50

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
      VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n Ripple_to_DUT Diff Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = outValue * 5;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 5.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres -= measOffset5;                   //  correct for offset with gain 5

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
      VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n Ripple_to_DUT Diff Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = outValue * 50;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres -= measOffset50;                  //  correct for offset with gain 50

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    printf( "\n Ripple_to_DUT Diff Non-Inverted : Ripple gain = 50.0\n" );
      VI.ConnectRipple (hvviPin, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_NONINVERTED);
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = -outValue * 50;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres += measOffset50;                  //  correct for offset with gain 50

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
      VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n Ripple_to_DUT Diff Non-Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = -outValue * 5;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 5.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres += measOffset5;                   //  correct for offset with gain 5

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
      VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n Ripple_to_DUT Diff Non-Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx];
      expValue = -outValue * 50;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres += measOffset50;                  //  correct for offset with gain 50

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );
*/
    printf( "\n Ripple_to_DUT SE Inverted : Ripple gain = 50.0\n" );
    DSP.SetStaticDCOutput (dspPin2, 0.0 V);
    TIME.Wait             (1.0 msec);
    DSP.Connect           (dspPin2, DSP_TO_DUT, DSP_MODE_SE);

    //  DC output depends on connection so when connection changes,
    //  so does offset. Also DC output checks for redundancy so if
    //  trying to program same value it doesn't happen. To prevent
    //  this, set small value offset from initial wanted value in test
    DSP.SetStaticDCOutput (dspPin2, 0.001 V);
    TIME.Wait             (1.0 msec);
    DSP.SetStaticDCOutput (dspPin2, 0.0 V);

    VI.ConnectRipple (hvviPin, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
    TIME.Wait (6.0 msec);
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = -outValue * 100;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres -= measOffset50;                  //  correct for offset with gain 50

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n Ripple_to_DUT SE Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = -outValue * 10;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 5.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres -= measOffset5;                   //  correct for offset with gain 5

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n Ripple_to_DUT SE Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = -outValue * 100;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres -= measOffset50;                  //  correct for offset with gain 50

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    printf( "\n Ripple_to_DUT SE Non-Inverted : Ripple gain = 50.0\n" );
    VI.ConnectRipple (hvviPin, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED);
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = outValue * 100;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres += measOffset50;                  //  correct for offset with gain 50

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n Ripple_to_DUT SE Non-Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = outValue * 10;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 5.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres += measOffset5;                   //  correct for offset with gain 5

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n Ripple_to_DUT SE Non-Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      outValue = outVals[idx] / 2.0;
      expValue = outValue * 100;
      DSP.SetStaticDCOutput(dspPin2, outValue);
      TIME.Wait( 15.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );
      measres += measOffset50;                  //  correct for offset with gain 50

      CHECK_CLOSE(expValue, measres, outValue == 0.0 ? 0.75 : fabs(expValue * ACC3));
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    DSP.SetStaticDCOutput(dspPin2, 0 mV);
    TIME.Wait( 6.0 msec );
    VI.MeasureVAverage (hvviPin, measres, 0.0 );
    measres += measOffset50;                  //  correct for offset with gain 50

    CHECK_CLOSE( 0 mV, measres, 0.75 );
    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  FloatS( 0 mV ), measres);
    printf( "\n" );

    VI.ForceV           (hvviPin, 0 V);
    VI.Gate             (lowpins, VI_GATE_OFF_LOZ);
    VI.DisconnectRipple (hvviPin);
    DSP.Disconnect      (dspPin2, DSP_TO_DUT);
    DSP.Stop            (dspPin2);
    VI.Disconnect       (lowpins);

  #else
    printf (" *** Skipping Ripple tests via DUT ***\n\n");
  #endif

  } else { // systemType = XSERIES_SYS

    PinML       lowpins( "lowhvvipins" );
    PinM        hvviPin( "pin1" );
    PinM        dspPin ( "dspPin" );

    FloatM      Rslt;
    FloatM      RsltSim;
    FloatM1D    measres;

    VIRippleConnectPathM    RipplePath;
    VIRippleModeM           RippleMode;
    FloatM                  RippleGain;
    FloatM                  ForceRange;
    VIMeasureTypeM          MeasureType;

    VI.Initialize       (lowpins);
    VI.DisconnectRipple (lowpins);
    TIME.Wait           ( 10 msec );

    EV_BreakPoint( " Initialized ...\n");

    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    SYS.Connect( dspPin,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_DIFF,
                hvviPin, SYS_PATH_RIPPLE,    SYS_VI_MODE_DIFF );

    DSP.SetOffsetMode    (dspPin, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput(dspPin, 0 V);

    VI.SetBandwidth           (hvviPin, 5300 );
    VI.SetAmmeterCompensation (hvviPin, false );

  // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (hvviPin, 0.05 );
    VI.SetRippleGain    (hvviPin, 50.0);
    VI.ConnectRipple    (hvviPin, VI_RIPPLE_TO_ABUS_DIFF,  VI_RIPPLE_INVERTED);
    VI.SetClampsI       (hvviPin, 0.05, -0.05 );
    VI.ForceV           (hvviPin, 0 mV, 10.0 V );
    VI.SetMeasureVRange (hvviPin, 20.0 V );
    TIME.Wait           ( 6.0 msec );

    EV_BreakPoint( " SYS, DSP and VI setup  " );

    VI.MeasureVAverage (hvviPin, measres, 0.0);

    CHECK_CLOSE( 0 mV, measres, 0.100 );
    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  FloatS( 0 mV ), measres);

    float outVals[] = { 0.0, 0.5, 1.0, 1.5, 2.0, 1.5, 1.0, 0.5, 0.0, -0.5, -1.0, -1.5, -2.0, -1.5, -1.0, -0.5, 0.0 };
    int   numVals = sizeof( outVals ) / sizeof( outVals[ 0 ] );
    int idx = 0;

    printf( "\n ABUS Diff Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = - outVals[ idx ] * 8.33;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n ABUS Diff Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = - outVals[ idx ] * 0.833;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n ABUS Diff Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = - outVals[ idx ] * 8.33;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    printf( "\n ABUS Diff Non-Inverted : Ripple gain = 50.0\n" );
    VI.ConnectRipple  (hvviPin, VI_RIPPLE_TO_ABUS_DIFF,  VI_RIPPLE_NONINVERTED);
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = outVals[ idx ] * 8.33;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n ABUS Diff Non-Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = outVals[ idx ] * 0.833;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n ABUS Diff Non-Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = outVals[ idx ] * 8.33;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    printf( "\n ABUS SE Inverted : Ripple gain = 50.0\n" );
    VI.ConnectRipple  (hvviPin, VI_RIPPLE_TO_ABUS,  VI_RIPPLE_INVERTED);
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = - outVals[ idx ] * 8.33;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n ABUS SE Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = - outVals[ idx ] * 0.833;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n ABUS SE Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = - outVals[ idx ] * 8.33;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    printf( "\n ABUS SE Non-Inverted : Ripple gain = 50.0\n" );
    VI.ConnectRipple  (hvviPin, VI_RIPPLE_TO_ABUS,  VI_RIPPLE_NONINVERTED);
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = outVals[ idx ] * 8.33;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 5.0);
    printf( "\n ABUS SE Non-Inverted : Ripple gain = 5.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = outVals[ idx ] * 0.833;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    VI.SetRippleGain(hvviPin, 50.0);
    printf( "\n ABUS SE Non-Inverted : Ripple gain = 50.0\n" );
    for ( idx = 0; idx < numVals; idx++ )
    {
      float expValue = outVals[ idx ] * 8.33;
      DSP.SetStaticDCOutput(dspPin, outVals[ idx ] );
      TIME.Wait( 6.0 msec );
      VI.MeasureVAverage (hvviPin, measres, expValue );

      CHECK_CLOSE( expValue, measres, fabs( expValue * ACC4 + 0.75 ) );
      IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  (FloatS)expValue, measres);
    }
    printf( "\n" );

    DSP.SetStaticDCOutput(dspPin, 0 mV);
    TIME.Wait( 6.0 msec );
    VI.MeasureVAverage (hvviPin, measres, 0.0 );

    CHECK_CLOSE( 0 mV, measres, 0.100 );
    IO.Print (IO.Stdout, " V Exp: %8.3f V, Meas: %8.3f V\n",  FloatS( 0 mV ), measres);
    printf( "\n" );

    VI.Gate     (hvviPin, VI_GATE_OFF_LOZ);
    VI.ForceV     (hvviPin, 0 V);
    SYS.Disconnect  ( dspPin, hvviPin );

  }
    EV_BreakPoint( " End of ripple tests ...\n");
}
#endif

/**********************************************************************************
** Transient Detect Test                                                         **
**********************************************************************************/

#ifdef  TransientDetectTesting

#define HVVI_MIN_VOLTAGE  -40.0
#define HVVI_MIN_CURRENT  -0.5

struct TD_test_values
{
  double hlim;      // high limit for Transient Detect (voltage or current)
  double llim;      // low limit for Transient Detect (voltage or current)
  double force;     // force value (voltage or current)
  double force_hlim;    // force value for exceeding high limit (voltage or current)
  double force_llim;    // force value for exceeding low limit (voltage or current)
  double force_range;   // force range (voltage or current)
  double high_clamp;    // high clamp (current or voltage)
  double low_clamp;   // low clamp (current or voltage)
  double meas_range;    // measure range (current or voltage)
};

// Values table for Transient Detect voltage checking test
const TD_test_values TD_VTest_Values[] =
{
//  hlim   llim   force   force   force   force    high     low   meas channel
//                _hlim   _llim  _range  _clamp  _clamp  _range
  { 10.0, -10.0,    7.0,   12.0,  -15.0,   25.0,   5e-3,  -5e-3,   5e-3}, // 1
  {-20.0, -30.0,  -25.0,  -15.0,  -35.0,   50.0,   5e-3,  -5e-3,   5e-3}, // 2
  { 35.0,  15.0,   20.0,   40.0,   10.0,   50.0,   5e-3,  -5e-3,   5e-3}, // 5
  {  7.0,  -3.5,    4.0,    9.5,   -4.6,   10.0,   5e-3,  -5e-3,   5e-3}, // 7

  {  0.0,  -3.0,   -1.5,    3.0,   -5.0,    5.0,   5e-3,  -5e-3,   5e-3}, // 3
  { 70.0,  40.0,   55.0,    80.0,  20.0,    100,   5e-3,  -5e-3,   5e-3}, // 4
  { 16.0, -20.0,  -10.0,   24.0,  -24.0,   25.0,   5e-3,  -5e-3,   5e-3}, // 6
  {  5.0,  -5.0,    3.0,    7.0,   -7.0,   10.0,   5e-3,  -5e-3,   5e-3}, // 8
};

// Values table for Transient Detect current checking test
const TD_test_values TD_ITest_Values[] =
{
//    hlim     llim    force    force    force    force    high     low   meas   resistor channel
//                     _hlim    _llim   _range    clamp  _clamp  _range
  {  30e-3,  -10e-3,    5e-3,   45e-3,  -25e-3,   50e-3,   20.0,  -20.0,  25.0}, // 400      1
  { 300e-6, -200e-6,  100e-6,  450e-6, -400e-6,  500e-6,    1.0,   -1.0,   5.0}, // 400      2
  {   3e-6,   -2e-6,    1e-6,    5e-6,   -4e-6,    5e-6,    1.0,   -1.0,   5.0}, // 400      5
  {  30e-6,  -20e-6,   10e-6,   50e-6,  -40e-6,   50e-6,    1.0,   -1.0,   5.0}, // 400      7

  {   3e-3,   -1e-3,    1e-3,    5e-3,   -3e-3,    5e-3,    2.0,   -2.0,   5.0}, // 400      3
  {  30e-6,  -20e-6,   10e-6,   50e-6,  -40e-6,   50e-6,    1.0,   -1.0,   5.0}, // 400      4
  {   3e-3,   -1e-3,    1e-3,    5e-3,   -3e-3,    5e-3,    2.0,   -2.0,   5.0}, // 400      6
  {  30e-3,  -10e-3,    5e-3,   45e-3,  -25e-3,   50e-3,   20.0,  -20.0,  25.0}, // 400      8
};

// Initialize test values
static void Init_TD_test_values(const TD_test_values *&pvalues,
                FloatM1D &a_hlim,
                FloatM1D &a_llim,
                FloatM1D &a_force,
                FloatM1D &a_force_hlim,
                FloatM1D &a_force_llim,
                FloatM1D &a_force_range,
                FloatM1D &a_high_clamp,
                FloatM1D &a_low_clamp,
                FloatM1D &a_meas_range)
{
  int asize = a_hlim.GetSize();
  const TD_test_values *pvalues_;

  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
  {
    if (*siter == SITE_1)
      pvalues_ = pvalues;
    else
      pvalues_ = pvalues + asize;
    for (int i = 0; i < asize; ++i)
    {
      a_hlim[*siter][i]    = pvalues_->hlim;
      a_llim[*siter][i]    = pvalues_->llim;
      a_force[*siter][i]     = pvalues_->force;
      a_force_hlim[*siter][i]  = pvalues_->force_hlim;
      a_force_llim[*siter][i]  = pvalues_->force_llim;
      a_force_range[*siter][i] = pvalues_->force_range;
      a_high_clamp[*siter][i]  = pvalues_->high_clamp;
      a_low_clamp[*siter][i]   = pvalues_->low_clamp;
      a_meas_range[*siter][i]  = pvalues_->meas_range;
      ++pvalues_;
    }
  }
  pvalues += 2 * asize;
}

// Test of Transient Detect
TEST(TransientDetect)
{
  if (getSystemType() == PHX_SYS) {

    const int ALARM_MASK (VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT);

    PinML pins("allhvvipins");
    int num_pins = pins.GetNumPins();
    const TD_test_values *pvalues;
    const TD_test_values *p_end;
    VIMeasureTypeS VIMode;
    VITransientStatusS LimMode;
    int i;

    FloatM1D a_hlim         (num_pins, 0); // high limit for Transient Detect (voltage or current)
    FloatM1D a_llim         (num_pins, 0); // low limit for Transient Detect (voltage or current)
    FloatM1D a_force        (num_pins, 0); // force value (voltage or current)
    FloatM1D a_force_hlim   (num_pins, 0); // force value for exceeding high limit (voltage or current)
    FloatM1D a_force_llim   (num_pins, 0); // force value for exceeding low limit (voltage or current)
    FloatM1D a_force_range  (num_pins, 0); // force range (voltage or current)
    FloatM1D a_high_clamp   (num_pins, 0); // high clamp (current or voltage)
    FloatM1D a_low_clamp    (num_pins, 0); // low clamp (current or voltage)
    FloatM1D a_meas_range   (num_pins, 0); // measure range (current or voltage)

    printf("\n Transient Detect Test...\n");

    VI.Initialize(pins);
    TIME.Wait(2 msec);
    VI.SetBandwidth (pins, 6e3);
    VI.SetAmmeterCompensation (pins, false);

    //=======================//
    //    Functional Test    //
    //=======================//
    printf("\n     --- Functional Test ---\n");

    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 10.0, -10.0);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(10.0, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-10.0, VI.GetTransientLowLimit(pins));

    VI.DisableTransientDetect(pins);
    CHECK_EQUAL(false, VI.GetTransientEnable(pins));

    VI.EnableTransientDetect(pins);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));

    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, HVVI_MAX_VOLTAGE, HVVI_MIN_VOLTAGE);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(HVVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(HVVI_MIN_VOLTAGE, VI.GetTransientLowLimit(pins));

    VI.SetMeasureIRange(pins, 0.5);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, HVVI_MAX_CURRENT, HVVI_MIN_CURRENT);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(HVVI_MAX_CURRENT, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(HVVI_MIN_CURRENT, VI.GetTransientLowLimit(pins));

    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 10.0, 20.0);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(pins));
    CHECK_EQUAL(10.0, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-HVVI_MAX_VOLTAGE, VI.GetTransientLowLimit(pins));

    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 0.25, 0.5);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(pins));
    CHECK_EQUAL(0.25, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(HVVI_MIN_CURRENT, VI.GetTransientLowLimit(pins));

    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, -20.0, -10.0);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_LOW, VI.GetTransientMode(pins));
    CHECK_EQUAL(HVVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-10.0, VI.GetTransientLowLimit(pins));

    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, -0.5, -0.25);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_LOW, VI.GetTransientMode(pins));
    CHECK_EQUAL(HVVI_MAX_CURRENT, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-0.25, VI.GetTransientLowLimit(pins));

    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, 0.0, 0.0);
    CHECK_EQUAL(false, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_NONE, VI.GetTransientMode(pins));
    CHECK_EQUAL(HVVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-HVVI_MAX_VOLTAGE, VI.GetTransientLowLimit(pins));

    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_NONE, 0.0, 0.0);
    CHECK_EQUAL(false, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_NONE, VI.GetTransientMode(pins));
    CHECK_EQUAL(HVVI_MAX_CURRENT, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(HVVI_MIN_CURRENT, VI.GetTransientLowLimit(pins));

//*************************************************
    printf("\n     --- Check TD limits in accordance with Irange\n");

    FloatM limits = 0.03;
    FloatM range = 0.05;
    FloatM forcI = 0.0;
    VI.ForceI(pins, forcI , range);
    VI.SetMeasureIRange(pins, range);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, limits, -limits);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));

    range = 0.5;
    forcI = 0.4;
    VI.ForceI(pins, forcI , range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));

    range = 0.005;
    forcI = 0.004;
    VI.ForceI(pins, forcI, range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));

    range = 0.0005;
    forcI = 0.0004;
    VI.SetMeasureIRange(pins, 0.05);
    VI.ForceI(pins, forcI , range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));

    range = 0.00005;
    forcI = 0.00004;
    VI.ForceI(pins, forcI , range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));

    VI.DisableTransientDetect(pins);
    range = 0.005;
    forcI = 0.004;
    VI.Force (pins, VI_FORCE_I, forcI, range, 1.0, -1.0);
    CHECK_EQUAL(false, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));

    VI.EnableTransientDetect(pins);
    range = 0.5;
    forcI = 0.004;
    limits = 0.003;
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, limits, -limits);
    VI.SetMeasureIRange(pins, 0.00005);
    VI.Force (pins, VI_FORCE_I, forcI, range, 1.0, -1.0);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));

    range = 0.000005;
    forcI = 0.000004;
    VI.ForceI(pins, forcI);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));

    range = 0.05;
    forcI = 0.04;
    VI.ForceI(pins, forcI , range);
    VI.SetMeasureIRange(pins, range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));

//*************************************************

    VI.SetMeasureIRange(pins, 0.05);
    pvalues = TD_VTest_Values;
    VIMode = VI_MEASURE_V;
    for (i = 0; i < 2; i++)
    {
      Init_TD_test_values(pvalues, a_hlim, a_llim,
                a_force, a_force_hlim, a_force_llim, a_force_range,
                a_high_clamp, a_low_clamp, a_meas_range);
      VI.SetTransientLimits(pins, VIMode, VI_TRANSIENT_TRIP_BOTH, a_hlim, a_llim);
      CHECK_EQUAL(true, VI.GetTransientEnable(pins));
      CHECK_EQUAL(VIMode, VI.GetTransientType(pins));
      CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
      CHECK_EQUAL(a_hlim, VI.GetTransientHighLimit(pins));
      CHECK_EQUAL(a_llim, VI.GetTransientLowLimit(pins));
      if (VIMode == VI_MEASURE_V)
      {
        pvalues = TD_ITest_Values;
        VIMode = VI_MEASURE_I;
      }
    }

    VI.DisableTransientDetect(pins);
    CHECK_EQUAL(false, VI.GetTransientEnable(pins));

    //=============================//
    //    Voltage Checking Test    //
    //=============================//
    printf("\n     --- Voltage Checking Test ---\n");

    VI.ForceV(pins,0 V);
    VI.Disconnect(pins);  // DON'T REMOVE THIS - YOU MIGHT BLOW UP THE Loadboard!
    VI.Gate(pins, VI_GATE_ON);
    TIME.Wait(5 msec);

    pvalues = TD_VTest_Values;
    p_end = pvalues + sizeof(TD_VTest_Values) / sizeof(TD_VTest_Values[0]);
    bool check_alarm_reset = false;

    while (pvalues < p_end)
    {
      Init_TD_test_values(pvalues, a_hlim, a_llim,
                          a_force, a_force_hlim, a_force_llim, a_force_range,
                          a_high_clamp, a_low_clamp, a_meas_range);

      VI.ReadAlarms(pins);
      VI.SetMeasureIRange(pins, a_meas_range);
      VI.SetClampsI(pins, a_high_clamp, a_low_clamp);
      VI.ForceV(pins, a_force, a_force_range);
      TIME.Wait(10 msec);

      VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, a_hlim, a_llim);
      TIME.Wait(5 msec);
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

      VI.ForceV(pins, a_force_hlim, a_force_range);
      TIME.Wait(10 msec);
      if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
      VI.ForceV(pins, a_force_llim, a_force_range);
      TIME.Wait(10 msec);
      if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

      if (!check_alarm_reset && !UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      {
        VI.ForceV(pins, a_force, a_force_range);
        TIME.Wait(2 msec);
          VI.ReadAlarms(pins, VI_ALARM_TRANSIENT_HIGHLIMIT);
        CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
        VI.ReadAlarms(pins, VI_ALARM_TRANSIENT_LOWLIMIT);
        CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
        check_alarm_reset = true;
      }
      VI.DisableTransientDetect(pins);
    }

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    TIME.Wait(5 msec);

    //=============================//
    //    Current Checking Test    //
    //=============================//
    printf("\n     --- Current Checking Test ---\n");

    VI.ForceV(pins,0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    TIME.Wait(5 msec);

    pvalues = TD_ITest_Values;
    p_end = pvalues + sizeof(TD_ITest_Values) / sizeof(TD_ITest_Values[0]);

    while (pvalues < p_end)
    {
      Init_TD_test_values(pvalues, a_hlim, a_llim,
                          a_force, a_force_hlim, a_force_llim, a_force_range,
                          a_high_clamp, a_low_clamp, a_meas_range);

      VI.ReadAlarms(pins);
      VI.SetMeasureVRange(pins, a_meas_range);
      VI.SetClampsV(pins, a_high_clamp, a_low_clamp);
      VI.ForceI(pins, a_force, a_force_range);
      TIME.Wait(10 msec);

      VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, a_hlim, a_llim);
      TIME.Wait(5 msec);
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

      VI.ForceI(pins, a_force_hlim, a_force_range);
      TIME.Wait(10 msec);
      if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
      VI.ForceI(pins, a_force_llim, a_force_range);
      TIME.Wait(10 msec);
      if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        CHECK_EQUAL((VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT), ALARM_MASK & (VI.ReadAlarms(pins, 0)));
      VI.DisableTransientDetect(pins);
    }


    printf("\n     --- Check for false transient alarms\n");

    limits = 0.0045;
    range = 0.005;
    forcI = 0.0;
    VI.SetMeasureVRange(pins, 5.0);
    VI.SetClampsV(pins, 2.0, -2.0);
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, limits, -limits);
    CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    printf("        --- Range = 50mA,  Alarm_NONE\n");
    range = 0.05;
    forcI = 0.001;
    VI.SetMeasureVRange(pins, 25.0);
    VI.SetClampsV(pins, 20.0, -20.0);
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    TIME.Wait(10 msec);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    TIME.Wait(10 msec);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    forcI = 0.008;
    VI.ForceI(pins, forcI, range);
    TIME.Wait(10 msec);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    TIME.Wait(10 msec);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
    {
      VI.ReadAlarms(pins);
      TIME.Wait(1 msec);
      CHECK_EQUAL(UTL::VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    }
    limits = 0.03;
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, limits, -limits);

    printf("        --- Range = 5mA,   Alarm_NONE\n");
    range = 0.005;
    forcI = 0.002;
    VI.SetMeasureVRange(pins, 5.0);
    VI.SetClampsV(pins, 2.0, -2.0);
    VI.ForceI(pins, forcI, range);
    TIME.Wait(10 msec);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    printf("        --- Range = 50mA,  Alarm_NONE\n");
    range = 0.05;
    forcI = 0.001; // 0.02
    VI.SetMeasureVRange(pins, 25.0);
    VI.SetClampsV(pins, 20.0, -20.0);
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    TIME.Wait(10 msec);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    TIME.Wait(10 msec);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    printf("        --- Range = 500uA, Alarm_NONE\n");
    range = 0.0005;
    forcI = 0.0003;
    VI.SetMeasureVRange(pins, 5.0);
    VI.SetClampsV(pins, 1.0, -1.0);
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    printf("        --- Range = 50uA,  Alarm_NONE\n");
    range = 0.00005;
    forcI = 0.00003;
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    printf("        --- Range = 5uA,   Alarm_NONE\n");
    range = 0.000005;
    forcI = 0.000004;
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    printf("        --- Range = 50uA,  Alarm_NONE\n");
    range = 0.00005;
    forcI = 0.00002;
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    printf("        --- Range = 500uA, Alarm_NONE\n");
    range = 0.0005;
    forcI = 0.0004;
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    printf("        --- Range = 5mA,   Alarm_NONE\n");
    range = 0.005;
    forcI = 0.001; // 0.003
    VI.ForceI(pins, forcI, range);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    printf("        --- Range = 50mA,  Alarm_NONE\n");
    range = 0.05;
    forcI = 0.001; // 0.02
    VI.SetMeasureVRange(pins, 25.0);
    VI.SetClampsV(pins, 20.0, -20.0);
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    TIME.Wait(10 msec);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
    CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    CHECK_EQUAL(limits, VI.GetTransientHighLimit(pins));
    CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    TIME.Wait(10 msec);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

    //  printf("        --- Range = 500mA, Alarm_HLim - Alarm_LoLim\n");
    printf("        --- Range = 500mA, Alarm_NONE\n");
    range = 0.5;
    forcI = 0.003; // 0.005
    VI.SetMeasureVRange(pins, 25.0);
    VI.SetClampsV(pins, 20.0, -20.0);
    VI.ForceI(pins, forcI, range);
    VI.SetMeasureIRange(pins, range);
    TIME.Wait(10 msec);
    CHECK_EQUAL(true, VI.GetTransientEnable(pins));
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
    VI.ForceI(pins, -forcI, range);
    TIME.Wait(10 msec);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
      CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

//    cout << "HiLimits = " << VI.GetTransientHighLimit(pins) << "   LoLimits = " << VI.GetTransientLowLimit(pins) << endl;
//    VI.ReadAlarms(pins,(VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT));

    VI.DisableTransientDetect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    TIME.Wait(5 msec);
    VI.Disconnect(pins);
    TIME.Wait(2 msec);

  }
} // end of TEST(TransientDetect)
#endif

/**********************************************************************************
** Smart Matrix Test                                                             **
**********************************************************************************/

#ifdef  SmartMatrixTesting

// Test of Smart Matrix
TEST(SmartMatrix)
{
  if (getSystemType() == PHX_SYS) {
    printf("\n Smart Matrix Test...\n");
  
    PinML     pins_a ("allhvvipins_a");
    int       num_pins = pins_a.GetNumPins();
    FloatM1D  exp_v (num_pins);
    FloatM1D  measure_v (num_pins);

    VI.Initialize(pins_a);
    TIME.Wait(2 msec);
    VI.SetBandwidth (pins_a, 6e3);
    VI.SetAmmeterCompensation (pins_a, false);
    VI.SetMeasureDelay (pins_a, 5.04 usec);
    VI.SetMeasureSamples (pins_a, 10);

    printf("\n     --- Smart Matrix A pins Checking Test ---\n");

    VI.SetMeasureIRange (pins_a, 5 mA);
    VI.ForceV (pins_a, 0 V, 10 V);
    VI.Connect (pins_a, VI_TO_DUT, VI_MODE_REMOTE);
//    MATRIX.Connect (pins_a);
    VI.Gate (pins_a, VI_GATE_ON);
    TIME.Wait (5 msec);

    VI.SetMeasureVRange (pins_a, 25 V);
    VI.SetClampsV (pins_a, 23.5 V, -23.5 V);
    VI.ForceI (pins_a, 0.001, 0.005);
    TIME.Wait (10 msec);
    VI.ReadAlarms (pins_a);
    TIME.Wait (10 msec);

    exp_v = 20 V;
    exp_v[SITE_1][2] = 24.576 V; // take into account the voltage clamp offset: 1.6% of value + 0.7% of 100.0V = 1.076V
    exp_v[SITE_1][3] = 24.576 V;
    VI.MeasureVAverage (pins_a, measure_v, exp_v);
    CHECK_CLOSE(exp_v, measure_v, 20 * ACC2);

    VI.ForceI (pins_a, 0);
    VI.Gate (pins_a, VI_GATE_OFF_LOZ);
    VI.ForceV (pins_a, 0.0 );
    VI.Disconnect (pins_a);
//    MATRIX.Disconnect (pins_a, true);
    TIME.Wait (5 msec);

    printf("\n     --- Smart Matrix B pins Checking Test ---\n");

    PinML pins_b ("allhvvipins_b");

    VI.SetBandwidth (pins_b, 6e3);
    VI.SetAmmeterCompensation (pins_b, false);
    VI.SetMeasureDelay (pins_b, 5.04 usec);
    VI.SetMeasureSamples (pins_b, 10);

    VI.SetMeasureIRange (pins_b, 5 mA);
    VI.ForceV (pins_b, 0 V, 10 V);
    VI.Connect (pins_b, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins_b, VI_GATE_ON);
    TIME.Wait (5 msec);

    VI.SetMeasureVRange (pins_b, 25 V);
    VI.SetClampsV (pins_b, 20 V, -20 V);
    VI.ForceI (pins_b, 0.005, 0.005);
    TIME.Wait (10 msec);
    VI.ReadAlarms (pins_b);
    TIME.Wait (5 msec);

    exp_v = 10 V;
    exp_v[SITE_1][2] = 21.02 V; // take into account the voltage clamp offset: 1.6% of value + 0.7% of 100.0V = 1.02V
    exp_v[SITE_1][3] = 21.02 V;
    VI.MeasureVAverage (pins_b, measure_v, exp_v);
    CHECK_CLOSE(exp_v, measure_v, 10 * ACC2);

    VI.ForceI (pins_b, 0);
    VI.Gate (pins_b, VI_GATE_OFF_LOZ);
    VI.ForceV (pins_b, 0.0 );
    VI.Disconnect (pins_b);
    TIME.Wait (5 msec);

    printf("\n     --- Smart Matrix C pins Checking Test ---\n");

    PinML pins_c ("allhvvipins_c");

    VI.SetBandwidth (pins_c, 6e3);
    VI.SetAmmeterCompensation (pins_c, false);
    VI.SetMeasureDelay (pins_c, 5.04 usec);
    VI.SetMeasureSamples (pins_c, 10);

    VI.SetMeasureIRange (pins_c, 50 mA);
    VI.ForceV (pins_c, 0 V, 10 V);
    VI.Connect (pins_c, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins_c, VI_GATE_ON);
    TIME.Wait (5 msec);

    VI.SetMeasureVRange (pins_c, 10 V);
    VI.SetClampsV (pins_c, 10 V, -10 V);
    VI.ForceI (pins_c, 0.05, 0.05);
    TIME.Wait (10 msec);
    VI.ReadAlarms (pins_c);
    TIME.Wait (5 msec);

    exp_v = 5 V;
    VI.MeasureVAverage (pins_c, measure_v, exp_v);
    CHECK_CLOSE(exp_v, measure_v, 5 * ACC2);

    VI.ForceI (pins_c, 0);
    VI.Gate (pins_c, VI_GATE_OFF_LOZ);
    VI.ForceV (pins_c, 0.0 );
    VI.Disconnect (pins_c);
    TIME.Wait (5 msec);

    printf("\n     --- Smart Matrix D pins Checking Test ---\n");

    PinML pins_d ("allhvvipins_d");

    VI.SetBandwidth (pins_d, 6e3);
    VI.SetAmmeterCompensation (pins_d, false);
    VI.SetMeasureDelay (pins_d, 5.04 usec);
    VI.SetMeasureSamples (pins_d, 10);

    VI.SetMeasureIRange (pins_d, 50 mA);
    VI.ForceV (pins_d, 0 V, 2.5 V);
    VI.Connect (pins_d, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins_d, VI_GATE_ON);
    TIME.Wait (5 msec);

    VI.SetMeasureVRange (pins_d, 2.5 V);
    VI.SetClampsV (pins_d, 2.5 V, -2.5 V);
    VI.ForceI (pins_d, 0.05, 0.05);
    TIME.Wait (10 msec);
    VI.ReadAlarms (pins_d);
    TIME.Wait (5 msec);

    exp_v = 0.125 V;
    VI.MeasureVAverage (pins_d, measure_v, exp_v);
    CHECK_CLOSE(exp_v, measure_v, 0.125 * ACC3);

    VI.ForceI (pins_d, 0);
    VI.Gate (pins_d, VI_GATE_OFF_LOZ);
    VI.ForceV (pins_d, 0.0 );
    VI.Disconnect (pins_d);
    TIME.Wait (5 msec);

    printf("\n     --- Smart Matrix AltA pins Checking Test ---\n");

    PinML pins ("allhvvipins");

    VI.SetBandwidth (pins, 6e3);
    VI.SetAmmeterCompensation (pins, false);
    VI.SetMeasureDelay (pins, 5.04 usec);
    VI.SetMeasureSamples (pins, 10);

    VI.SetMeasureIRange (pins, 50 mA);
    VI.ForceV (pins, 0 V, 10 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);
    TIME.Wait (5 msec);

    VI.SetMeasureVRange (pins, 25 V);
    VI.SetClampsV (pins, 25 V, -25 V);
    VI.ForceI (pins, 0.05, 0.05);
    TIME.Wait (10 msec);
    VI.ReadAlarms (pins);
    TIME.Wait (5 msec);

    exp_v = 20 V;
    VI.MeasureVAverage (pins, measure_v, exp_v);
    CHECK_CLOSE(exp_v, measure_v, 20 * ACC2);

    VI.ForceI (pins, 0);
    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.ForceV (pins, 0.0 );
    VI.Disconnect (pins);
    TIME.Wait (5 msec);

    cout << endl;

  }
} // end of TEST(SmartMatrix)
#endif

/**********************************************************************************
** WaitForCharge Test                                                            **
** This test executed manualy using scope and ViHvviWaitForCharge.una            **
** Needs to use scope on the first or third channel of the first HVVI slot.      **
** Select the ViHvviWaitForCharge.una from OpTool and execute the Start button.  **
**********************************************************************************/

#ifdef  WaitForChargeTesting

TEST(WaitForCharge)
{
    printf(" WaitForCharge Test...\n\n");
    Breakpoint("BeginOfWaitForCharge");
    
    PinM BAT_HVVI;
    if (getSystemType() == PHX_SYS) {
      BAT_HVVI = "pin1_c";
    } else { // systemType = XSERIES_SYS
      BAT_HVVI = "pin1";
    }

    FloatS IRANGE = 500e-3; // 500mA or 50mA

    VI.SetBandwidth ( BAT_HVVI , 80e3 ); // 88KHz

    VI.SetTimeout ( 1 );
    SEQ.BeginRecording("StartupTestmode_WT");
    VI.Force (
        BAT_HVVI,
        VI_FORCE_V,
        13,
        25,
        IRANGE,
        ((IRANGE > 50e-3) ? 200e-3 : 50e-3),
        ((IRANGE > 50e-3) ? -200e-3 : -50e-3),
        UTL_VOID);
    SEQ.Wait (5e-3);
    VI.Force (BAT_HVVI, VI_FORCE_V, 13, 25, 50e-3, 50e-3, -50e-3, UTL_VOID);
    SEQ.EndRecording();
    SEQ.SetTimeout (1.0);

    /// -------------- PULSE 1 --------------
    VI.Force(BAT_HVVI, VI_FORCE_V, 0, 25, 50e-3, 50e-3, -50e-3, UTL_VOID);
    VI.Connect(BAT_HVVI, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(BAT_HVVI, VI_GATE_ON);
    TIME.Wait (1e-3);

    if (VI.WaitForCharge ( BAT_HVVI ) == true)
    {
        std::cout << "Pin BAT_HVVI timed out waiting for charge" << endl;
    }
    SEQ.Start ( "StartupTestmode_WT" );
    if ( SEQ.Wait() )
    {
        SEQ.Stop();
    }

    TIME.Wait ( 1e-3 );
    VI.ForceV ( BAT_HVVI , 0 );
    VI.Gate ( BAT_HVVI , VI_GATE_OFF_LOZ );
    TIME.Wait ( 500e-6 );
    VI.Disconnect ( BAT_HVVI );

    /// -------------- PULSE 2 --------------
    VI.Force (BAT_HVVI, VI_FORCE_V, 0, 25, 50e-3, 50e-3, -50e-3, UTL_VOID );
    VI.Connect (BAT_HVVI, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate ( BAT_HVVI , VI_GATE_ON );
    TIME.Wait ( 1e-3 );

    if ( VI.WaitForCharge ( BAT_HVVI ) == true )
    {
        cout << "Pin BAT_HVVI timed out waiting for charge" << endl;
    }
    SEQ.Start ( "StartupTestmode_WT" );
    if ( SEQ.Wait() )
    {
        SEQ.Stop();
    }

    TIME.Wait ( 1e-3 );
    VI.ForceV ( BAT_HVVI , 0 );
    VI.Gate ( BAT_HVVI , VI_GATE_OFF_LOZ );
    TIME.Wait ( 500e-6 );
    VI.Disconnect ( BAT_HVVI );

    Breakpoint("EndOfWaitForCharge");
} // end of TEST(WaitForCharge)
#endif


TEST(ChickletOff)
{
  if (getSystemType() == XSERIES_SYS) {
    Chicklet*  pchick;
    PinML hvvipins("allhvvipins");
    utl_IPinMLIter piter;
    piter = UTL_GetInternalPinML(hvvipins).Begin();
    pchick = new Chicklet((*piter).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, ON);  //This should turn off LED...
    delete pchick;

    printf( "\n" );
  }
}
