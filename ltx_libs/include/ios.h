/* ios.h    - header file for ios wrappers
 */
/* 
 *          Copyright 1987 - 1988, LTX Corporation
 */
/*  Revision History: 
 *  
 *  01-25-94    JEC     - replaced /sys/ins/type_uids.ins.c with <apollo/type_uids.h>
 *                        removed #ifdef ANSI statements; will always be ANSI
 *  01-25-94    JEC     - attempted POSIX/sys5.3 fix,  Commented out
#include <util/ltx_trans_path.h>
 *                        #include "/sys/ins/type_uids.ins.c"  
 *  11-05-91    SKIP    ANSI TASK FORCE
 *  09-24-91    FLB     Changed conditional for including ios.h from __cplusplus to ANSI
 *  02-07-91    EYM     - modified for ansi c and c++
 *  11-26-88    Dick    - removed buf_size from ios_inq_path_name ()
 *  10-27-88    Dick    - added ios_cond_readln ()
 *  06-07-88    Dick    - completed IMPORTs
 *  04-27-88    Dick    - moved IOS_ID to base.h
 *  10-26-87    Dick    - original
 */
/*
 *  assumes:    "include/base.h"
 */              

#ifndef IOS_H 
#define IOS_H 

#include "include/base.h"

#ifndef apollo_ios_h
#include <apollo/ios.h> 
#endif

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


/* #include "/sys/ins/type_uids.ins.c" */
#include <apollo/type_uids.h>  


#define IOS_SEEK_KEY    ios_$seek_key_t
#define IOS_SHORT_KEY   LCOUNT
#define IOS_CONN_FLAGS  ios_$conn_flag_set
#define IOS_MGR_FLAGS   ios_$mgr_flag_set
#define IOS_OBJ_FLAGS   ios_$obj_flag_set
                 
#define IOS_EOF         ((TEXT *) 0xFFFFFFFF)

/* Exported routines */

#ifndef EXCLUDE_PROTOTYPES
        /* Place object prototypes here */


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */

extern    VOID ios_change_path_name 
    (
    IOS_ID  id,
    TEXT    *new_name,
    ASTAT   *status
    );
extern    VOID ios_close 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    IOS_ID ios_create 
    (
    TEXT                *name,
    UID                 uid_type,
    ios_$create_mode_t  create_opts,
    ios_$open_options_t open_opts,
    ASTAT               *status
    );
extern    VOID ios_delete 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    IOS_ID ios_dup 
    (
    IOS_ID  src_id,
    IOS_ID  dst_id,
    ASTAT   *status
    );
extern    BOOL ios_equal 
    (
    IOS_ID  id1,
    IOS_ID  id2,
    ASTAT   *status
    );
extern    VOID ios_force_write_file 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    LCOUNT ios_get 
    (
    IOS_ID              id,
    ios_$put_get_opts_t get_opts,
    TEXT                *buffer,
    LCOUNT              buf_size,
    ASTAT               *status
    );
extern    TEXT *ios_get_dir 
    (
    ios_$dir_type_t dir_type,
    ASTAT           *status
    );
extern    EC2_PTR ios_get_ec 
    (
    IOS_ID          id,
    ios_$ec_key_t   stream_key,
    ASTAT           *status
    );
extern    TEXT *ios_get_handle 
    (
    IOS_ID  id,
    UID     uid_type,
    ASTAT   *status
    );
extern    LCOUNT ios_inq_byte_pos 
    (
    IOS_ID          id,
    ios_$pos_opt_t  position,
    ASTAT           *status
    );
extern    IOS_CONN_FLAGS ios_inq_conn_flags 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    LCOUNT ios_inq_cur_rec_len 
    (
    IOS_ID          id,
    ASTAT           *status
    );
extern    VOID ios_inq_file_attr 
    (
    IOS_ID  id,
    CLOCK   *created,
    CLOCK   *modified,
    CLOCK   *used,
    LCOUNT  *blocks,
    ASTAT   *status
    );
extern    VOID ios_inq_full_key 
    (
    IOS_ID          id,
    ios_$pos_opt_t  position,
    IOS_SEEK_KEY    *key,
    ASTAT           *status
    );
extern    IOS_MGR_FLAGS ios_inq_mgr_flags 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    IOS_OBJ_FLAGS ios_inq_obj_flags 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    TEXT *ios_inq_path_name 
    (
    IOS_ID              id,
    ios_$name_type_t    name_type,
    TEXT                *buf,
    ASTAT               *status
    );
extern    LCOUNT ios_inq_rec_pos 
    (
    IOS_ID          id,
    ios_$pos_opt_t  position,
    ASTAT           *status
    );
extern    LCOUNT ios_inq_rec_remainder 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    IOS_SHORT_KEY ios_inq_short_key 
    (
    IOS_ID          id,
    ios_$pos_opt_t  position,
    ASTAT           *status
    );
extern    UID ios_inq_type_uid 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    LCOUNT ios_locate 
    (
    IOS_ID              id,
    ios_$put_get_opts_t get_opts,
    TEXT                **buf_ptr,
    LCOUNT              buf_size,
    ASTAT               *status
    );
extern    IOS_ID ios_open 
    (
    TEXT                *name,
    ios_$open_options_t open_opts,
    ASTAT               *status
    );
extern    VOID ios_put 
    (
    IOS_ID              id,
    ios_$put_get_opts_t put_opts,
    TEXT                *buf,
    LCOUNT              buf_size,
    ASTAT               *status
    );
extern    IOS_ID ios_replicate 
    (
    IOS_ID  src_id,
    IOS_ID  dst_id,
    ASTAT   *status
    );
extern    VOID ios_seek 
    (
    IOS_ID              id,
    ios_$abs_rel_t      abs_rel,
    ios_$seek_type_t    seek_type,
    LCOUNT              offset,
    ASTAT               *status
    );
extern    VOID ios_seek_full_key 
    (
    IOS_ID          id,
    IOS_SEEK_KEY    seek_key,
    ASTAT           *status
    );
extern    VOID ios_seek_short_key 
    (
    IOS_ID          id,
    IOS_SHORT_KEY   short_key,
    ASTAT           *status
    );
extern    VOID ios_seek_to_bof 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    VOID ios_seek_to_eof 
    (
    IOS_ID  id,
    ASTAT   *status
    );
extern    VOID ios_set_conn_flag 
    (
    IOS_ID              id,
    ios_$conn_flag_t    conn_flag,
    BOOL                val,
    ASTAT               *status
    );
extern    VOID ios_set_dir 
    (
    TEXT            *pname,
    ios_$dir_type_t dir_type,
    ASTAT           *status
    );
extern    VOID ios_set_locate_buffer_size 
    (
    IOS_ID  id,
    COUNT  size,
    ASTAT   *status
    );
extern    VOID ios_set_obj_flag 
    (
    IOS_ID          id,
    ios_$obj_flag_t obj_flag,
    TBOOL            val,
    ASTAT           *status
    );
extern    VOID ios_set_rec_type 
    (
    IOS_ID          id,
    ios_$rtype_t    rec_type,
    LCOUNT          rec_len,
    ASTAT           *status
    );
extern    IOS_ID ios_switch 
    (
    IOS_ID  src_id,
    IOS_ID  dst_id,
    ASTAT   *status
    );
extern    VOID ios_truncate 
    (
    IOS_ID  id,
    ASTAT   *status
    );

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */

extern    VOID ios_change_path_name ();
extern    VOID ios_close ();
extern    IOS_ID ios_create ();
extern    VOID ios_delete ();
extern    IOS_ID ios_dup ();
extern    BOOL ios_equal ();
extern    VOID ios_force_write_file ();
extern    LCOUNT ios_get ();
extern    TEXT *ios_get_dir ();
extern    EC2_PTR ios_get_ec ();
extern    TEXT *ios_get_handle ();
extern    LCOUNT ios_inq_byte_pos ();
extern    IOS_CONN_FLAGS ios_inq_conn_flags ();
extern    LCOUNT ios_inq_cur_rec_len ();
extern    VOID ios_inq_file_attr ();
extern    VOID ios_inq_full_key ();
extern    IOS_MGR_FLAGS ios_inq_mgr_flags ();
extern    IOS_OBJ_FLAGS ios_inq_obj_flags ();
extern    TEXT *ios_inq_path_name ();
extern    LCOUNT ios_inq_rec_pos ();
extern    LCOUNT ios_inq_rec_remainder ();
extern    IOS_SHORT_KEY ios_inq_short_key ();
extern    UID ios_inq_type_uid ();
extern    LCOUNT ios_locate ();
extern    IOS_ID ios_open ();
extern    VOID ios_put ();
extern    IOS_ID ios_replicate ();
extern    VOID ios_seek ();
extern    VOID ios_seek_full_key ();
extern    VOID ios_seek_short_key ();
extern    VOID ios_seek_to_bof ();
extern    VOID ios_seek_to_eof ();
extern    VOID ios_set_conn_flag ();
extern    VOID ios_set_dir ();
extern    VOID ios_set_locate_buffer_size ();
extern    VOID ios_set_obj_flag ();
extern    VOID ios_set_rec_type ();
extern    IOS_ID ios_switch ();
extern    VOID ios_truncate ();

#endif /* _LTX_PROTOTYPES */

#endif /* EXCLUDE_PROTOTYPES */

#ifdef  _LTX_CXX
    }
#endif
     
#endif /* IOS_H  */
