/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1988, LTX Corporation
 *
 *
 *
 * SYNCHRO.H -- defines for the DP driver
 *
 *  Revision:   
 *      RTP     97-01-29    SPR 8971 changed CMP_NO_FAIL to CMP_NO_FAIL_PPF
 *                          conflict with patrn_defs.h CMP_NO_FAIL
 *      JEC     11/14/94    #ifdef'd out obsolete structure definitions.
 *      SKIP    11/14/91    ANSI TASK FORCE
 *      13-Sep-89   JEZ     PMODE, LWF_LOG_SIZE
 *      23-Jun-88   JDE     Created.
 */                                               

#ifndef SYNCHRO_H 
#define SYNCHRO_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif
#define LWF_LOG_SIZE 255
#define CPM 1
#define DPM 2

#define SRC_A   0
#define SRC_B   1

#define MAX_SYNCHRO_PINS    96

/* Display modes
 */
#define DRIVE_MODE  1
#define CMP_MODE    2

/* Timing markers
 */
#define NUM_TIMING_MARKERS  8
#define T1                  1
#define T2                  2
#define T3                  3
#define T4                  4
#define T5                  5
#define T6                  6
#define T7                  7
#define T8                  8

/* Pin mode constants
 */             
#define PMODE_DC  0
#define PMODE_DD  1
#define PMODE_CC  2 
#define PMODE_CD  3 /* NEW 13-Sep-89 */
         
/* Static drive formats
 */
#define ST_DRV_DRVNRZ_4    0
#define ST_DRV_DRVNRZ_34   1 
#define ST_DRV_ARZ_34      2
#define ST_DRV_FRZ_34      3
#define ST_DRV_AZ_34       4
#define ST_DRV_AO_34       5
#define ST_DRV_ON          6
#define ST_DRV_OFF         7

/* Static compare formats
 */
#define ST_CMP_EDGE     0
#define ST_CMP_WINDOW   1
#define ST_CMP_DOUBLET  2

/* PPF Driver Formats
 */ 
#define PPF_NO_CHNG     0x0
#define PPF_SBC         0x2
#define PPF_ISBC        0x3
#define PPF_NRZ         0x4
#define PPF_INRZ        0x5
#define PPF_MAN_12      0x6
#define PPF_IMAN_12     0x7
#define PPF_SNRZ_12     0x8
#define PPF_ISNRZ_12    0x9
#define PPF_PWM         0xA
#define PPF_IPWM        0xB
#define PPF_RZ_12       0xC
#define PPF_IRZ_12      0xD
#define PPF_RO_12       0xE
#define PPF_IRO_12      0xF

/* PPF Comparator Formats
 */ 
#define CMP_NO_FAIL_PPF 0x0
#define CMP_FLT         0x1
#define CMP_LOGIC       0x2
#define CMP_LOGIC_FLT   0x3
#define CMP_HIGH        0x4
#define CMP_LOW         0x5
#define CMP_DATA        0x6
#define CMP_IDATA       0x7
#define CMP_DOUBLET     0x10
#define CMP_IDATA_TS    CMP_DOUBLET + 0x2
#define CMP_DATA_TS     CMP_DOUBLET + 0x3
#define CMP_TS_DATA     CMP_DOUBLET + 0x4
#define CMP_TS_IDATA    CMP_DOUBLET + 0x5
#define CMP_DATA_TRANS  CMP_DOUBLET + 0x6
#define CMP_IDATA_TRANS CMP_DOUBLET + 0x7

/* Levels
 */
#define LEV_HI      1
#define LEV_NO_CHNG 0
#define LEV_MID     0
#define LEV_LO     -1
#define LEV_LOGIC   2

/* Driver states
 */
#define DRV_ON      1
#define DRV_NO_CHNG 0
#define DRV_OFF    -1

#define PPE         16      /* Pins Per Element- in this case #of bits in a word */

/* WCM data masks
 */
#define PPF_ENABLE  0x0001    /* First bit for driver enable */
#define DATA_SELECT 0x000E    /* Next three bits for data source */
#define T1_INHIBIT  0x0010    /* Fifth bit for timing marker T1 enable */
#define T2_INHIBIT  0x0020    /* Sixth  bit for timing marker T2 enable */
#define T3_INHIBIT  0x0040    /* Seventh bit for timing marker T3 enable */
#define T4_INHIBIT  0x0080    /* Eighth bit for timing marker T4 enable */
#define D_INVERT    0x0100    /* Ninth bit for data invert format */
#define PPF_FMT     0x0E00    /* Next three bits for regular data format */
#define PPF_IFMT    0x0F00    /* Bits [9..12] comprise the entire data format
                                 (including the inverse bit */

#ifdef OBSOLETE
typedef struct static_state STATIC_STATE;
typedef struct static_state {
    WORD        mux_enable;
    WORD        xtal_enable;
    WORD        dual_enable;
    WORD        alt_sync_enable;
    WORD        pin_mode;
    WORD        fmt_single_mode;
    WORD        enable_a_fmt;
    WORD        load_a;
    WORD        enable_b_fmt;
    WORD        load_b;
    };
       
typedef struct timing_marker TIMING_MARKER;
typedef struct timing_marker {
    FLOAT   t1;
    FLOAT   t2;
    FLOAT   t3;
    FLOAT   t4;
    FLOAT   t5;
    FLOAT   t6;
    FLOAT   t7;
    FLOAT   t8;
    };

typedef struct pin_list PIN_LIST;
typedef struct pin_list {
    WORD    pnum;
    WORD    *pins;
    };
    
typedef struct log_data LOG_DATA;
typedef struct log_data {
    WORD    cpa;
    WORD    wca;
    };
    
typedef struct synchro_lwf_stat SYNCHRO_LWF_STAT;
typedef struct synchro_lwf_stat {
    FLOAT           period;

    PIN_LIST        *plst_a;
    PIN_LIST        *plst_b;
    PIN_LIST        *plst_wcm_a;
    PIN_LIST        *plst_wcm_b;

    TIMING_MARKER   *t_marker;
    STATIC_STATE    *s_state;

    WORD            log_size;
    LOG_DATA        *log;
    
    WORD            size_data_a;
    WORD            *pat_data_a;

    WORD            size_data_b;
    WORD            *pat_data_b;

    WORD            size_wcm_a;
    WORD            *wcm_data_a; 

    WORD            size_wcm_b;
    WORD            *wcm_data_b;
    }; 
       
typedef struct color_t COLOR_T;
typedef struct color_t
        {
        LCOUNT  driver_on;
        LCOUNT  driver_off;
        LCOUNT  strobe;
        LCOUNT  error;
        LCOUNT  response;
        LCOUNT  graticules;
        LCOUNT  marks;
        LCOUNT  text;
        LCOUNT  background;
        };
               
#endif /* OBSOLETE */

#ifdef _LTX_CXX
    }
#endif

#endif /* SYNCHRO_H  */

