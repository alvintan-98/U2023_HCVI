/* 
 *  dp_debug.h  --  prototypes for dp_debug.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  08-03-94    Ken     Removed dummy struct defs for vms[8,20]_ucode_entry and
 *                          included vms[8,20].hxx instead
 *  04-28-93    Ken     Reenabled spg & vms ucode prints
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef DP_DEBUG_H 
#define DP_DEBUG_H 
 
#include <util/ltx_trans_path.h>
#include "include/strm.hxx"
#include "include/spg.hxx" 
#include "include/input_block.hxx"
#include "include/vms20.hxx"
#include "include/vms8.hxx"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern TEXT *d_find_ppf_tri(BYTE  op);
extern TEXT *d_find_ppf_ld(BYTE  op);
extern TEXT *d_find_ppf_mode(BYTE  op);
extern const char *d_sequencer( WORD    sequencer_opcode);
extern TEXT *d_microcode_mode(WORD code);
extern TEXT *d_microcode_flag(WORD code);
extern TEXT *d_flag_state( WORD    code, WORD    mask);
extern const char *d_microcode_condition(WORD code);
extern TEXT *d_microcode(CPM_UCODE_ENTRY *microcode);
extern VOID d_print_dsp_input_block( LWORD offset);
extern VOID d_print_pat_header( PM_HEADER *hdr);
extern TEXT *expr_op_name(unsigned int opcode);
extern VOID d_print_bdata_image(BYTE  *info, LWORD  adr, WORD  size, const char *header);
extern VOID d_print_wdata_image(WORD  *info, LWORD adr, WORD  size, /* Still # of bytes, ANDed
 to insure even;*/ const char *header);
extern VOID d_print_image_hdr (PM_HEADER       *hdr);
extern VOID d_print_user_hdr (PM_HEADER       *hdr);
extern VOID d_print_ccode_image (CPM_UCODE_ENTRY    *code);
extern VOID d_print_dcode_image (DPM_UCODE_ENTRY    *code);
extern VOID d_print_dspcode_image (WORD  pin_no, VMS20_UCODE_ENTRY *code );
extern VOID d_print_vms8code_image (WORD  pin_no, VMS8_UCODE_ENTRY *code );
extern VOID dsp_print_arg_list (FUNCTION_INFO *finfo, ARG_LIST *args, COUNT indent);
extern VOID dsp_print_tree( FUNCTION_INFO *finfo, E_TERM *p, COUNT indent);
extern VOID d_print_dsp_functions( STMT *s);
extern VOID d_print_spgr_syntax(SPG_UCODE_ENTRY *spg, WORD pin_no);
extern VOID d_print_spgs_syntax(SPG_UCODE_ENTRY *spg, WORD pin_no);
extern VOID d_print_spgscode_image (WORD pin_no, SPG_UCODE_ENTRY *code);
extern VOID d_print_spgrcode_image (WORD pin_no, SPG_UCODE_ENTRY *code);

#ifdef  _LTX_CXX
    }
#endif

#endif /* DP_DEBUG_H */
