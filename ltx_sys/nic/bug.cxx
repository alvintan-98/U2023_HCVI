////////////////////////////////////////////////////////////////////////////////
///// BUG.CXX //  Debug message receiver.
////////////////
// 
//  Revision History:
//  ~~~~~~~~~~~~~~~~~
//  02-04-15    yux     Removed tcif related stuff
//  95-01-29    sherryl SPR 8135 - added signal handler so when /ltx/scripts/system-scan
//                          runs this in the background and kills it, output will be
//                          flushed properly to the redirection file.
//  13-Sep-94   dano    Changed to use buildInfo().
//  20-Jun-94   dano    Added -tester, -arguments switch.  Added help printout
//                        for unknown arguments.
//  29-Apr-94   bkd     Added TcDebug service.
//  22-Apr-94   dano    Removed select() call that was giving us headaches.
//  12-Apr-94   dano    Created.
//
////////// Includes:
#include <stdio.h>
#include <sys/types.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/signal.h>
#include <sys/socket.h>
#include <stdlib.h>

#include "include/util.h"
#include "include/sock_ipc.hxx"
#include "include/nic_defs.h"
#include "include/build_version.h"

////////// Defines:

////////// Prototypes:  
static void getArgs(int argc, char *argv[]);
static void connectToService(void);

////////// Global Vars:  
static SOCK_IPC sock;
static LTXService Service=eNicifDebug;  // Default.
static char testerName[MAX_PNAME];//=SIMULATOR; // Defualt.
static char passArgs[DEBUG_ARGS_SIZE]="\0";

////////// Functions:

//signal handler: standard C function
/*-h-  void  handle_signal ( int )
 *
 *  Simply exit gracefully.
 */
extern "C" void  handle_signal ( int )
{
    exit(0);
}

/*-h- static void getArgs(int argc, char *argv[])
 *
 *  Parse the arguments for the debug service to connect to.
 */

static void getArgs(int argc, char *argv[])
    {
    char string[100];
    
    for (argv++; --argc; argv++)
        {
        if (!strncmp(*argv, "-s", 2))
            {
            argv++; argc--;
            strcpy(string,*argv);
            if (!strncmp(string,"EvxioDebug", strlen(string)))
                Service=eEvxioDebug;
            else if (!strncmp(string,"NicifDebug", strlen(string)))
                Service=eNicifDebug;
            else if (!strncmp(string,"TcDebug", strlen(string)))
                Service=eTcDebug;
            // I don't know why these debug services were not included but here
            // they are for future implementation.
//             else if (!strncmp(string,"DlogTcifDebug", strlen(string)))
//                 Service=eDlogTcifDebug;
//             else if (!strncmp(string,"PifTcifDebug", strlen(string)))
//                 Service=ePifTcifDebug;
//             else if (!strncmp(string,"PifNicifDebug", strlen(string)))
//                 Service=ePifNicifDebug;
            // place additional debug service here
//             //else if (!strncmp(string,"", strlen(string)))
//                 //Service=;
            else
                {
                printf("Illegal Service \"%s\".\n",string);
                printf("Valid services are NicifDebug, TcifDebug, TcDebug,"
                       "DlogNicifDebug, EvxioDebug.\n");
                exit(1);
                }
            }
        else if (!strncmp(*argv, "-t", 2))
            {
            argv++; argc--;
            strcpy(testerName,*argv);
            }            
        else if (!strncmp(*argv, "-a", 2))
            {
            argv++; argc--;
            strcpy(passArgs,*argv);
            }            
        else  // Unknown argument.
            {
            fprintf(stderr, "Unknown Argument: %s\n", *argv);
            fprintf(stderr, "\nUsage: bug [options]\n");
            fprintf(stderr, "\n[-t(ester) testerName]\n");
            fprintf(stderr, "    '-tester' specifies a tester name, the default tester is '<user>_sim'.\n");
            fprintf(stderr, "[-s(ervice) serviceName]\n");
            fprintf(stderr, "    '-service' specifies the service to connect to.  Default is\n");
            fprintf(stderr, "    NicifDebug.  Valid services are NicifDebug, TcifDebug, TcDebug,\n");
            fprintf(stderr, "    DlogNicifDebug, EvxioDebug.\n");
            fprintf(stderr, "[-a(rguments) \"arg1 arg2 ... argn\"]\n");
            fprintf(stderr, "    '-arguments' allows additional debug arguments to be passed to the NIC\n");
            fprintf(stderr, "    process.  For example, bug -a \"-da -db\" passes debug arguments -da\n");
            fprintf(stderr, "    and -db along.  Multiple arguments _must_ be quoted.\n");
            exit(1);
            }
        }
    }

/*-h- static void connectToService(void)
 *
 *  Will block until a connection is established.
 */

static void connectToService(void)
    {
    STS sts;
    
    do
        {
        sts.clear();
        sock.setup(testerName, Service, sts);
        printf("BUG>> Trying to open socket. sid=%d.\n",sock.sid());
        
        if (!sts.ok())
            {
            printf("BUG>> Error with setup: %s\n",sts.msg());
            sleep(5);
            }
        }
    while (!sts.ok());

    write(sock.sid(), passArgs, sizeof(passArgs)); // Write debug args to process.
    }

/*-h- void main(int argc, char **argv)
 *
 *  Loop for reading debug messages is here.
 */

int main(int argc, char **argv)
    {
    STS sts;
    char buf[256];
    FILE *fp;

    strcpy(testerName, default_sim_name());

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
    
    printf("Bug-\n%s\n", buildInfo());
    
    getArgs(argc, argv);
    connectToService();
    
    fp=fdopen(sock.sid(), "r"); // Use buffered I/O for kicks.
    do
        {
        if (!fgets(buf, 255, fp))
            {
            puts("BUG>> Client died.  Exiting.\n");
            exit(0);
            }
        else
            printf("%s",buf);
        }
    while(1);
    }



