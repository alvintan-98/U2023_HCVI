#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/time/LoopTimer.h"
#include "cosmlib/unit_test/UnitTest.h"

#include "cap/area/CapCommunicator.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "cosmlib/thread_support/ThreadedCOut.h"

#include <unistd.h>
#include <iomanip>
#include <limits.h>

using namespace LTXC;

extern void startServer(int);
extern bool isServer();
extern int getServerPort();
extern int getServerMode();
extern void doExtra(int testFlags);

//-----------------------------------------------------------------------
class SockTest : public Cosmos::UnitTest {
	bool  _doTest;
	const char *_hname;
	int   _hport;
	int   _serverMode;
	bool  _capServer;
	char  _localName[HOST_NAME_MAX];
	int   _eFlags;

public:
	~SockTest();
	SockTest(int argc, char **argv);
	bool processInput(int argc, char **argv);
	void printHelp();

	void speedCheck(Cosmos::CapArea *cap);
	void dataCheck(Cosmos::CapArea *cap);
	void arrayCheck(Cosmos::CapArea *cap);
	void Run();
};

//-----------------------------------------------------------------------
SockTest::~SockTest() 
{
	Cosmos::MicroSecDelay::wait(20000); // Let Communicator shutdown.

	std::cout << "Simple Cap Communicator/Servant test"<<std::hex<<std::setfill('0')
			  << " tid= 0x"<<std::setw(8)<<pthread_self()
			  <<", pid= 0x"<<std::setw(8)<<getpid()
			  <<std::dec<<std::endl;

	Cosmos::MicroSecDelay::wait(20000); // Let servant shutdown.
}

SockTest::SockTest(int argc, char **argv):
	_doTest(true), _hname(""), _hport(-1), _serverMode(0), _capServer(false), _eFlags(0)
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
	if (error) {
		printHelp();
		UT_FAIL("invalid argument");
	}

	startServer(_serverMode);

	if (!isServer()) {
		int portId = getServerPort();
		if (portId <= 0) {
			std::cout<<"** Server not available, exiting "
					 <<Cosmos::ProcessInfo::getProcessName()
					 <<std::endl;
			UT_FAIL("Not setup");
		}
	}
}

bool SockTest::processInput(int argc, char *argv[])
{
	int state = 0;
	for (int i = 1; i < argc; i++) {
		char c, *cptr = argv[i];
		if (((c = *cptr++) != '-') && (c != '?')) {
			if (isServer() || (state > 1)) _hport = -1;
			else if (state == 0) _hport = atoi(argv[i]);
			else                 _hname = argv[i];
			state++;
			if (_hport <= 0) return true;
			continue;
		}
		else if (state != 0) return true;

		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
		else if (token == "notest") _doTest = false;
		else if (token == "eflags") _eFlags = strtol(cptr,0,0);
		else if (!isServer()) return true;
		else if (token == "capserver") {
			_capServer = true;
			if (c == '=') 
				_serverMode = strtol(cptr,0,0);
		}
		else if (token == "capport") {
			if (c != '=') return true;
			int _hport = atoi(cptr);
			if (_hport <= 0) return true;
			std::string cport(cptr);
			if (cport.size() > 10) return true;
			setenv("COSMOS_CAPPORT",cport.c_str(),true);
		}
		else return true;
	}
	return false;				// All ok to get here.
}

void SockTest::printHelp() {
	if (isServer()) 
		std::cout << std::endl
				  << " sockServer [options] : "           << std::endl
				  << "  -pause      :: Pause with CIN for attaching debugger." << std::endl
				  << "  -capserver[=mode] :: pause in a CapServer mode(0-n)."  << std::endl
				  << "                  Mode: 0=Util,1=Boot,2=Sess,3+=RTPriority" << std::endl
				  << "  -capport=#  :: use # as capport for server."           << std::endl
				  << "  -eflags=#   :: non-zero triggers extra testing to run" << std::endl
				  << "  -notest     :: Do not run tests."                      << std::endl
				  << std::endl;
	else
		std::cout << std::endl
				  << " sockClient [options] [port# [hostname]]" << std::endl
				  << "  -capport=#  :: use # as capport for server."           << std::endl
				  << "  -pause      :: Pause with CIN for attaching debugger." << std::endl
				  << "  -eflags=#   :: non-zero triggers extra testing to run" << std::endl
				  << std::endl;
}

//-----------------------------------------------------------------------
void SockTest::speedCheck(Cosmos::CapArea *cap)
{
	Cosmos::LoopTimer facsTstr("  Factory setI(str)");
	Cosmos::LoopTimer facsIstr("  Factory setI(str)");
	Cosmos::LoopTimer facsDstr("  Factory setD(str)");
	Cosmos::LoopTimer facsSstr("  Factory setS(str)");
	Cosmos::LoopTimer facgIstr("  Factory getI(str)");
	Cosmos::LoopTimer facgDstr("  Factory getD(str)");
	Cosmos::LoopTimer facgSstr("  Factory getS(str)");

	Cosmos::LoopTimer dvrsIstr("  Driver  setI(str)");
	Cosmos::LoopTimer dvrsDstr("  Driver  setD(str)");
	Cosmos::LoopTimer dvrsSstr("  Driver  setS(str)");
	Cosmos::LoopTimer dvrgIstr("  Driver  getI(str)");
	Cosmos::LoopTimer dvrgDstr("  Driver  getD(str)");
	Cosmos::LoopTimer dvrgSstr("  Driver  getS(str)");

	Cosmos::LoopTimer facsItok("  Factory setI(tok)");
	Cosmos::LoopTimer facsDtok("  Factory setD(tok)");
	Cosmos::LoopTimer facsStok("  Factory setS(tok)");
	Cosmos::LoopTimer facgItok("  Factory getI(tok)");
	Cosmos::LoopTimer facgDtok("  Factory getD(tok)");
	Cosmos::LoopTimer facgStok("  Factory getS(tok)");

	Cosmos::LoopTimer dvrsItok("  Driver  setI(tok)");
	Cosmos::LoopTimer dvrsDtok("  Driver  setD(tok)");
	Cosmos::LoopTimer dvrsStok("  Driver  setS(tok)");
	Cosmos::LoopTimer dvrgItok("  Driver  getI(tok)");
	Cosmos::LoopTimer dvrgDtok("  Driver  getD(tok)");
	Cosmos::LoopTimer dvrgStok("  Driver  getS(tok)");

	Cosmos::LoopTimer lpCache("  Cache    setX(tok)");
	Cosmos::LoopTimer lpRetrv("  Retrieve getX(tok)");

	Cosmos::Token tokFI("Fac.TestI");
	Cosmos::Token tokFD("Fac.TestD");
	Cosmos::Token tokFS("Fac.TestS");
	Cosmos::Token tokDI("Dvr.TestI");
	Cosmos::Token tokDD("Dvr.TestD");
	Cosmos::Token tokDS("Dvr.TestS");

	Cosmos::LoopTimer facsIdstr("  Factory setI(direct str)");
	Cosmos::LoopTimer dvrsIdstr("  Driver  setI(direct str)");
	Cosmos::LoopTimer facsIdtok("  Factory setI(direct str)");
	Cosmos::LoopTimer dvrsIdtok("  Driver  setI(direct str)");
	Cosmos::LoopTimer facgIdstr("  Factory getI(direct tok)");
	Cosmos::LoopTimer dvrgIdstr("  Driver  getI(direct tok)");
	Cosmos::LoopTimer facgIdtok("  Factory getI(direct tok)");
	Cosmos::LoopTimer dvrgIdtok("  Driver  getI(direct tok)");

	Cosmos::Token tokI("TestI");
	Cosmos::Token tokD("TestD");
	Cosmos::Token tokS("TestS");
	Cosmos::CapArea::Pointer fcap(cap->getArea("Fac"));
	Cosmos::CapArea::Pointer dcap(cap->getArea("Dvr"));

	Cosmos::MicroSecDelay::wait(20000); // 20ms
	int iterations=1000;
	int ival=1234820;
	double dval=-1239.120813;
	std::string sval("wouroutworutwou");
	while (facsTstr.loop(iterations)) cap->setI("Fac.TestI", ival);
	while (facsIstr.loop(iterations)) cap->setI("Fac.TestI", ival);
	while (facsDstr.loop(iterations)) cap->setD("Fac.TestD", dval);
	while (facsSstr.loop(iterations)) cap->setS("Fac.TestS", sval);
	while (dvrsIstr.loop(iterations)) cap->setI("Dvr.TestI", ival);
	while (dvrsDstr.loop(iterations)) cap->setD("Dvr.TestD", dval);
	while (dvrsSstr.loop(iterations)) cap->setS("Dvr.TestS", sval);

	while (facgIstr.loop(iterations)) cap->getI("Fac.TestI", ival);
	while (facgDstr.loop(iterations)) cap->getD("Fac.TestD", dval);
	while (facgSstr.loop(iterations)) cap->getS("Fac.TestS", sval);
	while (dvrgIstr.loop(iterations)) cap->getI("Dvr.TestI", ival);
	while (dvrgDstr.loop(iterations)) cap->getD("Dvr.TestD", dval);
	while (dvrgSstr.loop(iterations)) cap->getS("Dvr.TestS", sval);

	while (facsItok.loop(iterations)) cap->setI(tokFI, ival);
	while (facsDtok.loop(iterations)) cap->setD(tokFD, dval);
	while (facsStok.loop(iterations)) cap->setS(tokFS, sval);
	while (dvrsItok.loop(iterations)) cap->setI(tokDI, ival);
	while (dvrsDtok.loop(iterations)) cap->setD(tokDD, dval);
	while (dvrsStok.loop(iterations)) cap->setS(tokDS, sval);

	while (facgItok.loop(iterations)) cap->getI(tokFI, ival);
	while (facgDtok.loop(iterations)) cap->getD(tokFD, dval);
	while (facgStok.loop(iterations)) cap->getS(tokFS, sval);
	while (dvrgItok.loop(iterations)) cap->getI(tokDI, ival);
	while (dvrgDtok.loop(iterations)) cap->getD(tokDD, dval);
	while (dvrgStok.loop(iterations)) cap->getS(tokDS, sval);

	while (lpCache.loop(iterations)) {
		cap->cacheI(tokFI, ival);
		cap->cacheD(tokFD, dval);
		cap->cacheS(tokFS, sval);
		cap->cacheI(tokDI, ival);
		cap->cacheD(tokDD, dval);
		cap->setS  (tokDS, sval);
	}
	while (lpRetrv.loop(iterations)) {
		Cosmos::CapArea::RequestID rfi(cap->requestI(tokFI));
		Cosmos::CapArea::RequestID rfd(cap->requestD(tokFD));
		Cosmos::CapArea::RequestID rfs(cap->requestS(tokFS));
		Cosmos::CapArea::RequestID rdi(cap->requestI(tokDI));
		Cosmos::CapArea::RequestID rdd(cap->requestD(tokDD));
		Cosmos::CapArea::RequestID rds(cap->requestS(tokDS));
		cap->retrieveI(rfi, ival);
		cap->retrieveD(rfd, dval);
		cap->retrieveS(rfs, sval);
		cap->retrieveI(rdi, ival);
		cap->retrieveD(rdd, dval);
		cap->retrieveS(rds, sval);
	}

	while (facsIdstr.loop(iterations)) fcap->setI("TestI", ival);
	while (dvrsIdstr.loop(iterations)) dcap->setI("TestI", ival);
	while (facgIdstr.loop(iterations)) fcap->getI("TestI", ival);
	while (dvrgIdstr.loop(iterations)) dcap->getI("TestI", ival);

	while (facsIdtok.loop(iterations)) fcap->setI(tokI, ival);
	while (dvrsIdtok.loop(iterations)) dcap->setI(tokI, ival);
	while (facgIdtok.loop(iterations)) fcap->getI(tokI, ival);
	while (dvrgIdtok.loop(iterations)) dcap->getI(tokI, ival);

	std::cout<<" Transaction timing:"<<std::endl;
	std::cout<<facsTstr<<std::endl;
	std::cout<<facsIstr<<std::endl;
	std::cout<<facsDstr<<std::endl;
	std::cout<<facsSstr<<std::endl;
	std::cout<<dvrsIstr<<std::endl;
	std::cout<<dvrsDstr<<std::endl;
	std::cout<<dvrsSstr<<std::endl;
	std::cout<<facgIstr<<std::endl;
	std::cout<<facgDstr<<std::endl;
	std::cout<<facgSstr<<std::endl;
	std::cout<<dvrgIstr<<std::endl;
	std::cout<<dvrgDstr<<std::endl;
	std::cout<<dvrgSstr<<std::endl;

	std::cout<<facsItok<<std::endl;
	std::cout<<facsDtok<<std::endl;
	std::cout<<facsStok<<std::endl;
	std::cout<<dvrsItok<<std::endl;
	std::cout<<dvrsDtok<<std::endl;
	std::cout<<dvrsStok<<std::endl;
	std::cout<<facgItok<<std::endl;
	std::cout<<facgDtok<<std::endl;
	std::cout<<facgStok<<std::endl;
	std::cout<<dvrgItok<<std::endl;
	std::cout<<dvrgDtok<<std::endl;
	std::cout<<dvrgStok<<std::endl;

	std::cout<<std::endl;
	std::cout<<lpCache<<std::endl;
	std::cout<<lpRetrv<<std::endl;
	std::cout<<std::endl;
	std::cout<<facsIdstr<<std::endl;
	std::cout<<dvrsIdstr<<std::endl;
	std::cout<<facgIdstr<<std::endl;
	std::cout<<dvrgIdstr<<std::endl;
	std::cout<<facsIdtok<<std::endl;
	std::cout<<dvrsIdtok<<std::endl;
	std::cout<<facgIdtok<<std::endl;
	std::cout<<dvrgIdtok<<std::endl;
}

void SockTest::dataCheck(Cosmos::CapArea *cap)
{
	int           valI;
	double        valD;
	unsigned char valO;
	std::string   valS;
	cap->getI("Dvr.TestI", valI);
	cap->getD("Dvr.TestD", valD);
	cap->getO("Dvr.TestI", valO);
	cap->getS("Dvr.TestS", valS);
	std::cout<<"  ValI = "<<valI
			 <<", ValD = "<<valD
			 <<", ValO = "<<(unsigned int)valO
			 <<", ValS = "<<valS
			 <<std::endl;
	cap->setI("Dvr.TestI", 1203);
	cap->setD("Dvr.TestD", 10.281209910519391e-9);
	cap->setS("Dvr.TestS", "HodyDody");
	cap->getI("Dvr.TestI", valI);
	cap->getD("Dvr.TestD", valD);
	cap->getO("Dvr.TestI", valO);
	cap->getS("Dvr.TestS", valS);
	std::cout<<"  ValI = "<<valI
			 <<", ValD = "<<valD
			 <<", ValO = "<<(unsigned int)valO
			 <<", ValS = "<<valS
			 <<std::endl;
	cap->setI("Dvr.TestI", 238028);
	cap->setD("Dvr.TestD", -51.01234567890123456789e-7);
	cap->setD("Dvr.TestD", -51.012345678901e-7);
	cap->setD("Dvr.TestD", -51.01234e-7);
	cap->setD("Dvr.TestD", -51.012e-7);
	cap->setS("Dvr.TestS", "leylaone;a;nelpDody");
	cap->getI("Dvr.TestI", valI);
	cap->getD("Dvr.TestD", valD);
	cap->getO("Dvr.TestI", valO);
	cap->getS("Dvr.TestS", valS);
	std::cout<<"  ValI = "<<valI
			 <<", ValD = "<<valD
			 <<", ValO = "<<(unsigned int)valO
			 <<", ValS = "<<valS
			 <<std::endl;
	cap->setI("Dvr.TestI", -20228);
	cap->setD("Dvr.TestD", -31.02e12);
	cap->setS("Dvr.TestS", "joifgouwoufkjns;vna;nelpDody");
	cap->getI("Dvr.TestI", valI);
	cap->getD("Dvr.TestD", valD);
	cap->getO("Dvr.TestI", valO);
	cap->getS("Dvr.TestS", valS);
	std::cout<<"  ValI = "<<valI
			 <<", ValD = "<<valD
			 <<", ValO = "<<(unsigned int)valO
			 <<", ValS = "<<valS
			 <<std::endl;
	
	Cosmos::MicroSecDelay::wait(20000); // Let servant get ready.
	int areaId;
        Cosmos::long64 threadId;
	std::string rdmode;
	cap->getI("AreaId", areaId);
	cap->getLL("OsThreadId", threadId);
	cap->getS("ReadMode",   rdmode);
	std::cout<<"  AreaId= "<<areaId
			 <<", ThreadId= 0x"<<std::hex<<threadId<<std::dec
			 <<", ReadMode= "<<rdmode
			 <<std::endl;
}

namespace {
	const int dfltITbl[] = { 0x2030,0x4010,0x6020,0x5886,
							 0x7132,0x8a3f,0x9f45,0xa913,
							 0xb132,0xba3f,0xc345,0xc913,
							 0xd132,0xda3f,0xdf45,0xe913,
							 0xf012 };
	const double dfltDTbl[] = { 0.128, 1.121, 2.4139, 3.1234, 4.541, 5.538, 6.124, 7.974, 8.104, 9.999,
								10.12, 11.12, 12.413, 13.123, 14.54, 15.53, 16.12, 17.97, 18.11, 19.99,
								20.18, 21.11, 22.419, 23.124, 24.51, 25.58, 26.14, 27.94, 28.14, 29.99,
								30.81 };
	const Cosmos::ConstArrayOfInt dfltIArr
	  (dfltITbl, (int)(sizeof(dfltITbl)/sizeof(unsigned int)), false);
	const Cosmos::ConstArrayOfDouble dfltDArr
	  (dfltDTbl, (int)(sizeof(dfltDTbl)/sizeof(double)), false);
}

void SockTest::arrayCheck(Cosmos::CapArea *cap)
{
	int psize;
	int nsize;
	int ival0;
	int ival1;
	double dval0;
	double dval1;
	cap->getI("Dvr.Index", psize);
	cap->setIarray("Dvr.TestI", 0, dfltIArr);
	cap->getI("Dvr.Index", nsize);
	cap->setI("Dvr.Index", 0);
	cap->getI("Dvr.TestI", ival0);
	cap->setI("Dvr.Index", nsize-1);
	cap->getI("Dvr.TestI", ival1);
	std::cout<<"  preSize= "<<psize
			 <<", newSize= "<<nsize
			 <<", expSize= "<<dfltIArr.size()
			 <<", Arr[0]= "<<(unsigned int)ival0
			 <<", Exp[0]= "<<(unsigned int)dfltIArr[0]
			 <<", Arr[x]= "<<(unsigned int)ival1
			 <<", Exp[x]= "<<(unsigned int)dfltIArr[dfltIArr.size()-1]
			 <<std::endl;

	cap->setDarray("Dvr.TestD", 0, dfltDArr);
	cap->getI("Dvr.Index", nsize);
	cap->setI("Dvr.Index", 0);
	cap->getD("Dvr.TestD", dval0);
	cap->setI("Dvr.Index", nsize-1);
	cap->getD("Dvr.TestD", dval1);
	std::cout<<"  preSize= "<<psize
			 <<", newSize= "<<nsize
			 <<", expSize= "<<dfltDArr.size()
			 <<", Arr[0]= "<<dval0
			 <<", Exp[0]= "<<dfltDArr[0]
			 <<", Arr[x]= "<<dval1
			 <<", Exp[x]= "<<dfltDArr[dfltDArr.size()-1]
			 <<std::endl;
}

//*****************************************************************************
#include <arpa/inet.h>
namespace{
    class LoopOnCap : public Cosmos::BasicThread {

        Cosmos::AtomicCounter _refCnt;				
        const bool _sepSock;
        const std::string _capAddr;

        Cosmos::CapArea::Pointer connectToCap() {
            int sockFD = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if (sockFD >= 0) {
                int         hport = 6620;
                std::string hname = _capAddr;

				unsigned int i(_capAddr.find('#'));
				if (i != std::string::npos) {
					if (i > 0) 	// Extract HostName part.
						hname = _capAddr.substr(0,i);
					if (i+1 < _capAddr.size())
						hport = atoi(_capAddr.substr(i+1,_capAddr.size()-(i+1)).c_str());
                }
                struct sockaddr_in connAddr;
                connAddr.sin_family      = AF_INET;
                connAddr.sin_addr.s_addr = htonl(INADDR_ANY);
				connAddr.sin_port = htons(hport);
                inet_pton(AF_INET, hname.c_str(), &connAddr.sin_addr);
				if (connect(sockFD, (struct sockaddr*)&connAddr, sizeof(connAddr)) == 0)
                    return new Cosmos::CapCommunicator(new Cosmos::CapCommunicator::Socket(sockFD), 0, "");

                close(sockFD);  // Could not connect, close socket.
            }
            std::cout<<"Error creating socket, skipping LoopOnCap test."<<std::endl;
            return 0;
        }

		void Exec() {
            std::stringstream name;
            name<<getName()<<"-ID"<<pthread_self();

            Cosmos::CapArea::Pointer cap(_sepSock?connectToCap():Cosmos::CapArea::rootArea("",_capAddr));
            if (!cap.valid()) {
                Cosmos::ThreadedCOut::get()<<"CapServerTest::doExtra:: no Cap to startup: "<<name.str()<<std::endl;
                return;
            }
            int aid;
            Cosmos::long64 tid;
            cap->getI("CapArea.AreaId",     aid);
            cap->getLL("CapArea.OsThreadId", tid);
            name<<":TId"<<(unsigned int)tid<<":AId"<<aid<<":WId"<<cap->getWorkerId();
            Cosmos::ThreadedCOut::get()<<"CapServerTest::doExtra:: Thread running: "<<name.str()<<std::endl;
            try {
                while (true) {
                    COSMOS_ABORT_CHECK("SockServer::doExtra",name.str());
                    double tval1, tval2;
                    std::string sval1, sval2;
                    cap->getD("CapArea.PerfTime",  tval1);
                    cap->getD("CapArea.Dvr.TestD", tval2);
                    cap->getS("CapArea.DebugString", sval1);
                    cap->getS("CapArea.Dvr.TestS",   sval2);
                }
            }
            catch(Cosmos::BaseAbort &err) {
                Cosmos::ThreadedCOut::get()<<"CapServerTest::doExtra:: Thread aborted: "<<name.str()<<std::endl;
                throw err; // Continue exception.
            }
            catch(Cosmos::BaseException &err) {
                Cosmos::ThreadedCOut::get()<<"CapServerTest::doExtra:: Thread exception: "<<name.str()<<"\n"
                                           <<err.what()<<std::endl;
                throw err; // Continue exception.
            }
            catch(...) {
                if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
                    Cosmos::ThreadedCOut::get()<<"CapServerTest::doExtra:: Thread cancelation: "<<name.str()<<std::endl;
                else
                    Cosmos::ThreadedCOut::get()<<"CapServerTest::doExtra:: Unknown Thread exception: "<<name.str()<<std::endl;
                throw; // Continue exception.
            }
        }
		bool shutdown(int wtime) {
            if (isDone()) return true;
            Cosmos::ThreadedCOut::get()<<"CapServerTest::doExtra:: Thread shutdown: "
                                       <<getName()<<"-ID"<<pthread_self()<<std::endl;
			return BasicThread::shutdown(wtime);
		}

	public:
		LoopOnCap(bool sflg, const std::string &caddr): 
			BasicThread(sflg?"SocketCap":"Local_Cap"), _sepSock(sflg), _capAddr(caddr) {
            startup();
		}
		virtual ~LoopOnCap() {
			shutdown(20); // Assure shutdown prior to self deletion.
		}
        void incRefCount() { _refCnt.inc(); }
        void destroy()     { if (_refCnt.dec()) delete this; }

	private: // Disallow copies of any kind.
		LoopOnCap(const LoopOnCap&);
		LoopOnCap &operator=(const LoopOnCap&);
	};

    Cosmos::ManagedObjectPointer<LoopOnCap> t1;
    Cosmos::ManagedObjectPointer<LoopOnCap> t2;
    Cosmos::ManagedObjectPointer<LoopOnCap> t3;
    Cosmos::ManagedObjectPointer<LoopOnCap> t4;

    void doExtraAll(int testFlags, const std::string &capAddr) {
        t1 = new LoopOnCap(false, capAddr);
        t2 = new LoopOnCap(true,  capAddr);
        t3 = new LoopOnCap(false, capAddr);
        t4 = new LoopOnCap(true,  capAddr);
    }
}

//*****************************************************************************

void SockTest::Run()
{
    std::string capAddr;
	if (_doTest) {
		std::string astr(Cosmos::CapArea::constructAddress(_hname, _hport));
		Cosmos::CapArea::Pointer myArea(Cosmos::CapArea::rootArea((isServer()?"":"Config"), astr));
		std::cout<<" Cap      created: area = "<<myArea->getAreaName().c_str()<<std::endl;
		std::cout<<" Help out:"<<myArea->help("*")<<std::endl;
		myArea->setAreaName("CapArea");
		std::cout<<" Position changed: area = "<<myArea->getAreaName().c_str()<<std::endl;
		std::string navInfo;
        myArea->getS("CAP.RootNavigator.Server.Address", capAddr);
		myArea->getS("CAP.RootNavigator.Display", navInfo);
		std::cout<<"NavInfo: "<<astr<<std::endl<<navInfo<<std::endl;
		speedCheck(myArea);
		dataCheck(myArea);
		arrayCheck(myArea);
	}
    if (_eFlags) {
        doExtraAll(_eFlags,capAddr);
        doExtra(_eFlags);
    }

	if (_capServer) {
		std::cout<<"** Process["<<Cosmos::ProcessInfo::getProcessId()
				 <<"]:ServerMode["<<Cosmos::ProcessInfo::getProcessName()
				 <<"]:port"<<getServerPort()
				 <<":mode"<<std::hex<<getServerMode()<<std::dec
				 <<": hit return to exit"<<std::endl;
		std::string tmpIn;
		std::cin>>tmpIn;
		std::cout<<"** Exiting ServerMode."<<std::endl;
	}
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
int main(int argc, char **argv)
{
	SockTest test(argc, argv); 
	test.DoRun();
}

//-----------------------------------------------------------------------

