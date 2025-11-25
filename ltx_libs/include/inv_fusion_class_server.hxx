/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */
/* inv_fusion_class_server.hxx  -  server side classes used in the
 *                                 RPC communication with enVision processes
 *
 *           Copyright 1998, LTX Corporation
 *
 *  Revision History:
 *
 *  98-06-19  ll        Created
 */
#ifndef INV_FUSION_CLASS_SERVER_HXX
#define INV_FUSION_CLASS_SERVER_HXX

#include <stdio.h>
#include <stdlib.h>
#include "include/ltx_std.h"
#include "include/ltx_std.hxx"
#include "include/tc_bif_structs.h"
#include "include/head_util.h"
#include "include/sts.hxx"
#include "include/ipc_msg.hxx"
#include "include/inv_board_db_structs.h"
#include "include/inv_fusion_classes.hxx"

class ServerIUBdInfoBoardEntry: public IUBdInfoBoardEntry
    {
public:
    BOOL                set_board_data( TC_STACK_SET *set, WORD hdl, TEXT *name,
                                        COUNT cr, COUNT sl, WORD mask, LWORD b_addr, STS &sts );
    BOOL                set_board_data( TEXT* iu_name, BDHANDLE hdl, WORD head, STS &sts );
    VOID                print( FILE* out );
    };


class ServerIUBdInfoHeadEntry: public IUBdInfoHeadEntry
    {
public:
            ServerIUBdInfoHeadEntry()
                             {
                             head_num = 0;
                             hd_chans.set_size = 0;
                             hd_chans.set_data = NULL;
                             bd_cnt = 0;
                             bds = NULL;
                             }

            ServerIUBdInfoHeadEntry( WORD hd, TEXT* iu_name, TEXT* filter, STS &sts, TC_STACK_SET *set = NULL)
                             {
                             set_head_data( hd, iu_name, filter, sts, set);
                             }
    BOOL                set_head_data ( WORD hd, TEXT *iu_name, TEXT *filter, STS &sts, TC_STACK_SET *set = NULL );
    VOID                print( FILE* out );
    };


class ServerIUBdInfo: public IUBdInfo
    {
public:
    BOOL                set_iu_data ( TEXT *iu_name, TEXT *filter, STS &sts );
    VOID                print( FILE* out );
    };


#endif /* INV_FUSION_CLASS_SERVER_HXX */

