/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  cmiService -Main program.
 *
*/
#include "cmiService.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cap/worker/server/CapServer.h"

using namespace LTXC;
using CmiCdb::CmiService;

static void waitOnStart()
{
    // We'll hang here waiting for a debugger to connect
    // that can reset the value of wait_on_start to 0.

    bool wait_on_start = 0;

    if (getenv("CMISERVER_WAIT_ON_START") != NULL)
        wait_on_start = true;

    while (wait_on_start)
    {
        fprintf(stderr, "CMISERVER_WAIT_ON_START in process %d file %s line %d\n", getpid(), __FILE__, __LINE__);
        fflush(stderr);
        sleep(15);
    }
}

int main(int argc, char*argv[])
{
    waitOnStart();
    std::cout<<"Started as cmiService: "<<Cosmos::ProcessInfo::getProcessName()<<std::endl;

	Cosmos::BaseException::defineProductName("UNISON");

	// SegV handler in cosmlib threadtagger for all processes.

	std::string fname(CmiService::getCmiLogPath());
	std::cout<<"cmiService: Opening logFile: "<<fname<<std::endl;
	
	// Create new logFile and tee with cout.  Use a heap object that is 
	//  not destroyed to capture all data to end of process.
	//  SystemOS assures all open files are closed at end of process.
    CmiService::tcCoutBuffer *teeLog(CmiService::getTeeLog(fname));

	try {
		CmiService test(argc, argv, *teeLog);

        test.parseConfigFile(argc, argv);
		test.bootTP();

		if (test.isServerMode()) {
			std::cout << "Waiting on CAP, port["<<Cosmos::CapServer::getListenPort()<<"]" << std::endl;
			Cosmos::CapServer::waitForAbort();
		}
		return 0;
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "BaseException caught in cmiService:" << std::endl;
		std::cout << err.what() << std::endl;
	}
	catch (std::exception &err) {
		std::cout << "std::exception caught in cmiService:" << std::endl;
		std::cout << err.what() << std::endl;
	}
	catch (...) {
		std::cout << "Unknown exception caught in cmiService" << std::endl;
	}
    Cosmos::BaseException::clearException();
	teeLog->getLogFile()<<std::endl; // Force file output even if crash.

	return -1;
}

//-----------------------------------------------------------------------------
