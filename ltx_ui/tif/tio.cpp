//-*-c++-*-  << This line makes emacs load the program in C++ mode.
//  tio.cxx --  simple tester io program, mainly for internal use (based on 4.n sdnif)
//
//  99-02-03    cheil   Added case for IO_REPLY_STDIN.
//  98-01-27    jrm     Streams Reconciliation Subtask.
//  95-11-03    shm     Fixed compiler warnings. spr #7728
//  95-03-22    sherryl Connect to devif for proper head, not head 0.
//  95-03-22    swt     Inocuous change to test the new date format.
//  13-mar-95   sherryl took out ability to read stdin/ocsin, marked by //INPUT in case
//                          we want to put it back in, but it needs work - the fgets()
//                          waits forever, even if another tio or tif/ocs/ltxio answered!
//                      converted to use new default_sim_name() function.
//  15-feb-95   sherryl added -noconnmsg switch
//  10-jan-95   sherryl print out successful connect msg
//  14-dec-94   sherryl made printing of Connected. only when debug true.
//                      changed return value of main from void to int for g++
//  29-nov-94   sherryl made stdout line buffered instead of fully buffered
//  18-nov-94   sherryl now reconnects when tester reboots (devif restarts)
//  08-nov-94   sherryl allow -t, -hd, -d
//                      Loop forever trying to connect, msg once a minute
//  01-nov-94   sherryl Took out all services except Dev.
//                      Made default to printout stdout.
//                      Took out use of environment variables to turn on printing,
//                          changed to use command line options.
//                      Added help output.
//  02-jun-94   JEC     Improved retry loop.
//  27-may-94   JEC     Added retry loop to socket connect.    
//  09-feb94    dano    Modified to use new version of sock_ipc.  Added
//                          "-ser ServiceName" switch to allow user to specify
//                          which LTXService to connect to.
//                       
#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
                                       
#include "include/cmds.h"
#include "include/io_cmds.h"
#include "include/util.h"
// #include "include/devio.h"
#include "include/evxio.hxx"

#define BUFSIZE MAX_MBUF

//extern "C"
//    {
//    extern int gethostname (char *, int);
//    }

IPC_MSG msg;
IPC *ipc = (IPC *)NULL;        

/* Prototypes */
VOID  dump_bytes  (BYTE *src, INT len);
VOID  print_hdr   (DSP_HDR *hdr);
VOID  getargs     (INT *argc, TEXT ***argv);
VOID  initenv     (void);
VOID  printhelp   (TEXT *progname);

/*  File Descriptor Sets for 'select' 
 */
fd_set fds;
fd_set Fds;
typedef struct env ENV;
struct env
    {
    TEXT        Tester[256];
    INT         sid;  /* socket id */
    INT         mypid;/* added jrm */
        
    LTXService  Service;
    HEAD_SET_TYPE    head;
    
    TBOOL       debug;
    TBOOL       labels;

    TBOOL       do_stdout;
//INPUT    TBOOL       do_stdin;
    TBOOL       do_btup;
//    TBOOL       do_dlist;
    TBOOL       do_syshdr;
    TBOOL       do_stdhdr;
    TBOOL       do_stderr;
//     TBOOL       do_ocsout;   unused
//INPUT    TBOOL       do_ocsin;

    TBOOL       msgs;
    };

/*  Global environment structure 
 */
ENV Env;
    
/*-h-  void initenv (void)
 *
 *  Set up the default environment.  Tester is <user>_sim, head is 1 and only
 *  the STDOUT is output.  The service is the Dev, which is the
 */
void initenv (void)
{
    TEXT *p;

  // Set up the defaults
    strcpy(Env.Tester,default_sim_name());
    Env.sid     = 0;
    Env.Service = eDev;
    Env.head    = 1;
    
    Env.do_stdout = YES;
    Env.debug     = NO;
//INPUT    Env.do_stdin  = NO;
    Env.do_syshdr = NO;
    Env.do_stdhdr = NO;
//     Env.do_ocsout = NO;   unused
    Env.do_btup   = YES;
//    Env.do_dlist  = YES;
    Env.do_stderr = NO;
//INPUT    Env.do_ocsin  = NO;
    Env.labels    = NO;
    Env.msgs      = YES;

    Env.mypid = (INT)getpid();
    
  // Check if the environment variables are set for TESTER or HEAD
    p = getenv ("LTX_TESTER");
    if (p)
        strncpy (Env.Tester, p, 256);
        
    p = getenv ("HEAD");
    if (p) 
        Env.head = atoi(p);
    
}

/*-h-  void  handle_signal ( int )
 *
 *  Simply exit gracefully.
 */
void  handle_signal ( int )
{
    exit(0);
}

/*-h-  VOID do_connect ( SOCK_IPC sipc)
 *
 *  Connect to the tester in an endless loop until successful.
 */
VOID do_connect ( SOCK_IPC &sipc)
{
    STS sts;
    CONN_MSG omsg;
    INT      retries;
    char     hostname[256] = "";

  // Now that environment is established, get SOCK_IPC for io
    retries = 0;
    for (;;)  // try to connect forever
        {
        sts.clear();
        sipc.setup (Env.Tester, Env.Service, sts);
        if (Env.debug && !sts.ok())
            printf ("%s\n",sts.msg());
        if (sts.ok())
            {
            ipc = &sipc;
            Env.sid = sipc.sid();
            if (Env.msgs)
                {
                printf("Successfully connected to Tester '%s', Head %d...\n",
                    Env.Tester, Env.head);
                }
            break;
            }
        sleep(1); //wait 1 second before retry
        if ( ++retries == 12 )  // once a minute print a message that we are waiting
            {
            if (Env.debug)
                printf ("%s\n",sts.msg());
            printf("Trying to connect to evxio for Tester '%s', Head %d...\n",
                Env.Tester, Env.head);
            retries = 0;
            }
        }

    // Remember that we must register for devif connection
    
//     omsg.type = DEVTYPE_PAD;
    omsg.id   = Env.mypid; // added jrm
    omsg.head = Env.head;
    gethostname(hostname, 255); 
    sprintf(omsg.name, "tio_%s.%d.%s.%s.%d",Env.Tester, Env.head, get_username(), hostname, Env.mypid);
    write (Env.sid, &omsg, sizeof (omsg));

    return;
}

/*-h-  INT main (INT argc, TEXT **argv)
 *
 *
 */
INT main (INT argc, TEXT **argv)
    {
    INT      n;
    TEXT     buf [BUFSIZE], *p;
    DSP_HDR  Hdr, rpl;
    SOCK_IPC sipc; 
    WORD     last_stream = DEV_STDIN;
    BOOL     do_hdr;
    STS      sts;

    if (signal(SIGTERM, handle_signal) == SIG_ERR)
        {
        printf("Can't set SIGTERM signal handler");
        exit(1);
        }
    if (signal(SIGQUIT, handle_signal) == SIG_ERR)
        {
        printf("Can't set SIGQUIT signal handler");
        exit(1);
        }
    if (signal(SIGINT, handle_signal) == SIG_ERR)
        {
        printf("Can't set SIGINT signal handler");
        exit(1);
        }

//  establish beginning operating environment
    initenv();
    getargs (&argc, &argv);
    if (Env.debug)
        sipc.dbg();

  // Make stdout line buffered
    if ( setvbuf (stdout, 0, _IOLBF, 0) )
        fprintf(stderr, "Cannot make output unbuffered\n");

    do_connect (sipc);

// Here we go!
 
    FD_ZERO (&Fds);
    FD_SET (Env.sid, &Fds);

    BOOL cont = NO;

    while (1)
        {
    
        memcpy (&fds, &Fds, sizeof (Fds));
 
        n = select (Env.sid+1, (fd_set *)&fds,(fd_set *) NULL,(fd_set *) NULL, NULL);
        if (n == 0)
	        {
            if (Env.debug)
    	        printf ("Waiting for input on sid %d...\n", Env.sid);
            continue;
	        }
        
        sts.clear();
        msg.read_msg (ipc, Hdr, sts);
        if ( !sts.ok())
            {
            if (Env.debug)
                printf ("%s\n",sts.msg());
            sipc.close();
            printf("Disconnected, Trying to reconnect to evxio for Tester '%s', Head %d...\n",
                Env.Tester, Env.head);
            do_connect (sipc);
            continue;
            }
            
        rpl.dest   = Hdr.source;
        rpl.source = Hdr.dest;
        rpl.head   = Hdr.head;
        rpl.status = DSP_OK;
        rpl.eoc    = YES;
        rpl.len    = 0;
        switch (Hdr.cmd)
            {
            case IO_FFLUSH:
                rpl.cmd    = IO_R_FFLUSH;
                write (Env.sid, &rpl, sizeof (rpl));
                /* cascade */
            case IO_WRITE:
            case CMD_DATA:
                msg.read (buf, Hdr.len);
                buf[Hdr.len] = EOS;

                if ( cont )
                    p = &buf[0];
                else
                    p = &buf[0] + sizeof (IO_WRITE_HDR);

                if (Hdr.eoc)
                    {
                    msg.close_read ();
                    cont = NO;
                    }
                else
                    cont = YES;

                do_hdr = ((last_stream != Hdr.dest) && Env.labels);
                last_stream = Hdr.dest;
                if (Hdr.dest == DEV_SYSHDR) 
                    {
                        if (!Env.do_syshdr) break;
                        printf ("%s%s", (Env.labels && do_hdr)? "SYSHDR:\t": "", p);
                    }
                else if (Hdr.dest == DEV_STDERR)
                    {
                        if (!Env.do_stderr) break;
                        printf ("%s%s", (Env.labels && do_hdr)? "STDERR:\t": "", p);
                    }
                else if (Hdr.dest == DEV_BOOTUP_MSG)
                    {
                        if (!Env.do_btup) break;
                        printf ("%s%s", (Env.labels && do_hdr)? "BOOTUP:\t": "", p);
                    }
                else
                    {
                        if (!Env.do_stdout) break;
                        printf ("%s%s", (Env.labels && do_hdr)? "STDOUT:\t": "", p);
                    }
                
                break;
                
            case IO_READ:
//INPUT  We ignore requests for input. This is actually a cop-out.  tif, ltxio and the
//INPUT  ocs know when another source has answered the request for input.  Instead of
//INPUT  fixing this program I'm changing it to ignore input.  This tool is unsupported
//INPUT  and at this time (3/95) is used internally by LTX sqa and software engineers 
//INPUT  to view tester output in a smaller area than tif takes, or redirect it to 
//INPUT  a file.  We will document the fact that tio is output only. 
//INPUT  If one day we want to enable the input function look at how ltxio is done
//INPUT  to see the best way to fix this.  Also, use the Env.do_stdin and Env.do_ocsin
//INPUT  to control whether or not we pay attention to read requests.
//INPUT  Just look for every line beginning with //INPUT, they are sprinkled 
//INPUT  throughout the file. - sherryl
//INPUT  
//INPUT                msg.read (buf, Hdr.len);
//INPUT                msg.close_read ();
//INPUT                if (Hdr.dest == DEV_STDIN)
//INPUT                    {
//INPUT                        rpl.cmd = IO_R_READ;
//INPUT                        fgets (buf, sizeof (buf)-1, stdin);
//INPUT                        rpl.len = ((n = strlen (buf)) < 1006)
//INPUT                            ? n : 1006;
//INPUT                        msg.write_msg (ipc, rpl.dest, rpl.cmd, 
//INPUT                                       rpl.head, DSP_OK);
//INPUT                        if (rpl.len) 
//INPUT                            msg.write (buf, rpl.len);
//INPUT                        msg.close_write ();
//INPUT                    }
//INPUT                else    
//INPUT                    {
//INPUT                        printf ("Unknown Device: %X\n", Hdr.dest);
//INPUT                        print_hdr (&Hdr);
//INPUT                        dump_bytes ((BYTE *)buf, (INT)Hdr.len);
//INPUT                    }
                break;
            case IO_REPLY_STDIN:
                break;
            default:
                printf ("Unknown Command: %X\n", Hdr.cmd);
                print_hdr (&Hdr);
                dump_bytes ((BYTE *)buf, (INT)Hdr.len);
            }
    }
} 

VOID print_hdr (DSP_HDR *hdr)
    {
    printf ("src(%4X)\t",   hdr->source); 
    printf ("dst(%4X)\t",   hdr->dest); 
    printf ("cmd(%4X)\t",   hdr->cmd); 
    printf ("hd (%4X)\t\n", hdr->head); 
    printf ("sts(%8lX)\t",   hdr->status);
    printf ("len(%8d)\t",   hdr->len); 
    printf ("eoc(%s)\n",    hdr->eoc ? "Y" : "N"); 
    }

VOID dump_bytes (BYTE *src, INT len)
{
    INT bc;
    
    if (len == 0) return;
    printf ("\nDATA (%d bytes):", len);
    for (bc = 0; bc < len; bc++)
        {
            if ((bc % 16) == 0) printf ("\n\t");
            printf ("%2X ", *src++);
        }
    printf ("\n");
}

/*-h- VOID getargs (INT *argc, TEXT ***argvp)
 *
 *    getargs parses the argument vector until it finds -c. In so doing, it may
 *    override environment generated flags for tester, head, and debug.
 *    It reduces the argument vector and argc by the initial scanned
 *    arguments.
 */
VOID getargs (INT *argc, TEXT ***argvp)
    {
    TEXT **argv; 
    INT argix;
    
    argv = *argvp;
    for (argix = 1; argix < *argc; argix++)
        {

        if (!strcmp (argv[argix], "-d") || !strcmp (argv[argix], "-debug"))    
            {
            Env.debug = YES;
            printf ("Debug ON\n");
            }
        else if (!strcmp (argv[argix], "-t") || !strcmp (argv[argix], "-tester") )
            {
            strcpy (Env.Tester, argv[++argix]);
            if (Env.debug) printf ("tester from args = \"%s\"\n", Env.Tester);
            }
        else if (!strcmp (argv[argix], "-hd") || !strcmp (argv[argix], "-head") )    
            {
            Env.head = atoi (argv[++argix]);
            if (Env.debug) printf ("head from args = %d\n", Env.head);
            }
        else if (!strcmp (argv[argix], "-no_stdout")) 
            {
            Env.do_stdout = NO;
            }
        else if (!strcmp (argv[argix], "-no_btup")) 
            {
            Env.do_btup = NO;
            }
//INPUT        else if (!strcmp (argv[argix], "-stdin")) 
//INPUT            {
//INPUT            Env.do_stdin = YES;
//INPUT            }
//        else if (!strcmp (argv[argix], "-no_dlist")) 
//            {
//            Env.do_dlist = NO;
//            }
        else if (!strcmp (argv[argix], "-syshdr")) 
            {
            Env.do_syshdr = YES;
            }
        else if (!strcmp (argv[argix], "-stdhdr")) 
            {
            Env.do_stdhdr = YES;
            }
//INPUT        else if (!strcmp (argv[argix], "-ocsin")) 
//INPUT            {
//INPUT            Env.do_ocsin = YES;
//INPUT            }
        else if (!strcmp (argv[argix], "-stderr")) 
            {
            Env.do_stderr = YES;
            }
        else if (!strcmp (argv[argix], "-labels")) 
            {
            Env.labels = YES;
            }
        else if (!strcmp (argv[argix], "-noconnmsg")) 
            {
            Env.msgs = NO;
            }
        else if (!strncmp (argv[argix], "-help", strlen(argv[argix])) || 
                  !strcmp (argv[argix], "-?")) 
            {
            printhelp(argv[0]);
            exit(0);
            }
        else
            {
            printf ("Unknown argument \"%s\"\n", argv[argix]);
            printhelp(argv[0]);
            exit (-1);
            }
        }
    if (Env.debug)
        {
        SOCK_IPC dummysockipc;
        STS sts;

        printf ("Tester:        %s\n",Env.Tester);
        printf ("Head:          %d\n",Env.head);
        printf ("Debug on:      %s\n", Env.debug? "Yes":"No");
        printf ("Output stdout: %s\n", Env.do_stdout? "Yes":"No");
        printf ("Output bootup: %s\n", Env.do_btup? "Yes":"No");
//        printf ("Output dlist: %s\n", Env.do_dlist? "Yes":"No");
//INPUT        printf ("Read stdin:    %s\n", Env.do_stdin? "Yes":"No");
        printf ("Output syshdr: %s\n", Env.do_syshdr? "Yes":"No");
        printf ("Output stdhdr: %s\n", Env.do_stdhdr? "Yes":"No");
        printf ("Output stderr: %s\n", Env.do_stderr? "Yes":"No");
//         printf ("Output ocsout: %s\n", Env.do_ocsout? "Yes":"No");
//INPUT        printf ("Read ocsin:    %s\n", Env.do_ocsin? "Yes":"No");
        printf ("Output labels: %s\n", Env.labels? "Yes":"No");
        printf ("Print conn msg:%s\n", Env.msgs? "Yes":"No");

        }
    }

/*-h-  VOID printhelp()
 *
 *  Print out help informat
 */
VOID printhelp( TEXT *progname)
{
    printf ("Usage: %s <options>\n\n", progname);
    printf ("This program outputs everything that comes through on the I/O ports of the tester.\n");
    printf ("Requests for input are ignored.  If you need to supply input to the tester\n");
    printf ("you must use one of the supported LTX tools that has this capability (tif, ltxio).\n");
    printf ("The devices that can be monitored are described in the LTX manual \"Programming\n");
    printf ("Utilities and Essentials\", in the chapter on \"Input and Output\".  By default,\n");
    printf ("only the stdout is on.  If more than one device is being monitored you may\n");
    printf ("want to turn on device labels.\n");
    printf ("\n");
    TEXT *p = getenv("LOGNAME");
    if (p)
        printf ("Tester defaults to \"%s_sim\".  The environment variable TESTER overrides the default,\n",p );
    else
        printf ("Tester defaults to \"<user>_sim\".  The environment variable TESTER overrides the default,\n");
    printf ("and the -tester option overrides the environment variable.\n");
    printf ("\n");
    printf ("Head defaults to \"1\".  The environment variable HEAD overrides the default,\n");
    printf ("and the -head option overrides the environment variable.\n");
    printf ("\n");
    printf ("The program never exits, you must kill it.\n");
    printf ("\n");
    printf ("The following options are avaiable:\n");
    printf ("   -t[ester] - specify tester\n");
    printf ("     -h[ea]d - specify head\n");
    printf ("    -d[ebug] - turn on debugging messages\n");
    printf ("  -no_stdout - turn off printing sdtout\n");
    printf ("    -no_btup - turn off boot up messages\n");
//INPUT    printf ("      -stdin - turn on reading stdin\n");
//    printf ("  -no_dlist  - turn off printing dlist\n");
    printf ("     -syshdr - turn on printing syshdr\n");
    printf ("     -stdhdr - turn on printing stdhdr\n");
    printf ("     -stderr - turn on printing stderr\n");
//     printf ("     -ocsout - turn on printing ocsout\n");
//INPUT    printf ("      -ocsin - turn on reading ocsin\n");
    printf ("     -labels - turn on the printing of labels for the various devices\n");
    printf ("  -noconnmsg - turn off printing of connected message\n");
    printf ("       -help - print this help (also -? and -h)\n");
}

