/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tpa_main.c - The server that runs on the TPA.

	Created: Futien Chen (submitted by Don Organ - June 27, 1989)

        Revision History:
        ~~~~~~~~~~~~~~~~~
        00-03-01  jhj     LTXun07690: Changed to derive keys from tcids.

 ***************************************************************************/

#include <c_varieties.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>
#include <fcntl.h>
#include "tpa.h"
#include "fifo.h"
#include "primitives.h"
#include "shmem_struct.h"
#include "simreg.hxx"
#include "simmarker.hxx"
#include "tr_sw_test.h"
#include <sys/types.h>
#include <time.h>
#include <signal.h>
#include <ev_signal.hxx>
#include <mtplib/mtbf_log.hxx>
#include <fifo_server.h>
//#include "cmrpc.hxx"
#include "rtts_stubs.h"

#if !defined(MULTISITE_HXX)
#include <Multisite.hxx>
#endif

#include <sys/stat.h>

#if defined(PHASE_TPA_SIM) 
/* Hacked this stuff from sur_main.cxx - should be brought together somehow - sometime */

extern char *tr_program_name;		       /* Will hold argv[0] in globals.cxx? */
//simreg_class registerbuf;

/* tr_main is a C++ function so must not be prototyped as a C function */
int tr_main (int argc, char *argv[]);


EXTERN_CXX_FUNCTION( void init_tpa_globals , (int physical_tpa_number, int tcid));
EXTERN_CXX_FUNCTION( void delete_tpa_global_objects , (void));
extern void init_verilog(char *);

static void SetupArgs(int argc, char *argv[]);
void evReSpawnTPA();

void tr_cleanup(void);
EXTERN_FUNCTION (void tpa_signal_func, (int sig));

/* ********************************************************** */
/* Must include target_name.h to get TARGET_NAME              */
/* ********************************************************** */
#include "target_name.h"

/*-------------------------------------------
	usage()
  -------------------------------------------*/
static void
usage (char *prog_name)
{
    fprintf (stderr, "Usage: %s tpa# [options]\n", EV_NS(prog_name));
    fprintf (stderr, "\ttpa# is an integer in the range 0 - %d\n", MAX_TPA-1);
    fprintf (stderr, "\tLegal Options:\n");
    fprintf (stderr, "\t\t+BLDT  : Display the Build date\n");
    fprintf (stderr, "\t\t+C #   : Select a test program context\n");
    fprintf (stderr, "\t\t+H name: Select host CPU for Verilog\n");
    fprintf (stderr, "\t\t+I     : No effect (this option is accepted, but does nothing).\n");
    fprintf (stderr, "\t\t+N #   : Simulation Number\n");
    fprintf (stderr, "\t\t+V     : Enable verbose mode (for SW regression tests)\n");
    fprintf (stderr, "\t\t+VL    : Enable verilog\n");
    fprintf (stderr, "\t\t+RI    : Run as an interactive SW regression test.\n");
    fprintf (stderr, "\t\t+RS    : Run as an SW regression test on simulator.\n");
    fprintf (stderr, "\t\t+T #   : Define tester type by number.\n");

    exit (1);
}

#endif /* PHASE_TPA_SIM */

int physical_tpa_number = -1;
char tester[HOSTLEN];
int tester_tcid;
boolean art;     /* to indicate whether tpa_server is called by tr_sw_test_program
                process */


/*-------------------------------------------
	main()
        -------------------------------------------*/

int
ltx_main (int argc, char *argv[] ) // , char **envp)
{
	if( getenv("DEBUG_TPA_SERVER") != NULL )
	{
		fprintf(stderr,"TPA_SERVER sleeping for 20 sec\n");
		sleep(20);
	}
	

    tester_tcid = (int)geteuid();          /* HELP should be allocated by CM */
    memset(tester,0,HOSTLEN);
    art = FALSE;  /* not a sw test process */
    if (tr_sw_test_program) art = TRUE; 

    boolean init_shmem_flag = FALSE;

    boolean verilog_flag = FALSE;
    int ii;
    int sys_type = 0;

    tr_program_name = argv[0];

    SetupArgs(argc, argv);


/*  non posix code
    sigsetmask(0xFFFFFFFF);	// block all signals
    int SigMask = sigmask(SIGHUP);
    SigMask = SigMask | sigmask(SIGALRM);
    SigMask = SigMask | sigmask(SIGSTOP);
    SigMask = SigMask | sigmask(SIGTSTP);
    SigMask = SigMask | sigmask(SIGCONT);
    SigMask = SigMask | sigmask(SIGINT);
    SigMask = SigMask | sigmask(SIGQUIT);
    SigMask = SigMask | sigmask(SIGILL);
    SigMask = SigMask | sigmask(SIGBUS);
    SigMask = SigMask | sigmask(SIGSEGV);
    SigMask = SigMask | sigmask(SIGTERM);
    SigMask = SigMask | sigmask(SIGFPE);
    SigMask = SigMask | sigmask(SIGUSR1);
    SigMask = SigMask | sigmask(SIGUSR2);
    SigMask = ~SigMask;
 */   
/* posix code */
    sigset_t mask;
    sigfillset(&mask);
    //sigdelset(&mask,SIGALRM); //don't block SIGALRM - used for usleep, sleep
    sigdelset(&mask,SIGSTOP);
    sigdelset(&mask,SIGTSTP);
    sigdelset(&mask,SIGCONT);
    sigdelset(&mask,SIGINT);
    sigdelset(&mask,SIGQUIT);
    sigdelset(&mask,SIGBUS);
    sigdelset(&mask,SIGILL);
    sigdelset(&mask,SIGSEGV);
    sigdelset(&mask,SIGTERM);
    sigdelset(&mask,SIGFPE);
    sigdelset(&mask,SIGUSR1);
    sigdelset(&mask,SIGUSR2);
/* end of posix code */

    /* initialize signals */
    ev_signal(SIGALRM,  SIG_IGN); //ignore unwanted SIGALRM
    ev_signal(SIGHUP, 	tpa_signal_func);
    ev_signal(SIGINT, 	tpa_signal_func);
    ev_signal(SIGQUIT,	tpa_signal_func);
    ev_signal(SIGILL,	tpa_signal_func);
    ev_signal(SIGBUS,	tpa_signal_func);
    ev_signal(SIGSEGV,	tpa_signal_func);    
    ev_signal(SIGTERM,	tpa_signal_func);
    ev_signal(SIGFPE,	tpa_signal_func);
    ev_signal(SIGUSR1,  SIG_IGN);
    ev_signal(SIGUSR2,  SIG_IGN);
    tr_init_signal ();

/* non posix code
    sigsetmask(SigMask);
*/

/* posix code */
    sigprocmask(SIG_SETMASK,&mask,NULL);
    sigprocmask(SIG_BLOCK,NULL,NULL);
/* end of posix code */

    /* Decode command line arguments */
    if ((argc < 2) && (tr_sw_test_program == FALSE))
	usage (argv[0]);
    for (ii = 1; ii < argc; ii++) {
	if (argv[ii][0] == '?')
	    usage (argv[0]);
	if (argv[ii][0] == '+')
	    switch (argv[ii][1]) {
        case 'a':
        case 'A':
            ii++;
            if (ii >= argc) {
	       int fd = open("/dev/console", mode_t(O_RDWR | O_NOCTTY));
               if (fd >= 0)  {
                  char buf[64];
                  sprintf(buf,"%s received null tester name! exiting...\n", EV_NS(tr_program_name));
                  write(fd,buf,strlen(buf));
                  exit(1);
               }
               else exit(1);
            }    
            memset(tester,0,HOSTLEN);
            if (strlen(argv[ii]) < HOSTLEN)
            strncpy(tester,argv[ii],strlen(argv[ii]));
            else {
               int fd = open("/dev/console", mode_t(O_RDWR | O_NOCTTY));
               if (fd >= 0)  {
                  char buf[64];
                  sprintf(buf,"%s received tester name too long!\nName is %s, length is %d, HOSTLEN=%d\nexiting...\n", 
			EV_NS(tr_program_name), EV_NS(argv[ii]),strlen(argv[ii]), HOSTLEN);
                  write(fd,buf,strlen(buf));
                  exit(1);
               }
               else exit(1);
            }
        break;
	    case 'b':
	    case 'B':
                if ( (strcmp ( argv[ii], "+BLDT" ) == 0) || (strcmp ( argv[ii], "+bldt" ) == 0) ) {
                    fprintf(stderr,"Build date (TARGET_NAME): %s\n", EV_NS(TARGET_NAME ));
                    exit(0);
		}
		break;
	    case 'c':
	    case 'C':
                {
                    char *num;

                    if (argv[ii][2] != '\0')
                        num = &argv[ii][2];
                    else
                        num = argv[++ii];
                    tester_tcid = atoi (num);
                    if (tester_tcid == 0) {
                        fprintf (stderr, "Usage error on +C option: Expected Context number, got ->%s<-\n", EV_NS(num));
                        exit (1);
                    }
                }
		break;
	    case 'v':
	    case 'V':
		switch (argv[ii][2]) {
		case 'L':
		case 'l':
		    verilog_flag = TRUE;
		    break;
		default:
		    tr_sw_test_trace = TRUE;
		}
		break;
	    case 'n':
	    case 'N':
		if (argv[ii][2])
		    sim_id = atoi (&argv[ii][2]);
		else
		    sim_id = atoi (argv[++ii]);
		printf ("Sim_id=%d\n", sim_id);
		break;
	    case 'r':
	    case 'R':
		switch (argv[ii][2]) {
		case 'i':
		case 'I':
		    tr_sw_test_interactive = TRUE;
		    break;
		case 's':
		case 'S':
		    tr_sw_test_simulator = TRUE;
		    break;
		default:
		    fprintf (stderr, "Unknown regression test flag: %s\n", EV_NS(argv[ii]));
		    break;
		}		       /* switch ( argv[ii][2] ) */
		break;

	    case 'h':
	    case 'H':
		if (argv[ii][2])
		    verilog_host = &argv[ii][2];
		else
		    verilog_host = argv[++ii];
		printf ("Verilog host = %s\n", EV_NS(verilog_host));
		break;
	    case 'i':
            case 'I':
		init_shmem_flag = TRUE;
                break;
	    case 't':
	    case 'T':
		if (argv[ii][2])
		    sys_type = atoi (&argv[ii][2]);
		else
		    sys_type = atoi (argv[++ii]);
		printf ("sys_type=%d\n", sys_type);
		break;
	    default:
		fprintf (stderr, "Unknown flag: %s\n", EV_NS(argv[ii]));
		usage (argv[0]);
		break;
	    }			       /* switch */
        else if (strncmp(argv[ii], "-t", 2) == 0) //accept -t <tester_name>
        {
            ii++;
            if (ii >= argc)
                usage(argv[0]);
            //char tester_name[40];
            //strcpy(tester_name, argv[ii]); //get tester name
        }
	else if (argv[ii][0] != '-') {			       /* not a flag - must be the tpa number */
	    if (!isdigit (argv[ii][0]))
		usage (argv[0]);
	    if (strlen (argv[ii]) != 1)
		usage (argv[0]);
	    if (physical_tpa_number != -1) {
		fprintf (stderr, "%s error: Multiple tpa numbers specified (%d and %s)\n", EV_NS(tr_program_name), physical_tpa_number, EV_NS(argv[ii]));
		usage (argv[0]);
	    }
	    physical_tpa_number = argv[ii][0] - '0';	/* Convert from ASCII to integer */
	    if (physical_tpa_number >= MAX_TPA)
		usage (argv[0]);
	}			       /* if argv[0] else */
    }				       /* for */

    if (physical_tpa_number == -1) {
	if (tr_sw_test_program)
	    physical_tpa_number = 0;
	else {
	    fprintf (stderr, "%s error: TPA number not specified on command line!\n", EV_NS(tr_program_name));
	    usage (argv[0]);
	}
    }

    if (tester[0] == '\0') {
       if (tester_tcid != (int)geteuid()) {
           int fd = open("/dev/console", mode_t(O_RDWR | O_NOCTTY));
           if (fd >= 0)  {
              char buf[64];
              sprintf(buf,"%s received null tester name! exiting...\n", EV_NS(tr_program_name));
              write(fd,buf,sizeof(buf));
              exit(1);
           }
           else exit(1);
       }
       else art = TRUE;    // called by art program
    }
    init_tpa_globals (physical_tpa_number, tester_tcid);  /* initializes the context_list structure. */

    if (sys_type > 0)
      tr_load_sys_type(sys_type);



    /* Initialize the register simulator */
    TR_DEBUG0 (TPA_MAIN, BIT_0, 0, "TPA_main: Calling the register simulator's siminit() routine");
    //registerbuf.register_tpa(physical_tpa_number);


    if (tr_sw_test_program) {
	tr_sw_test_init();
    }


    if (tr_sw_test_program) {
	ev_PackedSiteInfo site;
	site.AddSite (1);
	tpa_cxt_init(physical_tpa_number,physical_tpa_number,tester_tcid,0,1,site);	/* use head 1 for tests */
        fprintf(stderr, "In tpasim tpa tcid=%d\n", tester_tcid);  // jp
	tpa_cxt_set(tester_tcid);		/* use our context */
	tr_main(argc, argv);
	tr_sw_test_summary();
    } else {
	tr_main(argc, argv);	/* go do tr_main stuff. */
        tr_sp->change_keys[EVg_SIM_ONLINE] = FALSE ;	/* Note that this thing is off */
    }
    tr_cleanup();
    return 0;
}


/*********************************************************************/
/*  TPA cleanup routine                                              */
/*********************************************************************/

#if defined(PHASE_TPA_SIM) 

extern int tpa_shm_key_array[]; /* keep the array of keys that need to be deleted */
extern int tpa_shm_key_cnt;             /* keep the count of number of keys to delete */

static const char *sig_messages[] = {
	  "TPA server signal :NONE      0    filler only, should not see\n",
          "TPA server signal :SIGHUP    1    hangup\n",
          "TPA server signal :SIGINT    2    interrupt\n",
          "TPA server signal :SIGQUIT   3*   quit\n",
          "TPA server signal :SIGILL    4*   illegal instruction\n",
          "TPA server signal :SIGTRAP   5*   trace trap\n",
          "TPA server signal :SIGABRT   6*   abort (generated by abort(3) routine)\n",
          "TPA server signal :SIGEMT    7*   emulator trap\n",
          "TPA server signal :SIGFPE    8*   arithmetic exception\n",
          "TPA server signal :SIGKILL   9    kill (cannot be caught, blocked, or ignored)\n",
          "TPA server signal :SIGBUS    10*  bus error\n",
          "TPA server signal :SIGSEGV   11*  segmentation violation\n",
          "TPA server signal :SIGSYS    12*  bad argument to system call\n",
          "TPA server signal :SIGPIPE   13   write on a pipe or other socket with no one to read it\n",
          "TPA server signal :SIGALRM   14   alarm clock\n",
          "TPA server signal :SIGTERM   15   software termination signal\n",
          "TPA server signal :SIGURG    16@  urgent condition present on socket\n",
          "TPA server signal :SIGSTOP   17+  stop (cannot be caught, blocked, or ignored)\n",
          "TPA server signal :SIGTSTP   18+  stop signal generated from keyboard\n",
          "TPA server signal :SIGCONT   19@  continue after stop\n",
          "TPA server signal :SIGCHLD   20@  child status has changed\n",
          "TPA server signal :SIGTTIN   21+  background read attempted from control terminal\n",
          "TPA server signal :SIGTTOU   22+  background write attempted to control terminal\n",
          "TPA server signal :SIGIO     23@  I/O is possible on a descriptor (see fcntl(2V))\n",
          "TPA server signal :SIGXCPU   24   cpu time limit exceeded (see getrlimit(2))\n",
          "TPA server signal :SIGXFSZ   25   file size limit exceeded (see getrlimit(2))\n",
          "TPA server signal :SIGVTALRM 26   virtual time alarm (see getitimer(2))\n",
          "TPA server signal :SIGPROF   27   profiling timer alarm (see getitimer(2))\n",
          "TPA server signal :SIGWINCH  28@  window changed (see termio(4) and win(4S))\n",
          "TPA server signal :SIGLOST   29*  resource lost (see lockd(8C))\n",
          "TPA server signal :SIGUSR1   30   user-defined signal 1\n",
          "TPA server signal :SIGUSR2   31   user-defined signal 2\n",
};

void
tr_cleanup(void)
{
    int cnt;
    tr_sp->change_keys[EVg_SIM_ONLINE] = FALSE ;	/* Note that this thing is off */
    registerbuf.proper_cleanup();
    for (cnt = 0; cnt < tpa_shm_key_cnt; cnt++) {
	remove_shmem_id(tpa_shm_key_array[cnt]);
    }

    delete_tpa_global_objects ();	/* before calling exit (), delete the global objects */
    exit (1);
}


void 
tpa_signal_func(int sig)
{
    /*
     * TIP:  Turn on `Log to File' (<Control><left-mouse-button>) in the
     *       tpa server's xterm to log stderr error messages to disk.
     */

    tr_sp->change_keys[EVg_SIM_ONLINE] = FALSE ;	/* Note that this thing is off */
    fputs(sig_messages[sig], stderr);

    /*
     * This error logging code mimics routine ev_mtbfErrorLog() in
     * /vobs/dtv/rtm/evx_commands.cxx.  Not using that routine due to link problems.
     */
    if ((sig != 0)       &&  // LTXun05067 tools reported as crashing with signal 0
	(sig != SIGHUP)  &&  // ignore hangups
	(sig != SIGINT)  &&  // ignore processing these signals too, they  
	(sig != SIGTERM) &&  // indicate normal tool exits.
	(sig != SIGCONT)) {  // LTXun06163 tools reporting crashing with SIGCONT
	
	char tester_name[PATH_MAX] = "";
	const char *object_name = "tpa_server (simulator)";
	const char *event_name = "crash";
   const char *sig_buf = evx_signal_name(sig);
	char target_name[PATH_MAX] = "";
	char ltx_path[PATH_MAX] = "";
	char comment[100];
	STS sts;

	char *tname = getenv("LTX_TESTER");
	if (tname != NULL)
	    strcat(tester_name, tname);

	char *tarname = getenv("TARGET_NAME");
	if (tarname != NULL)
	    strcpy(target_name, tarname);

	char *troot = getenv("TESTER_ROOT");
	if (troot != NULL) 
	    sprintf(ltx_path, "%s/", troot);
	char *_tester = getenv("TESTER");
	if (_tester != NULL)
	    strcat(ltx_path, _tester);
  
	sprintf(comment, "%s Abnormal Exit %s (%d)", object_name, sig_buf, sig);

	log_event(tester_name, event_name, sig_buf, object_name, ltx_path, &sts);
	if (!sts.ok())
	    fprintf(stderr, "ERROR tpa_signal_func: log_event %s %s: %s\n",
		    object_name, sig_buf, sts.msg());

	log_event_detail(tester_name, object_name, target_name, NULL, comment, &sts);
	if (!sts.ok())
	    fprintf(stderr, "ERROR tpa_signal_func: log_event_detail %s %s: %s\n",
		    object_name, sig_buf, sts.msg());

    } /* error logging */

    // for ART programs on any UNIX signal print the test summary
    if (tr_sw_test_program) {
        if (sig == SIGSEGV) ev_sw_art_segfault();  // this eventually calls tr_cleanup()
        tr_sw_test_summary();
    }
    tr_cleanup();
}


char __ReSpawnTpaServerName[1024];
char __ReSpawnArgsData[20][1024];
char *__ReSpawnArgs[20];
int __ReSpawnNum = 0;

static void 
SetupArgs(int argc, char *argv[])
{
	strncpy(__ReSpawnTpaServerName, argv[0], 1024);
	TR_DEBUG1(TPA_MAIN, BIT_0, 0,"TpaServerName is %s", __ReSpawnTpaServerName);
	int cnt = 0;
	for(cnt = 0; cnt < argc && cnt < 20; cnt++) {
		TR_DEBUG2(TPA_MAIN, BIT_0, 0 , "Argv[%d] is %s", cnt, argv[cnt]);
		if (argv[cnt][0] == '-' && argv[cnt][1] == '-' &&
			argv[cnt][2] == 'S' && argv[cnt][3] == 'P') { /* ReSpawn number */
			__ReSpawnNum = atoi(&(argv[cnt][4])) + 1;
			sprintf(__ReSpawnArgsData[cnt], "--SP%d\0", __ReSpawnNum);
			__ReSpawnArgs[cnt] = &(__ReSpawnArgsData[cnt][0]);
		} else {
			strncpy(__ReSpawnArgsData[cnt], argv[cnt], 1024);
			__ReSpawnArgs[cnt] = &(__ReSpawnArgsData[cnt][0]);
		}
	}
	if (__ReSpawnNum == 0) {
		__ReSpawnNum++;
		sprintf(__ReSpawnArgsData[cnt], "--SP%d\0", __ReSpawnNum);
		__ReSpawnArgs[cnt] = &(__ReSpawnArgsData[cnt][0]);
		cnt++;
	}
	__ReSpawnArgs[cnt] = (char *) 0;
	TR_DEBUG1(TPA_MAIN, BIT_0, 0,"__ReSpawnNum == %d", __ReSpawnNum);
}

#define MaxSpawnNum	50	/* Something is wrong if done 50 time */
void evReSpawnTPA()
{
	tr_sp->change_keys[EVg_SIM_ONLINE] = FALSE ;	/* Note that this thing is off */

	delete_tpa_global_objects ();	/* before calling exit () or execvp (), delete the global objects */
	if (__ReSpawnNum < MaxSpawnNum) {
		fprintf(stderr,"Restarting TPA server... %d Tpa = %s \n",  __ReSpawnNum, EV_NS(__ReSpawnTpaServerName));
		if (execvp(__ReSpawnTpaServerName, __ReSpawnArgs) == -1)  {
			perror("execvp");
			exit(-1);
		}
	} else {
		fprintf(stderr,"TPA server restarted %d times already...",
			MaxSpawnNum);
		fprintf(stderr,"Enough is Enough. Bye!\n");
		exit(-1);
	}
}
		
#endif /* PHASE_TPA_SIM */
//
// Local Variables:
// c-file-style: "envision"
// End:
//
