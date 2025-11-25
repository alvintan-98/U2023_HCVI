/*******************************************************************************
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1989, LTX Corporation
 *
 *
 *  wbs_fcttab.h - Opcodes for the Wide Band Sampler, used between the CADENCE
 *				   compiler and the CADENCE based driver
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY:   (Most Recent First)
 *
 * 	17-Jul-92   WDC     added comment for new statement. no code change.
 *  06-Sep-91   HCM     File created.
 * 	
 *******************************************************************************
 */

/*******************************************************************************
 *  Define the opcodes (with TM_MAX_GLOBAL_OP = 63)
 *******************************************************************************
 *
 *  WBS SYNTAX: (the parsing procedures are found in wbs_stmts.c)
 *  
 *
 *  CONNECT STATEMENTS : wbs_connect_stmts (s)
 *
 *      "CONNECT WBS  <wbs_id> loop <loop_id> | output             |, [...], [...]"
 *                                            | clock output       |
 *                                            | gated clock output |                       
 *
 *      "CONNECT WBS  <wbs_id> loop <loop_id> to ms [, clock rate divided by <word>]"
 *
 *      "CONNECT WBS  <wbs_id> loop <loop_id> to  | external |  comparator"
 *                                                | internal |  
 *
 *      "CONNECT WBS  <wbs_id> sweep enable to  | external | arm [divided by <word>]"
 *                                              | internal |
 *
 *      "CONNECT WBS  <wbs_id> clock to | external                               |"
 *                                      |                                        |
 *                                      | | internal_225MHz |  divided by <word> |
 *                                      | | mc1             |                    |
 *                                      | | mc2             |                    |
 *                      ... clock freq <float>
 *
 *   
 *  DISCONNECT STATEMENTS : wbs_disconnect_stmts (s)
 *
 *      "DISCONNECT WBS  <wbs_id> loop <loop_id> |output             |, [...], [...]"
 *                                               |clock output       |
 *                                               |gated clock output |
 *      "DISCONNECT WBS  <wbs_id> from ms"
 *                                
 *
 *  SET STATEMENTS : wbs_set_stmts (s)
 *      
 *      "SET WBS <wbs_id> clock voltage to <float>  | rising edge  |"
 *                                                  | falling edge |
 *           
 *      "SET WBS <wbs_id> sweep enable voltage to <float>   | rising edge  |"
 *                                                          | falling edge |
 *
 *      "SET WBS <wbs_id> mode to   | triggered sweep |"
 *                                  | free run        |
 *
 *      "SET WBS <wbs_id> sweep range to <float>"
 *
 *      "SET WBS <wbs_id> delay to <float>"
 *              
 *      "SET WBS <wbs_id> time vernier to increment each <word> clock pulses"
 *              
 *
 *  START STATEMENT : wbs_start_stmts (s)
 *  
 *      "START WBS <wbs_id>"           
 *
 *
 *  WAIT STATEMENT : wbs_wait_stmts (s)
 *  
 *      "WAIT FOR WBS <wbs_id> timeout <float>" 
 *
 *
 *  STORE STATEMENT : wbs_store_stmts (s)
 *
 *      "STORE WBS  <wbs_id> state <word>"
 *       
 *
 *  LOAD STATEMENT : wbs_load_stmts (s)
 *
 *      "LOAD WBS  <wbs_id> state <word>"
 *
 */

                                         

#define WBS_SET_SIZE                    (2)

#define CONNECT_OUTPUT                  (TM_MAX_GLOBAL_OP + 1)
#define CONNECT_CLOCK_OUTPUT            (TM_MAX_GLOBAL_OP + 2)
#define CONNECT_GATED_CLOCK_OUTPUT      (TM_MAX_GLOBAL_OP + 3)
#define DISCONNECT_OUTPUT               (TM_MAX_GLOBAL_OP + 4)
#define DISCONNECT_CLOCK_OUTPUT         (TM_MAX_GLOBAL_OP + 5)
#define DISCONNECT_GATED_CLOCK_OUTPUT   (TM_MAX_GLOBAL_OP + 6)
#define SET_MS_CLOCK_DIV                (TM_MAX_GLOBAL_OP + 7)
#define DISCONNECT_FROM_MS              (TM_MAX_GLOBAL_OP + 8)
#define CONNECT_WBS_CLOCK               (TM_MAX_GLOBAL_OP + 9)
#define SET_MC_DIVIDER                  (TM_MAX_GLOBAL_OP + 10)
#define SET_CLOCK_FREQ                  (TM_MAX_GLOBAL_OP + 11)
#define SET_EXT_CLOCK_VOLTAGE           (TM_MAX_GLOBAL_OP + 12)
#define SET_EXT_CLOCK_EDGE              (TM_MAX_GLOBAL_OP + 13)
#define CONNECT_COMPARATOR              (TM_MAX_GLOBAL_OP + 14)
#define CONNECT_INT_EXT_ARM             (TM_MAX_GLOBAL_OP + 15)
#define SET_VERNIER_DIVIDER             (TM_MAX_GLOBAL_OP + 16)
#define SET_EXT_ARM_VOLTAGE             (TM_MAX_GLOBAL_OP + 17)
#define SET_EXT_ARM_EDGE                (TM_MAX_GLOBAL_OP + 18)
#define SET_MODE                        (TM_MAX_GLOBAL_OP + 19)
#define SET_SWEEP_RANGE                 (TM_MAX_GLOBAL_OP + 20)
#define START_SWEEP                     (TM_MAX_GLOBAL_OP + 21)
#define WAIT_FOR_WBS                    (TM_MAX_GLOBAL_OP + 22)
#define SET_CLK_OUT_DELAY               (TM_MAX_GLOBAL_OP + 23)
#define WBS_WORD                        (TM_MAX_GLOBAL_OP + 24)
#define WBS_SET                         (TM_MAX_GLOBAL_OP + 25)
#define WBS_LIST                        (TM_MAX_GLOBAL_OP + 26)
#define LOOP_WORD                       (TM_MAX_GLOBAL_OP + 27)
#define LOOP_SET                        (TM_MAX_GLOBAL_OP + 28)
#define LOOP_LIST                       (TM_MAX_GLOBAL_OP + 29)
#define LOAD_WBS                        (TM_MAX_GLOBAL_OP + 30)
#define STORE_WBS_STATE                 (TM_MAX_GLOBAL_OP + 31)
#define LOAD_WBS_STATE                  (TM_MAX_GLOBAL_OP + 32)
#define MAX_WBS_OPCODE                  (TM_MAX_GLOBAL_OP + 32)



/*******************************************************************************
 *  Define the additional constants passed to the driver.
 *
 *******************************************************************************
 */

#define WBS_EXTERNAL                    0
#define WBS_INTERNAL                    1
#define WBS_MC1                         2
#define WBS_MC2                         3

#define WBS_RISING                      0
#define WBS_FALLING                     1

#define WBS_TRIGGERED                   0
#define WBS_FREE                        1
  
