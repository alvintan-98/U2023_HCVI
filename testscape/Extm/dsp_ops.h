#ifndef DSP_OPS_H
#define DSP_OPS_H

#include "sti.h"

#ifndef __cplusplus

#include "Dsp/GDsp.h"

#define STI_INSTRUMENT_AWG 1
#define STI_INSTRUMENT_DIG 2

EXTM_TAB extm_tab[] = { 
  {"dig", TM_EXTM_02, STI_INSTRUMENT_DIG},
  {"awg", TM_EXTM_02, STI_INSTRUMENT_AWG},
  {"dsp", TM_EXTM_02, STI_INSTRUMENT_AWG}};

int extm_tab_size = (sizeof (extm_tab) / sizeof (EXTM_TAB));

#endif

static const char dspops_sccsid[] = "%Z%\t%M% - %I% - %G%";

// 2 channels per board * 6 boards per cage * 4 cages
#define DSP_MAX_CHANS (2*6*4)

enum
{
  DIG_OP_INIT = DSP_FIRST_OPCODE,
  DIG_OP_CONNECT,
  DIG_OP_DISCONN,
  DIG_OP_SETRANGE,
  DIG_OP_SETCLOCK,
  DIG_OP_SETPCLOCK,
  DIG_OP_SETTIMEOUT,
  DIG_OP_GENTRIGGER,
  DIG_OP_MEASURE,
  DIG_OP_READWAVE,
  DIG_OP_READMARKER,
  DIG_OP_ENABLEMARKER,
  DIG_OP_DISABLEMARKER,
  DSP_OP_DEBUG,
  DIG_OP_CHECKCAL,

  AWG_OP_CONNECT,
  AWG_OP_DISCONN,
  AWG_OP_SETFS,
  AWG_OP_SETDCOUTPUT,
  AWG_OP_SETCLOCK,
  AWG_OP_SETPCLOCK,
  AWG_OP_SETMARKER,
  AWG_OP_GENTRIGGER,
  AWG_OP_READMARKER,
  AWG_OP_LOADWAVE,
  AWG_OP_LOADMARKER,
  AWG_OP_START,
  AWG_OP_STOP,
  AWG_OP_CLEARMARKER, 
  AWG_OP_ENABLEMARKER,
  AWG_OP_DISABLEMARKER,
  AWG_OP_WAIT,
  AWG_OP_INIT,
  AWG_OP_SYNCCONN,
  AWG_OP_SYNCDISCONN,
  AWG_OP_CHECKCAL,

  DSP_LAST_OPCODE
};

#define DSP_DEBUG_ON              0x01
#define DSP_DEBUG_OFF             0x00

/* Digitizer flags */
#define DIG_INIT_MEMORY           0x01
#define DIG_INIT_PERCHAN          0x02

#define DIG_CONN_SINGLE_PLUS      0x02
#define DIG_CONN_SINGLE_MINUS     0x03
#define DIG_CONN_BALANCED         0x01
#define DIG_CONN_COAX1            0x04
#define DIG_CONN_COAX2            0x05
#define DIG_CONN_ANALOG_BUS       0x08
#define DIG_CONN_AC               0x10
#define DIG_CONN_DC               0x20
#define DIG_CONN_50OHM            0x40
#define DIG_CONN_HIGHZ            0x80
#define DIG_CONN_CAL_BUS          0x100

#define DIG_SETRANGE_LPFOFF       0x01
#define DIG_SETRANGE_LPF7         0x02

#define DIG_SETPCLOCK_OFF         0x01
#define DIG_SETPCLOCK_MODESINE    0x02
#define DIG_SETPCLOCK_MODESQUARE  0x04

#define DIG_MEASURE_WARR          0x001
#define DIG_MEASURE_MARR          0x002
#define DIG_MEASURE_MEMADR        0x004
#define DIG_MEASURE_SWTRIGGER     0x008
#define DIG_MEASURE_TIMEOUT       0x100
#define DIG_MEASURE_OVERRANGE     0x200

#define DIG_READWAVE_WARR         0x00
#define DIG_READWAVE_FARR         0x01
#define DIG_READWAVE_MWARR        0x02
#define DIG_READWAVE_MFARR        0x03
#define DIG_READWAVE_TIMEOUT      0x04
#define DIG_READWAVE_OVERRANGE    0x08

#define DIG_READMARKER_MWARR      0x04
#define DIG_READMARKER_TIMEOUT    0x08

/* AWG Flags */
#define AWG_CONN_SINGLE_PLUS      0x02
#define AWG_CONN_SINGLE_MINUS     0x03
#define AWG_CONN_BALANCED         0x01
#define AWG_CONN_COAX1            0x04
#define AWG_CONN_COAX2            0x05
#define AWG_CONN_ANALOG_BUS       0x08
#define AWG_CONN_LPF5             0x10
#define AWG_CONN_LPF7             0x20
#define AWG_CONN_BYPASS           0x40
#define AWG_CONN_CAL_BUS          0x100

//#define AWG_SETFS_4V              0x00
#define AWG_SETFS_2V              0x01
//#define AWG_SETFS_1V              0x02
#define AWG_SETFS_0_5V            0x02
//#define AWG_SETFS_0_5V            0x03
#define AWG_SETFS_HIGHZ           0x04
#define AWG_SETFS_50OHM           0x08
#define AWG_SETFS_GAIN            0x10
#define AWG_SETFS_RANGE           0x20
#define AWG_SETFS_OFFSET          0x40

#define AWG_SETDCOUTPUT_HIGHZ     0x01
#define AWG_SETDCOUTPUT_50OHM     0x02

#define AWG_SETPCLOCK_OFF         0x01
#define AWG_SETPCLOCK_MODESINE    0x02
#define AWG_SETPCLOCK_MODESQUARE  0x04

#define AWG_SETMARKER_UNTIL       0x04

#define AWG_READMARKER_MWARR      0x04

#define AWG_LOADWAVE_WARR         0x00
#define AWG_LOADWAVE_FARR         0x01
#define AWG_LOADWAVE_MWARR        0x02
#define AWG_LOADWAVE_MFARR        0x03

#define AWG_START_ADDRESS         0x01
#define AWG_START_LOOP            0x02
#define AWG_START_SWTRIGGER       0x04
#define AWG_START_TRIGGER         0x08

#define AWG_CLEARMARKER_UNTIL     0x04

#define AWG_WAIT_TIMEOUT          0x01

#define AWG_INIT_MEMORY           0x01
#define AWG_INIT_PERCHAN          0x02

#define DSP_TRIGGER_CHAN1         0x00
#define DSP_TRIGGER_CHAN2         0x10
#define DSP_TRIGGER_CHAN3         0x20
#define DSP_TRIGGER_CHAN4         0x30
#define DSP_TRIGGER_CHAN5         0x40
#define DSP_TRIGGER_CHAN6         0x50
#define DSP_TRIGGER_CHAN7         0x60
#define DSP_TRIGGER_CHAN8         0x70
#define DSP_TRIGGER_CHANNEL       0x80
#define DSP_TRIGGER_MASK          0x70
#define DSP_TRIGGER_WORD          0x400
#define DSP_TRIGGER_STRING        0x800

#define SYNCBUS_LINE_WORD         0x40
#define SYNCBUS_LINE_STRING       0x80

#endif

