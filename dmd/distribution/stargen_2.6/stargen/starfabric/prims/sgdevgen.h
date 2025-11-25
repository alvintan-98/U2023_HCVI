#ifndef __SGDEVGEN_H__
#define __SGDEVGEN_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: sgdevgen.h,v $ $Revision: 1.34 $ (StarGen) $Date: 2004/07/01 23:21:48 $
 */

#include "sgcommon.h"
#include "sgresrc.h"
#include "sgconn.h"
#include "sgmcast.h"



/*
 * StarProtocol & architecturally defined structs, regs, etc.
 */
/* SPC Header Definitions */
#define SG_SPC_HDR_VID          0x00
#define SG_SPC_HDR_DID          0x04
#define SG_SPC_HDR_VDRVRID      0x08    /* Vendor Driver ID */
#define SG_SPC_HDR_HWREV        0x0C
#define SG_SPC_HDR_PROTOCOLID   0x10
#define SG_SPC_HDR_BASECLASSID  0x14
#define         SG_SPC_SBASECL  0x14
#define         SG_SPC_EBASECL  0x15
#define         SG_SPC_ESUBCL   0x16
#define SG_SPC_HDR_PIF          0x1C
#define SG_SPC_HDR_FID          0x20
#define SG_SPC_HDR_CAPS         0x24    /* Capabilities */
#define SG_SPC_HDR_ELPOFFSET    0x28
#define SG_SPC_HDR_CTL          0x2C    /* Control      */
#define SG_SPC_HDR_FABRESET     0x30    /* Fabric Reset */

/* indices to sw (fast) architected, elp structs in sw_spc */
#define SG_SPC_SW_ELPINDEX_CSR          0
#define SG_SPC_SW_ELPINDEX_DCT          1
#define SG_SPC_SW_ELPINDEX_LST          2
#define SG_SPC_SW_ELPINDEX_EV           3
#define SG_SPC_SW_ELPINDEX_SEM          4
#define SG_SPC_SW_ELPINDEX_REGPP        5
#define SG_SPC_SW_ELPINDEX_MCGT         6
#define SG_SPC_SW_ELPINDEX_PST          7
#define SG_SPC_SW_ELPINDEX_PMT          8
#define SG_SPC_SW_ELPINDEX_VPD          9
#define SG_SPC_SW_ELPINDEX_SP           10
#define SG_NUM_ARCHITECTED_ELPS         11


/*
 * define vendor specific ID's
 */
#define STARGEN_VID                     1
#define ARUBA_DID                       1
#define BAHAMA_DID                      2

/* 
 * Min. size csr reg. space that a conn_handle is able to map 
 * when it points to a device's SPC header.
 */
#define SG_MIN_SPC_HEADER_SIZE  4*1024

/* SPC Header Soft-struct definition */
typedef
struct _spc_hdr {
     U32 vid;
     U32 did;
     U32 vdrvrid;
     U32 hwrev;
     U32 protocolid;
     U32 base_class_id;
     U32 rsvd1;
     U32 pif;
     U32 fid;
     U32 caps;
     size_t elp_offset;
     U32 ctl;
     U32 fabreset;
     U32 rsvd2[3];
} sg_spc_hdr_t;

/* SPC Extended List Pointers soft-struct definition */
#define SG_SPC_ELP_DEV_DEPENDENT_MASK 1<<31  /* bit31 = 1 indicated device-dependent ELP */
 
typedef
struct spc_elp {
     U32 id;            /* bit31=0, StarProtocol defined    */ 
                        /* bit31=1, device-dependent        */
     U32 next;          /* ch255 offset of next ELP element */
     U32 rev;           /* Revision ID of this function     */
     U32 offset;        /* ch255 offset of 1st 32-bit reg. of this fucntion */
/* Next 2 optional; *must* read as 0/zero if unimplemented  */
     U32 num_ents;      /* if multiple entries, number of entries */
     U32 ent_size;      /* if multiple entries, entry byte-size   */
} sg_spc_elp_t;

/* SW SPC structure definition */
typedef
struct _sw_spc {
     sg_spc_hdr_t  hdr;
     /* pre-computed offsets and fixed struct location from ELP data for faster access */
     sg_spc_elp_t elp_list[SG_NUM_ARCHITECTED_ELPS];
     /* device-dependent, non-architected elp data */
} sg_sw_spc_t;

/* per-device struct -- UNIX-softc, NT-dev_ext */

/* rmap_arch - specific defines */
/* Notes:
 *  (1) the rmap_arch table is a table of rmap structure pointers
 *  (2) the size of the rmap_arch table is fixed for all devices,
 *      even though it may vary in size (may not have Dest. ch
 *      other than 255; may not have MCGT) so fixed offsets/indices
 *      can be used to reference the table for faster, simpler,
 *      access put objects needing to use/reference the rmaps.
 */
#define SG_RMAP_TABLE_INDEX_EV          0
#define SG_RMAP_TABLE_INDEX_SEM         1
#define SG_RMAP_TABLE_INDEX_REGPP       2
#define SG_RMAP_TABLE_INDEX_DCT         3

#define SG_NUM_RMAP_ARCH_MAX            4
typedef
struct _rmap_arch {
     sg_rmap_t* ept_rmap;
     sg_rmap_t* sem_rmap;
     sg_rmap_t* regpp_rmap;
     sg_rmap_t* dct_rmap;
} sg_rmap_arch_t;

typedef
struct _dct_rmap_cache_ {
     U32 trans_lower;
     U32 trans_upper;
     U32 compare_lower;
     U16 compare_upper;
     U16 path_prot_ctl;
     U32 path_prot_0;
     U32 path_prot_1;   
} sg_dct_rmap_cache_t;
typedef sg_dct_rmap_cache_t sg_dct_rmap_cpy_t;

/* above rmap_cache struct along with  
 * address range capability of source node;
 * -- used to determine shareable nature of
 *    dst channel.
 */
typedef
struct _dct_rmap_compare_ {
     sg_dct_rmap_cache_t rmap_val;
     U64                 src_addr_range;
} sg_dct_rmap_compare_t;

typedef
struct _ept_rmap_cache_ {
     U32 ept;
} sg_ept_rmap_cache_t;
#define SG_EPT_PATH_MASK   0x001FFFFF; /* 20->00 */
#define SG_EPT_PATH_SHIFT  0
#define SG_EPT_COS_MASK    0x00E00000; /* 23->21 */
#define SG_EPT_COS_SHIFT   21
#define SG_EPT_OUTP_MASK   0x0F000000; /* 27->24 */
#define SG_EPT_OUTP_SHIFT  24
#define SG_EPT_VALID_MASK  0x80000000; /* bit 31 */
#define SG_EPT_VALID_SHIFT 31

/* Function pointer typedef's for easier decl's in structures,
 * function prototypes, function decls
 */
typedef void (*sg_devdep_object_t)(U32 objid, U32 opcode, void* opctl, PS32 status);

typedef 
struct _sg_dev {
     /* in case conn_handle isn't valid, keep path_spec from local/root to this device/node */
     sg_path_spec_t* path_spec;

/* recursive file-inclusion causes use of void*'s here */
     void*  fab_instance;
     void*  graph_node;

     /* per-node source connection list */
     sg_conn_node_t* conn_head;
     sg_conn_node_t* conn_tail;
     U32             conn_state_stamp;

     /* per-node destination connection counter, zeroed on creation with memset */
     U32 dst_connections;

     /* This is the starheader structure */
     sg_sw_spc_t sw_spc;

     /* Resource maps for architecturally defined resources -- Dest ch, etc. */
     sg_rmap_arch_t* rmap_arch;
     sg_dct_rmap_cache_t* dct_rmap_cache;
     sg_ept_rmap_cache_t* ept_rmap_cache;

     /* 
      * this is a pointer to a device specific defined structure that the 
      * device specific code has available. The device (generic) object makes no 
      * assumptions as to what this actually is (other than a void *)
      */
     void* devdep;

     /* define a device dependent object function ptr */
     sg_devdep_object_t devdep_object;

     /* Placeholder for an OS/environment-specific pointer for this StarFabric device/node */
     void* os_handle;

     U32   flags;  /* first flag == VISITED by scan code */
#define SG_DEV_FLAGS_VISITED 0x80000000 /* bit 31 */

     /*
      * Element(s) below are only needed for edge nodes.  
      */
     sg_mcast_group_t* mcast_group_head;
     sg_mcast_group_t* mcast_group_tail;

     /*
      * list of mcast groups this node is part of;
      * -- used to determine if node is part of an mcast group
      *    -- actually use a full struct, and use next ptr in struct
      *       as pointer to first real mcast_spec_node; simplifies list algs.
      */
     sg_mcast_group_node_t mcast_group_node;

} sg_dev_t;

/*
 * macros associated with sg_dev_t
 */

#define SG_CLASS_SWITCH_MASK         0x000000ff
#define SG_CLASS_EDGE_MASK           0x0000ff00
#define SG_CLASS_EDGE_SUBCLASS_MASK  0xffff0000

#define SG_CLASS_SWITCH_SHIFT        0
#define SG_CLASS_EDGE_SHIFT          8
#define SG_CLASS_EDGE_SUBCLASS_SHIFT 16

#define SG_CLASS_GET_SWITCH_CLASS(_x_)        ((_x_ & SG_CLASS_SWITCH_MASK) >> SG_CLASS_SWITCH_SHIFT)
#define SG_CLASS_GET_EDGE_CLASS(_x_)          ((_x_ & SG_CLASS_EDGE_MASK) >> SG_CLASS_EDGE_SHIFT)
#define SG_CLASS_GET_EDGE_SUBCLASS_CLASS(_x_) ((_x_ & SG_CLASS_EDGE_SUBCLASS_MASK) >> SG_CLASS_EDGE_SUBCLASS_SHIFT)

/* TRUE or FALSE */
#define SG_DEV_IS_EDGE(Sg_dev) \
     ((Sg_dev)->sw_spc.hdr.base_class_id & SG_CLASS_EDGE_MASK)
#define SG_DEV_IS_SWITCH(Sg_dev) \
     ((Sg_dev)->sw_spc.hdr.base_class_id & SG_CLASS_SWITCH_MASK)

#define SG_DRIVER_NAME_MAX_LEN 31

typedef
struct sg_dev_map_table {
     U32 vid;
     U32 did;
     U32 vdrvrid;
     U32 protocolid;
     U32 base_class_id;
     U32 pif;
     char       driver_name[SG_DRIVER_NAME_MAX_LEN];
} sg_dev_map_table_t;



/* SPC ELP Definitions */
#define SG_SPC_ELPID_CSR        0x00    /* Device CSR size      */
/* 0x01 -> 0x02 reserved */
#define SG_SPC_ELPID_DCT        0x03    /* Destination Channel Table */
/* 0x04 reserved */
#define SG_SPC_ELPID_LST        0x05    /* Link State Table     */
#define SG_SPC_ELPID_EV         0x06    /* Event Table          */
/* 0x07 reserved */
#define SG_SPC_ELPID_SEM        0x08    /* Semaphore Table      */
#define SG_SPC_ELPID_REGPP      0x09    /* Ch255 Register Protection Table */
#define SG_SPC_ELPID_MCGT       0x0A    /* Multicast Group Table */
/* 0x0B reserved */
#define SG_SPC_ELPID_PST        0x0C    /* Port State Table     */
#define SG_SPC_ELPID_PMT        0x0D    /* Port Map Table       */
#define SG_SPC_ELPID_SP         0x0E    /* ScratchPad Regs      */
#define SG_SPC_ELPID_VPD        0x0F    /* VPD space            */

/* Offsets in SPC ELP Header */
#define SG_SPC_ELP_ELPID        0x00
#define SG_SPC_ELP_NEXT         0x04
#define SG_SPC_ELP_REV          0x08
#define SG_SPC_ELP_OFFSET       0x0C
#define SG_SPC_ELP_NUM_ENTS     0x10
#define SG_SPC_ELP_ENT_SIZE     0x14




/*
 * Destination Channel Table soft-struct definition
 */
typedef
struct spc_dst_ch {
     U32 trans_addr_lower;
     U32 trans_addr_upper;
     U32 comp_addr_lower;
     U16 comp_addr_upper;
     U16 ctl;
     U32 prot_path[1];  /* 1st one... there may be more */
} spc_dst_ch_t;



/* architechted registers */
/* Port Map Table */
#define SG_PMTBCNTLCMD          0x0
#define SG_PMTSSP               0x4
#define SG_PMTIOLIMBASE         0x8
#define SG_PMTMEMLIMBASE        0xC
#define SG_PMTPFLIMBASE         0x10
#define SG_PMTPFHI              0x14
#define SG_PMTPFLO              0x18
#define SG_PMTIOHILO            0x1C

/* semaphores */
#define SG_SEMCLR               0x00
#define SG_SEMSET               0x04
#define SG_SEMDEC               0x08
#define SG_SEMINC               0x0C
#define SG_SEMRES0              0x10
#define SG_SEMINC0              0x14
#define SG_SEMRES1              0x18
#define SG_SEMINCN0             0x1C

/* Port State Table */
#define SG_PSTP2LM              0x00
#define SG_PSTP2LM_MASK         0x3F
#define SG_PSTPS                0x04
#       define SG_PSTPS_PORTUP_MASK  0x01
#       define SG_PSTPS_PORTUP_SHIFT    0
#       define SG_PSTPS_PORTUP          1
#       define SG_PSTPS_ROOT_MASK    0x04
#       define SG_PSTPS_ROOT_SHIFT      2

/* Link State Table */
#define SG_LSTCNTLSTAT          0x00
#       define SG_LSTCNTLSTAT_PORTNUM_MASK   0x0F   /* bits <3:0> */
#       define SG_LSTCNTLSTAT_PORTNUM_SHIFT  0
#       define SG_LSTCNTLSTAT_LDIS_MASK   0x10      /* bit <4> */
#       define SG_LSTCNTLSTAT_LDIS_SHIFT  4
#       define SG_LSTCNTLSTAT_LINKST_MASK    0x300  /* bits <9:8> */
#       define SG_LSTCNTLSTAT_LINKST_SHIFT   8
#       define SG_LSTCNTLSTAT_HLINKST_MASK   0xC00  /* bits <11:10> */
#       define SG_LSTCNTLSTAT_HLINKST_SHIFT  10
#       define SG_LSTCNTLSTAT_RHLINKST_MASK  0xC000 /* bits <15:14> */
#       define SG_LSTCNTLSTAT_RHLINKST_SHIFT 14
#       define SG_LINKST_SYNCHED             0x03
#       define SG_LINKST_NOT_SYNCHED         0x00
#       define SG_LSTCNTLSTAT_COMTYP_MASK    0xF0000
#       define SG_LSTCNTLSTAT_COMTYP_SHIFT   16
#       define SG_LSTCNTLSTAT_TEN_MASK       0x1000000
#       define SG_LSTCNTLSTAT_TEN_SHIFT      24
#define SG_LSTADJFID            0x04
#define SG_LSTLPFID             SG_LSTADJFID /* for expected naming reasons */
#define SG_LSTERRCNT1           0x08
#define SG_LSTFRMCNT            0x0C
#define SG_LSTLINCNT            0x10
#define SG_LSTEFRMCNT           0x14
#define SG_LSTMHIAWCRDT         0x18
#define SG_LSTPHAWCRDT          0x1C
#define SG_LSTNTWCRDT03         0x20
#define SG_LSTNTWCRDT47         0x24
#define SG_LSTPHIRCRDT          0x28
#define SG_LSTNTRCRDT07         0x2C
#define SG_LSTDPSBCNT           0x30
#define SG_LSTDLCRDT03          0x34
#define SG_LSTDLCRDT47          0x38
#define SG_LSTDLCRDT89          0x3C

/* Event Dispatch Regs */
#define SG_EV_CET_0             0x000   /* Chip Event Table, Entry 0 */
#define SG_EV_CET_1             0x002
/* .... */
#define SG_EV_CET_31            0x05A
#define SG_EV_EPT_0             0x080   /* Event Path Table, Entry 0 */
#       define SG_EV_EPT_ENT_SIZE   4   /* 4 bytes/ept entry */


/* Destination Channel Table */
#define SG_DCTLOADR             0x0
#define SG_DCTHIADR             0x4
#define SG_DCTLOCMPADR          0x8
#define SG_DCTHICMPADR          0xC
#define SG_DCTCTL               0xE
#define SG_DCTPPROT0            0x10 
#define SG_DCTPPROT1            0x14 
/* reserved                     0x18 */
/* reserved                     0x1C */
#define SG_REG_OFFSET(base, entry_index, entry_size, offset) (base + (entry_index * entry_size) + offset)


/* SPC Link State Table soft-struct definition */
typedef
struct spc_link_state {
     U32 csr;                   /* 0x00 */
     U32 adj_fid;               /* 0x04 */
/*     U16 resynch_err_cnt; */
     U16 crc_err_cnt;           /* 0x08 */
     U16 err_cnt_8b_10b;
     U32 frame_cnt;             /* 0x0C */
     U32 line_cnt;              /* 0x10 */
     U32 empty_frame_cnt;       /* 0x14 */
     U8  async_write_cred;      /* 0x18 */
     U8  isoc_write_cred;
     U8  hp_async_write_cred;
     U8  mcast_write_cred;
     U8  addr_write_cred;       /* 0x1C */
     U8  hp_isoc_write_cred;
     U8  prov_write_cred;
     U8  rsvd1;
     U8  nt0_write_cred;        /* 0x20 */
     U8  nt1_write_cred;
     U8  nt2_write_cred;
     U8  nt3_write_cred;
     U8  nt4_write_cred;        /* 0x24 */
     U8  nt5_write_cred;
     U8  nt6_write_cred;
     U8  nt7_write_cred;
     U8  isoc_async_req_cred;   /* 0x28 */
     U8  hp_asyn_req_cred;
     U8  hp_isoc_addr_req_cred;
     U8  prov_req_cred;
     U8  nt0_nt1_req_cred;      /* 0x2C */
     U8  nt2_nt3_req_cred;
     U8  nt4_nt5_req_cred;
     U8  nt6_nt7_req_cred;
     U16 bw_cnt;                /* 0x30 */
     U8  diff_pair_state;
     U8  rsvd2;
     U32 def_bytes0_3_cred;     /* 0x34 */
     U32 def_bytes4_7_cred;     /* 0x38 */
     U16 def_bytes8_9_cred;     /* 0x3C */
     U16 rsvd3;
} spc_link_state_t;



/*
 * SPC Event Dispatch Table soft-struct definition
 */
typedef
struct spc_events {
     U16 chip_event[32];        /* 0x000 -> 0x03F */
     U16 signal_event[32];      /* 0x040 -> 0x07F */
     U32 event_pte[4];          /* 0x080 -> 0x08F */
     U32 rsvd1[4];              /* 0x090 -> 0x09F */
     U32 mask_w1tc[8];          /* 0x0A0 -> 0x0BF */
     U32 mask_w1ts[8];          /* 0x0C0 -> 0x0DF */
     U32 raw_status[8];         /* 0x0E0 -> 0x0FF */
     U32 status[8];             /* 0x100 -> 0x11F */
     U32 rsvd2[48];             /* 0x120 -> 0x1DF */
     U32 initiator_ctl;         /* 0x1E0          */
     U32 rsvd3[3];              /* 0x1E4 -> 0x1EF */
} spc_events_t;


/* 
 * SPC Semaphore Register soft-struct definition 
 */
typedef
struct spc_semaphore {
     U32 sem_clr;
     U32 sem_set;
     U32 sem_dec;
     U32 sem_inc;
     U32 rsvd1;
     U32 sem_inc_if_0;
     U32 sem_dec_if_not_0;
     U32 sem_inc_if_not_0;
} spc_semaphore_t;


/*
 * SPC Channel 255 Register Path Protection Reg. soft definition
 */
/* A single, 32-bit int; just use masks & shifts on entry */    
typedef U32 spc_ch255_prot_t;


/*
 * SPC Multicast Table Entry soft-struct definition 
 */
/* A single, 32-bit int; just use masks & shifts on entry */    
typedef U32 spc_mcast_t;


/* 
 * SPC Port State Table Entry soft-struct definition 
 */
typedef
struct spc_port_state {
     U32 p2lmap;
     U32 status;
} spc_port_state_t;



/* 
 * SPC Port Map Table soft-struct definition 
 */
typedef
struct spc_port_map {
     U16 command;       /* 0x00 */
     U16 bridge_ctl;
     U8  pri_bus_num;   /* 0x04 */
     U8  sec_bus_num;
     U8  sub_bus_num;
     U8  rsvd1;
     U8  io_base;       /* 0x08 */
     U8  io_limit;
     U16 rsvd2;
     U16 mem_base;      /* 0x0C */
     U16 mem_limit;
     U16 pf_mem_base;   /* 0x10 */
     U16 pf_mem_limit;
     U32 pf_mem_base_upper;  /* 0x14 */
     U32 pf_mem_limit_upper; /* 0x18 */
     U16 io_base_upper; /* 0x1C */
     U16 io_limit_upper;
} spc_port_map;


/*
 * SPC Scratch_Pad Utilization definitions
 */
/*
 * bit set in highest numbered ScratchPad in a device
 * to signal (intelligent) leaf node that it can scan
 * the fabric.
 */
#define SG_SP_GO_SCAN 0x01  
/*
 * ScratchPad regs to be used in FDL initialization
 */
#define SG_SP_FDL_SIG_REG  0
#define SG_SP_FDL_INIT_REG 1

/*
 * HISTORY
 * $Log: sgdevgen.h,v $
 * Revision 1.34  2004/07/01 23:21:48  miano
 * Updated from sdk-1-2-fpl-patches w/out merge
 * Includes all bug fixes through SDK 1.2.3
 *
 * Revision 1.25.2.4.2.4  2004/04/13 21:54:30  miano
 * Untabify and indent
 *
 * Revision 1.33  2004/02/26 19:13:18  mcmaster
 * Merged with 1.2.2 release into head
 *
 * Revision 1.25.2.4.2.3  2003/11/13 22:06:56  dutile
 * mods to remove an sgdev from mcast group when device hot-removed
 *
 * Revision 1.25.2.4.2.2  2003/09/25 21:57:36  dutile
 * Fixes for parallel fabric discovery
 *
 * Revision 1.25.2.4.2.1  2003/08/11 19:44:19  miano
 * Fix Bahama bundling error cases
 * Add PORT_LDIS_STATE
 *
 * Revision 1.25.2.4  2003/06/02 23:23:10  dutile
 * mcast mods, cleanup, common code flows
 *
 * Revision 1.25.2.3  2003/04/04 17:28:32  dutile
 * Add SG_SP_GO_SCAN
 *
 * Revision 1.25.2.2  2003/03/14 18:59:01  mcmaster
 * src_addr_range (rmap) is now 64 bits
 *
 * Revision 1.25.2.1  2002/10/17 20:34:25  dutile
 * Added defines for bit-masks & shifts for TEN bit
 * and (R)HLINKST bits
 *
 * Revision 1.25  2002/09/13 21:54:43  dutile
 * Changes to support msb_addr, greater dst ch sharing
 *
 * Revision 1.24  2002/08/13 20:03:16  dutile
 * Fix SG_DEV_IS_xxx macros
 *
 * Revision 1.23  2002/08/12 19:53:42  miano
 * Correct definitions of SG_DEV_IS_EDGE and SG_DEV_IS_SWITCH.
 * Add new macros for shifting the class.
 *
 * Revision 1.21  2002/07/09 17:31:49  dutile
 * Add LSTLPFID define (duplicate of LSTADJFID define)
 *
 * Revision 1.20  2002/06/20 21:12:08  dutile
 * Added PSTPS ROOT_MASK & ROOT_SHIFT defines
 *
 * Revision 1.19  2002/01/08 17:07:58  mcmaster
 * indented according to k&r style, removed tabs, remove todo's, readying for release 1.0
 *
 * Revision 1.18  2001/11/16 21:23:36  mcmaster
 * Added U32 dst_connections field to sg_dev to keep track of the number of
 * active connections on any node.
 *
 * Revision 1.17  2001/09/25 18:43:58  evers
 * mcast teardown:
 *   - defines for...
 *
 * Revision 1.16  2001/09/19 14:49:24  mcmaster
 * Added include of sgresrc.h
 *
 * Revision 1.15  2001/09/17 21:51:04  dutile
 * (1) changed rmap->ev to rmap->ept; added ept cache. added ept entry defines.
 * (2) created devdep_object fcn typedef to simplify uses elsewhere in FPL.
 *
 * Revision 1.14  2001/09/12 19:25:45  evers
 * Initial multicast checkin
 *   - generic device mcast opctl definition
 *   - macro and definitions used to initialize destination channels
 *
 * Revision 1.13  2001/09/10 22:06:08  dutile
 * Add ScratchPad ELP support
 *
 * Revision 1.12  2001/09/10 20:08:07  dutile
 * Change common.h inclusion to sgcommon.h
 *
 * Revision 1.11  2001/09/07 23:30:50  dutile
 * Added ptr to graph-node in sg_dev
 *
 * Revision 1.10  2001/09/07 00:45:20  dutile
 * Add fabric instance (void) pointer in sg_dev struct.
 *
 * Revision 1.9  2001/09/05 19:23:04  dutile
 * Add destination channel cache for shareable resource mgmt support of
 * dest. channels.
 *
 * Revision 1.8  2001/08/24 02:14:16  dutile
 * Added VPD ELP defines (ELPID's) and expanded sw_spc_elp to include it.
 * Added Event Dispath Register defines (initial ones for sgevent.c).
 *
 * Revision 1.7  2001/04/16 21:53:32  dutile
 * mods for per-fid connections
 *
 * Revision 1.6  2001/03/30 02:04:54  mcmaster
 * Added event_turn_cache into sg_dev structure
 *
 * Revision 1.5  2001/02/10 00:14:24  dutile
 * Added flags field to sg_dev_t; may use it for scanning,
 * other reasons to flag/tag the sg-dev
 *
 * Revision 1.4  2000/12/19 00:25:38  dutile
 * add os_handle to sg_dev_t
 *
 * Revision 1.3  2000/11/13 15:09:35  mcmaster
 * Fixed Stargen vendor ID
 * Defined CSR_ELP for sw_spc structure
 *
 * Revision 1.2  2000/10/30 16:19:15  mcmaster
 * Added vendor ID's
 *
 * Revision 1.1  2000/10/20 23:04:07  mcmaster
 * Many changes from sgdevice.h (more architected now)
 *
 * Revision 1.2  2000/10/02 12:50:47  dutile
 * added struct architecture-defined def's & related code
 *
 * Revision 1.1  2000/09/28 20:42:04  dutile
 * Initial support for device initialization
 *
 *
 * $EndLog$
 */
#endif  /* __SGDEVGEN_H__ */

