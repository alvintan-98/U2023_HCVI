#ifndef __SGMCAST_H__
#define __SGMCAST_H__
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
 * @(#)$RCSfile: sgmcast.h,v $ $Revision: 1.7 $ (StarGen) $Date: 2002/01/08 17:07:58 $
 */

#include "sgcommon.h"
#include "sgconn.h"

#ifdef __cplusplus
extern "C" {
#endif

/* structures used for internal representation of multicast groups */

     typedef struct _sg_mcast_member {
          U64                       trans_addr;
          sg_fid_t                  fid;
          void                     *sg_dev;           /* sg_dev_t, compiler... */
          sg_turn_path_t            turn_path;
          U32                       opctl_dest_index; /* opctl member index */
          struct _sg_mcast_member  *next;
     } sg_mcast_member_t;

     typedef struct _sg_mcast_group {
          void    *make_group;    /* sg_mcast_make_group_t*, compiler... */  
          void    *src_sg_dev;    /* sg_dev_t, compiler... */
          U16      exit_ports;    /* cache of exit ports used by this group */
          U32      build_state;
          void    *src_non_arch[4]; /* used for non-architected mcast 
                                     * information that is pertinent to the 
                                     * source node.
                                     */
          sg_mcast_member_t       *members;
          struct _sg_mcast_group  *next;
     } sg_mcast_group_t;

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
#define SG_MCAST_MAKE_GRP_MALLOC_DONE     0x00000002
#define SG_MCAST_GRP_NUM_RALLOC_DONE      0x00000004
#define SG_MCAST_LIST_CONV_DONE           0x00000008
#define SG_MCAST_DEVGEN_DONE              0x00000010
#define SG_MCAST_DEVDEP_DONE              0x00000020
#define SG_MCAST_SGF_DONE                 0x00000040
#define SG_MCAST_GRP_LINK_DONE            0x00000080


#ifdef __cplusplus
}
#endif


/*
 */
#endif
