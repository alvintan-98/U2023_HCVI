#ifndef OVI_OPS_H
#define OVI_OPS_H

#include "sti.h"
#include "include/extm_opcodes.h"

static const char oviops_sccsid[] = "%Z%\t%M% - %I% - %G%\n";

#ifndef __cplusplus

#define STI_INSTRUMENT_OVI 0
#define STI_INSTRUMENT_HVI 1

EXTM_TAB extm_tab[] = { 
  {"ovi", TM_EXTM_01, STI_INSTRUMENT_OVI},
  {"vi16", TM_EXTM_01, STI_INSTRUMENT_HVI}};

int extm_tab_size = (sizeof (extm_tab) / sizeof (EXTM_TAB));

#endif

//#ifdef COBRA

#define OVI_MAX_CHANS (8*20*4) //SPR 101910
#define HVI_MAX_CHANS (16*19*4) // SPR 110644
//#define OVI_MAP_NAME  "cobra_ovi"
//#define HVI_MAP_NAME  "cobra_vi16"

//#else

//#define OVI_MAX_CHANS (8*8)
//#define HVI_MAX_CHANS (16*8)
#define OVI_MAP_NAME  "ovi"
#define HVI_MAP_NAME  "vi16"

//#endif // COBRA

#define VI_MAX_CHANS  (OVI_MAX_CHANS > HVI_MAX_CHANS)?OVI_MAX_CHANS:HVI_MAX_CHANS

#define INSTRUMENT_OVI 1
#define INSTRUMENT_HVI 2



enum
{
  OVI_SETV = OVI_FIRST_OPCODE,
  OVI_SETI,
  OVI_SET_NORMAL,
  OVI_SET_NORMAL_NO_CHAN,
  OVI_SET_EXTENDED,
  OVI_SET_EXTENDED_NO_CHAN,
  OVI_CONN_MODULATION,
  OVI_DISCONN_MODULATION,

  OVI_MEASV,
  OVI_MEASV_DIFF,
  OVI_MEASI,
  OVI_MEAS_SYNCREAD,

  OVI_RESET,
  OVI_READ_REGISTER,
  OVI_SET_REGISTER,

  OVI_CONN_LOCAL,
  OVI_CONN_REMOTE,
  OVI_CONN_VM,
  OVI_CONN_REMOTEHIZ,
  OVI_DISCONN_OUTPUT,

  OVI_CONN_GROUND_SENSE,

  OVI_OPEN,
  OVI_CLOSE,
  OVI_CBITS,
  OVI_CBITS_NO_CHAN,
  
  OVI_GATE_ON,
  OVI_GATE_OFF,

  OVI_READ_ALARMS,
  OVI_CLEAR_ALARMS,

  OVI_CHECK_CAL,

  OVI_CONNECT_CAL,
  OVI_DISCONNECT_CAL,

  OVI_READ_ALLALARMS,

  OVI_OP_READRANGE,
  
  OVI_OP_READ_FIFO_CAPTURE_COUNT, //SPR114552_DROTH
  
  OVI_LAST_OPCODE
};

/* CONNECT FLAGS */
#define OVI_CONN_INVERT             0x1
#define OVI_CONN_ANALOG_BUS         0x2
#define OVI_CONN_HOTSWITCH          0x4
#define OVI_CONN_HOTSWITCH_DELAY    0x8
#define OVI_CONN_HOTSWITCH_DELAY_TIME    0x10

/* CONNECT GROUND SENSE FLAGS */
#define OVI_CONN_GS_LOCAL           0x1
#define OVI_CONN_GS_REMOTE          0x2

/* CONNECT TO CALIBRATION FLAGS */
#define OVI_CONN_CAL_HI             0x1
#define OVI_CONN_CAL_LO             0x2

/* SET FLAGS */
#define OVI_SET_LARGECAP       0x1
#define OVI_SET_VRANGE         0x2
#define OVI_SET_SMALLCAP       0x4
#define OVI_SET_IRANGE         0x8

/* MEASURE FLAGS */
#define OVI_MEAS_STRIG              0x0001
#define OVI_MEAS_SSAMP              0x0002
#define OVI_MEAS_POINTS             0x0004
#define OVI_MEAS_AVERAGE            0x0008
#define OVI_MEAS_FIFO               0x0010
#define OVI_MEAS_CPU                0x0020
#define OVI_MEAS_OBSOLETE           0x0040
#define OVI_MEAS_NO_RESET_FIFO      0x0080
#define OVI_MEAS_SYNCBUS_NUMBER     0x0100
#define OVI_MEAS_SYNCBUS_STRING     0x0200

#define OVI_ALARM_CLAMP_POS   0x1
#define OVI_ALARM_CLAMP_NEG   0x2
#define OVI_ALARM_CLAMP       0x3
#define OVI_ALARM_TEMP        0x4
#define OVI_ALARM_ALL         0x7
#define OVI_ALARM_NOCHAN      0x10

#endif
