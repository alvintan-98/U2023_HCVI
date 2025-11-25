#ifndef WDS_OPS_H
#define WDS_OPS_H

#include "sti.h"

#ifndef __cplusplus

#include "DspHs/GDspHs.h"
#include "MSVSDefs.h"

#define STI_INSTRUMENT_WDS 1

EXTM_TAB extm_tab[] = { 
  {"dighs", TM_EXTM_07, STI_INSTRUMENT_WDS}
};

int extm_tab_size = (sizeof (extm_tab) / sizeof (EXTM_TAB));

#endif

static const char wdsops_sccsid[] = "%Z%\t%M% - %I% - %G%";

// 2 channels per board * 6 boards per cage * 4 cages for CXE
#define WDS_MAX_CHANS (2*6*4)

enum
{
  WDS_OP_INIT = WDS_FIRST_OPCODE,
  WDS_OP_CONNECT,
  WDS_OP_DISCONNECT,
  WDS_OP_SETRANGE,
  WDS_OP_SETFILTER,
  WDS_OP_SETCLOCK,
  WDS_OP_SELECTCLOCK,
  WDS_OP_SETTIMEOUT,
  WDS_OP_MEASURESETUP,
  WDS_OP_READ_BINARY,
  WDS_OP_READ_DATA,
  WDS_OP_TRIGGER,

  WDS_OP_MARKER_CONNECT,
  WDS_OP_MARKER_DISCONNECT,
  WDS_OP_MARKER_READ,
  WDS_OP_MARKER_ENABLE,
  WDS_OP_MARKER_DISABLE,
  WDS_OP_MARKER_CLEAR,

  WDS_OP_SETREF,

  WDS_OP_TMU_CONNECT,
  WDS_OP_TMU_DISCONNECT,
  WDS_OP_CHECKCAL,

  WDS_LAST_OPCODE
};

/* flags */
#define WDS_INIT_PERCHAN          0x01
#define DIGHS_SYNCREF             0x02
#define DIGHS_SYNCW               0x04

#endif

