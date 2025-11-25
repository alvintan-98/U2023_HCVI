/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/* inv_rpc_fusion.h  -  RPC calls used in the Fusion inventory
 *
 *           Copyright 1998, LTX Corporation
 *
 *  Revision History:
 *
 *  98-05-28  ll        Created
 */
#ifndef INV_RPC_FUSION_H
#define INV_RPC_FUSION_H

#include "include/ltx_std.h"
#include "include/sock_ipc.hxx"
#include "include/inv_fusion.h"

class IUBdInfo;

extern BOOL tcif_inv_add_delta_bds(
                                                       SOCK_IPC *sock_ptr,
                                                       WORD source,
                                                       WORD head,
                                                       STS  &sts,
                                                       BOOL using_sim,
                                                       WORD cnt,
                                                       DELTA_BD_INFO *array
                                                       );

extern BOOL tcif_inv_get_iu_board_data(
                                                           SOCK_IPC *sock_ptr,
                                                           WORD source,
                                                           WORD head,
                                                           STS  &sts,
                                                           IUBdInfo &object_out,
                                                           TEXT *iu_name,
                                                           TEXT *filter = (TEXT *)"control"
                                                           );
                                                                                                                        
#endif  /* INV_RPC_FUSION_H */
