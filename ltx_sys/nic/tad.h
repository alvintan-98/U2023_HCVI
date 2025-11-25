/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad.h - Tester Archive - globals
 *
 *  Revision History:                                                   
 *
 *  99-11-05    yam     More information on the subject field of email
 *  98-07-21    ll      created
 */
#ifndef TAD_H
#define TAD_H

#include <time.h>
#include "tad_pfx_list.hxx"

/* exit error codes */
#define EXIT_NO_ERR         0
#define EXIT_WRONG_PARAM    1
#define EXIT_TESTER_DIR     2
#define EXIT_LOG            3

/* init related exit codes start here (exit code = 10 + ta_init error code )*/
#define EXIT_INIT_CODES     10

/* sending report constants and private variables */
#define REPORT_MODE_INTERVAL    0       /* interval */
#define REPORT_MODE_DOW         1       /* day of week */
#define REPORT_MODE_DOM         2       /* day of month */


extern TEXT      archive_dir[];
extern TEXT      tester_dir[];
extern TEXT      tester_name[];
extern TEXT      to_address[];
extern TEXT      from_address[];
extern TEXT      customer[];
extern TEXT      site[];
extern WORD      archive_dir_size;
extern BOOL      tester_archive_enabled;
extern BOOL      mail_script_ok;
extern BOOL      encrypting;
extern WORD      frequency;
extern BOOL      independent;
extern BOOL      measure_timing;
extern time_t    latest_update;
extern TEXT      tester_sn[] ;
extern TEXT      tester_age[] ;
extern TEXT      tester_uc_name[] ; /* unique crate name SPR 76749 */
extern TEXT      tester_ucsn[] ; /* unique crate serial number SPR 76749 */
extern TEXT      tester_ta[] ;
extern TEXT      send_time_of_day[];
extern struct tm send_tod_struct;

extern PfxList   file_pfx_list;
extern BOOL      debug;
extern WORD      report_mode;
extern LWORD     report_cfg_data;

#endif /* ifndef TAD_H */
