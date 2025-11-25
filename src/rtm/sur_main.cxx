/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	sur_main - Surrogate main program to allocate shared memory and
               semaphore keys for enVision tools and Ghost process.

	Created: Don Organ, November 30, 1988
             Ivy Chow, Jan.29, 1992

	Purpose: 1. Parse command line.
             2. Operator Tool will setup stdio to console and create
                shared memory, initialize semaphore.
             3. Ghost process initialize tpa fifo area and setup
                RTLS flags.
             4. All processes except ot saves its pid into a file.
             5. All processes except ot can be running as stane alone.
                It is developer's responsibility to make sure don't
                run any stand alone tool on a ev_cm resided tester CPU.
             6. Operator Tool is spawned by ev_access_com. It cannot be
                running stand alone.
             7. Command line flags only are useful when it is stand alone.
                Operator Tool gets all parameters except tsname and tcid
                from ev_cm, not from command line values.
	Example:

	Performance:

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
	  6-23-93  vas  Revised #ifdef DS/MM for multiple TPAs
	  7/26/93  dvo  Broke out tester_init.
	  8-24-95  vas  Added tester type number to +S simulate command option
	 10-16-95  vas  Corrected error in tester type number for +S option
         01-20-99  RST  Adding to_enable_autoprofiler() from argument list.
	 09-08-99  vas  Update TSW For Two Test Heads (SPR LTXun05291)

 ***************************************************************************/
#include <tr_sw_test.h>
#include <TestProg.hxx>
#include <sys/file.h>
#include <envdebug/ENVDebugOption.hxx>
#include "include/filename.hxx"
#include <mtplib/tcid.hxx>
#include <Profiler/ProfilerControl.hxx>
#include <mtplib/mtp_client.hxx>
#include <fpu_control.h>

// CosmLib includes.
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/process/ProcessInfo.h"
#include <boost/filesystem.hpp>

using namespace LTXC;
namespace bfs = boost::filesystem;

/*
*/



//Adding this because of tr_sp might not be present during initialized for
//ENVDebugOption
int enVisionSessionTCID = 0;

extern int getTcid();

int OcenterDebug  = 0;
extern int ev_process_id;

/* Must include target_name.h to get TARGET_NAME              */



/* BQ - add code for flock system call */
/* MMC */


/* BQ - explicitly add definition of semun */

union semun {
	int val;
	struct semid_ds *buf;
	unsigned short *array;
	struct seminfo *__buf;
};


//C_LINKAGE int tr_strncpy (char *s1, char *s2, int len);

/* tr_main is a C++ function so must not be prototyped as a C function */
int tr_main (int argc, char *argv[]);

 /* The following extern ints are used as optional flags that may be set by the tr_main() program.
    Since these are global variables, they are linked at ld time, therefore the tr_main() can set
    these variables and they are accessable to sur_main() even before tr_main() has been executed.
    If tr_main() does not define these variables, they are extracted from a library (globals.cxx),
    where their values are initialized to 0. */

extern int tr_sw_test_program;	       /* Define this and set to 1 in tr_main() to indicate that
				          this is a software regression test program. Do nothing,
				          and this acts a a normal tool or device test program. */
extern int ev_i_am_operator_tool;      /* If == 1, indicates to sur-main that this process is the
				          operator tool (and has special privledges and
				          responsibilities). */
extern bool ev_i_am_trans_tbl_gen; // TRUE if the process is trans_tbl_gen
extern int ev_i_am_envif;            
extern int ev_i_am_central;
extern int ev_i_am_ghost;
extern int ev_i_am_resource_keeper;    /* for non ot but has the same responsibilities as ot */
int ev_i_am_object_mgr = 0;	       /* brings in the object file for the kludge save routines.
				          See comment in AIOSaves.cxx */
int object_mgr_kludge = ev_i_am_object_mgr;

extern int ev_tpas_selected_Mnum;			/* Set the tpa selected via command line option +M # */

extern int no_testprog;		       /* for some processes which don't need test program to be
				          initialized */


/***************************************************************************
			ev_PidFileInitialize()
 ***************************************************************************/
void
ev_PidFileInitialize ()
{				       /* get the pid files straighten out */
    char filename[255];
    int ffd;
    FILE *fid;

    /* create the unique file name */
    if (strcmp(tr_sp -> PidFileName,PID_FILE) == 0)
    {
        bfs::path path = "/tmp/unison_" + Cosmos::ProcessInfo::getUserName() + "/temp";
        if (!bfs::exists(path))
            bfs::create_directories(path);

        // convert file name template to use for unique_path
        string name = bfs::path(PID_FILE).filename().string();
        replace(name.begin(), name.end(), 'X', '%');

        path /= bfs::unique_path(name);
        strcpy(tr_sp->PidFileName, path.string().c_str());
    }

    sprintf (filename, "%s.%d", EV_NS(tr_sp -> PidFileName), tr_sp -> tcid);

    if (ev_i_am_operator_tool || ev_i_am_envif) {       /* setup the pid file */
	int old_umask = umask (0);     /* cannot open a file 0777 if mask prevents it */
	ffd = open (filename, O_CREAT | O_RDWR | O_TRUNC, 0777);	/* this is posix feature to assure
								   an atomic creation of a file */
	umask (old_umask);	       /* restore the old mask */

	if (ffd == -1) {
	    fprintf (stderr, "%s: ERROR Can't open %s, errno=%d\n",  EV_NS(tr_program_name),
		     EV_NS(filename), errno);
	    exit (1);		       /* another ot is running */
	}
	if ((fid = fdopen (ffd, "a")) == NULL) {	/* switch it to FILE* */
	    fprintf (stderr, "%s: ERROR Can't open %s for appending!\n", EV_NS(tr_program_name), EV_NS(filename));
	    exit (1);
	}
	fprintf (fid, "%d %s\n", getpid (), EV_NS(tr_program_name));
	fclose (fid);

    }
    else {
	if ((ffd = open (filename, O_WRONLY|O_CREAT|O_APPEND)) != -1) {	/* write the pid only if the file exists */
	    int lock, count =0 ;
	    // set a write lock and wait on the entire file
	    while ((lock = flock (ffd, LOCK_EX)) < 0 && count < 120)
	    {
		if (errno != EINTR) break;
		sleep(1);
		count++;		
	    }
	    if (lock >= 0)
	    {
		char buf[1024];
		sprintf(buf, "%d %s\n", getpid (), EV_NS(tr_program_name));
		write(ffd, buf, strlen(buf));
	    }
	    // unlock for the file
	    count = 0; 
	    while (flock (ffd, LOCK_UN) < 0 && count < 120)
	    {
		if (errno != EINTR) break;
		sleep(1);
		count++;		
	    }
	    close (ffd);	    
	}
    }				       /* if fopen() */
};				       /* ev_PidFileInitialize() */

/***************************************************************************
			ev_IORedirection()
 ***************************************************************************/
void
ev_IORedirection ()
{
    if (ev_i_am_operator_tool || ev_i_am_resource_keeper || ev_i_am_envif) {

	/* Change  0,1,2 I/O to console. Console should be I/O only, no terminal control actions
	   such as control C. If the environment EV_DEBUG_PATH is set - redirect I/O to it. */
	const char *debug_file = getenv ("EV_DEBUG_PATH");

	if (debug_file == NULL)
	    debug_file = "/dev/console";	/* This is the default. */
	int fd = -1;

	if (strcmp (debug_file, "NoRedirect") != 0) {
            //for envision session processes, require the owner of the session to match
            //the owner of /dev/console in order to use it
            if (strcmp(debug_file, "/dev/console") == 0)
            {
	        FILENAME console((TEXT*)"/dev/console");
                const char *user = getenv("LOGNAME"); //login name of the user
                if (!user)
                    user = getenv("USER");

                if (user && (console.owner() != user))
                    fd = -1;
                else
                    fd = open (debug_file, O_RDWR | O_NOCTTY);
            }
            else
                fd = open (debug_file, O_RDWR | O_NOCTTY);
	    if (fd < 0)
            {
                debug_file = "/dev/tty";
		fd = open (debug_file, O_RDWR | O_NOCTTY);
            }
	}
        else
        {
            debug_file = "/dev/tty";
	    fd = open (debug_file, O_RDWR | O_NOCTTY);
        }
	if (fd >= 0) {
	    close (0);
	    dup (fd);
	    close (1);
	    dup (fd);
	    close (2);
	    dup (fd);
            close(fd);
            //fprintf(stderr, "DEBUG output redirection: %s\n", debug_file);
	}
        else
        {
            //fprintf(stderr, "DEBUG output redirection: %s - failed!\n", debug_file);
        }
    }
}				       /* ev_IORedirection() */


/***************************************************************************
		ev_sw_test_program_semaphore_init()
 ***************************************************************************/
void
ev_sw_test_program_semaphore_init ()
{
    if (tr_sw_test_program) {
	int semid;
	if ((semid = semget(tr_sp->tpa_sim_sem_key, 1, 0)) == -1) {
	    if ((semid = semget(tr_sp->tpa_sim_sem_key, 1, 0777 | IPC_CREAT)) == -1) {
		EV_String errMsg(tr_program_name);
                errMsg += ":semget()";
		perror (errMsg.getString());

      tr_sw_test_error_exit( true );
	    }
	    union semun s1, s2;
	    s1.val = 1;
            s2.val = 1;
	    if (semctl (semid, 0, SETVAL, s1) == -1) {
		perror ("semctl.1");
		fprintf (stderr, "%s: semctl.1 failed, cannot create semaphore\n", EV_NS(tr_program_name));
		semctl (semid, 1, IPC_RMID, s1);
      tr_sw_test_error_exit( true );
	    }
	    if (semctl (semid, 0, GETVAL, s2) == -1) {
		perror ("semctl.2");
		fprintf (stderr, "%s: semctl.2 failed, cannot create semaphore\n", EV_NS(tr_program_name));
		semctl (semid, 1, IPC_RMID, s1);
      tr_sw_test_error_exit( true );
	    }
	}
    }				       /* if tr_sw_test_program */
};				       /* ev_sw_test_program_semaphore_init() */


/***************************************************************************
			help()
 ***************************************************************************/
static void
help (const char *prog_name)
{
    printf ("%s options:\n", EV_NS(prog_name));
    printf ("\t+A   : TS host name\n");
    printf ("\t+B   : Display the Build date\n");
    printf ("\t+C # : Select a test program context\n");
    printf ("\t+D # : Turn on debug bits\n");
    printf ("\t+D { debug | break } id# bits : Turn on debug bits for id# { numeric not string} \n");
    printf ("\t+F   : This is a foreman process\n");
    printf ("\t+I   : Re-initialize the shared memory.\n");
    printf ("\t+K   : Keep shared memory after running ART.\n");
    printf ("\t+O   : No Ev_exec_out process, Useful when using ObjectCenter for Debug\n");
    printf ("\t+RI  : Run as an interactive SW regression test.\n");
    printf ("\t+RS  : Run as an SW regression test on simulator.\n");
    printf ("\t+RT  : Run as an SW regression test on tester.\n");
    printf ("\t+T   : Run the software consistency tests.\n");
    printf ("\t+W   : Save ConnectTool window id to tr_sp.\n");
    printf ("\t+V   : Verbose - used during regression tests only.\n");
    printf( "\t+VMem: Virtual Memory instead of shared memory\n" );
    printf ("\t+P # : make this process use test program number #.\n");
}				       /* help() */

int shmemGlobalInitialization( int  the_tcid,
                               bool the_init, // indicate shared memory initialized
                               bool the_special_debug,
                               bool the_special_break,
                               bool the_debug,
                               bool the_exit,
                               bool the_evtc_init = false )
{
    // Need this here because cannot do during the unload, and dont know where
    // to put it
    if( the_evtc_init )
    {
        ENVDebugOption::reset();
        EV_DebugShmemCore::Reset();
    }

    //--------------------------------------------------------------------------
    // Attach to, and initialize the statement_id  memory. This initializes
    // ev_sid_ptr and what it points to.   * (Must do before an TR_DEBUGx) *
    //--------------------------------------------------------------------------
    // Attach to (and initialize if necessary) the shared memory segment.
    {
        boolean new_segment = FALSE;
        ev_sid_ptr
            = ( ev_StatementIdData* )tr_get_shmem_ptr( SHMEM_BASE( the_tcid ) + STATEMENTID_KEY_OFFSET,
                                                       sizeof( ev_StatementIdData ),
                                                       &new_segment );

        if( ev_sid_ptr == NULL )
        {
            tr_error_handler( ERR_FATAL, GHOST, TR, "SHMEM_INITIALIZED_FAILED",
                              0, __FILE__, __LINE__, EV_NS( tr_program_name ));
            if( the_exit ) exit( 1 );
        }

        if( new_segment || the_init ) ev_sid_ptr->Init();
    }

    // Initialize for command-line TR_DEBUG requests.
    if( the_special_debug )
        ev_sid_ptr->data[the_special_debug].DebugFlags = the_debug;
    else if( the_special_break )
        ev_sid_ptr->data[the_special_break].DebugFlags = the_debug;
    else if( the_debug )
    {
        ev_sid_ptr->data[SUR_MAIN].DebugFlags = the_debug;
        ev_sid_ptr->data[OPERATOR_TOOL].DebugFlags = the_debug;
        ev_sid_ptr->data[GET_SHMEM_PTR].DebugFlags = the_debug;
    }

    // Lookup the setup files before creating shared memory segment
    enVisionSessionTCID = the_tcid;
    ENVDebugOption::readFromSetupFile();

    //--------------------------------------------------------------------------
    // Attach to, and initialize shared memory. This initializes tr_sp and what
    // it points to.
    //--------------------------------------------------------------------------
    // Attach to (and initialize if necessary) the shared memory segment.
    {
        boolean new_segment = FALSE;
        tr_sp
            = ( shmem_struct* )tr_get_shmem_ptr( SHMEM_BASE( the_tcid ) + BASE_KEY_OFFSET,
                                                 sizeof( shmem_struct ),
                                                 &new_segment );

        if( tr_sp == NULL )
        {
            tr_error_handler( ERR_FATAL, GHOST, TR, "SHMEM_INITIALIZED_FAILED",
                              0, __FILE__, __LINE__, EV_NS( tr_program_name ));
            if( the_exit ) exit( 1 );
        }

        if( new_segment || the_init ) tr_sp->Init( the_tcid );
    }
    return 1;
}

/***************************************************************************
			main()
 ***************************************************************************/
void ev_tester_init (int argc, char **argv, int TestHead, boolean init_mem); /*, EV_CM_RESPONSE * ptr = NULL ); */
void ev_tester_fini ();
//EV_CM_RESPONSE *ev_resource_keeper_init (int tcid, char *TSHostName, char *DefaultHostName);

int
ltx_main (int argc, char **argv)
{

	// add a point for debugging
	if( getenv("DEBUG_LTX_MAIN") != NULL )
	{
		fprintf(stdout,"%s: sleeping for 20 sec, Attach debugger...\n",argv[0]);
		sleep(20);
	}

        
   // this is from Region_Timer -- the corresponding process is supposed to add
   // the transfer and disable of the autoprofiler.  The -profile will be
   // propagated into tr_main as well.

   ProfilerControl::argumentEnable( argc, ( const char** )argv );

    boolean hw_flag            = FALSE;
    //boolean tpa_simulator      = FALSE;
    int sim_tester_type        = 0; 
    boolean do_startup_tests   = FALSE;
    boolean init_shmem_flag    = FALSE;
    boolean foreman_process    = FALSE;
    boolean have_plusC_tcid    = FALSE;
    //signed int conn_wid              = 0;
    int progno                 = -1;
    int test_head              = -1;
    // -1 indicates not set via the command line arguments. 0 and greater are
    // legal values. 
    unsigned tpa_mask          = 1;
    // Bit mask of TPAs to be used.
    
    unsigned int debug         = 0;
    unsigned int Special_debug = 0;
    unsigned int Special_break = 0;

    ev_process_id = getpid();
    // store the process id of this process for later viewing.
    
    tr_program_name = argv[0];

	// Set the program name/command line args
	// **NOTE**: Set it here

    /* MMC cast from int to uid_t */
    if (geteuid () == (uid_t)0)
    {
        /* MMC */
        fprintf (stderr, "%s: Error - Illegal to run enVision with a user id of 0! (see the Unix 'id' command)\n", EV_NS(tr_program_name));
        return 1;
    }
    int tcid = (int) geteuid ();       /* for stand alone usage */

    /* default TC host name to this computer */
    char default_host_name[HOSTLEN];
    gethostname (default_host_name, sizeof (default_host_name));
    //char *tshost = default_host_name;  /* for stand alone */

    /* Arguments to pass into tr_main */
    int tr_main_argc = 1;
    char **tr_main_argv = (char **) malloc ((argc + 2) * sizeof (char *));
    memset( tr_main_argv, 0, sizeof( char* ) * ( argc + 2 ));

    /* Arguments to pass into ev_tester_init() */
    int tester_argc = 1;
    char **tester_argv = (char **) malloc ((argc + 2) * sizeof (char *));
    memset( tester_argv, 0, sizeof( char* ) * ( argc + 2 ));

    if ((tr_main_argv == NULL) || tester_argv == NULL)
        // Error processor stuff has not yet been initialized.
    {
        fprintf (stderr, "%s: ERROR - Can't malloc(%lu) [%s,%d]\n",
                 argv[0], (argc + 2) * sizeof (char *), __FILE__, __LINE__);
        exit (1);
    }

    tr_main_argv[0] = tester_argv[0] = argv[0];

    current_test_program = NULL;       /* the default value */

    /*------------------------------------------------------------------------------------------*
     * Decode command line arguments.                                                           *
     *------------------------------------------------------------------------------------------*/

    /* Decode command line arguments */
    for (int arg_index = 1; arg_index < argc; arg_index++)
    {
        if (argv[arg_index][0] == '?')
        {
            help (argv[0]);
            tester_argv[tester_argc++] = argv[arg_index];
            // pass on option to tester_init
        }
        if (argv[arg_index][0] == '+')
        {
            switch (argv[arg_index][1])
            {
              case 'a':
              case 'A': // a must flag for ot
                // initialize TS host name 
                /*tshost =*/ (argv[arg_index][2] != '\0')
                         ? &argv[arg_index][2]
                         : argv[++arg_index];
                break;
              case 'b':
              case 'B': // check target name for each tool or ghost 
                fprintf (stderr, "Build date (TARGET_NAME): %s\n", ev_JustTargetName());
                tester_argv[tester_argc++] = argv[arg_index];
                // pass on option to tester_init
                break;
              case 'c':
              case 'C': // a must flag for ot
                {
                    char *num = (argv[arg_index][2] != '\0')
                                ? &argv[arg_index][2]
                                : argv[++arg_index];
                    tcid = (int) strtol (num, (char **) NULL, 0);
		    have_plusC_tcid = TRUE;
                    // automatically do the conversion of 0x for hex and decimal
                    // for others 
                    if (tcid == 0)
                    {
                        fprintf (stderr, "%s: Usage error on +C option: Expected Context number, got ->%s<-\n", EV_NS(tr_program_name), EV_NS(num));
                        exit (1);
                    }
                    else if( tcid > 
                             ( EVX_START_TCID + EVX_MAX_TCID_PER_SESSION ))
                    {
                        fprintf( stderr, "%s: The specified TCID, %s, is out of the "
                                 "acceptable range (%d to %d), please restart "
                                 "the application with a TCID in the required "
                                 "range or do not specify one.\n", 
                                 EV_NS( tr_program_name ), EV_NS( num ),
                                 EVX_START_TCID, ( EVX_START_TCID +
                                 EVX_MAX_TCID_PER_SESSION - 1 ));
                        exit( 1 );
                    }
                    
                }
                break;
              case 'd':
              case 'D': // set sur_main debug bits
                {
                    char *num;

                    if (argv[arg_index][2] != '\0')
                    {
                        num = &argv[arg_index][2];
                    }
                    else if (arg_index + 1 < argc)
                    {
                        num = argv[++arg_index];
                    }
                    else
                    {
                        fprintf (stderr, "Usage error on +D option: +D [ {debug|break} id debug_bits] [ debug_bits ]\n");
                        exit (1);
                    }
                    if (!isdigit (*num) && (arg_index + 2 < argc))
                    {
                        if (strcmp (num, "debug"))
                            // not tr_debug
                        {
                            if (!strcmp (num, "break"))
                                // EV_BREAK stuff
                            {
                                Special_break = atoi (argv[++arg_index]);
                                num = argv[++arg_index];
                            }
                        }
                        else
                            // tr_debug
                        {
                            Special_debug = atoi (argv[++arg_index]);
                            num = argv[++arg_index];
                        }
                    }
                    debug = (int) strtol (num, NULL, 16);
                    fprintf (stderr, "Debugging bits = %x\n", debug);
                }
                break;
              case 'e':
              case 'E': // test head number, for stand alone only
                {
                    char *num = argv[arg_index][2]
                                ? &argv[arg_index][2]
                                : argv[++arg_index];
                    test_head = atoi (num);
                }
                break;
              case 'f':
              case 'F':
                ev_i_am_operator_tool = 1;
                // tr_main of ev_central needs to know this flag
                tr_main_argv[tr_main_argc++] = argv[arg_index];
                break;
              case 'h':
              case 'H':
                // a flag for ghost to enable hardware primitives writes to and
                // from the tester hardware
                hw_flag = TRUE;
                tester_argv[tester_argc++] = argv[arg_index];
                // pass on option to tester_init
                break;
              case '?':
                help (argv[0]);
                tester_argv[tester_argc++] = argv[arg_index];
                // pass on option to tester_init
                break;
              case 'k':
              case 'K':
                tr_sw_test_keep_shmem = TRUE;
                break;
              case 'm':
              case 'M': // for stand alone, default is 1
                {
                    char *num = (argv[arg_index][2] != '\0')
                                ? &argv[arg_index][2]
                                : argv[++arg_index];
                    ev_tpas_selected_Mnum = tpa_mask = atoi (num);
                    if (tpa_mask == 0)
                    {
                        fprintf (stderr, "Usage error on +M option: Expected TPA bit map number, got ->%s<-\n", EV_NS(num));
                        exit (1);
                    }
                }
                break;
              case 'o':
              case 'O': // This option is useful when using objectcenter for debug
                OcenterDebug = 1;
                break;
              case 'p':
              case 'P': // a must for tools (except ot) and ghost
                {
                    char *num = (argv[arg_index][2] != '\0')
                                ? &argv[arg_index][2]
                                : argv[++arg_index];
                    progno = atoi (num);
                    if (progno < 0)
                    {
                        fprintf (stderr, "Usage error on +P option: Expected Program Number >= 0, got %s\n", EV_NS(num));
                        exit (1);
                    }
                }
                break;
              case 'i':
              case 'I': // initialize the shared memory 
                tester_argv[tester_argc++] = argv[arg_index];
                // pass on option to tester_init
                init_shmem_flag = TRUE;
                break;
              case 't':
              case 'T':
                tester_argv[tester_argc++] = argv[arg_index];
                // pass on option to tester_init
                do_startup_tests = TRUE;
                break;
              case 'r':
              case 'R':
                switch (argv[arg_index][2])
                {
                  case 'i':
                  case 'I':
                    tr_sw_test_interactive = TRUE;
                    break;
                  case 's':
                  case 'S':
                    //tpa_simulator = TRUE;
                    tr_sw_test_simulator = TRUE;
                    break;
                  case 't':
                  case 'T':
                    tr_sw_test_tester = TRUE;
                    hw_flag = TRUE;
                    break;
                  default:
                    fprintf (stderr, "Unknown regression test flag: %s\n", argv[arg_index]);
                    break;
                }
                tester_argv[tester_argc++] = argv[arg_index];
                // pass on option to tester_init
                break;
              case 's':
              case 'S': // a must for ghost when simulate
                tester_argv[tester_argc++] = argv[arg_index++];
                // pass on option to tester_init
                if (argv[arg_index])
                {
                    if ((argv[arg_index][0] != '+')
                        && (argv[arg_index][0] != '\0'))
                    {
                        char *num = argv[arg_index]; 
                        sim_tester_type = strtol (num, (char **) NULL, 0);
                        if (sim_tester_type == 0)
                        {
                            fprintf (stderr, "Usage error on +S option: Got Tester Type Number = 0\n");
                            exit (1);
                        }
                        tester_argv[tester_argc++] = argv[arg_index];
                        // pass on tester type to tester_init
                    }
                    else
                        arg_index--;
                }
                //tpa_simulator = TRUE;
                break;
              case 'v':
              case 'V':
                if( strcmp( argv[arg_index], "+VMem" ) == 0 )
                    tr_sw_test_vmemory = TRUE;
                else
                tr_sw_test_trace = TRUE;
                break;
              case 'W':
                {
                    char *num = (argv[arg_index][2] != '\0')
                                ? &argv[arg_index][2]
                                : argv[++arg_index];
                    /*if (isdigit (*num))
                        conn_wid = atoi (num);*/
                }
                break;
              case 'z':
              case 'Z':
                {
                   // Only envif should have this argument.  envif is the
                   // process that gets the tcid and shared memory for the
                   // session.

                   tcid = getTcid();
                }
                break;
              default:
                tester_argv[tester_argc++] = argv[arg_index];
                // pass on option to tester_init
                break;
            }
        }
        else if (argv[arg_index][0] == '-')
            // deal with some cadence style arguments.
        {
           if( strcmp( argv[arg_index], ProfilerControl::ArgumentName ))  // not -profiler
           {
               tr_main_argv[tr_main_argc++] = argv[arg_index];
           }
           else
           {
              int tmp = arg_index + 1;
              if( ( tmp < argc ) &&
                  ( argv[tmp][0] != '-' ) && ( argv[tmp][0] != '@' ) &&
                  ( argv[tmp][0] != '+' ) && ( argv[tmp][0] != '?' ))
                 arg_index++;      // take it out from transfering into tr_main
           }
        }
        else
            // not a flag - may be a parameter to the test program
        { 
            tr_main_argv[tr_main_argc++] = argv[arg_index];
        }
    } 
    tr_main_argv[tr_main_argc + 1] = NULL;
    tester_argv[tester_argc + 1] = NULL;

    /*if (ev_i_am_envif == 0)
    {
        SOCK_IPC sock;
        STS sts;
        sock.setup(getenv("LTX_TESTER"),eNicif,sts);
        NICIF_CLIENT nicif(&sock);
        nicif.get_tester_tcid (tcid, sts);
    }*/

    // dynamically get tcid for ART
    if ((have_plusC_tcid == FALSE) && (tr_sw_test_program == 1))
    {
        tcid = getTcid();
        printf( "\nTCID for ART program is 0x%x (pid: %d)\n", tcid, getpid() );
    }

    // dynamically get tcid for trans_tbl_gen
    if(( have_plusC_tcid == FALSE ) && ( ev_i_am_trans_tbl_gen ))
    {
        tcid = getTcid();
        printf( "\nTCID for trans_tbl_gen is 0x%x (pid: %d)\n", tcid, getpid() );
        tr_sw_test_vmemory = TRUE;
    }

    if (tcid == 0) 
    {
	fprintf (stderr, "%s: tcid is 0, program exits!\n", EV_NS(tr_program_name));
	exit (1);
    }

    void displayUsingVMemory( void );
    if( tr_sw_test_vmemory ) displayUsingVMemory();

    /*------------------------------------------------------------------------------------------*
     * Establish stdio.                                                                         *
     *------------------------------------------------------------------------------------------*/
    /* Establish stdio for children processes. */
    if (ev_i_am_operator_tool || ev_i_am_resource_keeper || ev_i_am_envif)
        ev_IORedirection ();

    /*------------------------------------------------------------------------------------------*
     * Communicate with the Configuration Manager.                                              *
     *------------------------------------------------------------------------------------------*/

    //    EV_CM_RESPONSE *result = NULL;
    if (ev_i_am_operator_tool || ev_i_am_resource_keeper)
    {
        //To remove ev_cm from build
        //result = ev_resource_keeper_init (tcid, tshost, default_host_name); 
        // validates the TCID with CM, and retrieve the resource record from the
        // CM. (Will exit if an invalid TCID) 
    }

    shmemGlobalInitialization( tcid, init_shmem_flag,
                               Special_debug, Special_break, debug, 1 );

    Cosmos::BaseException::defineProductName("UNISON");
    Cosmos::FileUtil::setSessionId(tcid); //tr_sp->tester_tcid);

    if (!ev_i_am_operator_tool)
    {			       /* if not operator tool */

        if (tr_sp -> s_tpa == 0)
            tr_sp -> s_tpa = tpa_mask; /* command line for standalone tools */
    }				       /* if operator_tools else */

    /* Do special initialization for ART programs. */
    if (tr_sw_test_program)
    {
        tr_sp -> InitSWTestFields (tpa_mask);
        ev_sw_test_program_semaphore_init ();
        tr_sw_test_init ();
    }

    /* Do special initialization for Ev_exec programs. */
    if (ev_i_am_ghost)
    {
        tr_sp -> execute_mode = hw_flag ? EVx_USING_HW : EVx_USING_SIM;
        if (hw_flag)
            tr_sp -> hwp_to_hw = TRUE;
    }
    else if( !tr_sw_test_vmemory )
    {
        void displayENVDebugLibraryRevision( void );
        displayENVDebugLibraryRevision();
    }


    /* Verify the initializations. */
    EV_ASSERT0 (!((tr_sp -> mode == EV_TestModeHW) && (tr_sp -> tcid == 0)), "mode=EV_TestModeHW, but tr_sp -> tcid == 0!");
    EV_ASSERT1 (!((tr_sp -> mode == EV_TestModeReleaseHW) && (tr_sp -> tcid == 0)),
                "mode=EV_TestModeReleaseHW, but tr_sp->tcid (%d) is 0", tr_sp -> tcid);


    /*------------------------------------------------------------------------------------------*
     * Other Initializations.                                                                   *
     *------------------------------------------------------------------------------------------*/


    ev_PidFileInitialize ();
    EV_SharedMemory::MapAll();   // map the shared memory pages into this process

    ExprType dummy;		       /* Not used - but the constructor causes initialization for
				          static data members. */


    //got tr_sp, can initialize sur_main_rtm
    //this is moved from ev_tester_init into here at the beginning of ltx_main
    sur_main_rtm.rtm_init ();	       /* initialize signals and semaphores */
    
    /* final setup of symbol table. */
    {
        SharedMemory::lock shmLock;

        if (progno >= 0) {
            TR_SwitchTestProgram (progno);
            if (ev_i_am_operator_tool != 1 && ev_i_am_central != 1 && ev_i_am_envif != 1)
                current_test_program -> SetChildPid ((int)getpid ());
        }
        else if (no_testprog != 1)
            TR_SwitchTestProgram (0);
	// check to see if this program was started after a session type was set and setup
	// MTP_Client accordingly.
	if ((ev_i_am_envif != 1) && (current_test_program != NULL)) {
	    if ((MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE) && (current_test_program -> getSessionType() != EVX_NO_SESSION_TYPE))
		MTP_Client::SetSessionType(current_test_program -> getSessionType());
	}
    }

    /* if not set by command line argument, get the head selected by the user via the launcher */
    if (test_head == -1)
        test_head = tr_sp->test_head;

    ev_tester_init (tester_argc, tester_argv, test_head, init_shmem_flag /*, result */);	 /* Initializes
                                                                                               configuration and
                                                                                             other tester specific
                                                                                             aspects. */
    // Init the signal handlers for s/w test programs
    if (tr_sw_test_program)
    {
       tr_sw_test_init ();
    }

    free ((char*)tester_argv);

    if (do_startup_tests || TR_DEBUG (SUR_MAIN, BIT_1, 0)) {
        TR_DEBUG0 (SUR_MAIN, BIT_0, 0, "Sur_main: Doing the integrity tests.");
        tr_integrity_tests ();
    }

    /*------------------------------------------------------------------------------------------*
     * An integrity check									*
     *------------------------------------------------------------------------------------------*/
//     if(( ev_ValidateBuild( ev_GetBuildId() ) == FALSE ) &&
//        ( tr_error_handler( ERR_YES_NO, RTM, TR, "BUILD_CONSISTENCY_ERROR", 0,
//                            __FILE__, __LINE__, tr_sp->build_string, ev_GetBuildId() ) == 0 ))
//        tr_error_handler( ERR_SILENT_FATAL, RTM, TR, "BUILD_CONSISTENCY_ERROR_EXIT",
//                          0, __FILE__, __LINE__, tr_sp->build_string, ev_GetBuildId() );
    validateORbypass_BuildId_Check( ev_GetBuildId(), __FILE__, __LINE__ );


    
    /*------------------------------------------------------------------------------------------*
     * Call the main entry point (finally!)	tr_main                                         *
     *------------------------------------------------------------------------------------------*/

    (void) tr_main (tr_main_argc, tr_main_argv);	/* Call the REAL program. */
    free ((char*)tr_main_argv);

    /*------------------------------------------------------------------------------------------*
     * Clean up                                                                                 *
     *------------------------------------------------------------------------------------------*/

    ev_tester_fini ();

    if (ev_i_am_ghost)
        tr_sp -> execute_mode = EVx_STAND_ALONE;

    if (tr_sw_test_program)
        tr_sw_test_summary ();

    // Will not do the remove of semophore twice, since tr_sw_test_program does
    // that already.  So this is most likely for Virtual StandAlone EV/EXEC tools.
    int using_VMemory( void );
    void remove_sem();
    if( !tr_sw_test_program && using_VMemory() ) remove_sem();

    TR_DEBUG1 (SUR_MAIN, BIT_0, 0, "Sur_main: %s Done", argv[0]);

    return (0);
}				       /* main */

//
// Local Variables:
// c-file-style: "envision"
// End:
//
