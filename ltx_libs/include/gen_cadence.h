/* 
 *  gen_cadence.h  --  prototypes for gen_cadence.c 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  31-Oct-91   JHP     Created 
 */ 
 
#ifndef GEN_CADENCE_H 
#define GEN_CADENCE_H 
 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern STMT *gen_cadence_ap_read (STMT *s, LWORD code_size);
extern STMT *gen_cadence_ap_write (STMT *s, LWORD code_size, WRITE_AP *ap, ENV *tm, SYMBOL  *sym);

#ifdef  _LTX_CXX
    }
#endif

#endif
