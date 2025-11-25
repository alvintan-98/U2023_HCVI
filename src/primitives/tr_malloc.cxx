/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Primitive: tr_malloc (Trillium's wrappers for the ANSI malloc() and
			free()).

	Created: Don Organ, June 1, 1989

	Purpose: Use these routines instead of the ANSI malloc() and
		free(). These routines allow some cursor checking to
		make sure that everything that is malloc()ed which
		should be free()ed is. A routine is provided,
		tr_num_mallocs(), which returns the net number of
		tr_malloc, ie the number of tr_malloc() calls minus
		the number of tr_free() calls. Most routines that use
		tr_malloc() should verify that the change in tr_num_malloc()
		upon entering and upon leaving is 0 (i.e. all allocated
		memory has been freed).

		Also, since malloc() and free() are relatively slow, this
		interface provides the future opportunity to replace them
		with faster versions without affecting existing code.

       History: Modified to build under C++ 09/16/93  -Neela
        
		

 ***************************************************************************/


#include <stdio.h>

static int malloc_cnt = 0; /* Number of tr_malloc()s - number of tr_free()s */


/*-------------------------------------------
	tr_cnt_malloc()
  -------------------------------------------*/
int tr_cnt_malloc( )
{
	return malloc_cnt;
};	/* tr_cnt_malloc */



