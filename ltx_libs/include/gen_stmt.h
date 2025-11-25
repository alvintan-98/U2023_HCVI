/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  gen_stmt.h - function prototypes for file ../ltx2/gen_stmt.c
 */                                 

#ifndef GEN_STMT_H 
#define GEN_STMT_H 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern  BOOL chk_unsigned;

extern  STMT    *g_break (STMT *s, LWORD code_size);
extern  STMT    *g_decl (STMT *s, LWORD code_size);
extern  STMT    *g_if (STMT *s, LWORD code_size);
extern  STMT    *g_elseif (STMT *s, LWORD code_size);
extern  STMT    *g_else (STMT *s, LWORD code_size);
extern  STMT    *g_end_if (STMT *s, LWORD code_size);
extern  STMT    *g_for (STMT *s, LWORD code_size);
extern  STMT    *g_end_for (STMT *s, LWORD code_size);
extern  STMT    *g_gets (STMT *s, LWORD code_size);
extern  STMT    *g_next (STMT *s, LWORD code_size);
extern  STMT    *g_trap (STMT *s, LWORD level);
extern  STMT    *g_while (STMT *s, LWORD code_size);
extern  STMT    *g_end_while (STMT *s, LWORD code_size);

#ifdef  _LTX_CXX
    }
#endif
     
#endif
