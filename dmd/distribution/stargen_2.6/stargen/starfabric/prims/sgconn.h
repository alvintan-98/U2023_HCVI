#ifndef __SGCONN_H__
#define __SGCONN_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: sgconn.h,v $ $Revision: 1.38 $ (StarGen) $Date: 2004/12/06 20:27:01 $
 */

#include "sgcommon.h"

#ifdef __cplusplus
extern "C" {
#endif
     
#define MAX_PROT_PATH   2
/*
 * Path &/or FID specification macros
 */
#define SG_MAX_PATH_LENGTH      7
#define SG_MAX_PORT_PATH_LENGTH 9
#define MAX_NUM_PORTS   8

/*
 * Path Spec 'flags' field definitions
 */
#define SG_PHYS_CONN_HANDLE         0x01 /* for phys-addr-based conn-handles */
#define SG_VIRTUAL_CONN_HANDLE      0x02 /* for pa->va translated conn-handles */
#define SG_ALTERNATE_PATH           0x04 /* for alternate path generation - secondary (obsolete) */
#define SG_SECONDARY_ALTERNATE_PATH 0x04 /* for alternate path generation - secondary */
#define SG_FIXED_PATH               0x08 /* for using path passed in to us */
#define SG_FID_TURN_PATH_FORMAT     0x10 /* fid-input-output path format     */
#define SG_PRIMARY_ALTERNATE_PATH   0x20 /* for alternate path generation - primary */
#define SG_OTHER_CONN_HANDLE        0x40 /* Handle with O/S control bits set in the upper dword */
#define SG_DRIVER_CONN_HANDLE       0x80 /* Handle created by the driver vs. an app */

/* Basic & common typedef's */
typedef U32 sg_fid_t;

typedef U64 sg_conn_handle_t;

/* FID-and-port-based path identification */
typedef struct _sg_fid_path_element {
     sg_fid_t      fid;
     U16   input_port;
     U16   exit_port;
} sg_fid_path_element_t;

/* Fabric ID Turn spec */
typedef U32 sg_turn_path_t;        /* In TURNS/TC/PFN/exit-port format */

/* Source spec */
typedef struct _sg_src_ch_info {
     sg_fid_t       fid;
     U8             flags;
     U8             channel;
     U16            pred_rd_amt;
     U64            trans_addr;
     void*          sg_dev; /* See "SGDEV_NOTE" below */
} sg_src_ch_info_t;

/*
 * bit flag definitions for dst_ch_info "flags" parameter
 */
#define SG_DST_SHAREABLE        (1 << 0)        /* bit 0 */
#define SG_DST_EXCLUSIVE        (1 << 1)        /* bit 1 */
#define SG_DST_GET_CHANNEL      (1 << 2)        /* bit 2 */
#define SG_DST_KEEP_CHANNEL     (1 << 3)        /* bit 3 */
#define SG_DST_PATH_PROT_0      (1 << 8)        /* bit 8 */
#define SG_DST_PATH_PROT_1      (1 << 9)        /* bit 9 */
#define SG_DST_IDENTITY_TRANSLATION     (1 << 10)   /* bit 10 */
#define SG_DST_USE_CHANNEL      (1 << 11)       /* bit 11 */
#define SG_DST_SET_PARAMS       (1 << 12)       /* bit 12 */
#define SG_DST_FIXED_PATH       (1 << 13)       /* only used for multicast */
#define NOT_IMMEDIATE_CHANNEL(PathSpec) \
                          ((PathSpec->dst.flags & SG_DST_USE_CHANNEL) == 0)   

/*
 * bit flag definitions for src_ch_info "flags" parameter
 */
#define SG_SRC_SHAREABLE        (0)             /* bit 0 = 0 */
#define SG_SRC_EXCLUSIVE        (1 << 0)        /* bit 0 = 1 */
#define SG_SRC_TRANSLATION      (1 << 1)        /* bit 1 */
#define SG_SRC_USE_CHANNEL      (1 << 2)        /* bit 2 */
#define SG_SRC_PRED_RD_AMT      (1 << 3)        /* bit 3 */
#define SG_SRC_WR_ACK           (1 << 4)        /* bit 4 */
#define SG_SRC_REQUEST_PREFETCHABLE (1 << 5)    /* bit 5 */

#define DST_CHAN_255_CHECK(PathSpec) ((PathSpec->dst.flags & SG_DST_USE_CHANNEL) && \
                                       (PathSpec->dst.channel == 255))

/* Destination spec */
typedef struct _sg_dst_ch_info {
     sg_fid_t      fid;            /* this fid                     */
     U16           channel;        /* dest channel number          */
     U16           flags;          /* dest. ch. related flags      */
     U32           path_prot[MAX_PROT_PATH]; /* accept. paths if prot. on */
     U64           trans_addr;     /* translated address           */
     void*         sg_dev;         /* See "SGDEV_NOTE" below       */
} sg_dst_ch_info_t;

/*
 * SGDEV_NOTE:
 *
 * Have to void* sg_dev instead of making it an sg_dev_t* because
 * sgdevgen.h includes sgconn.h to get sg_path_spec_t* definition
 * for sg_dev_t.
 */

/* Path Spec */
typedef struct _sg_path_spec {
     /* *** IF *** !=0, then valid conn_handle */
     /* *** IF *** ch255 dch, than points to sg_dev_t's SPC header base  */
     sg_conn_handle_t      conn_handle;
     sg_dst_ch_info_t      dst;
     U64                   size;
     U64                   ms_bits;
     sg_src_ch_info_t      src;
     U8                    CoS;
     U8                    version;
     U16                   flags;
     U16                   mcast_group;
     U16                   num_paths;
     U32                   gen_param[4];
     union {
          sg_turn_path_t         turn_path;
          sg_fid_path_element_t* fid_path_element;
     } u0;
} sg_path_spec_t;
     
typedef struct _sg_conn_node {
     struct _sg_conn_node* next;
     struct _sg_conn_node* alternate;
     sg_path_spec_t        path_spec;
} sg_conn_node_t;

typedef struct _sg_conn_traverse {
     sg_conn_node_t* next;
     U32             state_stamp;
} sg_conn_traverse_t;

          
#ifdef __cplusplus
}
#endif


/*
 * HISTORY
 * $Log: sgconn.h,v $
 * Revision 1.38  2004/12/06 20:27:01  miano
 * Add SG_DRIVER_CONN_HANDLE flag for connections created buring discovery/initialization
 *
 * Revision 1.30.2.5.2.6  2004/12/03 19:16:06  miano
 * Add SG_DRIVER_CONN_HANDLE flag to path_spec.
 * Integrity needs to know if the app or the drvier created the connection to free objects
 *
 * Revision 1.37  2004/07/02 21:54:47  miano
 * Merge w/patches
 *
 * Revision 1.30.2.5.2.5  2004/07/02 20:50:17  miano
 * Add SG_OTHER_CONN_HANDLE for Integrity
 *
 * Revision 1.36  2004/07/01 22:57:50  miano
 * Updated from sdk-1-2-fpl-patches w/out merge
 * Includes all bug fixes through SDK 1.2.3
 *
 * Revision 1.30.2.5.2.4  2004/04/14 21:38:18  miano
 * SG_SECONDARY_ALTERNATE_PATH replaces SG_ALTERNATE_PATH
 * Leave old one around for compatibility
 *
 * Revision 1.30.2.5.2.3  2004/04/14 21:27:17  miano
 * untabify and indent
 *
 * Revision 1.30.2.5.2.2  2004/03/19 19:46:01  dutile
 * Add primary alternate path-spec flag definition
 *
 * Revision 1.30.2.5.2.1  2003/12/23 20:36:38  mcmaster
 * Added fixed_path define for multicast
 *
 * Revision 1.30.2.5  2003/06/19 16:26:18  mcmaster
 * has a new alg on how to calc. num_stes to allocate.
 *
 * Revision 1.30.2.4  2003/06/02 23:22:55  dutile
 * mcast mods, cleanup, common code flows
 *
 * Revision 1.30.2.3  2003/05/28 20:54:24  dutile
 * Split of devdep_make_conn() into 3 parts: src_alloc, dst_ch, src_setup
 *
 * Revision 1.30.2.2  2003/04/24 21:46:33  dutile
 * Fix max array size for get_port_path
 *
 * Revision 1.30.2.1  2003/03/14 19:25:07  mcmaster
 * Repacked path_spec. ms_bits is now 64 bits.
 *
 * Revision 1.30  2002/10/04 21:02:28  mcmaster
 * Removed old comments
 *
 * Revision 1.29  2002/10/02 19:30:02  mcmaster
 * Moved SG_CONN_USE_FIXED_PATH flag bit to the path spec bits. Now called SG_FIXED_PATH
 * Moved SG_CONN_ALTERNATE_PATH flag bit to the path spec bits. Now called SG_ALTERNATE_PATH
 *
 * Revision 1.28  2002/09/13 21:55:30  dutile
 * fix dst.channel comment
 *
 * Revision 1.27  2002/08/22 19:46:02  dutile
 * Removed SG_DST_CH_INFO_FLAGS_xxx defines
 *
 * Revision 1.26  2002/08/07 22:22:44  mcmaster
 * Added alternate conn_node pointer for when there is one attached to the conn_node
 *
 * Revision 1.25  2002/07/09 17:33:31  dutile
 * (1) Replicate SG_DST_xxx defines to be SG_DST_CH_INFO_FLAGS_XXX
 *     for clarity, common naming format
 * (2) Added _SET_PARAMS to DST_CH_INFO_FLAGS
 *
 * Revision 1.24  2002/04/11 19:21:26  dutile
 * Added prefetchable src flag
 *
 * Revision 1.23  2002/04/01 22:07:28  dutile
 * Add source-info flags for src-channel(like) support
 *
 * Revision 1.22  2002/03/29 23:32:31  mcmaster
 * Merged in rel-1-0-a-sdk patches
 *
 * Revision 1.21.2.2  2002/03/25 16:44:18  mcmaster
 * Removed previous updates to allow for rel-1-0-patches
 *  for v1.0a release. Those changes will be adopted next
 * full version release v1.1.
 *
 * Changed name of rsvd in path_spec to version
 *
 * Revision 1.21.2.1  2002/03/15 23:06:22  mcmaster
 * Bumped src_info and dst_info to have U32 flags (from U8)
 * padded structures to be 64 bit aligned
 *
 * Revision 1.21  2002/01/08 17:07:58  mcmaster
 * indented according to k&r style, removed tabs, remove todo's, readying for release 1.0
 *
 * Revision 1.20  2002/01/03 20:21:29  mcmaster
 * Modified ste_index and bar_index in path_spec. It now is a generic array of 4 U32's.
 * Now use ARUBA_STE_INDEX and ARUBA_BAR_INDEX to retrieve these from
 * that path spec
 *
 * Revision 1.19  2001/10/19 23:05:12  dutile
 * Add VIRTUAL flag for path-spec
 *
 * Revision 1.18  2001/09/10 19:47:07  dutile
 * Change common.h inclusion to sgcommon.h
 *
 * Revision 1.17  2001/09/05 21:23:46  mcmaster
 * Moved turn defines into sggraph.h
 *
 * Revision 1.16  2001/06/08 22:52:31  mcmaster
 * Added support for destination channel sharing support (version x0.01)
 *
 * Revision 1.15  2001/05/25 16:52:40  serge
 * Added support for IDENTITY destination translation
 *
 * Revision 1.14  2001/05/04 19:09:05  dutile
 * Changes for physical conn-handle support
 *
 * Revision 1.13  2001/05/02 14:03:33  mcmaster
 * Added (SZ) multicast group into path_spec
 *
 * Revision 1.12  2001/04/23 22:01:11  dutile
 * Changes due to path_spec being saved in per-connection conn_node
 *
 * Revision 1.11  2001/04/20 14:04:43  mcmaster
 * Added ste_index and bar_index to path_spec
 *
 * Revision 1.10  2001/04/16 21:51:37  dutile
 * mods for per-fid connection lists
 *
 * Revision 1.9  2001/04/13 22:12:03  mcmaster
 * fixed exit port field in the fid type
 *
 * Revision 1.8  2001/03/09 21:52:24  dutile
 * mods for Linux driver integration
 *
 * Revision 1.7  2001/01/17 21:50:00  mcmaster
 * Added sg_conn_traverse struct for active connection traversal
 *
 * Revision 1.6  2001/01/10 21:49:47  dutile
 * Moved conn_node definition from sgconn.c to here
 * so it can be shared with non-FPL code
 *
 * Revision 1.5  2000/11/30 21:53:54  mcmaster
 * Changed src_ch and dst_ch to channel in path_spec
 * Added destination channel defines
 *
 * Revision 1.4  2000/11/14 18:48:56  mcmaster
 * fixed turn shift bug in turn macros
 *
 * Revision 1.3  2000/11/13 15:18:54  mcmaster
 * Fixed bug in SG_GET_TURN macro
 *
 * Revision 1.2  2000/10/30 16:09:57  mcmaster
 * Added sg_dev to destination structure
 * turn_path is no longer a pointer
 *
 * Revision 1.1  2000/10/20 22:54:32  mcmaster
 * Added connection object to primitives
 *
 *
 * $EndLog$
 */
#endif  /* __SGCONN_H__ */
