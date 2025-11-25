/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  invfct.h   --   Header file for invfct.c .
 *
 *  REVISION HISTORY:
 *
 *  98-12-02    ll      Added call_get_socket_adapter() prototype
 *  98-04-28    ll      Added P/N prefix to INV_BD_INFO and ID_PN_PFX to BD_INFO_ID
 *  97-04-01    gjr     Aligned structs
 *  97-02-03    gjr     Added restricted_board_chans
 *  97-01-31    gjr     Added restricted_board_filter
 *  96-11-04    gjr     Modified the all_chans bif to be
 *                      inventory_all_chans()
 *  96-05-23    gjr     Created file to deal with inventory bifs
 */

#ifndef INVFCT_H
#define INVFCT_H

#include "include/tc_bif_structs.h"

/* highest level data structures */

typedef WORD INV_BOARD_HANDLE;
typedef WORD INV_CRATE;
typedef WORD INV_SLOT;
typedef TC_STACK_SET INV_SET;
typedef TC_STACK_LIST INV_LIST;
typedef TC_STACK_WORD_ARRAY INV_ARRAY;



typedef struct
    {
    WORD year  ALIGN_WORD;
    BYTE month ALIGN_BYTE;
    BYTE day   ALIGN_BYTE;
    }
BD_MFG_DATE;


#define NULL_INIT_BD_MFG_DATE   {0,'\0','\0'}

typedef union
    {
    BD_MFG_DATE mfg                      ALIGN_WORD;
    LWORD       base_addr                ALIGN_WORD;
    INV_CRATE   crate                    ALIGN_WORD;
    INV_SLOT    slot                     ALIGN_WORD;
    WORD        status                   ALIGN_WORD;
    WORD        mc_mask                  ALIGN_WORD;
    WORD        pn_pfx                   ALIGN_WORD;
    WORD        part                     ALIGN_WORD;
    WORD        var                      ALIGN_WORD;
    TEXT        bd_name[MAX_BD_NAME_LEN] ALIGN_BYTE;
    TEXT        filter[MAX_BD_NAME_LEN]  ALIGN_BYTE;
    TEXT        serial[SERIAL_NO_LEN]    ALIGN_BYTE;
    TEXT        rev[REV_STRING_LEN]      ALIGN_BYTE;
    }
INV_BD_INFO;
#define NULL_INIT_INV_BD_INFO  {NULL_INIT_BD_MFG_DATE}

typedef enum
    {
    ID_MFG,
    ID_BASE_ADDR,
    ID_CRATE,
    ID_SLOT,
    ID_STATUS,
    ID_MC_MASK,
    ID_PN_PFX,
    ID_PART,
    ID_VAR,
    ID_BD_NAME,
    ID_BD_FILTER,
    ID_SERIAL,
    ID_REV
    }
BD_INFO_ID;

#endif /* INVFCT_H */
