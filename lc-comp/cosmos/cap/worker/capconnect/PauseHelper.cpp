/*************************************************************************\    
* (c) Copyright 2023-2023 Cohu Inc, unpublished work.                     *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/    
#include "PauseHelper.h" // 1st include to assure can build standalone
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cosmlib/thread_support/Mutex.h"

using namespace LTXC;
using Cosmos::CapConnect::PauseHelper;

namespace {
    enum { NoWait = 0, Waiting = 1 };
    class PH_Root {
        Cosmos::Mutex                  _mu;
        Cosmos::Mutex::WakeupCondition _wakeFlag;
        std::vector<PauseHelper*>      _knownHandles;

        PH_Root() { }
        ~PH_Root() {}
    public:
        static PH_Root &get() {
            static PH_Root *self(new PH_Root()); // Compiler assure thread-safe instantiation.
            return *self;
        }
        Cosmos::Mutex &getMu() { return _mu; }

        std::vector<std::string> knownHandles() {
            std::vector<std::string> nlist;
            Cosmos::Mutex::Lock lock(_mu);
            for(auto hdl : _knownHandles)
                nlist.push_back(hdl->name());
            return nlist;
        }

        std::vector<std::string> waitingHandles() {            
            std::vector<std::string> nlist;
            Cosmos::Mutex::Lock lock(_mu);
            for(auto hdl : _knownHandles)
                if (hdl->getState() & Waiting)
                    nlist.push_back(hdl->name());
            return nlist;
        }

        void wakeHandle(const std::string &name) {
            Cosmos::Mutex::Lock lock(_mu);
            for(auto hdl : _knownHandles)
                if (hdl->name() == name) {
                    hdl->setState(NoWait);
                    break;
                }
            _wakeFlag.broadcast(); // Every waiting thread will wake up and check status / timeout.
        }

        void addHandle(PauseHelper *rhs, bool activate) {
            if (!rhs) return;
            Cosmos::Mutex::Lock lock(_mu);
            rhs->setState(activate?Waiting:NoWait);
            for(auto hdl : _knownHandles)
                if (hdl == rhs) return; // already in list, should not happen
            // Need to add item. 
            _knownHandles.push_back(rhs);
        }

        void removeHandle(PauseHelper *rhs) {
            if (!rhs) return;
            Cosmos::Mutex::Lock lock(_mu);
            rhs->setState(NoWait);
            for(auto itr(_knownHandles.begin()), etr(_knownHandles.end()); itr != etr; ++itr)
                if ((*itr) == rhs) { // Find iterator for this item
                    (*itr) = 0; // Clear entry from table.
                    break;
                }
            while(!_knownHandles.back()) // Remove trailing empty items from table, without returning memory.
                _knownHandles.pop_back(); 
        }

        bool waitFor(PauseHelper *rhs, double tout) {
            if (!rhs) return false;
            int usDly(tout*1e6); // Convert to usec integer value.
            if (usDly < 0) usDly = 0;
            Cosmos::MicroSecDelay tDly(usDly);
            Cosmos::Mutex::Lock lock(_mu);
            while(rhs->getState() & Waiting) {
                if (tout < 0) tDly |= 20000; // with no timeout set to 20ms wakeup polling.
                _wakeFlag.wait(_mu, tDly);
                if ((tout > 0) && tDly.isDone())
                    break;
            }
            return !(rhs->getState() & Waiting);
        }

        void activate(PauseHelper *rhs) {
            Cosmos::Mutex::Lock lock(_mu);
            rhs->setState(Waiting);
        }
        void terminate(PauseHelper *rhs) {
            Cosmos::Mutex::Lock lock(_mu);
            rhs->setState(NoWait);
        }

        PH_Root(const PH_Root&) = delete; // No copies
        PH_Root &operator=(const PH_Root&) = delete; // No assignment
    };
    //======================================================================

    class PauseCmds : public Cosmos::CapDriver {
		std::string _name;

		PauseCmds(Cosmos::CapFactory&);
		~PauseCmds() {} // Only deletable by base-class destroy method.

		void setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
			_name = val;
		}
		void getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val = _name;
		}
        void getKnown(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            auto hlist(PH_Root::get().knownHandles());
            arr.resize(hlist.size());
            for(unsigned i(0); i < hlist.size(); ++i)
                arr[i] = hlist[i];
        }
        void getWait(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            auto hlist(PH_Root::get().waitingHandles());
            arr.resize(hlist.size());
            for(unsigned i(0); i < hlist.size(); ++i)
                arr[i] = hlist[i];
        }
		void doWake(const Cosmos::Token&, const std::string& val, Cosmos::CapContext&, bool) {
            PH_Root::get().wakeHandle(val);
        }

	public:
		class Factory : public Cosmos::CapFactory {
            Cosmos::CapImpl::DriverDesc _descr;
		public:
			Factory(); // Impl needs to follow all static object instantiations.
			~Factory() { }
			const Cosmos::CapImpl::DriverDesc &getDescription() const { return _descr; }
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			PauseCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			Factory(const Factory&) = delete; // No copies
			Factory &operator=(const Factory&) = delete; // No assignment
		};
		PauseCmds(const PauseCmds&) = delete; // No copies
		PauseCmds &operator=(const PauseCmds&) = delete; // No assignment
	};

	Cosmos::CapImpl::CallbackToken tName ("Name",  "Name of item to wake");
	Cosmos::CapImpl::CallbackToken tKnown("Known", "Known PauseHandles for process");
	Cosmos::CapImpl::CallbackToken tWake ("Wake",  "Wake named item, get waiting items");

	PauseCmds::Factory pauseFac; // Instanciate the factory, callBack tokens are now available.
}

//-----------------------------------------------------------------------------
PauseCmds::Factory::Factory():
    CapFactory("CapDebug.Pause"),
	_descr("PauseHelper for multi-process/thread applications. ")
{
	add(new Cosmos::CapDriverSCallback<PauseCmds,PauseCmds::Factory>(tName, this,&PauseCmds::setName, &PauseCmds::getName));
	add(new Cosmos::CapDriverSCallback<PauseCmds,PauseCmds::Factory>(tKnown,this,0,0,0,&PauseCmds::getKnown));
	add(new Cosmos::CapDriverSCallback<PauseCmds,PauseCmds::Factory>(tWake, this,&PauseCmds::doWake,0,0,&PauseCmds::getWait));
}

PauseCmds *PauseCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
    PauseCmds *dvr = static_cast<PauseCmds*>(cxt.getDriver(this));
    if (!dvr) cxt.setDriver(this, dvr = new PauseCmds(*this));
    return dvr;
}

PauseCmds::PauseCmds(Cosmos::CapFactory &fac):
    CapDriver(fac)
{
}

//-----------------------------------------------------------------------------
PauseHelper::PauseHelper(const std::string &name, bool activate):
    _name(name), _state(NoWait) // Init to noWait
{
    PH_Root::get().addHandle(this, activate);
}

PauseHelper::~PauseHelper()
{
    PH_Root::get().removeHandle(this);
}

bool PauseHelper::waitForContinue(double tout)
{
    return PH_Root::get().waitFor(this, tout);
}

void PauseHelper::reactivate()
{
    PH_Root::get().activate(this);
}

void PauseHelper::terminate()
{
    PH_Root::get().terminate(this);
}

//-----------------------------------------------------------------------------
