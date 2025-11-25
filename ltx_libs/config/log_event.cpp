//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: David Phu
// log_event.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include "mtplib/mtbf_log.hxx"
#include <stdio.h>
#include <unistd.h>
#include <signal.h>

// Global variables
const char *proc_name   = NULL;
const char *short_name  = NULL;
bool show_internal_help = false; 

bool	LtxSoftwareUnitTest = false;

// Prototypes
void help(const char *, bool do_exit = true);
void setup_signal_handler();


void help(const char *msg, bool do_exit)
    {
    if (msg)
        fprintf(stderr, "In %s: \n\t%s\n\n", proc_name, msg);
    
    fprintf(stderr,
            "IMPORTANT: This command is for LTX authorized use only.\n"
            "Do not execute this command if you do not have LTX authorization.\n\n");
    
    if (show_internal_help)
        {
        fprintf(stderr,
                "Usage: %s [-tester <name>] -event <name> -type <name> [-object <name>] [-path <name>] -help\n"
                "     Where:\n"
                "          -tester : specify the tester name.\n"
                "                    Default value is the workstation name\n"
                "          -event  : specify the event (first column)\n"
                "          -type   : specify the event type (second column)\n"
                "          -object : specify object/process/executable to report\n"
                "                    this event (third column).\n"
                "                    Default value is the workstation name\n"
                "          -path   : specify the path (fourth column).\n"
                "                    Default value is blank\n"
                "          -help   : request help\n"
                "          -verbose: enable verbose mode\n\n"
                "\n",
                short_name);
        }
    
    if (do_exit)
        exit(1);
    }


#ifdef __cplusplus
extern "C"
{
#endif
static void exit_handler(int sig)
    {
    char *sig_name = (char *)evx_signal_name(sig);
    fprintf(stderr, "Error: %s terminated abnormally with signal %s.\n", short_name ? short_name : "log_event", sig_name);
    exit (sig);
    }
#ifdef __cplusplus
}
#endif    

void setup_signal_handler()
    {
    signal (SIGPIPE,    SIG_IGN);

    signal (SIGABRT,    exit_handler);
    signal (SIGALRM,    exit_handler);
    signal (SIGBUS,     exit_handler);
    signal (SIGFPE,     exit_handler);
    signal (SIGHUP,     exit_handler);
    signal (SIGILL,     exit_handler);
    signal (SIGIOT ,    exit_handler);
    signal (SIGSEGV,    exit_handler);
    signal (SIGSYS,     exit_handler);
    signal (SIGTERM,    exit_handler);
    }

int main (int argc, char *argv[])
    {
    const char *tester_name  = NULL;
    const char *object_name  = NULL;
    const char *event        = NULL;
    const char *type         = NULL;
    char path[MAX_PNAME]     = ""; 
    char buf[MAX_FNAME]      = "";
    char hostname[MAX_FNAME] = "";
    bool verbose             = false;
    bool show_help           = false; 

    // set up signal handler
    setup_signal_handler();
    
    proc_name                = argv[0];
    short_name               = strrchr(proc_name, '/');
    if (!short_name)
        short_name = proc_name;
    else
        short_name++;
    
    // Get the arguments
    for (int i = 1; i < argc; i++)
        {
        if (strcmp(argv[i], "-tester") == 0)
            {
            if (i < argc)
                tester_name = argv[++i];
            else
                help("Error: Missing value for \"-tester\"");
            }
        else if (strcmp(argv[i], "-event") == 0)
            {
            if (i < argc)
                event = argv[++i];
            else
                help("Error: Missing value for \"-event\"");
            }
        else if (strcmp(argv[i], "-type") == 0)
            {
            if (i < argc)
                type = argv[++i];
            else
                help("Error: Missing value for \"-type\"");
            }
        else if (strcmp(argv[i], "-object") == 0)
            {
            if (i < argc)
                object_name = argv[++i];
            else
                help("Error: Missing value for \"-object\"");
            }
        else if (strcmp(argv[i], "-path") == 0)
            {
            if (i < argc)
                strncpy(path, argv[++i], MAX_PNAME-1);
            else
                help("Error: Missing value for \"-path\"");
            }
        else if (strncmp(argv[i], "-help", 2) == 0)
            {
            show_help = true;
            }
        else if (strncmp(argv[i], "-internal", 2) == 0)
            {
            show_internal_help = true;
            }
        else if (strncmp(argv[i], "-v", 2) == 0)
            {
            verbose = true;
            }
        else
            {
            sprintf(buf, "Error: Unknown argument: \"%s\"", argv[i]);
            help(buf);
            }
        }
    
    if (show_help)
        help(NULL);
    
    // get the host name
    if (gethostname(hostname, MAX_FNAME-1) != 0)
        {
        fprintf(stderr, "Error: Failed to get the host name.\n");
        return 1;
        }
    
    if (!tester_name)
        tester_name = hostname;

    if (!object_name)
        object_name = hostname;
        
    if (!type || !event)
        help("Error: Type and event must be specified");

    // transform the path if possible
    if (strlen(path) > 0)
        {
        const char *new_path = ltx_transform_path(path);
        if (new_path)
            {
            strcpy(path, new_path);
            delete [] new_path;
            }
        }

    STS sts;
    log_event((char*)tester_name, (char*)event, (char*)type, (char*)object_name, path, &sts);
    if (!sts.ok())
        {
        fprintf(stderr, "In %s:\n   Error: failed to log the event : %s\n\n",
                proc_name, sts.msg());
        return 1;
        }

    if(verbose)
        fprintf(stdout, "%s:\n\tEvent '%s' of type '%s' for object '%s' \n"
                "\thas been successfully recorded in the tester log for tester '%s'.\n\n",
                proc_name, event, type, object_name, tester_name);
    
    return 0;
    }

    
    
    
//
// Local Variables:
// c-file-style: "ltx"
// End:
//

