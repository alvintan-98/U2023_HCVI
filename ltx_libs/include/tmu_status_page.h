/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1986, 1987, 1994 LTX Corporation
 *
 *
 * TMU_STATUS_PAGE.H -- defines for the User TM driver
 *
 * Revision:
 *
 *  11/03/94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                          union alignment on SUNs.
 *  01/20/94    pk      redo TMU_STAT struct to clean up status page display
 *                          for device tool
 *  05/27/89    yur     created.
 *
 */

#ifndef TMU_STATUS_PAGE_H
#define TMU_STATUS_PAGE_H

#define TMU_START_LINE  0
#define TMU_STOP_LINE   1
#define TMU_GATE_LINE   2
#define TMU_HW_LINE     3



typedef union
    {
    FLOAT time ALIGN_WORD;         /* for Interval */
    LWORD count ALIGN_WORD;        /* for Event count, Digitize */
    } TMU_LAST_MEAS;





typedef struct
    {
    TMU_LAST_MEAS last_meas ALIGN_WORD;/* see above */
    WORD meas_mode ALIGN_WORD;         /* Interval, Event, or Digitize */
    WORD start_mode ALIGN_WORD;        /* Immediate, Gated, H/W, H/W Gated, Gated Avg, Gated Once Avg */
    WORD avg_count ALIGN_WORD;         /* <n> in average <n> */
    } TMU_MEAS_DISPLAY;





typedef struct
    {               
    BOOL display ALIGN_WORD;           /* flag to status page code to display this line, or not */
    FLOAT level ALIGN_WORD;            /* trigger level */
    FLOAT hyst ALIGN_WORD;             /* hysteresis */
    FLOAT max ALIGN_WORD;              /* range max */
    WORD func ALIGN_WORD;              /* Start, Stop, Gate, HW */
    WORD source ALIGN_WORD;            /* Comp [ABC], PM Clk <n>, Clk[16][32][64][128]ns */
    WORD pm_clk_num ALIGN_WORD;        /* PM clock line # */
    WORD slope ALIGN_WORD;             /* POs, or Neg */
    WORD chan_input ALIGN_WORD;        /* Buffered, or Direct */
    WORD chan_num ALIGN_WORD;          /* 1, 2, or 3 */
    WORD filter ALIGN_WORD;            /* 100khz, 1mhz, 10mhz, or 100mhz */
    WORD inp_relay ALIGN_WORD;         /* Open, or Closed */
    } TMU_FUNC_DISPLAY;





typedef struct
    {
    FLOAT timeout ALIGN_WORD;
    WORD event_count ALIGN_WORD;
    WORD samples ALIGN_WORD;
    WORD neg_time ALIGN_WORD;          /* Enabled, or Disabled */
    WORD strobe_1 ALIGN_WORD;          /* ST+ */
    WORD strobe_2 ALIGN_WORD;          /* ST- */
    WORD strobe_3 ALIGN_WORD;          /* SP+ */
    WORD strobe_4 ALIGN_WORD;          /* SP- */
    WORD dig_clk_source ALIGN_WORD;    /* Comp [ABC], PM Clk <n>, Clk[16][32][64][128]ns */
    WORD dig_clk_num ALIGN_WORD;       /* PM Clock # */
    WORD slope ALIGN_WORD;             /* Pos, or Neg */
    } TMU_TIME_DISPLAY;





typedef struct
    {
    FLOAT hold_time ALIGN_WORD;
    FLOAT window_time ALIGN_WORD;
    WORD hw_mode ALIGN_WORD;
    WORD hold_count ALIGN_WORD;
    WORD window_count ALIGN_WORD;
    } TMU_HW_WINDOW_DISPLAY;





typedef struct
    {          
    TMU_MEAS_DISPLAY mode_line ALIGN_WORD;
    TMU_FUNC_DISPLAY func_line[4] ALIGN_WORD;
    TMU_TIME_DISPLAY time_line ALIGN_WORD;
    TMU_HW_WINDOW_DISPLAY hw_win_line ALIGN_WORD;
    WORD comp_a_output ALIGN_WORD;                 /* PM Clk <n>, or Disconnected */
    WORD pm_lines ALIGN_WORD;                      /* 1,2,3,4 or any combo */
    WORD divider ALIGN_WORD;                       /* 1, or 8 */
    } TMU_STAT;



#endif /* #ifndef TMU_STATUS_PAGE_H */
