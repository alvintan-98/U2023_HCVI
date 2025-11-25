

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tr_fail_assert() - called from within the tr_assert macro.

	Created: Ivy Chow - July 19, 1989

	Purpose: Cleaning terminates a test program, after giving an assertion
		failed message. Communicates with RTM. Should only be used
		by programs that are controlled by sur_main (those with
		tr_main).

	Example: Called from within tr_assert().
		tr_assert is documented in the primitives.h file.

	Bugs:

	Coding and Maintenance Information:

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <tpa.h>

typedef struct {
	int32 CheckSum;
	int32 TotalSize;
	int32 line;
	int32 fatal;
	int32 FileNameLength;
	int32 BufferLength;
	char  Data[1024];
} evTpaErrorStruct; 

static evTpaErrorStruct Error;

//#if !defined(PHASE_TPA_COM)
//	volatile int ev_tpa_pause_flag = 0;
//#endif

		
