#ifndef FIFO_H
#define FIFO_H

/***********************************************************

	File: fifo.h
	Created: Don Organ, November 22, 1988
	Purpose: Defines the C structs in the FIFO data
		structure (that used in between the TC and
		TPA) that are necessary to the higher level
		protocols.

 *************************************************************/
#include "tr_typedefs.h"

void 
tr_dump_fifo_status (		       /* This is a development and debugging tool that writes a
				        * lot of information about a FIFO onto stderr. */
		     void *fifo,
		     const char *filename,   /* Identifies the caller */
		     int lineno	       /* ditto */
);

/**********************************************************************************************/
/*  The following routines should only be accessed by the writer (not the reader)             */
/**********************************************************************************************/


int32 
ev_fifo_alloc (	       			/* Set aside enough space on the FIFO to fit "size" and
					 * return the total size available */
		void *fifo,
		int32 timeout,		/* a set timeout value in seconds, -1 means wait forever */
		int32 size,		/* requested size */
		void **ptr		/* point to the block allocated. */
);

int32
ev_fifo_put (		       		/* send "size" byte away to the other process after 
					 * done filling it with data. must have called 
					 * ev_fifo_alloc before with at lease "size" byte */
		   void *fifo,
		   int32 size
);


/**********************************************************************************************/
/*  The following routines should only be accessed by the reader (not the writer)             */
/**********************************************************************************************/

int32 
ev_fifo_free (		       		/* Free a previous read block that was pointed to 
					 * by a pointer set by a call to ev_fifo_get, and with
					 * a size of no greater than the size returned by the
					 * call to ev_fifo_get. */
	   	void *fifo,
	   	int32 size
);

const char * GetTpaServerNode ();  /* returns path to pipe named TPA_SERVER_NODE */


typedef void *fifo_ptr;	/* make fifo pointer a (void *) because its structure is hidden */


#ifdef __cplusplus

#ifdef cc_3
#define rtts_handler(name)  int name ( void *, fifo_ptr)
#define c_rtts_handler(name) extern "C"  int name ( void *, fifo_ptr) /* Added to make rtts_handler C++ functions.  Neela 3/10/94 */
#else  /* not cc_3 */
#define rtts_handler(name) extern int name ( void *, fifo_ptr) 
#endif /* cc_3 */

#else 	/*  __cplusplus */

#ifdef __STDC__
#define rtts_handler(name) int name ( void *, fifo_ptr)
#else	/* __STDC__ */
#define rtts_handler(name) int name ( )
#endif	/* __STDC__ */

#endif 	/*  __cplusplus */

#endif				       /* FIFO_H */

