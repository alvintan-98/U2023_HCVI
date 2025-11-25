#ifndef EXTM_DSP_STATUS_H
#define EXTM_DSP_STATUS_H

#include "dsp.h"

static const char dspstatus_sccsidname   [] = "@(#)DSP Status Display Header File - extm_dsp_status.h\n";
static const char dspstatus_sccsidversion[] = "@(#)\tVersion: 1.5\n";
static const char dspstatus_sccsiddate   [] = "@(#)\tLast Modified: 08/29/01";

extern void init_dsp_status(void);
extern int gen_dsp_status(void);

extern int get_dsp_status_args(void);

#endif

