/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "testerbus/eventbus/EventHandler.h"
#include "testerbus/manager/BusManager.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "ResourceCap.h"

//#include "tester_bus/src/tagtimer/TagManager.h"
//#include "ita/src/signal/SignalManager.h"

using namespace LTXC;
using Core::TesterBusCap;
using Core::TesterBus::BusManager;
using Core::TesterBus::Cap::TBusHwcCmds;
using Core::TesterBus::Cap::ErrorStatusCap;
using Core::TesterBus::InstrumentTable;

//--------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _estatCapPath ("TesterBus.ErrorStatus");

	Cosmos::CapImpl::DriverDesc _tbusDescription("\
TesterBus  top-level access to view system configurationManagement interface.");

	Cosmos::CapImpl::DriverDesc _tbusHwcDescription("\
TesterBus::HWContext common area access interface.");

	Cosmos::CapImpl::DriverDesc _estatDescription("\
TesterBus::ErrorStatus: contains system bus error status information.\n\
Obtained from TesterBus for the whole system or from an individual instrument.");

	Cosmos::CapImpl::CallbackToken tTBDbgFlg("DebugFlags",           Core::TesterBus::BusManager::getDebugFlagTCodes().list("TesterBus debug flags: ",true).c_str());
	Cosmos::CapImpl::CallbackToken tDConfig ("DisplayConfig",        "Displays the basic tester bus setup of the system.");
	Cosmos::CapImpl::CallbackToken tDSlotTbl("DisplaySlotTable",     "Displays the system Instrument Table");
	Cosmos::CapImpl::CallbackToken tDEvsSet ("DisplayEventSetup",    "Displays the Event setup of the system.");
	Cosmos::CapImpl::CallbackToken tDEvsErr ("DisplayEventErrors",   "Displays any unexpected events that have occured.");
	Cosmos::CapImpl::CallbackToken tDEvsHst ("DisplayEventHistory",  "Displays the last 4K events that have occured since last time displayed.");
	Cosmos::CapImpl::CallbackToken tDThrdHst("DisplayThreadHistory", "Displays the last nK thread transactions that have occured since last time displayed, use setS('null') to dump current data, use setS('disable') to turnoff .");
	Cosmos::CapImpl::CallbackToken tDRsrcSet("DisplayResourceSetup", "Displays resource area setup");
	Cosmos::CapImpl::CallbackToken tEvsDLvl ("EventDebugLevel",      "Set/Get event debug level.  Level >= 10 causes pausing on Cpu event generation.");
	Cosmos::CapImpl::CallbackToken tSLogFile("LogFile",              "Set LogFile for testerbus display output.");
	Cosmos::CapImpl::CallbackToken tSTrcFlag("TracingEnable",        "SetBus Tracing on(1)/off(0), get returns State.");

	Cosmos::CapImpl::CallbackToken tSimMode ("IsSimMode",            "Get Simulation mode state.");
	Cosmos::CapImpl::CallbackToken tConfigurator ("SysConfigurator", "Get SystemConfigurator/architecture name (PHX, DMD, or Xseries)");
	Cosmos::CapImpl::CallbackToken tSysType ("SystemType",           "Get SystemType name (EX, MX, Diamondx, LX, Osprey, CX, Mx20c, Diamond10, ... etc)");
	Cosmos::CapImpl::CallbackToken tSysId   ("SystemId",             "Get SystemId (typically the Serial# from the backplaneId)");
	Cosmos::CapImpl::CallbackToken tTstrName("TesterName",           "Get TesterName (hostname on real tester, simulator name in sim)");
	Cosmos::CapImpl::CallbackToken tTstrDir ("TesterDir",            "Get Tester directory (/opt/ltx/ltx_os/testers/<tester_name>)");
	Cosmos::CapImpl::CallbackToken tCalDir  ("CalDir",               "Get Calibration directory (/opt/ltx/ltx_os/testers/<tester_name>/calfiles)");

	Cosmos::CapImpl::CallbackToken tCfgStat("ConfigState",         "TesterBus/System ConfigState.");
	Cosmos::CapImpl::CallbackToken tCfgSBit("ConfigState.Bit",     "TesterBus.Status Bit to check.");
	Cosmos::CapImpl::CallbackToken tCfgSWt ("ConfigState.Wait",    "TesterBus.Status Wait for change.");
	Cosmos::CapImpl::CallbackToken tCfgSTo ("ConfigState.Timeout", "TesterBus.Status Wait Time-out.");

	Cosmos::CapImpl::CallbackToken tMstrClk ("MasterClock",          "Get/Set system MasterClock frequency.");
	Cosmos::CapImpl::CallbackToken tMstrTck ("MasterTick",           "Get/Set tick value to go along with the MasterClock setting.");

	Cosmos::CapImpl::CallbackToken tMltSite ("MultiSiteEnable",      "Set MultiSite state on(1)/off(0), get returns State.");
	Cosmos::CapImpl::CallbackToken tSysTStmp("SysTimeStamp",         "Get current system Event RTC time.");
	Cosmos::CapImpl::CallbackToken tCpuTStmp("CpuTimeStamp",         "Get current Cpu perfCounter time.");
	Cosmos::CapImpl::CallbackToken tThdUCnt ("ThreadUsageCount",     "Get Thread HW usage count.");

	Cosmos::CapImpl::CallbackToken tCtxName("ContextName",          "Set(get) ContextName, used for naming the logging context. IE. ErrorStatus");
	Cosmos::CapImpl::CallbackToken tErrStat("ErrorStatus",          "Check (and clear) current BusStatus, returning ErrorStatus");
	Cosmos::CapImpl::CallbackToken tRdTime ("ReadTime",             "Time mark when error status was read.");
	Cosmos::CapImpl::CallbackToken tDurat  ("Duration",             "Time duration since last error.");
	Cosmos::CapImpl::CallbackToken tHasErr ("HasError",    "Return error (fatal/warn) indication");
	Cosmos::CapImpl::CallbackToken tAccCode("AccumCode",   "Return accumulated messageCode, which can indicate info msg.");
	Cosmos::CapImpl::CallbackToken tSysErr ("HasSysErr",   "Return indication of system error.");
	Cosmos::CapImpl::CallbackToken tErrSlot("Slot", "SlotId of error, getarray returns all slots with error, -1 = system error");
	Cosmos::CapImpl::CallbackToken tErrMsg ("Error", "Access error information for selected slot (int = code, bool = err, string = msg)");

	// Currently unused.
	//Cosmos::CapImpl::CallbackToken tTpUCnt  ("TpUsageCount",         "Get TestProgram HW usage count");
	//Cosmos::CapImpl::CallbackToken tSTagFile("TimeTagFile",          "Set TimeTag output File.");
	//Cosmos::CapImpl::CallbackToken tTagDump ("TimeTagDump",          "Force dump/clear of TimeTag data.");
	//Cosmos::CapImpl::CallbackToken tTagDepth("TimeTagDepth",         "Set TimeTagging depth, get returns current depth");
	//Cosmos::CapImpl::CallbackToken tTagFlag ("TimeTagEnable",        "Set TimeTagging on(1)/off(0), get returns State.");
	//Cosmos::CapImpl::CallbackToken tASitUCnt("AllSiteUsageCount",    "Get All Sites HW usage count.");
	//Cosmos::CapImpl::CallbackToken tAThdUCnt("AllThreadUsageCount",  "Get All Threads HW usage count.");

	// TesterBus common CapArea for HWContext access to the usDelay and Resource.
	Cosmos::CapImpl::CallbackToken tRsrc    ("HWContext.Resource",   "Active resource for area.");
	Cosmos::CapImpl::CallbackToken tDelay   ("HWContext.Delay",      "Active delay for area, Set 0 clears any active delay.");
	Cosmos::CapImpl::CallbackToken tDlyDone ("HWContext.Delay.Done", "Check if Delay is done.");
	Cosmos::CapImpl::CallbackToken tDlyWait ("HWContext.Delay.Wait", "Wait for delay to finish.");

	Cosmos::CpuTickTime _startRef;

	// Static object to force factory creation (& registration) at Dll load time.
	// NOTE:: Must be defined AFTER all dependent CallbackTokens are instanciated.
	TesterBusCap::Factory   _tbusFactory;
	TBusHwcCmds    _tbusCommonCmds;
	ErrorStatusCap::Factory _estatFactory;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
// Global fast access methods:
std::ostream &TesterBusCap::getDisplayStream(Cosmos::CapContext &cxt) {
	return TesterBusCap::Factory::getTesterBusCap(cxt).getDisplayStream();
}

Core::ItaContext &TesterBusCap::getItaContext(Cosmos::CapContext &cxt) {
	return TesterBusCap::Factory::getTesterBusCap(cxt).getItaContext();
}

Core::HWContext &TesterBusCap::getHWC(Cosmos::CapContext &cxt) {
	return TesterBusCap::Factory::getTesterBusCap(cxt).getHWC();
}

Core::HWContext &TesterBusCap::getHWC(Cosmos::CapContext &cxt, const Core::Resource &rsrc) {
	HWContext &hwc(getHWC(cxt));
	hwc.forceResource(rsrc);
	return hwc;
}

Core::HWContext &TesterBusCap::getHWC(Cosmos::CapContext &cxt, const Core::ResourceId &rId) {
	HWContext &hwc(getHWC(cxt));
	hwc.forceResource(rId);
	return hwc;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
TesterBusCap::Factory::Factory(): 
	CapFactory("TesterBus")
{
	if (this != &_tbusFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus only supports singleton existence.",
					 "Multiple existence requested");

	//--------------------------------------------------------------------
	// Register our callbacks.
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory>(tCtxName,this,&TesterBusCap::setContextName, &TesterBusCap::getContextName));

	Cosmos::CapDriverAnyCallback<TesterBusCap,TesterBusCap::Factory> *estatCb;
	add(estatCb = new Cosmos::CapDriverAnyCallback<TesterBusCap,TesterBusCap::Factory>(tErrStat,this));
	estatCb->addArea(0,&TesterBusCap::checkErrStat);
	estatCb->addS   (&TesterBusCap::dispErrStat,&TesterBusCap::getErrStat);
	estatCb->addB   (0,&TesterBusCap::bGetErrStat);

	add(new Cosmos::CapDriverDCallback<TesterBusCap,TesterBusCap::Factory>(tMstrClk  ,this,&TesterBusCap::setSysMasterClock, &TesterBusCap::getSysMasterClock));
	add(new Cosmos::CapDriverLLCallback<TesterBusCap,TesterBusCap::Factory>(tMstrTck  ,this,&TesterBusCap::setSysMasterTicks, &TesterBusCap::getSysMasterTicks));

	//  TBus debug control flags.
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory>(tTBDbgFlg ,this,&TesterBusCap::setTBusDbgFlags, &TesterBusCap::getTBusDbgFlags));

	//  TBus status access.
	Cosmos::CapDriverAnyCallback<TesterBusCap,TesterBusCap::Factory> *cfgStatCb;
	add(cfgStatCb = new Cosmos::CapDriverAnyCallback<TesterBusCap,TesterBusCap::Factory>(tCfgStat,this));
	cfgStatCb->addS(0,&TesterBusCap::getTBusStateFlags);
	cfgStatCb->addI(0,&TesterBusCap::getTBusStateCode);

	Cosmos::CapDriverAnyCallback<TesterBusCap,TesterBusCap::Factory> *cfgSBitCb;
	add(cfgSBitCb = new Cosmos::CapDriverAnyCallback<TesterBusCap,TesterBusCap::Factory>(tCfgSBit,this));
	cfgSBitCb->addS(&TesterBusCap::setTStatBitSelect,&TesterBusCap::getTStatBitSelect);
	cfgSBitCb->addB(&TesterBusCap::setTBusFlagState,&TesterBusCap::getTBusFlagState);
	add(new Cosmos::CapDriverBCallback<TesterBusCap,TesterBusCap::Factory> (tCfgSWt,this,0,&TesterBusCap::waitTStatChange));
	add(new Cosmos::CapDriverDCallback<TesterBusCap,TesterBusCap::Factory> (tCfgSTo,this,&TesterBusCap::setTStatWTout,&TesterBusCap::getTStatWTout));

	//  General display commands.
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tDConfig ,this,&TesterBusCap::displayTbusConfig,&TesterBusCap::getTbusConfig));
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tDSlotTbl,this,&TesterBusCap::displaySlotTbl,   &TesterBusCap::getSlotTable));
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tDEvsSet, this,&TesterBusCap::displayEvsSetup,  &TesterBusCap::getEvsSetup));
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tDEvsErr, this,&TesterBusCap::displayEvsErrs,   &TesterBusCap::getEvsErrors));
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tDEvsHst, this,&TesterBusCap::displayEvsHistory,&TesterBusCap::getEvsHistory));
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tDThrdHst,this,&TesterBusCap::displayThreadHist,&TesterBusCap::getThreadHist));
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tDRsrcSet,this,&TesterBusCap::displayRsrcSetup, &TesterBusCap::getRsrcSetup));

	//  Log file for display commands.
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tSLogFile,this,&TesterBusCap::setLogFile,    &TesterBusCap::getLogFile));

	//  Event debug control.
	add(new Cosmos::CapDriverICallback<TesterBusCap,TesterBusCap::Factory> (tEvsDLvl, this,&TesterBusCap::evsDebugLevel, &TesterBusCap::getEvsDebugLevel));

	//  SimMode query.
	add(new Cosmos::CapDriverBCallback<TesterBusCap,TesterBusCap::Factory> (tSimMode, this,0,&TesterBusCap::getSimMode));
	// ConfiguratorName query (responses are "PHX", "DMD", "Xseries") ... or "UNKNOWN"?
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tConfigurator, this,0,&TesterBusCap::getSystemConfiguratorName));
	//  SysType query. (responses are "PHX", "DMD", "EX", "MX", "MX20c", "LX", etc.)
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tSysType, this,0,&TesterBusCap::getSysType));
	//  SysId query.
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tSysId,   this,0,&TesterBusCap::getSysId));
	//  TesterName query.
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tTstrName,this,0,&TesterBusCap::getTesterName));
	//  TesterDir query.
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tTstrDir,this,0,&TesterBusCap::getTesterDir));
	//  CalDir query.
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tCalDir,this,0,&TesterBusCap::getCalibrationDir));

	//  Autolog - trace control (On/Off , logFile)
	add(new Cosmos::CapDriverBCallback<TesterBusCap,TesterBusCap::Factory> (tSTrcFlag,this,&TesterBusCap::traceEnable,   &TesterBusCap::getTraceMode));

	//  Register bus tag time control (On/Off, depth, logFile, dumpResults)
	//add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tSTagFile,this,&TesterBusCap::setTagFile,    &TesterBusCap::getTagFile));
	//add(new Cosmos::CapDriverBCallback<TesterBusCap,TesterBusCap::Factory> (tTagFlag ,this,&TesterBusCap::tagTimeEnable, &TesterBusCap::getTagMode));
	//add(new Cosmos::CapDriverICallback<TesterBusCap,TesterBusCap::Factory> (tTagDepth,this,&TesterBusCap::setTagDepth,   &TesterBusCap::getTagDepth));
	//add(new Cosmos::CapDriverICallback<TesterBusCap,TesterBusCap::Factory> (tTagDump ,this,&TesterBusCap::doTagDump,     0));

	//  Multisite on/off control.
	add(new Cosmos::CapDriverSCallback<TesterBusCap,TesterBusCap::Factory> (tMltSite ,this,&TesterBusCap::processingMode, &TesterBusCap::getProcessingMode));

	//  Init the performance count setup.
	add(new Cosmos::CapDriverDCallback<TesterBusCap,TesterBusCap::Factory>(tSysTStmp,this,0,&TesterBusCap::getSysTimeStamp));
	add(new Cosmos::CapDriverDCallback<TesterBusCap,TesterBusCap::Factory>(tCpuTStmp,this,0,&TesterBusCap::getCpuTimeStamp));
	add(new Cosmos::CapDriverICallback<TesterBusCap,TesterBusCap::Factory>(tThdUCnt ,this,0,&TesterBusCap::getThreadUsageCnt));

	//add(new Cosmos::CapDriverLLCallback<TesterBusCap,TesterBusCap::Factory>(tTpUCnt  ,this,0,&TesterBusCap::getTpUsageCount));
	//add(new Cosmos::CapDriverLLCallback<TesterBusCap,TesterBusCap::Factory>(tASitUCnt,this,0,0,0,&TesterBusCap::getAllSiteUsageCount));
	//add(new Cosmos::CapDriverLLCallback<TesterBusCap,TesterBusCap::Factory>(tAThdUCnt,this,0,0,0,&TesterBusCap::getAllThreadeUsageCount));
}

TesterBusCap::Factory::~Factory()
{
}

void TesterBusCap::Factory::doInit(Cosmos::CapContext&)
{
}

void TesterBusCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &TesterBusCap::Factory::getDescription() const
{
	return _tbusDescription;
}

TesterBusCap *TesterBusCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	return &getTesterBusCap(cxt);
}

TesterBusCap *TesterBusCap::Factory::find(Cosmos::CapContext &cxt)
{
	TesterBusCap *dvr(static_cast<TesterBusCap*>(cxt.getDriver(&_tbusFactory)));
	if (!dvr) return 0;
	return dvr;
}

TesterBusCap &TesterBusCap::Factory::getTesterBusCap(Cosmos::CapContext &cxt)
{
	TesterBusCap *dvr(static_cast<TesterBusCap*>(cxt.getDriver(&_tbusFactory)));
	if (!dvr) cxt.setDriver(&_tbusFactory, dvr = new TesterBusCap(cxt));
	return *dvr;
}

//--------------------------------------------------------------------------------------
TesterBusCap::TesterBusCap(Cosmos::CapContext &cxt):
	CapDriver(_tbusFactory), _itaRoot(cxt), _ctxName("TesterBusCap"), 
	_usTStateWaitTout(1000000), _lastTbusState(0), _svMclkTick(0), _ostr(&std::cout)
{
}

TesterBusCap::~TesterBusCap()
{
}

void _stuffCapContext(Cosmos::CapContext &cxt) {
}

void TesterBusCap::updateGlobalDelay()
{
	_itaRoot.getHWContext().updateGlobalDelay();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::getSimMode(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = isSimMode();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::setSysMasterClock(const Cosmos::Token&, double val, Cosmos::CapContext&, bool vflg)
{
	if (!vflg) 
		TesterBusIf().setMasterClockFreq(val, _svMclkTick);
}

void TesterBusCap::getSysMasterClock (const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = TesterBusIf().getMasterClockFreq();
}

void TesterBusCap::setSysMasterTicks(const Cosmos::Token&, long long val, Cosmos::CapContext&, bool vflg)
{
    _svMclkTick = val;
}

void TesterBusCap::getSysMasterTicks (const Cosmos::Token&, long long &val, Cosmos::CapContext&)
{
	val = TesterBusIf().getMasterClockTicks();
}

//--------------------------------------------------------------------------------------
const Cosmos::CapRoute::Node *TesterBusCap::checkErrStat(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext&)
{
	TesterBus::ErrorStatus stat;
	TesterBusIf().checkAndClearStatus(stat, _ctxName);
	return TesterBus::Cap::ErrorStatusCap::Factory::stuff(value, stat);
}

namespace {
	bool _checkBusStatus(const std::string &name, std::ostream &ostr) {
		Core::TesterBus::ErrorStatus errStat;
		if (!Core::TesterBusIf().checkAndClearStatus(errStat, name)) 
			return false; // No errors, nothing to do.

		ostr<<name<<"::System bus errors"<<std::endl;
		for(Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(errStat.msgMap().begin()),
				seitr(errStat.msgMap().end()); sitr != seitr; ++sitr)
			for(Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()),
					meItr(sitr->second.end()); mitr != meItr; ++mitr) {
				if (sitr->first<0) ostr<<" System: 0x";
				else ostr<<" Slot["<<sitr->first<<"]: 0x";
				ostr<<std::hex<<mitr->first<<std::dec<<" "<<mitr->second<<std::endl;
			}
		return true;
	}
}

void TesterBusCap::dispErrStat(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	if (!_checkBusStatus(_ctxName, *_ostr)) 
		(*_ostr) <<_ctxName<<": No Bus errors detected" <<std::endl;
}

void TesterBusCap::bGetErrStat(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = _checkBusStatus(_ctxName, *_ostr);
}

void TesterBusCap::getErrStat(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	if (_checkBusStatus(_ctxName, sstr))
		val = sstr.str();
	else
		val.clear();			// Empty string == no errors detected.
}

//--------------------------------------------------------------------------------------
void TesterBusCap::setContextName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (val.empty()) _ctxName = "TesterBusCap";
	else _ctxName = val;
}

void TesterBusCap::getContextName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _ctxName;
}

//--------------------------------------------------------------------------------------
void TesterBusCap::traceEnable(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	if (val) enableLog();
	else disableLog();
	if (isLoggingOn()) std::cout<<"TesterBus Tracing enabled."<<std::endl;
	else std::cout<<"TesterBus Tracing disabled."<<std::endl;
}

void TesterBusCap::getTraceMode(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = isLoggingOn();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::processingMode(const Cosmos::Token&, std::string const &val, Cosmos::CapContext&, bool)
{
	Cosmos::TokenCodeSet const &tCodes(BusManager::getInstance().getProcessingModeTCodes());
	BusManager::getInstance().setProcessingMode(static_cast<TesterBus::ProcessingMode>(tCodes.find(val.c_str(), true)->code()));
}

void TesterBusCap::getProcessingMode(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	Cosmos::TokenCodeSet const &tCodes(BusManager::getInstance().getProcessingModeTCodes());
	val = tCodes.name(BusManager::getInstance().getProcessingMode());
}

//--------------------------------------------------------------------------------------
void TesterBusCap::setTBusDbgFlags(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	unsigned int dFlgs = 0;
	const Cosmos::TokenCodeSet &tCodes(BusManager::getInstance().getDebugFlagTCodes());
	size_t b = 0, e = val.length();
	while(b < e) {
		size_t n = val.find_first_of(',',b);
		if (n == std::string::npos) n = e;
		if (b < n) dFlgs |= tCodes.find(val.substr(b,(n-b)).c_str(),true)->code();
		b = n+1;
	}
	BusManager::getInstance().setDebugFlags(dFlgs);
}

void TesterBusCap::getTBusDbgFlags(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	const Cosmos::TokenCodeSet &tCodes(BusManager::getInstance().getDebugFlagTCodes());
	unsigned int dFlgs = BusManager::getInstance().getDebugFlags();
	val.clear();
	for(int msk = 1, i = 32; --i>=0; msk<<=1)
		if (dFlgs & msk) {
			if (!val.empty()) val += ',';
			val += tCodes.name(msk);
		}
}

//--------------------------------------------------------------------------------------
void TesterBusCap::displayTbusConfig(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (!_logName.empty()) std::cout<<"Logging TesterBusConfig to outputFile: "<<_logName<<std::endl;
	BusManager::getInstance().displayConfig(*_ostr);
} 

void TesterBusCap::getTbusConfig(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	BusManager::getInstance().displayConfig(sstr);
	val = sstr.str();
} 

//--------------------------------------------------------------------------------------
void TesterBusCap::displaySlotTbl(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (!_logName.empty()) std::cout<<"Logging SlotTable to outputFile: "<<_logName<<std::endl;
	InstrumentTable::getInstrumentTable().displayConfig(*_ostr);
} 

void TesterBusCap::getSlotTable(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	InstrumentTable::getInstrumentTable().displayConfig(sstr);
	val = sstr.str();
} 

//--------------------------------------------------------------------------------------
void TesterBusCap::displayRsrcSetup(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (!_logName.empty()) std::cout<<"Logging ResourceSetup to outputFile: "<<_logName<<std::endl;
	ResourceManager::Reference().displayConfig(*_ostr, (!val.empty()?ConfigDisplay::Extra:
														ConfigDisplay::Normal));
}

void TesterBusCap::getRsrcSetup(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	ResourceManager::Reference().displayConfig(sstr, ConfigDisplay::Extra);
	val = sstr.str();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::setLogFile(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if(_logFile.is_open()) {
		_logFile.close();
		std::cout << "TesterBus:: Closing logFile: "<<_logName<<std::endl;
	}
	_ostr = &std::cout;
	_logName = val;
	if (!_logName.empty()) {
		_logFile.open(_logName.c_str());
		if(!_logFile.is_open()) {
			std::cout <<"TesterBus:: Cannot open logFile: " <<_logName<< std::endl;
			_logName.clear();
		}
		else {
			std::cout <<"TesterBus:: Opened logFile: "<<_logName<<std::endl;
			_ostr = &_logFile;
		}
	}
}

void TesterBusCap::getLogFile(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	if (!_logName.empty()) sstr <<_logName;
		else sstr << "std::cout";
	val = sstr.str();
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
void TesterBusCap::getSysTimeStamp(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	EventTimeMark ctime(EventTimeMark::Sys);
	BusManager::getInstance().getEventHandler().setCurrentTime(ctime);
	val = ctime.getTime();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::getCpuTimeStamp(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = Cosmos::CpuTickTime().time(_startRef);
}

//--------------------------------------------------------------------------------------
void TesterBusCap::getThreadUsageCnt(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = getThreadInfo().getActivityCount();
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
void TesterBusCap::setTStatBitSelect(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_tbusSelectBit = val;
}

void TesterBusCap::getTStatBitSelect(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _tbusSelectBit;
}

//--------------------------------------------------------------------------------------
void TesterBusCap::setTBusFlagState(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	const Cosmos::TokenCode *tCode(BusManager::getInstance().getTBusStateTCodes().find(_tbusSelectBit.c_str()));
	if (tCode) {
		if (val) BusManager::getInstance().setTBusState(tCode->code());
		else     BusManager::getInstance().clrTBusState(tCode->code());
		return;
	}
	std::stringstream detail;
	detail<<"Selected:"<<_tbusSelectBit<<", available: "<<BusManager::getInstance().getTBusStateTCodes().list();
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "TesterBusCap::setTBusFlagState unknown selection", detail.str());
}

void TesterBusCap::setTStatWTout(const Cosmos::Token&, double val, Cosmos::CapContext&, bool)
{
	if        (val <= 0) _usTStateWaitTout = 0;
	else if (val > 20.0) _usTStateWaitTout = 20000000; // 20 sec max timeout.
	else                 _usTStateWaitTout = (unsigned int) (val * 1e6); // Convert to usec.
}

void TesterBusCap::getTStatWTout(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _usTStateWaitTout;
	val *= 1e-6; // Convert to sec.
}

void TesterBusCap::waitTStatChange(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	unsigned int newval = BusManager::getInstance().waitForTBusChange(_lastTbusState, _usTStateWaitTout);
	if (_lastTbusState == newval) val = false;
	else {
		val = true;
		_lastTbusState = newval;
	}
}

unsigned int TesterBusCap::_getTBusState()
{
	return _lastTbusState = BusManager::getInstance().getTBusState();
}


void TesterBusCap::getTBusFlagState(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	const Cosmos::TokenCode *tCode(BusManager::getInstance().getTBusStateTCodes().find(_tbusSelectBit.c_str()));
	if (tCode) {
		val = (_getTBusState() & tCode->code()) != 0;
		return;
	}
	std::stringstream detail;
	detail<<"Selected:"<<_tbusSelectBit<<", available: "<<BusManager::getInstance().getTBusStateTCodes().list();
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "TesterBusCap::getTBusFlagState unknown selection", detail.str());
}

void TesterBusCap::getTBusStateCode(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _getTBusState();
}

void TesterBusCap::getTBusStateFlags(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	const Cosmos::TokenCodeSet &tCodes(BusManager::getInstance().getTBusStateTCodes());
	unsigned int stat = _getTBusState();
	val.clear();
	for(int msk(1), i(32); --i>=0; msk<<=1)
		if (stat & msk) {
			if (!val.empty()) val += ',';
			val += tCodes.name(msk);
		}
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
void TesterBusCap::displayEvsSetup(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (!_logName.empty()) std::cout<<"Logging EventSetup to outputFile: "<<_logName<<std::endl;
	BusManager::getInstance().getEventHandler().displayConfig(*_ostr);
}

void TesterBusCap::getEvsSetup(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	BusManager::getInstance().getEventHandler().displayConfig(sstr);
	val = sstr.str();
} 

//--------------------------------------------------------------------------------------
void TesterBusCap::displayEvsErrs(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (!_logName.empty()) std::cout<<"Logging EventErrors to outputFile: "<<_logName<<std::endl;
	BusManager::getInstance().getEventHandler().displayErrors(*_ostr);
}

void TesterBusCap::getEvsErrors(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	BusManager::getInstance().getEventHandler().displayErrors(sstr);
	val = sstr.str();
} 

//--------------------------------------------------------------------------------------
void TesterBusCap::displayEvsHistory(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (!_logName.empty()) std::cout<<"Logging EventHistory to outputFile: "<<_logName<<std::endl;
	BusManager::getInstance().getEventHandler().displayEvents(*_ostr);
}

void TesterBusCap::getEvsHistory(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	BusManager::getInstance().getEventHandler().displayEvents(sstr);
	val = sstr.str();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::evsDebugLevel(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	//xxxx BusManager::getInstance().getEventHandler().setDebugLevel(val);
}

void TesterBusCap::getEvsDebugLevel(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	int clevel(0); // = BusManager::getInstance().getEventHandler().setDebugLevel(0);
	//BusManager::getInstance().getEventHandler().setDebugLevel(clevel);
	val = clevel;
}

//--------------------------------------------------------------------------------------
void TesterBusCap::displayThreadHist(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (!_logName.empty()) std::cout<<"Logging ThreadHistory to outputFile: "<<_logName<<std::endl;
	Cosmos::Token tok(val.c_str());
	if (tok == "disable") 
		Cosmos::BasicThread::enableTagCollection(false);
	else {
		Cosmos::BasicThread::enableTagCollection(true);
		if (tok == "null")
			Cosmos::BasicThread::getTagResults(0);
		else
			Cosmos::BasicThread::getTagResults(_ostr);	// Dump to selected output.
	}
}

void TesterBusCap::getThreadHist(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	Cosmos::BasicThread::enableTagCollection(true);
	Cosmos::BasicThread::getTagResults(&sstr);
	val = sstr.str();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::getSystemConfiguratorName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = BusManager::getInstance().getSystemConfiguratorName();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::getSysType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = BusManager::getInstance().getSystemTypeName();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::getSysId(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = BusManager::getInstance().getSystemId();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::getTesterName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = BusManager::getInstance().getTesterName();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::getTesterDir(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = "/opt/ltx_nic";
	if (Cosmos::FileUtil::fileExists(val)) // if the path does exist return.
		return;

	if (!BusManager::getInstance().getTesterName().empty()) // if the path does not exists try with the tester name
		val = "/opt/ltx/ltx_os/testers/"+BusManager::getInstance().getTesterName();
	else
		val.clear(); // Clear val
}

//--------------------------------------------------------------------------------------
void TesterBusCap::getCalibrationDir(const Cosmos::Token &token, std::string &val, Cosmos::CapContext &cxt)
{
	char const *calDirEnv(getenv("CALFILES"));
	if (calDirEnv)
		val = calDirEnv;
	else {
		getTesterDir(token, val, cxt);
		if (!val.empty())
			val += "/calfiles";
	}
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
TBusHwcCmds::TBusHwcCmds():
	CommonCapFactory("TesterBus::Common")
{
	if (this != &_tbusCommonCmds)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::Common only supports singleton existence.",
					 "Multiple existence requested");

	//--------------------------------------------------------------------
	// Register our callbacks.
	add(new Cosmos::CapFactoryDCallback<TBusHwcCmds> (tDelay,  this,&TBusHwcCmds::setDelay,&TBusHwcCmds::getDelay));
	add(new Cosmos::CapFactoryBCallback<TBusHwcCmds> (tDlyDone,this,0,&TBusHwcCmds::dlyDone));

	Cosmos::CapFactoryAnyCallback<TBusHwcCmds> *dwaitCb;
	add(dwaitCb = new Cosmos::CapFactoryAnyCallback<TBusHwcCmds>(tDlyWait,this));
	dwaitCb->addD     (&TBusHwcCmds::waitDelay,0);
	dwaitCb->addInvoke(&TBusHwcCmds::dlyWait);

	Cosmos::CapFactoryAnyCallback<TBusHwcCmds> *rsrcCb;
	add(rsrcCb = new Cosmos::CapFactoryAnyCallback<TBusHwcCmds>(tRsrc,this));
	rsrcCb->addArea(&TBusHwcCmds::setRsrA,0);
	rsrcCb->addS   (&TBusHwcCmds::setRsrc,&TBusHwcCmds::getRsrc);
}

TBusHwcCmds::~TBusHwcCmds()
{
}

const Cosmos::CapImpl::DriverDesc &TBusHwcCmds::getDescription() const
{
	return _tbusHwcDescription;
}

void TBusHwcCmds::setRsrA(const Cosmos::Token &t, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
	const Resource *rsrc(ResourceCap::Factory::find(val));
	if (!rsrc) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (t.str()+".setArea(Resource) resource not available"),
						  ("AreaName= "+val.getAreaName()));

	TesterBusCap::getHWC(cxt).forceResource(*rsrc); // Stuff into the context.
}

void TBusHwcCmds::setRsrc(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	bool validRsrc;
	Core::Resource rsrc(val, &validRsrc);
	if (!validRsrc)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (t.str()+".setS(Name) undefined resource given"),
						  ("ResourceName= "+val));

	TesterBusCap::getHWC(cxt).forceResource(rsrc); // Stuff into the context.
}

void TBusHwcCmds::getRsrc(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = TesterBusCap::getHWC(cxt).getResource().getName();
}

void TBusHwcCmds::setDelay(const Cosmos::Token&, double val, Cosmos::CapContext &cxt, bool)
{
	if (val < 1e-15) TesterBusCap::getHWC(cxt).usDelay().clear();
	else {
		unsigned int usDly((unsigned int) (val * 1e6)); // Convert sec value to uS int.
		TesterBusCap::getHWC(cxt).usDelay() |= usDly;
	}
}

void TBusHwcCmds::waitDelay(const Cosmos::Token&, double val, Cosmos::CapContext &cxt, bool)
{
	Cosmos::MicroSecDelay &usDly(TesterBusCap::getHWC(cxt).usDelay());
	if (val >= 1e-15) {
		unsigned int usVal((unsigned int) (val * 1e6)); // Convert sec value to uS int.
		usDly |= usVal;
	}
	usDly.wait();
}

void TBusHwcCmds::getDelay(const Cosmos::Token&, double &val, Cosmos::CapContext &cxt)
{
	unsigned int usDly(TesterBusCap::getHWC(cxt).usDelay().remaining());
	val = usDly * 1e-6; // Convert to seconds value.
}

void TBusHwcCmds::dlyDone(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = TesterBusCap::getHWC(cxt).usDelay().isDone();
}

void TBusHwcCmds::dlyWait(const Cosmos::Token&, Cosmos::CapContext &cxt)
{
	TesterBusCap::getHWC(cxt).usDelay().wait();
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
ErrorStatusCap::Factory::Factory():
	CapFactory(_estatCapPath.str())
{
	if (this != &_estatFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::ErrorStatus only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverDCallback<ErrorStatusCap,ErrorStatusCap::Factory>(tRdTime ,this,0,&ErrorStatusCap::getReadTime));
	add(new Cosmos::CapDriverDCallback<ErrorStatusCap,ErrorStatusCap::Factory>(tDurat  ,this,0,&ErrorStatusCap::getDuration));
	add(new Cosmos::CapDriverBCallback<ErrorStatusCap,ErrorStatusCap::Factory>(tHasErr ,this,0,&ErrorStatusCap::getHasErr));
	add(new Cosmos::CapDriverBCallback<ErrorStatusCap,ErrorStatusCap::Factory>(tSysErr ,this,0,&ErrorStatusCap::getHasSysErr));
	add(new Cosmos::CapDriverICallback<ErrorStatusCap,ErrorStatusCap::Factory>(tAccCode,this,0,&ErrorStatusCap::getAccCode));
	add(new Cosmos::CapDriverICallback<ErrorStatusCap,ErrorStatusCap::Factory>(tErrSlot,this,&ErrorStatusCap::setSlotId,0,
																	  0,&ErrorStatusCap::getErrSlots));
	Cosmos::CapDriverAnyCallback<ErrorStatusCap,ErrorStatusCap::Factory> *errCb;
	add(errCb = new Cosmos::CapDriverAnyCallback<ErrorStatusCap,ErrorStatusCap::Factory>(tErrMsg,this));
	errCb->addB(0,&ErrorStatusCap::getErr,0,&ErrorStatusCap::getErrs);
	errCb->addI(0,&ErrorStatusCap::getErr,0,&ErrorStatusCap::getErrs);
	errCb->addS(0,&ErrorStatusCap::getErr,0,&ErrorStatusCap::getErrs);
}

ErrorStatusCap::Factory::~Factory()
{
}

void ErrorStatusCap::Factory::doInit(Cosmos::CapContext&)
{
}

void ErrorStatusCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &ErrorStatusCap::Factory::getDescription() const
{
	return _estatDescription;
}

ErrorStatusCap *ErrorStatusCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	ErrorStatusCap *dvr = static_cast<ErrorStatusCap*>(cxt.getDriver(this));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" ErrorStatus not available"), 
					  "Area only available from the TesterBus or an Instrument");
}

const Cosmos::CapRoute::Node *ErrorStatusCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::TesterBus::ErrorStatus &stat)
{	// Stuff new driver into the context, and return pointer to contained errStat object.
	cxt.setDriver(&_estatFactory, new ErrorStatusCap(stat));
	return _estatFactory.getRouteNode(_estatCapPath, cxt);
}

//--------------------------------------------------------------------------------------
ErrorStatusCap::ErrorStatusCap(const Core::TesterBus::ErrorStatus &ref):
	CapDriver(_estatFactory), _stat(ref), _slot(-1)
{
}

ErrorStatusCap::~ErrorStatusCap()
{
}

void ErrorStatusCap::getReadTime(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _stat.readTime();
}

void ErrorStatusCap::getDuration(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _stat.duration();
}

void ErrorStatusCap::getHasErr(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = _stat.hasError();
}

void ErrorStatusCap::getHasSysErr(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = _stat.hasSysError();
}

void ErrorStatusCap::getAccCode(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _stat.accumCode();
}

void ErrorStatusCap::getErrSlots(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
	arr.resize(_stat.msgMap().size());
	int i(0);
	for(ErrorStatus::MsgMap::const_iterator itr(_stat.msgMap().begin()), eItr(_stat.msgMap().end()); 
		itr != eItr; ++itr, ++i) arr[i] = itr->first;
}

void ErrorStatusCap::setSlotId(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_slot = val;
}

namespace {
	unsigned int accumErr(const Core::TesterBus::ErrorStatus::ErrList &errs, std::ostream *ostr) {
		unsigned int err(0);
		for(unsigned int i(0); i < errs.size(); ++i) {
			err |= errs[i].first;
			if (ostr) *ostr<<errs[i].second<<std::endl;
		}
		return err;
	}
}

void ErrorStatusCap::getErr(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = (accumErr(_stat.errMessages(_slot),0) & TesterBus::ErrorStatus::AnyErr) != 0;
}

void ErrorStatusCap::getErr(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = accumErr(_stat.errMessages(_slot),0);
}

void ErrorStatusCap::getErr(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream msg;
	accumErr(_stat.errMessages(_slot),&msg);
	val = msg.str();
}

void ErrorStatusCap::getErrs(const Cosmos::Token&, Cosmos::ArrayOfBool &arr, int,int, Cosmos::CapContext&)
{
	arr.resize(_stat.msgMap().size());
	int i(0);
	for(ErrorStatus::MsgMap::const_iterator itr(_stat.msgMap().begin()), 
			eItr(_stat.msgMap().end()); itr != eItr; ++itr, ++i) 
		arr[i] = (accumErr(itr->second,0) & TesterBus::ErrorStatus::AnyErr) != 0;
}

void ErrorStatusCap::getErrs(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
	arr.resize(_stat.msgMap().size());
	int i(0);
	for(ErrorStatus::MsgMap::const_iterator itr(_stat.msgMap().begin()), 
			eItr(_stat.msgMap().end()); itr != eItr; ++itr, ++i) 
		arr[i] = accumErr(itr->second,0);
}

void ErrorStatusCap::getErrs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	arr.resize(_stat.msgMap().size());
	int i(0);
	for(ErrorStatus::MsgMap::const_iterator itr(_stat.msgMap().begin()), 
			eItr(_stat.msgMap().end()); itr != eItr; ++itr, ++i) {
		std::stringstream msg;
		accumErr(itr->second,&msg);
		arr[i] = msg.str();
	}
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
#ifdef skipit
void TesterBusCap::getTpUsageCount(const Cosmos::Token&, __int64 &val, Cosmos::CapContext&)
{
	val = TesterBus::ResourceManager::Reference().getParticipateUsageCount();
}

void TesterBusCap::getAllSiteUsageCount(const Cosmos::Token&, Cosmos::ArrayOfLongLong &val, int,int, Cosmos::CapContext&)
{
	BusManager::getInstance().getSiteActivityCount(val);
}

void TesterBusCap::getAllThreadeUsageCount(const Cosmos::Token&, Cosmos::ArrayOfLongLong &val, int,int, Cosmos::CapContext&)
{
	BusManager::getInstance().getThreadActivityCount(val);
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
void TesterBusCap::setTagFile(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	lib::tagtimer::TagManager::Reference().setLogName(val);
}

void TesterBusCap::getTagFile(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	sstr << lib::tagtimer::TagManager::Reference().getLogName();
	val = sstr.str();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::tagTimeEnable(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	lib::tagtimer::TagManager::Reference().setEnable(val);
}

void TesterBusCap::getTagMode(const Cosmos::Token&, bool &val, Cosmos::CapContext&) 
{
	val = lib::tagtimer::TagManager::Reference().isEnabled();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::setTagDepth(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	lib::tagtimer::TagManager::Reference().setDepth(val);
}

void TesterBusCap::getTagDepth(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = lib::tagtimer::TagManager::Reference().getDepth();
}

//--------------------------------------------------------------------------------------
void TesterBusCap::doTagDump(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	lib::tagtimer::TagManager::Reference().doFinalDisplay();
}
#endif // skipit
//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
