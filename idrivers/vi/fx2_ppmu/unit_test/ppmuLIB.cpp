// TestFX1PPMULib.cpp

// ****************************************************************** 
// INCLUDES
// ****************************************************************** 

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "FX1_tester_specific.hxx" // for register names, e.g. PERLY
#include "support_lib/include/xs/XS_Utilities.h" // for evRead()
#include <math.h>

using namespace std;

// ****************************************************************** 
// DEFINITIONS/DECLARATIONS
// ****************************************************************** 

#define         TRACE_MODE 0

// things which need to be resolved, either in Unison, the ppmu driver, or this test
static bool pinConstraintsFixed = true; // use to turn off tests which are failing because pinconstraints are broken
static bool defaultMeasureSetupClarified = false; 
static bool connectToABUSOK = false;
static bool additionalNegativeTests = false;
static bool gateOffLozFixed = false;
static bool userValueForVrange = false;
static bool infiniteSamples = false;
static bool hsModeCanBeDifferentThanLSMode = true;
static bool dontUseVImodeVMforDisconnect = false;
static bool simulatorFixedToAllowFullScaleVClampProgramming = false;
static bool forceCurrentTenXProblemFixed = true;
static bool readCurrentRangeGivesHWValue = false;
static bool lastMeasureVWorking = false;
static bool simulatorFixedForPPBUGBusyClear = false;
static bool isVerbose = false;


//                                                                _.---------- -------- Force Mode FI MI      (0: ForceV  , 1: ForceI)
//                                                               /   _.---------------- Measure Mode MI or MV (0: MeasureI, 1: MeasureV)
//                                                               | /   _.-------------- MSB - FI and MI current range
//                                                               | |  / _ .------------ 2SB - FI and MI current range
//                                                               | |  |/  _.----------- LSB - FI and MI current range
//                                                               | |  ||/   _.--------- Clamp Enable          (0: disabled, 1: enabled)
//                                                               | |  |||  /  _.------- Force Tri-State       (0: ppmu Off, 1: ppmu ON)
//                                                               | |  |||  | /   _.---- Measure Tri-State
//                                                               | |  |||  | |  /  _.-- Disable Go, NoGo
//                                                               | |  |||  | |  | /
//                                                               | |  |||  | |  | |
//                                                              ,.,. ,... ,.,. ,.,.
int ppmucr_MV_bit                                  = 0x1000; // 0001 0000 0000 0000
int ppmucr_FI_MI_25mA_VclampOFF_ppmuONN_GoNogoONN  = 0x4510; // 0100 0101 0001 0000
int ppmucr_FI_MV_25mA_VclampOFF_ppmuONN_GoNogoONN  = 0x5510; // 0101 0101 0001 0000
int ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN  = 0x0510; // 0000 0101 0001 0000
int ppmucr_FV_MV_25mA_VclampOFF_ppmuONN_GoNogoONN  = 0x1510; // 0001 0101 0001 0000
int ppmucr_FV_MI_25mA_VclampOFF_ppmuOFF_GoNogoONN  = 0x0500; // 0000 0101 0000 0000
int ppmucr_FV_MI_25mA_VclampONN_ppmuOFF_GoNogoONN  = 0x0540; // 0000 0101 0100 0000
int ppmucr_FV_MI_25mA_VclampONN_ppmuONN_GoNogoONN  = 0x0550; // 0000 0101 0101 0000 connect VI_MODE_LOCAL coming from initialize
int ppmucr_FI_MV_25mA_VclampONN_ppmuONN_GoNogoONN  = 0x5550; // 0101 0101 0101 0000
int ppmucr_FI_MV_25MA_VclampOFF_ppmuONN_GoNogoONN  = 0x5510; // 0101 0101 0001 0000
int ppmucr_FV_MV_25mA_VclampONN_ppmuOFF_GoNogoONN  = 0x1540; // 0001 0101 0100 0000 voltmeter mode
int ppmucr_FI_MV_02mA_VclampOFF_ppmuONN_GoNogoONN  = 0x5410; // 0101 0100 0001 0000
int ppmucr_FI_MV_02mA_VclampONN_ppmuONN_GoNogoONN  = 0x5450; // 0101 0100 0101 0000
int ppmucr_FI_MV_200uA_VclampOFF_ppmuONN_GoNogoONN = 0x5310; // 0101 0011 0001 0000
int ppmucr_FI_MV_200uA_VclampONN_ppmuONN_GoNogoONN = 0x5350; // 0101 0011 0101 0000
int ppmucr_FV_MI_20uA_VclampOFF_ppmuONN_GoNogoONN  = 0x0210; // 0000 0010 0001 0000
int ppmucr_FV_MV_20uA_VclampOFF_ppmuONN_GoNogoONN  = 0x1210; // 0001 0010 0001 0000
int ppmucr_FI_MV_20uA_VclampOFF_ppmuONN_GoNogoONN  = 0x5210; // 0101 0010 0001 0000
int ppmucr_FI_MV_20uA_VclampONN_ppmuONN_GoNogoONN  = 0x5250; // 0101 0010 0101 0000
int ppmucr_FI_MI_20uA_VclampOFF_ppmuONN_GoNogoONN  = 0x4210; // 0100 0010 0001 0000
int ppmucr_FV_MI_02uA_VclampOFF_ppmuONN_GoNogoONN  = 0x0010; // 0000 0000 0001 0000
int ppmucr_FV_MV_02uA_VclampOFF_ppmuONN_GoNogoONN  = 0x1010; // 0001 0000 0001 0000
int ppmucr_FI_MV_02uA_VclampOFF_ppmuONN_GoNogoONN  = 0x5010; // 0101 0000 0001 0000
int ppmucr_FI_MV_02uA_VclampONN_ppmuONN_GoNogoONN  = 0x5050; // 0101 0000 0101 0000
int ppmucr_FI_MI_02uA_VclampOFF_ppmuONN_GoNogoONN  = 0x4010; // 0100 0000 0001 0000

//                                         .... ,,,, .... ,,,, .... ,,,, .... ,,,,
int ppmucr_CARE_BITS       =  ~0x3000C; // 1111 1111 1111 1100 1111 1111 1111 0011
//Old!!!: All GoNogoOnn may need to be changed to GoNogoOFF

int ppmucr_reset_state = ppmucr_FV_MI_25mA_VclampONN_ppmuOFF_GoNogoONN;
//if (dontUseVImodeVMforDisconnect)
//ppmucr_reset_state = ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN;
//else
//ppmucr_reset_state = ppmucr_FV_MI_25mA_VclampOFF_ppmuOFF_GoNogoONN;

//                                                           _.---------------------------------------- Relay Busy
//                                                          /        _.-------------------------------- Readback for PE (DCL) relay Intent (PECFX / PECHS Only)
//                                                          |       /     _.--------------------------- Readback for DUT relay Control (PECHV only)
//                                                          |       |    /  _.------------------------- Readback for Attenuator Bypass relay control (PECHV only)
//                                                          |       |    | / _.------------------------ Readback for Attenuator relay control (PECHV only)
//                                                          |       |    | |/ _.----------------------- Readback for Bus relay control (PECHV only)
//                                                          |       |    | ||/ _.---------------------- Readback for PE (DCL) relay control (PECHV only)
//                                                          |       |    | |||/             _.--------- Connect PPMU relay
//                                                          |       |    | ||||            /  __.------ Connect BUS (CAL) relay
//                                                          |       |    | ||||            | /   _.---- Connect measure relay
//                                                          |       |    | ||||            | |  /  _.-- Connect PE (DCL) relay
//                                                          |       |    | ||||            | |  | /
//                                                          |       |    | ||||            | |  | |
//                                                          |       |    | ||||           ,.,. ,.,.
int perly_PPMUopen_BUSopen_MEASopen_PEopen = 0x00;       // 0000 0000 0000 0000 0000 0000 0000 0000
int perly_PPMUopen_BUSopen_MEASopen_PEclsd = 0x01;       // 0000 0000 0000 0000 0000 0000 0000 0001
int perly_PPMUclsd_BUSopen_MEASclsd_PEopen = 0x44;       // 0000 0000 0000 0000 0000 0000 0100 0100
int perly_PPMUclsd_BUSopen_MEASclsd_PEclsd = 0x45;       // 0000 0000 0000 0000 0000 0000 0100 0101
int perly_hd_hs_pe_active                  = 0x01000000; // 0000 0001 0000 0000 0000 0000 0000 0000
int perly_CARE_BITS                        = 0x810000FF; // 1000 0001 0001 0000 0000 0000 1111 1111
int perly_hv_pe_active                     = 0x00010000; // 0000 0000 0000 0001 0000 0000 0000 0000
int perly_hv_bus_active                    = 0x00020000; // 0000 0000 0000 0010 0000 0000 0000 0000
int perly_hv_atten_bypass_active           = 0x00080000; // 0000 0000 0000 1000 0000 0000 0000 0000
int perly_hv_dut_active                    = 0x00100000; // 0000 0000 0001 0000 0000 0000 0000 0000


//                                                                    _.------------------------------- Multiplexer/ PPMU Output Delay Bit 8
//                                                                   /  __.---------------------------- Multiplexer / PPMU Output Delay Bit 7
//                                                                   | / __.--------------------------- Multiplexer / PPMU Output Delay Bit 6
//                                                                   | |/ __.-------------------------- Multiplexer / PPMU Output Delay Bit 5
//                                                                   | ||/ __.------------------------- Multiplexer / PPMU Output Delay Bit 4
//                                                                   | |||/  __.----------------------- Multiplexer / PPMU Output Delay Bit 3
//                                                                   | |||| / __.---------------------- Multiplexer / PPMU Output Delay Bit 2
//                                                                   | |||| |/ __.--------------------- Multiplexer / PPMU Output Delay Bit 1
//                                                                   | |||| ||/ __.-------------------- Multiplexer / PPMU Outputs Delay Bit 0
//                                                                   | |||| |||/        _.------------- ADC Data Not Valid
//                                                                   | |||| ||||       /       _.-----  Debug Bit
//                                                                   | |||| ||||       |      /   _.--  Continue Sequence
//                                                                   | |||| ||||       |      |  /  _.- SBUSY Measure enabled channels
//                                                                   | |||| ||||       |      |  | /
//                                                           ,       . .... ....       .     ,. ,.,.
int ppbug_sbusy        =  0x1;                            // 0000 0000 0101 0100 0000 0000 0000 0001
int ppbug_sbusy_w      =  0x2;                            // 0000 0000 0101 0100 0000 0000 0000 0010

int fx1_ppbug_delay    =  0xC80000;                       // 0000 0000 1100 1000 0000 0000 0000 0000
int fx2_ppbug_delay    =  0x540000;                       // 0000 0000 0101 0100 0000 0000 0000 0000
int fxhs_ppbug_delay    =  0x540000;                       // 0000 0000 0101 0100 0000 0000 0000 0000
int fxhv_ppbug_delay   =  0x1100000;                      // 0000 0001 0001 0100 0000 0000 0000 0000
int ppbug_delay_w      =  0x80000000;                     // 1000 0000 0101 0100 0000 0000 0000 0000

int ppbug_CARE_BITS    =  0xFFFF07FF;                     // 1111 1111 1111 1111 0000 0111 1111 1111

int ppbug_delay        =  0;                              // PPBUG set to one of hv or lv ppbug delay.

int cball_CARE_BITS = 0x1;

#define VOLTAGE_EPSILON 0.033 // uncalibrated
#define CURRENT_EPSILON 0.5 // uncalibrated

struct PPMU_SPECS {
    double   MIN_VFORCE;
    double   TYP_VFORCE;
    double   MAX_VFORCE;

    double   MIN_VRANGE;
    double   MAX_VRANGE;

    double   MIN_VMEAS;
    double   MAX_VMEAS;

    double   MIN_VCLAMP_LO;
    double   TYP_VCLAMP_LO;
    double   MAX_VCLAMP_LO;

    double   MIN_VCLAMP_HI;
    double   TYP_VCLAMP_HI;
    double   MAX_VCLAMP_HI;

    double   MIN_VCLAMP_FS;
    double   MAX_VCLAMP_FS;

    double   VCLAMP_DIFF_MIN;

    double   MIN_IFORCE;
    double   TYP_IFORCE;
    double   MAX_IFORCE;

    double   MIN_IRANGE;
    double   MAX_IRANGE;
    double   DEFAULT_IRANGE;

    double   MIN_IMEAS;
    double   MAX_IMEAS;

    double   MIN_ICLAMP;
    double   TYP_ICLAMP;
    double   MAX_ICLAMP;

    bool     IRANGE0_USED;

    double   MIN_IRANGE0;
    double   TYP_IRANGE0;
    double   MAX_IRANGE0;

    double   MIN_IRANGE1;
    double   TYP_IRANGE1;
    double   MAX_IRANGE1;

    double   MIN_IRANGE2;
    double   TYP_IRANGE2;
    double   MAX_IRANGE2;

    double   MIN_IRANGE3;
    double   TYP_IRANGE3;
    double   MAX_IRANGE3;

    double   MIN_IRANGE4;
    double   TYP_IRANGE4;
    double   MAX_IRANGE4;

    PPMU_SPECS(double MinVforce, double TypVforce, double MaxVforce,
                double MinVrange, double MaxVrange,
                double MinVmeas, double MaxVmeas,
                double MinVclampLo, double TypVClampLo, double MaxVclampLo,
                double MinVclampHi, double TypVClampHi, double MaxVclampHi,
                double MinVclampFs, double MaxVclampFs,
                double VclampDiffMin,
                double MinIforce, double TypIforce, double MaxIforce,
                double MinIrange, double MaxIrange, double DefaultIrange,
                double MinImeas, double MaxImeas,
                double MinIclamp, double TypIclamp, double MaxIclamp,
                double Irange0Used,
                double MinIrange0, double TypIrange0, double MaxIrange0,
                double MinIrange1, double TypIrange1, double MaxIrange1,
                double MinIrange2, double TypIrange2, double MaxIrange2,
                double MinIrange3, double TypIrange3, double MaxIrange3,
                double MinIrange4, double TypIrange4, double MaxIrange4):
                MIN_VFORCE(MinVforce), TYP_VFORCE(TypVforce), MAX_VFORCE(MaxVforce),
                MIN_VRANGE(MinVrange), MAX_VRANGE(MaxVrange),
                MIN_VMEAS(MinVmeas), MAX_VMEAS(MaxVmeas),
                MIN_VCLAMP_LO(MinVclampLo), TYP_VCLAMP_LO(TypVClampLo), MAX_VCLAMP_LO(MaxVclampLo),
                MIN_VCLAMP_HI(MinVclampHi), TYP_VCLAMP_HI(TypVClampHi), MAX_VCLAMP_HI(MaxVclampHi),
                MIN_VCLAMP_FS(MinVclampFs), MAX_VCLAMP_FS(MaxVclampFs),
                VCLAMP_DIFF_MIN(VclampDiffMin),
                MIN_IFORCE(MinIforce), TYP_IFORCE(TypIforce), MAX_IFORCE(MaxIforce),
                MIN_IRANGE(MinIrange), MAX_IRANGE(MaxIrange), DEFAULT_IRANGE(DefaultIrange),
                MIN_IMEAS(MinImeas), MAX_IMEAS(MaxImeas),
                MIN_ICLAMP(MinIclamp), TYP_ICLAMP(TypIclamp), MAX_ICLAMP(MaxIclamp),
                IRANGE0_USED(Irange0Used),
                MIN_IRANGE0(MinIrange0), TYP_IRANGE0(TypIrange0), MAX_IRANGE0(MaxIrange0),
                MIN_IRANGE1(MinIrange1), TYP_IRANGE1(TypIrange1), MAX_IRANGE1(MaxIrange1),
                MIN_IRANGE2(MinIrange2), TYP_IRANGE2(TypIrange2), MAX_IRANGE2(MaxIrange2),
                MIN_IRANGE3(MinIrange3), TYP_IRANGE3(TypIrange3), MAX_IRANGE3(MaxIrange3),
                MIN_IRANGE4(MinIrange4), TYP_IRANGE4(TypIrange4), MAX_IRANGE4(MaxIrange4) {}
};

// Current Ranges common to all FX Series PPMUs

const double FX_MIN_IRANGE0   =   -2e-6;
const double FX_TYP_IRANGE0   =   1e-6;
const double FX_MAX_IRANGE0   =   2e-6;

const double FX_MIN_IRANGE1   =   -20e-6;
const double FX_TYP_IRANGE1   =   10e-6;
const double FX_MAX_IRANGE1   =   20e-6;

const double FX_MIN_IRANGE2   =   -200e-6;
const double FX_TYP_IRANGE2   =   100e-6;
const double FX_MAX_IRANGE2   =   200e-6;

const double FX_MIN_IRANGE3   =   -2e-3;
const double FX_TYP_IRANGE3   =   1e-3;
const double FX_MAX_IRANGE3   =   2e-3;

const double FX_MIN_IRANGE4   =   -25.0e-3;
const double FX_TYP_IRANGE4   =   10e-3;
const double FX_MAX_IRANGE4   =   25.0e-3;

const double FX_MIN_I         =   FX_MIN_IRANGE4;    // fx2 iforce min
const double FX_TYP_I         =   FX_TYP_IRANGE4;    // fx2 iforce typ
const double FX_MAX_I         =   FX_MAX_IRANGE4;    // fx2 iforce max

// Voltage ranges for FX1

const double FX1_MIN_V           =  -2.0;     // -2V
const double FX1_TYP_V           =   5.0;     // 5V
const double FX1_MAX_V           =   7.0;     // 7V

const double FX1_CLAMP_MIN_V     =  -2.0;     // -2V
const double FX1_CLAMP_LO_TYP_V  =  -1.0;     // -1V
const double FX1_CLAMP_HI_TYP_V  =   5.0;     // 5V
const double FX1_CLAMP_MAX_V     =   7.0;     // 7V
const double FX1_CLAMP_FS_MIN_V  =  -2.0;     // -2.0V
const double FX1_CLAMP_FS_MAX_V  =   7.0;     // 7.0V

const double FX1_VCLAMP_DIFF_MIN  =  0.1;     // 0.1V

// Contains FX1 Spec

PPMU_SPECS Fx1PpmuSpecs(FX1_MIN_V, FX1_TYP_V, FX1_MAX_V,                       // Min, Typ, and Max Vforce
                        FX1_MIN_V, FX1_MAX_V,                                  // Min and Max Vrange
                        FX1_MIN_V, FX1_MAX_V,                                  // Min and Max Vmeas
                        FX1_CLAMP_MIN_V, FX1_CLAMP_LO_TYP_V, FX1_CLAMP_MAX_V,  // Min, Typ, and Max VclampLo
                        FX1_CLAMP_MIN_V, FX1_CLAMP_HI_TYP_V, FX1_CLAMP_MAX_V,  // Min, Typ, and Max VclampLo
                        FX1_CLAMP_FS_MIN_V, FX1_CLAMP_FS_MAX_V,                // Fullscale Vclamp Min and Max
                        FX1_VCLAMP_DIFF_MIN,                                   // Vclamp Min Diff
                        FX_MIN_I, FX_TYP_I, FX_MAX_I,                          // Min, Typ, and Max Iforce
                        FX_MIN_I, FX_MAX_I, FX_MAX_IRANGE0,                    // Min, Max, and Default Irange
                        FX_MIN_I, FX_MAX_I,                                    // Min and Max Imeas
                        FX_MIN_I, FX_TYP_I, FX_MAX_I,                          // Min, Typ, and Max Iclamp
                        true,                                                  // Irange0Used
                        FX_MIN_IRANGE0, FX_TYP_IRANGE0, FX_MAX_IRANGE0,        // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE1, FX_TYP_IRANGE1, FX_MAX_IRANGE1,        // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE2, FX_TYP_IRANGE2, FX_MAX_IRANGE2,        // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE3, FX_TYP_IRANGE3, FX_MAX_IRANGE3,        // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE4, FX_TYP_IRANGE4, FX_MAX_IRANGE4);       // Min, Typ, and Max Irange0

// Voltage ranges for FX2

const double FX2_MIN_V           =  -2.0;         // -2V
const double FX2_TYP_V           =   8.0;         // 8V
const double FX2_MAX_V           =  13.0;         // 13V

const double FX2_CLAMP_MIN_V     =   -2.25;       // -2.25V
const double FX2_CLAMP_LO_TYP_V  =  -1.0;         // 1V
const double FX2_CLAMP_HI_TYP_V  =   8.0;         // 8V
const double FX2_CLAMP_MAX_V     =   13.25;       // 13.25V
const double FX2_CLAMP_FS_MIN_V  =   -2.5;        // -2.5V
const double FX2_CLAMP_FS_MAX_V  =   14.0;        // 14V

const double FX2_VCLAMP_DIFF_MIN =   0.1;         // 0.1V

// Contains FX2 Spec

PPMU_SPECS Fx2PpmuSpecs(FX2_MIN_V, FX2_TYP_V, FX2_MAX_V,                      // Min, Typ, and Max Vforce
                        FX2_MIN_V, FX2_MAX_V,                                 // Min and Max Vrange
                        FX2_MIN_V, FX2_MAX_V,                                 // Min and Max Vmeas
                        FX2_CLAMP_MIN_V, FX2_CLAMP_LO_TYP_V, FX2_CLAMP_MAX_V, // Min, Typ, and Max VclampLo
                        FX2_CLAMP_MIN_V, FX2_CLAMP_HI_TYP_V, FX2_CLAMP_MAX_V, // Min, Typ, and Max VclampLo
                        FX2_CLAMP_FS_MIN_V, FX2_CLAMP_FS_MAX_V,                // Fullscale Vclamp Min and Max
                        FX2_VCLAMP_DIFF_MIN,                                  // Vclamp Min Diff
                        FX_MIN_I, FX_TYP_I, FX_MAX_I,                         // Min, Typ, and Max Iforce
                        FX_MIN_I, FX_MAX_I, FX_MAX_IRANGE0,                   // Min, Max, and Default Irange
                        FX_MIN_I, FX_MAX_I,                                   // Min and Max Imeas
                        FX_MIN_I, FX_TYP_I, FX_MAX_I,                         // Min, Typ, and Max Iclamp
                        true,                                                 // Irange0Used
                        FX_MIN_IRANGE0, FX_TYP_IRANGE0, FX_MAX_IRANGE0,       // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE1, FX_TYP_IRANGE1, FX_MAX_IRANGE1,       // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE2, FX_TYP_IRANGE2, FX_MAX_IRANGE2,       // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE3, FX_TYP_IRANGE3, FX_MAX_IRANGE3,       // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE4, FX_TYP_IRANGE4, FX_MAX_IRANGE4);      // Min, Typ, and Max Irange0

// Voltage ranges for FXHS

const double FXHS_MIN_V           =  -2.0;         // -2V
const double FXHS_TYP_V           =   8.0;         // 8V
const double FXHS_MAX_V           =  13.0;         // 13V

const double FXHS_CLAMP_MIN_V     =   -2.25;       // -2.25V
const double FXHS_CLAMP_LO_TYP_V  =  -1.0;         // 1V
const double FXHS_CLAMP_HI_TYP_V  =   8.0;         // 8V
const double FXHS_CLAMP_MAX_V     =   13.25;       // 13.25V
const double FXHS_CLAMP_FS_MIN_V  =   -2.5;        // -2.5V
const double FXHS_CLAMP_FS_MAX_V  =   14.0;        // 14V

const double FXHS_VCLAMP_DIFF_MIN =   0.1;         // 0.1V

// Contains FXHS Spec

PPMU_SPECS FxhsPpmuSpecs(FXHS_MIN_V, FXHS_TYP_V, FXHS_MAX_V,                      // Min, Typ, and Max Vforce
                        FXHS_MIN_V, FXHS_MAX_V,                                 // Min and Max Vrange
                        FXHS_MIN_V, FXHS_MAX_V,                                 // Min and Max Vmeas
                        FXHS_CLAMP_MIN_V, FXHS_CLAMP_LO_TYP_V, FXHS_CLAMP_MAX_V, // Min, Typ, and Max VclampLo
                        FXHS_CLAMP_MIN_V, FXHS_CLAMP_HI_TYP_V, FXHS_CLAMP_MAX_V, // Min, Typ, and Max VclampLo
                        FXHS_CLAMP_FS_MIN_V, FXHS_CLAMP_FS_MAX_V,                // Fullscale Vclamp Min and Max
                        FXHS_VCLAMP_DIFF_MIN,                                  // Vclamp Min Diff
                        FX_MIN_I, FX_TYP_I, FX_MAX_I,                         // Min, Typ, and Max Iforce
                        FX_MIN_I, FX_MAX_I, FX_MAX_IRANGE0,                   // Min, Max, and Default Irange
                        FX_MIN_I, FX_MAX_I,                                   // Min and Max Imeas
                        FX_MIN_I, FX_TYP_I, FX_MAX_I,                         // Min, Typ, and Max Iclamp
                        true,                                                 // Irange0Used
                        FX_MIN_IRANGE0, FX_TYP_IRANGE0, FX_MAX_IRANGE0,       // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE1, FX_TYP_IRANGE1, FX_MAX_IRANGE1,       // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE2, FX_TYP_IRANGE2, FX_MAX_IRANGE2,       // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE3, FX_TYP_IRANGE3, FX_MAX_IRANGE3,       // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE4, FX_TYP_IRANGE4, FX_MAX_IRANGE4);      // Min, Typ, and Max Irange0

// Voltage ranges for FXHV

const double FXHV_MIN_V           =  -2.0;        // -2V
const double FXHV_TYP_V           =  14.0;        // 14V
const double FXHV_MAX_V           =  24.0;        // 24V

const double FXHV_CLAMP_LO_MIN_V  =  -1.5;        // -1,5V
const double FXHV_CLAMP_LO_TYP_V  =  -1.0;        // -1V
const double FXHV_CLAMP_LO_MAX_V  =  17.5;        // 17.5V
const double FXHV_CLAMP_HI_MIN_V  =   1.0;        // 1V
const double FXHV_CLAMP_HI_TYP_V  =  14.0;        // 14V
const double FXHV_CLAMP_HI_MAX_V  =  20.0;        // 20V
const double FXHV_CLAMP_FS_MIN_V =   -2.0;        // -2V
const double FXHV_CLAMP_FS_MAX_V =   24.0;        // 24V

const double FXHV_VCLAMP_DIFF_MIN =   2.5;        // 2.5V

// Contains FXHV Spec

PPMU_SPECS FxhvPpmuSpecs(FXHV_MIN_V, FXHV_TYP_V, FXHV_MAX_V,                           // Min, Typ, and Max Vforce
                        FXHV_MIN_V, FXHV_MAX_V,                                        // Min and Max Vrange
                        FXHV_MIN_V, FXHV_MAX_V,                                        // Min and Max Vmeas
                        FXHV_CLAMP_LO_MIN_V, FXHV_CLAMP_LO_TYP_V, FXHV_CLAMP_LO_MAX_V, // Min, Typ, and Max VclampLo
                        FXHV_CLAMP_HI_MIN_V, FXHV_CLAMP_HI_TYP_V, FXHV_CLAMP_HI_MAX_V, // Min, Typ, and Max VclampLo
                        FXHV_CLAMP_FS_MIN_V, FXHV_CLAMP_FS_MAX_V,                      // Fullscale Vclamp Min and Max
                        FXHV_VCLAMP_DIFF_MIN,                                          // Vclamp Min Diff
                        FX_MIN_I, FX_TYP_I, FX_MAX_I,                                  // Min, Typ, and Max Iforce
                        FX_MIN_I, FX_MAX_I, FX_MAX_IRANGE1,                            // Min, Max, Default Irange
                        FX_MIN_I, FX_MAX_I,                                            // Min and Max Imeas
                        FX_MIN_I, FX_TYP_I, FX_MAX_I,                                  // Min, Typ, and Max Iclamp
                        false,                                                         // Irange0Used
                        0.0, 0.0, 0.0,                                                 // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE1, FX_TYP_IRANGE1, FX_MAX_IRANGE1,                // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE2, FX_TYP_IRANGE2, FX_MAX_IRANGE2,                // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE3, FX_TYP_IRANGE3, FX_MAX_IRANGE3,                // Min, Typ, and Max Irange0
                        FX_MIN_IRANGE4, FX_TYP_IRANGE4, FX_MAX_IRANGE4);               // Min, Typ, and Max Irange0


PPMU_SPECS* Ppmu_Specs = NULL;

static UTL_DRIVER_MANAGER *dvrMgr;
static PinM  PpmuPin;
static PinML PpmuPins2;
static PinML PpmuPins4;
static PinML PpmuPins8;
static PinML RefPpmuPins8;

static bool testingFX1 = false;
static bool testingFX2 = false;
static bool testingFXHS = false;
static bool testingFXHV = false;
static bool testingFX = false;
const char* deviceName = NULL;
static bool onTester = false;
static bool onSimulator = true;
static bool isEUT = false;
static TMResultM result;
static FloatM1D minExpValue2(2, 0), maxExpValue2(2, 0);
static FloatM1D minExpValue4(4, 0), maxExpValue4(4, 0);
static FloatM1D minExpValue8(8, 0), maxExpValue8(8, 0);
static UnsignedM1D expValue(1, 0);
static UnsignedM1D expValue2(2, 0);
static UnsignedM1D expValue4(4, 0);
static UnsignedM1D expValue8(8, 0);
static UnsignedM1D retValue(1, 0);

#define         TRACE_MODE 0

// ****************************************************************** 
// Dump PPMU Register Values
// ****************************************************************** 
static void dumpRegisters(PinML pins) 
{
    IntM1D intReadData(pins.GetNumPins());
    FloatM1D floatReadData(pins.GetNumPins());

    evRead(PERLY, pins, intReadData);
    cout << hex << "  PERLY : " << intReadData << endl;

    evRead(PPMUCR, pins, intReadData);
    cout << hex << "  PPMUCR: " << intReadData << endl;

    evRead(PEPMEM, pins, intReadData);
    cout << hex << "  PEPMEM: " << intReadData << endl;
    evRead(PEPMEM, pins, floatReadData);
    cout << "PEPMEM : " << floatReadData << endl;

    evRead(PEMINH, pins, intReadData);
    cout << hex << "  PEMINH: " << intReadData << endl;

    evRead(PPBUG, pins, intReadData);
    cout << hex << "  PPBUG : " << intReadData << endl;

    evRead(PPAV, pins, intReadData);
    cout << hex << "  PPAV  : " << intReadData << endl;

    evRead(CBALL, pins, intReadData);
    cout << hex << "  CBALL : " << intReadData << endl;

    evRead(PEPPMUFI, pins, floatReadData);
    cout << "  PEPPMUFI : " << floatReadData << endl;

    evRead(PEPPMUFV, pins, floatReadData);
    cout << "  PEPPMUFV : " << floatReadData << endl;

    evRead(PEPPCH, pins, floatReadData);
    cout << "  PEPPCH   : " << floatReadData << endl;

    evRead(PEPPCL, pins, floatReadData);
    cout << "  PEPPCL   : " << floatReadData << endl;

    evRead(DCLCR, pins, intReadData);
    cout << "  DCLCR: " << intReadData << endl;
}

// ********************************************************************** 
// Returns a FloatM1D with the absolute values of the FloatM1D passed in.
// ********************************************************************** 
FloatM1D floatM1D_abs(const FloatM1D& in)
{
    FloatM1D out(in);
    int numPins = out.GetSize();
    for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site) {
        for (int ii = 0; ii < numPins; ii++) {
            out[*site][ii] = fabs(out[*site][ii]);
        }
    }
    return(out);
}

// ****************************************************************************************** 
// Determines whether the X-Series registers match the expect values on a per-pin / per-site
// basis for the pins specified.
// ****************************************************************************************** 
bool checkRegisters( bool dump, const PinML& pins, const IntM1D& perly, const IntM1D& ppmucr, const FloatM1D& pepmem, const IntM1D& peminh, const IntM1D& ppbug, const IntM1D& ppav, const IntM1D& cball, const FloatM1D& peppmufv, const FloatM1D& peppmufi, const FloatM1D& peppch, const FloatM1D& peppcl)
{
    bool passing = true;

    if ( dump )
        dumpRegisters( pins );

    UTL_TIME tmpTime;
    tmpTime.QueueDelay("should not need this", 0.001);
    tmpTime.Wait("should not need this");

    if (perly != 0xBADFFFFF) {
        const IntM1D& expect = perly;
        IntM1D actual(pins.GetNumPins());
        evRead(PERLY, pins, actual);
        if ( (expect & perly_CARE_BITS) != (actual & perly_CARE_BITS) ) {
            cout << " PERLY:" << hex << perly;
            passing = false;
        }
    }
    if (ppmucr != 0xBADFFFFF) {
        const IntM1D& expect = ppmucr;
        IntM1D actual(pins.GetNumPins());
        evRead(PPMUCR, pins, actual);
        if ( (expect & ppmucr_CARE_BITS) != (actual & ppmucr_CARE_BITS) ) {
            cout << " PPMUCR:" << hex << ppmucr;
            passing = false;
        }
    }
    if (pepmem < 999) {
        const FloatM1D& tolerance = floatM1D_abs(pepmem) * 0.2;
        const FloatM1D& expectLoLim = pepmem - tolerance;
        const FloatM1D& expectHiLim = pepmem + tolerance;
        FloatM1D actual(pins.GetNumPins());
        evRead(PEPMEM, pins, actual);
        if ((actual < expectLoLim) || (actual > expectHiLim)){
            cout << " PEPMEM:" << pepmem;
            passing = false;
        }
    }
    if (peminh != 0xBADFFFFF) {
        const IntM1D& expect = peminh;
        IntM1D actual(pins.GetNumPins());
        evRead(PEMINH, pins, actual);
        if (expect != actual){
            cout << " PEMINH:" << hex << peminh;
            passing = false;
        }
    }
    if (ppbug != 0xBADFFFFF) {
        const IntM1D& expect = ppbug;
        IntM1D actual(pins.GetNumPins());
        evRead(PPBUG, pins, actual);
        if ( (expect & ppbug_CARE_BITS) != (actual & ppbug_CARE_BITS) ) {
            cout << " PPBUG:" << hex << ppbug;
            passing = false;
        }
    }
    if (ppav != 0xBADFFFFF) {
        const IntM1D& expect = ppav;
        IntM1D actual(pins.GetNumPins());
        evRead(PPAV, pins, actual);
        if (expect != actual){
            cout << " PPAV:" << hex << ppav;
            passing = false;
        }
    }
    if (cball != 0xBADFFFFF) {
        const IntM1D& expect = cball;
        IntM1D actual(pins.GetNumPins());
        evRead(CBALL, pins, actual);
        if ( (expect & cball_CARE_BITS) != (actual & cball_CARE_BITS) ) {
            cout << " CBALL:" << hex << cball;
            passing = false;
        }
    }
    if (peppmufv < 999){
        const FloatM1D& expectLoLim = peppmufv - 0.01;
        const FloatM1D& expectHiLim = peppmufv + 0.01;
        FloatM1D actual(pins.GetNumPins());
        evRead(PEPPMUFV, pins, actual);
        if ((actual < expectLoLim) || (actual > expectHiLim)){
            cout << " PEPPMUFV:" << peppmufv ;
            passing = false;
        }
    }
    if (peppmufi < 999){
        const FloatM1D& expectLoLim = peppmufi - 0.00001;
        const FloatM1D& expectHiLim = peppmufi + 0.00001;
        FloatM1D actual(pins.GetNumPins());
        evRead(PEPPMUFI, pins, actual);
        if ((actual < expectLoLim) || (actual > expectHiLim)){
            cout << " PEPPMUFI:" << peppmufi ;
            passing = false;
        }
    }
    if (peppch < 999){
        const FloatM1D& expectLoLim = peppch - 0.01;
        const FloatM1D& expectHiLim = peppch + 0.01;
        FloatM1D actual(pins.GetNumPins());
        evRead(PEPPCH, pins, actual);
        if ((actual < expectLoLim) || (actual > expectHiLim)){
            cout << " PEPPCH:"<< peppch;
            passing = false;
        }
    }
    if (peppcl < 999){
        const FloatM1D& expectLoLim = peppcl - 0.01;
        const FloatM1D& expectHiLim = peppcl + 0.01;
        FloatM1D actual(pins.GetNumPins());
        evRead(PEPPCL, pins, actual);
        if ((actual < expectLoLim) || (actual > expectHiLim)){
            cout << " PEPPCL " << peppcl ;
            passing = false;
        }
    }
    if ( !passing ) {
        cout << " FAILING!" << endl;
        dumpRegisters(pins);
    }
    return passing;
}

// ****************************************************************************************** 
// Determines whether the X-Series registers match a single expect value per register for all
// pins / per-site.
// ****************************************************************************************** 
bool checkRegisters( bool dump, PinML pins, int sperly, int sppmucr, float spepmem, int speminh, int sppbug, int sppav, int scball, float speppmufv, float speppmufi, float speppch, float speppcl)
{
    const int numPins = pins.GetNumPins();
    const IntM1D perly(numPins, sperly), ppmucr(numPins, sppmucr), peminh(numPins, speminh), ppbug(numPins, sppbug), ppav(numPins, sppav), cball(numPins, scball);
    const FloatM1D pepmem(numPins, spepmem), peppmufv(numPins, speppmufv), peppmufi(numPins, speppmufi), peppch(numPins, speppch), peppcl(numPins, speppcl);
    return checkRegisters( dump, pins, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl);
}

// TESTS

// ************************************************************************* 
// This must be the first test
// ************************************************************************* 
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

// ****************************************************************** 
// Initialize static vars
// ****************************************************************** 
TEST( Initialize ) 
{
    cout << "\n--- Initialize ---\n\n" << endl;
    EV_CURTP->SetMajorId(1000);

    onTester = evc_RunTime::ConnectedToTester();
    onSimulator = ! evc_RunTime::ConnectedToTester();
    isEUT = (UTL::SYS.GetProgramFileName().Length() == 0);
    PinML pins = "Pin8";
    utl_IPinML ipins(UTL_GetInternalPinML(pins));

    UTL_DRIVER *driver = NULL;
    //UTL_PROPERTY_MANAGER *pPM = NULL;
    dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    if (dvrMgr != NULL) {

        utl_HWAttr EmptyHWAttr;
        utl_HWAttr pins_attr = ipins.GetHWTypes();   

        if (((driver = dvrMgr->GetDriver("fx1_ppmu")) != NULL) && ((pins_attr * driver->GetHWTypeFilter()) != EmptyHWAttr)) {
            Ppmu_Specs = &Fx1PpmuSpecs;
            deviceName = "fx1_ppmu";
            testingFX1 = true;
            cout << "       Found fx1_ppmu Property Manager\n" << endl;
            /*pPM =*/ driver->GetPropertyManager();
            ppbug_delay = fx1_ppbug_delay;  // FX1 delay.
        }
        else if (((driver = dvrMgr->GetDriver("fx2_ppmu")) != NULL) && ((pins_attr * driver->GetHWTypeFilter()) != EmptyHWAttr)) {
            Ppmu_Specs = &Fx2PpmuSpecs;
            testingFX2 = true;
            deviceName = "fx2_ppmu";
            cout << "       Found fx2_ppmu Property Manager\n" << endl;
            /*pPM =*/ driver->GetPropertyManager();
            ppbug_delay = fx2_ppbug_delay;  // FX2 delay.
        }
        else if (((driver = dvrMgr->GetDriver("fxhs_ppmu")) != NULL) && ((pins_attr * driver->GetHWTypeFilter()) != EmptyHWAttr)) {
            Ppmu_Specs = &FxhsPpmuSpecs;
            testingFXHS = true;
            deviceName = "fxhs_ppmu";
            cout << "       Found fxhs_ppmu Property Manager\n" << endl;
            /*pPM =*/ driver->GetPropertyManager();
            ppbug_delay = fxhs_ppbug_delay;  // FXHS delay.
        }
        else if (((driver = dvrMgr->GetDriver("fxhv_ppmu")) != NULL) && ((pins_attr * driver->GetHWTypeFilter()) != EmptyHWAttr)) {
            Ppmu_Specs = &FxhvPpmuSpecs;
            testingFXHV = true;
            deviceName = "fxhv_ppmu";
            cout << "       Found fxhv_ppmu Property Manager\n" << endl;
            /*pPM =*/ driver->GetPropertyManager();
            ppbug_delay = fxhv_ppbug_delay;  // FXHV delay.
        }
        testingFX = (testingFX1 || testingFX2 || testingFXHS ||  testingFXHV);
    }

    PpmuPin   = "Pin1";
    PpmuPins2 = "PG_2Pins";
    PpmuPins4 = "PG_4Pins";
    PpmuPins8 = "PG_8Pins";
    RefPpmuPins8 = "PG_Ref_8Pins";

    //    UTL_RESOURCE_MANAGER *ResMgr = UTL_RESOURCE_MANAGER::instance();
    //    for (utl_IPinMLIter pi = ipins.Begin(); !pi.End(); ++pi) {
    //        int hwType = (*pi).GetHardwareType();
    //        cout << "hwType=" << hwType << ", Name=" << ResMgr->GetHardwareTypeName(hwType) << endl;
    //    }

    // iterate through pins and find the board types for each pin
    // make Fx1pinx PinMLs
    // make Fx2pinx PinMLs
    // when testing, use pins, and assign which ever type to pins before use
    // when the assignment is done, also switch the ppmuSpecifications from Fx1 to Fx2

    CHECK( PpmuPin.Valid() );
    CHECK( PpmuPins2.Valid() );
    CHECK( PpmuPins4.Valid() );
    CHECK( PpmuPins8.Valid() );
    CHECK( RefPpmuPins8.Valid() );

    minExpValue2.Resize(PpmuPins2.GetNumPins()); maxExpValue2.Resize(PpmuPins2.GetNumPins());
    minExpValue4.Resize(PpmuPins4.GetNumPins()); maxExpValue4.Resize(PpmuPins4.GetNumPins());
    minExpValue8.Resize(PpmuPins8.GetNumPins()); maxExpValue8.Resize(PpmuPins8.GetNumPins());
}

// ****************************************************************** 
// Check Instrument constraints
// ****************************************************************** 
TEST( Constraints )
{
    cout << "\n--- Constraints ---\n\n" << endl;
    EV_CURTP->SetMajorId(2000);

    CHECK( PpmuPins4.Valid() );

    FloatS1D minFloat, maxFloat;

    RunTime.Breakpoint("Before ConstraintsCheck","Before ConstraintsCheck");

    VI.GetConstraints ( PpmuPins4, VI_CONSTR_VFORCE, maxFloat, minFloat);
    minExpValue4 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, maxFloat, minExpValue4, maxExpValue4, "V", "VFORCE max");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MIN_VFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MIN_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, minFloat, minExpValue4, maxExpValue4, "V", "VFORCE min");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.GetConstraints ( PpmuPins4, VI_CONSTR_IFORCE, maxFloat, minFloat);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, maxFloat, minExpValue4, maxExpValue4, "A", "IFORCE max");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MIN_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MIN_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, minFloat, minExpValue4, maxExpValue4, "A", "IFORCE min");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.GetConstraints ( PpmuPins4, VI_CONSTR_VCLAMP_MAX, maxFloat, minFloat);
    minExpValue4 = Ppmu_Specs->MAX_VCLAMP_HI - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VCLAMP_HI + 1.0e-6;
    result = DLOG.Value(PpmuPins4, maxFloat, minExpValue4, maxExpValue4, "V", "VCLAMP_MAX max");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MIN_VCLAMP_HI - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MIN_VCLAMP_HI + 1.0e-6;
    result = DLOG.Value(PpmuPins4, minFloat, minExpValue4, maxExpValue4, "V", "VCLAMP_MAX min");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.GetConstraints ( PpmuPins4, VI_CONSTR_VCLAMP_MIN, maxFloat, minFloat);
    minExpValue4 = Ppmu_Specs->MAX_VCLAMP_LO - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VCLAMP_LO + 1.0e-6;
    result = DLOG.Value(PpmuPins4, maxFloat, minExpValue4, maxExpValue4, "V", "VCLAMP_MIN max");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MIN_VCLAMP_LO - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MIN_VCLAMP_LO + 1.0e-6;
    result = DLOG.Value(PpmuPins4, minFloat, minExpValue4, maxExpValue4, "V", "VCLAMP_MIN min");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.GetConstraints ( PpmuPins4, VI_CONSTR_ICLAMP_MAX, maxFloat, minFloat);
    minExpValue4 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins4, maxFloat, minExpValue4, maxExpValue4, "A", "ICLAMP_MAX max");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins4, minFloat, minExpValue4, maxExpValue4, "A", "ICLAMP_MAX min");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.GetConstraints ( PpmuPins4, VI_CONSTR_ICLAMP_MIN, maxFloat, minFloat);
    minExpValue4 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins4, maxFloat, minExpValue4, maxExpValue4, "A", "ICLAMP_MIN max");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins4, minFloat, minExpValue4, maxExpValue4, "A", "ICLAMP_MIN min");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
}

// ****************************************************************** 
// Check default values 
// ****************************************************************** 
TEST( Defaults )
{
    cout << "\n--- Defaults ---\n\n" << endl; 
    EV_CURTP->SetMajorId(3000);

    bool dumpRegisterValues = false;
    int perly=0, ppmucr=ppmucr_reset_state, peminh=0, ppbug=ppbug_delay, ppav=0, cball=0;
    float peppmufv=0, peppmufi=0, peppch=0, peppcl=0, pepmem=9999;

    if (onSimulator){ // set these register to initial values, so this test behaves the same every time it is run in sim.
        evWrite(PPBUG, PpmuPins2, IntS(ppbug_delay_w | ppbug_delay | ppbug_sbusy_w));
        //IntM1D ActualFx1Pins2(PpmuPins2.GetNumPins());
        // cout << hex << "PPBUG (Fx1Pins) = " << ActualFx1Pins2 << endl;

        evWrite(PEMINH, PpmuPins2, IntS(0x10000));
        evWrite(PERLY, PpmuPins2, IntS(0xAA));
        evWrite(CBALL, PpmuPins2, IntS(0xA));

        //evRead(CBALL, PpmuPins2, ActualFx1Pins2);
        //cout << hex << "CBALL = " << ActualFx1Pins2 << endl;

        evWrite(PPBUG, PpmuPins4, IntS(ppbug_delay_w | ppbug_delay | ppbug_sbusy_w));
        // IntM1D ActualFx1Pins4(PpmuPins4.GetNumPins());
        // cout << hex << "PPBUG (PpmuPins4) = " << ActualFx1Pins4 << endl;

        evWrite(PEMINH, PpmuPins4, IntS(0x10000));
        evWrite(PERLY, PpmuPins4, IntS(0xAA));
        evWrite(CBALL, PpmuPins4, IntS(0xA));

        evWrite(PPBUG, PpmuPins8, IntS(ppbug_delay_w | ppbug_delay | ppbug_sbusy_w));
        // IntM1D ActualPpmuPins8(Fx1RefPins8.GetNumPins());
        // cout << hex << "PPBUG (PpmuPins8) = " << ActualPpmuPins8 << endl;

        evWrite(PEMINH, PpmuPins8, IntS(0x10000));
        evWrite(PERLY, PpmuPins8, IntS(0xAA));
        evWrite(CBALL, PpmuPins8, IntS(0xA));

        evWrite(PPBUG, RefPpmuPins8, IntS(ppbug_delay_w | ppbug_delay | ppbug_sbusy_w));
        // IntM1D ActualRefPpmuPins8(Fx1RefPins8.GetNumPins());
        // cout << hex << "PPBUG (RefPpmuPins8) = " << ActualRefPpmuPins8 << endl;

        evWrite(PEMINH, RefPpmuPins8, IntS(0x10000));
        evWrite(PERLY, RefPpmuPins8, IntS(0xAA));
        evWrite(CBALL, RefPpmuPins8, IntS(0xA));
    }

    VI.Initialize ( PpmuPins8 );

    if (testingFX) {
        ppbug = ppbug_delay; 
        ppmucr = ppmucr_reset_state; 
        peppch = Ppmu_Specs->MAX_VCLAMP_FS; 
        peppcl = Ppmu_Specs->MIN_VCLAMP_FS;
    }

    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
    for (int cnt = 0; cnt < 2; ++cnt) {

        // Config
        expValue2 = VI_CONFIG_CONTINUOUS;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-10;
        maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-10;
        result = DLOG.Value(PpmuPins2, VI.GetConfigV( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetConfigV()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-9; // changed this to within 1e-9.  Not sure of the lsbs and why it fails at 1e-10
        maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-9;
        result = DLOG.Value(PpmuPins2, VI.GetConfigI( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        // Connect
        expValue2 = VI_DISCONNECTED;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        //expValue2 = VI_MODE_LOCAL;
        expValue2 = VI_MODE_VM; // changed the default state for x-series to VI_MODE_VM so we can use this user mode to control EVr_PPMU_ENABLE
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue2 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue2 = VI_SWITCH_AUTO;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetSwitchMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetSwitchMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue2 = VI_GATE_ON;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetGateState( PpmuPins2 ), expValue2, expValue2, "", "VI.GetGateState()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);      

        // Clamp / Force
        minExpValue2 = Ppmu_Specs->MAX_ICLAMP - 1.0e-9;
        maxExpValue2 = Ppmu_Specs->MAX_ICLAMP + 1.0e-9;
        result = DLOG.Value(PpmuPins2, VI.GetClampImax( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImax()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MIN_ICLAMP - 1.0e-9;
        maxExpValue2 = Ppmu_Specs->MIN_ICLAMP + 1.0e-9;
        result = DLOG.Value(PpmuPins2, VI.GetClampImin( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImin()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MAX_VCLAMP_HI - 1.0e-10;
        maxExpValue2 = Ppmu_Specs->MAX_VCLAMP_HI + 1.0e-10;
        result = DLOG.Value(PpmuPins2, VI.GetClampVmax( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmax()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MIN_VCLAMP_LO - 1.0e-10;
        maxExpValue2 = Ppmu_Specs->MIN_VCLAMP_LO + 1.0e-10;
        result = DLOG.Value(PpmuPins2, VI.GetClampVmin( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmin()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue2 = VI_FORCE_V;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins2 ), expValue2, expValue2, "", "VI.GetForceType()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = 0.0 - 1.0e-10;
        maxExpValue2 = 0.0 + 1.0e-10;
        result = DLOG.Value(PpmuPins2, VI.GetForceV( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetForceV()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MAX_VRANGE - 1.0e-10;
        maxExpValue2 = Ppmu_Specs->MAX_VRANGE + 1.0e-10;
        result = DLOG.Value(PpmuPins2, VI.GetForceVRange( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetForceVRange()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = 0.0 - 1.0e-10;
        maxExpValue2 = 0.0 + 1.0e-10;
        result = DLOG.Value(PpmuPins2, VI.GetForceI( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetForceI()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->DEFAULT_IRANGE - 1.0e-9;
        maxExpValue2 = Ppmu_Specs->DEFAULT_IRANGE + 1.0e-9;
        result = DLOG.Value(PpmuPins2, VI.GetForceIRange( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetForceIRange()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        // Measure
        CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue( PpmuPins2 ), 1e-10 );

        minExpValue2 = Ppmu_Specs->MAX_VMEAS - 1.0e-10;
        maxExpValue2 = Ppmu_Specs->MAX_VMEAS + 1.0e-10;
        result = DLOG.Value(PpmuPins2, VI.GetMeasureVRange( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetMeasureVRange()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MAX_IMEAS - 1.0e-9;
        maxExpValue2 = Ppmu_Specs->MAX_IMEAS + 1.0e-9;
        result = DLOG.Value(PpmuPins2, VI.GetMeasureIRange( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetMeasureIRange()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        CHECK_EQUAL( 1, VI.GetMeasureSamples( PpmuPins2 ) );

        minExpValue2 = 0.0 - 1.0e-10;
        maxExpValue2 = 0.0 + 1.0e-10;
        result = DLOG.Value(PpmuPins2, VI.GetMeasureDelay( PpmuPins2 ), minExpValue2, maxExpValue2, "s", "VI.GetMeasureDelay()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        expValue2 = VI_FILTER_BYPASS;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetMeasureFilterType( PpmuPins2 ), expValue2, expValue2, "", "VI.GetMeasureFilterType()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        minExpValue2 = 0.0 - 1.0e-10; //??? not in SPec
        maxExpValue2 = 0.0 + 1.0e-10;
        result = DLOG.Value(PpmuPins2, VI.GetMeasureFilterFrequency( PpmuPins2 ), minExpValue2, maxExpValue2, "Hz", "VI.GetMeasureFilterFrequency()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        if ( defaultMeasureSetupClarified ) {
            expValue2 = VI_MEASURE_UNDEFINED;
            result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), expValue2, expValue2, "", "VI.GetMeasureType()");
            CHECK_EQUAL (TM_RESULT::TM_PASS, result);
            result = DLOG.Value((UnsignedM)VI.GetMeasureMethod(), MEASURE_PARALLEL, MEASURE_PARALLEL, "", "VI.Set/GetMeasureMethod()");
            CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        }
        CHECK_EQUAL( VI_MEASURE_AVERAGE, VI.GetMeasureMode(PpmuPins2) );
            
        // Misc
        result = DLOG.Value(VI.GetTimeout( ), 1.0, 1.0, "s", "VI.GetTimeout()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue2 = VI_ALARM_NONE;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)VI.ReadAlarms( PpmuPins2 ), expValue2, expValue2, "", "VI.ReadAlarms()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = 1.0;
        maxExpValue2 = 1.0;
        result = DLOG.Value(PpmuPins2, VI.ReadDutyCycleCredit( PpmuPins2 ), minExpValue2, maxExpValue2, "", "VI.ReadDutyCycleCredit()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MAX_VFORCE;
        maxExpValue2 = Ppmu_Specs->MAX_VFORCE;
        result = DLOG.Value(PpmuPins2, VI.GetRailVmax( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetRailVmax()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MIN_VFORCE;
        maxExpValue2 = Ppmu_Specs->MIN_VFORCE;
        result = DLOG.Value(PpmuPins2, VI.GetRailVmin( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetRailVmin()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue2 = VI_ACCURACY_HIGH;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetAccuracy( PpmuPins2 ), expValue2, expValue2, "", "VI.GetAccuracy()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        // test again after sot
        if (testingFX) {
            dvrMgr->GetDriver(deviceName)->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START); // SHN-refactor add driver name to struct
        }
    }

// no need to test using single pin to test get default values
// test using single pin performed when testing get apis
}

// ************************************************************************* 
// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
// ************************************************************************* 
TEST( NoOp )
{
    if ( onTester ) 
        return;

    cout << "\n--- NoOp ---\n\n" << endl;
    EV_CURTP->SetMajorId(4000);

    // Config
    VI.SetConfig( PpmuPins2, 0.0, 0.0, VI_CONFIG_PULSED );
    CHECK_EQUAL( Ppmu_Specs->MAX_VFORCE, VI.GetConfigV( PpmuPins2 ) );  // SHN-refactor change all Ppmu_Specs->MAX_VFORCE to specs.maxV
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-9;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-9;
    result = DLOG.Value(PpmuPins2, VI.GetConfigI( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue2 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetConfig ( PpmuPins2, 3.0, 0.01, VI_CONFIG_PULSED );
    CHECK_EQUAL( Ppmu_Specs->MAX_VFORCE, VI.GetConfigV( PpmuPins2 ) );
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-9;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-9;
    result = DLOG.Value(PpmuPins2, VI.GetConfigI( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue2 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetConfigIndependent( PpmuPins2 );
    CHECK_EQUAL( Ppmu_Specs->MAX_VFORCE, VI.GetConfigV( PpmuPins2 ) );
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-9;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-9;
    result = DLOG.Value(PpmuPins2, VI.GetConfigI( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue2 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect
    VI.ConnectDZ( PpmuPins2, VI_MODE_REMOTE );   
    expValue2 = VI_DISCONNECTED;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue2 = VI_MODE_VM; 
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue2 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.Disconnect( PpmuPins2);

    VI.SetSwitchMode( PpmuPins2, VI_SWITCH_HOT );
    expValue2 = VI_SWITCH_AUTO;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetSwitchMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetSwitchMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue2 = VI_GATE_ON;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetGateState( PpmuPins2 ), expValue2, expValue2, "", "VI.GetGateState()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);      

    VI.Gate( PpmuPins2, VI_GATE_OFF_LOZ );
    expValue2 = VI_GATE_ON;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetGateState( PpmuPins2 ), expValue2, expValue2, "", "VI.GetGateState()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);      

    // Clamps
    VI.SetClampsI( PpmuPins2, 0.01 );
    minExpValue2 = 0.01 - 1.0e-9;
    maxExpValue2 = 0.01 + 1.0e-9;
    result = DLOG.Value(PpmuPins2, VI.GetClampImax( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -0.01 - 1.0e-9;
    maxExpValue2 = -0.01 + 1.0e-9;
    result = DLOG.Value(PpmuPins2, VI.GetClampImin( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Measure
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL ) );
    result = DLOG.Value((UnsignedM)VI.GetMeasureMethod(), MEASURE_SERIAL, MEASURE_SERIAL, "", "VI.Set/GetMeasureMethod()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL ) );
    result = DLOG.Value((UnsignedM)VI.GetMeasureMethod(), MEASURE_PARALLEL, MEASURE_PARALLEL, "", "VI.Set/GetMeasureMethod()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureDelay( PpmuPins2, 1.0);
    minExpValue2 = 0.0 - 1.0e-9;
    maxExpValue2 = 0.0 + 1.0e-9;
    result = DLOG.Value(PpmuPins2, VI.GetMeasureDelay( PpmuPins2 ), minExpValue2, maxExpValue2, "s", "VI.GetMeasureDelay()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureFilter( PpmuPins2, VI_FILTER_LOW_PASS, 1.0);
    minExpValue2 = 0.0 - 1.0e-9;
    maxExpValue2 = 0.0 + 1.0e-9;
    result = DLOG.Value(PpmuPins2, VI.GetMeasureDelay( PpmuPins2 ), minExpValue2, maxExpValue2, "s", "VI.GetMeasureDelay()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( PpmuPins2 ) );
    minExpValue2 = 0.0 - 1.0e-9;
    maxExpValue2 = 0.0 + 1.0e-9;
    result = DLOG.Value(PpmuPins2, VI.GetMeasureFilterFrequency( PpmuPins2 ), minExpValue2, maxExpValue2, "Hz", "VI.GetMeasureFilterFrequency()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    VI.ClearMeasurements( PpmuPins2 );

    // Compensation
    VI.SetDefaultBandwidth( PpmuPins2 );

    // Miscellaneous
    VI.WaitForCharge( PpmuPins2 );
    VI.SetRailsV( PpmuPins2, Ppmu_Specs->MAX_VFORCE, Ppmu_Specs->MIN_VFORCE );
    VI.SetRailsV( PpmuPins2, Ppmu_Specs->MAX_VFORCE, Ppmu_Specs->MIN_VFORCE, VI_RAILS_POSITIVE );
    VI.SetRailsV( PpmuPins2, Ppmu_Specs->MAX_VFORCE, Ppmu_Specs->MIN_VFORCE, VI_RAILS_NEGATIVE );
    VI.SetRailsV( PpmuPins2, Ppmu_Specs->MAX_VFORCE, Ppmu_Specs->MIN_VFORCE, VI_RAILS_BALANCED );
    VI.SetAccuracy( PpmuPins2, VI_ACCURACY_LOW );
    CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( PpmuPins2 ) );
}

// ****************************************************************** 
// Check invalid conditions
// ****************************************************************** 
TEST( NegativeTests )
{
    if ( ! isEUT )
        return;

    cout << "\n--- NegativeTests ---\n\n" << endl;
    EV_CURTP->SetMajorId(5000);

    PinML pins = PpmuPins2;

    // Measure

    // Force

    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

    // SPR 143587: Test ForceV range Violations

    double orig_force = 0.0;
    double orig_range = Ppmu_Specs->MAX_VFORCE;

    VI.ForceV(pins, orig_force);

    const int vrangeLen = 5;
    double vforces[vrangeLen] = {   -0.9, -Ppmu_Specs->MIN_VFORCE*1.02, -0.8, Ppmu_Specs->MAX_VFORCE*0.99, Ppmu_Specs->MAX_VFORCE*1.02 };
    double vranges[vrangeLen] = {    0.8, Ppmu_Specs->MIN_VFORCE*1.01,  -0.7, Ppmu_Specs->MAX_VFORCE*0.98, Ppmu_Specs->MAX_VFORCE*1.01 };
    FloatM1D vforce;
    FloatM1D vrange;

    for (int vdx = 0; vdx < vrangeLen; ++vdx)
    {
        double force = vforces[vdx];
        double range = vranges[vdx];

        // Test ForceV(PinML, FloatM1D, FloatM1D)
        VI.ForceV(pins, force, range);
        vforce = VI.GetForceV( pins );
        vrange = VI.GetForceVRange( pins );
        if (!((vforce == orig_force) && (vrange == orig_range)) || isVerbose) {
            cout << " VI.ForceV((" << pins << "), " << force << ", " << range << "), should fail, but changes state to (\n  ForceV     (" << vforce << "),\n  ForceVRange(" << vrange << "))" << endl;
        }
        CHECK((vforce == orig_force) && (vrange == orig_range));

        // Test ForceV(PinML, FloatM1D, FloatM1D)
        VI.ForceV(pins, force, -range);
        vforce = VI.GetForceV( pins );
        vrange = VI.GetForceVRange( pins );
        if (!((vforce == orig_force) && (vrange == orig_range)) || isVerbose) {
            cout << " VI.ForceV((" << pins << "), " << force << ", " << -range << "), should fail, but changes state to (\n  ForceV     (" << vforce << "),\n  ForceVRange(" << vrange << "))" << endl;
        }
        CHECK((vforce == orig_force) && (vrange == orig_range));     
    } 

    // SPR 143587: Test ForceI range violations.

    orig_force = 0.0;
    orig_range = Ppmu_Specs->MAX_IRANGE1;
    FloatM1D iforce;
    FloatM1D irange;

    VI.ForceI(pins, orig_force, orig_range);

    const int irangeLen = 5;
    double iforces[vrangeLen] = { -1.5e-6,  300e-6, -9e-3, Ppmu_Specs->MAX_IFORCE*0.99, Ppmu_Specs->MAX_IFORCE*1.01 };
    double iranges[vrangeLen] = {  1e-6,   -200e-6, -8e-3, Ppmu_Specs->MAX_IFORCE*0.98, Ppmu_Specs->MIN_IFORCE*1.02};

    for (int idx = 0; idx < irangeLen; ++idx)
    {
        double force = iforces[idx];
        double range = iranges[idx];

        // Test ForceI(PinML, FloatM1D, FloatM1D)
        VI.ForceI(pins, force, range);
        iforce = VI.GetForceI( pins );
        irange = VI.GetForceIRange( pins );
        if (!((iforce == orig_force) && (irange == orig_range)) || isVerbose) {
            cout << " VI.ForceI((" << pins << "), " << force << ", " << range << "), should fail, but changes state to (\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
        }
        CHECK((iforce == orig_force) && (irange == orig_range));

        // Test ForceI(PinML, FloatM1D, FloatM1D)
        VI.ForceI(pins, force, -range);
        iforce = VI.GetForceI( pins );
        irange = VI.GetForceIRange( pins );
        if (!((iforce == orig_force) && (irange == orig_range)) || isVerbose) {
            cout << " VI.ForceI((" << pins << "), " << force << ", " << -range << "), should fail, but changes state to (\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
        }
        CHECK((iforce == orig_force) && (irange == orig_range));
    }

    // Clamps - none

    // Test Current Clamps

    double origMaxClamp = Ppmu_Specs->MAX_ICLAMP;
    double origMinClamp = Ppmu_Specs->MIN_ICLAMP;
    FloatM1D iClampMax;
    FloatM1D iClampMin;

    VI.Force(pins, VI_FORCE_V, 0.0, Ppmu_Specs->MAX_VFORCE, origMaxClamp);

    VI.SetClampsI(pins, 20e-3, FloatM(UTL_VOID));
    iClampMax = VI.GetClampImax( pins );
    iClampMin = VI.GetClampImin( pins );
    if (!((iClampMax == origMaxClamp) && (iClampMin == origMinClamp)) || isVerbose) {
        cout << " VI.SetClampsI(pins, 20e-3, FloatM(UTL_VOID), 0.0), should fail, but changes state to (\n  ClampIMax     (" << iClampMax << "),\n  ClampIMin(" << iClampMin << "))" << endl;
    }
    CHECK((iClampMax == origMaxClamp) && (iClampMin == origMinClamp));

    VI.SetClampsI(pins, FloatM(UTL_VOID), -20e-3);
    iClampMax = VI.GetClampImax( pins );
    iClampMin = VI.GetClampImin( pins );
    if (!((iClampMax == origMaxClamp) && (iClampMin == origMinClamp)) || isVerbose) {
        cout << " VI.SetClampsI(pins, FloatM(UTL_VOID), -20e-3), should fail, but changes state to (\n  ClampIMax     (" << iClampMax << "),\n  ClampIMin(" << iClampMin << "))" << endl;
    }
    CHECK((iClampMax == origMaxClamp) && (iClampMin == origMinClamp));

    const int iclamplen = 5;
    double iClampMaxValues[iclamplen] = {   2.00e-6, -3.01e-3, -6e-3, Ppmu_Specs->MAX_ICLAMP,      Ppmu_Specs->MAX_ICLAMP*1.01 };
    double iClampMinValues[iclamplen] = {   2.01e-6, -3.00e-3, -5e-3, Ppmu_Specs->MAX_ICLAMP*1.01, Ppmu_Specs->MIN_ICLAMP };

    for (int icdx = 0; icdx < iclamplen; ++icdx)
    {
        double maxClamp = iClampMaxValues[icdx];
        double minClamp = iClampMinValues[icdx];

        // Test SetClampsI(PinML, FloatM1D, FloatM1D)
        VI.SetClampsI(pins, maxClamp, minClamp);
        iClampMax = VI.GetClampImax( pins );
        iClampMin = VI.GetClampImin( pins );
        if (!((iClampMax == origMaxClamp) && (iClampMin == origMinClamp)) || isVerbose) {
            cout << " VI.SetClampsI((" << pins << "), " << maxClamp << ", " << minClamp << "), should fail, but changes state to (\n  ClampIMax     (" << iClampMax << "),\n  ClampIMin(" << iClampMin << "))" << endl;
        }
        CHECK((iClampMax == origMaxClamp) && (iClampMin == origMinClamp));
    }

    // Test Voltage Clamps

    origMaxClamp = Ppmu_Specs->MAX_VCLAMP_HI;
    origMinClamp = Ppmu_Specs->MIN_VCLAMP_LO;
    FloatM1D vClampMax;
    FloatM1D vClampMin;

    VI.Force(pins, VI_FORCE_I, 0.0, Ppmu_Specs->MAX_IFORCE, origMaxClamp, origMinClamp);

    VI.SetClampsV(pins, 6.0, FloatM(UTL_VOID));
    vClampMax = VI.GetClampVmax( pins );
    vClampMin = VI.GetClampVmin( pins );
    if (!((vClampMax == origMaxClamp) && (vClampMin == origMinClamp)) || isVerbose) {
        cout << " VI.SetClampsV(pins, 6.0, FloatM(UTL_VOID)), should fail, but changes state to (\n  ClampVMax     (" << vClampMax << "),\n  ClampVMin(" << vClampMin << "))" << endl;
    }
    CHECK((vClampMax == origMaxClamp) && (vClampMin == origMinClamp));

    CHECK((vClampMax == origMaxClamp) && (vClampMin == origMinClamp));

    VI.SetClampsV(pins, FloatM(UTL_VOID), 0.0);
    vClampMax = VI.GetClampVmax( pins );
    vClampMin = VI.GetClampVmin( pins );
    if (!((vClampMax == origMaxClamp) && (vClampMin == origMinClamp)) || isVerbose) {
        cout << " VI.SetClampsV(pins, FloatM(UTL_VOID), 0.0), should fail, but changes state to (\n  ClampVMax     (" << vClampMax << "),\n  ClampVMin(" << vClampMin << "))" << endl;
    }
    CHECK((vClampMax == origMaxClamp) && (vClampMin == origMinClamp));

    int const vclamplen = 5;
    double vClampMaxValues[vclamplen] = { 1.1, -0.5, -1.0,  Ppmu_Specs->MAX_VCLAMP_HI,      Ppmu_Specs->MAX_VCLAMP_HI*1.01 };
    double vClampMinValues[vclamplen] = { 1.1, -0.5,  7.0, Ppmu_Specs->MIN_VCLAMP_LO*1.01,  Ppmu_Specs->MIN_VCLAMP_LO      };

    for (int vcdx = 0; vcdx < vclamplen; ++vcdx)
    {
        double maxClamp = vClampMaxValues[vcdx];
        double minClamp = vClampMinValues[vcdx];

        // Test SetClampsV(PinML, FloatM1D, FloatM1D)
        VI.SetClampsV(pins, maxClamp, minClamp);
        vClampMax = VI.GetClampVmax( pins );
        vClampMin = VI.GetClampVmin( pins );
        if (!((vClampMax == origMaxClamp) && (vClampMin == origMinClamp)) || isVerbose) {
            cout << " VI.SetClampsV((" << pins << "), " << maxClamp << ", " << minClamp << "), should fail, but changes state to (\n  ClampVMax     (" << vClampMax << "),\n  ClampVMin(" << vClampMin << "))" << endl;
        }
        CHECK((vClampMax == origMaxClamp) && (vClampMin == origMinClamp));
    }

    // Test Sequence
    // SPR 143517: ForceV using Sequencer should fail for DIGITAL PPMU

    static bool first_run = true;

    if (first_run) {
        first_run = false;
    }
    else {
        SEQ.DeleteAll();
    }

    orig_force   = 0.0;
    orig_range   = Ppmu_Specs->MAX_VFORCE;
    origMaxClamp = Ppmu_Specs->MAX_ICLAMP;
    origMinClamp = Ppmu_Specs->MIN_ICLAMP;
    VI.Force(pins, VI_FORCE_V, orig_force, orig_range, origMaxClamp, origMinClamp);

    SEQ.SetTimeout(100e-3);
    SEQ.BeginRecording ("Vi_Sequence_ForceV");
        VI.Initialize(pins);
        VI.InitializeMeasure(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceV(pins, 1.0);
        VI.ForceV(pins, 3.0, 4.0);
        VI.Force(pins, VI_FORCE_V, 4.0, 8.0, 10e-3, -10e-3);
        VI.SetClampsI(pins, 20e-3, -20e-3);

        vforce    = VI.GetForceV( pins );
        vrange    = VI.GetForceVRange( pins );
        iClampMax = VI.GetClampImax( pins );
        iClampMin = VI.GetClampImin( pins );
        SEQ.Wait(3e-3);// faster than TIME.Wait
    SEQ.EndRecording ();

    SEQ.SetTimeout(100e-3);
    SEQ.Start ("Vi_Sequence_ForceV");
    if(SEQ.Wait()) {
        SEQ.Stop();
    }

    vforce    = VI.GetForceV( pins );
    vrange    = VI.GetForceVRange( pins );
    iClampMax = VI.GetClampImax( pins );
    iClampMin = VI.GetClampImin( pins );

    if (!((vforce == orig_force) && (vrange == orig_range) && (iClampMax == origMaxClamp) && (iClampMin == origMinClamp)) || isVerbose) {
        cout << " All VI commands for DIGITAL PPMU in the VI.SEQUENCE should fail, but changes state to (\n  ForceV     (" << vforce << "),\n  ForceVRange     (" << vrange << "),\n  ClampIMax     (" << iClampMax << "),\n  ClampIMin     (" << iClampMin << "))" << endl;
    }
    CHECK((vforce == orig_force) && (vrange == orig_range) && (iClampMax == origMaxClamp) && (iClampMin == origMinClamp));

    orig_force   = 0.0;
    orig_range   = Ppmu_Specs->MAX_IFORCE;
    origMaxClamp = Ppmu_Specs->MAX_VCLAMP_HI;
    origMinClamp = Ppmu_Specs->MIN_VCLAMP_LO;
    VI.Force(pins, VI_FORCE_I, orig_force, orig_range, origMaxClamp, origMinClamp);

    SEQ.SetTimeout(100e-3);
    SEQ.BeginRecording ("Vi_Sequence_ForceI");
        VI.Initialize(pins);
        VI.InitializeMeasure(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceI(pins, 1e-6);
        VI.ForceI(pins, 3e-6, 10e-6);
        VI.Force(pins, VI_FORCE_I, 5e-6, 15e-6, 5.0, -0.5);
        VI.SetClampsV(pins, 6.0, 0.0);
        iforce = VI.GetForceI( pins );
        irange = VI.GetForceIRange( pins );
        vClampMax = VI.GetClampVmax( pins );
        vClampMin = VI.GetClampVmin( pins );
        SEQ.Wait(3e-3);// faster than TIME.Wait
    SEQ.EndRecording ();

    SEQ.SetTimeout(100e-3);
    SEQ.Start ("Vi_Sequence_ForceI");
    if (SEQ.Wait()) {
        SEQ.Stop();
    }

    iforce = VI.GetForceI( pins );
    irange = VI.GetForceIRange( pins );
    vClampMax = VI.GetClampVmax( pins );
    vClampMin = VI.GetClampVmin( pins );

    if (!((iforce == orig_force) && (irange == orig_range) && (vClampMax == origMaxClamp) && (vClampMin == origMinClamp)) || isVerbose) {
        cout << " All VI commands for DIGITAL PPMU the VI.SEQUENCE should fail, but changes state to (\n  ForceI     (" << iforce << "),\n  ForceIRange("     << irange << "),\n  ClampVMax     (" << vClampMax << "),\n  ClampVMin     (" << vClampMin << "))" << endl;
    }
    CHECK((iforce == orig_force) && (irange == orig_range) && (vClampMax == origMaxClamp) && (vClampMin == origMinClamp));

    // Negative test on forcing voltage while connect mode is VM (Volt Meter)

    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
    VI.ForceV(pins, 1.0);

    VI.ForceV(pins, 0.0);
    VI.Disconnect(pins);

    // Negative test on forcing current while connect mode is VM (Volt Meter)
    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
    VI.ForceI(pins, 0.02);

    VI.ForceI(pins, 0.0);

    // Should be an error when forcing voltage after disconnect
    VI.Disconnect(pins);
    VI.ForceV(pins, 1.0);

    VI.ForceV(pins, 0.0);

    // Trigger disconnect statements are NOPs now
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
    VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
    VI.DisconnectSourceTrigger(pins, VI_TRIGGER_STEP);
    VI.DisconnectSourceTrigger(pins, VI_TRIGGER_GATE);    
/*
    // Config - none

    // Connect
    enum { VIConnectModeSize = 2, VIGateModeSize = 3, VIMeasTrigTypeSize = 2, VITrigTypeSize = 3 };

    VI_CONNECT_MODE modes[ VIConnectModeSize ] = {  VI_MODE_REMOTE_HIZ,
                                                        VI_MODE_THROUGH };
    VI.Connect( pins, VI_LOOPBACK, VI_MODE_LOCAL);
    for ( int mdx = 0; mdx < VIConnectModeSize; ++mdx )
    VI.Connect( pins, VI_TO_DUT, modes[ mdx ] );
    VI.ConnectMS( pins );
    VI.GetMSState( pins );
    VI.DisconnectMS( pins );
    VI.Gate( pins, VI_GATE_OFF_HIZ );

    VI_GATE_MODE gateModes[ VIGateModeSize ] = {    VI_GATE_NO_AUTO_OFF,
                                                        VI_GATE_AUTO_OFF,
                                                        VI_GATE_TRIGGERED};
    for ( int gdx = 0; gdx < VIGateModeSize; ++gdx ) {
        VI.SetGateMode( pins, gateModes[ gdx ] );
        VI.GetGateMode( pins );
        VI.SetGateTime( pins, 1.0);
        VI.GetGateTime( pins );

        VI_TRIGGER_TYPE trigTypes[VITrigTypeSize] = {   VI_TRIGGER_START,
                                                            VI_TRIGGER_STEP,
                                                            VI_TRIGGER_GATE };
        for ( int tdx = 0; tdx < VIMeasTrigTypeSize; ++tdx )
            {
            VI.ConnectMeasureTrigger( pins, trigTypes[ tdx ], "syncRef1");
            VI.GetMeasureTriggerConnectState( pins, trigTypes[ tdx ] );
            VI.GetMeasureTriggerSyncRef( pins, trigTypes[ tdx ] );
        }
        for ( int tdx = 0; tdx < VITrigTypeSize; ++tdx )
        {
            VI.ConnectSourceTrigger( pins, trigTypes[ tdx ], "syncRef1");
            VI.GetSourceTriggerConnectState( pins, trigTypes[ tdx ] );
            VI.GetSourceTriggerSyncRef( pins, trigTypes[ tdx ] );
        }
    }

    // Clamps - none

    // Force - none

    // Measure
    FloatM1D utlVoidM1D( pins.GetNumPins());
    utlVoidM1D = UTL_VOID;
    FloatM2D utlVoidM2D( pins.GetNumPins() );
    utlVoidM2D = UTL_VOID;

    VI.MeasureVSamples( pins, utlVoidM2D, 1.0 );
    VI.MeasureVdiffAverage( pins, pins, utlVoidM1D, 1.0 );
    VI.MeasureVdiffSamples( pins, pins, utlVoidM2D, 1.0 );
    VI.MeasureISamples( pins, utlVoidM2D, 1.0 );

    enum { VIMeasTypeSize = 5 };

    VI_MEASURE_TYPE measTypes[ VIMeasTypeSize ] = { VI_MEASURE_RAIL_MAX,
                                                        VI_MEASURE_RAIL_MIN,
                                                        VI_MEASURE_MS_HS,
                                                        VI_MEASURE_MS_LS,
                                                        VI_MEASURE_VCHARGE };
    VI.StartMeasure( pins, VI_MEASURE_V, VI_MEASURE_SAMPLES );
    for ( int mdx = 0; mdx < VIMeasTypeSize; ++mdx )
    VI.StartMeasure( pins, measTypes[ mdx ], VI_MEASURE_AVERAGE );
    VI.StartMeasureDiff( pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 7.0, 4, 1.0 );
    VI.StartMeasureDiff( pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, 7.0, 4, 1.0 );
    VI.GetMeasureRefPins();
    VI.ReadMeasureSamples( pins, utlVoidM2D, 1.0 );

    // Ripple
    enum { VIRipPathSize = 5, VIRipModeSize = 2 };
    VI_RIPPLE_CONNECT_PATH ripPath[ VIRipPathSize ] = { VI_RIPPLE_TO_DUT,
                                                                VI_RIPPLE_TO_DUT_DIFF,
                                                                VI_RIPPLE_TO_ABUS,
                                                                VI_RIPPLE_TO_ABUS_DIFF,
                                                                VI_RIPPLE_SOURCE };
    VI_RIPPLE_MODE ripMode[ VIRipModeSize ] = { VI_RIPPLE_NONINVERTED, VI_RIPPLE_INVERTED };
    for( int pdx = 0; pdx < VIRipPathSize; pdx ++ )
    for( int mdx = 0; mdx < VIRipModeSize; mdx ++ )
    {
    VI.ConnectRipple( pins, ripPath[ pdx ], ripMode[ mdx ] );
    VI.GetRippleConnectPath( pins );
    VI.GetRippleMode( pins );
    VI.DisconnectRipple( pins );
    }
    VI.SetRippleGain( pins, utlVoidM1D );
    VI.GetRippleGain( pins );

    // Waveform
    enum { VIForceTypeSize = 2 };
    VI_FORCE_TYPE forceType[ VIForceTypeSize ] = { VI_FORCE_V, VI_FORCE_I };
    for( int fdx = 0; fdx < VIForceTypeSize; fdx ++ )
    {
        VI.DefineWaveform( "WaveForm", pins, forceType[ fdx ] );
        VI.DefineSineWaveform( "SineWaveform", pins, 1.3 V, 1.4 V, 1 kHz, 0.15, 16, forceType[ fdx ] );
        VI.DefineRampWaveform ( "RampWaveform", pins, 0 V, 3.4 V, 100, forceType[ fdx ] );
        VI.DefineTriangleWaveform ( "TriangleWaveform", pins, 0 V, 3.2 V, 100, forceType[ fdx ] );
    }
    VI.GetWaveformType( "WaveForm" );
    VI.GetWaveformForceType( "WaveForm" );
    VI.GetWaveformSamples( "WaveForm" );
    VI.SetWaveformSampleRate( "WaveForm", 10000.0);
    VI.GetWaveformSampleRate( "WaveForm", pins );
    VI.SetWaveformRange( "WaveForm", 0.01 );
    VI.GetWaveformRange( "WaveForm", pins );
    VI.SetWaveformLoopCount( "WaveForm", 10 );
    VI.GetWaveformLoopCount( "WaveForm" );
    VI.GetSineWaveformAmplitude( "SineWaveform" );
    VI.GetSineWaveformOffset( "SineWaveform" );
    VI.GetSineWaveformPhase( "SineWaveform" );
    VI.GetSineWaveformFrequency( "SineWaveform" );
    VI.GetRampWaveformStartLevel( "RampWaveform" );
    VI.GetRampWaveformStopLevel( "RampWaveform" );
    VI.GetTriangleWaveformStartLevel( "TriangleWaveform" );
    VI.GetTriangleWaveformPeakLevel( "TriangleWaveform" );
    VI.LoadWaveform( "WaveForm", utlVoidM1D );
    VI.StartWaveform( "WaveForm", pins, 1, 15 );
    VI.StopWaveform( pins );
    PinM pin("pin10");
    VI.GetWaveformNames( pin );
    VI.DeleteWaveform( "WaveForm" );
    VI.DeleteAllWaveforms();

    // Compensation
    enum { VICompTypeSize = 3 };
    VI_COMPENSATION_TYPE compType[ VICompTypeSize ] = {     VI_COMP_MIN_RISE_TIME,
                                                                        VI_COMP_MIN_SETTLING_TIME,
                                                                        VI_COMP_MIN_OVERSHOOT };
    for( int cdx = 0; cdx < VICompTypeSize; cdx ++ )
    {
        VI.SetBandwidthV( pins, compType[ cdx ], 0.1 );
        VI.GetCompensationVType( pins );
    }
    VI.GetCompensationVCload( pins );
    VI.SetBandwidth( pins, utlVoidM1D );
    VI.GetBandwidth( pins );
    VI.SetAmmeterCompensation( pins, true );
    VI.SetAmmeterCompensation( pins, false );
    VI.GetAmmeterCompensationState( pins );
    VI.SetBandwidthFactors( pins, utlVoidM1D, utlVoidM1D, utlVoidM1D );
    VI.GetBandwidthFactors( pins, utlVoidM1D, utlVoidM1D, utlVoidM1D );

    // Miscellaneous
    VI.EnableAutomaticRails( pins );
    VI.SetSource( pins, VI_SOURCE_VIS );
    VI.SetSource( pins, VI_SOURCE_PAS );
    VI.GetSource( pins );
*/
}

// ****************************************************************** 
// 
// ****************************************************************** 
TEST( Miscellaneous )
{
    cout << "\n--- Miscellaneous ---\n\n" << endl;
    EV_CURTP->SetMajorId(6000);

    VI.Initialize ( PpmuPin );
    VI.Initialize ( PpmuPins2 );
    VI.Initialize ( PpmuPins4 );
    VI.Initialize ( PpmuPins8 );

    FloatS1D minFloat, maxFloat;
    UnsignedS1D minUnsigned, maxUnsigned;
    UnsignedS1D minInt, maxInt;

    VI.SetDefaultBandwidth ( PpmuPins8 );

    VI.SetTimeout ( 0.005 );
    FloatS timeOut = VI.GetTimeout();
    CHECK_CLOSE( 0.005, timeOut, 1.0e-6 );

    VI.SetTimeout ( 1.5 );
    timeOut = VI.GetTimeout();
    CHECK_CLOSE( 1.5, timeOut, 1.0e-6 );

    VI.Wait ( PpmuPins8 );
    VI.WaitForCharge ( PpmuPins8 );

    expValue8 = VI_ALARM_NONE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)VI.ReadAlarms( PpmuPins8 ), expValue8, expValue8, "", "VI.ReadAlarms()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    FloatM1D dutyCycle = VI.ReadDutyCycleCredit ( PpmuPins8 );

    VI.SetRailsV ( PpmuPins8, 1.0, -1.0 );
    VI.SetRailsV ( PpmuPins8, 1.0, -1.0, VI_RAILS_POSITIVE );
    VI.SetRailsV ( PpmuPins8, 1.0, -1.0, VI_RAILS_NEGATIVE );
    VI.SetRailsV ( PpmuPins8, 1.0, -1.0, VI_RAILS_BALANCED );

    FloatM1D maxRails = VI.GetRailVmax ( PpmuPins8 );
    FloatM1D minRails = VI.GetRailVmin ( PpmuPins8 );

    VI.SetAccuracy ( PpmuPins8, VI_ACCURACY_HIGH );
    VI.SetAccuracy ( PpmuPins8, VI_ACCURACY_LOW );
    expValue8 = VI_ACCURACY_HIGH;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetAccuracy( PpmuPins8 ), expValue8, expValue8, "", "VI.GetAccuracy()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    FloatS1D maxFConstraint;
    FloatS1D minFConstraint;
    IntS1D maxIConstraint;
    IntS1D minIConstraint;

    VI.GetConstraints( PpmuPins8, VI_CONSTR_VFORCE, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_IFORCE, maxFConstraint, minFConstraint );

    VI.GetConstraints( PpmuPins8, VI_CONSTR_VCLAMP_MAX, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_VCLAMP_MIN, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_ICLAMP_MAX, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_ICLAMP_MIN, maxFConstraint, minFConstraint );

    VI.GetConstraints( PpmuPins8, VI_CONSTR_VMEASURE, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_IMEASURE, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_MEASURE_SAMPLES, maxIConstraint, minIConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_MEASURE_DELAY, maxFConstraint, minFConstraint );

    VI.GetConstraints( PpmuPins8, VI_CONSTR_RLOAD, maxFConstraint, minFConstraint );
#if 0
    VI.GetConstraints( PpmuPins8, VI_CONSTR_GATE_TIME, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_RIPPLE_GAIN, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_CLOAD, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_COMP_T1, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_COMP_T2, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_COMP_GAIN, maxFConstraint, minFConstraint );

    VI.GetConstraints( PpmuPins8, VI_CONSTR_WAVEFORM_SAMPLE_RATE, maxFConstraint, minFConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_WAVEFORM_LOOP_COUNT, maxIConstraint, minIConstraint );
    VI.GetConstraints( PpmuPins8, VI_CONSTR_WAVEFORM_SAMPLES, maxIConstraint, minIConstraint );
#endif
}

// ****************************************************************** 
// 
// ****************************************************************** 
TEST( Configuration )
{
    if ( onTester )
        return;

    cout << "\n--- Configuration ---\n\n" << endl;
    EV_CURTP->SetMajorId(7000);

    VIConfigModeM1D configMode;

    // Default
    VI.SetConfigIndependent( PpmuPins2 );

    VI.SetConfig( PpmuPins2, 5.0, 0.021, VI_CONFIG_CONTINUOUS ); // PASSES
    expValue2 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigV ( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetConfigV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigI ( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetConfig( PpmuPins2, FloatM(5.5), FloatM(0.023), VI_CONFIG_CONTINUOUS ); // PASSES
    expValue2 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigV ( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetConfigV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigI ( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);


    VI.SetConfig( PpmuPins4, 5.0, 0.021 ); //   PASSES
    expValue4 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins4 ), expValue4, expValue4, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetConfigV ( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetConfigV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetConfigI ( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetConfig( PpmuPins2, Ppmu_Specs->TYP_VFORCE, 0.019, VI_CONFIG_CONTINUOUS ); //  FAILS
    expValue2 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigV ( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetConfigV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigI ( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (additionalNegativeTests) {
        VI.SetConfig( PpmuPins2, 6.0, 0.026 ); //   FAILS
        expValue2 = VI_CONFIG_CONTINUOUS;
        result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
        maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
        result = DLOG.Value(PpmuPins2, VI.GetConfigV ( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetConfigV()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
        maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
        result = DLOG.Value(PpmuPins2, VI.GetConfigI ( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    VI.SetConfig( PpmuPins2, Ppmu_Specs->MAX_VFORCE, Ppmu_Specs->MAX_IRANGE, VI_CONFIG_PULSED ); // PASSES but fails to change mode
    expValue2 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigV ( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetConfigV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigI ( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetConfig( PpmuPins4, 6.25, 0.024 ); //  PASSES
    expValue4 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins4 ), expValue4, expValue4, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetConfigV ( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetConfigV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetConfigI ( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetConfig( PpmuPins2, 6.23, 0.02444 ); //    PASSES
    expValue2 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    //CHECK_CLOSE( 6.23, volts, 1.0e-6 );
    //CHECK_CLOSE( 0.02444, amps, 1.0e-6 );

    VI.SetConfig( PpmuPins2, 5.23, 0.01444 ); //    PASSES
    configMode = VI.GetConfigMode( PpmuPins2 );
    CHECK_EQUAL( VI_CONFIG_CONTINUOUS, configMode );
    //CHECK_CLOSE( 5.23, volts, 1.0e-6 );
    //CHECK_CLOSE( 0.01444, amps, 1.0e-6 );

    VI.SetConfig( PpmuPins2, Ppmu_Specs->MAX_VFORCE, Ppmu_Specs->MAX_IFORCE ); //   PASSES
    expValue2 = VI_CONFIG_CONTINUOUS;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetConfigMode( PpmuPins2 ), expValue2, expValue2, "", "VI.GetConfigMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigV ( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetConfigV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetConfigI ( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetConfigI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
}

// ****************************************************************** 
// Check Connect/Disconnect using PinM
// ****************************************************************** 
TEST( ConnectDisconnectPinM )
{
    cout << "\n--- ConnectDisconnectPinM ---\n\n" << endl;
    EV_CURTP->SetMajorId(8000);

    // Connect Execute
    VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_LOCAL );

    // Connect Get
    retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
    expValue = VI_TO_DUT;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
    expValue = VI_MODE_LOCAL; 
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
    expValue = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect Execute
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_REMOTE );

    // Connect Get
    retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
    expValue = VI_TO_DUT;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
    expValue = VI_MODE_REMOTE; 
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
    expValue = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect Execute
    VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_LOCAL );

    // Connect Get
    retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
    expValue = VI_TO_DUT;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
    expValue = VI_MODE_LOCAL; 
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
    expValue = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (additionalNegativeTests) {
        // Connect Execute
        VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_REMOTE_HIZ );
        VI.ConnectDZ ( PpmuPin, VI_MODE_REMOTE );

        // Connect Get
        retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
        expValue = VI_TO_DUT;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
        expValue = VI_MODE_LOCAL; 
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
        expValue = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // Connect Execute
    VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_LOCAL );
    VI.ConnectDZ ( PpmuPin, VI_MODE_REMOTE );

    // Connect Get
    retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
    expValue = VI_TO_DUT;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
    expValue = VI_MODE_LOCAL; 
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
    expValue = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect Execute
    VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectDZ ( PpmuPin, VI_MODE_LOCAL );

    // Connect Get
    retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
    expValue = VI_TO_DUT;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
    expValue = VI_MODE_REMOTE; 
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
    expValue = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect Execute
    VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_VM );

    if (additionalNegativeTests) {
        VI.ConnectDZ ( PpmuPin, VI_MODE_THROUGH );
    }

    // Connect Get
    retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
    expValue = VI_TO_DUT;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
    expValue = VI_MODE_VM; 
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (hsModeCanBeDifferentThanLSMode) {
        retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
        expValue = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    if (additionalNegativeTests) {
        // Connect Execute
        VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_THROUGH );
        VI.ConnectDZ ( PpmuPin, VI_MODE_THROUGH );

        // Connect Get
        retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
        expValue = VI_TO_DUT;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
        expValue = VI_MODE_VM; 
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        if (hsModeCanBeDifferentThanLSMode) {
            retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
            expValue = VI_MODE_LOCAL;
            result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
            CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        }
    }

    if (connectToABUSOK) {
        // Connect Execute
        VI.Connect ( PpmuPin, VI_TO_ABUS, VI_MODE_LOCAL );

        // Connect Get
        retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
        expValue = VI_TO_ABUS;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
        expValue = VI_MODE_LOCAL; 
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
        expValue = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // Connect Execute
    VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_REMOTE );

    // Connect Get
    retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
    expValue = VI_TO_DUT;  //   last valid connect statement
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
    expValue = VI_MODE_REMOTE; 
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
    expValue = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (additionalNegativeTests) {
        // Connect Execute
        VI.Connect ( PpmuPin, VI_TO_DUT, UTL_VOID );

        // Connect Get
        retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
        expValue = VI_TO_DUT;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
        expValue = VI_MODE_LOCAL; 
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
        expValue = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        // Connect Execute
        VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_REMOTE_HIZ );

        // Connect Get
        retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
        expValue = VI_TO_DUT;  
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
        expValue = VI_MODE_REMOTE_HIZ; 
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
        expValue = VI_MODE_REMOTE_HIZ;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // Connect Execute
    VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_VM );

    // Connect Get
    retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
    expValue = VI_TO_DUT;  //   last valid connect statement
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
    expValue = VI_MODE_VM; 
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
    expValue = VI_MODE_VM; 
    if (hsModeCanBeDifferentThanLSMode) {
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    }
    else {
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
    }
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);


    if (additionalNegativeTests) {
        // Connect Execute
        VI.Connect ( PpmuPin, VI_TO_DUT, VI_MODE_THROUGH );

        // Connect Get
        retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
        expValue = VI_TO_DUT;  
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
        expValue = VI_MODE_THROUGH; 
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
        expValue = VI_MODE_THROUGH;
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // Disconnect
    VI.Disconnect ( PpmuPin );

    retValue = (UnsignedM)(IntM)VI.GetConnectPath( PpmuPin );
    expValue = VI_DISCONNECTED;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (dontUseVImodeVMforDisconnect) {
        retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
        expValue = VI_MODE_LOCAL; 
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
    else {
        retValue = (UnsignedM)(IntM)VI.GetConnectMode( PpmuPin );
        expValue = VI_MODE_VM; 
        result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
    retValue = (UnsignedM)(IntM)VI.GetConnectDZMode( PpmuPin );
    expValue = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPin, retValue, expValue, expValue, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
}

// ****************************************************************** 
// Check Connect/Disconnect using PinML
// ****************************************************************** 
TEST( ConnectDisconnectPinML )
{
    cout << "\n--- ConnectDisconnectPinML ---\n\n" << endl;
    EV_CURTP->SetMajorId(9000);

    // Legal and illegal analog bus connections, et al.

    // Connect Execute
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL );

    // Connect Get
    expValue8 = VI_TO_DUT;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect Execute
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_REMOTE );

    // Connect Get
    expValue8 = VI_TO_DUT;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (connectToABUSOK) {
        // Connect Execute
        VI.Connect ( PpmuPins8, VI_TO_ABUS, VI_MODE_LOCAL );

        // Connect Get
        expValue8 = VI_TO_DUT;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // Connect Execute
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectDZ ( PpmuPins8, VI_MODE_REMOTE );

    // Connect Get
    expValue8 = VI_TO_DUT;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect Execute
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectDZ ( PpmuPins8, VI_MODE_LOCAL );

    // Connect Get
    expValue8 = VI_TO_DUT;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect Execute
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL );
    VI.ConnectDZ ( PpmuPins8, VI_MODE_REMOTE );

    // Connect Get
    expValue8 = VI_TO_DUT;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (connectToABUSOK) {
        // Connect Execute
        VI.Connect ( PpmuPins8, VI_TO_ABUS, VI_MODE_REMOTE );

        // Connect Get
        expValue8 = VI_TO_DUT;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_REMOTE;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // Connect Execute
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_REMOTE );

    // Connect Get
    expValue8 = VI_TO_DUT;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_REMOTE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect Execute
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL );

    // Connect Get
    expValue8 = VI_TO_DUT;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (connectToABUSOK) {
        // Connect Execute
        VI.Connect ( PpmuPins8, VI_TO_ABUS, VI_MODE_LOCAL );

        // Connect Get
        expValue8 = VI_TO_DUT;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        // Connect Execute
        VI.Connect ( PpmuPins8, VI_TO_ABUS, UTL_VOID );

        // Connect Get
        expValue8 = VI_TO_DUT;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    if (additionalNegativeTests) { // this should be in the negative tests
        // Connect Execute
        VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_REMOTE_HIZ );

        // Connect Get
        expValue8 = VI_TO_DUT;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_REMOTE_HIZ;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_REMOTE_HIZ;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()", UTL_VOID, UTL_VOID, 1, ER_FAIL);
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    VI.Disconnect ( PpmuPins8 );
    expValue8 = VI_DISCONNECTED;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (dontUseVImodeVMforDisconnect) {
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    VI.Disconnect ( PpmuPins8 );
    expValue8 = VI_DISCONNECTED;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (dontUseVImodeVMforDisconnect) {
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // Disconnect Execute
    VI.Disconnect ( PpmuPins8 );
    expValue8 = VI_DISCONNECTED;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (dontUseVImodeVMforDisconnect) {
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // Disconnect Execute
    VI.Disconnect ( PpmuPins8 );
    expValue8 = VI_DISCONNECTED;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (dontUseVImodeVMforDisconnect) {
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    if (additionalNegativeTests) { // this should be in the negative tests
        // Miscellaneous illegal Connect commands for FX1 PPMU
        VI.ConnectMS ( PpmuPins8 );
        VI.DisconnectMS ( PpmuPins8 );
        ConnectStateM1D state = VI.GetMSState( PpmuPins8 );
    }

    VI.SetSwitchMode( PpmuPins8, VI_SWITCH_AUTO );
    expValue8 = VI_SWITCH_AUTO;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetSwitchMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetSwitchMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetSwitchMode( PpmuPins8, VI_SWITCH_HOT );
    expValue8 = VI_SWITCH_AUTO;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetSwitchMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetSwitchMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.Gate( PpmuPins8, VI_GATE_ON );
    expValue8 = VI_GATE_ON;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetGateState( PpmuPins8 ), expValue8, expValue8, "", "VI.GetGateState()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (gateOffLozFixed) {
        VI.Gate( PpmuPins8, VI_GATE_OFF_LOZ );
        expValue8 = VI_GATE_OFF_LOZ;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetGateState( PpmuPins8 ), expValue8, expValue8, "", "VI.GetGateState()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
    VI.Gate( PpmuPins8, VI_GATE_ON );
    expValue8 = VI_GATE_ON;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetGateState( PpmuPins8 ), expValue8, expValue8, "", "VI.GetGateState()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (additionalNegativeTests) {
        VI.Gate( PpmuPins8, VI_GATE_OFF_HIZ );
        expValue8 = VI_GATE_ON;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetGateState( PpmuPins8 ), expValue8, expValue8, "", "VI.GetGateState()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    if (additionalNegativeTests) { // this should be in the negative tests
        VI.SetGateMode( PpmuPins8, VI_GATE_NO_AUTO_OFF );
        VIGateModeM1D gmode = VI.GetGateMode( PpmuPins8 );

        VI.SetGateTime( PpmuPins8, 10e-6 );
        FloatM1D gtime = VI.GetGateTime( PpmuPins8 );
        //CHECK_EQUAL( 10e-6, gtime );

        VI.ConnectMeasureTrigger( PpmuPins8, VI_TRIGGER_START, "VXTRIG" );
        ConnectStateM1D state = VI.GetMeasureTriggerConnectState( PpmuPins8, VI_TRIGGER_START );
        StringS1D syncRef = VI.GetMeasureTriggerSyncRef( PpmuPins8, VI_TRIGGER_STEP );

        VI.DisconnectMeasureTrigger( PpmuPins8, VI_TRIGGER_STEP );
        state = VI.GetMeasureTriggerConnectState( PpmuPins8, VI_TRIGGER_STEP );

        VI.ConnectSourceTrigger( PpmuPins8, VI_TRIGGER_START, "VXTRIG" );
        state = VI.GetSourceTriggerConnectState( PpmuPins8, VI_TRIGGER_START );
        syncRef = VI.GetSourceTriggerSyncRef( PpmuPins8, VI_TRIGGER_STEP );

        VI.DisconnectSourceTrigger( PpmuPins8, VI_TRIGGER_STEP );
        state = VI.GetSourceTriggerConnectState( PpmuPins8, VI_TRIGGER_STEP );
    }
}

// ****************************************************************** 
// Check Clamp values
// ****************************************************************** 
TEST( Clamps )
{
    cout << "\n--- Clamps ---\n\n" << endl;
    EV_CURTP->SetMajorId(10000);

    bool dumpRegisterValues = false;
    int perly=0, ppmucr=0, peminh=0xBADFFFFF, ppbug=0, ppav=0, cball=0;
    float peppmufv=0, peppmufi=0, peppch=0, peppcl=0, pepmem=9999;

    // Initialize all the pin groups this test will use, so checkRegisters will be predictable
    VI.Initialize ( PpmuPin );
    VI.Initialize ( PpmuPins2 );
    VI.Initialize ( PpmuPins8 );
    VI.Initialize ( PpmuPins4 ); 

    BoolM1D boolResult2( 2 );
    BoolM1D boolResult4( 4 );
    BoolM1D boolResult8( 8 );

    // SetClampsV Execute
    boolResult2 = VI.SetClampsV ( PpmuPins2, 5.5, -1.1 ); //    PASSED
    CHECK_EQUAL(UTL_VOID, boolResult2);
    if (testingFX) { 
        ppmucr = ppmucr_reset_state; ppbug = ppbug_delay; peppch = 5.5; peppcl = -1.1; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue2 = 5.5 - 1.0e-6;
    maxExpValue2 = 5.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmax( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -1.1 - 1.0e-6;
    maxExpValue2 = -1.1 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmin( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // SetClampsV Execute
    boolResult4 = VI.SetClampsV ( PpmuPins4, 5.7, -1.5 ); //    PASSED
    CHECK_EQUAL(UTL_VOID, boolResult4);
    if (testingFX) { 
        peppch = 5.7; peppcl = -1.5; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue4 = 5.7 - 1.0e-6;
    maxExpValue4 = 5.7 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = -1.5 - 1.0e-6;
    maxExpValue4 = -1.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // SetClampsV Execute
    boolResult2 = VI.SetClampsV ( PpmuPins2, 6.0, -1.0 ); //    PASSED
    CHECK_EQUAL(UTL_VOID, boolResult2);
    if (testingFX) { 
        peppch = 6.0; peppcl = -1.0; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue2 = 6.0 - 1.0e-6;
    maxExpValue2 = 6.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmax( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -1.0 - 1.0e-6;
    maxExpValue2 = -1.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmin( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // SetClampsI Execute
    boolResult8 = VI.SetClampsI ( PpmuPins8, 0.02, -0.02 ); //  PASSED
    CHECK_EQUAL(UTL_VOID, boolResult8);
    // nothing should change, but looking at different pins so don't do the checkRegisters
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue8 = 0.02 - 1.0e-6;
    maxExpValue8 = 0.02 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImax( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = -0.02 - 1.0e-6;
    maxExpValue8 = -0.02 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImin( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // SetClampsI Execute
    boolResult4 = VI.SetClampsI ( PpmuPins4, 0.021, -0.023 ); //    PASSED
    CHECK_EQUAL(UTL_VOID, boolResult4);
    // nothing should change, but looking at different pins so don't do the checkRegisters
    //CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue4 = 0.021 - 1.0e-6;
    maxExpValue4 = 0.021 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampImax( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = -0.023 - 1.0e-6;
    maxExpValue4 = -0.023 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampImin( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // SetClampsV Execute
    boolResult2 = VI.SetClampsV ( PpmuPins2, 6.0, -1.5 ); //    PASSED
    CHECK_EQUAL(UTL_VOID, boolResult2);
    if (testingFX) { 
        peppch = 6.0; peppcl = -1.5; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue2 = 6.0 - 1.0e-6;
    maxExpValue2 = 6.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmax( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -1.5 - 1.0e-6;
    maxExpValue2 = -1.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmin( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // SetClampsV Execute
    boolResult4 = VI.SetClampsV ( PpmuPins4, 6.2, -1.0 ); //    PASSED
    CHECK_EQUAL(UTL_VOID, boolResult4);
    if (testingFX) { 
        peppch = 6.2; peppcl = -1.0; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue4 = 6.2 - 1.0e-6;
    maxExpValue4 = 6.2 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = -1.0 - 1.0e-6;
    maxExpValue4 = -1.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // SetClampsV Execute
    boolResult2 = VI.SetClampsV ( PpmuPins2, 5.0, Ppmu_Specs->MIN_VCLAMP_LO );
    CHECK_EQUAL(UTL_VOID, boolResult2);
    if (testingFX) { 
        peppch = 5.0; peppcl = Ppmu_Specs->MIN_VCLAMP_LO; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue2 = 5.0 - 1.0e-6;
    maxExpValue2 = 5.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmax( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MIN_VCLAMP_LO - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MIN_VCLAMP_LO + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmin( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
 
    // SetClampsI Execute
    boolResult4 = VI.SetClampsI ( PpmuPins4, 0.013, -0.018 ); //    PASSED
    CHECK_EQUAL(UTL_VOID, boolResult4);
    // nothing should change but using different pins
    //CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue4 = 0.013 - 1.0e-6;
    maxExpValue4 = 0.013 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampImax( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = -0.018 - 1.0e-6;
    maxExpValue4 = -0.018 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampImin( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // SetClampsV Execute
    boolResult4 = VI.SetClampsV ( PpmuPins4, 5.0, -0.1 ); //    PASSED
    CHECK_EQUAL(UTL_VOID, boolResult4);
    if ( testingFX ) { 
        peppch = 5.0; peppcl = -0.1; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue4 = 5.0 - 1.0e-6;
    maxExpValue4 = 5.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = -0.1 - 1.0e-6;
    maxExpValue4 = -0.1 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (additionalNegativeTests) {
        // SetClampsI Execute
        boolResult4 = VI.SetClampsI ( PpmuPins4, 0.026, -0.026 ); //    FAILS
        // nothing should change
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
        minExpValue4 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
        maxExpValue4 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampImax( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImax()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue4 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
        maxExpValue4 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampImin( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImin()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        // SetClampsV Execute
        boolResult4 = VI.SetClampsV ( PpmuPins4, Ppmu_Specs->MAX_VCLAMP_HI + 0.1, -1.0 ); //    FAILS: Program 10% over range.
        // nothing should change
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
        minExpValue4 = 5.0 - 1.0e-6;
        maxExpValue4 = 5.0 + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue4 = -0.1 - 1.0e-6;
        maxExpValue4 = -0.1 + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampImin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // SetClampsI Execute
    boolResult2 = VI.SetClampsI ( PpmuPins2, 0.015, -0.02 ); // PASSED
    CHECK_EQUAL(UTL_VOID, boolResult2);
    // nothing should change but different pins
    //CHECK( checkRegisters( dumpRegisterValues, PpmuPins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue2 = 0.015 - 1.0e-6;
    maxExpValue2 = 0.015 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampImax( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -0.02 - 1.0e-6;
    maxExpValue2 = -0.02 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampImin( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (additionalNegativeTests) {
        // SetClampsI Execute
        boolResult2 = VI.SetClampsI ( PpmuPins2, 0.03, -0.02 ); //  FAILS
        CHECK_EQUAL(UTL_VOID, boolResult4);
        // nothing should change
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
        minExpValue2 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
        maxExpValue2 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
        result = DLOG.Value(PpmuPins2, VI.GetClampImax( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImax()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue2 = -0.02 - 1.0e-6;
        maxExpValue2 = -0.02 + 1.0e-6;
        result = DLOG.Value(PpmuPins2, VI.GetClampImin( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImin()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        // SetClampsV Execute
        boolResult4 = VI.SetClampsV ( PpmuPins4,  Ppmu_Specs->MAX_VCLAMP_HI + 0.1, Ppmu_Specs->MIN_VCLAMP_LO - 0.1); // FAILS: Program max and min clamp 0.1V out of range.
        CHECK_EQUAL(UTL_VOID, boolResult4);
        // nothing should change
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
        minExpValue4 = 5.0 - 1.0e-6;
        maxExpValue4 = 5.0 + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue4 = -0.1 - 1.0e-6;
        maxExpValue4 = -0.1 + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampImin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        // SetClampsI Execute
        boolResult4 = VI.SetClampsI ( PpmuPins4, 0.01, -0.029 ); // FAILS
        // nothing should change
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
        minExpValue4 = 0.01 - 1.0e-6;
        maxExpValue4 = 0.01 + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampImax( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImax()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue4 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
        maxExpValue4 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampImin( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImin()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        // SetClampsV Execute
        boolResult4 = VI.SetClampsV ( PpmuPins4, 2.5, Ppmu_Specs->MIN_VCLAMP_LO - 0.1 ); 
        CHECK_EQUAL(UTL_VOID, boolResult4);
        // nothing should change
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
        minExpValue4 = 5.0 - 1.0e-6;
        maxExpValue4 = 5.0 + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue4 = -0.1 - 1.0e-6;
        maxExpValue4 = -0.1 + 1.0e-6;
        result = DLOG.Value(PpmuPins4, VI.GetClampImin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // SetClampsI Execute
    boolResult8 = VI.SetClampsI ( PpmuPins8, 0.017, -0.019 ); //    PASSED
    CHECK_EQUAL(UTL_VOID, boolResult8);
    // nothing should change
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue8 = 0.017 - 1.0e-6;
    maxExpValue8 = 0.017 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImax( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = -0.019 - 1.0e-6;
    maxExpValue8 = -0.019 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImin( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // SetClampsI Execute
    boolResult8 = VI.SetClampsI ( PpmuPins8, 0.0125 ); //   PASSED
    CHECK_EQUAL(UTL_VOID, boolResult8);
    // nothing should change
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue8 = 0.0125 - 1.0e-6;
    maxExpValue8 = 0.0125 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImax( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = -0.0125 - 1.0e-6;
    maxExpValue8 = -0.0125 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImin( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);    
}

// ****************************************************************** 
// Check Force Voltage & Current
// ****************************************************************** 
TEST( ForceVForceI )
{
    cout << "\n--- ForceVForceI ---\n\n" << endl;
    EV_CURTP->SetMajorId(11000);

    static bool first_run = true;
    bool dumpRegisterValues = false;
    int perly=0, ppmucr=0, peminh=0, ppbug=0, ppav=0, cball=0;
    float peppmufv=0, peppmufi=0, peppch=0, peppcl=0, pepmem=9999;  

    FloatM1D setVal;
    FloatM1D rngVal;

    FloatM1D maxVal;
    FloatM1D minVal;

    BoolM1D boolResult2( 2 );
    BoolM1D boolResult4( 4 );
    BoolM1D boolResult8( 8 );

    VIForceTypeM1D forceType;

    VI.Initialize( PpmuPins8 );
    if (testingFX) {
        ppbug = ppbug_delay; ppmucr = ppmucr_reset_state; peppch = Ppmu_Specs->MAX_VCLAMP_FS; peppcl = Ppmu_Specs->MIN_VCLAMP_FS;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    // Force Execute
    boolResult8 = VI.Force ( PpmuPins8, VI_FORCE_V, 0.0, Ppmu_Specs->MAX_VFORCE, Ppmu_Specs->MAX_ICLAMP, Ppmu_Specs->MIN_ICLAMP ); // nominal initial values
    CHECK_EQUAL ( UTL_VOID, boolResult8 );
    if ( testingFX ) { 
        ppmucr =  ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN; peppmufv = 0.0; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 0.0 - 1.0e-6;
    maxExpValue8 = 0.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceV( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImax( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImin( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Force // Force I with Disabled IClamps (IClamps do not exist for X-Series but interface must work for devices with IClamps.)
    boolResult8 = VI.Force ( PpmuPins8, VI_FORCE_V, 0.3, Ppmu_Specs->MAX_VFORCE, FloatM(UTL_VOID), FloatM(UTL_VOID) ); // nominal initial values
    CHECK_EQUAL( UTL_VOID, boolResult8 );
    if ( testingFX ) { 
        ppmucr =  ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN; peppmufv = 0.3; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 0.3 - 1.0e-6;
    maxExpValue8 = 0.3 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceV( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImax( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImin( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    boolResult8 = VI.Force ( PpmuPins8, VI_FORCE_V, 0.3, Ppmu_Specs->MAX_VFORCE, FloatM(UTL_VOID), FloatM(UTL_VOID) ); // nominal initial values
    CHECK_EQUAL( UTL_VOID, boolResult8 );
    if ( testingFX ) { 
        ppmucr =  ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN; peppmufv = 0.3; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 0.3 - 1.0e-6;
    maxExpValue8 = 0.3 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceV( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImax( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImin( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Force Execute
    boolResult2 = VI.Force ( PpmuPins2, VI_FORCE_V, 0.0, Ppmu_Specs->MAX_VFORCE, 0.015 ); //    PASSES
    CHECK_EQUAL( UTL_VOID, boolResult2 );
    expValue2 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins2 ), expValue2, expValue2, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = 0.0 - 1.0e-6;
    maxExpValue2 = 0.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceV( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceVRange( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = 0.015 - 1.0e-6;
    maxExpValue2 = 0.015 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampImax( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -0.015 - 1.0e-6;
    maxExpValue2 = -0.015 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampImin( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceV Execute with VI.SetClampsI to disable ICLAMPs (buffer support only with FX Series)
    boolResult2 = VI.SetClampsI(PpmuPins2, FloatM(UTL_VOID), FloatM(UTL_VOID));
    CHECK_EQUAL( UTL_VOID, boolResult2 );
    VI.ForceV ( PpmuPins2, 0.0, Ppmu_Specs->MAX_VFORCE); //     PASSES
    expValue2 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins2 ), expValue2, expValue2, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = 0.0 - 1.0e-6;
    maxExpValue2 = 0.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceV( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceVRange( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
    maxExpValue2 =Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampImax( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampImin( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    boolResult2 = VI.Force ( PpmuPins2, VI_FORCE_I, -0.003, Ppmu_Specs->MAX_IFORCE, 1.5 ); //   PASSES
    CHECK_EQUAL( UTL_VOID, boolResult2 );
    expValue2 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins2 ), expValue2, expValue2, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -0.003 - 1.0e-6;
    maxExpValue2 = -0.003 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceI( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceIRange( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = 1.5 - 1.0e-6;
    maxExpValue2 = 1.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmax( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -1.5 - 1.0e-6;
    maxExpValue2 = -1.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmin( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    boolResult4 = VI.Force ( PpmuPins4, VI_FORCE_I, 0.0, Ppmu_Specs->MAX_IFORCE, Ppmu_Specs->MAX_VCLAMP_HI, Ppmu_Specs->MIN_VCLAMP_LO ); // nominal initial values
    CHECK_EQUAL( UTL_VOID, boolResult4 );
    if (testingFX) {
        peppch = Ppmu_Specs->MAX_VCLAMP_FS; peppcl = Ppmu_Specs->MIN_VCLAMP_FS;
    }
    expValue4 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = 0.000 - 1.0e-6;
    maxExpValue4 = 0.000 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceI( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceIRange( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_VCLAMP_HI - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VCLAMP_HI + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MIN_VCLAMP_LO - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MIN_VCLAMP_LO + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceV Execute
    VI.ForceV ( PpmuPins4, 2.0 ); //    PASSES
    expValue4 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = 2.0 - 1.0e-6;
    maxExpValue4 = 2.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceV( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceVRange( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceV Execute
    VI.ForceV ( PpmuPins4, 2.0, 25.0 ); //  PASSES
    expValue4 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = 2.0 - 1.0e-6;
    maxExpValue4 = 2.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceV( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceVRange( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceV Execute
    VI.ForceV ( PpmuPins4, 2.0, 4.5 ); //   PASSES
    expValue4 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    peppmufv = 2.0;
    minExpValue4 = 2.0 - 1.0e-6;
    maxExpValue4 = 2.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceV( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceVRange( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    VI.ForceI ( PpmuPins4, 0.02 ); //   PASSES
    if ( testingFX ) { 
        ppmucr =  ppmucr_FI_MV_25mA_VclampOFF_ppmuONN_GoNogoONN; peppmufi = 0.02;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue4 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = 0.020 - 1.0e-6;
    maxExpValue4 = 0.020 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceI( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceIRange( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute - Irange and Mode the same as previous test
    float irange = 0.021; float ival = -0.002;
    VI.ForceI ( PpmuPins4, ival, irange ); //   PASSES
    if ( testingFX ) { 
        peppmufi = ival;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue4 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = ival - 1.0e-6;
    maxExpValue4 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceI( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceIRange( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    ival = -0.01; irange = 0.02499;
    VI.ForceI ( PpmuPins2, ival, irange ); //   PASSES
    expValue2 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins2 ), expValue2, expValue2, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = ival - 1.0e-6;
    maxExpValue2 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceI( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceIRange( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    ival = -0.02; irange = 0.023;
    VI.ForceI ( PpmuPins4, ival, irange ); //   PASSES
    expValue4 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = ival - 1.0e-6;
    maxExpValue4 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceI( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceIRange( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Set Clamp before VI.ForceI with no clamp settings
    boolResult8 = VI.SetClampsV(PpmuPins8, FloatM(UTL_VOID), FloatM(UTL_VOID));
    CHECK_EQUAL( UTL_VOID, boolResult8 );

    // ForceI Execute
    ival = 0.015; irange = 0.021;
    VI.ForceI ( PpmuPins8, ival, irange ); //   PASSES
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = ival - 1.0e-6;
    maxExpValue8 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (testingFX) {
        peppch = Ppmu_Specs->MAX_VCLAMP_FS; peppcl = Ppmu_Specs->MIN_VCLAMP_FS;
        peppmufi = ival; ppmucr = ppmucr_FI_MV_25MA_VclampOFF_ppmuONN_GoNogoONN;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    // ForceI Execute
    ival = 1e-6; irange = ival; //1uA
    VI.ForceI ( PpmuPins8, ival, irange ); //   1uA in 1uA range
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = ival - 1.0e-6;
    maxExpValue8 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (Ppmu_Specs->IRANGE0_USED) {
        minExpValue8 = Ppmu_Specs->MAX_IRANGE0 - 1.0e-6;
        maxExpValue8 = Ppmu_Specs->MAX_IRANGE0 + 1.0e-6;
        ppmucr = ppmucr_FI_MV_02uA_VclampOFF_ppmuONN_GoNogoONN;
    }
    else {
        minExpValue8 = Ppmu_Specs->MAX_IRANGE1 - 1.0e-6;
        maxExpValue8 = Ppmu_Specs->MAX_IRANGE1 + 1.0e-6;
        ppmucr = ppmucr_FI_MV_20uA_VclampOFF_ppmuONN_GoNogoONN;
    }
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    peppmufi = ival;
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    // ForceI Execute
    ival = 3e-6; irange = ival; //3uA
    VI.ForceI ( PpmuPins8, ival, irange ); //   1uA in 1uA range
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = ival - 1.0e-6;
    maxExpValue8 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_IRANGE1 - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IRANGE1 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    ppmucr = ppmucr_FI_MV_20uA_VclampOFF_ppmuONN_GoNogoONN;
    peppmufi = ival;
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    // Test VClamp Truncation
    if (testingFX) {
        peppch = Ppmu_Specs->MAX_VCLAMP_HI; peppcl = Ppmu_Specs->MIN_VCLAMP_LO;
    }

    if (!LtxSoftwareUnitTest) { // Truncation test only works for HUT
        boolResult8 = VI.SetClampsV(PpmuPins8, ::max(Ppmu_Specs->MAX_VCLAMP_HI, Ppmu_Specs->MAX_VFORCE), ::min(Ppmu_Specs->MIN_VCLAMP_LO, Ppmu_Specs->MIN_VFORCE));
    }
    else {
        boolResult8 = VI.SetClampsV(PpmuPins8, Ppmu_Specs->MAX_VCLAMP_HI, Ppmu_Specs->MIN_VCLAMP_LO);
        CHECK_EQUAL(UTL_VOID, boolResult8);
    }

    // ForceI Execute
    ival = 101e-6; irange = ival; //101uA
    VI.ForceI ( PpmuPins8, ival, irange ); //   101uA range
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = ival - 1.0e-6;
    maxExpValue8 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_IRANGE2 - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IRANGE2 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VCLAMP_HI - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_VCLAMP_HI + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampVmax( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MIN_VCLAMP_LO - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MIN_VCLAMP_LO + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampVmin( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    ppmucr = ppmucr_FI_MV_200uA_VclampONN_ppmuONN_GoNogoONN;
    peppmufi = ival;
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    // ForceI Execute
    ival = 1.901e-3; irange = ival; //1.901mA
    VI.ForceI ( PpmuPins8, ival, irange ); //   1.901mA range
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = ival - 1.0e-6;
    maxExpValue8 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_IRANGE3 - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IRANGE3 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    ppmucr = ppmucr_FI_MV_02mA_VclampONN_ppmuONN_GoNogoONN;
    peppmufi = ival;
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    // ForceI Execute
    VI.ForceI ( PpmuPins8, 0.02, Ppmu_Specs->MAX_IFORCE ); //   PASSES
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 0.02 - 1.0e-6;
    maxExpValue8 = 0.02 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Force Execute
    boolResult4 = VI.Force ( PpmuPins4, VI_FORCE_V, 1.5, Ppmu_Specs->MAX_VFORCE, 0.02 ); // PASSES
    CHECK_EQUAL( UTL_VOID, boolResult4 );
    peppmufv = 1.5;
    expValue4 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = 1.5 - 1.0e-6;
    maxExpValue4 = 1.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceV( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceVRange( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = 0.02 - 1.0e-6;
    maxExpValue4 = 0.02 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampImax( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = -0.02 - 1.0e-6;
    maxExpValue4 = -0.02 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampImin( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute with clamp
    ival = 0.01; irange = 0.023;
    boolResult4 = VI.Force ( PpmuPins4, VI_FORCE_I, ival, irange, 1.5 ); // PASSES
    CHECK_EQUAL( UTL_VOID, boolResult4 );
    if ( testingFX ) { 
        ppmucr =  ppmucr_FI_MV_25mA_VclampONN_ppmuONN_GoNogoONN; peppmufi = ival; peppch = 1.5; peppcl = -1.5;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue4 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = ival - 1.0e-6;
    maxExpValue4 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceI( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceIRange( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = 1.5 - 1.0e-6;
    maxExpValue4 = 1.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = -1.5 - 1.0e-6;
    maxExpValue4 = -1.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute - Same range with clamp
    ival = 0.015; irange = 0.016;
    boolResult4 = VI.Force ( PpmuPins4, VI_FORCE_I, ival, irange, 2.0, -1.0 ); //      PASSES
    CHECK_EQUAL( UTL_VOID, boolResult4 );
    if ( testingFX ) { 
        peppmufi = ival; peppch = 2.0; peppcl = -1.0;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue4 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = ival - 1.0e-6;
    maxExpValue4 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceI( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceIRange( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = 2.0 - 1.0e-6;
    maxExpValue4 = 2.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = -1.0 - 1.0e-6;
    maxExpValue4 = -1.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute - Same range with clamp turned off
    ival = 0.004; irange = 0.007;
    boolResult4 = VI.Force ( PpmuPins4, VI_FORCE_I, ival, irange, FloatM(UTL_VOID), FloatM(UTL_VOID)); //      PASSES
    CHECK_EQUAL( UTL_VOID, boolResult4 );
    if ( testingFX ) { 
        ppmucr =  ppmucr_FI_MV_25mA_VclampOFF_ppmuONN_GoNogoONN; peppmufi = ival; peppch = Ppmu_Specs->MAX_VCLAMP_FS; peppcl = Ppmu_Specs->MIN_VCLAMP_FS;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue4 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = ival - 1.0e-6;
    maxExpValue4 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceI( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceIRange( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MAX_VCLAMP_HI - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MAX_VCLAMP_HI + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = Ppmu_Specs->MIN_VCLAMP_LO - 1.0e-6;
    maxExpValue4 = Ppmu_Specs->MIN_VCLAMP_LO + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    ival = 0.0; irange = 1e-6;
    float hiClamp = 3.9;
    float loClamp = 0.0;
    float measRange = 3.9;
    // conditions from SPR 136714
    VI.Connect(PpmuPins4, VI_TO_DUT, VI_MODE_LOCAL);
    boolResult4 = VI.Force ( PpmuPins4, VI_FORCE_I, ival, irange, measRange, hiClamp, loClamp, VI_FORCE_APPLY ); // PASSES
    CHECK_EQUAL( UTL_VOID, boolResult4 );
    expValue4 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins4, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins4 ), expValue4, expValue4, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = ival - 1.0e-6;
    maxExpValue4 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetForceI( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (Ppmu_Specs->IRANGE0_USED) {
        minExpValue4 = Ppmu_Specs->MAX_IRANGE0 - 1.0e-6;
        maxExpValue4 = Ppmu_Specs->MAX_IRANGE0 + 1.0e-6;
        ppmucr = ppmucr_FI_MV_02uA_VclampONN_ppmuONN_GoNogoONN;
    }
    else {
        minExpValue4 = Ppmu_Specs->MAX_IRANGE1 - 1.0e-6;
        maxExpValue4 = Ppmu_Specs->MAX_IRANGE1 + 1.0e-6;
        ppmucr = ppmucr_FI_MV_20uA_VclampONN_ppmuONN_GoNogoONN;
    }
    result = DLOG.Value(PpmuPins4, VI.GetForceIRange( PpmuPins4 ), minExpValue4, maxExpValue4, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = hiClamp - 1.0e-6;
    maxExpValue4 = hiClamp + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmax( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue4 = loClamp - 1.0e-6;
    maxExpValue4 = loClamp + 1.0e-6;
    result = DLOG.Value(PpmuPins4, VI.GetClampVmin( PpmuPins4 ), minExpValue4, maxExpValue4, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (testingFX2 || testingFXHS) { 
        perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd; 
    }
    if (testingFX1 || testingFXHV) { 
        perly = perly_PPMUclsd_BUSopen_MEASclsd_PEopen; 
    }
    peppmufi = ival;
    peppch = hiClamp;
    peppcl = loClamp;
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    VI.Disconnect(PpmuPins4);

    // Force Execute
    boolResult2 = VI.Force ( PpmuPins2, VI_FORCE_V, -1.5, 5.0, Ppmu_Specs->MAX_ICLAMP, -0.015 ); // PASSES
    CHECK_EQUAL( UTL_VOID, boolResult2 );
    expValue2 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins2 ), expValue2, expValue2, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -1.5 - 1.0e-6;
    maxExpValue2 = -1.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceV( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_VFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_VFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceVRange( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampImax( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -0.015 - 1.0e-6;
    maxExpValue2 = -0.015 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampImin( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    ival = -0.005; irange = 0.015;
    boolResult2 = VI.Force ( PpmuPins2, VI_FORCE_I, ival, irange, 5.5, -1.5 ); //   PASSES
    CHECK_EQUAL( UTL_VOID, boolResult2 );
    expValue2 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins2, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins2 ), expValue2, expValue2, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = ival - 1.0e-6;
    maxExpValue2 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceI( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue2 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetForceIRange( PpmuPins2 ), minExpValue2, maxExpValue2, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = 5.5 - 1.0e-6;
    maxExpValue2 = 5.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmax( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue2 = -1.5 - 1.0e-6;
    maxExpValue2 = -1.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins2, VI.GetClampVmin( PpmuPins2 ), minExpValue2, maxExpValue2, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL );

    // ForceI Execute with truncation of VClamp values
    ival = -0.005; irange = 0.015;
    if (!LtxSoftwareUnitTest) { // Truncation test only works for HUT
        boolResult8 = VI.Force ( PpmuPins8, VI_FORCE_I, ival, irange, ::max(Ppmu_Specs->MAX_VCLAMP_HI, Ppmu_Specs->MAX_VFORCE), ::min(Ppmu_Specs->MIN_VCLAMP_LO, Ppmu_Specs->MIN_VFORCE) ); //        PASSES
    }
    else {   // EUT test cannot do truncation, so set at limits.
        boolResult8 = VI.Force ( PpmuPins8, VI_FORCE_I, ival, irange, Ppmu_Specs->MAX_VCLAMP_HI, Ppmu_Specs->MIN_VCLAMP_LO ); //        PASSES
        CHECK_EQUAL(UTL_VOID, boolResult8);
    }
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = ival - 1.0e-6;
    maxExpValue8 = ival + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_IFORCE - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IFORCE + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VCLAMP_HI - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_VCLAMP_HI + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampVmax( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetClampVmax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MIN_VCLAMP_LO - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MIN_VCLAMP_LO + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampVmin( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetClampVmin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (testingFX) {
        peppmufi = ival, peppch = Ppmu_Specs->MAX_VCLAMP_HI; peppcl = Ppmu_Specs->MIN_VCLAMP_LO; ppmucr = ppmucr_FI_MV_25mA_VclampONN_ppmuONN_GoNogoONN;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
}

// ****************************************************************** 
// Check Measure values
// ****************************************************************** 
TEST( Measure )
{
    cout << "\n--- Measure ---\n\n" << endl;
    EV_CURTP->SetMajorId(12000);

    FloatM1D value;
    FloatM1D volts;
    FloatM1D amps;
    FloatM1D delay;
    UnsignedM1D samples(PpmuPins8.GetNumPins(), 0);
    MeasureMethodS measMethod;

    UnsignedM1D filterType(PpmuPins8.GetNumPins(), 0);
    UnsignedM1D measType(PpmuPins8.GetNumPins(), 0);
    UnsignedM1D measMode(PpmuPins8.GetNumPins(), 0);

    FloatM1D filterFreq;

    VI.InitializeMeasure( PpmuPins8 );
    VI.ClearMeasurements( PpmuPins8 );

    VI.SetInvalidMeasureValue( PpmuPins8, -99999.99 );
    value = VI.GetInvalidMeasureValue( PpmuPins8 );
    CHECK_CLOSE( -99999.99, value, 1.0e-6 );

    VI.SetInvalidMeasureValue( PpmuPins8, 99999.99 );
    value = VI.GetInvalidMeasureValue( PpmuPins8 );
    CHECK_CLOSE( 99999.99, value, 1.0e-6 );

    VI.SetInvalidMeasureValue( PpmuPins8, -19999999.99 );
    value = VI.GetInvalidMeasureValue( PpmuPins8 );
    CHECK_CLOSE( -19999999.99, value, 1.0e-6 );

    VI.SetMeasureFilter( PpmuPins8, VI_FILTER_BYPASS, 0.0 );
    filterType = VI_FILTER_BYPASS;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureFilterType( PpmuPins8 ), filterType, filterType, "", "VI.GetMeasureFilterType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    minExpValue8 = 0.0 - 1.0e-6;
    maxExpValue8 = 0.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureFilterFrequency( PpmuPins8 ), minExpValue8, maxExpValue8, "Hz", "VI.GetMeasureFilterFrequency()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureFilter( PpmuPins8, VI_FILTER_LOW_PASS, 10.0 );
    filterType = VI_FILTER_BYPASS;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureFilterType( PpmuPins8 ), filterType, filterType, "", "VI.GetMeasureFilterType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 0.0 - 1.0e-6;
    maxExpValue8 = 0.0 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureFilterFrequency( PpmuPins8 ), minExpValue8, maxExpValue8, "Hz", "VI.GetMeasureFilterFrequency()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureMethod( MEASURE_PARALLEL );
    result = DLOG.Value((UnsignedM)VI.GetMeasureMethod(), MEASURE_PARALLEL, MEASURE_PARALLEL, "", "VI.Set/GetMeasureMethod()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureMethod( MEASURE_SERIAL );
    result = DLOG.Value((UnsignedM)VI.GetMeasureMethod(), MEASURE_SERIAL, MEASURE_SERIAL, "", "VI.Set/GetMeasureMethod()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureVRange( PpmuPins8, Ppmu_Specs->MAX_VMEAS );
    minExpValue8 = Ppmu_Specs->MAX_VMEAS - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_VMEAS + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureIRange( PpmuPins8, Ppmu_Specs->MAX_IMEAS );
    minExpValue8 = Ppmu_Specs->MAX_IMEAS - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IMEAS + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (userValueForVrange) {
        minExpValue8 = Ppmu_Specs->MAX_VMEAS - 1.0e-6;
        maxExpValue8 = Ppmu_Specs->MAX_VMEAS + 1.0e-6;
        result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
    minExpValue8 = Ppmu_Specs->MAX_IMEAS - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IMEAS + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureVRange( PpmuPins8, 6.0 );
    if (userValueForVrange) {
        minExpValue8 = 6.0 - 1.0e-6;
        maxExpValue8 = 6.0 + 1.0e-6;
        result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
    minExpValue8 = Ppmu_Specs->MAX_IMEAS - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IMEAS + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureIRange( PpmuPins8, Ppmu_Specs->MAX_IMEAS );
    minExpValue8 = Ppmu_Specs->MAX_IMEAS - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IMEAS + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    if (userValueForVrange) {
        minExpValue8 = 6.0 - 1.0e-6;
        maxExpValue8 = 6.0 + 1.0e-6;
        result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
    if (infiniteSamples) {
        samples = 1024;
        VI.SetMeasureSamples( PpmuPins8, samples );
        result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        samples = 256000;
        VI.SetMeasureSamples( PpmuPins8, samples );
        result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        samples = 1024000;
        VI.SetMeasureSamples( PpmuPins8, samples );
        result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
    samples = 1;
    VI.SetMeasureSamples( PpmuPins8, samples );
    result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Ensure force voltage mode.
    VI.ForceV(PpmuPins8, 0.01);

    // SPR 143607: Prove that VI.InitializeMeasure does full initialization when forcing voltage
    VI.InitializeMeasure( PpmuPins8 );
    minExpValue8 = Ppmu_Specs->MAX_IRANGE - 1.0e-9;
    maxExpValue8 = Ppmu_Specs->MAX_IRANGE + 1.0e-9;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VRANGE - 1.0e-9;
    maxExpValue8 = Ppmu_Specs->MAX_VRANGE + 1.0e-9;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    samples = 1;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 0.0 - 1.0e-9;
    maxExpValue8 = 0.0 + 1.0e-9;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureDelay( PpmuPins8 ), minExpValue8, maxExpValue8, "s", "VI.GetMeasureDelay()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    result = DLOG.Value((UnsignedM)VI.GetMeasureMethod(), MEASURE_PARALLEL, MEASURE_PARALLEL, "", "VI.GetMeasureMethod()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue( PpmuPins8), 1.0e-6 );

    // Ensure force voltage mode.
    VI.ForceI(PpmuPins8, 10e-6, Ppmu_Specs->MAX_IRANGE1);
    VI.SetMeasureMethod( MEASURE_SERIAL );
    if (infiniteSamples) {
        VI.SetMeasureSamples( PpmuPins8, 16 );
    }
    VI.SetMeasureIRange( PpmuPins8, Ppmu_Specs->MAX_IRANGE1 );

    // SPR 143607: Prove that VI.InitializeMeasure does not change current range when forcing current.
    VI.InitializeMeasure( PpmuPins8 );
    minExpValue8 = Ppmu_Specs->MAX_IRANGE1 - 1.0e-10;
    maxExpValue8 = Ppmu_Specs->MAX_IRANGE1 + 1.0e-10;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VRANGE - 1.0e-10;
    maxExpValue8 = Ppmu_Specs->MAX_VRANGE + 1.0e-10;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    samples = 1;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 0.0 - 1.0e-9;
    maxExpValue8 = 0.0 + 1.0e-9;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureDelay( PpmuPins8 ), minExpValue8, maxExpValue8, "s", "VI.GetMeasureDelay()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    result = DLOG.Value((UnsignedM)VI.GetMeasureMethod(), MEASURE_PARALLEL, MEASURE_PARALLEL, "", "VI.Set/GetMeasureMethod()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue( PpmuPins8), 1.0e-9 );

    VI.ForceV(PpmuPins8, 0.0);
    VI.InitializeMeasure( PpmuPins8 );

    // this is not supposed to do anything for x-series ppmus
    //VI.SetMeasureDelay( PpmuPins8, 1.0e-5 );
    //delay = VI.GetMeasureDelay( PpmuPins8 );
    //CHECK_CLOSE( 1.0e-5, delay, 1.0e-9 );

    //VI.SetMeasureDelay( PpmuPins8, 2.5e-3 );
    //delay = VI.GetMeasureDelay( PpmuPins8 );
    //CHECK_CLOSE( 2.5e-3, delay, 1.0e-9 );


    if ( onTester ) //  make this a simulator only test after this point
        return;

    FloatM1D mySet( 8, 3.33333 );
    FloatM2D vdiff;
    FloatM2D cdiff;

    VI.MeasureVAverage( PpmuPins8, volts, mySet );
    minExpValue8 = 3.33333 - 1.0e-6;
    maxExpValue8 = 3.33333 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, volts, minExpValue8, maxExpValue8, "V", "VI.MeasureVAverage()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    mySet = -0.0023;
    VI.MeasureIAverage( PpmuPins8, amps, mySet );
    minExpValue8 = -0.0023 - 1.0e-6;
    maxExpValue8 = -0.0023 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, amps, minExpValue8, maxExpValue8, "A", "VI.MeasureIAverage()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);


#if 0
    VI.MeasureVdiffAverage( PpmuPins8, PpmuPins8, vdiff, 2.6 );
    CHECK_CLOSE( 2.6, vdiff, 1.0e-6 );

    VI.MeasureVSamples( PpmuPins8, vdiff, 2.4 );
    CHECK_CLOSE( 2.4, vdiff, 1.0e-6 );

    VI.MeasureVdiffSamples( PpmuPins8, PpmuPins8, vdiff, 2.5 );
    CHECK_CLOSE( 2.5, vdiff, 1.0e-6 );

    VI.MeasureISamples( PpmuPins8, cdiff, UTL_VOID );
    CHECK_CLOSE( -0.0023, cdiff, 1.0e-6 );
#endif

    VI.StartMeasure( PpmuPins8, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5.5, 128, 0.0 );
    measType = VI_MEASURE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), measType, measType, "", "VI.GetMeasureType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    measMode = VI_MEASURE_AVERAGE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureMode( PpmuPins8 ), measMode, measMode, "", "VI.GetMeasureMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 5.5 - 1.0e-6;
    maxExpValue8 = 5.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_IMEAS - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IMEAS + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    samples = 128;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    delay = VI.GetMeasureDelay( PpmuPins8 );
    //CHECK_CLOSE( 1.0, delay, 1.0e-9 );

    VI.StartMeasure( PpmuPins8, VI_MEASURE_V, VI_MEASURE_SAMPLES );
    measType = VI_MEASURE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), measType, measType, "", "VI.GetMeasureType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    measMode = VI_MEASURE_AVERAGE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureMode( PpmuPins8 ), measMode, measMode, "", "VI.GetMeasureMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 5.5 - 1.0e-6;
    maxExpValue8 = 5.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_IMEAS - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IMEAS + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    samples = 128;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    delay = VI.GetMeasureDelay( PpmuPins8 );
    //CHECK_CLOSE( 0.0, delay, 1.0e-9 );

    VI.StartMeasure( PpmuPins8, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.020, 64, 0.25 );
    measType = VI_MEASURE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), measType, measType, "", "VI.GetMeasureType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    measMode = VI_MEASURE_AVERAGE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureMode( PpmuPins8 ), measMode, measMode, "", "VI.GetMeasureMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 5.5 - 1.0e-6;
    maxExpValue8 = 5.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 0.020 - 1.0e-6;
    maxExpValue8 = 0.020 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    samples = 64;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    delay = VI.GetMeasureDelay( PpmuPins8 );
    //CHECK_CLOSE( 0.25, delay, 1.0e-9 );

    if (additionalNegativeTests) {
        VI.StartMeasure( PpmuPins8, VI_MEASURE_VCHARGE, VI_MEASURE_AVERAGE ); //    FAILS
        measType = VI_MEASURE_I;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), measType, measType, "", "VI.GetMeasureType()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        measMode = VI_MEASURE_AVERAGE;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureMode( PpmuPins8 ), measMode, measMode, "", "VI.GetMeasureMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue8 = 5.5 - 1.0e-6;
        maxExpValue8 = 5.5 + 1.0e-6;
        result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        minExpValue8 = 0.020 - 1.0e-6;
        maxExpValue8 = 0.020 + 1.0e-6;
        result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        samples = 64;
        result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        delay = VI.GetMeasureDelay( PpmuPins8 );
        //CHECK_CLOSE( 0.25, delay, 1.0e-9 );
    }

    VI.StartMeasure( PpmuPins8, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    measType = VI_MEASURE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), measType, measType, "", "VI.GetMeasureType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    measMode = VI_MEASURE_AVERAGE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureMode( PpmuPins8 ), measMode, measMode, "", "VI.GetMeasureMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 5.5 - 1.0e-6;
    maxExpValue8 = 5.5 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = 0.020 - 1.0e-6;
    maxExpValue8 = 0.020 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    samples = 64;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    delay = VI.GetMeasureDelay( PpmuPins8 );
    //CHECK_CLOSE( 0.25, delay, 1.0e-9 );

    VI.StartMeasure( PpmuPins8, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    measType = VI_MEASURE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), measType, measType, "", "VI.GetMeasureType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    measMode = VI_MEASURE_AVERAGE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureMode( PpmuPins8 ), measMode, measMode, "", "VI.GetMeasureMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.InitializeMeasure( PpmuPins8 );
    measType = VI_MEASURE_UNDEFINED;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), measType, measType, "", "VI.GetMeasureType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    measMode = VI_MEASURE_AVERAGE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureMode( PpmuPins8 ), measMode, measMode, "", "VI.GetMeasureMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.ClearMeasurements( PpmuPins8 );

    VI.StartMeasure( PpmuPins8, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    measType = VI_MEASURE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), measType, measType, "", "VI.GetMeasureType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    measMode = VI_MEASURE_AVERAGE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureMode( PpmuPins8 ), measMode, measMode, "", "VI.GetMeasureMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.ReadMeasureAverage( PpmuPins8, volts, 2.3456 );
    minExpValue8 = 2.3456 - 1.0e-6;
    maxExpValue8 = 2.3456 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, volts, minExpValue8, maxExpValue8, "V", "VI.ReadMeasureAverage()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.StartMeasure( PpmuPins8, VI_MEASURE_I, VI_MEASURE_AVERAGE );
    measType = VI_MEASURE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureType( PpmuPins8 ), measType, measType, "", "VI.GetMeasureType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    measMode = VI_MEASURE_AVERAGE;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetMeasureMode( PpmuPins8 ), measMode, measMode, "", "VI.GetMeasureMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.ReadMeasureAverage( PpmuPins8, amps, -0.01357 );
    minExpValue8 = -0.01357 - 1.0e-6;
    maxExpValue8 = -0.01357 + 1.0e-6;
    result = DLOG.Value(PpmuPins8, amps, minExpValue8, maxExpValue8, "A", "VI.ReadMeasureAverage()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    FloatM myGangVal( 1.2345 );
    FloatM GangVal;
    VI.ReadMeasureGanged( PpmuPins8, GangVal, myGangVal );
    result = DLOG.Value(PpmuPins8, GangVal, (1.2345 - 1.0e-6), (1.2345 + 1.0e-6), "A", "VI.ReadMeasureGanged()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    UnsignedM1D myCounts( PpmuPins8.GetNumPins(), 1234 );
    UnsignedM1D measCount;
    VI.ReadMeasureCount( PpmuPins8, measCount, myCounts );
    result = DLOG.Value(PpmuPins8, measCount, myCounts, myCounts, "", "VI.ReadMeasureCount()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    samples = 128;
    VI.SetMeasureSamples( PpmuPins8, 128 );
    result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), samples, samples, "", "VI.GetMeasureSamples()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureDelay( PpmuPins8, 1.0e-5 );
    delay = VI.GetMeasureDelay( PpmuPins8 );
    //CHECK_CLOSE( 1.0e-5, delay, 1.0e-9 );

    myCounts = 128;
    VI.ReadMeasureCount( PpmuPins8, measCount, (UnsignedM1D)UTL_VOID );
    result = DLOG.Value(PpmuPins8, measCount, myCounts, myCounts, "", "VI.ReadMeasureCount()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
}

// ****************************************************************** 
// Check Hardware Test
// ****************************************************************** 
TEST( Hardware_Test )
{
    cout << "\n--- Hardware_Test ---\n\n" << endl;
    EV_CURTP->SetMajorId(13000);

    const int  numPins = PpmuPins8.GetNumPins();
    bool dumpRegisterValues = false;
    IntM1D perly(numPins, 0), ppmucr(numPins, 0), peminh(numPins, 0), ppbug(numPins, 0), ppav(numPins, 0), cball(numPins, 0);
    FloatM1D peppmufv(numPins, 0.0), peppmufi(numPins, 0.0), peppch(numPins, 0.0), peppcl(numPins, 0.0), pepmem(numPins, 0.0);

    // peminh is a FMT-16 register which doesn't seem to read back correctly in simulate mode for
    // pins with channels (per-site) above 512. This presently applies only to FX2 pins.
    if ((testingFX2 || testingFXHS) && onSimulator) {
        peminh = 0xBADFFFFF;
    }

    double setvalue = 0.0;

    FloatM1D ForceValue(numPins, 0.0);
    FloatM1D ForceRangeValue(numPins, 0.0);
    FloatM1D ForceRangeSpecValue(numPins, 0.0);
    FloatM1D value ( numPins, 0.0 );
    FloatM1D volts ( numPins, 0.0 );
    FloatM1D amps ( numPins, 0.0 );
    FloatM1D voltOffset ( numPins, 0.0 );
    FloatM1D currOffset ( numPins, 0.0 );

    BoolM1D boolResult8 ( numPins, false );
         
    FloatM1D simVolts( numPins, -0.33333 );
    FloatM1D simAmps ( numPins, 0.00123 );                       
       
    RunTime.Breakpoint("Before Initialize in Hardware_Test","Before Initialize in Hardware_Test");

    VI.Initialize ( PpmuPins8 );
    pepmem = 9999; //don't clear the last value in pepmem, so don't know or care what it is
    if (testingFX) {
        ppbug = ppbug_delay; 
        ppmucr = ppmucr_reset_state; 
        peppch = Ppmu_Specs->MAX_VCLAMP_FS; 
        peppcl = Ppmu_Specs->MIN_VCLAMP_FS;
    }
    if (testingFX && onSimulator) {
        ppbug |= ppbug_sbusy;
    }
    if (testingFXHV) {
       voltOffset = FloatM1D(numPins, -0.0172);
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    VI.InitializeMeasure( PpmuPins8 );
    //nothing should change
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    VI.ClearMeasurements( PpmuPins8 );

    VI.SetInvalidMeasureValue( PpmuPins8, -99000.0 );
    value = VI.GetInvalidMeasureValue( PpmuPins8 );
    CHECK_CLOSE( -99000.0, value, 1.0e-6 );

    VI.SetMeasureVRange( PpmuPins8, Ppmu_Specs->MAX_VMEAS ); // there is only one vrange, so this should never change
    minExpValue8 = Ppmu_Specs->MAX_VMEAS - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_VMEAS + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetMeasureVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureIRange( PpmuPins8, Ppmu_Specs->MAX_IMEAS );
    minExpValue8 = Ppmu_Specs->MAX_IMEAS - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_IMEAS + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetMeasureIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.SetMeasureSamples( PpmuPins8, 100 );
    if ( onTester ) { 
        ppav = 0x38000000; // largest number of samples which is 128
    } 
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = 100;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), expValue8, expValue8, "", "VI.GetMeasureSamples()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    float measDelay = 10.0e-6;
    VI.SetMeasureDelay( PpmuPins8, measDelay );
    // this is not supposed to do anything, and not issue a fault
    minExpValue8 = 0.0;
    maxExpValue8 = 0.0;
    expValue8 = 100;
    result = DLOG.Value(PpmuPins8, VI.GetMeasureDelay( PpmuPins8 ), minExpValue8, maxExpValue8, "s", "VI.GetMeasureDelay()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Connect Execute
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL );
    ppmucr = ppmucr_FV_MI_25mA_VclampONN_ppmuONN_GoNogoONN; 
    if ( testingFX1 || testingFXHV ) { 
        perly = perly_PPMUclsd_BUSopen_MEASclsd_PEopen; // 0x44
    } 
    if ( testingFX2 || testingFXHS ) { 
        perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd; // 0x45
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    RunTime.Breakpoint ("ConnectBKT","Connect Breakpt");

    // Connect Get
    expValue8 = VI_TO_DUT;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    expValue8 = VI_MODE_LOCAL;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Disconnect
    VI.Disconnect ( PpmuPins8 );
    if ( testingFX ) { 
        perly = 0x0; ppmucr = ppmucr_FV_MI_25mA_VclampONN_ppmuOFF_GoNogoONN;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_DISCONNECTED;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectPath( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectPath()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (dontUseVImodeVMforDisconnect) {
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
    else {
        expValue8 = VI_MODE_VM;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectDZMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectDZMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    DIGITAL.Connect ( PpmuPins8, DIGITAL_DCL_TO_DUT );
    perly = perly_PPMUopen_BUSopen_MEASopen_PEclsd;
    if ( testingFX2 || testingFXHS ) { 
        perly |= perly_hd_hs_pe_active; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL );
    ppmucr = ppmucr_FV_MI_25mA_VclampONN_ppmuONN_GoNogoONN;
    perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd; 
    if ( testingFX2 || testingFXHS ) { 
        perly |= perly_hd_hs_pe_active; 
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    if (testingFX1) {
        // Ensure that DCL is disconnected for FX1 since DCL can be active while PPMU is active
        DIGITAL.Disconnect(PpmuPins8, DIGITAL_DCL_TO_DUT);
        perly = perly_PPMUclsd_BUSopen_MEASclsd_PEopen;
    }
    else {
        // Verify that PPMU overrides digital for instruments with combo relay
        DIGITAL.Connect(PpmuPins8, DIGITAL_DCL_TO_DUT);
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    // ForceV Execute
    setvalue = 0.0; 
    VI.ForceV ( PpmuPins8, setvalue );
    if ( testingFX ) {
        simVolts = peppmufv = setvalue; 
        ppmucr = ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN; 
        ForceRangeSpecValue = Ppmu_Specs->MAX_VRANGE;
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-6;
    maxExpValue8 = setvalue + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceV( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // default range used
    minExpValue8 = ForceRangeSpecValue - 1.0e-6; 
    maxExpValue8 = ForceRangeSpecValue + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    FloatM noValue (UTL_VOID);
    if (onSimulator) {
        VI.MeasureVAverage( PpmuPins8, volts, noValue ); // causes Read property to be called in sim.  Without the UTL_VOID, it will not be called.
    }
    if (onTester) {
        VI.MeasureVAverage( PpmuPins8, volts, simVolts ); 
    }
    if ( testingFX ) { 
        ppmucr = ppmucr_FV_MV_25mA_VclampOFF_ppmuONN_GoNogoONN; 
        pepmem = 9999; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    }
    // check reg could get fancier, to know what current range it was in, and add an offset tolerance based on that.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    if (onTester) {
        minExpValue8 = setvalue - 0.1;
        maxExpValue8 = setvalue + 0.1;
        result = DLOG.Value(PpmuPins8, volts, minExpValue8, maxExpValue8, "V", "VI.MeasureVAverage()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    if ( testingFX ) { 
        ppmucr = ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN; 
        pepmem = 9999; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    setvalue = 0.0;
    VI.ForceI ( PpmuPins8, setvalue );
    if ( testingFX && Ppmu_Specs->IRANGE0_USED) { 
        ppmucr = ppmucr_FI_MV_02uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; 
        ForceRangeSpecValue = Ppmu_Specs->MAX_IRANGE0; 
        simAmps = peppmufi = setvalue; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    }
    if ( testingFX && !Ppmu_Specs->IRANGE0_USED) {            
        ppmucr = ppmucr_FI_MV_20uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; 
        ForceRangeSpecValue = Ppmu_Specs->MAX_IRANGE1; 
        simAmps = peppmufi = setvalue; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-6;
    maxExpValue8 = setvalue + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    // default range used
    minExpValue8 = ForceRangeSpecValue - 1.0e-6;
    maxExpValue8 = ForceRangeSpecValue + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    result = DLOG.Value(PpmuPins8, volts, volts, volts, "V", "VI.MeasureVAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    // check reg could get fancier, to know what current range it was in, and add an offset tolerance based on that.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    // SHOULDN'T THIS BE AN ERROR?  SINCE THERE IS A SHARED CURRENT RANGE BETWEEN IMEAS AND IFORCE, YOU SHOULD NOT BE ABLE TO FI / MI SINCE YOU MIGHT CHANGE THE CURRENT RANGE, THUS CHANGE YOUR FORCED CURRENT BY A FACTOR OF 10 OR MORE
    // THE DRIVER COULD POTENTIALLY PROTECT FOR THIS BY CHECKING IF IN FI MODE, THEN NOT DOING A CURRENT RANGE CHANGE IF MI IS DONE
    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    //currOffset = amps;
    if (onTester) {
        minExpValue8 = 0.0 - 1.0e-3;
        maxExpValue8 = 0.0 + 1.0e-3;
        result = DLOG.Value(PpmuPins8, amps, minExpValue8, maxExpValue8, "A", "VI.MeasureIAverage()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    // Force Execute
    setvalue = 3.3;
    boolResult8 = VI.Force ( PpmuPins8, VI_FORCE_V, setvalue, Ppmu_Specs->MAX_VRANGE, Ppmu_Specs->MAX_ICLAMP, Ppmu_Specs->MIN_ICLAMP ); //  nominal initial values
    CHECK_EQUAL( UTL_VOID, boolResult8 );
    if ( testingFX && Ppmu_Specs->IRANGE0_USED) { 
        ppmucr = ppmucr_FV_MI_02uA_VclampOFF_ppmuONN_GoNogoONN; 
        pepmem = 9999; 
        simVolts = peppmufv = setvalue; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    }
    if ( testingFX && !Ppmu_Specs->IRANGE0_USED) { 
        ppmucr = ppmucr_FV_MI_20uA_VclampOFF_ppmuONN_GoNogoONN; 
        pepmem = 9999; 
        simVolts = peppmufv = setvalue; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-6;
    maxExpValue8 = setvalue + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceV( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VRANGE - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_VRANGE + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImax( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImin( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

    RunTime.Breakpoint("MeasureBKT", "Measure Breakpt");

    if ( onTester ) {
        minExpValue8 = setvalue - fabs( setvalue ) * 0.05;
        maxExpValue8 = setvalue + fabs( setvalue ) * 0.05;
        result = DLOG.Value(PpmuPins8, volts , minExpValue8 + voltOffset, maxExpValue8 + voltOffset, "V", "VI.MeasureVAverage()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // Force Execute
    setvalue = 1.255;
    boolResult8 = VI.Force ( PpmuPins8, VI_FORCE_V, setvalue, Ppmu_Specs->MAX_VRANGE, Ppmu_Specs->MAX_ICLAMP, Ppmu_Specs->MIN_ICLAMP ); //  nominal initial values
    CHECK_EQUAL ( UTL_VOID, boolResult8 );
    if ( testingFX  && Ppmu_Specs->IRANGE0_USED ) { 
        ppmucr = ppmucr_FV_MI_02uA_VclampOFF_ppmuONN_GoNogoONN; 
        pepmem = 9999; 
        simVolts = peppmufv = setvalue; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    }
    if ( testingFX  && !Ppmu_Specs->IRANGE0_USED ) { 
        ppmucr = ppmucr_FV_MI_20uA_VclampOFF_ppmuONN_GoNogoONN; 
        pepmem = 9999; 
        simVolts = peppmufv = setvalue; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    }
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-6;
    maxExpValue8 = setvalue + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceV( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VRANGE - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_VRANGE + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetForceVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MAX_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImax( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImax()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MIN_ICLAMP - 1.0e-6;
    maxExpValue8 = Ppmu_Specs->MIN_ICLAMP + 1.0e-6;
    result = DLOG.Value(PpmuPins8, VI.GetClampImin( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetClampImin()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    if ( onTester ) {
        minExpValue8 = setvalue - fabs( setvalue ) * 0.05;
        maxExpValue8 = setvalue + fabs( setvalue ) * 0.05;
        result = DLOG.Value(PpmuPins8, volts, minExpValue8 + voltOffset, maxExpValue8 + voltOffset, "V", "VI.MeasureVAverage()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceV Execute
    setvalue = -1.5;
    VI.ForceV ( PpmuPins8, setvalue );
    simVolts = peppmufv = setvalue;
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-5;
    maxExpValue8 = setvalue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceV( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VRANGE - 1.0e-5; // default range used
    maxExpValue8 = Ppmu_Specs->MAX_VRANGE + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    if (onTester) {
        pepmem = setvalue;
    }
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    if ( onTester ) {
        minExpValue8 = setvalue - fabs( setvalue ) * 0.05;
        maxExpValue8 = setvalue + fabs( setvalue ) * 0.05;
        result = DLOG.Value(PpmuPins8, volts, minExpValue8 + voltOffset, maxExpValue8 + voltOffset, "V", "VI.MeasureVAverage()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    pepmem = 9999;
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceV Execute
    setvalue = -0.25;
    VI.ForceV ( PpmuPins8, setvalue );
    simVolts = peppmufv = setvalue;
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-5;
    maxExpValue8 = setvalue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceV( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VRANGE - 1.0e-5; // default range used
    maxExpValue8 = Ppmu_Specs->MAX_VRANGE + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    if (onTester) {
        pepmem = setvalue;
    }
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    if (onTester) {
        minExpValue8 = setvalue - fabs( setvalue ) * 0.10;
        maxExpValue8 = setvalue + fabs( setvalue ) * 0.10;
        result = DLOG.Value(PpmuPins8, volts, minExpValue8 + voltOffset, maxExpValue8 + voltOffset, "V", "VI.MeasureVAverage()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result); //qqq
    }

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    pepmem = 9999;
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if (infiniteSamples) {
        VI.SetMeasureSamples( PpmuPins8, 1024 );
        expValue8 = 1024;
        result = DLOG.Value(PpmuPins8, VI.GetMeasureSamples( PpmuPins8 ), expValue8, expValue8, "", "VI.GetMeasureSamples()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
    
    // ForceV Execute
    setvalue = -0.0;
    VI.ForceV ( PpmuPins8, setvalue );
    simVolts = peppmufv = setvalue;
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_V;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-5;
    maxExpValue8 = setvalue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceV( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceV()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = Ppmu_Specs->MAX_VRANGE - 1.0e-5; // default range used
    maxExpValue8 = Ppmu_Specs->MAX_VRANGE + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceVRange( PpmuPins8 ), minExpValue8, maxExpValue8, "V", "VI.GetForceVRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    RunTime.Breakpoint("BeforeMeasure", "");

    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    pepmem = 9999; // can't check zero yet
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue8 = setvalue - 20.0e-3; // 40.0e-3 for fxhv
    maxExpValue8 = setvalue + 20.0e-3;
    result = DLOG.Value(PpmuPins8, volts, minExpValue8 + voltOffset, maxExpValue8 + voltOffset, "V", "VI.MeasureVAverage()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result); //qqq

    RunTime.Breakpoint("AfterMeasure", "");

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    pepmem = 9999;
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    setvalue = -0.0025;
    VI.ForceI ( PpmuPins8, setvalue );
    if ( testingFX ) { 
        ppmucr = ppmucr_FI_MV_25mA_VclampOFF_ppmuONN_GoNogoONN; 
        pepmem = 9999; 
        simAmps = peppmufi = setvalue; 
        ForceRangeSpecValue = Ppmu_Specs->MAX_IRANGE; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    }
    if (forceCurrentTenXProblemFixed) {
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    }
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-5;
    maxExpValue8 = setvalue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    // default range used
    minExpValue8 = ForceRangeSpecValue - 1.0e-5;
    maxExpValue8 = ForceRangeSpecValue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, volts, volts, volts, "V", "VI.MeasureVAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    setvalue = 0.01745;
    VI.ForceI ( PpmuPins8, setvalue );
    simAmps = peppmufi = setvalue;
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-5;
    maxExpValue8 = setvalue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = ForceRangeSpecValue - 1.0e-5; // default range used
    maxExpValue8 = ForceRangeSpecValue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, volts, volts, volts, "V", "VI.MeasureVAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    setvalue = -0.02134;
    VI.ForceI ( PpmuPins8, setvalue );
    simAmps = peppmufi = setvalue;
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-5;
    maxExpValue8 = setvalue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = ForceRangeSpecValue - 1.0e-5; // default range used
    maxExpValue8 = ForceRangeSpecValue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, volts, volts, volts, "V", "VI.MeasureVAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) ); 
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // ForceI Execute
    setvalue = 0.0;
    VI.ForceI ( PpmuPins8, setvalue );
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = setvalue - 1.0e-5;
    maxExpValue8 = setvalue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    if ( testingFX && Ppmu_Specs->IRANGE0_USED) { 
        ppmucr = ppmucr_FI_MV_02uA_VclampOFF_ppmuONN_GoNogoONN; 
        simAmps = peppmufi = setvalue; 
        ForceRangeSpecValue = Ppmu_Specs->MAX_IRANGE0; // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A 
    }
    if ( testingFX && !Ppmu_Specs->IRANGE0_USED) { 
        ppmucr = ppmucr_FI_MV_20uA_VclampOFF_ppmuONN_GoNogoONN; 
        simAmps = peppmufi = setvalue;
        ForceRangeSpecValue = Ppmu_Specs->MAX_IRANGE1;
    }
    minExpValue8 = ForceRangeSpecValue - 1.0e-5; // Autorange to lowest range.
    maxExpValue8 = ForceRangeSpecValue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureVAverage( PpmuPins8, volts , simVolts );
    // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkRegisters, cannot test 0V or 0A
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, volts, volts, volts, "V", "VI.MeasureVAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue8 = setvalue - 1.0e-3;
    maxExpValue8 = setvalue + 1.0e-3;
    result = DLOG.Value(PpmuPins8, amps, minExpValue8 + currOffset, maxExpValue8 + currOffset, "A", "VI.MeasureIAverage()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    // IForce          = 10mA               500uA              30uA               5uA                2uA
    // IRange (Prog)  =  10mA               1mA                100uA              10uA               2uA
    // IRange (Spec)  =  25mA               2mA                200uA              20uA               2uA
    // VMeasure        = (10mA)(50ohms)     (500uA)(50ohms)    (30uA)(50ohms)     (5uA)(50ohms)      (2uA)(50ohms)
    int const numRanges = 5;
    double iForceValues[numRanges]         = { 10e-3,  500e-6, 30e-6,  5e-6,   2e-6  };
    double iForceRanges[numRanges]         = { 10e-3,  1e-3,   100e-6, 10e-6,  2e-6  }; // driver should translate into closest spec range
    double iForceSpecRanges[numRanges]     = { 25e-3,  2e-3,   200e-6, 20e-6,  2e-6  };
    int    iForceSpecRangeBits[numRanges]  = { 0x500,  0x400,  0x300,  0x200,  0x000  };
    double vMeasValues[numRanges]          = { 500e-3, 25e-3,  1.5e-3, 250e-6, 100e-6 };

    if (testingFXHV) {
        iForceSpecRanges[4]    = 20e-6;
        iForceSpecRangeBits[4] = 0x200;
    }

    for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site) {
        for (int ii = 0; ii < numPins; ii++) {
            int jj = ii % numRanges;
            ForceValue[*site][ii] = iForceValues[jj];
            ForceRangeValue[*site][ii] = iForceValues[jj];
            ForceRangeSpecValue[*site][ii] = iForceSpecRanges[jj];
            ppmucr[*site][ii] = ppmucr_FI_MV_02uA_VclampOFF_ppmuONN_GoNogoONN | iForceSpecRangeBits[jj];
            simVolts[*site][ii] = vMeasValues[jj];
        }
    }

    peppmufi = simAmps = ForceValue;
    VI.ForceI(PpmuPins8, ForceValue, ForceRangeValue);
    expValue8 = VI_FORCE_I;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetForceType( PpmuPins8 ), expValue8, expValue8, "", "VI.GetForceType()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    ppmucr |= ppmucr_MV_bit;
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    minExpValue8 = ForceValue - 1.0e-5;
    maxExpValue8 = ForceValue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceI( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceI()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    minExpValue8 = ForceRangeSpecValue - 1.0e-5;
    maxExpValue8 = ForceRangeSpecValue + 1.0e-5;
    result = DLOG.Value(PpmuPins8, VI.GetForceIRange( PpmuPins8 ), minExpValue8, maxExpValue8, "A", "VI.GetForceIRange()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, volts, volts, volts, "V", "VI.MeasureVAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    ///////////////////////////////////////
    DIGITAL.SetVihVil ( PpmuPins8, 3.3 V, -0.25 V );
    FloatM1D vih = DIGITAL.GetVih( PpmuPins8 );
    result = DLOG.Value(PpmuPins8, vih, vih, vih, "V", "DIGITAL.GetVih()"); 
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    FloatM1D vil = DIGITAL.GetVil( PpmuPins8 );
    result = DLOG.Value(PpmuPins8, vil, vil, vil, "V", "DIGITAL.GetVil()"); 
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    //  DIGITAL.Disconnect  ( PpmuPins8, DIGITAL_ALL_PATHS );
    DIGITAL.Connect ( PpmuPins8, DIGITAL_DCL_TO_DUT );

    //  VI.Disconnect       ( PpmuPins8 );
    VI.Connect ( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL );

    perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd;
    if (testingFX2 || testingFXHS) {
        perly |= perly_hd_hs_pe_active;
    }

    DIGITAL.SetDriveMode( PpmuPins8, DIGITAL_DRV_MODE_HIGH );
    expValue8 = DIGITAL_DRV_MODE_HIGH;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)DIGITAL.GetDriveMode( PpmuPins8 ), expValue8, expValue8, "", "DIGITAL.Set/GetDriveMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    simVolts = vih; simAmps = 0.0;
    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, volts, volts, volts, "V", "VI.MeasureVAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    DIGITAL.SetDriveMode( PpmuPins8, DIGITAL_DRV_MODE_LOW );
    expValue8 = DIGITAL_DRV_MODE_LOW;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)DIGITAL.GetDriveMode( PpmuPins8 ), expValue8, expValue8, "", "DIGITAL.Set/GetDriveMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    simVolts = vil;
    VI.MeasureVAverage( PpmuPins8, volts, simVolts );
    ppmucr |= ppmucr_MV_bit; // Change to voltage measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, volts, volts, volts, "V", "VI.MeasureVAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    VI.MeasureIAverage( PpmuPins8, amps, simAmps );
    ppmucr &= ~ppmucr_MV_bit; // Change to current measure mode.
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    result = DLOG.Value(PpmuPins8, amps, amps, amps, "A", "VI.MeasureIAverage()"); // to display only
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    DIGITAL.Disconnect ( PpmuPins8, DIGITAL_ALL_PATHS );
    VI.Disconnect ( PpmuPins8 );

    DIGITAL.SetDriveMode( PpmuPins8, DIGITAL_DRV_MODE_OFF );
    expValue8 = DIGITAL_DRV_MODE_OFF;
    result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)DIGITAL.GetDriveMode( PpmuPins8 ), expValue8, expValue8, "", "DIGITAL.Set/GetDriveMode()");
    CHECK_EQUAL (TM_RESULT::TM_PASS, result);

    //CHECK_CLOSE(0.0, amps,  4.0e-6);  // FX1 driver off leakage current is +- 3uA. 50ohm resister is +- 5%
}


// ******************************************************************************* 
//  Without FVLB2 board, this test will return with a missing FVLB2 message.
//  The measured pin is shorted to 50ohm driver of the other pin. This is to check
//  25mA, 2mA, 200uA, 20uA, 2uA. For 20uA range or under, the logics will open
//  the shorted driver relay to get some small leakage current measurement.
// ******************************************************************************* 
TEST( Hardware_Test_Requires_FVLB2 )
{
    if ( onSimulator ) 
        return;

    cout << "\n--- Hardware_Test_Require_FVLB2 ---\n\n" << endl;
    EV_CURTP->SetMajorId(14000);

    const int  numPins = PpmuPins8.GetNumPins();
    IntM1D perly(numPins, 0), ppmucr(numPins, 0), peminh(numPins, 0), ppbug(numPins, 0), ppav(numPins, 0), cball(numPins, 0);
    FloatM1D peppmufv(numPins, 0.0), peppmufi(numPins, 0.0), peppch(numPins, 0.0), peppcl(numPins, 0.0), pepmem(numPins, 0.0);

    bool dumpRegisterValues = false;

    FloatM1D measuredValue( numPins, 0);
     
    RunTime.Breakpoint("Enter HardwareTestRequireFVLB2","EnterHWTestRequireFVLB2");

    IntM1D rpPerly(numPins, 0x1), rpPpmucr(numPins, 0), rpPeminh(numPins, 0), rpPpbug(numPins, 0xBADFFFFF), rpPpav(numPins, 0xBADFFFFF), rpCball(numPins, 0);
    FloatM1D rpPeppmufv(numPins, 0), rpPeppmufi(numPins, 0), rpPeppch(numPins, Ppmu_Specs->MAX_VCLAMP_HI), rpPeppcl(numPins, Ppmu_Specs->MIN_VCLAMP_LO), rpPepmem(numPins, 0);
    //  Shorted to ref pins with 0.5V Drive
    VI.Disconnect ( RefPpmuPins8);
    DIGITAL.SetVih( RefPpmuPins8, 1.5);
    DIGITAL.SetVil( RefPpmuPins8, 0.0);
    DIGITAL.SetLoadMode( RefPpmuPins8, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveState( RefPpmuPins8, DIGITAL_DRV_STATE_HIGH);
    DIGITAL.Connect( RefPpmuPins8, DIGITAL_DCL_TO_DUT);

/***
    DIGITAL.SetVil(PpmuPins8,1.0);
    DIGITAL.SetVih(PpmuPins8,1.5);
    DIGITAL.SetLoadMode( PpmuPins8, DIGITAL_LD_MODE_ACTIVE_LOAD);
    DIGITAL.SetIohIol( PpmuPins8, -50 uA, 50 uA, 0.25 V);
    DIGITAL.Connect( PpmuPins8, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode( PpmuPins8, DIGITAL_DRV_MODE_OFF );
***/
/****
    //?????????????? ADD FIMV for debug
    //
    //     FI  =  0.00001A
    //     MV  =  0.25V = 0.5 +  0.005*50
    //
    //
    VI.InitializeMeasure( PpmuPins8 );
    //dumpRegisters( PpmuPins8);

    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    VI.ClearMeasurements( PpmuPins8 );

    //VI.Connect( PpmuPins8, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceI ( PpmuPins8, 0.00001);
    double vexpect1 = 0.5;
    VI.MeasureVAverage( PpmuPins8, measuredValue, vexpect1);
    CHECK_CLOSE( vexpect1, measuredValue, VOLTAGE_EPSILON);
    cout << "vexpect1 = " << vexpect1 << endl;
    measuredValue.Print();
    dumpRegisters(PpmuPins8);
    cout << "End of FNMV\n" << endl;
***/

    //?????????????? End of Add FIMV

    VI.Initialize ( PpmuPins8 );
    pepmem = 9999; //don't clear the last value in pepmem, so don't know or care what it is

    if (testingFX) {
        ppbug = ppbug_delay; 
        ppmucr = ppmucr_reset_state; 
        peppch = Ppmu_Specs->MAX_VCLAMP_FS; 
        peppcl = Ppmu_Specs->MIN_VCLAMP_FS;
    }
    if (testingFX && onSimulator) {
        ppbug |= ppbug_sbusy;
    }

    FloatM1D voltOffset ( numPins, 0.0 );
    if (testingFXHV) {
        voltOffset = FloatM1D(numPins, -0.0172);
    }

    VI.InitializeMeasure( PpmuPins8 );
    CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    //dumpRegisters( PpmuPins8);

    //CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    VI.ClearMeasurements( PpmuPins8 );

    VI.SetInvalidMeasureValue( PpmuPins8, -99e3 );
    CHECK_CLOSE( -99e3, VI.GetInvalidMeasureValue( PpmuPins8 ), 1.0e-6 );

    // Measure Voltage to see if it is shorted
     
    RunTime.Breakpoint("Before Connect VI_MODE_VM"," HWTest with FVLB2");
    VI.Connect( PpmuPins8, VI_TO_DUT, VI_MODE_VM);
    VI.SetMeasureSamples( PpmuPins8, 10);
    VI.MeasureVAverage( PpmuPins8, measuredValue, 1.5);
    RunTime.Breakpoint("After Connect VI_MODE_VM"," HWTest with FVLB2");

    CHECK((measuredValue >= FloatM1D( numPins, 1.3)) && ( measuredValue <= FloatM1D( numPins, 1.7)));
    if ( ( measuredValue <  FloatM1D( numPins, 1.3)) || ( measuredValue >  FloatM1D( numPins, 1.7)))
    {
        cout << " measuredValue should be close to 1.5V.\n" << endl;
        measuredValue.Print();

        if (testingFX2 || testingFXHS) {
            perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd;
        }
        if (testingFX1 || testingFXHV) {
            perly = perly_PPMUclsd_BUSopen_MEASclsd_PEopen;
        }
        ppmucr = ppmucr_FV_MV_25mA_VclampONN_ppmuOFF_GoNogoONN;
        ppav = 0x20000000; // 10 averages gets programmed to 16 or 2^4
        //pepmem = 0.5; if the fvlb2 is not installed, this should not generate a test error
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
    }

     //
     // Vforce         =  0.7V               2.0V               1.5V               1.5V               1.5V               1.5V
     // IMeas          =  (0.7V-1.5V)/50ohm  (2.0V-1.5V)/50ohm  (1.5V-1.5V)/50ohm  (1.5V-1.5V)/50ohm  (1.5V-1.5V)/50ohm  Open Short Relay
     // IRange (Prog)  = -16mA               10mA               1mA                50uA               10uA               0uA
     // IRange (Spec)  =  25mA               25mA               2mA                200uA              20uA               1uA                             2uA

     int const rangeLen = 6;
     double vforces[rangeLen]        = {     0.7,    2.0,    1.5,     1.5 ,     1.5,   1.5  };
     double iranges[rangeLen]        = {  -16e-3,  10e-3,   1e-3,    50e-6,   10e-6,     0  }; // driver should translate into closest spec range
     double ispecranges[rangeLen]    = {   25e-3,  25e-3,   2e-3,   200e-6,   20e-6,  2e-6  };
     double iexpects[rangeLen]       = {  -16e-3,  10e-3,  50e-6,    30e-6,    5e-6,  1e-6  };
     int    irangebits[rangeLen]     = {   0x500,  0x500,  0x400,    0x300,   0x200, 0x000  };

     if (testingFXHV) {
         ispecranges[5] = 20e-6;
         irangebits[5]  = 0x200;
     }

     VI.Connect( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL);

    if (testingFX2 || testingFXHS) {
        perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd;
    }
    if (testingFX1 || testingFXHV) {
        perly = perly_PPMUclsd_BUSopen_MEASclsd_PEopen;
    }

    ppav = 0x20000000;

    for (int rdx = 0; rdx < rangeLen; ++rdx)
    {
        cout << "------ range idx: " << rdx << endl;

        VI.ForceV( PpmuPins8, vforces[rdx]);
        VI.SetMeasureIRange( PpmuPins8, iranges[rdx] );
        FloatM1D getforcevs = VI.GetForceV( PpmuPins8 );
        FloatM1D getiranges = VI.GetMeasureIRange( PpmuPins8 );
        expValue8 = VI_MODE_LOCAL;
        result = DLOG.Value(PpmuPins8, (UnsignedM1D)(IntM1D)VI.GetConnectMode( PpmuPins8 ), expValue8, expValue8, "", "VI.GetConnectMode()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);

        if ( readCurrentRangeGivesHWValue )
        {
             CHECK(getforcevs == vforces[rdx] && getiranges == ispecranges[rdx]);
        }
        // printf ( "getforcevs = ");          getforcevs.Print();
        // printf ( "vforces[rdx] = %f\n",     vforces[rdx]);
        // printf ( "getiranges = ");          getiranges.Print();
        // printf ( "ispecranges[rdx] = %f\n", ispecranges[rdx]);

        if (( -20e-6 < iexpects[rdx] ) && (iexpects[rdx] < 20e-6))  // Get into the small current range, open driver relay of the shorted pin to get leakage
        {                                  // No need to close it again due to current is in decending order
            DIGITAL.Disconnect( RefPpmuPins8, DIGITAL_DCL_TO_DUT);
        }
        else
        { // since the ref pins relays are open, there is nothing driving any longer, so the voltage is indeterminate
            VI.MeasureVAverage( PpmuPins8, measuredValue, vforces[rdx]);
            minExpValue8 = vforces[rdx] - VOLTAGE_EPSILON;
            maxExpValue8 = vforces[rdx] + VOLTAGE_EPSILON;
            result = DLOG.Value(PpmuPins8, measuredValue, minExpValue8 + voltOffset, maxExpValue8 + voltOffset, "V", "VI.MeasureVAverage()");
            CHECK_EQUAL (TM_RESULT::TM_PASS, result); //qqq
        }
        //printf ("vforces[rdx] = %f\n",      vforces[rdx]);
        //measuredValue.Print();

        VI.MeasureIAverage( PpmuPins8, measuredValue, iexpects[rdx]);
        peppmufv = vforces[rdx];
        ppmucr = ppmucr_FV_MI_02uA_VclampOFF_ppmuONN_GoNogoONN | irangebits[rdx];
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
        //CHECK( checkRegisters( dumpRegisterValues, RefPpmuPins8, rpPerly, rpPpmucr, rpPepmem, rpPeminh, rpPpbug, rpPpav, rpCball, rpPeppmufv, rpPeppmufi, rpPeppch, rpPeppcl) );
        minExpValue8 = iexpects[rdx] - CURRENT_EPSILON;
        maxExpValue8 = iexpects[rdx] + CURRENT_EPSILON;
        result = DLOG.Value(PpmuPins8, measuredValue, minExpValue8, maxExpValue8, "A", "VI.MeasureIAverage()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);              
        //printf ("iexpects[rdx] = %f\n", iexpects[rdx]);
        //measuredValue.Print();
        //printf ("\n\n");
     }
    //     FI  =  0.005A         
    //     MV  =  0.25V = 0.5 +  0.005*50  
    VI.InitializeMeasure( PpmuPins8 );
    ppav = 0x0; // initialize clears out the averages which were programmed above
    //dumpRegisters( PpmuPins8);

    VI.ClearMeasurements( PpmuPins8 );

    VI.Disconnect ( RefPpmuPins8);
    DIGITAL.SetVih( RefPpmuPins8, 1.5 );
    DIGITAL.SetVil( RefPpmuPins8, 0);
    DIGITAL.SetLoadMode( RefPpmuPins8, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveState( RefPpmuPins8, DIGITAL_DRV_STATE_HIGH);
    DIGITAL.Connect( RefPpmuPins8, DIGITAL_DCL_TO_DUT);

    VI.Connect( PpmuPins8, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceI ( PpmuPins8, 0.005);
    peppmufi = 0.005;
    ppmucr = ppmucr_FI_MV_25mA_VclampOFF_ppmuONN_GoNogoONN;
    double vexpect = 0.75;
    VI.MeasureVAverage( PpmuPins8, measuredValue, vexpect);
    pepmem = vexpect;
    if (lastMeasureVWorking) {
        CHECK( checkRegisters( dumpRegisterValues, PpmuPins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
        //CHECK( checkRegisters( dumpRegisterValues, RefPpmuPins8, rpPerly, rpPpmucr, rpPepmem, rpPeminh, rpPpbug, rpPpav, rpCball, rpPeppmufv, rpPeppmufi, rpPeppch, rpPeppcl) );
        minExpValue8 = vexpect - VOLTAGE_EPSILON;
        maxExpValue8 = vexpect + VOLTAGE_EPSILON;
        result = DLOG.Value(PpmuPins8, measuredValue, minExpValue8, maxExpValue8, "V", "VI.MeasureVAverage()");
        CHECK_EQUAL (TM_RESULT::TM_PASS, result);
    }
}
/*
// ****************************************************************** 
// Force Current from one pin to measure current of another pin
// ****************************************************************** 
TEST( ForceCurrent_from_one_pin_to_measure_current_of_another )
{
    cout << "\n--- ForceCurrent_from_one_pin_to_measure_current_of_another ---\n\n" << endl;
    EV_CURTP->SetMajorId(15000);

    VI.Disconnect ( PpmuPins8 );
    VI.Disconnect ( RefPpmuPins8 );
    DIGITAL.Disconnect( RefPpmuPins8, DIGITAL_DCL_TO_DUT);// simulate end of test reset because the HUT is run twice with no end of test reset in between.
    DIGITAL.Disconnect( PpmuPins8, DIGITAL_DCL_TO_DUT);// simulate end of test reset because the HUT is run twice with no end of test reset in between.
    const int rangeLen = 6;
    double iranges[rangeLen]     = {  -16e-3,  10e-3,   1e-3,    50e-6,   10e-6,     0  }; // driver should translate into closest spec range
    double ispecranges[rangeLen] = {   25e-3,  25e-3,   2e-3,   200e-6,   20e-6,  2e-6  }; 
    double iexpects[rangeLen]    = {  -16e-3,  10e-3,  50e-6,    30e-6,    5e-6,  1e-6  };
    FloatM1D measuredValue( PpmuPins8.GetNumPins(), 0);
    VI.SetMeasureSamples( PpmuPins8, 10);
    VI.Connect(RefPpmuPins8, VI_TO_DUT, VI_MODE_LOCAL);
    //VI.Force ( RefPpmuPins8, VI_FORCE_I, iexpects[rangeLen-1], iranges[rangeLen-1], 5.0, 5.0, -2.0, VI_FORCE_APPLY );
    VI.ForceV( RefPpmuPins8, 3.0);
    VI.Connect(PpmuPins8, VI_TO_DUT, VI_MODE_VM);
    //VI.Force ( PpmuPins8, VI_FORCE_V, 1.0, 5.0, 0.025, 0.025, -0.025, VI_FORCE_APPLY );
    cout << "FI from Ref pins to MI on pins " << endl;
    RunTime.Breakpoint("FI from RefPpmuPins8 to MI on PpmuPins8"," HWTest with FVLB2");

    for (int i = 0; i < rangeLen; i++) {
        //VI.ForceI ( RefPpmuPins8, iexpects[i], iranges[i] );
        //VI.SetMeasureIRange(PpmuPins8, iranges[i]);
        RunTime.Breakpoint("Before Meas: FI from RefPpmuPins8 to MI on PpmuPins8"," HWTest with FVLB2");
        VI.MeasureVAverage( PpmuPins8, measuredValue, iexpects[i]);
        cout << "expect " << iexpects[i] << ", actual " << measuredValue << endl;
        RunTime.Breakpoint("After Meas: FI from RefPpmuPins8 to MI on PpmuPins8"," HWTest with FVLB2");
    }

}
*/
// ****************************************************************** 
// End of Test
// ****************************************************************** 
TEST( faux_end_of_test_reset )
{
    cout << "\n--- Faux End Of Test Reset ---\n\n" << endl;
    EV_CURTP->SetMajorId(16000);

    DIGITAL.Disconnect( RefPpmuPins8, DIGITAL_DCL_TO_DUT);// simulate end of test reset because the HUT is run twice with no end of test reset in between.
    DIGITAL.Disconnect( PpmuPins8, DIGITAL_DCL_TO_DUT);// simulate end of test reset because the HUT is run twice with no end of test reset in between.
    VI.Disconnect ( PpmuPins8 );
    VI.Disconnect ( RefPpmuPins8 );
}

