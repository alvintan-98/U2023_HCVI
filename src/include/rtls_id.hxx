#ifndef RTLS_ID_HXX
#define RTLS_ID_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: rtls_id.hxx

	Created: Don Organ, April 16, 1990

	Purpose: rtls_id class. Exists primarily for its construct
			which collects information necessary for
			datalogging, breakpoint and debugging.
	History:
	    11-12-93  vas  Modified to ALWAYS DO RTLS PARAM CHECKING
	    12-01-93  vas  Added member function process_result()

 ***************************************************************************/
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <primitives.h>
#include <TestProg.hxx>
#include <tr_error_codes.h>

#define STRING_LNGTH 200
#define EVr_RTLS_TRACE 1
#define EVr_RTLS_DATALOG 2
#define EVr_MAX_ARG_BYTES 128
#define EV_MAX_DCONF 20			/* maximum size of d_conf array */

#define EVr_PCHECK(func,pntr) (pntr == NULL) ? EXPR_NO_VALUE_STRING : func(*pntr)
#define EVr_PCHECK1(func,pntr,p1) (pntr == NULL) ? EXPR_NO_VALUE_STRING : func(*pntr,p1)
#define EVr_PCHECK2(func,pntr,p1,p2) (pntr == NULL) ? EXPR_NO_VALUE_STRING : func(*pntr,p1,p2)
#define EVr_PCHECK3(func,pntr,p1,p2,p3) (pntr == NULL) ? EXPR_NO_VALUE_STRING : func(*pntr,p1,p2,p3)

enum ev_RTLS_check_mode
{
    EVp_GREATER_THAN,
    EVp_LESS_THAN,
    EVp_ABS_GREATER_THAN,
    EVp_ABS_LESS_THAN
};

enum ev_RTLS_types
{
    EVr_RTLS_NORM,			/* normal user RTLS */
    EVr_RTUS,				/* normal RTUS */
    EVr_PG_RTLS,				/* pin_group loader */
    EVr_OBJ_INT,				/* object interpretter */
    EVr_RTLS_TEST				/* test RTLS (test_pattern, test_current_xxx, etc.) */
};

enum EVr_LastTestValid
{
    EVr_LAST_TEST_VALID,			/* everything is good */
    EVr_NO_RTLS_DEFINED,			/* not at valid test context */
    EVr_ON_CALL_BACK			/* no support for this RTLS */
};

struct ev_dconf_t
{
    tr_error_codes_t (*sp_config)(int32 unit, ev_param_union_t value);
    ev_param_union_t value;
};


/*-------------------------------------------
	the RTLS Log
  -------------------------------------------*/
/* The RTLS Log is a private class defined elsewhere. This is the "public"
	interface to the Log. Some are needed only for the compiler, some
	only for Ev_exec and some are intended for public use. */

/* For the compiler */
class ev_rtls_log; /* The circular buffer */
class EVO_MicroFlow;
extern ev_rtls_log *ev_current_rtls_log_ptr;
class ev_rtls_id_data;


/* For Ev_exec (implented only in EXEC_LIB) */
ev_rtls_log* ev_AllocateNewRtlsLog(int size = 100 /* Number of RTLS to fit into log */);
void ev_DeleteRtlsLog(ev_rtls_log*);
void ev_RtlsLogDump(ev_rtls_log*, int depth = -1 /* default is all */);
void ev_RtlsLogDump(ev_rtls_log*); /* Generates DebugDump() */






/*-------------------------------------------
	class ev_rtls_id
  -------------------------------------------*/
class ev_rtls_id
{
  public:
				  /* Declare an object of this type as the first code in each RTLS. The constructor and
				  destructor handle datalogging selection and breakpoints. */
    ev_rtls_id (int32& pin_def, ev_RTLS_types r_type, boolean check_mode, statement_id statement_type,const char *srcfile, unsigned32 lineno, int32 noArgs, ...);
    ~ev_rtls_id ();
    boolean bad_result(reg_names reg, int32 value);

    static boolean null_float(float value) { return (boolean)((value == TR_NO_FLOAT) || (value == -TR_NO_FLOAT) || (value == TR_AUTO_RANGE) || (value == EV_MIN_CONSTRAINT) || (value == EV_MAX_CONSTRAINT)); }
    static float f_abs(float value) { return ((value < 0.0) ? -value : value); }

    void dump();				/* dump parameter routine */

				  /* 	The following methods are used to re-execute the last "test_xxx" RTLS executed. Each of these
				  RTLSs are identified by passing the EVr_RTLS_TEST identifier into the r_type parameter of the
				  ev_rtls_id constructor. The RTLS's parameters will be stored to a static array in virtual
				  memory with the statement_id of the RTLS. The consumer (Plot, Search, etc.) can then use the
				  ExecLastTest () method to re-execute the RTLS. The LastTestValid () method is supplied so the
				  consumer can test for valid context and support in the RTLS software before execution. */
    static statement_id GetLastTest()			{ return test_sid; };
    static void SetLastTest(const statement_id id)                      
    {
	test_sid = id;
    }
    static void	ZapLastTest()				{ test_sid = FIRST_ID; };
    static void 	SetLastTestState (boolean state)
    {
	last_test_state	= state;
    }
    static boolean IsLastTestRtls() { return LastTestIsRtls;}
    static void SetLastTestRtls(boolean is_rtls) { LastTestIsRtls = is_rtls;}

  private:
    ev_rtls_id_data* Pointer;

			/* support for last test executed */
    static statement_id test_sid;
    static boolean last_test_state;
    static char test_args[EVr_MAX_ARG_BYTES];
    static boolean LastTestIsRtls;
    friend class ev_rtls_id_data;


};				       /* class ev_rtls_id */

#endif
