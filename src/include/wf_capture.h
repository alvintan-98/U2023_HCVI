#if !defined(WF_CAPTURE_H) 
#define WF_CAPTURE_H
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

        Module: wf_capture.h

        Created: M. Deome 1-28-92

        Purpose: Common data structures between TPA & TC for Waveform Capture
			operations.

        Example:

        Performance:

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:

        History:

 ***************************************************************************/

#include <stage_dependencies.h>
#include <Segments.hxx>

#define EVW_MAX_MARKERS	4		        /* T1, T2, T3, T4 */
#define EVw_MAX_CYCLE_SCAN      256		/* number of vectors in capture scan  */
#define EVw_MAX_PID_TYPES	3		/* number of pattern id's collected */
#define EVw_FT_FMT_MASK		0x30
#define EVw_FT_FMT_SHIFT	4
#define EVw_RE_ACT_MASK_BIT	0x4		/* Active strobe master mask */
#define EVw_RE_FLT_MASK_BIT	0x8		/* Float strobe master mask */
#define EVw_RE_VL_BIT		0x10		/* Valid level bit in RELSC */
#define EVw_RE_MASK_MASK	(EVw_RE_ACT_MASK_BIT | EVw_RE_FLT_MASK_BIT)
#define EVw_RE_HS_LOG_OFF	0x2
#define EVw_RE_HS_LOG_ON	0x3
#define EVw_TRIG_ON_COUNT_ON	0x4800
#define EVw_TRIG_ON_COUNT_OFF	0x4000

#define EVw_TG1		        0
#define EVw_TG2			1
#define EVw_TG3			2
#define EVw_TG4			3

#define EVw_CGDEL		0
#define EVw_CGWID		1
#define EVw_CGPER		2

#define EVw_IS_MUX_DRIVE	0x1
#define EVw_IS_MUX_COMPARE	0x2

#define EVw_ACTIVE_FAIL		0x1
#define EVw_FLOAT_FAIL		0x2

#define EVw_RESP_FL_STATE	0x0		/* float state */
#define EVw_RESP_HI_STATE	0x1		/* high state */
#define EVw_RESP_LO_STATE	0x2		/* low state */
#define EVw_RESP_IL_STATE	0x3		/* illegal state */

#define EVw_MAX_TRANSITIONS	3840		/* 4096-256=3840 (minus 256 for cal overhead) limited by the log size  */
extern double const EVw_RESOLUTION;
extern double const WFC_NUM_TICKS;
#define EVw_DMM_FATSPTR_MAP     0xAA00		/* The MAP field in FATSPTR is used to determine if the system is in DMM -
						 This field no longer exists for FATSPTR on FX1. Used by HFM code. */

#define EVw_MAX_TRANSITIONS_TAX	10		/* Used to make the array bigger, so as we don't do array bound violations */
#define EVw_DO_BACKUP		-1
#define EVw_RESTORE_BACKUP	-2
#define EVw_STOP_CONT_PATTERN	-3
#define EVw_EXEC_GLOBAL		-4
#define EVw_DO_SCOPE_BACKUP	-5
#define EVw_STROBE_FAILMODE	-6
#define EVw_LEVELS_BACKUP	-7
#define EVw_LEVELS_WRITE	-8
#define EVw_LEVELS_RESTORE	-9

/* Status values returned by TPA drivers to the Ev_exec WFCapture */
#define EVw_GLOBAL_PASS		0
#define EVw_TCI_IN_SCAN		-1
#define EVw_TCI_COUNTS		-2
#define EVw_STILL_IN_CONT_MODE	-3
#define EVw_RAN_IN_CONT_MODE	-4
#define EVw_MANAGED_POWER_TIMEOUT -5
#define EVw_MANAGED_POWER_ERROR	-6

/* ***************************************************************************** */

enum  EVw_ls_drive_control {
  EVW_NORM_MODE			= 0x0,
  EVW_ARZ_NORM			= 0x1,
  EVW_FRZ_NORM			= 0x2,
  EVW_ANRZ_NORM			= 0x3,
  EVW_SYNC_MODE			= 0x4,
  EVW_EFM_MODE			= 0x8,
  EVW_DRIVE_OFF			= 0x40,

  EVW_ARZ_EFM= (EVW_ARZ_NORM | EVW_EFM_MODE),
  EVW_FRZ_EFM= (EVW_FRZ_NORM | EVW_EFM_MODE),
  EVW_ANRZ_EFM= (EVW_ANRZ_NORM | EVW_EFM_MODE),
  EVW_ARZ_SYNC= (EVW_ARZ_NORM | EVW_SYNC_MODE),
  EVW_FRZ_SYNC= (EVW_FRZ_NORM | EVW_SYNC_MODE),
  EVW_ANRZ_SYNC= (EVW_ANRZ_NORM | EVW_SYNC_MODE),

  EVW_WF_TYPE= (EVW_EFM_MODE | EVW_SYNC_MODE)
};
#define EVW_NUM_DRIVE_LOWSPEED          8

enum  EVw_ls_compare_control {
  EVW_CP_NORM,
  EVW_CP_VALID_LEVEL,
  EVW_CP_OFF
};
#define EVW_NUM_COMPARE_LOWSPEED        2

enum evW_ls_type_t {
   EVw_LS_NORMAL,
   EVw_LS_PRIM_SYNC,
   EVw_LS_ALT_SYNC
};

enum EVc_HFM_t {
    EVc_NMM,
    EVc_DMM,
    EVc_TMM,
    EVc_QMM
};

enum EVw_capture_flags {
    EVw_CAPTURE_VIRGIN    = 0x00000000,
    EVw_SCOPE_MODE        = 0x00000001,
    EVw_SS_MATING_PIN     = 0x00000002
};

/* ***************************************************************************** */

struct EVw_global_struct_t {			/* total 52 bytes at present - 13312 in array */
  int32 pid[EVw_MAX_PID_TYPES];			/* pattern id of CPM & DPM vectors */
  int32 offset[EVw_MAX_PID_TYPES];		/* offset into CPM & DPM pattern of vector */
  char status;	                                /* pass / fail state */
  char open_pad: 2;                             /* available space */
  int32 pltsa: 6;                               /* pltsa for Vx4 HFM period lookup */
  short scan_bit;
  tr_float_t period;				/* period value of vector */
  tr_float_t pacc;				/* period acc of vector */
  unsigned count;
  int32 wsource;				/* waveform source */
  int x_addr;					/* x-address for scramble memories */
  int y_addr;					/* y-address for scramble memories */
  int action_info;				/* action bus bits */
};

struct EVw_fire_capture_struct_t {
  int32 start_pid;
  int32 start_offs;
  int32 start_count;
  int32 num_cycles;
  int32 vseg_id;
  bool lores_enabled;               // Use Low Resolution mode for capture
  int lores_wf_capture_divider;     // Divider setting to use in Low Resolution mode
  ev_SiteNumber site;
};

struct evW_register_storage_t {
  reg_names reg;
  int32 value;
};

#define EVW_MAX_DRIVE_MARKERS 4
#define EVW_MAX_CMP_MARKERS   4

struct EVw_plog_struct_t {
  int32 Attr[4];         // This should be same as the size of Vx6_Attr.
  uint32_t phase_b : 1;
  uint32_t pltsa : 6;
  uint32_t flags : 25;
  tr_float_t drv_markers[EVW_MAX_DRIVE_MARKERS];
  tr_float_t cmp_markers[EVW_MAX_CMP_MARKERS];
};

enum EVw_PatSelectType {
    EVw_CPM  = 0,
    EVw_DPM  = 1,
    EVw_SCAN = 2,
    EVw_APG  = 3,
    EVw_DSPS = 4,
    EVw_CXS  = 5,
    EVw_DASH = 6,
    EVw_DXS  = 7
};

enum EVw_PatternType {
    EVW_UNKNOWN_TYPE = 0,
    EVW_DPMO_PATTERN = 1,
    EVW_DPMOS_PATTERN = 2
};

struct EVw_pat_type_info_t 
{
    int32 dpm_pid;
    EVw_PatternType pat_type;
};


struct EVw_DNT_RepeatLookupT {
    unsigned16  RandomValue;                            /* Psuedo random value - forward lookup */
    unsigned16  ActualRepeat;                           /* User repeat value - reverse lookup */
};

typedef unsigned32	evW_trans_num;

struct evW_rlog_struct_t {
  evW_trans_num transitions[EVw_MAX_TRANSITIONS + EVw_MAX_TRANSITIONS_TAX];
  char states[EVw_MAX_TRANSITIONS + EVw_MAX_TRANSITIONS_TAX];
  float HighCal;
  float LowCal;
};

struct evW_setup_capture_levels_t {
    int32 Channel;
    tr_float_t Value;
};

#define EVW_SETUP_CAPTURE_LEVELS_SIZE (sizeof (evW_setup_capture_levels_t) / sizeof (int32))

struct evW_setup_capture_levels_storage_t {
    int32 Channel;
    int32 Spare; /* for 64 bit alignment */
    tr_float_t Low;
    tr_float_t High;
};


struct evW_register_seg_storage_t {
  reg_names reg;
  int32 mask; // mask of bits to be saved and restored, must include WP bits
  int32 value[ev_MaxSegment];
};

void evW_SaveRestore(boolean Save, struct evW_register_storage_t *regs, int t_pin, int num_elems);
void evW_GetLoResSettings (int tester_pin, bool &enabled, int32 &multiplier);
double evW_GetCaptureResolution(int t_pin);
extern evW_trans_num evW_capture_times[EVw_MAX_TRANSITIONS + EVw_MAX_TRANSITIONS_TAX];
extern char evW_capture_states[EVw_MAX_TRANSITIONS + EVw_MAX_TRANSITIONS_TAX];
extern int32 evW_num_states;
extern int32 evW_num_passes[ev_MaxSegment];
extern int32 evW_pass_num[ev_MaxSegment];

extern int32 evW_CPMALog[ev_MaxSegment][EVw_MAX_CYCLE_SCAN + 8];
extern int32 evW_DPMALog[ev_MaxSegment][EVw_MAX_CYCLE_SCAN + 8];
extern int32 evW_PeriodSelect[ev_MaxSegment][EVw_MAX_CYCLE_SCAN + 8]; 
extern float evW_PerValues[EVw_MAX_CYCLE_SCAN + 8];
extern int32 evW_LastNumCycles[ev_MaxSegment];
extern EVw_pat_type_info_t evW_DPMOinfo[ev_MaxSegment][EVw_MAX_CYCLE_SCAN + 8];
#endif              /* if !defined WF_CAPTURE_H        */
