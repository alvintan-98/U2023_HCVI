/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/* inv_fusion.h  -  header file for inv_fusion.c (routines related to Fusion inventory)
 *
 *           Copyright 1998, LTX Corporation
 *
 *  Revision History:
 *
 *  98-04-30  ll        Created
 */

#ifndef INV_FUSION_H
#define INV_FUSION_H

#include "include/ltx_std.h"
#include "include/tc_bif_structs.h"
#include "include/inv_fusion_class_server.hxx"

class IUBdInfo;

/* board status constants */
#define BD_STS_AVAIL    0x00           /* board detected but not in config file */
#define BD_STS_INST     0x01           /* board detected and in config file */
#define BD_STS_DELETED  0x80           /* board marked as deleted */

typedef struct _DELTA_BD_INFO
    {
    LWORD   reg_addr;       /* the address of the board's id register */
    LWORD   sn;             /* serial number */
    WORD    pn_pfx;         /* part number prefix */
    WORD    id;             /* middle part of part number */
    WORD    rev;            /* revision */
    BYTE    var;            /* variation */
    BYTE    ev_cat;         /* enVision category of the board */
    WORD    ev_type;        /* enVision board type number */
    WORD    ev_crate;       /* enVision crate information */
    WORD    ev_inst;        /* enVision board instance */
    WORD    ev_format;      /* enVision format of the board */
    WORD    ev_status;      /* BD_STS_AVAIL or BD_STS_INST */
    } DELTA_BD_INFO;

/* Inventory public functions */
extern BOOL inv_get_iu_board_data ( ServerIUBdInfo &object_out, TEXT* iu_name, TEXT* filter=(TEXT *)"control" );
extern BOOL inv_add_delta_bds ( WORD cnt, DELTA_BD_INFO *bd_array );
extern BOOL is_delta_crate ( COUNT crate );

#endif /* INV_FUSION_H */

