#ifndef __SGPRIMS_H__
#define __SGPRIMS_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: sgprims.h,v $ $Revision: 1.140 $ (StarGen) $Date: 2004/07/02 21:54:47 $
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
     extern char* SG_int2fid(unsigned int fid32);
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
extern U32 sg_debug_flags[];

#define SG_SET_FPL_DEBUG_FLAGS(_flags_) {int ii;for(ii=0;ii<SG_MAX_DEBUG_FLAG;ii++) sg_debug_flags[ii] = _flags_;}

/* level selectable output for fpl */
#ifdef NODEBUG
#define SG_DBG_PRINT(x,y,z)
#else
#define SG_DBG_PRINT(x,y,z) if (sg_debug_flags[x] >= y) {SG_PRINT z;}
#endif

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
#define SG_SUBOBJID_STATUS_MASK ((0xFFFFFFFF) >> SG_OBJID_STATUS_SHIFT)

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
#define SG_DEVDEP_STATUS_ID (SG_OBJID_DEVDEP << SG_OBJID_STATUS_SHIFT)

/* This macro will take any previous object ID off of the status. */
#define SG_LOW_16_BITS(Status) ((Status) & 0x0000FFFF)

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
#define SG_DEVDEP_STATUS(Status) (SG_DEVDEP_STATUS_ID | (SG_LOW_16_BITS(Status)))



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
#define SG_INVALID              0xFFFFFFFF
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
#define SG_FABRIC_ERROR_REMOVE_ADJ      SG_FABRIC_STATUS(12<<SG_OBJ_ERROR_SHIFT)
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

/* Devdep unique return values */
#define SG_DEVDEP_VALID_EVENT_WITH_NO_STATUS_BIT SG_DEVDEP_STATUS(0x1)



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
#define SG_FABRIC_SEND_U_R        0x90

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
#define SG_FABRIC_FLAGS_PORT_UNKNOWN    0x010000
#define SG_FABRIC_FLAGS_ADD_PENDING     0x020000
#define SG_FABRIC_FLAGS_REMOVE_PENDING  0x040000
#define SG_FABRIC_FLAGS_NEW_PATH_ONLY   0x080000
#define SG_FABRIC_FLAGS_PENDING_MASK    0x0E0000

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
#define SG_GRAPH_REMOVE_ADJACENCY  0x150
#define SG_GRAPH_REMOVE_ADJ  SG_GRAPH_REMOVE_ADJACENCY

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
#define SG_GRAPH_FLAGS_REMOVE_DANGLING_REFERENCE 0x100000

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
#define SG_CONN_SRC_EQUALS_DST  0x02
#define SG_CONN_WRITE_EVENT_MSG 0x08
/* status */
#define SG_CONN_NO_MORE_CONNS   0x10

/* Device Object Opcodes        */
#define SG_DEVGEN_INIT_DEVICE    0x10   /* init data structs, device        */
#define SG_DEVGEN_REMOVE_DEVICE  0x20   /* remove data structs, quiesc.     */
#define SG_DEVGEN_GET_PORT_STATE 0x30   /* get working port num on device   */
#define SG_DEVGEN_GET_LINK_STATE 0x40
#define SG_DEVGEN_TEN_STATE      0x45   /* set/clear link's TEN             */
#define SG_DEVGEN_PORT_LDIS_STATE 0x46  /* set/clear port's LDIS      */
#define SG_DEVGEN_GET_RESOURCES  0x50   /* get pte, ste, src, dst ch rsrc's */
#define SG_DEVGEN_SET_RESOURCES  0x60   /* set prev. allocated resources    */
#define SG_DEVGEN_FREE_RESOURCES 0x70   /* free up prev. alloc'd resources  */
#define SG_DEVGEN_REG_ACCESS     0x80   /* elp-based register access api    */
#define SG_DEVGEN_RAW_REG_ACCESS 0x90   /* non-elp-based reg. access api    */
#define SG_DEVGEN_MAKE_CONN      0xA0   /* device-level make connection     */
#define SG_DEVGEN_REMOVE_CONN    0xB0
#define SG_DEVGEN_GET_CONN_RESOURCES 0xC0
#define SG_DEVGEN_SET_CONN_RESOURCES 0xD0
#define SG_DEVGEN_ALLOC_DST_CH   0xE0
#define SG_DEVGEN_DEALLOC_DST_CH 0xE5
#define SG_DEVGEN_SET_EMB_BASE          0x0F0
#define SG_DEVGEN_SETUP_EMU             0x100
#define SG_DEVGEN_SETUP_EVENT_CHIP      0x110
#define SG_DEVGEN_SETUP_EVENT_DST       0x120
#define SG_DEVGEN_SETUP_EVENT_SIGNAL    0x130
#define SG_DEVGEN_GET_TURN_MATCH        0x160
#define SG_DEVGEN_SET_TURN_MATCH        0x170
#define SG_DEVGEN_MCAST_ALLOC_DST_CH    0x180
/* MAKE_MCAST defined for possible bckwd compatibility... */
#define SG_DEVGEN_MAKE_MCAST            SG_DEVGEN_MCAST_ALLOC_DST_CH 
/* #define SG_DEVGEN_REMOVE_MCAST          0x190 */
#define SG_DEVGEN_JOIN_MCAST            0x1A0
#define SG_DEVGEN_EXIT_MCAST            0x1B0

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
 * flags for TEN set/clear
 */
#define SG_DEVGEN_FLAGS_TEN_SET   0x01
#define SG_DEVGEN_FLAGS_TEN_CLEAR 0x02

/*
 * flags for LDIS set/clear
 */
#define SG_DEVGEN_FLAGS_PORT_LDIS_SET   0x01
#define SG_DEVGEN_FLAGS_PORT_LDIS_CLEAR 0x02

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
/* #define SG_DEVDEP_MAKE_CONN  0xA0               device-dep. level make connect.  */
#define SG_DEVDEP_MAKE_CONN_SRC_ALLOC   0xA1    /* --  src rsrc alloc phase         */
#define SG_DEVDEP_MAKE_CONN_SRC_DEALLOC 0xA2    /* --  src rsrc dealloc phase       */
#define SG_DEVDEP_MAKE_CONN_SRC_SETUP   0xA3    /* -- connection setup              */
#define SG_DEVDEP_GET_CONN_DEST_OFFSET  0xA4    /* -- offset wrt dst channel        */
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
#ifdef not_anymore
#define SG_DEVDEP_MAKE_MCAST            0x180
#define SG_DEVDEP_REMOVE_MCAST          0x190
#endif
#define SG_DEVDEP_WRITE_SGF_FRAME       0x1A0
#define SG_DEVDEP_SEND_SGF              0x1B0
#define SG_DEVDEP_SGF_SET_RESP_BUF      0x1C0
#define SG_DEVDEP_GET_EMU_OFFSET        0x1D0
#define SG_DEVDEP_MASK_ALL_CHIP_EVENTS  0x1E0
#define SG_DEVDEP_CLEAR_ALL_CHIP_EVENTS 0x1F0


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
     SG_SGF_TEAR_DOWN               = 2
} SG_SGF_BW_Sec_Op;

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
/* Note:
 *     -- SG_MCAST_FLAGS & SG_BW_FLAGS uses the next flag,
 *        so don't change define w/o checking other OBJID flags
 *        for possible collision.
 */
#define SG_SGF_FLAGS_RESPONSE_REQ       0x10 
#define SG_MCAST_FLAGS_USE_SRC_CHANNEL  0x20

/* MultiCast Object Opcodes     */
#define SG_MCAST_MAKE_GROUP            0x10
#define SG_MCAST_REMOVE_GROUP          0x20
#define SG_MCAST_REMOVE_DEV_GROUPS     0x30  /* all mcast groups on src_dev */
#define SG_MCAST_REMOVE_DEV            0x35  /* single node from mcast group */
#define SG_MCAST_GET_NEXT_GROUP        0x40
#define SG_MCAST_GET_NEXT_GROUP_MEMBER 0x50
#define SG_MCAST_JOIN_GROUP            0x60
#define SG_MCAST_EXIT_GROUP            0x70

/* MultiCast Object flags applicable to SG_MCAST_MAKE_GROUP opcode */
#define SG_MCAST_FLAGS_USE_GROUP        0x1
#define SG_MCAST_FLAGS_USE_DEST_CHANNEL 0x2
#define SG_MCAST_FLAGS_VIRTUAL_HANDLE   0x4 /* rtnd handle is virtual if set, phys. otherwise */
#define SG_MCAST_FLAGS_SET_PARAMS       0x8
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
#define SG_EVENT_SEC_SHIFT      2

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

#define SG_RESCAN_FLAG_RESCAN       1
#define SG_RESCAN_FLAG_EDGE_NODE    2
#define SG_RESCAN_FLAG_ROOT_STARTED 4

/*
 * Object opcode-specific request structs
 */
#define SG_GRAPH_HASH_TABLE_SIZE 64
#define SG_NUM_MAX_PEC_CODES     32
#define SG_NEW_FID_START         SG_SET_TURNS(SG_SET_TC((U32)0,(U32)7), (U32)07777770) /* 0/7/7777770 */
typedef struct _sg_instance {
     sg_get_devdep_object_t get_devdep_object;
     U32        graph_state_stamp;
     sg_pcp_t*  hash_table[SG_GRAPH_HASH_TABLE_SIZE];
     sg_fid_t   local_fid;
     sg_dev_t*  local_sg_dev; /* for fast (non-fid-based) lookup */
     void*      local_devdep; /* void ptr for local-fid to hang driver-entry stuff */
     U32        mcast_max_groups;
     sg_rmap_t *mcast_rmap;
     sg_mcast_group_t** mcast_groups; /* ptr to mcast_group struct ptrs */
     U32        mcast_group_state_stamp;
     U32        flags;
     U32        rescan_flag;
     U32        add_fab_node_invoked;
     U32        call_state_condition;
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

typedef struct _setup_event_chip {        /* chip event setup */
     void*            event_param;        /* OS driver dependant */ 
     sg_fid_t         src_fid;
     sg_fid_t         dst_fid;
     sg_turn_path_t   turn_path;        /* mcast group # if CoS == Multicast */
     U8               CoS;
     U8               emu;
     U16              ept_index;
     U32              flags;
     /* end of common event setup */
     U16      num_pec_sec_pairs;      
     sg_pec_sec_pair_t *pec_sec_pairs;
} setup_event_chip_t;

/* Generic, StarProtocol architecture-based, device-level opctl's */
typedef struct _sg_dev_opctl {
     U32 version;
     U32 flags;
     sg_instance_t *instance;
     sg_dev_t*     sg_dev;
     void*         devdep_param;            /* device dependant parameter passing mechanism */
     union {
          struct _init_dev {
               U32      devdep_spc_offset;
          } init_dev;
          struct _get_port_state {
               sg_fid_t fid;
               U32      port_num;
               U32      port_state;         /* active, !active */
               U32      bundled;
          } get_port_state;
          struct _get_link_state {
               sg_fid_t fid;
               U32      link_num;
               U32      link_state;         /* active, !active */
          } get_link_state;
          struct _ten_state {
               sg_fid_t fid;
               U16      flags;              /* set/clear TEN */
               U16      link_num;
          } ten_state;
          struct _port_ldis_state {
               sg_fid_t fid;
               U16      flags;              /* set/clear TEN */
               U16      port_num;
               U32      port_state;         /* active, !active */
          } port_ldis_state;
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
          setup_event_chip_t setup_event_chip;
          setup_event_chip_t mask_all_chip_events;
          setup_event_chip_t clear_all_chip_events;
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
          struct _dev_mcast_join {
               sg_mcast_group_t *mcast_group;
               sg_mcast_member_t *joining_member;
          } dev_mcast_join;
          struct _dev_mcast_exit {
               sg_mcast_group_t *mcast_group;
               sg_mcast_member_t *exiting_member;
          } dev_mcast_exit;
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
               U32      bundled;
          } scan_node;
          struct _add_fab_node {
               sg_fid_t current_fid;
               sg_fid_t fid;
               U8       current_fid_port_num;
               U32      node_type;      /* edge or switch */
          } add_fab_node;

          /* remove_fab_node same as add_fab_node */
          struct _add_fab_node remove_fab_node;

          /* send_u_r same as add_fab_node */
          struct _add_fab_node send_u_r;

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

          struct _add_node remove_adj;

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
               sg_port_path_t port_path[SG_MAX_PORT_PATH_LENGTH];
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

typedef struct _sg_mcast_id_group {
     sg_fid_t   src_fid;
     U32        mcast_group_num;
} sg_mcast_id_group_t;

typedef struct _sg_mcast_opctl {
     U32 version;
     U32 flags;
     sg_instance_t    *instance;
     union {
          sg_mcast_make_group_t make_group; /* here for bckwd compat. */
          sg_mcast_spec_t       mcast_spec; /* same as make_group */
          sg_mcast_id_group_t   id_group;
          struct _remove_dev_groups {
               sg_fid_t         src_fid;
          } remove_dev_groups;
          struct _remove_dev {
               sg_dev_t*        sg_dev;
               sg_fid_t         fid;
          } remove_dev;
          struct _join_group {
               sg_mcast_id_group_t   id_group;
               sg_mcast_dest_t      *member;
               /* 
                * seperate flags field so as to not
                * conflict with more generic flags
                * used in main opctl flags element.
                */
               U32                   flags; 
          } join_group;
          struct _exit_group {
               sg_mcast_id_group_t   id_group;
               sg_fid_t              fid;
          } exit_group;
          struct _get_next_group {
               U32              prev_group_num;
               U32              group_state_stamp;
               sg_mcast_spec_t* mcast_spec;
          } get_next_group;
          struct _get_next_group_member {
               sg_fid_t         prev_member_fid;
               U32              member_state_stamp;
               sg_mcast_spec_t* mcast_spec;
          } get_next_group_member;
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
 * HISTORY
 * $Log: sgprims.h,v $
 * Revision 1.140  2004/07/02 21:54:47  miano
 * Merge w/patches
 *
 * Revision 1.119.2.19.2.15  2004/07/02 21:10:59  dutile
 * New flag for fix for fabrics with > 7 hops
 *
 * Revision 1.139  2004/07/02 14:58:39  miano
 * Updated from sdk-1-2-fpl-patches
 * Includes all bug fixes through SDK 1.2.3
 *
 * Revision 1.138  2004/02/26 19:10:43  mcmaster
 * Merged with 1.2.2 release into head
 *
 * Revision 1.137  2003/09/05 21:33:26  miano
 * Merge from sdk-1-2-patches (by hand)
 * Indent and untabify
 *
 * Revision 1.136  2003/08/12 16:04:36  evers
 * added definition for sg3010 stream group speed opctl
 *
 * Revision 1.135  2003/08/01 20:44:00  dutile
 * merge v1.2-almost-v1.2.1
 *
 * Revision 1.134  2003/06/17 20:00:07  evers
 * remove control-M
 *
 * Revision 1.133  2003/06/17 19:55:52  evers
 * - added defines for mcast exit group
 * - changed exit_group opctl interface to take fid
 *
 * Revision 1.132  2003/06/10 14:25:06  evers
 * remove control-M
 *
 * Revision 1.131  2003/06/09 15:20:34  evers
 *  - defines for mcast join
 *  - moved sg3010 devdep operation defines from sgdevm.h to ensure
 *    they will not conflict w/ other
 *
 * Revision 1.130  2003/06/04 22:44:19  woo
 * fixed the dos formatting problem
 *
 * Revision 1.129  2003/06/04 21:45:54  woo
 * added additional members to SGF send devdep opctl for fixup of Maui
 *
 * Revision 1.128  2003/05/28 19:29:01  evers
 * SG_MCAST_FLAGS_USE_SRC_CHANNEL: fix over-use of same flag bit
 *
 * Revision 1.127  2003/05/23 16:48:41  evers
 *   - added bad_cos error status
 *   - mcast flag to use source channel
 *   - mcast spec updated with a source channel
 *
 * Revision 1.126  2003/05/09 19:24:01  dutile
 * Add hooks to fix Maui's broken P2LM[1] reg.
 *
 * Revision 1.125  2003/03/21 16:35:08  dutile
 * merge with sdk-1-1-fpl-patches
 *
 * Revision 1.124  2003/03/20 22:39:03  mcmaster
 * merged with patches
 *
 * Revision 1.123  2003/01/11 00:44:32  dutile
 * Merge to sdk-1-1-fpl-patches
 *
 * Revision 1.122  2002/11/21 02:12:13  mcmaster
 * Added SG_CONN_SRC_EQUALS_DST macro
 * Added void* devdep_param to dev_opctl structure. All future devdep calls
 * will use this mechanism.
 *
 * Revision 1.121  2002/11/01 18:20:52  dutile
 * Merge to sdk-1-1-fpl-patches
 *
 * Revision 1.120  2002/10/30 23:04:17  dutile
 * Merge from sdk-1-1-fpl-patches
 *
 * Revision 1.119.2.19.2.14  2004/04/27 15:02:46  dutile
 * make leaf-based link_[up,down]_handling flag based so non-root node can do event handling
 *
 * Revision 1.119.2.19.2.13  2004/04/12 17:03:19  miano
 * Remove old MCAST_DBG macro
 *
 * Revision 1.119.2.19.2.12  2004/01/08 17:03:14  dutile
 * Revert dbg print back to level-checking print, not bit-masking
 *
 * Revision 1.119.2.19.2.11  2003/12/23 20:56:52  dutile
 * Change SG_DBG_PRINT to be a bit-mask compare instead of >= compare.
 *
 * Revision 1.119.2.19.2.10  2003/12/11 23:01:46  dutile
 * Add extern sg_debug_flags
 *
 * Revision 1.119.2.19.2.9  2003/12/04 00:27:21  mcmaster
 * moved MCAST debug stuff into here. Added SG_int2fid to declarations
 *
 * Revision 1.119.2.19.2.8  2003/11/13 22:07:07  dutile
 * mods to remove an sgdev from mcast group when device hot-removed
 *
 * Revision 1.119.2.19.2.7  2003/10/31 23:21:31  dutile
 * Add NEW_PATH_ONLY fabric opcode flags
 *
 * Revision 1.119.2.19.2.6  2003/09/30 21:10:21  dutile
 * Add new fabric opcode SEND_U_R
 *
 * Revision 1.119.2.19.2.5  2003/09/12 21:41:50  dutile
 * Add rescan-from-local-fid flag in instance rescan_flag state
 *
 * Revision 1.119.2.19.2.4  2003/08/12 17:58:05  mcmaster
 * Added call_state_condition variable into the instance structure for call_state hardware errata
 *
 * Revision 1.119.2.19.2.3  2003/08/11 19:44:19  miano
 * Fix Bahama bundling error cases
 * Add PORT_LDIS_STATE
 *
 * Revision 1.119.2.19.2.2  2003/07/31 15:33:15  miano
 * support for removing adjacency when link error detected.
 * New opcode REMOVE_ADJACENCY
 *
 * Revision 1.119.2.19.2.1  2003/07/21 20:29:14  dutile
 * change DEVGEN_DEALLOC_DST_CH to 0xE0 to avoid overlap w/SET_EMB_BASE
 *
 * Revision 1.119.2.19  2003/07/01 20:00:02  miano
 * ten_state struct: change flags field to U16 from U32
 *
 * Revision 1.119.2.18  2003/06/17 21:11:03  dutile
 * modify GET_NEXT_ mcast opcodes
 *
 * Revision 1.119.2.17  2003/06/17 21:07:32  dutile
 * add get_next_group, member to mcast_opctl
 *
 * Revision 1.119.2.16  2003/06/17 18:56:47  dutile
 * changed opcodes wrt mcast_get_group, member
 *
 * Revision 1.119.2.15  2003/06/17 18:50:06  dutile
 * Added mcast_group_state_stamp to instance struct.
 *
 * Revision 1.119.2.14  2003/06/17 15:40:08  mcmaster
 * minor lint updates
 *
 * Revision 1.119.2.13  2003/06/16 18:41:49  mcmaster
 * devdep error status created
 *
 * Revision 1.119.2.12  2003/06/16 14:36:19  mcmaster
 * added devdep error status codes
 *
 * Revision 1.119.2.11  2003/06/12 00:57:39  dutile
 * Add new devdep opctl GET_CONN_DEST_OFFSET for mcast support
 *
 * Revision 1.119.2.10  2003/06/06 20:13:04  dutile
 * (1) Add mcast_get_member_count and mcast_get_group to
 *     mcast opccodes.
 * (2) add ptr to dynamically allocated struct of mcast_group_t*
 *     to ease support of mcast_get_group.
 *
 * Revision 1.119.2.9  2003/06/03 19:29:41  mcmaster
 * Moved multcast structures out of sgprims.h to sgmcast.h
 *
 * Revision 1.119.2.8  2003/05/28 20:54:30  dutile
 * Split of devdep_make_conn() into 3 parts: src_alloc, dst_ch, src_setup
 *
 * Revision 1.119.2.7  2003/05/09 15:06:17  dutile
 * Added NEW_FID_START define
 *
 * Revision 1.119.2.6  2003/05/02 18:15:50  dutile
 * TEN_STATE additions to support link up/down on bundled links
 *
 * Revision 1.119.2.5  2003/04/24 21:46:37  dutile
 * Fix max array size for get_port_path
 *
 * Revision 1.119.2.4  2003/03/17 22:40:33  dutile
 * Defined a separate structure & type for
 * chip_event setup (& teardown).  implicit
 * duplication could have led to problems in
 * alignment of structure within opctl.
 *
 * Revision 1.119.2.3  2003/01/10 21:35:16  dutile
 * Change SG_CONN_CH255_CLASS from COS_SPECIAL to COS_PROVISIONING;
 * removes SG2010-(implementation) dependency in architected code,
 * and moves conn-param mods to sgdeva.c
 *
 * Revision 1.119.2.2  2002/10/31 20:56:02  dutile
 * Add SG_EVENT_PORT_SEC_DOWN
 *
 * Revision 1.119.2.1  2002/10/30 22:15:27  dutile
 * (1) change invalid_fid_found to rescan_flag in instance struct
 * (2) add rescan flag defines.
 *
 * Revision 1.119  2002/10/04 20:53:28  mcmaster
 * Modified ERROR_MACROS to clean upper 16 bits before output
 *
 * Revision 1.118  2002/10/04 17:13:42  mcmaster
 * added SG_SET_FPL_DEBUG_FLAGS macro
 *
 * Revision 1.117  2002/10/02 19:37:27  mcmaster
 * Removed SG_CONN_USE_FIXED_PATH and SG_CONN_ALTERNATE_PATH
 * These are now path spec flags and called SG_FIXED_PATH and SG_ALTERNATE_PATH
 *
 * Revision 1.116  2002/09/19 20:53:58  dutile
 * update-fix ADD_/REMOVE_PENDING to not OR-in PENDING flag
 *
 * Revision 1.115  2002/09/19 15:01:11  dutile
 * bug fixes for dynamic add
 *
 * Revision 1.114  2002/09/18 21:11:35  mcmaster
 * Added define SG_FABRIC_REMOVE_ADD_PENDING_ONLY
 *
 * Revision 1.113  2002/09/18 19:17:20  dutile
 * Add get_emu_offset opctl
 *
 * Revision 1.112  2002/09/18 14:54:17  dutile
 * Add define,instance-element to support sw-based fabric enumeration
 *
 * Revision 1.111  2002/08/19 21:11:23  dutile
 * (1) add error code for fabric commit pending
 * (2) add graph opctl remove_path definition.
 *
 * Revision 1.110  2002/08/15 21:41:58  dutile
 * (1) move definition of commit_pending struct to higher/outer scope.
 * (2) added new graph opctls (build_paths, get_path_existence, destroy_paths, etc.)
 *
 * Revision 1.109  2002/08/13 20:05:28  dutile
 * (1) fix/change REMOVE_PENDING from 0x6 to 0x5
 * (2) add commit_pending structs, defines
 * (3) changed "new_fid" to "fid" for add/remove_node
 *
 * Revision 1.108  2002/08/07 22:38:41  dutile
 * (1) Added link-event SEC code masks, shifts defines.
 * (2) Added ADD_, REMOVE_PENDING flags for fabric & graph opctl's, structs.
 * (3) Added graph_commit_pending opctl struct; object-opcode too.
 *
 * Revision 1.107  2002/08/07 22:12:33  mcmaster
 * Added SG_CONN_ALTERNATE_PATH
 *
 * Revision 1.106  2002/08/05 19:11:04  mcmaster
 * Added define for SG_FABRIC_NO_PARENT_DEFINED where
 * we just want to remove a node based on its FID and we don't
 * care about its parent.
 *
 * Revision 1.105  2002/08/01 22:05:47  mcmaster
 * removed sg_prim_start_t
 * removed common_event_setup ifdefs
 *
 * Revision 1.104  2002/07/09 17:32:17  dutile
 * Add SG_MCAST_SET_PARAMS define.
 *
 * Revision 1.103  2002/06/20 21:10:07  dutile
 * (1) Modified get_port_state status to support ACTIVE, SYNCHED, NOT_ACTIVE
 * (2) changed remove_fab_node opctl struct to be same as add_fab_node
 * (3) change graph's remove_node opctl to be same as add_node.
 *
 * Revision 1.102  2002/04/08 23:10:01  dutile
 * Added new define for valid event pec-sec code that has no event
 * status reg bit to set/clear/enable.
 *
 * Revision 1.101  2002/04/01 22:09:09  dutile
 * Add devgen_alloc_dst_ch op.; add PEC/SEC masks, shifts
 *
 * Revision 1.100  2002/03/29 23:32:31  mcmaster
 * Merged in rel-1-0-a-sdk patches
 *
 * Revision 1.99  2002/02/25 23:26:44  dutile
 * Added mcast_spec to mcast opctl u0 operands; same as mcast_make.
 * Added comment that turn_path == mcast group number if CoS=mcast.
 *
 * Revision 1.98  2002/02/21 00:23:16  mcmaster
 * modified get_path_list structure to have sg_turn_path_t (path list) and PS32 (path_list_entries)
 *
 * Revision 1.97  2002/02/11 17:55:46  mcmaster
 * Updated from patches, added devgen define
 *
 * Revision 1.96.2.3  2002/02/20 21:24:57  mcmaster
 * Changed get_path_list structure. now uses sg_turn_path_t* and PS32.
 *
 * Revision 1.96.2.2  2002/02/18 16:04:26  mcmaster
 * added SG_GRAPH_ERROR_BAD_PATH define
 *
 * Revision 1.96.2.1  2002/02/11 17:29:49  mcmaster
 * Added definition for SG_DEVGEN_ERROR_DEVGEN_INIT when devgen init fails
 *
 * Revision 1.96  2002/01/09 17:01:53  mcmaster
 * modified soft_fid to 0/0/6666666 (0/0/L)
 *
 * Revision 1.95  2002/01/08 17:07:58  mcmaster
 * indented according to k&r style, removed tabs, remove todo's, readying for release 1.0
 *
 * Revision 1.94  2002/01/07 22:34:16  dutile
 * Remove resp_frame_bus_addr, left inadvertently, in last submit.
 *
 * Revision 1.93  2002/01/07 16:26:45  dutile
 * Remove ifdef's around mcast & bw spec definitions; debug complete.
 *
 * Revision 1.92  2002/01/04 22:59:48  mcmaster
 * Added fixed soft local fid definition
 *
 * Revision 1.91  2002/01/04 22:54:06  mcmaster
 * Added support for invalid uninitialized local leaf node
 *
 * Revision 1.90  2002/01/04 18:47:31  dutile
 * Update mcast & bw setup to use _spec structs;
 * change passing in bus_addr of resp_buf to va ptr to caller's resp_buf;
 * added sgf_set_resp_buf devdep opctl to set bus_addr & va of SGF resp buf.
 *
 * Revision 1.89  2001/11/16 23:48:41  mcmaster
 * Added SG_FABRIC_ERROR_CONN_EXISTS to defines
 *
 * Revision 1.88  2001/11/08 22:30:39  dutile
 * Mods to enable va-based local-fid BARs to be passed down
 *
 * Revision 1.87  2001/11/06 00:08:23  mcmaster
 * DJGPP, now calls sg_watch_malloc and sg_watch_free routines
 *
 * Revision 1.86  2001/11/01 21:52:41  mcmaster
 * removed conn_handle from remove_fab_node structure
 *
 * Revision 1.85  2001/10/24 15:43:34  evers
 * mcast definitions:
 *   - adjust flags so all flags can be used  in make_group.flags
 *   - removed resp_frame_vrt from sg_mcast_dest_t, not used.
 * bandwdith definitions:
 *   - removed resp_frame_vrt from sg_bw_res_opctl_t.
 *
 * Revision 1.84  2001/10/24 15:05:17  dutile
 * Fix typo error; built-wrong dir when verifying changes
 *
 * Revision 1.83  2001/10/24 14:56:43  dutile
 * Move devdep_spc_offset to u0-struct element
 *
 * Revision 1.82  2001/10/22 22:55:34  mcmaster
 * Changed current_fid_port_num to U8, renamed remove opcode to remove_fab_node
 * renamed SG_FABRIC_REMOVE_NODE to SG_FABRIC_REMOVE_FAB_NODE
 *
 * Revision 1.81  2001/10/19 23:12:53  mcmaster
 * Added add_fab_node to fabric_opctl, added add_fab_node code to add
 * new node dynaimcally into fabric
 *
 * Revision 1.80  2001/10/19 22:59:52  dutile
 * additions to support virtually-mapped mcast-handles
 *
 * Revision 1.79  2001/10/17 18:52:35  woo
 * cred vals struct now passed as ptr
 *
 * Revision 1.78  2001/10/17 17:45:27  woo
 * added add'l defines for SGF fields
 *
 * Revision 1.77  2001/10/17 17:39:51  woo
 * added new defines for SGF fields
 *
 * Revision 1.76  2001/10/16 19:54:30  mcmaster
 * Fixed get_path_list member
 *
 * Revision 1.75  2001/10/16 14:48:12  mcmaster
 * Modified mcast_opctl to union on remove_dev_groups
 *
 * Revision 1.74  2001/10/16 13:29:25  evers
 * - mcast: add support for SG_MCAST_REMOVE_DEV_GROUPS which tears
 * down all multicast groups on a fid's sg_dev_t list of mcast groups
 * - remove older outdated multicast defines.
 *
 * Revision 1.73  2001/10/12 21:21:51  woo
 * added I Am You Are SGF support,
 * removed transaction field from BW resv opctl,
 * added error codes
 *
 * Revision 1.72  2001/10/12 07:42:03  mcmaster
 * Modifed version check macros to reflect v0 and v1
 * added fid to remove union in fabric_opctl
 *
 * Revision 1.71  2001/10/11 23:48:54  mcmaster
 * Added union to scan_node in fabric_opctl_t
 *
 * Revision 1.70  2001/10/11 21:28:53  evers
 * remove SG_BW_ERROR_MIXED_VERSION
 *
 * Revision 1.69  2001/10/11 15:02:58  evers
 * bandwidth opctl, changed bandwidth from U32 to U16.  1.67 changed
 * mcast opctl bandwidth from U32 to U16.  Both needed to be done.
 *
 * Revision 1.68  2001/10/10 21:21:29  mcmaster
 * Removed non standard comments
 *
 * Revision 1.67  2001/10/10 20:39:41  evers
 * bandwidth opctl: changed bandwidth from U32 to U16
 *
 * Revision 1.66  2001/10/10 19:11:02  woo
 * fixed bug - left over stuff from merge
 *
 * Revision 1.65  2001/10/10 19:01:02  woo
 * added gets_response member to sgf_send opctl
 *
 * Revision 1.64  2001/10/10 18:14:55  evers
 * bandwidth reservation support
 *
 * Revision 1.63  2001/10/09 16:41:04  evers
 * mcast: added more defines for consistency
 *
 * Revision 1.62  2001/10/09 13:21:22  evers
 * mcast status and sg_dbg_print consistency
 *
 * Revision 1.61  2001/10/08 23:15:49  dutile
 * (1) local_conn_handle refs changed to local_sg_dev-based refs.
 * (2) numerous additions for SG_EVENT flags, opcodes, etc.
 *
 * Revision 1.60  2001/09/28 23:50:13  woo
 * added bad resp buff err bit in status of SGF obj
 *
 * Revision 1.59  2001/09/28 22:09:48  woo
 * change sgf devdep opctls to have U32 flags
 *
 * Revision 1.58  2001/09/28 19:54:54  evers
 * rename sg_mcast_member_t resp_frame_pci_addr to
 * resp_frame_bus_addr
 *
 * Revision 1.57  2001/09/28 17:34:18  woo
 * added frame types to sgf devdep opctls
 *
 * Revision 1.56  2001/09/28 13:15:40  evers
 * mcast: changed opctl interface name "remove_group" to "id_group"
 *
 * Revision 1.55  2001/09/27 18:09:24  evers
 * mcast: re-structure parameters and mcast data structures so calling interface
 * from mcast object to devgen and devdep objects is more consistent with
 * other objects.
 *
 * Revision 1.54  2001/09/25 15:38:21  woo
 * remove extra resp_buff in SGF opctl
 *
 * Revision 1.53  2001/09/25 14:11:42  woo
 * sgf input flag, status bits definitions fixed
 *
 * Revision 1.52  2001/09/20 13:48:33  woo
 * added resp frame ptr to sgf_write opctl
 *
 * Revision 1.51  2001/09/17 21:55:21  dutile
 * (1) Added a bunch of defines related to EVENT setup.
 * (2) Added typedef's for get_devdep & driver_entry function decls
 *     for easier decl's elsewhere in FPL.
 * (3) removed callback-related data struct decls.
 *
 * Revision 1.50  2001/09/17 16:58:04  evers
 * fixing for release
 *
 * Revision 1.49  2001/09/14 19:11:44  woo
 * merge changes
 *
 * Revision 1.48  2001/09/12 19:20:13  evers
 * Initial multicast checkin
 *   - opctl definitions for mcast
 *
 * Revision 1.47  2001/09/10 20:22:52  dutile
 * Remove DEVDEP_INIT_SW_SPC from devdep opcodes
 *
 * Revision 1.46  2001/09/10 20:07:37  dutile
 * Change common.h inclusion to sgcommon.h
 *
 * Revision 1.45  2001/09/07 23:31:45  dutile
 * Mods to graph's get_next_node opctl -- no more traverse struct
 *
 * Revision 1.44  2001/09/07 22:58:29  mcmaster
 * changed type of input and exit port in port path struct
 *
 * Revision 1.43  2001/09/05 21:58:54  mcmaster
 * Added port_path union for dev_opctl
 *
 * Revision 1.42  2001/08/27 15:50:54  dutile
 * Change SG_EVENT_SET_EPT_ENTRY flag to SG_EVENT_EPT_ENTRY_SET;
 * conflicted with objid-op code of SG_EVENT_SET_EPT_ENTRY
 *
 * Revision 1.41  2001/08/24 02:15:16  dutile
 * Added device-indep. event setup defines, struct decls, etc.
 *
 * Revision 1.40  2001/07/18 19:32:58  dutile
 * Added new define used by Segment Table init.
 *
 * Revision 1.39  2001/06/22 17:52:34  dutile
 * Update SG_EVENT_FLAGS_xxx values; u8->u32 handle_event's flags field
 *
 * Revision 1.38  2001/06/22 15:23:42  mcmaster
 * changed name SG_EVENT_FLAGS_SEND_CONTIGUOUS to SG_EVENT_FLAGS_CONTINUOUS
 *
 * Revision 1.37  2001/06/22 00:19:54  dutile
 * Modified chip & signal event defines, structs; event_src=>event_chip
 * for clarity.
 *
 * Revision 1.36  2001/05/30 22:31:19  serge
 * Now storing the array of multicast group descriptors in the instance data structure
 *
 * Revision 1.35  2001/05/25 23:21:22  mcmaster
 * removed fid param from pci_config_access and pci_io_access in dev_opctl
 *
 * Revision 1.34  2001/05/25 22:06:10  mcmaster
 * Changed opctl for SGT's. now take bus, device, func, size, type, offset
 *
 * Revision 1.33  2001/05/02 23:33:48  mcmaster
 * removed callback array out of the pec_sec_pairings. pec_callback now exists
 * as a separate variable in the dev_opctl
 *
 * Revision 1.32  2001/04/29 22:02:39  dutile
 * added bar2->5 in prims_start structure and comment out SIMS define
 *
 * Revision 1.31  2001/04/20 14:10:48  dutile
 * change find_next_conn to get_next_conn
 *
 * Revision 1.30  2001/04/20 01:42:30  dutile
 * raw reg access support
 *
 * Revision 1.29  2001/04/16 21:38:57  dutile
 * new defines for ioctl get's
 *
 * Revision 1.28  2001/04/10 20:31:19  mcmaster
 * Added event flow and SGT definitions
 *
 * Revision 1.27  2001/04/05 17:19:46  mcmaster
 * Moved callback_routine into sg_pec_sec_pairs_t
 *
 * Revision 1.26  2001/04/04 21:02:55  mcmaster
 * Added event handling routine support in devdep_opctl
 *
 * Revision 1.25  2001/03/31 02:47:27  mcmaster
 * Added event opctl
 *
 * Revision 1.24  2001/03/30 19:00:27  mcmaster
 * Added suppprt for disabling events (a flag)
 *
 * Revision 1.23  2001/03/30 02:05:50  mcmaster
 * Added event_turn_match union into dev_opctl
 * renamed variables to match new union
 *
 * Revision 1.22  2001/03/14 23:43:25  mcmaster
 * Fixed debug print to support value of 10 to shutoff all output.
 *
 * Revision 1.21  2001/03/09 21:58:12  mcmaster
 * Added event support into dev_opctl
 *
 * Revision 1.20  2001/02/27 15:08:10  mcmaster
 * Added many new event unions to dev_opctl typedef
 *
 * Revision 1.19  2001/02/16 16:11:14  mcmaster
 * moved event specific defines here from sgevent.h
 *
 * Revision 1.18  2001/02/10 00:13:36  dutile
 * Remove unused graph_node_t & adj_list_t
 *
 * Revision 1.17  2001/02/09 03:35:51  mcmaster
 * Added multi instance support
 *
 * Revision 1.16  2001/01/17 21:53:25  mcmaster
 * Added get_next_conn to conn_opctl_t
 * Added get_next_node and state stamp for graph traversal
 *
 * Revision 1.15  2001/01/11 21:45:12  mcmaster
 * Added SG_CONN_USE_FIXED_PATH definition
 *
 * Revision 1.14  2001/01/10 16:30:48  mcmaster
 * moved SG_fid_string to extern "C" section for no mangling on C++
 *
 * Revision 1.13  2001/01/09 00:51:11  dutile
 * Added remove connection support
 *
 * Revision 1.12  2001/01/05 15:21:49  mcmaster
 * Added SG_DBG_PRINT defines and support
 * Added SG_CONN_GET/SET_DATA defines
 *
 * Revision 1.11  2000/12/22 14:48:07  mcmaster
 * Added sg_event_opctl_t for events
 *
 * Revision 1.10  2000/12/21 03:51:06  dutile
 * added SG_fid_string fcn prototype;
 * added remove_fid opctl to sggraph opctl
 *
 * Revision 1.9  2000/12/18 23:57:59  dutile
 * Add devdep_remove; mirror of devdep_init
 *
 * Revision 1.8  2000/12/14 20:25:28  mcmaster
 * Added more defines for graph OBJID opcodes
 * Added get_next_sg_dev in graph union
 *
 * Revision 1.7  2000/11/30 21:50:06  mcmaster
 * conditionalized externs for __cpluscplus to call objects directly
 *
 * Revision 1.6  2000/11/13 15:05:00  mcmaster
 * Added support for simulation (hard loads ELP sw structures.
 * Declare get_devdep_object callback global.
 * Added NO_PARENT error message.
 * Removed initdev union in sg_dev.
 *
 * Revision 1.5  2000/10/30 16:22:02  mcmaster
 * removed add_adj union
 *
 * Revision 1.4  2000/10/20 23:07:05  mcmaster
 * Many (getting started) changes
 *
 * Revision 1.2  2000/09/28 20:59:50  mcmaster
 * changed rsrc_map.h include to sgresrc.h
 *
 * Revision 1.1  2000/09/28 20:44:00  dutile
 * Initial support for device initialization
 *
 *
 * $EndLog$
 */
#endif  /* __SGPRIMS_H__ */
