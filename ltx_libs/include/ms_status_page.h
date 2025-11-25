/* 
 *  ms_status_page.h  - contains structures used for wm and ws status pages.
 *
 *
 *             Copyright 1986, LTX Corporation, Westwood, MA
 *
 * Revision:
 *
 * 03-30-94     alski   Added ALIGN_WORD to structs.
 * 11-03-93     bkd     Fixed range comments for WS_STATUS_T start and 
 *                        points fields.
 *
 */
/* Note: All constant values are defined in ms_ap_const.h */

#ifndef MS_STATUS_PAGE_H
#define MS_STATUS_PAGE_H



typedef struct
    {   
    WORD    mode ALIGN_WORD;           /* WM_HS, WM_HR ...                         */
    WORD    running ALIGN_WORD;
    WORD    result ALIGN_WORD;         /* 0 => 'value', 1 => 'ave'                 */
    FLOAT   answer ALIGN_WORD;         /* -256.0 to 256.0                          */
    FLOAT   low_lim ALIGN_WORD;        /* NA for now                               */
    FLOAT   high_lim ALIGN_WORD;       /* NA for now                               */
    WORD    points ALIGN_WORD;         /* 0 to 65535                               */
    WORD    pm_clk ALIGN_WORD;         /* 1 to 8                                   */
    WORD    pm_div ALIGN_WORD;         /* 2 to 256                                 */
    WORD    ha_points ALIGN_WORD;      /* 0 to 65536                               */
    WORD    ha_clk ALIGN_WORD;         /* 1 to 8                                   */
    WORD    ha_div ALIGN_WORD;         /* 2 to 256                                 */
    WORD    input ALIGN_WORD;          /* WM_DC_INPUT, WM_AC_INPUT ...             */
    WORD    port ALIGN_WORD;           /* WM_NONE, WM_HV, WM_DC_CHAN ...           */
    WORD    channel ALIGN_WORD;        /* 1 to 4 if for WM_DC_CHAN or WM_AC_CHAN   */
    FLOAT   max_val ALIGN_WORD;        /* -256.0 to 256.0                          */
    FLOAT   max_dev ALIGN_WORD;        /* -256.0 to 256.0                          */
    WORD    lpf ALIGN_WORD;            /* 0 - off, 1 - 1k, 2 - 2K, 3 - 4K ... 7    */ 
    WORD    notch ALIGN_WORD;          /* 0 - off, 1 - 400, 2 - 900, 3 - 1K ... 7  */ 
    WORD    mem_page ALIGN_WORD;       /* Active memory - 0 - A, 1 - B             */
    WORD    mem_start ALIGN_WORD;      /* 0 to 8191                                */
    WORD    mem_points ALIGN_WORD;     /* 0 to 8191                                */
    FLOAT   timeout ALIGN_WORD;        /* in seconds                               */
    WORD    nulled ALIGN_WORD;         /* wm presently nulled?                     */
    WORD    digitizer_mode ALIGN_WORD; /* N/A, array or memory                     */
    WORD    array_type ALIGN_WORD;     /* N/A, float, word or lword                */
    } WM_STATUS_T;  





typedef struct 
    {
    FLOAT   output ALIGN_WORD;         /* -32.0 to 32.0                            */
    WORD    running ALIGN_WORD;
    WORD    mode ALIGN_WORD;           /* WS_DC, WS_HS, WS_HR ...                  */
    WORD    port ALIGN_WORD;           /* 0 - nothing, 5 - matrix, 1 - 4 - dc chan */
    WORD    channel ALIGN_WORD;        /* 1 to 4                                   */
    WORD    config ALIGN_WORD;         /* WS_KELVIN or WS_NON_KELVIN               */
    WORD    gate ALIGN_WORD;           /* WS_GATE_ON or WS_GATE_OFF                */
    FLOAT   dac_m ALIGN_WORD;          /* 0.0 to 1.0                               */
    FLOAT   dac_x ALIGN_WORD;          /* -8.0 to 8.0                              */
    FLOAT   dac_b ALIGN_WORD;          /* -8.0 to 8.0                              */
    FLOAT   range ALIGN_WORD;          /* 0.0625 to 4.0                            */
    FLOAT   max_val ALIGN_WORD;        /* -32.0 to 32.0                            */
    WORD    lpf ALIGN_WORD;            /* 0 - off, 1 - 1k, 2 - 2K, 3 - 4K ... 7    */ 
    WORD    page ALIGN_WORD;           /* Active memory - 0 - A, 1 - B             */
    WORD    start ALIGN_WORD;          /* 0 to 65535                               */
    WORD    points ALIGN_WORD;         /* 0 to 65535                               */
    WORD    main_pm_clk ALIGN_WORD;    /* 1 to 8                                   */
    WORD    main_pm_div ALIGN_WORD;    /* 2 to 256                                 */
    FLOAT   timeout ALIGN_WORD;        /* in seconds                               */
    } WS_STATUS_T;





#endif /* #ifndef MS_STATUS_PAGE_H */
