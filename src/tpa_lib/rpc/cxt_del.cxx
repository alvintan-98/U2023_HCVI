
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tpa_e_delete.c

	Created: Don Organ - October 11, 1989

	Purpose: Routines to manage the TPA context.

	History:
	  3-8-90  .MED.	Fixed typo - tr_pin_array_destroy was called tr_pin_array_destory.
	 6-24-93   vas  Revised #ifdef DS/MM for multiple TPAs
	 8-01-97   MWS  Remove `#ifdef S_TPA #else' code.
                        Remove unneeded S_TPA #defines.

 ***************************************************************************/

#include <stdio.h>
#include "tpa.h"

#if defined(TPA)
#endif


#if defined(PHASE_EXEC_LIB)
/*-------------------------------------------
	tr_tpa_cxt_delete (the TC's version)
  -------------------------------------------*/

/* Old comment ..
 * This is a wrapper. It is a small routine that is callable on the TC. It's
 * responsibilities are: a) allocate a packet, and enclose the necessary
 * information for the rpc_server (on the TPA) to determine which routine to
 * call, b) stuff the parameters into a C struct, c) send the packet, and d)
 * if this is a synchronous routine - wait for the response and unpack the
 * return parameters.
 */
#endif /* PHASE_EXEC_LIB */

#if defined(TPA)
extern int evSinglePinFilter;
/*-------------------------------------------
	hndlr_cxt_delete (TPA)
  -------------------------------------------*/

/*  Old comment ..
 * This is the handler. It exist only on the TPA and is essentially the
 * inverse of the wrapper (should it be called an "unwrapper"?). This
 * routine, like all handlers, is called directly from the RPC server and is
 * passed two parameters; the address of the parameter area (where the
 * wrapper stuffed the procedural parameters into the packet), and the return
 * fifo (if any results are to be returned). This routine unpacks this
 * parameters and makes a typical C procedure call to the desired routine
 * (this desired routine performs the functions desired by the TC). If this
 * handler is for a procedure that returns parameters, it will allocate a
 * return packet, and stuff the paratmers there. The return value from the
 * handler indicates to the rpc_server whether or not this was synchronous
 * and therefore the TC needs to be notified of completion.
 * 
 * Like wrappers, handlers are typically very short. The advantage of having the
 * handler handle the parameters and the packets is that the target routine
 * stays independent of the fifo/packet protocol and thus may be written in a
 * typical C manner. (i.e. in object oriented terms, the packet protocol is
 * encapsulated in the handler).
 */
// int
// hndlr_cxt_delete(void *parameter_ptr, fifo_ptr)
// {
// 	struct delete_send_struct *ptr = (struct delete_send_struct *) parameter_ptr;

// 	EV_ASSERT0(ptr->magic == LOCAL_MAGIC, "hndlr_cxt_delete() corrupted RPC packet received from TC");

// 	tpa_cxt_delete(ptr->TPID);

// 	return (EV_RPC_ASYNC_FLAG);	/* non sync call */

//}				/* hndlr_cxt_delete() */

#endif /* TPA */
