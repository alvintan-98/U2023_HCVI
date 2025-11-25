//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// 
// sqatest_testhead.cxx  --  This program will demonstrate the basic
//                           features of the EVXA library, performing
//                           useful operations using the different classes
//                           that are provided in the library.
//
//
//
//  In order to compile and link this program, use the evxa_makefile
//  in this directory. You can use the following command.
//
//          make -f sqatest_testhead.cxx
//
//  If run without any arguments, e.g.,  evxa_test.sh, it will connect to
//  username_sim and head 1.
//
//
//  Revision History:
//
//  04-01-14  lily           Replaced "-v" option with ""
//  03-06-24  bji            Fixed and updated for Process Model
//  01-04-19  Pal            Cleaned up some and fixed unload
//  00-10-31  Rob Deming     Added more functions to be tested
//  99-07-27  Pal            Created
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>

#include "evxa/EVXA.hxx"
#include "evxa/TesterConnection.hxx"
#include "evxa/TestheadConnection.hxx"
#include "evxa/ProgramControl.hxx"
#include "evxa/StateNotification.hxx" 
#include "evxa/EVX_Types.hxx"
#include "evxa/EVX_Streams.hxx"
#include "evxa/EVXA_Structs.hxx"


void parseArgs(int argc, char **argv);
void setDefaults();

const int SIZE = 1024;

char testerName[SIZE];
int head;
int timeout;
char programName[SIZE];


int main(int argc, char **argv)
    {
    setDefaults();
    parseArgs(argc, argv);

    // Create a connection to a tester.
    TesterConnection tester(testerName, timeout);
    if (tester.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in TesterConnection constructor:\n%s\n",
                tester.getStatusBuffer());
        exit(1);
        }
    // Create a connection to Testhead.
    TestheadConnection testHead(testerName, head, timeout);
    if (testHead.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in TestheadConnection constructor:\n%s\n",
                testHead.getStatusBuffer());
       exit(1);
       }
    // Create a ProgramControl object.
    ProgramControl prog(testHead);
    if (prog.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in ProgramControl constructor:\n%s\n",
                prog.getStatusBuffer());
       exit(1);
       }

    //the program name is in the working directory.

    char *tempstring;
    char cexload[128] = "/ltx/com/cex -c load ";
    
    tempstring = getcwd(NULL, 128);
    strcat(tempstring, "/");
    strcat(tempstring, "evxa_simple.eva");
    strcat(cexload, tempstring);
    system(cexload);
    
    //free tempstring
    free(cexload);
    free(tempstring);
    
    fprintf(stdout, "\n");
    fprintf(stdout, "Tester: %s\n", tester.getName());
    
    // Print out the software and tester revisions.
    const int getVNum = 1;
    fprintf(stdout, "\n");
    fprintf(stdout, "Software Revision:\t%s\n", EVXA::getRevision(getVNum));
    fprintf(stdout, "Tester Revision:\t%s\n", tester.getTesterRevision(getVNum));
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got tester revision okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());

    // Get the User Info.
    fprintf(stdout, "\n");
    fprintf(stdout, "User Info for head 1:\n");
    fprintf(stdout, "---------------------\n");
    fprintf(stdout, "%s\n", tester.getUserInfo(1));
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got Userinfo okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());
    
    // Get the TC Status.
    fprintf(stdout, "\n");
    fprintf(stdout, "TC Status:\n");
    fprintf(stdout, "----------\n");
    fprintf(stdout, "%s\n", tester.getTcStatus(1));
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got TC Status okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());

    // Get Program Name
    fprintf(stdout, "\n");
    fprintf(stdout, "Program Name:\n");
    fprintf(stdout, "----------\n");
    fprintf(stdout, "%s\n", tester.getProgramName(1));
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got program name okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());

    // Get Program Path
    fprintf(stdout, "\n");
    fprintf(stdout, "Program Path: %s\n", tester.getProgramPath(1));
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got program path okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());

    // Get Username
    fprintf(stdout, "\n");
    fprintf(stdout, "User Name: %s\n", tester.getUserName(1));
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got user name okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());
    
    // Get UserId
    fprintf(stdout, "\n");
    fprintf(stdout, "User Id:\n");
    fprintf(stdout, "----------\n");
    fprintf(stdout, "%s\n", tester.getUserId(1));
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got User id okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());
    
    // Get Start Time
    fprintf(stdout, "\n");
    fprintf(stdout, "Start Time: %s\n", tester.getStartTime(1));
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got starttime okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());

    // Get Display
    fprintf(stdout, "\n");
    fprintf(stdout, "Display: %s\n", tester.getDisplay(1));
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got display okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());

    // Get if ENVIF is running
    fprintf(stdout, "\n");
    fprintf(stdout, "Envif running:\n");
    fprintf(stdout, "----------------\n");
    fprintf(stdout, "%d\n", EVXA::isEnvifRunning());

     //Get isTesterLoaded
    fprintf(stdout, "\n");
    fprintf(stdout, "Tester Loaded:\n");
    fprintf(stdout, "----------------\n");
    fprintf(stdout, "%d\n", testHead.isTesterLoaded());
    
    // Get isTesterReady
    fprintf(stdout, "\n");
    fprintf(stdout, "Tester Ready:\n");
    fprintf(stdout, "----------------\n");
    fprintf(stdout, "%d\n", tester.isTesterReady(1));

    // Get the tester host id
    fprintf(stdout, "\n");
    fprintf(stdout, "Tester Host ID:\n");
    fprintf(stdout, "----------\n");
    fprintf(stdout, "Tester Host Id: %ld\n", testHead.getTesterHostid());

    //Get the number of heads
    fprintf(stdout, "\n");
    fprintf(stdout, "Number of heads:\n");
    fprintf(stdout, "----------\n");
    fprintf(stdout, "0\n"); //tester.getNumHeads());  (Removed from the OS)

    //Get the head type
    fprintf(stdout, "\n");
    fprintf(stdout, "Head type:\n");
    fprintf(stdout, "----------\n");
    fprintf(stdout, "Tester %s\n", EVXA::getHeadType(tester.getName(), 1));
    
    //EVXA::clearStatus();

    //Get the tester type
    fprintf(stdout, "\n");
    fprintf(stdout, "Tester type:\n");
    fprintf(stdout, "----------\n");
    fprintf(stdout, "%s\n", EVXA::getTesterType(tester.getName()));

    // LTXHOME Testing

    // Get Ltxhome
    fprintf(stdout, "\n");
    fprintf(stdout, "Ltxhome: %s\n", EVXA::getLtxhome());
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got LTXHOME okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());

    // Set Ltxhome
    fprintf(stdout, "\n");
    fprintf(stdout, "Setting Ltxhome:\n");
    fprintf(stdout, "----------------\n");
    fprintf(stdout, "Starting Ltxhome = ");
    const char *sRevision = tester.getTesterRevision(1);
    const char *sTesterType = EVXA::getTesterType(tester.getName());
    fprintf(stdout, "%s\n", EVXA::getLtxhome());   
    fprintf(stdout, "Changing Ltxhome to release = R10.1.0; tester type = DNT\n");
    EVXA::setLtxhome("R10.1.0", "DNT");
    fprintf(stdout, "New Ltxhome = %s\n",EVXA::getLtxhome());
    fprintf(stdout, "Reseting Ltxhome to release = %s; tester type = %s\n", sRevision, sTesterType);
    EVXA::setLtxhome(sRevision, sTesterType);
    fprintf(stdout, "Finishing Ltxhome = %s. (Should be starting Ltxhome)\n", EVXA::getLtxhome());

    // Get Ltxpath
    fprintf(stdout, "\n");
    fprintf(stdout, "Ltxpath: %s\n", EVXA::getLtxpath());
    if(tester.getStatus() == EVXA::OK)
	fprintf(stdout, "Got Ltx Path okay.\n");
    else
	fprintf(stdout, "Error in Tester Object. %s\n", tester.getStatusBuffer());

    // Set Ltxpath
    fprintf(stdout, "\n");
    fprintf(stdout, "Setting Ltxpath:\n");
    fprintf(stdout, "----------------\n");
    fprintf(stdout, "Starting Ltxpath (appending to existing path) = ");
    const char *sLtxpath = EVXA::getLtxpath();
    const char *dLtxpath = strdup(sLtxpath); 
    fprintf(stdout, "%s\n", sLtxpath);   
    fprintf(stdout, "Changing Ltxpath to                           = %s:/user/pal\n", sLtxpath);
    EVXA::setLtxpath("/user/pal", EVXA::PATH_APPEND);    
    fprintf(stdout, "New Ltxpath                                   = %s\n",EVXA::getLtxpath());

    fprintf(stdout, "Starting Ltxpath (prepending to existing path) = ");
    fprintf(stdout, "%s\n", sLtxpath);   
    fprintf(stdout, "Changing Ltxpath to                           = /user/pal:%s\n", sLtxpath);
    EVXA::setLtxpath("/user/pal", EVXA::PATH_PREPEND);    
    fprintf(stdout, "New Ltxpath                                   = %s\n",EVXA::getLtxpath());
    
    fprintf(stdout, "Reseting Ltxpath to                           = %s\n", dLtxpath);
    EVXA::setLtxpath(dLtxpath, EVXA::PATH_REPLACE);
    fprintf(stdout, "Finishing Ltxpath                             = %s. (Should be starting Ltxpath)\n",
	    EVXA::getLtxpath());

    // Test the code string
    fprintf(stdout, "\n");
    fprintf(stdout, "Test the code string:\n");
    fprintf(stdout, "----------------------\n");
    fprintf(stdout, "Returned value is %s, expecting EVXA::OK\n", EVXA::codeString(EVXA::OK));

    // Start a client using starttool, check for the client,
    //    get the streams of the client,  get the pid of the client and kill it.
    fprintf(stdout, "\n");
    fprintf(stdout, "Test Client:\n");
    fprintf(stdout, "-------------\n");

    char cName[50];
    strcpy(cName, "dataViewer_");
    strcat(cName, tester.getUserName(1));

    if (getenv("DISPLAY"))
        {
	const int ARG_COUNT = 2;
        char *argv[ARG_COUNT];
	int argc = 0;
        
        argv[argc++] = "dataviewer";
        argv[argc++] = (char *)0;
	EVXA::startTool(argv);
	sleep(10);

#ifdef LINUX_TARGET
        char *cmd = "ps | grep dataviewer | grep -v grep";
#else
        char *cmd = "/usr/ucb/ps | grep dataviewer | grep -v grep";
#endif
	char buf[BUFSIZ];
	FILE *ptr;

	if ((ptr = popen(cmd, "r")) != NULL)
	    while (fgets(buf, BUFSIZ, ptr) != NULL);

	char *start = buf;
	char *end;
	char *p;
	int diff = 0;
	char pid_buffer[10];

	end = strstr(buf, "pts");
	end--;
	
	if (end > start) diff = (end - start);
	else diff = (start - end);
	strncat(pid_buffer, start, diff);

	//fprintf(stdout, "pid_buffer =%s-----\n",pid_buffer);

	if ( (p = strrchr(pid_buffer, ' ')) )
	    {
	    p++;
	    strcpy(&pid_buffer[0], p);
	    }

	strcat(cName, ":");
	strcat(cName, pid_buffer);

	//fprintf(stdout, "cName =%s-----\n",cName);
	
	}

    //system("/ltx/com/dataviewer&");
    //sleep(10);

    fprintf(stdout, "Checking for the client %s\n", cName);
    if (testHead.checkForClient(cName, EV_IO_TYPE_DATAVIEWER) != 0)
    	fprintf(stdout, "client %s found.\n", cName);
    else
    	fprintf(stdout, "client %s not found.\n", cName);
    if(testHead.getStatus() == EVXA::OK)
	fprintf(stdout, "Got Client okay.\n");
    else
	fprintf(stdout, "Error in Testhead Object. %s\n", tester.getStatusBuffer());

    fprintf(stdout, "Checking to find the stream list for the client %s\n", cName);
    if (testHead.getStreams(cName, EV_IO_TYPE_DATAVIEWER) != 0)
    	fprintf(stdout, "Got client %s's streams.\n", cName);
    else
    	fprintf(stdout, "Failed to get client %s's streams.\n", cName);
    if(testHead.getStatus() == EVXA::OK)
	fprintf(stdout, "Got Client stream list okay.\n");
    else
	fprintf(stdout, "Error in Testhead Object. %s\n", tester.getStatusBuffer());

    fprintf(stdout, "Checking to find the PID forthe client %s\n", cName);
    if (testHead.getClientPid(cName, EV_IO_TYPE_DATAVIEWER) != 0)
    	fprintf(stdout, "Got client %s's PID.\n", cName);
    else
    	fprintf(stdout, "Failed to get client %s's PID.\n", cName);
    if(testHead.getStatus() == EVXA::OK)
	fprintf(stdout, "Got Clients pid okay.\n");
    else
	fprintf(stdout, "Error in Testhead Object. %s\n", tester.getStatusBuffer());

    sleep(1);
    fprintf(stdout, "Killing the client %s.\n",cName);
    
    EVXAStatus code2 = EVXA::killTool(testHead.getClientPid(cName, EV_IO_TYPE_DATAVIEWER));
    
    if (code2 == EVXA::OK)
    	fprintf(stdout, "Killed the client %s Okay.\n", cName);
    else
    	fprintf(stdout, "Could not kill the client %s.\n", cName);

    fprintf(stdout, "\n");
    fprintf(stdout, "Setting operation mode:\n");
    fprintf(stdout, "------------------------\n");
    // Set operation mode.
    if (testHead.setOperationMode(EVX_PRODUCTION_MODE) == EVXA::OK)
    	fprintf(stdout, "Set operation mode to production correctly.\n");
    else
    	fprintf(stdout, "Failed to set the operation mode to production.\n");
    
    if (testHead.setOperationMode(EVX_ENGINEERING_MODE) == EVXA::OK)
    	fprintf(stdout, "Set operation mode to engineering correctly.\n");
    else
    	fprintf(stdout, "Failed to set the operation mode to engineering.\n");
    

    // Headpowered?
    fprintf(stdout, "\n");
    fprintf(stdout, "Head powered:\n");
    fprintf(stdout, "-----------------\n");
    fprintf(stdout, "%d\n", tester.isHeadPowered(1));

    // Unload the program
    fprintf(stdout, "\n");
    fprintf(stdout, "Unloading the prorgram:\n");
    fprintf(stdout, "--------------------------\n");
    system("/ltx/com/cex -c unload");

    // Ending the tester
    sleep(5);
    fprintf(stdout, "\n");
    fprintf(stdout, "Ending the tester-restarting the tester:\n");
    fprintf(stdout, "-----------------------------------------\n");
    EVXAStatus code = EVXA::endTester(testerName, "");

    sleep(5);

    if (code != EVXA::OK)
        fprintf(stdout, "Failed to end the tester.\n");
    else
	fprintf(stdout, "Ended the tester correctly.\n");

    sleep(30);

    EVXAStatus code3 = EVXA::restartTester(testerName, "");
    
    sleep(5);

    if (code3 != EVXA::OK)
        fprintf(stdout, "Failed to restart tester.\n");
    else
	fprintf(stdout, "Restarted the tester correctly.\n");

    sleep(30);
    
    exit(0);
}


void setDefaults()
    {
    uid_t uid = getuid();
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *passwd_info;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwd_info);

    // Use the passwd info to set the tester name based on the user name.
    if (!passwd_info)
        {
        if (rc != 0)
            errno = rc;
        strcpy(testerName, "sim");
        }
    else
        {
        strcpy(testerName, passwd_info->pw_name);
        strcat(testerName, "_sim");
        }

    head = 1;
    timeout = 10;
    strcpy(programName, "");

    return;
    }


void parseArgs(int argc, char **argv)
    {
    // If there are any arguments, parse them.
    for (int i = 1; i < argc; i++)
        {
        if (!strcmp(argv[i], "-t") || !strcmp(argv[i], "-tester"))
            {
            if ( ++i >= argc )
                {
                fprintf(stderr, "ERROR: found -t/-tester argument but no tester name.\n");
                fprintf(stderr, "       Using tester: %s\n", testerName);
                }
            else
                {
                strcpy(testerName, argv[i]);
                }
            }
        else if (!strcmp(argv[i], "-hd") || !strcmp(argv[i], "-head"))
            {
            if ( ++i >= argc )
                {
                fprintf(stderr, "ERROR: found -hd/-head argument but no head number.\n");
                fprintf(stderr, "       Using head: %d\n", head);
                }
            else
                {
                head = atoi(argv[i]);
                }
            }
        else if (!strcmp(argv[i], "-h") || !strcmp(argv[i], "-help"))
            {
            fprintf(stderr, "\nUsage: %s [-tester testerName] [-head headNum] [-help]\n\n",
                    argv[0]);
            exit(0);
            }
        else
            {
            fprintf(stderr, "ERROR: found unknown argument '%s'.\n", argv[i]);
            fprintf(stderr, "       Ignoring.\n");
            }
        }

    return;
    }
