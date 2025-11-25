/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  inv_api.h   --   Header file for inv_api.c .
 *
 *  REVISION HISTORY:
 *
 *  98-09-15    ll      inv_rebuild() parameters updated
 *  97-07-15    gjr     Changed function arguments to work with
 *                      non-rpc mechanism.
 *  97-02-03    gjr     Added restricted_board_chans bif
 *  96-05-23    gjr     Created file to deal with inventory bifs
 */


#ifndef INVENTORY_CALLS_H
#define INVENTORY_CALLS_H

#include "include/invfct.h"     


/* Error codes for get_unique_crate_serial_number */
#define UCSN_OK                  0
#define UCSN_NO_HEADER_LINE      1
#define UCSN_NO_CRATE_LINE       2
#define UCSN_TRUNCATED           3
#define UCSN_CANT_ACCESS_IU_FILE 4
#define UCSN_SN_ALL_ZEROS        5

/* Amount for space to allocate for the serial number & crate name text string */
#define UCSN_LENGTH             32
#define UC_NAME_LENGTH         128

extern  WORD    INV_CHAN1_SET  ;
extern  INV_SET INV_CHAN1      ;
extern  INV_SET *INV_CHAN1_PTR ;

extern
    LWORD inv_get_board_base_addr ( INV_BOARD_HANDLE bd_handle, LWORD *status );

extern 
    BOOL inv_get_board_info ( WORD my_head, INV_BOARD_HANDLE board, INV_BD_INFO *info, 
                              BD_INFO_ID which, LWORD *status );

extern  
    VOID *inv_get_ee_data ( WORD my_head, INV_BOARD_HANDLE board, INV_ARRAY *data, 
                            LWORD *status );

extern 
    VOID *inv_all_chans ( WORD my_head, TEXT *iu_name, INV_SET *iu_chans,  
                          LWORD *status );

extern 
    VOID *inv_select_boards ( WORD my_head, INV_LIST *handles_in, const char *filter, 
                              INV_LIST *handles_out, LWORD *status );

extern 
    VOID *inv_get_board ( WORD my_head, TEXT *iu_name, INV_SET *iu_chans, 
                          TEXT *filter_name, INV_LIST *bd_list, LWORD *status ); 

extern 
    BOOL inv_iu_present ( WORD my_head, const char *iu_name, INV_SET *iu_chans, 
                          LWORD *status  );

extern 
    VOID *get_scm_inventory ( WORD my_head, BOOL connect, TEXT *iu_name, INV_SET *scm_chans,WORD scm_part, 
                              WORD scm_var, WORD sa_part, WORD sa_var, LWORD *status  );

extern 
    VOID *inv_restricted_board_chans ( WORD my_head, TEXT *iu_name, WORD handle, 
                                       INV_SET *chan_set_out, LWORD *status );

extern 
    BOOL inv_rebuild ( LWORD *status, INV_LIST *crates_down );

extern 
    VOID *inv_get_all_crates ( INV_LIST *crate_nums_out, LWORD *status );

extern 
    WORD get_unique_crate_serial_number(TEXT *tester_dir, TEXT *serial_number, TEXT *crate_name);

#endif /* INVENTORY_CALLS_H */


