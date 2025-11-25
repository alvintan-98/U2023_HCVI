#ifndef __SGPRIMS_H__
#define __SGPRIMS_H__
/*
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License
 *  as published by the Free Software Foundation; either version 2
 *  of the License, or (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  
 *  02111-1307, USA.
 */
/*
 * @(#)$RCSfile: sgprims.h,v $ $Revision: 1.119.2.3 $ (StarGen) $Date: 2003/01/10 21:35:16 $
 */

#include "sgcommon.h"
#include "sgresrc.h"
#include "sgconn.h"
#include "sgdevgen.h"
#include "sggraph.h"
#include "sgresrc.h"
#include "sgmcast.h"

/* ATTENTION !!!!! simulation defines  */
/* #define SIM_ELPS 1 */


/*
 * Function prototypes, object-ids, opcodes, opcode-specific operation structs
 */
/* 
 * All StarGen objects are accessed via this generic API
 * See object-specific opcodes and opctl structs for supported functions.
 */
#ifdef __cplusplus
extern "C" {
#endif
     extern void SG_fabric(U32 object_id, U32 opcode, void *opctl, PS32 status);
     extern void   SG_conn(U32 object_id, U32 opcode, void *opctl, PS32 status);
     extern void SG_devgen(U32 object_id, U32 opcode, void *opctl, PS32 status);
     extern void  SG_graph(U32 object_id, U32 opcode, void *opctl, PS32 status);
     extern void  SG_event(U32 object_id, U32 opcode, void *opctl, PS32 status);
     extern void  SG_mcast(U32 object_id, U32 opcode, void *opctl, PS32 status);
     extern void    SG_sgf(U32 object_id, U32 opcode, void *opctl, PS32 status);
     extern void     SG_bw(U32 object_id, U32 opcode, void *opctl, PS32 status);
     extern char* SG_fid_string(sg_fid_t fid, char* fid_str);
#ifdef __cplusplus
}
#endif

/*
 * Defined & declared by external apps (diags, drivers environments) 
 * so, must reside in this file, and not common.h
 */
extern int sg_print(const char *fmt, ...);
extern void *sg_watch_malloc(U32, U32);
extern void sg_watch_free(void*, U32);
extern S8 reg_access(U64 handle, void *data, U32 size, U32 is_write);

#define SG_SET_FPL_DEBUG_FLAGS(_flags_) {int ii;for(ii=0;ii<SG_MAX_DEBUG_FLAG;ii++) sg_debug_flags[ii] = _flags_;}

/* level selectable output for fpl */
#ifdef NODEBUG
#define SG_DBG_PRINT(x,y,z)
#else
#define SG_DBG_PRINT(x,y,z) if ((sg_debug_flags[x] >= y)&&(sg_debug_flags[x] != 10)) {SG_PRINT z;}
#endif
/*
 * not used right now...
 *     extern void SG_table(U32 object_id, U32 opcode, void *opctl, PS32 status);
 */



/*
 * Class of Service bit-field definitions
 */
#define SG_COS_ASYNCH           0x0
#define SG_COS_ISOCH            0x1
#define SG_COS_HIGH_PRIO_ASYNCH 0x2
#define SG_COS_MULTICAST        0x3
#define SG_COS_ADDR_ROUTED      0x4
#define SG_COS_HIGH_PRIO_ISOCH  0x5
#define SG_COS_PROVISIONING     0x6
#define SG_COS_SPECIAL          0x7

#define SG_CONN_CH255_CLASS     SG_COS_PROVISIONING 

/*
 * Object ID definitions
 * These ID's use bit 0 to signify they are 
 * static and not FID based. FID's don't use bit 0
 */
#define SG_OBJID_FABRIC         0x101
#define SG_OBJID_GRAPH          0x201
#define SG_OBJID_CONNECTION     0x301
#define SG_OBJID_CONN           SG_OBJID_CONNECTION
#define SG_OBJID_DEVGEN         0x401
#define SG_OBJID_EVENT          0x501
#define SG_OBJID_EV             SG_OBJID_EVENT
#define SG_OBJID_BW             0x601
#define SG_OBJID_SEMAPHORE      0x701
#define SG_OBJID_SGF            0x801
#define SG_OBJID_SGT            0x901
#define SG_OBJID_MCAST          0xA01
#define SG_OBJID_RESRC          0xB01
#define SG_OBJID_EDGE_DEVICE    0xC01
#define SG_OBJID_SWITCH_DEVICE  0xD01
#define SG_OBJID_DEVDEP         0xE01

#define SG_OBJID_SGF_UNIT       0xF01


/*
 * Common StarGen-Fabric Data Structures, defines
 */

/* Error status macros */
/*
 * Each object has a unique 16-bit object ID;
 * then, each object has (at least) 2^^16 unique status values it can us
 */

/*
 * 31                   16  15       8 7          0
 *  ------------------------------------------------
 * |      Object ID        | SubErr   |    Error    |
 *  ------------------------------------------------
 */

#define SG_OBJID_STATUS_MASK 0xFF
/* if more per-object status values desired, increase next define value */
#define SG_OBJID_STATUS_SHIFT 16
#define SG_SUBOBJID_STATUS_MASK ((-1) >> SG_OBJID_STATUS_SHIFT)

#define SG_FABRIC_STATUS_ID (SG_OBJID_FABRIC << SG_OBJID_STATUS_SHIFT)
#define SG_GRAPH_STATUS_ID (SG_OBJID_GRAPH << SG_OBJID_STATUS_SHIFT)
#define SG_CONNECTION_STATUS_ID (SG_OBJID_CONNECTION << SG_OBJID_STATUS_SHIFT)
#define SG_CONN_STATUS_ID (SG_OBJID_CONN << SG_OBJID_STATUS_SHIFT)
#define SG_DEVGEN_STATUS_ID (SG_OBJID_DEVGEN << SG_OBJID_STATUS_SHIFT)
#define SG_EVENT_STATUS_ID (SG_OBJID_EVENT << SG_OBJID_STATUS_SHIFT)
#define SG_BW_STATUS_ID (SG_OBJID_BW << SG_OBJID_STATUS_SHIFT)
#define SG_SEM_STATUS_ID (SG_OBJID_SEMAPHORE << SG_OBJID_STATUS_SHIFT)
#define SG_SGF_STATUS_ID (SG_OBJID_SGF << SG_OBJID_STATUS_SHIFT)
#define SG_SGT_STATUS_ID (SG_OBJID_SGT << SG_OBJID_STATUS_SHIFT)
#define SG_RESRC_STATUS_ID (SG_OBJID_RESRC << SG_OBJID_STATUS_SHIFT)
#define SG_MCAST_STATUS_ID (SG_OBJID_MCAST << SG_OBJID_STATUS_SHIFT)
#define SG_SGF_UNIT_STATUS_ID (SG_OBJID_SGF_UNIT << SG_OBJID_STATUS_SHIFT)

/* reserved for device-specific modules to use */
#define SG_EDGE_DEVICE_STATUS_ID (SG_OBJID_EDGE_DEVICE << SG_OBJID_STATUS_SHIFT)
#define SG_SWITCH_DEVICE_STATUS_ID (SG_OBJID_SWITCH_DEVICE << SG_OBJID_STATUS_SHIFT)

/* This macro will take any previous object ID off of the status. */
#define SG_LOW_16_BITS(Status) (Status&0x0000FFFF)

/*
 * These macros will append the object ID to the status so return 
 * value will always contain the object ID that created the status
 */
#define SG_FABRIC_STATUS(Status) (SG_FABRIC_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_GRAPH_STATUS(Status) (SG_GRAPH_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_CONN_STATUS(Status) (SG_CONN_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_CONNECTION_STATUS(Status) (SG_CONNECTION_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_DEVGEN_STATUS(Status) (SG_DEVGEN_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_EVENT_STATUS(Status) (SG_EVENT_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_BW_STATUS(Status) (SG_BW_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_SEM_STATUS(Status) (SG_SEM_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_SGF_STATUS(Status) (SG_SGF_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_SGT_STATUS(Status) (SG_SGT_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_MCAST_STATUS(Status) (SG_MCAST_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_EDGE_DEVICE_STATUS(Status) (SG_EDGE_DEVICE_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_SWITCH_DEVICE_STATUS(Status) (SG_SWITCH_DEVICE_STATUS_ID | (SG_LOW_16_BITS(Status)))
#define SG_SGF_UNIT_STATUS(Status) (SG_SGF_UNIT_STATUS_ID | (SG_LOW_16_BITS(Status)))


/*
 * COMMENT the following line out if error printf's are to be removed from code 
 */
#define SG_DEBUG_OUT
#ifdef SG_DEBUG_OUT
#define SG_ERROR_OUT(Status) sg_error_out(Status)
#else
#define SG_ERROR_OUT(Status) Status
#endif

/* Common return codes */
#define SG_SUCCESS               0
#define SG_ERROR                 1
#define SG_INVALID              -1
/* non-error status other than success */
#define SG_GRAPH_NODE_EXISTS     0x100
#define SG_GRAPH_NO_MORE_NODES   0x110
#define SG_ERROR_MEM_ALLOC       1
#define SG_ERROR_INIT_DEVICE     2
#define SG_ERROR_FIND_DEVICE     3
#define SG_ERROR_UNKNOWN_OPCODE  4
#define SG_ERROR_UNKNOWN_VERSION 5
#define SG_ERROR_REG_ACCESS      6
#define SG_ERROR_CREATE_RESOURCE_DATABASE 7
#define SG_ERROR_DELETE_RESOURCE_DATABASE 8
#define SG_ERROR_ALLOCATE_RESOURCE        9
#define SG_ERROR_FREE_RESOURCE           10
#define SG_ERROR_NO_PARENT               11
#define SG_ERROR_BAD_OBJID               12
#define SG_ERROR_FIND_FID                13
#define SG_ERROR_NO_HANDLE               14
#define SG_ERROR_NO_PATH_SPEC            15
#define SG_ERROR_UNSUPPORTED_OPCODE      16
#define SG_ERROR_BAD_PATH                17
#define SG_ERROR_WRONG_PARAM             18
#define SG_ERROR_BUSY_TIMEOUT            19
#define SG_ERROR_BAD_PECSEC              20
#define SG_ERROR_RAW_REG_ACCESS          21
#define SG_ERROR_EVENT_SETUP             22
#define SG_ERROR_BAD_OPCTL               23
#define SG_ERROR_BAD_RESPONSE_BUFFER     24
#define SG_ERROR_BAD_SRC_CONNECTION      25
#define SG_ERROR_SGF_NOT_SENT            26
#define SG_ERROR_SGF_TIMEOUT             27
#define SG_ERROR_SGF_BW_UNAVAIL          28
#define SG_ERROR_SGF_GROUP_UNAVAIL       29
#define SG_ERROR_SGF_PORT_FAIL           30
#define SG_ERROR_SGF_BAD_NODE_FUNC       31
#define SG_ERROR_BAD_FLAG                32

/*
 * Object-specific Error return codes
 *
 * Notes:
 *  (1) Object-specific error codes shifted up by 8 bits so they
 *      don't collide with common error bits above.
 */
#define SG_OBJ_ERROR_SHIFT 8
/* Fabric Object error codes */
#define SG_FABRIC_ERROR_MEM_ALLOC       SG_FABRIC_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_FABRIC_ERROR_UNKNOWN_VERSION SG_FABRIC_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_FABRIC_ERROR_UNKNOWN_OPCODE  SG_FABRIC_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_FABRIC_ERROR_REG_ACCESS      SG_FABRIC_STATUS(SG_ERROR_REG_ACCESS)
#define SG_FABRIC_ERROR_BAD_OPCTL       SG_FABRIC_STATUS(SG_ERROR_BAD_OPCTL)
#define SG_FABRIC_ERROR_ADD_NODE        SG_FABRIC_STATUS(1<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_INIT_DEVICE     SG_FABRIC_STATUS(2<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_GET_NODE        SG_FABRIC_STATUS(3<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_CONN_MAKE       SG_FABRIC_STATUS(4<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_GET_PORT_STATE  SG_FABRIC_STATUS(5<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_GET_LINK_STATE  SG_FABRIC_STATUS(6<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_ADD_ADJ         SG_FABRIC_STATUS(7<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_GET_SG_DEV      SG_FABRIC_STATUS(8<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_SCAN            SG_FABRIC_STATUS(9<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_CONN_EXISTS     SG_FABRIC_STATUS(10<<SG_OBJ_ERROR_SHIFT)
#define SG_FABRIC_ERROR_REMOVE_PENDING  SG_FABRIC_STATUS(11<<SG_OBJ_ERROR_SHIFT)
/* Graph Object error codes */
#define SG_GRAPH_ERROR_MEM_ALLOC        SG_GRAPH_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_GRAPH_ERROR_UNKNOWN_VERSION  SG_GRAPH_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_GRAPH_ERROR_UNKNOWN_OPCODE   SG_GRAPH_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_GRAPH_ERROR_NO_PARENT        SG_GRAPH_STATUS(SG_ERROR_NO_PARENT)
#define SG_GRAPH_ERROR_FIND_FID         SG_GRAPH_STATUS(SG_ERROR_FIND_FID)
#define SG_GRAPH_ERROR_BAD_PATH         SG_GRAPH_STATUS(SG_ERROR_BAD_PATH)
/* Connection Object error codes */
#define SG_CONN_ERROR_MEM_ALLOC         SG_CONN_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_CONN_ERROR_UNKNOWN_VERSION   SG_CONN_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_CONN_ERROR_UNKNOWN_OPCODE    SG_CONN_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_CONN_ERROR_UNKNOWN_CONNECTION SG_CONN_STATUS(1<<SG_OBJ_ERROR_SHIFT)
/* DevGen Object error codes */
#define SG_DEVGEN_ERROR_MEM_ALLOC       SG_DEVGEN_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_DEVGEN_ERROR_UNKNOWN_VERSION SG_DEVGEN_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_DEVGEN_ERROR_UNKNOWN_OPCODE  SG_DEVGEN_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_DEVGEN_ERROR_UNSUPPORTED_OPCODE      SG_DEVGEN_STATUS(SG_ERROR_UNSUPPORTED_OPCODE)
#define SG_DEVGEN_ERROR_NO_PATH_SPEC    SG_DEVGEN_STATUS(SG_ERROR_NO_PATH_SPEC)
#define SG_DEVGEN_ERROR_NO_HANDLE    SG_DEVGEN_STATUS(SG_ERROR_NO_HANDLE)
#define SG_DEVGEN_ERROR_REG_ACCESS      SG_EDGE_DEVICE_STATUS(SG_ERROR_REG_ACCESS)
#define SG_DEVGEN_ERROR_RAW_REG_ACCESS  SG_EDGE_DEVICE_STATUS(SG_ERROR_RAW_REG_ACCESS)
#define SG_DEVGEN_ERROR_CREATE_RESOURCE_DATABASE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_CREATE_RESOURCE_DATABASE)
#define SG_DEVGEN_ERROR_DELETE_RESOURCE_DATABASE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_DELETE_RESOURCE_DATABASE)
#define SG_DEVGEN_ERROR_ALLOCATE_RESOURCE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_ALLOCATE_RESOURCE)
#define SG_DEVGEN_ERROR_FREE_RESOURCE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_FREE_RESOURCE)
#define SG_DEVGEN_ERROR_GET_SG_DEV      SG_DEVGEN_STATUS(0x1 << SG_OBJ_ERROR_SHIFT)
#define SG_DEVGEN_ERROR_MAKE_SW_SPC     SG_DEVGEN_STATUS(0x2 << SG_OBJ_ERROR_SHIFT)
#define SG_DEVGEN_ERROR_GET_DEVDEP_OBJ  SG_DEVGEN_STATUS(0x3 << SG_OBJ_ERROR_SHIFT)
#define SG_DEVGEN_ERROR_DEVDEP_INIT     SG_DEVGEN_STATUS(0x4 << SG_OBJ_ERROR_SHIFT)
#define SG_DEVGEN_ERROR_CONN_MAKE       SG_DEVGEN_STATUS(0x5 << SG_OBJ_ERROR_SHIFT)
#define SG_DEVGEN_ERROR_CONN_REMOVE     SG_DEVGEN_STATUS(0x6 << SG_OBJ_ERROR_SHIFT)
#define SG_DEVGEN_ERROR_NEED_CONN       SG_DEVGEN_STATUS(0x7 << SG_OBJ_ERROR_SHIFT)
#define SG_DEVGEN_ERROR_DEVGEN_INIT     SG_DEVGEN_STATUS(0x8 << SG_OBJ_ERROR_SHIFT)
#define SG_DEVGEN_ERROR_GET_PORT_STATE  SG_DEVGEN_STATUS(0x9 << SG_OBJ_ERROR_SHIFT)
#define SG_DEVGEN_ERROR_GET_LINK_STATE  SG_DEVGEN_STATUS(0xA << SG_OBJ_ERROR_SHIFT)

/* Event Object error codes */
#define SG_EVENT_ERROR_MEM_ALLOC        SG_EVENT_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_EVENT_ERROR_UNKNOWN_VERSION  SG_EVENT_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_EVENT_ERROR_UNKNOWN_OPCODE   SG_EVENT_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_EVENT_ERROR_REG_ACCESS       SG_EVENT_STATUS(SG_ERROR_REG_ACCESS)
#define SG_EVENT_ERROR_NO_HANDLE        SG_EVENT_STATUS(SG_ERROR_NO_HANDLE)SG_ERROR
#define SG_EVENT_ERROR_NO_PATH_SPEC     SG_EVENT_STATUS(SG_ERROR_NO_PATH_SPEC)
#define SG_EVENT_ERROR_BAD_PECSEC       SG_EVENT_STATUS(SG_ERROR_BAD_PECSEC)
#define SG_EVENT_ERROR_GET_SG_DEV       SG_EVENT_STATUS(0x1 << SG_OBJ_ERROR_SHIFT)
#define SG_EVENT_ERROR_ALLOCATE_RESOURCE SG_EVENT_STATUS(SG_ERROR_ALLOCATE_RESOURCE)
#define SG_EVENT_ERROR_SGDEV_CONFLICT   SG_EVENT_STATUS(0x2 << SG_OBJ_ERROR_SHIFT)
#define SG_EVENT_ERROR_PARAM_CONFLICT   SG_EVENT_STATUS(0x3 << SG_OBJ_ERROR_SHIFT)
/* BandWidth Object error codes */
#define SG_BW_ERROR_MEM_ALLOC           SG_BW_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_BW_ERROR_UNKNOWN_VERSION     SG_BW_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_BW_ERROR_UNKNOWN_OPCODE      SG_BW_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_BW_ERROR_REG_ACCESS          SG_BW_STATUS(SG_ERROR_REG_ACCESS)
/* MultiCast Object error codes */
#define SG_MCAST_ERROR_MEM_ALLOC        SG_MCAST_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_MCAST_ERROR_UNKNOWN_VERSION  SG_MCAST_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_MCAST_ERROR_UNKNOWN_OPCODE   SG_MCAST_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_MCAST_ERROR_REG_ACCESS       SG_MCAST_STATUS(SG_ERROR_REG_ACCESS)
#define SG_MCAST_ERROR_WRONG_PARAM      SG_MCAST_STATUS(SG_ERROR_WRONG_PARAM)
#define SG_MCAST_ERROR_ALLOCATE_RESOURCE SG_MCAST_STATUS(SG_ERROR_ALLOCATE_RESOURCE)
#define SG_MCAST_ERROR_FREE_RESOURCE    SG_MCAST_STATUS(SG_ERROR_FREE_RESOURCE)
#define SG_MCAST_ERROR_SGF_FAILED       SG_MCAST_STATUS(0x1 << SG_OBJ_ERROR_SHIFT)
#define SG_MCAST_ERROR_NO_GROUP         SG_MCAST_STATUS(0x2 << SG_OBJ_ERROR_SHIFT)

/* SW generated Frame Object error codes */
#define SG_SGF_ERROR_MEM_ALLOC          SG_SGF_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_SGF_ERROR_UNKNOWN_VERSION    SG_SGF_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_SGF_ERROR_UNKNOWN_OPCODE     SG_SGF_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_SGF_ERROR_REG_ACCESS         SG_SGF_STATUS(SG_ERROR_REG_ACCESS)
#define SG_SGF_ERROR_BAD_RESP_BUFF      SG_SGF_STATUS(SG_ERROR_BAD_RESPONSE_BUFFER)
#define SG_SGF_ERROR_BAD_SRC_CONNECTION SG_SGF_STATUS(SG_ERROR_BAD_SRC_CONNECTION)
#define SG_SGF_ERROR_SGF_NOT_SENT       SG_SGF_UNIT_STATUS(SG_ERROR_SGF_NOT_SENT)
#define SG_SGF_ERROR_TIMEOUT            SG_SGF_UNIT_STATUS(SG_ERROR_SGF_TIMEOUT)
#define SG_SGF_ERROR_BW_UNAVAIL         SG_SGF_UNIT_STATUS(SG_ERROR_SGF_BW_UNAVAIL)
#define SG_SGF_ERROR_GROUP_UNAVAIL      SG_SGF_UNIT_STATUS(SG_ERROR_SGF_GROUP_UNAVAIL)
#define SG_SGF_ERROR_PORT_FAIL          SG_SGF_UNIT_STATUS(SG_ERROR_SGF_PORT_FAIL)
#define SG_SGF_ERROR_BAD_NODE_FUNC      SG_SGF_STATUS(SG_ERROR_SGF_BAD_NODE_FUNC)

/* Semaphore Object error codes */
#define SG_SEM_ERROR_MEM_ALLOC          SG_SEM_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_SEM_ERROR_UNKNOWN_VERSION    SG_SEM_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_SEM_ERROR_UNKNOWN_OPCODE     SG_SEM_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_SEM_ERROR_REG_ACCESS         SG_SEM_STATUS(SG_ERROR_REG_ACCESS)
/* SGT Object error codes */
#define SG_SGT_ERROR_MEM_ALLOC          SG_SGT_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_SGT_ERROR_UNKNOWN_VERSION    SG_SGT_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_SGT_ERROR_UNKNOWN_OPCODE     SG_SGT_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_SGT_ERROR_REG_ACCESS         SG_SGT_STATUS(SG_ERROR_REG_ACCESS)
/* EDGE Object error codes */
#define SG_EDGE_DEVICE_ERROR_INIT_DEVICE SG_EDGE_DEVICE_STATUS(SG_ERROR_INIT_DEVICE)
#define SG_EDGE_DEVICE_ERROR_MEM_ALLOC  SG_EDGE_DEVICE_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_EDGE_DEVICE_ERROR_UNKNOWN_VERSION \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_EDGE_DEVICE_ERROR_UNKNOWN_OPCODE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_EDGE_DEVICE_ERROR_REG_ACCESS \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_REG_ACCESS)
#define SG_EDGE_DEVICE_ERROR_CREATE_RESOURCE_DATABASE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_CREATE_RESOURCE_DATABASE)
#define SG_EDGE_DEVICE_ERROR_DELETE_RESOURCE_DATABASE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_DELETE_RESOURCE_DATABASE)
#define SG_EDGE_DEVICE_ERROR_ALLOCATE_RESOURCE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_ALLOCATE_RESOURCE)
#define SG_EDGE_DEVICE_ERROR_FREE_RESOURCE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_FREE_RESOURCE)
#define SG_EDGE_DEVICE_ERROR_BAD_PATH \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_BAD_PATH)
#define SG_EDGE_DEVICE_ERROR_NO_HANDLE \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_NO_HANDLE)
#define SG_EDGE_DEVICE_ERROR_NO_PATH_SPEC \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_NO_PATH_SPEC)
#define SG_EDGE_DEVICE_ERROR_BUSY_TIMEOUT \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_BUSY_TIMEOUT)
#define SG_EDGE_DEVICE_ERROR_WRONG_PARAM \
                SG_EDGE_DEVICE_STATUS(SG_ERROR_WRONG_PARAM)

/* Switch Object error codes */
#define SG_SWITCH_DEVICE_ERROR_MEM_ALLOC SG_SWITCH_DEVICE_STATUS(SG_ERROR_MEM_ALLOC)
#define SG_SWITCH_DEVICE_ERROR_UNKNOWN_VERSION  \
                SG_SWITCH_DEVICE_STATUS(SG_ERROR_UNKNOWN_VERSION)
#define SG_SWITCH_DEVICE_ERROR_UNKNOWN_OPCODE   \
                SG_SWITCH_DEVICE_STATUS(SG_ERROR_UNKNOWN_OPCODE)
#define SG_SWITCH_DEVICE_ERROR_REG_ACCESS \
                SG_SWITCH_DEVICE_STATUS(SG_ERROR_REG_ACCESS)
#define SG_SWITCH_DEVICE_ERROR_CREATE_RESOURCE_DATABASE \
                SG_SWITCH_DEVICE_STATUS(SG_ERROR_CREATE_RESOURCE_DATABASE)
#define SG_SWITCH_DEVICE_ERROR_DELETE_RESOURCE_DATABASE \
                SG_SWITCH_DEVICE_STATUS(SG_ERROR_DELETE_RESOURCE_DATABASE)
#define SG_SWITCH_DEVICE_ERROR_ALLOCATE_RESOURCE \
                SG_SWITCH_DEVICE_STATUS(SG_ERROR_ALLOCATE_RESOURCE)
#define SG_SWITCH_DEVICE_ERROR_FREE_RESOURCE \
                SG_SWITCH_DEVICE_STATUS(SG_ERROR_FREE_RESOURCE)


/* 
 * Connection-related data structures
 */
/* unspecified input or output port number */
#define SG_INVALID_PORT_NUMBER 0xFFFF   /* Can't be 0->7 */
#define SG_INVALID_FID 0xFFFFFFFF       /* valid FID's lower 2 bits == {00} */



/*
 * opcodes
 */
/* Common to all        */

#define SG_GET_INFO     0x1
#define SG_SET_INFO     0x2
#define SG_NO_FLAGS     0x0

/* Fabric Object Opcodes */
#define SG_FABRIC_DISCOVER        0x10
#define SG_FABRIC_RESET           0x20
#define SG_FABRIC_INIT            0x30
#define SG_FABRIC_REMOVE_ALL      0x40
#define SG_FABRIC_REMOVE_FAB_NODE 0x50
#define SG_FABRIC_ADD_FAB_NODE    0x60
#define SG_FABRIC_SCAN_NODE       0x70
#define SG_FABRIC_COMMIT_PENDING  0x80

/* Fabric opctl flags */
#define SG_FABRIC_LOCAL_NODE         0x01
#define SG_FABRIC_USE_IMMEDIATE_PORT 0x02
#define SG_FABRIC_USE_IMMEDIATE_FID  0x04
#define SG_FABRIC_NO_PARENT_DEFINED  SG_FABRIC_USE_IMMEDIATE_FID
#define SG_FABRIC_DONT_SCAN          0x08
#define SG_FABRIC_KEEP_LOCAL_NODE 0x10
#define SG_FABRIC_REMOVE_ADD_PENDING_ONLY 0x20
#define SG_FABRIC_FLAGS_REMOVE_SRC_CONN 0x10
#define SG_FABRIC_FLAGS_REMOVE_DST_CONN 0x20
/* #define SG_FABRIC_FLAGS_PENDING         0x010000 */
#define SG_FABRIC_FLAGS_ADD_PENDING     0x020000
#define SG_FABRIC_FLAGS_REMOVE_PENDING  0x040000
#define SG_FABRIC_FLAGS_PENDING_MASK    0x0E0000 /* rsv bit 19 as well */

/* Graph Object Opcodes */
#define SG_GRAPH_GET_DATA       0x10
#define SG_GRAPH_SET_DATA       0x20
#define SG_GRAPH_ADD_NODE       0x30
#define SG_GRAPH_REMOVE_NODE    0x40
#define SG_GRAPH_FIND_FID       0x50
#define SG_GRAPH_ADD_ADJACENCY  SG_GRAPH_ADD_NODE
#define SG_GRAPH_ADD_ADJ        SG_GRAPH_ADD_NODE
#define SG_GRAPH_GET_PORT_PATH  0x60
#define SG_GRAPH_GET_NODE       0x70
#define SG_GRAPH_GET_PATH       0x80
#define SG_GRAPH_GET_PATH_LIST  0x90
#define SG_GRAPH_INIT           0xA0
#define SG_GRAPH_GET_SG_DEV     0xB0
#define SG_GRAPH_GET_NEXT_SG_DEV 0xC0
#define SG_GRAPH_GET_LOCAL_FID  0xD0
#define SG_GRAPH_GET_NEXT_NODE  0xE0
#define SG_GRAPH_COMMIT_PENDING 0xF0
#define SG_GRAPH_BUILD_PATHS    0x100
#define SG_GRAPH_GET_PATH_EXISTENCE 0x110
#define SG_GRAPH_DESTROY_PATHS  0x120
#define SG_GRAPH_GET_STATE_STAMP 0x130
#define SG_GRAPH_REMOVE_PATH    0x140

/* Graph return status values */
#define SG_GRAPH_FOUND_FID      0x01
#define SG_GRAPH_FOUND_PATH     0x02

/* Edge/switch type flag for ADD_NODE and ADD_ADJ */
#define SG_GRAPH_EDGE_NODE      0x01
#define SG_GRAPH_SWITCH_NODE    0x02

/* part of graph_opctl flags *AND* state in graph's component_t */
/* #define SG_GRAPH_STATE_PENDING         SG_FABRIC_FLAGS_PENDING */
#define SG_GRAPH_FLAGS_ADD_PENDING     SG_FABRIC_FLAGS_ADD_PENDING
#define SG_GRAPH_FLAGS_REMOVE_PENDING  SG_FABRIC_FLAGS_REMOVE_PENDING
#define SG_GRAPH_FLAGS_PENDING_MASK    SG_FABRIC_FLAGS_PENDING_MASK
#define SG_GRAPH_STATE_ADD_PENDING     SG_GRAPH_FLAGS_ADD_PENDING
#define SG_GRAPH_STATE_REMOVE_PENDING  SG_GRAPH_FLAGS_REMOVE_PENDING
#define SG_GRAPH_STATE_PENDING_MASK    SG_GRAPH_FLAGS_PENDING_MASK

/* Connection Object Opcodes    */
#define SG_CONN_MAKE            0x10    /* alloc rsrcs, setup a connection  */
#define SG_CONN_REMOVE          0x20    /* free rsrcs, remove a connection  */
#define SG_CONN_GET_RESOURCES   0x30    /* alloc rsrcs for path btwn 2 FIDs */
#define SG_CONN_SET_RESOURCES   0x40    /* set prev. alloc rsrcs for a path */
#define SG_CONN_FREE_RESOURCES  0x50    /* free up rsrcs for a connection   */
#define SG_CONN_GET_NEXT_CONN   0x60    /* get active connection list       */
#define SG_CONN_INIT            0xA0
#define SG_CONN_GET_DATA        0xB0
#define SG_CONN_SET_DATA        0xC0
/* Connection return status values */
#define SG_CONN_MADE            0x01
/* conn_opctl flags */
#define SG_CONN_LOCAL_TO_LOCAL  0x01
#define SG_CONN_WRITE_EVENT_MSG 0x08
/* status */
#define SG_CONN_NO_MORE_CONNS   0x10

/* Device Object Opcodes        */
#define SG_DEVGEN_INIT_DEVICE    0x10   /* init data structs, device        */
#define SG_DEVGEN_REMOVE_DEVICE  0x20   /* remove data structs, quiesc.     */
#define SG_DEVGEN_GET_PORT_STATE 0x30   /* get working port num on device   */
#define SG_DEVGEN_GET_LINK_STATE 0x40
#define SG_DEVGEN_GET_RESOURCES  0x50   /* get pte, ste, src, dst ch rsrc's */
#define SG_DEVGEN_SET_RESOURCES  0x60   /* set prev. allocated resources    */
#define SG_DEVGEN_FREE_RESOURCES 0x70   /* free up prev. alloc'd resources  */
#define SG_DEVGEN_REG_ACCESS     0x80   /* elp-based register access api    */
#define SG_DEVGEN_RAW_REG_ACCESS 0x90   /* non-elp-based reg. access api    */
#define SG_DEVGEN_MAKE_CONN      0xA0   /* device-level make connection     */
#define SG_DEVGEN_REMOVE_CONN    0xB0
#define SG_DEVGEN_GET_CONN_RESOURCES 0xC0
#define SG_DEVGEN_SET_CONN_RESOURCES 0xD0
#define SG_DEVGEN_ALLOC_DST_CH	 0xE0

#define SG_DEVGEN_SET_EMB_BASE          0xF0
#define SG_DEVGEN_SETUP_EMU             0x100
#define SG_DEVGEN_SETUP_EVENT_CHIP      0x110
#define SG_DEVGEN_SETUP_EVENT_DST       0x120
#define SG_DEVGEN_SETUP_EVENT_SIGNAL    0x130
#define SG_DEVGEN_GET_TURN_MATCH        0x160
#define SG_DEVGEN_SET_TURN_MATCH        0x170
#define SG_DEVGEN_MAKE_MCAST            0x180
#define SG_DEVGEN_REMOVE_MCAST          0x190

/* Device return status values */
#define SG_DEVGEN_PORT_ACTIVE   0x01
#define SG_DEVGEN_PORT_INACTIVE 0x02
#define SG_DEVGEN_NO_MORE_PORTS 0x03
#define SG_DEVGEN_PORT_SYNCHED  0x04
#define SG_DEVGEN_LINK_ACTIVE   0x11
#define SG_DEVGEN_LINK_INACTIVE 0x12
#define SG_DEVGEN_NO_MORE_LINKS 0x13
#define SG_DEVGEN_LINK_SYNCHED  0x14
#define SG_DEVGEN_NO_TURN_MATCH 0x15

/* Device opctl flags */
#define SG_DEVGEN_LOCAL_NODE    0x01
/* 
 * reg_access opctl flag bits
 * note: must be mutually exclusive
 */ 
#define SG_DEVGEN_ACCESS_READ   0x01
#define SG_DEVGEN_ACCESS_WRITE  0x02
#define SG_DEVGEN_ACCESS_TYPE   (SG_DEVGEN_ACCESS_READ |  SG_DEVGEN_ACCESS_WRITE)

/* 
 * raw_reg_access opctl flag bits
 * note: must be mutually exclusive
 */ 
#define SG_DEVGEN_RAW_ACCESS_READ       (0x01 << 16)
#define SG_DEVGEN_RAW_ACCESS_WRITE      (0x02 << 16)
#define SG_DEVGEN_RAW_ACCESS_TYPE       (SG_DEVGEN_RAW_ACCESS_READ | \
                                         SG_DEVGEN_RAW_ACCESS_WRITE)
#define SG_DEVGEN_RAW_ACCESS_SIZE (0x07) /* 1, 2, or 4 */

/* device dependent opcodes */
#define SG_DEVDEP_MODULE_INIT           0x05    /* init devdep sw module */
#define SG_DEVDEP_INIT                  0x10
/* #define SG_DEVDEP_INIT_SW_SPC                0x20 */
#define SG_DEVDEP_CREATE_RESOURCE_DATABASE 0x30
#define SG_DEVDEP_DELETE_RESOURCE_DATABASE 0x40
#define SG_DEVDEP_GET_RESOURCES         0x50    /* get pte, ste, src, dst ch rsrc's */
#define SG_DEVDEP_SET_RESOURCES         0x60    /* set prev. allocated resources    */
#define SG_DEVDEP_FREE_RESOURCES        0x70    /* free up prev. alloc'd resources  */
#define SG_DEVDEP_RAW_REG_ACCESS        0x90    /* non-elp-based reg. access api    */
#define SG_DEVDEP_MAKE_CONN             0xA0    /* device-dep. level make connect.  */
#define SG_DEVDEP_REMOVE_CONN           0xB0
#define SG_DEVDEP_GET_CONN_RESOURCES    0xC0
#define SG_DEVDEP_SET_CONN_RESOURCES    0xD0
#define SG_DEVDEP_REMOVE                0xE0    /* opposite of DEVDEP_init */
#define SG_DEVDEP_SET_EMB_BASE          0xF0
#define SG_DEVDEP_SETUP_EMU             0x100
#define SG_DEVDEP_SETUP_EVENT_CHIP      0x110
#define SG_DEVDEP_SETUP_EVENT_DST       0x120
#define SG_DEVDEP_SETUP_EVENT_SIGNAL    0x130
#define SG_DEVDEP_HANDLE_EVENT          0x140
#define SG_DEVDEP_GET_PECSEC_INFO       0x150
#define SG_DEVDEP_PCI_CONFIG_ACCESS     0x160
#define SG_DEVDEP_PCI_IO_ACCESS         0x170
#define SG_DEVDEP_MAKE_MCAST            0x180
#define SG_DEVDEP_REMOVE_MCAST          0x190
#define SG_DEVDEP_WRITE_SGF_FRAME       0x1A0
#define SG_DEVDEP_SEND_SGF              0x1B0
#define SG_DEVDEP_SGF_SET_RESP_BUF      0x1C0
#define SG_DEVDEP_GET_EMU_OFFSET	0x1D0

/* Devdep unique return values */
#define SG_DEVDEP_VALID_EVENT_WITH_NO_STATUS_BIT 0xD0D0D0D0

/* Bandwidth Reservation Object Opcodes */
#define SG_BW_RESERVE                   0x10
#define SG_BW_FREE                      0x20
/* Bandwidth Reservation Object Flags */
#define SG_BW_FLAGS_RESPONSE_REQ       SG_SGF_FLAGS_RESPONSE_REQ /* 0x10 */

/* SGF Object Opcodes           */
#define SG_SGF_ADDRT_WRT                0x10
#define SG_SGF_PATHRT_WRT               0x20
#define SG_SGF_MCAST_WRT                0x30
#define SG_SGF_WRT_ACK                  0x40
#define SG_SGF_MCAST_WRT_ACK            0x50
#define SG_SGF_EVENT_NOTF               0x60
#define SG_SGF_PATH_EVENT_NOTF          0x70
#define SG_SGF_ADDRT_BURST_RD_REQ       0x80
#define SG_SGF_ADDRT_BMASK_DW_RD_REQ    0x90
#define SG_SGF_ADDRT_BMASK_QW_RD_REQ    0xA0
#define SG_SGF_PATHRT_BURST_RD_REQ      0xB0
#define SG_SGF_PATHRT_BMASK_RD_REQ      0xC0
#define SG_SGF_RD_MOD_WRT               0xD0
#define SG_SGF_RD_COMPLETION            0xE0
#define SG_SGF_PROV_PATHRT_WRT          0xF0
#define SG_SGF_PROV_BWRESV_REQ          0x100
#define SG_SGF_PROV_BWRESP_REQ          0x110
#define SG_SGF_SPEC_LINK_SYNC           0x120
#define SG_SGF_SPEC_I_AM_YOU_ARE        0x130
#define SG_SGF_SPEC_SET_STATE           0x140
#define SG_SGF_SPEC_CHNG_THREAD         0x150
#define SG_SGF_SPEC_COS_CREDIT          0x160
#define SG_SGF_SPEC_TURN_CREDIT         0x170
#define SG_SGF_SET_RESP_BUF             0x180



/* SGF Object Frame Field Enums */
/* link overhead */
typedef
enum
{
     SG_EXTERNAL_OVERHEAD       = 0,
     SG_INT_OH       = 1
}SG_SGF_FrameOverhead;

/* Frame Operation */
typedef
enum
{
     SG_READ_OP                 = 0,
     SG_WRITE_ACK_OP            = 1,
     SG_COMP_OP                 = 2,
     SG_COMP_OP_W_ERR           = 3,
     SG_WRITE_OP                = 4,
     SG_WRITE_W_ERR_OP          = 5,
     SG_WRITE_W_ACK_OP          = 6,
     SG_WRITE_W_ACK_W_ERR_OP    = 7,
     SG_BW_RESP_OP              = 5,
     SG_BW_REQ_OP               = 7
}SG_SGF_FrameOperation;

/* CoS */
typedef
enum
{
     SG_ASYNC                   = 0,
     SG_ISOCH                   = 1,
     SG_HP_ASYNC                = 2,
     SG_MCAST                   = 3,
     SG_ADDRT                   = 4,
     SG_HP_ISOCH                = 5,
     SG_PROV                    = 6,
     SG_SPEC                    = 7
}SG_SGF_COSType;


/* special frame behaviors */
typedef
enum
{
     SG_CALL                    = 0,
     SG_ACK                     = 1,
     SG_REPLY                   = 2,
     SG_LINKED                  = 3,
     SG_YOU_ARE                 = 4,
     SG_I_AM                    = 5,
     SG_SET_STATE               = 6,
     SG_COS_SET_CREDIT          = 8,
     SG_TURN_SET_CREDIT         = 9,
     SG_COS_UPDATE_CREDIT       = 10,
     SG_TURN_UPDATE_CREDIT      = 11,
     SG_CHANGE_THREAD           = 14
}SG_SGF_SpecBehavior;


/** SW generated frame definitions **/
/* SGF Object Secondary Op. enum */
typedef
enum
{
     SG_SGF_JOIN_ALLOCATE           = 0,
     SG_SGF_EXIT_RESTORE            = 1,
     SG_SGF_TEAR_DOWN               = 2,
}
SG_SGF_BW_Sec_Op;

/* SGF CoS Credit struct */
typedef
struct _sg_sgf_cos_cred
{
     U8   ARC;          /* async req */
     U8   AWCC;         /* async write/completion */
     U8   IRC;          /* isoch req */
     U8   IWCC;         /* isoch write/completion */
     U8   HPARC;        /* HP async req */
     U8   HPAWCC;       /* HP async write/completion */
     U8   MCAST;        /* multicast write */
     U8   ARRC;         /* address routed req */
     U8   ARWC;         /* address routed write */
     U8   HPIRC;        /* HP isoch req */
     U8   HPIWCC;       /* HP isoch write/completion */
     U8   PRC;          /* provisioning req */
     U8   PWC;          /* provisioning write */
}sg_sgf_cos_cred_t;

/* SGF Turn Crecit struct */
typedef
struct _sg_sgf_turn_cred
{
     U8   T0RC;         /* turn 0 req */
     U8   T0WCC;        /* turn 0 write/completion */
     U8   T1RC;         /* turn 1 req */
     U8   T1WCC;        /* turn 1 write/completion */
     U8   T2RC;         /* turn 2 req */
     U8   T2WCC;        /* turn 2 write/completion */
     U8   T3RC;         /* turn 3 req */
     U8   T3WCC;        /* turn 3 write/completion */
     U8   T4RC;         /* turn 4 req */
     U8   T4WCC;        /* turn 4 write/completion */
     U8   T5RC;         /* turn 5 req */
     U8   T5WCC;        /* turn 5 write/completion */
     U8   T6RC;         /* turn 6 req */
     U8   T6WCC;        /* turn 6 write/completion */
     U8   T7RC;         /* turn 7 req */
     U8   T7WCC;        /* turn 7 write/completion */
}sg_sgf_turn_cred_t;

#define SGF_BW_RES_ATC_NO_OP  0
#define SG_SGF_EDGE_NODE      0x1
#define SG_SGF_SWITCH_NODE    0x2
#define SG_SGF_ARS 0
#define SG_SGF_NO_ARS 1
#define SG_SGF_TDIS_ENABLED 0
#define SG_SGF_TDIS_DISABLED 1
#define SG_SGF_TEN SG_SGF_TDIS_DISABLED

/* SGF Input flag bits */
#define SG_SGF_FLAGS_RESPONSE_REQ         0x10


/* MultiCast Object Opcodes     */
#define SG_MCAST_MAKE_GROUP        0x10
#define SG_MCAST_REMOVE_GROUP      0x20
#define SG_MCAST_REMOVE_DEV_GROUPS 0x30  /* teardown all mcast groups on an sg_dev_t */

/* MultiCast Object flags applicable to SG_MCAST_MAKE_GROUP opcode */
#define SG_MCAST_FLAGS_USE_GROUP        0x1
#define SG_MCAST_FLAGS_USE_DEST_CHANNEL 0x2
#define SG_MCAST_FLAGS_VIRTUAL_HANDLE   0x4 /* rtnd handle is virtual if set, phys. otherwise */
#define SG_MCAST_FLAGS_SET_PARAMS	0x8
/*indicate whether the sg_mcast_dest_t resp_frame_bus_addr is valid */
#define SG_MCAST_FLAGS_RESPONSE_REQ     SG_SGF_FLAGS_RESPONSE_REQ /* 0x10 */

/* Semaphore Object Opcodes     */
#define SG_SEMAPHORE_GET        0x10
#define SG_SEMAPHORE_FREE       0x20
#define SG_SEMAPHORE_SET        0x30

/* SGT Object Opcodes           */
#define SG_SGT_READ_CNFG        0x10
#define SG_SGT_WRITE_CNFG       0x20
#define SG_SGT_READ_IO          0x30
#define SG_SGT_WRITE_IO         0x40

/*
 * NOTE: not used right now....
 */
/* Table Object Opcodes         */
#define SG_Table_Create         0x10
#define SG_Table_Create_Mult    0x20
#define SG_Table_Get_Next_Rmap  0x30
#define SG_Table_Destroy        0x40
#define SG_Table_Destroy_Mult   0x50
#define SG_Table_Alloc_Entry    0x60
#define SG_Table_Free_Entry     0x70
#define SG_Table_Get_Entry      0x80
#define SG_Table_Dump           0x90

/* Event Object Opcodes */
#define SG_EVENT_ALLOC_EPT_ENTRY        0x11
#define SG_EVENT_DEALLOC_EPT_ENTRY      0x12
#define SG_EVENT_SET_EPT_ENTRY          0x13
/* flags definitions for Event Object Opcodes */
/* allocation-related opcode flags */
#define SG_EVENT_EPT_ENTRY_SHAREABLE            0x00000100
#define SG_EVENT_GET_PATH                       0x00000200
#define SG_EVENT_EPT_ENTRY_SET                  0x00000400


/* Event flags          */
/* -- setup flags --    */
#define SG_EVENT_FLAGS_CLEAR_BEFORE_SET         0x00000001
#define SG_EVENT_FLAGS_ENABLE_EVENT             0x00000002
#define SG_EVENT_FLAGS_DISABLE_EVENT            0x00000004
#define SG_EVENT_FLAGS_GET_PATH                 0x00000008
#define SG_EVENT_FLAGS_MAKE_CONN                SG_EVENT_FLAGS_GET_PATH
#define SG_EVENT_FLAGS_SEND_CONTINUOUS          0x00000010 /* send event on every occurrence */
#define SG_EVENT_FLAGS_SEND_ONCE                0x00000020 /* send event on first occurrence only */
#define SG_EVENT_FLAGS_LOCAL_DST                0x00000040 /* send event to remote node */
#define SG_EVENT_FLAGS_REMOTE_DST               0x00000080 /* keep event in local node  */
#define SG_EVENT_FLAGS_ENABLE_TABLE             0x00001000
#define SG_EVENT_FLAGS_DISABLE_TABLE            0x00002000
#define SG_EVENT_FLAGS_SETUP_TABLES             0x00004000
/* event-handling flags */
#define SG_EVENT_FLAGS_CLEAR_BEFORE_CALLBACK    0x00010000
#define SG_EVENT_FLAGS_DONT_CLEAR               0x00020000
#define SG_EVENT_FLAGS_CLEAR_AFTER_CALLBACK     0x00040000

/* Event PEC (Primary Event Code) definitions */
#define SG_EVENT_PEC_WR_ACK     0x00
#define SG_EVENT_PEC_WR_MSG     0x01
#define SG_EVENT_PEC_SIG_ASSERT 0x02
#define SG_EVENT_PEC_SIG_DEASSERT 0x03
#define SG_EVENT_PEC_LINK       0x04
#define SG_EVENT_PEC_PORT       0x05
#define SG_EVENT_PEC_ROUTING    0x06
#define SG_EVENT_PEC_MCAST_ERR  0x07
#define SG_EVENT_PEC_SGF_DONE   0x08
#define SG_EVENT_PEC_OVERRUN    0x09
#define SG_EVENT_PEC_SYS_ERR    0x0A
#define SG_EVENT_PEC_PCI_STATUS 0x0B
#define SG_EVENT_PEC_PATH_INVAL 0x1F

#define SG_EVENT_PEC_MASK       0x0000001F
#define SG_EVENT_SEC_MASK       0x0000FFFC
#define SG_EVENT_SEC_SHIFT	2

#define SG_EVENT_LINK_SEC_MAX 9
#define SG_EVENT_LINK_SEC_SHIFT 9
#define SG_EVENT_LINK_SEC_DOWN              0
#define SG_EVENT_LINK_SEC_FRAGILE           1
#define SG_EVENT_LINK_SEC_UP                2
#define SG_EVENT_LINK_SEC_CRC_CNTR_WRAP     3
#define SG_EVENT_LINK_SEC_8B10B_CNTR_WRAP   4
#define SG_EVENT_LINK_SEC_FRAME_CNTR_WRAP   6
#define SG_EVENT_LINK_SEC_LINE_CNTR_WRAP    7
#define SG_EVENT_LINK_SEC_MT_LINE_CNTR_WRAP 8
#define SG_EVENT_LINK_LINK_NUM_SHIFT 9
#define SG_EVENT_PORT_SEC_MAX 1
#define SG_EVENT_PORT_SEC_SHIFT 10
#define SG_EVENT_PORT_SEC_DOWN              0
#define SG_EVENT_PORT_PORT_NUM_SHIFT 10
#define SG_EVENT_ROUTING_SEC_MAX 4
#define SG_EVENT_SYS_ERR_SEC_MAX 7
#define SG_EVENT_PCI_STATUS_SEC_MAX 8

#define SG_SOFT_LOCAL_FID 0xDB6DB000





/* Function pointer typedef's for easier decl's in structures,
 * function prototypes, function decls
 */
typedef void (*sg_get_devdep_object_t)(sg_devdep_object_t*, sg_spc_hdr_t*);

/* defines for instance flags field */
/* used for workarounds to problems present in v0 silicon */
#define SG_INST_V0_PRES 1  /* version 0 silicon is present in the fabric instance */
#define SG_INST_V1_PRES 2  /* version 1 silicon is present in the fabric instance */
#define SG_INST_SOFT_LOCAL_FID 4 /* used when local leaf fid is not initialized */

#define SG_RESCAN_FLAG_RESCAN    1
#define SG_RESCAN_FLAG_EDGE_NODE 2

/*
 * Object opcode-specific request structs
 */
#define SG_GRAPH_HASH_TABLE_SIZE 64
#define SG_NUM_MAX_PEC_CODES     32
typedef struct _sg_instance {
     sg_get_devdep_object_t get_devdep_object;
     U32        graph_state_stamp;
     sg_pcp_t*  hash_table[SG_GRAPH_HASH_TABLE_SIZE];
     sg_fid_t   local_fid;
     sg_dev_t*  local_sg_dev; /* for fast (non-fid-based) lookup */
     void*      local_devdep; /* void ptr for local-fid to hang driver-entry stuff */
     U32        mcast_max_groups;
     sg_rmap_t *mcast_rmap;
     U32        flags;
     U32        rescan_flag;
     U32        add_fab_node_invoked;
} sg_instance_t;    
     
typedef sg_instance_t* (*sg_driver_entry_t)(void* opctl,sg_get_devdep_object_t);

/****************************************
 *                                      *
 * SG_device-specific structs           *
 *                                      *
 ****************************************/

typedef struct _pec_sec_pair_t {
     U16 pec;
     U16 sec;
} sg_pec_sec_pair_t;

/* A common_event struct used by numerous event setup functions. */
typedef struct _common_event_setup {
     void*    event_param;        /* OS driver dependant */ 
     sg_fid_t src_fid;
     sg_fid_t dst_fid;
     U32      turn_path;
     U8       CoS;
     U8       emu;
     U16      ept_index;
     U16      flags;
     U16      rsvd;
} sg_common_event_setup_t;

typedef struct _commit_pending {
     U32       num_nodes;
     sg_fid_t* fids;
} sg_commit_pending_t;

/* Generic, StarProtocol architecture-based, device-level opctl's */
typedef struct _sg_dev_opctl {
     U32 version;
     U32 flags;
     sg_instance_t *instance;
     sg_dev_t*     sg_dev;
     union {
          struct _init_dev {
               U32      devdep_spc_offset;
          } init_dev;
          struct _get_port_state {
               sg_fid_t fid;
               U32      port_num;
               U32      port_state;         /* active, !active */
          } get_port_state;
          struct _get_link_state {
               sg_fid_t fid;
               U32      link_num;
               U32      link_state;         /* active, !active */
          } get_link_state;
          struct _dev_conn {                /* All connection-related fcns use path_spec */
               sg_path_spec_t* path_spec;
          } dev_conn;
          struct _reg_access {
               void* data;
               /* TODO: change to sw_elpindex */
               U32   elpid;
               U32   reg_offset;
               U16   table_entry;
               U16   data_byte_size;
               U32   flags;                 /* RD-OP; WR-OP; other flags/tags */
          } reg_access;
          struct _raw_reg_access {
               void* data;
               U32   reg_offset;
               U32   num_regs;
               U32   type;      /* RD-OP; WR-OP; size:1,2,4 */
          } raw_reg_access;
          struct _set_emb_base {            /* event message buffer base */
               sg_fid_t fid;
               U32      address;
          } set_emb_base;
          struct _setup_emu {               /* event message unit setup */
               sg_fid_t fid;
               U32      address;            /* low 32 bits of the EMB */
               U32      unit;
               U32      size;
          } setup_emu;
          struct _setup_event_chip {        /* chip event setup */
               void*            event_param;        /* OS driver dependant */ 
               sg_fid_t         src_fid;
               sg_fid_t         dst_fid;
               sg_turn_path_t   turn_path;	/* mcast group # if CoS == Multicast */
               U8               CoS;
               U8               emu;
               U16              ept_index;
               U32              flags;
               /* end of common event setup */
               U16      num_pec_sec_pairs;      
               sg_pec_sec_pair_t *pec_sec_pairs;
          } setup_event_chip;
          struct _setup_event_signal {      /* signal event setup */

               void*    event_param;        /* OS driver dependant */ 
               sg_fid_t src_fid;
               sg_fid_t dst_fid;
               U32      turn_path;
               U8       CoS;
               U8       emu;
               U16      ept_index;
               U32      flags;
               /* end of common event setup */
               sg_pec_sec_pair_t pec_sec_pair;
          } setup_event_signal;
          struct _setup_event_dst {         /* event destination setup */
               sg_fid_t fid;
               U32      mask;
          } setup_event_dst;
          struct _event_turn_match {
               sg_fid_t fid;
               void     *event_param;
               U32      turn_path;          
          } event_turn_match;
          struct _handle_event {
               PU32     event_message;
               U32      flags;
          } handle_event;
          struct _get_pecsec_info {
               U32      pecsec;
               PU32     event_status_dwords;
          } get_pecsec_info;
          struct _pci_config_access {
               U32      bus;
               U32      data;
               U8       device;
               U8       function;
               U8       offset;
               U8       size_type;
          } pci_config_access;
          struct _pci_io_access {
               U32      address;
               U32      data;
               U8       size_type;
          } pci_io_access;
          struct _dev_mcast {
               sg_mcast_group_t *mcast_group;
          } dev_mcast;
          struct _sgf_write {
               U8       hdr_size;
               U32      frame_type;
               U32      flags;
               PU32     frame_buff;
          } sgf_write;
          struct _sgf_send {
               U32      frame_type;      /* the type of frame being sent */
               U8       exit_link;       /* the exit link to send frame out */
               U32      flags;           /* input flags */
               S8       gets_response;   /* boolean if frame gets a response */
               PU32     resp_frame_bufp; /* response frame is to be copied to */
          }sgf_send;
          struct _sgf_set_resp_buf {
               PU32     va;
               U64      bus_addr;
          } sgf_set_resp_buf;
	  struct _get_emu_offset {
	       sg_path_spec_t path_spec;
	       U32 emu_num;
	       U32 emu_offset;
	  } get_emu_offset;
     } u0;
} sg_dev_opctl_t;

/* Device-dependent opctl definitions: devdep opctl same as dev opctl */
typedef sg_dev_opctl_t sg_devdep_opctl_t;
typedef sg_dev_opctl_t sg_devgen_opctl_t;

     
/* SG_fabric opctl structs */
typedef struct _sg_fabric_opctl {
     U32 version;
     U32 flags;
     sg_instance_t *instance;
     union {
          struct _discover {
               sg_conn_handle_t conn_handle;
               U32      exit_port; /* On PCI, slot number */
               sg_fid_t fid;
               U32      csr_size;
               U32      devdep_spc_offset;
          } discover;
          struct _scan_node {
               sg_fid_t current_fid;
               sg_fid_t local_fid;
               sg_conn_handle_t current_conn_handle;
               sg_conn_handle_t local_conn_handle;
               U32      exit_port; 
          } scan_node;
          struct _add_fab_node {
               sg_fid_t current_fid;
               sg_fid_t fid;
               U8       current_fid_port_num;
               U32      node_type;      /* edge or switch */
          } add_fab_node;

	  struct _add_fab_node remove_fab_node;

          struct _reset {
               sg_conn_handle_t conn_handle;
               U32      exit_port; /* On PCI, slot number */
               sg_fid_t fid;
          } reset;

	  sg_commit_pending_t commit_pending;

     } u0;
} sg_fabric_opctl_t;

typedef struct _sg_port_path_t {
     sg_fid_t fid;
     S16 exit_port;
     S16 input_port;
} sg_port_path_t;

typedef struct _sg_graph_opctl {
     U32 version;
     U32 flags;
     sg_instance_t *instance;
     union {
          struct _add_node {
               sg_fid_t current_fid;
               sg_fid_t fid;
               U32      current_fid_port_num;
               U32      node_type;      /* edge or switch */
          } add_node;
          struct _add_node add_adj;

	  struct _add_node remove_node;

          struct _get_node {
               sg_fid_t fid;
               void* node;
          } get_node;

          struct _get_node remove_fid;

          struct _get_dev {
               sg_fid_t fid;
               sg_dev_t* sg_dev;
          } get_dev;
          struct _get_dev get_sg_dev;

          struct _get_local_fid {
               sg_fid_t fid;
          } get_local_fid;

          struct _get_next_sg_dev {
               sg_traverse_t* trv;
               sg_dev_t* sg_dev;
               U32 state_stamp;
          } get_next_sg_dev;

          struct _get_next_node {
               sg_fid_t prev_fid;
               sg_fid_t fid;
               sg_graph_node_t* node;
               U32 state_stamp;
          } get_next_node;

          struct _find_fid {
               sg_fid_t fid;
          } find_fid;

          struct _get_path {
               sg_path_spec_t* path_spec;
          } get_path;

          struct _get_path_list {
               sg_path_spec_t* path_spec;
               sg_turn_path_t* path_list;
               PS32  path_list_entries;
          } get_path_list;

          struct _get_port_path {
               S8 num_entries;
               sg_path_spec_t* path_spec;
               sg_port_path_t port_path[SG_MAX_PATH_LENGTH];
          } get_port_path;

	  sg_commit_pending_t commit_pending;

	  struct _build_paths {
	       sg_fid_t   src_fid;
	       sg_pcp_t** paths;
	       U32        state_stamp;
	  } build_paths;

	  struct _get_path_existence {
	       sg_fid_t dst_fid;
	       sg_pcp_t** paths;
	       sg_turn_path_t path;
	  } get_path_existence;

	  struct _build_paths destroy_paths;

	  struct _get_state_stamp {
	       U32 state_stamp;
	  } get_state_stamp;

	  struct _remove_path {
	       sg_fid_t fid;
	       U32 port_num;
	  } remove_path;

     } u0;
} sg_graph_opctl_t;

typedef struct _sg_conn_opctl {
     U32 version;
     U32 flags;
     sg_instance_t *instance;
     sg_path_spec_t* path_spec;
     union {
          struct _get_next_conn {
               sg_fid_t         fid;
               sg_conn_handle_t prev_conn_handle;
               /* get curr_conn_handle from path spec */
               sg_path_spec_t*  path_spec; 
               U32              state_stamp;
          } get_next_conn;

     } u0;
} sg_conn_opctl_t;

typedef struct _sg_event_opctl {
     U32 version;
     U32 flags;
     sg_instance_t *instance;
     union {
          /* for alloc, dealloc, setting event path table entry; etc. */
          sg_common_event_setup_t setup;
     } u0;
} sg_event_opctl_t;

/* structures used in sg_mcast_opctl_t */
typedef struct _sg_mcast_dest {
     U64        trans_addr;
     sg_fid_t   fid;
     U32        status;
     PU32       resp_frame_bufp;  /* ptr to buf to copy response frame to */
} sg_mcast_dest_t;

typedef U64 sg_mcast_handle_t;

typedef struct _sg_mcast_id_group {
     sg_fid_t   src_fid;
     U32        mcast_group_num;
} sg_mcast_id_group_t;

typedef struct _sg_mcast_spec {
     sg_fid_t           src_fid;
     U32                mcast_group_num;
     U32                member_count;
     sg_mcast_dest_t   *members;
     sg_mcast_handle_t  mcast_handle;
     U16                bandwidth;
     U16                dest_channel;
     U32                flags;
     U64                size;
} sg_mcast_spec_t;

typedef sg_mcast_spec_t sg_mcast_make_group_t;

typedef struct _sg_mcast_opctl {
     U32 version;
     U32 flags;
     sg_instance_t    *instance;
     union {
          sg_mcast_make_group_t make_group;
	  sg_mcast_spec_t mcast_spec; /* same as make_group */
          sg_mcast_id_group_t   id_group;
          struct _remove_dev_groups {
               sg_fid_t       src_fid;
          } remove_dev_groups;
     } u0;
} sg_mcast_opctl_t;


/*
 * software generated frame opctl definitions
 */

/* SGF Unit opctls */
typedef
struct _sg_sgf_prov_bwresv_req
{
     U8             atc;            /* active turn count */
     U8             secondary_op;   /* secondary operation */
     U16            bandwidth;      /* bandwidth requested */
     U32            multicast_group;/* group ID */
     PU32           resp_bufp;      /* response frame buffer */
     sg_fid_t       src_fid;        /* fid of sgf source */
     sg_turn_path_t sgf_path;       /* turn path from src  to dest (turns and tc of frame) */
}sg_sgf_prov_bwresv_req_t;


typedef
struct _sg_sgf_spec_cos_cred
{
     U8                 behavior;   /* the special frame behavior enum'd above */
     sg_sgf_cos_cred_t  *credvalues;/* structure of cos credit values */
     sg_fid_t           src_fid;    /* fid of sgf source */
     U8                 exit_port;  /* the link to send the frame out */
}sg_sgf_spec_cos_cred_t;


typedef
struct _sg_sgf_spec_turn_cred
{
     U8                  behavior;   /* the special frame behavior enum'd above */
     sg_sgf_turn_cred_t  *credvalues;/* structure of turn credit values */
     sg_fid_t            src_fid;    /* fid of sgf source */
     U8                  exit_port;  /* the link to send the frame out */
}sg_sgf_spec_turn_cred_t;

typedef
struct _sg_sgf_spec_iamyouare
{
     U8                  behavior;   /* the special frame behavior enum'd above */
     U8                  node_func;  /* functionality of node */
     U8                  ARS;        /* address routing support */
     U8                  TDIS;       /* traffic disable */
     sg_fid_t            FID;        /* fabric ID */
     sg_fid_t            src_fid;    /* fid of the sgf source */
     U8                  exit_port;  /* the exit link to send the sgf out */
}sg_sgf_spec_iamyouare_t;

typedef 
struct _sg_sgf 
{
     U32 version;
     U32 flags;
     sg_instance_t *instance;
     union {
          sg_sgf_prov_bwresv_req_t       bw_mcast;         
          sg_sgf_spec_iamyouare_t        i_am_you_are;     
          sg_sgf_spec_cos_cred_t         cos_credit;       
          sg_sgf_spec_turn_cred_t        turn_credit;      
     } u0;
} sg_sgf_opctl_t;

typedef struct _bw_spec {
     U16             bandwidth;
     U16             flags;
     sg_turn_path_t  path;
     sg_fid_t        src_fid;
     PU32            resp_frame_bufp;  /* ptr to buf to copy response frame to */
} sg_bw_spec_t;

typedef struct _sg_bw_res_opctl {

     U32 version;
     U32 flags;
     sg_instance_t *instance;
     union { 
          sg_bw_spec_t bw;
     } u0;
} sg_bw_res_opctl_t;



#define SG_REG_ACCESS(Dev_opctl, Elp_id, Offset, Index, Size, Flags, Data, Rtn_status) \
                    (Dev_opctl)->u0.reg_access.elpid = Elp_id; \
                    (Dev_opctl)->u0.reg_access.reg_offset = Offset; \
                    (Dev_opctl)->u0.reg_access.table_entry = Index; \
                    (Dev_opctl)->u0.reg_access.data_byte_size = Size; \
                    (Dev_opctl)->u0.reg_access.flags = Flags; \
                    (Dev_opctl)->u0.reg_access.data = (Data); \
                    SG_devgen(SG_OBJID_DEVGEN, SG_DEVGEN_REG_ACCESS, Dev_opctl, (Rtn_status));

/*
 */
#endif  /* __SGPRIMS_H__ */
