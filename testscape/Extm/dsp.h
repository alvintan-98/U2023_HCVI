#ifndef DSP_H
#define DSP_H

#include "Dsp/GDsp.h"
#include "GOemTester.h" // to get OEM_TESTHEAD_SLOTS definition

static const char dsp_sccsid[] = "@(#)\tdsp.h - 1.1 - 02/15/02";

#define DSP_BUFF_SIZE 32000

/* indexed by Cadence Channel number to get slot and pin*/
#define DSP_DIG  1
#define DSP_AWG  2
#define DSP_NONE 0

#define DSP_SRANGE        0x0001
#define DSP_SOFFSET       0x0002
#define DSP_SFULLSCALE    0x0004
#define DSP_SCONNECTION   0x0008
#define DSP_SFILTER       0x0010


extern void extm_tester_init(char *, char *);
extern int extm_set_buff_size(unsigned long );
extern void extm_set_tc_debug_flag(int flag);
extern int extm_set_driver_debug_flag(unsigned short);
extern void extm_set_active_head(int);
#endif
