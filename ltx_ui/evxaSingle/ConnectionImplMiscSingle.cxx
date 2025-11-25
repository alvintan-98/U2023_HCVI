//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: David E. Mutch
// ConnectionImplMiscSingle.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include "ConnectionImplSingle.hxx"

#include <errno.h>

#include "include/tcif_cmds.h"
/*#include "unistd.h"
#include "ce/ce_include/std_utils.hxx"
#include "stdlib.h"
#include "include/symbol_defs.h"
#include "include/intp.h"
#include "pthread.h"
#include "ce/ce_include/tcstack.hxx"
#include "include/vp_utils.h"
#include "include/bif.h"
#include "ce/ce_include/pc.hxx"
*/
#include "util/ltx_trans_path.h"
#include "EVXAInternalStatusSingle.hxx"


/*-h-  BOOL printer_legal (char *name)
 *
 *      name - name of printer to check
 *
 *  Checks to see if the given printer name is represented by a readable file in
 *  /ltx/printers.
 */
BOOL ConnectionImplSingle::printer_legal(char *name)
    {
    char cmd[] = "/usr/bin/lpstat -v";  // Linux OK
    FILE *fp = NULL;
    char reply[BUFSIZ] = "";

    if ((fp = popen (cmd, "r")) != NULL)
        {
        while (fgets (reply, sizeof (reply), fp) != NULL)
	    {
            if(strstr(reply,name))
                {
                pclose (fp);
                return (YES);
                }
            }
        pclose (fp);
        }

    d_status->set(EVXA::INVALID_PRINTER,
                "Printer %s is not set.", name);
    return(NO);    
    }


/*-h-  void ta_printer (TESTER_ID tid, char *name, TA_FLAG flag, LTX_STAT *status)
 *
 *      name - name of printer to be the default printer for the tester
 *             specified by tid; this may be DEFAULT_SITE_PRINTER in order
 *             to set the tester default printer to the site default
 *
 *  Sets the default printer for the tester by deleting, creating or
 *  changing the link "/ltx/testers/<tester_name>/user_data/default_printer.
 *  If a name is passed in it must be found as a readable file in
 *  /ltx/printers.  If not, status is set to a bad status and the printer
 *  is not changed. Otherwise the link is set to point to the leafname
 *  of the printer file.
 *  In the case that the name is equivalent to the macro DEFAULT_SITE_PRINTER,
 *  the link is simply deleted, making the default site printer the 
 *  tester default printer.
 */
void ConnectionImplSingle::ta_printer (char *name)
    {
    TEXT buf[MAX_PATH_LEN+1];

    if (!name || !strlen(name)) // they need to give us the name
        {
        d_status->set(EVXA::NO_PRINTER, "Printer name not specified.");
        return;
        }

    // If the name is the DEFAULT_SITE_PRINTER then we simply delete the 
    // "default_printer" link in the tester's user_data directory.
    if (!strcmp(name, DEFAULT_SITE_PRINTER))
        {
        // If we're only checking syntax, return now so we won't delete the tester link
        //if (syntax_check_only)
        //    return;
	char *temp1 = (char *)ltx_transform_path("/ltx/testers/%s/user_data/default_printer");
	sprintf(buf,
                temp1,
                d_name.data());
	delete [] temp1;
        if (unlink (buf))
            {
            // If the error was ENOENT that is ok because that means that the
            // link was already gone.  Otherwise it was an error, set the buffer.
            if (errno != ENOENT)
                {
                char szError[1024];
                d_status->set(EVXA::UNIX_ERR,
                              "Unable to delete link '%s', %s.",
                              buf, strerror_r(errno, szError, 1024));
                }
            }
        return;
        }

    // not setting to default site, check that printer name legal
    if (!printer_legal (name) )
        return;

    // If we're checking syntax only return now that the name has been verified
    //if (syntax_check_only)
    //    return;

    char *temp2 = (char *)ltx_transform_path("/ltx/testers/%s/user_data/default_printer");
    sprintf(buf,
            temp2,
            d_name.data());
    delete [] temp2;
    // Delete the link, if it wasn't there then we'll get an error, if it wasn't there
    // that's ok because we're recreating it. So no error checking.
    unlink (buf);

    // If we fail to make the new link then we do want to pass the error back to the caller
    if (symlink (name, buf))
        {
        d_status->set(EVXA::UNIX_ERR, "Unable to set printer '%s'", name );
        return;
        }
    
    return;
    }

/*-h-  void ta_status_cmdf (TESTER_ID tid, CMDF_STATUS *cmdf_status, TA_FLAG flag, LTX_STAT *status)
 *
 *  cmdf_status - structure to be filled in with command file status
 *
 *  Query the tester for the startup command file information and fill in the
 *  structure supplied by the user.
 */
void ConnectionImplSingle::ta_status_cmdf (CMDF_STATUS *cmdf_status)
    {
    if (!cmdf_status)
        {
        d_status->set(EVXA::NEED_STRUCTURE,
                      "Caller must provide the address of a CMDF_STATUS structure.");
        return;
        }

    // If we've been set up to only check syntax, return here
    //if (syntax_check_only)
    //    return;

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_CMDF;
    EVXA_ULONG cmdsts = DSP_OK;

    d_msg.write_msg(socket(), dest, cmd, d_head, cmdsts, d_status->sts());
    if (!ok()) { return; }

    d_msg.close_write(d_status->sts());
    if (!ok()) { return; }

    d_msg.read_reply((cmd+1), d_status->sts());
    if (!ok()) { return; }

    TC_R_INQ_CMDF_T cmdf;

    d_msg.read(&cmdf, sizeof (TC_R_INQ_CMDF_T), d_status->sts());
    if (!ok()) { return; }

    d_msg.close_read(d_status->sts());
    if (!ok()) { return; }

    strncpy(cmdf_status->sys_pwr_up, cmdf.sys_pwr_up, MAX_CMDF_LEN-1);
    strncpy(cmdf_status->sys_reboot, cmdf.sys_reboot, MAX_CMDF_LEN-1);
    strncpy(cmdf_status->user_pwr_up, cmdf.user_pwr_up, MAX_CMDF_LEN-1);
    strncpy(cmdf_status->user_reboot, cmdf.user_reboot, MAX_CMDF_LEN-1);

    // Ensure that they are all null terminated
    cmdf_status->sys_pwr_up[MAX_CMDF_LEN-1] = '\0';
    cmdf_status->sys_reboot[MAX_CMDF_LEN-1] = '\0';
    cmdf_status->user_pwr_up[MAX_CMDF_LEN-1] = '\0';
    cmdf_status->user_reboot[MAX_CMDF_LEN-1] = '\0';
    
    return;
    }


/*-h-  void ta_status_debug (TESTER_ID tid, DEBUG_STATUS *debug_status, TA_FLAG flag, LTX_STAT *status)
 *
 *  debug_status - structure supplied by the user to hold debug status
 *
 *  Query the tester for the debug status information and fill in the
 *  structure supplied by the user.
 */
void ConnectionImplSingle::ta_status_debug (DEBUG_STATUS *debug_status)
    {
    if (!debug_status)
        {
        d_status->set(EVXA::NEED_STRUCTURE,
                      "Caller must provide the address of a DEBUG_STATUS structure.");
        return;
        }

    // If we've been set up to only check syntax, return here
    //if (syntax_check_only)
    //    return;

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_DEBUG;
    EVXA_ULONG cmdsts = DSP_OK;

    d_msg.write_msg(socket(), dest, cmd, d_head, cmdsts, d_status->sts());
    if (!ok()) { return; }

    d_msg.close_write(d_status->sts());
    if (!ok()) { return; }

    d_msg.read_reply((cmd+1), d_status->sts());
    if (!ok()) { return; }

    // Initialize debug_status in case of failure on read
    
    debug_status->debug_session = 0;
    debug_status->debug_id = 0;
    strcpy(debug_status->debug_tp, "");

    TC_R_INQ_DEBUG_HDR  debug_hdr;
    TEXT                debug_tp[MAX_PATH_LEN+1];
        
    d_msg.read (&debug_hdr, sizeof (TC_R_INQ_DEBUG_HDR), d_status->sts());
    if (!ok()) { return; }
    debug_status->debug_session = debug_hdr.debug_session;
    debug_status->debug_id      = debug_hdr.debug_id; 

    if(debug_status->debug_session)
    {
        d_msg.read (&debug_tp, debug_hdr.len, d_status->sts());
        if (!ok()) { return; }
        strcpy(debug_status->debug_tp, debug_tp);
    }
    d_msg.close_read(d_status->sts());
    if (!ok()) { return; }

    return;
    }


/*-h-  void ta_status_printer (TESTER_ID tid, PRINTER_STATUS *printer_status, TA_FLAG flag, LTX_STAT *status)
 *
 *  printer_status - structure supplied by the user to hold printer status
 *
 *  Query the tester for the printer status information and fill in the
 *  structure supplied by the user.
 */
void ConnectionImplSingle::ta_status_printer (PRINTER_STATUS *printer_status)
    {
    // If we've been set up to only check syntax, return here
    //if (syntax_check_only)
    //    return;

    if (!printer_status)
        {
        d_status->set(EVXA::NEED_STRUCTURE,
                      "Caller must provide the address of a PRINTER_STATUS structure.");
        return;
        }

    INT ccnt;
    TEXT buf[1024], p[MAX_PATH_LEN+1];
    snprintf (p, MAX_PATH_LEN, "%s/testers/%s/user_data/default_printer", ltxhome(),
             d_name.data());
    if ((ccnt = readlink (p, buf, sizeof (buf) - 1)) < 0)
        strcpy(printer_status->tester, DEFAULT_SITE_PRINTER);
    else    
        {
        buf[ccnt] = EOS;
        strncpy(printer_status->tester, buf, MAX_PRINTER_LEN);
        }

    snprintf (p, MAX_PATH_LEN, "%s/site/default_printer",ltxhome());
    if ((ccnt = readlink (p, buf, sizeof (buf) - 1)) < 0)
        strcpy(printer_status->site, "");
    else 
        {
        buf[ccnt] = EOS;
        strncpy(printer_status->site, buf, MAX_PRINTER_LEN);
        }
    }


/*-h- void ta_set_timeout (int timeout) 
 * 
 *       timeout - number of seconds to wait during read before timing out
 *
 *  This routine causes the socket being read to timeout if no reply
 *  is received within "timeout" seconds. To turn off the timeout, that
 *  is, to wait forever, call this function with "-1".
 *
 */
void ConnectionImplSingle::ta_set_timeout (int timeout)
    {
    socket()->set_read_timeout(-1);
    }


