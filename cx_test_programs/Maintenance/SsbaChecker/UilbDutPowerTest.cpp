// Depending on loadboard type, checks that all DUT power pins are present and that DUT power supplies
// are within some acceptable limits. On the LB_DX_DC_UILB loadboard (974-0076), it first detects if an 
// optional dut power cable is present, and then performs the test.  If the cable is not present the 
// test is skipped.
// Loadboards included in this test are only those with power monitors:
// LB_ASLX_UILB,
// LB_EX_UILB, LB_EX_UILBII, LB_DX_DC_UILB, LB_CX_UILB, LB_CENTAUR_CAGE0, LB_CENTAUR_CAGE1
// as well as non-chicklet style loadboards which use their CPLD to monitor their DUT power supplies: 
// LB_CX_ILB and LB_AMX_DC_ILB

#include "StdAfx.h"
#include "MSVSDefs.h"
#include "TestExecApi.h"
#include "Chicklet.h"
#include "LbSupport.h"
#include "UilbDutSiteChecker.h"

static int g_sbaSlot = 1;       // The SSBA in slot 1 controls the power.
static int g_pmu_slot = 2;
//atic int g_pmu_chan1 = 1;     // 1-based for OVI, 0-based for DVI
static int g_pmu_chan2 = 2;

// Array index used when populating the DutPowerMntr struct
// with values from LB_EX_UILB, LB_EX_UILBII, LB_CENTAUR_CAGE0, and
// LB_CENTAUR_CAGE1 
//----------Index----------//----Signal name on Schematic-----//
//***************************************************************
#define EX_ACp5V    0  // DPACC+5V
#define EX_ACn5V    1  // DPACC-5V
#define EX_ACp15V   2  // DPACC+15V
#define EX_ACn15V   3  // DPACC-15V
#define EX_DUT48LO  4  // DUTPWR48VLO
#define EX_REFp10V  5  // REF+10V
#define EX_REFn10V  6  // REF-10V
#define EX_GND      7  // GND
#define EX_DUTp5VA  8  // DUTPWR+5VA
#define EX_DUTp5VB  9  // DUTPWR+5VB
#define EX_DUTn5VA  10 // DUTPWR-5VA
#define EX_DUTn5VB  11 // DUTPWR-5VB
#define EX_DUTp15VA 12 // DUTPWR+15VA
#define EX_DUTp15VB 13 // DUTPWR+15VB
#define EX_DUTn15VA 14 // DUTPWR-15VA
#define EX_DUT48HI  15 // DUTPWR48VHI

////////////////////////////////////////////////////////////
// Globals
////////////////////////////////////////////////////////////

// These variables save the ratios (computed like "gain")
// of the raw (non-summed) measurement v.s. the nominal.
// They are used in the computation of the summed measurements.
// For these supplies, the summed measurements are looking
// for individual broken wires, while the raw measurements
// are looking at the voltage value.

// ground offset must be measured first,
// because it is subtracted from all subsequent measurements.
double lb_ZERO = 0.0;
double p_P5    = 0.0;
double p_M5    = 0.0;
double p_P15   = 0.0;
double p_M15   = 0.0;

////////////////////////////////////////////////////////////
// Structures to describe the Power Monitors on LB_ASLX_UILB.
// The names match the signal names on the schematic,
// 912-1275-00F00 dated May 10 14:18:19

// Raw supplies are measured directly or by a simple divider;
// no op-amp, no summing junction.

typedef struct 
{
	int         testID;
	STEPREG     mux_select;
	const char *name;
	double      volts;
	double     *saveGain;
	double      pullup;
	double      pulldown;
	const char *wireDesc;
} RawSupply_t;

////////////////////////////////////////////////////////////
// Summed supplies are the result of "numWires" inputs,
// each contributing to a summing junction.
// The resulting value is the sum of the contributions
// from all inputs.
// The limits are tight so a single broken wire will detect a failure.
//
// The contribution (per input) is adjusted, to avoid false failures,
// using the saved multipliers from the raw measurements.
typedef struct {
	int         testID;
	STEPREG     mux_select;
	const char *name;
	double      volts;
	double     *useGain;
	int         numWires;
	const char *wireList;
} SummedSupply_t;

static bool testRawVoltage   (   RawSupply_t *raw,    double R_tolerance, bool enabled);
static bool testSummedVoltage(SummedSupply_t *summed, double R_tolerance);

////////////////////////////////////////////////////////////
// LB_ASLX_UILB
////////////////////////////////////////////////////////////

RawSupply_t AslxUilbRaw[] = {
//                                       save
//  ID   mux        name          volts  mult     pullup    pulldown    wireDesc
// ----  ----  ---------------    -----  -----  -----------  ------- ---------------
  {6300, 0x3f, "UILB_GROUND",       0.0, NULL,            0,      1, "U3-pin4"       },
  {3200, 0x20, "A_DUT_P24V",       24.0, NULL,  15000.0/3.0, 1000.0, "J2-H4,H5,H6"   },
  {3500, 0x23, "A_DUT_P16V",       16.0, NULL,  24300.0/3.0, 1000.0, "J2-F1,F2,F3"   },
  {3600, 0x24, "A_DUT_M16V",      -16.0, NULL,  24300.0/3.0, 1000.0, "J2-E1,E2,E3"   },
  {3700, 0x25, "A_DUT_M24V",      -24.0, NULL,  15000.0/3.0, 1000.0, "J2-B1,B2,B3"   },
  {4000, 0x28, "A_DUT_P12V",       12.0, NULL,  33200.0/3.0, 1000.0, "J2-A1,A2,A3"   },
  {4700, 0x2f, "FF_P3V6",           3.6, NULL,            0,      1, "U21 regulator" },
  {5100, 0x33, "X_DUT_M5V_M",      -5.0, &p_M5,           0,      1, "J1-C17"        },
  {5300, 0x35, "X_DUT_M15V_DIV",  -15.0, &p_M15,     3320.0, 3320.0, "J1-C35"        },
  {6000, 0x3c, "X_DUT_P15V_DIV",   15.0, &p_P15,     3320.0, 3320.0, "J1-C26"        },
  {6100, 0x3d, "X_DUT_P5V_M",       5.0, &p_P5,           0,      1, "J1-C17"        }
};       
RawSupply_t AslxUilbInterlock[] = {
  {3300, 0x21, "A_DUT_P50V",       50.0, NULL,  10000.0/2.0, 1000.0, "J2-G1,G2"      },
  {3900, 0x27, "A_DUT_M50V",      -50.0, NULL,  10000.0/2.0, 1000.0, "J2-D1,D2"      },
  {3400, 0x22, "A_DUT_P65V",       65.0, NULL,  18000.0/2.0, 1000.0, "J2-H1,H2"      },
  {3800, 0x26, "A_DUT_M65V",      -65.0, NULL,  18000.0/2.0, 1000.0, "J2-C1,C2"      }
};

SummedSupply_t AslxUilbSummed[] = {
//                                      use
//  ID   mux        name          volts mult   num       wireList
// ----  ----  ---------------    ----- ----   --- ------------------------------------------------------------------------------------
  {4810, 0x30, "X_DUT_P5V_ASUM",   5.0, &p_P5,  16, "J1-A7, B7, A8, B8, C8, D8, E8, A9, B9, C9, D9, E9, A42,B42,A43,B43"                  },
  {4910, 0x31, "X_DUT_P5V_BSUM",   5.0, &p_P5,  20, "J1-C43,D43,E43,A44,B44,C44,D44,E44,A77,B77,A78,B78,C78,D78,E78,A79,B79,C79,D79,E79"  },
  {5610, 0x38, "X_DUT_M5V_BSUM",  -5.0, &p_P5,  20, "J1-C52,D52,E52,A53,B53,C53,D53,E53,A86,B86,A87,B87,C87,D87,E87,A88,B88,C88,D88,E88"  },
  {6210, 0x3e, "X_DUT_M5V_ASUM",  -5.0, &p_P5,  16, "J1-A16,B16,A17,B17,C17,D17,E17,A18,B18,C18,D18,E18,A51,B51,A52,B52"                  },
  {5210, 0x34, "X_DUT_P15V_ASUM", 15.0, &p_P15, 16, "J1-A25,B25,A26,B26,C26,D26,E26,A27,B27,C27,D27,E27,A60,B60,A61,B61"                  },
  {5410, 0x36, "X_DUT_P15V_BSUM", 15.0, &p_P15, 20, "J1-C61,D61,E61,A62,B62,C62,D62,E62,A95,B95,A96,B96,C96,D96,E96,A97,B97,C97,D97,E97"  },
  {5810, 0x3a, "X_DUT_M15V_SUM", -15.0, &p_P15, 21, "J1-A34,B34,A35,B35,C35,D35,E35,A69,B69,A70,B70,C70,D70,E70,A104,B104,A105,B105,C105,D105,E105" },
  {5010, 0x32, "X_DUT_P48V_HSUM", 24.0, NULL,    5, "J1-F70,G70,H70,G71,H71"                                                              },
  {5710, 0x39, "X_DUT_P48V_LSUM",-24.0, NULL,    5, "J1-F35,G35,H35,G36,H36"                                                              }
};

// ASLX_UILB mux inputs 0x29..0x2e are "no connect",
// Input 0x27, "REF_M10V",                                    "No stuff"
// Input 0x2b, "REF_P10V",         10.0,                      "No stuff"

////////////////////////////////////////////////////////////
// LB_EX_UILB and LB_EX_UILBII
////////////////////////////////////////////////////////////

RawSupply_t ExUilbRaw[] = {
//                                       save
//  ID   mux        name          volts  mult     pullup    pulldown    wireDesc
// ----  ----  ---------------    -----  -----  -----------  ------- ---------------
  {80000,   7, "UILB_GROUND",       0.0, NULL,            0,      1, "U6-pin20"      }, // must be first
  {10000,   0, "X_DUT_P5V_M",       5.0, &p_P5,           0,      1, "J1-C8"         },
  {20000,   1, "X_DUT_M5V_M",      -5.0, &p_M5,           0,      1, "J1-A16"        },
  {30000,   2, "X_DUT_P15V_DIV",   15.0, &p_P15,     3320.0, 3320.0, "J1-A27"        },
  {40000,   3, "X_DUT_M15V_DIV",  -15.0, &p_M15,     3320.0, 3320.0, "J1-A35"        }

  // mux inputs 5 and 6 (+-10V) are not tested.
  // They were not used on the original EX_UILB,
  // and are not on the EX_UILBII schematic: 912-1164-00F00AA
//{   5, "X_REF_P10V",       10.0, NULL,            0,      1, "source unknown"}
//{   6, "X_REF_M10V",      -10.0, NULL,            0,      1, "source unknown"}
};

SummedSupply_t ExUilbSummed[] = {
//                                      use
//  ID   mux        name          volts mult   num       wireList
// ----  ----  ---------------    ----- ----   --- ------------------------------------------------------------------------------------
  { 90000,   8, "X_DUT_P5V_ASUM",   5.0, &p_P5,  16, "J1-A7, B7, A8, B8, C8, D8, E8, A9, B9, C9, D9, E9, A42,B42,A43,B43"                  },
  {100000,   9, "X_DUT_P5V_BSUM",   5.0, &p_P5,  20, "J1-C43,D43,E43,A44,B44,C44,D44,E44,A77,B77,A78,B78,C78,D78,E78,A79,B79,C79,D79,E79"  },
  {110000,  10, "X_DUT_M5V_ASUM",  -5.0, &p_P5,  16, "J1-A16,B16,A17,B17,C17,D17,E17,A18,B18,C18,D18,E18,A51,B51,A52,B52"                  },
  {120000,  11, "X_DUT_M5V_BSUM",  -5.0, &p_P5,  20, "J1-C52,D52,E52,A53,B53,C53,D53,E53,A86,B86,A87,B87,C87,D87,E87,A88,B88,C88,D88,E88"  },
  {130000,  12, "X_DUT_P15V_ASUM", 15.0, &p_P15, 16, "J1-A25,B25,A26,B26,C26,D26,E26,A27,B27,C27,D27,E27,A60,B60,A61,B61"                  },
  {140000,  13, "X_DUT_P15V_BSUM", 15.0, &p_P15, 20, "J1-C61,D61,E61,A62,B62,C62,D62,E62,A95,B95,A96,B96,C96,D96,E96,A97,B97,C97,D97,E97"  },
  {150000,  14, "X_DUT_M15V_SUM", -15.0, &p_P15, 21, "J1-A34,B34,A35,B35,C35,D35,E35,A69,B69,A70,B70,C70,D70,E70,A104,B104,A105,B105,C105,D105,E105" },
  {160000,  15, "X_DUT_P48V_HSUM", 24.0, NULL,    5, "J1-F70,G70,H70,G71,H71"                                                              },
  { 50000,   4, "X_DUT_P48V_LSUM",-24.0, NULL,    5, "J1-F35,G35,H35,G36,H36"                                                              }
};

SummedSupply_t UilbDiSummed[] = {
//                                      use
//  ID   mux        name          volts mult   num       wireList
// ----  ----  ---------------    ----- ----   --- ------------------------------------------------------------------------------------
  { 90000,   8, "X_DUT_P5V_SUM",    5.0, &p_P5,  16, "J1-A7, B7, A8, B8, C8, D8, E8, A9, B9, C9, D9, E9, A42,B42,A43,B43"                  },
  {100000,   9, "X_DUT_RLY_P5V_SUM",5.0, &p_P5,  20, "J1-C43,D43,E43,A44,B44,C44,D44,E44,A77,B77,A78,B78,C78,D78,E78,A79,B79,C79,D79,E79"  },
  {110000,  10, "X_DUT_M5V_ASUM",  -5.0, &p_P5,  16, "J1-A16,B16,A17,B17,C17,D17,E17,A18,B18,C18,D18,E18,A51,B51,A52,B52"                  },
  {120000,  11, "X_DUT_M5V_BSUM",  -5.0, &p_P5,  20, "J1-C52,D52,E52,A53,B53,C53,D53,E53,A86,B86,A87,B87,C87,D87,E87,A88,B88,C88,D88,E88"  },
  {130000,  12, "X_DUT_P15V_ASUM", 15.0, &p_P15, 16, "J1-A25,B25,A26,B26,C26,D26,E26,A27,B27,C27,D27,E27,A60,B60,A61,B61"                  },
  {140000,  13, "X_DUT_P15V_BSUM", 15.0, &p_P15, 20, "J1-C61,D61,E61,A62,B62,C62,D62,E62,A95,B95,A96,B96,C96,D96,E96,A97,B97,C97,D97,E97"  },
  {151000,  14, "X_DUT_M15V_SUM", -15.0, &p_P15, 21, "J1-A34,B34,A35,B35,C35,D35,E35,A69,B69,A70,B70,C70,D70,E70,A104,B104,A105,B105,C105,D105,E105" },
  {160000,  15, "X_DUT_P48V_HSUM", 24.0, NULL,    5, "J1-F70,G70,H70,G71,H71"                                                              },
  { 50000,   4, "X_DUT_P48V_LSUM",-24.0, NULL,    5, "J1-F35,G35,H35,G36,H36"                                                              }
};

////////////////////////////////////////////////////////////
// LB_CX_UILB
// Notes:
// 1) Does not use the summing-junction technique
////////////////////////////////////////////////////////////

RawSupply_t CxUilbRaw[] = {
// This Loadboard has no MUX input for ground
//                                       save
//  ID   mux        name          volts  mult     pullup    pulldown    wireDesc
// ----  ----  ---------------    -----  -----  -----------  ------- ---------------
  {400000,  0, "+5V DUT Power",     5.0, &p_P5,           0,      1, "J10-A17, B17, C17, D17, E17" },
  {410000,  1, "DUTPWR_P5V DUT",    5.0, NULL,         2650,  -1000, "at R18"                      },
  {420000,  2, "+15V DUT Power",   15.0, &p_P15,          0,      1, "J10-A15, B15, C15, D15, E15" },
  {430000,  3, "-15V DUT Power",  -15.0, &p_M15,          0,      1, "J10-A13, B13, C13, D13, E13" },
  {440000,  4, "DUTPWR_P15V DUT",  15.0, &p_P15,       2650,  -1000, "at R20" },
  {470000,  7, "DUTPWR_M15V DUT", -15.0, &p_M15,       2579,  -1000, "at R19" }
};

////////////////////////////////////////////////////////////
// Array index for array members in DutPowerMntr structure
// when testing the LB_DX_DC_UILB Power Monitors
#define DX_ACp5V	0  // DPACC+5V
#define DX_CSNS2	1  // CSNS2
#define DX_ACp15V	2  // DPACC+15V 
#define DX_CSNS3	3  // CSNS3
#define DX_ACn15V	4  // DPACC-15V
#define DX_GND		5  // GND
#define DX_REFp10V	6  // REF+10V 
#define DX_REFn10V	7  // REF-10V

// Array index for array memebers in DutPowerMntr structure
// when testing the LB_CX_ILB and LB_AMX_DC_ILB
#define CHECK_V5	0	 // +5 V DUT Power Supply
#define CHECK_V15	1	// +15 V DUT Power Supply
#define CHECK_Vn15	2	// -15 V DUT Power Supply
#define CHECK_VS_48HI	3	//Spare Voltage Supply for CX_ILB, 48HI for AMX_DC_ILB

#define CENTAUR_LOADBOARD_REV_WITH_SCLK_SDA "DA"	

///////////////////////////////////////////////////////////////////////////////
// Structure for used to test Power Monitors found in LB_EX_UILB, LB_EX_UILBII,
// LB_DX_DC_UILB, LB_CX_UILB, LB_CENTAUR_CAGE0, and LB_CENTAUR_CAGE1.
// LB_CX_ILB, and LB_AMX_DC_ILB also minimally use this structure.
// It represents the attributes required to test the Dut Power for one of the boards
// mentioned above.
// Each array represents an attribute and are indexed according to each power supply pin.
// The mapping of Loadboard to Index to Signal Name is given above.
// Not all 32 array elements are used, depending on the loadboard type.
////////////////////////////////////////////////////////////////////////////////
#define MAX_MUX_INPUTS 32
typedef struct {
	int numPowerSupply;                     // Number of array elements used
	double resistorTolerance;               // Applies to all array elements

	const char *dutPowerSupply[MAX_MUX_INPUTS];  // Name of Power Supply
	const char *wireDesc[MAX_MUX_INPUTS];        // List of connector pins being tested 
	double resistor1[MAX_MUX_INPUTS];       // Value of resistor connected to input of op-amp (in Ohms)
	double resistor2[MAX_MUX_INPUTS];       // Value of resistor connected to output of op-amp (in Ohms)
	bool rawVoltage[MAX_MUX_INPUTS];        // true == taking absolute values, false == summated values
	bool has33KResistor[MAX_MUX_INPUTS];    // true == 33K resistor present at input to power monitor
	double wireMeasurement[MAX_MUX_INPUTS]; // Measurement taken using OVI Analog S2
	double forcedImeasurement[MAX_MUX_INPUTS];    // Voltage measurent after forcing 150uA or 10uA of current 
				   //to detect 33K resistor
	int tapsInJunctions[MAX_MUX_INPUTS];    // Number of wires in Junction
	double inputV[MAX_MUX_INPUTS];          // Input voltage
	double nominalV[MAX_MUX_INPUTS];        // Theoretical nominal V taken from schematic
	double lowLimit[MAX_MUX_INPUTS];        // Lower limit to datalog 
	double highLimit[MAX_MUX_INPUTS];       // High limit to datalog
} DutPowerMntr;

trumped_result UilbDutPowerTest (int InstSlot);
static void CalcLimitTapsCxe(DutPowerMntr *dp, int supplyIndex);
static void CalcLimitAbsDutp (DutPowerMntr *dp, int supplyIndex);
static void measureDutVoltages (DutPowerMntr *pR, LB_TYPE lbType, int supplyIndex);

///////////////////////////////////////////////////////////////////////////////
//  This function fills in the structure DutPowerMntr with attributes for each 
//  of the 16 DUT power pins in both CENTAUR loadboards.  These attributes include the pin  
//  description, input voltage, theoretical nominal voltage from
//  the schematic, number of pins tested, the number of pins per power supply tap 
//  and a boolean (rawVoltage) used to decided how to calculate the upper and lower 
//  limits of each pin.   
//  Called from UilbDutPowerTest if either CENTAUR board is installed
//////////////////////////////////////////////////////////////////////////////
static void buildCentMonitor(DutPowerMntr *powerM) 
{
	// Structure DutPowerMntr is used for this loadboard's Power Monitors.
	// The following is the name of each signal tested on this particular loadboard.
	// See schematic 912-1015 p.15 sec.D7 for LB_CENTAUR_CAGE0
	//     schematic 912-1016 p.15 sec.D7 for LB_CENTAUR_CAGE1
	// 0.  DPACC+5V		8.  DUTPWR+5VA
	// 1.  DPACC-5V		9. DUTPWR+5VB
	// 2.  DPACC+15V	10. DUTPWR-5VA
	// 3.  DPACC-15V	11. DUTPWR-5VB
	// 4.  DUTPWR48VLO	12. DUTPWR+15VA
	// 5.  REF+10V		13. DUTPWR+15VB
	// 6.  REF-10V 		14. DUTPWR-15VA
	// 7.  GND		15. DUTPWR48VHI

	// Not all resistor1 and resistor2 array elements will be used for this loadboard.
	int i;
	powerM->resistorTolerance = .05;
	powerM->numPowerSupply = 16;

	for(i=0; i < powerM->numPowerSupply; i++) 
	{
		powerM->resistor1[i] = 33000.0;
		powerM->resistor2[i] = 1000.0;
		powerM->has33KResistor[i] = false;
	}

	// Absolute measurements
	powerM->dutPowerSupply[EX_ACp5V] = "+5V DUT Power Supply";
	powerM->wireDesc[EX_ACp5V] = "Measure GB4-E8"; 
	powerM->inputV[EX_ACp5V] = 5.0;
	powerM->nominalV[EX_ACp5V] = 5.0;
	powerM->rawVoltage[EX_ACp5V] = true;

	// There is no -5V Power brought up to the Centaur Loadboards
	// but a power monitor circuit exists.
	powerM->dutPowerSupply[EX_ACn5V] = "-5V DUT Power Supply";
	powerM->wireDesc[EX_ACn5V] = "Measure R7"; 
	powerM->inputV[EX_ACn5V] = -5.0;
	powerM->nominalV[EX_ACn5V] = -5.0;
	powerM->rawVoltage[EX_ACn5V] = true;

	powerM->dutPowerSupply[EX_ACp15V] = "+15V DUT Power Supply";
	powerM->wireDesc[EX_ACp15V] = "Measure GB4-F5";	
	powerM->inputV[EX_ACp15V] = 15.0;
	// +15V DUT Power goes thru voltage divider before entering switch U1
	powerM->nominalV[EX_ACp15V] =  ( 330.0 / (330.0 + 330.0)) * (15.0);
	powerM->rawVoltage[EX_ACp15V] = true;

	powerM->dutPowerSupply[EX_ACn15V] = "-15V DUT Power Supply";
	powerM->wireDesc[EX_ACn15V] = "Measure GB4-F5";
	powerM->inputV[EX_ACn15V] = -15.0;
	// +15V DUT Power goes thru voltage divider before entering switch U1
	powerM->nominalV[EX_ACn15V] = (330.0 / (330.0 + 330.0))*(-15.0);
	powerM->rawVoltage[EX_ACn15V] = true;

	powerM->dutPowerSupply[EX_REFp10V] = "+10V";
	powerM->wireDesc[EX_REFp10V] = "Reference";
	powerM->inputV[EX_REFp10V] = 10.0;
	powerM->nominalV[EX_REFp10V] = 10.0;
	powerM->rawVoltage[EX_REFp10V] = true;

	powerM->dutPowerSupply[EX_REFn10V] = "-10V";
	powerM->wireDesc[EX_REFn10V] = "Reference";
	powerM->inputV[EX_REFn10V] = -10.0;
	powerM->nominalV[EX_REFn10V] = -10.0;
	powerM->rawVoltage[EX_REFn10V] = true;

	powerM->dutPowerSupply[EX_GND] = "GND";
	powerM->wireDesc[EX_GND] = "Reference";
	powerM->inputV[EX_GND] = 0.0;
	powerM->nominalV[EX_GND] = 0.0;
	powerM->rawVoltage[EX_GND] = true;

	// Summated measurements 
	powerM->dutPowerSupply[EX_DUTp5VA] = "DUTPWR+5VA";
	powerM->wireDesc[EX_DUTp5VA] = "GB4-E8, E9 pin SUM voltage";
	powerM->inputV[EX_DUTp5VA] = 5.0;
	powerM->nominalV[EX_DUTp5VA] = -2.424;
	powerM->resistor2[EX_DUTp5VA] = 8060.0;
	powerM->rawVoltage[EX_DUTp5VA] = false;

	powerM->dutPowerSupply[EX_DUTp5VB] = "DUTPWR+5VB";
	powerM->wireDesc[EX_DUTp5VB] = "GB4-E10, GB10-C10, D9, D10, D11, E8, E9, E10 pin SUM volatge";  
	powerM->inputV[EX_DUTp5VB] = 5.0;
	powerM->nominalV[EX_DUTp5VB] = -3.030;
	powerM->resistor2[EX_DUTp5VB] = 2490.0; 
	powerM->rawVoltage[EX_DUTp5VB] = false;

	// There is no -5V Power brought up to the Centaur Loadboards
	// but a power monitor circuit exists.
	powerM->dutPowerSupply[EX_ACn5V] = "-5V DUT Power Supply";
	powerM->dutPowerSupply[EX_DUTn5VA] = "DUTPWR-5VA";
	powerM->wireDesc[EX_DUTn5VA] = "RN55 pin 1 and 8 voltage";
	powerM->inputV[EX_DUTn5VA] = -5.0;
	powerM->nominalV[EX_DUTn5VA] = 2.424;
	powerM->resistor2[EX_DUTn5VA] = 16000.0;
	powerM->rawVoltage[EX_DUTn5VA] = false;

	// There is no -5V Power brought up to the Centaur Loadboards
	// but a power monitor circuit exists.
	powerM->dutPowerSupply[EX_ACn5V] = "-5V DUT Power Supply";
	powerM->dutPowerSupply[EX_DUTn5VB] = "DUTPWR-5VB";
	powerM->wireDesc[EX_DUTn5VB] = "RN55 pin 2 and 7 voltage";
	powerM->inputV[EX_DUTn5VB] = -5.0;
	powerM->nominalV[EX_DUTn5VB] = 3.030;
	powerM->resistor2[EX_DUTn5VB] = 20000.0;
	powerM->rawVoltage[EX_DUTn5VB] = false;

	powerM->dutPowerSupply[EX_DUTp15VA] = "DUTPWR+15VA";
	powerM->wireDesc[EX_DUTp15VA] = "GB4-F10, F11 pin SUM voltage";
	powerM->inputV[EX_DUTp15VA] = 15.0;
	powerM->nominalV[EX_DUTp15VA] = -7.272;
	powerM->resistor2[EX_DUTp15VA] = 8060.0;
	powerM->rawVoltage[EX_DUTp15VA] = false;

	powerM->dutPowerSupply[EX_DUTp15VB] = "DUTPWR+15VB";
	powerM->wireDesc[EX_DUTp15VB] = "GB10-F7, F8, F9, F10, F11 pin SUM voltage";
	powerM->inputV[EX_DUTp15VB] = 15.0;
	powerM->nominalV[EX_DUTp15VB] = -9.091;
	powerM->resistor2[EX_DUTp15VB] = 4020.0;
	powerM->rawVoltage[EX_DUTp15VB] = false;

	powerM->dutPowerSupply[EX_DUTn15VA] = "DUTPWR-15VA";
	powerM->wireDesc[EX_DUTn15VA] = "GB4-F5, F6, GB10-F2, F3, F4, F5, F6 pin SUM voltage";
	powerM->inputV[EX_DUTn15VA] = -15.0;
	powerM->nominalV[EX_DUTn15VA] = 9.545;
	powerM->resistor2[EX_DUTn15VA] = 3000.0;
	powerM->rawVoltage[EX_DUTn15VA] = false;
		
	powerM->dutPowerSupply[EX_DUT48LO] = "DUTPWR 48VLO";
	powerM->wireDesc[EX_DUT48LO] = "GB4-G1, G2, G3, G4, G5, GB10-G1, G2, G3, G4, G5 pin SUM voltage MID supply referenced to ground";
	powerM->inputV[EX_DUT48LO] = -24.0;
	powerM->nominalV[EX_DUT48LO] = 3.636;  
	powerM->resistor2[EX_DUT48LO] = 499.0;
	powerM->rawVoltage[EX_DUT48LO] = false;

	powerM->dutPowerSupply[EX_DUT48HI] = "DUTPWR 48VHI";
	powerM->wireDesc[EX_DUT48HI] = "GB4-G6, G7, G8, G9, G10, GB10-G6, G7 pin SUM voltage MID supply referenced to ground";
	powerM->inputV[EX_DUT48HI] = 24.0;
	powerM->nominalV[EX_DUT48HI] = -3.636;
	powerM->resistor2[EX_DUT48HI] = 499.0;
	powerM->rawVoltage[EX_DUT48HI] = false;

	//Taps connected to 33K resistors
	powerM->tapsInJunctions[EX_DUTp5VA ] = 2;
	powerM->tapsInJunctions[EX_DUTp5VB ] = 8;
	powerM->tapsInJunctions[EX_DUTn5VA ] = 1;
	powerM->tapsInJunctions[EX_DUTn5VB ] = 1;
	powerM->tapsInJunctions[EX_DUTp15VA] = 2;
	powerM->tapsInJunctions[EX_DUTp15VB] = 5;
	powerM->tapsInJunctions[EX_DUTn15VA] = 7;
	powerM->tapsInJunctions[EX_DUT48LO ] = 10;
	powerM->tapsInJunctions[EX_DUT48HI ] = 10;
} // end buildCentMonitor() 

///////////////////////////////////////////////////////////////////////////////
//  This function fills in the structure DutPowerMntr with attributes for each 
//  of the 8 DUT power pins in the DX_DC_UILB loadboard.  These attributes include the pin  
//  description, input voltage, theoretical nominal voltage from
//  the schematic, number of pins tested, the number of pins per power supply tap 
//  and a boolean (rawVoltage) used to decided how to calculate the upper and lower 
//  limits of each pin.   
//  Called from UilbDutPowerTest if LB_DX_DC_UILB is on the testhead.
//////////////////////////////////////////////////////////////////////////////
static void buildDXUilbMonitor(DutPowerMntr* powerM) 
{
	// The Power Mointor consists of 8 signals:
	// 1. DPACC+5V			5. DPACC-15V
	// 2. CSNS2					6. GND
	// 3. DPACC+15V			7. REF+10V
	// 4. CSNS3					8. REF-10V

	powerM->dutPowerSupply[DX_ACp5V] = "Optional DUT Power +5V";
	powerM->wireDesc[DX_ACp5V] = "Power Connector P9 - Pin 1";
	powerM->inputV[DX_ACp5V] = 5.0;
	powerM->nominalV[DX_ACp5V] = 5.0;

	powerM->dutPowerSupply[DX_CSNS2] = "Optional DUT Power Cable Sense 2";
	powerM->wireDesc[DX_CSNS2] = "Power Connector P9 - Pin 4";
	powerM->nominalV[DX_CSNS2] = 0.0;

	powerM->dutPowerSupply[DX_ACp15V] = "Optional DUT Power +15V";
	powerM->wireDesc[DX_ACp15V] = "Power Connector P9 - Pin 3";
	powerM->inputV[DX_ACp15V] = 15.0;
	// +15V DUT Power goes thru voltage divider before entering switch U2
	powerM->nominalV[DX_ACp15V] = ( 4700.0 / (4700.0 + 4700.0) )* (15.0);

	powerM->dutPowerSupply[DX_CSNS3] = "Optional DUT Power Cable Sense 3";
	powerM->wireDesc[DX_CSNS3] = "Power Connector P9 - Pin 6";
	powerM->nominalV[DX_CSNS3] = 0.0;

	powerM->dutPowerSupply[DX_ACn15V] = "Optional DUT Power -15V";
	powerM->wireDesc[DX_ACn15V] = "Power Connector P9 - Pin 5";
	powerM->inputV[DX_ACn15V] = -15.0;
	// +15V DUT Power goes thru voltage divider before entering switch U2
	powerM->nominalV[DX_ACn15V] = (4700.0 / (4700.0 + 4700.0) )*(-15.0);

	powerM->dutPowerSupply[DX_GND] = "UILB GND Reference";
	powerM->wireDesc[DX_GND]= "";
	powerM->nominalV[DX_GND] = 0.0;

	powerM->dutPowerSupply[DX_REFp10V] = "UILB +10V Reference";
	powerM->wireDesc[DX_REFp10V] = "";
	powerM->inputV[DX_REFp10V] = 10.0;
	powerM->nominalV[DX_REFp10V] = 10.0;

	powerM->dutPowerSupply[DX_REFn10V] = "UILB -10V Reference";
	powerM->wireDesc[DX_REFn10V] = "";
	powerM->inputV[DX_REFn10V] = -10.0;
	powerM->nominalV[DX_REFn10V] = -10.0;
		
	powerM->resistorTolerance = .05;  
	powerM->numPowerSupply = 8;
	int i;
	for(i = 0; i < powerM->numPowerSupply; i++) 
	{
		powerM->rawVoltage[i] = true;
		powerM->tapsInJunctions[i] = 1;
		powerM->resistor1[i] = 1.0;
		powerM->resistor2[i] = 1.0;
		powerM->has33KResistor[i] = false;
		// There are no inverting amplifier circuits in DX_DC_UILB Power Monitors
		// so the variables resistor1 and resistor2 are not used when calculating limits
		// Limits are calculated using CalcLimitAbsDutp(), which does not used variables
		// resistor1 or resistor2 
	}

} // end buildDXUilbMonitor() 

///////////////////////////////////////////////////////////////////////////////////////
//  Function to build comments of each of the 4 Dut Power Supplies for the LB_CX_ILB
//  (974-0223).  This loadboard has a 5V, 15V, -15V, and an optional spare power supply.
//  The 15V, -15V, and the spare supply each consist of 5 wires which go directly to the
//  CPLD on the loadboard.  The 5V supply only has 4 wires and goes directly to the CPLD
//  as well.  Only the number of power supplies (4), and the description 
//  are required from the structure to test this loadboard.  No calculations needed since 
//  the test will only consist of reading 4 registers (1 for each power supply)on the CPLD.  
//  See schematic 912-0209, sheet 15.
///////////////////////////////////////////////////////////////////////////////////////
static void buildCXIlbMonitor(DutPowerMntr *powerM) 
{

	powerM->numPowerSupply = 4;

	// 5V DUT Power Supply
	powerM->dutPowerSupply[CHECK_V5] = "+5V DUT Power Supply";
	powerM->wireDesc[CHECK_V5] = "Measure J10-B17_+5, J10-C17_+5, J10-D17_+5, J10-E17_+5";

	// 15V DUT Power Supply
	powerM->dutPowerSupply[CHECK_V15] = "+15V DUT Power Supply";
	powerM->wireDesc[CHECK_V15] = "DUTPWR+15V: J10-A15_+15, J10-B15_+15, J10-C15_+15, J10-D15_+15, J10-E15_+15";
	
	// -15V DUT Power Supply
	powerM->dutPowerSupply[CHECK_Vn15] = "-15V DUT Power Supply";
	powerM->wireDesc[CHECK_Vn15] = "Measure J10-A13_-15, J10-B13_-15, J10-C13_-15, J10-D13_-15, J10-E13_-15";

	// Optional Spare DUT Power Supply
	powerM->dutPowerSupply[CHECK_VS_48HI] = "Spare DUT Power Supply";
	powerM->wireDesc[CHECK_VS_48HI] = "Measure J10-A5_SPARE_PS, J10-B5_SPARE_PS, J10-C5_SPARE_PS, J10-D5_SPARE_PS, J10-E5_SPARE_PS";
}
///////////////////////////////////////////////////////////////////////////////////////
//  Function to build comments of each of the 4 Dut Power Supplies for the LB_AMX_DC_ILB
//  (974-0282).  This loadboard has a 5V, 15V, -15V, and 48VHI power supply.
//  The 15V and -15V each consist of 5 wires which go directly to the
//  CPLD on the loadboard.  The 5V supply only has 4 wires and goes directly to the CPLD
//  as well.  The 48VHI only consists of 2 wires.  Only the number of power supplies (4), 
//  and the description are required from the structure to test this loadboard.  
//  No calculations needed since the test will only consist of reading 4 registers (1 for 
//  each power supply)on the CPLD.  
//  See schematic 912-0270, sheet 6.
////////////////////////////////////////////////////////////////////////////////////////
static void buildAMXIlbMonitor(DutPowerMntr *powerM) 
{

	powerM->numPowerSupply = 4;

	// 5V DUT Power Supply
	powerM->dutPowerSupply[CHECK_V5] = "+5V DUT Power Supply";
	powerM->wireDesc[CHECK_V5] = "Measure J1-A7_DUT_+5V, J1-B7_DUT_+5V, J1-A8_DUT_+5V, J1-B8_DUT_+5V";

	// 15V DUT Power Supply
	powerM->dutPowerSupply[CHECK_V15] = "+15V DUT Power Supply";
	powerM->wireDesc[CHECK_V15] = "Measure J1-A25_DUT_+15V, J1-B25_DUT_+15V, J1-A26_DUT_+15V, J1-B26_DUT_+15V, J1-C26_DUT_+15V";
	
	// -15V DUT Power Supply
	powerM->dutPowerSupply[CHECK_Vn15] = "-15V DUT Power Supply";
	powerM->wireDesc[CHECK_Vn15] = "Measure DUTPWR-15V: J1-A35_DUT_-15V, J1-B35_DUT_-15V, J1-C35_DUT_-15V, J1-A34_DUT_-15V, J1-B34_-15V";

	// V48 HI
	powerM->dutPowerSupply[CHECK_VS_48HI] = "+48V DUT Power Supply";
	powerM->wireDesc[CHECK_VS_48HI] = "Measure J1-F70_DUT_+48V_HI, J1-G70_DUT_+48V_HI";

	// V48 LOW not tested.  2 wires ( J1-F35_DUT_+48V_LO and J1-G35_DUT_+48V_LO) connected
	// to directly to ground in J1 connector.  See schm 912-0270, sheet 2, sec. C1

} // end buildAMXIlbMonitor()

///////////////////////////////////////////////////////////////////////////////////////
// Function tests for the pressence of a 33K resistor at the input of the power monitor
// switch.  Current loadboards that have this resistor are:
// LB_EX_UILBI, LB_EX_UILBII, LB_CX_UILB so this test is only applicable to these loadboards.
// A current is forced trough channel 2 of the OVI to check for the resistor.
// The voltage is read and compared to the same measurement with zero current,
// to determine if there was a 33K resistor present.  
bool measure33KResistor(int muxVal, const char *name, int testID)
{
	DcvLoadboardInterface::SelectPowerMux(muxVal);

	// Force 0 to measure the starting voltage.
	ovi->SetCurrent  (g_pmu_slot, g_pmu_chan2, 0.0, 16.0, -16.0, OVI_RANGE_500UA);
	ovi->Connect     (g_pmu_slot, g_pmu_chan2, OVI_REMOTE);  // Connect Force and Sense
	ovi->GateOn      (g_pmu_slot);
	tester->WaitmSec(5);
	
	double result0;
	ovi->MeasureVoltage(g_pmu_slot, g_pmu_chan2, &result0);

	// Force current to check presence of 33K resisitor
	double forceI = 0.0001511; //151.1uA
	bool invert = (result0 > 9.0);
	if (invert) {
		forceI = -forceI; // avoid hitting the 16V clamp
	}

	ovi->SetCurrent(g_pmu_slot, g_pmu_chan2, forceI, 16.0, -16.0, OVI_RANGE_500UA);
	tester->WaitmSec(5);
	double result;
	ovi->MeasureVoltage(g_pmu_slot, g_pmu_chan2, &result);
	double vResistor = result - result0;
	if (invert) {
		vResistor = -vResistor;
	}

	double r2 = 33100.0;
	double vTolerance = 0.5;
	double vTarget = fabs((double) ((int) (100.0 * (forceI * r2))) / 100.0);
	double lowLimit = vTarget - vTolerance;
	double highLimit = vTarget + vTolerance;
	bool passFlag = tester->DLog(testID, name, 
		vResistor, lowLimit, highLimit, U_V, "33K Resistor Rework Check", g_sbaSlot, 0);
	
	ovi->SetCurrent(g_pmu_slot, g_pmu_chan2, 0.0, 16.0, -16.0, OVI_RANGE_500UA);
	tester->WaitmSec(1);
	ovi->GateOff(g_pmu_slot);

	ovi->ConnectLocalGroundSense(g_pmu_slot, VI_RELAY_OPEN);
	ovi->Disconnect(g_pmu_slot, g_pmu_chan2);

	DcvLoadboardInterface::SelectPowerMux(0x29);

	return passFlag;

} // end measure33KResistor(int muxVal, int testID)

///////////////////////////////////////////////////////////////////////////////////////
// Function to test the DUT power supplies of LB_CX_ILB, and LB_AMX_DC_ILB.
// Functions tests 4 Dut Power Supplies of LB_CX_ILB by reading the 4 registers in which
// each wire of the power supplies go into the CPLD (322-0024).  The registers for both
// loadboards will have the same address since each wire on both loadboards go into the same
// I/O pin of the CPLD. 
static bool testHardWiredLBMonitor(DutPowerMntr *powerM, int DLOGNUM, LB_TYPE lb)
{
	STEPREG dataRead, dataExpect;	
	bool passFlag = true;

	sba->ReadDutBusRegister(0x1, &dataRead);  //V+15
	dataExpect = 0x001F;			  // Testing 5 wires
	dataRead &= dataExpect;
	passFlag &= tester->DLog(DLOGNUM, powerM->wireDesc[CHECK_V15], dataRead, dataExpect, dataExpect, U_HEX16, NULL, g_sbaSlot, 0);

	sba->ReadDutBusRegister(0x2, &dataRead);  //V-15
	// Expect to read 0x00, but mask bits 6-16, since only interested in first 5 bits.
	dataRead = ~dataRead;
	dataRead &= dataExpect;
	passFlag &= tester->DLog(DLOGNUM, powerM->wireDesc[CHECK_Vn15], dataRead, dataExpect, dataExpect, U_HEX16, NULL, g_sbaSlot, 0);

	sba->ReadDutBusRegister(0x3, &dataRead);  //V+5
	dataExpect = 0x000F; 			  // Testing 4 wires 
	dataRead &= dataExpect;
	passFlag &= tester->DLog(DLOGNUM, powerM->wireDesc[CHECK_V5], dataRead, dataExpect, dataExpect, U_HEX16, NULL, g_sbaSlot, 0);

	sba->ReadDutBusRegister(0x4, &dataRead);  // +48V HI  
	// +48V HI DUT power supply in LB_AMX_DC_ILB 
	if(lb == LB_AMX_DC_ILB)
	{
		// Testing 2 wires
		dataExpect = 0x0003;
		dataRead &= dataExpect;
		passFlag &= tester->DLog(DLOGNUM, powerM->wireDesc[CHECK_VS_48HI], dataRead, dataExpect, dataExpect, U_HEX16, NULL, g_sbaSlot, 0);
	}	
	// LB_CX_ILB has an optional spare power supply however it is not connected to the CPLD and missing componenets.  In other words it
	// is not used. 
	return passFlag;
}

////////////////////////////////////////////////////////////////////////////////////////
// Calculates the upper and lower limit, then stores these values in the structure passed in.
// To do this, the nominal voltage is calculates which is the output voltage of an inverting
// amplifier circuit.  The target value is already hardcoded upon initialization of the 
// DutPowerMntr strucutre using the equation below, and verified on the schematics. 
//           Resistor1
//          (2 or more)      Resistor2            Vout
//InputV ----/\/\/\/\---+----/\/\/\/\----+
//                      |                |
//                      |---|\           |
//                          | |----------|--------
//                      gnd-|/
// Vout = - (Resistor2/Resistor1)*InputV                        

void CalcLimitTapsCxe(DutPowerMntr *dp, int index)
{
	bool isRaw = dp->rawVoltage[index];
	if (isRaw) {
		return;
	}

	// SPR146105 - Tolerance is 80% of the contribution from 1 resistor
	double perResistor = fabs(dp->nominalV[index] / dp->tapsInJunctions[index]);
	double tolerance = 0.80 * perResistor;

	dp->highLimit[index] = dp->nominalV[index] + tolerance;
	dp->lowLimit[index]  = dp->nominalV[index] - tolerance;
}

void CalcLimitAbsDutp (DutPowerMntr *dp, int index)
{
	// Using local variables for debug
	bool  isRawMeasure = dp->rawVoltage[index];
	if ( !isRawMeasure) {
		return;
	}

	double V_nominal   = dp->nominalV[index];
	double R_tolerance = dp->resistorTolerance;
	double V_tolerance = 0.005; // default = 5mV (for ground)

	if (fabs(V_nominal) > V_tolerance) {
		V_tolerance = fabs(V_nominal * R_tolerance);
	}
	double hiLim = V_nominal + V_tolerance;
	double loLim = V_nominal - V_tolerance;
	dp->highLimit[index] = hiLim;
	dp->lowLimit[index]  = loLim;

} // end CalcLimitAbsDutp()

static bool printDLOG(DutPowerMntr* powerM, int DLOGNUM, int index) 
{
	bool passFlag = true;
	// Do not datalog loadboard test points.  This referes to TP1 and TP2 on CX_UILB.
	if(strncmp(powerM->wireDesc[index], "Test Point", 10) != 0)
	{
		passFlag &= tester->DLog(DLOGNUM, powerM->dutPowerSupply[index], powerM->wireMeasurement[index], powerM->lowLimit[index], powerM->highLimit[index], U_V, powerM->wireDesc[index], g_sbaSlot, 0);
	}
	return passFlag;
}
	
// The DUT Power test is only run for the SBA or SSBA in slot 1, which
// provides (or at least controls) the power going to the loadboard.
trumped_result UilbDutPowerTest (int instSlot)
{
	bool	passFlag = true;

	if (instSlot != g_sbaSlot) {
		return Skipped_result;
	}

	LB_TYPE currentLB = DcvLoadboardInterface::GetLoadboardType();
	g_pmu_slot = 2; // The MUX'es are hardwired to cage 0
	if(currentLB == LB_CENTAUR_CAGE1) {
		g_pmu_slot = 34; // Exception for the cage1-only loadboard.
	}

	int i = 0;
	TESTHEAD_SLOT_TYPE instType = GetBoardType(instSlot);
	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	const char *typeStr = testerConfig->GetBoardTypeString(instType);
	char testName[40];
	snprintf(testName, sizeof(testName), "%s DUT Power Test", typeStr);
	tester->DLogTestSubtitle(testName);

	// Tests the power values and presence of each power pins
	// The LB_EX_UILB and LB_EX_UILBII have 36 pins for each power supply.
	// LB_CENTAUR_CAGE0 and LB_CENTAUR_CAGE1 have a variable number of pins for each power supply:
	//	+5V : 10 pins
	//	-5V : 2 pins
	// 	+15V: 7 pins
	//	-15V: 7 pins
	// LB_CX_UILB and LB_DX_DC_UILB have 1 pin for each power supply.
	// LB_CX_ILB and LB_AMX_DC_ILB have 5 pins per power supply. 

	// Three pins of each power supply are shorted together
	// on some loadboards.  These are used to provide power to 
	// the loadboard's test circuits and are not individually
	// for broken wires:
	//   LB_EX_UILB and LB_EX_UILBII:
	//   +5V {J1-C8, J1-D8, J1-E8}
	//   +15V {J1-A27, J1-B27, J1-C27}
	//   -15V {J1-A35, J1-B35, J1-C35}
	//
	//   LB_CENTAUR_CAGE0 and LB_CENTAUR_CAGE1:
	//   +5V { GB4-C10, GB4-D9, GB4-D10 }
	//   +15V { GB4-F7, GB4-F8, GB4-F9 }
	//   -15V { GB4-F2, GB4-F3, GB4-F4 }


	DutPowerMntr local_powerM;
	// Clear the arrays to 0.0, false, NULL
	memset(&local_powerM, 0, sizeof(local_powerM));
	DutPowerMntr *powerM = &local_powerM;
	string          loadbrdDesc        = DcvLoadboardFeatures::getDescription(currentLB);
	StiFlashHeader *loadbrdEEprom      = DcvLoadboardInterface::GetLoadboardEEprom();
	const char     *loadbrdPartNum     = loadbrdEEprom->GetPartNumber();
	const char     *loadbrdVersionStr  = loadbrdEEprom->GetBoardVersion();  // e.g. "01"
	const char     *loadbrdRevisionStr = loadbrdEEprom->GetBoardRevision(); // e.g. "DA"

	// Initialize the ground offset; it may or may not be measured in the test,
	// but is subtracted from every measurement (including itself).
	lb_ZERO = 0.0;

	switch (currentLB)
	{

		case LB_ASLX_UILB:
		case LB_ASLX_UCLB:
		{
#ifdef    WIN32
			// Commented out in Envision because R15.7.X doesn't support the g_pmu
			double R_tolerance = 0.01; // Assume all LB circuits use 1% resistors
			R_tolerance = 0.05; // TBD: Loosening limits to 5% for debug

			// Force 16V on 16V range, clamp at 1ua on 50uA range
			g_pmu->force(g_pmu_slot, g_pmu_chan2, 16.0, 16.0, 1e-6, 50e-6, DcvPmu::ForceCurrent);
			g_pmu->set_measure_mode_voltage(g_pmu_slot, g_pmu_chan2, 16.0);
			g_pmu->open_local_ground_sense(g_pmu_slot);
			g_pmu->connect_sense(g_pmu_slot, g_pmu_chan2);
			g_pmu->disconnect_force(g_pmu_slot, g_pmu_chan2);

			RawSupply_t *raw;
			int numRaw  = (sizeof(AslxUilbRaw) / sizeof(AslxUilbRaw[0]));
			int numLock = (sizeof(AslxUilbInterlock) / sizeof(AslxUilbInterlock[0]));
			int i;

			// The raw voltages are tested first, so the summed measurements
			// can use the values to adjust the summed measurement.

			////////////////////////////////////////////////
			// These should not be affected by interlock open
			// Interlock was opened at start of test, during HwInactivate()
			tester->DLogTestSubtitle("LowVoltage Supplies");
			for (i = 0, raw = AslxUilbRaw; i < numRaw; i++, raw++)
			{
				passFlag &= testRawVoltage(raw, R_tolerance, true /*enabled*/);
			}

			////////////////////////////////////////////////
			// These should be enabled by interlock closed
			tester->DLogTestSubtitle("HighVoltage Supplies - Interlock Closed");
			DcvLoadboardInterface::SetHvInterlock(true);
			StiIDriver::WaitmSec(100); // Assumes 0V to 65V in < 100mS
			for (i = 0, raw = AslxUilbInterlock; i < numLock; i++, raw++)
			{
				passFlag &= testRawVoltage(raw, R_tolerance, true /*enabled*/);
			}

			////////////////////////////////////////////////
			// These should be disabled by interlock open
			tester->DLogTestSubtitle("HighVoltage Supplies - Interlock Open");
			DcvLoadboardInterface::SetHvInterlock(false);
			StiIDriver::WaitmSec(100); // Assumes 65V to 0V in < 100mS
			for (i = 0, raw = AslxUilbInterlock; i < numLock; i++, raw++)
			{
				passFlag &= testRawVoltage(raw, R_tolerance, false /*disabled*/);
			}

			////////////////////////////////////////////////
			// These should not be affected by interlock off or on,
			// turn it off now so we don't forget to do it later:
			SummedSupply_t *summed;
			int numSummed = (sizeof(AslxUilbSummed) / sizeof(AslxUilbSummed[0]));

			tester->DLogTestSubtitle("Parallel current paths");
			for (i = 0, summed = AslxUilbSummed; i < numSummed; i++, summed++)
			{
				passFlag &= testSummedVoltage(summed, R_tolerance);
			}

			// The ASLX uses real MUX chips, which do not allow multiple closures,
			// and therefore does not have or need 33K resistors on the MUX inputs.
			// (No need to test non-existent resistors).

			g_pmu->gate_off(g_pmu_slot, g_pmu_chan2);
			g_pmu->disconnect_sense(g_pmu_slot, g_pmu_chan2);
			g_pmu->disconnect_force(g_pmu_slot, g_pmu_chan2);
			g_pmu->open_local_ground_sense(g_pmu_slot);

			DcvLoadboardInterface::HwInactivate(); // Opens everything
			StiIDriver::WaitmSec(5);
#endif /* WIN32 */
			break;
		} // end case LB_ASLX_UILB, LB_ASLX_UCLB

        case LB_EX_DRAGONRF_HMMCAL:
		case LB_EX_UILB:
		case LB_EX_UILBII:
		{
			double R_tolerance = 0.05; // Assume all LB circuits use 5% resistors

#if 0
/* for future conversion to g_pmu */
			// Force 16V on 16V range, clamp at 1ua on 50uA range
			g_pmu->force(g_pmu_slot, g_pmu_chan2, 16.0, 16.0, 1e-6, 50e-6, DcvPmu::ForceCurrent);
			g_pmu->set_measure_mode_voltage(g_pmu_slot, g_pmu_chan2, 16.0);
			g_pmu->open_local_ground_sense(g_pmu_slot);
			g_pmu->connect_sense(g_pmu_slot, g_pmu_chan2);
			g_pmu->disconnect_force(g_pmu_slot, g_pmu_chan2);
#else
			ovi->SetCurrent(g_pmu_slot, g_pmu_chan2, 0, 16.0, -16.0, OVI_RANGE_50UA);
			ovi->ConnectLocalGroundSense(g_pmu_slot, VI_RELAY_CLOSE);
			ovi->Connect(g_pmu_slot, g_pmu_chan2, OVI_VM);
#endif

			////////////////////////////////////////////////
			// The raw voltages are tested first, so the summed measurements
			// can use the values to adjust the summed measurement.
			int numRaw  = (sizeof(ExUilbRaw) / sizeof(ExUilbRaw[0]));

			tester->DLogTestSubtitle("Loadboard Power Supplies");
			RawSupply_t *raw;
			for (i = 0, raw = ExUilbRaw; i < numRaw; i++, raw++)
			{
				passFlag &= testRawVoltage(raw, R_tolerance, true /*enabled*/);
			}

			////////////////////////////////////////////////
			// The summing circuit checks the parallel current paths
			int numSummed = (sizeof(ExUilbSummed) / sizeof(ExUilbSummed[0]));

			tester->DLogTestSubtitle("Parallel current paths");
			SummedSupply_t *summed;
			for (i = 0, summed = ExUilbSummed; i < numSummed; i++, summed++)
			{
				passFlag &= testSummedVoltage(summed, R_tolerance);
			}

			////////////////////////////////////////////////
			// Test the 33K (rework) resistors on the MUX inputs
			for (i = 0, summed = ExUilbSummed; i < numSummed; i++, summed++)
			{
				int testID = abs(AUTONUM)*(17+i);
				passFlag &= measure33KResistor(summed->mux_select, summed->name, testID);
			}

			break;
		}
		
		case LB_UILB_DI:
		{
			double R_tolerance = 0.05; // Assume all LB circuits use 5% resistors

#if 0
/* for future conversion to g_pmu */
			// Force 16V on 16V range, clamp at 1ua on 50uA range
			g_pmu->force(g_pmu_slot, g_pmu_chan2, 16.0, 16.0, 1e-6, 50e-6, DcvPmu::ForceCurrent);
			g_pmu->set_measure_mode_voltage(g_pmu_slot, g_pmu_chan2, 16.0);
			g_pmu->open_local_ground_sense(g_pmu_slot);
			g_pmu->connect_sense(g_pmu_slot, g_pmu_chan2);
			g_pmu->disconnect_force(g_pmu_slot, g_pmu_chan2);
#else
			ovi->SetCurrent(g_pmu_slot, g_pmu_chan2, 0, 16.0, -16.0, OVI_RANGE_50UA);
			ovi->ConnectLocalGroundSense(g_pmu_slot, VI_RELAY_CLOSE);
			ovi->Connect(g_pmu_slot, g_pmu_chan2, OVI_VM);
#endif

			////////////////////////////////////////////////
			// The raw voltages are tested first, so the summed measurements
			// can use the values to adjust the summed measurement.
			int numRaw  = (sizeof(ExUilbRaw) / sizeof(ExUilbRaw[0]));

			tester->DLogTestSubtitle("Loadboard Power Supplies");
			RawSupply_t *raw;
			for (i = 0, raw = ExUilbRaw; i < numRaw; i++, raw++)
			{
				passFlag &= testRawVoltage(raw, R_tolerance, true /*enabled*/);
			}

			////////////////////////////////////////////////
			// The summing circuit checks the parallel current paths
			int numSummed = (sizeof(UilbDiSummed) / sizeof(UilbDiSummed[0]));

			tester->DLogTestSubtitle("Parallel current paths");
			SummedSupply_t *summed;
			for (i = 0, summed = UilbDiSummed; i < numSummed; i++, summed++)
			{
				passFlag &= testSummedVoltage(summed, R_tolerance);
			}

			////////////////////////////////////////////////
			// Test the 33K (rework) resistors on the MUX inputs
			for (i = 0, summed = UilbDiSummed; i < numSummed; i++, summed++)
			{
				int testID = abs(AUTONUM)*(17+i);
				passFlag &= measure33KResistor(summed->mux_select, summed->name, testID);
			}

			break;
		}

		case LB_DX_DC_UILB:
		{
			Chicklet* ChickZero = DcvLoadboardInterface::GetChickletZero();
			ChickZero->WritePort(IO_BIT_5, ON);
			UCHAR port0;
			ChickZero->ReadPort(&port0);
			if (! (port0 & (0x1<<5)) ) // Cables connected  
			{
				buildDXUilbMonitor(powerM);
				for(i = 0; i < powerM->numPowerSupply; i++)
				{
					CalcLimitAbsDutp (powerM, i);
					passFlag &= printDLOG(powerM, (i == 0) ? abs(AUTONUM)*90 : (AUTONUM), i); 
				}
			}
			else
			{
				tester->DLogTestMessage(1, "OPTION DUT power cable not detected at connector, skipping DUT power test");
				return Skipped_result;
			}
			break;
		}
		case LB_CX_UILB:
		{
			double R_tolerance = 0.05; // Assume all LB circuits use 5% resistors

#if 0
/* for future conversion to g_pmu */
			// Force 16V on 16V range, clamp at 1ua on 50uA range
			g_pmu->force(g_pmu_slot, g_pmu_chan2, 16.0, 16.0, 1e-6, 50e-6, DcvPmu::ForceCurrent);
			g_pmu->set_measure_mode_voltage(g_pmu_slot, g_pmu_chan2, 16.0);
			g_pmu->open_local_ground_sense(g_pmu_slot);
			g_pmu->connect_sense(g_pmu_slot, g_pmu_chan2);
			g_pmu->disconnect_force(g_pmu_slot, g_pmu_chan2);
#else
			ovi->SetCurrent(g_pmu_slot, g_pmu_chan2, 0, 16.0, -16.0, OVI_RANGE_50UA);
			ovi->ConnectLocalGroundSense(g_pmu_slot, VI_RELAY_CLOSE);
			ovi->Connect(g_pmu_slot, g_pmu_chan2, OVI_VM);
#endif

			const int numRaw  = (sizeof(CxUilbRaw) / sizeof(CxUilbRaw[0]));

			////////////////////////////////////////////////
			// Test the power supplies
			tester->DLogTestSubtitle("Loadboard Power Supplies");
			RawSupply_t *raw;
			for (i = 0, raw = CxUilbRaw; i < numRaw; i++, raw++)
			{
				passFlag &= testRawVoltage(raw, R_tolerance, true /*enabled*/);
			}

			////////////////////////////////////////////////
			// Test the 33K (rework) resistors on the MUX inputs
			for (i = 0, raw = CxUilbRaw; i < numRaw; i++, raw++)
			{
				int testID = raw->testID + 200000;
				passFlag &= measure33KResistor(raw->mux_select, raw->name, testID);
			}

			break;
		}

		case LB_CENTAUR_CAGE1: 
		{
			// LB_CENTAUR_CAGE1 Revisions prior to DA do not have the necessary connections to test Dut Power 
			// See ECO#1111396
			int compareVal = strcmp(loadbrdRevisionStr, CENTAUR_LOADBOARD_REV_WITH_SCLK_SDA);
			bool loadboardOK = (compareVal >= 0);
			if ( currentLB == LB_CENTAUR_CAGE1 && !loadboardOK) 
			{
				tester->DLogTestMessage(0, "  %s revision -%s (%s-%s-%s) cannot test Power Monitor",
					loadbrdDesc.c_str(), loadbrdRevisionStr,
					loadbrdPartNum, loadbrdVersionStr, loadbrdRevisionStr);
				tester->DLogTestMessage(0, "  Test Requires revision -%s or higher",
					CENTAUR_LOADBOARD_REV_WITH_SCLK_SDA);
				tester->DLogTestMessage(1, "  Skipping %s - Obsolete Loadboard Revision", testName);
				return Skipped_result;
			}
			buildCentMonitor(powerM);
			for(i = 0; i < powerM->numPowerSupply; i++)
			{
				// CENTAUR loadboards do have -5V 
				if(i != EX_ACn5V && i != EX_DUTn5VA && i != EX_DUTn5VB)
				{ 
					measureDutVoltages(powerM, currentLB, i); 
					CalcLimitAbsDutp (powerM, i);
					CalcLimitTapsCxe (powerM, i);

					passFlag &= printDLOG(powerM, (i == 0) ? abs(AUTONUM)*70 : AUTONUM, i); 
				}
			}
			break;

		}
		case LB_CENTAUR_CAGE0:
		{
			buildCentMonitor(powerM);
			for(i = 0; i < powerM->numPowerSupply; i++)
			{
				// CENTAUR loadboards do have -5V 
				if(i != EX_ACn5V && i != EX_DUTn5VA && i != EX_DUTn5VB)
				{
					measureDutVoltages(powerM, currentLB, i); 
					CalcLimitAbsDutp (powerM, i);
					CalcLimitTapsCxe (powerM, i);

					passFlag &= printDLOG(powerM, (i == 0) ? abs(AUTONUM)*50 : AUTONUM, i); 
				}
			}
			break;
		}
		case LB_AMX_DC_ILB:
		{
			buildAMXIlbMonitor(powerM); 
			passFlag &= testHardWiredLBMonitor(powerM, (i == 0) ? abs(AUTONUM)*100 : AUTONUM, currentLB);
			break;
		}
		case LB_CX_ILB:
		{
			buildCXIlbMonitor(powerM);
			passFlag &= testHardWiredLBMonitor(powerM, (i == 0) ? abs(AUTONUM)*110 : AUTONUM, currentLB);
			break;
		}
		case TB_MBI:
		case TB_PPI:
		case TB_CENTAUR_ADAPT1:
		case TB_CENTAUR_ADAPT2:
		case TB_EXHF:
		case TB_EX2RASP:
		case TB_EX2BAPS:
		case TB_USR1:
		case TB_USR2:
		case TB_USR3:
		case TB_USR4:
		case TB_USR5:
		case TB_USR6:
		case TB_USR7:
		case TB_USR8:
		case LB_ASLX_AC_CAL:
		case LB_CX_FCSPPVI:
		case LB_CX_HVDP:
		case LB_CX_PPVI:
		case LB_CX_TPCAL2:
		case LB_DCTM_HCLB:
		case LB_DCTM_HVLB:
		case LB_DPC_AC_CAL:
		case LB_DPC_CHAN_JMP:
		case LB_DPC_DRIVE_PV:
		case LB_DX_AC_CAL:
		case LB_EX_AC_CAL:
		case LB_EX_FCS:
		case LB_EX_TPCAL:
		case LB_EX_TPCAL2:
		case LB_EX_TPCAL3:
		case LB_EX_FVLB:
		case LB_EX_FVLB2:
		case LB_FOREIGN:
		case LB_NONE:

		case LB_EX_RF_AUTO:
		case LB_CX_RF_SRC:    case LB_DX_RF_SRC:
		case LB_CX_RF_SRCNF:                        case LB_EX_RF_SRCNF: case LB_RX_RF_SRCNF:
		case LB_CX_RF_THRU:   case LB_DX_RF_THRU:   case LB_EX_RF_THRU:  case LB_RX_RF_THRU:
		case LB_CX_RF_10DB:                         case LB_EX_RF_10DB:
		case LB_CX_RF_AUXMSR:
		case LB_CX_RF_CPLR:
		case LB_CX_RF_OPEN:   case LB_DX_RF_OPEN:   case LB_EX_RF_OPEN:  case LB_RX_RF_OPEN:
		case LB_CX_RF_SHORT:  case LB_DX_RF_SHORT:  case LB_EX_RF_SHORT: case LB_RX_RF_SHORT:
		case LB_CX_RF_LOAD:   case LB_DX_RF_LOAD:   case LB_EX_RF_LOAD:  case LB_RX_RF_LOAD:

		case LB_MBI_RF_SRCNF: case LB_PPI_RF_SRCNF: case LB_CENTAUR_RF_SRCNF:
		case LB_MBI_RF_THRU:  case LB_PPI_RF_THRU:  case LB_CENTAUR_RF_THRU:
		case LB_MBI_RF_10DB:  case LB_PPI_RF_10DB:  case LB_CENTAUR_RF_10DB:
		case LB_MBI_RF_OPEN:  case LB_PPI_RF_OPEN:
		case LB_MBI_RF_SHORT: case LB_PPI_RF_SHORT:
		case LB_MBI_RF_LOAD:  case LB_PPI_RF_LOAD:
		case LB_EX_DRAGONRF_AUTOCAL:
		case LB_DMDX_DRAGONRF_AUTOCAL:
		case LB_DMDX_NIGHTHAWK:
		case LB_DMD_NIGHTHAWK:
        case LB_DMDX_CARDINAL_SRC_AND_NOISE_CAL:
        case LB_DMDX_CARDINAL_THRU_1_0DB:      
        case LB_DMDX_CARDINAL_RFSTD_A_OPEN:      
        case LB_DMDX_CARDINAL_RFSTD_B_SHORT:     
        case LB_DMDX_CARDINAL_RFSTD_C_50OHM:     
        case LB_DMDX_CARDINAL_RFSTD_D_75OHM:     
        case LB_DMDX_CARDINAL_THRU_ATTEN_1_10DB: 
        case LB_DMDX_CARDINAL_THRU_2_0DB:      
        case LB_DMDX_CARDINAL_THRU_ATTEN_2_10DB: 

			tester->DLogTestMessage(1, "  Skipping %s - Wrong or Missing Loadboard", testName);
			return Skipped_result;

		// No "default" statement, to allow the compiler to generate warnings.
		// Warnings are desired when UILB III comes along.

	}

	return passFlag ? Pass_result: Fail_result;
}

void measureDutVoltages (DutPowerMntr *powerM, LB_TYPE lbType, int powerSupplyIndex)
{
	int i,j;
	IO_BIT clk, cs, dout;
	UINT data=0x1, datam=0x1;
	double result;
	DcvLoadboardFeatures* features = DcvLoadboardFeatures::create();
	bool hasPowerM = features->GetPowerMonitorControls(lbType, dout, clk, cs);
	if ( !hasPowerM ) 
	{
		return;
	}
	// ON == 1; OFF == 0;
	ovi->BoardInit(g_pmu_slot);
	Chicklet* ChickletZero = DcvLoadboardInterface::GetChickletZero();
	ChickletZero->WritePort(clk, OFF);
	ChickletZero->WritePort(cs, OFF);
	ChickletZero->WritePort(dout, OFF);
	ovi->ConnectLocalGroundSense(g_pmu_slot, VI_RELAY_CLOSE);
	for (i=0; i<powerM->numPowerSupply; i++) // clear out the switches 
	{						// in case we are coming here out of an abort
		ChickletZero->WritePort(clk, ON);
		ChickletZero->WritePort(clk, OFF);
	}
	ChickletZero->WritePort(cs, ON);
	ovi->SetCurrent  (g_pmu_slot, g_pmu_chan2, 0, 16.0, -16.0, OVI_RANGE_5UA);
	ovi->Connect     (g_pmu_slot, g_pmu_chan2, OVI_VM);
	ovi->GateOn      (g_pmu_slot);
	
	// MSB is first bit in and out of the shift register (MAX 335CWG)
	data <<= (powerM->numPowerSupply - 1);
	data >>= powerSupplyIndex;  // Shift high bit to position that will turn switch on the power supply
	ChickletZero->WritePort(cs, OFF);

	for (datam = 0x1, j=0; j<powerM->numPowerSupply; j++, datam<<=1)
	{
		ChickletZero->WritePort(dout, (datam & data) ? ON : OFF);
		ChickletZero->WritePort(clk, ON);
		ChickletZero->WritePort(clk, OFF);
	}
	ChickletZero->WritePort(cs, ON);
	tester->WaitmSec(3);
	ovi->MeasureVoltage(g_pmu_slot, g_pmu_chan2, &result);
	powerM->wireMeasurement[powerSupplyIndex] = result;
	
	ChickletZero->WritePort(clk, OFF);
	ChickletZero->WritePort(dout, OFF);
	ChickletZero->WritePort(cs, OFF);

	for (i=0; i<powerM->numPowerSupply; i++) // clear out the switches 
	{
		ChickletZero->WritePort(clk, ON);
		ChickletZero->WritePort(clk, OFF);
	}

	ChickletZero->WritePort(cs, ON); // Leave input signals in the inactive (ON) state
	ChickletZero->WritePort(clk, ON);
	ChickletZero->WritePort(dout, ON);

	ovi->ConnectLocalGroundSense(g_pmu_slot, VI_RELAY_OPEN);
	ovi->GateOff(g_pmu_slot);
	ovi->Disconnect(g_pmu_slot, g_pmu_chan2);
}

////////////////////////////////////////////////////////////////////////////////
// This is a new method introduced on ASLX_UILB and also used on EX_UILB/EX_UILBII
// This method is for raw supplies, (direct or simply divider)

bool testRawVoltage(RawSupply_t *raw, double R_tolerance, bool enabled)
{
	double result;

	// The DVI (aka g_pmu) as already setup to measure V on UILB_ANALOG4

	// Connect the Power MUX output to the PMU.
	// For ASLX it connects the Power MUX (XC9572) output to UILB_ANALOG4,
	// which is DVI channel 1 "DUT_S1", sense line.
	// For EX_UILB it connects the U6/U7 output to ANLGS2_Q0,
	// which is the OVI channel 2 sense line.

	DcvLoadboardInterface::SelectPowerMux(raw->mux_select);

	ovi->GateOn(g_pmu_slot, g_pmu_chan2);
	tester->WaitmSec(5);

	ovi->MeasureVoltage(g_pmu_slot, g_pmu_chan2, &result);

	// Limits

	// The limits are made up of 2 parts, +-(a + b),
	// following the conventions used for VI's:
	//   a) a fixed voltage value,       e.g. +-10mV
	//   b) a percentage of the voltage, e.g. 1% * 50V.

	double V_fixed     = 0.010;
	double V_percent   = R_tolerance;

	if (raw->volts == 0)
	{
		V_fixed = 0.500;       // There is no spec on Loadboard ground offset
//		TBD: Why is zero so far off? (-148mV?)
//		lb_ZERO = result;      // Save it
	}
	else
	{
		// Subtract ground offset from all other measurements
		result -= lb_ZERO;
	}

	double divider      = raw->pulldown / (raw->pullup + raw->pulldown);
	double V_nominal    = (raw->volts * divider);
	double V_target     = enabled ? V_nominal : 0.0;
	double V_tolerance  = V_fixed + fabs(V_nominal * V_percent);
	double hiLim        = V_target + V_tolerance;
	double loLim        = V_target - V_tolerance;
	int testID          = raw->testID;

	bool passFlag = tester->DLog(testID, raw->name, result, loLim, hiLim, U_V, raw->wireDesc, g_sbaSlot, 0);

	// Compute an error-correction value and save it
	// for use later while testing the summing junction.

	if (raw->saveGain && enabled)
	{
		double gain = 1.0;
		if ( passFlag && (result != 0))
		{
			gain = V_nominal / result;
		}
		*(raw->saveGain) = gain;
	}

	// Shutdown but do not disconnect the PMU
	
	STEPREG muxVal = 0x29; // Select a floating input.
	DcvLoadboardInterface::SelectPowerMux(muxVal);

#ifndef   WIN32
	ovi->GateOff(g_pmu_slot, g_pmu_chan2);
#else  /* WIN32 */
	g_pmu->gate_off(g_pmu_slot, g_pmu_chan2);
#endif /* WIN32 */
	
	return passFlag;

} // end testRawVoltage()


////////////////////////////////////////////////////////////////////////////////
// This is a new method introduced on ASLX_UILB and also used on EX_UILB/EX_UILBII
// This method is for summed supplies, (summing junction and inverting op-amp)
//
// See comments in testRawVoltage(), above.

bool testSummedVoltage(SummedSupply_t *summed, double R_tolerance)
{
	// The g_pmu (OVI/DVI) is already connected and setup to measure Voltage

	// All summing junctions use the same resistor values:
	double R_input    = 33000.0;
	double R_feedback =  1000.0;

	double divider    = summed->numWires * R_feedback / R_input;
	double expected   = -(summed->volts * divider);

	STEPREG muxVal = summed->mux_select;
	DcvLoadboardInterface::SelectPowerMux(muxVal);

	// Measure
	double result;
#ifndef   WIN32
	ovi->GateOn(g_pmu_slot, g_pmu_chan2);
#else  /* WIN32 */
	g_pmu->gate_on(g_pmu_slot, g_pmu_chan2);
#endif /* WIN32 */
	
	tester->WaitmSec(5);
#ifndef   WIN32
	ovi->MeasureVoltage(g_pmu_slot, g_pmu_chan2, &result);
#else  /* WIN32 */
	g_pmu->measure(g_pmu_slot, g_pmu_chan2, &result);
#endif /* WIN32 */

	// Subtract ground offset
	result -= lb_ZERO;

	// SPR1?????
	// Reverse the effect of the saved "gain" multiplier (if any)
	if (summed->useGain)
	{
		double gain = *(summed->useGain);
		result *= gain;
	}

	// Compute Limits

	// The limit is computed based on 80% of the contribution from each resistor.
	// e.g. for 5 33K resistors, at 48V, each resistor contributes 0.72727V,
	// for a total of 3.636363V.  Tolerance will be 0.8 * 0.727272 = 0.581818 V

	double V_target = expected;
	double V_contribution = expected / summed->numWires;
	double V_tolerance = fabs(0.80 * V_contribution);

	double hiLim = V_target + V_tolerance;
	double loLim = V_target - V_tolerance;
	
	//UILB_DI
	if(DcvLoadboardInterface::GetLoadboardType() == LB_UILB_DI)
        hiLim += 0.52; //Lim sould be around 10.42

	// Datalog

	// These supplies are not affected by the High Voltage interlock
	int testID = summed->testID;
	bool passFlag = tester->DLog(testID, summed->name, result, loLim, hiLim, U_V, summed->wireList, g_sbaSlot, 0);

	// Gate off

#ifndef   WIN32
	ovi->GateOff(g_pmu_slot, g_pmu_chan2);
#else  /* WIN32 */
	g_pmu->gate_off(g_pmu_slot, g_pmu_chan2);
#endif /* WIN32 */

	DcvLoadboardInterface::SelectPowerMux(0x29); // Select a non-existent or floating input

	return passFlag;

} // end testSummedVoltage()


////////////////////////////////////////////////////////////////////////////////

