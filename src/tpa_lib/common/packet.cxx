 /***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	TPA - TC communications fifo

	Created: Don Organ, November 14, 1988

	Purpose: Establish an efficient but reliable communications
		mechanism between the TC and TPA.

	Example:

	Performance:

	Limitations & Side effects:

	Coding and Maintenance Information:

	Bugs:
		This implementation requires that all users of packets
		have access to the packet_t struct, so that they can
		find the parameter_area. Ideally, the internals should
		be protected, and most (all?) users only get the address of
		the parameter area.

		The self-tests are out of date.

	History:
	Mei-Mei Su	changed all stdout to stderr as requested.

 ***************************************************************************/


#include <stdio.h>
#include <tpa.h>
#include <packet.h>

#if !defined(PHASE_TPA)
#include <unistd.h>
#endif

#define INVALID -1

/*-------------------------------------------
	Global Data
  -------------------------------------------*/


/********************************/
/* MACRO : CHECK_ERROR()        */
/********************************/
#if !defined(TPA)

#include <hw_driver.hxx>
#define CHECK_ERROR() { \
        if (CheckTpaErrorFlag(0 /* Help this should be fast */)) { \
                evProcessErrorPacket(); \
        } \
}

#else
#define CHECK_ERROR() {}
#endif


static int32 transaction_number = 0;

/*-------------------------------------------
	tr_dump_packet_status
  -------------------------------------------*/
 /* This is a development and debugging tool that writes a lot of information about a packet onto
    stderr. */
void
tr_dump_packet_status ( struct packet_t *packet_ptr, const char *filename, int lineno)
{
    if (packet_ptr == NULL) {
	fprintf (stderr, "tr_dump_packet_status(%s,%d): pointer is NULL!\n", EV_NS(filename), lineno);
	return;
    }

    fprintf (stderr, "tr_dump_packet_status(%0tx,%s,%d)\n",  (uintptr_t)packet_ptr, EV_NS(filename), lineno);//32_to_64 porting
    fprintf (stderr, "\tMagic number = %d %s\n",  packet_ptr -> header.magic,
	     EV_NS(packet_ptr -> header.magic == TR_PACKET_MAGIC ? "OK" : "Wrong value"));
    fprintf (stderr, "\ttotal_size=%d\n", packet_ptr -> header.total_size);
    fprintf (stderr, "\tprevious_size=%d\n", packet_ptr -> header.previous_size);
    fprintf (stderr, "\tparam_len=%d\n", packet_ptr -> header.param_len);
    fprintf (stderr, "\tfunction_id=%d\n", packet_ptr -> header.function_id);
    fprintf (stderr, "\ttransaction_num=%d\n", packet_ptr -> header.transaction_num);
    fprintf (stderr, "\treturn_fifo=%tx\n", (uintptr_t)packet_ptr -> header.return_fifo);//32_to_64 porting
    fprintf (stderr, "\tchecksum=%0x\n", packet_ptr -> header.checksum);
    fprintf (stderr, "\tfifo_block_size=%0d\n", packet_ptr -> header.fifo_block_size);
    fprintf (stderr, "\tread_ptr=%0tx\n", (uintptr_t)packet_ptr -> header.read_ptr);//32_to_64 porting
    fprintf (stderr, "\t\tPID=%d\n", packet_ptr -> header.pid);
    fprintf (stderr, "\t\tdummy=%d\n", packet_ptr -> header.dummy);
    fprintf (stderr, "\t\tPresent value of the system's transaction number is %d\n", transaction_number);

}				       /* tr_dump_packet_status */

/*-------------------------------------------
	remove_packet
  -------------------------------------------*/
void
remove_packet ( void *fifo, struct packet_t *packet)
{
    TR_DEBUG2 (PACKET, BIT_14, 0, "remove_packet(fifo=%08x,packet=%08x)", fifo, packet);
    tr_assert(packet != NULL); /* make sure packet is there */

    CHECK_ERROR();

    ev_fifo_free (fifo,packet->header.total_size);

    EV_BREAK (PACKET, BIT_15, tr_dump_packet_status (packet, __FILE__, __LINE__));
}

