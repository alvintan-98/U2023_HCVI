#ifndef __SF_IOCTL_H__
#define __SF_IOCTL_H__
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
#include "sgprims.h"
#include "sggraph.h"

/*
 * @(#)$RCSfile: sf_ioctl.h,v $ $Revision: 1.13.2.1 $ (StarGen) $Date: 2003/01/10 20:26:27 $
 */


/*
 * IOCTL struct use:
 * a) pass in -1 as prev_fid when getting first node in the graph
 *    (which will be the root/local-fid node.
 * b) caller must check that successive calls have the same graph_state
 *    value; the ioctl does not keep state btwn successive calls.
 * c) Size of struct: 14 32-bit words (56 bytes)
 * d) If user-level code *only* wants to get graph state -- a timed
 *    poll or heart-beat check on possible state change of graph --
 *    could do a call with -1 as prev_fid; somewhat expensive way
 *    to get graph_state, since a potential 9-port adj_fid lookup
 *    is done in the kernel, when a simple state value is all that is needed.
 */
typedef
struct _sf_get_nxt_node_ioctl_t {
     int	version;	/* user check against prev. call */
     int	graph_state;	/* for user to check successive calls
				 * are for same graph state.
				 */
     sg_fid_t	prev_fid;	/* fid rtn'd on last get_nxt_node */
     sg_fid_t	curr_fid;	/* retrieved node's fid 	  */
     int	fid_type;	/* type: bridge or switch 	  */
     sg_fid_t	adj_fid_port[SG_GRAPH_COMP_PORT_MAX];
				/* array of adjacent nodes' fid   */
} sf_get_nxt_node_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_get_nxt_node_ioctl_t sg_get_nxt_node_ioctl_t;


/*
 * IOCTL struct use:
 * a) pass in -1 as prev_fid when getting first connection.
 * b) caller must check that successive calls have the same graph_state
 *    value; the ioctl does not keep state btwn successive calls.                      ; 
 * c) If user-level code *only* wants to get graph state -- a timed
 *    poll or heart-beat check on possible state change of graph --
 *    could do a call with -1 as prev_fid; somewhat expensive way
 *    to get graph_state, since a potential 9-port adj_fid lookup
 *    is done in the kernel, when a simple state value is all that is needed.
 */
typedef
struct _sf_get_nxt_conn_ioctl_t {
     int		version;
     int		conn_state;	/* user check against prev. call */
     sg_fid_t		src_fid;
     sg_conn_handle_t	prev_conn;	/* conn-id of prev. get-nxt-conn */
     sg_conn_handle_t	curr_conn;	/* conn-id for this get-nxt-conn */
     sg_path_spec_t	path_spec;	/* attributes of this connection */
} sf_get_nxt_conn_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_get_nxt_conn_ioctl_t sg_get_nxt_conn_ioctl_t;

/*
 * IOCTL struct use:
 * a) buf is user-va ptr to copy kernel data to (from on a _set_);
 * b) Can do single or n-register get (_set_)
 * c) size of each reg. access is 'per_reg_size';
 *    1->U8; 2->U16; 4->U32.  *NO* 8-byte get supported.
 * d) FPL &/or OS must ensure that (num_regs*per_reg_size) doesn't
 *    exceed register space of device (node spec'd by 'fid').
 * 
 */
typedef
struct _sf_reg_val_ioctl_t {
     int	version;
     int	num_regs;
     int	per_reg_size;	/* 1/byte, 2/word, 4/dword       */
     int	offset;		/* from SPC header of node/fid   */
     sg_fid_t	fid;
     void*	buf;
} sf_reg_val_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_reg_val_ioctl_t sg_reg_val_ioctl_t;

/*
 * IOCTL struct use:
 *  -- To get the fid of the local ARUBA that StarFabric
 *     discovery commenced.
 */
typedef
struct _sf_get_lfid_ioctl_t {
     int	version;
     sg_fid_t	local_fid;
} sf_get_lfid_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_get_lfid_ioctl_t sg_get_lfid_ioctl_t;

/*
 * IOCTL struct use:
 * -- create a (memory-mapped) connection between two StarFabric nodes
 */
typedef
struct _sf_make_conn_ioctl_t {
     int		version;
     sg_path_spec_t	path_spec;
} sf_make_conn_ioctl_t ;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_make_conn_ioctl_t sg_make_conn_ioctl_t;
/*
 * IOCTL struct use:
 * -- remove a (memory-mapped) connection between two StarFabric nodes
 */
/* same struct as make_conn */
typedef sf_make_conn_ioctl_t sf_remove_conn_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_remove_conn_ioctl_t sg_remove_conn_ioctl_t;
/*
 * IOCTL struct use:
 * -- set connection attributes between two StarFabric nodes
 */
/* same struct as make_conn */
typedef sf_make_conn_ioctl_t sf_attr_conn_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_attr_conn_ioctl_t sg_attr_conn_ioctl_t;

/*
 * IOCTL struct use:
 * -- set connection attributes between two StarFabric nodes
 */
/* same struct as make_conn */
typedef sf_make_conn_ioctl_t sf_get_path_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_get_path_ioctl_t sg_get_path_ioctl_t;

/* IOCTL struct use:
 * -- get list of paths possible between a src & dst fid
 */
typedef 
struct _sf_get_path_list_ioctl_t {
     int		version;
     sg_path_spec_t*	path_spec;
     sg_turn_path_t*	path_list;
     PS32		num_path_list_entries;
} sf_get_path_list_ioctl_t;

/* IOCTL struct use:
 * -- get a list of input_port-fid-exit_port that 
 *    comprises a path from a given path_spec
 */
typedef 
struct _sf_get_port_path_ioctl_t {
     int		version;
     S8			num_entries;
     sg_path_spec_t*	path_spec;
     sg_port_path_t	port_path[SG_MAX_PATH_LENGTH];
} sf_get_port_path_ioctl_t;

/*
 * IOCTL struct use:
 * -- make a multicast group
 */
typedef
struct _sf_make_mcast_ioctl_t {
     int		version;
     sg_mcast_spec_t	mcast_spec;
} sf_make_mcast_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_make_mcast_ioctl_t sg_make_mcast_ioctl_t;
/*
 * IOCTL struct use:
 * -- remove a (member of) multicast group
 */
typedef sf_make_mcast_ioctl_t sf_remove_mcast_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_remove_mcast_ioctl_t sg_remove_mcast_ioctl_t;

/*
 * IOCTL structs for Bandwidth reservation -- 
 * -- BW reserv. uses same protocol as multicast, thus, uses
 *    same structs.
 */
typedef struct _sf_bw_reserv_ioctl_t {
     int	version;
     sg_bw_spec_t bw_spec;
} sf_bw_reserv_ioctl_t;
	
/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_bw_reserv_ioctl_t sg_bw_reserv_ioctl_t;

/*
 * IOCTL struct use:
 * -- create a connection that allows a write
 *    to cause a wr-msg event at destination node
 */
typedef struct _sf_send_wr_msg_ioctl_t {
     int		version;
     sg_path_spec_t	path_spec;
     unsigned int	emu_num;
     unsigned int	wr_msg_data;
} sf_send_wr_msg_ioctl_t;
typedef sf_send_wr_msg_ioctl_t sf_make_conn_wr_msg_ioctl_t;
typedef sf_send_wr_msg_ioctl_t sf_remove_conn_wr_msg_ioctl_t;

/*
 * IOCTL struct use:
 *			***** DEBUG USE ONLY *****
 * Note: no valid conn-handle checking done; 
 *     : major security leak if enabled in starfabric.c driver
 *     : for use to test events, failovers, etc. with simple
 *       poke & probes.
 *     : variant of sg_reg_val_ioctl_ta
 *     : accesses are conn-handle wrt local-fid
 * a) buf is user-va ptr to copy kernel data to (from on a _set_);
 * b) Can do single or n-accesses (rd/get or wr/set)
 * c) size of each access is 'per_access_size';
 *    1->U8; 2->U16; 4->U32.  *NO* 8-byte supported.
 * d) FPL &/or OS must ensure that (num_access*per_access_size) doesn't
 *    exceed connection size (conn-handle + size in path-spec).
 */
typedef
struct _sf_conn_access_ioctl_t {
     int	version;
     int	num_access;
     int	per_access_size;	/* 1/byte, 2/word, 4/dword       */
     void*	buf;
     sg_conn_handle_t conn_handle;
} sf_conn_access_ioctl_t;

/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_conn_access_ioctl_t sg_conn_access_ioctl_t;


/* ioctl command definitions
 *
 * using Linux's Cxxx defines & formatting of ioctl command bits:
 *   31 30 29          16 15     8 7      0
 *  +--+--+--------------+--------+--------+
 *  |     |     size     |  type  | -dev-  |
 *  +--+--+--------------+--------+--------+
 *    \ /                           |
 *     V                            `--> device specific
 *  access mode
 */
/* define 'type' field in command param.; pick one
 * that isn't used in ioctl.h's, and semi-unique for
 * debug against other drivers.
 */

#define SF_IOC_MAGIC 's'

/*
 * SF_IOCN, where N can be:
 * S meaning "Set" using arg as ptr to set value(s)
 * T meaning "Tell" using arg as value
 * G meaning "Get" using arg as ptr to return buffer
 * Q meaning "Query" using arg as return value
 * D meaning "Delete" or "Destroy" using arg as ptr to object to remove
 */
#define SF_IOC_DISCOVER		_IO(SF_IOC_MAGIC,	0)
#define SF_IOCT_SCAN		_IO(SF_IOC_MAGIC,	1)
#define SF_IOC_LINK_RESET	_IO(SF_IOC_MAGIC,	2)
#define SF_IOCT_DEBUG		_IO(SF_IOC_MAGIC,	3)

#define SF_IOCG_NXT_NODE	_IOR(SF_IOC_MAGIC, 10, sf_get_nxt_node_ioctl_t)

#define SF_IOCG_NXT_CONN	_IOR(SF_IOC_MAGIC, 20, sf_get_nxt_conn_ioctl_t)

#define SF_IOCG_REG_VAL		_IOR(SF_IOC_MAGIC, 30, sf_reg_val_ioctl_t)
#define SF_IOCS_REG_VAL		_IOW(SF_IOC_MAGIC, 31, sf_reg_val_ioctl_t)
/*
 * ************* FOR DEBUG-USE ONLY ***************
 *
 */
#define SF_IOCG_CONN_ACCESS	_IOR(SF_IOC_MAGIC, 38, sf_conn_access_ioctl_t)
#define SF_IOCS_CONN_ACCESS	_IOW(SF_IOC_MAGIC, 39, sf_conn_access_ioctl_t)
/* *************                    *************** */

#define SF_IOCG_LFID		_IOR(SF_IOC_MAGIC, 40, sf_get_lfid_ioctl_t)

#define SF_IOCS_MAKE_CONN	_IOW(SF_IOC_MAGIC, 80, sf_make_conn_ioctl_t)
#define SF_IOCD_REMOVE_CONN	_IOW(SF_IOC_MAGIC, 81, sf_remove_conn_ioctl_t)
#define SF_IOCS_ATTR_CONN	_IOW(SF_IOC_MAGIC, 82, sf_attr_conn_ioctl_t)
#define SF_IOCG_PATH		_IOR(SF_IOC_MAGIC, 83, sf_get_path_ioctl_t)
#define SF_IOCG_PATH_LIST	_IOR(SF_IOC_MAGIC, 84, sf_get_path_list_ioctl_t)
#define SF_IOCG_PORT_PATH	_IOR(SF_IOC_MAGIC, 85, sf_get_port_path_ioctl_t)
#define SF_IOCS_MAKE_MCAST	_IOW(SF_IOC_MAGIC, 90, sf_make_mcast_ioctl_t)
#define SF_IOCD_REMOVE_MCAST	_IOW(SF_IOC_MAGIC, 91, sf_remove_mcast_ioctl_t)
#define SF_IOCS_BW_RESERV	_IOW(SF_IOC_MAGIC, 100, sf_bw_reserv_ioctl_t)
#define SF_IOCD_BW_RESERV	_IOW(SF_IOC_MAGIC, 101, sf_bw_reserv_ioctl_t)
#define SF_IOCS_MAKE_CONN_WR_MSG _IOW(SF_IOC_MAGIC, 86, sf_make_conn_wr_msg_ioctl_t)
#define SF_IOCD_REMOVE_CONN_WR_MSG _IOW(SF_IOC_MAGIC, 87, sf_remove_conn_wr_msg_ioctl_t)
#define SF_IOCS_SEND_WR_MSG	_IOW(SF_IOC_MAGIC, 88, sf_send_wr_msg_ioctl_t)
/*
 * Note: for debug, try to set upper-most bit as flag 
 */

/* reset module use-count to 0 so module can be unloaded  */
#define SF_IOC_SWRESET	_IO(SF_IOC_MAGIC, 0xF0)
/* reset bridge to fabric, which will cause a reset storm to the fabric */
#define SF_IOC_HWRESET	_IO(SF_IOC_MAGIC, 0xF4)


#ifdef _SG_SIM_CAPABLE_
/*
 * IOCTL struct use:
 * -- to pass register-access information
 * between driver & user-level program that does socket
 * i/f to hw simulation env.
 */
typedef struct _sf_reg_access_info_ {
     sg_conn_handle_t	conn_handle;
     U32	type;	/* type of xaction: read or write */
     U32	size;
     U32	data;	/* 32-bit data transfer only */
     U32	byte_enables;
} sf_reg_access_info_t;

typedef struct sim_reg_access_ioctl {
     U32 type;
     U32 offset; /* for all accesses -- IO,MEM,CFG     */
     U32 data;	 /* write or read data   */
     U32 data2;
     U32 status;
}sim_reg_access_ioctl_t;


/* Reg-access simulation support setup, use */
#define SF_IOC_SIMREG_START	_IO(SF_IOC_MAGIC,     0x80)
#define SF_IOC_SIMREG_GET	_IOR(SF_IOC_MAGIC,    0x81, sim_reg_access_ioctl_t)
#define SF_IOC_SIMREG_DONE	_IO(SF_IOC_MAGIC,     0x82)
#endif /* _SG_SIM_CAPABLE_ */


/*
 */
#endif	/* __SF_IOCTL_H__ */
