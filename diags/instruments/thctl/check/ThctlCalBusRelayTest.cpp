//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  ThctlCalBusRelayTest.cxx
//*
//* Purpose: Test cal bus relays on THCTL
//*
//* History:
//*          07/28/2010 - Created.
//*
//*************************************************************************************

#include "ThctlCalBusRelayTest.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "SYSTEMDiag.h"
#include "DcvPmu.h"                     // for g_pmu
#include "TestIDRegistry.h"			// for localRegistry[]
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"

#define DEBUG_TEST_ENABLE       0
#define REGULAR_TEST_ENABLE     1
#define FAIL_TEST_ENABLE        0
#define ADC_DAC_BUSY_CHECK      1

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC;
using namespace LTXC::THCTL::SEG2::THC;

const unsigned short	CAL_CHAN			= 1;
const double			vrange				= 16.0;
const double			not_used			= TR_NO_FLOAT;
const double			no_force			= -1.0;

const	int				CAGE_1_FIRST_SLOT	= IMA_BASE_SLOT[0];
const	int				CAGE_1_LAST_SLOT	= IMA_BASE_SLOT[0] + 30;
const	int				CAGE_2_FIRST_SLOT	= IMA_BASE_SLOT[1];
const	int				CAGE_2_LAST_SLOT	= IMA_BASE_SLOT[1] + 30;

class RelayTestClass {
public:
	StringS	 			TestedRelay;			// Target relay to be tested. (END_TST is used for last record)
	StringS  			PathConnection[8];		// The relays on the test path should be closed.
	StringS	 			MeasureConnection[2];	// The relays on the measure path should be closed.
    SYSDiagRefResistorS	select;					// Load resistor used.
	double	 			IRange;					// The range of force current (if force voltage, set not_used)
	double	 			IForce;					// The current force (if force voltage , set not_used)
	double	 			VForce;					// The voltage force (if force current, set not_used)
	double	 			SecondForce;			// The second time force voltage/current.
	double	 			ThirdForce;				// The third time force voltage/current.
	double	 			ExpectClose;			// Expected measure voltage when relay is closed.	
	double	 			ExpectOpen;				// Expected measure voltage when relay is opend.
	double	 			LimitHiClose;			// High limit when relay is closed.
	double	 			LimitLoClose;			// Low limit when relay is closed.
	double	 			LimitHiOpen;			// High limit when relay is opened.
	double	 			LimitLoOpen;			// Low limit when relay is opened.
	int	 			    WaitPeriod[6];			// Waiting periods for each stage
	bool 	 			ground;					// Whether to gound the circuit to discharge
}  	RelayTestMatrix[] = 
{
#   if (DEBUG_TEST_ENABLE)
	// tstRelay       Connect Relays---------------------------------------------------------------------------------------------------->     Measure relays------------->    IRng Sel      			 IR         IF         VF         2ndF      3rdF       C_exp  O_exp  CHL    CLL    OHL    OLL    D0       D1     D2    D3      D4    D5    Ground         
	{ "O_BHF_DHF_N",  "VHF_BHF",     "R_VLF_GND",   "VHS_VHF_N",   "O_VLS_VLF_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used,  1.5,       no_force, no_force,  1.500,  1.50,  1.70,  1.30,  2.00,  1.00,  500,   0,   0,   500,   0,  50, true  },
	{ "O_BHF_DHF_N",  "VHF_BHF",     "R_VLF_GND",   "VHS_VHF_N",   "O_VLS_VLF_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used, -2.5,       no_force, no_force, -2.500, -2.50, -2.30, -2.70, -2.00, -3.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_1_KOHM,       1.0e-3,    50.0e-6,   not_used,  no_force, no_force,  0.050,  5.10,  1.00,  0.00,  6.00,  4.50,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_1_KOHM,       1.0e-3,   -70.0e-6,   not_used,  no_force, no_force, -0.070, -5.10, -0.06, -0.08, -4.50, -6.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_80_KOHM,      10.0e-6,    3.0e-6,   not_used,  no_force, no_force,  0.240,  5.50,  0.48,  0.04,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_80_KOHM,      10.0e-6,   -8.0e-6,   not_used,  no_force, no_force, -0.640, -5.50, -0.40, -0.88, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_10_KOHM,      100.0e-6,   60.0e-6,  not_used,  no_force, no_force,  0.600,  5.50,  0.80,  0.40,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_10_KOHM,      100.0e-6,  -50.0e-6,  not_used,  no_force, no_force, -0.500, -5.50, -0.30, -0.70, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_1_KOHM,       1.0e-3,    500.0e-6,  not_used,  no_force, no_force,  0.500,  5.50,  1.00,  0.00,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_1_KOHM,       1.0e-3,   -600.0e-6,  not_used,  no_force, no_force, -0.600, -5.50, -0.60, -0.80, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM,      10.0e-3,   5.0e-3,    not_used,  no_force, no_force,  0.500,  5.50,  0.70,  0.30,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM,      10.0e-3,  -6.0e-3,    not_used,  no_force, no_force, -0.600, -5.50, -0.40, -0.80, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_10_OHM,       100.0e-3,  90.0e-3,   not_used,  no_force, no_force,  0.900,  5.50,  1.20,  0.60,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_10_OHM,       100.0e-3, -80.0e-3,   not_used,  no_force, no_force, -0.800, -5.50, -0.50, -1.10, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "O_BHF_DHF_N",  "VHF_BHF",     "R_VLF_GND",   "VHS_VHF_N",   "O_VLS_VLF_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used,  1.5,       no_force, no_force,  1.500,  1.50,  1.70,  1.30,  2.00,  1.00,  500,   0,   0,   500,   0,  50, true  },
#   endif   // DEBUG_TEST_ENABLE
#   if (REGULAR_TEST_ENABLE)
	// tstRelay       Connect Relays---------------------------------------------------------------------------------------------------->     Measure relays------------->    IRng Sel      			 IR         IF         VF         2ndF      3rdF       C_exp  O_exp  CHL    CLL    OHL    OLL    D0     D1   D2    D3    D4  D5  Ground         
	{ "O_MHF_BHF_N",  "IHF_BHF",     "O_MHF_BHF_N", "O_MHF_GND_N", "       ",     "       ",      "       ",      "       ",    "       ",    "O_MLF_BLF_N",  "R_BHF_BLF",    REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force, -0.03, -5.50, -0.01, -0.10, -4.50, -6.50,  500,   0,   0,   500,   0,  50, true  },
	{ "O_MHF_GND_N",  "IHF_BHF",     "O_MHF_BHF_N", "O_MHF_GND_N", "       ",     "       ",      "       ",      "       ",    "       ",    "O_MLF_GND_N",  "       ",      REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,   0,   0,   500,   0,  50, true  },
	{ "O_MLF_BLF_N",  "IHF_BHF",     "R_BHF_BLF",   "O_MLF_BLF_N", "O_MLF_GND_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "       ",      REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,   0,   0,   500,   0,  50, true  },
	{ "O_MLF_GND_N",  "IHF_BHF",     "R_BHF_BLF",   "O_MLF_BLF_N", "O_MLF_GND_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_GND_N",  "       ",      REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force, -0.03, -5.50, -0.01, -0.10, -4.50, -6.50,  500,   0,   0,   500,   0,  50, true  },
    { "VHF_BHF",      "VHF_BHF",     "R_BHF_20K",   "R_BLF_GND",   "VHS_VHF_N",   "O_VLS_VLF_N",  "R_VLF_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used,  2.0,       0.00,     2.00,      2.00,  0.00,  2.10,  1.90,  0.02, -0.02,  500,  50,  50,   500,  50,   5, false },
    { "VHS_BHS_N",    "VHS_VHF_N",   "VHS_BHS_N",   "R_BHS_BHF",   "R_BHF_20K",   "R_BLF_GND",    "O_VLS_VLF_N",  "R_VLF_GND",  "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used,  2.0,       no_force, 2.00,      2.00,  0.00,  2.10,  1.90,  0.02, -0.02,  500,  50,   0,   500,  50,   5, false },
	{ "O_VLS_BLS_N",  "IHF_BHF",     "O_BHF_BLF_N", "R_BLS_BLF",   "O_VLS_BLS_N", "O_VLS_VLF_N",  "R_VLF_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.09,  5.50,  0.30,  0.03,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "O_VLS_VLF_N",  "IHF_BHF",     "O_BHF_BLF_N", "R_BLS_BLF",   "O_VLS_BLS_N", "O_VLS_VLF_N",  "R_VLF_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.09,  5.50,  0.30,  0.03,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "R_VLF_BLF",    "IHF_BHF",     "O_BHF_BLF_N", "R_VLF_BLF",   "R_VLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0e-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_VLF_GND",    "IHF_BHF",     "O_BHF_BLF_N", "R_VLF_BLF",   "R_VLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0e-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHG_GND",    "O_IHG_BHG_N", "R_BHG_GND",   "IHF_BHF",     "R_BHF_20K",   "R_BLF_GND",    "       ",      "       ",    "       ",    "O_MHF_BHG_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  100.0e-6,  50.0e-6,   not_used,  1.0e-6,   50.0e-6,   0.00,  1.00,  0.02, -0.02,  1.10,  0.90,  500,  50,  50,   500,  50,  50, true  },
    { "O_IHG_BHG_N",  "O_IHG_BHG_N", "O_RHG_BHG_N", "O_MHF_BHG_N", "IHF_BHF",     "R_BHF_20K",    "R_BLF_GND",    "R_RLF_BLF",  "       ",    "O_MLF_GND_N",  "       ",      REF_RESISTOR_1_KOHM,  	 100.0e-6,  100.0e-6,  not_used,  no_force, no_force,  1.00,  0.00,  1.10,  0.90,  0.02, -0.02,  500,  50,   0,   500,   0,  50, true  },
    { "O_RHG_BHG_N",  "O_IHG_BHG_N", "O_RHG_BHG_N", "O_MHF_BHG_N", "IHF_BHF",     "R_BHF_20K",    "R_BLF_GND",    "R_RLF_BLF",  "       ",    "O_MLF_GND_N",  "       ",      REF_RESISTOR_1_KOHM,  	 100.0e-6,  100.0e-6,  not_used,  no_force, no_force,  1.00,  2.00,  1.10,  0.90,  2.20,  1.80,  500,  50,   0,   500,   0,  50, true  },
    { "O_MHF_BHG_N",  "IHF_BHF",     "R_BHF_20K",   "R_BLF_GND",   "O_IHG_BHG_N", "O_MHF_BHG_N",  "S_RES_VMTR_N", "       ",    "       ",    "R_RLF_BLF",    "       ",      REF_RESISTOR_80_KOHM, 	 100.0e-6,  062.8e-6,  not_used,  no_force, no_force,  1.00,  000,   1.10,  0.90,  0.02, -0.02,  500,  50,   0,   500,   0,  50, true  },
//	{ "IHF_GND",      "IHF_BHF",     "IHF_GND",     "       ",     "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
    { "O_BLF_DLF_N",  "IHF_BHF",     "O_BHF_BLF_N", "O_BLF_DLF_N", "O_BLS_DLF_N", "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.09,  5.50,  0.30,  0.03,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "R_BLF_DLF",    "IHF_BHF",     "O_BHF_BLF_N", "R_BLF_DLF",   "O_BLS_DLF_N", "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0e-6,   1.0e-3,    0.06,  5.50,  0.20,  0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "O_BLS_DLF_N",  "IHF_BHF",     "O_BHF_BLF_N", "R_BLF_DLF",   "O_BLS_DLF_N", "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.06,  5.50,  0.20,  0.02,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "O_BHF_DHF_N",  "IHF_BHF",     "O_BHF_DHF_N", "O_BHS_DHF_N", "R_BHS_BAB2",  "R_BLS_BAB2",   "R_BLS_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.06,  5.50,  0.20,  0.02,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "R_BHF_DHF",    "IHF_BHF",     "R_BHF_DHF",   "O_BHS_DHF_N", "R_BHS_BAB2",  "R_BLS_BAB2",   "R_BLS_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0E-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500, 500,  50, true  },
	{ "O_BHS_DHF_N",  "IHF_BHF",     "R_BHF_DHF",   "O_BHS_DHF_N", "R_BHS_BAB2",  "R_BLS_BAB2",   "R_BLS_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "R_BLF_GND",    "IHF_BHF",     "O_BHF_BLF_N", "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0E-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "O_BHF_BLF_N",  "IHF_BHF",     "O_BHF_BLF_N", "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
    { "R_BHF_BLF",    "IHF_BHF",     "R_BHF_BLF",   "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0E-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_BHF_20K",    "IHF_BHF",     "R_BHF_20K",   "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  100.0e-6,  50.0e-6,   not_used,  1.0E-6,  100.0e-6,   1.00,  5.50,  1.10,  0.90,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_BHF_200K",   "IHF_BHF",     "R_BHF_200K",  "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  10.0e-6,   5.0e-6,    not_used,  1.0E-6,   10.0e-6,   1.00,  5.50,  1.10,  0.90,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_BLS_GND",    "IHF_BHF",     "O_BHF_BLF_N", "R_BLS_BLF",   "R_BLS_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BLS_BLF",    "IHF_BHF",     "O_BHF_BLF_N", "R_BLS_BLF",   "R_BLS_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BLF_BAB1",   "IHF_BHF",     "R_BHF_BAB1",  "R_BLF_BAB1",  "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHF_BAB1",   "IHF_BHF",     "R_BHF_BAB1",  "R_BLF_BAB1",  "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHS_BHF",    "IHF_BHF",     "R_BHS_BHF",   "R_BHS_BAB2",  "R_BLS_BAB2",  "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BLS_BAB2",   "IHF_BHF",     "R_BHS_BHF",   "R_BHS_BAB2",  "R_BLS_BAB2",  "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHS_BAB2",   "IHF_BHF",     "R_BHS_BHF",   "R_BHS_BAB2",  "R_BLS_BAB2",  "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_RHF_BHF",    "IHF_BHF",     "R_RHF_BHF",   "R_RLF_BLF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM, 	 1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.12,  5.50,  0.15,  0.09,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_RLF_BLF",    "IHF_BHF",     "R_RHF_BHF",   "R_RLF_BLF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM, 	 1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.12,  5.50,  0.15,  0.09,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "O_RHS_BHS_N",  "IHF_BHF",     "R_BHS_BHF",   "O_RHS_BHS_N", "R_RLF_BLF",   "R_BLF_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM, 	 1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.32,  5.50,  0.60,  0.20,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
    { "O_RLS_BLS_N",  "IHF_BHF",     "R_RHF_BHF",   "O_RLS_BLS_N", "R_BLS_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM, 	 1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.15,  5.50,  0.25,  0.10,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
#   endif   // REGULAR_TEST_ENABLE
#   if (FAIL_TEST_ENABLE)
	// tstRelay       Connect Relays---------------------------------------------------------------------------------------------------->     Measure relays------------->    IRng Sel      			 IR         IF         VF         2ndF      3rdF       C_exp  O_exp  CHL    CLL    OHL    OLL    D0       D1     D2    D3      D4    D5    Ground         
    { "O_MHF_BHG_N",  "IHF_BHF",     "R_BHF_20K",   "R_BLF_GND",   "O_IHG_BHG_N", "O_MHF_BHG_N",  "S_RES_VMTR_N", "       ",    "       ",    "R_RLF_BLF",    "       ",      REF_RESISTOR_80_KOHM, 	 100.0e-6,  062.8e-6,  not_used,  no_force, no_force,  1.00,  000,   1.10,  0.90,  0.02, -0.02,  500,  50,   0,   500,   0,  50, true  },
#   endif   // FAIL_TEST_ENABLE
	{ "END_TST",      "IHF_BHF",     "R_BHS_BHF",   "100_RES",     "O_RLS_BLS",   "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.10,  5.50,  0.12,  0.08,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
};

RelayTestClass RelayToSduTest[] =
{
	{ "R_BHF_BAB3",   "IHF_BHF",     "R_BHF_BAB3",  "R_BLF_BAB1",  "R_BLF_GND",   "       ",     "R_BAB3_SAB3", "O_SAB1_SAB3", "R_BAB1_SAB1", "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHS_BAB4",   "IHF_BHF",     "R_BHS_BHF",   "R_BHS_BAB4",  "R_BLS_BAB2",  "R_BLS_GND",   "R_BAB4_SAB4", "O_SAB2_SAB4", "R_BAB2_SAB2", "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "END_TST",      "IHF_BHF",     "R_BHS_BHF",   "100_RES",     "O_RLS_BLS",   "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.10,  5.50,  0.12,  0.08,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
};

void 
ThCalBusRelayTask:: DCVTaskExecute()        // Used to execute a Task
{
	double			reading;
	char			comment[256];

	unsigned int	chan			= CAL_CHAN;
    unsigned int    reg_data;

	const int		AUTO_INCREMENT	= 100;

    int             test_id;

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("Cal Bus Relay Test");

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
        StringS 		name;
		unsigned int	start_slot;
		unsigned int	end_slot;
        unsigned int    sdu;

		if (!TestSlot(slot)) continue;

		sdu = 0x0FFFF;

		if (slot == FIRST_THCTL_SLOT)
		{
			start_slot 	= CAGE_1_FIRST_SLOT;
			end_slot	= CAGE_1_LAST_SLOT;
		}
		else if (slot == SECOND_THCTL_SLOT)
		{
			start_slot 	= CAGE_2_FIRST_SLOT;
			end_slot	= CAGE_2_LAST_SLOT;
		}

		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		const unsigned int segment = 2;  // THC FPGA is in bus seg 2
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
 
        name = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(slot);
        if (name != "PHX_THCTL" && name != "PHX_THCTL3")
        {
            continue;
        }

		//****************************************************************************
    	//* Check instrument availability of each slot.
		//****************************************************************************
		for (unsigned int test_slot = start_slot; test_slot <= end_slot; test_slot++)
		{
			if (UTL_SYSTEMDIAG::GetInstrumentNameForSlot(test_slot) == "PHX_SDU")
			{
				sdu = test_slot;
				break;
            }
        }

        test_id = 0;

        UTL_SYSTEMDIAG::UseNominalCalValues(slot);
        UTL_SYSTEMDIAG::InitDCSubSystem(slot);

		for (int index = 0; RelayTestMatrix[index].TestedRelay != "END_TST"; index++)
		{
			int		i;

    		// Reset DC Cal bus - Require a driver call to perform this reset
			// All relays should be under open state after reset.

			//*********************************************************************************
			// Connect all the switches, that include testing switches and measuring switches
			//*********************************************************************************
			// Connect testing path
			for (i = 0; i < 8; i++)
			{
				if (RelayTestMatrix[index].PathConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].PathConnection[i], true);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete
			}
			// Connect measure path
			for (i = 0; i < 2; i++)
			{
				if (RelayTestMatrix[index].MeasureConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].MeasureConnection[i], true);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete
			}

			//*********************************************************************************
			//* Connect load resistor
			//*********************************************************************************
			if (RelayTestMatrix[index].select != REF_RESISTOR_UNSPECIFIED)
			{
    			UTL_SYSTEMDIAG::SetReferenceResistorMux(slot, RelayTestMatrix[index].select);
			}

			//*********************************************************************************
			//* Waiting for relays to be settled down
			//*********************************************************************************
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(RelayTestMatrix[index].WaitPeriod[0]).get();
			hwc.usDelay().wait();  // wait for delay to complete

	
			//*********************************************************************************
			//* Force voltage/current
			//*********************************************************************************
			if (RelayTestMatrix[index].IRange != not_used)
			{
				UTL_SYSTEMDIAG::SetCurrentForceConfig(slot, RelayTestMatrix[index].IForce,
									RelayTestMatrix[index].IRange);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete
				UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayTestMatrix[index].IForce,
									RelayTestMatrix[index].IRange);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete
			}
			else
			{
				UTL_SYSTEMDIAG::SetVoltageForceConfig(slot, RelayTestMatrix[index].VForce, vrange);
				UTL_SYSTEMDIAG::ForceVoltageDAC(slot, RelayTestMatrix[index].VForce, vrange);
			}

			//*********************************************************************************
			//* Waiting for force voltage/current
			//*********************************************************************************
			if (RelayTestMatrix[index].WaitPeriod[1] != 0.0)
			{
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(RelayTestMatrix[index].WaitPeriod[1]).get();
				hwc.usDelay().wait();  // wait for delay to complete
			}

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the force is set right
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
            if (reg_data & TH_CSR_BSY2)
            {
                m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "DAC busy bit stays on when force is set.");
            }
#           endif

			//*********************************************************************************
			//* Measure voltage from meter when relay is closed
			//*********************************************************************************
   			g_pmu->set_measure_mode_voltage(slot, chan, vrange);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete

   			g_pmu->measure(slot, chan, &reading);

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the measurement is valid
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
            if (reg_data & TH_CSR_BSY1)
            {
                m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "ADC busy bit stays on when mreasurement is read.");
            }
#           endif

			sprintf(comment, "Testing %s relay under close state.",
										(const char *)(RelayTestMatrix[index].TestedRelay));
			m_dlog->DLog(test_id, slot, chan, reading,
							RelayTestMatrix[index].ExpectClose,
							RelayTestMatrix[index].LimitLoClose,
							RelayTestMatrix[index].LimitHiClose,
							DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
            test_id += AUTO_INCREMENT;

			//*********************************************************************************
			//* Change the force value
			//*********************************************************************************
			if (RelayTestMatrix[index].SecondForce != no_force)
			{
				if (RelayTestMatrix[index].IRange != not_used)
				{
				    UTL_SYSTEMDIAG::SetCurrentForceConfig(slot, RelayTestMatrix[index].SecondForce,
									RelayTestMatrix[index].IRange);
				    reg.setRegisterBus( regBus );
				    hwc.usDelay() |= reg.getTag(1000).get();
				    hwc.usDelay().wait();  // wait for delay to complete
					UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayTestMatrix[index].SecondForce,
									RelayTestMatrix[index].IRange);
				    reg.setRegisterBus( regBus );
				    hwc.usDelay() |= reg.getTag(1000).get();
				    hwc.usDelay().wait();  // wait for delay to complete
				}
				else
				{
				    UTL_SYSTEMDIAG::SetVoltageForceConfig(slot, RelayTestMatrix[index].SecondForce, vrange);
					UTL_SYSTEMDIAG::ForceVoltageDAC(slot, RelayTestMatrix[index].SecondForce, vrange);
				}
			
				// This waiting period is applied only when there is second force value
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(RelayTestMatrix[index].WaitPeriod[2]).get();
				hwc.usDelay().wait();  // wait for delay to complete

#               if (ADC_DAC_BUSY_CHECK)
                //*********************************************************************************
                //* Check busy bit to confirm the force is set right
                //*********************************************************************************
                reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                if (reg_data & TH_CSR_BSY2)
                {
                    m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "DAC busy bit stays on when force is set.");
                }
#               endif
			}
	
			//*********************************************************************************
			//* Open tested relay and wait for ready
			//*********************************************************************************
			UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].TestedRelay, false);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(RelayTestMatrix[index].WaitPeriod[3]).get();
			hwc.usDelay().wait();  // wait for delay to complete

			//*********************************************************************************
			//* Set the force value when relay is opened
			//*********************************************************************************
			if (RelayTestMatrix[index].ThirdForce != no_force)
			{
				if (RelayTestMatrix[index].IRange != not_used)
				{
				    UTL_SYSTEMDIAG::SetCurrentForceConfig(slot, RelayTestMatrix[index].ThirdForce,
									RelayTestMatrix[index].IRange);
				    reg.setRegisterBus( regBus );
				    hwc.usDelay() |= reg.getTag(1000).get();
				    hwc.usDelay().wait();  // wait for delay to complete
					UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayTestMatrix[index].ThirdForce,
									RelayTestMatrix[index].IRange);
				    reg.setRegisterBus( regBus );
				    hwc.usDelay() |= reg.getTag(1000).get();
				    hwc.usDelay().wait();  // wait for delay to complete
				}
				else
				{
				    UTL_SYSTEMDIAG::SetVoltageForceConfig(slot, RelayTestMatrix[index].ThirdForce, vrange);
					UTL_SYSTEMDIAG::ForceVoltageDAC(slot, RelayTestMatrix[index].ThirdForce, vrange);
				}

				// This waiting period is applied only when there is third force value
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(RelayTestMatrix[index].WaitPeriod[4]).get();
				hwc.usDelay().wait();  // wait for delay to complete

#               if (ADC_DAC_BUSY_CHECK)
                //*********************************************************************************
                //* Check busy bit to confirm the force is set right
                //*********************************************************************************
                reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                if (reg_data & TH_CSR_BSY2)
                {
                    m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "DAC busy bit stays on when force is set.");
                }
#               endif
			}
	
			//*********************************************************************************
			//* Measure voltage from meter when relay is opened
			//*********************************************************************************
   			g_pmu->set_measure_mode_voltage(slot, chan, vrange);
   			reg.setRegisterBus( regBus );
   			hwc.usDelay() |= reg.getTag(1000).get();
   			hwc.usDelay().wait();  // wait for delay to complete
   			g_pmu->measure(slot, chan, &reading);

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the measurement is valid
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
            if (reg_data & TH_CSR_BSY1)
            {
                m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "ADC busy bit stays on when mreasurement is read.");
            }
#           endif

			sprintf(comment, "Testing %s relay under open state.",
										(const char *)(RelayTestMatrix[index].TestedRelay));
			m_dlog->DLog(test_id, slot, chan, reading,
							RelayTestMatrix[index].ExpectOpen,
							RelayTestMatrix[index].LimitLoOpen,
							RelayTestMatrix[index].LimitHiOpen,
							DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
            test_id += AUTO_INCREMENT;

			//*********************************************************************************
			//* Ground the circuit to discharge  -- Close IHF_GND
			//*********************************************************************************
			if (RelayTestMatrix[index].ground)
			{
				UTL_SYSTEMDIAG::SetRelay(slot, "IHF_BHF", false);
			}
	
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(RelayTestMatrix[index].WaitPeriod[5]).get();
			hwc.usDelay().wait();  // wait for delay to complete

			//*********************************************************************************
			//* Restore all the relays
			//*********************************************************************************
			for (i = 0; i < 8; i++)
			{
				if (RelayTestMatrix[index].PathConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].PathConnection[i], false);
			}
			for (i = 0; i < 2; i++)
			{
				if (RelayTestMatrix[index].MeasureConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].MeasureConnection[i], false);
			}
			UTL_SYSTEMDIAG::SetRelay(slot, "IHF_BHF", false);

			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(RelayTestMatrix[index].WaitPeriod[0]).get();
			hwc.usDelay().wait();  // wait for delay to complete

		} // end of for (int index = 0; RelayTestMatrix[index]

		// There is no SDU exist on the current bucket
        if (sdu == 0x0FFFF) continue;

#if (1) // CWLEE: Require driver to support relays on SDU 
		for (int index = 0; RelayToSduTest[index].TestedRelay != "END_TST"; index++)
        {
         	int		i;

    		// Reset DC Cal bus - Require a driver call to perform this reset
			// All relays should be under open state after reset.

			//*********************************************************************************
			// Connect all the switches, that include testing switches and measuring switches
			//*********************************************************************************
			for (i = 0; i < 5; i++)
			{
				if (RelayToSduTest[index].PathConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].PathConnection[i], true);
			}
			for (i = 5; i < 8; i++)
			{
				if (RelayToSduTest[index].PathConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(sdu, RelayToSduTest[index].PathConnection[i], true);
			}
			// Connect measure path
			for (i = 0; i < 2; i++)
			{
				if (RelayToSduTest[index].MeasureConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].MeasureConnection[i], true);
			}

			UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayToSduTest[index].IForce,
									RelayToSduTest[index].IRange);

      		//*********************************************************************************
			//* Waiting for force voltage/current
			//*********************************************************************************
			if (RelayToSduTest[index].WaitPeriod[1] != 0.0)
			{
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(RelayToSduTest[index].WaitPeriod[1]).get();
				hwc.usDelay().wait();  // wait for delay to complete

			}
	
#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the force is set right
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
            if (reg_data & TH_CSR_BSY2)
            {
                m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "DAC busy bit stays on when force is set.");
            }
#           endif

			//*********************************************************************************
			//* Measure voltage from meter when relay is closed
			//*********************************************************************************
   			g_pmu->set_measure_mode_voltage(slot, chan, vrange);
   			g_pmu->measure(slot, chan, &reading);

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the measurement is valid
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0); 
            if (reg_data & TH_CSR_BSY1)
            {
                m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "ADC busy bit stays on when mreasurement is read.");
            }
#           endif

			sprintf(comment, "Testing %s relay under close state.",
										(const char *)(RelayToSduTest[index].TestedRelay));
			m_dlog->DLog(test_id, slot, chan, reading,
							RelayToSduTest[index].ExpectClose,
							RelayToSduTest[index].LimitLoClose,
							RelayToSduTest[index].LimitHiClose,
							DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
            test_id += AUTO_INCREMENT;

			//*********************************************************************************
			//* Change the force value
			//*********************************************************************************
			if (RelayToSduTest[index].SecondForce != no_force)
			{
				UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayToSduTest[index].SecondForce,
									RelayToSduTest[index].IRange);
			
				// This waiting period is applied only when there is second force value
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(RelayToSduTest[index].WaitPeriod[2]).get();
				hwc.usDelay().wait();  // wait for delay to complete


#               if (ADC_DAC_BUSY_CHECK)
                //*********************************************************************************
                //* Check busy bit to confirm the force is set right
                //*********************************************************************************
                reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                if (reg_data & TH_CSR_BSY2)
                {
                    m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "DAC busy bit stays on when force is set.");
                }
#               endif
			}
	
			//*********************************************************************************
			//* Open tested relay and wait for ready
			//*********************************************************************************
			UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].TestedRelay, false);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(RelayToSduTest[index].WaitPeriod[3]).get();
			hwc.usDelay().wait();  // wait for delay to complete


			//*********************************************************************************
			//* Set the force value when relay is opened
			//*********************************************************************************
			if (RelayToSduTest[index].ThirdForce != no_force)
			{
				UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayToSduTest[index].ThirdForce,
									RelayToSduTest[index].IRange);

				// This waiting period is applied only when there is third force value
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(RelayToSduTest[index].WaitPeriod[4]).get();
				hwc.usDelay().wait();  // wait for delay to complete

#               if (ADC_DAC_BUSY_CHECK)
                //*********************************************************************************
                //* Check busy bit to confirm the force is set right
                //*********************************************************************************
                reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                if (reg_data & TH_CSR_BSY2)
                {
                    m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "DAC busy bit stays on when force is set.");
                }
#               endif
			}
	
			//*********************************************************************************
			//* Measure voltage from meter when relay is opened
			//*********************************************************************************
   			g_pmu->set_measure_mode_voltage(slot, chan, vrange);
   			g_pmu->measure(slot, chan, &reading);

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the measurement is valid
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
            if (reg_data & TH_CSR_BSY1)
            {
                m_dlog->DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "ADC busy bit stays on when mreasurement is read.");
            }
#           endif

			sprintf(comment, "Testing %s relay under open state.",
										(const char *)(RelayToSduTest[index].TestedRelay));
			m_dlog->DLog(test_id, slot, chan, reading,
							RelayToSduTest[index].ExpectOpen,
							RelayToSduTest[index].LimitLoOpen,
							RelayToSduTest[index].LimitHiOpen,
							DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
            test_id += AUTO_INCREMENT;

			//*********************************************************************************
			//* Ground the circuit to discharge  -- Close IHF_GND
			//*********************************************************************************
			if (RelayToSduTest[index].ground)
			{
				UTL_SYSTEMDIAG::SetRelay(slot, "IHF_BHF", false);
			}
	
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(RelayToSduTest[index].WaitPeriod[5]).get();
			hwc.usDelay().wait();  // wait for delay to complete

			//*********************************************************************************
			//* Restore all the relays
			//*********************************************************************************
			for (i = 0; i < 5; i++)
			{
				if (RelayToSduTest[index].PathConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].PathConnection[i], false);
			}
			for (i = 5; i < 8; i++)
			{
				if (RelayToSduTest[index].PathConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(sdu, RelayToSduTest[index].PathConnection[i], false);
			}
			// Connect measure path
			for (i = 0; i < 2; i++)
			{
				if (RelayToSduTest[index].MeasureConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].MeasureConnection[i], false);
			}

			UTL_SYSTEMDIAG::SetRelay(slot, "IHF_BHF", true);

			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(RelayToSduTest[index].WaitPeriod[0]).get();
			hwc.usDelay().wait();  // wait for delay to complete


        }   // end of for (int index = 0; RelayToSduTest[index]
#endif
	
   UTL_SYSTEMDIAG::InitDCSubSystem(slot);
	} // end of slot for loop

} // end ThCalBusRelayTask::DCVTaskExecute()
