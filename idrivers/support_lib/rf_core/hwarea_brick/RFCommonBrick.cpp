/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "RFCommonBrick.h" // First include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/threading/HwBackground.h"
#include "cosmlib/autolog/AutoLog.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "testerbus/hwaccess/HWContext.h"

using namespace LTXC;
using RFSystem::BrickClockContext;
using RFSystem::RfBrick;
using RFSystem::RfModule;
using RFSystem::MsbBrick;
using RFSystem::MsbModule;
using RFSystem::Generator;
using RFSystem::AreaHardware;

//-------------------------------------------------------------------
RfModule::RfModule(Core::InstrumentModule &m, int i, const std::string &n):
	_name(n.empty()?m.getName():n), _modId(i), _modConfig(m) 
{
}

RfModule::~RfModule()
{
}
			
const Cosmos::TokenCodeSet &RfModule::getMonitorIds() const
{
    return Cosmos::TokenCodeSet::emptySet();
}

double RfModule::readMonitor(Core::HWContext &hwc, int)
{
    return -1e23;
}

double RfModule::readMonitor(Core::HWContext &hwc, const Cosmos::Token &tok)
{
    const Cosmos::TokenCode *tcode(getMonitorIds().find(tok));
    if (tcode) 
        return readMonitor(hwc, tcode->code());

    return -1e23;
}

int RfModule::readRevision(Core::HWContext&)
{
    return !getConfigMod().getFpgaList().empty() ? getConfigMod().getFpgaList()[0]->getDesignRev() : -1; 
}

void RfModule::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
	ostr<<offs<<"Mod"<<getModuleId();
	if (getName()!=getConfigMod().getName()) ostr<<":"<<getName();
	ostr<<", "<<getId()
		<<std::endl;
}

//-------------------------------------------------------------------
MsbModule::MsbModule(Xseries::RF_BrickModule &m, int i, const std::string &n):
	RfModule(m,i,n)
{
}

MsbModule::~MsbModule()
{
}
			
Xseries::RF_BrickModule &MsbModule::getConfigMod() const
{
    return static_cast<Xseries::RF_BrickModule&>(RfModule::getConfigMod());
}

const Cosmos::TokenCodeSet &MsbModule::getMonitorIds() const
{
    return getConfigMod().getMonitorIds();
}

double MsbModule::readMonitor(Core::HWContext &hwc, int monId)
{
    return getConfigMod().readMonitor(hwc, monId);
}

void MsbModule::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
	ostr<<offs<<"Mod"<<getModuleId();
	if (getName()!=getConfigMod().getName()) ostr<<":"<<getName();
	if      (getConfigMod().isPortMod()) ostr<<":Port";
	else if (getConfigMod().isDistMod()) ostr<<":Mux";
	ostr<<", "<<getId()
		<<std::endl;
}

//-------------------------------------------------------------------
//-------------------------------------------------------------------
RfBrick::RfBrick(Core::InstrumentModule &p, int i, const std::string &n):
	_name(n), _brickId(i), _parent(p)
{
}

RfBrick::~RfBrick()
{
}

void RfBrick::setModule(RfModule *mod, int offs)
{
	if (mod) _modMap[mod->getModuleId()+offs] = mod;
}

RfModule *RfBrick::getModule(int id) const
{
	ModuleMap::const_iterator itr(_modMap.find(id));
	if (itr != _modMap.end())
		return itr->second;
	return 0;
}

int RfBrick::readRevision(Core::HWContext&)
{
    return !getConfigMod().getFpgaList().empty() ? getConfigMod().getFpgaList()[0]->getDesignRev() : -1; 
}

const Cosmos::TokenCodeSet &RfBrick::getMonitorIds() const
{
    return Cosmos::TokenCodeSet::emptySet();
}

double RfBrick::readMonitor(Core::HWContext &hwc, int)
{
    return -1e23;
}

double RfBrick::readMonitor(Core::HWContext &hwc, const Cosmos::Token &tok)
{
    const Cosmos::TokenCode *tcode(getMonitorIds().find(tok));
    if (tcode) 
        return readMonitor(hwc, tcode->code());

    return -1e23;
}

void RfBrick::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
	ostr<<offs<<"Brick"<<getBrickId();
	if (!_name.empty() && (_name!=getConfigMod().getName())) ostr<<":"<<_name;
	ostr<<", "<<getId()
		<<std::endl;
	std::string noffs(offs+" ");
	for(ModuleMap::const_iterator itr(_modMap.begin()), 
			etr(_modMap.end()); itr != etr; ++itr)
		itr->second->dump(hwc, ostr, noffs);
}

//-------------------------------------------------------------------
//-------------------------------------------------------------------
MsbBrick::MsbBrick(Xseries::RF_ModuleSupportBoard &b, int i, const std::string &n):
    RfBrick(b,i,n)
{
}

MsbBrick::~MsbBrick()
{
}

Xseries::RF_ModuleSupportBoard &MsbBrick::getConfigMod() const
{
    return static_cast<Xseries::RF_ModuleSupportBoard&>(RfBrick::getConfigMod());
}

void MsbBrick::setMsbModule(MsbModule *mod)
{
	if (mod) {
        _msbModMap[mod->getModuleId()] = mod;
        setModule(mod);
    }
}

MsbModule *MsbBrick::getMsbModule(int id) const
{
	MsbModMap::const_iterator itr(_msbModMap.find(id));
	if (itr != _msbModMap.end())
		return itr->second;
	return 0;
}

void MsbBrick::enableDataBusClock(Core::HWContext &hwc, bool onFlg) 
{
    getConfigMod().enableDataBusClock(hwc, onFlg);
}

const Cosmos::TokenCodeSet &MsbBrick::getMonitorIds() const
{
    return getConfigMod().getMonitorIds();
}

double MsbBrick::readMonitor(Core::HWContext &hwc, int monId)
{
    return getConfigMod().readMonitor(hwc, monId);
}

//-------------------------------------------------------------------
//-------------------------------------------------------------------
Generator::Generator(const Core::InstrumentInfo &g, int i, const std::string &n):
	_name(n),	_genId(i), _instrInfo(g)
{
}

Generator::~Generator()
{
}

const Cosmos::TokenCodeSet &Generator::getMonitorIds() const
{
    return Cosmos::TokenCodeSet::emptySet();
}

double Generator::readMonitor(Core::HWContext &hwc, int)
{
    return -1e23;
}

double Generator::readMonitor(Core::HWContext &hwc, const Cosmos::Token &tok)
{
    const Cosmos::TokenCode *tcode(getMonitorIds().find(tok));
    if (tcode) 
        return readMonitor(hwc, tcode->code());

    return -1e23;
}

void Generator::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
	ostr<<offs<<"Gen"<<getGenId();
	if (!_name.empty()) ostr<<":"<<_name;
	ostr<<", "<<getId()
		<<std::endl;
}

//--------------------------------------------------------------------
//--------------------------------------------------------------------
namespace { // RfHwArea manager has background thread to handle SBC clock hold off.

    // Bit flag:
    //  bit0: 1 == not used here.
    //  bit1: 2 == Disable Backgrounding.
    //  bit2: 4 == Do not register HwBackgroundReporter.
    int bgDbgFlags(Cosmos::EnvAccess::getInt("RD_BackgroundDisable",0));

	class RfHwAreaManager : public Cosmos::BasicThread { 
        Cosmos::Mutex _mu;
        typedef std::set<BrickClockContext*> BCCset;
        std::map<Xseries::RF_ModuleSupportBoard::SBC_Control*, BCCset> _sbcMap;
        std::map<Xseries::RF_ModuleSupportBoard::SBC_Control*, Cosmos::MicroSecDelay> _holdOffMap;
        Cosmos::Mutex::WakeupCondition _pendingWakeup;
		RFSystem::AreaHwTable _rfAreas;
		RFSystem::Generator *_systemLo;
        unsigned _dlyTagId;
        bool _backgroundStarted;
		RfHwAreaManager(): 
            Cosmos::BasicThread("RFSystem:RfHwAreaManager"),
            _systemLo(0), _dlyTagId(0), _backgroundStarted(false) { }
		~RfHwAreaManager() {}

        class SbClkReporter : CommonSys::HwBackground::Reporter {
        public:
            SbClkReporter() {}
            ~SbClkReporter() {}
            bool backgroundActive() {
                RfHwAreaManager &mgr(RfHwAreaManager::get());
                Cosmos::Mutex::Lock lock(mgr._mu);
                return !mgr._holdOffMap.empty();
            }
            bool waitFor(Cosmos::MicroSecDelay &timeOut) {
                RfHwAreaManager &mgr(RfHwAreaManager::get());
                Cosmos::Mutex::Lock lock(mgr._mu);
                while (!mgr._holdOffMap.empty() && mgr._pendingWakeup.wait(mgr._mu, timeOut));
                return mgr._holdOffMap.empty(); // If not empty we have timed out.
            }
        };

        class DelayTag : public LTXC::Cosmos::MicroSecDelay::DelayItem {
            LTXC::Cosmos::MicroSecDelay _tout;
            const unsigned _tagId;
            unsigned _runId;
            bool _doTrace;
            ~DelayTag(); // Only deletable by baseclass destroy method.
        public:
            DelayTag(unsigned tout, unsigned tagId);
            int resolveDelay(bool okToSuspend);
            bool canMerge(LTXC::Cosmos::MicroSecDelay::DelayItem*);
            DelayTag(const DelayTag&) = delete; // No copies
            DelayTag &operator=(const DelayTag&) = delete; // No assignment
        };

	public:
		static RfHwAreaManager &get() {
			static RfHwAreaManager *self(new RfHwAreaManager); // Compiler assures one time thread safe instantiation.
			return *self;
		}

		void registerArea(RFSystem::AreaHardware *ahw) {
            Cosmos::Mutex::Lock lock(_mu);
			if (ahw) _rfAreas.push_back(ahw);
		}
		void setSystemLO(RFSystem::Generator *lo) {
            Cosmos::Mutex::Lock lock(_mu);
			if (lo) _systemLo = lo;
		}

        Cosmos::Mutex &getMutex() { return _mu; }
		RFSystem::Generator      *getSystemLO() const { return _systemLo; }		
		const RFSystem::AreaHwTable &getAreas() const { return _rfAreas; }

        // Called from inside a mutex lock.
        void sbcMapInsert(Xseries::RF_ModuleSupportBoard::SBC_Control &sbcCtl, BrickClockContext *bcc) {
            _sbcMap[&sbcCtl].insert(bcc);
        }
        bool sbcMapErase(Xseries::RF_ModuleSupportBoard::SBC_Control &sbcCtl, BrickClockContext *bcc) {
            BCCset &cSet(_sbcMap[&sbcCtl]);
            cSet.erase(bcc);
            return cSet.empty();
        }

        bool isSingleUsage(Xseries::RF_ModuleSupportBoard::SBC_Control &sbcCtl, BrickClockContext *bcc) {
            BCCset &cSet(_sbcMap[&sbcCtl]);
            return (cSet.size() == 1) && cSet.count(bcc);
        }
        void scheduleClkOff(Core::HWContext &hwc, Xseries::RF_ModuleSupportBoard::SBC_Control &sbcCtl, const Cosmos::MicroSecDelay &holdOff) {
            if (!_backgroundStarted) {
                startup(); // Only start background when needed.
                if (!(bgDbgFlags&4))
                    new SbClkReporter(); // This self registers on startup.
                _backgroundStarted = true;
            }
            _holdOffMap[&sbcCtl] |= holdOff;  // Add/update holdOff to pending action map.
            _pendingWakeup.signal(); // Let background thread know there is a pending holdoff.
            // Add busyTag to the HWContext indicating there is a background activity pending.
            hwc.usDelay() |= new DelayTag(500, ++_dlyTagId);
        }
        unsigned pendingHoldOff(Xseries::RF_ModuleSupportBoard::SBC_Control &sbcCtl) {
            auto itr(_holdOffMap.find(&sbcCtl));
            if (itr != _holdOffMap.end()) return itr->second.remaining();
            return 0;
        }

        void Exec() {
            Core::HWContext hwc; // Create a local HWContext for our thread.
            Cosmos::MicroSecDelay wakeupTimeout, waitDly;
            while(!isInShutdown()) {
                wakeupTimeout = 5000000; // Assure we are activated (5sec wakeup)
                waitDly = 0; // No wait to start with.
                Cosmos::Mutex::Lock lock(_mu);
                while (_holdOffMap.empty() && _pendingWakeup.wait(_mu, wakeupTimeout));
                for(auto itr(_holdOffMap.begin()), etr(_holdOffMap.end()); itr != etr; )
                    if (itr->second.isDone()) {
                        if (_sbcMap[itr->first].empty()) 
                            itr->first->enableDataBusClock(hwc, 0); // turn off the clock
                        itr = _holdOffMap.erase(itr);
                        _pendingWakeup.signal(); // signal that holdOffMap had change.
                    }
                    else {
                        unsigned remDly(itr->second.remaining());
                        unsigned remWait(waitDly.remaining()); 
                        if (!remWait || (remDly < remWait)) 
                            waitDly = remDly; // Set to smallest remaining delay.
                        ++itr;
                    }
                lock.unlock();
                waitDly.wait();
            }
            std::cout<<"Background thread ended"<<std::endl;
        }

		RfHwAreaManager(const RfHwAreaManager&) = delete;
		RfHwAreaManager &operator=(const RfHwAreaManager&) = delete;
	};
}

//--------------------------------------------------------------------
// Static methods for AreaHardware
const RFSystem::AreaHwTable &AreaHardware::getRfAreas()
{
	return RfHwAreaManager::get().getAreas();
}

void AreaHardware::setSystemLO(RFSystem::Generator *lo)
{
	RfHwAreaManager::get().setSystemLO(lo);
}

RFSystem::Generator *AreaHardware::getSystemLO() 
{
	return RfHwAreaManager::get().getSystemLO();
}

//--------------------------------------------------------------------
//--------------------------------------------------------------------
AreaHardware::AreaHardware(const char* n):
	_areaName(n), _maxGenId(0), _maxBrickId(0)
{
	RfHwAreaManager::get().registerArea(this);
}

AreaHardware::~AreaHardware()
{
}
	
void AreaHardware::setGenerator(Generator *gen)
{
	if (gen) {
        _genTable[gen->getGenId()] = gen;
        if (gen->getGenId() > _maxGenId) _maxGenId = gen->getGenId();
    }
}

void AreaHardware::setBrick(RfBrick *brick)
{
	if (brick) {
        _brickTable[brick->getBrickId()] = brick;
        if (brick->getBrickId() > _maxBrickId) _maxBrickId = brick->getBrickId();
    }
}

void AreaHardware::setSbcClock(Core::HWContext &hwc, bool onFlg)
{ // Default turns Clock on/off (1/0) for all bricks in our area.	
	for(BrickMap::const_iterator itr(_brickTable.begin()), 
			etr(_brickTable.end()); itr != etr; ++itr)
		itr->second->enableDataBusClock(hwc, onFlg);
}

RFSystem::Generator* AreaHardware::getGenerator(int id) const
{
	GenMap::const_iterator itr(_genTable.find(id));
	if (itr != _genTable.end())
		return itr->second;
	return 0;
}

RFSystem::RfBrick* AreaHardware::getBrick(int id) const
{
	BrickMap::const_iterator itr(_brickTable.find(id));
	if (itr != _brickTable.end())
		return itr->second;
	return 0;
}

void AreaHardware::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
	ostr<<offs<<"RFArea:"<<getName()
		<<", numBricks:"<<getNumBricks()
		<<", numGenerators:"<<getNumGenerators();
	if (getNumAWGs() > 0) ostr<<", numAWGs:"<<getNumAWGs();
	if (getNumDIGs() > 0) ostr<<", numDIGs:"<<getNumDIGs();
	ostr<<std::endl;
	std::string noffs(offs+" ");
	if (getSystemLO()) {
		ostr<<offs<<" SystemLO:";
		getSystemLO()->dump(hwc, ostr, noffs);
	}
	for(GenMap::const_iterator itr(_genTable.begin()), 
			etr(_genTable.end()); itr != etr; ++itr)
		itr->second->dump(hwc, ostr, noffs);

	for(BrickMap::const_iterator itr(_brickTable.begin()), 
			etr(_brickTable.end()); itr != etr; ++itr)
		itr->second->dump(hwc, ostr, noffs);
}

//------------------------------------------------------------------------------
namespace {
    RFSystem::MsbBrick &getMsbBrickFromArea(RFSystem::AreaHardware &hwa) {
        RFSystem::MsbBrick *brick(hwa.getBrickMap().empty() ? 0 : 
                                  dynamic_cast<RFSystem::MsbBrick*>(hwa.getBrickMap().begin()->second));
        if (!brick)
            COSMOS_THROW(Cosmos::RuntimeError, "RFSystem::BrickClocContext: No MSB board found for clock control", 
                         "HwArea="+hwa.getName());
        return *brick;
    }
}
//------------------------------------------------------------------------------
BrickClockContext::BrickClockContext(Core::HWContext &hwc, AreaHardware &hwa, unsigned hoff):
    _hwc(hwc), _brick(getMsbBrickFromArea(hwa)), 
    _sbcControl(_brick.getConfigMod().getConfigHelper().getSbcControl()),
    _keepEnabled(false), _holdOff(hoff)
{
    if (!hoff) _holdOff = 5;
    RfHwAreaManager &mgr(RfHwAreaManager::get());
    Cosmos::Mutex::Lock lock(mgr.getMutex());
    mgr.sbcMapInsert(_sbcControl, this);
    _sbcControl.enableDataBusClock(_hwc, 1); // Always turn on within lock after insert.
}

BrickClockContext::BrickClockContext(Core::HWContext &hwc, MsbBrick &brk, unsigned hoff):
    _hwc(hwc), _brick(brk), 
    _sbcControl(_brick.getConfigMod().getConfigHelper().getSbcControl()), 
    _keepEnabled(false), _holdOff(hoff)
{
    if (!hoff) _holdOff = 5;
    RfHwAreaManager &mgr(RfHwAreaManager::get());
    Cosmos::Mutex::Lock lock(mgr.getMutex());
    mgr.sbcMapInsert(_sbcControl, this);
    _sbcControl.enableDataBusClock(_hwc, 1); // Always turn on within lock after insert.
}

BrickClockContext::~BrickClockContext()
{
    if (_holdOff > 0) 
        _sbcControl.doDummyRead(_hwc); // Sync to databus before starting holdOff.
    Cosmos::MicroSecDelay holdDly(_holdOff);
    RfHwAreaManager &mgr(RfHwAreaManager::get());
    Cosmos::Mutex::Lock lock(mgr.getMutex());
    bool lastUser(mgr.sbcMapErase(_sbcControl, this)); // Must always erase from activeContext map
    if (_keepEnabled) lastUser = false;
    else if (_holdOff > 0) {
        if (bgDbgFlags & 0x2) { // No backgrounding.
            holdDly.wait(); // Force wait so no backgrounding.
            if (lastUser) // Last user for this SbcControl, turn off here.
                _sbcControl.enableDataBusClock(_hwc, 0);
        }
        else 
            mgr.scheduleClkOff(_hwc, _sbcControl, holdDly);

        lastUser = false;
    }

    // Turn off when last enable for our controller.
    if (lastUser && !mgr.pendingHoldOff(_sbcControl)) {
        if (_holdOff == 0) _sbcControl.doDummyRead(_hwc); // Sync to databus before turning off.
        _sbcControl.enableDataBusClock(_hwc, 0);
    }
}

bool BrickClockContext::toggleClkOff(Core::HWContext &hwc)
{
    RfHwAreaManager &mgr(RfHwAreaManager::get());
    Cosmos::Mutex::Lock lock(mgr.getMutex());
    if (!mgr.isSingleUsage(_sbcControl, this) || mgr.pendingHoldOff(_sbcControl)) return false;
    _sbcControl.doDummyRead(_hwc); // Sync to databus before turning off.
    _sbcControl.enableDataBusClock(_hwc, 0);
    return true;
}

void BrickClockContext::toggleClkOn(Core::HWContext &hwc)
{
    RfHwAreaManager &mgr(RfHwAreaManager::get());
    Cosmos::Mutex::Lock lock(mgr.getMutex());
    _sbcControl.enableDataBusClock(hwc, 1); // Always turn on.
}

void BrickClockContext::setHoldOff(unsigned holdOff)
{
    _holdOff = holdOff;
}

unsigned BrickClockContext::pendingHoldOff() const
{
    RfHwAreaManager &mgr(RfHwAreaManager::get());
    Cosmos::Mutex::Lock lock(mgr.getMutex());
    return mgr.pendingHoldOff(_sbcControl);
}

//-------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
RfHwAreaManager::DelayTag::DelayTag(unsigned usDly, unsigned tid):
    _tout(usDly), _tagId(tid), _runId(0), _doTrace(Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::Level1|Cosmos::AutoLog::Level2))
{
    if (_doTrace) {
        RfHwAreaManager &mgr(RfHwAreaManager::get());
        Cosmos::Mutex::Lock lock(mgr._mu);
        unsigned msize(mgr._holdOffMap.size());
        lock.unlock(); // Unlock before we print.
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"RfHwAreaManager:SbClkDelayTag: id="<<_tagId
                <<", HoldOffMap.size="<<msize
                <<", timeOut="<<Cosmos::SecondsValue(usDly*1e-6)
                <<std::endl;
    }
}

RfHwAreaManager::DelayTag::~DelayTag()
{
    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"RfHwAreaManager:~SbClkDelayTag: id="<<_tagId<<std::endl;
    }
}

// *  Return: 0= hwDelay still active with no time expiration.
// *         -1= delay is done with no extra time needed.
// *   +usDelay= time remaining in microSeconds (us).
int RfHwAreaManager::DelayTag::resolveDelay(bool okToSuspend)
{
    Cosmos::CpuTickTime tag0;
    RfHwAreaManager &mgr(RfHwAreaManager::get());
    static int useCount(0);
    Cosmos::Mutex::Lock lock(mgr._mu);
    ++useCount;
    Cosmos::CpuTickTime tag1;
    int retVal(-1); // Default to done state.
    unsigned runId(0);
    double didSuspend(0);
    bool didTimeOut(false);
    if (!mgr._holdOffMap.empty()) {
        runId = mgr._dlyTagId;
        if (runId != _runId) {
            _tout |= 500; // Bump timeout for added context objects.
            _runId = runId;
        }
        if (okToSuspend) {
            Cosmos::CpuTickTime suspendStart;
            mgr._pendingWakeup.wait(mgr._mu, _tout);  // Wait for activity.
            didSuspend = Cosmos::CpuTickTime().time(suspendStart);
        }
        retVal = mgr._holdOffMap.empty() ? -1 : 0; // 0 means still have more to wait for, will be called back again.
        if ((retVal == 0) && _tout.isDone() && (runId == mgr._dlyTagId)) { // See if we timedout.
            retVal = -1;
            didTimeOut=true;
            runId = mgr._dlyTagId;
        }
    }
    lock.unlock(); // Unlock before we check for simTrace logging.
#if PRINT_TIMEOUT
    Cosmos::CpuTickTime tag2;    
    double rtime(tag2.time(tag0));
    if (didTimeOut)
        std::cout<<"RfHwAreaManager:SbClk:DelayTag:TimedOut"
                 <<" runId="<<_tagId<<" "<<runId<<" "<<_runId
                 <<" useCount="<<useCount
                 <<" "<<Cosmos::SecondsValue(rtime)<<" "<<Cosmos::SecondsValue(tag1.time(tag0))
                 <<std::endl;
#else
    (void)didTimeOut;
    (void)didSuspend;
#endif

    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"RfHwAreaManager:SbClk:DelayTag::resolveDelay: id="<<_tagId;
        simTrace<<", isBusy="<<(didTimeOut||(retVal>=0))
                <<", runningId="<<_runId;
        if (didTimeOut)
            simTrace<<", **didTimeOut**";
        if (didSuspend > 0) 
            simTrace<<", didSuspend="<<Cosmos::SecondsValue(didSuspend);
        simTrace<<" retVal="<<retVal
                <<std::endl;
    }        
    return retVal;    
}

bool RfHwAreaManager::DelayTag::canMerge(Cosmos::MicroSecDelay::DelayItem *rhs)
{
    DelayTag *rTag(dynamic_cast<DelayTag*>(rhs));
    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"RfHwAreaManager:SbClk:DelayTag::canMerge: id="<<_tagId;
        if (!rTag) simTrace<<" false, rhs=0x"<<rhs;
        else simTrace<<" true, rhsTagId="<<rTag->_tagId;
        simTrace <<std::endl;        
    }        
    if (!rTag) return false;
    return true;
}

//--------------------------------------------------------------------------------------------------
