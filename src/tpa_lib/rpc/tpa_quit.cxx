/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: /tmp_mnt/net/ausp3/bl8/sar/tpa_lib/rpc/s.tpa_quit.cxx

	Purpose: Tell the routine looping on the fifo to stop looping.

	Created: Don Organ - October 12, 1989

	Purpose: Terminate the TPA server.

	History:
	  6-24-93  vas  Revised #ifdef DS/MM for multiple TPAs
	  8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                        Remove unneeded S_TPA #defines.

 ***************************************************************************/

#include <stdio.h>
#include <tpa.h>

   /* if RPC's are necessary, these data structures are used to
				          pass the parameters */
#define LOCAL_MAGIC	101010	       /* Value is arbitrary - used to verify data integrity */
/*-------------------------------------------
	fifo data structures
  -------------------------------------------*/
 /* The following C structs hold the procedural parameters during transfer across the fifo. There
    will be a unique struct for each TPA-RPC routine with parameters.  */

struct send_struct {
    int32 magic;		       /* Last parameter - the wrapper passes a known number to the
				          handler - to help verify data integrity */
};


#if defined(TPA)

/*-------------------------------------------
	hndlr_tpa_quit (TPA)
  -------------------------------------------*/
 /* Old comment .. This is the handler. It exist only on the TPA and is essentially the inverse of the wrapper
    (should it be called an "unwrapper"?). This routine, like all handlers, is called directly from
    the RPC server and is passed two parameters; the address of the parameter area (where the
    wrapper stuffed the procedural parameters into the packet), and the return fifo (if any results
    are to be returned). This routine unpacks this parameters and makes a typical C procedure call
    to the desired routine (this desired routine performs the functions desired by the TC). If this
    handler is for a procedure that returns parameters, it will allocate a return packet, and stuff
    the paratmers there. The return value from the handler indicates to the rpc_server whether or
    not this was synchronous and therefore the TC needs to be notified of completion.
 
 Like wrappers, handlers are typically very short. The advantage of having the handler handle the
    parameters and the packets is that the target routine stays independent of the fifo/packet
    protocol and thus may be written in a typical C manner. (i.e. in object oriented terms, the
    packet protocol is encapsulated in the handler). */

// int
// hndlr_tpa_quit (void *parameter_ptr, fifo_ptr /*tpa_to_tc_fifo*/)
// {
//     struct send_struct *ptr = (struct send_struct *) parameter_ptr;
//     EV_ASSERT0 (ptr -> magic == LOCAL_MAGIC, "hndlr_tpa_quit() corrupted RPC packet received from TC");
//     return(EV_RPC_EXIT_FLAG);
// }				       /* hndlr_tpa_quit() */

#endif /* TPA */

