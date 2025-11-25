#ifndef GHOST_EXEC_HXX
#define GHOST_EXEC_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module:
		GhostEXEC.hxx

	Created:
		4/10/91		Michael D. Carney

	Purpose:
		Provide prototypes for functional interface to Ghost process

	History:
		4/10/91		MDC		Created

 ***************************************************************************/

#include <ghost_msgstruct.hxx>
#include <tr_typedefs.h>
#include <BaseSharedPrimitives.hxx>
#include <array_typedefs.hxx>

/* The following return TRUE on successful send of message to Ghost, FALSE otherwise */
/* Note that this DOES NOT mean successfully completing the command in the ghost process, */
/* just that the message was sent */

boolean EV_Command(ev_action type, const BaseSharedObjectPtr &data = BaseSharedObjectPtr::SHMNULL(),
                   int16 p1 = 0, int16 p2 = 0, int16 p3 = 0, int16 p4 = 0,
                   boolean syncronous = FALSE);
boolean EV_MsgToGhost(ev_action type, const BaseSharedObjectPtr &data = BaseSharedObjectPtr::SHMNULL(), boolean synronous = FALSE);
//extern boolean EV_MsgToGhostNo(ev_action type, int number);
boolean EV_MsgToEvTCMain(ev_action type, const BaseSharedObjectPtr &data = BaseSharedObjectPtr::SHMNULL(), boolean synronous = FALSE);

boolean EV_AttachGhost();
void EV_RmGhostMsgId();
void EV_MsgReset();
#endif
