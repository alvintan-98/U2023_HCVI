/*************************************************************************\
* (c) Copyright 2010-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "cmiService.h" // First include to assure can compile standalone.
#include "cap/worker/server/CapServer.h"
#include "cap/worker/capconnect/BusyTracker.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include <vector>
#include <string>
#include <algorithm>
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/BusManager.h"
#include "UnisonRelease.h"
#include "CmiCapDriver.h"
#include "CmiRevInfo.h"
#include "ParseConfigFile.h"
#include "uxi/UxiIf.h"
#include <boost/filesystem.hpp>

#include <pwd.h> // getpwuid
#include <unistd.h> // getuid
#include <fcntl.h> // R_OK

//idrivers/config
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"

#include <signal.h>
#include <errno.h>

using namespace LTXC;
using CmiCdb::CmiService;

namespace fs = ::boost::filesystem;

namespace {
	class MainInit { 
	public: 
		MainInit() {}
		~MainInit() {
			std::cout<<"cmiService.cpp unloaded"<<std::endl;
		}
	private:
		MainInit(const MainInit&);
		MainInit &operator=(const MainInit&);
	};
	//MainInit _dumpIt;

    class CmiNoProbeFlag : public Core::HWContext::Memory {
    public:
        static const char *flagName() { return "cmiHwNoProbe"; } // Matches lookup in Core;:Instrument::probeConfig method.
        CmiNoProbeFlag():Memory(flagName()) {}
        ~CmiNoProbeFlag() {}
        CmiNoProbeFlag(const CmiNoProbeFlag&) = delete; // No copies
        CmiNoProbeFlag &operator=(const CmiNoProbeFlag&) = delete; // No assignment
    };

    static std::string cmiLogName; // SPR 167111. Only increment the log file number upon first invocation
    static std::string cmiSummaryLast; // SPR 188035.
    static std::string cmiSummaryName;
	enum { cmiLogFileLimit = 20 
	};
	const std::string &myGetCmiLogPath() {
        if (cmiLogName.empty()) { // Only increment log file name if this is the first time being called
            std::string logDir("/opt/ltx_nic/log");
            if (!Cosmos::FileUtil::fileExists(logDir)) logDir = "/tmp";

            Cosmos::DirectoryTree dirList(logDir);
            // Use cmilog as suffix to differentiate the type to be exclusive for cmi.
            dirList.searchAndFillTree("cmilog","",false); // Only scan once for cmiService and cmiChanges files.

            { // Look for cmiLog files.
                Cosmos::DirectoryTree::FileRevisionList flist;
                dirList.findFiles("cmiService","cmilog",flist);
                if (flist.empty()) 
                    cmiLogName = logDir+"/cmiService.1.cmilog";
                else {
                    std::stringstream sstr;
                    sstr<<logDir<<"/cmiService."<<flist[0].numericId()+1<<".cmilog";

                    while(flist.size() > cmiLogFileLimit) { // Delete old log files.
                        Cosmos::FileUtil::deleteFile(flist.back().fullPath());
                        flist.pop_back();
                    }
                    cmiLogName = sstr.str();
                }
            }
            { // Look for cmiChanges files.
                Cosmos::DirectoryTree::FileRevisionList flist;
                dirList.findFiles("cmiChanges","cmilog",flist);
                if (flist.empty()) 
                    cmiSummaryName = logDir+"/cmiChanges.1.cmilog";
                else {
                    std::stringstream sstr;
                    sstr<<logDir<<"/cmiChanges."<<flist[0].numericId()+1<<".cmilog";
                    
                    while(flist.size() > cmiLogFileLimit) { // Delete old log files.
                        Cosmos::FileUtil::deleteFile(flist.back().fullPath());
                        flist.pop_back();
                    }

                    // Read last summary to compare with current summary, skipping 1st date Line
                    std::ifstream sumfile(flist[0].fullPath());
                    while(sumfile) 
                        if (sumfile.get() == '\n')
                            break; // Throw-out first line (DateLine will always be different).
                    while(sumfile) {
                        char c(sumfile.get());
                        if (std::isprint(c) || (c == '\n')) cmiSummaryLast+= c;
                    }
                    cmiSummaryName = sstr.str();
                }
            }
        }
        return cmiLogName;
	}

	class TeeOutput : public CmiService::tcCoutBuffer {

		Cosmos::Mutex _accessMutex; // Always protect accesses with a mutex
		std::ofstream _logFile;
		std::streambuf *_coutBuf; // For original cout stream.
		std::streambuf *_fileBuf; // For logFile stream.

		enum {BUFFER_SIZE = 1024};
		char _pbuffer[BUFFER_SIZE];

		typedef std::vector<std::string *> stringList;
		stringList capBufferList; // List of string buffers to duplicate the std::cout to

	public:
		TeeOutput(const std::string &logName):
			_accessMutex(__FILE__),
			_logFile(logName.c_str()),
			_coutBuf(std::cout.rdbuf()),
			_fileBuf(_logFile.rdbuf()) {
			// Tell our parent (the std::streambuf) about our "put"
			// buffer. The put buffer, for some reason the interface
			// does not need to be told the current location within the buffer,
			// it always assumes that it is at the start of the buffer.
			setp(_pbuffer, &_pbuffer[BUFFER_SIZE]);
			std::cout.rdbuf(this); // Then assign ourself to cout to takeover the output process.
		}

		~TeeOutput() {
			std::cout.rdbuf(_coutBuf); // Restore cout output buffer.
		}

		std::ostream &getLogFile() {
			return _logFile;
		}

		//-----------------------------------------------------------------------------
		//! Implements the overflow() interface required by our parent (std::streambuf) class.
		/*! This method is called whenever the "put" buffer has filled up and needs to
		  be emptied. It is emptied by writing the entire contents of the buffer to
		  the two streams.

		  \param c the character to insert into the buffer after it has been emptied.
		  \return the character that was passed in to us, or EOF if there was any
		  write failure.
		*/
		int overflow(int c) {
			Cosmos::Mutex::Lock csLock(_accessMutex);
			_coutBuf -> sputn(_pbuffer,BUFFER_SIZE); // Output to the standard output
			_fileBuf -> sputn(_pbuffer,BUFFER_SIZE); // Output to the logfile output
			for(unsigned i(0); i<capBufferList.size(); ++i)
				capBufferList[i]->append(_pbuffer, BUFFER_SIZE);

			if (c != std::char_traits<char>::eof()) {
				// Reset the buffer and insert the character at the start
				// (hence call setp with &_pbuffer[1] not &_pbuffer[0].
				_pbuffer[0] = c;
				setp(&_pbuffer[1], &_pbuffer[BUFFER_SIZE]);
			}
			return (c);
		}

		//-----------------------------------------------------------------------------
		//! Implements the sync() interface required by our parent (std::streambuf) class.
		/*! This method is called whenever the parent class decides that the buffer
		  should be written immediately. This will happen if the user explictly calls
		  the IOStream's flush() method or if they write an endl to the stream.
		  \return zero if everything was successful, or EOF if there was any write
		  failure.

		  \todo
		  Handle EINTR for all reads and writes.
		*/
		int sync() {
			Cosmos::Mutex::Lock csLock(_accessMutex);
			_lclSync();
			return (0);
		}

		void _lclSync() {
			int len = pptr() - _pbuffer;
			//	char *ptr = _pbuffer;

			// Make sure we have something to flush out.
			if (len > 0) {
				_coutBuf -> sputn(_pbuffer,len); // Output to the standard output
				_fileBuf -> sputn(_pbuffer,len); // Output to the logfile output
				for(unsigned i(0); i<capBufferList.size(); ++i)
					capBufferList[i]->append(_pbuffer,len);
			}
			// Reset the buffer back to the start.
			setp(_pbuffer, &_pbuffer[BUFFER_SIZE]);
		}

		std::streamsize xsputn(const tcCoutBuffer::char_type* sptr, std::streamsize nchars) {
			Cosmos::Mutex::Lock csLock(_accessMutex);
			for(std::streamsize coffs(0); coffs < nchars; ) {
				std::streamsize tomove(nchars - coffs); // amount left to move.
				int spaceavail = epptr() - pptr();
				if (tomove > spaceavail) tomove = spaceavail;
				memcpy(pptr(), &sptr[coffs], tomove);
				pbump(tomove);
				coffs += tomove;
				if (coffs < nchars)
					_lclSync();
			}
			return nchars;
		}

		//-----------------------------------------------------------------------------
		//! Gets the accumlated contents for sending back through CAP
		//  Clears the buffer after copying it
		void getBuffer(std::string *refStr, std::string &sVal) {
			Cosmos::Mutex::Lock csLock(_accessMutex);
			for(unsigned i(0); i<capBufferList.size(); ++i)
				if (capBufferList[i] == refStr) {
					sVal = *(capBufferList[i]);
					capBufferList[i]->clear();
					return;
				}
		}

		//-----------------------------------------------------------------------------
		//! Adds a string buffer to the list of ones to duplicate std::cout
		void addBuffer(std::string *aStr) {
			Cosmos::Mutex::Lock csLock(_accessMutex);
			for(unsigned i(0); i<capBufferList.size(); ++i)
				if (capBufferList[i] == aStr)
					return;
			capBufferList.push_back(aStr);
		}

		//-----------------------------------------------------------------------------
		//! Removes a string buffer from the list of ones to duplicate std::cout
		void delBuffer(std::string *aStr) {
			Cosmos::Mutex::Lock csLock(_accessMutex);
			for(stringList::iterator itr(capBufferList.begin()), etr(capBufferList.end()); itr != etr; itr++)
				if ((*itr) == aStr) {
					capBufferList.erase(itr);
					return;
				}
		}

	private: // Disallow copies of any kind.
		TeeOutput(const TeeOutput&);
		TeeOutput &operator=(const TeeOutput&);
	};

	//-----------------------------------------------------------------------------
    class UserQuery {
        class QueryCB : public LTXC::Uxi::ErrorCallbackServant {
        public:
            QueryCB() {}
            virtual void Message(LTXC::Uxi::TimestampData&&, LTXC::Uxi::ErrorSeverity,
                                 std::string&&, std::vector<LTXC::Uxi::ErrorButton>&&,
                                 int32_t SequenceNumber, int32_t) override {
            }
            virtual void Response(LTXC::Uxi::TimestampData&&, LTXC::Uxi::ErrorButton button,
                                  int32_t SequenceNumber, int32_t) override {
                std::lock_guard lock(mutex);
                sequenceButton.emplace(SequenceNumber,button);
            }
            bool receivedResponse(int32_t sequenceNumber, LTXC::Uxi::ErrorButton &pressedButton) {
                std::lock_guard lock(mutex);
                auto fitr(sequenceButton.find(sequenceNumber));
                if (fitr != sequenceButton.end()) {
                    pressedButton = fitr->second;
                    return true;
                }
                pressedButton = LTXC::Uxi::ErrorButton::No;
                return false;
            }
            std::map<int32_t,LTXC::Uxi::ErrorButton> sequenceButton;
            std::mutex        mutex;
        };

        std::vector<LTXC::Uxi::ErrorButton> _okButtonList;
        std::vector<LTXC::Uxi::ErrorButton> _ynButtonList;
        std::shared_ptr<QueryCB> _queryCb;
        LTXC::Uipc::RemoteServer *_hostServer;
        LTXC::Uipc::LocalServer *_localServer;
        LTXC::Uxi::ErrorPublisher *_errPub;
        bool _goodStartup;

        UserQuery():
            _hostServer(0), _localServer(0), _errPub(0), _goodStartup(false) {
            _okButtonList.push_back(LTXC::Uxi::ErrorButton::Ok);
            _ynButtonList.push_back(LTXC::Uxi::ErrorButton::Yes);
            _ynButtonList.push_back(LTXC::Uxi::ErrorButton::No);
            try {
                _hostServer = new LTXC::Uipc::RemoteServer(Cosmos::ProcessInfo::getTesterName(), "UxiHostSession");
                _errPub = new LTXC::Uxi::ErrorPublisher(*_hostServer, "ErrorPublisher"); 
                _localServer = new LTXC::Uipc::LocalServer; // create local server to serve the error callback
                _queryCb = std::make_shared<QueryCB>(); // create query callback object
                _localServer->serve(_queryCb, "ErrorCallback"); // serve the callback object
                _errPub->Subscribe(*_queryCb); // subscribe to notifications from the error publisher
                _goodStartup = true;
            }
            catch (const std::exception& e) {
                std::cout<<"cmiServer::Error setting up UxiErrorPublisher, tester="
                         <<Cosmos::ProcessInfo::getTesterName()
                         <<", error="<<e.what()
                         <<std::endl;
            }
        }
        const std::vector<LTXC::Uxi::ErrorButton> &getButtons(bool yesNo) {
            return yesNo ? _ynButtonList : _okButtonList;
        }
    public:
        static UserQuery &get() {
            static UserQuery *self(new UserQuery); // Compiler assures one-time thread safe instantiation.
            return *self;
        }

        bool postMessage(const std::string& message, const std::string &title, bool &yesNo, bool noWait) { 
            if (!_goodStartup) return false;
            try { // send message to the error publisher
                int queryId = _errPub->SendMessage(LTXC::Uxi::ErrorSeverity::Question, message, getButtons(yesNo));
                LTXC::Uxi::ErrorButton buttonPressed(LTXC::Uxi::ErrorButton::Ok);
                if (!noWait)
                    while (!_queryCb->receivedResponse(queryId, buttonPressed)) // wait for the response
                        std::this_thread::sleep_for(std::chrono::milliseconds(100));
                yesNo = (buttonPressed == LTXC::Uxi::ErrorButton::Yes);
                return true;
            }
            catch (const std::exception& e) {
                std::cout<<"cmiServer::Error with Uxi ErrorMessage query, message="<<message
                         <<", error="<<e.what()
                         <<std::endl;
                _goodStartup = false; // Set so not used again in this process-session.
            }
            return false;
        }

        enum { CmiError = 0x4, CpuReboot =2, NotSafeLbrd = 1 };
        static bool forceDebugQuery(unsigned flgs) {
            static int dbgFlgs(Cosmos::EnvAccess::getInt("CMI_FORCE_QUERY_MESSAGE",0));
            return dbgFlgs & flgs;
        }
    };
    //-----------------------------------------------------------------------------
	//-----------------------------------------------------------------------------
	// parse user/unison_config and fill in list of instruments for simulation
	std::string _findConfigFile(int argc, char*argv[], bool realMode) {
		// parse option -t <string>
		int idx(argc);
		while (--idx && strcmp(argv[idx], "-t")) ;
		std::string configFilename((idx > 0) ? argv[++idx] : "");
		if (configFilename.empty()) {
            if (realMode) configFilename = "/opt/ltx_nic/pwrup/unison_config";
			else configFilename = "./unison_config";
			if (!Cosmos::FileUtil::canAccessFile(configFilename, false)) {
                if (!realMode) // Most systems do not need a config (hint) file.
                    std::cout << "No unison_config file parsed." << std::endl;
				return "";
			}
		}
		else if (!Cosmos::FileUtil::canAccessFile(configFilename, false)) {
			// not a filename: try to read from simulator
			char buf_passw[1024];
			int rc;
			struct passwd password;
			struct passwd *pw;

			rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pw);

			if (pw != NULL)
					errno = rc;
			std::string const homeDir(pw->pw_dir);
			configFilename = homeDir + "/synchro_sim/" + configFilename + "/pwrup/unison_config";
		}
		if (!Cosmos::FileUtil::canAccessFile(configFilename, false)) {
			std::cout << "Error: cannot access file " << configFilename << std::endl;
			exit(-1);
		}

		std::ifstream configFile(configFilename.c_str());
		if (!configFile) {
			std::cout << "Error opening file: " << configFilename << std::endl;
			exit(-1);
		}
		return configFilename;
	}

	class blockSig {
		sigset_t _oldSet;
	public:
		blockSig() {
			sigset_t blkSet;
			sigemptyset(&blkSet);
			sigaddset(&blkSet, SIGHUP);
			sigaddset(&blkSet, SIGINT);
			sigaddset(&blkSet, SIGTERM);
			sigprocmask(SIG_BLOCK, &blkSet, &_oldSet);
		}
		~blockSig() {
			sigprocmask(SIG_SETMASK, &_oldSet, NULL);
		}
	private: // Disallow copies of any kind.
		blockSig(const blockSig&);
		blockSig &operator=(const blockSig&);
	};

	void printRFConfig(std::ostream &ost, Cosmos::CapArea::Pointer &cap) {
        try {
            int numBricks;
            cap->cacheS("HWContext.Resource", "RF_CONTROL_BRICK");
            cap->getI("CAP.TesterBus.Resource.NumItems", numBricks);
            if (numBricks > 0) {
                std::string rfCfg;
                cap->cacheB("CAP.RFSystem.Config.Display", 1);
                cap->getS("CAP.RFSystem.Config.Display", rfCfg);            
                ost<<std::endl<<"RFSystem::"<<rfCfg<<std::endl;
            }
        }
        catch(...) {
        }
        Cosmos::BaseException::clearException();        
    }

    const std::string _emptyStr;
    bool cdbError(false);
    bool isServer(true);
}

bool CmiService::_insertXmlFile(const Cosmos::PooledString &fname) 
{
	for(NameList::const_iterator itr(_xmlFileList.begin()),
			 etr(_xmlFileList.end()); itr != etr; ++itr) {
		if (*itr == fname) return false;
	}
	_xmlFileList.push_back(fname); // Unique value, put it in the list
	return true;
}

std::vector<std::string> CmiService::getCommonCdbDepends(std::string root)
{
    std::vector<std::string> filePaths;
    std::string fileName = "CdbInstrumentDepends.xml";
    fs::path fpgaRoot(root);
    if(fs::exists(fpgaRoot) && fs::is_directory(fpgaRoot))
    {
        fs::recursive_directory_iterator it(fpgaRoot);
        fs::recursive_directory_iterator endit;
        
        while(it != endit)
        {
            if(fs::is_regular_file(*it) && it->path().filename() == fileName)
            {
                filePaths.push_back(it->path().string());
            }
            ++it;
        }
    }
    return filePaths;  
}

//--------------------------------------------------------------------------------------------
const std::string &CmiService::getCmiLogPath()
{
    return myGetCmiLogPath();
}

CmiService::tcCoutBuffer *CmiService::getTeeLog(const std::string &fname)
{
    return new TeeOutput(fname.c_str());
}

bool CmiService::doUserQuery(const std::string& message, const std::string &title, bool yesNo, bool noWait)
{
    if (Cosmos::CapServer::getServerMode() == Cosmos::CapServer::ShrSysSrv)
        if (UserQuery::get().postMessage(message, title, yesNo, noWait)) // cmiServer process, have Uxi query user.
            return yesNo; // postMessage updates yesNo for question querys as yes answer == true.
            
    std::string query("zenity "); // Use local CPU zenity interface on local console window.
    query += yesNo ? "--question " : "--info ";
    query += "--text=\""+message+"\" --title=\""+title+"\"";
    if (noWait) query += "&"; // Set to background so we do not wait.
    return (system(query.c_str()) == 0);
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
CmiService::CmiService(int argc, char *argv[], CmiService::tcCoutBuffer &tbuf):
	_myFactory(0), displayAll(false), loadFpgas(true), serverMode(false), regDrivers(false),
	forceReload(false), noHwProbe(false), busInit(false), _teeLog(tbuf), _disableFpgaDlg(false)
{
	bool error = false;
	try {
		error = processInput(argc, argv);
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "Err caught in processing Input args" << std::endl;
		std::cout << err.what() << std::endl;
		error = 1;
	}
    Cosmos::BaseException::clearException();
	if (error)
		printHelp();

	ParseConfigFile cfgFile("/opt/ltx/site/options.cfg");
	_disableFpgaDlg = cfgFile.getBool("user_controls", "disable_firmware_update_dialog", false);
	_overrideFpgaDlg = cfgFile.getBool("user_controls", "override_dut_unsafe_firmware_update_dialog", false);
}

CmiService::~CmiService() {
	InstrRevisionInfo::clearList();
}

bool CmiService::processInput(int argc, char *argv[])
{
	_xmlFileList.clear();
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if (((c = *cptr++) != '-') && (c != '?')) {
			_insertXmlFile(Cosmos::PooledString(argv[i]));
			continue;
		}
		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
		else if (token == "session") {
			unsigned int id(atoi(cptr));
			if (id != 0) Cosmos::FileUtil::setSessionId(id);
			else         Cosmos::FileUtil::setSessionName(cptr);
		}
		else if (token == "dbgpause") {
			static int wakeUp = 0;
			while (!wakeUp) 
				sleep(5);
		}
		else if (token == "displayall")     displayAll     = 1;
		else if (token == "server") serverMode = true;
		else if (token == "regdrivers") regDrivers = true;
		else if (token == "noload")    loadFpgas = busInit = forceReload = false;
		else if (token == "forceload") loadFpgas = busInit = forceReload = true;
		else if (token == "businit")   loadFpgas = busInit = true;
		else if (token == "nohwprobe") noHwProbe = true, loadFpgas = busInit = forceReload = false;
		else if (token == "t") ++i;
		else error = 1;
	}
	if (_xmlFileList.empty()) {
		std::string defCdb;
		Cosmos::EnvAccess::getStr(defCdb, "PHX_CMI_CDB_FILE");
		if (!defCdb.empty() && access(defCdb.c_str(), R_OK) >= 0)
			_insertXmlFile(Cosmos::PooledString(defCdb.c_str()));
	}
	if (loadFpgas && (Cosmos::EnvAccess::getInt("CMI_BUSINIT") != 0))
		busInit = true;

	return (error);
}

void CmiService::printHelp() {
	std::cout << std::endl
			  << " CmiService [options] xmlFile1 [xmlFile2 ...]: "            << std::endl
			  << "  -pause      :: Pause with CIN for attaching debugger." << std::endl
			  << "  -session=x  :: Session (Id# / Name) for runtime interaction." << std::endl
			  << "  -displayall :: Display full tree info."                << std::endl
			  << "  -noload     :: Do not load any Fpga's."                << std::endl
			  << "  -forceLoad  :: Force load all fpga's"                  << std::endl
			  << "  -noHwProbe  :: Instrument top-level detect only. Supports regTalk debug of crashing config" << std::endl
			  << "  -busInit    :: Trigger full bus initialization (setenv CMI_BUSINIT 1)." << std::endl
			  << "  -t <unison_config> :: Tester simulator name (i.e dlam_PHX_sim) or unison_config filename (i.e. ~/synchro_sim/dlam_PHX_sim/pwrup/unison_config). Defaulted to ./unison_config in current directory." << std::endl
			  << std::endl;
}

void CmiService::parseConfigFile(int argc, char *argv[])
{
    bool realHw(!Core::TesterBus::TesterItf::isSimMode());
    std::string configFile(_hintConfig.findBuildConfigFile(_findConfigFile(argc, argv, realHw)));
    _hintConfig.parseConfig(configFile, true);
}

//-------------------------------------------------------------------------------
// Xml extraction section. 
namespace {
	const Cosmos::KeyNameToken &_tName       (Cosmos::KeyNameToken::get("NAME", false));
	const Cosmos::KeyNameToken &_tPart       (Cosmos::KeyNameToken::get("PART", false));
	const Cosmos::KeyNameToken &_tStart      (Cosmos::KeyNameToken::get("START", false));
	const Cosmos::KeyNameToken &_tEnd        (Cosmos::KeyNameToken::get("END", false));
	const Cosmos::KeyNameToken &_tData       (Cosmos::KeyNameToken::get("Data", false));
	const Cosmos::KeyNameToken &_tMinSw      (Cosmos::KeyNameToken::get("MINSW", false));
	const Cosmos::KeyNameToken &_tMaxSw      (Cosmos::KeyNameToken::get("MAXSW", false));
	const Cosmos::KeyNameToken &_tSubRev     (Cosmos::KeyNameToken::get("SUBREV", false));
	const Cosmos::KeyNameToken &_tBrdRev     (Cosmos::KeyNameToken::get("BRDREV", false));
    const Cosmos::KeyNameToken &_tFirmware   (Cosmos::KeyNameToken::get("FIRMWARE", false));
    const Cosmos::KeyNameToken &_tInstFwRef  (Cosmos::KeyNameToken::get("CdbInstrumentFwRef", false));
	const Cosmos::KeyNameToken &_tInstFwRev  (Cosmos::KeyNameToken::get("CdbInstrumentFwRev", false));
	const Cosmos::KeyNameToken &_tInstHwRev  (Cosmos::KeyNameToken::get("CdbInstrumentHwRev", false));
	const Cosmos::KeyNameToken &_tInstVar    (Cosmos::KeyNameToken::get("CdbInstrumentVariation", false));
	const Cosmos::KeyNameToken &_tInstFwInstl(Cosmos::KeyNameToken::get("CdbInstrumentFwInstall", false));
	const Cosmos::KeyNameToken &_tInstDepends(Cosmos::KeyNameToken::get("CdbInstrumentDepends", false));
}

// Top-level Instrument entry processor.
void CmiService::processInstrDepends(Cosmos::XmlParser::TagSection *secTag) 
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	std::string instrName;
	std::string partNum;
	unsigned int k;
	bool firstPass(true);
	for (k = 0; k < tagList.size(); k++)
	{
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
			if (secTag -> keyToken() == _tName)
				instrName = secTag -> contents().c_str();
			if (secTag -> keyToken() == _tPart)
				partNum   = secTag -> contents().c_str();
		}
		else if (secTag -> sectionType() == Cosmos::XmlParser::Tag && !instrName.empty()) {
			if ((instrName.substr(0,5) != "LTXC_") && (partNum.substr(0,2) == "67")) {
				// If a DMD, we need to modify the instrument names so they match the inventory
				instrName.insert(0,"LTXC_DMD_"); //  Add LTXC_DMD_ to all DMD(D10) board names.
				if (instrName[15] == '-') // The Multiwave as a '-' in it, remove it
					instrName[15] = '_';
				if (instrName[14] == '_')
					instrName.erase(14,1);
			}
			if ((secTag -> keyToken() == _tInstHwRev) || 
				(secTag -> keyToken() == _tInstVar)) {
				if (!InstrRevisionInfo::addInstr(instrName) && firstPass) {
					// Any individual instrument information in the cmiService.instrRevMap
					// must to come from the first file that contained the instrument -- a "first-one-wins" order.
					return;
				}
                processInstrVariation(secTag, InstrRevisionInfo::findInstr(instrName));
				firstPass = false; // Set to false so we grab all content from this file.
			}
			else
				std::cout << "Unsupported section tag name" << std::endl;
		}
		else
			std::cout << "Malformed XML file" << std::endl;
	}
}

void CmiService::processInstrVariation(Cosmos::XmlParser::TagSection *secTag, InstrRevisionInfo *newInstr)
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	std::string hwEnd("99"), hwStart;
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
			if (secTag -> keyToken() == _tEnd)
				hwEnd = secTag -> contents().c_str();
			else if (secTag -> keyToken() == _tStart)
				hwStart = secTag -> contents().c_str();
		}
		else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
			if (secTag -> keyToken() == _tInstFwRev)
				processInstrFwRev(secTag, newInstr, hwStart, hwEnd);
			else if (secTag -> keyToken() == _tInstFwRef)
                processInstrFwRef(secTag,newInstr, hwStart, hwEnd);
            else
				std::cout << "Unsupported section tag name" << std::endl;
		}
	}
}

void CmiService::processInstrFwRef(Cosmos::XmlParser::TagSection *secTag, InstrRevisionInfo *newInstr,
                                   const std::string &hwVarStart, const std::string &hwVarEnd)
{
    //<CdbInstrumentFwRef 
    //FILE="$CUSTOMER_DIR/fpga/PHX/CdbInstrumentDepends.xml"
    //NAME="GenericCPI" VAR_START="00" FIRMWARE="CPIn"/>
    unsigned int k;
    Cosmos::XmlParser::TagList tagList(secTag -> tagList());
    std::string name, firmware;
    for (k = 0;k < tagList.size();k++) 
    {
        Cosmos::XmlParser::TagSection *secTag = tagList[k];
        if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) 
        {
            if (secTag -> keyToken() == _tName)
                name = secTag -> contents().c_str();
            else if (secTag -> keyToken() == _tFirmware)
                firmware = secTag -> contents().c_str();
        }
    }
    newInstr -> add(name, hwVarStart, firmware);
}


void CmiService::processInstrFwRev(Cosmos::XmlParser::TagSection *secTag, InstrRevisionInfo *newInstr,
								   const std::string &hwVarStart, const std::string &hwVarEnd)
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	std::string minSw, maxSw, brdRev("AA");
	FpgaRevs fpgaList;
	bool foundCmd = false;
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
			if (foundCmd) {
				foundCmd = false;
				fpgaList.clear();
			}
			if (secTag -> keyToken() == _tMinSw)
				minSw = secTag -> contents().c_str();
			else if (secTag -> keyToken() == _tMaxSw)
				maxSw = secTag -> contents().c_str();
			else if ((secTag -> keyToken() == _tSubRev) || 
					 (secTag -> keyToken() == _tBrdRev))
				brdRev = secTag -> contents().c_str();
			else 
				fpgaList.push_back(make_pair(secTag -> name(),secTag -> contents().c_str()));
		}
		else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
			if (secTag -> keyToken() == _tInstFwInstl) {
				foundCmd = true;
				processInstrFwInstall(secTag, newInstr, minSw, maxSw, hwVarStart, hwVarEnd, brdRev, fpgaList);
			}
			else
				std::cout << "Unsupported section tag name" << std::endl;
		}
		else
			std::cout << "Unexpected section" << secTag -> name() << std::endl;
	}
}

void CmiService::processInstrFwInstall(Cosmos::XmlParser::TagSection *secTag, InstrRevisionInfo *newInstr, 
									   const std::string &minSw, const std::string &maxSw, 
									   const std::string &hwVarStart, const std::string &hwVarEnd, 
									   const std::string &brdRev, CmiService::FpgaRevs &fpgaList) {
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	bool first = true;
	std::string fpgaCmd, fpgaName, fpgaRev;
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
			if (secTag -> name().compare(0,6, "VERIFY") == 0) {
				fpgaCmd = secTag -> contents().c_str();
				if (fpgaList.size() > 0)
					for(FpgaRevs::const_iterator itr(fpgaList.begin());itr != fpgaList.end();itr++)
						newInstr -> add((*itr).first, (*itr).second, minSw, maxSw, fpgaCmd, 
										hwVarStart, hwVarEnd, brdRev);
			}
			else if (secTag -> name().compare(0,5, "LOAD_") == 0) {
				fpgaCmd = secTag -> contents().c_str();
				if (fpgaList.size() > 0)
					for(FpgaRevs::const_iterator itr(fpgaList.begin());itr != fpgaList.end();itr++)
						newInstr -> add((*itr).first, (*itr).second, minSw, maxSw, fpgaCmd, 
										hwVarStart, hwVarEnd, brdRev);  
			}
			else if (secTag -> name().compare(0,6, "ERASE_") == 0) {
				fpgaCmd = secTag -> contents().c_str();
				if (fpgaList.size() > 0)
					for(FpgaRevs::const_iterator itr(fpgaList.begin());itr != fpgaList.end();itr++)
						newInstr -> add((*itr).first, (*itr).second, minSw, maxSw, fpgaCmd,
										hwVarStart, hwVarEnd, brdRev, Core::Fpga::eraseType);  
			}
			else if (secTag -> name().compare(0,6, "BLANK_") == 0) {
				fpgaCmd = secTag -> contents().c_str();
				if (fpgaList.size() > 0)
					for(FpgaRevs::const_iterator itr(fpgaList.begin());itr != fpgaList.end();itr++)
						newInstr -> add((*itr).first, (*itr).second, minSw, maxSw, fpgaCmd, 
										hwVarStart, hwVarEnd, brdRev, Core::Fpga::blankType);  
			}
			else if (secTag -> name().compare(0,6, "MANUAL") == 0) {
				if (fpgaList.size() > 0) // Manually loaded, capture revision info not the image.
					for(FpgaRevs::const_iterator itr(fpgaList.begin());itr != fpgaList.end();itr++)
						newInstr -> add((*itr).first, (*itr).second, minSw, maxSw, "", 
										hwVarStart, hwVarEnd, brdRev);
			}
			else {
				if (first) // If we don't start with a LOAD_ attribute, then we are specifying the FPGA name in this record, 
					fpgaList.clear(); // don't carry over from FW rev section
				fpgaList.push_back(make_pair(secTag -> name(),secTag -> contents().c_str()));
			}
			first = false;
		}
	}
}

// top-level recursive tag processing.
void CmiService::processTagList(const Cosmos::XmlParser::TagList &tagList) {
	unsigned int k;
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
			if (secTag -> keyToken() == _tData) {
				processTagList(secTag -> tagList());
			}
			else if (secTag -> keyToken() == _tInstDepends)
				processInstrDepends(secTag);
			else
				std::cout << "Unsupported section tag name at this level" << std::endl;
		}
	}
}

//-------------------------------------------------------------------------------
// Top level entry, scanning all the defined files in order of entry. 
//  Data merges, but for duplicate entries first-one-wins.
void CmiService::scanInstalledInstrumentXmls(const Core::Resource &rsrcs)
{
	std::string systemCdb(Cosmos::FileUtil::getArchPath()+"/fpga/CdbInstrumentDepends.xml");

	// First, assure the plugin/3rd party xml file gets in first. if the 3rd party release is not older than the OS release.
	for (Core::InstrTypeRsrcIter rItr(rsrcs); !rItr.atEnd(); ++rItr) // Get list of instruments by unique type
	{
		Core::Instrument &instr(rItr.getInstrument());
		std::string myFile(instr.getInstallDir()); // Get its specific install directory
		if (!myFile.empty()) {
			if (myFile[myFile.length()-1] != '/')
				myFile += '/';
			myFile += "fpga/CdbInstrumentDepends.xml"; // Append file destination
            if ((myFile != systemCdb) &&  // Do not insert if system Cdb file, since it could contain plugin version info.
                (access(myFile.c_str(), R_OK) >= 0)) // Check if it exists and is readable
				if (myFile.find(UTL_UNISON_RELEASE) != std::string::npos) // Only sub the xml if OS revision is older than 3rd party
				_insertXmlFile(Cosmos::PooledString(myFile.c_str())); // Only allow one unique path
		}
	}

    // Now that all the instruments have added there Cdb file. Then, insert the system release version.
    //  Remeber first definition wins.  This way plugin/3rd party info has priority over system release definitions.
    //  This way a plugin can bring in new driver / FPGA support.
	//_insertXmlFile(Cosmos::PooledString(systemCdb.c_str()));
	std::vector<std::string> commonCdbDepends = getCommonCdbDepends(Cosmos::FileUtil::getArchPath()+"/../common/fpga");
    for(unsigned int index = 0; index < commonCdbDepends.size(); ++index)
    {
        _insertXmlFile(Cosmos::PooledString(commonCdbDepends[index].c_str()));
    }
	if (Core::TesterBusIf().getSystemConfiguratorName() == "DMD") { // For D10 also include its definition file.
		std::string d10Cdb(Cosmos::FileUtil::getArchPath()+"/D10-fpga/D10-CdbInstrumentDepends.properties");
		_insertXmlFile(Cosmos::PooledString(d10Cdb.c_str()));
	}

	// Finally, make sure the 3rd party xml file gets in (if there is one), 
    //  for the case where there are no instrument libraries in the build.
	for (Core::InstrTypeRsrcIter rItr(rsrcs); !rItr.atEnd(); ++rItr) // Get list of instruments by unique type
	{
		Core::Instrument &instr(rItr.getInstrument());
		std::string myFile(instr.getInstallDir()); // Get its specific install directory
		if (!myFile.empty()) {
			if (myFile[myFile.length()-1] != '/')
				myFile += '/';
			myFile += "fpga/CdbInstrumentDepends.xml"; // Append file destination
			if (access(myFile.c_str(), R_OK) >= 0) // Check if it exists and is readable
				_insertXmlFile(Cosmos::PooledString(myFile.c_str())); // Only allow one unique path
		}
	}

	if (_xmlFileList.empty()) {
		std::cout << "No files given for scanning."<< std::endl;
		return;
	}
	Cosmos::CpuTickTime startTime;
	Cosmos::XmlParser myParser;
	NameList openErrs;
	NameList emptyFiles;
	typedef std::map<Cosmos::XmlParser::ParseErr::ErrType, NameList> ParseErrMap;
	std::map<Cosmos::XmlParser::ParseErr::ErrType, std::string> parseErrNames;
	ParseErrMap parseErrs;
	int parseErrCount(0);
	int fileCount(0);

	// If we get called while running, clear out old tables first
    InstrRevisionInfo::clearList();

	for(NameList::const_iterator fName(_xmlFileList.begin()), 
			etr(_xmlFileList.end()); fName != etr; ++fName) {

		++fileCount;
		Cosmos::CpuTickTime fullTime;
		Cosmos::XmlParser::FullFileBuffer parseFile(fName->cString());
		if (!parseFile) {
			openErrs.push_back(*fName);
			std::cout <<"**** testParser:: Cannot open file: "<<*fName<<std::endl
					  <<"                  "<<parseFile.errString()<<std::endl;
			cdbError = true;
			continue;
		}
		Cosmos::CpuTickTime execTime;
		Cosmos::XmlParser::TagSectionPtr treeRoot(myParser.parseFile(parseFile, false, true));
		Cosmos::CpuTickTime endTime;

		const Cosmos::XmlParser::ParseErrList &errList(myParser.getErrors());

		if (!treeRoot.valid()) {
			emptyFiles.push_back(*fName);
			std::cout<<"Warning:**** Empty file / non-xml file: "<<*fName<<std::endl;
			cdbError = true;
		}

		if (!errList.empty()) {
			std::cout<<"Error:*****************************************"<<std::endl;

			Cosmos::XmlParser::ParseErr::ErrType maxErrType(Cosmos::XmlParser::ParseErr::Unknown);
			for(unsigned int i = 0; i < errList.size(); ++i) {
				std::cout<<"  "<<*errList[i]<<std::endl;			
				Cosmos::XmlParser::ParseErr::ErrType etype(errList[i]->errType());
				parseErrNames[etype] = errList[i]->errTypeName();
				if (etype > maxErrType) maxErrType = etype;
			}
			parseErrs[maxErrType].push_back(*fName);
			parseErrCount++;
			cdbError = true;
		}
		if (treeRoot.valid() && displayAll) {
			std::cout<<"---------------------------------------"<<std::endl;
            std::cout<<"Parsefile: "<<fName->cString()<<std::endl;
			treeRoot->displayInfo(std::cout, true, "  ");
		}

		if (treeRoot.valid())
			processTagList(treeRoot -> tagList());
		else {
			std::cout << "Invalid instrument revision Xml file." << std::endl;
			cdbError = true;
		}
	}
	if (!openErrs.empty() || !parseErrs.empty()) {
		std::string badFile;
		if (!openErrs.empty()) badFile = openErrs.front();
		else badFile = parseErrs.begin()->second.front();
		std::cout<<std::endl;
		std::cerr << "Xml errors detected, first bad file: \n  "<<badFile<<std::endl;
		cdbError = true;
		//		UT_FAIL(("Xml errors detected, first bad file: \n  "+badFile+"\n").c_str());
	}
	if (cdbError || UserQuery::forceDebugQuery(UserQuery::CmiError)) {
        doUserQuery("Error detected reading firmware control file. See \n"+myGetCmiLogPath()
                    +"\nfor more information.", "FPGA specification Error", false, _disableFpgaDlg);
	}
}

//----------------------------------------------------------------------------------
void CmiService::updateFpgaImageInfo(Core::HWContext &hwc, Core::Instrument &instr)
{
	std::string fpgaName;
	try {
	  InstrRevisionInfo *typeInfo(InstrRevisionInfo::findInstr(instr.getId().getFullName()));

	  const std::string swRev("1.0.0");
	  Core::Instrument::InstrModList modList(instr.listModules(true)); // Get list of modules for this instrument. Include the bus module
	  for(Core::Instrument::InstrModList::const_iterator modItr(modList.begin()),
		mEtr(modList.end()); modItr != mEtr; ++modItr) { // Iterate through all modules
	    Core::InstrumentModule *mod(*modItr);
	    const Core::InstrumentId *useId(&mod->getId());
	    if (useId->getFullVRev().empty()) // Only do anything if module has unique Id.
	      useId = &instr.getId();

	    //std::cout<<" Instrument module with ID: "<<mod->getName()<<":"<<mod->getVRev()<<std::endl;
            Core::FpgaList modFpgaList(mod->getFpgaList()); // Get list of all FPGA's for this module
	    for(Core::FpgaList::const_iterator fpgaItr(modFpgaList.begin()),
		  fEtr(modFpgaList.end()); fpgaItr != fEtr; ++fpgaItr) {
	      Core::Fpga *fpga(*fpgaItr);
	      fpgaName = mod->getName() + ":" + fpga->getName();
	      for(int typ((int)Core::Fpga::loadType); typ < (int)Core::Fpga::endType; typ <<= 1) 
                {
		  const Core::Fpga::revType imageType((Core::Fpga::revType)typ);
		  const SWFpgaRevision *image(0);
		  if ( typeInfo) { // No over-ride info, use standard info.
		    resolveInstrName(typeInfo);
		    image= typeInfo->findImage(fpga, "", swRev, useId->variationId(), useId->revisionId(), imageType);
		  }
		  if (image != 0) {

		    std::string ipath(image->imagePath());
		    if (!ipath.empty()) 
		      {
			size_t loc = ipath.find("$CUSTOMER_DIR");
			if(loc != std::string::npos)
			  {
			    ipath.replace(loc, std::string("$CUSTOMER_DIR").length(), Cosmos::FileUtil::getArchPath());
			  }
			if(ipath[0] != '/') // Relative path
			  {
			    ipath.insert(0,"/");
			    ipath.insert(0,instr.getInstallDir()); // Get installation directory from instrument 
			  }
		      }
            //std::cout<<instr.getIndexName()<<" "<<fpgaName<<" 0x"<<std::hex<<image->revNum()<<std::dec<<" "<<typ<<" == "<<ipath<<std::endl;
		    fpga->setNewImageInfo(hwc, ipath, image->revNum(), (Core::Fpga::revType)typ);
		  }
		  else if (typ == Core::Fpga::loadType) {
		    if (!fpga->isProgrammed(hwc)) { // Non programmed FPGA with NO image is an error to be flagged.
		      std::cout<<"**** No image for unprogrammed FPGA= "<<fpgaName 
			       <<", "<<instr.getInstrInfo().getPathName()<<std::endl;
		      //failedFpgaNames += fpga -> getName() + ";";
		    }
		    else if (typeInfo && (typeInfo->containsFpga(fpga->getName()))) 
		      std::cout<<"**** No matching revision for FPGA= "<<fpgaName
			       <<", VRev= "<<useId->getFullVRev()
			       <<", "<<instr.getInstrInfo().getPathName()<<std::endl;
		  }
		}
	    }
	  }
	  
	}
	catch (...) {
		std::cout << "**** Caught exception updating FPGA info: "<<fpgaName<< std::endl;
	}
    Cosmos::BaseException::clearException();
}

void CmiService::resolveInstrName(InstrRevisionInfo *typeInfo)
{
    auto current = typeInfo->getRevList();
    for(unsigned int index = 0; index < current.size(); ++index)
    {
        std::string instrName = current[index]->instrName();
        if(!instrName.empty())
        {
            std::string fpgaName  = current[index]->name();
            std::string start     = current[index]->hwVarStart();
            InstrRevisionInfo *commonInstr(InstrRevisionInfo::findInstr(instrName));
            auto common = commonInstr->getRevList();
            for(unsigned int k = 0; k < common.size(); k++)
            {
                std::string commonFpgaName = common[k]->name();
                std::string commonStart    = common[k]->hwVarStart();
                if(fpgaName == commonFpgaName)
                {
                    current[index]->updateFpga(commonFpgaName, common[k]->rev(), 
                                               common[k]->minRev(), common[k]->maxRev(),
                                               common[k]->imagePath(), start, common[k]->hwVarEnd(), 
                                               common[k]->brdRev(), common[k]->imageType());
                    break;
                }
            }
        }
    }
}

bool CmiService::systemNeedsUpdate(Core::HWContext &hwc, std::string &notSafeInstrs) 
{
    _myFactory = new CmiDriver::Factory(serverMode, _teeLog, _disableFpgaDlg);

	time_t tval(time(0));
	char tbuf[32];
	ctime_r(&tval, tbuf);
	tbuf[sizeof(tbuf)-1] = 0;
	tbuf[strlen(tbuf)-1]=0;		// Remove trailing \n


	std::cout<<"\n"
			 <<"CMI "<<(isServer?"server ":"service ")<<((doFpgaLoad() || serverMode)?"ready":"done")
			 <<": "<<tbuf<<" :: "
			 <<Cosmos::FileUtil::getArchPath();
	if (Cosmos::FileUtil::getSessionId())
		std::cout<<" :: SessionId="<<Cosmos::FileUtil::getSessionId();
	std::cout<<std::endl;

    if (isServer && !cmiSummaryName.empty()) {// Make / update cmiChange.xxx.log to show system changes.
        std::stringstream sysSummary;
        Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
        const Cosmos::BitMask &allSlots(iTbl.getAllSlots());
        for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
            Core::Instrument *instr(iTbl.getInstrument(*slot));
            if (!dynamic_cast<CommonSys::LoadBoard*>(instr)) 
                sysSummary<<"Slot["<<*slot<<"]:"<<instr->getId()<<std::endl;
        }
        std::string sumString(sysSummary.str());
        if (sumString != cmiSummaryLast) {
            std::ofstream sumOut(cmiSummaryName);
            sumOut<<tbuf<<" :: "<<Cosmos::FileUtil::getArchPath()<<"\n"<<sumString;
        }
    }

	notSafeInstrs.clear();
	if (!doFpgaLoad()) return false;

	// Auto load Phoenix architecture boards in any system type.
	std::set<std::string> notSafe;
	bool needsUpdate(false);
    // SPR183409. Allow dynamic loading on all PHX labeled slots (includes ICPI) based instruments.
    // Enable by overloading getFpgaMatchType() on subclass of BUS module drived from CPInModule in config driver
    Cosmos::BitMask phxSlots(Core::TesterBus::InstrumentTable::getInstrumentTable().getLabeledSlots("PHX"));
	for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		bool updInstr(false);
		Core::Instrument &instr(itemIter.getInstrument());
        if (!phxSlots[instr.getSlotId()]) // SPR183409. Better way to detect PHX slots
            continue;
		Core::Instrument::InstrModList modList(instr.listModules(true)); // Get list of modules for this instrument. Include the bus module
		for(Core::Instrument::InstrModList::const_iterator modItr(modList.begin()),
				mEtr(modList.end()); modItr != mEtr; ++modItr) { // Iterate through all modules
			Core::InstrumentModule *mod(*modItr);
			bool doLoad(mod->doesExist() && (mod->needsFpga() || forceReload));
            if (!doLoad) {
                const Core::FpgaList &flist(mod->getFpgaList());
                for(int i(flist.size()); --i >= 0 && !doLoad; ) 
                    doLoad |= flist[i]->alwaysReload();
            }
            if (doLoad) {                
				updInstr |= true; // If module is not dutsafe for Fpga load, note issue.
				if (mod->getAttributeValue("FpgaReload") == "NotDutSafe") 
					notSafe.insert(instr.getName());
			}
		}
		if (updInstr) {
			needsUpdate = true;
			if (instr.getAttributeValue("FpgaReload") == "NotDutSafe") 
				notSafe.insert(instr.getName());
		}
	}
	const char *sep="";
	for(std::set<std::string>::const_iterator itr(notSafe.begin()), 
			etr(notSafe.end()); itr != etr; ++itr, sep=",")
		notSafeInstrs+=(sep+(*itr));

	return needsUpdate;
}

void CmiService::loadSystemFpgas(Core::HWContext &hwc) 
{
	// Load FPGA's directly, using local CMI cap connection.
	Cosmos::CapArea::Pointer cmiArea(Cosmos::CapArea::rootArea(""));
	Cosmos::BusyTracker busyTrack(Cosmos::PooledString("LoadFpgas"), 6);
	cmiArea->setAreaName("CMI");
	bool someLoaded, reBoot;
	cmiArea->setS("SWVersion", "1.0.0");
	bool needPOR(false);
	if (forceReload)
		cmiArea->setS("ReloadSlots", "0-63");

	{
		blockSig _intrProtect; // Make process un-interruptable
		busyTrack.reportProgress(1, Cosmos::PooledString("THCTL-CPI"));
		cmiArea->setS("LoadInstrCpi","30,62"); // Load CPI on THCTL
		cmiArea->getB("WaitForDone", someLoaded);
	}
	cmiArea->getB("RebootNeeded", reBoot);
	needPOR |= someLoaded;
	if (Core::TesterBusIf().isSimMode()) reBoot = false; // Let sim mode emulate loading everything.
	if (!reBoot) {
		blockSig _intrProtect; // Make process un-interruptable
                busyTrack.reportProgress(3, Cosmos::PooledString("THCTL-FPGA"));
                cmiArea->setS("LoadFpgaSlots", "31"); // Load VTREF. Required to load slot CPI
                cmiArea->getB("WaitForDone", someLoaded);
		busyTrack.reportProgress(2, Cosmos::PooledString("Slot-CPI"));
		cmiArea->setS("LoadInstrCpi","0-29,32-61,63-255"); // load the rest of the CPI's
		cmiArea->getB("WaitForDone", someLoaded);
	}
	cmiArea->getB("RebootNeeded", reBoot);
	needPOR |= someLoaded;
	if (Core::TesterBusIf().isSimMode()) reBoot = false; // Let sim mode emulate loading everything.
	if (!reBoot) {
		{
			blockSig _intrProtect; // Make process un-interruptable
			busyTrack.reportProgress(3, Cosmos::PooledString("THCTL-FPGA"));
			cmiArea->setS("LoadFpgaSlots", "30,62"); // Load THC (also does EVS, can't be helped)
			cmiArea->getB("WaitForDone", someLoaded);
		}
		needPOR |= someLoaded;
		if (needPOR) {
			busyTrack.reportProgress(4, Cosmos::PooledString("PowerOnReset"));
			std::cout<<" Re-issue PowerOnReset"<<std::endl;
			Core::TesterBusIf().powerOnReset(); // This assures drivers get refreshed.
			Core::HWContext hwc;
			Core::Resource thctlRsrcs("PHX_THCTL");
			for(Core::InstrTypeRsrcIter rItr(thctlRsrcs); !rItr.atEnd(); ++rItr) {
				Core::HWContext::ResourcePusher push(hwc, *rItr);
				Core::Instrument &instr(rItr.getInstrument());
				instr.hwConfig(hwc, Core::InstrumentConfig::Update); // Trigger FPGA rev updates.
			}
		}
		{
			blockSig _intrProtect; // Make process un-interruptable
			busyTrack.reportProgress(5, Cosmos::PooledString("Slot-FPGA"));
			cmiArea->setS("LoadFpgaSlots", "0-29,32-61,63-239"); // Load everything else except loadboards
			cmiArea->getB("WaitForDone", someLoaded);
			cmiArea->setS("LoadFpgaSlots", "240-255"); // Load loadboards
			cmiArea->getB("WaitForDone", someLoaded);
		}
		busyTrack.reportProgress(6, Cosmos::PooledString("SystemInit"));
		std::cout << "FPGA load done, performing system re-initialization." << std::endl;
		cmiArea->setS("CAP.Config.Reset", "SystemInitialize");
	}

	if (reBoot || UserQuery::forceDebugQuery(UserQuery::CpuReboot)) {
		std::cout << "Configuration changes require reboot of the PC before continuing. Rest of FPGA update skipped." << std::endl;
        doUserQuery("Reboot the workstation before using the system.", "cmiService Reboot Alert", false, _disableFpgaDlg);
		if (reBoot) serverMode = false;
		return;
	}
}

//----------------------------------------------------------------------------------
void CmiService::bootTP()
{
	// For each Instrument type, all resources.
	//  First load all required Hw area plugins (the InstrumentConfigurators)
    //	Cosmos::Silo::Manager::loadAllPlugins("hw/required");

	std::cout<<" Step1: BusDetect"<<std::endl;
	Core::TesterBusIf testerBusIf;
	testerBusIf.busDetect();

    if (!testerBusIf.isSimMode()) // RealHW: testerName is hostName.
        Cosmos::ProcessInfo::setTesterName(Cosmos::ProcessInfo::getHostName());
    else { // SimMode, check normal entities for testerName.
        std::string tstrName(Cosmos::EnvAccess::getStr("LTX_TESTER"));
        if (!tstrName.empty())
            Cosmos::ProcessInfo::setTesterName(tstrName);
        else {
            Cosmos::FileUtil::NameParts configFile(_hintConfig.getFileName().cString());
            std::cout<<" looking for testerName: "<<configFile.fullPath()<<std::endl;
            std::string parPath(configFile.parentDir());
            if (parPath.back() == configFile.fullPath().seperator()) parPath.pop_back();
            Cosmos::FileUtil::NameParts configParent(parPath);
            if (configParent.fileName() == "pwrup") { // If we are within the unison tester structure,
                parPath = configParent.parentDir();
                if (parPath.back() == configFile.fullPath().seperator()) parPath.pop_back();
                Cosmos::FileUtil::NameParts testerPath(parPath);
                if (Cosmos::FileUtil::fileExists(testerPath.fullPath()))
                    Cosmos::ProcessInfo::setTesterName(testerPath.fileName()); // Use tester Directory name.
            }
        }
    }
    
	// If restarting clear out prior info.
	Core::ResourceManager::Reference().clear();
	Core::TesterBus::InstrumentTable::getInstrumentTable().clear();

    Cosmos::CapConnect::RootNavigator::detectSessionLeader(); // Detect session leader if available.
    {
        std::string detail;
        Cosmos::CapArea::Pointer scap(Cosmos::CapConnect::RootNavigator::accessSessionLeader());
        if (scap.valid()) scap->getS("CAP.RootNavigator.Display", detail);
        std::cout<<" SessionLeader:"<<detail<<std::endl;
    }
    
	std::cout<<" Step2: Instantiate instruments. Unison BuildId: "<<Cosmos::FileUtil::getBuildNumber()
             <<", ConfigFile: "<<_hintConfig.getFileName()
             <<std::endl;
	testerBusIf.probeBus(_hintConfig.getInstrIDs()); // infrastucture loading in sim mode.

	Core::InstrumentConfig::ConfigMode cfgMode
		(busInit
		 ? Core::InstrumentConfig::Reload 
		 : Core::InstrumentConfig::Update); // Start in update mode to determine status.
	std::cout<<" Step3: InstrumentTable config"<<std::endl;
	testerBusIf.configBus(cfgMode, _hintConfig.getInstrIDs());
	testerBusIf.initBus();
	if (doFpgaLoad()) { // Do powerOnReset on all system types to assure bus-unlock.
		std::cout<<" Step3B: PowerOnReset"<<std::endl;
		testerBusIf.powerOnReset();
	}
    
    Core::HWContext hwc; 
    std::cout<<" Step4: Probe instruments, SystemType: "<<testerBusIf.getSystemTypeName();
    if (noHwProbe) {
        hwc.setNamedMemory(CmiNoProbeFlag::flagName(), new CmiNoProbeFlag);
        std::cout<<" **** NoHwProbe ****";
    }
    std::cout<<std::endl;
    Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
	const Cosmos::BitMask &allSlots(iTbl.getAllSlots());
	for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
		Core::Instrument *instr(iTbl.getInstrument(*slot));
		std::cout<<"   Probing: "<<*instr<<std::endl;
		instr->probeConfig(hwc);
	}
	std::cout<<" Step5: Configure ResourceManager"<<std::endl;
	Core::ResourceManager::Reference().initialize();
    if (noHwProbe) return; // Skip following setup in noHwProbe mode to allow debug via regTalk

	Core::Resource allRsrcs("AllSystemResources");
	Core::HWContext::ResourcePusher pushAll(hwc, allRsrcs);	
	scanInstalledInstrumentXmls(allRsrcs);

	// Always perform this check step with update.
	//  If forceReload is selected, the needs update will always be true.
	std::cout<<" Step6: Configure instruments"<<std::endl;
	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
			Core::HWContext::ResourcePusher push(hwc, *itemIter);
			std::cout<<"   Config:  "<<itemIter.getInstrument()<<std::endl;
			updateFpgaImageInfo(hwc, itemIter.getInstrument());
		}
		instr.hwConfig(hwc, Core::InstrumentConfig::Update);
	}

	std::cout<<" Step7: Initialize system"<<std::endl;
	if (registerDrivers())
		Core::TesterBus::InstrumentTable::getInstrumentTable().registerDrivers();
	Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
	try {
	  cap->setS("HWContext.Resource","AllSystemResources");
	  cap->setS("Config.Reset", "SystemInitialize");
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "BaseException caught in cmiService:" << std::endl;
		std::cout << err.what() << std::endl;
		std::cout << "Attempting to continue..." << std::endl;
	}
    Cosmos::BaseException::clearException();
            
	std::string errStat;
	cap->getS("TesterBus.ErrorStatus", errStat);
	if (!errStat.empty())
		_teeLog.getLogFile()<<std::endl<<"Initial system errorStatus:"<<std::endl<<errStat;

	std::string notSafeInstrs; // Do FPGA loading if needed / allowed.
	if (systemNeedsUpdate(hwc, notSafeInstrs) || UserQuery::forceDebugQuery(UserQuery::NotSafeLbrd)) {
        bool doLoad(true), loadboardPresent(false), detectable(true);
        if (UserQuery::forceDebugQuery(UserQuery::NotSafeLbrd)) notSafeInstrs += "ForcedDebug";
		if ((!_disableFpgaDlg || !_overrideFpgaDlg) && !cdbError && !notSafeInstrs.empty()) { 
		  // If not dutSafe, see if Loadboard is present (pulled down / engaged).
		  std::string lbName;
		  try {
		    cap->getArea("AdapterBoard.Parent"); // If not lbrd handler support this with throw exception.
		    cap->getB("AdapterBoard.IsPresent", loadboardPresent);
		    if (loadboardPresent) {
		      Cosmos::CapArea::Pointer id(cap->getArea("AdapterBoard.InstrId"));
		      id->getS("FullName", lbName);
		      if (lbName == "LoadBoardHandler_NotAlive")
                        detectable = false;
		    }
		  }
		  catch(...) {
		    lbName = "LoadBoardHandler_CommunicationError";
		    detectable = false;
		    loadboardPresent = true; // ComError, request user validation support.
		  }
          Cosmos::BaseException::clearException();
          if (UserQuery::forceDebugQuery(UserQuery::NotSafeLbrd)) loadboardPresent = detectable = true;
          if (loadboardPresent) {
            std::string msg("Instrument ("+notSafeInstrs+") FPGA update is not Dut safe.");
            if (detectable) msg += " Remove device loadboard to continue.\nLoadBoard Name= "+lbName;
            else msg += "\nLoadboard not detectable, state= "+lbName+"\nAssure device loadboard is not connected to continue.";
            doLoad = doUserQuery(msg, "FPGA load NOT DutSafe", true, false);
		  }
		}
		if (cdbError)
			std::cout<<"\n// **System FPGA load skipped because of missing FPGA configuration file. Some FPGA's may be incorrect** \n"<<std::endl;
		else if (doLoad)
			loadSystemFpgas(hwc);
		else 
			std::cout<<"\n// System FPGA load skipped to maintain DUT safety. \n"<<std::endl;

        if (loadboardPresent && detectable && doLoad) { // Loadboard was removed. Inform OK to re-install, with no wait.
            doUserQuery("FPGA load complete, OK to reinstall loadboard", "FPGA load complete", false, false);
        }
    }
	else if (cdbError)
	  std::cout<<"\n// **Unable to parse FPGA configuration file, Some FPGA's may be incorrect**. \n"<<std::endl;
	else 
	  std::cout<<"\n// All system FPGA's are up to date. \n"<<std::endl;

	// Done, Output the system config to the logfile for reference when needed.
	_teeLog.getLogFile()<<std::endl<<"Final system config: "
						   <<Cosmos::ProcessInfo::getHostName()
						   <<" User:"<<Cosmos::ProcessInfo::getUserName()<<std::endl;
	for(Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		rItr.getInstrument().displayConfig(hwc, _teeLog.getLogFile());
	}
	cap->getS("TesterBus.ErrorStatus", errStat);
	if (!errStat.empty())
		_teeLog.getLogFile()<<"Final system errorStatus:"<<std::endl<<errStat<<std::endl;

	printRFConfig(_teeLog.getLogFile(), cap);
    
	Cosmos::ArrayOfString ucMods;
	cap->setS     ("InstrGeneric.Configurator.Name","*"); // Select all configurators.
	cap->getSarray("InstrGeneric.Configurator.Errors",ucMods,0,0);  // Get all unconfigured modules.
	if (ucMods.size()>0) {
		_teeLog.getLogFile()<<std::endl<<"Unconfiged modules detected, dumping Pci device output: /proc/bus/pci/devices"<<std::endl;
		FILE *fptr(fopen("/proc/bus/pci/devices", "r"));
		if (fptr) {
			char inbuf[4097];
			while(fgets(inbuf, sizeof(inbuf), fptr)) 
				_teeLog.getLogFile()<<inbuf;
			fclose(fptr);
		}
		_teeLog.getLogFile()<<std::endl;

		std::cout<<std::endl<<"**** Unconfigured modules detected:"<<std::endl;
		for(int i(0); i<ucMods.size(); ++i)
			std::cout<<"** "<<ucMods[i]<<std::endl;
	}
    Core::TesterBus::BusManager::getInstance().setTBusState(Core::TesterBus::BootTpComplete);
}

//-----------------------------------------------------------------------------
