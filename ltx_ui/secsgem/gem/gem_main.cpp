/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:        $Revision: 1.1 $  $Date: 2004/08/23 09:04:04 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * $History: log.h $
 * 
 **************************************************************************************************
 */

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <iostream>
#include <strstream>
#include <errno.h>
#include <unistd.h>
#include <ctype.h>
#include <signal.h>
#include <strings.h>
#include <stdlib.h>
#ifdef LTX_CODE
#include "mtplib/generate_notification.hxx"   // for GenerateStateNotification
#endif
#include "mtplib/mtbf_log.hxx"    // for log_event() and log_event_detail()
#include "util/ltx_trans_path.h"  // for ltx_transform_path()

// Program includes
#include "common.h"
#include "trace.h"
#include "gem.h"

#if PLATFORM == PLATFORM_LINUX_I386
 #include <getopt.h>
#endif

#define MAX_BUF_SIZE 1204
#define CHECK_PROCESS 0
#define PROCESS_IS_TOAST -1
#define ENV_PPDIR "GEM_PPDIR"

// Global variables
CGem *gem                           = NULL;
char *szTester                      = NULL;
int iHead                           = 0;
bool do_cleanup                     = false; 
string szConfigFile;
string gwgem_shmid_file;
string sdr_shmid_file;


// Prototypes
bool processConfigFile(const char *inputFile, string &errMsg);
static void cleanup_session();
extern int ReleaseFusionGemLicense();

extern "C"
{
static
void
sigHandler ( int iSigNr )
{
    trace(TRACEFLW, "...");
    
    if( iSigNr != SIGTERM )
    {
        STS			sts; 
        std::string	strMsg("");
        char		cBuf[15] = {""};
        char		cMsg[1024]        = {""};
        char            cPath[1024]       = ""; 
        
        strcpy(cBuf, (char *)evx_signal_name(iSigNr));
        
        strMsg += cBuf;

        getcwd(cPath, sizeof(cPath));
        
        trace( TRACEERR, "caught %s. Generating report and exiting", strMsg.c_str() );
        
        log_event( 
            const_cast<TEXT *>(szTester), 
            const_cast<TEXT *>("crash"), 
            const_cast<TEXT *>(strMsg.c_str()), 
            const_cast<TEXT *>("gem"), 
            cPath, 
            &sts);
        
        if ( !sts.ok() )
        {
            trace(TRACEERR, "%s", sts.msg());
        }
        
        sts.clear();
        
        sprintf( cMsg, "gem received %s signal", strMsg.c_str() );
        
        log_event_detail( 
            const_cast<TEXT *>(szTester), 
            const_cast<TEXT *>("gem"), 
            const_cast<TEXT *>("crash"), 
            NULL, 
            cMsg, 
            &sts); 
        
        if ( !sts.ok() )
        {
            trace(TRACEERR, "%s",sts.msg());
        }
        
    }
    else
    {
        trace(TRACEEVT, "Caught SIGTERM");
    }

    cleanup_session();
    exit(iSigNr);
}

static void exit_func()
{
#ifdef LTX_CODE
    // Release the license
    ReleaseFusionGemLicense();
#endif
    unlink(szConfigFile.c_str());
}
} // extern "C"



static void cleanup_session()
{
    static const char *procs[] = {"gwgem", "gwsdr", "gwalog", "gemExt", "gemMsg", NULL};

    FILE *fd          = NULL;
    const int pid_len = 8; 
    char sys_cmd[MAX_BUF_SIZE];
#ifdef LINUX_TARGET
    const char *ps_cmd = "/bin/ps -u `/usr/bin/whoami` -o pid,comm | /bin/grep ";
#else    
    const char *ps_cmd = "/usr/bin/ps -u `/usr/ucb/whoami` -o pid,comm | /usr/bin/grep ";
#endif
    char string[MAX_BUF_SIZE], token[pid_len];
    int pid;

    trace(TRACEFLW, "...");

    if (gem)
    {
	trace(TRACEFLW, "shutting down gwgem ...");
	gem->shutdown(szConfigFile.c_str());
	delete gem;
	gem = NULL;
    }

    if (do_cleanup)
    {
        for (int i = 0; procs[i] != NULL; i++)
        {
	    trace(TRACEFLW, "checking existence for process '%s'", procs[i]);
            sprintf(sys_cmd, "%s %s", ps_cmd, procs[i]);
            
            if ((fd = popen(sys_cmd, "r")) != NULL ) // found the process in question
            {
                while (fgets(string, MAX_BUF_SIZE-1, fd) != NULL)
                {
                    bzero(token, pid_len);
                    sscanf(string, "%s", token);
                    if (isdigit(token[0]))
                    {
			pid = atoi(token); 
			trace(TRACEFLW, "found and attempting to kill '%s' (pid = %d)", procs[i], pid);
			//check if process exists
                        if(kill(pid, CHECK_PROCESS) != PROCESS_IS_TOAST)
                        {
                            kill(pid, SIGTERM);
                            sleep(1); // let's wait 1 second for the target process to terminate
                            if (kill(pid, CHECK_PROCESS) != PROCESS_IS_TOAST) // not died yet
                                kill(pid, SIGKILL);
                        }
                    }
                }    
                pclose(fd);
            }
        }
        
	// Need to clean up unused shared memory and semaphores
	char *ltx_com = (char *)ltx_transform_path("/opt/ltx/ltx_os/com");
	sprintf(sys_cmd, "%s/rm_shm", ltx_com);
	
    system( sys_cmd ); // run command

	delete [] ltx_com;

        // Need to remove the two shmid files for gwgem and gwsdr
        unlink(gwgem_shmid_file.c_str());
        unlink(sdr_shmid_file.c_str());
    }
}
    

//////////////////////////////////////////////////////////////////////
/// 
///
/// \return		bool true if ok, false otherwise
//////////////////////////////////////////////////////////////////////
static
bool
processArgs
(
	int	        iArgc,							/**< int arg count				*/
	char *		szArgv[],						/**< ptr to arg ptr array		*/
	char **		pszConfigFile,					/**< ptr to ptr to config file	*/
	int *		piLogLevel,						/**< ptr to int log level		*/
	char **		pszLogFile,						/**< ptr to ptr to log file		*/
	int *		piFileLevel,					/**< ptr to int file level		*/
	char **		pszTester,						/**< ptr to ptr to tester		*/
	int *		piHead							/**< ptr to int head			*/
)
{
	int 	iArg;
	bool	blRetval = true;

	while ( 1 )
	{
		iArg = getopt( iArgc, szArgv, "a:d:F:f:t:h:n" );

		if( iArg == -1 )
		{
			/* end of options */
			break;
		}

		switch ( iArg )
		{
			case 'a':			/* config file */
				*pszConfigFile = optarg;
				break;

			case 'd':			/* console logging + level */
                                *piLogLevel = atoi(optarg);
				break;

			case 'F':			/* log file */
				*pszLogFile = optarg;
				break;

			case 'f':			/* file log level */
				*piFileLevel = atoi(optarg);
				break;

			case 't':			/* tester */
				*pszTester = optarg;
				break;

			case 'h':			/* head */
				*piHead = atoi(optarg);
				break;

                        case 'n':
                                do_cleanup = true;
				break;
                        default:
				fprintf( stderr, "unrecognised option %c\n", iArg );
				blRetval = false;
				break;
		}
		/* switch ( iArg ) */
	}
	/* while ( 1 ) */

	return blRetval;
}


bool processConfigFile(const char *inputFile, string &errMsg)
{
    FILE *fdin = NULL, *fdout = NULL;
    char line[MAX_BUF_SIZE];
    char saved_line[MAX_BUF_SIZE];
    char msg[MAX_BUF_SIZE] = "";

    typedef enum config_types_enum { UNKNOWN_CONFIG_TYPE = 0, GEM_START_SECS, GEM_ATTACH_SECS,
                              GEM_STOP_SECS, SDR_SECS_START, SDR_SECS_CONFIG, SDR_SECS_STOP} CONFIG_TYPES;
    
    if (!inputFile)
        return false;

    trace(TRACEVBS, "input config file: '%s'", inputFile);
    
    char *filename = (char *)strrchr(inputFile, '/');
    if (filename)
        filename++;
    else
        filename = (char *)inputFile;
    
    // forming /tmp/<tester_name>_gemconfigFile
    szConfigFile = "/tmp/";
    szConfigFile += szTester;
    szConfigFile += "_";
    szConfigFile += filename;

    if (access(inputFile, F_OK) != 0)
    {
        trace(TRACEERR, "the specified config file '%s' cannot be accessed", inputFile);
	sprintf(msg, "Cannot access the config file:\n"
		"\t%s\n"
		"FusionGem will not be started due to this error.",
		inputFile);
	errMsg = msg;
        return false;
    }
    
    if ( (fdin = fopen(inputFile, "r")) == NULL )
    {
        trace(TRACEERR, "file '%s' cannot be opened for reading", inputFile);
	sprintf(msg, "Cannot open the config file for reading\n"
		"\t%s\n"
		"FusionGem will not be started due to this error.",
		inputFile);
	errMsg = msg;
        return false;
    }
    
    
    if ( (fdout = fopen(szConfigFile.c_str(), "w")) == NULL)
    {
        trace(TRACEERR, "file '%s' cannot be opened for writing", szConfigFile.c_str());
	sprintf(msg, "Failed to open file\n"
		"\t%s\n"
		"FusionGem will not be started due to this error.",
		szConfigFile.c_str());
	errMsg = msg;
        fclose(fdin);
        return false;
    }
    

    trace(TRACEVBS, "gem config file is '%s'", szConfigFile.c_str());
    
    char *head = NULL, *tail = NULL, *env;
    CONFIG_TYPES config_type = UNKNOWN_CONFIG_TYPE;
    char buf[MAX_BUF_SIZE] = ""; 

    while (fgets(line, MAX_BUF_SIZE, fdin) != NULL)
    {
        strcpy(saved_line, line); // save the current line

	if (strstr(line, "/*"))  // found a comment line. Write this line and continue processing the next line
	{
	    fprintf(fdout, "%s", line);
	    continue;
	}

        if (strstr(line, "[") != NULL) // process spec header begins
        {
            // Get the configuration type
            if (strstr(line, "[GemStartSecs]") != NULL)
                config_type = GEM_START_SECS;
            else if (strstr(line, "[GemAttachSecs]") != NULL)
                config_type = GEM_ATTACH_SECS;
            else if (strstr(line, "[GemStopSecs]") != NULL)
                config_type = GEM_STOP_SECS;
            else if (strstr(line, "[SdrSecsStart]") != NULL)
                config_type = SDR_SECS_START;
            else if (strstr(line, "[SdrSecsConfigure]") != NULL)
                config_type = SDR_SECS_CONFIG;
            else if (strstr(line, "[SdrSecsStop]") != NULL)
                config_type = SDR_SECS_STOP;
            else
                config_type = UNKNOWN_CONFIG_TYPE;

            // Write this line and continue processing the next line
	    fprintf(fdout, "%s", line);
	    continue;
        }

        // If we get here, we are processing a configuration line that could include environment variables.
        // If we find such env variables, translate them
        head = line;
        bzero(buf, MAX_BUF_SIZE); // clear the buf
        do
        {
            tail = strchr(head, '$');  // find the identifier '$'
            if (tail) // found the suspected environment variable
            {
                *tail++ = '\0'; // replace '$' with '\0'
                strcat(buf, head);  // save data just before this token
                
                // translate the environment variable to its value
                head = strchr(tail, '/');
                if (head)
                    *head++ = '\0';  // set the head to point to the end of environment

                if ((env = getenv(tail)) != NULL) // tail is the name of the environment
                    strcat(buf, env);
                else // invalid environment specified
                {
                    trace(TRACEERR, "line '%s' contains bad environment '%s'", saved_line, tail);
	            sprintf(msg, "Error processing file %s.\n"        
		                 "Line %s contains bad environment '%s'.\n"
                                 "FusionGem will not be started due to this error.",
                                 inputFile, saved_line, tail);     
                    errMsg = msg;
                    fclose(fdin); fclose(fdout);
                    return false;
                }
                
                if (head) // more data to process - append buf with '/'
                    strcat(buf, "/");

            } 
            else // no environments found
            {
                strcat(buf, head);
                head = NULL;
            }    
        } while (head != NULL);
       
        // Write to the new file
        fprintf(fdout, "%s", buf);

        // Get the location where gemshmid and sdr170shmid files will be kept for cleanup purposes
        const char *kword = "WorkingDirectory";
        if (strstr(buf, kword) != NULL)
        {
            switch (config_type)
            {
              case GEM_START_SECS:
                if ( (head = strchr(buf, '"')) != NULL &&  (tail = strrchr(buf, '"')) != NULL 
                     && head != tail )
                {
                    *tail = '\0';
		    gwgem_shmid_file = ++head;
		    gwgem_shmid_file += "/gemshmid";
		    trace(TRACEVBS, "gemshmid file is '%s'", gwgem_shmid_file.c_str());
                }
                break;
                
              case SDR_SECS_START:
                if ( (head = strchr(buf, '"')) != NULL &&  (tail = strrchr(buf, '"')) != NULL 
                     && head != tail )
                {
                    *tail = '\0'; 
		    sdr_shmid_file = ++head;
		    sdr_shmid_file += "/sdr170shmid";
		    trace(TRACEVBS, "sdrshmid file is '%s'", sdr_shmid_file.c_str());
		}
                break;

              case GEM_ATTACH_SECS:
              case GEM_STOP_SECS:
              case SDR_SECS_CONFIG:
              case SDR_SECS_STOP:
              default:
                break;
            }
        }                           
    }

    // chmod
    chmod(szConfigFile.c_str(), S_IRWXU | S_IRGRP | S_IROTH);
    fclose(fdin); fclose(fdout);
    return true;
}



//////////////////////////////////////////////////////////////////////
/// ValidatePPDir
//////////////////////////////////////////////////////////////////////
bool
ValidatePPDir
(
)
{
    char msg[MAX_BUF_SIZE];
    char errMsg[MAX_BUF_SIZE];
    string ppdir;

    trace(TRACEFLW, "...");

    if (!gem)
	return false;

    if (!gem->getPPDir(ppdir))
    {
	trace(TRACEERR, "failed to get PPDIR");
	sprintf(msg,"Failed to get PPDIR information.\n"
		"FusionGem will not be started due to this error.");
	sprintf(errMsg, "%s/xmsg -title \"%s\" -err \"%s\"", ltx_transform_path("/opt/ltx/ltx_os/com"),
		"Gem Error Message", msg);
    system( errMsg ); // run command

	return false;
    }

    if (access(ppdir.c_str(), F_OK) != 0)
    {
	trace(TRACEERR, "PPDIR '%s' does not exist", ppdir.c_str());
	sprintf(msg,"PPDIR '%s' does not exist.\n"
		"FusionGem will not be started due to this error.", ppdir.c_str());
	sprintf(errMsg, "%s/xmsg -title \"%s\" -err \"%s\"", ltx_transform_path("/opt/ltx/ltx_os/com"),
		"Gem Error Message", msg);
    system( errMsg ); // run command
	return false;
    }

    if (access(ppdir.c_str(), R_OK) != 0)
    {
	trace(TRACEERR, "PPDIR '%s' does not have read permission", ppdir.c_str());
	sprintf(msg,"PPDIR '%s' does not have read permission.\n"
		"FusionGem will not be started due to this error.", ppdir.c_str());
	sprintf(errMsg, "%s/xmsg -title \"%s\" -err \"%s\"", ltx_transform_path("/opt/ltx/ltx_os/com"),
		"Gem Error Message", msg);
    system( errMsg ); // run command
	return false;
    }

    if (access(ppdir.c_str(), W_OK) != 0)
    {
	trace(TRACEERR, "PPDIR '%s' does not have write permission", ppdir.c_str());
	sprintf(msg,"PPDIR '%s' does not have write permission.\n"
		"You will not be able to create new recipes in this PPDIR.", ppdir.c_str());
	sprintf(errMsg, "%s/xmsg -title \"%s\" -warning \"%s\" &", ltx_transform_path("/opt/ltx/ltx_os/com"),
		"Gem Warning Message", msg);
    system( errMsg ); // run command
    }

    if (access(ppdir.c_str(), X_OK) != 0)
    {
	trace(TRACEERR, "PPDIR '%s' does not have execute permission", ppdir.c_str());
	sprintf(msg,"PPDIR '%s' does not have execute permission.\n", ppdir.c_str());
	sprintf(errMsg, "%s/xmsg -title \"%s\" -warning \"%s\" &", ltx_transform_path("/opt/ltx/ltx_os/com"),
		"Gem Warning Message", msg);
    system( errMsg ); // run command
    }

    return true;
}


//////////////////////////////////////////////////////////////////////
///	Main
///
/// \return		int 0 if ok, != 0 otherwise
//////////////////////////////////////////////////////////////////////
int 
#ifdef LTX_CODE
ltx_main
#else
main
#endif
(
	int		       	argc, 
	char *			argv[]
)
{
	FILE *			fp		        = NULL;
	char *			szLogFile		= NULL;
	int 			iConsLevel		= CTrace::TRACE_NOCHANGE;
	int 			iFileLevel		= CTrace::TRACE_NOCHANGE;
	char *			pcProgName;
        char *                  inputConfigFile = NULL; 
	int		      	iRet            = 1;
        char errMsg[MAX_BUF_SIZE]               = "";
        char msg[MAX_BUF_SIZE]                  = "";
	char defaultLogFile[MAX_BUF_SIZE]       = "";
        
	int wait_gem_on_start = 0;
	if (getenv("WAIT_GEM_ON_START"))
	    wait_gem_on_start = 1;

	while ( wait_gem_on_start == 1)
	    sleep (1);

	atexit(exit_func);  // register exit_func with the system's exit

	g_szPath = pcProgName = argv[0];
 
        signal(SIGTERM,	sigHandler);
        signal(SIGHUP,	sigHandler);
        signal(SIGINT,	sigHandler);
        signal(SIGBUS,	sigHandler);
        signal(SIGSEGV,	sigHandler);
        signal(SIGSYS,  sigHandler);
        signal(SIGPIPE,	sigHandler);
	signal(SIGUSR1, sigHandler);

	if( processArgs(argc, argv, &inputConfigFile, (int *)&iConsLevel,&szLogFile, (int *)&iFileLevel, &szTester, &iHead) )
	{
		std::ostrstream os;

		os << "GEMOPT=" << iConsLevel << " " << iFileLevel;
		putenv( os.str() );

		if(iConsLevel != CTrace::TRACE_NOCHANGE)
		{
                    fp = stderr;
		}

		if(iFileLevel != CTrace::TRACE_NOCHANGE)
		{
		    if (!szLogFile)
		    {
			if (szTester)   
			    sprintf(defaultLogFile, "%s/%s/log/gem.log", ltx_transform_path("/opt/ltx/ltx_os/testers"), szTester);
			else
			    sprintf(defaultLogFile, "/tmp/gem.log");
			szLogFile = defaultLogFile;
		    }
		}

		CTrace::createTrace(fp, szLogFile, CTrace::logopnNew, true, pcProgName);
		GETTRC->setLevels(
			static_cast <CTrace::TraceLevel_E> (iConsLevel), 
			static_cast <CTrace::TraceLevel_E> (iFileLevel)
			);

                trace(CTrace::TRACE_FLOW, "...iConsLevel = %d, iFileLevel = %d",iConsLevel,iFileLevel);
                trace(CTrace::TRACE_FLOW, "...log file = '%s'", szLogFile ? szLogFile : "");

		if(inputConfigFile == NULL)
		{
			trace(TRACEERR, "no config file");
			sprintf(msg,"No config file was specified for FusionGem.\n"
				"FusionGem will not be started due to this error.");
                        sprintf(errMsg, "%s/xmsg -title \"%s\" -err \"%s\"", ltx_transform_path("/opt/ltx/ltx_os/com"),
                                "Gem Error Message", msg);
            system( errMsg ); // run command
			exit(15);
		}
		else if(szTester == NULL)
		{
			trace(TRACEERR, "no tester");
			sprintf(msg,"A tester name must be specified for FusionGem.\n"
				"FusionGem will not be started due to this error.");
                        sprintf(errMsg, "%s/xmsg -title \"%s\" -err \"%s\"", ltx_transform_path("/opt/ltx/ltx_os/com"),
                                "Gem Error Message", msg);
                        system( errMsg ); // run command
			exit(15);
		}
		else
		{
		    string status;
                    if (!processConfigFile(inputConfigFile, status))
		    { // on error
			sprintf(errMsg, "%s/xmsg -title \"%s\" -err \"%s\"", ltx_transform_path("/opt/ltx/ltx_os/com"),
                                "Gem Error Message", status.c_str() ? status.c_str() : "No error message is available");
            system( errMsg ); // run command
			exit(15);
		    }

                    // always perform this.  If any user wants to start gem, then do so even when other user is running gem
                    do_cleanup = true;
                    if (do_cleanup)  // if specified in the argument list to perform a cleanup
                        cleanup_session();
                    
                    if ((access(gwgem_shmid_file.c_str(), F_OK) == 0) || (access(sdr_shmid_file.c_str(), F_OK) == 0))
                    {
                        sprintf(msg,"Another instance of GW gem is currently running on this workstation.\n"
				"If you would like to start a new instance of gem, please try:\n"
                                "    restart_tester <tester_name> -gemargs \\\"-n\\\"\n\n"
                                "Please make sure the following files are removed before running gem:\n"
                                "    %s\n"
                                "    %s\n"
				"\nFusionGem will not be started due to this error.\n"
                                , gwgem_shmid_file.c_str(), sdr_shmid_file.c_str());
                                
                        trace(TRACEFTL, "failed to start gem because another instance of gem is currently running");
                        sprintf(errMsg, "%s/xmsg -title \"%s\" -err \"%s\"", ltx_transform_path("/opt/ltx/ltx_os/com"),
                                "Gem Error Message", msg);
                        system( errMsg ); // run command
                        exit(15);  // exit with SIGTERM so nicmond won't restart gem
                    }

		    // Set LTX_TESTER env variable
		    static char env[MAX_BUF_SIZE];
		    sprintf(env, "LTX_TESTER=%s", szTester);
		    putenv(env);

                    // OK to start a gem session
		    do_cleanup = true;
                    gem = new CGem();
		    
		    // initialize gwgem
		    bool gem_good;
		    if ( gem_good = gem->initialise( szConfigFile.c_str(), szTester, iHead ))
                    {
                        char *new_ppdir = getenv(ENV_PPDIR);
                        string old_ppdir;
                        gem->getPPDir(old_ppdir);

			if( new_ppdir && strcmp(new_ppdir, old_ppdir.c_str()) ) // user specifies a new PPDIR ?
                        {
                            if (strlen(new_ppdir) <= 35) //max allowable length of ppdir is 35 chars
                            {
                                if ( gem->initPPDir(new_ppdir) )
                                {
                                        trace(TRACEEVT, "PPDIR changed to %s", new_ppdir);
                                        sprintf(msg,"GEM PPDIR has been changed to \n"
                                                "  %s\n", new_ppdir);
                                        sprintf(errMsg, "%s/xmsg -title \"%s\" -warning \"%s\" &", ltx_transform_path("/opt/ltx/ltx_os/com"),
                                                "Gem Info Message", msg);
                                        system( errMsg ); // run command

                                        // Restarting gwgem to activate the new ppdir
                                        trace(TRACEEVT, "Retarting gwgem...");
                                        cleanup_session();   
                                        gem = new CGem();
                                        gem_good = gem->initialise( szConfigFile.c_str(), szTester, iHead );
                                }
                                else
                                {
                                        trace(TRACEERR, "failed to initialize GemPPDir to %s", new_ppdir);
                                        sprintf(msg,"Could not initialize GemPPDir to\n"
                                                "  %s\nPlease see /ltx/testers/%s/log/gem.log for more details.", 
                                                new_ppdir, szTester);
                                        sprintf(errMsg, "%s/xmsg -title \"%s\" -error \"%s\" &", ltx_transform_path("/opt/ltx/ltx_os/com"),
                                                "Gem Info Message", msg);
                                        system( errMsg ); // run command
                                }
                            }
                            else
                            {
                                 trace(TRACEERR, "failed to initialize GemPPDir to %s", new_ppdir);
                                 sprintf(msg,"Could not set the PPDIR to: \n"
                                         "   %s\nThe maximum allowable length of a PPDIR is 35 characters.", new_ppdir);
                                 sprintf(errMsg, "%s/xmsg -title \"%s\" -error \"%s\" &", ltx_transform_path("/opt/ltx/ltx_os/com"),
                                         "Gem Info Message", msg);
                                 system( errMsg ); // run command
                            }
                       }
                               
                    }

		    if (gem_good)
		    {
			// validate PPDIR to prevent runtime errors
			if (ValidatePPDir())  // Ok to run gem
			{
			    trace(TRACEFLW, "PPDIR is good");
#ifdef LTX_CODE
			    STS sts;
			    GenerateStateNotification * pNotify;
    
			    pNotify = new GenerateStateNotification( szTester, iHead, sts);
			    if( sts.ok() )
			    {
				trace(TRACEEVT, "Notify gem running");
				pNotify->gemRunning(sts);
				delete pNotify;
			    }
			    else
			    {
				trace(TRACEERR, "Failed to generate gemRunning() notification");
			    } 
#endif // LTX_CODE

			    gem->process();
			    iRet = 0;
			}
                        else  // bad PPDIR - return with exit value = 15
			{
			    trace(TRACEFLW, "PPDIR is bad");
			    iRet = 15;
		        }
                    }
		    cleanup_session();
		}
	}

	return iRet;
}

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////

