/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

    Primitives: RTLS transaction log (collection of several routines)

    Created: Don Organ, November 2, 1988
    Major rewrite: Don Organ, April 16, 1990

    Purpose: Capture RTLS information (primarily parameters) and handle
		datalog control, breakpoint control, and implement
		additional internal debug features.


    History:
        dvo 11/02/88 First coding.
	DVO 3/3/89	Added tr_entry_cnt to rtls_identify and to
			direct_log. Changed first parameter of tr_direct_log
			to statement_type;
	DVO 4/16/90	Major rewrite - translated from C into a C++ class.
	MED 5/1/90	Corrected documentation and added capability to shut
			history off.
	MED 2/4/91	Moved parameter checking into class, added trigger interface,
		 	and deleted history and rtls_log capability.
        JNN 05-10-93    Modified error message for RTLS EVe_LIMIT_ERROR.
	11-16-93  vas   Modified bad_parameter() for RTLS_BAD_TESTER_PIN
			Forced RTLS parameter checking ON until TPA server can handle errors
	DVO 11/30/93	Significant rework to add the rtls_id_log etc. to support the
				MicroFlow creation.
 	12-02-93  vas   Added member function process_result()
 	DVO 2-10-94     Changed EVr_MAX_SAVE_RESULTS frp, 10 to 12 at Jose's request.
	DVO 5/10/94	Adding WhereStack
	05-17-94  vas   Added EVe_PG_NOT_SIG and EVe_PG_NOT_PWR to rtls_process_error()
        12-09-94  vas   Reinstated rtlsid::bad_parameter_check() for integer values
	06-12-95  bs    Pass override information to datalog
	06-14-95  vas   Disabled limit checking on integer values for "block_write"
	06-29-95  vas   Added "no register read" error processing
         6-23-99  vas   Revised to bypass constraint checking for TCH pgids (SPR LTXun05018)
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.
	
 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <errno.h>
#include <memory.h>
#include <RunTimeData.hxx>
#include <rtls_id.hxx>
#include <param_limits.h>
#include <rtus_stubs.h>
//#include <WhereStack.hxx>

#define EVr_MAX_SAVE_RESULTS 12
#define EVr_MAX_TEST_ID_LENGTH 80


/* Static member initialization   Neela */
statement_id ev_rtls_id::test_sid   = (statement_id) 0;
boolean ev_rtls_id::last_test_state = ev_False;
char ev_rtls_id::test_args[]        = "";
boolean ev_rtls_id::LastTestIsRtls  = ev_False;


// D. Snitily 3/97: Added initialization.
ev_rtls_log *ev_current_rtls_log_ptr = NULL;



/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/

class ev_rtls_id_data;

#if 0
class ev_rtls_id_WhereStack : public ev_BaseWhereStack
{
	private:
		const ev_rtls_id_data * data_ptr;
		ev_rtls_id_WhereStack();			/* Not implemented */
		ev_rtls_id_WhereStack(ev_rtls_id_WhereStack&);	/* Not implemented */
		operator=(ev_rtls_id_WhereStack&);	/* Not implemented */
	public:
		ev_rtls_id_WhereStack(const ev_rtls_id_data*ptr, const char*file, int line) :
			ev_BaseWhereStack(file,line), data_ptr(ptr) {};
		~ev_rtls_id_WhereStack() {};
		const char*		UserStackTraceback() const;
};	/* class ev_rtls_id_WhereStack */
#endif

class ev_rtls_id_data {

    private:
/* ***************************************************************************** */
/* trigger log portion */

    char vargs[EVr_MAX_ARG_BYTES + 1];     /* stack variables */
    EV_TRIG_BIT_FIELD trigger_flags;   /* bit flags returned from trigger call */

/* ***************************************************************************** */
/* parameter checking portion */

    boolean checking_on;	       /* is parameter checking necessary */
    boolean dconf_on;		       /* is dynamic config necessary */
    ev_RTLS_types rtls_type;	       /* type of RTLS / RTUS being executed */
    const char *source_file;		       /* source file name from constructor */
    unsigned32 line_no;		       /* source file line number */
    statement_id statement;	       /* statement id from constructor */
    int32 unit;			       /* pin_def or instance number */
    int d_conf_count;		       /* amount of used elements in d_conf array */
    boolean *status;		       /* PASS / FAIL status of RTLS */
    struct ev_dconf_t d_conf[EV_MAX_DCONF];	/* array of dynamic config variables */
    ev_param_union_t return_values[EVr_MAX_SAVE_RESULTS];
    char test_id[EVr_MAX_TEST_ID_LENGTH];
    EVO_FlowNode *flow_node;   /* changed 5-13-95 VG */
    //ev_rtls_id_WhereStack WhereStack;	/* For error traceback (see WhereStack.hxx) */


    int index;

     public:

    /* Declare an object of this type as the first code in each RTLS. The constructor and
       destructor handle datalogging selection and breakpoints. */
     ev_rtls_id_data (ev_RTLS_types r_type, int32 & pin_def, boolean check_mode, statement_id statement_type,const char *srcfile, unsigned32 lineno, va_list args, int n);
    ~ev_rtls_id_data ();


    boolean bad_result (reg_names reg, int32 value);

    void rtls_process_error (reg_names reg, int value, tr_error_codes_t error);

    void dump ();		       /* dump parameter routine */

    statement_id GetStatementId () const {
	return statement;
    };

    const char *GetTestId () const {
	return test_id;
    };

    EVO_FlowNode *GetFlowNode () const {
	return flow_node;
    };

    const char *CallTheTraceCallback (EV_TRIG_BIT_FIELD trigger_flags) const;


};				       /* class ev_rtls_id_data */

#if 0
const char*
ev_rtls_id_WhereStack::
UserStackTraceback() const
{
    char buffer[500];
    if (data_ptr) {
	const char* callback = data_ptr -> CallTheTraceCallback(EV_TRACE_BEFORE);
	sprintf(buffer,"%s", EV_NS(callback));
    } else sprintf(buffer,"");
    return EV_Buffer::Submit(buffer);
}; /* UserStackTraceback() */
#endif

/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/

#define ALIGNMENT_SIZE 8	       /* Required by the Sparcs (usage requires that this be a
				          power of 2) */

class ev_rtls_log
{
    public:
    ev_rtls_log (int number_of_records);
    ~ev_rtls_log ();
    void DebugDump (FILE * fout = stderr, unsigned int = 0, const char *section = NULL) const;

    void TraceLog (int depth);
    void LogCreateMF (int depth);

    unsigned int NumberOfRecords () const;


     private:
    int size;
    int next_index;
    int loop_count;
    ev_rtls_id_data *log;

     ev_rtls_log ();		       /* Not implemented. */
     ev_rtls_log (ev_rtls_log &);      /* Not implemented. */
     ev_rtls_log operator = (ev_rtls_log &);       /* Not implemented. */

    friend void ev_RtlsLogTrace (ev_rtls_log *, unsigned int, FILE *);


};				       /* ev_rtls_log */


ev_rtls_log::ev_rtls_log (int number_of_records):
size (number_of_records),
next_index (0),
loop_count (0),
log (NULL)
{
    int required_size_per_record = (sizeof (ev_rtls_id_data) + ALIGNMENT_SIZE) & ~(ALIGNMENT_SIZE - 1);

    log = (ev_rtls_id_data *) new char[required_size_per_record * size];	/* Newing chars instead
										   of the ev_rtls_ids
										   because we don't want
										   the individual
										   constructors to be
										   invoked. */
    EV_ASSERT3 (log != NULL, "ev_rtls_log::ev_rtls_log(%d) new [%d*%d] failed!", number_of_records, required_size_per_record, size);
    EV_ASSERT2 ((uintptr_t(log) & (ALIGNMENT_SIZE - 1)) == 0, "ev_rtls_log::ev_rtls_log(%d): new returned improperly aligned!", number_of_records, log);//32_to_64_porting
};				       /* ev_rtls_log constructor */

ev_rtls_log:: ~ ev_rtls_log ()
{
    delete[] (char *) log;
};

unsigned int ev_rtls_log::
NumberOfRecords ()
const
{
    return loop_count ? size : next_index - 1;
};				       /* NumberOfRecords() */



void
ev_rtls_log::DebugDump (FILE * fout, unsigned int indent, const char *)
const
{
    fprintf (fout, "%sev_rtls_log::DebugDump() of %0*tx\n", EV_NS(ev_Indent (indent)), int(sizeof(this)<<1), (uintptr_t)this); // 32_to_64_porting
	fprintf (fout, "%ssize=%d, next=%d, loop count=%d, log=%0*tx\n", EV_NS(ev_Indent (indent + 1)), size, next_index, loop_count, int(sizeof(ev_rtls_id_data*)<<1), (uintptr_t)log); // 32_to_64_porting

	for (int index = NumberOfRecords () - 1; index >= 0; index--) {
	    ev_rtls_id_data *data = &log[index];
	    fprintf (fout, "RtlsLog[%4d]: %0*tx\n", index, int(sizeof(ev_rtls_id_data*)<<1), (uintptr_t)&data); // 32_to_64_porting
	    data -> dump ();
	}
};				       /* DebugDump() */


/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/




/*-------------------------------------------
	Global Data
  -------------------------------------------*/

#define LONG_STRING_LNGTH 500
#define LOG_REV 0
#define NULL_STRING ""


/*-------------------------------------------
	~ev_rtls_id_data()
  -------------------------------------------*/
/* called just prior to the exit of the RTLS routine. */
ev_rtls_id_data:: ~ ev_rtls_id_data ()
{
    if ((tr_sp -> reset_flag == EVs_SOFT_RESET) || (tr_sp -> reset_flag == EVs_HARD_RESET))
	return;
    if (d_conf_count >= EV_MAX_DCONF)
	dump ();
    tr_assert (d_conf_count < EV_MAX_DCONF);
    /* process dynamic config if needed */

    for (int ii = 0; ii < d_conf_count; ii++)
	d_conf[ii].sp_config (unit, d_conf[ii].value);
    d_conf_count = 0;

    switch (rtls_type) {
    case EVr_RTLS_NORM:
	break;
    case EVr_RTLS_TEST:
	if (status != NULL)
	    ev_rtls_id::last_test_state = *status;
	break;
    default:			       /* only breakpoint, datalog, and trace on user's stuff */
	return;
    }

    /* test triggers */

    int before_flags = trigger_flags;  /* datalog use before flags */
    trigger_flags = EV_CURTP -> CheckTrigger (statement, EV_TRIG_AFTER);

    if (trigger_flags & EV_OVERRIDE_FAIL) {
//	*status = TRUE;		       /* pass always */
//	ev_rtls_id::last_test_state = TRUE;
    }

    if (trigger_flags & EV_TEST_ID_ON) {
	trigger_flags = (EV_TRIG_BIT_FIELD) (trigger_flags | EV_CURTP -> CheckTestIdTrigger (test_id, EV_TRIG_AFTER));
    }

    if ((before_flags & EV_DO_DLOG) &&
	(!((before_flags & EV_DLOG_FAIL_ONLY) && (*status)))) {
	CallTheTraceCallback ((EV_TRIG_BIT_FIELD)(EV_DO_DLOG | ((EV_CURTP -> CheckTrigger (statement,EV_TRIG_BEFORE)) & EV_OVERRIDE_FAIL)));
    }
    if (trigger_flags != EV_DO_NOTHING) {
	if ((trigger_flags & EV_DO_TRACE) &&
	    (!((trigger_flags & EV_TRACE_FAIL_ONLY) && (*status)))) {
	    const char *buff = CallTheTraceCallback (trigger_flags);
	    if (trigger_flags & EV_DO_TRACE) {
		EV_ASSERT3 ((buff != NULL), " NULL Trace returned from %s (%d) - FLAGS = 0x%X",
			    statement_id_to_name (statement), statement, trigger_flags);
		fprintf (stdout, "%s %s\n", EV_NS(test_id), EV_NS(buff));
	    }
	}			       /* end of trace */

	if (trigger_flags & EV_DO_BREAKPOINT) {	/* process breakpoint */
	    /* If EV_BREAK_FAIL_ONLY is false or status is false then do breakpoint */
	    if (!((trigger_flags & EV_BREAK_FAIL_ONLY) && (*status)))
		EV_BreakPoint (CallTheTraceCallback (EV_DO_TRACE));
	}
    }
}

const char *ev_rtls_id_data::
CallTheTraceCallback (EV_TRIG_BIT_FIELD Trigger_flags)
const
{
    char *(*func_ptr) (...);
    func_ptr = (char* (*) (...))statement_id_to_function (statement);
    if (func_ptr == NULL) {
	char buffer[80];
	sprintf (buffer, "No Callback available for %s!", EV_NS(statement_id_to_name (statement)));
	TR_DEBUG1 (RTLS_IDENTIFY, BIT_0, FALSE, "No call-back for RTLS %s", statement_id_to_name (statement));
	return (char *) EV_Buffer::Submit (buffer);
    }
    return func_ptr (Trigger_flags, source_file, line_no, /*(va_list)*/ vargs); // 32_to_64_porting
};				       /* CallTheTraceCallback() */

/*-------------------------------------------
	ev_rtls_id_data::ev_rtls_id_data()
  -------------------------------------------*/
 /* Performs initializations which are required by trace, breakpoint, and datalog routines. This
    constructor should be the called as the first executible statement in an rtls_module. Rtls_id
    saves the parameters passed.
 
 The sourcefile and lineno parameters should be passed the arguments of the RTLS module (they
    should identify the location where the RTLS module is called, not the location in the RTLS
    module where this trace routine is called).  The call_back parameter is used to format the
    parameters to the RTLS procedure (this formatting normally takes ~500us compared to the ~20us
    for the rest of this routine, therefore, the formatting routines are only called when needed).
    The call_back formatting routine is a function supplied by the caller, or NULL if none is
    provided. */

ev_rtls_id_data::ev_rtls_id_data (
				  ev_RTLS_types r_type, int32 & pin_def, boolean /* check_mode */,
				  statement_id statement_type,
				  const char *sourcefile,	/* Filename of the routine calling the RTLS */
				  unsigned32 lineno,	/* Line in the above sourcefile where the
							   RTLS was called */
				  va_list args,	/* parameters to pass to the call_back routine */
                                  int n          // Number bytes in args
                                ) : 
   trigger_flags( EV_DO_NOTHING ),
				checking_on (FALSE),			/* May be set in the body of the constructor */
				dconf_on (FALSE),			/* ditto */
				rtls_type(r_type),
				source_file( sourcefile ? sourcefile : "Unknown" ),
				line_no( lineno ),
				statement( statement_type ),
				unit(pin_def),				/* May be reset in the body of the constructor */
				d_conf_count(0),
				status(NULL),				/* Will be set in the body of the constructor */
//				d_conf(),				/* Not initialized??? */
//				return_values(),			/* Initialized in the body of the constructor */
//				test_id(),				/* Initialized in the body of the constructor */
				flow_node(ev_RunTime.GetEVOFlowNode())  // changed 5-13-95 VG
				//WhereStack(this,sourcefile,lineno)
{
    static boolean dummy_status = TRUE;
    (void) memset ((char *) return_values, 0, sizeof (return_values));
    memset( vargs, 0, sizeof( vargs ));
    strncpy (test_id, EV_CURTP -> GetTestId (), EVr_MAX_TEST_ID_LENGTH);
    test_id[EVr_MAX_TEST_ID_LENGTH-1] = '\0';	/* strncpy doesn't terminate if longer than N */

  /* grab pointer to arguments in stack */

  if (n > EVr_MAX_ARG_BYTES) n = EVr_MAX_ARG_BYTES;

    memmove (vargs, (char *) args, n);

    boolean *pass_fail = va_arg (args, boolean *);	/* pointer to pass / fail status */
    status = pass_fail ? pass_fail : &dummy_status;
    va_end (args);

    if ((tr_sp -> reset_flag == EVs_SOFT_RESET)
	     || (tr_sp -> reset_flag == EVs_HARD_RESET)) {
	checking_on = dconf_on = FALSE;
	if (IS_PGID (pin_def))
	    pin_def -= EV_GROUP_OFFSET;
	return;
    }

    /* ******************************************************************* */
    /* parameter checking prep */

    tr_assert ((statement > FIRST_ID) && (statement < LAST_ID));

    switch (EV_CURTP -> GetParamCheck ()) {

/* NOTE: RTLS parameter checking is always enabled until the TPA server is robust enough to handle all errors */

    case PARAM_FORCE_OFF:
	checking_on = dconf_on = TRUE;
	break;
/*      case PARAM_FORCE_OFF: 	checking_on = dconf_on = FALSE; break;			*/
/*      case PARAM_NORMAL:	checking_on = check_mode; dconf_on = TRUE; break;	*/
    case PARAM_NORMAL:
	checking_on = dconf_on = TRUE;
	break;
    case PARAM_FORCE_ON:
    case PARAM_EXTENSIVE:
    default:
	checking_on = dconf_on = TRUE;
	break;
    }

    switch (rtls_type) {	       /* decide action for each type of RTLS */
    case EVr_RTLS_TEST:
    case EVr_RTLS_NORM:{	       /* normal RTLS execution */
	    if (IS_PGID (pin_def)) {
		EV_PinGroupData *pg_pins = ev_PG_Get_Group_Data (pin_def);
		if (EVr_NOT_RTLS_TEST ())
		    if (!(pg_pins -> GetStatus ())) {
			/* if not in hardware yet, then send to hardware */
			load_pin_group (pin_def, (tr_int_array) pg_pins -> GetPinArray (), pg_pins -> NumOfPins (), __FILE__, __LINE__, TRUE);
			pg_pins -> SetStatus (TRUE);	/* set the flag to true */
		    }
		pin_def -= EV_GROUP_OFFSET;
	    }
	    unit = pin_def;	       /* remember data for parameter checking */
	    break;		       /* continue with constructor */
	}

    case EVr_RTUS:{		       /* normal RTUS execution */
	    if (IS_PGID (pin_def)) {
		EV_PinGroupData *pg_pins = ev_PG_Get_Group_Data (pin_def);
		if (EVr_NOT_RTLS_TEST ())
		    if (!(pg_pins -> GetStatus ())) {
			/* if not in hardware yet, then send to hardware */
			load_pin_group (pin_def, (tr_int_array) pg_pins -> GetPinArray (), pg_pins -> NumOfPins (), __FILE__, __LINE__, TRUE);
			pg_pins -> SetStatus (TRUE);	/* set the flag to true */
		    }
		pin_def -= EV_GROUP_OFFSET;
	    }
	    unit = pin_def;	       /* remember data for parameter checking */
	    return;		       /* no need to do logging */
	}

    case EVr_OBJ_INT:{		       /* object interpretter support */
	    if (IS_PGID (pin_def)) {
		EV_PinGroupData *pg_pins = ev_PG_Get_Group_Data (pin_def);
		if (EVr_NOT_RTLS_TEST ())
		    if (!(pg_pins -> GetStatus ())) {
			/* if not in hardware yet, then send to hardware */
			load_pin_group (pin_def, (tr_int_array) pg_pins -> GetPinArray (), pg_pins -> NumOfPins (), __FILE__, __LINE__, TRUE);
			pg_pins -> SetStatus (TRUE);	/* set the flag to true */
			pin_def = -(pin_def - EV_GROUP_OFFSET);	/* invert for TPA loader */
		    }
		    else
			pin_def -= EV_GROUP_OFFSET;	/* already loaded pin_group */
	    }
	    else
		unit = pin_def;	       /* pin_number input */
	    return;		       /* no need to do logging */
	}

    case EVr_PG_RTLS:		       /* load pin_group RTLS */
	if (IS_PGID (pin_def))
	    pin_def -= EV_GROUP_OFFSET;
	unit = pin_def;
	break;

    default:
	break;
    }

    if (rtls_type == EVr_RTLS_TEST) {  /* last test handling needs this */
	ev_rtls_id::test_sid = statement;
	memmove (ev_rtls_id::test_args, (char *) vargs, EVr_MAX_ARG_BYTES);
    }


    trigger_flags = EV_CURTP -> CheckTrigger (statement, EV_TRIG_BEFORE);
    if (trigger_flags & EV_TEST_ID_ON) {
	trigger_flags = (EV_TRIG_BIT_FIELD) (trigger_flags | EV_CURTP -> CheckTestIdTrigger (test_id, EV_TRIG_BEFORE));
    }
    if ((trigger_flags != EV_DO_NOTHING) && (rtls_type != EVr_PG_RTLS)) {
	if ((trigger_flags & EV_DO_BREAKPOINT) &&	/* process breakpoint */
	    (!(trigger_flags & EV_BREAK_FAIL_ONLY)))
	    EV_BreakPoint (CallTheTraceCallback (EV_TRACE_BEFORE));
    }
}				       /* ev_rtls_id_data::ev_rtls_id_data */

/* ***************************************************************************** */

void
ev_rtls_id_data::dump ()
{
    fprintf (stderr, " trigger_flags = 0x%X\n", trigger_flags);
    fprintf (stderr, " d_conf_count = %d\n", d_conf_count);
    fprintf (stderr, " rtls_type = %d\n", rtls_type);
    fprintf (stderr, " line_no = %d\n", line_no);
    fprintf (stderr, " checking_on = %d\n", checking_on);
    fprintf (stderr, " dconf_on = %d\n", dconf_on);
    fprintf (stderr, " unit = %d\n", unit);
    fprintf (stderr, " status = 0x%tX\n", (uintptr_t)status); // 32_to_64_porting
    fprintf (stderr, " statment = %s\n", EV_NS(statement_id_to_name (statement)));
    fprintf (stderr, " source_file = %s\n", EV_NS(source_file));
    fprintf (stderr, " test_id = %s\n", EV_NS(test_id));
    fprintf (stderr, " flow_node = %08tx\n", (uintptr_t)flow_node); // 32_to_64_porting
}

/* ***************************************************************************** */
/* result checking routines */

boolean
ev_rtls_id_data::bad_result (reg_names reg, int32 value)
{
    if (value < EVe_RTTS_ERRORS)
	return FALSE;

    /* error occured in TPA */
    d_conf_count = 0;		       /* insure dynamic config stays static */

    if (tr_sp -> reset_flag == EVs_RUN_MODE)
	rtls_process_error (reg, value, (tr_error_codes_t) value);

    return TRUE;		       /* bad result found */
}

/* ***************************************************************************** */

void
ev_rtls_id_data::rtls_process_error (reg_names reg, int value, tr_error_codes_t error)
{
    switch (error) {
	case EVe_MULTI_VALUES:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_MULTI_VALUES", 0, source_file, line_no, evR_get_pin_name (unit));
	return;
    case EVe_BAD_REG_NAME:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_BAD_REG_NAME", 0, source_file, line_no);
	return;
    case EVe_PG_NOT_ALLOC:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_PG_NOT_ALLOC", 0, source_file, line_no, value);
	return;
    case EVe_PG_ALLOC:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_PG_ALLOC", 0, source_file, line_no, value, evR_get_pin_name (value));
	return;
    case EVe_PG_SMALL_SIZE:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_PG_SMALL_SIZE", 0, source_file, line_no, evR_get_pin_name (unit), value);
	return;
    case EVe_PG_BAD_VALUE:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_PG_BAD_VALUE", 0, source_file, line_no, value);
	return;
    case EVe_DPS_NAME:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_DPS_NAME", 0, source_file, line_no, unit);
	return;
    case EVe_HCOVI_PINS_ERROR:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_HCOVI_PINS", 0, source_file, line_no, unit);
	return;	
    case EVe_BAD_PIN_NUMBER:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_BAD_PIN_NUMBER", 0, source_file, line_no, evR_get_pin_name (unit));
	return;
    case EVe_BAD_TESTER_PIN:
	/* error information is handled by caller and provides tester hardware data for missing
	   boards */
	return;
    case EVe_UNKNOWN:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_UNKNOWN", 0, source_file, line_no, reg_limits[reg].name, evR_get_pin_name (unit), evR_get_int (value, TRUE));
	return;
    case EVe_UNIT_CONTROL:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_UNIT_CONTROL", 0, source_file, line_no);
	return;
    case EVe_BAD_CRATE:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_BAD_CRATE", 0, source_file, line_no, value);
	return;
    case EVe_INIT_MODE:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_INIT_MODE", 0, source_file, line_no, value);
	return;
    case EVe_ODD_MUX_PIN:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_ODD_MUX_PIN", 0, source_file, line_no, evR_get_pin_name (unit), EV_CURTP -> GetPinLog (unit));
	return;
    case EVe_MUX_PAIR_USED:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_MUX_PAIR_USED", 0, source_file, line_no, evR_get_pin_name (unit), EV_CURTP -> GetPinLog (unit), EV_CURTP -> GetPinLog (unit) + 1);
	return;

    case EVe_FIFO_FULL:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_FIFO_FULL", 0, source_file, line_no);
	return;
    case TRE_TPA_MEMORY:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_TPA_MEMORY", 0, source_file, line_no);
	return;
    case TRE_PG_NOT_FOUND:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_PG_NOT_FOUND", 0, source_file, line_no);
	return;
    case TRE_PG_RECURSIVE:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_PG_RECURSIVE", 0, source_file, line_no);
	return;
    case TRE_PG_OVERFLOW:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_PG_OVERFLOW", 0, source_file, line_no);
	return;

    case EVe_PG_NOT_SIG:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_BAD_SIGNAL_PG", 0, source_file, line_no, evR_get_pin_name (unit));
	return;
    case EVe_PG_NOT_PWR:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_BAD_POWER_PG", 0, source_file, line_no, evR_get_pin_name (unit));
	return;

    case EVe_NO_DATA_READ:
	if (!tr_sp -> config_ck_override)  /* ignore error message if config check override is on */
	    tr_error_handler (ERR_ADVISORY, statement, ERR_TR, "RTLS_REG_NOT_READ", 0, source_file, line_no, evR_get_pin_name (unit), reg_limits[reg].name);
	return;

    default:
	tr_error_handler (ERR_SEVERE, statement, ERR_TR, "RTLS_UNKNOWN", 0, source_file, line_no, reg_limits[reg].name, evR_get_pin_name (unit), evR_get_int (value, TRUE));
	return;
    }
}

/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/
/****************************************************************************************************/



ev_rtls_id::ev_rtls_id (int32 & pin_def, ev_RTLS_types r_type, boolean check_mode, statement_id statement_type,const char *srcfile, unsigned32 lineno, int32 noArgs,...)
{
    if (r_type == EVr_RTLS_TEST)
        LastTestIsRtls = TRUE; 
    
    va_list args;
    va_start (args, noArgs);

    Pointer = new ev_rtls_id_data (r_type, pin_def, check_mode, statement_type, srcfile, lineno, args, noArgs * sizeof(int32));
    va_end( args );
    EV_ASSERT2(Pointer != NULL, "ev_rtls_id::ev_rtls_id(...,%s,%d,...): Memory allocation problem (new returned NULL!)", srcfile, lineno );
};

ev_rtls_id:: ~ ev_rtls_id ()
{
    delete Pointer;
};
boolean
ev_rtls_id::bad_result (reg_names reg, int32 value)
{
    return Pointer -> bad_result (reg, value);
};
void
ev_rtls_id::dump ()
{
    Pointer -> dump ();
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
