#if !defined(PRIMITIVES_H)
#define PRIMITIVES_H

/***************************************************************************

	/tmp_mnt/net/ausp3/bl8/sar/include/s.primitives.h

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	Header file for the Trillium primitives.

	Created: Don Organ, October 6, 1988

	History:
	  3-14-90 .MED.	Changed doubles to floats on HWP routines and removed
			declarations of tr_write_b_nc and tr_read_b_nc.
	  4-12-90 .MED. Changed include tr_reg_names.h to register_names.h.
          9-16-93 .Neela Modified to build with C files changed to C++.
          9-09-97 .Niro  Overloaded function evR_get_float(...) for taking
                         (char *) argument as unit code. (SPR : LTXtr08276)

          3/15/04 rrvt  Removed the functions "CheckBuffLimit" and "err_cleanup".

 ***************************************************************************/

#if defined(__cplusplus)
#include <c_varieties.h>
#endif

#include <ccxx4_compat.hxx>

#if !defined(EV_DO_PROTOTYPES)
#if defined( __STDC__) || defined(__cplusplus)
#define EV_DO_PROTOTYPES 1
#else
#define EV_DO_PROTOTYPES 0
#endif
#endif

/* this is to make sure default arguments can be used in a mix environment */
#if defined(__cplusplus)
#define DEFAULT_ARGS( val ) = val
#else
#define DEFAULT_ARGS( val )
#endif


#if defined(__cplusplus)
#define C_LINKAGE extern "C"
#else
#define C_LINKAGE
#endif

#ifdef __cplusplus
#include <string>
#endif

#include <stdio.h>
#include <tr_typedefs.h>
#include <statement_id.h>
#include <string_typedefs.hxx>
 /* STAND_ALONE indicates to compile independent of the Trillium software system. */
#if !defined(STAND_ALONE)

#include <tr_magic.h>
#include <shmem_struct.h>

#if !defined(TPA)
#if defined(c_plusplus) || defined(__STDC__)
#if !defined(TR_ERROR_HANDLER_H)
#include <tr_error_handler.h>
#endif
#endif /* defined c_plusplus || __STDC__ */
#else /* TPA */
#if !defined(TR_ERROR_HANDLER_C_H)
#include <tr_error_handler_c.h>
#endif
#endif /* TPA */

//#if defined(__cplusplus) || defined(c_plusplus)
inline const char* BooleanName(boolean value)	{ return value ? "TRUE" : "FALSE"; }
boolean ev_DumpEnable ( FILE* fout, const char*, const char*, const char*);

ev_type ev_GetType(const char *typestr);
const char *ev_GetTypeStr(ev_type);
const char *ev_GetAsciiTypeStr(ev_type);

//#endif
#endif /* STAND_ALONE */

// Export the ev_Indent function for TMSs
//#if defined(TMS) && ( defined(__cplusplus) || defined(c_plusplus) )
//#include <stdio.h>
#include <stdlib.h>
//#include <tr_typedefs.h>

//#endif
const char* ev_Indent (int indent);

#define PID_FILE "/tmp/ev_pid_XXXXXX"

#define MAX_VALUE_CLIP 65535
#define CLIP_MAX_VALUE(a) (a  > MAX_VALUE_CLIP)? MAX_VALUE_CLIP : a


/*************************************************************************
	One of the definitions in the Webster Dictionary for primitive is
	"not derived." The Trillium software primitives appear to Trillium
	programmers as the lowest level routine that is accessible to their
	software. Each primitive performs a specific function, programmers
	should not need to know how the primitives are implemented nor should
	they attempt to re-implement what the primitives already do. For
	example, the standard C library provides routines (putc, getc) to
	handle I/O. Programmer's use these routines for all I/O, but they are
	not normally concerned with the implementation details of those
	routines. The primitives insulate the rest of the software from low
	level implementations. Throughout the software life-cycle, there will
	be times when these low level implementations will change, however,
	software using these primitives will not normally need to change in
	response. To acheive portable and high quality software we must avoid
	duplicating the functionality of these routines in other places in the
	source code.
*************************************************************************/

/************************************************************************
	Miscellaneous Primitives
	These primitives are available to all modules of Trillium software.
**************************************************************************/

/*
	tr_assert ( int expression ). This is similar to the SVID and ANSI C
	feature. A defensive programming tool (called "anitbugging" by
	E. Yourdon). Allows code to test assumptions. For example, if a
	procedure is passed an integer argument which is expected to be
	between 1 and 10, an appropriate assertion is:

	tr_assert( (x>=1) && (x<<=10) );

	At run-time, if x were out of range, tr_assert would generate an error
	message and identify the source filename and the line number. All
	assertions can be disabled via a compiler flag after testing is
	complete (assert is a macro, not a procedure, so no run-time is lost
	when defeated by the compiler flag). Assert should be used only to
	check for internally created conditions; the error handling is not
	'nice' enough for customer generated errors, use Param_Check instead.
*/

// ********************************** DEBUG Subsection *****************************

// This function is needed for debug or non debug (TR_DEBUG_PROD() needs it no matter what)
EXTERN_FUNCTION( boolean tr_dbg_proc , (
	      const char *file, int line, statement_id id, int32 bit, boolean suspend, const char *fmt,...
));

#if defined(PHASE_TPA)
#define EV_SID_PTR	ev_dpr_sid_ptr
#else
#define EV_SID_PTR	ev_sid_ptr
#endif

#if defined(ENABLE_DEBUG) && !defined(STAND_ALONE) && !defined(PHASE_TPA)

#define BUMP_DEBUG tr_debug_count++
#define DEBUG_LOG_ENTRY(integer,string) (tr_debug_log_line[tr_debug_count&(DEBUG_LOG_DEPTH-1)]=integer,tr_debug_log_file[tr_debug_count&(DEBUG_LOG_DEPTH-1)]=string)
#define DEBUG_LOG       (DEBUG_LOG_ENTRY(__LINE__,__FILE__))
#define DEBUG_MUTEX_LOCK   tr_debug_mutex.lock()
#define DEBUG_MUTEX_UNLOCK tr_debug_mutex.unlock()

#else   // defined(STAND_ALONE) || defined(PHASE_TPA)

#define DEBUG_LOG_ENTRY(integer,string)

#endif

// All two cases of debugs (normal with, and without)
#if defined(ENABLE_DEBUG) && !defined(STAND_ALONE)
// TR_DEBUG for execution with debugging turned on

/*********************************************************************************
   EV_BREAK is a macro that checks the ev_sid_ptr[statement_id].BrkptrFlags for the bit pattern
   and if it is set, then it executes the function given with the arguments if one is
   given, a small group of code, or just a simple getchar.

  example of EV_BREAK using only the default action (getchar) :
    EV_BREAK( EV_CAL_DEBUG, BIT_1, NO_BREAK_FUNCTION );

  example of EV_BREAK with the special function defined :
    EV_BREAK( EV_CAL_DEBUG, BIT_1, special_break_point_routine (arg1, arg2) );

  example of EV_BREAK with a simple action :
    EV_BREAK( EV_CAL_DEBUG, BIT_1, (Flag = 10, printf("flag is changed\n")) );


 *********************************************************************************/

#define NO_BREAK_FUNCTION ( fprintf(stderr," In Break, Hit <return> to continue.\n"), (void) getchar())

#define EV_BREAK_SET( Id, Bits ) ( EV_SID_PTR != NULL && ((EV_SID_PTR->data[(int)(Id)].BreakFlags & (Bits)) != 0 ))

#define EV_BREAK(Id, Bits, FuncToDo ) ( \
	(EV_SID_PTR!= NULL /* if there is a EV_SID_PTR */ ? \
		((EV_SID_PTR->data[(int)(Id)].BreakFlags & (Bits)) != 0 /* if bit is set */ ? \
			(FuncToDo), 	/* do the function thing */ \
			TRUE	/* return true because the bit is set */ \
			: \
			FALSE	/* return false because the bit is not set */ \
		) \
		: \
		FALSE	/* no flags to check */ \
	) \
)

#if !defined(PHASE_TPA)
#include <mutex>
extern std::mutex tr_debug_mutex;
extern int tr_debug_count;

#define DEBUG_LOG_DEPTH 256 /* Must be a power of 2 */
extern int tr_debug_log_line[DEBUG_LOG_DEPTH];
extern const char *tr_debug_log_file[DEBUG_LOG_DEPTH];
#endif

#if defined(PHASE_TPA)
#define TR_DEBUG(stmnt_id,bit_switch,suspend) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,"",0,0):FALSE)
#define TR_DEBUG0(stmnt_id,bit_switch,suspend,fmt) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt):FALSE)
#define TR_DEBUG1(stmnt_id,bit_switch,suspend,fmt,p1) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1):FALSE)
#define TR_DEBUG2(stmnt_id,bit_switch,suspend,fmt,p1,p2) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2):FALSE)
#define TR_DEBUG3(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3):FALSE)
#define TR_DEBUG4(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4):FALSE)
#define TR_DEBUG5(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5):FALSE)
#define TR_DEBUG6(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6):FALSE)
#define TR_DEBUG7(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7):FALSE)
#define TR_DEBUG8(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8):FALSE)
#define TR_DEBUG9(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9):FALSE)
#define TR_DEBUG10(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10):FALSE)
#define TR_DEBUG11(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11):FALSE)
#define TR_DEBUG12(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12):FALSE)

// Production level debug (always included)
#define TR_DEBUG_PROD(stmnt_id,bit_switch,suspend) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		      tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,"",0,0):FALSE)

#define FOR_DEBUG(x) x

#else // !defined(PHASE_TPA)

#define TR_DEBUG(stmnt_id,bit_switch,suspend) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,"",0,0):FALSE)
#define TR_DEBUG0(stmnt_id,bit_switch,suspend,fmt) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt):FALSE)
#define TR_DEBUG1(stmnt_id,bit_switch,suspend,fmt,p1) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1):FALSE)
#define TR_DEBUG2(stmnt_id,bit_switch,suspend,fmt,p1,p2) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2):FALSE)
#define TR_DEBUG3(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3):FALSE)
#define TR_DEBUG4(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4):FALSE)
#define TR_DEBUG5(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5):FALSE)
#define TR_DEBUG6(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6):FALSE)
#define TR_DEBUG7(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7):FALSE)
#define TR_DEBUG8(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8):FALSE)
#define TR_DEBUG9(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9):FALSE)
#define TR_DEBUG10(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10):FALSE)
#define TR_DEBUG11(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11):FALSE)
#define TR_DEBUG12(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12):FALSE)

// Production level debug (always included)
#define TR_DEBUG_PROD(stmnt_id,bit_switch,suspend) (DEBUG_MUTEX_LOCK, DEBUG_LOG,BUMP_DEBUG, DEBUG_MUTEX_UNLOCK,(EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		      tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,"",0,0):FALSE)

#define FOR_DEBUG(x) x
#endif // defined(PHASE_TPA)

#else  /* !( defined(ENABLE_DEBUG) && !defined(STAND_ALONE) ) */

// TR_DEBUG definitions for stand alone or normal without debugging enabled
#define EV_BREAK(Id, Bits, FuncName)
#define EV_BREAK_SET(Id, Bits) (0)

#define TR_DEBUG(stmnt_id,bit_switch,suspend) (0)
#define TR_DEBUG0(stmnt_id,bit_switch,suspend,fmt)
#define TR_DEBUG1(stmnt_id,bit_switch,suspend,fmt,p1)
#define TR_DEBUG2(stmnt_id,bit_switch,suspend,fmt,p1,p2)
#define TR_DEBUG3(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3)
#define TR_DEBUG4(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4)
#define TR_DEBUG5(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5)
#define TR_DEBUG6(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6)
#define TR_DEBUG7(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7)
#define TR_DEBUG8(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8)
#define TR_DEBUG9(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9)
#define TR_DEBUG10(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10)
#define TR_DEBUG11(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11)
#define TR_DEBUG12(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12)

// Production level debug (always included, logs are disabled in this version)
#define TR_DEBUG_PROD(stmnt_id,bit_switch,suspend) ((EV_SID_PTR?EV_SID_PTR->data[(int)stmnt_id].DebugFlags&(bit_switch):0)? \
		      tr_dbg_proc(__FILE__,__LINE__,stmnt_id,(bit_switch),(boolean)suspend,"",0,0):FALSE)

#define FOR_DEBUG(x)

#endif /* !( defined(EV_INCLUDE_DEBUGS) && !defined(STAND_ALONE) ) */



// Bits used for TR_DEBUG, I figure these always should be there (maybe other people use them)
#define BIT_0	0x00000001
#define BIT_1	0x00000002
#define BIT_2	0x00000004
#define BIT_3	0x00000008
#define BIT_4	0x00000010
#define BIT_5	0x00000020
#define BIT_6	0x00000040
#define BIT_7	0x00000080
#define BIT_8	0x00000100
#define BIT_9	0x00000200
#define BIT_10	0x00000400
#define BIT_11	0x00000800
#define BIT_12	0x00001000
#define BIT_13	0x00002000
#define BIT_14	0x00004000
#define BIT_15	0x00008000
#define BIT_16	0x00010000
#define BIT_17	0x00020000
#define BIT_18	0x00040000
#define BIT_19	0x00080000
#define BIT_20	0x00100000
#define BIT_21	0x00200000
#define BIT_22	0x00400000
#define BIT_23	0x00800000
#define BIT_24	0x01000000
#define BIT_25	0x02000000
#define BIT_26	0x04000000
#define BIT_27	0x08000000
#define BIT_28	0x10000000
#define BIT_29	0x20000000
#define BIT_30	0x40000000
#define BIT_31	0x80000000


// ************************* ASSEWRT/WARNING Common Subsection *********************

/* Do Not Use!  Should be called only from within tr_assert()! */
EXTERN_FUNCTION( void tr_fail_assert , ( const char *assertion, const char *filename, int linenumber));

// Stuff needed for Warnings and/or asserts
#if defined(ENABLE_DEBUG) || defined(ENABLE_DEBUG) && !defined(STANDALONE)


/* EV_INTERRUPT_ASSERT is used by the tpa to tell Ev_exec an interrupt occurred.
   it is different than EV_WARNING in that no WARNING is shown. */
#define EV_INTERRUPT_ASSERT(x,fmt){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,2,fmt); }

#endif

/* Do Not Use!  Should be called only from EV_ASSERTx()! */
EXTERN_FUNCTION( void ev_assert_fail , (	const char *file, int line, int fatal, const char *fmt, ...));

// ********************************* ASSERT Subsection *****************************

// All three cases of asserts (Stand alone with, normal with, and without)
#if defined(ENABLE_DEBUG)
#if defined(STAND_ALONE)

#define tr_assert(x)	{if(!(x)) { fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);throw -1;}}
#define EV_ASSERT0(x,fmt){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt); throw -1; }}
#define EV_ASSERT1(x,fmt,p1){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1); throw -1; }}
#define EV_ASSERT2(x,fmt,p1,p2){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2); throw -1;}}
#define EV_ASSERT3(x,fmt,p1,p2,p3){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3); throw -1;}}
#define EV_ASSERT4(x,fmt,p1,p2,p3,p4){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4); throw -1;}}
#define EV_ASSERT5(x,fmt,p1,p2,p3,p4,p5){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5); throw -1;}}
#define EV_ASSERT6(x,fmt,p1,p2,p3,p4,p5,p6){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6); throw -1;}}
#define EV_ASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7); throw -1;}}
#define EV_ASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8); throw -1;}}
#define EV_ASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9); throw -1;}}
#define EV_ASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10); throw -1;}}

#define EV_XASSERT0(x,fmt){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt); throw -1; }}
#define EV_XASSERT1(x,fmt,p1){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1); throw -1; }}
#define EV_XASSERT2(x,fmt,p1,p2){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2); throw -1;}}
#define EV_XASSERT3(x,fmt,p1,p2,p3){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3); throw -1;}}
#define EV_XASSERT4(x,fmt,p1,p2,p3,p4){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4); throw -1;}}
#define EV_XASSERT5(x,fmt,p1,p2,p3,p4,p5){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5); throw -1;}}
#define EV_XASSERT6(x,fmt,p1,p2,p3,p4,p5,p6){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6); throw -1;}}
#define EV_XASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7); throw -1;}}
#define EV_XASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8); throw -1;}}
#define EV_XASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9); throw -1;}}
#define EV_XASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10); throw -1;}}

#define EV_OASSERT0(x,fmt){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt); throw -1; }}
#define EV_OASSERT1(x,fmt,p1){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1); throw -1; }}
#define EV_OASSERT2(x,fmt,p1,p2){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2); throw -1;}}
#define EV_OASSERT3(x,fmt,p1,p2,p3){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3); throw -1;}}
#define EV_OASSERT4(x,fmt,p1,p2,p3,p4){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4); throw -1;}}
#define EV_OASSERT5(x,fmt,p1,p2,p3,p4,p5){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5); throw -1;}}
#define EV_OASSERT6(x,fmt,p1,p2,p3,p4,p5,p6){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6); throw -1;}}
#define EV_OASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7); throw -1;}}
#define EV_OASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8); throw -1;}}
#define EV_OASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9); throw -1;}}
#define EV_OASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){if(!(x)){fprintf(stderr,"Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10); throw -1;}}

#define FOR_ASSERT(x) x

#elif defined(PHASE_TPA)

// tr_assert specific code
#if defined(__STDC__) || defined(c_plusplus)
#define tr_assert(x)	{if (!(x)) tr_fail_assert("",__FILE__,__LINE__);}
#elif defined(cc_3)
#define tr_assert(x)	{if (!(x)) tr_fail_assert(#x,__FILE__,__LINE__);}
#else
#define tr_assert(x)	{if (!(x)) tr_fail_assert("x",__FILE__,__LINE__);}
#endif

#define EV_ASSERT0(x,fmt){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt); }
#define EV_ASSERT1(x,fmt,p1){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1); }
#define EV_ASSERT2(x,fmt,p1,p2){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2);}
#define EV_ASSERT3(x,fmt,p1,p2,p3){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3);}
#define EV_ASSERT4(x,fmt,p1,p2,p3,p4){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4);}
#define EV_ASSERT5(x,fmt,p1,p2,p3,p4,p5){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5);}
#define EV_ASSERT6(x,fmt,p1,p2,p3,p4,p5,p6){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6);}
#define EV_ASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7);}
#define EV_ASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8);}
#define EV_ASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9);}
#define EV_ASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10);}

#define EV_XASSERT0(x,fmt){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt); }
#define EV_XASSERT1(x,fmt,p1){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1); }
#define EV_XASSERT2(x,fmt,p1,p2){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2);}
#define EV_XASSERT3(x,fmt,p1,p2,p3){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3);}
#define EV_XASSERT4(x,fmt,p1,p2,p3,p4){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4);}
#define EV_XASSERT5(x,fmt,p1,p2,p3,p4,p5){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5);}
#define EV_XASSERT6(x,fmt,p1,p2,p3,p4,p5,p6){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6);}
#define EV_XASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7);}
#define EV_XASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8);}
#define EV_XASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9);}
#define EV_XASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10);}

#define EV_OASSERT0(x,fmt){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt); }
#define EV_OASSERT1(x,fmt,p1){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1); }
#define EV_OASSERT2(x,fmt,p1,p2){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2);}
#define EV_OASSERT3(x,fmt,p1,p2,p3){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3);}
#define EV_OASSERT4(x,fmt,p1,p2,p3,p4){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4);}
#define EV_OASSERT5(x,fmt,p1,p2,p3,p4,p5){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5);}
#define EV_OASSERT6(x,fmt,p1,p2,p3,p4,p5,p6){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6);}
#define EV_OASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7);}
#define EV_OASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8);}
#define EV_OASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9);}
#define EV_OASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10);}

#define FOR_ASSERT(x) x

#else /* !defined(STAND_ALONE) && !defined(PHASE_TPA) */

// tr_assert specific code
#if defined(__STDC__) || defined(c_plusplus)
#define tr_assert(x)	{DEBUG_LOG,BUMP_DEBUG;if (!(x)) tr_fail_assert("",__FILE__,__LINE__);}
#elif defined(cc_3)
#define tr_assert(x)	{DEBUG_LOG,BUMP_DEBUG;if (!(x)) tr_fail_assert(#x,__FILE__,__LINE__);}
#else
#define tr_assert(x)	{DEBUG_LOG,BUMP_DEBUG;if (!(x)) tr_fail_assert("x",__FILE__,__LINE__);}
#endif

#define EV_ASSERT0(x,fmt){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt); }
#define EV_ASSERT1(x,fmt,p1){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1); }
#define EV_ASSERT2(x,fmt,p1,p2){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2);}
#define EV_ASSERT3(x,fmt,p1,p2,p3){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3);}
#define EV_ASSERT4(x,fmt,p1,p2,p3,p4){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4);}
#define EV_ASSERT5(x,fmt,p1,p2,p3,p4,p5){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5);}
#define EV_ASSERT6(x,fmt,p1,p2,p3,p4,p5,p6){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6);}
#define EV_ASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7);}
#define EV_ASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8);}
#define EV_ASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9);}
#define EV_ASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10);}

#define EV_XASSERT0(x,fmt){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt); }
#define EV_XASSERT1(x,fmt,p1){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1); }
#define EV_XASSERT2(x,fmt,p1,p2){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2);}
#define EV_XASSERT3(x,fmt,p1,p2,p3){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3);}
#define EV_XASSERT4(x,fmt,p1,p2,p3,p4){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4);}
#define EV_XASSERT5(x,fmt,p1,p2,p3,p4,p5){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5);}
#define EV_XASSERT6(x,fmt,p1,p2,p3,p4,p5,p6){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6);}
#define EV_XASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7);}
#define EV_XASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8);}
#define EV_XASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9);}
#define EV_XASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10);}

#define EV_OASSERT0(x,fmt){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt); }
#define EV_OASSERT1(x,fmt,p1){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1); }
#define EV_OASSERT2(x,fmt,p1,p2){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2);}
#define EV_OASSERT3(x,fmt,p1,p2,p3){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3);}
#define EV_OASSERT4(x,fmt,p1,p2,p3,p4){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4);}
#define EV_OASSERT5(x,fmt,p1,p2,p3,p4,p5){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5);}
#define EV_OASSERT6(x,fmt,p1,p2,p3,p4,p5,p6){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6);}
#define EV_OASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7);}
#define EV_OASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8);}
#define EV_OASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9);}
#define EV_OASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){DEBUG_LOG,BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,1,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10);}

#define FOR_ASSERT(x) x

#endif /* !defined(STAND_ALONE) */
#else  /* !defined(ENABLE_DEBUG) */

#define tr_assert(x)
#define TR_ASSERT0(x,y)
#define EV_ASSERT0(x,fmt)
#define EV_ASSERT1(x,fmt,p1)
#define EV_ASSERT2(x,fmt,p1,p2)
#define EV_ASSERT3(x,fmt,p1,p2,p3)
#define EV_ASSERT4(x,fmt,p1,p2,p3,p4)
#define EV_ASSERT5(x,fmt,p1,p2,p3,p4,p5)
#define EV_ASSERT6(x,fmt,p1,p2,p3,p4,p5,p6)
#define EV_ASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7)
#define EV_ASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8)
#define EV_ASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9)
#define EV_ASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10)

#define EV_XASSERT0(x,fmt)
#define EV_XASSERT1(x,fmt,p1)
#define EV_XASSERT2(x,fmt,p1,p2)
#define EV_XASSERT3(x,fmt,p1,p2,p3)
#define EV_XASSERT4(x,fmt,p1,p2,p3,p4)
#define EV_XASSERT5(x,fmt,p1,p2,p3,p4,p5)
#define EV_XASSERT6(x,fmt,p1,p2,p3,p4,p5,p6)
#define EV_XASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7)
#define EV_XASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8)
#define EV_XASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9)
#define EV_XASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10)

#define EV_OASSERT0(x,fmt)
#define EV_OASSERT1(x,fmt,p1)
#define EV_OASSERT2(x,fmt,p1,p2)
#define EV_OASSERT3(x,fmt,p1,p2,p3)
#define EV_OASSERT4(x,fmt,p1,p2,p3,p4)
#define EV_OASSERT5(x,fmt,p1,p2,p3,p4,p5)
#define EV_OASSERT6(x,fmt,p1,p2,p3,p4,p5,p6)
#define EV_OASSERT7(x,fmt,p1,p2,p3,p4,p5,p6,p7)
#define EV_OASSERT8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8)
#define EV_OASSERT9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9)
#define EV_OASSERT10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10)

#define FOR_ASSERT(x)

#endif /* !defined(ENABLE_DEBUG) */

// ********************************* WARNING Subsection ****************************

// All three cases of warnings (Stand alone with, normal with, and without)
#if defined(ENABLE_DEBUG)
#if defined(STAND_ALONE)
#define EV_WARNING0(x,fmt){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt); }}
#define EV_WARNING1(x,fmt,p1){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1); }}
#define EV_WARNING2(x,fmt,p1,p2){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2); }}
#define EV_WARNING3(x,fmt,p1,p2,p3){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3); }}
#define EV_WARNING4(x,fmt,p1,p2,p3,p4){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4); }}
#define EV_WARNING5(x,fmt,p1,p2,p3,p4,p5){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5); }}
#define EV_WARNING6(x,fmt,p1,p2,p3,p4,p5,p6){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6); }}
#define EV_WARNING7(x,fmt,p1,p2,p3,p4,p5,p6,p7){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7); }}
#define EV_WARNING8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8); }}
#define EV_WARNING9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9); }}
#define EV_WARNING10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){if(!(x)){fprintf(stderr,"Non-fatal Assertion Failed! %s:%d\n", EV_NS(__FILE__),__LINE__);fprintf(stderr,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10); }}
#define FOR_WARNING(x) x
#else /* !defined(STAND_ALONE) */
#if defined(TPA)
/* SPR 114620 - Disable the EV_WARNING for TPA */
#define EV_WARNING0(x,fmt)
#define EV_WARNING1(x,fmt,p1)
#define EV_WARNING2(x,fmt,p1,p2)
#define EV_WARNING3(x,fmt,p1,p2,p3)
#define EV_WARNING4(x,fmt,p1,p2,p3,p4)
#define EV_WARNING5(x,fmt,p1,p2,p3,p4,p5)
#define EV_WARNING6(x,fmt,p1,p2,p3,p4,p5,p6)
#define EV_WARNING7(x,fmt,p1,p2,p3,p4,p5,p6,p7)
#define EV_WARNING8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8)
#define EV_WARNING9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9)
#define EV_WARNING10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10)
#define FOR_WARNING(x)
#else /* #if defined(TPA) */
#define EV_WARNING0(x,fmt){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt); }
#define EV_WARNING1(x,fmt,p1){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1); }
#define EV_WARNING2(x,fmt,p1,p2){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1,p2);}
#define EV_WARNING3(x,fmt,p1,p2,p3){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1,p2,p3);}
#define EV_WARNING4(x,fmt,p1,p2,p3,p4){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1,p2,p3,p4);}
#define EV_WARNING5(x,fmt,p1,p2,p3,p4,p5){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1,p2,p3,p4,p5);}
#define EV_WARNING6(x,fmt,p1,p2,p3,p4,p5,p6){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1,p2,p3,p4,p5,p6);}
#define EV_WARNING7(x,fmt,p1,p2,p3,p4,p5,p6,p7){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1,p2,p3,p4,p5,p6,p7);}
#define EV_WARNING8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1,p2,p3,p4,p5,p6,p7,p8);}
#define EV_WARNING9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9);}
#define EV_WARNING10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10){DEBUG_LOG;BUMP_DEBUG;if(!(x))ev_assert_fail(__FILE__,__LINE__,0,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10);}
#define FOR_WARNING(x) x
#endif /* else part of #if defined(TPA) */
#endif /* !defined(STAND_ALONE) */
#else  /* !defined(ENABLE_DEBUG) */
#define EV_WARNING0(x,fmt)
#define EV_WARNING1(x,fmt,p1)
#define EV_WARNING2(x,fmt,p1,p2)
#define EV_WARNING3(x,fmt,p1,p2,p3)
#define EV_WARNING4(x,fmt,p1,p2,p3,p4)
#define EV_WARNING5(x,fmt,p1,p2,p3,p4,p5)
#define EV_WARNING6(x,fmt,p1,p2,p3,p4,p5,p6)
#define EV_WARNING7(x,fmt,p1,p2,p3,p4,p5,p6,p7)
#define EV_WARNING8(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8)
#define EV_WARNING9(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9)
#define EV_WARNING10(x,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10)
#define FOR_WARNING(x)
#endif /* !defined(ENABLE_DEBUG) */

#if defined(ENABLE_DEBUG)
#define FOR_DEBUG_OR_ASSERT(x) x
#else
#define FOR_DEBUG_OR_ASSERT(x)
#endif

// ****************************** Other Stuff Subsection **************************

/**
 *   Converts the input value to engineering notation and
 *returns as a character string. Engineering notation is a
 *format where the mantissa is 1 to 3 digits, a decimal point
 *and an optional fraction part. The number is appended with a
 *character indicating the magnitude: 'f' (femto) is e-15, 'p'
 *(pico) is e-12, 'n' (nano) is e-9, 'u' (micro) is e-6, m
 *(milli) is e-3, unity (e0) has no magnitude character, 'K'
 *(Kilo) is e3, 'M' (Mega) is e6, and 'G' (Giga) is e9.
 *
 * @param real_value
 * @param sig_digits
 *
 * @return formatted string
 */
const char * feng ( double real_value, int sig_digits DEFAULT_ARGS(0) );

// diana, 9/8/2005 - the original version of feng above uses its sig_digits argument
// only to limit the number of significant digits - it never uses it to increase the
// number of significant digits above the default.  So as not to change the behavior
// for existing callers, the new version below uses its sig_digits argument both to
// decrease as well as increase the number of significant digits versus the default.
// In addition, it takes a new optional argument that can be used to specify the
// desired engineering prefix.
enum EvEngPrefix {
  EV_ATTO_PREFIX = -18,
  EV_FEMTO_PREFIX = -15,
  EV_PICO_PREFIX = -12,
  EV_NANO_PREFIX = -9,
  EV_MICRO_PREFIX = -6,
  EV_MILLI_PREFIX = -3,
  EV_NO_PREFIX = 0,
  EV_KILO_PREFIX = 3,
  EV_MEGA_PREFIX = 6,
  EV_GIGA_PREFIX = 9,
  EV_TERA_PREFIX = 12,
  EV_PETA_PREFIX = 15,
  EV_EXA_PREFIX = 18,
  EV_DEFAULT_PREFIX = 29    // keep this under 32 so this enum will fit in 6 signed bits
};

// Note: the functions below that return the prefix character return an '=',
// i.e. an equal sign, for EV_NO_PREFIX - these functions should be used for prefix
// selection and for ASCII I/O, and not for building a displayed value. For building
// a displayed value use the f2eng function.
char EvEngPrefixToChar(EvEngPrefix);
EvEngPrefix CharToEvEngPrefix(char);
int NumberOfEvEngPrefix();
char GetEvEngPrefix(int);

const char* f2eng(double real_value, int sig_digits = 0,
                  EvEngPrefix user_prefix = EV_DEFAULT_PREFIX,
                  EV_String *return_string = NULL);

// this function is also in $ms/primitives/feng.cxx
const char* testForBadNumber(double real_value);

/*
	Converts the input value to engineering notation and returns as a
	character string. Sig_digits indicates the number of significant digits
	to print; 0 means to print all digits. Engineering notation is a format
	where the mantissa is 1 to 3 digits, a decimal point and an optional
	fraction part. The number is appended with a character indicating
	the magnitude: 'f' (femto) is e-15, 'p' (pico) is e-12, 'n' (nano)
	is e-9, 'u' (micro) is e-6, m (milli) is e-3, unity (e0) has no
	magnitude character, 'K' (Kilo) is e3, 'M' (Mega) is e6, and 'G' (Giga)
	is e9.
*/

int tr_strncpy ( char *str1, const char *str2, int n);

// 118045 2007-12-27 MEM
const char * tr_find_file  ( const char *search_paths, const char *filename);

const char * ev_find_n_file  ( const char *search_paths, const char *filename, int occurance);

  /* Similar to tr_find_file(), except finds the Nth occurance of filename within search_paths. */

 /* Consider the first parameter (path) to be a list of directories, separated by colons (:) (! not
    spaces !). tr_find_file() looks through this list of directories in order, and finds the first
    occurance of filename (the 2nd parameter) in any of these directories. tr_find_file returns the
    full pathname of this located file. If filename is not found in any of the directories, NULL is
    returned. Note: the pathname returned (the character string) resides in memory allocated by
    tr_find_file(), and it will be reused (i.e. overwritten) on the next call to tr_find_file(). */



 /* STROBE is used for software timing analysis on the TC. This macro writes to a location in the
    TPA's dual port RAM. By using a VME bus logic analyzer, it is possible to trigger on these
    writes. Real time can be measured by using two STROBEs, and having the logic analyzer trigger
    on both, and report the elapsed time. STROBE writes to an array of memory (indexed by
    statement_ids). The logic analyzer can trigger selectively both on the address (i.e.
    statement_id) and on the data written. */

#if !defined(STAND_ALONE)
extern int32 *tr_strobe_array;	       /* Do not use - should only be accessed by STROBE. */
#if defined(ENVISION_TC)
#define STROBE(stmnt_id,data) (tr_strobe_array?tr_strobe_array[(stmnt_id)]=(data):0)	/* Use this to trigger
											   VME events (CAUTION -
											   the stmn_id index is
											   not range checked) */
#else
#define STROBE(stmnt_id,data)		0/* Void */
#endif
#else /* STAND_ALONE */
#define STROBE(stmnt_id,data)		0/* Void */
#endif


void tr_exit ( int status);
/*
	Similar to the Unix exit() call, except control is returned to
	Trillium's surrogate main() instead of to Unix. This should be used
	instead of exit() in a test programs and modules that may be linked
	with a test program.
*/


#if !defined(STAND_ALONE)
/*************************************************************************
	RTLS Primitives

	The following routines are accessible to all RTLS routines.  These
	routines may be implemented as sub-routines or as macros. (Therefore
	the user must take care to avoid passing parameters which cause side
	effects, since macros may evaluate a parameter more than once).

	HWP - Hardware Primitives. These are the only routines in
	the Trillium software the communicate directly with the tester hardware
	(TPA). This isolation is a requirement:

	1) So that the tester simulator may operate. These primitives send
	this low level I/O to the simulator when it is invoked. Therefore,
	for the simulator to 'know' about data, it must pass through a HWP.

	2) For debugging functions. To effectively test the software to hardware
	interactions it is imperative that all communications between them
	can be made visible. It is extremely difficult to debug phantom register
	I/O. The hardware primitives contains a switch that enables a trace
	mode. In this mode, all register I/O is written to a file, along with
	the a timestamp from the TPA and the the filename and line number
	of the calling routine. This implementation is optimized for execution
	speed; this feature adds only a negligible overhead.

	3) For possible future enhancements. Since all TC to TPA interaction
	is isolated to these primitives, if future situations warrant
	modification of the TPA, it may be possible to isolate the software
	impact of these changes to these primitives.

	Because these primitives are executed so often, and to prevent them
	from being a bottleneck, they are implemented to be very run-time
	efficient. (The C implementation is as a #define macro, the C++
	implmentation is as a inline procedure. In both cases the code is
	executed inline - no sub-routine is actually called. Because the C
	implementation is as a macro, parameters should not cause side effects
	when evaluated).

**************************************************************************/

signed int rtls_identify ( statement_id statement_type, const char *sourcefile, int lineno, char *(**call_back) (), ...);

/*
	Miscellaneous RTLS Primitives.


	Performs initializations which are required by the trace, brkpt_chk,
	brkpt_on_fail_check and datalog_send routines. This routine should
	be the called as the first executible statement in an rtls_module.
	This routine is primarily an optimization, so that these parameters
	do not need to be passed to all of these other routines.  The sourcefile
	and lineno parameters should be passed the arguments of the RTLS module
	(they should identify the location where the RTLS module is called,
	not the location in the RTLS module where this trace routine is called).
	The fmt parameter is used to display the parameters to the RTLS
	procedure. Rtls_identify expects call_back to be a formatting routine
	(supplied by the caller) which, when passed the following variable
	argument list, will create a string representing the values of these
	parameters.
*/

#define RTLS_RETURN(exp) {rtls_un_identify(__FILE__,__LINE__); return(exp); }
/*
	RTLS_RETURN should be used as the exit point for rtls_routines. Since
	rtls_identify lets the software log know when a RTLS routine has been
	entered, RTLS_RETURN lets the software log known when the RTLS routine
	exits (i.e. every routine that executes a rtls_identify should also
	execute a RTLS_RETURN).
	RTLS_RETURN should be used typically of the C return statement with
	two restrictions: 1) RTLS_RETURN requires and expression to be returned,
	C does not, therefore use RTLS_RETURN(0); if you would have used return;
	2) RTLS_RETURN requires the expression to be enclosed in paranthesis
	typical of macro of function invokations, the C return statement does
	not have such a restriction.
*/

void rtls_un_identify  ( const char *filename, int lineno);

/*
	Identifies the end of an RTLS routine. Acts as the close paranthesis
	where rtls_identify() acts as the open paranthesis (together they
	surround the execution of an RTLS routine. This routine is intended
	to be invoked from the RTLS_RETURN macro, and should not be coded
	directly into RTLS routines.
*/



 /* #define RTLS_PARAM_CHECK(exp,severity,log_id,fmt,p1,p2)
    {if(!(exp))rtls_param_error(severity,log_id,fmt,p1,p2);} *//* O BSOLETE!! */
#define RTLS_PARAM_CHECK0(exp,severity,log_id,fmt) {!(exp))rtls_param_error(severity,log_id,fmt);}
#define RTLS_PARAM_CHECK1(exp,severity,log_id,fmt,p1) {if(!(exp))rtls_param_error(severity,log_id,fmt,p1);}
#define RTLS_PARAM_CHECK2(exp,severity,log_id,fmt,p1,p2) {if(!(exp))rtls_param_error(severity,log_id,fmt,p1,p2);}
#define RTLS_PARAM_CHECK3(exp,severity,log_id,fmt,p1,p2,p3) {if(!(exp))rtls_param_error(severity,log_id,fmt,p1,p2,p3);}
#define RTLS_PARAM_CHECK4(exp,severity,log_id,fmt,p1,p2,p3,p4) {if(!(exp))rtls_param_error(severity,log_id,fmt,p1,p2,p3,p4);}
#define RTLS_PARAM_CHECK5(exp,severity,log_id,fmt,p1,p2,p3,p4,p5) {if(!(exp))rtls_param_error(severity,log_id,fmt,p1,p2,p3,p4,p5);}
#define RTLS_PARAM_CHECK6(exp,severity,log_id,fmt,p1,p2,p3,p4,p5,p6) {if(!(exp))rtls_param_error(severity,log_id,fmt,p1,p2,p3,p4,p5,p6);}

#define RTLS_INT_BETWEEN_CHECK(lo,value,hi,log_id,str) {RTLS_PARAM_CHECK3( ((value)>=(lo)) && ((value)<= (hi)) ,0,log_id,str,value,lo,hi );}

#define RTLS_VALUE_BETWEEN_CHECK(lo,value,hi,log_id,str) {RTLS_PARAM_CHECK3( ((value)>=(lo)) && ((value)<= (hi)) ,0,log_id,str,feng ((float)value,0),feng((float)lo,0),feng((float)hi,0) );}


/*
	Use RTLS_PARAM_CHECK for verifying the formal parameters to rtls routines.
	It is implemented as a macro for effiency. It is expected that rtls_identify
	has been previously called (in this rtls) and that log_id is its return value.
	exp is an arbitrary C expression, which, if evaluates to TRUE, indicates that
	all is well, if evaluates to FALSE (0) indicates an error. (i.e. the rtls
	programmer writes what is expected, as in an assert macro, therefore if
	the value of x is expected to be in the range 0..5, the correct syntax is:
		RTLS_PARAM_CHECK( (0 <= x) && (x <= 5), ...
	fmt is a printf style string used in generating the error message.
*/

void rtls_param_error  ( int severity, signed int log_id, const char *fmt, ...);
/*
	Generates and error message to the user, optionally abort the test
	program (depending on the value of severity). Log_id is the value
	returned from a previous rtls_identify call. Fmt is an arbitrary
	printf style formatting routine to allow the rtls writter to create
	useful error diagnostics to the user. The following variable argument
	list is used with fmt.
*/

void suppress_rtls_error_processing  ();/* Tells rtls_param_error() not generate error messages, or
				          terminate, even when errors are found. */
void reinstate_rtls_error_processing  ();	/* Cancels suppress_rtls_error_processing(). Puts
						   rtls_param_error() back into normal mode. */
int get_rtls_error_count  ();	       /* Returns the number of errors (whether processed or not)
				          encountered by rtls_param_error() since the program was
				          loaded. */
boolean status_rtls_error_processing ();	/* Return TRUE to indicating normal error
						   processing is in effect. FALSE indicates that
						   error processing is disabled. */

/* ***************************************************************************** */
/* diag run-time definitions */

struct evR_DiagLoopDef {
    const char *Name;
    boolean (*LoopFunc) (int32);
};

/* ***************************************************************************** */
/* RTTS / HWP Trace */
/* ***************************************************************************** */
void rtls_direct_log  (statement_id statement_type, const char *fmt/* printf style format string */, ... );

#define TRACE_CHK(statement_id) (EV_SID_PTR?EV_SID_PTR->data[statement_id].TraceFlags:0)

#define RTTS_TRACE0(statement_id,fmt)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt)
#define RTTS_TRACE1(statement_id,fmt,p1)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1)
#define RTTS_TRACE2(statement_id,fmt,p1,p2)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2)
#define RTTS_TRACE3(statement_id,fmt,p1,p2,p3)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3)
#define RTTS_TRACE4(statement_id,fmt,p1,p2,p3,p4)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4)
#define RTTS_TRACE5(statement_id,fmt,p1,p2,p3,p4,p5)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4,p5)
#define RTTS_TRACE6(statement_id,fmt,p1,p2,p3,p4,p5,p6)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4,p5,p6)
#define RTTS_TRACE7(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7)
#define RTTS_TRACE8(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8)
#define RTTS_TRACE9(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9)
#define RTTS_TRACE10(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10)
#define RTTS_TRACE11(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11)
#define RTTS_TRACE12(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12)\
 if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12)
#define RTTS_TRACE13(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12,p13) \
    if TRACE_CHK(statement_id) rtls_direct_log(statement_id,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12,p13)

#endif /* STAND_ALONE */

/***************************************************************************
	Enum_names (statement_id and magic number) primitives:
***************************************************************************/
const char *statement_id_to_name  ( statement_id);
boolean match_name_to_statement_id  ( const char *pattern, statement_id *id);
statement_id name_to_statement_id  ( const char *);

#if !defined(STAND_ALONE)

//#if defined(PHASE_TPA)
/* I am not sure why the prototype for statement_id_to_function could not be defined */
/* using EXTERN_FUNCTION. I was able to do it for PHASE_TPA. Since I can not 2nd */
/* guess the person who made the comment below, I will just limit my change to the   */
/* PHASE_TPA --MMS 10/15/93 */
//#if defined(__cplusplus)
#include <stdarg.h>
char * (*statement_id_to_function (statement_id id)) (...);
//#else /* __cplusplus */
//char * (*statement_id_to_function ()) ();
//#endif /* __cplusplus */

//#else /* PHASE_TPA */

///* this is a special case. The EXTERN_FUNCTION() macro will not handle it */
//C_LINKAGE char *(* statement_id_to_function (
//#if defined(EV_DO_PROTOTYPES)
//	statement_id
//#endif
//)) (
//#if defined(EV_DO_PROTOTYPES)
//	...
//#endif
//);
//#endif	/* PHASE_TPA */

boolean statement_id_is_RTLS  ( statement_id);
const char *magic_number_to_name  ( magic_number);
magic_number name_to_magic_number  ( const char *);

#endif /* STAND_ALONE */


extern const char *tr_gettime();

extern void ev_clear_file_cache();
const char *ResolveObjectFile (const char *name, const char *path, boolean read_mode, const char *default_path, bool allow_cache = true);

/***************************************************************************
	Miscellaneous primitives:
***************************************************************************/
double tr_round (double value, double resolution);
const char *ev_get_file_list (const char *pattern, const char *path, int recursive, bool allow_cache = true);	/* get a file list */


/***************************************************************************
	X globals
***************************************************************************/
#if defined(ENVISION_TC)
#if !defined(C_PLUSPLUS)
#if defined(c_plusplus)
#define C_PLUSPLUS
#endif
#endif

#endif

#if defined(PHASE_TPA)
/******************************************************************
 *       THESE ARE 88k ASSEMBLY ROUTINES TO PERFORM MATH FUNCTIONS
 *	 FASTER AND WITH BETTER CONTROL.
 ******************************************************************/
/*
 * return the round to nearest integer of (value - offset) * lsb.
 */
int32 cal_ftoi (tr_float_t value, tr_float_t offset, tr_float_t lsb);
#endif	/* PHASE_TPA */

/****************************************************************
 * return flags for the RPC handlers
 ****************************************************************/

#define EV_RPC_ASYNC_FLAG	0	/* async call */
#define EV_RPC_SYNC_FLAG	1	/* sync call */
#define EV_RPC_EXIT_FLAG	2	/* exit the fifo loop */
#define EV_RPC_REVERSE_FLAG	3	/* special routine that require pre-removal of packet */
#define EV_RPC_ERROR_FLAG	-1 	/* something weird happened */


int ev_string_match ( const char *pattern, const char *str); /* primitives/ev_str_expr.c */
extern int tr_open_server_sock( int *port );

#if defined(ENVISION_TC) || defined(PHASE_TPA)

// diana, 6/30/04 - tpa_globals has its own extern for this function
// make this visible to phase TPA so it does not have to do that
char * tr_get_shmem_ptr  (int key, int size, boolean *new_flag,
                          bool new_segment_only = false);

#endif


#if defined(__cplusplus)
double ev_GetTime(void);	/* Returns seconds (from the epoch?) - use difference of 2 calls for elapsed time. */
const char* ev_GetTime(double time);	/* Given time from ev_GetTime() - return in human-readable form. */
const char* ev_GetTime(double time, const char *format);   /* Same as above, but allows custom formatting. */
#endif


/****************************************************************
 * Stuff added to Make C++ 2.0 work
 ****************************************************************/


/* this name function translates ev_type and ev_action */
/* code is in ev_enum.cxx */
extern const char *EV_Name_ev_action(int action);
extern void ev_stack_tracing(FILE *fp = stderr);
void tr_cleanup ();		/* rtm */
void tr_sw_test_init ();
extern void tr_sw_test_summary ();
extern void tr_sw_test_error_exit( bool the_exit );
boolean tr_shmem_init (int tcid, int base_key_number, boolean init_mem, char *prog_name);
void tr_4gl_init ();
void remove_shmem_id (int key);

void evC_init_config_structure (struct tester_config_struct *);
void ev_good_start (int tcid);
int tr_connect_port (const char *host,int port);
void ev_set_cleanup (void *);
boolean nearly_equal (float a, float b, float tolerance);
void *tr_malloc ( int size );
void tr_free ( void *ptr );
int tr_cnt_malloc ( void );

void shmptr_init ();
void tester_ready ();
int tr_integrity_tests ();
int EV_Reset ();
int32 evC_load_full_config (struct tester_config_struct *cf);
extern void ev_on_exit_metrics(int sig);

struct evD_config_struct;
boolean ev_init_dynamic_config (struct evD_config_struct *);
int32 ev_Hash  (const void *data, int size, int modulas = 2147483647 /* Largest prime < 2^31 */ );

int tr_sp_init (int tcid, int base_key_number);	/* rtm */

char *tr_get_error_log_filename (void);

FILE *ev_DynamicFrameDocInit (const char *base_name=NULL, int debug = 0);
							/* Performs initialization for a Dynamic FrameMaker
							 * document. Intended to be used from TestMethods.
							 * Call this routine, then do fprintf( to the return
							 * value. Then call the following routine to display
							 * the document. If debug != 0, then it spits out
							 * information, and leaves the temporary file.
							 */
boolean ev_DynamicFrameDocDone ();			/* Used with the above routine. */

const char *ev_GetTargetRoot ();		/* Essentially the same as $dt. Use this, since $dt won't be available
					in customer sites. */


#if defined(__cplusplus) || defined (c_plusplus)

int tr_dump_debug_log (const char* filename);
int tr_dump_debug_log (FILE *fout);
int tr_dump_debug_log ();	/* Don't implement as a default parameter so that it is easier to call from dbx. */

/* This will validate build_id given only the first time it calls.  The rest of
the time will returns the previously stored result.  However, to definitely
check the given build_id, the_force_check needs to be non-zero. -- Don't ask me
why it implements the one-time called version.  I just add the_force_check so I
can check the id given. -- Shirley 990122 */
boolean ev_ValidateBuild( const char* build_id,
                          int         the_force_check = 0 );

#endif


const char* ev_GetBuildId();
const char* ev_GetTesterName ();
const char* ev_GetTargetName ( const char* the_fullname = 0 );
const char* ev_JustTargetName();

#define EV_DIM(aa) (sizeof(aa)/sizeof(aa[0]))	/* meant to be used to size statically intiallized arrays */

/* DVO 8/27/93 - Moved the following here from rtus_stubs.h as part of StagedBuild project. */

const char *evR_get_pin_name(int32 pin_def);
const char *evR_get_pin_name(int32 pin_def, int32 max_chars);
/** evR_get_cached_pin_name - msh ERT:111421
*   Uses cached pin name data and external buffer (no
*   EV_Buf::Submit).
*   Calls GetCachedExprString (see notes by declaration in Pgid.hxx)
*   Safe for Dlog. Assertions: buf != NULL and max_chars > 0
*   This function never returns NULL.
  */
const char *evR_get_cached_pin_name(int32 pin_def, char* buf, int32 max_chars);
const char *evR_get_float(tr_float_int32 value, char term);
const char *evR_get_float(tr_float_int32 value, const char *term_ptr);
const char *evR_get_int(int32 value, int32 do_hex);


#undef FOREVER
#define FOREVER for(;;)
			/* used for looping forever. */

int ev_mktemp( char *templ, random_data& rand_buf, int perms = 0660 );
FILE *ev_fmktemp( char *templ, int perms = 0660 );
bool ev_mktemp_name( char *templ, int perms = 0660 );

#if defined(__cplusplus) || defined(c_plusplus)
void EV_Warning (const int check, const char *file, int line, int fatal, const char *fmt, ...);
#endif

//added the 4th argument to support force recheck build ID, default 0 so no behavior
//change to existing cases, this new case if necessary for evtc execution thread, it needs
//recheck for each session - yux 05/06/2003
void validateORbypass_BuildId_Check( const char* the_build_id,
                                     const char* the_file,
                                     int         the_line,
                                     int         the_force_check = 0 );
void validate_patch_lib( const char* the_patch_id, const char* the_patch_library,
                         const char* the_file,     int         the_line,
                         int         the_ghost_process = 0 );


//
// diana, 12/2007 - for the LIN26 WriteableStrings updates
// Add externs here to centralize those sprinkled around in other files
//
extern char *parse_nxtword(const char **);


// INVALIDATE_COPY_CONSTRUCTOR( CLASS_NAME, ERROR ):
//
// Macro to handle cases where a copy constructor is undesirable, but operator=() needs to
// exist.  In newer versions of GCC, it is impossible to use a private as suggested in
// "Effective C++" by Scott Meyers.  This is because the ANSI spec states that a public
// operator =(const my_class &) requires that there be a copy constructor at the same access
// level or less restricted.  Till the 4.3.x GCC compiler, to make this into a compile time
// error, we set it as a deprecated function.  The warning message is not as helpful as it
// might be, but it does point out the place where it is being used, as well as the place it
// was declared.  It will appear as follows till GCC 4.3.x:
//
// my_source.cpp:77: warning: '__comp_ctor' is deprecated (declared at my_header.h:28)
//
// Though this error message is not optimal, in the future (4.3.x and later) the ERROR
// argument of this macro will be displayed.  This macro should only be needed in rare
// instances, usually you either want to avoid a copy constructor and the associated
// operator=(), or you want to have both.  Details about this change to GCC can be found at:
//
//   http://gcc.gnu.org/bugs.html#cxx_rvalbind
//

#if ( __GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__ ) >= 40300

/* GCC >= 4.3.0 */
#define INVALIDATE_COPY_CONSTRUCTOR(CLASS_NAME,ERROR) public: CLASS_NAME(const CLASS_NAME&) __attribute__(( error ( ERROR ) ))

#elif ( __GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__ ) >= 30400

/* GCC >= 3.4.0 */
#define INVALIDATE_COPY_CONSTRUCTOR(CLASS_NAME,ERROR) public: CLASS_NAME(const CLASS_NAME&) __attribute__((deprecated))

#else

/* Older versions of GCC or Workshop */
#define INVALIDATE_COPY_CONSTRUCTOR(CLASS_NAME,ERROR) private: CLASS_NAME(const CLASS_NAME&)

#endif


#endif /* PRIMITIVES_H */
