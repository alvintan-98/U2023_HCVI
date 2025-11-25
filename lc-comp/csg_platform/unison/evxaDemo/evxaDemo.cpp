#include "userInterface.h"

// The following includes are for signal handling.
#include <wait.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>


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
        evxaTester.connectToTester(evxaTester.args().startTester());

        while (!evxaTester.activeTester()) 
            _SLEEP_MSEC_(100); // get past restart tester

        while (!evxaTester.isTesterRestart()) 
        {
            _SLEEP_MSEC_(300); // never ending loop just to watch messages come through the interface.
        }
    }
    catch (...)
    {
        retVal = 1;
    }

    return retVal;
}
