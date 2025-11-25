// nic_subs.c -- Routines that work with DSP_MSG and DSP_HDR structures.
//
// Revision History:
// ~~~~~~~~~~~~~~~~~
//   97-May-08     rice      Modified reply_need() to test for is_command() as well.
//   08-Jun-94     dano      Added openLog().
//   08-Mar-94     JEC       Added dsp_hdr_text() and is_command().
//   07-Mar-94     JEC       Added include/nic_subs.h, removed unused include statements.
//   02-Mar-94     dano      Created with functions stolen from dsp_msg_subs.c.
//

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <stdlib.h>

#include "include/dsp_msg.h"
#include "include/cmds.h"
#include "include/cmd_text.h"
#include "include/status_text.h"
#include "include/nic_subs.h"

/*-h- TEXT *dsp_hdr_text (hdr)
 *
 *      DSP_HDR     *hdr
 *
 *      Dsp_hdr_text returns a text string for hdr in the form:
 *
 *      [source, dest, cmd, head, status, len, eoc]
 */


TEXT *dsp_hdr_text 
    (
    DSP_HDR *hdr
    )
    {
    static TEXT buf[1024];

#ifdef _LTX_CXX /* If c++, use the inline device name translator. */
    sprintf (buf, "[%s, %s, %s, 0x%x, %s, %d, %s]", 
             getDSP_MSGDeviceName(hdr->source), getDSP_MSGDeviceName(hdr->dest),
             dsp_cmd_text (hdr->cmd), hdr->head, dsp_status_text (hdr->status),
             hdr->len, (hdr->eoc) ? "EOC" : "CONT");
#else 
    sprintf (buf, "[%d, %d, %s, 0x%x, %s, %d, %s]", 
             hdr->source, hdr->dest, dsp_cmd_text (hdr->cmd), hdr->head, 
             dsp_status_text (hdr->status), hdr->len, 
             (hdr->eoc) ? "EOC" : "CONT");
#endif

    return (buf);
    }

/*-h- BOOL is_command (cmd)
 *  
 *      WORD cmd    - dsp_msg->cmd
 *
 *      Is_command returns yes if cmd is a command an NO if it is a reply.
 */



BOOL is_command 
    (
    WORD cmd
    )
    {
    return (cmd & 1);   /* commands are odd */
    }

//-h- BOOL reply_needed (cmd)
// 
//       COUNT cmd    - command to be checked (DSP_MSG.cmd)
// 
//       Reply_needed returns yes if cmd->cmd expects a reply.
//
BOOL reply_needed (COUNT cmd)
    { 
    BOOL needed;

    needed = is_command (cmd) && !(cmd & NO_REPLY_NEEDED) 
		&& (cmd != CMD_DATA) && (cmd != CMD_BAD_DATA);
    return (needed);
    }

//-h- VOID format_dsp_hdr (dsp_hdr, src, dest, cmd, head, status)
//          
//       DSP_HDR        *dsp_hdr     - pointer to DSP_MSG command to be formatted 
//       WORD            src         - source of command
//       WORD            dest        - destination of command 
//       WORD            cmd         - command to execute 
//       HEAD_SET_TYPE   head        - associated heads
//       LWORD           status      - reply status
//  
//       Format_dsp_hdr formats a dsp_msg header.
// 
VOID format_dsp_hdr(DSP_HDR *dsp_hdr, WORD src, WORD dest, WORD cmd, // use util dano 
                           HEAD_SET_TYPE head, LWORD status)
    {
    dsp_hdr->status = status; 
    dsp_hdr->source = src; 
    dsp_hdr->dest   = dest; 
    dsp_hdr->cmd    = cmd; 
    dsp_hdr->head   = head;
    //dsp_hdr->status = status; 
    dsp_hdr->eoc    = YES;
    dsp_hdr->len    = 0; 
    }
