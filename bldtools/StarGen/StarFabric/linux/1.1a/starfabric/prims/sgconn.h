#ifndef __SGCONN_H__
#define __SGCONN_H__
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
 * @(#)$RCSfile: sgconn.h,v $ $Revision: 1.30 $ (StarGen) $Date: 2002/10/04 21:02:28 $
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
#define MAX_NUM_PORTS   8

/*
 * Path Spec 'flags' field definitions
 */
#define SG_PHYS_CONN_HANDLE     0x01    /* for phys-addr-based conn-handles */
#define SG_VIRTUAL_CONN_HANDLE  0x02    /* for pa->va translated conn-handles */
#define SG_ALTERNATE_PATH       0x04    /* for alternate path generation */
#define SG_FIXED_PATH           0x08    /* for using path passed in to us */
#define SG_FID_TURN_PATH_FORMAT 0x10    /* fid-input-output path format     */

/* Basic & common typedef's */
typedef 
U32 sg_fid_t;

typedef 
U64 sg_conn_handle_t;

/* FID-and-port-based path identification */
typedef 
struct _sg_fid_path_element {
     sg_fid_t      fid;
     U16   input_port;
     U16   exit_port;
} sg_fid_path_element_t;

/* Fabric ID Turn spec */
typedef U32 sg_turn_path_t;        /* In TURNS/TC/PFN/exit-port format */

/* Source spec */
typedef struct _sg_src_ch_info {
     U64            trans_addr;
     void*          sg_dev; /* See "SGDEV_NOTE" below */
     sg_fid_t       fid;
     U8             flags;
     U8             channel;
     U16            pred_rd_amt;
} sg_src_ch_info_t;

/*
 * bit flag definitions for dst_ch_info "flags" parameter
 */
#define SG_DST_SHAREABLE        (1 << 0)        /* bit 0 */
#define SG_DST_EXCLUSIVE        (1 << 1)        /* bit 1 */
#define SG_DST_PATH_PROT_0      (1 << 8)        /* bit 8 */
#define SG_DST_PATH_PROT_1      (1 << 9)        /* bit 9 */
#define SG_DST_IDENTITY_TRANSLATION     (1 << 10)   /* bit 10 */
#define SG_DST_USE_CHANNEL      (1 << 11)       /* bit 11 */
#define SG_DST_SET_PARAMS	(1 << 12)	/* bit 12 */

/*
 * bit flag definitions for src_ch_info "flags" parameter
 */
#define SG_SRC_SHAREABLE	(0)		/* bit 0 = 0 */
#define SG_SRC_EXCLUSIVE	(1 << 0)	/* bit 0 = 1 */
#define SG_SRC_TRANSLATION	(1 << 1)	/* bit 1 */
#define SG_SRC_USE_CHANNEL	(1 << 2)	/* bit 2 */
#define SG_SRC_PRED_RD_AMT	(1 << 3)	/* bit 3 */
#define SG_SRC_WR_ACK		(1 << 4)	/* bit 4 */
#define SG_SRC_REQUEST_PREFETCHABLE (1 << 5)	/* bit 5 */

#define DST_CHAN_255_CHECK(PathSpec) ((PathSpec->dst.flags & SG_DST_USE_CHANNEL) && \
                                       (PathSpec->dst.channel == 255))

/* Destination spec */
typedef 
struct _sg_dst_ch_info {
     U64           trans_addr;     /* translated address           */
     void*         sg_dev;         /* See "SGDEV_NOTE" below       */
     sg_fid_t      fid;            /* this fid                     */
     U16           channel;        /* dest channel number          */
     U16           flags;          /* dest. ch. related flags      */
     U32           path_prot[MAX_PROT_PATH]; /* accept. paths if prot. on */
} sg_dst_ch_info_t;

/*
 * SGDEV_NOTE:
 *
 * Have to void* sg_dev instead of making it an sg_dev_t* because
 * sgdevgen.h includes sgconn.h to get sg_path_spec_t* definition
 * for sg_dev_t.
 */

/* Path Spec */
typedef 
struct _sg_path_spec {
     /* *** IF *** !=0, then valid conn_handle */
     /* *** IF *** ch255 dch, than points to sg_dev_t's SPC header base  */
     sg_conn_handle_t      conn_handle;
     sg_src_ch_info_t      src;
     sg_dst_ch_info_t      dst;
     U64                   size;
     U8                    CoS;
     U8                    version;
     U16                   flags;
     U16                   mcast_group;
     U16                   num_paths;
     U32                   ms_bits;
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
 */
#endif  /* __SGCONN_H__ */
