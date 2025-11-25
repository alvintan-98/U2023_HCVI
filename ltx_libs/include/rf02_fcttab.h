/*******************************************************************************
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1989, LTX Corporation
 *
 *
 *  rf02_fcttab.h -- Opcodes for the rf01, used between the CADENCE compiler and
 *                   the CADENCE based driver
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY:   (Most Recent First)
 *
 *  Jan-14-91   HCM     Added opcodes RF02_WORD, RF02_SET, RF02_LIST, and
 *                       RF02_SET_SIZE for rf02 calibration statement.
 *  Dec-18-91   HCM     File Created.
 *******************************************************************************
 */

/*******************************************************************************
 *  Define the opcodes (where TM_MAX_GLOBAL_OP = 63).
 *******************************************************************************
 *
 *  RF02 SYNTAX                                                         OPCODE
 *
 *  set rf02 <rf02_id> level to <float>                                 1 + 63
 *  set rf02 <rf02_id> max <float>                                      2 + 63
 *  set rf02 <rf02_id> freq to <double>                                 3 + 63
 *  set rf02 <rf02_id> level to <float> max <float>                     4 + 63
 *  set rf02 <rf02_id> level to <float> max <float> freq to <double>    5 + 63
 *  set rf02 <rf02_id> level to <float> max <float>                     6 + 63
 *  set rf02 <rf02_id> max <float>                                      7 + 63
 *
 *  set rf02 <rf02_id> aux source level to <float>                      8 + 63
 *  set rf02 <rf02_id> aux source freq to <double>                      9 + 63
 *  set rf02 <rf02_id> aux source level to <float> freq to <double>     10 + 63
 *
 *  set rf02 <rf02_id> measure to max <float>                           11 + 63
 *  set rf02 <rf02_id> measure freq to <double>                         12 + 63
 *  set rf02 <rf02_id> measure to max <float> freq to <double>          13 + 63
 *
 *  set rf02 <rf02_id> measure to max <float> <option>                  14 + 63
 *  set rf02 <rf02_id> measure freq to <double> <option>                15 + 63
 *  set rf02 <rf02_id> measure to max <float> freq to <double> <option> 16 + 63
 *
 *  connect rf02 <rf02_id>                                              17 + 63
 *
 *  disconnect rf02 <rf02_id>                                           18 + 63
 *  
 *  gate on/off rf02 <rf02_id>                                          19 + 63
 *
 *  store rf02 <rf02_id> state <word>                                   20 + 63
 *
 *  load rf02 <rf02_id> state <word>                                    21 + 63
 *
 *  measure rf02 <rf02_id> into <float>                                 22 + 63
 *
 *  initialize rf02 <rf02_id>                                           23 + 63
 *
 *  KEY
 *  <rf02_id>       Word type, can be either a 1 or a 2.
 *  <float>         Float type.
 *  <double>        Double type.
 *  <option>        Either 'long', 'short', 'async' or 'option'.
 *
 */

#define RF02_SET_LEVEL              (TM_MAX_GLOBAL_OP + 1)  /* 64 */
#define RF02_SET_MAX                (TM_MAX_GLOBAL_OP + 2)  /* 65 */
#define RF02_SET_FREQ               (TM_MAX_GLOBAL_OP + 3)  /* 66 */
#define RF02_SET_LEVEL_MAX          (TM_MAX_GLOBAL_OP + 4)  /* 67 */
#define RF02_SET_LEVEL_FREQ         (TM_MAX_GLOBAL_OP + 5)  /* 68 */
#define RF02_SET_LEVEL_MAX_FREQ     (TM_MAX_GLOBAL_OP + 6)  /* 69 */
#define RF02_SET_MAX_FREQ           (TM_MAX_GLOBAL_OP + 7)  /* 70 */
#define RF02_SET_AUX_LEVEL          (TM_MAX_GLOBAL_OP + 8)  /* 71 */
#define RF02_SET_AUX_FREQ           (TM_MAX_GLOBAL_OP + 9)  /* 72 */
#define RF02_SET_AUX_LEVEL_FREQ     (TM_MAX_GLOBAL_OP + 10) /* 73 */
#define RF02_SET_MEAS_MAX           (TM_MAX_GLOBAL_OP + 11) /* 74 */
#define RF02_SET_MEAS_FREQ          (TM_MAX_GLOBAL_OP + 12) /* 75 */
#define RF02_SET_MEAS_MAX_FREQ      (TM_MAX_GLOBAL_OP + 13) /* 76 */
#define RF02_SET_MEAS_MAX_OPT       (TM_MAX_GLOBAL_OP + 14) /* 77 */
#define RF02_SET_MEAS_FREQ_OPT      (TM_MAX_GLOBAL_OP + 15) /* 78 */
#define RF02_SET_MEAS_MAX_FREQ_OPT  (TM_MAX_GLOBAL_OP + 16) /* 79 */
#define RF02_CONNECT                (TM_MAX_GLOBAL_OP + 17) /* 80 */
#define RF02_DISCONNECT             (TM_MAX_GLOBAL_OP + 18) /* 81 */
#define RF02_GATE                   (TM_MAX_GLOBAL_OP + 19) /* 82 */
#define RF02_STORE_STATE            (TM_MAX_GLOBAL_OP + 20) /* 83 */
#define RF02_LOAD_STATE             (TM_MAX_GLOBAL_OP + 21) /* 84 */
#define RF02_MEASURE_INTO           (TM_MAX_GLOBAL_OP + 22) /* 85 */
#define RF02_INITIALIZE             (TM_MAX_GLOBAL_OP + 23) /* 86 */

/* Opcodes added for calibration statement */
#define RF02_WORD                   (TM_MAX_GLOBAL_OP + 30) /* 93 */
#define RF02_SET                    (TM_MAX_GLOBAL_OP + 31) /* 94 */
#define RF02_LIST                   (TM_MAX_GLOBAL_OP + 32) /* 95 */
#define RF02_SET_SIZE               2

/*******************************************************************************
 *  Define the additional constants passed to the driver.
 *
 *  NOTE:   For "gate on/off ..." we pass WORD 0 if "on" and WORD 1 if "off".
 *******************************************************************************
 */                                                                                              

#define GATE_ON         0
#define GATE_OFF        1

#define LONG_OPT        1
#define SHORT_OPT       2
#define ASYNC_OPT       3
#define OPTION_OPT      4 

