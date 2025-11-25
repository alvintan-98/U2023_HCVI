/* 
 *  gen_dseg.h  --  prototypes for gen_dseg.c 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  31-Oct-91   JHP     Created 
 */ 
 
#ifndef GEN_DSEG_H 
#define GEN_DSEG_H 
 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern SYMBOL  *get_string_sym (TEXT    *str, BYTE    str_len);
extern SYMBOL *get_write_ap_sym (WRITE_AP  *ap);
extern SYMBOL *get_list_sym (WORD    *list, WORD    list_len);
extern VOID update_di_dr (DINIT *di, DR_OFFSET *dr, WORD inc);

#ifdef  _LTX_CXX
    }
#endif

#endif
