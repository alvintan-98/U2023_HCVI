#ifndef OVI_H
#define OVI_H

#include "extm_common.h"
#include "ovi_ops.h"

static const char ovi_sccsid[] = "%Z%\t%M% - %I% - %G%\n";

//05/10 rjn  Increased OVI_BUFF_SIZE to allow for status page

#define OVI_BUFF_SIZE 32000

/* indexed by Cadence Channel number to get slot and pin*/
extern CHANNEL_MAP * ovi_map;
extern CHANNEL_MAP * hvi_map;

typedef struct
{
    int pin;
    unsigned short connection;
    unsigned long connection_flag;
    unsigned short modulation;
    unsigned long modulation_flag;
    bool gate;
    unsigned short mode;
    unsigned long mode_flag;
    float force;
    int meas_range;
    int meas_type;
    float last_meas;
    int last_average;
    float last_sample;
    float clamp_max;
    float clamp_min;
    bool cbit;
}OVI_STATUS;

extern void extm_tester_init(char *, char *);
extern int extm_set_buff_size(unsigned long );
extern void extm_set_tc_debug_flag(int flag);
extern int extm_set_driver_debug_flag(unsigned short);
/* int extm_apdisp(unsigned short *);*/
extern void extm_set_active_hea(int);

#endif
