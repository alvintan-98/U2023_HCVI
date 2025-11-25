/****************************************************************************
        Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

        fifo_server - On the TPA.

        Created: Futien Chen / Don Organ - June 28, 1989

        from rpc_server.c

		Services the regular fifo's. Whenever a packet
		is received in the FIFO, this routine:
			a) verifies the integrity of the data in the packet.
			b) retrieves a function-id code from the packet.
				This is an integer (enumeration) which
				corresponds to a sub-routine on the TPA
				that is to be invoked. The address
				of this sub-routine is stored in a look-up
				table.
			c) the sub-routine is called, and passed a single
				parameter, the address of the parameter area
				within the packet. Typical a C struct is at
				this address, and the sub-routine retrieves
				its parameters from this C struct.
			d) the return value of the subroutines indicates whether
				the packet is syncronous or asyncronous or a
				end of operations. If syncronous, the TC is informed
				of the awaiting packet, if asyncronous, no action
				is taken, and if end of operations, then the routine 
				returns with the transaction number of the packet
				that indicated the end.

 ***************************************************************************/

#include <tpa_context.h>


#include <stdarg.h>

#include <sys/time.h>

#if defined(PHASE_TPA_SIM) 
#define MAX_PACKET_LIST 	0x20
#else
#define MAX_PACKET_LIST 	0x10
#endif

static int SleepFileID = -1;
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <semaphore.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <sys/shm.h>
#include <pthread.h>
#include <signal.h>

/* Array used to capture the last n'th packets processed */
static struct {
	int function_id;	/* the function id of the packet */
	void *fifo;		/* from which fifo the packet is from */
	void *addr;		/* address of the packet */
	int transaction_num;	/* transaction number associated with this packet */
	int return_val;		/* the return value of the called packet, should start out as MAX_INT */
				/* ok so MAX_INT is weird but I had to use something that is not already being used */
	int id;			/* the pid of the process that sent the packet in simulate or tcid in hardware */
	double entry_time;	/* entry and exit times of the routines */
	double exit_time;
} packet_list[MAX_PACKET_LIST];

static signed int packet_list_index = -1; /* the index is incremented as the first thing done so that */	
					     /* nested calls gets handled correctly */

static struct packet_t *LastPacketPtr = NULL;

