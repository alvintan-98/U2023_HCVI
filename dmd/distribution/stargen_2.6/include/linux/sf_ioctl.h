#ifndef __SF_IOCTL_H__
#define __SF_IOCTL_H__
/*
 * Copyright 1999-2004 StarGen, Inc. All rights reserved.
 * 
 * This  source code ("Original  Source Code")  is furnished  by StarGen,
 * Inc.  ("StarGen") under this license agreement ("License"), and may be
 * used and  copied only  in accordance with  the terms of  this License.
 * Any  use or  copying  of  the Original  Source  Code constitutes  your
 * agreement to be bound by the terms of this License.
 * 
 * License Grant.  Subject  to the terms of this  License, StarGen hereby
 * grants  to you  a non-exclusive,  non-transferable, non-sublicensable,
 * royalty-free license:
 * 
 * (i)  to internally  reproduce, display,  modify and  create derivative
 * works from the Original Source  Code ("Derivative Works") for the sole
 * purpose of creating your products (Original Source Code and Derivative
 * Works hereinafter referred to collectively as "Source Code");
 * 
 * (ii) to  internally create, reproduce and distribute  object code from
 * the Source Code ("Object Code")  for the sole purpose of creating your
 * products;
 * 
 * (iii) to externally distribute copies of the Object Code solely to end
 * users of  your products  ("End Users") and  only in bundled  form with
 * your products; and
 * 
 * (iv) to modify the documentation and other materials or items provided
 * with the  Original Source Code ("Documentation") and  to reproduce and
 * distribute internally such modified documentation in any form;
 * 
 * provided that  all such End Users agree  to be bound by  a written end
 * user  software  licensing agreement  containing  terms and  conditions
 * consistent with  this License and  no less restrictive than  those set
 * forth in your  standard End User software licensing  agreement.  In no
 * event  may  you  distribute  externally  any of  the  Source  Code  or
 * Documentation.   You are  permitted  to make  a  reasonable number  of
 * copies of  the Source Code  and Object Code  (collectively "Software")
 * and Documentation, provided that all such copies are for your internal
 * use and provided  further that you include all  of StarGen's copyright
 * and other proprietary notices on  each copy.  You may use the Software
 * solely on  systems with  StarFabric attached consisting  of components
 * designed  and manufactured  for StarFabric  topologies.   This license
 * grant is limited  to StarGen's intellectual property rights  in and to
 * the  Software  and  Documentation  and  does  not  include  any  other
 * copyright, patent or intellectual  property rights.  All copies of the
 * Software and  Documentation are subject  to this License.   All rights
 * not expressly granted herein are reserved.
 * 
 * Proprietary Rights. The Software and Documentation are the property of
 * StarGen or its licensors and are protected by copyright, patent and/or
 * other applicable laws.  No title or ownership in or to the Software or
 * Documentation is transferred to you.  All intellectual property rights
 * associated with  the Derivative  Works and any  modified documentation
 * created by you (but not the products developed by you using the Source
 * Code) shall be owned by StarGen; provided, however, that StarGen shall
 * have no  rights independently to distribute any  such Derivative Works
 * externally  to any  third parties.   Your right  to use  and  copy the
 * Derivative  Works is subject  to the  terms of  the license  grant set
 * forth in  this License.  To  the extent you  may acquire any  right or
 * interest in the Derivative Works  by operation of law, you irrevocably
 * assign all such right and  interest exclusively to StarGen.  You agree
 * to  maintain all  portions of  the  Source Code,  and the  algorithms,
 * technology and know-how embodied therein and all documentation and any
 * other materials  or items related  thereto ("Proprietary Information")
 * in  confidence as  you  would your  own  confidential and  proprietary
 * material.  You shall not cause or permit disclosure of any Proprietary
 * Information to  any person other  than your employees  and consultants
 * whose  responsibilities require  access to  such material  without the
 * prior  written  consent  of  StarGen.   You  may  not  use  the  name,
 * trademark, trade name  or logo of StarGen in  advertising or publicity
 * pertaining to distribution of  the Software without the specific prior
 * written permission of StarGen.  You must prominently mark, as not part
 * of the original and not provided by StarGen, all modifications made to
 * the Software.
 * 
 * Restrictions. You shall not:
 * 
 * 1) Copy  the  Software or  Documentation  in  any  manner or  for  any
 * purpose, except as permitted in this License;
 * 
 * 2) Resell  or  distribute the  Software,  or  any  copy, by  transfer,
 * lease,loan or any other means, or  make it available for use by others
 * in  any time-sharing,  service  bureau or  other similar  arrangement,
 * except as permitted in this License; or
 * 
 * 3) Disclose  or use  and  Proprietary Information  of  StarGen in  any
 * manner other than as expressly authorized in this License.
 * 
 * Term and Termination. This License is effective until terminated. Your
 * rights under this License  will terminate automatically without notice
 * from  StarGen if you  fail to  comply with  any of  the terms  of this
 * License, and  upon termination of  this License, you will  destroy all
 * copies of the  Software and Documentation in your  possession or under
 * your control.
 * 
 * Disclaimer of  Warranties. THE  SOFTWARE IS LICENSED  TO YOU  "AS IS",
 * WITH NO  GUARANTY OR WARRANTY  OF ANY KIND.  STARGEN  HEREBY DISCLAIMS
 * ALL   REPRESENTATIONS  AND   WARRANTIES   WHATSOEVER,  WHETHER   ORAL,
 * EXPRESSED,  IMPLIED,  STATUTORY  OR  OTHERWISE, WITH  RESPECT  TO  THE
 * SOFTWARE, DOCUMENTATION  AND ANY OTHER MATERIALS OR  ITEMS PROVIDED IN
 * CONNECTION  WITH  THIS  LICENSE,  INCLUDING, WITHOUT  LIMITATION,  ALL
 * IMPLIED  WARRANTIES  OF  MERCHANTABILITY,  FITNESS  FOR  A  PARTICULAR
 * PURPOSE, TITLE, AND  NON-INFRINGEMENT OF INTELLECTUAL PROPERTY RIGHTS,
 * OR  ARISING FROM  COURSE OF  DEALING, COURSE  OF USAGE,  OR  COURSE OF
 * PERFORMANCE.  YOUR USE OF  AND RELIANCE ON THE SOFTWARE, DOCUMENTATION
 * AND ANY OTHER SUCH MATERIALS OR ITEMS IS SOLELY AT YOUR OWN RISK.  THE
 * SOFTWARE, DOCUMENTATION AND ANY OTHER  SUCH MATERIALS OR ITEMS ARE NOT
 * ERROR FREE.  THE ENTIRE RISK AS  TO THE QUALITY AND PERFORMANCE OF THE
 * SOFTWARE  IS   WITH  YOU.   THE   INFORMATION  IN  THE   SOFTWARE  AND
 * DOCUMENTATION IS  SUBJECT TO CHANGE WITHOUT NOTICE  AND CONSTITUTES NO
 * COMMITMENT BY STARGEN TO PROVIDE ANY SUPPORT OR DEVELOPMENT, EXCEPT AS
 * OTHERWISE EXPLICITLY SET FORTH IN  A SUPPORT AGREEMENT BETWEEN YOU AND
 * STARGEN WITH RESPECT TO THE SOFTWARE.  EXCEPT AS OTHERWISE PROVIDED IN
 * ANY SUCH  SUPPORT AGREEMENT, SHOULD THE SOFTWARE  PROVE DEFECTIVE, YOU
 * ASSUME THE COST OF ALL NECESSARY SERVICING, REPAIR OR CORRECTION.
 * 
 * Limitation of  Liability. IN  NO EVENT SHALL  STARGEN OR  ITS PARENTS,
 * SUBSIDIARIES, AFFILIATES, SHAREHOLDERS, DIRECTORS, OFFICERS, EMPLOYEES
 * OR AGENTS  (COLLECTIVELY, "LICENSOR")  BE LIABLE TO  YOU OR  ANY THIRD
 * PARTY  FOR ANY  DAMAGES OF  ANY NATURE  WHATSOEVER  INCLUDING, WITHOUT
 * LIMITATION,    ANY    INDIRECT,    SPECIAL,   INCIDENTAL,    PUNITIVE,
 * CONSEQUENTIAL,  EXEMPLARY  OR  SIMILAR  DAMAGES,  INCLUDING,  BUT  NOT
 * LIMITED  TO, DAMGAGES FOR  LOSS OF  PROFITS, REVENUES,  SAVINGS, DATA,
 * COVER,  LOSS OF  OR  INTERRUPTION OF  BUSINESS  ARISING OUT  OF OR  IN
 * CONNECTION  WITH THIS  LICENSE  OR THE  USE  OR INABILITY  TO USE  THE
 * SOFTWARE, DOCUMENTATION  OR ANY OTHER  MATERIALS OR ITEMS  PROVIDED IN
 * CONNECTION  WITH THIS  LICENSE.   THIS LIMITATION  OF LIABILITY  SHALL
 * APPLY EVEN  IF: (I)  LICENSOR WAS ADVISED  OF THE POSSIBILITY  OF SUCH
 * DAMAGES AND/OR SUCH DAMAGES WERE  FORESEEABLE; (II) THERE IS A FAILURE
 * OF ESSENTIAL PURPOSE OF A LIMITED REMEDY; OR (III) LICENSOR ENGAGED IN
 * NEGLIGENCE  OR GROSS  NEGLIGENCE, AND  IRRESPECTIVE OF  THE  THEORY OF
 * LIABILITY.   IN NO  EVENT SHALL  THE AGGREGATE  LIABILITY  OF LICENSOR
 * EXCEED THE AMOUNT PAID TO STARGEN FOR THE SOFTWARE.
 * 
 * Indemnification. You will indemnify, defend and hold Licensor harmless
 * from and against  any and all losses resulting from  or arising out of
 * any  action brought  by any  third party  against  Licensor, including
 * costs  and reasonable  attorneys' fees,  in connection  with  the use,
 * modification or  distribution of the Software or  any derivative works
 * thereof or any breach of the terms of this License.
 * 
 * Trademarks.   STARGEN  and  STARFABRIC  are registered  trademarks  of
 * StarGen, Inc.
 * 
 * General.  This License is governed  by the laws of the Commonwealth of
 * Massachusetts  and  the  United   States.   You  understand  that  the
 * Software, the  information contained therein and  in the Documentation
 * may be subject  to restrictions on export, including,  but not limited
 * to, under the Export Administration  Regulations of the U.S. Bureau of
 * Export  Administration, in  addition to  restrictions imposed  by this
 * License.   You agree  to  comply  with all  such  restrictions at  all
 * times. If any provision of  this agreement is determined to be invalid
 * under any applicable  statute or rule of law, it is  to that extent to
 * be  deemed omitted,  and the  balance  of the  agreement shall  remain
 * enforceable.
 * 
 * This License constitutes the entire agreement between the parties with
 * respect to  the Software licensed hereunder and  the Documentation and
 * supersedes all prior  or contemporaneous understandings regarding such
 * subject  matter.  Any  amendments must  be  in writing  and signed  by
 * StarGen.
 * 
 *
 */
#include "sgprims.h"
#include "sggraph.h"

/*
 * @(#)$RCSfile: sf_ioctl.h,v $ $Revision: 1.13.2.6.2.1 $ (StarGen) $Date: 2003/12/23 21:09:18 $
 */


/*
 * Defines for use with IOCT_DEBUG to set printk's
 * in driver framework modules & FPL modules.
 *
 * 32-bit arg used in IOCT_DEBUG if formatted as:
 *
 *  31                  16  15               0
 * ++++++++++++++++++++++++++++++++++++++++++++
 * |OP|  DEBUG-OBJECT     |     DEBUG-TAG     |
 * +----------------------+-------------------+
 *
 * where:
 *   OP = Operation - set or clear
 *   DEBUG-OBJECT = one of the defines in sgcommon.h,
 *                   like SG_DRIVER_OBJECT, SG_FABRIC_OBJECT, etc.
 *   DEBUG-TAG = one of the tags in sgcommon.h
 *               like SG_DBG_INFO, SG_DBG_WARNING, etc.
 *
 * if debug-object set to all 1's, then all
 * objects are set to the debug-tag value.
 */
/*
 * top-most bit defines operation: 1 = set; 0 = clear
 */
#define SF_DEBUG_OPCODE_MASK  0x80000000
#define SF_DEBUG_CLEAR_OPCODE 0
#define SF_DEBUG_SET_OPCODE   0x80000000
#define SF_DEBUG_OBJECT_MASK  0x7FFF0000
#define SF_DEBUG_OBJECT_SHIFT 16
#define SF_DEBUG_TAG_MASK     0x0000FFFF
#define SF_DEBUG_TAG_SHIFT    0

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
#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
     U32        buf;
#else
     void       *buf;
#endif
} sf_reg_val_ioctl_t; // Kernel def when called by 32 bit apps

#ifdef __KERNEL__
typedef
struct _sf_reg_val_ioctl_t_64 {
     int	version;
     int	num_regs;
     int	per_reg_size;	/* 1/byte, 2/word, 4/dword       */
     int	offset;		/* from SPC header of node/fid   */
     sg_fid_t	fid;
     void       *buf;
} sf_reg_val_ioctl_t_64; // Kernel def when called by 64 bit apps
#endif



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



/*
 * IOCTL struct use:
 *  -- To get the SDK version.
 */
typedef
struct _sf_get_drvr_version_ioctl_t {
     int	version;
     U32	drvr_version;
} sf_get_drvr_version_ioctl_t;



/*
 * IOCTL struct use:
 * -- create a (memory-mapped) connection between two StarFabric nodes
 */
typedef
struct _sf_make_conn_ioctl_t {
     int		version;
     sg_path_spec_t	path_spec;
} sf_make_conn_ioctl_t ;

/*
 * IOCTL struct use:
 * -- remove a (memory-mapped) connection between two StarFabric nodes
 */
/* same struct as make_conn */
typedef sf_make_conn_ioctl_t sf_remove_conn_ioctl_t;

/*
 * IOCTL struct use:
 * -- set connection attributes between two StarFabric nodes
 */
/* same struct as make_conn */
typedef sf_make_conn_ioctl_t sf_attr_conn_ioctl_t;



/*
 * IOCTL struct use:
 * -- set connection attributes between two StarFabric nodes
 */
/* same struct as make_conn */
typedef sf_make_conn_ioctl_t sf_get_path_ioctl_t;


/* IOCTL struct use:
 * -- get list of paths possible between a src & dst fid
 */
typedef 
struct _sf_get_path_list_ioctl_t {
     int		version;
#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
     U32	path_spec;
     U32	path_list;
#else
     sg_path_spec_t*	path_spec;
     sg_turn_path_t*	path_list;
#endif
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
#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
     U32	path_spec;
#else
     sg_path_spec_t*	path_spec;
#endif
     sg_port_path_t	port_path[SG_MAX_PORT_PATH_LENGTH];
} sf_get_port_path_ioctl_t;


/*
 * IOCTL struct use:
 * -- allocate a destination channel
 */
typedef
struct _sf_alloc_dst_ch_ioctl_t {
     int		version;
     sg_path_spec_t	path_spec;
} sf_alloc_dst_ch_ioctl_t ;

/* -- deallocate a destination channel */
typedef sf_alloc_dst_ch_ioctl_t sf_dealloc_dst_ch_ioctl_t;


/*
 * IOCTL struct use:
 * -- make a multicast group
 */
typedef
struct _sf_make_mcast_ioctl_t {
     int		version;
     sg_mcast_spec_t	mcast_spec;
} sf_make_mcast_ioctl_t;

/*
 * IOCTL struct use:
 * -- remove a (member of) multicast group
 */
typedef sf_make_mcast_ioctl_t sf_remove_mcast_ioctl_t;

/*
 * IOCTL struct use:
 *  -- To get max number of mcast groups in a fabric, as
 *     well as how many valid groups that max. number contains, so
 *     a user-level program can do a loop of get_mcast_group calls
 */
typedef
struct _sf_get_max_mcast_num_ioctl_t {
     int	version;
     U32	max_mcast_num;
} sf_get_max_mcast_num_ioctl_t;

/*
 * IOCTL struct use:
 * -- To get 
 */
typedef
struct _sf_get_nxt_mcast_group_ioctl_t {
     int              version;
     int	      group_state_stamp;     /* user check against prev. call */
     int              member_state_stamp;    /* user check against prev. call */
     U32              prev_mcast_group_num;  /* conn-id of prev. get-nxt-conn */
     sg_fid_t         prev_member_fid;
     sg_mcast_spec_t  mcast_spec;	  /* attributes of this mcast connection */
} sf_get_nxt_mcast_group_ioctl_t;
typedef sf_get_nxt_mcast_group_ioctl_t sf_get_nxt_mcast_group_member_ioctl_t;


/*
 * IOCTL structs for Bandwidth reservation -- 
 * -- BW reserv. uses same protocol as multicast, thus, uses
 *    same structs.
 */
typedef struct _sf_bw_reserv_ioctl_t {
     int	  version;
     sg_bw_spec_t bw_spec;
} sf_bw_reserv_ioctl_t;
	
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
#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
     U32	buf;
#else
     void*	buf;
#endif
     sg_conn_handle_t conn_handle;
} sf_conn_access_ioctl_t;



/* for backward compat. to orig. decl that used "sg" instead of "sf" */
typedef sf_conn_access_ioctl_t sg_conn_access_ioctl_t;
typedef sf_get_nxt_node_ioctl_t sg_get_nxt_node_ioctl_t;
typedef sf_get_nxt_conn_ioctl_t sg_get_nxt_conn_ioctl_t;
typedef sf_reg_val_ioctl_t sg_reg_val_ioctl_t;
typedef sf_get_lfid_ioctl_t sg_get_lfid_ioctl_t;
typedef sf_make_conn_ioctl_t sg_make_conn_ioctl_t;
typedef sf_remove_conn_ioctl_t sg_remove_conn_ioctl_t;
typedef sf_attr_conn_ioctl_t sg_attr_conn_ioctl_t;
typedef sf_get_path_ioctl_t sg_get_path_ioctl_t;
typedef sf_make_mcast_ioctl_t sg_make_mcast_ioctl_t;
typedef sf_remove_mcast_ioctl_t sg_remove_mcast_ioctl_t;
typedef sf_bw_reserv_ioctl_t sg_bw_reserv_ioctl_t;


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
#ifdef __KERNEL__
#define SF_IOCG_REG_VAL_64	_IOR(SF_IOC_MAGIC, 30, sf_reg_val_ioctl_t_64)
#define SF_IOCS_REG_VAL_64	_IOW(SF_IOC_MAGIC, 31, sf_reg_val_ioctl_t_64)
#endif
/*
 * ************* FOR DEBUG-USE ONLY ***************
 *
 */
#define SF_IOCG_CONN_ACCESS	_IOR(SF_IOC_MAGIC, 38, sf_conn_access_ioctl_t)
#define SF_IOCS_CONN_ACCESS	_IOW(SF_IOC_MAGIC, 39, sf_conn_access_ioctl_t)
/* *************                    *************** */

#define SF_IOCG_LFID		_IOR(SF_IOC_MAGIC, 40, sf_get_lfid_ioctl_t)

#define SF_IOCG_DRVR_VERSION	_IOR(SF_IOC_MAGIC, 50, sf_get_drvr_version_ioctl_t)

#define SF_IOCS_MAKE_CONN	_IOW(SF_IOC_MAGIC, 80, sf_make_conn_ioctl_t)
#define SF_IOCD_REMOVE_CONN	_IOW(SF_IOC_MAGIC, 81, sf_remove_conn_ioctl_t)
#define SF_IOCS_ATTR_CONN	_IOW(SF_IOC_MAGIC, 82, sf_attr_conn_ioctl_t)
#define SF_IOCG_PATH		_IOR(SF_IOC_MAGIC, 83, sf_get_path_ioctl_t)
#define SF_IOCG_PATH_LIST	_IOR(SF_IOC_MAGIC, 84, sf_get_path_list_ioctl_t)
#define SF_IOCG_PORT_PATH	_IOR(SF_IOC_MAGIC, 85, sf_get_port_path_ioctl_t)
#define SF_IOCS_DST_CH		_IOW(SF_IOC_MAGIC, 86, sf_alloc_dst_ch_ioctl_t)
#define SF_IOCD_DST_CH		_IOW(SF_IOC_MAGIC, 87, sf_dealloc_dst_ch_ioctl_t)

#define SF_IOCS_MAKE_MCAST	_IOW(SF_IOC_MAGIC, 90, sf_make_mcast_ioctl_t)
#define SF_IOCD_REMOVE_MCAST	_IOW(SF_IOC_MAGIC, 91, sf_remove_mcast_ioctl_t)
#define SF_IOCG_MAX_MCAST_NUM   _IOR(SF_IOC_MAGIC, 92, sf_get_max_mcast_num_ioctl_t)
#define SF_IOCG_NXT_MCAST_GROUP _IOR(SF_IOC_MAGIC, 94, sf_get_nxt_mcast_group_ioctl_t)
#define SF_IOCG_NXT_MCAST_GROUP_MEMBER _IOR(SF_IOC_MAGIC, 95, sf_get_nxt_mcast_group_member_ioctl_t)

#define SF_IOCS_BW_RESERV	_IOW(SF_IOC_MAGIC, 100, sf_bw_reserv_ioctl_t)
#define SF_IOCD_BW_RESERV	_IOW(SF_IOC_MAGIC, 101, sf_bw_reserv_ioctl_t)
#define SF_IOCS_MAKE_CONN_WR_MSG _IOW(SF_IOC_MAGIC, 110, sf_make_conn_wr_msg_ioctl_t)
#define SF_IOCD_REMOVE_CONN_WR_MSG _IOW(SF_IOC_MAGIC, 111, sf_remove_conn_wr_msg_ioctl_t)
#define SF_IOCS_SEND_WR_MSG	_IOW(SF_IOC_MAGIC, 112, sf_send_wr_msg_ioctl_t)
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
