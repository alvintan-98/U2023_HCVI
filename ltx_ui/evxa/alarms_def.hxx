/*
//////////////////////////////////////////////////////////////////////
//             Copyright 2003, LTX Corporation, Westwood, MA
//
// Author: David Phu
// alarms_def.h  --  
// 
//////////////////////////////////////////////////////////////////////
*/
#ifndef ALARMS_DEF_H
#define ALARMS_DEF_H

#include <sys/time.h>


/* Alarm levels */
enum ALARM_LEVEL {
    UNDEFINED_LEVEL     = 0,  /* Not specified */
    PERSONAL_SAFETY     = 1,  /* Dangerous to people */
    EQUIPMENT_SAFETY    = 2,  /* Dangerous to the equipment */
    PARA_CTRL_WARNING   = 3,  /* Parameter variation outside of preset limits */ 
    PARA_CTRL_ERROR     = 4,  /* Parameter variation outside of control limits */
    IRRECOVERABLE_ERROR = 5,  /* Intervetion required before normal use of equipment */ 
    EQUIPMENT_WARNING   = 6,  /* An unexpected condition has occurred but operation */
                              /* can continue */      
    ATTENTION_FLAG      = 7,  /* A signal from a process program indicating that */
                              /* a particular step has been reached */ 
    DATA_INTEGRITY      = 8,  /* May cause loss of data */
    MAX_ALARM_LEVEL     = 9   /* Maxium defined level */
};


/* Alarm types */
enum ALARM_TYPE {
    UNDEFINED_TYPE    = 0,  /* Not specified */
    PWR_UP_ERROR      = 1,  /* Power up errors */
    RUNTIME_ERROR     = 2,  /* Runtime errors */
    HARDWARE_FAILURE  = 3,  /* Hardware failures */
    MAX_TYPE          = 4
};

/* get_alarm_level_description(EVX_ALARMS_LEVEL)
 * returns the text description of the alarm level. 
 */
const char *get_alarm_level_description(ALARM_LEVEL level);


/* get_alarm_description(EVX_ALARM_ID alarmID)
 * returns a text description of the alarm identified 
 * by alarmID.
 */
const char *get_alarm_description(ALARM_TYPE alarmID);


/* get_alarm_level(EVX_ALARM_TYPE)
 * returns the specified level of severity for the alarm type.
 * By definition, PWR_UP_ERROR is classified as EQUIPMENT_WARNING,
 * RUNTIME_ERROR as IRRECOVERABLE_ERROR, and HARDWARE_FAILURE 
 * as IRRECOVERABLE_ERROR;
 */
ALARM_LEVEL get_alarm_level(ALARM_TYPE alarmID);


/*
//
// Local Variables:
// c-file-style: "ltx"
// End:
//
*/
#endif

