#ifndef ViBoardEnums_h
#define ViBoardEnums_h

//If this enum is modified, please modify funtions in 
//file /vobs/src/tpa_lib/common/FX1/FX1_ev_TM_vi.cxx
typedef enum
{
    VI_RANGE_44V = 0,   // VI 16B only
    VI_RANGE_16V,
    VI_RANGE_8V,        // VI 16 measure only - VI 16B Force
    VI_RANGE_4V,        // VI 16 only
    VI_RANGE_2V,        // VI 16 measure only
    VI_RANGE_0V,        // OVI only, no cal factors.
    VI_RANGE_1A,        // OVI only
    VI_RANGE_100MA,     // VI 16 only
    VI_RANGE_50MA,      // OVI only      
    VI_RANGE_5MA,
    VI_RANGE_500UA,
    VI_RANGE_50UA,
    VI_RANGE_5UA,
    VI_RANGE_AUTO
}VI_RANGES;


typedef enum
{
    VI_MODE_VOLTAGE = 0,
    VI_MODE_CURRENT,
    VI_MODE_DIFFERENTIAL
}   VI_CHANNEL_MODE;

typedef enum
{	
	VI_RELAY_OPEN = 0,
	VI_RELAY_CLOSE
}   VI_RELAY_COMMAND;

typedef enum
{	
	VI_RELAY_FORCE = 0,
	VI_RELAY_SENSE,
	VI_RELAY_CALIBRATION,
	VI_RELAY_CBITS,
	VI_RELAY_ANALOG_FORCE,
	VI_RELAY_ANALOG_SENSE,
	VI_RELAY_ANALOG_SWITCH,
	VI_RELAY_MOD,
	VI_RELAY_MOD_GS,
	VI_RELAY_OUTPUT     // FORCE and SENSE.
}   VI_RELAY_SET;

typedef enum
{
	VI_LOBAND = 0,
	VI_HIBAND,
	VI_BAND_DEFAULT
}   VI_CONTROL_MODE;

typedef enum
{
	VI_CHAN1 = 1,
	VI_CHAN2,
	VI_CHAN3,
	VI_CHAN4,
	VI_CHAN5,
	VI_CHAN6,
	VI_CHAN7,
	VI_CHAN8,
	VI_CHAN9,
	VI_CHAN10,
	VI_CHAN11,
	VI_CHAN12,
	VI_CHAN13,
	VI_CHAN14,
	VI_CHAN15,
	VI_CHAN16
}VI_CHANNEL;

typedef enum
{	
	OVI_NORMAL = 0,
	OVI_INVERTED,
	OVI_NONE
}OVI_MODULATION;

typedef enum
{	
	VISTATUS_OK = 0,
	VISTATUS_WARNING,
	VISTATUS_ERROR
}VISTATUS;

typedef enum
{	
	VI_ALARM_NONE = 0,
	VI_ALARM_POSITIVE,
	VI_ALARM_NEGATIVE,
	VI_ALARM_BOTH
}VI_ALARM_STATE;

typedef enum
{
	VI_INTERNAL = 0,
	VI_ASYNC_TRIGGER,
        VI_SYNC
}VI_MEASURE_MODE;

typedef enum
{
	VI_LOCAL = 0,
	VI_REMOTE,
        VI_VM,
	VI_REMOTE_HIZ,
        VI_DISCONNECTED
}VI_CONNECTION_MODE;

typedef enum
{
	VI_GATE_SWITCH = 0,
	VI_HOT_SWITCH
}VI_SWITCH_MODE;

#endif
