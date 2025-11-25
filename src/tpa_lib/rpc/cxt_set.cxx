
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: cxt_set.c

	Created: Don Organ - October 11, 1989

	History:
	  6-24-93  vas  Revised #ifdef DS/MM for multiple TPAs
	  1-26-95  vas  Revised to use EV_ALLPIN_WRITE macro
	 06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
	 08-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                        Remove unneeded S_TPA #defines.

 ***************************************************************************/

#include <stdio.h>

#if defined(TPA)
#endif /* TPA */
extern int evSinglePinFilter;

#include <tpa_stage3.h>
#include <standard_cal.h>
#include "stdio.h"
#include "string.h"
#include "synchro_config.h"

#if !defined(TPA_BUS_H)
#endif /* TPA_BUS_H */

#define LOCAL_MAGIC	545482	       /* Value is arbitrary - used to verify data integrity */

/* if RPC's are necessary, these data structures are used to pass the parameters */

struct set_send_struct {
    int32 TPID;
    int32 magic;		       /* Last parameter - the wrapper passes a known number to the
				          handler - to help verify data integrity */
};

struct set_return_struct {	       /* this struct holds the return parameters (from TPA back to
				          TC) */
    int32 return_value;
    int32 magic;		       /* Last parameter - the handler passes a known number to the
						wrapper - to help verify data integrity */
};

#if defined(PHASE_EXEC_LIB)
int tpa_cxt_set ( int32 TPID );
/*-------------------------------------------
	fifo data structures
  -------------------------------------------*/
 /* The following C structs hold the procedural parameters during transfer across the fifo. There
    will be a unique struct for each TPA-RPC routine with parameters.  */

/*-------------------------------------------
	tr_tpa_cxt_set (the TC's version)
  -------------------------------------------*/
 /* Old comment ..  This is a wrapper. It is a small routine that is callable on the TC. It's responsibilities are:
    a) allocate a packet, and enclose the necessary information for the rpc_server (on the TPA) to
    determine which routine to call, b) stuff the parameters into a C struct, c) send the packet,
    and d) if this is a synchronous routine - wait for the response and unpack the return
    parameters.  */
boolean
tr_tpa_cxt_set (int32 TestProgramNumber)
{

    TR_DEBUG1 (TPA_CXT_SET, BIT_0, 0, "Enter tr_tpa_cxt_set(TestProgramNumber=%d)", TestProgramNumber);

// I do not think we need this code, commenting out

//     /* Allocate a packet */
//     if (tr_tpa[0].tpa_dpr -> InBreakPoint == 0) {	// not in a break point
// 	if (global_tc_to_tpa_fifo != orig_global_tc_to_tpa_fifo) { /* got out of sync some how */
// 	    EVe_Fifo::SetFifo(EVe_Fifo::RESTORE_FIFO);
// 	}
//     } else {
// 	if (global_tc_to_tpa_fifo == orig_global_tc_to_tpa_fifo) { /* got out of sync some how */
// 	    EVe_Fifo::SetFifo(EVe_Fifo::SET_BREAK_POINT);
// 	}
//     }

    /* Stuff the packet with the procedural parameters */
    int32 TPID = ConvertToTPID(TestProgramNumber);
    tpa_cxt_set (TPID);
    TR_DEBUG1 (TPA_CXT_SET, BIT_0, 0, "Exit tr_tpa_cxt_set(TPID=%d)", ConvertToTPID(TestProgramNumber));


  return TRUE; /* Return statement added for C++3.0 compatability    neela */
}				       /* tr_tpa_cxt_set */

#endif /* PHASE_EXEC_LIB */

#if defined(TPA)
/*-------------------------------------------
	hndlr_cxt_set (TPA)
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
// hndlr_cxt_set (void *parameter_ptr, fifo_ptr tpa_to_tc_fifo)
// {
//     struct set_send_struct *ptr = (struct set_send_struct *) parameter_ptr;
//     struct packet_t *new_packet_ptr;	/* pointer to the return packet */
//     struct set_return_struct *return_ptr;	/* pointer to the return struct */
//     int trans_num;	
//     int result;

//     EV_ASSERT0 (ptr -> magic == LOCAL_MAGIC, "hndlr_cxt_set() corrupted RPC received from TC");

//     result = tpa_cxt_set (ptr -> TPID);
//     EV_ASSERT2 (result == ptr->TPID, "hndlr_cxt_set() returned TPID(%08X) do not match requested TPID(%08X)",
// 		result, ptr->TPID);


//     new_packet_ptr = tr_allocate_packet (tpa_to_tc_fifo, TPA_CXT_SET, sizeof (struct set_return_struct), &trans_num, (fifo_ptr)NULL);	/* for the return data */
//     return_ptr = (struct set_return_struct *) new_packet_ptr -> parameter_area;

//     /* Load up the return struct, and send it */
//     return_ptr -> return_value = result;
//     return_ptr -> magic = LOCAL_MAGIC;
//     tr_send_packet (tpa_to_tc_fifo,new_packet_ptr);

//     return (EV_RPC_SYNC_FLAG);	

// }	    		       /* hndlr_cxt_set() */


#endif /* TPA */
