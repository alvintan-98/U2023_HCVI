#ifndef __SGMCAST_H__
#define __SGMCAST_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: sgmcast.h,v $ $Revision: 1.11 $ (StarGen) $Date: 2004/07/02 15:40:10 $
 */

#include "sgcommon.h"
#include "sgconn.h"

#ifdef __cplusplus
extern "C" {
#endif

/* structures used for internal representation of multicast groups */

     typedef struct _sg_mcast_dest {
          U64        trans_addr;
          sg_fid_t   fid;
          U16        rsvd;
          U16        flags;
          U32        path_prot[MAX_PROT_PATH];
          U32        status;
          sg_turn_path_t turn_path;
          void*      resp_frame_bufp;  /* ptr to buf to copy response frame to */
     } sg_mcast_dest_t;

     typedef U64 sg_mcast_handle_t;
     
     typedef struct _sg_mcast_spec {
          sg_fid_t           src_fid;
          U16                src_channel;
          U32                mcast_group_num;
          U32                member_count;
          sg_mcast_dest_t   *members;
          sg_mcast_handle_t  mcast_handle;
          U16                bandwidth;
          U16                dest_channel;
          U32                flags;
          U64                size;
          sg_path_spec_t     path_spec;
     } sg_mcast_spec_t;
     typedef sg_mcast_spec_t sg_mcast_make_group_t;

     typedef struct _sg_mcast_member {
          U64                       trans_addr;
          U32                       path_prot[MAX_PROT_PATH];
          sg_fid_t                  fid;
          U16                       rsvd;
          U16                       flags;
          void                     *sg_dev;           /* sg_dev_t, compiler... */
          sg_turn_path_t            turn_path;
          U32                       opctl_dest_index; /* opctl member index */
          struct _sg_mcast_member  *next;
     } sg_mcast_member_t;

     typedef struct _sg_mcast_group {
          sg_mcast_spec_t         *mcast_spec;  /* sg_mcast_spec_t* */  
          void                    *src_sg_dev;  /* sg_dev_t, compiler... */
          U16                      exit_ports;  /* exit ports used by this group */
          U32                      build_state;
          U32                      mcast_member_state_stamp;
          sg_mcast_member_t       *members;
          struct _sg_mcast_group  *next;
     } sg_mcast_group_t;

     /*
      * struct attached to/removed from sg_dev when mcast group made/created
      * -- used for dynamic/hot remove housekeeping
      */
     typedef struct _sg_mcast_group_node {
          sg_mcast_group_t            *mcast_group;  /* mcast_group sg_dev is part of */
          struct _sg_mcast_group_node *next;
     } sg_mcast_group_node_t;

/*
 * mcast build state flags.  Used for teardown.  The order of these flags indicates
 * the order that the mcast instance was built in and this order should be reversed
 * for teardown.
 */
#define SG_MCAST_BUILD_STATE_MASK     0x0000ffff /* mcast object build state bits */
#define SG_MCAST_DEVGEN_STATE_MASK    0x00ff0000
#define SG_MCAST_DEVDEP_STATE_MASK    0xff000000

/* SG_MCAST_BUILD_STATE_MASK definitions */
#define SG_MCAST_GRP_MALLOC_DONE          0x00000001
#define SG_MCAST_MCAST_SPEC_MALLOC_DONE   0x00000002
#define SG_MCAST_GRP_NUM_RALLOC_DONE      0x00000004
#define SG_MCAST_LIST_CONV_DONE           0x00000008
#define SG_MCAST_DEVGEN_DONE              0x00000010
#define SG_MCAST_DEVDEP_DONE              0x00000020
#define SG_MCAST_DEVDEP_SRC_SETUP_DONE    0x00000100
#define SG_MCAST_SGF_DONE                 0x00000040
#define SG_MCAST_GRP_LINK_DONE            0x00000080
#define SG_MCAST_DST_CH_ALLOCATED         0x00010000 


#ifdef __cplusplus
}
#endif

/*
 * HISTORY
 * $Log: sgmcast.h,v $
 * Revision 1.11  2004/07/02 15:40:10  miano
 * Updated from sdk-1-2-fpl-patches
 * Includes all bug fixes through SDK 1.2.3
 *
 * Revision 1.10  2004/02/26 19:54:48  mcmaster
 * Merged with 1.2.2 release into head
 *
 * Revision 1.7.4.4.2.4  2004/04/13 21:51:01  miano
 * Untabify and indent
 *
 * Revision 1.7.4.4.2.3  2003/12/23 20:39:55  mcmaster
 * Added flags and turn_path to mcast structures
 *
 * Revision 1.7.4.4.2.2  2003/11/13 22:07:02  dutile
 * mods to remove an sgdev from mcast group when device hot-removed
 *
 * Revision 1.7.4.4.2.1  2003/10/24 18:04:22  dutile
 * Add mcast setup flag for SRC_SETUP
 *
 * Revision 1.9  2003/08/01 20:44:00  dutile
 * merge v1.2-almost-v1.2.1
 *
 * Revision 1.8  2003/06/11 15:00:08  evers
 * add build state flag indicating src mcast table setup
 *
 * Revision 1.7.4.4  2003/06/17 18:51:25  dutile
 * added mcast_member_state_stamp to make_group
 *
 * Revision 1.7.4.3  2003/06/06 20:11:23  dutile
 * Moved trans_addr to top of mcast_dest struct
 * to ease app's that copy this structure over networks.
 *
 * Revision 1.7.4.2  2003/06/04 23:51:47  dutile
 * add flags field to each member's dest-ch structure
 *
 * Revision 1.7.4.1  2003/06/02 23:23:21  dutile
 * mcast mods, cleanup, common code flows
 *
 * Revision 1.7  2002/01/08 17:07:58  mcmaster
 * indented according to k&r style, removed tabs, remove todo's, readying for release 1.0
 *
 * Revision 1.6  2001/11/20 22:25:34  dutile
 * removed commented-out include
 *
 * Revision 1.5  2001/09/27 18:09:44  evers
 * mcast: re-structure parameters and mcast data structures so calling interface
 * from mcast object to devgen and devdep objects is more consistent with
 * other objects.
 *
 * Revision 1.4  2001/09/25 18:45:01  evers
 * mcast teardown:
 *   - defines for...
 *
 * Revision 1.3  2001/09/17 16:58:49  evers
 * fixing for release
 *
 * Revision 1.2  2001/09/12 19:21:45  evers
 * Initial multicast checkin
 *   - definitions of multicast group and those used in
 *     creating mutlicast group
 *
 * Revision 1.1  2001/08/15 00:41:08  mcmaster
 * Created initial file in prims CVS
 *
 *
 *
 * $EndLog$
 */
#endif
