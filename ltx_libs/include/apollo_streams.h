/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *      Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/

/* *** The base for this streams.h file is streams.ins.c in
 *
 *  Revision History:
 *
 *  01-Nov-91    sherryl converted prototypes from /sys/ins/streams.ins.pas and
 *                           moved other structures from (ltx) include/streams.h
 *                       got rid of definitions of stream_$get() and stream_$put()
 *                           because they don't really exist
 */

#ifndef APOLLO_STREAMS_H
#define APOLLO_STREAMS_H

#ifdef _LTX_CXX
extern "C"
    {
#endif

#define stream_$max 127  /* [0..stream_$max] valid range for stream_$id_t when in use */
#define stream_$no_stream 0x7FFF /* place-holder for stream id */

#define stream_$subs 1   /* subsys component of status return denoting streams */

 /* module codes for status return from streams */

#define stream_$m_o 1      /* open */
#define stream_$m_cr 2     /* create */
#define stream_$m_gr 3     /* get_rec */
#define stream_$m_gpr 4    /* get_prior_rec */
#define stream_$m_sk 5     /* seek */
#define stream_$m_ch 6     /* create_here */
#define stream_$m_t 7      /* truncate */
#define stream_$m_pr 8     /* put_rec */
#define stream_$m_repl 9   /* replace */
#define stream_$m_pc 10    /* put_chr */
#define stream_$m_c 11     /* close */
#define stream_$m_d 12     /* delete */
#define stream_$m_i 13     /* inquire */
#define stream_$m_redef 14 /* redefine */
#define stream_$m_or 15    /* open_rec */
#define stream_$m_pcr 16   /* pad_create */
#define stream_$m_smm 17   /* stream memory mgr */
#define stream_$m_gc 18    /* get conditional */
#define stream_$m_unk 19   /* unknown; error detected in low-level internal routine */
#define stream_$m_ge 20    /* get eventcount */
#define stream_$m_gsfcb 21 /* get_fcb/sfcb alloc */
#define stream_$m_gpfcb 22 /* get_fcb/pfcb alloc */
#define stream_$m_fork  23 /* fork module */
#define stream_$m_dup   24 /* dup */
#define stream_$m_gbf   25 /* get_buf */
#define stream_$m_ashk  26 /* alloc_sh_sk */
#define stream_$m_fshk  27 /* free_sh_sk */
#define stream_$m_ishk  28 /* init_sh_sk_pool */
#define stream_$m_byp   29 /* bypass (unhidden code) */
#define stream_$m_fw    30 /* force_write */
#define stream_$m_gXP   31 /* export stream to another process */
#define stream_$m_oXP   32 /* import stream from another process */
#define stream_$m_pin   33 /* pad init call for screen mgr process before spawn */
#define stream_$m_r     34 /* replicate */
#define stream_$m_forc  35 /* force unlock by uid */
#define stream_$m_sw    36 /* switch stream ids */
#define stream_$m_dump  37 /* dump stream data structures */
#define stream_$m_g     38 /* stream_$get_uid */

 /* error codes for status return from streams */

#define stream_$not_open 1                  /* operation attempted on unopened stream */
#define stream_$illegal_operation 2         /* this operation illegal on named stream */
#define stream_$from_strid_not_open 3       /* from stream not open on switch request */
#define stream_$no_avail_target 4           /* no available target stream to switch to */
#define stream_$cant_switch 5               /* too many mapped objects to perform switch */
#define stream_$illegal_obj_type 6          /* cannot open a stream for this type of object */
#define stream_$no_more_streams 7           /* no more streams */
#define stream_$concurrency_violation 8     /* requested access violates concurrency constraints */
#define stream_$end_of_file 9               /* end of file */
#define stream_$insuff_memory 10            /* not enough virtual memory */
#define stream_$perm_file_needs_name 11     /* only temporary files may be unnamed */
#define stream_$put_bad_rec_len 12          /* attempted put of wrong length record */
#define stream_$internal_fatal_err 13       /* internal fatal error on table re-verification */
#define stream_$already_exists 14           /* stream_$write specified on stream_$create */
#define stream_$illegal_w_var_lgth_recs 15  /* operation illegal with variable length records */
#define stream_$bad_pos_on_rec_seek 16      /* rel record seek not legal unless reference point
                                               is on record boundary */
#define stream_$BOF_err 17                  /* attempted seek beyond BOF e.g.,offset=0 */
#define stream_$bad_char_seek 18            /* attempted character seek before start of current
                                               (variable length) record */
#define stream_$bad_open_XP 19              /* open_XP must reference a stream that is already
                                               open on this node */
#define stream_$bad_count_field_in_file 20  /* count field for current record is bad */
#define stream_$name_not_found 21           /* name not found */
#define stream_$bad_file_hdr 22             /* file hdr is no good ( CRC error ) */
#define stream_$bad_location 23             /* bad location param in create call */
#define stream_$inquire_type_err 24         /* inquire (by name) about object which cannot be opened
                                               on a stream because of its type */
#define stream_$name_confusion 25           /* object already open under another name on another stream */
#define stream_$id_oor 26                   /* stream id out-of-range (invalid) */
#define stream_$object_not_found 28         /* object associated with this name not found (may not exist) */
#define stream_$illegal_pad_close 30        /* illegal to close transcript pad before related input pad */
#define stream_$illegal_name_redefine 31    /* attempted name change requires copying file*/
#define stream_$obj_deleted 32              /* file has been deleted */
#define stream_$name_reqd 33                /* stream_$open with no name illegal */
#define stream_$EOF_pad_put_err 34          /* put_rec legal only at EOF on pads EOF has moved */
#define stream_$bad_related_pad 35          /* pad_$create attempted w/invalid or unopend related_pad */
#define stream_$resource_lock_err 36        /* unable to lock resources required to process request */
#define stream_$illegal_pad_create_type 37  /* pad_create illegal with this type of object */
#define stream_$internal_mm_err 38          /* internal fatal error in stream memory mgmt (windowing) */
#define stream_$read_only_err 39            /* attempted write to read-only stream */
#define stream_$replace_lgth_err 40         /* attempted record lgth change on replace request */
#define stream_$redefine_pad_err 41         /* cannot redefine this attribute of a pad */
#define stream_$something_failed 42         /* partial or complete failure of inquire or
                                               redefine (err_mask is non-empty) */
#define stream_$device_must_be_local 43     /* cannot open stream to remote device */
#define stream_$no_rights 44                /* no rights to access object */
#define stream_$insufficient_rights 45      /* insufficient rights for requested access to object */
#define stream_$invalid_data 46             /* bad data in call to vt_$put */

#define stream_$no_table_space 47           /* table space error; did
                                               cover stream table exhausted;
                                               now covered by error 7 */
#define stream_$need_move_mode 48           /* forced_locate is set and couldn't do it */
#define stream_$ill_forced_locate 49        /* forced locate only legal for disk files */
#define stream_$out_of_shared_cursors 50    /* per-mode shared file cursor pool exhausted */
#define stream_$bad_shared_cursor_refcnt 51 /* ref cnt on a shared file cursor went below zero */
#define stream_$xp_buf_too_small 52         /* buffer supplied to get_xp too small */
#define stream_$illegal_param_comb 53       /* illegal parameter combination for this operation */
#define stream_$dir_not_found 54            /* couldn't find directory in pathname on create */
#define stream_$never_closed 55             /* system (or process) crash prevented complete close */
                                            /*   actually => header all zero */
#define stream_$stream_not_found 56         /* no stream found in conditional inquire */
#define stream_$sio_not_local 57            /* sio object not in /dev */
#define stream_$not_thru_link 58            /* can't create file though link */
#define stream_$no_such_version 59          /* specified DSEE version does not exist */
#define stream_$object_read_only 60         /* cannot open this object for writing */

 /* non-fatal errors (warnings) call succeeded if these are returned! */

#define stream_$file_trouble_warning (-1)     /* warning: (salvager's) file trouble bit set in vtoce */
#define stream_$inquire_warning (-2)          /* warning : inquire-by-name is returning data only on
                                                 FIRST of MULTIPLE streams on which object
                                                 is currently open */
#define stream_$close_anomaly (-3)            /* warning : close successful but name of (temporary) object on
                                                 this stream no longer references same object */
#define stream_$part_rec_warn (-4)            /* warning : partial rec at end of file w/fix lgth recs */
#define stream_$cant_delete_old_name (-5)     /* warning : new name added but old can't be deleted */

 /* error codes which are for TEMPORARY IMPLEMENTATION RESTRICTIONS only */

#define stream_$c60 101  /* current implem restr: char seek outside of current record illegal */
#define stream_$c100 105 /* inquire for this object type not yet implemented */

/* EYM */
#ifndef __cplusplus
#eject
#endif
/* end EYM */

typedef short enum {stream_$key, stream_$rec, stream_$chr, stream_$eof} stream_$parm1_t;


typedef short enum {stream_$relative, stream_$absolute} stream_$parm2_t;


typedef short enum {stream_$read, stream_$write,  stream_$overwrite,
                    stream_$update, stream_$append, stream_$make_backup
} stream_$opos_t;


typedef short enum {
        stream_$no_conc_write,      /* allow no concurrent writers to
                                       open file while this stream is open */
        stream_$controlled_sharing, /* same as no_conc_write for now... */
        stream_$unregulated         /* while this stream is open, don't care if,
                                       where, or how file is opened concurrently */
} stream_$omode_t;


typedef short enum {
        stream_$n_or_1,         /* allow N readers or 1 writer in file concurrently */
        stream_$n_and_1,        /* allow N readers AND up to 1 writer concurrently */
        stream_$n_and_n,        /* allow any number of writers or readers concurrently */
        stream_$strict_n_or_1   /* disallow multiple writers even when
                                   they're in a process "family" */
} stream_$fconc_t;


typedef short enum {stream_$apollo_cc, stream_$f77_cc} stream_$cc_t;


typedef short enum {stream_$v1, stream_$f2, stream_$undef} stream_$rtype_t;


typedef short enum {stream_$use_strid,
        stream_$name_conditional,
        stream_$name_unconditional
} stream_$ir_opt;

typedef unsigned long stream_$inquire_mask_t;
typedef unsigned long stream_$redef_mask_t;

typedef short enum {
                stream_$getrec_ec_key,
                stream_$edit_wait_ec_key
} stream_$ec_key_t;

   /* options avail at open time, through stream_$opt_open */
typedef short enum {stream_$no_delay} stream_$open_options_t; /* don't wait (currently applies only */
                                                             /* to opening pipes) */
typedef short stream_$open_options_set_t;

/* EYM */
#ifndef __cplusplus
#eject
#endif
/* end EYM */

typedef struct {
        /*  0 */  stream_$id_t strid;       /* id of stream currently in use */
 /* ****** THE FOLLOWING FIELDS (1..11,21,22) CAN BE REDEFINED ****** */
        /*  1 */  pinteger obj_namlen;      /* ....and name itself (end of IR_rec) */
 /* ******   THE FOLLOWING FIELDS (2..9,21,22) SHOULD BE PASSED IN AN  ******
   ******    INQUIRE/REDEFINE COMBINATION TO "DUPLICATE" FILE TYPE    ****** */
        /*  2 */  linteger rec_lgth;        /* largest or fixed rec lgth */
        /*  3 */  unsigned temporary: 1,    /* temporary or permanent */        /* +++ */
        /*  4 */           explicit_type: 1,/* if true, streams mgr cannot change
                                               fixed recs to variable if different
                                               sized record is stored, but must
                                               enforce fixed constraint (if fixed) */
        /*  5 */           ab_flag: 1,      /* if true, data is Ascii, else binary */
        /*  6 */           explicit_ml: 1,  /* if true, only move, not           +++ */
                                            /* locate mode I/O will be used */
                           unused1: 2;
        /*  7 */  stream_$cc_t cc: 1;       /* type of carriage control conventions
                                               followed in this file */
                  unsigned unused2: 3;
        /*  8 */  stream_$rtype_t rec_type: 2; /* fix, var, or undef */
                  unsigned unused3: 2;
        /*  9 */  stream_$fconc_t conc: 2;  /* concurrency attribute of object */
                  unsigned unused4: 2;
        /* 10 */  stream_$omode_t oconc: 2; /* concurrency +++ */
                                            /* constraint specified
                                               at open time */
                  unsigned unused5: 2;
        /* 11 */  stream_$opos_t opos: 3;   /* initial position &                 +++ */
                                            /* read or write mode */
        /* 21 */ /*unsigned sparse:1; ...actual field is below...*/                   /* +++ */
        /* 22 */ /*uid_$t otype; ...actual field is below...*/
        /* 23 */ /*unsigned close_on_exec: 1; ...actual field is below...*/
        /* 24 */ /*unsigned ndelay: 1; ...actual field is below...*/
        /* 25 */ /*unsigned append_mode: 1; ...actual field is below...*/
        /* 26 */ /*unsigned forced_locate: 1; ...actual field is below...*/
 /* ****** END OF REDEFINE-ABLE FIELDS ****** */
        /* 12 */  unsigned pre_exist: 1,     /* "old" file? */
                           unused6: 6;       /* nxt field needs word alignment */
                  short unused6a;
        /* 13 */  pinteger hdr_lgth;       /* lgth of hdr at start of file */
        /* 14 */  linteger file_lgth;      /* TOTAL file lgth in bytes */
        /* 15 */  stream_$sk_t seek_key;   /* current position pointer */        /* +++ */
        /* 16 */  long cur_rec_len;        /* size of current rec (if any) */    /* +++ */
        /* 17 */  long cur_rel_rec_no;     /* IFF fix lgth recs */               /* +++ */
        /* 18 */  long blks_used;          /* disk blks currently used for this file */
        /* 19 */  time_$clockh_t dtu;      /* date/time used (from vtoc ) */
        /* 20 */  time_$clockh_t dtm;      /* date/time modified (from vtoc) */
        /* 22 */  uid_$t otype;            /* type of object (from vtoce) */
        /* 21 */  unsigned sparse: 1,      /* file allocation may have "holes" if true */
                           unused7: 27,
        /* 26 */           forced_locate: 1,    /* if true, error on move-mode is generated, rather than automatically entering move mode */
        /* 23 */           close_on_exec: 1,    /* if true, stream will be closed on Unix exec */
        /* 24 */           ndelay: 1,           /* if true, get_conditional is called instead of get_rec, and 'put_cond' for pipes */
        /* 25 */           append_mode: 1;      /* if true, seek key is placed at eof before each write action */
                  long unused8;
        /*  1 */  name_$pname_t obj_name;

                 /*  +++  DENOTES FIELD THAT CANNOT BE
                         MADE AVAILABLE UNLESS STREAM IS OPEN */


                /*  FIELDS 2..17 REQUIRE THAT FILE BE MAPPED
                          OR THAT STREAM BE OPEN....   */
} stream_$ir_rec_t;   /* end of inquire/redefine attribute record */


       /* mnemonic definitions for inq/redef mask */


#define stream_$strid 0
#define stream_$obj_name 1
#define stream_$obj_namlen 1
#define stream_$rec_lgth 2
#define stream_$temporary 3
#define stream_$explicit_type 4
#define stream_$AB_flag 5
#define stream_$explicit_ML 6
#define stream_$CC 7
#define stream_$rec_type 8
#define stream_$conc 9
#define stream_$oconc 10
#define stream_$opos 11
#define stream_$pre_exist 12
#define stream_$hdr_lgth 13
#define stream_$file_lgth 14
#define stream_$seek_key 15
#define stream_$cur_rec_len 16
#define stream_$cur_rel_rec_no 17
#define stream_$blks_used 18
#define stream_$dtu 19
#define stream_$dtm 20
#define stream_$sparse 21
#define stream_$otype 22
#define stream_$close_on_exec 23
#define stream_$ndelay 24
#define stream_$append_mode 25
#define stream_$forced_locate 26



/*  Directory entry format:  */

typedef struct {
        short enttype;
        short entlen;
        name_$name_t entname;
        long unused1, unused2;
} stream_$dir_entry_t;


#define stream_$dir_enttype_file 1
#define stream_$dir_enttype_link 3

#define stream_$dir_entry_size (sizeof (stream_$dir_entry_t))

typedef short enum {stream_$fw_file, stream_$fw_dir} stream_$force_write_option_t;
typedef short stream_$force_write_options_t;

#ifndef EXCLUDE_PROTOTYPES
        /* Place prototypes objects here */


#ifdef _LTX_PROTOTYPES

extern void stream_$create
    (
    char                        *pathname,
    pinteger                    &name_length,
    stream_$opos_t              &access,
    stream_$omode_t             &concurrency,
    stream_$id_t                *stream_id,
    status_$t                   *status
    );

extern void stream_$create_bin
    (
    char                        *pathname,
    pinteger                    &name_length,
    stream_$opos_t              &access,
    stream_$omode_t             &concurrency,
    stream_$id_t                *stream_id,
    status_$t                   *status
    );

extern void stream_$open
    (
    char                        *pathname,
    short                       &name_length,
    stream_$opos_t              &access,
    stream_$omode_t             &concurrency,
    stream_$id_t                *stream_id,
    status_$t                   *status
    );

extern void stream_$opt_open
    (
    char                        *pathname,
    short                       &name_length,
    stream_$opos_t              &access,
    stream_$omode_t             &concurrency,
    stream_$open_options_set_t  &options,
    stream_$id_t                *stream_id,
    status_$t                   *status
    );


extern void stream_$close
    (
    stream_$id_t                &stream_id ,
    status_$t                   *status
    );
                                
extern void stream_$get_rec
    (
    stream_$id_t                &stream_id,
    char                        **bufptr,
    linteger                    &buflen,
    char                        **retptr,
    long                        *retlen,
    stream_$sk_t                *seek_key,
    status_$t                   *status
    );

extern void stream_$get_buf
    (
    stream_$id_t                &stream_id,
    char                        **bufptr,
    linteger                    &buflen,
    char                        **retptr,
    long                        *retlen,
    stream_$sk_t                *seek_key,
    status_$t                   *status
    );

extern void stream_$put_rec
    (
    stream_$id_t                &stream_id,
    char                        **bufptr,
    linteger                    &buflen,
    stream_$sk_t                *seek_key,
    status_$t                   *status
    );

extern void stream_$put_chr
    (
    stream_$id_t                &stream_id,
    char                        **bufptr,
    linteger                    &buflen,
    stream_$sk_t                *seek_key,
    status_$t                   *status
    );

extern void stream_$seek
    (
    stream_$id_t                &stream_id,
    stream_$parm1_t             &seek_base,
    stream_$parm2_t             &seek_type,
    stream_$sk_t                &seek_key,
    status_$t                   *status
    );

extern void stream_$inquire
    (
    stream_$inquire_mask_t      &input_mask,
    stream_$ir_opt              &inquiry_type,
    stream_$ir_rec_t            &attributes,
    stream_$inquire_mask_t      *error_mask,
    status_$t                   *status
    );

extern void stream_$delete
    (
    stream_$id_t                &stream_id,
    status_$t                   *status
    );

extern void stream_$redefine (
    stream_$id_t                &stream_id ,
    stream_$redef_mask_t        &input_mask,
    stream_$ir_rec_t            &attributes,
    stream_$redef_mask_t        *error_mask,
    status_$t                   *status
    );

extern void stream_$truncate
    (
    stream_$id_t                &stream_id,
    status_$t                   *status
    );

extern void stream_$replace
    (
    stream_$id_t                &stream_id,
    char                        **bufptr,
    linteger                    &buflen,
    stream_$sk_t                *seek_key,
    status_$t                   *status
    );

extern void stream_$get_conditional
    (
    stream_$id_t                &stream_id,
    char                        **bufptr,
    linteger                    &buflen,
    char                        **retptr,
    long                        *retlen,
    stream_$sk_t                *seek_key,
    status_$t                   *status
    );

extern void stream_$get_prior_rec
    (
    stream_$id_t                &stream_id,
    char                        **bufptr,
    linteger                    &buflen,
    char                        **retptr,
    long                        *retlen,
    stream_$sk_t                *seek_key,
    status_$t                   *status
    );

extern void stream_$create_here
    (
    char                        *pathname,
    pinteger                    &name_length,
    stream_$opos_t              &access,
    stream_$omode_t             &concurrency,
    pinteger                    &loclen,
    char                        *locname,
    stream_$id_t                *stream_id,
    status_$t                   *status
    );

extern void stream_$get_ec
    (
    stream_$id_t                &stream_id,
    stream_$ec_key_t            &stream_key,
    ec2_$ptr_t                  *eventcount_ptr,
    status_$t                   *status
    );

extern void stream_$force_write_file
    (
    stream_$id_t                  &stream_id,
    stream_$force_write_options_t &options,
    status_$t                     *status
    );

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */

extern void stream_$create();
extern void stream_$create_bin();
extern void stream_$open();
extern void stream_$opt_open();
extern void stream_$close();
extern void stream_$get_rec();
extern void stream_$get_buf();
extern void stream_$put_rec ();
extern void stream_$put_chr ();
extern void stream_$seek ();
extern void stream_$inquire ();
extern void stream_$delete();
extern void stream_$redefine ();
extern void stream_$truncate();
extern void stream_$replace ();
extern void stream_$get_conditional();
extern void stream_$get_prior_rec();
extern void stream_$create_here();
extern void stream_$get_ec();
extern void stream_$force_write_file();


#endif

#endif /* EXCLUDE_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif

#endif

