/*
 *  decs.h - function prototype for file ../ltx2/decs.cxx
 *
 *      This source file is the property of LTX Corporation
 *         Copyright 1991, LTX Corporation, Westwood, MA
 */

#ifndef DECS_H 
#define DECS_H 

#include "include/gsym.hxx"

/* Size of conformant descriptor for a 1-D array */
#define  CONF_DESCR_SIZE_1D_ARRAY  4 * sizeof(LWORD)

/* Parse flags for parse_init */
#define  PARSE_ARRAY_OF     0x0001
#define  PARSE_SERVICE_ARG  0x0002
#define  PARSE_TMETHOD_ARG  0x0004


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern  LWORD     get_size (BASE_TYP typ);
extern  STMT     *p_decl (STMT *s, LEX_VAL clev, LEX_VAL ty);
extern  DIM_LIST *merge_dims (DIM_LIST *d1, DIM_LIST *d2);
extern  LCOUNT    parse_typ (TDEF *typ, STMT *s, TEXT **env_type_modifier, 
                             LCOUNT *bsize, BOOL check_size, SYMBOL **struct_sym);
extern  DIM_LIST *parse_dims (TDEF typ, LCOUNT bsize);
extern  VOID      parse_init(LWORD parse_flags, DECL_VAL *decl, DECL_LIST *id_decl);
extern  VOID      p_const (STMT *s, LEX_VAL clev);
extern  VOID      p_enum_entry(STMT *s);
extern  LWORD     parm_offsets_and_size(VOID *parms, LWORD initial_offset);
extern  VOID      changed_sym_offset (SYMBOL *sym);
extern  VOID      compress_locals (PROC_INFO *pinfo);
extern  COUNT     use_decl (PROC_INFO *pinfo, STMT *s);
extern  COUNT     decl_error (PROC_INFO *pinfo, STMT *s);
extern  LCOUNT    lalloc (PROC_INFO *pinfo, SYMBOL *sym);
extern  LCOUNT    get_real_size (TDEF typ, LCOUNT bsize);
extern  INT       conf_descriptor_size (DIM_LIST *dim);
extern  INT       conf_descriptor_dim_loc (DIM_LIST *dim, INT dim_num);
extern  INT       cstruct_descriptor_size (GSYM_STRUCT *gsym);
extern  INT       cstruct_array_descriptor_size (GSYM_STRUCT *gsym, DIM_LIST *dim);
extern  BOOL      is_conf_arr (DIM_LIST *dim);

#ifdef  _LTX_CXX
    }
#endif

#endif /* ifdef decs_h */
