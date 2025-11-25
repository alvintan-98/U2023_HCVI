#ifndef __EVE_DEBUGSUPPORT_HXX_
#define __EVE_DEBUGSUPPORT_HXX_

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Multisite.hxx>
#include <Pgid.hxx>
#include <mtplib/mtp_endian.hxx>

#ifndef EV_SEGMENT_HXX
#include <Segments.hxx>
#endif

/* ***************************************************************************** */


#if !TPA

boolean ev_debug_execution (const EV_Pgid &pgid, EVD_FailData *fail_rec, 
			EVD_ExecStatus *exec_rec, volatile boolean *abort_flag = NULL);
boolean ev_debug_collectfails (const EV_Pgid &pgid, EVD_FailData *fail_rec, 
			EVD_ExecStatus *exec_rec, volatile boolean *abort_flag = NULL);

#endif /* !TPA */

#endif /* __EVE_DEBUGSUPPORT_HXX_ */
