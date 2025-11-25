/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "EvsEventHandler.h" // Assure can compile standalone.
#include "cap/worker/driver/CapDriverCapability.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/testerbus/capconnect/EventCap.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "cosmos/cosmlib/string_util/EnvAccess.h"
#include "cosmos/cosmlib/thread_support/ThreadTagger.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "ThctlImaFabric.h" // For TimeCorrolator, Mirror Evs-EVLog status bits.
#include "XDB/Phoenix/derived/registers/THCTL.h"

#include <iomanip>
#include <sys/time.h>

using namespace LTXC;
using Phoenix::EvsEventHandler;

//-----------------------------------------------------------------------------------
namespace {

	// NOTE: SPR189430, with fix to handle interrupt exception in evLogReader during dmaRead.
	//  This should result in the EventCapture enable to always capable to be active.

	// Any changes on enum also modify the description/help usage in /vobs/idrivers/config/python_helpers/EventDisplay.py
	enum {
		EVF_OPC_SYNCDBS  = 0x001,
		EVF_OPC_STARTPAT = 0x002,
		EVF_OPC_RESUME   = 0x004,
		EVF_OPC_STOP     = 0x008,
		EVF_OPC_DONE     = 0x010,
		EVF_OPC_FRAME    = 0x020,
		EVF_OPC_RES7     = 0x040,
		EVF_OPC_RES8     = 0x080, // reflection tag bit
		EVF_OPC_MASK     = 0x0FF,
		EVF_OPC_DFLT     = 0x0CF, // Same as HW default, all enabled except DONE/FRAME.
		EVF_BP_EVENTS    = 0x100,
                EVF_FLGS_DFLT = EVF_BP_EVENTS | EVF_OPC_DFLT // Enable all. SPR189860 fixed evlog reader problem that caused prior issues.
	};
	// To enable logging of opcode events:
	// setenv UTL_EVENT_CAPTURE_ENABLE intVal
	// where intVal is the bits of the events to log (see enum above) in INTEGER form
	int _eventEnableFlags(Cosmos::EnvAccess::getInt("UTL_EVENT_CAPTURE_ENABLE", EVF_FLGS_DFLT));

	const Cosmos::Token _evsCapPath ("hw.THCTL.EventDebug");

	Cosmos::CapImpl::DriverDesc _evsCapDescription("\
hw.THCTL:EVS driver:  Provides debug access to the active event Folder on the system.");

	Cosmos::CapImpl::CallbackToken tFolder("Folder", "Provides debug access to active folder(s).");

	// EvsBus CAP driver 
	class EvsEvCap : public Cosmos::CapDriver {
		~EvsEvCap() {} 

		std::string _fName;

		EvsEvCap();

		void setFName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool) {
			_fName = val;
		}
		const Cosmos::CapRoute::Node *getFolder(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		void listFolders(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

	public:
		//----------------------------------------------------
		// All access is thru registered cap interface which is
		//  managed by our Factory which is only object with access.
		class Factory : public Cosmos::CapFactory {

			// typedef must exactly match _activeFolders type in EvsEventHandler.
			typedef std::set<Core::EventFolder*> lclActiveFolders;
			const lclActiveFolders *_activeList;
			Cosmos::Mutex          *_listMutex; // Carefull locking this will suspend the running Test-program.

			std::string _uniqueFName(const Core::EventFolder &fld) {
				std::stringstream fname;
				fname<<"Uid"<<fld.getUid()<<"_"<<fld.getName();
				return fname.str();
			}

		public:
			~Factory() {}

			//-----------------------------------------------------------------------
			Factory(): CapFactory(_evsCapPath.c_str()),
					   _activeList(0), _listMutex(0) {
				// Register our callbacks.
				Cosmos::CapDriverAnyCallback<EvsEvCap,EvsEvCap::Factory> *fldCb;
				add(fldCb = new Cosmos::CapDriverAnyCallback<EvsEvCap,EvsEvCap::Factory>(tFolder,this));
				fldCb->addArea(0,&EvsEvCap::getFolder);
				fldCb->addS(&EvsEvCap::setFName,0,0,&EvsEvCap::listFolders);
			}

			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			const Cosmos::CapImpl::DriverDesc &getDescription() const { return _evsCapDescription; }

			Factory *factoryTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) { 
				return this; 
			}
			EvsEvCap *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) {
				EvsEvCap *dvr(static_cast<EvsEvCap*>(cxt.getDriver(this)));
				if (!dvr) cxt.setDriver(this, dvr = new EvsEvCap());
				return dvr;
			}

			void stuffControl(Cosmos::Mutex &mu, const lclActiveFolders &lst) {
				_activeList = &lst;
				_listMutex  = &mu;
			}

			typedef std::set<std::string> NameSet;
			void getNames(NameSet &names) {
				if (!_listMutex) return;
				Cosmos::Mutex::Lock lock(*_listMutex);
				for(lclActiveFolders::const_iterator itr(_activeList->begin()), 
						etr(_activeList->end()); itr != etr; ++itr) {
					names.insert(_uniqueFName(**itr));
				}
			}

			const Core::EventFolder *findFolder(const std::string &name) {
				if (!_listMutex || name.empty()) return 0;
				Cosmos::Mutex::Lock lock(*_listMutex);
				for(lclActiveFolders::const_iterator itr(_activeList->begin()), 
						etr(_activeList->end()); itr != etr; ++itr) {
					if (name == _uniqueFName(**itr)) return *itr;
				}
				return 0;
			}

		private: // Disallow any copies.
			Factory(const Factory&);
			Factory &operator=(const Factory&);
		};

	private: // Disallow copies of any kind.
		EvsEvCap(const EvsEvCap&);
		EvsEvCap &operator=(const EvsEvCap&);
	};
	EvsEvCap::Factory _evsEvFac;

	EvsEvCap::EvsEvCap(): 
		CapDriver(_evsEvFac) {
	}
	const Cosmos::CapRoute::Node *EvsEvCap::getFolder(const Cosmos::Token&, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) {
		const Core::EventFolder *fldr(_evsEvFac.findFolder(_fName));
		if (fldr)
		    return Core::TesterBus::Cap::EventFldCap::Factory::stuff(rhs, *fldr);

		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Active Folder not found"), 
						  ("Requested name:"+_fName));
	}
	void EvsEvCap::listFolders(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
		Factory::NameSet names;
		_evsEvFac.getNames(names);

		int i(0);
		arr.resize(names.size());
		for(Factory::NameSet::const_iterator itr(names.begin()), eitr(names.end()); itr != eitr; ++itr, ++i)
			arr[i] = *itr;
	}

	//----------------------------------------------------------------------------
	//----------------------------------------------------------------------------
    enum { 
        EvTagOp_Id   = 0x800,
        EvTagOp_Mask = 0xF00,
        EvTagId_Mask = 0x0FF,
        EvTagId_Inc  = 0x100
    };

	const Cosmos::BitMask _eventMask ("  64- 127"); // Event #s are contiguous for simple < checking.
	const Cosmos::BitMask _pollMask  (" 128- 255"); 
	const Cosmos::BitMask _syncMask  (" 256- 511"); //  Base matches SyncOPC  *256
	const Cosmos::BitMask _startMask (" 512- 767"); //  Base matches StartOPC *256
	const Cosmos::BitMask _resumeMask(" 768-1023"); //  Base matches  "  *256
	const Cosmos::BitMask _stopMask  ("1024-1279"); //  Base matches  "  *256
	const Cosmos::BitMask _doneMask  ("1280-1535"); //  Base matches  "  *256
	const Cosmos::BitMask _cgenMask  ("1536-2047"); // arbitrary position
	const Cosmos::BitMask _frameMask ("2048-2111"); //  Base matches FrameOPC *64

	// MSync codes Opcode 9*256. Are hard-wired by HW-MSYNC type and cannot be SW assigned.
	// We keep this space clear and map it to the eventMap only during generation events.
	const Cosmos::BitMask _msyncHide ("2304-2559");

	bool startupMode(true);
	EvsEventHandler *_selfReference(0);

	// Library protection interface, instantiated at end of cpp module.
	class ProtectSelfEvs {
	public:
		ProtectSelfEvs() {
			Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
				<<1<<"PHX_THCTL::EvsEventHandler: Library loaded"<<std::endl;
		}
		~ProtectSelfEvs() {
			EvsEventHandler *ehandle(_selfReference);
			if (ehandle) 
				ehandle->shutdown();

			Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
				<<1<<"PHX_THCTL::EvsEventHandler: Library unloaded:"<<ehandle<<std::endl;
		}
	};

	// Last object in file, unloaded first on DLL exit.
	//  Assure we deactivate our threads when we exit.
	ProtectSelfEvs _unloadShutdown;
}

//-----------------------------------------------------------------------------------
EvsEventHandler::EvsLogEvent::~EvsLogEvent()
{
}

EvsEventHandler::EvsLogEvent::EvsLogEvent(): 
	_cpuOp(0), _eSet(0), _eClr(0), _time(0)
{
}

EvsEventHandler::EvsLogEvent::EvsLogEvent(unsigned int op, Cosmos::ulong64 es, Cosmos::ulong64 ec, double time):
	_cpuOp(op), _eSet(es), _eClr(ec), _time(time)
{
}

EvsEventHandler::EvsLogEvent::EvsLogEvent(const EvsEventHandler::EvsLogEvent &rhs): 
	_cpuOp(rhs._cpuOp), _eSet(rhs._eSet), _eClr(rhs._eClr), _time(rhs._time)
{
}

EvsEventHandler::EvsLogEvent &EvsEventHandler::EvsLogEvent::operator=(const EvsEventHandler::EvsLogEvent &rhs)
{
	if (this != &rhs) {
		_cpuOp = rhs._cpuOp;
		_eSet  = rhs._eSet;
		_eClr  = rhs._eClr;
		_time  = rhs._time;
	}
	return *this;
}

bool EvsEventHandler::EvsLogEvent::hasContent() const 
{
	return (_cpuOp != 0) || (_eSet != 0) || (_eClr != 0);
}

const char *EvsEventHandler::EvsLogEvent::getCpuOpName(unsigned int op)
{
	switch ((op / 256) & 0x1f) {
	case 0x0: return "*NUL*0*";
	case 0x1: return "SYNC";
	case 0x2: return "START";
	case 0x3: return "RESUME";
	case 0x4: return "STOP";
	case 0x5: return "DONE";
	case 0x6: return "*RES*6*";
	case 0x7: return "*RES*7*";
	case 0x8: return "*RES*8*";
	case 0x9: return "MSYNC";
	case 0xa: return "*RTM*A*";
	case 0xb: return "*CRC*B*";
	case 0xc: return "*EXO*C*";
	case 0xd: return "*NOP*D*";
	case 0xf: return "*FFR*F*";
	case 0x1f: if (op == EvsOVFEvent) return "**EVLog-OVF";
	default: return "*ILL*X*";
	}
}

namespace LTXC { namespace Phoenix {
	std::ostream &operator<<(std::ostream &ostr, const EvsEventHandler::EvsLogEvent &logE) {
		ThctlImaFabric::TimeCorrolator::Reference().printTime(ostr, logE.getTime());
		if (!logE.hasContent()) ostr<<": -NoContent-";
		else {
			ostr<<":";

			if (logE.getCpuOp()!=0) {
				ostr<<" "<<logE.getCpuOpName(logE.getCpuOp());
				if (logE.getCpuOp()==EvsEventHandler::EvsOVFEvent) ostr<<"**";
				else ostr<<"["<<(int)(logE.getCpuOp()&0xff)<<"]";
			}
			if ((logE.getEvSet() != 0) || 
				(logE.getEvClr() != 0)) {
				Cosmos::BitMask msk;
				if (logE.getEvSet() != 0) {
					msk.insert(64,logE.getEvSet()); // Offset to 64 to match allocation values.
					if (logE.getEvClr() != 0)
						ostr<<" Event(Set)="<<msk;
					else 
						ostr<<" Event="<<msk;
				}
				if (logE.getEvClr() != 0) {
					msk.insert(64,logE.getEvClr()); // Offset to 64 to match allocation values.
					if (logE.getEvSet() != 0) ostr<<" ";
					else ostr<<" Event";
					ostr<<"(Clr)="<<msk;
				}
			}

			if (logE.getEvSet() != 0) {
				Cosmos::BitMask msk;
				msk.insert(64,logE.getEvSet()); // Offset to 64 to match allocation values.
				ostr<<" Events="<<msk;
			}
		}
		return ostr;
	}
}}

//-----------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------
EvsEventHandler::EvLogBuffer::EvLogBuffer():
	_evFifo(0), _dValid(false), _evBase(0), _evCur(0)
{
}

EvsEventHandler::EvLogBuffer::~EvLogBuffer()
{
}

void EvsEventHandler::EvLogBuffer::init(EvsEventHandler::EvLogFifo &efifo, int bsize)
{
	_buffer.resize(bsize);		// Init our info and add to free list.
	_dValid = false;
	_polled = 0;
	_evFifo = &efifo; 
	_evFifo->pushFree(this);
}

void EvsEventHandler::EvLogBuffer::setValid(bool flg)
{
	_dValid = flg;
}

void EvsEventHandler::EvLogBuffer::incRefCount()
{
	_inUse.inc();
}

void EvsEventHandler::EvLogBuffer::syncEvRtc()
{
	ThctlImaFabric::TimeCorrolator::Reference().syncEvRtc(_evBase, _evCur);
}

void EvsEventHandler::EvLogBuffer::destroy()
{
	if (_inUse.dec()) { // Going free, clears prior data.
		_dValid = false;
		_polled = 0;
		_evFifo->pushFree(this);
	}
}

//-----------------------------------------------------------------------------------
EvsEventHandler::EvLogFifo::EvLogFifo()
{
}

EvsEventHandler::EvLogFifo::~EvLogFifo()
{
}

void EvsEventHandler::EvLogFifo::pushFree(EvsEventHandler::EvLogBuffer *buf)
{
	_freeFifo.push(buf);
}

EvsEventHandler::EvLogBufPtr EvsEventHandler::EvLogFifo::popFree()
{
	EvsEventHandler::EvLogBuffer *buf(0);
	while (true)				// Wakeup every 10sec 
		if (_freeFifo.popWait(&buf,10000)) 
			break;
	return buf; // Put in ptr which incs ref-count, so destroy adds back to freeFifo.
}

void EvsEventHandler::EvLogFifo::pushReady(const EvsEventHandler::EvLogBufPtr &ptr)
{
	EvsEventHandler::EvLogBuffer *buf(ptr.get());
	if (ptr.valid()) {
		buf->incRefCount();			// Inc ref count while in Ready Fifo.
		_readyFifo.push(buf);
	}
}

EvsEventHandler::EvLogBufPtr EvsEventHandler::EvLogFifo::popReady()
{
	EvsEventHandler::EvLogBuffer *buf(0);
	while (true)				// Wakeup every 10sec 
		if (_readyFifo.popWait(&buf,10000)) 
			break;
	EvsEventHandler::EvLogBufPtr ptr(buf);
	if (ptr.valid())
		buf->destroy(); // Decrement our reference **After Ptr adds one**
	return ptr;
}

//-----------------------------------------------------------------------------------
EvsEventHandler::EvLogReader::EvLogReader(Core::RegisterBus &bus, EvsEventHandler::EvLogFifo &fifo):
	BasicThread("PhxEvLogReader"), _evFifo(fifo), _evsBus(bus),
	_dataAva(bus.getStatusItem(EvsCtl_Mirror::EVDAT_AVA)),
    _waitForExc(0), _dmaReadExc(0), _waitForUnk(0), _dmaReadUnk(0),
	_evLogAccess((std::string(__FILE__)+"_EvReader").c_str()), 
	_readerActive(false)
{
	_evFilterMsk.whole = 0;
}

EvsEventHandler::EvLogReader::~EvLogReader()
{
	shutdown(); // Assure thread shutdown before our object data is disposed.
}

void EvsEventHandler::EvLogReader::activateReader(bool onFlg)
{
	startupMode = false; // No-longer in startupMode if called, someone has taken control.

	if (onFlg && !isRunning())
		startup();				// Startup mechanism prior to enable.
	
	Cosmos::Mutex::Lock lock(_evLogAccess);
	_readerActive = onFlg;
	if (_readerActive)
		_evLogAccess.signal(); // Wake up other end, we are active.
}

void EvsEventHandler::EvLogReader::Exec()
{
	Core::HwStatus::EventTbl evTbl;
	Core::HWContext hwc;		// Create a standalone context we will live in.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_evsBus);

	Cosmos::CpuTickTime refTime;
	while(!isInShutdown()) {
		Cosmos::CpuTickTime curTime; // Wait 250ms per loop no polling, 50us if polling.
		double waitTime(_pollList.empty() ? 250e-3 : 50e-6);
		waitTime -= curTime.time(refTime);
		if (waitTime < 1e-12) waitTime = 0;
		refTime=curTime;		// Set time for next loop.
		if (_pollList.empty() || (waitTime > 20e-6)) {
			// Table must be re-stuffed for each entry to waitForEvent, to start from new condition.
			evTbl.push_back(Core::HwStatus::Event(_dataAva,Core::HwStatus::IsSet));
			try {
				static_cast<CpiRegBus&>(_evsBus.wrappedBus()).waitForEvent(evTbl, (int)(waitTime * 1e6));
			}
			catch(Cosmos::BaseException &exc) {
				if (!_waitForExc)
					_waitForExc = exc.duplicate();
			}
			catch(...) {
				_waitForUnk = true;
			}
			Cosmos::BaseException::clearException();
			evTbl.pop_back(); // Pop item off of table for next time through.
		}

		Cosmos::MicroSecDelay wakeupTimeout(5000000); // Assure we are activated (5sec wakeup)
		Cosmos::Mutex::Lock lock(_evLogAccess);     // and have evLogAccess capability.
		// Loop until timeout or we have activated.
		//  Spurious wakeup can occur so need handled here.
		while (!_readerActive && 
			   (_evLogAccess.wait(wakeupTimeout)));

		if (_readerActive && 
			(_dataAva->isSet() || !_pollList.empty())) { // Assure we have something to check.
			EvLogBufPtr bufPtr(_evFifo.popFree()); // Get buffer and init to empty/0.
			if (!bufPtr.valid()) continue;
			tagThreadState(RunState); // We are active, note it.

			if (_dataAva->isSet()) { // Assure data is still available.
				try {
					reg.write(THCTL::SEG1::EVS::EVLOG_CSR, THCTL::SEG1::EVS::EVLOG_CSR_ADR_WE);
					reg.dmaRead(THCTL::SEG1::EVS::EVLOG, bufPtr->getBuffer());
				}
				catch(Cosmos::BaseException &exc) {
					if (!_dmaReadExc)
						_dmaReadExc = exc.duplicate();
				}
				catch(...) {
					_dmaReadUnk = true;
				}
				Cosmos::BaseException::clearException();
				// set buffer for processing.  If the dma was interrupted, the buffer could still have some valid data.
				// The evLog is a FIFO so if we can we need to process what we can.  If we throw away data it cannot be recovered.
				bufPtr->setValid(true);
			}
			bufPtr->syncEvRtc(); // Sync to EvRTC for our data, both EvLog and polled data.
			if (!_pollList.empty())
				for(PolledActions::const_iterator itr(_pollList.begin()), 
						eitr(_pollList.end()); itr != eitr; ++itr)
					if ((*itr)->getCpuStatus().hasTransitioned()) // Mark event occurance.
						bufPtr->getPolledMask() +=
							(static_cast<const ImaEvent&>((*itr)->getMessage())).getAssignedId();

			_evFifo.pushReady(bufPtr); // Hand over to processing thread.
			tagThreadState(WaitState); // Done, wait for next data in HW.
		}
	}
}

void EvsEventHandler::EvLogReader::setEvFilter(Core::HWContext &hwc, Cosmos::ulong64 evMask, bool onFlg)
{
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1::EVS;
	reg.setRegisterBus(_evsBus);
	Cosmos::Mutex::Lock lock(_evLogAccess); // Assure we have evLogAccess capability.
	if (onFlg) _evFilterMsk.whole |=  evMask;
	else       _evFilterMsk.whole &= ~evMask;
	reg.write(EVLOG_CSR, EVLOG_CSR_ADR_WE);
	reg.write(EVLOG_FTR, _evFilterMsk.i[0]);
	reg.write(EVLOG_FTR, _evFilterMsk.i[1]);
	reg.write(EVLOG_FTR,    0xffffffff); // Enable CPU / Done opcodes.
	reg.write(EVLOG_FTR,             0); // NOP to maintain by4 alignment.
	hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
}

Cosmos::ulong64 EvsEventHandler::EvLogReader::toBeRecorded() const
{
	return _evFilterMsk.whole;
}

void EvsEventHandler::EvLogReader::updatePoller(const Core::EventMessage::ActionList &list, bool add)
{
	Cosmos::Mutex::Lock lock(_evLogAccess); // Assure we have evLogAccess capability.
	for(unsigned int i(0); i < list.size(); ++i) 
		if (list[i]->needsCpuPoll()) {
			if (add) _pollList.insert(list[i]);
			else     _pollList.erase (list[i]);
		}
}

bool EvsEventHandler::EvLogReader::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool errStat(false);
    int slotId(Core::Resource(_evsBus.getRsrcId()).getFirstResourceItem().getSlotId());
    Cosmos::BaseException *exc(_waitForExc);
    if (exc) {
        _waitForExc = 0;
        errStat = true;
        std::ostringstream detail;
        detail<<"EvsEventHandler::EvLogReader::waitForEvent exception:"<<exc->getErrorData().getDetail();
        for(auto const &serr : exc->getSubErrors())
            detail<<"\n "<<serr.getDetail();
        estat.insertError(slotId, 0x40000010, detail.str());
        delete exc;
    }
    exc = _dmaReadExc;
    if (exc) {
        _dmaReadExc = 0;
        errStat = true;
        std::ostringstream detail;
        detail<<"EvsEventHandler::EvLogReader::dmaRead exception:"<<exc->getErrorData().getDetail();
        for(auto const &serr : exc->getSubErrors())
            detail<<"\n "<<serr.getDetail();
        estat.insertError(slotId, 0x40000010, detail.str());
        delete exc;
    }

    if (_waitForUnk) {
        errStat = true;
        _waitForUnk = 0;
        std::ostringstream detail;
        detail<<"EvsEventHandler::EvLogReader::waitForEvent unknown exception:";
        estat.insertError(slotId, 0x40000010, detail.str());
    }
    if (_dmaReadUnk) {
        errStat = true;
        _dmaReadUnk = 0;
        std::ostringstream detail;
        detail<<"EvsEventHandler::EvLogReader::dmaRead unknown exception:";
        estat.insertError(slotId, 0x40000010, detail.str());
    }
    return errStat;
}

//-----------------------------------------------------------------------------------
EvsEventHandler::EvsThread::EvsThread(EvsEventHandler::EvsControl &ctl, EvsEventHandler::EvLogFifo &fifo):
	BasicThread("PhxEvsHandler"), _evsControl(ctl), _evsHandler(0), _evFifo(fifo)
{
	startup();
}

EvsEventHandler::EvsThread::~EvsThread()
{
	shutdown(); // Assure thread shutdown before our object data is disposed.
}

void EvsEventHandler::EvsThread::setHandler(EvsEventHandler &hndl)
{
	_evsHandler = &hndl;
}

// Once EvsHander is created, the EvsThread runs until killed (process termination). 
void EvsEventHandler::EvsThread::Exec()
{
	Cosmos::BitMask pollErr;
	while(!isInShutdown()) {
		tagThreadState(WaitState); // Waiting for buffer to process.
		EvLogBufPtr bufPtr(_evFifo.popReady());
		if (!bufPtr.valid()) continue;
		tagThreadState(RunState); // Have Buffer to process.

		if (bufPtr->isValid()) { // Process EVLog data if valid.
			double evMax, evLsb;
			ThctlImaFabric::TimeCorrolator::Reference().getEvRtcControl(evLsb,evMax);
			// The buffer includes an evRTC reference.	
			//  Adjacent syncs are expected to be spacially located within 
			//  one evRTC over-flow (671ms) from one another.  
			//  This allows very quick conversion for all events in the buffer.
			double evBase(bufPtr->getRtcBase());
			double evCur(bufPtr->getRtcCur());
			Cosmos::ArrayOfInt &evData(bufPtr->getBuffer());
			// EVLog entry= 8x32bit words to maintain Binary alignment.
			//  [0,1] = Event change flag.
			//  [2,3] = Event state.
			//  [4,5] = Not used.
			//  [6]   = CpuOpcode
			//  [7]   = Rtc + valid flag (bit31).
			for(int i(0); i < evData.size(); i +=8) {
				unsigned int rtc(evData[i+7]);
				if (rtc & 0x80000000) { // Only process the valid entries.
					rtc &= THCTL::SEG1::EVS::ERTC_DAT; // Mask to valid RTC value.
					double evTime(rtc * evLsb); 
					if (i == 0) { // Entry 0, evTime SB Lt rtcCur.
						if (evTime >= evCur) evBase -= evMax;
					} // Otherwise watch for evTime wrapping.
					else if (evTime < evCur) evBase += evMax;
					evCur = evTime;	// CurrTime is event time.
					evTime += evBase; // Make EvTime relative to Process Reference.

					unsigned int firstErr(0);
					unsigned int opErr(0);
					EvSplitter eChng, eStat, eSet, eClr;
					eChng.t[0] = evData[i+0];
					eChng.t[1] = evData[i+1];
					eStat.t[0] = evData[i+2];
					eStat.t[1] = evData[i+3];
					eSet.w = 0;
					eClr.w = 0;

					// Process event, recording it to the appropriate EventMessage.
					unsigned int cpuOp(evData[i+6] & 0xfff); // CPU-Flag codes
					_evsControl.recordEvent(EvsLogEvent(cpuOp, eChng.w&eStat.w, eChng.w&~eStat.w, evTime));
					if (cpuOp != 0) {
						if (!_evsControl.recordOpEvent(cpuOp,evTime))
							opErr = firstErr = cpuOp;
					}
					for(unsigned int msk(evData[i+0]), bit(1), eCode(64); msk!=0; bit*=2, eCode++)
						if (msk & bit) {
							msk &= ~bit;	// Knock bit out.
							if (!_evsControl.recordMessage(eCode, (evData[i+2] & bit), evTime)) {
								if (evData[i+2] & bit) eSet.t[0] |= bit;
								else                   eClr.t[0] |= bit;
								if (!firstErr) firstErr = eCode;
							}
						}
					for(unsigned int msk(evData[i+1]), bit(1), eCode(96); msk!=0; bit*=2, eCode++)
						if (msk & bit) {
							msk &= ~bit;	// Knock bit out.
							if (!_evsControl.recordMessage(eCode,(evData[i+3] & bit),evTime)) {
								if (evData[i+3] & bit) eSet.t[1] |= bit;
								else                       eClr.t[1] |= bit;
								if (!firstErr) firstErr = eCode;
							}
						}
					
					// All processed, record any errors.
					if (firstErr !=0 ) {
						_evsControl.recordError(EvsLogEvent(opErr, eSet.w, eClr.w, evTime));
						_evsHandler->iThreadTraceError(evTime);
					}
				}
				evData[i+7] = 0; // clear this entry as processed.  Assists interrupted dma calls to skip prior data.
			}
		}
		// Now process the polled events.
		pollErr = 0;			// Clear out any errors.
		for(Cosmos::BitMask::iterator itr(bufPtr->getPolledMask().begin()); !itr.atEnd(); ++itr) {
			if (!_evsControl.recordMessage(*itr,true,bufPtr->getPolledTime()))
				pollErr += *itr;
		}
		if (!pollErr.empty()) {
			_evsControl.recordError(EvsLogEvent(pollErr.first(), 0, 0, bufPtr->getPolledTime()));
			_evsHandler->iThreadTraceError(bufPtr->getPolledTime());
		}
	}
}

//--------------------------------------------------------------------------
//-----------------------------------------------------------------------------------
EvsEventHandler::EvsControl::EvsControl():
	_cntrMutex((std::string(__FILE__)+"_EvsControl").c_str()), 
    _allocatedEvTag(0), _recievedEvTag(0)
{
	init();

	_evsEvFac.stuffControl(_cntrMutex, _activeFolders); // Allow CAP debug access to active "CONST" folders.  USER BEWARE
}

EvsEventHandler::EvsControl::~EvsControl()
{
}

void EvsEventHandler::EvsControl::recordEvent(const EvsEventHandler::EvsLogEvent &ev)
{
	_debugFifo.push(ev);
}

void EvsEventHandler::EvsControl::recordError(const EvsEventHandler::EvsLogEvent &ev)
{
	_errorFifo.push(ev);
}

int EvsEventHandler::EvsControl::dumpDebugFifo(std::ostream &ostr)
{
	int items(0);
	ostr<<"EVS EventLog Debug Fifo:";
	if (!_debugFifo.hasData()) ostr<<" is empty"<<std::endl;
	else {
		ostr<<std::endl;		
		double prev(0);
		EvsLogEvent logE;
		while(_debugFifo.pop(&logE)) {
			ostr<<logE;
			if (prev>0) ostr<<" Delta:"<<Cosmos::SecondsValue(logE.getTime()-prev);
			ostr<<std::endl;
			prev = logE.getTime();
			++items;
		}
	}
	return items;
}

int EvsEventHandler::EvsControl::dumpErrorFifo(std::ostream &ostr)
{
	if (!_errorFifo.hasData()) return 0;
	int items(0);
	ostr<<"EVS Error Fifo:"<<std::endl;		
	double prev(0);
	EvsLogEvent logE;
	while(_errorFifo.pop(&logE)) {
		ostr<<logE;
		if (prev>0) ostr<<" Delta:"<<Cosmos::SecondsValue(logE.getTime()-prev);
		ostr<<std::endl;
		prev = logE.getTime();
		++items;
	}
	return items;
}

bool EvsEventHandler::EvsControl::recordOpEvent(int evNum, double tMark)
{
    if ((evNum & EvTagOp_Mask) != EvTagOp_Id) 
        return recordMessage(evNum, true, tMark);

    Cosmos::Mutex::Lock lock(_cntrMutex);
    unsigned int tagOp = (evNum & EvTagId_Mask) | (_recievedEvTag & ~EvTagId_Mask);
    if (tagOp < _recievedEvTag) tagOp += EvTagId_Inc;
    if (tagOp > _allocatedEvTag) 
        tagOp = _allocatedEvTag; // Error condition, silently accept.
    _recievedEvTag = tagOp;
    _tagWake.broadcast(); // Signal any waiting threads a tag message was recieved.
	return true;
}

bool EvsEventHandler::EvsControl::recordMessage(int evNum, bool rec, double tMark)
{
	Cosmos::Mutex::Lock lock(_cntrMutex);
    EventMap::const_iterator fItr(_eventMap.find(evNum));
    if (fItr == _eventMap.end()) return false;
    if (!fItr->second) return false;
    if (rec) fItr->second->recordEvent(tMark);
	return true;
}

void EvsEventHandler::EvsControl::stuffMSyncId(ImaEvent &msg)
{
	if (msg.getType() == ImaEvent::EOpCpuMSync) {
		Cosmos::Mutex::Lock lock(_cntrMutex);
		_eventMap[msg.getHwId()] = &msg;
	}
}

unsigned int EvsEventHandler::EvsControl::getEventFlowTagId()
{
	Cosmos::Mutex::Lock lock(_cntrMutex);
    return _allocatedEvTag++;
}

void EvsEventHandler::EvsControl::waitForEventTagId(Core::HWContext &hwc, unsigned int tagId)
{
	Cosmos::Mutex::Lock lock(_cntrMutex);
    if (hwc.isSimMode()) {
        if (_recievedEvTag < tagId) 
            _recievedEvTag = tagId; 
    }
    else {
        Cosmos::MicroSecDelay tOut(1000000); // 10ms Time out max.
        while (_recievedEvTag < tagId) 
            if (!_tagWake.wait(_cntrMutex, tOut))
                break; // TimeOut forces exit.

        if (_recievedEvTag < tagId) {
            std::cout<<" EvsTimeOut: "<<tagId<<std::endl;
            _recievedEvTag = tagId; //  Force re-alignment in case of timeout.
        }
    }
}

//-------------------------------------------------------------------------
void EvsEventHandler::EvsControl::init()
{
	Cosmos::Mutex::Lock lock(_cntrMutex);
	_eventLines =0; // EventLines [ 64] = [  64- 127]
	_pollCodes  =0; // PollCodes  [128] = [ 128- 255]
	_syncCodes  =0; // SyncCodes  [255] = [ 256- 511]
	_startCodes =0; // StartCodes [255] = [ 512- 767]
	_resumeCodes=0; // ResumeCodes[255] = [ 768-1023]
	_stopCodes  =0;	// StopCodes  [255] = [1024-1279]
	_doneCodes  =0; // DoneCodes  [255] = [1280-1535]
	_cgenCodes  =0; // CGenCodes  [512] = [1536-2047]
	_frameCodes =0; // FrameCodes [ 64] = [2048-2111]
	_eventMap.clear();
	_activeFolders.clear();
	_errorFifo.flush();
	_debugFifo.flush();

	_syncCodes  += _syncMask.first();   // Pre-reserve operand0 since it is a HW noop.
	_startCodes += _startMask.first();  // Pre-reserve operand0 since it is a HW noop.
	_resumeCodes+= _resumeMask.first(); // Pre-reserve operand0 since it is a HW noop.
	_stopCodes  += _stopMask.first();   // Pre-reserve operand0 since it is a HW noop.
	_doneCodes  += _doneMask.first();   // Pre-reserve operand0 since it is a HW noop.
	_frameCodes += _frameMask.first();  // Pre-reserve operand0 since it is a HW noop.
}

int EvsEventHandler::EvsControl::assignId(Phoenix::ImaEvent &msg)
{
	if (msg.getType() == ImaEvent::EOpFail) 
		return 0;				// Fail events are not assigned.

	Cosmos::Mutex::Lock lock(_cntrMutex);
	int id(0);
	bool err(false);
	switch (msg.getType()) { // Assign first available of the proper type.
	case ImaEvent::EOpSync:    id = (_syncMask   - _syncCodes  ).first(); break;
	case ImaEvent::EOpStart:   id = (_startMask  - _startCodes ).first(); break;
	case ImaEvent::EOpResume:  id = (_resumeMask - _resumeCodes).first(); break;
	case ImaEvent::EOpStop:	   id = (_stopMask   - _stopCodes  ).first(); break;
	case ImaEvent::EOpEvent:   id = (_eventMask  - _eventLines ).first(); break;
	case ImaEvent::EOpDone:    id = (_doneMask   - _doneCodes  ).first(); break;
	case ImaEvent::EOpFrame:   id = (_frameMask  - _frameCodes ).first(); break;
	case ImaEvent::EOpCpuPoll: id = (_pollMask   - _pollCodes  ).first(); break;
	case ImaEvent::EOpCpuGen:  
	case ImaEvent::EOpCpuMSync:id = (_cgenMask   - _cgenCodes  ).first(); break;
	case ImaEvent::EOpUnalloc: return 0; // Unallocated events are not assigned
	default:
		std::stringstream detail;
		detail<<"Msg= "<<msg.getName()<<" typeCode="<<msg.getType();
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          "EventHandler::assignId: Invalid message type", detail.str());
	}
	// Check/allocate id.
	if      (id <  _eventMask.first()) err = true;
	else if (id <= _eventMask.last())  _eventLines  += id; 
	else if (id <= _pollMask.last())   _pollCodes   += id; 
	else if (id <= _syncMask.last())   _syncCodes   += id; 
	else if (id <= _startMask.last())  _startCodes  += id; 
	else if (id <= _resumeMask.last()) _resumeCodes += id; 
	else if (id <= _stopMask.last())   _stopCodes   += id; 
	else if (id <= _doneMask.last())   _doneCodes   += id; 
	else if (id <= _cgenMask.last())   _cgenCodes   += id; 
	else if (id <= _frameMask.last())  _frameCodes  += id; 
	else err = true;
	if (!err) {
		msg.assignId(id);
		_eventMap[id] = &msg;
		return id;
	}
	if (id < 0) {
		std::stringstream detail;
		detail<<"Event["<<msg.getUid()<<"]:"<<msg.getName()<<", type "<<msg.typeName();
		COSMOS_USER_THROW(Core::EventAllocationError, 
                          "EventHandler::assignId: Out of available id's", detail.str());
	}
	else {
		std::stringstream detail; 
		detail<<"Event["<<msg.getUid()<<"]:"<<msg.getName()<<", type "<<msg.typeName()
              <<", invalid id="<<id;
		COSMOS_USER_THROW(Core::EventAllocationError, 
                          "EventHandler::assignId: Allocation error", detail.str());
	}
}

void EvsEventHandler::EvsControl::releaseId(Phoenix::ImaEvent &msg)
{
	if (!_selfReference) return;
	Cosmos::Mutex::Lock lock(_cntrMutex);
	int id(msg.getAssignedId());
	if (!id) return;

	bool err(false); // Check/de-allocate id.
	if      (id <  _eventMask.first()) err = true;
	else if (id <= _eventMask.last())  _eventLines  -= id; 
	else if (id <= _pollMask.last())   _pollCodes   -= id; 
	else if (id <= _syncMask.last())   _syncCodes   -= id;
	else if (id <= _startMask.last())  _startCodes  -= id;
	else if (id <= _resumeMask.last()) _resumeCodes -= id;
	else if (id <= _stopMask.last())   _stopCodes   -= id;
	else if (id <= _doneMask.last())   _doneCodes   -= id; 
	else if (id <= _cgenMask.last())   _cgenCodes   -= id; 
	else if (id <= _frameMask.last())  _frameCodes  -= id; 
	else err = true;
	if (!err) {
		_eventMap[id] = 0; // Null EventMap out.
		if (msg.getType() == ImaEvent::EOpCpuMSync) {
			EventMap::iterator fItr(_eventMap.find(msg.getHwId()));
			if (fItr != _eventMap.end() && fItr->second == &msg)
				fItr->second = 0; // Also null out the MSync mapped HwId.
		}
		return;
	}
	EventMap::iterator fItr(_eventMap.find(id)); // Do not force create bad id.
	if (fItr != _eventMap.end()) fItr->second = 0; // Assure nulled out.

    //Run's in exception so release must guarentee completion without error.
}

void EvsEventHandler::EvsControl::registerFolder(Core::EventFolder &fld)
{
	Cosmos::Mutex::Lock lock(_cntrMutex);
	_activeFolders.insert(&fld);
}

void EvsEventHandler::EvsControl::releaseFolder(Core::EventFolder &fld)
{
	Cosmos::Mutex::Lock lock(_cntrMutex);
	_activeFolders.erase(&fld);
}

void EvsEventHandler::EvsControl::displayConfig(std::ostream &str, const EvLogReader &rdr)
{
	Cosmos::Mutex::Lock lock(_cntrMutex); // Make copy of data for display.
	Cosmos::BitMask evnL(_eventLines);  // EventLines [ 64] = [  64- 127]
	Cosmos::BitMask polC(_pollCodes);   // CpuPollCodes[128]= [ 128- 255]
	Cosmos::BitMask sycC(_syncCodes);   // SyncCodes  [256] = [ 256- 511]
	Cosmos::BitMask strC(_startCodes);  // StartCodes [256] = [ 512- 767]
	Cosmos::BitMask resC(_resumeCodes); // ResumeCodes[256] = [ 768-1023]
	Cosmos::BitMask stpC(_stopCodes);   // StopCodes  [256] = [1024-1279]
	Cosmos::BitMask donC(_doneCodes);   // DoneCodes  [256] = [1280-1535]
	Cosmos::BitMask genC(_cgenCodes);   // CpuGenCodes[512] = [1536-2559]
	bool rdrActive(rdr.isActive());
	Cosmos::BitMask rMsk; rMsk.insert(64, rdr.toBeRecorded());
	Cosmos::BitMask actEv(evnL);
	Cosmos::BitMask nRcd(evnL);
	nRcd  -= rMsk;
	actEv += sycC;
	actEv += strC;
	actEv += resC;
	actEv += stpC;
	actEv += donC;
	Cosmos::BitMask cpuEv(polC);
	cpuEv += genC;
	actEv += cpuEv;

	str<<"EvsEventSetup: NumActiveEvents="<<actEv.numBits()
	   <<", NotRecorded="<<nRcd.numBits()
	   <<", CpuBased="<<cpuEv.numBits()
	   <<", EvLogReader is "<<(rdrActive?"running.":"suspended.")
	   <<std::endl;
	rMsk = evnL - rMsk;
	if (evnL.any()) str<<" Events:"<<evnL<<";";
	if (nRcd.any()) str<<" NotRecord:"<<nRcd<<";";
	if (polC.any()) str<<" CpuPoll:"<<polC<<";";
	if (genC.any()) str<<" CpuGen:"<<genC<<";";
	if (evnL.any() || nRcd.any() ||
		polC.any() || genC.any())    str<<std::endl;
	if (strC.any()) str<<" Start:" <<strC<<";";
	if (stpC.any()) str<<" Stop:"  <<stpC<<";";
	if (resC.any()) str<<" Resume:"<<resC<<";";
	if (sycC.any()) str<<" DsqSync:"<<sycC<<";";
	if (donC.any()) str<<" DsqDone:"<<donC<<";";
	if (strC.any() || stpC.any() || resC.any() ||
		sycC.any() || donC.any()) str<<std::endl;
	if (!_activeFolders.empty()) {
		str<<"**ActiveFolders:"<<std::endl;
		for(ActiveFolders::const_iterator itr(_activeFolders.begin()), 
				etr(_activeFolders.end()); itr != etr; ++itr)
			(*itr)->displayConfig(str);
		str<<"**Overall Status:"<<std::endl;
	}
	lock.unlock();
	if (!dumpErrorFifo(str))
		str<<" No EventErrors since last display/clear."<<std::endl;
}

//------------------------------------------------------------------
EvsEventHandler::EvHelper::EvHelper():
	_par(0)
{
}

EvsEventHandler::EvHelper::~EvHelper()
{
}

void EvsEventHandler::EvHelper::setHandler(EvsEventHandler &p)
{
	_par = &p;
}

int EvsEventHandler::EvHelper::getSlotNum(int i) const
{
	if ((i < 0) || (i >= _par->_activeLinks.size())) return -1;
	return _par->_activeLinks[i]->getInstrInfo().getSlotId();
}

unsigned int EvsEventHandler::EvHelper::getDoneState(int imaId, int doneId) const
{
    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
	using namespace THCTL::SEG1::EVS;
	Core::Resource evRsrc; // For Done events, clear the done mask for (re)execution.
	evRsrc = _par->_activeLinks[imaId==0?0:(_par->_activeLinks.size()-1)]->evsRsrcId();
    Cosmos::Mutex::Lock lockit(_par->_hwMutex); // Lock for EVS hw access using resourceItem (possible group).
	reg.setResource(evRsrc); // Select ima0/1.
	reg.write(DONE_FLAG_P, DONE_FLAG_P_ADR & (doneId<<DONE_FLAG_P_ADR_OFFSET));
	unsigned int rval(reg.read(DONE_FLAG));
	return rval & DONE_FLAG_DAT;
}

//------------------------------------------------------------------
//------------------------------------------------------------------
namespace {
	void _fillEvLog(Cosmos::ArrayOfInt &buf, int id) {
		int etime = id * 0x10000;
		for(int i(0); i < buf.size(); i+= 4) {
			buf[i+0] =  etime & 0x5;
			buf[i+1] = ~etime & 0xa;
			buf[i+2] = i;
			buf[i+3] = 0x80000000 | etime;
			etime += 503+i*4;
		}
	}

	typedef struct {
		double t1, t2;
		void *bptr;
	} LogInfo;
	typedef std::vector<LogInfo> TInfoTbl;
}

//------------------------------------------------------------------
EvsEventHandler::EvsEventHandler(Core::RegisterBus &bus, Cosmos::Mutex &hMu,
								 const Phoenix::CpiEvLinkTable &master, 
								 const Phoenix::CpiEvLinkTable &slave): 
	_evsBus(bus), _hwMutex(hMu),
	_evLogReader(_evsBus, _evLogFifo),
	_evsThread(_evsControl, _evLogFifo),
    _opcEmpty(bus.getStatusItem(EvsCtl_Mirror::EVOPC_EMPTY))
{
	if (_selfReference != 0) 
		COSMOS_THROW(Cosmos::RuntimeError, "EvsEventHandler duplicate creation not allowed.","");
	_selfReference = this;

	_evsThread.setHandler(*this);
	_evHelper.setHandler(*this);
	for(int i(0); i<numEvLogBufs; ++i)
		_evLogBuffers[i].init(_evLogFifo, 32*8); // Buff size = 32 events = 256 words = 1024 bytes.

	// Fill in _activeLinks table and establish matching evLinkId in the CpiEventLink.
	for(unsigned int i(0); i < master.size(); ++i)
		if (master[i]) {
			master[i]->setEvLinkId(_activeLinks.size());
			_activeLinks.push_back(master[i]);
		}
	for(unsigned int i(0); i < slave.size(); ++i)
		if (slave[i]) {
			slave[i]->setEvLinkId(_activeLinks.size());
			_activeLinks.push_back(slave[i]);
		}

	const Core::TesterBus::InstrumentTable::InstrBaseList &iTbl
		(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstruments());
	for(unsigned int i(0); i < iTbl.size(); ++i)  
		if (iTbl[i] != 0) { // Get event capability from all instruments.  Some could be mapped.
			const Core::EventLink::CapabilitySet &cSet(iTbl[i]->getInstrument().getBus().getEventLink().getCapabilities());
			if (!cSet.empty())  // Only register if not empty.
				_sysCaps.push_back(InstrCapability(&iTbl[i]->getInstrInfo(), &cSet));
		}
	if (_evsBus.isSimMode()) 
		_evLogReader.activateReader(false);	// Force to de-activated nonstartup mode.

	bool testIt(false);
	if (testIt) {
		_evLogReader.activateReader(false); // Assure reader is disabled for testing.

		LogInfo lInfo;
		TInfoTbl timeTbl;
		Cosmos::CpuTickTime sTime;
		Cosmos::CpuTickTime eTime;
		for(int i(0); i<20; ++i) {
			EvLogBufPtr bPtr(_evLogFifo.popFree());
			if (!bPtr.valid()) break;
			eTime.tag();
			lInfo.t1   = eTime.time(sTime);
			lInfo.bptr = &bPtr->getBuffer();
			_fillEvLog(bPtr->getBuffer(), i);
			_evLogFifo.pushReady(bPtr);
			sTime.tag();
			lInfo.t2   = sTime.time(eTime);
			timeTbl.push_back(lInfo);
		}

		_evsThread.waitForDone(500);
		if (_evsThread.hasException()) {
			std::cout<<"EvsThread had exception:";
			if (_evsThread.hasUnknownException()) std::cout<<" ** Unknown **"<<std::endl;
			else if (_evsThread.getBaseException()) 
				std::cout<<std::endl<<"  "<<_evsThread.getBaseException()->what()<<std::endl;
			else 
				std::cout<<std::endl<<"  "<<_evsThread.getStdExceptionString()<<std::endl;
		}
		else {
			std::cout<<"EvsThread waitFor:";
			if      (_evsThread.isDone())    std::cout<<" is done";
			else if (_evsThread.isRunning()) std::cout<<" is running";
			else std::cout<<" state unknown";
		}
		std::cout<<std::endl;
		
		unsigned int dcount(_evsControl.dumpDebugFifo(std::cout));
		unsigned int ecount(_evsControl.dumpErrorFifo(std::cout));
		std::cout<<"EvsHandler: DebugFifoCount="<<dcount<<", ErrorCount="<<ecount<<std::endl;
		for(unsigned int i(0); i < timeTbl.size(); ++i) {
			const LogInfo &lInfo(timeTbl[i]);
			std::cout<<"EvsReady time: "<<Cosmos::SecondsValue(lInfo.t1)
					 <<"  "<<Cosmos::SecondsValue(lInfo.t2)
					 <<"  BPtr="<<lInfo.bptr<<std::endl;
		}
	}
}

EvsEventHandler::~EvsEventHandler()
{
	shutdown();
}

void EvsEventHandler::markOverFlowErr()
{
	EvsLogEvent ovfEv(EvsOVFEvent,0,0,ThctlImaFabric::TimeCorrolator::Reference().getSysTime());
	_evsControl.recordEvent(ovfEv);
	_evsControl.recordError(ovfEv);
}

void EvsEventHandler::initHw(Core::HWContext &hwc)
{
	// Disable event recording for all events.
	Cosmos::ulong64 recordEvMask(0xffffffffffffffffLL);
	_evLogReader.setEvFilter(hwc, recordEvMask, false);
	_evsControl.init(); // Init the mapping tables.
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1::EVS;
	reg.setRegisterBus(_evsBus);
	reg.write(EVLOG_CSR, EVLOG_CSR_OPCLEN_WE | ((_eventEnableFlags << EVLOG_CSR_OPCLEN_OFFSET) & EVLOG_CSR_OPCLEN));
}

bool EvsEventHandler::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    if (!_evLogReader.isActive()) return false; // SimMode or not started yet.
    // EvLogReader and EvsThread should be alive and running.
    return _evLogReader.checkAndClearStatus(estat);
}

//-----------------------------------------------------------------------------------------
void EvsEventHandler::allocateEvents(Core::EventFolder &folder)
{
	if (folder.isRegistered())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "EvsEventHandler::AllocateEvents folder is active", ("Folder:"+folder.getName()));

	// For all Folder events, clear out for rebuild.
	const Core::EventFolder::MessageList &msgs(folder.getMessages());
	for(unsigned int i(0); i < msgs.size(); ++i)
		msgs[i]->clearForRebuild();

	// For all slots, for all messages, create the needed Event actions.
	const Core::Resource &allRsrcs(Core::ResourceManager::Reference().getAllSystemResource());
	for(Core::SlotRsrcIter sItr(allRsrcs); !sItr.atEnd(); ++sItr) {
		Core::EventLink &instrELink(sItr.getInstrument().getBus().getEventLink());
		for(unsigned int i(0); i < msgs.size(); ++i)
			instrELink.createActions(*msgs[i]);
	}

	// For all Folder events, have the created actions perform the needed configuration.
	for(unsigned int i(0); i < msgs.size(); ++i)
		msgs[i]->configureActions();

	// After all have configured, now check for validity. This may default undefined actions.
	bool hasErr(false);
	std::stringstream detail;
	for(unsigned int i(0); i < msgs.size(); ++i)
		hasErr |= msgs[i]->validateActions(detail);

	if (hasErr)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "EvsEventHandler::AllocateEvents Allocation error.", detail.str());
}

// This can run within an exception.  No exceptions are allowed in the deregister process.
void EvsEventHandler::_clearRegistration(Core::HWContext &hwc, Core::EventFolder &folder)
{
    // Assure this runs to completion without possible cancelation.
    Cosmos::BasicThread::CancelationBlocker blocker; 

	const Core::EventFolder::MessageList &msgs(folder.getMessages());
	for(unsigned int i(0); i < msgs.size(); ++i) {
		ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));

		// Walk thru generator/actor actions and release the setup. linkId release.
		const Core::EventMessage::ActionList &gList(eMsg.getGeneratorActions());
		for(unsigned int j(0); j < gList.size(); ++j) 
			gList[j]->release(hwc); // Release genertors.
		const Core::EventMessage::ActionList &aList(eMsg.getActorActions());
		for(unsigned int j(0); j < aList.size(); ++j) 
			aList[j]->release(hwc); // Release actors.
    }
    hwc.usDelay().wait(); // Wait for HW to fully clear out.

	for(unsigned int i(0); i < msgs.size(); ++i) {
		ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));
		if (!eMsg.isDependent()) // Finally release the events Assigned.
			_evsControl.releaseId(eMsg);
	}
}

void EvsEventHandler::registerEvents(Core::HWContext &hwc, Core::EventFolder &folder)
{
	if (folder.isRegistered()) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "EvsEventHandler::RegisterEvents folder is already active", ("Folder:"+folder.getName()));

	// Only operate on active resources (active sites).
	//  We do not use resourceIterators, so need to handle active sites directly in action loops.
	//  We use ResourceCache since it incorporates siteMask directly on Resource._bitMask
	Core::ResourceCache activeRsrcs(hwc.getResource());

	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1::EVS;

	{
		Cosmos::Mutex::Lock lockit(_hwMutex); // Lock for EVS hw access.
		// If operating with realHW startup conditions, start reader now.
		if (startupMode && !_evLogReader.isActive())
			_evLogReader.activateReader(true);
	}

	const Core::EventFolder::MessageList &msgs(folder.getMessages());
    // Step 0, size and initialize all EventMessages
	for(unsigned int i(0); i < msgs.size(); ++i) {
		ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));
		eMsg.clearLinkIds(_activeLinks.size());	// Clear so we can determine link assignments.
    }

    Cosmos::Mutex::Lock lockit(_hwMutex); // Lock until the HW is all setup and settled.
    try { // For all Folder events: perform allocations.  This can issue exceptions.
    for(unsigned int i(0); i < msgs.size(); ++i) {
        ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));

        // Step 1.  Assign activeId for event.
        if (!eMsg.isDependent())
            _evsControl.assignId(eMsg);
        else {
            Core::EventMessage &eDep = const_cast<Core::EventMessage&>(eMsg.getDependsOn());
            ImaEvent &eMsgDepend(dynamic_cast<ImaEvent&>(eDep));
            int evsId(eMsgDepend.getHwId());
            if (!evsId) {
                // PAR UDIG - It's possible the dependent event is empty, in which case it won't have an id
                evsId = _evsControl.assignId(eMsg);
                // and stuff the Id back into the parent
                eMsgDepend.assignId(evsId);
                // also if the parent message has no type, propagate the type from this event back to the parent
                if (eMsgDepend.getType() == ImaEvent::EOpUnalloc)
                    eMsgDepend.setType(eMsg.getType());
            }
        }

        // Step 2a.  Walk thru generator/actor actions setup (linkID allocation).
        //           This will set the EVS linkId (0-7) for Generator / Actor link assignments.
        //           For the generator (only one link, the last generator link wins).
        const Core::EventMessage::ActionList &gList(eMsg.getGeneratorActions());
        for(unsigned int j(0); j < gList.size(); ++j) 
            if (gList[j]->getResource().hasIntersect(activeRsrcs))
                gList[j]->setup(hwc); // Setup for genertors for execution which assigns linkId in message.
        const Core::EventMessage::ActionList &aList(eMsg.getActorActions());
        for(unsigned int j(0); j < aList.size(); ++j) 
            if (aList[j]->getResource().hasIntersect(activeRsrcs))
                aList[j]->setup(hwc); // Setup for actors for execution which assigns linkId in message.
    }
    for(unsigned int i(0); i < msgs.size(); ++i) {
        ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));
        // Step 2b.  Walk thru generator/actor actions finalSetup 
        const Core::EventMessage::ActionList &gList(eMsg.getGeneratorActions());
        for(unsigned int j(0); j < gList.size(); ++j) 
            if (gList[j]->getResource().hasIntersect(activeRsrcs))
                gList[j]->setupFinalize(hwc); // 2nd pass, for events that need to see others in link
        const Core::EventMessage::ActionList &aList(eMsg.getActorActions());
        for(unsigned int j(0); j < aList.size(); ++j) 
            if (aList[j]->getResource().hasIntersect(activeRsrcs))
                aList[j]->setupFinalize(hwc); // 2nd pass, for events that need to see others in link
    }
    }
    catch(Cosmos::BaseException &exc) {
        _clearRegistration(hwc, folder);
        exc.reThrow(); // Rethrow as originating exception type (class).
    }
    catch(std::exception &exc) {
        std::cout<<" **** Unison Internal error:  EvsHandler:: Caught std exception:"
                 <<folder.getUid()<<", #msgs:"<<folder.getMessages().size()
                 <<"\n"<<exc.what()
                 <<std::endl;
        _clearRegistration(hwc, folder);
        throw exc; // continue exception, but this loose the originating type.
    }
    catch(...) {
        std::cout<<" **** Unison Internal error:  EvsHandler:: Caught unknown exception:"
                 <<folder.getUid()<<", #msgs:"<<folder.getMessages().size()
                 <<std::endl;
        _clearRegistration(hwc, folder);
        throw; // continue exception.
    }
    Cosmos::BaseException::clearException();

    // Fully allocated, now setup the main EVS mappings.
	Core::Resource evRsrc;
	Cosmos::ulong64 recordEvMask(0); 	
    for(unsigned int i(0); i < msgs.size(); ++i) {
        ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));
		int evsId(eMsg.getHwId());

		// Step 3.  Update record mask for Event types.
		if ((eMsg.getType() == ImaEvent::EOpEvent) && eMsg.isRecorded())
			recordEvMask |= ((Cosmos::ulong64)1) << (evsId&63);

        if (eMsg.getType() == ImaEvent::EOpCpuPoll) // Poll type: Set EvsReader polling list.
            _evLogReader.updatePoller(eMsg.getActorActions(), true);

		// Step 4. Do link mapping on EVS for Event Op types..
		if (eMsg.getType() == ImaEvent::EOpEvent) {
			// Event Type: Connect the EVS event (0-63) to the link (0-7) line.
			for(unsigned int j(0); j < _activeLinks.size(); ++j) {
				int linkId(eMsg.getLinkId(j));
				if (linkId >= 0) { // Link is used, direct event to linkId.
					evRsrc = _activeLinks[j]->evsRsrcId();
					reg.setResource(evRsrc); // Select link. 
					reg.write(SLT_EVNT_P, SLT_EVNT_P_ADR_WE | linkId); // Select line 0-7.
					reg.write(SLT_EVNT,   SLT_EVNT_EN | evsId&63); // Connect to evs event 0-63.
				}
			}
			// Step 5. Select event type generator from IMA0 / IMA1(slave) if needed.
			int genId(eMsg.getGenId());
			if (genId >= 0) {
				evRsrc = _activeLinks[0]->evsRsrcId();
				reg.setResource(evRsrc); // Select Ima0.
				if (genId >= 32*8) {
					unsigned int mskEnable(1 << (((evsId%16)*2)+1));
					mskEnable |= mskEnable/2;
					reg.write(MR_EVNT_P, (evsId&63)/16);
					reg.write(MR_EVNT, mskEnable); // Enable Ima1 for input.
					evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
					reg.setResource(evRsrc); // Select Ima1.
				}
				reg.write(SL_EVNT_P, evsId&63); // Select link (0-20*8, line 0-7) for generator.
				reg.write(SL_EVNT,   genId & (32*8-1));
			}
		}
		else if (eMsg.getType() == ImaEvent::EOpDone) { 
			// Done type: Set And/Or mapping for participating slots.
			int ima0Done(eMsg.getLinkId(0));
			evRsrc = _activeLinks[0]->evsRsrcId();
			reg.setResource(evRsrc); // Select ima0.
			int regValueDoneCsr(DONE_CSR_ADR_WE | DONE_CSR_CLR1 | DONE_CSR_ADR & (evsId << DONE_CSR_ADR_OFFSET));
			// register: DONE_OPC first, then DONE_MSK
			reg.write(DONE_CSR, regValueDoneCsr);
			reg.write(DONE_OPC, DONE_OPC_OPC_WE | (ImaEvent::EOpDone << DONE_OPC_OPC_OFFSET) |
			                    DONE_OPC_ID_WE | (DONE_OPC_ID & (evsId << DONE_OPC_ID_OFFSET)));
			reg.write(DONE_CSR, regValueDoneCsr); // reinit pointer
			reg.write(DONE_MSK, ima0Done);
			if (ima0Done & 0x200000) {
				int ima1Done(eMsg.getLinkId(1));
				evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
				reg.setResource(evRsrc); // Select Ima1.
				// register: DONE_OPC first, then DONE_MSK
				reg.write(DONE_CSR, regValueDoneCsr);
				reg.write(DONE_OPC, DONE_OPC_OPC_WE | (ImaEvent::EOpDone << DONE_OPC_OPC_OFFSET) |
				                    DONE_OPC_ID_WE | (DONE_OPC_ID & (evsId << DONE_OPC_ID_OFFSET)));
				reg.write(DONE_CSR, regValueDoneCsr); // reinit pointer
				reg.write(DONE_MSK, ima1Done);
			}
		}
		else if (eMsg.getType() == ImaEvent::EOpFrame) {
			// Frame type: Set And/Or mapping for participating slots.
			int ima0Frame(eMsg.getLinkId(0));
			evRsrc = _activeLinks[0]->evsRsrcId();
			reg.setResource(evRsrc); // Select ima0.
			int regValueFrameCsr(FRAME_CSR_ADR_WE | FRAME_CSR_CLR1 | FRAME_CSR_ADR & (evsId << FRAME_CSR_ADR_OFFSET));
			// register: FRAME_OPC first, then FRAME_MSK
			bool isUSeq = eMsg.isIdAttributeSet(ImaEvent::EAttrUSeq);
			unsigned int frame_opc_value = FRAME_OPC_OPC_WE | (isUSeq ? FRAME_OPC_OPC : 0); // In MSPG, we want OPC set otherwise cleared
			reg.write(FRAME_CSR, regValueFrameCsr);
			reg.write(FRAME_OPC, frame_opc_value);
			reg.write(FRAME_CSR, regValueFrameCsr); // reinit pointer
			reg.write(FRAME_MSK, ima0Frame);
			if (ima0Frame & 0x200000) {
				int ima1Frame(eMsg.getLinkId(1));
				evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
				reg.setResource(evRsrc); // Select Ima1.
				// register: FRAME_OPC first, then FRAME_MSK
				reg.write(FRAME_CSR, regValueFrameCsr);
				reg.write(FRAME_OPC, FRAME_OPC_OPC_WE | FRAME_OPC_OPC); // Slave IMA always needs to send out their FRAME event (SPR159671)
				reg.write(FRAME_CSR, regValueFrameCsr); // reinit pointer
				reg.write(FRAME_MSK, ima1Frame);
			}
		}
		else if (eMsg.getType() == ImaEvent::EOpFail) { 
			// Fail type: Set Fail Or mapping. 4 codes: 0=F0M0, 1=F0M1, 2=F1M0, 3=F1M1
			for(unsigned int j(0); j < _activeLinks.size(); ++j) {
				for(unsigned int k(0); k < 4; ++k) { // F0M0, F0M1, F1M0, F1M1
					int fmsk(eMsg.getFailMask(*_activeLinks[j], k));
					if (fmsk != 0) {
						evRsrc = _activeLinks[j]->evsRsrcId();
						reg.setResource(evRsrc); // Select link. 
						reg.write((F0_MASK0 + k*4), fmsk);
					}
				}
			}
		}
	}
    evRsrc = _activeLinks[0]->evsRsrcId();
    reg.setResource(evRsrc); // Select Ima0.
    hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
    if (_activeLinks[_activeLinks.size()-1]->imaId() != 0) {
        evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
        reg.setResource(evRsrc); // Select Ima1.
        hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
    }

	// Done with all events, update the recordMask.
	_eventEnableFlags = Cosmos::EnvAccess::getInt("UTL_EVENT_CAPTURE_ENABLE", EVF_FLGS_DFLT);
	if (_eventEnableFlags & EVF_BP_EVENTS)
		_evLogReader.setEvFilter(hwc, recordEvMask, true);

	hwc.usDelay().wait();		// Assure all instruments complete setup before unlock.

    _evsControl.registerFolder(folder); // Add to active set.
}

void EvsEventHandler::releaseEvents (Core::HWContext &hwc, Core::EventFolder &folder)
{
	if (!folder.isRegistered())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "EvsEventHandler::RegisterEvents folder is not active", ("Folder:"+folder.getName()));

	_evsControl.releaseFolder(folder); // Release from active set.

	// ** Release all defined elements, ignoring the current resource setup.

	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1::EVS;

	// Release all assigned id's.
	// Step1: Disable event recording for all events in this folder.
	Cosmos::ulong64 recordEvMask(0); 	
	const Core::EventFolder::MessageList &msgs(folder.getMessages());
	for(unsigned int i(0); i < msgs.size(); ++i) {
		ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));
		if (eMsg.getType() == ImaEvent::EOpEvent) {
			int evsId(eMsg.getAssignedId());
			if (evsId > 0)
				recordEvMask |= ((Cosmos::ulong64)1) << (evsId&63);
		}
	}
	_evLogReader.setEvFilter(hwc, recordEvMask, false);

	// For all messages, Clear out EVS HW settings
    //  This needs the current assignment to assure only these are cleared in the HW.
    Cosmos::Mutex::Lock lockit(_hwMutex); // Lock for EVS hw access using resourceItem (possible group).
	Core::Resource evRsrc;
	for(unsigned int i(0); i < msgs.size(); ++i) {
		ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));

        if (eMsg.getType() == ImaEvent::EOpCpuPoll) // Poll type: Clear EvsReader polling list.
            _evLogReader.updatePoller(eMsg.getActorActions(), false);

		// Unmap the EVS for Event Op types..
		int evsId(eMsg.getHwId());
		if (eMsg.getType() == ImaEvent::EOpEvent) {
			for(unsigned int j(0); j < _activeLinks.size(); ++j) {
				int linkId(eMsg.getLinkId(j));
				if (linkId >= 0) { // Link is used, direct event to linkId.
					evRsrc = _activeLinks[j]->evsRsrcId();
					reg.setResource(evRsrc); // Select link. 
					reg.write(SLT_EVNT_P, SLT_EVNT_P_ADR_WE | linkId); // Select line 0-7.
					reg.write(SLT_EVNT,   0); // Disable this event to link.
				}
			}
			if (eMsg.getGenId() >= 0) {
				// Deselect event generator from IMA0 & IMA1.
				evRsrc = _activeLinks[0]->evsRsrcId();
				reg.setResource(evRsrc); // Select Ima0.
				reg.write(SL_EVNT_P, evsId&63);
				reg.write(SL_EVNT,   0xff);	// Select item 255 (hard-wired 0).
				if (eMsg.getGenId() >= 32*8) { // Default Ima0 selection / Ima1 settings.
					unsigned int mskEnable(1 << (((evsId%16)*2)+1));
					reg.write(MR_EVNT_P, (evsId&63)/16);
					reg.write(MR_EVNT, mskEnable); // Default back to Ima0.
					evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
					reg.setResource(evRsrc); // Select Ima1.
					reg.write(SL_EVNT_P, evsId&63);
					reg.write(SL_EVNT,   0xff);	// Select item 255 (hard-wired 0).
				}
			}
		}
		else if (eMsg.getType() == ImaEvent::EOpDone) { 
			// Done type: Set And/Or mapping for participating slots.
			evRsrc = _activeLinks[0]->evsRsrcId();
			reg.setResource(evRsrc); // Select ima0.
			int regValueDoneCsr(DONE_CSR_ADR_WE | DONE_CSR_CLR1 | DONE_CSR_ADR & (evsId << DONE_CSR_ADR_OFFSET));
			// release: DONE_MSK first, then DONE_OPC
			reg.write(DONE_CSR, regValueDoneCsr);
			reg.write(DONE_MSK, 0);
			reg.write(DONE_CSR, regValueDoneCsr); // reinit pointer
			reg.write(DONE_OPC, DONE_OPC_OPC_WE | (ImaEvent::EOpDone << DONE_OPC_OPC_OFFSET) |
			                    DONE_OPC_ID_WE | (DONE_OPC_ID & (evsId << DONE_OPC_ID_OFFSET)));
			if (eMsg.getLinkId(0) & 0x200000) { // Default Ima1 settings.
				evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
				reg.setResource(evRsrc); // Select Ima1.
				// release: DONE_MSK first, then DONE_OPC
				reg.write(DONE_CSR, regValueDoneCsr);
				reg.write(DONE_MSK, 0);
				reg.write(DONE_CSR, regValueDoneCsr); // reinit pointer
				reg.write(DONE_OPC, DONE_OPC_OPC_WE | (ImaEvent::EOpDone << DONE_OPC_OPC_OFFSET) |
				                    DONE_OPC_ID_WE | (DONE_OPC_ID & (evsId << DONE_OPC_ID_OFFSET)));
			}
		}
		else if (eMsg.getType() == ImaEvent::EOpFrame) { 
			// Frame type: Set And/Or mapping for participating slots.
			evRsrc = _activeLinks[0]->evsRsrcId();
			reg.setResource(evRsrc); // Select ima0.
			int regValueFrameCsr(FRAME_CSR_ADR_WE | FRAME_CSR_CLR1 | FRAME_CSR_ADR & (evsId << FRAME_CSR_ADR_OFFSET));
			// release: FRAME_MSK first, then FRAME_OPC
			reg.write(FRAME_CSR, regValueFrameCsr);
			reg.write(FRAME_MSK, 0);
			reg.write(FRAME_CSR, regValueFrameCsr); // reinit pointer
			reg.write(FRAME_OPC, FRAME_OPC_OPC_WE);
			if (eMsg.getLinkId(0) & 0x200000) { // Default Ima1 settings.
				evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
				reg.setResource(evRsrc); // Select Ima1.
				// release: FRAME_MSK first, then FRAME_OPC
				reg.write(FRAME_CSR, regValueFrameCsr);
				reg.write(FRAME_MSK, 0);
				reg.write(FRAME_CSR, regValueFrameCsr); // reinit pointer
				reg.write(FRAME_OPC, FRAME_OPC_OPC_WE);
			}
		}
		else if (eMsg.getType() == ImaEvent::EOpFail) { 
			// Fail type: Set Fail Or mapping. 4 codes: 0=F0M0, 1=F0M1, 2=F1M0, 3=F1M1
			for(unsigned int j(0); j < _activeLinks.size(); ++j)
				for(unsigned int k(0); k < 4; ++k) { // F0M0, F0M1, F1M0, F1M1
					int fmsk(eMsg.getFailMask(*_activeLinks[j], k));
					if (fmsk != 0) {
						evRsrc = _activeLinks[j]->evsRsrcId();
						reg.setResource(evRsrc); // Select link. 
						reg.write((F0_MASK0 + k*4), 0);	// Clear setting.
					}
				}
		}

		if (eMsg.isDependent() && (eMsg.getGenId() >= 0)) {
			// Need to have depend on event restore generator if we over-wrote it
			const ImaEvent &dependOnMsg(static_cast<const ImaEvent&>(eMsg.getDependsOn()));
			int genId(dependOnMsg.getGenId());
			if (genId >= 0) {
				evRsrc = _activeLinks[0]->evsRsrcId();
				reg.setResource(evRsrc); // Select Ima0.
				if (genId >= 32*8) {
					unsigned int mskEnable(1 << (((evsId%16)*2)+1));
					mskEnable |= mskEnable/2;
					reg.write(MR_EVNT_P, (evsId&63)/16);
					reg.write(MR_EVNT, mskEnable); // Enable Ima1 for input.
					evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
					reg.setResource(evRsrc); // Select Ima1.
				}
				reg.write(SL_EVNT_P, evsId&63); // Select link (0-20*8, line 0-7) for generator.
				reg.write(SL_EVNT,   genId & (32*8-1));
			}
		}
    }

    // Evs HW cleared out, now remove the registration.
    _clearRegistration(hwc, folder);

    // Done with release, put tags in the HW context.
    {
        Cosmos::Mutex::Lock lockit(_hwMutex); // Lock for EVS hw access using resourceItem (possible group).
        evRsrc = _activeLinks[0]->evsRsrcId();
        reg.setResource(evRsrc); // Select Ima0.
        hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
        if (_activeLinks[_activeLinks.size()-1]->imaId() != 0) {
            evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
            reg.setResource(evRsrc); // Select Ima1.
            hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
        }
    }
	hwc.usDelay().wait();		// Assure all instruments complete release.
}

//-----------------------------------------------------------------------------------------
Core::EventMessage *EvsEventHandler::createMessage(Core::EventFolder &folder, 
												   const Cosmos::PooledString &msgName)
{
	return new ImaEvent(folder, msgName, _evHelper);
}

void EvsEventHandler::generateEvent(Core::HWContext &hwc, Core::EventMessage &msg)
{
	ImaEvent &eMsg(static_cast<ImaEvent&>(msg));
	if (!msg.isActive()) {
		std::stringstream detail;
		detail<<"Msg= "<<msg.getName();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "EventHandler::generateEvent: Not an active Message", detail.str());
	}

	// Only operate on active resources (active sites).
	//  We do not use resourceIterators, so need to handle active sites directly in action loops.
	//  We use ResourceCache since it incorporates siteMask directly on Resource._bitMask
	Core::ResourceCache activeRsrcs(hwc.getResource());

	hwc.usDelay().wait();		// Wait for any prior delay before triggering execution.

	bool isCpuMSync(eMsg.getType() == ImaEvent::EOpCpuMSync);
	bool needsLock(isCpuMSync || (eMsg.getType() == ImaEvent::EOpFrame));
	Cosmos::Mutex::Lock lockit(_hwMutex, needsLock);
	// If we are a Cpu Generated MSync, we need to lock the whole generation process.
	//   Each instrument(segment) needs to do the preAction, establish who is listening & what to do.
	//   Then the system Opc-MSync type2 pulse is created.
	//   then each instrument(segment) needs to do the postAction, lock-in sync'd action.

	bool hasCpuAct(false);  
	// Execute any needed CPU support PreActions for the event.
	//  First do generation actions, then actor actions.
	//  ** Event Setup
	const Core::EventMessage::ActionList &gList(eMsg.getGeneratorActions());
	const Core::EventMessage::ActionList &aList(eMsg.getActorActions());
	for(unsigned int j(0); j < gList.size(); ++j) 
		if (gList[j]->needsCpuAction() &&
			gList[j]->getResource().hasIntersect(activeRsrcs)) {
			gList[j]->doCpuPreAction(hwc);
			hasCpuAct = true;
		}
	for(unsigned int j(0); j < aList.size(); ++j) 
		if (aList[j]->needsCpuAction() &&
			aList[j]->getResource().hasIntersect(activeRsrcs)) {
			aList[j]->doCpuPreAction(hwc);
			hasCpuAct = true;
		}
	if (isCpuMSync) 
		_evsControl.stuffMSyncId(eMsg);

	hwc.usDelay().wait();		// Wait for any preAction delays.

	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1::EVS;
	reg.setRegisterBus(_evsBus);
	unsigned int evNum(eMsg.getHwId());

	bool doPoll(false);
	// Generation performed in single write transaction so no HwLock is needed.
	if (eMsg.getType() == ImaEvent::EOpEvent)
		reg.write(MR_GEN_P, (MR_GEN_P_GENEV_WE | MR_GEN_P_GEN |
							 ((evNum << MR_GEN_P_EV_OFFSET) & MR_GEN_P_EV)));

    else if (eMsg.getType() == ImaEvent::EOpFrame) {
        // Frame is multiple registers so needs a hwLock.
        reg.write(FRAME_CSR, FRAME_CSR_ADR_WE | ((evNum << FRAME_CSR_ADR_OFFSET) & FRAME_CSR_ADR));
        reg.write(FRAME_OPC, FRAME_OPC_OPC_WE | FRAME_OPC_ACL | FRAME_OPC_OPC);
    }
	else if (eMsg.getType() <= ImaEvent::EOpDone) {
		reg.write(OPC_CSR, (OPC_CSR_OPC_WE | 
							((eMsg.getType() << OPC_CSR_OPC_OFFSET)     & OPC_CSR_OPC) |
							((evNum          << OPC_CSR_OPERAND_OFFSET) & OPC_CSR_OPERAND)));
		doPoll = true;
	}
	else if (eMsg.getType() == ImaEvent::EOpCpuMSync) { 
		reg.write(OPC_CSR, (OPC_CSR_OPC_WE | OPC_CSR_GMSYNC |
							((eMsg.getType() << OPC_CSR_OPC_OFFSET)     & OPC_CSR_OPC) |
							((evNum          << OPC_CSR_OPERAND_OFFSET) & OPC_CSR_OPERAND)));
		doPoll = true;
	}
	else if (eMsg.getType() != ImaEvent::EOpCpuGen) {
		std::stringstream detail;
		detail<<"Msg= "<<eMsg.getName()<<", type="<<eMsg.typeName();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "EventHandler::generateEvent: Illegal type for CPU generation.", detail.str());
	}
    if (_evsBus.isSimMode()) { // Record events to the fifo's for simulation debug support.
        double evTime(ThctlImaFabric::TimeCorrolator::Reference().getSysTime());
        _evsControl.recordOpEvent(evNum, evTime);
        if (eMsg.getType() != ImaEvent::EOpEvent) 
            _evsControl.recordEvent(EvsLogEvent(evNum, 0,0, evTime));
        else {
            Cosmos::ulong64 ebit(1<<evNum&0x3f);
            _evsControl.recordEvent(EvsLogEvent(evNum, ebit, 0, evTime));
        }
	}

    if (doPoll) {
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(_opcEmpty, Core::HwStatus::IsSet), 1000);
        reg.waitForTag(tag); // Wait for fifo to clear.
	}
    if (hasCpuAct) { // Execute the CPU postAction method, after event generation.
		for(unsigned int j(0); j < gList.size(); ++j) 
			if (gList[j]->needsCpuAction() &&
				gList[j]->getResource().hasIntersect(activeRsrcs)) 
				gList[j]->doCpuPostAction(hwc);
		for(unsigned int j(0); j < aList.size(); ++j) 
			if (aList[j]->needsCpuAction() &&
				aList[j]->getResource().hasIntersect(activeRsrcs)) 
				aList[j]->doCpuPostAction(hwc);

		hwc.usDelay().wait(); // Assure all instruments complete generation ** before unlocking **.
	}
}

//-----------------------------------------------------------------------------------------
void EvsEventHandler::syncronizeState(Core::HWContext &hwc)
{
    unsigned int syncId(_evsControl.getEventFlowTagId());

    // To assure we are Syncronized to the HW/System event state, 
    //  Generate a Dummy CPU SyncroEvent to the THCTL-EVS and wait for it to be
    //  cycled thru the HW:eventLog and the SW:EvLogReader/EvsThread handlers.
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1::EVS;
	reg.setRegisterBus(_evsBus);
    reg.write(OPC_CSR, (OPC_CSR_OPC_WE |  // Single **Atomic** opcode generation no HW lock needed.
                        EvTagOp_Id | (syncId & EvTagId_Mask)));

    _evsControl.waitForEventTagId(hwc, syncId);
}

bool EvsEventHandler::hasEventOccured(Core::HWContext &hwc, const Core::EventMessage &msg, bool rdClr)
{
	const ImaEvent &eMsg(static_cast<const ImaEvent&>(msg));
	if (eMsg.getType() != ImaEvent::EOpEvent) 
		return false; // Event latch only exists on Wire-Event types.

	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1::EVS;
	reg.setRegisterBus(_evsBus);

	int evNum(eMsg.getHwId()); // Hw events are 64-127.
	unsigned int bmsk(1<<(evNum%32));
	unsigned int func(evNum<96?EVLATCH0:EVLATCH1);

	unsigned int lval(reg.read(func));
	if (rdClr) reg.write(func,bmsk);

	return lval & bmsk;
}

void EvsEventHandler::clearHistory(Core::HWContext &hwc, Core::EventFolder &folder)
{
	// For all messages,
	// Only operate on active resources (active sites).
	//  We do not use resourceIterators, so need to handle active sites directly in action loops.
	//  We use ResourceCache since it incorporates siteMask directly on Resource._bitMask
	Core::ResourceCache activeRsrcs(hwc.getResource());
	const Core::EventFolder::MessageList &msgs(folder.getMessages());
	for(unsigned int i(0); i < msgs.size(); ++i) {
		ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));
		// Walk thru generator/actor actions and re_arm for new execution.
		const Core::EventMessage::ActionList &gList(eMsg.getGeneratorActions());
		for(unsigned int j(0); j < gList.size(); ++j) 
			if (gList[j]->getResource().hasIntersect(activeRsrcs))
				gList[j]->re_arm(hwc);
		const Core::EventMessage::ActionList &aList(eMsg.getActorActions());
		for(unsigned int j(0); j < aList.size(); ++j) 
			if (aList[j]->getResource().hasIntersect(activeRsrcs))
				aList[j]->re_arm(hwc);
	}

	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG1::EVS;
	Core::Resource evRsrc; // For Done events, clear the done mask for (re)execution.
	unsigned lclr0(0), lclr1(0);
	for(unsigned int i(0); i < msgs.size(); ++i) {
		ImaEvent &eMsg(*static_cast<ImaEvent*>(msgs[i]));
		if (eMsg.getType() == ImaEvent::EOpEvent) { 
			int evNum(eMsg.getHwId());
			unsigned int bmsk(1<<(evNum%32));
			if (evNum>32) lclr0 |= bmsk;
			else          lclr1 |= bmsk;
		}
		else if (eMsg.getType() == ImaEvent::EOpDone) { 
            Cosmos::Mutex::Lock lockit(_hwMutex); // Lock for EVS hw access using resourceItem (possible group).
			evRsrc = _activeLinks[0]->evsRsrcId();
			reg.setResource(evRsrc); // Select ima0.
			reg.write(DONE_CSR, (DONE_CSR_ADR_WE | DONE_CSR_CLR1 |
								 DONE_CSR_ADR & (eMsg.getHwId()<<DONE_CSR_ADR_OFFSET)));
			if (eMsg.getLinkId(0) & 0x200000) {
				evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
				reg.setResource(evRsrc); // Select Ima1.
				reg.write(DONE_CSR, (DONE_CSR_ADR_WE | DONE_CSR_CLR1 |
									 DONE_CSR_ADR & (eMsg.getHwId()<<DONE_CSR_ADR_OFFSET)));
			}
		}
		else if (eMsg.getType() == ImaEvent::EOpFrame) { 
            Cosmos::Mutex::Lock lockit(_hwMutex); // Lock for EVS hw access using resourceItem (possible group).
			evRsrc = _activeLinks[0]->evsRsrcId();
			reg.setResource(evRsrc); // Select ima0.
			reg.write(FRAME_CSR, (FRAME_CSR_ADR_WE | FRAME_CSR_CLR1 |
								 FRAME_CSR_ADR & (eMsg.getHwId()<<FRAME_CSR_ADR_OFFSET)));
			if (eMsg.getLinkId(0) & 0x200000) {
				evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
				reg.setResource(evRsrc); // Select Ima1.
				reg.write(FRAME_CSR, (FRAME_CSR_ADR_WE | FRAME_CSR_CLR1 |
									 FRAME_CSR_ADR & (eMsg.getHwId()<<FRAME_CSR_ADR_OFFSET)));
			}
		}
	}
    {
        Cosmos::Mutex::Lock lockit(_hwMutex); // Lock for EVS hw access using resourceItem (possible group).
        evRsrc = _activeLinks[0]->evsRsrcId();
        reg.setResource(evRsrc); // Select Ima0.
        hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
        if (_activeLinks[_activeLinks.size()-1]->imaId() != 0) {
            evRsrc = _activeLinks[_activeLinks.size()-1]->evsRsrcId();
            reg.setResource(evRsrc); // Select Ima1.
            hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
        }
    }
    
	// Clear EvLatch for our allocated events.
	reg.setRegisterBus(_evsBus); // Using bus (or individual resource) makes these writes atomic and ok to access out-side of lock.
	if (lclr0) reg.write(EVLATCH0,lclr0);
	if (lclr1) reg.write(EVLATCH1,lclr1);

	hwc.usDelay().wait();		// Assure all instruments complete clear.
}

//-----------------------------------------------------------------------------------------
void EvsEventHandler::setCurrentTime(Core::EventTimeMark &tMark)
{
	tMark.setTime(ThctlImaFabric::TimeCorrolator::Reference().getSysTime());
}

void EvsEventHandler::displayConfig(std::ostream &str)
{
	_evsControl.displayConfig(str, _evLogReader);
	for(unsigned int i(0); i < _activeLinks.size(); ++i)
		_activeLinks[i]->displayConfig(str, "  ");
}

void EvsEventHandler::displayEvents(std::ostream &str)
{
	_evsControl.dumpDebugFifo(str);
}

void EvsEventHandler::displayErrors(std::ostream &str)
{
	_evsControl.dumpErrorFifo(str);
}

//------------------------------------------------------------------
//------------------------------------------------------------------
void EvsEventHandler::shutdown()
{
	EvsEventHandler *self(_selfReference);
	_selfReference =0;

	Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
		<<1<<"PHX_THCTL::EvsEventHandler: Peforming shutdown:"<<self<<std::endl;

	if (self != 0) { // Assure our threads are shutdown.
		self->_evLogReader.shutdown();  // ThreadReader always shutdown first.
		self->_evsThread.shutdown();

		Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"PHX_THCTL::EvsEventHandler: Shutdown completed:"<<self<<std::endl;
	}
}
 
//------------------------------------------------------------------
