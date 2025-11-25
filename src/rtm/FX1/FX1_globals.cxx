/*
 * this file is intended to hold global values that change per tester type
 */

/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	FX1_globals.cxx - Most of the tester specific global variables for the sur_main process.

	Created: Bill Brune 9/2004

        Note: All global non-class variables in C++ have local scope (by default)
              and hence they need to be defined "extern" explicitly.

 ***************************************************************************/

/* Global variables available in all phases. (EV_LIB, EXEC_LIB, TPA, TPA_SIM, ...) */
#include <tester_config.h>
#include "include/Vx6_AttrTable.hxx"

extern double const EVr_DNT_MARKER_LSB      = 19.53125e-12;
extern double const EVr_DNT_MARKER_HALF_LSB = (EVr_DNT_MARKER_LSB / 2);
extern double const EVr_DNT_MarkerMulti     = (1 / EVr_DNT_MARKER_LSB);
extern double const EVr_DNT_PERIOD_LSB      = 19.53125e-12;
extern double const EVr_DNT_PERIOD_HALF_LSB = (EVr_DNT_PERIOD_LSB / 2);
extern double const EVr_DNT_PeriodMulti     = (1 / EVr_DNT_PERIOD_LSB);
extern double const EVr_DNT_TG_RETRIGGER    = 3.75e-9;
extern double const EVr_DNT_MIN_PULSE_WIDTH = 1000e-12;
extern double const EVr_DNT_LIM_TSPERIOD_LO = 5.0e-9;
extern double const EVr_DNT_LIM_TSPERIOD_HI = 5.24288e-3;
extern double const NUM_BASE_TICKS          = 8.0;
extern double const EVr_DNT_PERIOD_OFFSET   = 5.0e-9;    /* BasePeriod (625ps) * NUM_BASE_TICKS (8) */
extern const double EVt_TVAL_DRIVE_RETRIGGER_SPEC   = 8.0;
extern const double EVt_TVAL_COMPARE_RETRIGGER_SPEC_FX1 = 8.8;
extern const double EVt_TVAL_COMPARE_RETRIGGER_SPEC_FX2 = 8.0;
extern const double EVt_TVAL_DRIVE_PW_SPEC          = 1.0e-9;
extern const double EVt_TVAL_SE_DRIVE_RETRIGGER_SPEC   = 6.0;  // Same Event Drive Retrigger Spec 
extern const double EVt_TVAL_SE_COMPARE_RETRIGGER_SPEC_FX1 = 8.0;  // Same Event Compare Retrigger spec
extern const double EVt_TVAL_SE_COMPARE_RETRIGGER_SPEC_FX2 = 6.0;  // Same Event Compare Retrigger spec
extern const double EVt_TVAL_COMPARE_PW_SPEC        = 0.0;
extern const double EVt_TVAL_COMPARE_WIN_PW_SPEC    = 1.0e-9;
extern const double EVt_TVAL_MIN_EMR_SPEC    = 5.098e-6;

extern const double MIN_SVM_PERIOD = 10.0e-9;  
extern const double MIN_DVM_PERIOD = 5.0e-9;  
extern const double MIN_C0_PERIOD = 5.0e-9;  
extern const double MIN_A0_PERIOD = 30.3e-9; // Max rate of synch bus clock is 33MHz  
extern float  const EV_MAX_FREQ_LIM         = 300e6;          
extern float  const EV_MIN_FREQ_LIM         = 10.0;     
extern float  const EV_MIN_FREQ_GATETIME    = 10.0e-6;     
extern double const WFC_NUM_TICKS           = 8.0;
extern double const EVw_RESOLUTION          = 5.0e-9;
extern const char * const EVw_MAX_RESO_STR	 = "5000pS";
extern double const EVw_MAX_RESO		 = 5.0e-9;


#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) ||  defined(PHASE_TPA_SIM)
/* Global variables used by EV_LIB, EXEC_LIB, TPA and TPA_SIM only should be defined here */
#endif

extern const board_range PEPPMUFI_range[8] = {
  { 0, 5  },                    // EVb_PECFX range
  { 5, 9  },                    // EVb_PECFXHV range
  { 9, 14 },                    // EVb_PECHS
  { 9, 14 }                     // EVb_PECHD
};

extern const board_range PEPMEM_range[8] = {
  { 0,  6  },                      // EVb_PECFX range
  { 7,  12 },                      // EVb_PECFXHV range
  { 12, 18 },                      // EVb_PECHS
  { 12, 18 }                       // EVb_PECHD
};

extern int ev_GetMaxTesterPin(){ return (MAX_TESTER_PINS);};

//extern int GetRegisterRangeStart (reg_names, int);
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB)
/* Global variables used by EV_LIB and EXEC_LIB only should be defined here */

#include <Vx6_Attr.hxx>

/*-------------------------------------------
        variables/constants for EV_LIB/EXEC_LIB
        to support corresponding info from
        rdbu generated files
--------------------------------------------*/

/*-------------------------------------------
	Attributes
  -------------------------------------------*/
Vx6_AttrTable                 Vx6_Attr::AttributeTable;
Vx6_AttrTable::Vx6_Attr_Data *Vx6_AttrTable::TableData = NULL;
int                           Vx6_AttrTable::DestinationNumFields[AttrLast];
AttrFieldIndex*               Vx6_AttrTable::DestinationFields[AttrLast];
AttrFieldIndex                Vx6_AttrTable::LastFieldIndex = 0;
char DRIVE_XTABLE[] =         "Fx1_Drive_Trans.flex";
char COMPARE_XTABLE[]=        "Fx1_Cmp_Trans.flex";

/*-------------------------------------------
 EVP_ExecModeIterator - num exec modes
  -------------------------------------------*/
// Temporary NumExecModes in VX4 will be 14 when the Translation
// based MultiState patterns is implemented.
int EVP_ExecModeIterator::NumExecModes = EVP_END_EXECUTE_MODE;


#endif

#if  defined(PHASE_TPA_SIM)
/* Global variables used by TPA and TPA_SIM only should be defined here */
// #define EV_PEPMEM_MAX_INDEX 6
// #define EV_PEPPMUFI_MAX_INDEX 5

#endif
