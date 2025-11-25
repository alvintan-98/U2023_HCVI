 
 
/* 
 *  include/bif.h  --  Built-in function numbers.
 *
 *      NOTE:   tc_bifs/biftab.blt.c is built from this file.
 *
 *  REVISION HISTORY:   (Most Recent First):
 *
 *  2008-11-07  Albert Added F_EVX_OUTPUT_SUMMARY, 
 *                            F_EVX_SUMMARY_EVENT, F_EVX_END_OF_LOT_EVENT, 
 *                            F_EVX_END_OF_WAFER_EVENT (output_summary, 
 *                            summary_event, end_of_lot_event and 
 *                            end_of_wafer_event BIF)
 *
 *  2008-07-30  Albert Added F_DUT_EEPROM_READ, F_DUT_EEPROM_WRITE
 *                     and F_DUT_EEPROM_WRITE_HEADER 
 *                     (dut_eeprom_read, dut_eeprom_write and
 *                      dut_eeprom_write_header BIF)
 *  2008-07-02  Albert Added F_CHMOD (chmod BIF)
 *  2006-05-03  cheil Added qtmu_ptc and qtmu_ptc_list
 *     
 *
 */

#ifndef BIF_H
# define BIF_H  /* Space needed between "#" and "define" so that 
                 * automatic processing of this file doesn't create
                 * a bad code line in util/bif_text.blt.c */

#include "ltx_std.h"

/*  Not a bif 
 */
#define F_NOT_A_BIF                 0       /* bad_bif */

/*  Internal Processor Functions  --  miscfct.c                 1-9
 */
#define F_SET_PRIORITY              1       /* spl */
#define F_EXEC_PROC                 2       /* exec */

/*  Error Functions  --  errfct.c                               10-19
 */
#define F_IO_ERRNUM                 10      /* get_io_errnum */
#define F_GET_ERRNUM                11      /* get_errnum */
#define F_CLR_ERRNUM                12      /* clr_errnum */
#define F_ERRNUM_TEXT               13      /* errnum_text */
#define F_GENERATE_FAULT            14      /* generate_fault */
#define F_HALT_ON_MATH_ERROR        15      /* halt_on_math_error */
#define F_MATH_ERROR_OCCURRED       16      /* math_error_occurred */
#define F_REPORT_FAULT_TEXT         17      /* report_fault_text */
#define F_MISSING_RETURN            18      /* missing_return */
#define F_UNSUPPORTED_BIF           19      /* bad_bif */

/*  Alarm Functions  -- glbfct.c                                20-39
 */
#define F_RD_ALARMS_ARRAY           20      /* rd_al_ar */ 
#define F_RD_ALARMS_BOOL            21      /* rd_al_b */ 
#define F_RD_ALARMS_BFUNC           22      /* b_rd_al */
#define F_ENABLE_ALARMS             23      /* alm_ena */
#define F_DISABLE_ALARMS            24      /* alm_dis */ 
#define F_CLEAR_ALARMS              25      /* clear_alms */ 
#define F_OPEN_ALARM_WINDOW         26      /* wndw_opn */ 
#define F_CLOSE_ALARM_WINDOW        27      /* wndw_cls */

/*  Time and Date Functions -- datefct.c                        40-49
 */
#define F_TIME                      40      /* time_bif */
#define F_DATE                      41      /* date_bif */

/*  Environment Functions -- envfct.c (some in miscfct.c)       50-79
 */
#define F_APOLLO_CMD                 50     /* apollo_cmd */
#define F_TESTER_NAME                51     /* tester_name */
#define F_PROGRAM_NAME               52     /* tp_name */
#define F_HEAD_NUMBER                56     /* head_number */
#define F_PROGRAM_DATE               57     /* prog_date */
#define F_PROGRAM_TIME               58     /* prog_time */
#define F_TM_LOAD_FILE               60     /* tm_load_file */
#define F_PROGRAM_LOAD_PATH          61     /* tp_path */
#define F_SIM_QUERY                  62     /* tester_simulated */
#define F_NIC_SHELL_COMMAND          63     /* nic_shell_command */
#define F_WAIT_FOR_NIC_SHELL_COMMAND 64     /* wait_for_nic_shell_command */
#define F_TESTER_OS                  65     /* tester_os */
#define F_TC_TYPE                    66     /* tc_type */
#define F_LTX_DMPSTK                 67     /* ltx_dmpstk */
#define F_LTX_SETDBG                 68     /* ltx_setdbg */
#define F_TESTER_TYPE                69     /* tester_type */
#define F_TESTHEAD_TYPE              70     /* testhead_type */
#define F_DIGITAL_USE_MODEL          71     /* digital_use_model */

/*  ID Eeprom Functions -- eefct.c                              80-99
 */
#define F_CRATES_PRESENT            80      /* crates_present */
#define F_BOARDS_PRESENT            81      /* boards_present */
#define F_READ_EEPROM               82      /* id_eeprom */
#define F_READ_EE_ADDR              83      /* rd_eeprom_addr */
#define F_SET_EE_ADDR               84      /* wr_eeprom_addr */
#define F_DUT_EEPROM_READ           85      /* dut_eeprom_read_eefct */
#define F_DUT_EEPROM_WRITE          86      /* dut_eeprom_write_eefct */
#define F_DUT_EEPROM_WRITE_HEADER   87      /* dut_eeprom_write_header_eefct */

/*  Timer and wait Functions -- timefct.c                       100-119
 */
#define F_START_TIMER               100     /* f_start_timer */
#define F_STOP_TIMER                101     /* f_stop_timer  */
#define F_SNAP_TIMER                102     /* f_snap_timer  */

#define F_WORD_WAIT                 110     /* w_wait  */
#define F_LWORD_WAIT                111     /* u_wait  */
#define F_SHORT_WAIT                112     /* s_wait */
#define F_INTEGER_WAIT              113     /* i_wait  */
#define F_FLOAT_WAIT                114     /* f_wait  */
#define F_DOUBLE_WAIT               115     /* d_wait  */

/*  Action Packet Functions -- apfct.c                          120-129
 */
#define F_SEND_AP                   120     /* xmit_apk */
#define F_RCV_DATA                  121     /* rcv_data */       

/*  Data Functions -- miscfct.c                                 130-139
 */
#define F_COPY_DATA                 130     /* cpy_data */
#define F_SET_ARR                   131     /* set_arr */
#define F_READ_ARR                  132     /* rd_arr */
#define F_SET_ADR                   133     /* set_addr */
#define F_READ_ADR                  134     /* rd_addr */
#define F_LTX_SET_ADR               135     /* ltx_set_addr */
#define F_LTX_READ_ADR              136     /* ltx_rd_addr */
#define F_LTX_IS_MEM                137     /* ltx_is_mem */
#define F_LTX_SET_L_ADR             138     /* ltx_set_l_addr */
#define F_LTX_READ_L_ADR            139     /* ltx_rd_l_addr */

/*  I/O Functions -- fiofct.c                                   140-179
 */
#define F_DELETE                    140     /* fio_delete */
#define F_OPEN                      141     /* fio_open */
#define F_CLOSE                     142     /* fio_close */
#define F_EXIST                     143     /* fio_exist */
#define F_SEEK                      144     /* fio_seek */
#define F_TRUNCATE                  145     /* fio_truncate */
#define F_FLUSH                     146     /* fio_flush */
#define F_INQUIRE                   147     /* fio_inquire */
#define F_LOCATE                    148     /* fio_locate */
#define F_WRITE                     149     /* fio_write */
#define F_READ                      150     /* fio_read */
#define F_PRINT                     151     /* fio_print */
#define F_SPRINT                    152     /* fio_sprint */
#define F_INPUT                     153     /* fio_input */
#define F_SINPUT                    154     /* fio_sinput */
#define F_CONTROL                   155     /* fio_control */
#define F_AREAD                     156     /* fio_ar_read */
#define F_AWRITE                    157     /* fio_ar_write */  
#define F_CHMOD                     158     /* fio_chmod */  

    
/* NOTE - IMPORTANT - ATTENTION - HEY, THIS MEANS YOU! 
   There are more DLOG functions at numbers 1900 - 2000 below!
 */

/*  Pacemaker Functions -- pmfct.c                              210-239
 */
#define F_PM_CLR_TIMELINE           210     /* pm_clr_timeline */
#define F_PM_ADD_EVENT              211     /* pm_add_event */
#define F_PM_ADD_D_TIME             212     /* pm_add_time_wait */
#define F_PM_ADD_CLK                213     /* pm_add_clk_wait */
#define F_PM_FMT_EVENT              214     /* pm_fmt_event */
#define F_PM_FMT_D_TIME             215     /* pm_fmt_time_wait */
#define F_PM_FMT_CLK                216     /* pm_fmt_clk_wait */
#define F_PM_ADD_LOOP               217     /* pm_lp_add */
#define F_PM_ADD_LOOP_END           218     /* pm_lp_end */
#define F_PM_FMT_LOOP               219     /* pm_fm_loop */
#define F_PM_FMT_LOOP_END           220     /* pm_fm_end_loop */
#define F_PM_ADD_COND_LOOP          221     /* pm_c_lp_add */
#define F_PM_ADD_COND_LOOP_END_HI   222     /* pm_c_lp_end_hi */
#define F_PM_FMT_COND_LOOP          223     /* pm_fm_c_lp */
#define F_PM_FMT_COND_LOOP_END      224     /* pm_fm_c_end_lp */
#define F_PM_ADD_LABEL              225     /* pm_add_label */
#define F_PM_ADD_JUMP_LABEL_HI      226     /* pm_add_jump_label_hi */
#define F_PM_ADD_JUMP_ID_HI         227     /* pm_add_jump_id_hi */
#define F_PM_ADD_COND_LOOP_END_LO   228     /* pm_c_lp_end_lo */
#define F_PM_ADD_JUMP_LABEL_LO      229     /* pm_add_jump_label_lo */
#define F_PM_ADD_JUMP_ID_LO         230     /* pm_add_jump_id_lo */

/*  Test Block Functions -- testfct.c                           240-249
 */
#define F_TEST_BLOCK                240     /* test_block */ 
#define F_TEST_END                  241     /* test_end */
#define F_TEST_SET_NAME             242     /* test_set_name */


#define F_SET_STOP_RETEST           264     /* set_stop_retest */
#define F_SET_STOP_RESTART          265     /* set_stop_restart */


/*  Randomize Functions -- random.c                            310-311
 */
#define F_RND                       310     /* rnd */
#define F_RANDOMIZE                 311     /* randomize */

/* miscfct.c                                                   312-316
*/

#define F_SET_VIRTUAL_INVENTORY     313     /* set_virtual_inventory */
#define F_INQ_VIRTUAL_INVENTORY     314     /* inq_virtual_inventory */

/*  Math Functions -- mathfct.c / mc881_ffpfct.s                317-419
 */
#define F_ATN2_ARRAY_F              315     /* atn2_array_f */
#define F_ATN2_ARRAY_D              316     /* atn2_array_d */
#define F_SGN_SHORT_TO_INT          317     /* s_sgn_to_int */ 
#define F_TAN_ARRAY_F               318     /* tan_array_f */
#define F_TAN_ARRAY_D               319     /* tan_array_d */
#define F_SIN_FLOAT                 320     /* f_sin */
#define F_SIN_DOUBLE                321     /* d_sin */
#define F_COS_FLOAT                 322     /* f_cos */
#define F_COS_DOUBLE                323     /* d_cos */
#define F_TAN_FLOAT                 324     /* f_tan */
#define F_TAN_DOUBLE                325     /* d_tan */
#define F_ACS_FLOAT                 326     /* f_acs */
#define F_ACS_DOUBLE                327     /* d_acs */
#define F_ASN_FLOAT                 328     /* f_asn */
#define F_ASN_DOUBLE                329     /* d_asn */
#define F_ATN_FLOAT                 330     /* f_atn */
#define F_ATN_DOUBLE                331     /* d_atn */ 
#define F_DEG_FLOAT                 332     /* f_deg */
#define F_DEG_DOUBLE                333     /* d_deg */
#define F_RAD_FLOAT                 334     /* f_rad */
#define F_RAD_DOUBLE                335     /* d_rad */
#define F_EXP_FLOAT                 336     /* f_exp */
#define F_EXP_DOUBLE                337     /* d_exp */
#define F_LN_FLOAT                  338     /* f_ln */
#define F_LN_DOUBLE                 339     /* d_ln */
#define F_LOG_FLOAT                 340     /* f_log */
#define F_LOG_DOUBLE                341     /* d_log */
#define F_SGN_SHORT                 342     /* s_sgn */ 
#define F_SGN_INTEGER               343     /* i_sgn */ 
#define F_SGN_FLOAT                 344     /* f_sgn */
#define F_SGN_DOUBLE                345     /* d_sgn */
#define F_ABS_SHORT                 346     /* s_abs */
#define F_ABS_INTEGER               347     /* i_abs */
#define F_ABS_FLOAT                 348     /* f_abs */
#define F_ABS_DOUBLE                349     /* d_abs */
#define F_SQR_WORD                  350     /* w_sqr */
#define F_SQR_UNSIGNED              351     /* u_sqr */
#define F_SQR_SHORT                 352     /* s_sqr */
#define F_SQR_INTEGER               353     /* i_sqr */
#define F_SQR_FLOAT                 354     /* f_sqr */
#define F_SQR_DOUBLE                355     /* d_sqr */
#define F_POW_WORD                  356     /* w_pow */
#define F_POW_UNSIGNED              357     /* u_pow */
#define F_POW_SHORT                 358     /* s_pow */
#define F_POW_INTEGER               359     /* i_pow */
#define F_POW_FLOAT                 360     /* f_pow */
#define F_POW_DOUBLE                361     /* d_pow */
#define F_L_SHIFT_WORD              362     /* w_l_shft */
#define F_L_SHIFT_UNSIGNED          363     /* u_l_shft */
#define F_L_SHIFT_SHORT             364     /* s_l_shft */
#define F_L_SHIFT_INTEGER           365     /* i_l_shft */
#define F_R_SHIFT_WORD              366     /* w_r_shft */
#define F_R_SHIFT_UNSIGNED          367     /* u_r_shft */
#define F_R_SHIFT_SHORT             368     /* s_r_shft */
#define F_R_SHIFT_INTEGER           369     /* i_r_shft */
#define F_L_ROTATE_WORD             370     /* w_l_rot */
#define F_L_ROTATE_UNSIGNED         371     /* u_l_rot */
#define F_L_ROTATE_SHORT            372     /* s_l_rot */
#define F_L_ROTATE_INTEGER          373     /* i_l_rot */
#define F_R_ROTATE_WORD             374     /* w_r_rot */       
#define F_R_ROTATE_UNSIGNED         375     /* u_r_rot */
#define F_R_ROTATE_SHORT            376     /* s_r_rot */
#define F_R_ROTATE_INTEGER          377     /* i_r_rot */
#define F_ATN2_FLOAT                378     /* f_atn2 */
#define F_ATN2_DOUBLE               379     /* d_atn2 */
#define F_LINEAR_REGRESSION_F       380     /* linear_regression_f */
#define F_LINEAR_REGRESSION_D       381     /* linear_regression_d */
#define F_LINEAR_REGRESSION_I       382     /* linear_regression_i */
#define F_BEST_FIT_LINE_F           383     /* best_fit_line_f */
#define F_BEST_FIT_LINE_D           384     /* best_fit_line_d */
#define F_BEST_FIT_LINE_I           385     /* best_fit_line_i */
#define F_ABS_ARRAY_F               386     /* abs_array_f */
#define F_ABS_ARRAY_D               387     /* abs_array_d */
#define F_ABS_ARRAY_I               388     /* abs_array_i */
#define F_ABS_ARRAY_S               389     /* abs_array_s */
#define F_ACS_ARRAY_F               390     /* acs_array_f */
#define F_ACS_ARRAY_D               391     /* acs_array_d */
#define F_ASN_ARRAY_F               392     /* asn_array_f */
#define F_ASN_ARRAY_D               393     /* asn_array_d */
#define F_ATN_ARRAY_F               394     /* atn_array_f */
#define F_ATN_ARRAY_D               395     /* atn_array_d */
#define F_COS_ARRAY_F               396     /* cos_array_f */
#define F_COS_ARRAY_D               397     /* cos_array_d */
#define F_DEG_ARRAY_F               398     /* deg_array_f */
#define F_DEG_ARRAY_D               399     /* deg_array_d */
#define F_EXP_ARRAY_F               400     /* exp_array_f */
#define F_EXP_ARRAY_D               401     /* exp_array_d */
#define F_LN_ARRAY_F                402     /* ln_array_f */
#define F_LN_ARRAY_D                403     /* ln_array_d */
#define F_LOG_ARRAY_F               404     /* log_array_f */
#define F_LOG_ARRAY_D               405     /* log_array_d */
#define F_RAD_ARRAY_F               406     /* rad_array_f */
#define F_RAD_ARRAY_D               407     /* rad_array_d */
#define F_SGN_ARRAY_S               408     /* sgn_array_s */
#define F_SGN_ARRAY_I               409     /* sgn_array_i */
#define F_SGN_ARRAY_F               410     /* sgn_array_f */
#define F_SGN_ARRAY_D               411     /* sgn_array_d */
#define F_SIN_ARRAY_F               412     /* sin_array_f */
#define F_SIN_ARRAY_D               413     /* sin_array_d */
#define F_SQR_ARRAY_W               414     /* sqr_array_w */
#define F_SQR_ARRAY_L               415     /* sqr_array_l */
#define F_SQR_ARRAY_S               416     /* sqr_array_s */
#define F_SQR_ARRAY_I               417     /* sqr_array_i */
#define F_SQR_ARRAY_F               418     /* sqr_array_f */
#define F_SQR_ARRAY_D               419     /* sqr_array_d */

/*  String Functions -- srfct.c                                420-469
 */
#define F_ASC                       420     /* asc */
#define F_CHR_WORD                  421     /* w_chr */
#define F_CHR_UNSIGNED              422     /* u_chr */
#define F_CHR_SHORT                 423     /* w_chr */
#define F_CHR_INTEGER               424     /* u_chr */
#define F_LEN_STRING                425     /* str_len */
#define F_MAXLEN_STRING             426     /* str_max */
#define F_POS_STRING                427     /* pos */
#define F_ADJUST_STR_SIZE           428     /* str_adjust_size */
#define F_STR_INDEX                 429     /* str_index */
#define F_CLR_STR                   430     /* str_clear */ 
#define F_RETURN_STRING             431     /* str_return */

#define F_STOSH                     432     /* str_to_short */   
#define F_STOW                      433     /* str_to_word */
#define F_STOI                      434     /* str_to_int */ 
#define F_STOU                      435     /* str_to_uns */ 
#define F_STOF                      436     /* str_to_float */
#define F_STOD                      437     /* str_to_double */
#define F_STORI                     438     /* str_to_int */   
#define F_SHTOS                     439     /* short_to_str */ 
#define F_DTOS                      440     /* double_to_str */ 
#define F_FTOS                      441     /* float_to_str */ 
#define F_ITOS                      442     /* int_to_str */
#define F_WTOS                      443     /* word_to_str */ 
#define F_UTOS                      444     /* uns_to_str */

#define F_S_TO_A_STRING             445     /* str_array_assign */
#define F_INSERT_STRING             446     /* str_insert */
#define F_SUBSTRING                 447     /* str_substring */

/*  Set Functions -- setfct.c                                   470-529
 */
#define F_AND_SET                   470     /* set_and */
#define F_OR_SET                    471     /* set_or */
#define F_XOR_SET                   472     /* set_xor */
#define F_REMOVE_SET                473     /* set_remove */
#define F_NOT_SET                   474     /* set_not */
#define F_EQUALITY_SET              475     /* set_equal */
#define F_INCLUSION_SET             476     /* set_subset */
#define F_INCLUSION_SETELEM         477     /* set_element */
#define F_MAX_SET                   478     /* set_max */
#define F_MIN_SET                   479     /* set_min */ 
#define F_RIGHT_SHIFT_SET           480     /* set_right_shift */
#define F_LEFT_SHIFT_SET            481     /* set_left_shift */
#define F_RT_ROTATE_SET             482     /* set_rt_rotate */
#define F_LFT_ROTATE_SET            483     /* set_lf_rotate */
#define F_ADJUST_SET_SIZE           484     /* set_adjust_size */
#define F_POP_SET                   485     /* set_pop */
#define F_PUSH_SET                  486     /* set_push */
#define F_CLR_SET                   487     /* set_clear */
#define F_RETURN_SET                488     /* set_return */   
#define F_S_TO_A_SET                489     /* set_array_assign */
#define F_BUILD_SET                 490     /* set_build */
#define F_WORD_TO_SET               491     /* set_word */
#define F_SHORT_TO_SET              492     /* set_word */
#define F_NUM_TO_SET                493     /* set_num */
#define F_LIST_TO_SET               494     /* set_list */
#define F_SET_TO_WORD               495     /* set_to_word */
#define F_SET_TO_LWORD              496     /* set_to_lword */
#define F_SET_TO_SHORT              497     /* set_to_word */
#define F_SET_TO_INTEGER            498     /* set_to_lword */
#define F_MAXLEN_SET                501     /* inline_bif */
#define F_POP_SET_INTO_AP           502     /* set_pop_into_ap */

/*  List Functions -- listfct.c                                 530-579
 */
#define F_LIST_INDEX                530     /* list_element */
#define F_SUBLIST                   531     /* list_group */ 
#define F_BUILD_LIST                532     /* list_build */           
#define F_SET_TO_LIST               533     /* list_set */
#define F_LEN_LIST                  534     /* list_len */
#define F_ADD_LIST                  535     /* list_add */
#define F_REMOVE_LIST               536     /* list_sub */
#define F_EQUALITY_LIST             537     /* list_equal */
#define F_INCLUSION_LIST            538     /* list_include */
#define F_MAX_LIST                  539     /* list_max */
#define F_MIN_LIST                  540     /* list_min */
#define F_S_TO_A_LIST               541     /* list_array_assign */
#define F_CLR_LIST                  542     /* list_clear */
#define F_RETURN_LIST               543     /* list_return */
#define F_POP_LIST                  544     /* list_pop */
#define F_FIX_LIST_ON_STK           545     /* list_fix */
#define F_MAXLEN_LIST               546     /* inline_bif */
#define F_INSERT_LIST               547     /* list_insert */


/*  Array Functions -- arrfct.c                                 580-679
 */
#define F_A_RROTATE_WORD            580     /* w_a_rrotate */
#define F_A_RROTATE_UNSIGNED        581     /* u_a_rrotate */
#define F_A_RROTATE_INTEGER         583     /* i_a_rrotate */
#define F_A_LROTATE_WORD            584     /* w_a_lrotate */
#define F_A_LROTATE_UNSIGNED        585     /* u_a_lrotate */
#define F_A_LROTATE_INTEGER         587     /* i_a_lrotate */
#define F_A_RSHIFT_WORD             588     /* w_a_rshift */
#define F_A_RSHIFT_UNSIGNED         589     /* u_a_rshift */
#define F_A_RSHIFT_INTEGER          591     /* i_a_rshift */
#define F_A_LSHIFT_WORD             592     /* w_a_lshift */
#define F_A_LSHIFT_UNSIGNED         593     /* u_a_lshift */
#define F_A_LSHIFT_INTEGER          595     /* i_a_lshift */
#define F_AVG_WORD                  596     /* w_arr_avg */
#define F_AVG_UNSIGNED              597     /* u_arr_avg */
#define F_AVG_INTEGER               599     /* i_arr_avg */
#define F_AVG_FLOAT                 600     /* f_arr_avg */
#define F_AVG_DOUBLE                601     /* d_arr_avg */
#define F_SUM_WORD                  602     /* w_arr_sum */
#define F_SUM_UNSIGNED              603     /* u_arr_sum */
#define F_SUM_INTEGER               605     /* i_arr_sum */
#define F_SUM_FLOAT                 606     /* f_arr_sum */
#define F_SUM_DOUBLE                607     /* d_arr_sum */
#define F_XTRM_WORD                 608     /* w_arr_xtrm */
#define F_XTRM_UNSIGNED             609     /* u_arr_xtrm */
#define F_XTRM_SHORT                610     /* s_arr_xtrm */
#define F_XTRM_INTEGER              611     /* i_arr_xtrm */
#define F_XTRM_FLOAT                612     /* f_arr_xtrm */
#define F_XTRM_DOUBLE               613     /* d_arr_xtrm */
#define F_RMS_WORD                  614     /* w_arr_rms */
#define F_RMS_UNSIGNED              615     /* u_arr_rms */
#define F_RMS_INTEGER               617     /* i_arr_rms */
#define F_RMS_FLOAT                 618     /* f_arr_rms */
#define F_RMS_DOUBLE                619     /* d_arr_rms */
#define F_POLAR_FLOAT               620     /* f_arr_polar */
#define F_POLAR_DOUBLE              621     /* d_arr_polar */
#define F_POP_ARRAY                 622     /* array_pop */  
#define F_FIX_ARRAY_ON_STK          623     /* array_fix */
#define F_CLR_ARRAY                 624     /* array_clear */
#define F_RETURN_ARRAY              625     /* array_return */
#define F_FIX_SAP_STK_ARRAY         626     /* fix_sap_array */
#define F_GATHER_1D                 627     /* gather_1d */ 
#define F_SCATTER_1D                628     /* scatter_1d */ 
#define F_TRANSPOSE                 629     /* transpose */
#define F_PICK_ELEMENTS_F           630     /* pick_elements_f */
#define F_PICK_ELEMENTS_D           631     /* pick_elements_d */
#define F_PICK_ELEMENTS_I           632     /* pick_elements_i */
#define F_PICK_SEGMENTS_F           633     /* pick_segments_f */
#define F_PICK_SEGMENTS_D           634     /* pick_segments_d */
#define F_PICK_SEGMENTS_I           635     /* pick_segments_i */
#define F_MASK_BITS                 636     /* mask_bits */
#define F_WORDS_INTO_LWORD          637     /* pack_words_into_lword */
#define F_LWORD_INTO_WORDS          638     /* split_lword_into_words */
#define F_PICK_ELEMENTS_W           639     /* pick_elements_w */
#define F_PICK_SEGMENTS_W           640     /* pick_segments_w */
#define F_DSP_RAMP                  641     /* dsp_ramp */
#define F_DSP_TRIANGLE              642     /* dsp_triangle */
#define F_DSP_SINE_BIN_F            643     /* dsp_sine_bin_f */
#define F_DSP_SINE_FREQ_F           644     /* dsp_sine_freq_f */
#define F_DSP_SINE_BIN_D            645     /* dsp_sine_bin_d */
#define F_DSP_SINE_FREQ_D           646     /* dsp_sine_freq_d */
#define F_FLOAT_TO_LWORD            647     /* dsp_float_to_lword */
#define F_DOUBLE_TO_LWORD           648     /* dsp_double_to_lword */
#define F_GET_TAG_ARRAY_FLOAT       649     /* get_tag_array_f */
#define F_GET_TAG_ARRAY_DOUBLE      650     /* get_tag_array_d */
#define F_GET_TAG_ARRAY_WORD        651     /* get_tag_array_w */
#define F_GET_TAG_ARRAY_KEEP_LWORD  652     /* get_tag_array_keep_lw */
#define F_GET_TAG_ARRAY_KEEP_WORD   653     /* get_tag_array_keep_w */
#define F_GET_TAG_ARRAY_LWORD       654     /* get_tag_array_lw */
#define F_MAX_ARRAY_SHORT           655     /* array_max_short */
#define F_MAX_ARRAY_INTEGER         656     /* array_max_integer */
#define F_MAX_ARRAY_WORD            657     /* array_max_word */
#define F_MAX_ARRAY_LWORD           658     /* array_max_lword */
#define F_MAX_ARRAY_FLOAT           659     /* array_max_float */
#define F_MAX_ARRAY_DOUBLE          660     /* array_max_double */
#define F_MIN_ARRAY_SHORT           661     /* array_min_short */
#define F_MIN_ARRAY_INTEGER         662     /* array_min_integer */
#define F_MIN_ARRAY_WORD            663     /* array_min_word */
#define F_MIN_ARRAY_LWORD           664     /* array_min_lword */
#define F_MIN_ARRAY_FLOAT           665     /* array_min_float */
#define F_MIN_ARRAY_DOUBLE          666     /* array_min_double */

#define F_EXPAND_SEGMENTS_F         667     /* expand_segments_f */
#define F_EXPAND_SEGMENTS_D         668     /* expand_segments_d */
#define F_EXPAND_SEGMENTS_I         669     /* expand_segments_i */
#define F_EXPAND_SEGMENTS_S         670     /* expand_segments_s */

#define F_REAL_TO_COMPLEX_F         671     /* real2complex_f */
#define F_REAL_TO_COMPLEX_D         672     /* real2complex_d */
#define F_COMPLEX_TO_REAL_F         673     /* complex2real_f */
#define F_COMPLEX_TO_REAL_D         674     /* complex2real_d */

/*  Vector To Scalar Functions -- sclrfct.c                     680-879
 */
#define F_ADD_AS_WORD               680     /* w_sc_add */
#define F_ADD_AS_UNSIGNED           681     /* u_sc_add */
#define F_ADD_AS_SHORT              682     /* s_sc_add */
#define F_ADD_AS_INTEGER            683     /* i_sc_add */
#define F_ADD_AS_FLOAT              684     /* f_sc_add */
#define F_ADD_AS_DOUBLE             685     /* d_sc_add */
#define F_DIV_AS_WORD               686     /* w_sc_div */
#define F_DIV_AS_UNSIGNED           687     /* u_sc_div */
#define F_DIV_AS_SHORT              688     /* s_sc_div */
#define F_DIV_AS_INTEGER            689     /* i_sc_div */
#define F_DIV_AS_FLOAT              690     /* f_sc_div */
#define F_DIV_AS_DOUBLE             691     /* d_sc_div */
#define F_DIV_SA_WORD               692     /* w_scv_div */
#define F_DIV_SA_UNSIGNED           693     /* u_scv_div */
#define F_DIV_SA_SHORT              694     /* s_scv_div */
#define F_DIV_SA_INTEGER            695     /* i_scv_div */
#define F_DIV_SA_FLOAT              696     /* f_scv_div */
#define F_DIV_SA_DOUBLE             697     /* d_scv_div */
#define F_MUL_AS_WORD               698     /* w_sc_mul */
#define F_MUL_AS_UNSIGNED           699     /* u_sc_mul */
#define F_MUL_AS_SHORT              700     /* s_sc_mul */
#define F_MUL_AS_INTEGER            701     /* i_sc_mul */
#define F_MUL_AS_FLOAT              702     /* f_sc_mul */
#define F_MUL_AS_DOUBLE             703     /* d_sc_mul */
#define F_SUB_AS_WORD               704     /* w_sc_sub */
#define F_SUB_AS_UNSIGNED           705     /* u_sc_sub */
#define F_SUB_AS_SHORT              706     /* s_sc_sub */
#define F_SUB_AS_INTEGER            707     /* i_sc_sub */
#define F_SUB_AS_FLOAT              708     /* f_sc_sub */
#define F_SUB_AS_DOUBLE             709     /* d_sc_sub */
#define F_SUB_SA_WORD               710     /* w_scv_sub */
#define F_SUB_SA_UNSIGNED           711     /* u_scv_sub */
#define F_SUB_SA_SHORT              712     /* s_scv_sub */
#define F_SUB_SA_INTEGER            713     /* i_scv_sub */
#define F_SUB_SA_FLOAT              714     /* f_scv_sub */
#define F_SUB_SA_DOUBLE             715     /* d_scv_sub */
#define F_PWR_AS_WORD               716     /* w_sc_pow */
#define F_PWR_AS_UNSIGNED           717     /* u_sc_pow */
#define F_PWR_AS_SHORT              718     /* s_sc_pow */
#define F_PWR_AS_INTEGER            719     /* i_sc_pow */
#define F_PWR_AS_FLOAT              720     /* f_sc_pow */
#define F_PWR_AS_DOUBLE             721     /* d_sc_pow */
#define F_PWR_SA_WORD               722     /* w_scv_pow */
#define F_PWR_SA_UNSIGNED           723     /* u_scv_pow */
#define F_PWR_SA_SHORT              724     /* s_scv_pow */
#define F_PWR_SA_INTEGER            725     /* i_scv_pow */
#define F_PWR_SA_FLOAT              726     /* f_scv_pow */
#define F_PWR_SA_DOUBLE             727     /* d_scv_pow */
#define F_AND_AS_WORD               728     /* w_sc_and */
#define F_AND_AS_UNSIGNED           729     /* u_sc_and */
#define F_AND_AS_SHORT              730     /* s_sc_and */
#define F_AND_AS_INTEGER            731     /* i_sc_and */
#define F_OR_AS_WORD                732     /* w_sc_or */
#define F_OR_AS_UNSIGNED            733     /* u_sc_or */
#define F_OR_AS_SHORT               734     /* s_sc_or */
#define F_OR_AS_INTEGER             735     /* i_sc_or */
#define F_XOR_AS_WORD               736     /* w_sc_xor */
#define F_XOR_AS_UNSIGNED           737     /* u_sc_xor */
#define F_XOR_AS_SHORT              738     /* s_sc_xor */
#define F_XOR_AS_INTEGER            739     /* i_sc_xor */
#define F_S_TO_A_WORD               740     /* w_sc_assign */
#define F_S_TO_A_UNSIGNED           741     /* u_sc_assign */    
#define F_S_TO_A_SHORT              742     /* s_sc_assign */
#define F_S_TO_A_INTEGER            743     /* i_sc_assign */
#define F_S_TO_A_FLOAT              744     /* f_sc_assign */
#define F_S_TO_A_DOUBLE             745     /* d_sc_assign */
#define F_S_TO_A_BOOL               746     /* w_sc_assign */

/* array shifting - sclrfct.c */
#define F_LS_AS_WORD                766     /* w_sc_ls */
#define F_LS_AS_UNSIGNED            767     /* u_sc_ls */
#define F_LS_AS_SHORT               768     /* s_sc_ls */
#define F_LS_AS_INTEGER             769     /* i_sc_ls */

#define F_RS_AS_WORD                774     /* w_sc_rs */
#define F_RS_AS_UNSIGNED            775     /* u_sc_rs */
#define F_RS_AS_SHORT               776     /* s_sc_rs */
#define F_RS_AS_INTEGER             777     /* i_sc_rs */

/* array rotating - sclrfct.c */
#define F_ROTL_AS_WORD              782     /* w_sc_l_rot */
#define F_ROTL_AS_UNSIGNED          783     /* u_sc_l_rot */
#define F_ROTL_AS_SHORT             784     /* s_sc_l_rot */
#define F_ROTL_AS_INTEGER           785     /* i_sc_l_rot */

#define F_ROTR_AS_WORD              790     /* w_sc_r_rot */
#define F_ROTR_AS_UNSIGNED          791     /* u_sc_r_rot */
#define F_ROTR_AS_SHORT             792     /* s_sc_r_rot */
#define F_ROTR_AS_INTEGER           793     /* i_sc_r_rot */

#define F_EQU_AS_WORD               798     /* w_sc_equ */
#define F_EQU_AS_UNSIGNED           799     /* u_sc_equ */
#define F_EQU_AS_SHORT              800     /* s_sc_equ */
#define F_EQU_AS_INTEGER            801     /* i_sc_equ */
#define F_EQU_AS_FLOAT              802     /* f_sc_equ */
#define F_EQU_AS_DOUBLE             803     /* d_sc_equ */

#define F_NEQ_AS_WORD               807     /* w_sc_neq */
#define F_NEQ_AS_UNSIGNED           808     /* u_sc_neq */
#define F_NEQ_AS_SHORT              809     /* s_sc_neq */
#define F_NEQ_AS_INTEGER            810     /* i_sc_neq */
#define F_NEQ_AS_FLOAT              811     /* f_sc_neq */
#define F_NEQ_AS_DOUBLE             812     /* d_sc_neq */

                                                       
#define F_LT_AS_WORD                816     /* w_sc_lt */
#define F_LT_AS_UNSIGNED            817     /* u_sc_lt */
#define F_LT_AS_SHORT               818     /* s_sc_lt */
#define F_LT_AS_INTEGER             819     /* i_sc_lt */
#define F_LT_AS_FLOAT               820     /* f_sc_lt */
#define F_LT_AS_DOUBLE              821     /* d_sc_lt */
        
#define F_LT_SA_WORD                823     /* w_sc_gt */
#define F_LT_SA_UNSIGNED            824     /* u_sc_gt */
#define F_LT_SA_SHORT               825     /* s_sc_gt */
#define F_LT_SA_INTEGER             826     /* i_sc_gt */
#define F_LT_SA_FLOAT               827     /* f_sc_gt */
#define F_LT_SA_DOUBLE              828     /* d_sc_gt */
        
#define F_GT_AS_WORD                830     /* w_sc_gt */
#define F_GT_AS_UNSIGNED            831     /* u_sc_gt */
#define F_GT_AS_SHORT               832     /* s_sc_gt */
#define F_GT_AS_INTEGER             833     /* i_sc_gt */
#define F_GT_AS_FLOAT               834     /* f_sc_gt */
#define F_GT_AS_DOUBLE              835     /* d_sc_gt */
        
#define F_GT_SA_WORD                837     /* w_sc_lt */
#define F_GT_SA_UNSIGNED            838     /* u_sc_lt */
#define F_GT_SA_SHORT               839     /* s_sc_lt */
#define F_GT_SA_INTEGER             840     /* i_sc_lt */
#define F_GT_SA_FLOAT               841     /* f_sc_lt */
#define F_GT_SA_DOUBLE              842     /* d_sc_lt */
        
#define F_GE_AS_WORD                844     /* w_sc_ge */
#define F_GE_AS_UNSIGNED            845     /* u_sc_ge */
#define F_GE_AS_SHORT               846     /* s_sc_ge */
#define F_GE_AS_INTEGER             847     /* i_sc_ge */
#define F_GE_AS_FLOAT               848     /* f_sc_ge */
#define F_GE_AS_DOUBLE              849     /* d_sc_ge */
        
#define F_GE_SA_WORD                852     /* w_sc_le */
#define F_GE_SA_UNSIGNED            853     /* u_sc_le */
#define F_GE_SA_SHORT               854     /* s_sc_le */
#define F_GE_SA_INTEGER             855     /* i_sc_le */
#define F_GE_SA_FLOAT               856     /* f_sc_le */
#define F_GE_SA_DOUBLE              857     /* d_sc_le */
        
#define F_LE_AS_WORD                860     /* w_sc_le */
#define F_LE_AS_UNSIGNED            861     /* u_sc_le */
#define F_LE_AS_SHORT               862     /* s_sc_le */
#define F_LE_AS_INTEGER             863     /* i_sc_le */
#define F_LE_AS_FLOAT               864     /* f_sc_le */
#define F_LE_AS_DOUBLE              865     /* d_sc_le */
        
#define F_LE_SA_WORD                868     /* w_sc_ge */
#define F_LE_SA_UNSIGNED            869     /* u_sc_ge */
#define F_LE_SA_SHORT               870     /* s_sc_ge */
#define F_LE_SA_INTEGER             871     /* i_sc_ge */
#define F_LE_SA_FLOAT               872     /* f_sc_ge */
#define F_LE_SA_DOUBLE              873     /* d_sc_ge */
      

/*  Vector To Vector Functions -- vecfct.c                      880-1079
 */
#define F_ADD_A_WORD                880     /* w_vec_add */
#define F_ADD_A_UNSIGNED            881     /* u_vec_add */
#define F_ADD_A_SHORT               882     /* s_vec_add */
#define F_ADD_A_INTEGER             883     /* i_vec_add */
#define F_ADD_A_FLOAT               884     /* f_vec_add */
#define F_ADD_A_DOUBLE              885     /* d_vec_add */ 

#define F_DIV_A_WORD                886     /* w_vec_div */
#define F_DIV_A_UNSIGNED            887     /* u_vec_div */
#define F_DIV_A_SHORT               888     /* s_vec_div */
#define F_DIV_A_INTEGER             889     /* i_vec_div */
#define F_DIV_A_FLOAT               890     /* f_vec_div */
#define F_DIV_A_DOUBLE              891     /* d_vec_div */

#define F_MUL_A_WORD                892     /* w_vec_mul */
#define F_MUL_A_UNSIGNED            893     /* u_vec_mul */
#define F_MUL_A_SHORT               894     /* s_vec_mul */
#define F_MUL_A_INTEGER             895     /* i_vec_mul */
#define F_MUL_A_FLOAT               896     /* f_vec_mul */
#define F_MUL_A_DOUBLE              897     /* d_vec_mul */

#define F_SUB_A_WORD                898     /* w_vec_sub */
#define F_SUB_A_UNSIGNED            899     /* u_vec_sub */
#define F_SUB_A_SHORT               900     /* s_vec_sub */
#define F_SUB_A_INTEGER             901     /* i_vec_sub */
#define F_SUB_A_FLOAT               902     /* f_vec_sub */
#define F_SUB_A_DOUBLE              903     /* d_vec_sub */

#define F_PWR_A_WORD                904     /* w_vec_pow */
#define F_PWR_A_UNSIGNED            905     /* u_vec_pow */
#define F_PWR_A_SHORT               906     /* s_vec_pow */
#define F_PWR_A_INTEGER             907     /* i_vec_pow */
#define F_PWR_A_FLOAT               908     /* f_vec_pow */
#define F_PWR_A_DOUBLE              909     /* d_vec_pow */

#define F_AND_A_WORD                910     /* w_vec_and */
#define F_AND_A_UNSIGNED            911     /* u_vec_and */
#define F_AND_A_SHORT               912     /* w_vec_and */
#define F_AND_A_INTEGER             913     /* u_vec_and */
#define F_AND_A_BOOL                914     /* w_vec_and */

#define F_OR_A_WORD                 915     /* w_vec_or */
#define F_OR_A_UNSIGNED             916     /* u_vec_or */
#define F_OR_A_SHORT                917     /* w_vec_or */
#define F_OR_A_INTEGER              918     /* u_vec_or */
#define F_OR_A_BOOL                 919     /* w_vec_or */

#define F_XOR_A_WORD                920     /* w_vec_xor */
#define F_XOR_A_UNSIGNED            921     /* u_vec_xor */
#define F_XOR_A_SHORT               922     /* w_vec_xor */
#define F_XOR_A_INTEGER             923     /* u_vec_xor */
#define F_XOR_A_BOOL                924     /* w_vec_xor */

#define F_NOT_A_WORD                925     /* w_vec_not */
#define F_NOT_A_UNSIGNED            926     /* u_vec_not */
#define F_NOT_A_SHORT               927     /* w_vec_not */
#define F_NOT_A_INTEGER             928     /* u_vec_not */
#define F_NOT_A_BOOL                929     /* b_vec_not */

#define F_LT_A_WORD                 930     /* w_vec_lt */
#define F_LT_A_UNSIGNED             931     /* u_vec_lt */
#define F_LT_A_SHORT                932     /* s_vec_lt */
#define F_LT_A_INTEGER              933     /* i_vec_lt */
#define F_LT_A_FLOAT                934     /* f_vec_lt */
#define F_LT_A_DOUBLE               935     /* d_vec_lt */

#define F_GT_A_WORD                 936     /* w_vec_gt */
#define F_GT_A_UNSIGNED             937     /* u_vec_gt */
#define F_GT_A_SHORT                938     /* s_vec_gt */
#define F_GT_A_INTEGER              939     /* i_vec_gt */
#define F_GT_A_FLOAT                940     /* f_vec_gt */
#define F_GT_A_DOUBLE               941     /* d_vec_gt */

#define F_MOD_A_SHORT               946     /* s_vec_mod */
#define F_MOD_A_INTEGER             947     /* i_vec_mod */
#define F_MOD_A_UNSIGNED            948     /* u_vec_mod */
#define F_MOD_A_WORD                949     /* w_vec_mod */
      
#define F_RS_A_SHORT                952     /* s_vec_rsh */
#define F_RS_A_INTEGER              953     /* i_vec_rsh */
#define F_RS_A_UNSIGNED             954     /* u_vec_rsh */
#define F_RS_A_WORD                 955     /* w_vec_rsh */    

#define F_LS_A_SHORT                956     /* s_vec_lsh */
#define F_LS_A_INTEGER              957     /* i_vec_lsh */
#define F_LS_A_UNSIGNED             958     /* u_vec_lsh */
#define F_LS_A_WORD                 959     /* w_vec_lsh */

#define F_EQU_A_SHORT               968     /* s_vec_equ */
#define F_EQU_A_INTEGER             969     /* i_vec_equ */
#define F_EQU_A_UNSIGNED            970     /* u_vec_equ */
#define F_EQU_A_WORD                971     /* w_vec_equ */
#define F_EQU_A_FLOAT               972     /* f_vec_equ */
#define F_EQU_A_DOUBLE              973     /* d_vec_equ */

#define F_NEQ_A_SHORT               977     /* s_vec_neq */
#define F_NEQ_A_INTEGER             978     /* i_vec_neq */
#define F_NEQ_A_UNSIGNED            979     /* u_vec_neq */
#define F_NEQ_A_WORD                980     /* w_vec_neq */
#define F_NEQ_A_FLOAT               981     /* f_vec_neq */
#define F_NEQ_A_DOUBLE              982     /* d_vec_neq */

#define F_GE_A_SHORT                986     /* s_vec_ge */
#define F_GE_A_INTEGER              987     /* i_vec_ge */
#define F_GE_A_UNSIGNED             988     /* u_vec_ge */
#define F_GE_A_WORD                 989     /* w_vec_ge */
#define F_GE_A_FLOAT                990     /* f_vec_ge */
#define F_GE_A_DOUBLE               991     /* d_vec_ge */

#define F_LE_A_SHORT                995     /* s_vec_le */
#define F_LE_A_INTEGER              996     /* i_vec_le */
#define F_LE_A_UNSIGNED             997     /* u_vec_le */
#define F_LE_A_WORD                 998     /* w_vec_le */
#define F_LE_A_FLOAT                999     /* f_vec_le */
#define F_LE_A_DOUBLE               1000     /* d_vec_le */

/*  Matrix Functions -- mtxfct.c                                1080-1179
 */
#define F_DOT_MTX_WORD              1080    /* w_mtx_dot_mul */
#define F_DOT_MTX_UNSIGNED          1081    /* u_mtx_dot_mul */
#define F_DOT_MTX_INTEGER           1083    /* i_mtx_dot_mul */
#define F_DOT_MTX_FLOAT             1084    /* f_mtx_dot_mul */
#define F_DOT_MTX_DOUBLE            1085    /* d_mtx_dot_mul */

/* CODEC mu-law and A-law Conversion Functions  --  compand.c   1180-1229
 */
#define F_MUDEC_WORD                1180    /* mudec_w */
#define F_MUDEC_LWORD               1181    /* mudec_l */
#define F_ADEC_WORD                 1182    /* adec_w */
#define F_ADEC_LWORD                1183    /* adec_l */
#define F_MUCODE_FLOAT              1184    /* mucode_f */
#define F_MUCODE_DOUBLE             1185    /* mucode_d */
#define F_ACODE_FLOAT               1186    /* acode_f */
#define F_ACODE_DOUBLE              1187    /* acode_d */

/* Fast Fourier Transform (Internal)   --  fft_internal.c       1230-1329
 */
#define F_FFT_FLOAT                 1230    /* fft_r_f */
#define F_FFT_DOUBLE                1231    /* fft_r_d */
#define F_COMPLX_FFT_FLOAT          1232    /* fft_c_f */
#define F_COMPLX_FFT_DOUBLE         1233    /* fft_c_d */
#define F_IFFT_FLOAT                1234    /* ifft_r_f */
#define F_IFFT_DOUBLE               1235    /* ifft_r_d */
#define F_COMPLX_IFFT_FLOAT         1236    /* ifft_c_f */
#define F_COMPLX_IFFT_DOUBLE        1237    /* ifft_c_d */
#define F_MAG_FFT_FLOAT             1238    /* mfft_r_f */
#define F_MAG_FFT_DOUBLE            1239    /* mfft_r_d */
#define F_PWR_FFT_FLOAT             1240    /* pfft_r_f */
#define F_PWR_FFT_DOUBLE            1241    /* pfft_r_d */
#define F_FVM_FLOAT                 1242    /* fvm_r_f */
#define F_FVM_DOUBLE                1243    /* fvm_r_d */
#define F_FIR_FILTER_FLOAT          1244    /* filter_f */
#define F_FIR_FILTER_DOUBLE         1245    /* filter_d */
#define F_FIR_FOPEN_FLOAT           1246    /* filter_open_f */
#define F_FIR_FOPEN_DOUBLE          1247    /* filter_open_d */
#define F_CPCM_FLOAT                1248    /* CPCM_f */
#define F_CPCM_DOUBLE               1249    /* CPCM_d */
#define F_PPCM_FLOAT                1250    /* PPCM_f */
#define F_PPCM_DOUBLE               1251    /* PPCM_d */
#define F_CORREL_S_FLOAT            1252    /* correlation_f */
#define F_CORREL_S_DOUBLE           1253    /* correlation_d */
#define F_DFT_FLOAT                 1254    /* dft_r_f */
#define F_DFT_DOUBLE                1255    /* dft_r_d */
#define F_CORREL_A_FLOAT            1256    /* correlated_f */
#define F_CORREL_A_DOUBLE           1257    /* correlated_d */
#define F_OCORREL_A_FLOAT           1258    /* correlated_open_f */
#define F_OCORREL_A_DOUBLE          1259    /* correlated_open_d */
#define F_BARTLETT_WND_F            1260    /* bartlett_wnd_f */
#define F_BARTLETT_WND_D            1261    /* bartlett_wnd_d */
#define F_HANN_WND_F                1262    /* hann_wnd_f */
#define F_HANN_WND_D                1263    /* hann_wnd_d */
#define F_HAMMING_WND_F             1264    /* hamming_wnd_f */
#define F_HAMMING_WND_D             1265    /* hamming_wnd_d */
#define F_BLACKMAN_WND_F            1266    /* blackman_wnd_f */
#define F_BLACKMAN_WND_D            1267    /* blackman_wnd_d */
#define F_BLACKMAN_3TERM_WND_F      1268    /* blackman_3term_wnd_f */
#define F_BLACKMAN_3TERM_WND_D      1269    /* blackman_3term_wnd_d */
#define F_BLACKMAN_HARRIS_WND_F     1270    /* blackman_harris_wnd_f */
#define F_BLACKMAN_HARRIS_WND_D     1271    /* blackman_harris_wnd_d */
#define F_ROSENFELD_WND_F           1272    /* rosenfeld_wnd_f */
#define F_ROSENFELD_WND_D           1273    /* rosenfeld_wnd_d */
#define F_OFDM_EVM_F                1274    /* ofdm_evm_f */
#define F_DEMOD_80211B_FLOAT        1275    /* demod_80211b_f */
#define F_DEMOD_80211B_DOUBLE       1276    /* demod_80211b_d */
#define F_MEAS_FREQ_F               1277    /* meas_freq_f */
#define F_MEAS_FREQ_D               1278    /* meas_freq_d */
#define F_OPEN_C_LIBRARY            1279    /* open_c_library */
#define F_CALL_C_LIBRARY            1280    /* call_c_library */
#define F_CLOSE_C_LIBRARY           1281    /* close_c_library */
#define F_SUMSQ_LWORD               1282    /* sumsq_u32 */
#define F_SUMSQ_INTEGER             1283    /* sumsq_s32 */
#define F_SUMSQ_FLOAT               1284    /* sumsq_f32 */
#define F_SUMSQ_DOUBLE              1285    /* sumsq_f64 */
#define F_OFDM_EVM_2_F              1286    /* ofdm_evm_2_f */
#define F_SIGMA_FLOAT               1287    /* sigma_f32 */
#define F_SIGMA_DOUBLE              1288    /* sigma_f64 */
#define F_SIGMA_INTEGER             1289    /* sigma_s32 */
#define F_CHAN_IMBAL_F              1290    /* chan_imbal_f */
#define F_CHAN_IMBAL_D              1291    /* chan_imbal_d */
#define F_GTOML_WAVE_F              1292    /* p_gtoml_wave_f */
#define F_GTOML_WAVE_D              1293    /* p_gtoml_wave_d */
#define F_GTOML_RAND_JIT_F          1294    /* p_gtoml_rand_jit_f */
#define F_GTOML_RAND_JIT_D          1295    /* p_gtoml_rand_jit_d */
#define F_GTOML_EYE_DDJ_F           1296    /* p_gtoml_eye_ddj_f */
#define F_GTOML_EYE_DDJ_D           1297    /* p_gtoml_eye_ddj_d */
#define F_GTOML_TJ_BER_F            1298    /* p_gtoml_tj_ber_f */
#define F_GTOML_TJ_BER_D            1299    /* p_gtoml_tj_ber_d */
#define F_GTOML_JIT_SPECTRM_F       1300    /* p_gtoml_jit_spectrm_f */
#define F_GTOML_JIT_SPECTRM_D       1301    /* p_gtoml_jit_spectrm_d */
#define F_GTOML_SUBRATE_JIT_F       1302    /* p_gtoml_subrate_jit_f */
#define F_GTOML_SUBRATE_JIT_D       1303    /* p_gtoml_subrate_jit_d */
#define F_CALL_C_LIBRARY_QSAFE      1304    /* call_c_library_qsafe */
#define F_GET_C_LIBRARY_FUNCTION    1305    /* get_c_library_function */
#define F_CALL_C_LIBRARY_HANDLE     1306    /* call_c_library_handle */
#define F_UP_SAMPLE_F               1307    /* up_sample_f */
#define F_UP_SAMPLE_D               1308    /* up_sample_d */
#define F_UTP_AVERAGE_F             1309    /* utp_average_f */
#define F_UTP_AVERAGE_D             1310    /* utp_average_d */
#define F_DECIMATE_F                1311    /* decimate_f */
#define F_DECIMATE_D                1312    /* decimate_d */
#define F_SETTLING_TIME_CALC_F      1313    /* settling_time_calc_f */
#define F_MAG_COMPLEX_FFT_FLOAT     1314    /* mag_power_fft_c_f */
#define F_MAG_COMPLEX_FFT_DOUBLE    1315    /* mag_power_fft_c_d */
#define F_POWER_COMPLEX_FFT_FLOAT   1316    /* mag_power_fft_c_f */
#define F_POWER_COMPLEX_FFT_DOUBLE  1317    /* mag_power_fft_c_d */
      
/*  Vector Processor Functions
 */
#define F_VP_NOP                    1331    /* vp_nop */
#define F_VP_WAIT                   1332    /* vp_wait */
#define F_V_F_ABS                   1333    /* v_f_abs */
#define F_V_F_ADD                   1334    /* v_f_add */
#define F_V_F_ATAN                  1335    /* v_f_atan */
#define F_V_F_ATN2                  1336    /* v_f_atan2 */
#define F_V_F_BND                   1337    /* v_f_bnd */
#define F_V_F_CLIP                  1338    /* v_f_clip */
#define F_V_F_CMUL                  1339    /* v_f_cmul */
#define F_V_F_CONV                  1340    /* v_f_conv */
#define F_V_F_COS                   1341    /* v_f_cos */
#define F_V_F_DIV                   1342    /* v_f_div */
#define F_V_F_DOT                   1343    /* v_f_dot */
#define F_V_F_EXPE                  1344    /* v_f_expe */
#define F_V_F_IBND                  1345    /* v_f_ibnd */
#define F_V_F_LOGD                  1346    /* v_f_logd */
#define F_V_F_LOGE                  1347    /* v_f_loge */
#define F_V_F_MAX                   1348    /* v_f_max */
#define F_V_F_MAXI                  1349    /* v_f_maxi */
#define F_V_F_MAXV                  1350    /* v_f_maxv */
#define F_V_F_MGSQ                  1351    /* v_f_mgsq */
#define F_V_F_MIN                   1352    /* v_f_min */
#define F_V_F_MINI                  1353    /* v_f_mini */
#define F_V_F_MINV                  1354    /* v_f_minv */
#define F_V_F_MNMI                  1355    /* v_f_mnmi */
#define F_V_F_MNMV                  1356    /* v_f_mnmv */
#define F_V_F_MOV                   1357    /* v_f_mov */
#define F_V_F_MUL                   1358    /* v_f_mul */
#define F_V_F_MXMI                  1359    /* v_f_mxmi */
#define F_V_F_MXMV                  1360    /* v_f_mxmv */
#define F_V_F_NEG                   1361    /* v_f_neg */
#define F_V_F_POLY                  1362    /* v_f_poly */
#define F_V_F_RAMP                  1363    /* v_f_ramp */
#define F_V_F_SADD                  1364    /* v_f_sadd */
#define F_V_F_SDIV                  1365    /* v_f_sdiv */
#define F_V_F_SET                   1366    /* v_f_set */
#define F_V_F_SFFT                  1367    /* v_f_sfft */
#define F_V_F_SIFT                  1368    /* v_f_sift */
#define F_V_F_SIN                   1369    /* v_f_sin */
#define F_V_F_SMAX                  1370    /* v_f_smax */
#define F_V_F_SMIN                  1371    /* v_f_smin */
#define F_V_F_SMUL                  1372    /* v_f_smul */
#define F_V_F_SQR                   1373    /* v_f_sqr */
#define F_V_F_SQRT                  1374    /* v_f_sqrt */
#define F_V_F_SUB                   1375    /* v_f_sub */
#define F_V_F_SUM                   1376    /* v_f_sum */
#define F_V_F_SWAP                  1377    /* v_f_swap */
#define F_V_F_TAN                   1378    /* v_f_tan */
#define F_V_F_XPWY                  1379    /* v_f_xpwy */
#define F_V_D_ADD                   1380    /* v_d_add */
#define F_V_D_CONV                  1381    /* v_d_conv */
#define F_V_D_DOT                   1382    /* v_d_dot */
#define F_V_D_MGSQ                  1383    /* v_d_mgsq */
#define F_V_D_MUL                   1384    /* v_d_mul */
#define F_V_D_SADD                  1385    /* v_d_sadd */
#define F_V_D_SET                   1386    /* v_d_set */
#define F_V_D_SMUL                  1387    /* v_d_smul */
#define F_V_D_SQR                   1389    /* v_d_sqr */
#define F_V_D_SUB                   1390    /* v_d_sub */
#define F_V_D_SUM                   1391    /* v_d_sum */
#define F_V_L_AND                   1392    /* v_l_and */
#define F_V_L_OR                    1394    /* v_l_or */
#define F_V_L_XOR                   1395    /* v_l_xor */
#define F_V_S_I2SP                  1396    /* v_s2sp */
#define F_V_I_I2SP                  1397    /* v_i2sp */
#define F_V_D_PICK                  1398    /* v_d_pick */
#define F_V_F_PICK                  1399    /* v_f_pick */
#define F_V_S_SFR2SP                1400    /* v_sfr2sp */                 
#define F_V_F_SP2I                  1401    /* v_sp2i */
#define F_V_F_SPDP                  1402    /* v_spdp */
#define F_V_D_DPSP                  1403    /* v_dpsp */
#define F_V_F_SP2S                  1404    /* v_sp2s */
#define F_V_D_SQRT                  1405    /* v_d_sqrt */
#define F_V_D_SWAP                  1406    /* v_d_swap */
#define F_V_I_SWAP                  1407    /* v_i_swap */
#define F_V_L_SWAP                  1408    /* v_l_swap */
#define F_V_D_ABS                   1409    /* v_d_abs */
#define F_V_I_ABS                   1410    /* v_i_abs */
#define F_V_I_NEG                   1411    /* v_i_neg */
#define F_V_D_NEG                   1412    /* v_d_neg */
#define F_V_I_MOV                   1413    /* v_i_mov */
#define F_V_L_MOV                   1414    /* v_l_mov */
#define F_V_D_MOV                   1415    /* v_d_mov */
#define F_V_D_EXPE                  1416    /* v_d_expe */
#define F_V_D_LOGD                  1417    /* v_d_logd */
#define F_V_D_LOGE                  1418    /* v_d_loge */
#define F_V_D_RECP                  1419    /* v_d_recp */
#define F_V_I_RECP                  1420    /* v_i_recp */
#define F_V_L_RECP                  1421    /* v_l_recp */
#define F_V_I_REVR                  1422    /* v_i_revr */
#define F_V_L_REVR                  1423    /* v_l_revr */
#define F_V_D_REVR                  1424    /* v_d_revr */
#define F_V_F_SP2SFR                1425    /* v_sp2sfr */
#define F_V_F_CORR                  1426    /* v_f_corr */
#define F_V_D_CORR                  1427    /* v_d_corr */
#define F_V_D_SIFT                  1428    /* v_d_sift */
#define F_V_D_ATN2                  1429    /* v_d_atan2 */
#define F_V_D_ATAN                  1430    /* v_d_atan */
#define F_V_D_TAN                   1431    /* v_d_tan */
#define F_V_D_COS                   1432    /* v_d_cos */
#define F_V_D_ASIN                  1433    /* v_d_asin */
#define F_V_D_SIN                   1434    /* v_d_sin */
#define F_V_D_SFFT                  1435    /* v_d_sfft */
#define F_V_D_MXML                  1436    /* v_d_mxml */
#define F_V_L_INDX                  1437    /* v_l_indx */
#define F_V_I_INDX                  1438    /* v_i_indx */
#define F_V_D_INDX                  1439    /* v_d_indx */
#define F_V_L_COMP                  1440    /* v_l_comp */
#define F_V_I_COMP                  1441    /* v_i_comp */
#define F_V_D_COMP                  1442    /* v_d_comp */
#define F_V_L_GATH                  1443    /* v_l_gath */
#define F_V_I_GATH                  1444    /* v_i_gath */
#define F_V_D_GATH                  1445    /* v_d_gath */
#define F_V_L_SCATT                 1446    /* v_l_scatt */
#define F_V_I_SCATT                 1447    /* v_i_scatt */
#define F_V_D_SCATT                 1448    /* v_d_scatt */
#define F_V_L_SCADD                 1449    /* v_l_scadd */
#define F_V_I_SCADD                 1450    /* v_i_scadd */
#define F_V_D_SCADD                 1451    /* v_d_scadd */
#define F_V_I_IBND                  1452    /* v_i_ibnd */
#define F_V_D_IBND                  1453    /* v_d_ibnd */
#define F_V_I_BND                   1454    /* v_i_bnd */
#define F_V_D_BND                   1455    /* v_d_bnd */
#define F_V_I_HIST                  1456    /* v_i_hist */
#define F_V_L_HIST                  1457    /* v_l_hist */
#define F_V_I_TBLK                  1458    /* v_i_tblk */
#define F_V_L_TBLK                  1459    /* v_l_tblk */
#define F_V_I_RAMP                  1460    /* v_i_ramp */
#define F_V_L_RAMP                  1461    /* v_l_ramp */
#define F_V_I_LINE                  1462    /* v_i_line */
#define F_V_L_LINE                  1463    /* v_l_line */
#define F_V_I_NMXMI                 1464    /* v_i_nmxmi */
#define F_V_L_NMXMI                 1465    /* v_l_nmxmi */
#define F_V_F_NMXMI                 1466    /* v_f_nmxmi */
#define F_V_I_NMNMI                 1467    /* v_i_nmnmi */
#define F_V_L_NMNMI                 1468    /* v_l_nmnmi */
#define F_V_F_NMNMI                 1469    /* v_f_nmnmi */
#define F_V_I_NMINI                 1470    /* v_i_nmini */
#define F_V_L_NMINI                 1471    /* v_l_nmini */
#define F_V_F_NMINI                 1472    /* v_f_nmini */
#define F_V_I_DOT                   1473    /* v_i_dot */
#define F_V_L_DOT                   1474    /* v_l_dot */
#define F_V_I_SET                   1475    /* v_i_set */
#define F_V_L_SET                   1476    /* v_l_set */
#define F_V_I_SADD                  1477    /* v_i_sadd */
#define F_V_L_SADD                  1478    /* v_l_sadd */
#define F_V_I_SDIV                  1479    /* v_i_sdiv */
#define F_V_L_SDIV                  1480    /* v_l_sdiv */
#define F_V_I_SMUL                  1481    /* v_i_smul */
#define F_V_L_SMUL                  1482    /* v_l_smul */
#define F_V_L_CMPEQ                 1483    /* v_l_cmpeq */
#define F_V_I_CMPEQ                 1484    /* v_i_cmpeq */
#define F_V_L_CMPGE                 1485    /* v_l_cmpge */
#define F_V_I_CMPGE                 1486    /* v_i_cmpge */
#define F_V_L_CMPGT                 1487    /* v_l_cmpgt */
#define F_V_I_CMPGT                 1488    /* v_i_cmpgt */
#define F_V_L_PICK                  1489    /* v_l_pick */
#define F_V_I_PICK                  1490    /* v_i_pick */
#define F_V_I_MERG                  1491    /* v_i_merg */
#define F_V_L_SMAX                  1492    /* v_l_smax */
#define F_V_I_SMAX                  1493    /* v_i_smax */
#define F_V_L_SMIN                  1494    /* v_l_smin */
#define F_V_I_SMIN                  1495    /* v_i_smin */
#define F_V_L_MAXV                  1496    /* v_l_maxv */
#define F_V_I_MAXV                  1497    /* v_i_maxv */
#define F_V_L_MINV                  1498    /* v_l_minv */
#define F_V_I_MINV                  1499    /* v_i_minv */
#define F_V_L_MXMV                  1500    /* v_l_mxmv */
#define F_V_I_MXMV                  1501    /* v_i_mxmv */
#define F_V_L_MNMV                  1502    /* v_l_mnmv */
#define F_V_I_MNMV                  1503    /* v_i_mnmv */
#define F_V_I_CLIP                  1504    /* v_i_clip */
#define F_V_L_NRSHIFT               1505    /* v_l_nrshift */
#define F_V_I_NRSHIFT               1506    /* v_i_nrshift */
#define F_V_F_NMAXI                 1507    /* v_f_nmaxi */
#define F_V_L_NMAXI                 1508    /* v_l_nmaxi */
#define F_V_I_NMAXI                 1509    /* v_i_nmaxi */
#define F_V_F_ROUND                 1510    /* v_round */
#define F_V_F_TRUNC                 1511    /* v_trunc */
#define F_V_F_MXML                  1512    /* v_f_mxml */
#define F_V_F_TBLK                  1513    /* v_f_tblk */
#define F_V_F_CDIV                  1514    /* v_f_cdiv */
#define F_V_I_ADD                   1515    /* v_i_add */
#define F_V_I_MUL                   1516    /* v_i_mul */
#define F_V_INEG                    1517    /* v_ineg */
#define F_V_I_SUB                   1518    /* v_i_sub */
#define F_V_F_LINE                  1519    /* v_f_line */
// define F_V_F_IFFT3                 1520    /* v_f_ifft3 */
#define F_V_F_INDX                  1521    /* v_f_indx */
#define F_V_F_MERG                  1522    /* v_f_merg */
#define F_V_F_GATH                  1523    /* v_f_gath */
#define F_V_F_RAND                  1524    /* v_f_rand */
#define F_V_F_ASIN                  1525    /* v_f_asin */
#define F_V_F_REVR                  1526    /* v_f_revr */
#define F_V_F_SCATT                 1527    /* v_f_scatt */
#define F_V_F_APICK                 1528    /* v_f_apick */
#define F_V_F_COMP                  1529    /* v_f_comp */
#define F_V_F_ENVE                  1530    /* v_f_enve */
#define F_V_F_SIMPS                 1531    /* v_f_simps */
#define F_V_F_HIST                  1532    /* v_f_hist */
#define F_V_F_CMPEQ                 1533    /* v_f_cmpeq */
#define F_V_F_CMPGE                 1534    /* v_f_cmpge */
#define F_V_F_CMPGT                 1535    /* v_f_cmpgt */
#define F_V_F_COSGEN                1536    /* v_f_cosgen */
#define F_V_I_LSHIFT                1537    /* v_i_lshift */
#define F_V_F_RECP                  1538    /* v_f_recp */
#define F_V_F_RECT                  1539    /* v_f_rect */
#define F_V_I_RSHIFT                1540    /* v_i_rshift */
#define F_V_F_TRAP                  1541    /* v_f_trap */
#define F_V_F_PUWRAP                1542    /* v_f_puwrap */
#define F_V_F_SCADD                 1543    /* v_f_scadd */
#define F_V_I_RSHIFTA               1544    /* v_i_rshifta */
#define F_V_F_PUWRAPRAD             1545    /* v_f_puwraprad */
#define F_V_D_CMUL                  1546    /* v_d_cmul */
#define F_V_D_CDIV                  1547    /* v_d_cdiv */
#define F_V_D_RECT                  1548    /* v_d_rect */
#define F_V_D_CMPEQ                 1549    /* v_d_cmpeq */
#define F_V_D_CMPGE                 1550    /* v_d_cmpge */
#define F_V_D_CMPGT                 1551    /* v_d_cmpgt */
#define F_V_D_DIV                   1552    /* v_d_div */
#define F_V_D_XPWY                  1553    /* v_d_xpwy */
#define F_V_D_MAX                   1554    /* v_d_max */
#define F_V_D_MIN                   1555    /* v_d_min */
#define F_V_D_ROUND                 1556    /* v_d_round */
#define F_V_D_TRUNC                 1557    /* v_d_trunc */
#define F_V_D_MERG                  1558    /* v_d_merg */
#define F_V_L_ADD                   1559    /* v_l_add */
#define F_V_L_SUB                   1560    /* v_l_sub */
#define F_V_I_DIV                   1561    /* v_i_div */
#define F_V_L_DIV                   1562    /* v_l_div */
#define F_V_L_MUL                   1563    /* v_l_mul */
#define F_V_I_MIN                   1564    /* v_i_min */
#define F_V_L_MIN                   1565    /* v_l_min */
#define F_V_I_MAX                   1566    /* v_i_max */
#define F_V_L_MAX                   1567    /* v_l_max */
#define F_V_D_SDIV                  1568    /* v_d_sdiv */
#define F_V_D_SMAX                  1569    /* v_d_smax */
#define F_V_D_SMIN                  1570    /* v_d_smin */
#define F_V_D_MAXV                  1571    /* v_d_maxv */
#define F_V_D_MINV                  1572    /* v_d_minv */
#define F_V_D_NMAXI                 1573    /* v_d_nmaxi */
#define F_V_D_NMINI                 1574    /* v_d_nmini */
#define F_V_D_NMNMI                 1575    /* v_d_nmnmi */
#define F_V_D_NMXMI                 1576    /* v_d_nmxmi */
#define F_V_D_MXMV                  1577    /* v_d_mxmv */
#define F_V_D_MNMV                  1578    /* v_d_mnmv */
#define F_V_D_RAND                  1579    /* v_d_rand */
#define F_V_D_CLIP                  1580    /* v_d_clip */
#define F_V_D_LINE                  1581    /* v_d_line */
#define F_V_F_NPOLY                 1582    /* v_f_npoly */
#define F_V_D_NPOLY                 1583    /* v_d_npoly */
#define F_V_D_RAMP                  1584    /* v_d_ramp */
#define F_V_D_TRAP                  1585    /* v_d_trap */
#define F_V_D_PUWRAP                1586    /* v_d_puwrap */
#define F_V_D_PUWRAPRAD             1587    /* v_d_puwraprad */
#define F_V_D_COSGEN                1588    /* v_d_cosgen */
#define F_V_D_TBLK                  1589    /* v_d_tblk */
#define F_V_D_SIMPS                 1590    /* v_d_simps */
#define F_V_D_HIST                  1591    /* v_d_hist */
#define F_V_I_SUM                   1592    /* v_i_sum */
#define F_V_L_SUM                   1593    /* v_l_sum */
#define F_V_F_SUMSQ                 1594    /* v_f_sumsq */
#define F_V_D_SUMSQ                 1595    /* v_d_sumsq */
#define F_V_I_SUMSQ                 1596    /* v_i_sumsq */
#define F_V_L_SUMSQ                 1597    /* v_l_sumsq */
#define F_V_F_SIGMA                 1598    /* v_f_sigma */
#define F_V_D_SIGMA                 1599    /* v_d_sigma */
#define F_V_I_SIGMA                 1600    /* v_i_sigma */
#define F_PHASE_NOISE               1601    /* phase_noise */

/*  Vector Processor Utility Functions
 */
#define F_USE_VP                    1630    /* use_vp */
#define F_VP_PRESENT                1631    /* vp_present */ 
#define F_VP_TYPE                   1632    /* vp_type */ 
#define F_VP_READ_ACC               1633    /* vp_read_acc_size */
#define F_VP_SET_ACC                1634    /* vp_set_acc_size */


/*  Test Modules (TM) Readback Functions -- tm_read_internal.c            1660-1669
 */
#define F_READ_N_DIM_ARRAY          1660    /* read_N_dim_array */


/*  Conformant Array Functions -- confarrfct.c                  1701-1750
 */                                                      

#define F_GET_DIM_SIZE              1701    /* inline_bif */

#define F_CONF_OFFSET               1720    /* inline_bif */ 
#define F_N_ELEM                    1721    /* inline_bif */ 
#define F_CONF_SIZE                 1722    /* inline_bif */ 
#define F_CSTRUCT_OFFSET            1723    /* bad_bif */ 
#define F_CFIELD_OFFSET             1724    /* bad_bif */ 

/*  Object Functions -- sbif.cxx                    1751-1800
 */                                                      
#define F_FIND_OBJECT               1753    /* find_object */ 
#define F_VALID_OBJECT              1754    /* valid_object */ 

/* Runtime resource table functions -- rrtfct.c     1801 - 1825
 */
#define F_CRATE_NUM                 1801    /* crate_num */
#define F_SLOT_NUM                  1802    /* slot_num */
#define F_CARD_BASE_ADDR            1803    /* card_base_addr */
#define F_ALL_TM_LIST               1804    /* all_tm_list */
#define F_TM_LIST                   1805    /* tm_list */

/* TWPDL log object bifs             -- sbif.cxx    1850 - 1860
 */
#define F_LOG_FIND_COLUMN           1850    /* log_find_column */
#define F_LOG_FIND_ROW              1851    /* log_find_row */

#define F_LOG_READ_REAL             1852    /* log_read_real */
#define F_LOG_READ_INTEGER          1853    /* log_read_integer */
#define F_LOG_READ_TEXT             1854    /* log_read_text */   

#define F_LOG_WRITE_REAL            1855    /* log_write_real */   
#define F_LOG_WRITE_INTEGER         1856    /* log_write_integer */
#define F_LOG_WRITE_TEXT            1857    /* log_write_text */   

  
/*  Inventory interface functions -- invfct.c   some in miscfct.c           2051-2100
 */
#define F_ALL_CHANS                    2051  /* inventory_all_chans */
#define F_IU_PRESENT                   2052  /* iu_present */
#define F_RESTRICTED_GET_BOARDS        2053  /* restricted_get_boards */
#define F_OBSOLETE_SELECT_BOARDS       2054  /* obsolete_select_boards */
#define F_RESTRICTED_BOARD_CHANS       2055  /* restricted_board_chans */
#define F_RESTRICTED_BOARD_BASE_ADDR   2056  /* restricted_board_base_addr */
#define F_RESTRICTED_BOARD_NAME        2057  /* restricted_board_name */
#define F_RESTRICTED_BOARD_FILTER      2058  /* restricted_board_filter */
#define F_RESTRICTED_BOARD_CRATE       2059  /* restricted_board_crate */
#define F_RESTRICTED_BOARD_SLOT        2060  /* restricted_board_slot */
#define F_RESTRICTED_BOARD_PART        2061  /* restricted_board_part */
#define F_RESTRICTED_BOARD_REV         2062  /* restricted_board_rev */
#define F_RESTRICTED_BOARD_SERIAL      2063  /* restricted_board_serial */
#define F_RESTRICTED_BOARD_VAR         2064  /* restricted_board_var */
#define F_RESTRICTED_BOARD_MFG         2065  /* restricted_board_mfg */
#define F_RESTRICTED_BOARD_EEPROM      2066  /* restricted_board_eeprom */
#define F_GET_SOCKET_ADAPTER           2067  /* get_socket_adapter */
#define F_CHECK_SOCKET_ADAPTER_PWR     2068  /* check_socket_adapter_pwr */
#define F_CHECK_TESTHEAD_PWR           2069  /* check_testhead_pwr */
#define F_IU_PRESENT_FAULT             2070  /* iu_present_fault */
#define F_SET_UTH_ADDR_ARRAY_SET       2071  /* set_uth_adr_array_set */        
#define F_SET_UTH_ADDR_ARRAY_WORD      2072  /* set_uth_adr_array_word */        
#define F_SET_UTH_ADDR_WORD_SET        2073  /* set_uth_adr_word_set */        
#define F_SET_UTH_ADDR_WORD_WORD       2074  /* set_uth_adr_word_word */
#define F_READ_UTH_ADDR_WORD           2075  /* read_uth_addr_word */
#define F_RESTRICTED_SELECT_BOARDS     2076  /* restricted_select_boards */
#define F_RESET_UTH_BUS                2077  /* reset_uth_bus */
#define F_CONNECT_DVM_HEAD             2078  /* connect_dvm_head */
#define F_DISCONNECT_DVM_HEAD          2079  /* disconnect_dvm_head */
#define F_CONNECT_DVM_CRATE            2080  /* connect_dvm_crate */
#define F_CHK_HD_STS                   2081  /* chk_hd_sts */
#define F_CHK_SA_STS                   2082  /* chk_sa_sts */
#define F_CONNECT_DVM_2WIRE            2083  /* connect_dvm_2wire */
#define F_DISCONNECT_DVM_CRATE         2084  /* disconnect_dvm_crate */
#define F_CONNECT_DVM_MODULE           2085  /* connect_dvm_module */
#define F_CONNECT_DVM_MODULE_2WIRE     2086  /* connect_dvm_module_2wire */
#define F_CONNECT_DVM_SOCKET           2087  /* connect_dvm_socket */
#define F_CONNECT_DVM_SOCKET_2WIRE     2088  /* connect_dvm_socket_2wire */
#define F_CONNECT_DZ_HRET              2089  /* connect_dz_hret */
#define F_DISCONNECT_DZ_HEAD_RET       2090  /* disconnect_dz_head_ret */
#define F_DISCONNECT_DVM_MODULE        2091  /* disconnect_dvm_module */
#define F_DISCONNECT_DVM_SOCKET        2092  /* disconnect_dvm_socket */
#define F_SCM_INVENTORY                2093  /* get_scm_chans */

/* Functions for sms 2101-2110 */
#define F_SEND_TM_FILE                 2101  /* load_generic_tm_file */
#define F_QUERY_SMS_WAIT               2102  /* query_sms_wait       */
#define F_READ_SMS_ARRAY               2103  /* read_sms_array       */
#define F_WAIT_SMS_AP_DONE             2104  /* wait_sms_ap_done */

/* Functions for Tester Archive  2111-2120 */
#define F_ARCHIVE_DLOG_FILE            2111  /* archive_dlog_file */
#define F_ARCHIVE_ENABLED              2112  /* archive_enabled */
#define F_ARCHIVE_LOG_EVENT            2113  /* archive_log_event */

/* Fractional/Floating point conversion functions  2121-2130 */
#define F_W_FRAC_TO_FLOAT              2121  /* w_frac_to_float */
#define F_FLOAT_TO_W_FRAC              2122  /* float_to_w_frac */
#define F_LW_FRAC_TO_FLOAT             2123  /* lw_frac_to_float */
#define F_FLOAT_TO_LW_FRAC             2124  /* float_to_lw_frac */
#define F_INT_FRAC_TO_FLOAT            2125  /* int_frac_to_float */
#define F_FLOAT_TO_INT_FRAC            2126  /* float_to_int_frac */
#define F_W_FRAC_TO_DOUBLE             2127  /* w_frac_to_double */
#define F_DOUBLE_TO_W_FRAC             2128  /* double_to_w_frac */ 
#define F_LW_FRAC_TO_DOUBLE            2129  /* lw_frac_to_double */
#define F_DOUBLE_TO_LW_FRAC            2130  /* double_to_lw_frac */ 
#define F_INT_FRAC_TO_DOUBLE           2131  /* int_frac_to_double */
#define F_DOUBLE_TO_INT_FRAC           2132  /* double_to_int_frac */ 
#define F_FLIP_BITS_WD                 2133  /* flip_bits_wd */
#define F_FLIP_BITS_LWD                2134  /* flip_bits_lwd */

/* Calling enVision expression, object, etic  handling function */
   
#define F_EVX_GET_EXPR                 2201  /* evx_get_expr */
#define F_EVX_SET_EXPR                 2202  /* evx_set_expr */
#define F_EVX_EVAL_OBJECT              2204  /* evx_eval_object */
#define F_EVX_EVAL_ETIC                2205  /* evx_eval_etic */
#define F_EVX_BREAKPOINT               2206  /* evx_exec_breakpoint */
#define F_EVX_GET_EXPR_SLICE           2207  /* evx_get_expr */
#define F_EVX_GET_SWBINS               2208  /* evx_get_swbins */

#define F_EVX_OUTPUT_SUMMARY           2209  /* evx_output_summary */
#define F_EVX_SUMMARY_EVENT            2210  /* evx_summary_event */
#define F_EVX_END_OF_LOT_EVENT         2211  /* evx_end_of_lot_event */
#define F_EVX_END_OF_WAFER_EVENT       2212  /* evx_end_of_wafer_event */

#define F_EVX_READ_DPRO                2250  /* read_dpro_variables */
#define F_EVX_SET_DPRO                 2251  /* set_dpro_variables */
/* Removed command                     2252 */

/* Other DSP Receive(dpro) functions */
#define F_EVX_EXEC_DPRO_CALC           2253  /* execute_dpro_calc */
#define F_EVX_INIT_DPRO                2254  /* init_dpro */
#define F_EVX_LOAD_DPRO_MOD            2255  /* load_dpro_module */
#define F_EVX_PREPARE_DPRO             2256  /* prepare_dpro */
#define F_EVX_SELECT_DPRO              2257  /* select_dpro_capture */
#define F_EVX_WAIT_DPRO                2258  /* wait_for_dpro */

/*  "pin" functions -- pinfct.c   2301-2400 */

#define F_PIN_RESOURCE                 2301  /* pin_resource */
#define F_PIN_CONNECTION               2302  /* pin_connection */

#define F_AP_PTC                       2303  /* ap_ptc */
#define F_APCBITS_PTC                  2304  /* apcbits_ptc */
#define F_AWS_PTC                      2305  /* aws_ptc */
#define F_CBITS_PTC                    2306  /* cbits_ptc */
#define F_DP_PTC                       2307  /* dp_ptc */
#define F_DPS_PTC                      2308  /* dps_ptc */
#define F_FXCBITS_PTC                  2309  /* fxcbits_ptc */
#define F_PPS_PTC                      2310  /* pps_ptc */
#define F_SMS_PTC                      2315  /* sms_ptc */
#define F_USER_INSTRUMENT_PTC          2318  /* user_instrument_ptc */
#define F_GET_PINNAME                  2319  /* get_pin_name */

#define F_AP_PTC_LIST                  2322  /* ap_ptc_list */
#define F_APCBITS_PTC_LIST             2323  /* apcbits_ptc_list */
#define F_AWS_PTC_LIST                 2324  /* aws_ptc_list */
#define F_CBITS_PTC_LIST               2325  /* cbits_ptc_list */
#define F_DP_PTC_LIST                  2326  /* dp_ptc_list */
#define F_DPS_PTC_LIST                 2327  /* dps_ptc_list */
#define F_FXCBITS_PTC_LIST             2328  /* fxcbits_ptc_list */
#define F_PPS_PTC_LIST                 2329  /* pps_ptc_list */
#define F_SMS_PTC_LIST                 2334  /* sms_ptc_list */
#define F_USER_INSTRUMENT_PTC_LIST     2337  /* user_instrument_ptc_list */

#define F_USER_INSTRUMENT_ID           2341  /* user_instrument_id */
#define F_PIN_TEST_VALUE               2342  /* pin_test_value */
#define F_PIN_ACTIVATE_CONN            2343  /* pin_activate_conn */
#define F_PIN_ACTIVATE_SITE            2344  /* pin_activate_site */

#define F_CONVERT_MULTISITE            2345  /* convert_multisite */

#define F_GET_ACTIVE_SITES             2346  /* get_active_sites */
#define F_GET_EXPR_SITE                2347  /* get_expr_site */

#define F_VREF_PTC                     2348  /* vref_ptc */
#define F_VREF_PTC_LIST                2349  /* vref_ptc_list */
#define F_SERVO_PTC                    2350  /* servo_ptc */
#define F_SERVO_PTC_LIST               2351  /* servo_ptc_list */
#define F_SAMPVM_PTC                   2352  /* sampvm_ptc */
#define F_SAMPVM_PTC_LIST              2353  /* sampvm_ptc_list */
#define F_QDCL_PTC                     2354  /* qdcl_ptc */
#define F_QDCL_PTC_LIST                2355  /* qdcl_ptc_list */
#define F_HSDVR_PTC                    2356  /* hsdvr_ptc */
#define F_HSDVR_PTC_LIST               2357  /* hsdvr_ptc_list */
#define F_DFILTER_PTC                  2358  /* dfilter_ptc */
#define F_DFILTER_PTC_LIST             2359  /* dfilter_ptc_list */
#define F_DCLOAD_PTC                   2360  /* dcload_ptc */
#define F_DCLOAD_PTC_LIST              2361  /* dcload_ptc_list */
#define F_AG_PTC                       2362  /* ag_ptc */
#define F_AG_PTC_LIST                  2363  /* ag_ptc_list */
#define F_RFP_PTC                      2366  /* rfp_ptc */
#define F_RFP_PTC_LIST                 2367  /* rfp_ptc_list */
#define F_CPS_PTC                      2368  /* cps_ptc */
#define F_CPS_PTC_LIST                 2369  /* cps_ptc_list */
#define F_RFMP_PTC                     2370  /* rfmp_ptc */
#define F_RFMP_PTC_LIST                2371  /* rfmp_ptc_list */
#define F_DEBUG_TEXT                   2372  /* debug_text */
#define F_DLOG_TEXT                    2373  /* dlog_text */
#define F_VXGTO_PTC                    2374  /* vxgto_ptc */
#define F_VXGTO_PTC_LIST               2375  /* vxgto_ptc_list */
#define F_EXTMOP_PTC                   2376  /* extmop_ptc */
#define F_EXTMOP_PTC_LIST              2377  /* extmop_ptc_list */
#define F_DIGHR_PTC                    2378  /* dighr_ptc */
#define F_DIGHR_PTC_LIST               2379  /* dighr_ptc_list */
#define F_AWGHR_PTC                    2380  /* awghr_ptc */
#define F_AWGHR_PTC_LIST               2381  /* awghr_ptc_list */
#define F_OVI_PTC                      2382  /* ovi_ptc */
#define F_OVI_PTC_LIST                 2383  /* ovi_ptc_list */
#define F_AWG_PTC                      2384  /* awg_ptc */
#define F_AWG_PTC_LIST                 2385  /* awg_ptc_list */
#define F_DIG_PTC                      2386  /* dig_ptc */
#define F_DIG_PTC_LIST                 2387  /* dig_ptc_list */
#define F_CXRF_PTC                     2388  /* cxrf_ptc */
#define F_CXRF_PTC_LIST                2389  /* cxrf_ptc_list */
#define F_DDP_PTC                      2390  /* ddp_ptc */
#define F_DDP_PTC_LIST                 2391  /* ddp_ptc_list */
#define F_PPVI_PTC                     2392  /* ppvi_ptc */
#define F_PPVI_PTC_LIST                2393  /* ppvi_ptc_list */
#define F_VI16_PTC                     2394  /* vi16_ptc */
#define F_VI16_PTC_LIST                2395  /* vi16_ptc_list */
#define F_OVICBIT_PTC                  2396  /* ovicb_ptc */
#define F_OVICBIT_PTC_LIST             2397  /* ovicb_ptc_list */
#define F_DIGHS_PTC                    2398  /* dighs_ptc */
#define F_DIGHS_PTC_LIST               2399  /* dighs_ptc_list */
#define F_AWGHS_PTC                    2400  /* awghs_ptc */
#define F_AWGHS_PTC_LIST               2401  /* awghs_ptc_list */
#define F_HVVI_PTC                     2402  /* hvvi_ptc */
#define F_HVVI_PTC_LIST                2403  /* hvvi_ptc_list */
#define F_CXHVDP_PTC                   2404  /* cxhvdp_ptc */
#define F_CXHVDP_PTC_LIST              2405  /* cxhvdp_ptc_list */
#define F_TEST_VALUE                   2406  /* test_value */
#define F_GET_TEST_PINS                2407  /* get_test_pins */
#define F_PIN_INSTRUMENT               2408  /* pin_instrument */
#define F_SET_SITES                    2409  /* set_sites */
#define F_DPRO_PTC                     2410  /* dpro_ptc */
#define F_DPRO_PTC_LIST                2411  /* dpro_ptc_list */
#define F_SIA_PTC                      2412  /* sia_ptc */
#define F_SIA_PTC_LIST                 2413  /* sia_ptc_list */
#define F_FCS_PTC                      2416  /* fcs_ptc */
#define F_FCS_PTC_LIST                 2417  /* fcs_ptc_list */
#define F_TEST_VALUE_WITH_MODE         2418  /* test_value_with_mode */
#define F_GTOM_PTC                     2419  /* gtom_ptc */
#define F_GTOM_PTC_LIST                2420  /* gtom_ptc_list */
#define F_HCOVI_PTC                    2421  /* hcovi_ptc */
#define F_HCOVI_PTC_LIST               2422  /* hcovi_ptc_list */
#define F_DIGHSB_PTC                   2423  /* dighsb_ptc */
#define F_DIGHSB_PTC_LIST              2424  /* dighsb_ptc_list */
#define F_HCOVICBIT_PTC                2425  /* hcovicb_ptc */
#define F_HCOVICBIT_PTC_LIST           2426  /* hcovicb_ptc_list */
#define F_AWGHSB_PTC                   2427  /* awghsb_ptc */
#define F_AWGHSB_PTC_LIST              2428  /* awghsb_ptc_list */
#define F_VI16B_PTC                    2429  /* vi16b_ptc */
#define F_VI16B_PTC_LIST               2430  /* vi16b_ptc_list */
#define F_PIN_TO_PINLIST               2431  /* pin_to_pinlist */
#define F_PIN_LIST_TO_PINLIST          2432  /* pinlist_to_pinlist */
#define F_FX1TMU_PTC                   2433  /* fx1tmu_ptc */
#define F_FX1TMU_PTC_LIST              2434  /* fx1tmu_ptc_list */
#define F_QTMU_PTC                     2435  /* qtmu_ptc */
#define F_QTMU_PTC_LIST                2436  /* qtmu_ptc_list */
#define F_GPCB_PTC                     2437  /* gpcb_ptc */
#define F_GPCB_PTC_LIST                2438  /* gpcb_ptc_list */
#define F_GET_B_PASSING_SITES          2439  /* get_boolean_passing_sites */
#define F_ECPS_PTC                     2440  /* ecps_ptc */
#define F_ECPS_PTC_LIST                2441  /* ecps_ptc_list */
#define F_SWGHSB_PTC                   2442  /* swghsb_ptc */
#define F_SWGHSB_PTC_LIST              2443  /* swghsb_ptc_list */
#define F_DCTM_PTC                     2444  /* dctm_ptc */
#define F_DCTM_PTC_LIST                2445  /* dctm_ptc_list */
#define F_QFVI_PTC                     2446  /* qfvi_ptc */
#define F_QFVI_PTC_LIST                2447  /* qfvi_ptc_list */
#define F_VS1K_PTC                     2448  /* vs1k_ptc */
#define F_VS1K_PTC_LIST                2449  /* vs1k_ptc_list */

/*  DigRF Functions
 */
#define F_DIGRF_SEND_SUPPORT           2750  /* dig_rf_send_support */
#define F_DIGRF_DBG_SEND_SUPPORT       2751  /* debug_dig_rf_send_support */
#define F_DIGRF_GEN_HDR_WORD           2752  /* dig_rf_gen_header_word */
		 
/*  RF functions -- rffct.c                                3000-3015
 */
#define F_VOLTS_TO_DBM                 3000  /* volts_to_dbm */
#define F_DBM_TO_VOLTS                 3001  /* dbm_to_volts */
#define F_DB_TO_MAG_RATIO              3002  /* db_to_mag_ratio */
#define F_MAG_RATIO_TO_DB              3003  /* mag_ratio_to_db */
#define F_DB_TO_POWER_RATIO            3004  /* db_to_power_ratio */
#define F_POWER_RATIO_TO_DB            3005  /* power_ratio_to_db */
#define F_COMPLEX_MULTIPLY_FLOAT       3006  /* f_complex_multiply */
#define F_COMPLEX_MULTIPLY_DOUBLE      3007  /* d_complex_multiply */
#define F_COMPLEX_DIVIDE_FLOAT         3008  /* f_complex_divide */
#define F_COMPLEX_DIVIDE_DOUBLE        3009  /* d_complex_divide */
#define F_CARTESIAN_TO_POLAR_FLOAT     3010  /* f_cartesian_to_polar */
#define F_CARTESIAN_TO_POLAR_DOUBLE    3011  /* d_cartesian_to_polar */
#define F_POLAR_TO_CARTESIAN_FLOAT     3012  /* f_polar_to_cartesian */
#define F_POLAR_TO_CARTESIAN_DOUBLE    3013  /* d_polar_to_cartesian */
#define F_MAG_TO_DBC_FLOAT             3014  /* f_mag_to_dbc */
#define F_MAG_TO_DBC_DOUBLE            3015  /* d_mag_to_dbc */

/* TM baselines function(s) - miscfct.c             3020-3025
 */
#define F_GET_TM_BASELINE              3020  /* bif_get_current_tm_baseline */
#define F_DISABLE_TM_BASELINE          3021  /* bif_disable_tm_baseline */


/*  Test method functions -- tmethod_bifs.c         3030-3050
 */
#define F_ALLOC_SSID                   3030  /* alloc_ssid */
#define F_DEALLOC_SSID                 3031  /* dealloc_ssid */
#define F_ALLOC_SYSTEM_SSID            3032  /* alloc_system_ssid */
#define F_DEALLOC_SYSTEM_SSID          3033  /* dealloc_system_ssid */
#define F_SET_SSIDS                    3034  /* set_ssids */
#define F_LOG_PARAM_ERROR              3035  /* log_param_error */
#define F_GET_CCT_PHASE                3036  /* get_cct_phase */

/* Directed Calibration functions -- dir_cal_bifs.c  3070-3085
 */
#define F_DC_GET_USER_CALSPECS         3070  /* dc_get_user_calspecs     */
#define F_DC_GET_CALFILE_CALSPECS      3071  /* dc_get_calfile_calspecs  */
#define F_DC_GET_APPEND_CALSPECS       3072  /* dc_get_append_calspecs   */
#define F_DC_GET_LOADED_CALSPECS       3073  /* dc_get_loaded_calspecs   */
#define F_DC_OPEN_CALFILE              3074  /* dc_open_calfile          */
#define F_DC_ADD_CAL_INVENTORY         3075  /* dc_add_cal_inventory     */
#define F_DC_WRITE_CALFACTOR           3076  /* dc_write_calfactor       */
#define F_DC_GET_CAL_AGE_DAYS          3077  /* dc_get_cal_age_days      */
#define F_DC_IS_CAL_PRESENT            3078  /* dc_is_cal_present        */

/* EXTM -- Open Platform 	3086-3099
 */  
#define F_EXTM_ARRAY                   3086  /* extm_array               */
#define F_EXTM_READ_ARRAY              3087  /* extm_read_array          */
#define F_EXTM_READ_STRING_S           3088  /* extm_read_string_s       */
#define F_EXTM_READ_STRING_M           3089  /* extm_read_string_m       */
#define F_EXTM_READ_ARRAY_M            3090  /* extm_read_array_m        */
#define F_EXTM_LIMIT_STRUCT            3091  /* extm_limit_struct        */
#define F_EXTM_READ_LIMIT_STRUCT       3092  /* extm_read_limit_struct   */
/* sms/dpro calc routines ported as bifs  3100 - 3200
 */

#define F_ADC_ENDPOINT_ANALYSIS_F     3100  /* adc_endpoint_analysis_f */
#define F_ADC_ENDPOINT_ANALYSIS_D     3101  /* adc_endpoint_analysis_d */
#define F_ADC_ENDPOINT_CHARACTER_F    3102  /* adc_endpoint_characterization_f */
#define F_ADC_ENDPOINT_CHARACTER_D    3103  /* adc_endpoint_characterization_d */
#define F_ADC_BEST_FIT_ANALYSIS_F     3104  /* adc_best_fit_analysis_f */ 
#define F_ADC_BEST_FIT_ANALYSIS_D     3105  /* adc_best_fit_analysis_d */
#define F_ADC_BEST_FIT_CHARACTER_F    3106  /* adc_best_fit_characterization_f */
#define F_ADC_BEST_FIT_CHARACTER_D    3107  /* adc_best_fit_characterization_d */
                                                  
#define F_DAC_ENDPOINT_ANALYSIS_F     3108  /* dac_endpoint_analysis_f */
#define F_DAC_ENDPOINT_ANALYSIS_D     3109  /* dac_endpoint_analysis_d */
#define F_DAC_ENDPOINT_CHARACTER_F    3110  /* dac_endpoint_characterization_f */
#define F_DAC_ENDPOINT_CHARACTER_D    3111  /* dac_endpoint_characterization_d */
#define F_DAC_BEST_FIT_ANALYSIS_F     3112  /* dac_best_fit_analysis_f */ 
#define F_DAC_BEST_FIT_ANALYSIS_D     3113  /* dac_best_fit_analysis_d */
#define F_DAC_BEST_FIT_CHARACTER_F    3114  /* dac_best_fit_characterization_f */
#define F_DAC_BEST_FIT_CHARACTER_D    3115  /* dac_best_fit_characterization_d */
                                                  
#define F_TALLY_F                     3116  /* tally_f */
#define F_TALLY_D                     3117  /* tally_d */
#define F_TALLY_I                     3118  /* tally_i */
                                              
#define F_WEIGHT_F                    3119  /* weight_f */
#define F_WEIGHT_D                    3120  /* weight_d */
#define F_WEIGHT_I                    3121  /* weight_i */
                                              
#define F_CUM_HIST_F                  3122  /* cum_hist_f */
#define F_CUM_HIST_D                  3123  /* cum_hist_d */
#define F_CUM_HIST_I                  3124  /* cum_hist_i */
                                              
#define F_AVERAGE_EVERY_N_FF          3125  /* average_every_n_ff */
#define F_AVERAGE_EVERY_N_DF          3126  /* average_every_n_df */
#define F_AVERAGE_EVERY_N_IF          3127  /* average_every_n_if */
#define F_AVERAGE_EVERY_N_FD          3128  /* average_every_n_fd */
#define F_AVERAGE_EVERY_N_DD          3129  /* average_every_n_dd */
#define F_AVERAGE_EVERY_N_ID          3130  /* average_every_n_id */
#define F_AVERAGE_EVERY_N_FI          3131  /* average_every_n_fi */
#define F_AVERAGE_EVERY_N_DI          3132  /* average_every_n_di */
#define F_AVERAGE_EVERY_N_II          3133  /* average_every_n_ii */
                                              
#define F_RUNNING_AVERAGE_FF          3134  /* running_average_ff */
#define F_RUNNING_AVERAGE_DF          3135  /* running_average_df */
#define F_RUNNING_AVERAGE_IF          3136  /* running_average_if */
#define F_RUNNING_AVERAGE_FD          3137  /* running_average_fd */
#define F_RUNNING_AVERAGE_DD          3138  /* running_average_dd */
#define F_RUNNING_AVERAGE_ID          3139  /* running_average_id */
#define F_RUNNING_AVERAGE_FI          3140  /* running_average_fi */
#define F_RUNNING_AVERAGE_DI          3141  /* running_average_di */
#define F_RUNNING_AVERAGE_II          3142  /* running_average_ii */

/* Type cast - Array */
#define F_NUMERIC_ARR_TO_WORD_ARR              3150  /* numeric_arr_to_word_arr */
#define F_NUMERIC_ARR_TO_SHORT_ARR             3151  /* numeric_arr_to_short_arr */
#define F_NUMERIC_ARR_TO_INT_ARR               3152  /* numeric_arr_to_int_arr */
#define F_NUMERIC_ARR_TO_LWORD_ARR             3153  /* numeric_arr_to_lword_arr */
#define F_NUMERIC_ARR_TO_FLOAT_ARR             3154  /* numeric_arr_to_float_arr */
#define F_NUMERIC_ARR_TO_DOUBLE_ARR            3155  /* numeric_arr_to_double_arr */

#define F_TALLY_W                              3160  /* tally_w */
#define F_TALLY_LW                             3161  /* tally_lw */
#define F_TALLY_S                              3162  /* tally_s */

#define F_WEIGHT_W                             3163  /* weight_w */
#define F_WEIGHT_LW                            3164  /* weight_lw */
#define F_WEIGHT_S                             3165  /* weight_s */

#define F_CUM_HIST_W                           3166  /* cum_hist_w */
#define F_CUM_HIST_LW                          3167  /* cum_hist_lw */
#define F_CUM_HIST_S                           3168  /* cum_hist_s */

/* Background Cadence support BIFS  3200 - 3300
 */

#define F_IS_BACKGROUND                        3200  /* bool_is_background */    
#define F_IS_BACKGROUND_ENABLED                3201  /* bool_is_bgc_enabled */
#define F_WAIT_FOR_BACKGROUND                  3202  /* wait_for_background */
#define F_ENABLE_BACKGROUND                    3203  /* enable_background */
#define F_DISABLE_BACKGROUND                   3204  /* disable_background */
#define F_PROFILER_MARK                        3205  /* profiler_marker */

/* AWT Bifs 3300 - 3310
 */
#define F_AWT_PATHNAME                         3300  /* awt_pathname */
#define F_AWT_WRITE_WAVE                       3301  /* awt_write_wave */
#define F_AWT_READ_WAVE                        3302  /* awt_read_wave */

/*  Required for C++ V2.0 */

#ifdef  _LTX_CXX
    extern "C" {
#endif

extern    TEXT *bif_text(LCOUNT val);

#ifdef  _LTX_CXX
    }
#endif

#endif /* BIF_H */
