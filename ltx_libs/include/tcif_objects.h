
/* tcif_objects.h  -  defines objects in tcif
 */
/*
 *
 *  This source file is the property of LTX Corporation.
 *
 *           Copyright 1994, LTX Corporation
 */

/* Revision History 
 *
 * 96-04-26 bnk     added new PIF process interface to TCIF.
 * 05-02-94 JEC     Modified OBJECT_T and related constants for sr5.0
 *                  Created by moving definition of OBJECT_T from tcif.h
 *
 */
                 
#ifndef TCIF_OBJECTS_H
#define TCIF_OBJECTS_H

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include "include/ltx_std.h" 
#include "include/util.h"
#include "include/dsp_msg.h"  
#include "include/sock_ipc.hxx"  
 
/* Object description */
 
typedef struct
    {
    COUNT   type;           /* PROCESS or DEVICE             */
    COUNT   object;         /* (same as index to here)       */
    INT     sid;            /* socket id (sr5.0)             */
    TEXT    name[10];       /* name of object (sr5.0)        */      
    BOOL    attached;       /* object attached to partner (sr5.0) */
    SOCK_IPC *sock_ptr;     /* pointer to socket struct      */
    } OBJECT_T;


 /* object types */
#define UNUSED  0           
#define PROCESS 1           /* sr5.0    */
#define DEVICE  2

            
/* Pre-defined object numbers */
#define NICIF       0           /* sr5.0    */
#define TC          1
#define DLOG        2
#define BUG_TOOL    3           /* sr5.0    */
#define PIF         4           /* sr5.3    */
#define EV_EXEC_H1  5           /* mtp_os   */
#define CADENCE_H1  6           /* led server socket on head 1 */
#define EV_EXEC_H2  7           /* ev_exec on head 2 */
#define CADENCE_H2  8           /* led server socket on head 2 */

#define MAX_OBJECTS 9

extern OBJECT_T objects[ MAX_OBJECTS ];

#endif /* TCIF_OBJECTS_H */
