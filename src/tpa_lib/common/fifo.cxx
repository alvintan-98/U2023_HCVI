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
                The routines in this file create and support a data structure
                that is called a FIFO (first in, first out). It is intended
                to be used as a protocol for transfering information from the
                TC to the TPA or vice versa. Multiple FIFOs may be created,
                each is intended to be a one directional path from one CPU to
                another.

                The FIFO as a data structure consists of a header part and
                a data part. The header part is used to describe how much
                data is in the data part and where it is. Some of the fields
                in the header are intended to be modified by the reader (CPU)
                only, other fields are intended to be modified by the writer
                only. All modification of the header should take place through these
		routines only; other routines will be given pointers to the data
		area for addition or removal of data.

                These FIFOs are used by two asyncronous processes (maybe on separate
                CPUs, but with a shared memory area). One process is designated
                the writer, the other the reader. It can be thought that the
                writer sends data to the reader. The primary communication that
                the protocol layer (these routines) have between each other is
                via some of the fields in the  Below is a general
                description of the protocol:

                1) FIFO is created (by ev_create_fifo), the data area is empty,
			the read and write index are equal, and the end index is
			pointing to the next byte after the end of the data area,
			and the FIFO is waiting for information from the writer.

                                        data area
                                      +--------------+ <- end_index
                                      |              |                ^ end
                                      |              |                |
                                      |    empty     |                | addresses
                                      |              |                |
                                      |              |                |
                write_index ->        +--------------+ <- read_index  0 start

                2) The writer send some data to the reader, by allocating the required
			size block (ev_fifo_alloc), fill the block with data, and then send
			the block off (ev_fifo_put). At this point the write index points to
			the next empty byte, and the read index stays at 0.

                                        data area
                                      +--------------+ <- end_index
                                      |   empty      |                ^ end
                                      |              |                |
                write_index ->        | -  -  -  -  -|                | addresses
                                      | data written |                |
                                      | but not read |                |
                                      +--------------+ <- read_index  0 start

                3) The reader detects data present in the FIFO (ev_fifo_get) by the
			difference in write and read indexes, which is also the size of
			the contiguous data in the FIFO. The reader then read whatever
			data it needs at that moment, and free that FIFO space (ev_fifo_free).
			This increments the read index to equal write index again.

                                        data area
                                      +--------------+ <- end_index
                                      |   empty      |                ^ end
                                      |              |                |
                write_index ->        | -  -  -  -  -| <- read_index  | addresses
                                      |   empty      |                |
                                      |              |                |
                                      +--------------+                 0 start

                   Note: Since the reader and the writer are asyncronous processes,
                         the writer can be entering more data into the empty
                         area as the reader was retrieving the data written before.
			 Because the write and read indexes are advanced in chuncks,
			 the read process will not see a block until the write process
			 is finished writting it, and the write process will not over run
			 a block until the read process is finished reading it.

		4) Each put may or may not be followed immediately by a get. The
		   sequence may be put, put, put, get, put, get, get.
		   As long as all the data written into the FIFO is read out,
		   the FIFO integrity is preserved.  The number of calls to put and get
		   do not have to match as long as the amount of data is balanced.

                5) The blocks cannot be broken with part of it at the end of the FIFO, and
		   part of it wrap around at the top of the FIFO, so special handling
		   is required at the bottom of the FIFO to insure contiguous blocks.
                        Suppose the data area in a FIFO is 100 bytes long, and
                        previous operations have left both the read and write indexes
			at 70 bytes.  If the writer then requests 50 contiguous bytes,
			the following occurs:

				When the request (ev_fifo_alloc) is done, the routine
				notes that the empty area between the write and end
				index is not enough to fill the order, so it looks at
				the empty area between the start and the read index
				and found a suitable fit.  So it moves the end index
				to where the write index is and moves the write index
				to the start(step 2), fill the FIFO from the beginning and
			        then move the write_index to 50 bytes (step 3) (ev_fifo_put).

					(step 1)

                                        data area
                                      +--------------+ <- end_index
                                      |   empty      |                ^ end
                write_index ->        | -  -  -  -  -| <- read_index  |
                                      |              |                | addresses
                                      |   empty      |                |
                                      |              |                |
                end_index ->          +--------------+                0 start

					(step 2)

                                        data area
                                      +--------------+
                                      |   unused     |                ^ end
                end_index ->          | -  -  -  -  -| <- read_index  |
                                      |   empty      |                | addresses
                                      |              |                |
                                      |              |                |
                write_index ->        +--------------+                0 start

					(step 3)

                                        data area
                                      +--------------+
                                      |   unused     |                ^ end
                end_index ->          | -  -  -  -  -| <- read_index  |
                write_index->         |- -empty- - - |                | addresses
                                      | data written |                |
                                      | but not read |                |
                                      +--------------+                0 start

				To the reader, there is now a difference between
				the read and write index, and proceed to determine
				the size of the data available (ev_fifo_get). In doing
				so it detected that the read and end indexes are equal
			

        6) read_index and write_index operations:
                At any time the relationship of read_index and write_index may
                be one of the following:

	CASE 1: read_index == write_index
		In this case, there is no data in the FIFO, the reader rests until
		the writer signals that there is data in the FIFO by adjusting write_index.
		Any time read_index and write_index are not equal means there is data in
		the FIFO, and the reader may start processing.

        CASE 2: write_index > read_index
		In this case, the writer has entered data in the FIFO, and the
		reader may process it at its convience. The available data is
		in the space between the read_index and the write_index.
                                        data area
                                      +--------------+ <- end_index
                                      |   empty      |                ^ end
                write_index ->        | -  -  -  -  -|                |
                                      |   data       |                | addresses
                                      | -  -  -  -  -| <- read_index  |
                                      |   empty      |                |
                                      +--------------+                0 start

        CASE 3: read_index > write_index
		In this case, the writer has entered data in the FIFO and has
		wrapped around in the process. The available data are
		between the read_index and the end_index, and between the
		end and the read index.
                                        data area
                                      +--------------+
                                      |   empty      |                ^ end
                end_index ->          | -  -  -  -  -|                |
                                      |   data       |                | addresses
                                      | -  -  -  -  -| <- read_index  |
                                      |   empty      |                |
                write_index ->        | -  -  -  -  -|                |
                                      |   data       |                |
                                      +--------------+                0 start


Global Fifos:
Global Fifos are supported with the following restrictions:
	1) There can be only one global Fifo per system.
	2) There can only be one writer, and it must be the TC.
	3) TPAs can read from the global Fifo, but never write to it.
It works as follows:
	1) There is an array of read_index and next_read_index, one per reader (TPA).
	2) Each TPA process has a global_fifo_number which is an global variable
		int its process space (i.e. it is not an element of the Fifo struct).
		This global_fifo_number is the index into the read_index and
		next_read_index arrays.
	3) This global_fifo_number is initialized by tr_create_fifo, and is not
		modified thereafter.
	4) Global fifos are marked as global fifos in the  This mark
		is the # of readers of the global fifo. This # of reader must
		be less than the read_index and next_read_index arrays.
	5) The writer of the global fifo advances the read_index scalar - when
		there is no more room left to write.




        Bugs:

                Should be changed: Ideally this should be implemented as 2 C++
                        classes that are friends (or derived from same base class).
                        This would supply better enforcement that the reader doesn't
                        access the writer's privated data and vice versa.

                Should be checked: end_index timing relative to write_index and read_index.
                        When the writer sends a block, the write_index, and in some cases,
                        the read_index are updated. The reader keys off the write_index
                        and may then read the end_index. Need to ensure that the reader
                        doesn't read the end_index before it is writen by the writer.
                        Same issue when the reader resets the end_index, and the writer
                        reads it. Because of this, the end index should be moved first
			before moving the read or write indexes.


        History:
	  3-13-90 .MED.	Changed align pad to type tr_alignment_t.
	  5-22-90 .MMS. Modified many things.

 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <tpa.h>
static int SleepFileIDWR = -1;
static int SleepFileIDRD = -1;
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sched.h>

#if defined(ENVISION_TC)
#else
#define TIMESTAMP_SECTION(a)
#endif

#define INVALID -1
#define CREATE_MASK	0x12345678

#if defined(PHASE_EXEC_LIB)
int evFindSparcTPA();
#endif

/*-------------------------------------------
	Global Data
  -------------------------------------------*/
//32_to_64 porting
/******************************DEBUG******************************/
#define debug_tr_assert(xxx) { \
	if (!(xxx)) { \
		fprintf(stderr,"read=%08x write=%08x end=%08x size=%08x fifo=%0*tx\n", \
			local_read,local_write,local_end,size, int(sizeof(ev_fifo_ptr)<<1), (uintptr_t)fifo); \
		fprintf(stderr,"read=%08x write=%08x end=%08x size=%08x fifo=%0*tx\n", \
			fifo->read_index,fifo->write_index,fifo->end_index, \
			fifo->fifo_size, int(sizeof(ev_fifo_ptr)<<1), (uintptr_t)fifo); \
		tr_fail_assert("xxx",__FILE__,__LINE__); \
	} \
}


#define REVISION_NUMBER 1000000 * 8 + 10000 * 5 + 100 * 0 + 0

typedef struct fifo {
	/************************************************************************/
	/* BEGINNING OF HEADER INFORMATION				 */
	/************************************************************************/
	int32           magic;			 /* number to be used in integrity checks (don't
						  * change after creation of the fifo) */
	int32           revision;		 /* to keep the TC and TPA software revisions in
						  * sync */
	int32           inshmem;		 /* Flag - if non-zero then this fifo is in shared
						  * memory, otherwise (if 0) then this fifo is in
						  * the TPA Dual Port Ram. Used to determine
						  * whether or not to send a Unix signal when the
						  * fifo is full (i.e. signal only when in shared
						  * memory - the other side of the fifo must be
						  * another Unix process) */
	int32           tpa_number;		 /* FIFO's TPA number, if global then == -1 */
	int32 		tpa_pid;
	int32 		filler0;
	int32           fifo_size;		 /* # of bytes in data area (doesn't include
						  * header) fifo_size is initialized at creation,
						  * shouldn't be changed after that */
	int32           write_index;		 /* array index of next byte to write to.
						  * write_index should only be modified by the
						  * writing process */
	int32           read_index;		 /* Index to the next byte to read from for local
						  * fifo */
	int32           end_index;		 /* End of the local fifo according to the write
						  * wrap around */

	/* THESE support the global fifo that may be implemented. */
	int32           global_fifo_readers;	 /* Zero if this is a non-global fifo, otherwise
						  * this is the number of Readers of this global
						  * fifo. */
	int32           global_read_index[8];	 /* Array index (into data area) of next byte to
						  * read from. For global fifos this field is used
						  * only by the writer, the readers use the
						  * global_read_index. All elements are used, each
						  * for a different reader (element 0 is reserved
						  * for use by the writer only). */
	int32           created;		 /* Flag indicating when the FIFO is ready to be
						  * used. Needed by tr_fifo_ready(). */
	tr_alignment_t  align;			 /* This field is not used, but it encourages the
						  * compiler to align the data area on a word
						  * boundary suitable for values for double. (This
						  * is obviously very dependent on the compiler). */
	/************************************************************************/
	/* END OF HEADER INFORMATION				 */
	/************************************************************************/
	char            data[4];		 /* DATA section of the FIFO. The size will be
						  * determined by the creator this is just a place
						  * holder for the start of data */
}               ev_fifo_t;

typedef ev_fifo_t *ev_fifo_ptr;			 /* FIFO pointer */

static int32    global_index;			 /* Used only for global Fifos, and only if this
						  * process is the reader (i.e. on the TPA only).
						  * This is the index into the various
						  * global_xxx_index arrays in the fifo data
						  * structure. */

#define INDEX(fifo) (fifo->global_fifo_readers?global_index:0)

static struct timespec rqt = { 0, 1000 };
static signed int num_online_processors = sysconf(_SC_NPROCESSORS_ONLN);

/********************************/
/*     MACRO : LOOK_FOR_TIMEOUT */
/********************************/
#if !defined(TPA)
#define LOOK_FOR_TIMEOUT(tout,tf) { 	/* Handle timeout for the routines */ \
	if ((tout) >= 0)  {	/* if a timeout was specified. */  \
		/* if the fifo is in shared memory  use the signal and sleep */ \
		if (local_inshmem && (tout) != 0) { \
			if ((tf)->tpa_number != -1) { /* individual TPA */\
				/* signal the TC to hurry up and sleep */\
				tr_signal_and_sleep (	/* signal that TPA only */\
					tr_sp->tpa_process_id[(tf)->tpa_number], \
					(tout) /* second */ );\
				(tout) = 0; /* either signalled or timeout */ \
			} else /* signal to group */\
				tr_signal_and_sleep ( 0 /* means group */,\
					(tout) /* second */ );\
			(tout) = 0; /* either signalled or timeout */ \
		} else { /* timeout */ \
			*ptr = (void *) NULL; \
			return(-1); \
		} \
	} else {	/* no timeout required */\
		/* for sun4, use the signal and sleep for 1 sec and go back and look */\
		if (local_inshmem) { /* if fifo is in shared memory */\
			if ((tf)->tpa_number != -1) { /* individual TPA */\
				/* signal the TC to hurry up and sleep */\
				tr_signal_and_sleep ( /* only that TPA */\
					tr_sp->tpa_process_id[(tf)->tpa_number], \
					(int) 1 /* default second */ );\
			} else /* signal to group */\
				tr_signal_and_sleep ( 0 /* means group */,\
					(int) 1 /* default second */ );\
		} else { \
                          sched_yield();\
		}\
	} \
}
#else /* !TPA */

#if defined(PHASE_TPA_SIM) 
#define LOOK_FOR_TIMEOUT(tout,tf) { 	/* Handle timeout for the simulated TPA routines */ \
	if ((tout) >= 0) { /* timeout required */ \
		if ((tout) != 0) { \
			tr_signal_and_sleep ( 0 /* means group */,\
				(int) (tout) /* default second */ );\
			(tout) = 0; /* either signalled or timeout */ \
		} else { /* timeout */ \
			*ptr = (void *) NULL; \
			return(-1); \
		} \
	} else { /* no timeout required */ \
			tr_signal_and_sleep ( 0 /* means group */,\
				(int) 1 /* default second */ );\
	} \
}
#else
#define LOOK_FOR_TIMEOUT(tout,tf) { 		 /* Handle timeout for the Hardware is not needed */ \
	if ((tout) <= 0) return(-1); }
#endif /* PHASE_TPA_SIM  */

#endif	/* !TPA */

/********************************/
/* END MACRO : LOOK_FOR_TIMEOUT */
/********************************/

/********************************/
/*     MACRO : SIGNAL_WRITE	*/
/********************************/
#if !defined(TPA)
#define SIGNAL_WRITE(ft, sz) { \
		/* on the TC running simulation mode, we want to kick the TPA */ \
		/* back into action every time we put something into FIFO */ \
		if (local_inshmem) { \
			if ((ft)->tpa_number != -1) { \
				send_signal(tr_sp->tpa_process_id[(ft)->tpa_number]); \
			} else send_signal(0); /* for a global FIFO signal group */ \
		} else if ((ft)->tpa_pid != 0) { \
			if (SleepFileIDWR >= 0 ) { \
				int cnt = write(SleepFileIDWR, &sz, 4); \
                                if (cnt < 0) { \
                                        if (errno != EAGAIN) { \
					        close(SleepFileIDWR); \
					        SleepFileIDWR = -1; \
					} \
				} \
 			} else { \
				umask(0); \
				mknod(GetTpaServerNode(), S_IFIFO | S_IRWXO | S_IRWXG | S_IRWXU, 0); \
				SleepFileIDWR = open(GetTpaServerNode(), O_WRONLY | O_NDELAY); \
				if (SleepFileIDWR < 0) { \
				    perror(GetTpaServerNode());	\
				} \
			} \
		} \
}
#else
#define SIGNAL_WRITE(ft, sz) {}
#endif
/********************************/
/* END MACRO : SIGNAL_WRITE	*/
/********************************/

/********************************/
/* MACRO : CHECK_ERROR()        */
/********************************/
#if !defined(TPA)

#include <hw_driver.hxx>
#define CHECK_ERROR(tpa_num) { \
        if (CheckTpaErrorFlag(tpa_num)) { \
                evProcessErrorPacket(); \
        } \
}

#else
#define CHECK_ERROR(tpa_num) {}
#endif




/*-------------------------------------------
	tr_dump_fifo_status
  -------------------------------------------*/
 /*
  * This is a development and debugging tool that writes a lot of information about a FIFO onto
  * stderr.
  */
void
tr_dump_fifo_status( void *Fifo, const char *filename, int lineno)
{
	int             read_index, write_index, end_index;
	ev_fifo_ptr	fifo = (ev_fifo_ptr) Fifo;
	if (fifo == NULL) {
		fprintf(stderr, "tr_dump_fifo_status(%s,%d): fifo is NULL!\n", EV_NS(filename), lineno);
		return;
	}
	fprintf(stderr, "tr_dump_fifo_status(%0tx,%s,%d)\n",  (uintptr_t)fifo, EV_NS(filename), lineno);//32_to_64 porting

	fprintf(stderr, "\tMagic number = %d %s\n", 
		fifo->magic, EV_NS(fifo->magic == TR_FIFO_MAGIC ? "OK" : "Wrong value"));
	fprintf(stderr, "\tRevision = %d %s\n", 
		fifo->revision, EV_NS(fifo->revision == REVISION_NUMBER ? "OK" : "Wrong value"));
	fprintf(stderr, "\tfifo_size=%d\n", fifo->fifo_size);

	if (fifo->tpa_number == -1) {	/* if this is a global fifo */
		fprintf(stderr, "\tTHIS IS A GLOBAL FIFO (INDEX=%d)\n", INDEX(fifo));
		fprintf(stderr, "\tread_index=%d\n", fifo->global_read_index[INDEX(fifo)]);
		read_index = fifo->global_read_index[INDEX(fifo)];
	} else {		/* local FIFO */
		fprintf(stderr, "\t THIS FIFO belong to tpa # %d\n", fifo->tpa_number);
		fprintf(stderr, "\tread_index=%d\n", fifo->read_index);
		read_index = fifo->read_index;
	}
	fprintf(stderr, "\twrite_index=%d\n", fifo->write_index);
	fprintf(stderr, "\tend_index=%d\n", fifo->end_index);
	fprintf(stderr, "\tinshmem=%d\n", fifo->inshmem);

	if (TR_DEBUG(FIFO, BIT_18, 0)) {	/* Dump contents of the fifo! */

		fprintf(stderr, "Contents of FIFO (warning may be altered by other\n");
		fprintf(stderr, "processes while this dump is occurring!)\n");

		write_index = fifo->write_index;
		end_index = fifo->end_index;
		for (; read_index != write_index;) {
			if (read_index == end_index)
				read_index = 0;
			if ((read_index & 0x1f) == 0)
				fprintf(stderr, "\n%08x: ", read_index);
			fprintf(stderr, "%02x ", fifo->data[read_index++] & 0xff);
			if (!TR_DEBUG(FIFO, BIT_18, 0))
				break;
		}		/* for */
		fprintf(stderr, "\n");
	}			/* if TR_DEBUG */
}						 /* tr_dump_fifo_status */

/**********************************************************************************************/
/*  The following routines should only be accessed by the writer (not the reader)             */
/**********************************************************************************************/

/* ev_fifo_alloc() -    Sit aside the requested space in the fifo and return the
 *                      maximum number of bytes it can set aside without having to
 *                      wrap around.  The pointer to the first byte of this space is
 *                      returned in ptr.  If timeout is not < 0, and the space
 *                      cannot be found within that time, then, a -1 is returned and ptr
 *                      is set to NULL.  If timeout is < 0, then wait forever.
 */

int32
ev_fifo_alloc(void *Fifo, int32 timeout, int32 size, void **ptr)
{
	ev_fifo_ptr fifo = (ev_fifo_ptr) Fifo;
	/* local copies of these indexes because they could change, and if this is across */
	/* this bus, it will reduce the number of bus accesses. */
	int32           local_write, local_end, local_read;
#if !defined(TPA)
	int32           local_inshmem;
#endif

	EV_ASSERT0(fifo != NULL, "FIFO is NULL, No valid FIFO given");
	EV_ASSERT3(fifo->magic == TR_FIFO_MAGIC, "Corrupted FIFO 0x%08X: (%08X != %08X) Your TPA may have died!",
		fifo, fifo->magic, TR_FIFO_MAGIC);
	EV_ASSERT3(fifo->revision == REVISION_NUMBER, 
		"FIFO 0x%08X revision mismatch: (%08X != %08X) The FIFO your are trying to talk to is not from the same enVision target",
		fifo, fifo->revision , REVISION_NUMBER);

	TR_DEBUG4(FIFO, BIT_6, 0, "ev_fifo_alloc(): (fifo=%08x timeout=%d size=%d ptr=%08x)",
		fifo,timeout,size,ptr);
	TR_DEBUG4(FIFO, BIT_20, 0, "ev_fifo_alloc[fifo=%08x read_index=%08x write_index=%08x end_index=%08x]",
		fifo, fifo->read_index, fifo->write_index, fifo->end_index);
	/* At anyone time, the FIFO will be in one of three cases, see above */

	EV_ASSERT1(size > 0, "ev_fifo_alloc 0x%08X: Trying to allocate a packet of size 0", fifo);
	EV_ASSERT1(ptr != (void **) NULL,"ev_fifo_alloc 0x%08X: A non-NULL pointer to the packet pointer is required", fifo);
	/* with a block that is half the size of the fifo, we can lock up the fifo forever */
	EV_ASSERT3(size <= fifo->fifo_size / 2, 
		"ev_fifo_alloc 0x%08X: Requested packet size %d is too big for this FIFO, the max size is %d",
		fifo, size, fifo->fifo_size/2);

#if !defined(TPA)
	local_inshmem = fifo->inshmem;
#endif

	CHECK_ERROR(fifo->tpa_number);

	while (1) {		/* loop until enough free space is available */

	/* 
	 * getting these index values are very important. If the value of 
	 * the end index changes between the reading of the read index and 
         * the end index, or the read index changes between the reading of
	 * the write index and the read index, then the FIFO may not be in the
	 * state that it is currently in.
	 */
		local_read 	= fifo->read_index;	/* make a copy for this loop */
		local_end 	= fifo->end_index;
		local_write 	= fifo->write_index;

		if (local_write >= local_read) {	/* CASE 1 and CASE 2 */

			/*
			 * read index must wrap with the write index so the end index would have
			 * reset
			 */
			if (local_end == fifo->fifo_size) { /* no wrapping */

				if (local_end - local_write >= size) {	/* fit at end */
					TR_DEBUG0(FIFO, BIT_8, 0, "ev_fifo_alloc(): - end");
					*ptr = (void *) &fifo->data[local_write];
					TR_DEBUG3(FIFO, BIT_6, 0, "ev_fifo_alloc(fifo=%08x,size=%d)=%08x (end) ", fifo, size, *ptr);
					EV_BREAK (FIFO, BIT_7, tr_dump_fifo_status(fifo, __FILE__, __LINE__));
					return (local_end - local_write);	/* return the total size */
				}
				/* Try fitting the size at the beginning of the FIFO */
				if (local_read > size) {	/* fits on top */
					TR_DEBUG0(FIFO, BIT_8, 0, "ev_fifo_alloc(): - beginning");

					debug_tr_assert(fifo->end_index == local_end); /* not changed */
					fifo->end_index = local_write;	/* adjust the end index */
					fifo->write_index = 0;	/* wrap around */
					*ptr = (void *) &fifo->data[0];
					TR_DEBUG3(FIFO, BIT_6, 0, "ev_fifo_alloc(fifo=%08x,size=%d)=%08x (beginning)", fifo, size, *ptr);
					EV_BREAK (FIFO, BIT_7,tr_dump_fifo_status(fifo, __FILE__, __LINE__));
					return (local_read - 1);	/* return the size, with 1 byte
									 * gap. */
				}
				debug_tr_assert(local_read != local_write);	/* will never fit */
			} else { /* just wrapped, so re-read and go to case 3*/
				local_read = fifo->read_index;	/* make a copy for this loop */
				local_end = fifo->end_index;
				local_write = fifo->write_index;
			}

		} 
		/* CASE 3 */
		if ((local_read - local_write) > size) {	/* fit between */
			TR_DEBUG0(FIFO, BIT_8, 0, "ev_fifo_alloc(): - in between");
			*ptr = (void *) &fifo->data[local_write];
			TR_DEBUG3(FIFO, BIT_6, 0, "ev_fifo_alloc(fifo=%08x,size=%d)=%08x (case 3)", fifo, size, *ptr);
			EV_BREAK(FIFO, BIT_7, tr_dump_fifo_status(fifo, __FILE__, __LINE__));
			return (local_read - local_write - 1);	/* return the size, with 1
									 * byte gap. */
		}		/* CASE 3 */

		/*
		 * Get here only if there is not enough contiguous free space and there is a
		 * possiblity succeed. The only thing to do is wait so that the reader can catch
		 * up, and free some more space.
		 */

		if (TR_DEBUG2(FIFO, BIT_9, 0, "ev_fifo_alloc(fifo=%08x,size=%d) Insufficient space available - waiting!", fifo, size))
			EV_BREAK (FIFO, BIT_7, tr_dump_fifo_status(fifo, __FILE__, __LINE__));

		/*
		 * Wait for the space to become available or the time to run out. The timeout is
		 * only used for the simulator for now.
		 */
		LOOK_FOR_TIMEOUT(timeout, fifo);
		CHECK_ERROR(fifo->tpa_number);
		TR_DEBUG0(FIFO, BIT_7, 0, "ev_fifo_alloc(): - Waiting for this thing to get enough space");

	}			/* while 1 - waiting for available space */

}						 /* ev_fifo_alloc */


/*-------------------------------------------
	ev_fifo_put
  -------------------------------------------*/
/* ev_fifo_put() -	Move the write pointers "size" number of bytes and return the
 *                      number of bytes still available to write.
 *                      A previous call to ev_fifo_alloc must have allocated at least
 *                      "size" bytes first so no wrap around or misfit is expected.
 */

int32
ev_fifo_put(void * Fifo, int32 size)
{
	ev_fifo_ptr fifo = (ev_fifo_ptr) Fifo;
	int32 local_write, local_read, local_end;	/* static copies of indexes */
#if !defined(TPA)
	int32 local_inshmem;
#endif
	EV_ASSERT0(fifo != NULL, "FIFO is NULL, No valid FIFO given");
	EV_ASSERT3(fifo->magic == TR_FIFO_MAGIC, "Corrupted FIFO 0x%08X: (%08X != %08X) Your TPA may have died!",
		fifo, fifo->magic, TR_FIFO_MAGIC);
	EV_ASSERT3(fifo->revision == REVISION_NUMBER, 
		"FIFO 0x%08X revision mismatch: (%08X != %08X) The FIFO your are trying to talk to is not from the same enVision target",
		fifo, fifo->revision , REVISION_NUMBER);

	TR_DEBUG2(FIFO, BIT_10, 0, "ev_fifo_put(fifo=%08x, size=%08x)", fifo, size);
	TR_DEBUG4(FIFO, BIT_21, 0, "ev_fifo_put[fifo=%08x read_index=%08x write_index=%08x end_index=%08x]",
		fifo, fifo->read_index, fifo->write_index, fifo->end_index);

	CHECK_ERROR(fifo->tpa_number);
	/* 
	 * getting these index values are very important. If the value of 
	 * the end index changes between the reading of the read index and 
         * the end index, or the read index changes between the reading of
	 * the write index and the read index, then the FIFO may not be in the
	 * state that it is currently in.
	 */
	local_read 	= fifo->read_index;
	local_end 	= fifo->end_index;
	local_write 	= fifo->write_index;
#if !defined(TPA)
	local_inshmem 	= fifo->inshmem;
#endif


	if (local_write >= local_read) {	/* CASE 1 or CASE 2 */
		debug_tr_assert((local_end - local_write) >= size);	/* has to fit */
		fifo->write_index = local_write + size;
		EV_BREAK (FIFO, BIT_11, tr_dump_fifo_status(fifo, __FILE__, __LINE__));
		SIGNAL_WRITE(fifo, size);
		return (local_write - local_end);
	} else {		/* CASE 3 */
		debug_tr_assert(local_read - local_write >= size);
		fifo->write_index = local_write + size;
		EV_BREAK (FIFO, BIT_11, tr_dump_fifo_status(fifo, __FILE__, __LINE__));
		SIGNAL_WRITE(fifo, size);
		return (local_read - local_write);
	}

}						 /* ev_fifo_put */


/**********************************************************************************************/
/*  The following routines should only be accessed by the reader (not the writer)             */
/**********************************************************************************************/


/*-------------------------------------------
	ev_fifo_free
  -------------------------------------------*/
/* ev_fifo_free() -     Move the read pointers "size" number of bytes and return the
 *                      number of bytes still available to read. If unsucessfull a
 *                      -1 is returned. ev_fifo_get must have been called and
 *                      indicated that there was at least "size" bytes of read in fifo
 */

int32
ev_fifo_free(void * Fifo, int32 size)
{
	ev_fifo_ptr fifo = (ev_fifo_ptr) Fifo;
	int32 local_read, local_write, local_end; /* static copies of indexes */
	int32 SizeLeft;

	TR_DEBUG2(FIFO, BIT_16, 0, "ev_fifo_free(fifo=%08x size=%d)", fifo,size);
	TR_DEBUG4(FIFO, BIT_23, 0, "ev_fifo_free[fifo=%08x read_index=%08x write_index=%08x end_index=%08x]",
		fifo, fifo->read_index, fifo->write_index, fifo->end_index);
	EV_ASSERT0(fifo != NULL, "FIFO is NULL, No valid FIFO given");
	EV_ASSERT3(fifo->magic == TR_FIFO_MAGIC, "Corrupted FIFO 0x%08X: (%08X != %08X) Your TPA may have died!",
		fifo, fifo->magic, TR_FIFO_MAGIC);
	EV_ASSERT3(fifo->revision == REVISION_NUMBER, 
		"FIFO 0x%08X revision mismatch: (%08X != %08X) The FIFO your are trying to talk to is not from the same enVision target",
		fifo, fifo->revision , REVISION_NUMBER);

	EV_ASSERT1(fifo->write_index != fifo->read_index,"There is nothing to free, the FIFO 0x%08X is emptry", fifo);	/* fifo is empty */

	/* 
	 * getting these index values are very important. If the value of 
	 * the end index changes between the reading of the write index and 
         * the end index, or the write index changes between the reading of
	 * the write index and the read index, then the FIFO may not be in the
	 * state that it is currently in.
	 */
	local_write = fifo->write_index;
	local_end = fifo->end_index;
	local_read = fifo->read_index;

	if (local_write > local_read) {	/* CASE 2 */
		debug_tr_assert((local_write - local_read) >= size);	/* better fit */
		fifo->read_index = local_read + size;
		EV_BREAK (FIFO, BIT_17, tr_dump_fifo_status(fifo, __FILE__, __LINE__));
		SizeLeft = local_write - local_read;
	} else {		/* CASE 3 */
		debug_tr_assert(local_write != local_read); /* fifo not empty */
		debug_tr_assert((local_end - local_read) >= size);	/* better fit */
		fifo->read_index = local_read + size;
		EV_BREAK(FIFO, BIT_17, tr_dump_fifo_status(fifo, __FILE__, __LINE__));
		SizeLeft = local_end - local_read;
	}

	return(SizeLeft);
}

// This function returns a char * that is the path to the TPA_TESTER_NODE pipe.
// Now evtc and tpa get to the same location and it no longer is hardcoded 
//but a service.
const char * GetTpaServerNode ()
{
    static char tester_node_name[PATH_MAX] = "";
    static boolean tester_node_name_set = FALSE;

    if (tester_node_name_set == FALSE) {
	char *tester_name = ((tr_sp) && (tr_sp->tester_name[0] != '\0')) ? (tr_sp->tester_name) : getenv("LTX_TESTER");
	if (tester_name != NULL) {
	    sprintf (tester_node_name, "/ltx/testers/%s/ports/TPA_SERVER_NODE", tester_name);
	    tester_node_name_set = TRUE;
	}
    }	
    return tester_node_name;
}
