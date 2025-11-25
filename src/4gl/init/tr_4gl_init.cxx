/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tr_4gl_init.cxx

	Created: Don Organ - May 30, 1989

	Purpose: The tr_4gl_init() routine is called by RTM (sur_main())
	when the shared memory is first initialized. Put any appropriate
	initializations here.

 ***************************************************************************/

#include <stdio.h>
#include <rtm.hxx>
#include <expr.hxx>

/*-------------------------------------------
	tr_4gl_init()
  -------------------------------------------*/

 /* This routine should be called when the main shared memory segment is first created. This will
    destroy and re-initialize all contents of the 4gl data structures. Note: this routine is not
    necessarily called for each test process, only the first one per test program context. */

void
tr_4gl_init ()
{
    SharedMemory::lock shmLock;

    tr_sp -> Gghost_pid_index = 1;
    //Initialize global ghost process id index to 1.

    /* Miscellaneous 4GL initializations. */
    tr_sp -> FourGL = shmptr (*new(BASE_SHMINFO) ShmptrArray (BASE_SHMINFO));

    tr_sp -> ExprTransactionCount.Reset();
    tr_sp -> MclTransactionCount = 0;

    tr_sp -> wnid_array = shmptr (*new(BASE_SHMINFO) ShmptrArray (BASE_SHMINFO));
    tr_sp -> maxid = 2;
    ExprType dummy_expr_type;	       /* Not used - but causes contructor to be called at the
				          beginning of this process, which ensures initialization. */

    tr_sp -> InitializeUserMode ();


};				       /* tr_4gl_init */
