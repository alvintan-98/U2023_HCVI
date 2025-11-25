/*******************************************************************************
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1989, LTX Corporation
 *
 *
 *  dp_fcttab.h -- Opcodes for the rf01, used between the CADENCE compiler and
 *				   the CADENCE based driver
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY:   (Most Recent First)
 *
 *  02-Aug-89   ALEX    Changed old opcodes and added new ones.
 * 	26-Jun-89   JTM	    Added opcodes for the RF01 CADENCE driver.
 *******************************************************************************
 */

/*******************************************************************************
 *  Define the opcodes (where TM_MAX_GLOBAL_OP = 63).
 *******************************************************************************
 *
 *                          SYNTAX:
 *
 *  Connect RF01 i                                              10 + 63
 *
 *  Close RF01 i cbit                                           22 + 63
 *
 *  Disconnect RF01 i                                           11 + 63
 *
 *  Gate on |off| RF01 i                                         7 + 63
 *
 *  Init RF01 i                                                 24 + 63
 *
 *  Load RF01 i state <wexpr>                                   13 + 63
 *
 *  Measure RF01 i rms average into <fexpr>                     25 + 63
 *  Measure RF01 i into <fexpr>                                 26 + 63
 *
 *  Open RF01 i cbit                                            21 + 63
 *
 *  Set RF01 i level to <fexpr>                                  1 + 63
 *  Set RF01 i max <fexpr>                                       2 + 63
 *  Set RF01 i freq to <dexpr>                                   3 + 63
 *  Set RF01 i level to <fexpr> max <fexpr>                      4 + 63
 *  Set RF01 i level to <fexpr> freq to <dexpr>                  5 + 63
 *  Set RF01 i level to <fexpr> max <fexpr> freq to <dexpr>      6 + 63
 *  Set RF01 i modulation to cw                                  8 + 63
 *  Set RF01 i modulation  to <fexpr> ...                        9 + 63
 *  Set RF01 i measure to max <fexpr>                           14 + 63
 *  Set RF01 i measure to max <fexpr> freq to <dexpr>           15 + 63
 *  Set RF01 i measure freq to <dexpr>                          16 + 63
 *  Set RF01 i measure to max <fexpr> freq to <dexpr> ...       17 + 63
 *  Set RF01 i measure to max <fexpr> ...                       18 + 63
 *  Set RF01 i measure to max <fexpr> freq to <dexpr> ...       19 + 63
 *  Set RF01 i measure ...                                      20 + 63
 *  Set RF01 i cbit to <wexpr>                                  23 + 63
 *
 *  Store RF01 i state <wexpr>                                  12 + 63
 */

#define RF01_SET_LEVEL              (TM_MAX_GLOBAL_OP + 1)
#define RF01_SET_MAX	            (TM_MAX_GLOBAL_OP + 2)
#define RF01_SET_FREQ	            (TM_MAX_GLOBAL_OP + 3)
#define RF01_SET_LEV_MAX            (TM_MAX_GLOBAL_OP + 4)
#define RF01_SET_LEV_FREQ           (TM_MAX_GLOBAL_OP + 5)
#define RF01_SET_LEV_MAX_FREQ       (TM_MAX_GLOBAL_OP + 6)
#define RF01_GATE		            (TM_MAX_GLOBAL_OP + 7)
#define RF01_SET_MODUL_CW           (TM_MAX_GLOBAL_OP + 8)
#define RF01_SET_MODULATION         (TM_MAX_GLOBAL_OP + 9)
#define RF01_CONNECT	            (TM_MAX_GLOBAL_OP + 10)
#define RF01_DISCONNECT	            (TM_MAX_GLOBAL_OP + 11)
#define RF01_STORE_STATE            (TM_MAX_GLOBAL_OP + 12)
#define RF01_LOAD_STATE             (TM_MAX_GLOBAL_OP + 13)
#define RF01_SET_MEAS_MAX           (TM_MAX_GLOBAL_OP + 14)
#define RF01_SET_MEAS_MAX_FREQ      (TM_MAX_GLOBAL_OP + 15)
#define RF01_SET_MEAS_FREQ          (TM_MAX_GLOBAL_OP + 16)
#define RF01_SET_MEAS_MAX_FREQ_OPT  (TM_MAX_GLOBAL_OP + 17)
#define RF01_SET_MEAS_MAX_OPT       (TM_MAX_GLOBAL_OP + 18)
#define RF01_SET_MEAS_FREQ_OPT      (TM_MAX_GLOBAL_OP + 19)
#define RF01_SET_MEAS_OPT           (TM_MAX_GLOBAL_OP + 20)
#define RF01_OPEN_CBIT              (TM_MAX_GLOBAL_OP + 21)
#define RF01_CLOSE_CBIT             (TM_MAX_GLOBAL_OP + 22)
#define RF01_SET_CBIT               (TM_MAX_GLOBAL_OP + 23)
#define RF01_INIT                   (TM_MAX_GLOBAL_OP + 24)
#define RF01_MEAS_RMS               (TM_MAX_GLOBAL_OP + 25)
#define RF01_MEASURE                (TM_MAX_GLOBAL_OP + 26)


/*******************************************************************************
 *  Define the additional constands passed to the driver.
 *
 *  NOTE:   For "gate on/off ..." we pass WORD 0 if "on" and WORD 1 if "off".
 *******************************************************************************
 */                                                                                              

#define NO_DEV          0
#define AM_DEV          1
#define FM_DEV          2
#define PHASE_DEV       3
#define FM_STEREO_DEV   4

#define INT_400HZ       1
#define INT_1KHZ        2
#define WS_DEV          3
#define EXTERN_DEV      4

#define LONG_OPTION     1
#define SHORT_OPTION    2
#define ASYNC_OPTION    3
