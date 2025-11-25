/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	globals.c - Most of the global variables for the sur_main process.

	Created: Don Organ, October 10, 1989


	History:
	 6-23-93  vas  Revised ifdef DS/MM for multiple TPAs to be D100/D50/MM
	 6-24-93  vas  Revised #ifdef for single/multiple TPA fifos
	 4- 4-94  vas  Added new Tester Resource Limits
	10-27-94   VG  Added initializers for mids so MethodTool can live again.
	10-30-96  vas  Added Foreman restart flag
	12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
	 8- 1-97  MWS  Remove `#ifdef S_TPA #else' code.  Remove unneeded S_TPA #defines.
	 8-15-97  jcp  Added ev_foreman_initeim_done flag.
	11- 3-97  jfa  Added Frequency Etic support.
	11- 5-97  vas  Added initialization of EVe_PatternLoad::TriggerSet (SPR LTXtr13916)
	 4-14-98  vas  Added initialization of EVe_Capacitance::TriggerSet (SPR LTXtr05919)
         8-10-98  jcp  Added initialization of TestProg::EVXStateNotificationPtr.
	11-20-98  vas  Added initialization of EVe_VXControl::TriggerSet (SPR LTXun01304)
        12-10-98  rst  Remove all the initialization of <etic_class>::TriggerSet
                       since it is being added as part of the ETIC_DEFINITION
                       macro.
        12-10-98  rst  Move "tr_float_t EVt_simulated_user_result" from
                       /vobs/src/exec/test_methods/tm_globals.cxx because most
                       of the etic is using this as a global variable.  So it
                       should not be in tm_globals.cxx. 
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.
	 4-25-00  vas  Revised for VX500 PatternLoad (SPR LTXun10606)
	 7-27-00  vas  Added EVe_PpmuSearch (SPR LTXun12372)
	12-19-02  vas  Deleted obsolete ASPUHR (SPR LTXun23525)
	 6-06-02  alexk Added ev_MinorId:NIL to EV_LIB to resolve error in
		        WorkShop6 debug build
	9-27-04   BB  split out the tester specific stuff to tester specific files in subdirectories

 ***************************************************************************/
 /* 
  ***********************************************************************************************************
  *  NOTE:
  *
  *  PLEASE ADD new tester specific globals to the appropriate tester specific file in the tester
  *  specific subdirectory.  For Example a new VX6 global would be defined ONLY in VX6_files/VX6_globals.cxx
  *
  ***********************************************************************************************************
  */
#include <stdio.h>
#include <X11/Xlib.h>
#include <Int.hxx>
#include <ev_datalog.hxx>
#include <EVRegExpr.hxx>
#include <Plot.hxx>
#include <tester_struct.h>
#include <tpa_struct.h>
#include <WhereStack.hxx>
#include <Vcfid.hxx>
#include <stack>

#include <PatternGroupSupport.hxx>

#include <gpib.hxx>
#include <TimeStamp.hxx>


#if defined(PHASE_EXEC_LIB)
#include <EVO_Search.hxx>
#include <etic/EVe_Sites.hxx>
//#include <etic/EVe_AspuHRGain.hxx>
#include <string.h>
#endif

/*-------------------------------------------
	Global Data
  -------------------------------------------*/

tr_rtm_c sur_main_rtm;
 
EV_TestProg *current_test_program = NULL;

int16 my_sender_id = 1;
int16 my_command_id = 1;
int16 sender_id = 1;
int16 command_id = 1;
int ev_tpas_selected_Mnum = 1;
int ev_process_id = 0;  // Stores the process id of this process. Used to
                        // distinguish between being in a child process (via
                        // vfork()), and being in the parent process.

shmem_struct *tr_sp = NULL;	       /* shared memory pointer, allocated here - for use
				          everywhere in this test process. */
//ev_StatementIdData *ev_sid_ptr = NULL;  // moved this to tr_debug.cxx because this file is only built in EV and EXEC
tester_struct *ev_ts = NULL;


int msg_key = 0;    /* msg queue key for each process */
int32 *tr_strobe_array = NULL;


struct tpa_struct tr_tpa[MAX_TPA];     /* The FIFOs, etc. */

fifo_ptr global_tc_to_tpa_fifo;	       /* The Global FIFOs to the TPA */
fifo_ptr micro_fifo;	       	       /* The micro FIFOs to the TPA */
fifo_ptr orig_global_tc_to_tpa_fifo;
fifo_ptr orig_break_pt_fifo;
fifo_ptr alternate_global_tc_to_tpa_fifo;
unsigned32 START_FIFO_AREA = MAX_PROGRAM_ADDRESS;
int evIsSparcTPA = 0;
int * volatile ev_TPA_pause_flag = NULL;

 /* X Window system globals. */
Display *DisplayP = NULL;
Window WindowID;


 /* The following are flags that are available to SW regression tests to determine how they are
    being run. For example, a single test program could be written that performs I/O during
    interactive testing but suppresses this during normal testing. This program could use the
    tr_sw_test_interactive to determine whether to perform the I/O tests. */

int tr_sw_test_interactive = 0;
int tr_sw_test_simulator = 0;
int tr_sw_test_tester = 0;
int tr_sw_test_trace = 0;	       /* If set, then test routines should print status messages
				          to the standard output. */
int tr_error_count = 0;         /* Used in regression tests to determine how many
                                   times error_handler was called.  This counter
                                   is increment everytime tr_error_handler is 
                                   invoked. */
boolean tr_suppress_errors = FALSE;	/* Used in regression tests. Allows a test program
					to turn off the output of the error processor (for
					example, when an error is expected). */


char *tr_program_name = NULL;              /* Will hold argv[0] */
int tr_sw_test_vmemory = 0;
int tr_sw_test_keep_shmem = ( getenv( "KEEP_SHMEM" ) ? 1 : 0 );

/* given a string it will say if it is all blanks. a NULL
   pointer does not count as a blank string and must be checked
   separately 
*/

EVRegExpr EV_BlankString("[ \t]*");		
										
EV_WFTid EV_NullWFTid (-1);
EV_Pgid EV_NullPgid (-1);
const EV_Pgid EV_Pgid::NIL(-1);
EV_WFTNameId EV_NullWFTName (-1);
EVW_WFCEventData WF_null_event;
EVP_BaseID EVP_NullBaseID;
EV_WFFid EV_NullWFFid (EV_INVALID_WFFID);

ev_multi_boolean EVf_EOT_Status;
ev_multi_int32 EVf_EOT_SoftBin;
ev_multi_int32 EVf_EOT_HardBin;
ev_multi_int32 EVf_EOT_Serial;

int utl_system_defined_unit_scale = 10;  // cannot be zero to start
unsigned int utl_user_unit_scale_tc = 0;
std::map<std::string, std::pair<UTL_UserDefinedUnit *, int> > utl_user_unit_cache;

boolean foreman_restart_flag = FALSE;  // Foreman process being restarted
boolean ev_foreman_initeim_done = FALSE; // flag for foreman to determine if
         // EIMs have been initialized.

/*************************************************************************
	STATIC MEMBER INITIALIZATIONS FOR CLASSES IN THE SHARED LIBRARY
 *************************************************************************/

/*-------------------------------------------
	WindowNotify
  -------------------------------------------*/
WN_list_type *		WindowNotify::queue_ptr		= NULL;
int			WindowNotify::queue_length	= 0;
int			WindowNotify::queue_entries	= 0;
boolean			WindowNotify::block_notify_flag = FALSE;


/*-------------------------------------------
	Expr
  -------------------------------------------*/
int			Expr::mark_count   = 0;
int			Expr::mark_nesting = 0;
ev_SiteNumber		Expr::DisplaySite  = 1;
ev_ExprDisplayMode	Expr::DisplayMode  = ev_ShowExpr;
const ExprValueType     ExprValueType::NIL;
boolean                 Expr::CheckNonVariableExprs = FALSE;

/*-------------------------------------------
	ExprType
  -------------------------------------------*/
const ExprType          ExprType::NIL;
int			ExprType::initialized                             = 0;
const char		ExprType::NO_UNIT_MASK                            = 0x00;
const char		ExprType::CONVERT_ALWAYS_MASK                     = 0x01;
const char		ExprType::CONVERT_WHEN_PRIMITIVE_MASK             = 0x02;
const char		ExprType::CONVERT_AND_REQUIRE_PRIMITIVE_MASK      = 0x04;
const char		ExprType::UNIT_INTERNAL_ONLY_MASK                 = 0x08;
const char		ExprType::FOR_PUBLIC_UNIT_NAMES                   = 0x10;
char *		        ExprType::UnitNames[MAX_NO_OF_UNITS+2] = {NULL};
char *		        ExprType::FloatUnitNames[MAX_NO_OF_UNITS+2] = {NULL};
short			ExprType::simple_unit_index[MAX_NO_OF_EXPONENTS] = {0};

ExprType::ExprUnits ExprType::exprUnits[MAX_NO_OF_UNITS] = {
// @(#) 4/24/94 8.3 expr_units.init LTX
// Created: Don Organ, February 9, 1990
//
// This file defines the physical units the may be used with constants
// in the expression processor. For example, the constant 2V means 2 volts
// to us, but the expression processor uses the following table to determine
// what a V is. All physical units are viewed as a series of exponents for
// each of several fundamental and orthogonal physical units. When units are
// represented as exponents, the multiplication of two differing units is
// simply the addition of their exponents. Thus, multiplication of two
// different units can result in a third unit (V = IR). The number of
// columns is the number of fundamental physical units being supported
// (there is a #define constant elsewhere in the software that places
// an upper limit on the number of columns). Each row gives a unit name
// to a combination of exponents. For example, amperes is really
// coulombs per second. Thus, any entry that has a 1 for coulombs and
// -1 for second, will be understood by this system as being amperes.
// This table is used for input and output. On input, the unit name
// (i.e. the V in 2V) is searched for in the names column. When found,
// the corresponding exponents are used. For output, the reverse happens,
// a set of exponents are known, as search is made to find a match, then
// the corresponding name is used. 
// 
// D. Snitily 5/97:
// There use to be a requirement that all names begin with an upper case letter, 
// and any subsequent letters were lower case. When we needed to add 's' as an
// alternate way to specify seconds (in order to be STIL compliant) this requirement
// had to be dropped. In order to make sure that unit names of different lengths
// that begin with the same sequence of letters are resolved properly, the
// table below was rearranged so that the longer names appear first.
// Hence V2 is before V, A2 is before A, and Hz is before H.
//
// D. Snitily 1/98:
// Mask is used to determine which if any type conversions should be done
// to the unit speicifed in that row. The mask should be used only in rows 
// that have a 1 in one column and zeros in all the others. 
// These values are compared internally with the static mask variables
// defined in the ExprType class and need to be kept consistent with
// those definitions.
//  0000  - None
//  0001  - If this bit is set, then that portion of the unit is always converted.
//          even if it is combined with other units. Note that what type they
//          convert to may vary depending on if the unit is primitive.
//          E.g. convert dBV to volts, 
//               normalize % (convert to EXPR_RATIO if primitive, else n_ratio)
//  0010  - If the unit is primitive and an exact match, then it is converted.
//          It is ok for this unit to be combined with other units, in which
//          case it is not converted.
//          E.g. used to convert primitive dB to EXPR_DB
//  0100  - If this bit is set, then it is converted to another type.
//          Also restricts this unit such that it MAY NOT be combined with other types.
//          E.g. used to convert dBV, dBmV etc. to ??
//  1000  - This bit indicates that this unit is for internal use only.
//          E.g. n_ratio is used after a %,ppm,etc have been normalized
// 10000  - This bit indicates that this unit should be included in the public
//          UnitNames list.
//
//unit	Mask	 Q  V  S  C  M  Inch  Deg Rad dB  %  ppm  octave  decade  Bits  LSB  FS  %FS dBV  dBmV  dBuV  dBm  dBrnC0  dBm0p  dBm0C  dBm0  dBc  dBC  n_ratio  n_angle
{"V2", 0x0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"V", 0x10, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"A2", 0x0, 2, 0, -2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"A", 0x10, 1, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

{"Deg", 0x11, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"Rad", 0x11, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

{"Ohm", 0x10, -1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"R", 0x0, -1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"W", 0x10, 1, 1, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"S2", 0x0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"s", 0x10, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"S", 0x0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"Hz", 0x10, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"H", 0x10, -1, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"Cel", 0x10, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"C", 0x10, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"Meter", 0x10, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"Q", 0x10, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"J", 0x10, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"Inch", 0x10, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

{"dBrnC0", 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
{"dBm0p", 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
{"dBm0C", 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
{"dBm0", 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
{"dBc", 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
{"dBC", 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0},

{"dBV", 0x14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"dBmV", 0x14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"dBuV", 0x14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"dBm", 0x14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},

{"dB", 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

{"%FS", 0x11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"%", 0x14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"ppm", 0x14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

{"octave", 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"decade", 0x12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

{"Bits", 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"LSB", 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{"FS", 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

{"F", 0x10, 1, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

{"n_ratio", 0x08, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
{"n_angle", 0x08, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
{0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}    // Delimit the array
};


/*-------------------------------------------
	shmem_struct
  -------------------------------------------*/
int			shmem_struct::Lghost_pid_index	= 0;


/*-------------------------------------------
	BaseSharedObject
  -------------------------------------------*/

const int		BaseSharedObject::indent_step	= 4;


/*-------------------------------------------
	Int
  -------------------------------------------*/
const int		EV_Int::Default = 0;



/*-------------------------------------------
	EVO_Plot
  -------------------------------------------*/
EVO_Plot* EVO_Plot::LastSinglePoint = NULL;

/*-------------------------------------------
	EV_Buf
  -------------------------------------------*/

/*-------------------------------------------
	GPIB
  -------------------------------------------*/
eVt_gpib *PTSGpib = NULL;
eVt_gpib *PTSGpib_2 = NULL;



/*-------------------------------------------
	TIPattern
  -------------------------------------------*/

/*-------------------------------------------
	PatternLV
  -------------------------------------------*/
MicroInstParser*    PatternLV::MicroInstParserArray[UTL_END_PATTERN_CONTENT_TYPES] = {NULL};
std::stack<LoopRefData> MicroInstParser::loopCheck;

int                 PatternLV::VerboseTransValidate = FALSE;
int                 PatternLV::TriggerInstrLine = -1;
EVP_PatternGroup*   PatternLV::cache_pg_ptr = NULL;
PatternErrorObject* PatternLV::cache_error_ptr = NULL;
char**              PatternLV::CellIdToAlias = NULL;
char**              PatternLV::CellIdToColor = NULL;
int                 PatternLV:: CachedCommentVectorNum = -1;
VectorCommentData*  PatternLV::CachedComment = NULL;
int                 PatternLV::ArtSegmentTest = FALSE;
int                 PatternEvoXref::Incrementer = 1;

VirtVPtrArray       MicroInstParser::code_tables(4,4);
EV_Cpgid            PatternLV::ActiveCpgid(-1);

/*-------------------------------------------
	GCellID
  -------------------------------------------*/
int EVP_GCellID::cache_enabled = FALSE;
EVP_IDLookupTable* EVP_GCellID::lookup_table = NULL;

/*-------------------------------------------
	AliasGroupID
  -------------------------------------------*/
int EVP_AliasGroupID::cache_enabled = FALSE;
EVP_IDLookupTable* EVP_AliasGroupID::lookup_table = NULL;

/*-------------------------------------------
	IdGWID
  -------------------------------------------*/
int EVP_IdGWID::cache_enabled = FALSE;
EVP_IDLookupTable* EVP_IdGWID::gwid_lookup_table = NULL;

/*-------------------------------------------
	VectorID
  -------------------------------------------*/
int EVP_VectorID::cache_enabled = FALSE;
EVP_IDLookupTable* EVP_VectorID::lookup_table = NULL;

/*-------------------------------------------
	PatRefReqTable
  -------------------------------------------*/
int EVP_PatRefReqTable::Cache = FALSE;

/*-------------------------------------------
        EVO_CalId
  -------------------------------------------*/
 
const int EVO_CalId::StandardCalId = 0;

/*-------------------------------------------
        EVD_StateMachine
  -------------------------------------------*/
const EVD_StateDataId EVD_StateMachine::ErrId = INT_MIN;

/*--------------------------------------------
        Ghost io
  --------------------------------------------*/
int output_pid = 0;


/*-------------------------------------------
        evm_FundementalMid
  -------------------------------------------*/

#if defined(PHASE_EXEC_LIB)
int			evm_FundementalMid::MidIndex = 0;
evm_FundementalMid*	evm_FundementalMid::MidTable[NUM_OF_MIDS];
EVO_SearchExecFunction EVO_Search::ExecFunction = NULL;
#endif

/*-------------------------------------------
        TimeStamp
  -------------------------------------------*/
int		ev_TimeStamp::nest_level = 0;
ev_TimeStamp*	ev_TimeStamp::table = NULL;
int		ev_TimeStamp::table_index = 0;
int		ev_TimeStamp::master_index = 0;

/*-------------------------------------------
        StoredState
  -------------------------------------------*/
unsigned32 ev_StoredStateId::StoredStateId_Transaction = 0;

/*-------------------------------------------
        SiteInfo
  -------------------------------------------*/
ev_SiteNumber ev_SiteInfo::InfoBuff[SiteInfoBuffSize];
int ev_SiteInfo::IBPtr = 0;

/*-------------------------------------------
        Flow
  -------------------------------------------*/
#if defined(PHASE_EXEC_LIB)
boolean EVO_Flow::DoingUsrCal = FALSE;
#endif
int EVO_Flow::NumPSeqConvertedToAutobase = 0;
EVX_CONVERT_USER_MODE EVO_Flow::ConvertUserMode = EVX_CONVERT_PERIOD_ADDERS;

/*-------------------------------------------
        Etic
  -------------------------------------------*/
#if defined(PHASE_EXEC_LIB)
// Move from /vobs/src/exec/test_methods/tm_globals.cxx because most of the etic
// is using this as a global variable.  So it should not be in tm_globals.cxx.
tr_float_t     EVt_simulated_user_result = 0.0;

#endif

/*-------------------------------------------
		Tester Resource Limits
  -------------------------------------------*/

extern const int ev_max_tester_pins_per_tpa = PINS_PER_TPA;
int MAX_TESTER_PINS = 1024;
int  Config_Pins = 1024;
extern const int ev_max_pins = MAX_PINS;
extern const int ev_max_tpa = MAX_TPA;
extern const int ev_max_test_heads = MAX_TEST_HEAD;
extern const int ev_max_dps_per_tpa = DPS_PER_TPA;
extern const int ev_max_dps = MAX_DPS;
extern const int ev_max_cbits_per_tpa = CBITS_PER_TPA;
boolean evC_VX5_TESTER = FALSE;
 

//
// static initialzation for EV_Plid
//
const EV_Plid EV_Plid::NULL_PLID(-1) ;

/*-------------------------------------------
        ev_BaseWhereStack
  -------------------------------------------*/

ev_BaseWhereStack **ev_BaseWhereStack::Stack = NULL;
int ev_BaseWhereStack::StackPtr = 0;
int ev_BaseWhereStack::AllocDepth = 0;

/*--------------------------------------------
        EVO_Test
  -------------------------------------------*/

BaseSharedObject* EVO_Test::ActiveFlowNode = NULL;
ev_multi_float EVO_Flow::EffectiveTime     = float(0.0);

/*-------------------------------------------
       evz_ZipperTable
---------------------------------------------*/

//evz_ZipperIndex evz_ZipperTable::ActiveZid = 0; 

//
// static initialization for EVO_Coord
//
const EVO_Coord EVO_Coord::Origin(0,0,0,0,0,0,0,0,0,0);
const EVO_Coord EVO_Coord::Unit(1,1,1,1,1,1,1,1,1,1);

/*-------------------------------------------
       midz  - 10-27-94 VG
---------------------------------------------*/
#include <UFMid.hxx>

extern evm_BaseUFMethod::UFfunction_names_struct UFfunc_names[];
extern evm_BaseTestMethod::TMfunction_names_struct TMfunc_names[]; 
extern evm_BaseExtIntfMethod::EIfunction_names_struct EIfunc_names[];
extern evm_BaseDlogMethod::function_names_struct DLfunc_names[];

evm_BaseUFMethod::UFfunction_names_struct *evm_BaseUFMethod::function_names = &UFfunc_names[0];
evm_BaseTestMethod::TMfunction_names_struct *evm_BaseTestMethod::function_names = &TMfunc_names[0];
evm_BaseExtIntfMethod::EIfunction_names_struct *evm_BaseExtIntfMethod::function_names = &EIfunc_names[0];
evm_BaseDlogMethod::function_names_struct *evm_BaseDlogMethod::function_names = &DLfunc_names[0];

evm_BaseTestMethod::EVt_MethodStages evm_BaseTestMethod::current_stage = evm_BaseTestMethod::EVt_PRE_SETUP;

/*-------------------------------------------
         Calibration
---------------------------------------------*/
const char* const EVO_Calibration::StandardCalObjectName = "StandardCalObject";
const char* const EVO_Calibration::CalIDExprName = "CalID";
const char* const EVO_Calibration::LocalCalIDExprName = "LocalCalID";
const char* const EVO_Calibration::CalMethodTypeName = "CalMethod:";
const char* const EVO_Calibration::CalModeTypeName = "CalMode:";
const char* const EVO_Calibration::CalFileExprName = "CalFileName";
/*-------------------------------------------
         TestProgData
---------------------------------------------*/
const char* const EVO_TestProgData::CalMethodName = "CalMethod";
const char* const EVO_TestProgData::TestProgDataName = "TestProgData";

#if defined(PHASE_EXEC_LIB)
/* EPIF */
#include <epif_command.hxx>
boolean eV_epif_command::epif_command_initialized = ev_False;
eVt_epif_cmd_data_ptr eV_epif_command::command_data = NULL;
#endif

const EV_WFTid EV_WFTid::NIL;
const EV_Vcfid EV_Vcfid::NIL;
const EV_VcfNameId EV_VcfNameId::NIL;
 
/******************************************
        TestProg
******************************************/
GenerateStateNotification * EV_TestProg::EVXStateNotificationPtr = NULL;
TestheadConnection        * EV_TestProg::EVXTestheadConnectionPtr = NULL;
ProgramControl            * EV_TestProg::EVXProgramControlPtr = NULL;
const ev_SegmentExecModes EV_TestProg::InvalidSegmentExecModes (EVP_END_EXECUTE_MODE);


/*************************************************
  	Pattern Validate Stuff
	******************************************/

// Define a global to keep track of Pattern Id's that have gone thru
// ProcessCPMMicroInstr.  The global is initialized back at the calling functions.

VIntArray *evH_PatternIdArray = NULL;

// Non-shared memory ILQA flag for LTE, used for performance
bool IsILQARunning = false;
// Non-shared memory 100% QA flag for LTE, used for performance
bool Is100PCQARunning = false;
#if defined(PHASE_EXEC_LIB)
const ev_MinorId ev_MinorId::NIL = -1;
#elif defined(TPA)
ev_MinorId ev_MinorId::NIL = -1;
#endif

