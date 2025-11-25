#ifndef TR_SW_TEST_H
#define TR_SW_TEST_H
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: tr_sw_test.h	include file for SW regression tests.

	Created: Don Organ, January 23, 1990

	History:
	  8-30-90 .MED.	Added simulator and ghost auto spawning.
          9-16-93 .Neela Modified to build under C++        

 ***************************************************************************/

#include "primitives.h"

extern int tr_sw_test_program;
extern int tr_sw_test_trace;
extern int tr_sw_test_interactive;
extern int tr_sw_test_simulator;
extern int tr_sw_test_tester;
extern int tr_sw_test_vmemory;
extern int tr_sw_test_keep_shmem;
extern char *tr_program_name;

enum  ev_sw_art_mode_t {
  EVa_NO_ART_ACTIVE,			/* normal non ART mode */
  EVa_STAND_ALONE,			/* running ART on TC or SIM without any support processes */
  EVa_TC_AS_GHOST,			/* running ART as Ghost to test Ghost internals */
  EVa_AS_TOOLS,				/* running ART with Ghost and simulator backgrounds */
  EVa_OBJECT_TESTS			/* ART testing objects that require shmem cleaning */
};

void tr_sw_test_assert ( int expression, int expect_fail, const char *file, int line, const char *string, const char *string2);

void tr_before_expected_error ();
void tr_after_expected_error ( int errors_expected, const char *file, int line,
			       const char* str1 = "", const char* str2 = "" );
void ev_sw_art_cleanup ();	/* ART cleanup routine */
void ev_sw_art_segfault ();	/* ART segmentation fault cleanup routine */
void evA_kill_processes ();	/* kill ART background processes */
ev_sw_art_mode_t evA_load_processes ( ev_sw_art_mode_t expect);					/* ART processes startup */

//void remove_shmem();            /* remove shared-memory keys for ART and trans_tbl_gen process */ 
void remove_sem();              /* remove shared semaphore objects for ART and trans_tbl_gen process */
void cleanup_pid_file();        /* remove ev_pid_XXXXXX file for ART and trans_tbl_gen process */

extern void tr_sw_test_fail_assert();

#define ASSERT(a) { tr_sw_test_assert( a, 0, __FILE__, __LINE__, "", "" ); }
#define ASSERT_VER(flag, thing)  \
	if (!(flag)) { \
		tr_sw_test_assert( flag, 0, __FILE__, __LINE__, "", "" ); \
		thing; \
	}
#define ASSERT_X(a) { tr_sw_test_assert( a, 1, __FILE__, __LINE__, "", "" ); }
#define ASSERT_T(a) { tr_sw_test_assert( a, 2, __FILE__, __LINE__, "", "" ); }
#define ASSERT_FL(a,file,line) { tr_sw_test_assert( a, 0, file, line, "", "" ); }
#define ASSERT_2MSG(a,file,line,msg1,msg2) {tr_sw_test_assert(a,0,file,line,msg1,msg2);}
#define ASSERT_2MSG_X(a,file,line,msg1,msg2) {tr_sw_test_assert(a,1,file,line,msg1,msg2);}
#define ASSERT_2MSG_T(a,file,line,msg1,msg2) {tr_sw_test_assert(a,2,file,line,msg1,msg2);}

#define BEFORE_ERROR() { tr_before_expected_error(); }	/* Use before code that is expected to generate an */
							/* error via the error processor. */
#define AFTER_ERROR(cnt)	{ tr_after_expected_error(cnt,__FILE__,__LINE__); } /* Use to ensure that */
							/* the error processor detected cnt number of errors. */

#define AFTER_ERROR_2MSG(cnt,msg1,msg2)	{ tr_after_expected_error(cnt,__FILE__,__LINE__,msg1,msg2); } /* Use to ensure that */
#endif
