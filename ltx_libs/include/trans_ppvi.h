/*******************************************************************************
 *             Copyright 2009, LTX/Credence Corporation, Westwood, MA
 *
 * Author: Ken Basque
 * trans_ppvi.h  --  
 * 
 *******************************************************************************
 */

#ifndef TRANS_PPVI_H
#define TRANS_PPVI_H

#include "include/cmanag.h" 
#include "include/sock_ipc.hxx" 
#include "include/ltx_std.h"  
#include "include/filename.hxx"
#include "include/translator.h"
#include "include/translator_defs.h"

/////////////////
///////////////// PULLED FROM /vobs/testscape/Source/IDrivers/Ppvi/PpviBoard.h
/////////////////
#define PPVI_BAND_NOCHANGE      0.0
#define PPVI_BAND_DEFAULT       PPVI_BAND_NOCHANGE

typedef enum
{
    PPVI_RANGE_100V = 0,
    PPVI_RANGE_X50_MOD_POS,
    PPVI_RANGE_X50_MOD_NEG,
    PPVI_RANGE_X5_MOD_POS,
    PPVI_RANGE_X5_MOD_NEG,
    PPVI_RANGE_50V,
    PPVI_RANGE_25V,
    PPVI_RANGE_10V,
    PPVI_RANGE_5V,
    PPVI_RANGE_2P5V,
    PPVI_RANGE_10A,
    PPVI_RANGE_500MA,
    PPVI_RANGE_50MA,
    PPVI_RANGE_5MA,
    PPVI_RANGE_500UA,
    PPVI_RANGE_50UA,
    PPVI_RANGE_5UA,
    PPVI_RANGE_AUTO,
    PPVI_RANGE_NO_CHANGE
}   PPVI_RANGES;

#define PPVI_RANGE_MAX PPVI_RANGE_AUTO

typedef enum
{
    PPVI_MODE_VOLTAGE = 0,
    PPVI_MODE_CURRENT,
    PPVI_MODE_DIFFERENTIAL,
    PPVI_MODE_VMETER_LS,
    PPVI_MODE_VMETER_HS,
    PPVI_MODE_POS_RAIL,
    PPVI_MODE_NEG_RAIL
}   PPVI_CHANNEL_MODE;

typedef enum
{
	PPVI_INTERNAL = 0,
	PPVI_ASYNC_TRIGGER,
    PPVI_SYNC
}   PPVI_MEASURE_MODE;

typedef enum
{
	PPVI_CPU = 0,
    PPVI_SYNCBUS
}   PPVI_GATE_SOURCE;

typedef enum
{
	PPVI_EDGE = 0,
    PPVI_LEVEL
}   PPVI_GATE_TRIG_MODE;

typedef enum
{
    PPVI_GATEOFF_HIGH_Z = 0,
    PPVI_GATEOFF_LOW_Z,
    PPVI_GATEOFF_DEFAULT
}   PPVI_GATEOFF_MODE;

typedef enum
{
    PPVI_GATE_COMMAND_ON = 0,
    PPVI_GATE_COMMAND_OFF_LOW_Z,
    PPVI_GATE_COMMAND_OFF_HIGH_Z
}   PPVI_GATE_COMMAND;

typedef enum
{	
	PPVI_MOD_100V_NORMAL = 0,
	PPVI_MOD_100V_INVERTED,
	PPVI_MOD_10V_NORMAL,
	PPVI_MOD_10V_INVERTED
}   PPVI_MODULATION;

typedef enum
{	
	PPVI_MOD_DUT = 0,
	PPVI_MOD_DGS,
	PPVI_MOD_ABUS3,
	PPVI_MOD_ABUS4,
	PPVI_MOD_DISC
}   PPVI_MODULATION_SOURCE_INCOMPLETE;

typedef enum
{	
	PPVI_MODULATION_DUT = 0,
	PPVI_MODULATION_ABUS,
	PPVI_MODULATION_DISC
}   PPVI_MODULATION_SOURCE;

typedef enum
{
	PPVI_LOCAL = 0,
	PPVI_REMOTE,
    PPVI_VM,
    PPVI_DISCONNECTED
}   PPVI_CONNECTION_MODE;

typedef enum
{
	PPVI_GATE_SWITCH = 0,
	PPVI_HOT_SWITCH
}   PPVI_SWITCH_MODE;

typedef enum
{	
	PPVI_RELAY_OPEN = 0,
	PPVI_RELAY_CLOSE
}   PPVI_RELAY_COMMAND;

typedef enum
{	
	PPVI_RELAY_FORCE = 0,
	PPVI_RELAY_SENSE,
	PPVI_RELAY_MEASURE_SENSE,
	PPVI_RELAY_CALIBRATION,
	PPVI_RELAY_HF_TO_HS,
	PPVI_RELAY_HS_TO_MS,
	PPVI_RELAY_OUTPUT     // FORCE and SENSE.
}   PPVI_RELAY_SET;

typedef enum
{	
	PPVI_RELAY_MOD_DUT = 0,
	PPVI_RELAY_MOD_DGS,
	PPVI_RELAY_MOD_ANA3,
	PPVI_RELAY_MOD_ANA4
}   PPVI_MOD_RELAY;

typedef enum
{	
	PPVI_RELAY_GS_GND = 0,
	PPVI_RELAY_CAL_GND
}   PPVI_GS_RELAY;

typedef enum
{	
	PPVI_ALARM_NONE = 0,
	PPVI_ALARM_POSITIVE,
	PPVI_ALARM_NEGATIVE,
	PPVI_ALARM_BOTH
}   PPVI_CLAMP_ALARM_STATE;

typedef enum
{	
	PPVI_ALARM_OK = 0,
	PPVI_ALARM_GATE,
	PPVI_ALARM_DUTY,
	PPVI_ALARM_GATE_BOTH
}   PPVI_GATE_ALARM_STATE;

typedef enum
{	
	PPVI_RAIL_40V = 0,
	PPVI_RAIL_100V
}   PPVI_POWER_RAIL;

// SyncBus Control Lines
typedef enum {
    SYNCBUS_LINE_1 = 0,
    SYNCBUS_LINE_2,
    SYNCBUS_LINE_3,
    SYNCBUS_LINE_4,
    SYNCBUS_LINE_5,
    SYNCBUS_LINE_6,
    SYNCBUS_LINE_7,
    SYNCBUS_LINE_8,
    SYNCBUS_LINE_DISABLED,
	NUM_SYNCBUS_LINES = SYNCBUS_LINE_DISABLED
} SYNCBUS_LINE;

extern void  trans_ppvi ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp);



#endif

