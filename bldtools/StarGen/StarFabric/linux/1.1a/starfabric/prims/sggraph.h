#ifndef __SGGRAPH_H__
#define __SGGRAPH_H__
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
 * @(#)$RCSfile: sggraph.h,v $ $Revision: 1.16 $ (StarGen) $Date: 2002/08/15 21:37:58 $
 */

#include "sgprims.h"

#define SG_EP_SHIFT  2
#define SG_EP_MASK   0x1C
#define SG_GET_EP(Fid) (((Fid) & SG_EP_MASK) >> SG_EP_SHIFT)
#define SG_SET_EP(Fid, Ep) (((Fid)&(~SG_EP_MASK)) | ((Ep) << SG_EP_SHIFT))

#define SG_FID_PFN_SHIFT 5
#define SG_OCT_FID(Fid) ((Fid) >> SG_FID_PFN_SHIFT)
#define SG_SIZEOF_TURN  3
#define SG_TURN_MASK    0x7
     
#define SG_PFN_SHIFT  5
#define SG_PFN_MASK   0xE0
#define SG_GET_PFN(Fid) (((Fid) & SG_PFN_MASK) >> SG_PFN_SHIFT)
#define SG_SET_PFN(Fid, Pfn) (((Fid)&(~SG_PFN_MASK)) | ((Pfn) << SG_PFN_SHIFT))
/* the exit port is overloaded with the PFN field */
#define SG_EXIT_PORT_SHIFT SG_PFN_SHIFT
#define SG_EXIT_PORT_MASK  SG_PFN_MASK
#define SG_GET_EXIT_PORT(Turn_Path) \
        (((Turn_Path) & SG_EXIT_PORT_MASK) >> SG_EXIT_PORT_SHIFT)
#define SG_SET_EXIT_PORT(Turn_Path, Eport)                      \
        (((Turn_Path)&(~SG_EXIT_PORT_MASK)) | ((Eport) << SG_EXIT_PORT_SHIFT))

#define SG_TC_SHIFT  8
#define SG_TC_MASK   0x700
#define SG_GET_TC(Fid) (((Fid) & SG_TC_MASK) >> SG_TC_SHIFT)
#define SG_SET_TC(Fid, Tc) (((Fid)&(~SG_TC_MASK)) | ((Tc) << SG_TC_SHIFT))
#define SG_TURNS_SHIFT  11
#define SG_TURNS_MASK   0xFFFFF800
#define SG_GET_TURNS(Fid) (((Fid) & SG_TURNS_MASK) >> SG_TURNS_SHIFT)
#define SG_SET_TURNS(Fid, TURNS) (((Fid)&(~SG_TURNS_MASK)) | ((TURNS) << SG_TURNS_SHIFT))
     
#define SG_TURN0_SHIFT  11
#define SG_TURN0_MASK   (7 << SG_TURN0_SHIFT)
#define SG_GET_TURN(Fid, Turn_num) \
  ( ( ((Fid) >> SG_TURNS_SHIFT ) >> ((Turn_num)*SG_SIZEOF_TURN)) & SG_TURN_MASK)
#define SG_SET_TURN(Fid, Turn_num, Turn_val) \
  ( ( (Fid) & ~(SG_TURN_MASK << (((Turn_num)*SG_SIZEOF_TURN) + SG_TURNS_SHIFT) ) ) | \
      (((Turn_val) & SG_TURN_MASK) << ( ((Turn_num)*SG_SIZEOF_TURN) + SG_TURNS_SHIFT) ) )

/* TODO -- redefine the following macros in terms of SG_GET_TURN */
#define SG_GET_TURN0(Fid) (((Fid) & SG_TURN0_MASK) >> SG_TURN0_SHIFT)
#define SG_SET_TURN0(Fid, Turn0) (((Fid)&(~SG_TURN0_MASK)) | ((Turn0) << SG_TURN0_SHIFT))
#define SG_TURN1_SHIFT  14
#define SG_TURN1_MASK   (7 << SG_TURN1_SHIFT)
#define SG_GET_TURN1(Fid) (((Fid) & SG_TURN1_MASK) >> SG_TURN1_SHIFT)
#define SG_SET_TURN1(Fid, Turn1) (((Fid)&(~SG_TURN1_MASK)) | ((Turn1) << SG_TURN1_SHIFT))
#define SG_TURN2_SHIFT  17
#define SG_TURN2_MASK   (7 << SG_TURN2_SHIFT)
#define SG_GET_TURN2(Fid) (((Fid) & SG_TURN2_MASK) >> SG_TURN2_SHIFT)
#define SG_SET_TURN2(Fid, Turn2) (((Fid)&(~SG_TURN2_MASK)) | ((Turn2) << SG_TURN2_SHIFT))
#define SG_TURN3_SHIFT  20
#define SG_TURN3_MASK   (7 << SG_TURN3_SHIFT)
#define SG_GET_TURN3(Fid) (((Fid) & SG_TURN3_MASK) >> SG_TURN3_SHIFT)
#define SG_SET_TURN3(Fid, Turn3) (((Fid)&(~SG_TURN3_MASK)) | ((Turn3) << SG_TURN3_SHIFT))
#define SG_TURN4_SHIFT  23
#define SG_TURN4_MASK   (7 << SG_TURN4_SHIFT)
#define SG_GET_TURN4(Fid) (((Fid) & SG_TURN4_MASK) >> SG_TURN4_SHIFT)
#define SG_SET_TURN4(Fid, Turn4) (((Fid)&(~SG_TURN4_MASK)) | ((Turn4) << SG_TURN4_SHIFT))
#define SG_TURN5_SHIFT  26
#define SG_TURN5_MASK   (7 << SG_TURN5_SHIFT)
#define SG_GET_TURN5(Fid) (((Fid) & SG_TURN5_MASK) >> SG_TURN5_SHIFT)
#define SG_SET_TURN5(Fid, Turn5) (((Fid)&(~SG_TURN5_MASK)) | ((Turn5) << SG_TURN5_SHIFT))
#define SG_TURN6_SHIFT  29
#define SG_TURN6_MASK   (7 << SG_TURN6_SHIFT)
#define SG_GET_TURN6(Fid) (((Fid) & SG_TURN6_MASK) >> SG_TURN6_SHIFT)
#define SG_SET_TURN6(Fid, Turn6) (((Fid)&(~SG_TURN6_MASK)) | ((Turn6) << SG_TURN6_SHIFT))

#define SG_FID_RESET 0xFFFFFFE0
#define SG_FID_MASK  0xFFFFFFE0
#define SG_EXTRACT_FID(Val) ((Val) & SG_FID_MASK)

#define SG_INVALID_TURN_PATH 0xFFFFFFE0
typedef sg_fid_t sg_graph_fid_t;
typedef U32 CompType;


#define SG_GRAPH_COMP_PORT_MAX 9
typedef 
struct _sg_component_t
{
     CompType _tag;
     U32 state;
     sg_graph_fid_t _fid;
     sg_dev_t*  sg_dev;
     struct _sg_component_t* _port[SG_GRAPH_COMP_PORT_MAX];
} sg_component_t;

typedef sg_component_t sg_graph_node_t;

typedef 
struct _sg_path_component_pair
{
     sg_graph_fid_t _path;
     sg_component_t* _comp;
     struct _sg_path_component_pair* _next;
} sg_pcp_t;


typedef
struct _sg_traverse_t{
     int index;
     sg_pcp_t* next;
     U32 state_stamp;
} sg_traverse_t;

typedef
struct _sg_node_traverse_t{
     int index;
     sg_pcp_t* next;
     U32 state_stamp;
} sg_node_traverse_t;

typedef 
struct _sg_path_list_t {
     sg_turn_path_t path;
     struct _sg_path_list_t* next;
     struct _sg_path_list_t* prev;
} sg_path_list_t;

/*
 */
#endif

