/* 
 *  gen_tstmt.h  --  prototypes for gen_tstmt.c 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  31-Oct-91   JHP     Created 
 */ 
 
#ifndef GEN_TSTMT_H 
#define GEN_TSTMT_H 
 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern O_LIST  *add_to_o_list (O_LIST  *o_list, LCOUNT  offset);
extern VOID    free_o_list (O_LIST  *o_list);
extern VOID    free_vd_list (E_LIST  *vd_list);
extern STMT    *g_ap_read (STMT    *s, LWORD   code_size);
extern STMT    *g_ap_write (STMT    *s, LWORD    code_size); 
extern COUNT   g_make_rdd (LVAL    *lval, WORD    device, WORD    flags);
extern COUNT   g_push_read_back_info (E_LIST  *rb_list, SYMBOL  *ap_sym );
extern COUNT   g_push_vd_info (E_LIST  *vd_list);
extern COUNT   g_push_patt_info (E_LIST  *patt_list);
extern COUNT   g_make_xck (WORD    device, WORD    cookie);
extern COUNT   g_make_sap (WORD    device, SYMBOL  *sym, WORD    ap_len, COUNT   vds, O_LIST  *o_list);
extern COUNT   g_make_xap (WORD    device, SYMBOL  *sym);
extern COUNT   g_make_xpt_or_xbd (WORD    device, E_LIST  *patt_list);
extern COUNT   g_make_glb_ops (LWORD    sub_op, WORD    device);

#ifdef  _LTX_CXX
    }
#endif

#endif
