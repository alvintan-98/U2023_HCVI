/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *      Copyright 1985 - 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/

/* *** The base for this streams.h file is streams.ins.c in 
 *           /sys/ins      Eugene Matskin 12/11/90
 */
/*
 *  Revision History:
 *  
 *  17-Apr-91   Sherryl Added stream_printf_trunc().
 *  11-01-91    sherryl extracted all elements of domain/os streams and put in 
 *                        include/apollo_streams.h
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *                      Added ifndef's for stream_$subs in case /sys/ins/streams.ins.c
 *                          has already been included.
 *  02-08-91    EYM     Modified for ansi c and c++
 *  12-11-90    EYM     Modified for C++
 *  03-31-86    mishkin use correct type in stream_$ir_rec_t fields
 *  03-13-86    lynette changed enum to short enum
 *  08-14-85    harper  fixed unused5 field in  stream_$ir_rec_t.
 *                          was :5 should be :6
 *  07-30-84    rees    Fixed.  File was garbled sometime between 3/23 and 5/24.
 *                      Also fixed unbalanced comments.
 *  03-23-84    ers     brought up to date with Pascal version.
 *  10-12-83    cas     added stream_$xp_buf_too_small, stream_$edit_wait_ec_key,
 *                            stream_$force_write_file
 *                      corrected stream_$parm1_t (added stream_$rec),
 *                                stream_$inquire_mask_t, stream_$redef_mask_t (unsigned long instead of short)
 *                                stream_$ir_rec_t (unused3 2 bits instead of 3)
 *  10-11-83    ers     corrected spelling of stream_$fconc_t.
 *  10-09-83    ers     stream_$read had somehow disappeared from stream_$opos_t.
 *  09-14-83    ems     added stream_$force_write_option_t and
 *                      stream_$force_write_options.
 *  09-14-83    ems     added stream_$m_byp and stream_$m_fw module codes.
 *  09-14-83    ems     added stream_$no_stream definition.
 *  09-29-82    ers     original coding
 */

  /* *** CLIENTS' INSERT FILE FOR STREAM USAGE *** */

#ifndef STREAMS_H 
#define STREAMS_H 

#include <util/ltx_trans_path.h>
#include "include/apollo_streams.h"
#include "include/util.h"

/*  Required for C++ V2.0  */

#ifdef  _LTX_CXX
    extern "C" {
#endif

/*
 *  function prototypes for file ../util/streams.c
 */

#ifdef _LTX_PROTOTYPES

extern    VOID stream_close 
    (
    AFILE   sid
    );
extern    AFILE stream_create 
    (
    TEXT            *pname,
    stream_$opos_t  access,
    stream_$omode_t conc, 
    ASTAT           *status
    );
extern    LCOUNT stream_len 
    (
    AFILE   sid,
    ASTAT   *status
    );
extern    BOOL stream_mbox 
    (
    AFILE   sid,
    ASTAT   *status
    );
extern    AFILE stream_open 
    (
    TEXT            *pname,
    stream_$opos_t  access,
    stream_$omode_t conc,    
    ASTAT           *status
    );
extern    COUNT   stream_get_buf 
    (
    AFILE       stream_id,
    TEXT        *buf,
    LCOUNT      nbytes
    );
extern    TEXT *stream_getline 
    (
    AFILE stream_id, 
    TEXT *line
    );
extern    VOID stream_printf 
    (
    AFILE   stream_id, 
    TEXT    *format, 
    ...
    );
extern    VOID stream_printf_trunc
    (
    AFILE   stream_id, 
    LCOUNT  max_size,
    TEXT    *format, 
    ...
    );
extern    VOID    stream_put_buf 
    (
    AFILE   stream_id,
    TEXT    *buf,
    LCOUNT  nbytes
    );
extern    VOID stream_seek_bof 
    (
    AFILE sid
    );
extern    VOID stream_seek_eof 
    (
    AFILE sid
    );
extern    COUNT   strm_get_ln 
    (
    AFILE stream_id, 
    TEXT  *line
    );
extern    VOID stream_truncate 
    (
    AFILE   sid
    );
extern    TEXT *stream_getln_raw 
    (
    AFILE stream_id, 
    TEXT  *line
    );

#else
        /* _LTX_PROTOTYPES not defined */
#ifdef UTIL_LIB
extern    VOID stream_close ();
extern    AFILE stream_create ();
extern    LCOUNT stream_len ();
extern    BOOL  stream_mbox ();
extern    AFILE stream_open ();
extern    COUNT stream_get_buf ();
extern    TEXT *stream_getline ();
extern    VOID stream_printf ();
extern    VOID stream_printf_trunc ();
extern    VOID stream_put_buf ();
extern    VOID stream_seek_bof ();
extern    VOID stream_seek_eof ();
extern    COUNT   strm_get_ln ();
extern    VOID stream_truncate ();
extern    TEXT *stream_getln_raw ();
#endif

#endif



#ifdef  _LTX_CXX
    }
#endif
     
#endif /* streams_h */

