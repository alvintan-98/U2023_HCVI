#ifndef TRIGGER_H
#define TRIGGER_H
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: trigger.h

	Created: Don Organ, April 16, 1990
                 Ivy Chow, Aug. 27, 1990

	enum types from trigger.hxx to be used in .c files.

 ***************************************************************************/
#ifndef EV_ENUM_HXX
#include <ev_enum.hxx>
#endif

/*---------------------------------------------------------------------------
	enum EV_TRIG_ACTION_TYPE
    Used in the class EV_TriggerAction to define the private data TrigAction.
  ---------------------------------------------------------------------------*/
enum  EV_TRIG_ACTION_TYPE {
   EV_TRIG_NO_ACTION = -1,
   EV_TRIG_DATALOG,
   EV_TRIG_BREAKPOINT,          /* break before or after */
   EV_TRIG_BREAKDURING,         /* break during */
   EV_TRIG_TRACE_ON,            /* turn on global trace */
   EV_TRIG_TRACE_OFF,           /* turn off global trace */
   EV_TRIG_TRACE_LOCAL,         /* turn on trace only for this rtls */
   EV_TRIG_EXEC_EXPRESSION,     /* Can set/modify counters and timers and call user
                                functions within an expression */
   EV_TRIG_EXEC_OBJECT,
   EV_TRIG_OVERRIDE_FAIL       /* treat all fails to be passes */
};

/*---------------------------------------------------------------------------
        enum EV_TRIG_BIT_FIELD
 ---------------------------------------------------------------------------*/
enum  EV_TRIG_BIT_FIELD {
    EV_DO_NOTHING = 0, 
    EV_DO_DLOG = 0x1,
    EV_DLOG_FAIL_ONLY = 0x2,
    EV_DO_BREAKPOINT = 0x4,
    EV_DO_BREAKPOINT_DURING = 0x8,
    EV_BREAK_FAIL_ONLY = 0x10,
    EV_DO_TRACE = 0x20,
    EV_TRACE_FAIL_ONLY = 0x40,
    EV_TRACE_BEFORE = 0x80,        	/* used by rtls_callbacks for TRACE_BEFORE in Breakpoint stack */
    EV_EXTENDED_TRACE = 0x100,
    EV_TEST_ID_ON = 0x200,
    EV_OVERRIDE_FAIL = 0x400,
    EV_EXEC_LAST_TEST = 0x1000,		/* used for last test execution support on RTLS */
    EV_DLOG_FAIL_FUN_PAT = 0x2000,
    EV_DLOG_FAIL_FUN_WAV = 0x4000,
    EV_DLOG_ON_ALL = 0x8000,		/* marker to identify datalog on condition */
    EV_DLOG_NO_ENGR = 0x10000,		/* marker to identify datalog fail only condition without FunPat or FunWav */
    EV_DLOG_DO_TRIG = 0x20000,		/* marker to identify datalog trigger is used */
    EV_DLOG_MSDI_FAILONLY_FLAG = 0x40000,	/* flag to indicate datalog reset to fail only in msdi etic */

    EV_DLOG_NON_ENGR_BITS = (EV_DLOG_ON_ALL | EV_DLOG_NO_ENGR),
    EV_DLOG_ENGR_BITS = (EV_DLOG_FAIL_FUN_PAT | EV_DLOG_FAIL_FUN_WAV),
    EV_DLOG_FAIL_TEST_BITS = (EV_DLOG_ON_ALL | EV_DLOG_FAIL_ONLY),
    EV_DLOG_BIT_FIELDS = (EV_DO_DLOG | EV_DLOG_FAIL_ONLY | EV_DLOG_NON_ENGR_BITS | EV_DLOG_ENGR_BITS)
};

/*-----------------------------------------------------------------------------
        enum EV_TRIG_TYPE
    Used in the class ev_trigger to indicate this object belong to before_array
    or after_array.
  ---------------------------------------------------------------------------*/
enum  EV_TRIG_TYPE {
    EV_TRIG_BEFORE,
    EV_TRIG_AFTER
};


#endif /* !TRIGGER_H */
