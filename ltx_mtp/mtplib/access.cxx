/*
 * access.cxx - routines to access the tester
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~
 *  02-05-08    phu     ALIGNMENT project: removed ALIGN_WORD and ALIGN_BYTE
 *                      from structure defs.
 *  02-04-25    ming    ALIGNMENT project - Removed MODEV related stuff.
 *  97-09-03    sherryl SPR 10522 - Check the reply and status after issuing summary command
 *  97-06-13    sherryl SPR 10369 - load/start/unload now use CMD_QUEUE_CMD even when 
 *                      TA_NO_WAIT flag specified
 *  97-04-04    rice    TC_RUN_DONE must read full TC_BRKPT_REPLY_T structure passed and
 *                      not just some hardcoded size.  The pif_eopgm field was added to this
 *                      structure which cased this to fail here.  Now we look to read the
 *	                    entire "sizeof (TC_BRKPT_REPLY_T)" to ensure this doesn't happen again.
 *  97-03-26    sherryl SPR 9825 - added timeout support, ta_format_status_tc()
 *  97-02-19    sherryl spr 9689 - removed ta_idlist_printer_abort() routine
 *  97-02-18    sherryl spr 9887 - TA_UNEXP_ERR now unused, TA_BAD_STATUS used instead
 *  97-01-09    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9714).
 *  97-01-07    sherryl SPR 4422 - purified..
 *  96-04-04    sherryl SPR 4422 - created.
 */


#include "include/tester_access.h"
// MODEV disabled. -- ALIGNMENT project
//#include "include/modev.h"

// NOTE: following two needed for define of TC_DEBUG_END

#include "include/ipc_msg.hxx"
#include "unistd.h"
#include "stdlib.h"
#include "pthread.h"

#include "cosmlib/file/FileUtil.h"

using namespace LTXC;


// Static buffer to hold status messages
char    ta_sts_buf [MAX_LINE_LEN+1];
// Static buffer to hold warnings (non fatal status messages)
char    ta_warn_buf[MAX_LINE_LEN+1];
// Static variable to hold the internal LTX error code
unsigned int ltx_errno;

// Controls debug information output, Set with ta_set_debug_output().
TA_FLAG debug_output = TA_DBG_INFO_NONE;

// Set up the stream for debug message output if it is requested
F_STRM strm_stderr = stderr;

// To support the debug messages option we need an output stream to write
// to.  By default dbg_out_strm is set to NULL.  If debug messages is specified
// it will be set to &out_strm. ( which uses the standard output as it's file).
F_STRM out_strm (stderr); 
F_STRM *dbg_out_strm_old = NULL;

// Message holder for communicating with the nicif
IPC_MSG msg(dbg_out_strm_old);

// If YES, certain functions will check syntax and return without executing
// By default this is off. Set with ta_set_syntax_check().
BOOL syntax_check_only = NO;

