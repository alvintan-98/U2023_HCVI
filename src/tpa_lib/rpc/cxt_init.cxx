
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: cxt_init.c

	Created: Don Organ - October 11, 1989

	Purpose: Routines to manage the TPA context. The TPA can
		be connected to multiple contexts (environments). (For example,
		two test heads). The context is a C struct defined
		in tpa.h which contains all the static information that
		must change from one context to another.

	History:
	  6-24-93  vas  Revised #ifdef DS/MM for multiple TPAs
	  8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                        Remove unneeded S_TPA #defines.

 ***************************************************************************/

#include <stdio.h>
#include <tpa.h>

#if defined(TPA)
#include <tpa_context.h>
#endif /* TPA */

/* if RPC's are necessary, these data structures are used to pass the parameters */
#define LOCAL_MAGIC	654321	       /* Value is arbitrary - used to verify data integrity */
/*-------------------------------------------
	fifo data structures
  -------------------------------------------*/
 /* The following C structs hold the procedural parameters during transfer across the fifo. There
    will be a unique struct for each TPA-RPC routine with parameters.  */

struct init_send_struct {
    int32 hw_tpa_number;
    int32 logical_tpa_number;
    int32 TPID;			       /* test program context identification */
    int32 test_head;
    int32 s_tpa;			/* bitmap of the number of TPA specified */
    ev_PackedSiteInfo LoadedSite;
    int32 magic;		       /* Last parameter - the wrapper passes a known number to the
				          handler - to help verify data integrity */
};

struct init_return_struct {
    int32 TPID;			       /* test program context identification */
    int32 magic;		       /* Last parameter - the wrapper passes a known number to the
				          handler - to help verify data integrity */
};

#if defined(PHASE_EXEC_LIB)
/*-------------------------------------------
	tr_tpa_cxt_init (the TC's version)
  -------------------------------------------*/
 /* This is a wrapper. It is a small routine that is callable on the TC. It's responsibilities are:
    a) allocate a packet, and enclose the necessary information for the rpc_server (on the TPA) to
    determine which routine to call, b) stuff the parameters into a C struct, c) send the packet,
    and d) if this is a synchronous routine - wait for the response and unpack the return
    parameters.  */
int tpa_cxt_init (int32 hw_tpa_number, int32 logical_tpa_number, int32 TPID, int32 test_head, int32 s_tpa,  ev_PackedSiteInfo &LoadedSite);

boolean
tr_tpa_cxt_init ( int32 hw_tpa_number, int32 logical_tpa_number, int32 TestProgramNumber, int32 test_head , int32 s_tpa,  ev_PackedSiteInfo &LoadedSite)
{
    TR_DEBUG5 (TPA_CXT_INIT, BIT_0, 0, "Enter: tr_tpa_cxt_init(tpa=%d, logical tpa=%d, TestProgramNumber=%d, test head=%d, s_tpa = %d )",
	       hw_tpa_number, logical_tpa_number, TestProgramNumber, test_head, s_tpa);

    int32 TPID =  ConvertToTPID(TestProgramNumber);
    // EV_ASSERT0 (return_ptr->TPID == ConvertToTPID(TestProgramNumber), "tr_tpa_cxt_init() TPA CPU returned invalid TPID");

    int32 tpid = tpa_cxt_init ( hw_tpa_number, logical_tpa_number, TPID, test_head , s_tpa,  LoadedSite);

    TR_DEBUG4 (TPA_CXT_INIT, BIT_0, 0, "Exit: tr_tpa_cxt_init(tpa=%d, logical tpa=%d, TPID=%d, test head=%d)",
	       hw_tpa_number, logical_tpa_number, ConvertToTPID(TestProgramNumber), test_head);

    return TRUE; /* Added for C++3.0 compatability   Neela */ 
}				       /* tr_tpa_cxt_init() */

#endif /* PHASE_EXEC_LIB */

#if defined(TPA)
/*-------------------------------------------
	hndlr_cxt_init (TPA)
  -------------------------------------------*/
 /* This is the handler. It exist only on the TPA and is essentially the inverse of the wrapper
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
// hndlr_cxt_init (void *parameter_ptr, void *tpa_to_tc_fifo)
// {
//     struct packet_t *packet_ptr;
//     struct init_send_struct *ptr = (struct init_send_struct *) parameter_ptr;
//     struct init_return_struct *ret;
//     int32 trans_num;
//     int32 TPID;

//     EV_ASSERT0 (ptr -> magic == LOCAL_MAGIC, "hndlr_cxt_init() received corrupted RPC packet from TC");

//     TPID = tpa_cxt_init (ptr -> hw_tpa_number,
// 		  ptr -> logical_tpa_number,
// 		  ptr -> TPID,
// 		  ptr -> test_head, 
// 		  ptr -> s_tpa, ptr -> LoadedSite);


//     packet_ptr = tr_allocate_packet (tpa_to_tc_fifo, TPA_CXT_INIT, sizeof (struct init_return_struct), &trans_num, (void *) NULL);
//     ret = (struct init_return_struct *) packet_ptr->parameter_area;
//     ret->TPID = TPID;
//     ret->magic = LOCAL_MAGIC;
//     tr_send_packet(tpa_to_tc_fifo, packet_ptr);

//     return (EV_RPC_SYNC_FLAG);			       /* syncronous */

// }				       /* hndlr_cxt_init() */

/*-------------------------------------------
	tpa_cxt_init (TPA version)
  -------------------------------------------*/
 /* This is the real routine, that runs on the TPA and does the work expected by the TC.  */
int tpa_cxt_init (int32 hw_tpa_number, int32 logical_tpa_number, int32 TPID, int32 test_head, int32 s_tpa,  ev_PackedSiteInfo &LoadedSite)
{
#if defined(PHASE_TPA_SIM) 
    int inshmem = 1;
#else
    int inshmem = 0;
#endif /* PHASE_TPA_SIM */

    TR_DEBUG5 (TPA_CXT_INIT, BIT_0, 0, "Enter: tpa_cxt_init(phys tpa=%d, logical tpa=%d, TPID=%d, test head=%d , s_tpa = %d)",
	       hw_tpa_number, logical_tpa_number, TPID, test_head, s_tpa);

    if (physical_tpa_number != hw_tpa_number) {
	TR_DEBUG2 (TPA_CXT_INIT, BIT_1, 0, "tpa_cxt_init(): hw tpa #(%d) != physical tpa #(%d): No action performed",
		   hw_tpa_number, physical_tpa_number);
	return 0;		       /* Not for this tpa - ignore it */
    }
    tp_rec_t *context = context_list().AddContext(TPID, logical_tpa_number, test_head);
	/* if context is already in use, then delete it and start a new one */
    if (context == (tp_rec_t *) NULL) {	/* already exists */
	TR_DEBUG1 (TPA_CXT_INIT, BIT_1, 0, 
	    "tpa_cxt_init(): Context (TPID=%d) exists: DEATH TO THE OLD CONTEXT!!",TPID);
	/* delete and re-add */
	context_list().DeleteContext(TPID);
    	context = context_list().AddContext(TPID, physical_tpa_number, test_head);
    }

    if ( context != NULL) {
	context->s_tpa = s_tpa;
	context->SetLoadedSites (LoadedSite);
	context->ActiveSites = LoadedSite;
	context->EnableSites = LoadedSite;
        for (int ii = 0; ii < PINS_PER_TPA; ii++) {
                context->PinToSite[ii] = ev_NoSite;
        }
        memset (context->FarmUsed, (char) FALSE, sizeof(context->FarmUsed));
        memset (context->PinToSiteSSIds, (char) EV_SS_ID_INVALID, sizeof(context->PinToSiteSSIds));
    }
    TR_DEBUG4 (TPA_CXT_INIT, BIT_0, 0, 
	"Exit: tpa_cxt_init(phys tpa=%d, logical tpa=%d, TPID=%d, test head=%d)",
	       physical_tpa_number, logical_tpa_number, TPID, test_head);

    return(TPID); /* make this a checking sync call to the tpa */

}				       /* tr_tpa_cxt_init () */

#endif /* TPA */




