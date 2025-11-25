/*
**  This header file is the property of LTX Corporation.
**
**          Copyright 1997, LTX Corporation
**
**
**  SMS_FCTTAB.H -- Opcodes for the SMS, to be processed into a
**                  branch table by "offset_functab"
**
**          In global_opcodes.h, TM_MAX_GLOBAL_OP is defined as 63
**
**
**  Assumes "include/global_opcodes.h"
**
**  Revision:
**
**  01-10-02    jvf   SPR LTXun18484 - created 2 new opcodes: SMS_SET_LTX_BSL and SMS_READ_LTX_BSL
**  01-05-29    jvf   SPR LTXun16773 - removed opcode SMS_SET_CALC_TIMESLICE
**  01-03-15    jvf   SPR LTXun12381 - created 2 new opcodes: SMS_READ_PATTERN_VD and SMS_SET_PATTERN_VD
**  00-04-21    pssm  SPR LTXun09983 - created 1 new opcode: SMS_SET_CALC_TIMESLC
**  00-03-20    pssm  SPR LTXun09978 - created 2 new opcodes: SMS_SET_LTX_INTERN and SMS_READ_LTX_INTERN
**  98-09-16    bkd   changed SMS_LOAD_PAT op to call load_module_file
**  97-12-15    bkd   Created.
*/

#ifndef SMS_FCTTAB_H
#define SMS_FCTTAB_H

/*
** Define the opcodes that CAN be stored.  Start by defining minimun stored
**      opcode value and by defining the maximum stored opcode value.
*/                                                                                              
#define SMS_STORE_ST         TM_MAX_GLOBAL_OP + 1    /*  store_state_wr    */
#define SMS_LOAD_ST          TM_MAX_GLOBAL_OP + 2    /*  restore_state_wr  */
#define SMS_SET_CLOCKING     TM_MAX_GLOBAL_OP + 3    /*  set_clocking_wr   */
#define SMS_EXEC_FUNC        TM_MAX_GLOBAL_OP + 4    /*  exec_func_wr      */
#define SMS_CREATE_VAR       TM_MAX_GLOBAL_OP + 5    /*  create_var_wr     */
#define SMS_SET_VAR          TM_MAX_GLOBAL_OP + 6    /*  set_var_wr        */
#define SMS_READ_VAR         TM_MAX_GLOBAL_OP + 7    /*  read_var_wr       */
#define SMS_CONN_REL         TM_MAX_GLOBAL_OP + 8    /*  conn_relays_wr    */
#define SMS_DISC_REL         TM_MAX_GLOBAL_OP + 9    /*  disc_relays_wr    */
#define SMS_SET_FRC          TM_MAX_GLOBAL_OP + 10   /*  force_output_wr   */
#define SMS_SET_ATTEN        TM_MAX_GLOBAL_OP + 11   /*  set_attenuator_wr */
#define SMS_COMM_MODE        TM_MAX_GLOBAL_OP + 12   /*  common_mode_wr    */
#define SMS_CAD_INIT         TM_MAX_GLOBAL_OP + 13   /*  cadence_init_wr   */
#define SMS_LOAD_FILE        TM_MAX_GLOBAL_OP + 14   /*  load_mod_file_wr  */
#define SMS_BEGIN_MOD        TM_MAX_GLOBAL_OP + 15   /*  begin_module_wr   */
#define SMS_ADD_MOD          TM_MAX_GLOBAL_OP + 16   /*  add_module_wr     */
#define SMS_END_MOD          TM_MAX_GLOBAL_OP + 17   /*  end_module_wr     */
#define SMS_COMPILE          TM_MAX_GLOBAL_OP + 18   /*  compile_wr        */
#define SMS_SELECT           TM_MAX_GLOBAL_OP + 19   /*  sms_select_wr     */
#define SMS_PREPARE          TM_MAX_GLOBAL_OP + 20   /*  prepare_wr        */
#define SMS_BANK_SEL         TM_MAX_GLOBAL_OP + 21   /*  bank_set          */
#define SMS_STOP             TM_MAX_GLOBAL_OP + 22   /*  stop_seq_wr       */
#define SMS_QUERY_FLAG       TM_MAX_GLOBAL_OP + 23   /*  query_flag_wr     */
#define SMS_STATUS           TM_MAX_GLOBAL_OP + 24   /*  status_wr         */
#define SMS_CH_WORD          TM_MAX_GLOBAL_OP + 25   /*  ch_word_wr        */
#define SMS_CH_SET           TM_MAX_GLOBAL_OP + 26   /*  ch_set_wr         */
#define SMS_CH_LIST          TM_MAX_GLOBAL_OP + 27   /*  ch_clist_wr       */
#define SMS_VD_LIST          TM_MAX_GLOBAL_OP + 28   /*  ch_vlist_wr       */
#define SMS_SET_REG          TM_MAX_GLOBAL_OP + 29   /*  set_reg_wr        */
#define SMS_READ_REG         TM_MAX_GLOBAL_OP + 30   /*  read_reg_wr       */
#define SMS_COMPILE_ALL      TM_MAX_GLOBAL_OP + 31   /*  compile_all_wr    */
#define SMS_SET_FRC_VOLT     TM_MAX_GLOBAL_OP + 32   /*  frc_volt_wr       */
#define SMS_SET_FRC_PAT      TM_MAX_GLOBAL_OP + 33   /*  frc_pat_wr        */
#define SMS_HW_CONFIG        TM_MAX_GLOBAL_OP + 34   /*  hw_config_wr      */
#define SMS_CH_WORD_RB       TM_MAX_GLOBAL_OP + 35   /*  ch_word_rb_wr     */
#define SMS_CH_SET_RB        TM_MAX_GLOBAL_OP + 36   /*  ch_set_rb_wr      */
#define SMS_CH_LIST_RB       TM_MAX_GLOBAL_OP + 37   /*  ch_clist_rb_wr    */
#define SMS_VD_LIST_RB       TM_MAX_GLOBAL_OP + 38   /*  ch_vlist_rb_wr    */
#define SMS_READ_MEM         TM_MAX_GLOBAL_OP + 39   /*  read_mem_wr       */
#define SMS_BEGIN_FILE       TM_MAX_GLOBAL_OP + 40   /*  begin_mod_file_wr */
#define SMS_END_FILE         TM_MAX_GLOBAL_OP + 41   /*  end_mod_file_wr   */
#define SMS_DAC_MODE         TM_MAX_GLOBAL_OP + 42   /*  sms_dac_mode_wr   */
#define SMS_REF_CONNECTION   TM_MAX_GLOBAL_OP + 43   /*  sms_ref_connection_wr */
#define SMS_CH_PIN           TM_MAX_GLOBAL_OP + 44   /*  pin_wr            */
#define SMS_CH_PLIST         TM_MAX_GLOBAL_OP + 45   /*  pin_clist_wr      */
#define SMS_VD_PLIST         TM_MAX_GLOBAL_OP + 46   /*  pin_vlist_wr      */
#define SMS_CH_PIN_RB        TM_MAX_GLOBAL_OP + 47   /*  pin_rb_wr         */
#define SMS_CH_PLIST_RB      TM_MAX_GLOBAL_OP + 48   /*  pin_clist_rb_wr   */
#define SMS_VD_PLIST_RB      TM_MAX_GLOBAL_OP + 49   /*  pin_vlist_rb_wr   */
#define SMS_SET_FLAG         TM_MAX_GLOBAL_OP + 50   /*  set_flag_wr       */
#define SMS_CLR_FLAG         TM_MAX_GLOBAL_OP + 51   /*  clr_flag_wr       */
#define SMS_JUMP_IMM         TM_MAX_GLOBAL_OP + 53   /*  jump_imm_wr       */
#define SMS_LOAD_CAL_FACTORS TM_MAX_GLOBAL_OP + 54   /*  load_cal_factors_wr */
#define SMS_START            TM_MAX_GLOBAL_OP + 55   /*  start_wr          */
#define SMS_READ_PATTERN     TM_MAX_GLOBAL_OP + 56   /*  sms_read_pattern_wr */
#define SMS_SET_PATTERN      TM_MAX_GLOBAL_OP + 57   /*  sms_set_pattern_wr */
#define SMS_TEMPERATURE_FUNC TM_MAX_GLOBAL_OP + 58   /*  temperature_func_wr */
#define SMS_READ_TEST_REG    TM_MAX_GLOBAL_OP + 59   /*  read_test_reg_wr  */
#define SMS_SET_TEST_REG     TM_MAX_GLOBAL_OP + 60   /*  set_test_reg_wr   */
#define SMS_SET_ACTION       TM_MAX_GLOBAL_OP + 61   /*  sms_set_action_wr */
#define SMS_SET_PATTERN_MS   TM_MAX_GLOBAL_OP + 62   /*  sms_set_pattern_ms_wr */
#define SMS_SET_LTX_INTERN   TM_MAX_GLOBAL_OP + 63   /*  sms_set_ltx_internal_wr */
#define SMS_READ_LTX_INTERN  TM_MAX_GLOBAL_OP + 64   /*  sms_read_ltx_internal_wr */
/* opcode 65 removed */
#define SMS_GET_MOD_LIST     TM_MAX_GLOBAL_OP + 66   /*  sms_get_mod_list_wr */
#define SMS_GET_VAR_LIST     TM_MAX_GLOBAL_OP + 67   /*  sms_get_var_list_wr */
#define SMS_READ_PATTERN_VD  TM_MAX_GLOBAL_OP + 68   /*  sms_read_pattern_vd_wr */
#define SMS_SET_PATTERN_VD   TM_MAX_GLOBAL_OP + 69   /*  sms_set_pattern_vd_wr */
#define SMS_SET_FLAG1_ON_ACTION   TM_MAX_GLOBAL_OP + 70   /*  sms_set_flag1_on_action_wr */
#define SMS_SET_LTX_BSL           TM_MAX_GLOBAL_OP + 71   /*  sms_set_ltx_internal_baseline_wr */
#define SMS_READ_LTX_BSL          TM_MAX_GLOBAL_OP + 72   /*  sms_read_ltx_internal_baseline_wr */
#define SMS_DISCONNECT_ACTION     TM_MAX_GLOBAL_OP + 73   /*  sms_disconnect_action_wr */
#define SMS_CONNECT_ACTION        TM_MAX_GLOBAL_OP + 74   /*  sms_connect_action_wr */
#define SMS_READ_LTX_INTERN_1     TM_MAX_GLOBAL_OP + 75   /*  sms_read_ltx_internal_1_wr */
/*
** Define symbols so functab routine can process file.
*/
#define LAST_SMS_OPCODE       TM_MAX_GLOBAL_OP + 75  /* must be same as    */
                                                     /* last opcode        */

#define DUMMY_SMS_OPCODE      LAST_SMS_OPCODE + 1    /* must be 1 more     */
                                                     /* than last opcode   */

#endif  /* SMS_FCTTAB_H */
