/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: SW_test - routines supporting the software regressions tests.

	Created: Don Organ, January 29, 1990

        History: Modified to build under C++ 09/16/93  -Neela
            Rev   Date     Intls  Comments
            ---   ------   -----  --------------------------------------------
            R5.6  06/25/96 DHJ    LTXtr06412:  Display RevisionData and
                                  remove TARGET_NAME in help revision.
// 06/18/04  JT Add remove of semaphore created by getTcid.
 ***************************************************************************/


#include <tr_sw_test.h>
#include <stdio.h>
#include <signal.h>
//#if !defined(PHASE_TPA)
#include <unistd.h>
//#endif
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <ev_signal.hxx>
#include <errno.h>
#include <tpa_stage3.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <mtplib/tcid.hxx>
#include <mutex>
#include "ShmemMutex.h"

/* ***************************************************************************** */

#if !defined(TPA)
#include <sys/types.h>
#endif

/* MMC 3/3/94 - add include for sysinfo call */
/* MMC */

#define MAX_FAILS 20			/* Stop diagnostics if this many errors have been found. */
#define EV_MAX_ENV_TICKS 30		/* give a max of 30 seconds to fire up */
#define PASS "pass"
#define FAIL "fail"

static int tested = 0;		       /* How many individual regression test steps have been
				          performed. Should be set by the sw test routines. */
static int unexpected_failures = 0;    /* How many of tested that failed. */
static int expected_failures = 0;      /* How many of failed were expected */
static int expected_but_didnt = 0;     /* How many were expected to fail, but passed */
static int total_failures;	       /* Number of failures detected so far in this test (includes
				          those tests that were expected to fail, but didn't) */
static int assert_failures = 0;
static int segfault_failures = 0;	/* segmentation faults */
static int timing_failures = 0;		/* timing test failures */

extern int tr_error_count;	       /* A counter inside the error processor */
extern boolean tr_suppress_errors;     /* If TRUE - then the error processor should not generate an
				          error message. */
// D. Snitily - no longer used.
//extern "C" int malloc_verify();

static int Ghost_PID = 0;		/* Ghost process id */
static int Sim_PID = 0;			/* tpa simulator process id */

static std::mutex countMutex;


/* ********************************************************** */
/* Must include target_name.h to get TARGET_NAME              */
/* ********************************************************** */

#if defined(ENVISION_TC) || defined(PHASE_TPA_SIM)

extern void tr_sw_test_summary();
extern void tr_sw_test_error_exit( bool the_exit );

/* *****************************************************************************
   Routine: evA_spawn_process()
   Purpose: To spawn a background process (needed for testing) off.
   History:
   ***************************************************************************** */

int evA_spawn_process(const char *process_name, int on_line_flag_index, const char *param)
{
    int pid;

						/* check that child process will find file */
    const char *file = tr_find_file(getenv("PATH"), process_name);
    if (file == NULL)
      {
        fprintf(stderr," ERROR! Unable to find process %s in through PATH.\n", EV_NS(process_name));
        fprintf(stderr," Search path = %s\n", EV_NS(getenv("PATH")));
        return(-1);
      }

						/* create child process */
    if ((pid = fork()) == 0)
      {
        const char *filename;
        filename = tr_find_file(getenv("PATH"), process_name);
        if (filename != NULL)
          {
            char path[256];
            tr_strncpy(path,filename,256);
            execl(path, process_name, param, (char *)NULL);
            perror("execl");
            fprintf(stderr,"execl path is %s\n", EV_NS(path));
            exit(1);
          }
        else
          exit(1);
      }
    else if (pid < 0)				/* unsuccessfull fork */
      {
        fprintf(stderr," ERROR! Unable to create child process for %s. errno = %d ", EV_NS(process_name),errno);
        switch(errno) {
          case EAGAIN:
            fprintf(stderr,"(EAGAIN - no more processes available)\n");
            break;
          case ENOMEM:
            fprintf(stderr,"(ENOMEM - not enough swap memory)\n");
            break;
          default:
            fprintf(stderr,"(see /usr/include/sys/errno.h)\n");
            break;
        }
      }
    else
      if (on_line_flag_index)			/* if syncing available */
        {
          int ii;
     

          tr_sp->change_keys[on_line_flag_index] = FALSE;
          for (ii = 0; ii < EV_MAX_ENV_TICKS; ii++)
            if (tr_sp->change_keys[on_line_flag_index])
              break;
            else
              sleep(1);				/* wait another second */
          if (ii >= EV_MAX_ENV_TICKS)		/* never responded */
            {
              fprintf(stderr,"Spawned process not syncing....Killing process %d\n",pid);
              kill(pid, SIGINT);		/* kill the process */
              return(-1);			/* signal failure to start */
            }
        }
  return(pid);
}

/* *****************************************************************************
   Routine: evA_kill_processes()
   Purpose: to remove the processes loaded by the test_program.
   History:
   ***************************************************************************** */

void evA_kill_processes()
{
   fflush( stdout );
  if (Ghost_PID > 0)
    {
      kill(Ghost_PID, SIGINT);
      Ghost_PID = 0;
    }
  if (Sim_PID > 0)
    {
      kill(Sim_PID, SIGINT);
      Sim_PID = 0;
    }
}

/* *****************************************************************************
   Routine: evA_load_processes()
   Purpose: To load the background processes needed for art tests.
   History:
   ***************************************************************************** */

ev_sw_art_mode_t evA_load_processes(ev_sw_art_mode_t expect)
{
#if defined(ENVISION_TC)

  evA_kill_processes();				/* insure processes not running */
  if (expect == EVa_OBJECT_TESTS)
    tr_4gl_init();				/* flush 4gl memory */

#if !defined(PHASE_EV_LIB)
  if (expect > EVa_STAND_ALONE)
    {

      ev_attach_sim_tpa(0, &tr_tpa[0], 0);		/* attach to the shared memory of the TPA */
      tr_tpa[0].tpa_dpr->shmem_struct_area.change_keys[EVg_SIM_ONLINE] = (boolean)0;

      Sim_PID = evA_spawn_process("tpa_server", 0, "0");
      int ii = 0;
      for (ii = 0; ii < EV_MAX_ENV_TICKS; ii++) 
        if (tr_tpa[0].tpa_dpr->shmem_struct_area.change_keys[EVg_SIM_ONLINE]) {
              break;
        } else sleep(1);				/* wait another second */

      if (Sim_PID < 0 || ii == EV_MAX_ENV_TICKS)	/* couldn't fire up simulator */
        return(EVa_STAND_ALONE);
    }
#endif

#if !defined(PHASE_EXEC_LIB)
  char buff[4];
  if (expect > EVa_TC_AS_GHOST)
    {
      if (tr_sw_test_tester)			/* testing on hardware */
        strcpy(buff,"+H");
      else
        strcpy(buff,"+S");
      Ghost_PID = evA_spawn_process("Ghost", EVg_GHOST_ONLINE, buff);
      if (Ghost_PID < 0)			/* couldn't fire up Ghost */
        return(EVa_TC_AS_GHOST);
    }
#endif

#endif					/* ifdef ENVISION_TC */
  return(expect);				/* successful spawning */
}

/* ***************************************************************************** */

void ev_sw_art_cleanup()
{
  if (segfault_failures > 2)
  {
      tr_sw_test_summary();
      exit(1);					/* can't clear my problem so exit */
  }
  if (segfault_failures > 0)
    {
      segfault_failures++;			/* bump it up some more */
      return;
    }

  tr_sw_test_summary(); 
  evA_kill_processes();				/* kill all background processes */
  tr_cleanup();					/* call standard cleanup routine */

  // diana, 5/8/07
  // tr_sw_test_summary removes shared memory and that means that when rtm_exit is
  // called from tr_cleanup it does call exit, so need to do that here
  exit(1);
}

/* ***************************************************************************** */

void ev_sw_art_segfault()
{
  segfault_failures++;
  tr_sw_test_summary();
  evA_kill_processes();				/* kill all background processes */
  tr_cleanup();					/* attempt to clean up */

  // diana, 5/8/07
  // tr_sw_test_summary removes shared memory and that means that when rtm_exit is
  // called from tr_cleanup it does call exit, so need to do that here
  exit(1);
}

/* ***************************************************************************** */

/*-------------------------------------------
	tr_sw_test_init()
  -------------------------------------------*/
void
tr_sw_test_init ()
{
#if defined(ENVISION_TC)
    char hostname[80];
    time_t clock;

    /* Generate a header message, identifying everything that should be logged. */
/* MMC 3/3/94 - replace gethostname with sysinfo */
    gethostname (hostname, sizeof (hostname));
/* MMC */
    if (hostname == NULL)
	strcpy (hostname, "NULL");
    clock = time ((time_t *) 0);
    char tb[32];
    printf ("\nART1: Build: %s, Host: %s\nProgram: %s, Run-time: %s", 
	    EV_NS(ev_GetTargetName()), EV_NS(hostname), EV_NS(tr_program_name), EV_NS(ctime_r (&clock, tb)));
    fflush (stdout);

    tr_error_count = 0;
    tr_suppress_errors = FALSE;
    
    if (tr_sw_test_program >= EVa_STAND_ALONE)
    {
        tr_sw_test_program = boolean (evA_load_processes(ev_sw_art_mode_t(tr_sw_test_program)));

        ev_signal(SIGHUP, (SIG_PF(ev_sw_art_cleanup)));	/* change signal handling to our handler */
        ev_signal(SIGINT, (SIG_PF(ev_sw_art_cleanup)));
        ev_signal(SIGQUIT, (SIG_PF(ev_sw_art_cleanup)));
        ev_signal(SIGILL, (SIG_PF(ev_sw_art_cleanup)));
	ev_signal(SIGABRT, (SIG_PF(ev_sw_art_cleanup)));
        ev_signal(SIGTERM, (SIG_PF(ev_sw_art_cleanup)));
        ev_signal(SIGFPE, (SIG_PF(ev_sw_art_cleanup)));
      }
    ev_signal(SIGBUS, (SIG_PF(ev_sw_art_segfault)));
    ev_signal(SIGSEGV, (SIG_PF(ev_sw_art_segfault)));

#endif
}				       /* tr_sw_test_init() */

#endif

void 
remove_sem()
{
   // removing shared semaphore object    
   SharedMemory::RemoveMutex();
   
   int key   = SHMEM_BASE( tr_sp->tcid );
   int semid = semget( key, 1, 0 );
   if( semid != -1 )
   {
      printf( "Removing semaphore 0x%x (0x%x)\n", key, semid );
      if( semctl( semid, 0, IPC_RMID, NULL ) == -1 )
         perror( "Unable to remove shared semaphore." );
   }

   // Remove tcid-initialized semaphore
   semid = semget( key + TCID_INIT_KEY_OFFSET, 1, 0 );
   if( semid != -1 )
   {
      printf( "Removing tcid-init semaphore 0x%x (0x%x)\n", 
              key + TCID_INIT_KEY_OFFSET, semid );
      if( semctl( semid, 0, IPC_RMID ) == -1 )
         perror( "Unable to remove tcid-init semaphore." );
   }

   // Remove shared semaphore object for tpa
   key = tr_sp->tpa_sim_sem_key;
   semid = semget( key, 1, 0 );
   if( semid != -1 )
   {  // removing shared semaphore object
      printf( "Removing tpa_sim semaphore 0x%x (0x%x)\n", key, semid );
      if( semctl( semid, 0, IPC_RMID ) == -1 )
         perror( "Unable to remove shared tpa_sim semaphore." );
   }
}

void cleanup_pid_file()
{
    //To remove file ev_pid_XXXXXX from /tmp directory which is created at runtime
    char filename[255];
    sprintf (filename, "%s.%d", EV_NS(tr_sp -> PidFileName), tr_sp -> tcid);
    unlink(filename);
} 

/*-------------------------------------------
	tr_sw_test_summary()
  -------------------------------------------*/
void
tr_sw_test_summary ()
{
    const char *result;
    char truncated_name[20];
    int ii;
    boolean malloc_failure = FALSE;

    /*
     * D. Snitily, 6/97 - as part of work to get Expression regression tests
     * working again discovered problems with these malloc functions. Decided
     * they weren't really needed at this point since any memory that these
     * functions can debug purify can debug better.
     *
#if !defined(TPA)
    malloc_failure = boolean (malloc_verify () != 1);
#endif

    if (malloc_failure)
	fprintf (stderr, "Malloc test failed!! [fail#%d](%s,%d) This is a test of malloc()'s heap.\n",
		 expected_failures + unexpected_failures + 1, __FILE__, __LINE__);

    */
    
    /* Determine a failure class (i.e. programs with only expected failures are different then
       those with unexpected failures (this is useful in sort failures from a printout with lots of
       different test programs). */
    if (segfault_failures > 0)
	result = "FAILg";
    else if (unexpected_failures > 0)
	result = "FAILa";
    else if ((assert_failures > 0) || (tr_error_count > 0))
	result = "FAILb";
    else if (malloc_failure)
	result = "FAILc";
    else if (expected_failures > 0)
	result = "FAILd";
    else if (expected_but_didnt > 0)
	result = "FAILe";
    else if (timing_failures > 0)
	result = "FAILf";
    else
	result = "PASS_";

    /* Remove the suffix from the program name (to save space on the output) */

    strncpy (truncated_name, tr_program_name, sizeof (truncated_name) - 1);
    truncated_name[sizeof (truncated_name) - 1] = '\0';
    for (ii = 0; truncated_name[ii]; ii++)
	if (truncated_name[ii] == '.')
	    truncated_name[ii] = '\0';


    /* Be careful - this output is intended to be sorted and awk'ed. The number of columns must be
       consistent! */
          /* 123456789012345678901234567890123456789012345678901234567890123456789012345678901234 */
    printf ("ART2                                [---------------------- Fails ------------------]\n");
    printf ("ART3                           Total not                    err  unexpectd timing seg\n");
    printf ("ART4       Program Name        Tests expectd expectd assert tool passes    fails  flt\n");
    printf ("ART5       ------------------- ----- ------- ------- ------ ---- --------- ------ ---\n");
    printf ("ART_%5s: %-19s %5d %7d %7d %6d %4d %9d %6d %3d\n", 
		EV_NS(result), EV_NS(truncated_name), tested, unexpected_failures,
		expected_failures, assert_failures, tr_error_count,
		expected_but_didnt, timing_failures, segfault_failures);

#if defined(ENVISION_TC) || defined(PHASE_TPA_SIM)
    evA_kill_processes();		/* clean out the processes */
#endif

    //Remove ev_pid_XXXXXX file from /tmp directory which is created at time of ART processes
    cleanup_pid_file();

#if !defined(PHASE_TPA_SIM) && !defined(PHASE_TPA)
    if( tr_sw_test_keep_shmem && !tr_sw_test_vmemory )
      // don't remove shared memory or the semaphores
      ;
    else
#endif
    {
#if !defined(PHASE_TPA_SIM) && !defined(PHASE_TPA) && !defined(PHASE_TPA_COM) 
       //Remove shared memory
       EV_SharedMemory::Destroy( tr_sp->tcid );
#endif
       //Remove semaphore
       remove_sem ();
       tr_sp = NULL;
    }
}				       /* tr_sw_test_summary() */

void tr_sw_test_error_exit( bool the_exit )
{
   if( tr_sw_test_program )
   {
      unexpected_failures++;
      tr_sw_test_summary();
   }
   if( the_exit ) exit( 1 );
}

/*-------------------------------------------
	tr_sw_test_assert()
  -------------------------------------------*/

const char *get_expect_type(int expect_fail)
{
  switch(expect_fail) {
    case 1: return("(expected failure)");
    case 2: return("(timing failure)");
    default: return("(unexpected failure)");
  }
}

/* ***************************************************************************** */

void
tr_sw_test_assert (int expression,
		   int expect_fail,
		   const char *file,
		   int line,
		   const char *str1,
		   const char *str2)
{
	std::lock_guard<std::mutex> lock(countMutex);

    int fail = !expression;

    tested++;

    if (fail) {
	total_failures++;
        switch(expect_fail) {
          case 1: expected_failures++; break;
          case 2: timing_failures++; break;
          default: unexpected_failures++; break;
        }
    }
    else {			       /* pass */
	if (expect_fail == 1) {
	    expected_but_didnt++;
	    total_failures++;
	}			       /* if expect_fail */
    }				       /* if fail else */

    if (fail && (tr_sw_test_trace || (total_failures < MAX_FAILS))) {
	fprintf (stderr, "Test %d failed %-18s [fail#%d](%s,%d) %s %s\n", 
		 tested, EV_NS(get_expect_type(expect_fail) ), expected_failures + unexpected_failures + timing_failures,
		 EV_NS(file), line, EV_NS(str1), EV_NS(str2));
	return;
    }

    if (!fail && (tr_sw_test_trace || ((expect_fail == 1) && (total_failures < MAX_FAILS))))
	fprintf (stderr, "Test %d passed %-18s [fail#%d](%s,%d) %s %s\n", 
	 tested, EV_NS((expect_fail == 1) ? "(expected failure)" : ""), expected_failures + unexpected_failures + timing_failures,
		 EV_NS(file), line, EV_NS(str1), EV_NS(str2));
}				       /* tr_sw_test_assert() */


/*-------------------------------------------
	tr_sw_test_fail_assert()
  -------------------------------------------*/
void
tr_sw_test_fail_assert ()
{
    assert_failures++;
}				       /* tr_sw_test_fail_assert() */


/*-------------------------------------------
	tr_before_expected_error()
  -------------------------------------------*/
static int before_count = -1;
void
tr_before_expected_error ()
{
    before_count = tr_error_count;
    tr_suppress_errors = TRUE;
}				       /* tr_before_expected_error() */


/*-------------------------------------------
	tr_after_expected_error()
  -------------------------------------------*/
void
tr_after_expected_error (int errors_expected, const char* file, int line,
			 const char* str1, const char* str2 )
{
    tr_suppress_errors = FALSE;
    tr_sw_test_assert (tr_error_count == before_count + errors_expected, 0, 
                       file, line, str1, str2);
    if (tr_error_count >= before_count + errors_expected)	/* Same or more errors encountered
								   then expected */
	tr_error_count -= errors_expected;
    else			       /* Less errors encountered then expected */
	tr_error_count = before_count;

}				       /* tr_after_expected_error() */



#if defined(TEST_FLAG)		       /* Set this flag via cc -DTEST_FLAG to verify formatting,
				          etc. */
/*-------------------------------------------
	interactive test stuff
  -------------------------------------------*/

char *tr_program_name;
int tr_sw_test_trace;

main (argc, argv)
    int argc;
    char *argv[];

{
    tr_program_name = argv[0];
    tr_sw_test_trace = argc > 1;

    tr_sw_test_init ();
    tr_sw_test_summary ();

    tr_sw_test_assert (0, 0, __FILE__, __LINE__, "msg1", "msg2");
    tr_sw_test_assert (0, 1, __FILE__, __LINE__, "msg1", "msg2");
    tr_sw_test_assert (1, 0, __FILE__, __LINE__, "msg1", "msg2");
    tr_sw_test_assert (1, 1, __FILE__, __LINE__, "msg1", "msg2");

    tr_sw_test_fail_assert ();

    tr_sw_test_summary ();
}

#endif
