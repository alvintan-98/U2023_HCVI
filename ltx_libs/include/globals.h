/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *      Copyright 1990, 1997, LTX Corporation, Westwood, MA
 *
 ************************************************************* 
 *
 *  globals.h - exports from file ../ltx2/globals.cxx
 *
 * Revision History:
 *
 *      01-07-25    yux     Added pin_group_type and pin_group_array_typ
 *      00-03-28    pssm    SPR LTXun09978 - added lwd_array_typ.
 *      98-11-04    bkd     Added set_list_word_pin_typ
 *      97-07-29    rice    TM_RF3G - added dbl_array_typ.
 *      97-04-14    rice    SPR #9159 - added set_list_word_typ for DPS.
 *      94-Jan-28   RTP     Added new TDEF's int_lwrd_wrd_array_typ for integer, lword, or word arrays
 *      92-July-08  RTP     Added new TDEF's int_wrd_typ for integer or word
 *                              int_wrd_array_typ for integer or word arrays
 *      06/23/92    SKIP    Added new extern declaration uns_typ.
 *                          For SPR# 306 in SR4.4.
 *      10/31/91    wendy   added bool_set?*  missing
 *      08/05/91    pk      add pvi_set_size 
 */
 
                   
#ifndef GLOBALS_H 
#define GLOBALS_H 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern     WORD       release_no;
extern     WORD       version_no;
extern     LWORD      vti_features;
extern     BOOL       debug_els;
extern     BOOL       debug_stmt;
extern     BOOL       debug_stack;
extern     BOOL       debug_signals;
extern     SYM_LIST  *mode_vars;
extern     BOOL       force_use_stmts;
extern     LWORD      ap_seg;
extern     LWORD      data_seg;
extern     LWORD      proc_num;
extern     LWORD      local_seg;
extern     BOOL       data_seg_change;
extern     PROC_INFO *pinfo;

extern     LEX_VAL    private_begin[];
extern     LEX_VAL    private_end[];
extern     LEX_VAL    static_begin[];
extern     LEX_VAL    static_end[];
extern     LEX_VAL    global_begin[];
extern     LEX_VAL    global_end[];
extern     LEX_VAL    const_begin[];
extern     LEX_VAL    const_end[];
extern     LEX_VAL    mode_begin[];
extern     LEX_VAL    mode_end[];
extern     LEX_VAL    local_begin[];
extern     LEX_VAL    local_end[];

extern     LEX_VAL    tmethod_args_begin[];
extern     LEX_VAL    args_end[];
extern     LEX_VAL    class_begin[];
extern     LEX_VAL    class_end[];
extern     LEX_VAL    enum_begin[];
extern     LEX_VAL    enum_end[];
extern     LEX_VAL    struct_begin[];
extern     LEX_VAL    struct_end[];

extern     LEX_VAL    for_end[];
extern     LEX_VAL    for_begin[];
extern     LEX_VAL    while_end[];
extern     LEX_VAL    while_begin[];
extern     LEX_VAL    term_set[];
extern     LEX_VAL    open_set[];
extern     LEX_VAL    if_begin[];
extern     LEX_VAL    elseif_begin[];
extern     LEX_VAL    else_begin[];
extern     LEX_VAL    body_begin[];
extern     LEX_VAL    end_body_begin[];
extern     LEX_VAL    end_timeline_begin[];
extern     LEX_VAL    end_test_begin[];
extern     LEX_VAL    exec_scopes[];
extern     LEX_VAL    type_names[];
extern     LEX_VAL    int_types[];
extern     LEX_VAL    real_types[];

extern     BOOL       editor;
extern     BOOL       debugger;
extern     BOOL       prog_loaded;
extern     WORD       ap_set_size;
extern     WORD       ap_set_bsize;
extern     WORD       dps_set_size;
extern     WORD       dps_set_bsize;
extern     WORD       cbits_set_size;
extern     WORD       cbits_set_bsize;
extern     WORD       th_mtx_set_size;
extern     WORD       th_mtx_set_bsize;
extern     WORD       dp_set_size;
extern     WORD       pvi_set_size;
extern     WORD       dp_set_bsize;

extern     FP_LIST   *fp_bank;
extern     FP_LIST   *fp_dev;
extern     FP_LIST   *fp_end;
extern     DIM_LIST   array;

extern     TDEF       integer_array_typ;
extern     TDEF       flt_lword_typ;
extern     TDEF       flt_word_typ;
extern     TDEF       flt_int_typ;
extern     TDEF       flt_array_typ;
extern     TDEF       dbl_array_typ;
extern     TDEF       real_array_typ;    
extern     TDEF       short_array_typ;
extern     TDEF       int_array_typ;
extern     TDEF       unsgn_array_typ;
extern     TDEF       wd_array_typ;
extern     TDEF       lwd_array_typ;
extern     TDEF       wd_lwd_array_typ;
extern     TDEF       long_array_typ;
extern     TDEF       string_array_typ;
extern     TDEF       bool_set_typ;
extern     TDEF       bool_set_list_typ;
extern     TDEF       bool_array_typ;
extern     TDEF       bool_arr1_typ;
extern     TDEF       bool_unsgn_ar_typ;
extern     TDEF       ap_chan_typ;
extern     TDEF       chid_typ;
extern     TDEF       float_typ;
extern     TDEF       double_typ;
extern     TDEF       real_typ;    
extern     TDEF       bool_typ;
extern     TDEF       unsigned_typ;
extern     TDEF       short_typ;
extern     TDEF       tmid_typ;
extern     TDEF       word_typ;
extern     TDEF       integer_typ;
extern     TDEF       int_typ;
extern     TDEF       uns_typ;
extern     TDEF       int_wrd_typ;
extern     TDEF       int_lwrd_wrd_array_typ;
extern     TDEF       int_lwrd_wrd_typ;
extern     TDEF       int_wrd_array_typ;
extern     TDEF       int_flt_array_typ;
extern     TDEF       integer_flt_array_typ;
extern     TDEF       wd_flt_array_typ;
extern     TDEF       lwrd_flt_array_typ;
extern     TDEF       num_typ;
extern     TDEF       num_bool_typ;
extern     TDEF       string_typ;
extern     TDEF       set_unsgn_typ;
extern     TDEF       set_short_typ;
extern     TDEF       set_word_typ;
extern     TDEF       set_int_typ;
extern     TDEF       set_list_typ;
extern     TDEF       set_list_word_typ;
extern     TDEF       list_long_typ;
extern     TDEF       list_short_typ;
extern     TDEF       list_word_typ;
extern     TDEF       list_word_pin_typ;
extern     TDEF       set_typ;
extern     TDEF       list_typ;
extern     TDEF       all_typ;
extern     TDEF       all_but_pin_typ;
extern     TDEF       all_typ_arrays;
extern     TDEF       all_num_array_typ;
extern     TDEF       num_str_bool_array_typ;
extern     TDEF       all_num_1arr_typ;
extern     TDEF       all_num_bool_array_typ;
extern     TDEF       all_num_1arr_typ;
extern     TDEF       long_typ;
extern     TDEF       lng_st_typ;
extern     TDEF       int_str_typ;
extern     TDEF       no_typ;
extern     TDEF       all_typ_plus_vp_acc;
extern     TDEF       flt_arr2_typ;
extern     TDEF       flt_arr3_typ;
extern     TDEF       flt_arr4_typ;
extern     TDEF       flt_arr_any_2_typ;
extern     TDEF       wd_bool_typ;
extern     TDEF       int_bool_typ;
extern     TDEF       lword_typ;
extern     TDEF       bwlifd_arr_typ;
extern     TDEF       all_but_pin_arr_typ;
extern     TDEF       bool_arr_anydim_typ;
extern     TDEF       str_arr_anydim_typ;
extern     TDEF       short_arr2_typ;
extern     TDEF       std_num_array_typ;
extern     TDEF       std_num_arrayx_typ;
extern     TDEF       word_str_typ;

extern     TDEF       short_wd_array_typ;
extern     TDEF       short_wd_typ;

extern     TDEF       word_arr_anydim_typ;
extern     TDEF       flt_wrd_anydim_typ;

extern     TDEF       std_flt_array_typ;
extern     TDEF       std_lwd_array_typ;
extern     TDEF       std_dbl_array_typ;
extern     TDEF       wd_lword_typ;
extern     TDEF       pin_typ;
extern     TDEF       word_pin_typ;
extern     TDEF       pin_group_typ;
extern     TDEF       all_pin_typ;
extern     TDEF       pin_group_arr_typ;
extern     TDEF       string_pin_group_typ;    

extern     TDEF       pin_list_typ;
extern     TDEF       list_pin_typ;
extern     TDEF       set_list_word_pin_typ;

extern     TDEF       object_typ;

extern     TDEF       struct_typ;
extern     TDEF       struct_anydim_typ;

extern     TDEF       class_id_typ;
extern     TDEF       class_name_typ;

extern     TDEF       typecast_array_typ;

extern     TDEF       real_uns_array_typ;
extern     TDEF       real_uns_int_array_typ;

extern     const char      *signal_names[];

#ifdef  _LTX_CXX
    }
#endif

#endif /* globals_h */
