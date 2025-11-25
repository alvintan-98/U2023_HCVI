/*
**   This source file is the property of LTX Corporation.
**             Copyright 1985-1994, LTX Corporation
**
** pm_status_page.h
**
** Revision History:
**
**  02-04-19    phu     Removed ALIGN_WORD/ALIGN_BYTE from sturcture defs.
**  99-10-06    dlr	    Added vxtrig support for status display.
**  98-04-14    cheil   Added definition of PM Combo clock sources.
**  07-20-94    bkd     Changed ALIGN_WORD to ALIGN_BYTE for BYTE-sized data fields.
**                      Added explicit include of pm_defs.h, instead of assuming
**                          it has been included elsewhere.
**  03-30-94    alski   Added ALIGN_WORD to structs.
**  12-10-91    FLB     Added multiple inclusion protection.
**  09-21-90    FLB     Changed field 'COUNT line_cnt' to 'BYTE line_cnt' and
**                          added field 'BYTE dut_conn' in struct 
**                          PM_LINE_STAT so that the line the DUT is listening to can 
**                          be sent to the status page.
**  06-28-90    FLB     Added definition of STAT_PM_ALLOT_NO_HW so that missing
**                          hardware can be identified on the status page.
**  05-08-90    FLB     Added structures PM_CLOCK_STAT, PM_CLOCK_STAT_T and PM_LINE_STAT.
**                      Moved most of the information from PM_EVENT_STAT indirectly into 
**                          PM_CLOCK_STAT where it now belongs.
**                      Added new table id codes TID_PM_CLOCK_STAT and TID_PM_LINE_STAT
**                          to identify the new tables by.
**                      Added definitions of STAT_PM_ACT_... to define values for the
**                          act_stat field of the PM_CLOCK_STAT_T structure.
**  07-14-89    ajb     added STAT_PM_ constants
**  ??-??-??    ???     original
*/

#ifndef PM_STATUS_PAGE_H
#define PM_STATUS_PAGE_H

#include <util/ltx_trans_path.h>
#include "include/pm_defs.h"

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
/* Table ID codes */
#define TID_PM_EVENT_STAT     0
#define TID_PM_CLOCK_STAT     1
#define TID_PM_LINE_STAT      2
#define TID_PM_CLK_GEN_STAT   3

 /*bit masks*/  

#define STAT_PM_PLL_PMCLKLINE       0x1C00 
#define STAT_PM_MEAS_SEL            0x0038

/*** PM EVENT ***/

/* Event sequence - ev_seq_status */
#define STAT_PM_EVT_SEQ_STOPPED     0
#define STAT_PM_EVT_SEQ_RUNNING     1

/* Interrupt - intr_status */
#define STAT_PM_INTR_NONE           0
#define STAT_PM_INTR_EVENT          1
#define STAT_PM_INTR_STOP           2

/*** PM CLOCK ***/

/* allot_statut */
#define STAT_PM_ALLOT_SHARED        0
#define STAT_PM_ALLOT_UNSHARED      1
#define STAT_PM_ALLOT_AVAIL         2
#define STAT_PM_ALLOT_UNAVAIL       3
#define STAT_PM_ALLOT_NO_HW         4

/* Source - source[] */
#define STAT_PM_SRC_20MHZ           0
#define STAT_PM_SRC_PMLN1           1
#define STAT_PM_SRC_PMLN2           2
#define STAT_PM_SRC_PMLN3           3
#define STAT_PM_SRC_PMLN4           4
#define STAT_PM_SRC_PMLN5           5
#define STAT_PM_SRC_PMLN6           6
#define STAT_PM_SRC_PMLN7           7
#define STAT_PM_SRC_PMLN8           8
#define STAT_PM_SRC_DDS1            9
#define STAT_PM_SRC_DDS2            10
#define STAT_PM_SRC_PLL             11
#define STAT_PM_SRC_20MHZB          12
#define STAT_PM_SRC_1MHZ            13
#define STAT_PM_SRC_CPTRCLK         14
#define STAT_PM_SRC_EXTCLK          15
#define STAT_PM_SRC_SOURCE1         16
#define STAT_PM_SRC_SOURCE2         17
#define STAT_PM_SRC_DUT             18
#define STAT_PM_SRC_INT_REF         19
#define STAT_PM_SRC_DBL_REF         20

/* Edge - edge[] */
#define STAT_PM_RISING_EDGE         0
#define STAT_PM_FALLING_EDGE        1

/* Act_status */
#define STAT_PM_ACT_STOPPED         0
#define STAT_PM_ACT_RUNNING         1
#define STAT_PM_ACT_LO              2
#define STAT_PM_ACT_HI              3
#define STAT_PM_ACT_HIZ             4
#define STAT_PM_ACT_UNDEF           9

/* Start/Stop - start[], stop[] */
#define STAT_PM_ST_BLANK            0
#define STAT_PM_ST_CLK              1
#define STAT_PM_ST_EVT              2




typedef struct
    {          
    BYTE     ev_seq_status ALIGN_BYTE;      /*  0 = STOPPED,  1 = RUNNING       */
    BYTE     intr_status ALIGN_BYTE;        /*  0 = NONE, 1 = EVENT, 2 = STOP   */
    WORD     tot_mem ALIGN_WORD;
    WORD     allot_mem ALIGN_WORD;
    WORD     used_mem ALIGN_WORD;
    } PM_EVENT_STAT;    

typedef struct
    {
    LWORD size ALIGN_WORD;
    PM_EVENT_STAT stat ALIGN_WORD;
    } IN_PM_EVENT_STAT;

typedef struct
    {          
    BYTE     clk_num ALIGN_BYTE;            /* clock number of this clock (1..8)    */
    BYTE     allot_sts ALIGN_BYTE;          /* allotment status (see table)         */
    BYTE     edge ALIGN_BYTE;               /* 1 = FALLING  0 = RISING              */
    BYTE     gated_by ALIGN_BYTE;           /* range 1 - 8                          */ 
    BYTE     act_stat ALIGN_BYTE;           /* (0..4) STOPPED, RUNNING, Lo, Hi, HiZ */
    WORD     source ALIGN_WORD;             /* source of clock's signal (0..20)     */
    WORD     divide_val ALIGN_WORD;         /* range 0 - 65535                      */
    WORD     delay_val ALIGN_WORD;          /*         ""                           */
    WORD     count_val ALIGN_WORD;          /*         ""                           */
    SETUP    start ALIGN_WORD_UNPACKED;
    SETUP    stop ALIGN_WORD_UNPACKED;
    } PM_CLOCK_STAT_T;    

typedef struct
    {
    COUNT            clk_cnt ALIGN_WORD;
    PM_CLOCK_STAT_T  clk_dat[PM_MAX_LINES] ALIGN_WORD;
    } PM_CLOCK_STAT;    

typedef struct
    {
    LWORD         size ALIGN_WORD;
    PM_CLOCK_STAT stat ALIGN_WORD;
    } IN_PM_CLOCK_STAT;

typedef struct
    {
    COUNT   tmid ALIGN_WORD;
    WORD    tm_sys ALIGN_WORD;
    WORD    tm_sys_src ALIGN_WORD;
    } PM_LINE_DRVR_STAT_T;          /* describes line driver */

typedef struct
    {          
    BYTE line_num ALIGN_BYTE;           /* line number of this line (1..4)      */
    BYTE allot_sts ALIGN_BYTE;          /* allotment status (see table)         */
    PM_LINE_DRVR_STAT_T driver[MAX_BIDIR_CONNECTIONS] ALIGN_WORD;
    } PM_LINE_STAT_T;    

typedef struct
    {
    BYTE             dut_conn ALIGN_BYTE;
    BYTE             vxtrig_conn ALIGN_BYTE; /*PM line for vxtrig connection*/
    BYTE             line_cnt ALIGN_BYTE;
    PM_LINE_STAT_T   line_dat[PM_MAX_BIDIR_LINES] ALIGN_WORD;
    } PM_LINE_STAT;    

typedef struct
    {
    LWORD        size ALIGN_WORD;
    PM_LINE_STAT stat ALIGN_WORD;
    } IN_PM_LINE_STAT;


	
/*** PM CLK_GEN ***/

/* Clock Reference - gen_ref */
#define STAT_PM_CLK_REF_INT10MHZ    0
#define STAT_PM_CLK_REF_EXTERNAL    1
#define STAT_PM_CLK_REF_DPMC        2

/* Output Reference - ext_ref_out, mc_ref_out */
#define STAT_PM_OFF     0
#define STAT_PM_ON      1

/* DDS Output Reference -dds#.ref */
#define STAT_PM_DDS_REF_CLK_GEN     0
#define STAT_PM_DDS_REF_PLL         1

/* DDS Output Phase - dds#.phase */
#define STAT_PM_DDS_PHASE_SIN       0
#define STAT_PM_DDS_PHASE_COS       1

/* DDS/PLL State - dds#.stopped, pll.stopped */
#define STAT_PM_STOP        0
#define STAT_PM_START       1

/* PLL Reference - pll.ref */
#define STAT_PM_PLL_REF_CLK_GEN     0
#define STAT_PM_PLL_REF_PMLN1       1
#define STAT_PM_PLL_REF_PMLN2       2
#define STAT_PM_PLL_REF_PMLN3       3
#define STAT_PM_PLL_REF_PMLN4       4
#define STAT_PM_PLL_REF_PMLN5       5
#define STAT_PM_PLL_REF_PMLN6       6
#define STAT_PM_PLL_REF_PMLN7       7
#define STAT_PM_PLL_REF_PMLN8       8 

/* PM Measure source - mease_source */
#define STAT_PM_MEAS_SRC_INT        0
#define STAT_PM_MEAS_SRC_EXT        1
#define STAT_PM_MEAS_SRC_DP_MC      2
#define STAT_PM_MEAS_SRC_PLL        3
#define STAT_PM_MEAS_SRC_DDS1       4
#define STAT_PM_MEAS_SRC_DDS2       5
#define STAT_PM_MEAS_SRC_PLL_REF    6
#define STAT_PM_MEAS_SRC_PMLN1      7
#define STAT_PM_MEAS_SRC_PMLN2      8
#define STAT_PM_MEAS_SRC_PMLN3      9
#define STAT_PM_MEAS_SRC_PMLN4      10
#define STAT_PM_MEAS_SRC_PMLN5      11
#define STAT_PM_MEAS_SRC_PMLN6      12
#define STAT_PM_MEAS_SRC_PMLN7      13
#define STAT_PM_MEAS_SRC_PMLN8      14

typedef struct 
    {
    WORD ref ALIGN_WORD;                /* reference-DDS_CLK_SEL_INT,_PLL - pm_defs*/
    WORD started ALIGN_WORD;            /* started-stopped - 40-started, 0 -stopped*/
    WORD phase ALIGN_WORD;              /* sin - cos , 0-sin,NCO_COS_ON-cos,-pm_defs*/
    FLOAT freq ALIGN_WORD;             
    FLOAT period ALIGN_WORD;           
    } PM_DDS_STRUCT;

typedef struct
    {
    OLD_BOOL hw_present ALIGN_WORD;
    WORD gen_ref ALIGN_WORD;                /* MAIN_CLK_SEL_INT,_EXT,_MC - pm_defs*/ 
    WORD ext_ref_out ALIGN_WORD;           /* PM_AC_REF_OUT_EN - pm_defs */
    WORD mc_ref_out ALIGN_WORD;            /* PM_MC_REF_OUT_EN - pm_defs */
    PM_DDS_STRUCT dds1 ALIGN_WORD; 
    PM_DDS_STRUCT dds2 ALIGN_WORD; 
    struct 
        {
        WORD ref ALIGN_WORD;               /*PLL_CLK_SEL_INT,_PMLINE and bits 10-12 -line_no */
        WORD started ALIGN_WORD;           /* started - stopped -80-started,0-stopped*/
        WORD mul ALIGN_WORD;               /* pll multiplier */
        WORD div ALIGN_WORD;               /* pll divider */
        } pll;
    WORD meas_source ALIGN_WORD;           /* source to measure  MEAS_...pm_defs*/
    LWORD meas_cycles ALIGN_WORD;               /* number of cycles */ 
    LWORD meas_count ALIGN_WORD;
    FLOAT meas_freq ALIGN_WORD;
    } PM_CLK_GEN_STAT;  

typedef struct
    {
    LWORD size ALIGN_WORD;
    PM_CLK_GEN_STAT stat ALIGN_WORD;
    } IN_PM_CLK_GEN_STAT;



/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* PM_STATUS_PAGE_H */

