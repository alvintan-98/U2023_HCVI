/*************************************************************************\    
* (c) Copyright 2009-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "AllCommands.h" // Assure can build standalone
#include "cosmlib/exception/Abort.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include <sstream>
#include <signal.h>

using namespace LTXC;
//-------------------------------------------------------------------------------------------
namespace {

	class ConfigCmds : public Cosmos::CapFactory {
		void reset       (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void setDummyLL  (const Cosmos::Token&, Cosmos::long64, Cosmos::CapContext&, bool);
		void setDummyD   (const Cosmos::Token&, double,  Cosmos::CapContext&, bool);
		void setDummyS   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDummyS   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getPerfFreq (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);
		void getPerfCount(const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);
		void getPerfTime (const Cosmos::Token&,  double&, Cosmos::CapContext&);
		void getPerfLsbUs(const Cosmos::Token&,  double&, Cosmos::CapContext&);

		void doProbeMem  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void dispProbeMem(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

		void doThrdFreeze(const Cosmos::Token&,  double, Cosmos::CapContext&, bool);
		void doThrdAbort (const Cosmos::Token&,  double, Cosmos::CapContext&, bool);
		void doThrdCancel(const Cosmos::Token&,  double, Cosmos::CapContext&, bool);

		Cosmos::CapImpl::DriverDesc _myDescription;
				
	public:
		ConfigCmds();
		~ConfigCmds() { }

		const Cosmos::CapImpl::DriverDesc &getDescription() const { return _myDescription; }

		ConfigCmds *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }

		void doInit(Cosmos::CapContext&) {}
		void doReset(Cosmos::CapContext&) {}

	private: // Disallow any copies.
		ConfigCmds(const ConfigCmds&);
		ConfigCmds &operator=(const ConfigCmds&);
	};

	class SiloCmds : public Cosmos::CapDriver {

		std::string _name;

		SiloCmds();
		~SiloCmds() {}; // Only deletable by base-class destroy method.

		void setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
			_name = val;
		}
		void getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val = _name;
		}
        void getSilos(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

		void getFacs (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

		void _doDisp(std::ostream&);
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	public:

		class Factory : public Cosmos::CapFactory {
			Cosmos::CapImpl::DriverDesc _myDescription;

		public:
			Factory();
			~Factory() { }
			const Cosmos::CapImpl::DriverDesc &getDescription() const { return _myDescription; }
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			SiloCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);

		private: // Disallow any copies.
			Factory(const Factory&);
			Factory &operator=(const Factory&);
		};

	private: // Disallow any copies.
		SiloCmds(const SiloCmds&);
		SiloCmds &operator=(const SiloCmds&);
	};

	Cosmos::CapImpl::CallbackToken tReset    ("Reset", "Issue ['FullReset'|'SystemInitialize'] to all capdrivers");
	Cosmos::CapImpl::CallbackToken tPerfTime ("Area.PerfTime");
	Cosmos::CapImpl::CallbackToken tPerfFreq ("Area.PerfFreq",    "Get system performance Frequency Count value");
	Cosmos::CapImpl::CallbackToken tPerfLsbUs("Area.PerfLsbUs");
	Cosmos::CapImpl::CallbackToken tPerfCnt1 ("Area.PerfCount");
	Cosmos::CapImpl::CallbackToken tPerfCnt2 ("Area.Lev2.PerfCount");
	Cosmos::CapImpl::CallbackToken tPerfCnt3 ("Area.Lev2.Lev3.PerfCount");
	Cosmos::CapImpl::CallbackToken tPerfDmyS ("Area.DummyS");
	Cosmos::CapImpl::CallbackToken tPerfProbe("Area.ProbeMemSpace", "Probe virtual memory size. 'x'=fill, '*'=alloc, ''=free, get=results.");
	Cosmos::CapImpl::CallbackToken tThrdFrze ("Area.Test.FreezeSelf", "Freeze this active thread for given time (in sec).");
	Cosmos::CapImpl::CallbackToken tThrdAbrt ("Area.Test.AbortThread", "Create a thread snd abort it after given time (in sec).");
	Cosmos::CapImpl::CallbackToken tThrdCncl ("Area.Test.CancelThread", "Create a thread snd cancel it after given time (in sec).");

	Cosmos::CapImpl::CallbackToken tSilo ("Name",    "Name of silo.");
	Cosmos::CapImpl::CallbackToken tFacs ("Factory", "Name of factories.");
	Cosmos::CapImpl::CallbackToken tSDisp("Display", "Display known silos registered to system");

	ConfigCmds        *_configSelf(0); // Instanciate (register) the calls.
	SiloCmds::Factory *_siloFac(0);    // Instanciate (register) the calls.

	Cosmos::CpuTickTime startTime; // Record the instantiation time as the start time.
}

//-------------------------------------------------------------------------------------------
void Cosmos::CapImpl::CapConfigCmdsInitialize()
{ // Called at DLL init time prior to anything else, no need for locking.
	_configSelf = new ConfigCmds();
	_siloFac    = new SiloCmds::Factory();
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
ConfigCmds::ConfigCmds():			// ConfigCmds are on the ITA Root token tree.
	CapFactory("Config")
{
 	add(new Cosmos::CapFactorySCallback <ConfigCmds>(tReset,    this, &ConfigCmds::reset, 0));
	add(new Cosmos::CapFactoryLLCallback<ConfigCmds>(tPerfFreq, this, &ConfigCmds::setDummyLL, &ConfigCmds::getPerfFreq));
	add(new Cosmos::CapFactoryDCallback <ConfigCmds>(tPerfLsbUs,this, &ConfigCmds::setDummyD,  &ConfigCmds::getPerfLsbUs));
	add(new Cosmos::CapFactoryLLCallback<ConfigCmds>(tPerfCnt1, this, &ConfigCmds::setDummyLL, &ConfigCmds::getPerfCount));
	add(new Cosmos::CapFactoryLLCallback<ConfigCmds>(tPerfCnt2, this, &ConfigCmds::setDummyLL, &ConfigCmds::getPerfCount));
	add(new Cosmos::CapFactoryLLCallback<ConfigCmds>(tPerfCnt3, this, &ConfigCmds::setDummyLL, &ConfigCmds::getPerfCount));
	add(new Cosmos::CapFactorySCallback <ConfigCmds>(tPerfDmyS, this, &ConfigCmds::setDummyS,  &ConfigCmds::getDummyS));
	add(new Cosmos::CapFactoryDCallback <ConfigCmds>(tPerfTime, this, &ConfigCmds::setDummyD,  &ConfigCmds::getPerfTime));
	add(new Cosmos::CapFactorySCallback <ConfigCmds>(tPerfProbe,this, &ConfigCmds::doProbeMem, &ConfigCmds::dispProbeMem));
	add(new Cosmos::CapFactoryDCallback <ConfigCmds>(tThrdFrze, this, &ConfigCmds::doThrdFreeze, 0));
	add(new Cosmos::CapFactoryDCallback <ConfigCmds>(tThrdAbrt, this, &ConfigCmds::doThrdAbort, 0));
	add(new Cosmos::CapFactoryDCallback <ConfigCmds>(tThrdCncl, this, &ConfigCmds::doThrdCancel, 0));
}

//--------------------------------------------------------------------------------------------
void ConfigCmds::reset(const Cosmos::Token &, const std::string &value, Cosmos::CapContext &cxt, bool validate)
{
	const CapFactory::Factories &list(CapFactory::getRegisteredFactories());
	if (value == "FullReset") {
		for(CapFactory::Factories::const_iterator itr(list.begin()), etr(list.end()); itr != etr; ++itr)
			(*itr)->doReset(cxt);
	}
	else if (value == "SystemInitialize") {
		for(CapFactory::Factories::const_iterator itr(list.begin()), etr(list.end()); itr != etr; ++itr)
			(*itr)->doInit(cxt);
	}
}

//-----------------------------------------------------------------------------
void ConfigCmds::getPerfLsbUs(const Cosmos::Token &token, double &val, Cosmos::CapContext &cxt)
{

	val = Cosmos::ProcCpuInfo::reference().ClockRate();
}

//-----------------------------------------------------------------------------
void ConfigCmds::getPerfFreq(const Cosmos::Token &token, Cosmos::long64 &val, Cosmos::CapContext &cxt)
{
	val = (Cosmos::long64) (1.0 / Cosmos::ProcCpuInfo::reference().ClockRate());
}

//-----------------------------------------------------------------------------
void ConfigCmds::getPerfCount(const Cosmos::Token &token, Cosmos::long64 &val, Cosmos::CapContext &cxt)
{
	val = Cosmos::CpuTickTime().count();
}

//-----------------------------------------------------------------------------
void ConfigCmds::getPerfTime(const Cosmos::Token &token, double &val, Cosmos::CapContext &cxt)
{
	val = Cosmos::CpuTickTime().time(startTime);
}

//-----------------------------------------------------------------------------
void ConfigCmds::setDummyLL(const Cosmos::Token &token, Cosmos::long64 val, Cosmos::CapContext &cxt, bool)
{}

//-----------------------------------------------------------------------------
void ConfigCmds::setDummyD(const Cosmos::Token &token, double val, Cosmos::CapContext &cxt, bool)
{}

//-----------------------------------------------------------------------------
void ConfigCmds::setDummyS(const Cosmos::Token &token, const std::string&, Cosmos::CapContext &cxt, bool)
{}

//-----------------------------------------------------------------------------
void ConfigCmds::getDummyS(const Cosmos::Token &token, std::string &val, Cosmos::CapContext &cxt)
{
	val = "dummyString";
}

//--------------------------------------------------------------------------------------------		
namespace {
	Cosmos::Mutex _probeMu;

	std::vector<void*> _probeTbl;
	unsigned int _probeSize;
	enum { 
		BlockSize = 0x02000000, // Grow in 32Meg chunks.
		MaxNumBlocks = 2048     // Grow to 6Gig if possible.
	};

	class StackMarker {
		int *dptr;
		void (*fptr)();
	public:
		StackMarker(): dptr(0), fptr(0) {
			std::cout <<"  Established unwindMarker:"<<this<<std::endl;
		}
		~StackMarker() {
			std::cout <<"  Unwound marker:"<<this<<std::endl;
		}
		void triggerSegV(bool badFunc) {
			if (badFunc)
				fptr(); // Trigger SegV by execution thru loc 0.  This probably will kill the process.
			else
				*dptr = 123492;  // Data access to loc 0 to issues segV. (should be caught in thread).
		}
	private: // Disallow copies of any kind.
		StackMarker(const StackMarker&);
		StackMarker &operator=(const StackMarker&);
	};

	void displaySigSetup(int sig, const char *name) {
		struct sigaction curr;
		sigaction(sig, NULL, &curr);
		std::cout<<name<<" Curr Sig["<<sig<<"] setup="
				 <<(void*)curr.sa_handler<<" / "<<(void*)curr.sa_sigaction
				 <<std::hex<<" flgs:"<<curr.sa_flags<<std::dec<<std::endl;
	}
}

void ConfigCmds::doProbeMem(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (val.find(" SegV") == 0) {
		bool badFunc((val.size() == 10) && (val.find("=Call",5) == 5));
		std::cout<<" CAP request recieved to forcably triggering a SegV: "
				 <<(badFunc?" Execution":"DataAccess")<<std::endl;
		displaySigSetup(SIGSEGV, " SegVSetup:");
		displaySigSetup(SIGABRT, " AbortSetup:");
		StackMarker().triggerSegV(badFunc);
		std::cout<<"** SegV not triggerred ?? WHY ??"<<std::endl;
		return;
	}

	if ((val.size() == 1) && (val != "-") && (val != "0")) {
		Cosmos::Mutex::Lock lock(_probeMu);
		if (!_probeTbl.empty()) return; // Already at size;
		_probeTbl.reserve(MaxNumBlocks); 
		_probeSize = 0;
		while(_probeTbl.size() < MaxNumBlocks) {
			void *blk(malloc(BlockSize));
			if (!blk) break;
			_probeTbl.push_back(blk);
			_probeSize += BlockSize;
			if (isalpha(val[0])) { // Initialize to for swap space usage.
				unsigned int *itbl((unsigned int*)blk);
				for(int i(sizeof(int)); i < BlockSize; i+=sizeof(int), ++itbl)
					*itbl = i;
			}
		}
		if (!_probeTbl.empty()) { // Free last block to assure some space remains.
			free(_probeTbl[_probeTbl.size()-1]);
			_probeTbl.pop_back();
		}
	}
	else
		while (!_probeTbl.empty()) {
			free(_probeTbl[_probeTbl.size()-1]);
			_probeTbl.pop_back();
		}
}

void ConfigCmds::dispProbeMem(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	sstr<<"Virtual mem accum: Size="<<_probeSize
		<<", NumBlocks="<<_probeTbl.size()
		<<", BlockSize="<<BlockSize;_probeTbl.size();
	val = sstr.str();
}

//--------------------------------------------------------------------------------------------		
namespace {
	//-----------------------------------------------------
    // Do sleep with all cancellation / shutdown disabled.
    void dowait(double dly) {
        Cosmos::CpuTickTime stime;
        while(Cosmos::CpuTickTime().time(stime) < dly);  // Burn the CPU while waiting.
    }
}

	//-----------------------------------------------------
    class DmyExcept : public std::exception {
    public:
        DmyExcept(double dly) {
            std::cout<<" Thread"<<pthread_self()<<" doing DmyException with freeze: "<<Cosmos::SecondsValue(dly)
                     <<" excState="<<(std::uncaught_exceptions() != 0)
                     <<std::endl;
            dowait(dly);
            int dmy;
            pthread_setcanceltype (PTHREAD_CANCEL_DEFERRED, &dmy);
            std::cout<<" Thread"<<pthread_self()<<" end of DmyException triggering exception."
                     <<" excState="<<(std::uncaught_exceptions() != 0)
                     <<std::endl;
        }
        virtual ~DmyExcept() throw() {
        }
        const char *what() { return "DmyDly executed"; }

    private: // Disallow exception assignment
        DmyExcept &operator=(const DmyExcept&);
    };

    class CBlocker {
        int _pstate;
    public:
        CBlocker(): _pstate(0) {
            pthread_setcanceltype (PTHREAD_CANCEL_DEFERRED, &_pstate);
        }
        ~CBlocker() {
            std::cout<<" Thread"<<pthread_self()<<" end of Cancelation blocker."
                     <<" excState="<<(std::uncaught_exceptions() != 0)
                     <<std::endl;
            if (std::uncaught_exceptions() != 0) return;
            int dmy;
            if (_pstate != PTHREAD_CANCEL_DEFERRED) pthread_testcancel();
            pthread_setcanceltype (_pstate, &dmy);
        }
        int priorState() const { return _pstate; }

        void doAction(double dly) {
            if (dly < 0) throw DmyExcept(-dly);
            else dowait(dly);
        }

    private: // Disallow copies of any kind.
        CBlocker(const CBlocker&);
        CBlocker &operator=(const CBlocker&);
    };
//-----------------------------------------------------

void ConfigCmds::doThrdFreeze(const Cosmos::Token&, double dlyval, Cosmos::CapContext&, bool)
{
    {
        CBlocker blockit;
        std::cout<<" Thread"<<pthread_self()<<" doing thread freeze for: "<<Cosmos::SecondsValue(dlyval)
                 <<std::endl;
        blockit.doAction(dlyval);
        std::cout<<" Thread"<<pthread_self()<<" end of freeze time, cancelation to be restored,"
                 <<" prior state="<<blockit.priorState()
                 <<std::endl;
    }
    std::cout<<" Thread"<<pthread_self()<<" end of freeze time, prior state restored,"
             <<" abortcheck state= "<<Cosmos::BaseAbort::CheckPoint()
             <<std::endl;

    COSMOS_ABORT_CHECK("CAP::ConfigCommands::ThreadFreeze","");
    std::cout<<" Thread"<<pthread_self()<<" end of freeze."<<std::endl;
}

void ConfigCmds::doThrdAbort(const Cosmos::Token&, double dlyval, Cosmos::CapContext&, bool)
{
    try {
        CBlocker blockit;
        std::cout<<" Thread"<<pthread_self()<<" doing thread abort for: "<<Cosmos::SecondsValue(dlyval)
                 <<std::endl;
        blockit.doAction(dlyval);
        std::cout<<" Thread"<<pthread_self()<<" end of abort time, cancelation to be restored,"
                 <<" prior state="<<blockit.priorState()
                 <<std::endl;
    }
    catch(std::exception &exc) {
        std::cout<<" Thread"<<pthread_self()<<" abort caught stdExc."
                 <<" abortcheck state= "<<Cosmos::BaseAbort::CheckPoint()
                 <<" val="<<exc.what()
                 <<std::endl;
    }
    catch(...) {
        std::cout<<" Thread"<<pthread_self()<<" abort caught ..."
                 <<" abortcheck state= "<<Cosmos::BaseAbort::CheckPoint()
                 <<" excState="<<(std::uncaught_exceptions() != 0)
                 <<std::endl;
        if (Cosmos::BaseAbort::CheckPoint()) 
            throw; // Continue cancelation on exception stack.
    }
    std::cout<<" Thread"<<pthread_self()<<" end of abort."
             <<std::endl;
}

void ConfigCmds::doThrdCancel(const Cosmos::Token&, double dlyval, Cosmos::CapContext&, bool)
{
    int dmy;
    pthread_setcanceltype (PTHREAD_CANCEL_ASYNCHRONOUS, &dmy);
    throw DmyExcept(dlyval);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
SiloCmds::Factory::Factory():
	CapFactory("Config.Silo")
{
 	add(new Cosmos::CapDriverSCallback<SiloCmds,SiloCmds::Factory>
		(tSilo, this, &SiloCmds::setName, &SiloCmds::getName, 0,&SiloCmds::getSilos));
 	add(new Cosmos::CapDriverSCallback<SiloCmds,SiloCmds::Factory>
		(tFacs, this, 0,0,0, &SiloCmds::getFacs));
 	add(new Cosmos::CapDriverSCallback<SiloCmds,SiloCmds::Factory>
		(tSDisp,this, &SiloCmds::doDisp, &SiloCmds::getDisp));
}

SiloCmds *SiloCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	SiloCmds *dvr(static_cast<SiloCmds*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new SiloCmds());
	return dvr;
}

SiloCmds::SiloCmds():
	CapDriver(*_siloFac)
{
}

void SiloCmds::getFacs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    std::set<std::string> sortNames;
    if (!_name.empty()) {
        const Cosmos::Silo &silo(Cosmos::Silo::Manager::getSilo(Cosmos::PooledString(_name.c_str())));

        for(Cosmos::Silo::Map::const_iterator itr(silo.begin()),
                etr(silo.end()); itr != etr; ++itr)
            sortNames.insert(itr->first.cString());
    }
    arr.resize(sortNames.size());
    int i(0);
    for(std::set<std::string>::const_iterator itr(sortNames.begin()), 
            etr(sortNames.end()); itr != etr; ++itr, ++i)
        arr[i] = *itr;
}

void SiloCmds::getSilos(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    const std::vector<Cosmos::PooledString> siloList(Cosmos::Silo::Manager::knownSilos());
    std::set<std::string> sortNames;
    int i(0);
    for(; i < siloList.size(); ++i)
        sortNames.insert(siloList[i].cString());
    arr.resize(sortNames.size());
    i = 0;
    for(std::set<std::string>::const_iterator itr(sortNames.begin()), 
            etr(sortNames.end()); itr != etr; ++itr, ++i)
        arr[i] = *itr;
}

void SiloCmds::doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	Cosmos::Silo::Manager::display(std::cout);
}

void SiloCmds::getDisp (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream detail;
	Cosmos::Silo::Manager::display(detail);
	val = detail.str();
}

//--------------------------------------------------------------------------------------------
