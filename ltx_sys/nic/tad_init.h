/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad.c - Tester Archive process
 *          Initialization procedure - header file
 *
 *  Revision History:                                                   
 *
 *  98-11-12    ll      created
 */
#ifndef TAD_INIT_H
#define TAD_INIT_H

#include <nic/tad_pfx_list.hxx>

/* sending report constants and private variables */
#define REPORT_MODE_INTERVAL    0       /* interval */
#define REPORT_MODE_DOW         1       /* day of week */
#define REPORT_MODE_DOM         2       /* day of month */

#define TA_INIT_OK              0       /* OK */
#define TA_INIT_DISABLED        1       /* configuration OK, but TA disabled */
#define TA_INIT_DIR             2       /* no archive directory */
#define TA_INIT_CFG             3       /* no cfg file */
#define TA_INIT_CL              4       /* no checker list */
#define TA_INIT_MAIL            5       /* no mail script */
#define TA_INIT_COMP            6       /* no compress utility */
#define TA_INIT_NO_SN           7       /* serial number not specified */
#define TA_INIT_NO_AGE          8       /* tester age not specified */
#define TA_INIT_ENCRYPT         9       /* encryption program not found */
#define TA_INIT_CEX_INVOKE     10       /* cannot invoke CEX */
#define TA_INIT_BOOT_TIMEOUT   11       /* Timed out waiting for tester to boot */
#define TA_INIT_NO_HEADER_LINE 12       /* Can't find header line in .iu_all_output */
#define TA_INIT_NO_UCSN_LINE   13       /* Can't find unique crate serial number line in .iu_all_output */
#define TA_INIT_NO_UCSN        14       /* The UCSN was never initialized */
#define TA_INIT_UCSN_ALL_ZEROS 16       /* The UCSN is all zeros (indicates a problem) */
#define TA_INIT_TESTER_CXN_FAILED 17    /* Failed to connect to the tester */ 

/* verbose modes */
#define TA_INIT_MSG_SILENT      0       /* no messages */
#define TA_INIT_MSG_NORMAL      1       /* normal messages */
#define TA_INIT_MSG_VERBOSE     2       /* verbose messages */


extern BOOL ta_init( TEXT *tester_name, PfxList &pfx_list, WORD *error_code );
extern VOID ta_init_set_verbose_mode( WORD mode );

#endif /* ifndef TAD_INIT_H */
