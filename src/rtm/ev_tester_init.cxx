/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	tester_init - Routine called by sur_main() before tr_main().
		This contains all the common initializes (across all
		enVision processes) of tester specific information.

	Created: Don Organ, Jul 26, 1993 (broke out from sur_main).

        History:
           12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
           07-17-97  vas  Revised for Delta NT (SPR LTXtr12059).
            8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                          Remove unneeded S_TPA #defines.
	08/10/98  jmd  Remove epif::initialize( )
	09-08-99  vas  Update TSW For Two Test Heads (SPR LTXun05291)
        03-01-00  jhj  LTXun07690: Changed to pass tester_tcid to tr_init_tpa()
                       for hardware initialization.

 ***************************************************************************/
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/times.h>
#include <errno.h>
#include <ctype.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <tpa.h>
#include <tr_sw_test.h>
#include <rtls_id.hxx>
#if !defined(PHASE_EV_LIB)
#include "UTL_ModelInterface.h"
#endif
//#include <rtus_stubs.h>
#include <signal.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <tester_struct.h>
#include <mtplib/tcid.hxx>
#include "target_name.h"
#include <mtplib/mtp_client.hxx>


void tr_shmem_tpa_init (int32, int, fifo_ptr *, fifo_ptr *, tpa_struct *);
int tr_init_tpa (int32, int, fifo_ptr *, fifo_ptr *, tpa_struct *, int);


#define TPA_TIME_OUT 120	       /* Number of seconds for the TC to wait for a TPA interrupt */

/*-------------------------------------------
	extern flags
  -------------------------------------------*/
 /* See comments in sur_main.cxx */
extern int OcenterDebug;
extern int tr_sw_test_program;
extern int ev_i_am_operator_tool;
extern int ev_i_am_ghost;
extern int ev_i_am_resource_keeper;
extern int ev_i_am_object_mgr;
extern int object_mgr_kludge;
extern int no_testprog;

extern boolean foreman_restart_flag;

extern EVX_DIGITAL_CRATE_TYPE digitalCrateType;
//#endif


/*-------------------------------------------
	ev_tester_init_help()
  -------------------------------------------*/
static void
ev_tester_init_help ()
{
    printf ("Tester Specific Options:\n");
    printf ("\t+B   : Display the Build date\n");
    printf ("\t+RI  : Run as an interactive SW regression test.\n");
    printf ("\t+RS  : Run as an SW regression test on simulator.\n");
    printf ("\t+RT  : Run as an SW regression test on tester.\n");

    printf ("\t+E # : Test Head number\n");
    printf ("\t+H   : Enable tester Hardware\n");
    printf ("\t+S # : Initialize for the TPA simulators: tester type #\n");

}				       /* ev_tester_init_help() */


/*-------------------------------------------
	ev_tester_init()
  -------------------------------------------*/
void
ev_tester_init (int argc, char **argv, int TestHead, boolean init_mem) // /*, EV_CM_RESPONSE * cm_ptr */)
{				       /* should be passed in "left over" arguments for sur_main
                                       (those that began with a "+" but that sur_main didn't
                                       recognize. */
#ifdef UNUSED_CADENCE
    boolean hw_flag       = FALSE; //true if we are running on hardware (real tester)
    boolean tpa_simulator = FALSE; //true if we are using simulator

    //note: we won't pass +H or +S to Ev_exec anymore, this information comes from
    //the tester name
#if defined(PHASE_EXEC_LIB)
    if (strstr(tr_sp->tester_name, "_sim")) //simulator
        tpa_simulator = TRUE;
    else if( !tr_sw_test_program ) //real tester
        hw_flag = TRUE;
#endif
#endif // UNUSED_CADENCE
    
    //int sim_tester_type   = EVs_FHF; //default HF
   int ii = 0;
   
   for (ii = 1; ii < argc; ii++)
   {
      if (argv[ii][0] == '?')
      {
         ev_tester_init_help ();
         return;
      }
      if (argv[ii][0] == '+')
      {
         switch (argv[ii][1])
         {
	    case 'b':
	    case 'B':
            fprintf (stderr, "Build date (TARGET_NAME): %s\n", EV_NS(TARGET_NAME));
            break;
            
	    case 'h':
	    case 'H':		       /* a flag for ghost to enable hardware primitives writes to
                                       and from the tester hardware */
              //note: we don't pass this to ghost anymore - yux 11/11/2002 - new process model
            //hw_flag = TRUE;
            break;
            
	    case '?':
            ev_tester_init_help ();
            exit (0);
            
	    case 'r':
	    case 'R':
            switch (argv[ii][2])
            {
               case 'i':
               case 'I':
               tr_sw_test_interactive = TRUE;
               break;
               
               case 's':
               case 'S':
               tr_sw_test_simulator = TRUE;
               //tpa_simulator        = TRUE; //we don't pass this to ghost anymore
               break;
               
               case 't':
               case 'T':
               tr_sw_test_tester = TRUE;
               //hw_flag           = TRUE;
               break;
               
               default:
               fprintf (stderr, "Unknown regression test flag: %s\n", EV_NS(argv[ii]));
               break;
            }		       /* switch ( argv[ii][2] ) */
            break;

	    case 's':
	    case 'S':		       /* a must for ghost when simulate */
              /* we don't pass +S to ghost anymore - there's other way of figuring this out */
            {
	       if (ii+1 < argc)  // another argument follows?
               {
                  if ((argv[ii+1][0] != '+') && (argv[ii+1][0] != '\0'))  // has a tester code been input?
                  {
		     char *num = argv[++ii];
                     //sim_tester_type = (int) strtol (num, (char **) NULL, 0);
                  }
                  /*else
                     sim_tester_type = 0;*/
               }  // no tester type specified
               /*else
                  sim_tester_type = 0;*/

               //tpa_simulator = TRUE;
            }
            break;
            
            case 'n':
            case 'N':
                foreman_restart_flag = TRUE;  // Foreman process is to being restarted
                break;
	    default:
            fprintf (stderr, "Unknown flag: %s\n", EV_NS(argv[ii]));
            break;
         }			       /* switch */
      }
   }				       /* for */

   /* Initialize the ev_ts structure */
   if (ev_ts == NULL)
   {
      boolean new_ev_ts_segment;
      ev_ts = (tester_struct *) tr_get_shmem_ptr (SHMEM_BASE (tr_sp -> tcid) + CONFIG_KEY_OFFSET, sizeof (tester_struct), &new_ev_ts_segment);
      if (ev_ts == NULL) {
         fprintf (stderr, "%s: ERROR - could not attach to or create shared memory! [%s,%d]\n", EV_NS(tr_program_name), EV_NS(__FILE__), __LINE__);
         fprintf (stderr, "\tWrong sized shared memory may exist from a previous build.\n");
         exit (1);
      }

      if (init_mem || new_ev_ts_segment) {
         ev_ts -> Init ();
         //if (cm_ptr)
         //   ev_ts -> InitCMFields (cm_ptr);
      }
    }  

   if (ev_i_am_ghost == 1)
      ev_ts -> UserConfig.test_head = TestHead;

   if (tr_sw_test_program)
      ev_ts -> UserConfig.test_head = 0;

   //note: I think it's a programming error to put sur_main_rtm.rtm_init () here
   //inside ev_tester_init, it belongs to ltx_main() so it's moved there
   //sur_main_rtm.rtm_init ();	       /* initialize signals and semaphores */

#if defined(PHASE_EXEC_LIB)
   if(digitalCrateType == EVX_CX)
       tr_sp->cx_tester = TRUE;
   
#ifdef UNUSED_CADENCE
   if (ev_i_am_ghost && hw_flag)
   eV_glbif::initialize ();
#endif //  UNUSED_CADENCE
#endif  // PHASE_EXEC_LIB
   eV_timer::initialize ();

   if (tr_sp -> s_tpa == 0) {
      fprintf (stderr, "Don't have tpa map, program %s exits!\n", 
               EV_NS(tr_program_name));
      exit (1);
   }


#if defined(PHASE_EXEC_LIB)
   if (ev_i_am_ghost) {
      if (MTP_Client::GetSessionType() == EVX_UNISON_SESSION_TYPE) {
         SharedMemory::lock shmLock;

         extern void InitializeUTLDrivers (void);
         InitializeUTLDrivers ();

         extern void UTLCreateHWConstraintsExpr ();
         UTLCreateHWConstraintsExpr ();
      } // if (MTP_Client::GetSessionType() == EVX_UNISON_SESSION_TYPE)
   } // if (ev_i_am_ghost)
#endif

}				       /* ev_tester_init() */

/*-------------------------------------------
	ev_tester_fini
  -------------------------------------------*/
void
ev_tester_fini ()
{
    if ((ev_i_am_ghost) && (tr_sw_test_tester || tr_sw_test_simulator)) {	/* only for ART tests */

#if defined(PHASE_EXEC_LIB)
	UTL_ProcessEvent(UTL_END_TEST_EVENT);
#endif
    }
}			       /* ev_tester_fini() */
//
// Local Variables:
// c-file-style: "envision"
// End:
//
