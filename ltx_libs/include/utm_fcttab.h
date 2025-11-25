/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 *  UTM_FCTTAB.H -- Opcodes for the UTM, to be processed into a
 *                  branch table by "offset_functab"
 *
 *  Revision History:
 *  
 *  24-Mar-92   FLB     Added new opcodes UTM_ST_AP_TMR_INT, UTM_ENB_TMR_INT and
 *                          UTM_CLR_TMR_INT where xTM_ST_AP_EVT, xTM_ENB_EVT_INT and
 *                          xTM_EV_INSTR_CLR were respectively because the timer
 *                          needs separate opcodes to help detect improper programs
 *                          and these were unused opcode where we needed the new ones
 *                          in the table.
 *  19-Jul-87  JEZ      create file from old utm.h
 *  29-Jul-87  JEZ      add set, read floats.
 *  30-Oct-87  JEZ      change read_arr and set_arr to
 *                          read_array and set_array.
 *                      made changes to use offset_fcttab, this means
 *                          everything must hang off of TM_MAX_GLOBAL_OP.
 *  11-Nov-87  JEZ      make changes do to the addition of pat addr ctr.
 *  20-Dec-87  JEZ      added stored subroutine opcodes.
 *  28-Dec-87  JEZ      added definition of legal stored ap range.
 *  27-Jan-88  JEZ      placed opcodes into their proper range.
 *  15-Feb-87  JEZ      make end_subr capturable.
 *  17-Feb-87  JEZ      added timer functions. 
 *  21-Mar-88  BLK      added math functions.
 *  29-Mar-88  BLK      added processor load/read memory functions.
 *  30-Mar-88  BLK      added for_n_times function for set and move.
 *  06-Apr-88  BLK      added 10u sec delay function.
 *  11-Apr-88  BLK      added if_tm_var and while_tm_var clauses.
 *  11-Oct-88  BLK      added two new status display opcodes for variable size 
 *                          tables.
 *  23-May-89  BLK      removed UTM set_word and set_lword opcodes.
 *  13-Jun-89  blk      add initialize utm opcode.
 *  05-Jun-90  yur      changed opcode 44 to unused.
 *  12-Dec-91  SKIP     Changed UTM_TM_VAR_T_SZ which called tm_var_t_sz,
 *                          and UTM_HW_REG_T_SZ which hw_reg_t_sz to call
 *                          ill_opcode. Both of the routines did not exist in the
 *                          utm subsystem. ANSI TASK FORCE
 *  04-mar-92   FLB     Put tm_var_tab_sz and hw_reg_tab_sz in place where
 *                          tm_var_t_sz and hw_reg_t_sz used to be because these
 *                          are the actual function names which matched those removed
 *                          above once WhiteSmith's had truncated them.
 */          

#ifndef UTM_FCTTAB_H
#define UTM_FCTTAB_H

/*
 * Define the range of the legal stored function packet opcodes.
 */                        

#define MIN_ST_OPCODE        TM_MAX_GLOBAL_OP + 1                  
#define MAX_ST_OPCODE        TM_MAX_GLOBAL_OP + 98  

/*
 * Define the opcodes that CAN be stored.  Start by defining minimun stored
 *      opcode value and by defining the maximum stored opcode value.
 */                                                                                              
                    
#define UTM_SET_TM_VAR        TM_MAX_GLOBAL_OP + 4    /* set_tm_var         */
#define UTM_SET_HW_REG        TM_MAX_GLOBAL_OP + 5    /* set_hw_reg         */
#define UTM_SET_TMR           TM_MAX_GLOBAL_OP + 6    /* set_tmr            */
#define UNUSED                TM_MAX_GLOBAL_OP + 7    /* unused             */
                                                                           
#define UTM_SRC_WADR          TM_MAX_GLOBAL_OP + 8    /* src_wadr           */
#define UTM_SRC_LADR          TM_MAX_GLOBAL_OP + 9    /* src_ladr           */
#define UTM_SRC_FADR          TM_MAX_GLOBAL_OP + 10   /* src_fadr           */
#define UTM_SRC_TM_VAR        TM_MAX_GLOBAL_OP + 11   /* src_tm_var         */
#define UTM_SRC_TMR           TM_MAX_GLOBAL_OP + 12   /* src_tmr            */
#define UTM_SRC_SHDW_REG      TM_MAX_GLOBAL_OP + 13   /* src_shdw_reg       */
#define UTM_SRC_ST_SHDW_REG   TM_MAX_GLOBAL_OP + 14   /* src_st_shdw_reg    */
                                                  
#define UTM_DEST_WADR         TM_MAX_GLOBAL_OP + 15   /* dest_wadr          */
#define UTM_DEST_LADR         TM_MAX_GLOBAL_OP + 16   /* dest_ladr          */
#define UTM_DEST_FADR         TM_MAX_GLOBAL_OP + 17   /* dest_fadr          */
#define UTM_DEST_TM_VAR       TM_MAX_GLOBAL_OP + 18   /* dest_tm_var        */
#define UTM_DEST_TMR          TM_MAX_GLOBAL_OP + 19   /* dest_tmr           */
#define UTM_DEST_HW_REG       TM_MAX_GLOBAL_OP + 20   /* dest_hw_reg        */
                                                                           
#define UTM_SET_ARR           TM_MAX_GLOBAL_OP + 21   /* set_array          */
#define UTM_SET_VARR          TM_MAX_GLOBAL_OP + 22   /* set_varray         */

#define UTM_CALL_SUBR         TM_MAX_GLOBAL_OP + 23   /* call_subr          */
#define UTM_END_SUBR          TM_MAX_GLOBAL_OP + 24   /* end_subr           */
                                                                         
#define UTM_LD_STATE          TM_MAX_GLOBAL_OP + 25   /* ld_state           */
                                                                          
#define UTM_ENB_INT           TM_MAX_GLOBAL_OP + 26   /* enb_int            */
#define UTM_ENB_TMR_INT       TM_MAX_GLOBAL_OP + 27   /* enb_tmr_int        */
#define xTM_ENB_EVT_INT       TM_MAX_GLOBAL_OP + used27 /* enb_evt_int        */
                                                                           
#define xTM_SET_TRIG_W        TM_MAX_GLOBAL_OP + 28   /* set_trig_w         */
#define xTM_SET_TRIG_S        TM_MAX_GLOBAL_OP + 29   /* set_trig_s         */
#define xTM_SET_TRIG_L        TM_MAX_GLOBAL_OP + 30   /* set_trig_l         */
                                                                           
#define xTM_CLR_TRIG_W        TM_MAX_GLOBAL_OP + 31   /* clr_trig_w         */
#define xTM_CLR_TRIG_S        TM_MAX_GLOBAL_OP + 32   /* clr_trig_s         */
#define xTM_CLR_TRIG_L        TM_MAX_GLOBAL_OP + 33   /* clr_trig_l         */
                                                                           
#define xTM_ST_TRIG_W         TM_MAX_GLOBAL_OP + 34   /* st_trig_w          */
#define xTM_ST_TRIG_S         TM_MAX_GLOBAL_OP + 35   /* st_trig_s          */
#define xTM_ST_TRIG_L         TM_MAX_GLOBAL_OP + 36   /* st_trig_l          */
                                                                          
#define xTM_EV_RAM_CLR        TM_MAX_GLOBAL_OP + 37   /* ev_ram_clr         */
#define xTM_CLR_SNGL_EVT      TM_MAX_GLOBAL_OP + 38   /* clr_sngl_ev        */                                                         
#define xTM_EV_GEN            TM_MAX_GLOBAL_OP + 39   /* ev_gen             */
#define xTM_ENB_EVENT         TM_MAX_GLOBAL_OP + 40   /* enb_event          */
#define xTM_DIS_EVENT         TM_MAX_GLOBAL_OP + 41   /* dis_event          */
                                                                           
#define UTM_ST_AP_INT         TM_MAX_GLOBAL_OP + 42   /* st_ap_int          */
#define UTM_ST_AP_TMR_INT     TM_MAX_GLOBAL_OP + 43   /* st_ap_tmr_int      */
#define xTM_ST_AP_EVT         TM_MAX_GLOBAL_OP + used43 /* st_ap_evt          */
#define UTM_ST_AP_ST_LD       TM_MAX_GLOBAL_OP + 44   /* st_ap_st_ld        */                                                                           

#define UTM_CLR_INT           TM_MAX_GLOBAL_OP + 45   /* clr_int            */
#define UTM_CLR_TMR_INT       TM_MAX_GLOBAL_OP + 46   /* clr_tmr_int        */
#define xTM_EV_INSTR_CLR      TM_MAX_GLOBAL_OP + used46 /* ev_instr_clr       */
#define xTM_CLR_ST_LD         TM_MAX_GLOBAL_OP + 47   /* clr_st_ld          */
                                                                           
#define UTM_SET_HS            TM_MAX_GLOBAL_OP + 48   /* set_hs             */
#define UTM_SET_HS_B          TM_MAX_GLOBAL_OP + 49   /* set_hs_b           */
#define UTM_SET_STS           TM_MAX_GLOBAL_OP + 50   /* set_sts            */
#define UTM_SET_STS_B         TM_MAX_GLOBAL_OP + 51   /* set_sts_b          */
#define UTM_CLR_STS_B         TM_MAX_GLOBAL_OP + 52   /* clr_sts_b          */
                                                                           
#define UTM_SET_DEBUG         TM_MAX_GLOBAL_OP + 53   /* set_debug          */
#define UTM_DP_ST_SUBR        TM_MAX_GLOBAL_OP + 54   /* dp_st_subr         */
#define UTM_DP_TM_VARS        TM_MAX_GLOBAL_OP + 55   /* dp_tm_vars         */
#define UTM_DP_HW_REGS        TM_MAX_GLOBAL_OP + 56   /* dp_hw_regs         */
                                                                           
#define xTM_SET_ALARMS        TM_MAX_GLOBAL_OP + 57   /* set_alarm          */
#define xTM_CLR_ALARMS        TM_MAX_GLOBAL_OP + 58   /* clr_alarms         */
#define xTM_MSK_ALARMS        TM_MAX_GLOBAL_OP + 59   /* msk_alarms         */
#define xTM_UNMSK_ALARMS      TM_MAX_GLOBAL_OP + 60   /* unmsk_alarms       */
#define xTM_UPGRD_ALARMS      TM_MAX_GLOBAL_OP + 61   /* upgrd_alarms       */ 
#define xTM_DNGRD_ALARMS      TM_MAX_GLOBAL_OP + 62   /* dngrd_alarms       */ 
#define xTM_RD_ALARMS         TM_MAX_GLOBAL_OP + 63   /* rd_alarms          */
                             
#define UTM_INTER_FCT         TM_MAX_GLOBAL_OP + 64   /* inter_fct          */
#define UTM_INTUPT_FCT        TM_MAX_GLOBAL_OP + 65   /* intupt_fct         */
#define UTM_WATDG_FCT         TM_MAX_GLOBAL_OP + 66   /* watdg_fct          */
#define UTM_TMR_START         TM_MAX_GLOBAL_OP + 67   /* tmr_start          */
#define UTM_TMR_STOP          TM_MAX_GLOBAL_OP + 68   /* tmr_stop           */
#define UTM_SET_TMR_INT       TM_MAX_GLOBAL_OP + 69   /* set_tmr_int        */

#define UTM_PLUS              TM_MAX_GLOBAL_OP + 70   /* plus               */       
#define UTM_MINUS2            TM_MAX_GLOBAL_OP + 71   /* minus2             */       
#define UTM_TIMES             TM_MAX_GLOBAL_OP + 72   /* times              */       
#define UTM_DIVIDE            TM_MAX_GLOBAL_OP + 73   /* divide             */       
#define UTM_MOD               TM_MAX_GLOBAL_OP + 74   /* mod                */       
#define UTM_AND               TM_MAX_GLOBAL_OP + 75   /* and                */       
#define UTM_OR                TM_MAX_GLOBAL_OP + 76   /* or                 */       
#define UTM_XOR               TM_MAX_GLOBAL_OP + 77   /* xor                */       
#define UTM_ROTATE_LT         TM_MAX_GLOBAL_OP + 78   /* rotate_lt          */       
#define UTM_ROTATE_RT         TM_MAX_GLOBAL_OP + 79   /* rotate_rt          */       
#define UTM_SHIFT_LT          TM_MAX_GLOBAL_OP + 80   /* shift_lt           */       
#define UTM_SHIFT_RT          TM_MAX_GLOBAL_OP + 81   /* shift_rt           */       
#define UTM_GREATER           TM_MAX_GLOBAL_OP + 82   /* greater            */       
#define UTM_LESS              TM_MAX_GLOBAL_OP + 83   /* less               */       
#define UTM_EQUALS            TM_MAX_GLOBAL_OP + 84   /* equals             */       
#define UTM_GRT_EQL           TM_MAX_GLOBAL_OP + 85   /* grt_eql            */       
#define UTM_LESS_EQL          TM_MAX_GLOBAL_OP + 86   /* less_eql           */       
#define UTM_NOT               TM_MAX_GLOBAL_OP + 87   /* not                */       
#define UTM_MINUS1            TM_MAX_GLOBAL_OP + 88   /* minus1             */       
#define UTM_WORD_CAST         TM_MAX_GLOBAL_OP + 89   /* word_cast          */       
#define UTM_LWORD_CAST        TM_MAX_GLOBAL_OP + 90   /* lword_cast         */       
#define UTM_INTEGER_CAST      TM_MAX_GLOBAL_OP + 91   /* integer_cast       */       
#define UTM_FLOAT_CAST        TM_MAX_GLOBAL_OP + 92   /* float_cast         */       
#define UTM_BOOLEAN_CAST      TM_MAX_GLOBAL_OP + 93   /* boolean_cast       */       
#define UTM_FOR_N             TM_MAX_GLOBAL_OP + 94   /* for_n              */       
#define UTM_FOR_TM_VAR        TM_MAX_GLOBAL_OP + 95   /* for_tm_var         */       
#define UTM_WAIT              TM_MAX_GLOBAL_OP + 96   /* wait               */       
#define UTM_IF_TM_VAR         TM_MAX_GLOBAL_OP + 97   /* if_tm_var          */       
#define UTM_WHILE_TM_VAR      TM_MAX_GLOBAL_OP + 98   /* while_tm_var       */       

/*
 * Define the opcodes that CAN NOT be stored.
 */                           
                                                           
#define UTM_READ_WORD         TM_MAX_GLOBAL_OP + 101  /* read_word          */
#define UTM_READ_LWORD        TM_MAX_GLOBAL_OP + 102  /* read_lword         */  
#define UTM_READ_FLOAT        TM_MAX_GLOBAL_OP + 103  /* read_lword         */
#define UTM_RD_TM_VAR         TM_MAX_GLOBAL_OP + 104  /* rd_tm_var          */
#define UTM_RD_SHDW_REG       TM_MAX_GLOBAL_OP + 105  /* rd_shdw_reg        */
#define UTM_RD_TMR            TM_MAX_GLOBAL_OP + 106  /* rd_tmr             */
#define UTM_READ_ARR          TM_MAX_GLOBAL_OP + 107  /* read_array         */
                                                       
#define UTM_HW_REG_T_SZ       TM_MAX_GLOBAL_OP + 108  /* hw_reg_tab_sz      */
#define UTM_TM_VAR_T_SZ       TM_MAX_GLOBAL_OP + 109  /* tm_var_tab_sz      */
#define UTM_SUBR_T_SZ         TM_MAX_GLOBAL_OP + 110  /* subr_tab_sz        */
#define UTM_S_SUBR_SPC        TM_MAX_GLOBAL_OP + 111  /* s_subr_space       */
#define UTM_RD_SUBR_SPC       TM_MAX_GLOBAL_OP + 112  /* rd_subr_space      */
#define UTM_TM_VAR_INIT       TM_MAX_GLOBAL_OP + 113  /* tm_var_init        */
#define UTM_HW_REG_INIT       TM_MAX_GLOBAL_OP + 114  /* hw_reg_init        */
#define UTM_ST_ST_TM_VAR_LS   TM_MAX_GLOBAL_OP + 115  /* st_st_tm_var_ls    */
#define UTM_ST_ST_TM_VAR_LS_C TM_MAX_GLOBAL_OP + 116  /* c_st_st_tm_var_ls  */
                                                                          
#define UTM_BEG_SUBR          TM_MAX_GLOBAL_OP + 117  /* beg_subr           */
#define UTM_DISC_SUBR         TM_MAX_GLOBAL_OP + 118  /* disc_subr          */
                                                                           
#define UTM_SET_SEND_CTR      TM_MAX_GLOBAL_OP + 119  /* set_send_ctr       */
#define UTM_SET_RCV_CTR       TM_MAX_GLOBAL_OP + 120  /* set_rcv_ctr        */
#define UTM_LOAD_SEND_MEM     TM_MAX_GLOBAL_OP + 121  /* load_send_mem      */
#define UTM_READ_RCV_MEM      TM_MAX_GLOBAL_OP + 122  /* read_rcv_mem       */
#define UTM_LOAD_PROC_MEM     TM_MAX_GLOBAL_OP + 123  /* load_proc_mem      */
#define UTM_READ_PROC_MEM     TM_MAX_GLOBAL_OP + 124  /* read_proc_mem      */
                                                                         
#define UTM_STATUS            TM_MAX_GLOBAL_OP + 125  /* sts_rep            */
#define UTM_ST_VAR_SIZE       TM_MAX_GLOBAL_OP + 126  /* sts_v_size         */
#define UTM_ST_HW_SIZE        TM_MAX_GLOBAL_OP + 127  /* sts_h_size         */
#define UTM_ST_VAR            TM_MAX_GLOBAL_OP + 128  /* sts_var            */
#define UTM_ST_HW             TM_MAX_GLOBAL_OP + 129  /* sts_hw             */
#define UTM_STAT_SIZE         TM_MAX_GLOBAL_OP + 130  /* sts_s_size         */

#define UTM_ST_STATE          TM_MAX_GLOBAL_OP + 131  /* st_state           */
#define UTM_INITIALIZE        TM_MAX_GLOBAL_OP + 132  /* utm_reinitialize   */


/*
 * Define symbols so functab routine can process file.
 */

#define LAST_UTM_OPCODE      TM_MAX_GLOBAL_OP +  132   /* must be same as    */
                                                       /* last opcode        */

#define DUMMY_UTM_OPCODE     TM_MAX_GLOBAL_OP +  133   /* must be 1 more     */
                                                       /* than last opcode   */

                                                                           
#endif /* UTM_FCTTAB_H */

