/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_mail.h - Tester Archive - e-mail related functions
 *
 *  Revision History:                                                   
 *
 *  99=11-05    yam     More information on the subject field of email
 *  98-07-14    ll      created
 */
#ifndef TAD_MAIL_H
#define TAD_MAIL_H

#include <time.h>
#include <stdio.h>
#include "include/ltx_std.h"

extern BOOL base64_encode_file_stream (FILE *infile, FILE *outfile);
extern BOOL gzip_file ( TEXT *in_fn, TEXT *out_fn=NULL );
extern BOOL encrypt_file ( TEXT *in_fn);
extern BOOL mail_mime_file( TEXT *fn, TEXT *recepients );
extern BOOL mime_write_header( FILE *out_mime_file, TEXT *to_addr, 
                                           TEXT *from_addr, TEXT *subject );
extern BOOL mime_add_ascii_file( FILE *out_mime_file, TEXT *bin_file_name );
extern BOOL mime_add_binary_file( FILE *out_mime_file, TEXT *bin_file_name );
extern BOOL mime_write_closing_boundary( FILE *out_mime_file );
extern BOOL update_emaillog( time_t *cur_time, TEXT *last_date) ;
extern VOID format_date_for_mail( TEXT *in_buffer ) ;

/* global variables */
extern TEXT gzip_command[];
extern TEXT gzipped_suffix[];
extern TEXT encrypt_command[];
extern TEXT encrypt_homedir[];
extern TEXT encrypt_options[];
extern TEXT encrypt_suffix[];
extern TEXT mail_script[];

#endif /* ifdef TAD_MAIL_H */









