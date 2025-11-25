/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/*
 *  inv_bif_funct.h - Action packet routines for the inventory project
 *
 *  Revision History:                                                   
 *
 *  97-08-12    gjr     Added tcif_inv_get_all_crates function
 *  97-04-01    gjr     Changed the arguments on tcif_inv_all_chans
 *  97-02-20    gjr     Added TC status argument to routines
 *  97-01-28    gjr     Modified arguments to tcif_restricted_get_boards 
 *                      by adding the filter argument.
 *  96-10-21    gjr     created
 */

#ifndef INV_BIF_FUNCT_H
#define INV_BIF_FUNCT_H

#include "include/inv_fusion_classes.hxx"
#include "invfct.h"

const WORD COMPLETE_IU_CHANS = 0xFFFF;

/************************************************************************
 * IU DATABASE-ORIENTED PUBLIC FUNCTION PROTOTYPES 
 ************************************************************************/

extern VOID inv_all_chans(const char *iu_name,
                                                   INV_SET *tc_chans,
                                                   LWORD *status );

extern VOID inv_get_iu_board_handles ( TEXT *iu_name,
                                                   INV_SET *tc_chans,
                                                   TEXT *filter,
                                                   INV_LIST *bd_list, 
                                                   LWORD *status);

extern BDB_REF* inv_get_iu_board_refs(const char *iu_name,
                                                   INV_SET *tc_chans,
                                                   const char *filter,
                                                   WORD *count,
                                                   BOOL *newmem,       
                                                   LWORD *status);

extern BOOL inv_iu_present(const char *iu_name,
                                                    INV_SET *tc_chans,
                                                    LWORD *status );


extern 
       VOID inv_restricted_board_chans(const char *iu_name,
                                              WORD handle,
                                              INV_SET *chan_set_out, 
                                              LWORD *status );

extern VOID scm_inv_chans ( BOOL connect,
                                              TEXT *iu_name,
                                                   INV_SET *scm_chans,
                                                   WORD scm_part,
                                                   WORD scm_var,
                                                   WORD sa_part,
                                                   WORD sa_var,
                                                   LWORD *status );


/************************************************************************
 * BOARD DATABASE-ORIENTED PUBLIC FUNCTION PROTOTYPES 
 ************************************************************************/

extern VOID inv_select_boards ( INV_LIST *handles_in, 
                                                       const char *filter, 
                                                       INV_LIST *handles_out , 
                                                       LWORD *status ); 

extern BDB_REF* inv_select_boards ( BDB_REF *refs_in,
                                                      const char *filter,
                                                      WORD     *ct,
                                                      LWORD    *status  );

extern BOOL inv_get_board_info  ( INV_BOARD_HANDLE handle_in,
                                                         INV_BD_INFO *info_out,
                                                    BD_INFO_ID id);


extern BOOL inv_get_board_info  ( BDB_REF ref_in,
                                                         INV_BD_INFO *info_out,
                                                    BD_INFO_ID id);

extern BOOL inv_get_ee_data ( INV_BOARD_HANDLE handle_in,
                                                INV_ARRAY *ee_array);


extern BOOL inv_get_all_crates ( INV_LIST  *crate_nums_out,
                                                        LWORD     *status );


extern BOOL inv_get_iu_board_data ( IUBdInfo &object_out, TEXT *iu_name, TEXT *filter);
#endif /* INV_BIF_FUNCT_H */
