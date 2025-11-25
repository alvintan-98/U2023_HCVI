/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	get_shmem_ptr - Returns a pointer to the shared memory area.

	Created: Don Organ, November 30, 1988

	Purpose: The shared memory area is where many global data structures
		live that must be shared between the test program, and other
		software, such as RTM, utilities or the user interface. This
		routine returns a pointer to this memory area, or, if it doesn't
		already exist, creates this shared memory area.

	Example:
		shmem_struct *tr_sp;
		tr_sp = tr_get_shmem_ptr(key, sizeof(shmem_struct) );
		if ( tr_sp == NULL ) {
			perror(NULL); ...

	Performance:

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:

	History: Modified to build under C++  09/16/93  -Neela

 ***************************************************************************/

#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <mtplib/tcid.hxx>
#include "primitives.h"

#define BADADDR (char *)(-1)

// This is in /vobs/src/4gl/base/shmptr/Shmptr.cxx
extern char* get_vmemory_ptr( int the_key, int the_size, boolean* the_new );

extern int ev_i_am_evtc;
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;

//keep a list of the attached shared memory segment, on program unload,
//evtc need to detach those segements, otherwise the file descriptor used
//by the attached segment will not be freed and we'll end of using all
//available file descriptors and will eventually fail - yux 05/16/2003
//note sure if the above statement is true anymore after found out file
//descriptor problems elsewhere, but this detach operation should be done
//anyway - yux 05/27/2003

static int cur_shmem_segs = 0; //how many attached
static int max_shmem_segs = EVX_MAX_KEYS_PER_TCID;  //how many pointer allocated
//use dynamic mem to allow flexible size, although we know EVX_MAX_KEYS_PER_TCID should be enough
static void ** shmem_segments = new void *[EVX_MAX_KEYS_PER_TCID] ; //where attached
static int * shmem_keys = new int[EVX_MAX_KEYS_PER_TCID]; //key
static int * shmem_sizes = new int[EVX_MAX_KEYS_PER_TCID]; //size (for shmget)

static void add_shmem_segment(void *seg, int key, int size)
    {
    if (cur_shmem_segs >= max_shmem_segs)
        {
        max_shmem_segs += EVX_MAX_KEYS_PER_TCID;
        shmem_segments = (void **)realloc(shmem_segments, max_shmem_segs * sizeof(void *));
        shmem_keys = (int *)realloc(shmem_keys, max_shmem_segs * sizeof(int));
        shmem_sizes = (int *)realloc(shmem_sizes, max_shmem_segs * sizeof(int));
        }
    shmem_segments[cur_shmem_segs] = seg;
    shmem_keys[cur_shmem_segs] = key;
    shmem_sizes[cur_shmem_segs] = size;
    cur_shmem_segs++;
    }



/*-------------------------------------------
	get_shmem_ptr()
  -------------------------------------------*/
char *
tr_get_shmem_ptr (int key, int size, boolean *new_flag, bool new_segment_only)
{
    int id = -1;
    char *return_ptr = NULL;
    bool newSegment = true;

    return_ptr = get_vmemory_ptr( key, size, new_flag );
    if( return_ptr ) return return_ptr;

    // if the new_segment_only flag is set, we are not allowed to attach to an
    // existing segment with this key - in the new shared memory implementation, this
    // key could belong to another process - this approach is used to find the next
    // available key
    if (new_segment_only) {
      id = shmget((key_t) key, size, 0666 | IPC_CREAT | IPC_EXCL);
      if (id == -1)
	newSegment = false;
    }
    else {
      // we are allowed to attach to an existing segment, so try to do that first
      id = shmget((key_t) key, size, 0);
      if (id != -1)
	newSegment = false;  // found existing segment
      else
	// didn't find an existing one so try to make a new one
	id = shmget((key_t) key, size, 0666 | IPC_CREAT);
    }
    
    // diana - the new_flag is always set to indicate whether a segment already
    // existed regardless of whether we are completely successful because the old
    // version of this function was doing that and I cannot be sure if there are
    // callers expecting that behavior 
    if (new_flag != NULL)
      *new_flag = newSegment;

    // if we have a segment id, then we either made a new segment or found an
    // existing one - attach the segment to this process
    if (id != -1) {

      char *ptr = (char *)shmat (id, 0, 0);
      if (ptr == BADADDR) {
    char szError[1024];
	fprintf(stderr, "Error: can not attach to shared memory (ID = %d) - %s(errno = %d)\n", id, strerror_r(errno, szError, 1024), errno);
      }
      else {
	return_ptr = ptr;

	if (ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt)
	  add_shmem_segment ((void *)ptr, key, size); //store it so evtc knows how to detach it on unload
      }
    }
    
    if (tr_sp)
      TR_DEBUG5 (GET_SHMEM_PTR, BIT_0, 0,
		 "tr_get_shmem_ptr(key=%08x, size=%d, &new=%08x)=%08x, %s",
		 key, size, new_flag, return_ptr,
		 newSegment ? "Created new segment" : "Using existing segment");
    
    return return_ptr;
}				       /* tr_get_shmem_ptr */

