//////////////////////////////////////////////////////////////////////
//             Copyright 2003, LTX Corporation, Westwood, MA
//
// Author: David Phu
// alarms_def.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include "alarms_def.hxx"
#include <stdlib.h>

/* Alarm levels description */
const char *alarm_level_desc_array[] = {"Undefined Alarm Level", "Personal Safety", "Equipment Safety",
    "Parameter Control Warning", "Parameter Control Error", "Irrecoverable Error",
    "Equipment Warning", "Attention Flag", "Data Integrity", "MAXIMUM ALARM LEVEL"};


/* Alarm types description */
const char *alarm_type_desc_array[] = {"Undefined Alarm ID", "PWR_UP_ERROR", 
    "RUNTIME_ERROR", "HARDWARE_FAILURE", "MAXIMUM ALARM ID"};



const char *get_alarm_level_description(ALARM_LEVEL level)
{  
    if (level > UNDEFINED_LEVEL && level < MAX_ALARM_LEVEL)
	return alarm_level_desc_array[level];
    else
	return alarm_level_desc_array[0];
}


const char *get_alarm_description(ALARM_TYPE alarmID)
{
    if (alarmID > UNDEFINED_TYPE && alarmID < MAX_TYPE)
	return alarm_type_desc_array[alarmID];
    else
	return alarm_type_desc_array[0];
}


ALARM_LEVEL get_alarm_level(ALARM_TYPE alarmID)
{
    switch (alarmID) 
    {
    case PWR_UP_ERROR:
	return EQUIPMENT_WARNING;
    case RUNTIME_ERROR:
	return IRRECOVERABLE_ERROR;
    case HARDWARE_FAILURE:
	return IRRECOVERABLE_ERROR;
    default:
	return UNDEFINED_LEVEL;
    }
}



//
// Local Variables:
// c-file-style: "ltx"
// End:
//

