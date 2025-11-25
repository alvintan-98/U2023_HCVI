#ifndef AWGHS_OPS_H
#define AWGHS_OPS_H

#include "sti.h"

#ifndef __cplusplus

#include "AwgHs/GAwgHs.h"
#include "MSVSDefs.h"

#define STI_INSTRUMENT_WDS 1

EXTM_TAB extm_tab[] = { 
  {"awghs", TM_EXTM_08, STI_INSTRUMENT_WDS}
};

int extm_tab_size = (sizeof (extm_tab) / sizeof (EXTM_TAB));

#endif

static const char awghsops_sccsid[] = "@(#)\tdighs_ops.h - 1.8 - 06/19/02";

// 2 channels per board * 6 boards per cage * 4 cages
#define AWGHS_MAX_CHANS (2*6*4)

enum
{
  AWGHS_OP_INIT = AWGHS_FIRST_OPCODE,
  AWGHS_OP_CONNECT,
  AWGHS_OP_DISCONNECT,
  AWGHS_OP_SETRANGE,
  AWGHS_OP_SETFILTER,
  AWGHS_OP_SETCLOCK,
  AWGHS_OP_SELECTCLOCK,
  AWGHS_OP_LOAD_BINARY,
  AWGHS_OP_LOAD_DATA,
  AWGHS_OP_TRIGGER,

  AWGHS_OP_MARKER_CONNECT,
  AWGHS_OP_MARKER_DISCONNECT,
  AWGHS_OP_MARKER_ENABLE,
  AWGHS_OP_MARKER_DISABLE,
  AWGHS_OP_MARKER_LOAD,
  AWGHS_OP_MARKER_SET,
  AWGHS_OP_MARKER_CLEAR,

  AWGHS_OP_SETREF,
  AWGHS_OP_SETGAIN,
  AWGHS_OP_SETDC,

  AWGHS_OP_START,
  AWGHS_OP_WAIT,
  AWGHS_OP_STOP,

  AWGHS_OP_DEFINE,
  AWGHS_OP_SYNCARM,

  AWGHS_OP_PRESCALE_WAVEFORM,

  AWGHS_OP_UNLOAD,
  
  AWGHS_OP_RESETLIST,

  AWGHS_LAST_OPCODE
};

/* flags */
#define AWGHS_INIT_PERCHAN          0x01
#define AWGHS_INIT_HW               0x02
#define AWGHS_INIT_SW               0x04
#define AWGHS_INIT_FLAG             0x06

#define AWGHS_START_PARTIAL         0x01
#define AWGHS_START_LOOP            0x02
#define AWGHS_START_DUAL            0x04
#define AWGHS_SYNCREF               0x08
#define AWGHS_SYNCW                 0x10
#endif

