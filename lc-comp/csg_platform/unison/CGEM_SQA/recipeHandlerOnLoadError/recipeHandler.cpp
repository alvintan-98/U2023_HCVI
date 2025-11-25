#include "userInterface.h"

// The following includes are for signal handling.
#include <wait.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

// static const char* xml_trial = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><testerRecipe xmlns=\"urn:st-com:xsd.XTRF.V0150.Generic\"><testPrgmIdentifier><testPrgm><testPrgmCopierLoaderScript reloadStrategy=\"Attempt\" downloadStrategy=\"Attempt\"><selectionParameter name=\"TEST_PROGRAM_PATH\">ABC</selectionParameter><selectionParameter name=\"TEST_PROGRAM_FILE\">Time_Meas_complete.tar</selectionParameter><selectionParameter name=\"TEST_PROGRAM_NAME\">XYZ</selectionParameter><argumentParameter name=\"RcpFileSupport\">1</argumentParameter><argumentParameter name=\"Flow\">F1</argumentParameter><argumentParameter name=\"Salestype\">8AH61AATCX%U5</argumentParameter><argumentParameter name=\"Temperature\">130</argumentParameter><argumentParameter name=\"Product\">8AH61AATCX%U5</argumentParameter><argumentParameter name=\"Parallelism\">16</argumentParameter></testPrgmCopierLoaderScript></testPrgm></testPrgmIdentifier><STDF><STDFrecord recordName=\"MIR\"><STDFfields><STDFfield fieldName=\"LOT_ID\" required=\"strict\">CZ0020FWZZ</STDFfield><STDFfield fieldName=\"CMOD_COD\" required=\"strict\">T</STDFfield><STDFfield fieldName=\"FLOW_ID\" required=\"strict\">DD</STDFfield><STDFfield fieldName=\"DSGN_REV\" required=\"strict\">8AH61AATCX%U5</STDFfield><STDFfield fieldName=\"DATE_COD\" required=\"strict\">TraceCode123</STDFfield><STDFfield fieldName=\"OPER_FRQ\" required=\"strict\">TZPS-TEST-HOT</STDFfield><STDFfield fieldName=\"OPER_NAM\" required=\"strict\">111111 Gabrie</STDFfield><STDFfield fieldName=\"NODE_NAM\" required=\"strict\">MGUI-FT-1</STDFfield><STDFfield fieldName=\"PART_TYP\" required=\"strict\">8AH61AATCX%U5</STDFfield><STDFfield fieldName=\"ENG_ID\" required=\"strict\">V3945030</STDFfield><STDFfield fieldName=\"TST_TEMP\" required=\"strict\">130</STDFfield><STDFfield fieldName=\"FACIL_ID\" required=\"strict\">0959</STDFfield><STDFfield fieldName=\"FLOOR_ID\" required=\"strict\">MU1T</STDFfield><STDFfield fieldName=\"STAT_NUM\" required=\"strict\">0</STDFfield><STDFfield fieldName=\"PROC_ID\" required=\"strict\">FT</STDFfield><STDFfield fieldName=\"MODE_COD\" required=\"strict\">P</STDFfield><STDFfield fieldName=\"FAMLY_ID\" required=\"strict\">BBK3*VN66CE3</STDFfield></STDFfields></STDFrecord><STDFrecord recordName=\"SDR\"><STDFfields><STDFfield fieldName=\"HAND_TYP\" required=\"strict\">MT9308</STDFfield><STDFfield fieldName=\"CARD_ID\" required=\"strict\"></STDFfield></STDFfields></STDFrecord></STDF></testerRecipe>";
// static const char* xml_trial = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><testerRecipe xmlns=\"urn:st-com:xsd.XTRF.V0161.Generic\"><testPrgmIdentifier><testPrgm idx=\"0\"><testPrgmCopierLoaderScript reloadStrategy=\"attempt\" downloadStrategy=\"indifferent\" testPrgmCopierURI=\"\"><selectionParameter name=\"TEST_PROGRAM\">UP32EHQ311.eva</selectionParameter></testPrgmCopierLoaderScript></testPrgm></testPrgmIdentifier><STDF><STDFrecord recordName=\"MIR\"><STDFfields><STDFfield fieldName=\"MODE_COD\" required=\"strict\">P</STDFfield><STDFfield fieldName=\"CMOD_COD\" required=\"strict\">T</STDFfield><STDFfield fieldName=\"LOT_ID\" required=\"strict\">CZ0020FWZZ</STDFfield><STDFfield fieldName=\"PART_TYP\" required=\"strict\">MYLTXPARTTYPE%ST</STDFfield><STDFfield fieldName=\"SBLOT_ID\" required=\"strict\">1</STDFfield><STDFfield fieldName=\"OPER_NAM\" required=\"strict\">025292 CHEE-WEE TOO</STDFfield><STDFfield fieldName=\"PKG_TYP\" required=\"strict\">O7</STDFfield><STDFfield fieldName=\"FAMLY_ID\" required=\"strict\">PHO7*24021TA</STDFfield><STDFfield fieldName=\"DATE_COD\" required=\"strict\">GK5132CH</STDFfield><STDFfield fieldName=\"FACIL_ID\" required=\"strict\">0959</STDFfield><STDFfield fieldName=\"FLOOR_ID\" required=\"strict\">MU1T</STDFfield><STDFfield fieldName=\"PROC_ID\" required=\"strict\">FT</STDFfield><STDFfield fieldName=\"OPER_FRQ\" required=\"strict\">TZPS-TEST-HOT</STDFfield><STDFfield fieldName=\"FLOW_ID\" required=\"strict\">FT1</STDFfield><STDFfield fieldName=\"DSGN_REV\" required=\"strict\">8AH61AATCX%U5</STDFfield><STDFfield fieldName=\"ENG_ID\" required=\"strict\">V3945030</STDFfield></STDFfields></STDFrecord><STDFrecord recordName=\"SDR\"><STDFfields><STDFfield fieldName=\"HAND_TYP\" required=\"strict\">LTXHDLRTYP</STDFfield><STDFfield fieldName=\"HAND_ID\" required=\"strict\">HDLR-LTX-SAMPLEHD-001</STDFfield><STDFfield fieldName=\"LOAD_ID\" required=\"strict\">MYLTXLOADID</STDFfield></STDFfields></STDFrecord></STDF></testerRecipe>";




// orig from st static const char* xml_trial = "<?xml version=\"1.0\" encoding="UTF-8"?><testerRecipe xmlns=\"urn:st-com:xsd.XTRF.V0161.Generic\"><testPrgmIdentifier><testPrgm idx=\"0\"><testPrgmCopierLoaderScript reloadStrategy=\"force\" downloadStrategy=\"force\" testPrgmCopierURI=\"\"><selectionParameter name="TEST_PROGRAM">UP32EHQ311.eva</selectionParameter></testPrgmCopierLoaderScript></testPrgm></testPrgmIdentifier><STDF><STDFrecord recordName=\"MIR\"><STDFfields><STDFfield fieldName="MODE_COD" required="strict">P</STDFfield><STDFfield fieldName="CMOD_COD" required="strict">T</STDFfield><STDFfield fieldName="LOT_ID" required="strict">CZ0020FWZZ</STDFfield><STDFfield fieldName="PART_TYP" required="strict">MYLTXPARTTYPE%ST</STDFfield><STDFfield fieldName="SBLOT_ID" required="strict">1</STDFfield><STDFfield fieldName="OPER_NAM" required="strict">025292 CHEE-WEE TOO</STDFfield><STDFfield fieldName="PKG_TYP" required="strict">O7</STDFfield><STDFfield fieldName="FAMLY_ID" required="strict">PHO7*24021TA</STDFfield><STDFfield fieldName="DATE_COD" required="strict">GK5132CH</STDFfield><STDFfield fieldName="FACIL_ID" required="strict">0959</STDFfield><STDFfield fieldName="FLOOR_ID" required="strict">MU1T</STDFfield><STDFfield fieldName="PROC_ID" required="strict">FT</STDFfield><STDFfield fieldName="OPER_FRQ" required="strict">TZPS-TEST-HOT</STDFfield><STDFfield fieldName="FLOW_ID" required="strict">FT1</STDFfield><STDFfield fieldName="DSGN_REV" required="strict">8AH61AATCX%U5</STDFfield><STDFfield fieldName="ENG_ID" required="strict">V3945030</STDFfield></STDFfields></STDFrecord><STDFrecord recordName="SDR"><STDFfields><STDFfield fieldName="HAND_TYP" required="strict">LTXHDLRTYP</STDFfield><STDFfield fieldName="HAND_ID" required="strict">HDLR-LTX-SAMPLEHD-001</STDFfield><STDFfield fieldName="LOAD_ID" required="strict">MYLTXLOADID</STDFfield></STDFfields></STDFrecord></STDF></testerRecipe>";

int main (int argc, char *argv[], char *envp[]);
int mainEvxaUserLoop(CuserEvxaInterface& evxaTester);

/***********************************************************************
childSigCatcher is the function that gets called for SIGCHLD signal
handling.  The function gets the signal, sets a flag and returns to
main program.
Used to cleanup pset defunct child process.
***********************************************************************/

void childSigCatcher(int the_sig)
{
    int status, childId;
    while ( (childId = waitpid (-1, &status, WNOHANG )) > 0 ) {
	//      fprintf(stderr, "childId: %d\n", childId);
    }	
}

//////////////////////////////////////////////////////////////////////////////////////

int main (int argc, char *argv[], char *envp[])
{
 	// setup signal to capture children proceeses terminating.
	signal(SIGCHLD, childSigCatcher);
	signal(SIGPIPE, SIG_IGN);

       CuserEvxaInterface l_evxaDemo(argc, argv, envp);

	if (!l_evxaDemo.args().haveTesterName()) {
		std::string str("");
		if (!l_evxaDemo.getEnvVar("LTX_TESTER", str)) {
			str = "sim";
			uid_t uid = getuid();
			struct passwd *passwd_info = getpwuid(uid);
			if (NULL != passwd_info) {
				str = passwd_info->pw_name;
				str += "_sim";
			}
		}
		l_evxaDemo.args().testerName(str);
	}

	if (!l_evxaDemo.args().debug()) {
		std::string str("");
		if (l_evxaDemo.getEnvVar("LTX_EVXA_DEMO_DEBUG", str)) l_evxaDemo.args().debug(true);
	}

#if 0
	fprintf(stdout, "Calling system cmd for testscript\n");
	system("/u/jpanopul/RELEASE/ST_SECS_GEM/launch/testscript.sh");
	fprintf(stdout, "Done with system\n");
#endif

	l_evxaDemo.parseRecipeHandlerConfigurationFile();
	l_evxaDemo.printConfigParams();
	if (l_evxaDemo.checkConfigParams() == false)
	    return 0;


	long retStatus = 0;

	if (l_evxaDemo.args().isSet("help")) {
		l_evxaDemo.args().displayHelp(std::cout);
        } else if (l_evxaDemo.args().isSet("version")) {
             std::cout << EVXA_DEMO_VERSION << std::endl;
	} else {
            retStatus = mainEvxaUserLoop(l_evxaDemo);
        }

	return retStatus;
}

//////////////////////////////////////////////////////////////////////////////////////

bool setupRegisterCommands(CuserEvxaInterface& evxaTester)
{
    int arr_size = 2;
    EVX_NOTIFY_COMMANDS cmds[2];
    cmds[0] = EVX_CMD_RECIPE_DECODE_AVAILABLE;
    cmds[1] = EVX_CMD_RECIPE_DECODE;
    evxaTester.registerCommandNotification(arr_size, cmds);
    return true;
}

//////////////////////////////////////////////////////////////////////////////////////

int mainEvxaUserLoop(CuserEvxaInterface& evxaTester)
{
    int retVal = 0;

    try
    {
	// Just stay in here forever  Need to ctl-c to exit.
	while (1) {
	    fprintf(stderr, "Waiting for tester to startup\n");
	    // Wait for the tester to startup.
	    while (!evxaTester.connectToTester()) {
		_SLEEP_MSEC_(1000);
	    }

	    // Wait for restart_tester to finish.
	    while (!evxaTester.activeTester()) 
		_SLEEP_MSEC_(200); // get past restart tester

	    // Setup Command Notifications
	    setupRegisterCommands(evxaTester);


	    // DEBUG XML ONLY.
	    // Comment out when using with HOST.
	   // evxaTester.RecipeDecode(xml_trial); // allan commented for debugging purpose

	    // Stay in this loop while the tester is running.
	    fprintf(stderr, "Tester is running\n");
	    evxaTester.setTesterRestart(false); // explicitly set this to false
	    while (!evxaTester.isTesterRestart())
	    {
		_SLEEP_MSEC_(500); // never ending loop just to watch messages come through the interface.
	    }
	    fprintf(stderr, "Tester is done running\n");
	    evxaTester.shutdownTester();
	}
    }
    catch (...)
    {
        retVal = 1;
    }

    return retVal;
}

