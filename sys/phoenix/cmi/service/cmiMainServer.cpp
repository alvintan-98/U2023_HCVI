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
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "cap/worker/capconnect/SysMutex.h"
#include "cap/worker/server/CapServer.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/instrument/InstrumentId.h"
#include "testerbus/manager/InstrumentTable.h"
#include <sys/stat.h>
#include <filesystem>
#include <fcntl.h>

using namespace LTXC;
using CmiCdb::CmiService;

namespace fs = std::filesystem;

namespace {

    void waitOnStart() {
        // We'll hang here waiting for a debugger to connect
        // that can reset the value of wait_on_start to 0.

        bool wait_on_start = 0;

        if (getenv("CMISERVER_WAIT_ON_START") != NULL)
            wait_on_start = true;

        while (wait_on_start) {
            fprintf(stderr, "CMISERVER_WAIT_ON_START in process %d file %s line %d\n", getpid(), __FILE__, __LINE__);
            fflush(stderr);
            sleep(15);
        }
    }

    void parseArgsForServer(int argc, char*argv[]) {
        for (int i = 1; i < argc; i++) {
            char c, *cptr = argv[i];
            if ((c = *cptr++) != '-') continue;

            std::string token;
            while (((c = *cptr++) != 0) && (c != '='))
                token += tolower(c);	// Force input tokens to lowercase.

            if (token == "numinstance") {
                int numI(-1);
                if (c == '=')        numI = atoi(cptr);
                else if (i+1 < argc) numI = atoi(argv[i+1]);
                if (numI > 0)
                    Cosmos::SysMutex::Lock::WaitForSingleExecute::setNumExpectedPlayers(numI);
            }
        }
    }

    void printId(std::ostream &ostr, const std::string &cname, int slot, const Core::InstrumentId &id) {
        if (id.partNum().empty()) return;
        ostr<<" "<<std::left<<std::setw(10)<<cname
            <<std::right<<std::setw(4)<<slot
            <<" "<<std::left<<std::setw(30)<<id.getFullName()
            <<" "<<std::setw(8)<<id.partNum()
            <<" "<<std::setw(2)<<id.variationId()
            <<" "<<std::setw(2)<<id.revisionId();
        if (atoi(id.serialNum().c_str()) != 0)
            ostr<<" "<<std::right<<std::setw(12)<<id.serialNum();
        ostr<<std::endl;
    }

    void writeConfigFile(fs::path &cfgFile) {
        fs::path usrDat = fs::path(Cosmos::FileUtil::getSessionRootPath()) / "user_data";
        fs::path cfgFil = usrDat / "utl_iu_data";
        mkdir(usrDat.c_str(), S_IRWXU | S_IRWXG | S_IRWXO);
        chmod(usrDat.c_str(), S_IRWXU | S_IRWXG | S_IRWXO);

        Cosmos::Silo &silo(Core::TesterBus::InstrConfigurator::getSilo());
        Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());

        std::ofstream cfgOstr(cfgFil.c_str(), std::ios_base::trunc); // Open and truncate current file.
        if (iTbl.getAllSlots().any()) {
            cfgOstr<<"  Crate    Slot   Board Name                    FRU           Serial Number\n"
                   <<"==========================================================================="
                   <<std::endl;
            for(Cosmos::Silo::Map::const_iterator itr(silo.begin()); itr != silo.end(); ++itr) {
                Core::TesterBus::InstrConfigurator *const configurator(static_cast<Core::TesterBus::InstrConfigurator *>(itr->second));
                if (configurator->name() == "RACK") {
                    // Rack instruments print twice, first with there rack ID.
                    const Core::TesterBus::UserSystemTranslator &rackT(configurator->getUserSystemTranslator());
                    for(Cosmos::BitMask::iterator sItr(configurator->getManagedSlots().begin()); !sItr.atEnd(); ++sItr) {
                        Core::InstrumentBase *iBase(iTbl.getInstrBase(*sItr));
                        if (iBase)
                            printId(cfgOstr, "Rack", rackT.system2userSlot(*sItr), iBase->getId());
                    }
                    break; // Found Rack configurator no need to look any more.
                }
            }

            for(Cosmos::BitMask::iterator sItr(iTbl.getAllSlots().begin()); !sItr.atEnd(); ++sItr) {
                if (*sItr >= 240) break; // Skip loadboard area for iu_data config.
                Core::InstrumentBase *iBase(iTbl.getInstrBase(*sItr));
                if (iBase)
                    printId(cfgOstr, "Testhead", *sItr, iBase->getId());
            }
        }
        cfgOstr.close(); // Close and update permissions for full access.
        chmod(cfgFil.c_str(), S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);
    }
}
        
int main(int argc, char*argv[])
{
    waitOnStart();
    Cosmos::CpuTickTime stag;
    Cosmos::BaseException::defineProductName("UNISON"); // Startup Cap as a WorldSrvr (FullSystemHWSvr) for this tester.
    Cosmos::CapServer::Startup(Cosmos::CapServer::ShrSysSrv);
    Cosmos::CpuTickTime tag1;
    std::string sessAddr(Cosmos::CapConnect::RootNavigator::getSessionAddress()); // get session address
    Cosmos::CpuTickTime tag2;
	// SegV handler in cosmlib threadtagger for all processes.
	std::string fname(CmiService::getCmiLogPath());
	std::cout<<"cmiServer: Opening logFile: "<<fname<<std::endl;

	// Create new logFile and tee with cout.  Use a heap object that is 
	//  not destroyed to capture all data to end of process.
	//  SystemOS assures all open files are closed at end of process.
    CmiService::tcCoutBuffer *teeLog(CmiService::getTeeLog(fname));
    Cosmos::CpuTickTime tag3;
    try {
		LTXC::CmiCdb::CmiService test(argc, argv, *teeLog);
        std::string curTime;
        Cosmos::CpuTickTime tag4;
    {
            fs::path portsDir = fs::path(Cosmos::FileUtil::getSessionRootPath()) / "ports";
            fs::path cmiPort = portsDir / "cmiServer";

            mkdir(portsDir.c_str(), S_IRWXU | S_IRWXG | S_IRWXO);
            chmod(portsDir.c_str(), S_IRWXU | S_IRWXG | S_IRWXO);
            std::ofstream cmiPortOstr(cmiPort.c_str(), std::ios_base::trunc);
            cmiPortOstr << sessAddr << std::endl;
            cmiPortOstr.close();

            chmod(cmiPort.c_str(), S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);

            time_t tval(time(0));
            char tbuf[32];
            ctime_r(&tval, tbuf);
            tbuf[sizeof(tbuf)-1] = 0;
            tbuf[strlen(tbuf)-1]=0;		// Remove trailing \n
            curTime = tbuf;
        }
        Cosmos::CpuTickTime etag;
        std::cout <<"CmiServer: Starting bootProcess: Startup="<<Cosmos::SecondsValue(etag.time(stag))
                  <<", CapSetup="<<Cosmos::SecondsValue(tag1.time(stag))
                  <<", Step2="<<Cosmos::SecondsValue(tag2.time(tag1))
                  <<", Step3="<<Cosmos::SecondsValue(tag3.time(tag2))
                  <<", Step4="<<Cosmos::SecondsValue(tag4.time(tag3))
                  <<", Step5="<<Cosmos::SecondsValue(etag.time(tag4))
                  <<", currTime="<<curTime
                  <<std::endl;
        parseArgsForServer(argc,argv);
        test.parseConfigFile(argc, argv);
		test.bootTP();

        fs::path cfgFile = fs::path(Cosmos::FileUtil::getSessionRootPath()) / "user_data" / "utl_iu_data";
        writeConfigFile(cfgFile);
        
        std::cout <<"CmiServer: SessionAddress: "<<sessAddr
                  <<std::hex<<", serverMode=0x"<<Cosmos::CapServer::getServerMode()
                  <<std::dec<<std::endl;
        Cosmos::CapServer::waitForAbort();
		return 0;
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "BaseException caught in cmiServer:" << std::endl;
		std::cout << err.what() << std::endl;
	}
	catch (std::exception &err) {
		std::cout << "std::exception caught in cmiServer:" << std::endl;
		std::cout << err.what() << std::endl;
	}
	catch (...) {
		std::cout << "Unknown exception caught in cmiServer" << std::endl;
	}
    Cosmos::BaseException::clearException();
	teeLog->getLogFile()<<std::endl; // Force file output even if crash.

	return -1;
}

//-----------------------------------------------------------------------------
