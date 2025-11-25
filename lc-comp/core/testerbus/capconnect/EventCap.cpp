/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "EventCap.h" // Assure can compile standalone.
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/manager/BusManager.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "TesterBusCap.h" // For access to Resource object.
#include <iomanip>

using namespace LTXC;
using Core::TesterBus::Cap::EventCblCap;
using Core::TesterBus::Cap::EventDbgCap;
using Core::TesterBus::Cap::EventFldCap;
using Core::TesterBus::Cap::EventIntCap;
using Core::TesterBus::Cap::EventMsgCap;
using Core::TesterBus::Cap::EventSysCap;
using Core::TesterBus::Cap::EventTmkCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _evCblCapPath("TesterBus.Event.Capability");
	const Cosmos::Token _evDbgCapPath("TesterBus.Event.Debug");
	const Cosmos::Token _evFldCapPath("TesterBus.Event.Folder");
	const Cosmos::Token _evIntCapPath("TesterBus.Event.Intent");
	const Cosmos::Token _evMsgCapPath("TesterBus.Event.Message");
	const Cosmos::Token _evSysCapPath("TesterBus.Event");
	const Cosmos::Token _evTmkCapPath("TesterBus.Event.TimeMark");

	Cosmos::CapImpl::DriverDesc _evSysDescription("\
TesterBus::Event:  Provides access to system Core::EventHandler.");

	Cosmos::CapImpl::DriverDesc _evCblDescription("\
TesterBus::Event.Capability:  Provides instrument specific description of event capabilties.");

	Cosmos::CapImpl::DriverDesc _evDbgDescription("\
TesterBus::Event.Debug:  Provides debug runtime display access to Event system actions.\
selected folder(s) can be monitored for HwAccess of register/release and message generate event.\
Client activation triggers event system logging (as minimal as possible) for selected actions.");

	Cosmos::CapImpl::DriverDesc _evFldDescription("\
TesterBus::Event.Folder: A handle to the eventSystem control mechanism. \
Folders contain eventMessages which define the specific handshake signals \
used to corrodinate testing activities.  Folders are registered to allocate \
system usage and are released when complete to free HW for next test setup.");

	Cosmos::CapImpl::DriverDesc _evIntDescription("\
TesterBus::Event.Intent: Provides access to event.message Intent. \
EventMessages contain Generation intent and Action intent. \
The system matches the requested intent with the instrument capabilities \
to provide a set of programmable HW actions used to setup the HW. \
An intent defines a named action for a resource with a set attribute details.");

	Cosmos::CapImpl::DriverDesc _evMsgDescription("\
TesterBus::Event.Message:  A handle to a specific test event. Each event has \
a set of Generator-actions and a set of Actor-actions used to describe the \
required system setup. From execution it contains a list of TimeMarks \
indicating execution results");

	Cosmos::CapImpl::DriverDesc _evTmkDescription("\
TesterBus::Event.TimeMark: A handle to a specific event ocurranc which indicates absolute time.");

    //--------------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------------		
    Cosmos::CapImpl::CallbackToken tCName("Name",   "Capability name");
	Cosmos::CapImpl::CallbackToken tCDisp("Display","Display select(Resource) capabilities.");
	Cosmos::CapImpl::CallbackToken tIName("Name",   "Intent name");
	Cosmos::CapImpl::CallbackToken tIDisp("Display","Display intent.");
	Cosmos::CapImpl::CallbackToken tAPars("AttrParse","Parse Attribute value(s)");
	Cosmos::CapImpl::CallbackToken tAName("Attr",   "Attribute name");
	Cosmos::CapImpl::CallbackToken tAVals("Value",  "Attribute value(s)");

	Cosmos::CapImpl::CallbackToken tSelect("Select","Navigation selection name/index");
	Cosmos::CapImpl::CallbackToken tFFind ("Find",  "Find selected folder");
	Cosmos::CapImpl::CallbackToken tRename("Rename","Rename folder");
	Cosmos::CapImpl::CallbackToken tFName ("Name","Folder name");
	Cosmos::CapImpl::CallbackToken tFUid  ("Uid","Folder Unique ID");
	Cosmos::CapImpl::CallbackToken tCreate("Create","Create new folder");
	Cosmos::CapImpl::CallbackToken tFDisp ("Display","Display folder information");
	Cosmos::CapImpl::CallbackToken tGetMHId("MsgHwId","Return selected msg HwId. Array=all: Msg+Act..+Gen..");

	Cosmos::CapImpl::CallbackToken tMName ("Name","Message name");
	Cosmos::CapImpl::CallbackToken tMUid  ("Uid","Message Unique ID");
	Cosmos::CapImpl::CallbackToken tMTInfo("TypeInfo","Message Type info");
	Cosmos::CapImpl::CallbackToken tThdId ("ThreadId","Registered ThreadID, 0= not active");
	Cosmos::CapImpl::CallbackToken tEvHwId("EventId", "Message HwId from last registration (index to EventFolder/EventHandler)");
	Cosmos::CapImpl::CallbackToken tIsRec ("IsRecorded","True if message is recorded (Cpu visible)");
	Cosmos::CapImpl::CallbackToken tCpuGen("CpuGenerated","True if message was generated by Cpu.");
	Cosmos::CapImpl::CallbackToken tHasOcd("HasOccurred","True if message has been detected.");
	Cosmos::CapImpl::CallbackToken tMRdClr("ReadClear","HasOoccuredHW latch clear control. Auto clears on each HasOccured[HW] query.");
	Cosmos::CapImpl::CallbackToken tHasOcH("HasOccurredHw","Check HW eventLatch if message has been detected. Clears latch if ReadClear=true.");
	Cosmos::CapImpl::CallbackToken tQuiet ("MakeQuiet","Set to not record (CPU quiet/hidden).");
	Cosmos::CapImpl::CallbackToken tLstOcd("LastOccurance","Last occurance (int = index in folder, area= TimeMark of occurance)");
	Cosmos::CapImpl::CallbackToken tActInt("Action","Access action Intent, (setS=selectIntent, getSarray=availableIntents, setArea=addIntent to message, getArea=Intent to query)");
	Cosmos::CapImpl::CallbackToken tGenInt("Generation","Access generation Intent, (setS=selectIntent, getSarray=availableIntents, setArea=addIntent to message, getArea=Intent to query)");
	Cosmos::CapImpl::CallbackToken tMDepnd("DependOn","Set dependsOn to another message. setB to clear");
	Cosmos::CapImpl::CallbackToken tMDisp ("Display","Display message information");
	Cosmos::CapImpl::CallbackToken tMAInfo("ActionInfo","Return ActionInfo: Intent,RsrcId..");
	Cosmos::CapImpl::CallbackToken tMDoffs("DisplayOffs","Set display offset for remote display support");
	Cosmos::CapImpl::CallbackToken tMDActs("DisplayActs","Return displayActs for remote display");
	Cosmos::CapImpl::CallbackToken tMDGens("DisplayGens","Return displayGens for remote display");
	Cosmos::CapImpl::CallbackToken tClrInt("ClearIntent","Clear message intent.");

	Cosmos::CapImpl::CallbackToken tSyncStat("SyncState","issue EventHandler.syncronizeState");
	Cosmos::CapImpl::CallbackToken tSSysCfg ("DisplayConfig","EventHandler.displayConfig");
	Cosmos::CapImpl::CallbackToken tSSysEvt ("DisplayEvents","EventHandler.displayEvents");
	Cosmos::CapImpl::CallbackToken tSSysErr ("DisplayErrors","EventHandler.displayErrors");

	Cosmos::CapImpl::CallbackToken tAlloc ("Allocate","Allocate folder actions (verify valid)");
	Cosmos::CapImpl::CallbackToken tRegstr("Register","Register/Activate folder");
	Cosmos::CapImpl::CallbackToken tReleas("Release", "Release/Unregister folder");
	Cosmos::CapImpl::CallbackToken tIsAct ("IsActive","Folder is active (registered)");
	Cosmos::CapImpl::CallbackToken tTout  ("TimeOut","Wait timeout");

	Cosmos::CapImpl::CallbackToken tNumTM ("NumTimeMarks","Number of time marks in folder");
	Cosmos::CapImpl::CallbackToken tGetTM ("TimeMark","Get indexed timeMark");

	Cosmos::CapImpl::CallbackToken tNewMsg("AddMessage","Add/get message");
	Cosmos::CapImpl::CallbackToken tGetMsg("Message","Get Message by index/name");

	Cosmos::CapImpl::CallbackToken tClrTM ("ClearHistory","Clear timeMarks for re-execution");
	Cosmos::CapImpl::CallbackToken tGenMsg("Generate","Generate message (start test-execution)");
	Cosmos::CapImpl::CallbackToken tWaitFor("WaitFor","Wait for (with timeout) (bool=any/area=specific message/int=currTimeMark)");

	Cosmos::CapImpl::CallbackToken tETime ("Time",   "Event occurance time, relative to Process start");

    //--------------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------------		
    // Event.Debug specific tokens:
	Cosmos::TokenCodeSet dMrkCodes;	// CodeSet for Detect enum 
	const Cosmos::TokenCode _dMrkNop("Noop",          Core::TesterBus::EventDebugClient::NoopMark,    dMrkCodes);
	const Cosmos::TokenCode _dMrkReg("RegisterFolder",Core::TesterBus::EventDebugClient::RegisterMark, dMrkCodes);    
	const Cosmos::TokenCode _dMrkRel("ReleaseFolder", Core::TesterBus::EventDebugClient::ReleaseMark,  dMrkCodes);
	const Cosmos::TokenCode _dMrkGen("GenerateEvent", Core::TesterBus::EventDebugClient::GenerateEvent,dMrkCodes);
	const Cosmos::TokenCode _dMrkCNm("CaptureName",  Core::TesterBus::EventDebugClient::CaptureName,  dMrkCodes);
	const Cosmos::TokenCode _dMrkCCg("CaptureConfig",Core::TesterBus::EventDebugClient::CaptureConfig,dMrkCodes);
	const Cosmos::TokenCode _dMrkCLg("CaptureLog",   Core::TesterBus::EventDebugClient::CaptureEvLog, dMrkCodes);
    const Cosmos::TokenCode _dMrkCSC("CapSysConfig", Core::TesterBus::EventDebugClient::CapSysConfig, dMrkCodes);
    const Cosmos::TokenCode _dMrkCSE("CapSysEvDbg",  Core::TesterBus::EventDebugClient::CapSysEvDbg,  dMrkCodes);

	Cosmos::CapImpl::CallbackToken tFolder ("Folder", "Folder to enable debug on (one per area). getI(actionCount), setI(clrActionCount)");    
	Cosmos::CapImpl::CallbackToken tActive ("Active", "Activity info. getI(actionCount), setB(clrOnGet)");    
	Cosmos::CapImpl::CallbackToken tEnActCs("EnableActiveCounters", "Enables count of registerFolder calls - all ValidFolders");
	Cosmos::CapImpl::CallbackToken tDeleted("Deleted","Returns array of deleted folder names");    
	Cosmos::CapImpl::CallbackToken tDetect ("Detect", "setS(detectActions)", dMrkCodes);
	Cosmos::CapImpl::CallbackToken tDetWait("DetectWait", "Waits for detection, given time-out. Set timeout(sec) less than CapTimeout");
	Cosmos::CapImpl::CallbackToken tDetMsg ("DetectMsg", "Returns detected message. <ClearOnGet=(bool-true)>");    

    //--------------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------------		
    // Our factories.
    EventCblCap::Factory _evCblFactory; // Instanciate (register) the TesterBus::Event.Capability factory.
	EventDbgCap::Factory _evDbgFactory; // Instanciate (register) the TesterBus::EventDebug factory.
	EventFldCap::Factory _evFldFactory; // Instanciate (register) the TesterBus::Event.Folder factory.
	EventIntCap::Factory _evIntFactory; // Instanciate (register) the TesterBus::Event.Intent factory.
	EventMsgCap::Factory _evMsgFactory; // Instanciate (register) the TesterBus::Event.Message factory.
	EventSysCap::Factory _evSysFactory; // Instanciate (register) the TesterBus::Event factory.
	EventTmkCap::Factory _evTmkFactory; // Instanciate (register) the TesterBus::Event.TimeMark factory.
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
EventCblCap::Factory::Factory():
	CapFactory(_evCblCapPath.str())
{
	if (this != &_evCblFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(Event.Capability) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverSCallback<EventCblCap,EventCblCap::Factory>(tCName,this,&EventCblCap::setName,&EventCblCap::getName,0,&EventCblCap::getNames));
	add(new Cosmos::CapDriverSCallback<EventCblCap,EventCblCap::Factory>(tAName,this,&EventCblCap::setAttr,&EventCblCap::getAttr,0,&EventCblCap::getAttrs));
	add(new Cosmos::CapDriverSCallback<EventCblCap,EventCblCap::Factory>(tAVals,this,0,0,0,&EventCblCap::getVals));
	add(new Cosmos::CapDriverSCallback<EventCblCap,EventCblCap::Factory>(tCDisp,this,&EventCblCap::doDisplay,&EventCblCap::getDisplay));
}

EventCblCap::Factory::~Factory()
{
}

void EventCblCap::Factory::doInit(Cosmos::CapContext&)
{
}

void EventCblCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &EventCblCap::Factory::getDescription() const 
{
	return _evCblDescription;
}

EventCblCap *EventCblCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	EventCblCap *dvr(static_cast<EventCblCap*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new EventCblCap
							(cxt, BusManager::getInstance().getEventHandler().getSystemCapabilities()));
	return dvr;
}

//--------------------------------------------------------------------------------------------		
EventCblCap::EventCblCap(Cosmos::CapContext &cxt, const Core::TesterBus::EventHandler::SystemCapabilities &sys):
	CapDriver(_evCblFactory), _sysCaps(sys), _attrVals(0), _selectedCap(0)
{
}

EventCblCap::~EventCblCap()
{
}

//--------------------------------------------------------------------------------------------		
void EventCblCap::setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	const EventLink::Capability &ncap(EventLink::Capability::getNullCapability());
	const Cosmos::Token tok(val.c_str());
	const EventLink::Capability ftok(tok, ncap.getAttributes(), ncap.getActionCreator());

	_selectedCap = 0;
	const Resource &rsrcs(TesterBusCap::getHWC(cxt).getResource());
	for(EventHandler::SystemCapabilities::const_iterator itr(_sysCaps.begin()),
			eitr(_sysCaps.end()); itr != eitr; ++itr) 
		if (rsrcs.hasIntersect(itr->first->getRsrcId())) {
			EventLink::CapabilitySet::const_iterator citr(itr->second->find(ftok));
			if (citr != itr->second->end()) {
				_selectedCap = &(*citr);
				return;
			}
		}
}

void EventCblCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	if (!_selectedCap) val.clear();
	else val = _selectedCap->getKey().getName();
}

void EventCblCap::getNames(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	const Resource &rsrcs(TesterBusCap::getHWC(cxt).getResource());
	typedef std::set<std::string> NameSet;
	NameSet names;
	for(EventHandler::SystemCapabilities::const_iterator itr(_sysCaps.begin()), 
			eitr(_sysCaps.end()); itr != eitr; ++itr)
		if (rsrcs.hasIntersect(itr->first->getRsrcId()))
			for(EventLink::CapabilitySet::const_iterator citr(itr->second->begin()), 
					ecitr(itr->second->end()); citr != ecitr; ++citr)
				names.insert(citr->getKey().getName());
	int i(0);
	arr.resize(names.size());
	for(NameSet::const_iterator itr(names.begin()), eitr(names.end()); itr != eitr; ++itr, ++i)
		arr[i] = *itr;
}

void EventCblCap::setAttr(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	_attrVals = 0;
	_selectedAttr = "";
	if (!_selectedCap) return;

	const Cosmos::Token tok(val.c_str());
	const Cosmos::KeyToken::SearchIndex sidx(tok);
	/*XXXXX
	  EventLink::Capability::AttributeMap::const_iterator itr(_selectedCap->getAttributes().find(sidx));
	if (itr == _selectedCap->getAttributes().end()) 
		return;
	*/
	_selectedAttr = val;
	//_attrVals = &itr->second;
}

void EventCblCap::getAttr(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = _selectedAttr;
}

void EventCblCap::getAttrs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	if (!_selectedCap) { 
		arr.clear();
		return;
	}
	typedef std::set<std::string> NameSet;
	NameSet names;
	/* XXXXX
	for(EventLink::Capability::AttributeMap::const_iterator itr(_selectedCap->getAttributes().begin()), 
			eitr(_selectedCap->getAttributes().end()); itr != eitr; ++itr)
		names.insert(itr->first.get().str());
	*/
	int i(0);
	arr.resize(names.size());
	for(NameSet::const_iterator itr(names.begin()), eitr(names.end()); itr != eitr; ++itr, ++i)
		arr[i] = *itr;
}

void EventCblCap::getVals(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	if (!_attrVals || _attrVals->empty()) { 
		arr.clear();
		return;
	}
	typedef std::set<std::string> NameSet;
	NameSet names;
	for(EventLink::Capability::AttributeSet::const_iterator itr(_attrVals->begin()), 
			eitr(_attrVals->end()); itr != eitr; ++itr)
		names.insert(itr->get().str());

	int i(0);
	arr.resize(names.size());
	for(NameSet::const_iterator itr(names.begin()), eitr(names.end()); itr != eitr; ++itr, ++i)
		arr[i] = *itr;
}

//----------------------
namespace {
	typedef std::vector<const Core::EventLink::Capability::AttributeMap*> AccumulatedAtts;
	class EvCapAccumulator {
		AccumulatedAtts _atts;
		Core::Resource _rsrc;
	public:
		EvCapAccumulator() {}
		EvCapAccumulator(const EvCapAccumulator &rhs): _atts(rhs._atts), _rsrc(rhs._rsrc) {}
		~EvCapAccumulator() {}

		const AccumulatedAtts &getAtts() const { return _atts; }
		const Core::Resource  &getRsrc() const { return _rsrc; } 

		bool matchMaps(const Core::EventLink::Capability::AttributeMap &m1,
					   const Core::EventLink::Capability::AttributeMap &m2) {
			if (m1.size() != m2.size()) return false;
			const Core::EventLink::Capability::AttributeMap::const_iterator m1end(m1.end());
			const Core::EventLink::Capability::AttributeMap::const_iterator m2end(m2.end());
			for(Core::EventLink::Capability::AttributeMap::const_iterator m1itr(m1.begin()); m1itr != m1end; ++m1itr) {
				Core::EventLink::Capability::AttributeMap::const_iterator m2itr(m2.find(m1itr->first));
				if (m2itr == m2end) return false; // Non-matching attribute.
				if (m1itr->second.size() != m2itr->second.size()) return false; // Non-matching value size.
				const Core::EventLink::Capability::AttributeSet::const_iterator s1end(m1itr->second.end());
				const Core::EventLink::Capability::AttributeSet::const_iterator s2end(m2itr->second.end());
				for(Core::EventLink::Capability::AttributeSet::const_iterator 
						s1itr(m1itr->second.begin()); s1itr != s1end; ++s1itr) {
					Core::EventLink::Capability::AttributeSet::const_iterator s2itr(m2itr->second.find(*s1itr));
					if (s2itr == s2end) return false; // Non-matching value data.
				}
			}
			return true;		// Making it here means the maps match.
		}
		bool matchExisting(const Core::EventLink::Capability::AttributeMap &amap) {
			for(unsigned int i(0); i < _atts.size(); ++i) 
				if (matchMaps(amap, *_atts[i])) return true;
			return false;		// Making it here means the map does not match.
		}

		void accum(Core::Resource rsrc, const Core::InstrumentInfo &iInfo, 
				   const Core::EventLink::Capability &ecap) {
			ecap.getActionCreator().applicableResources(rsrc, iInfo, ecap);
			_rsrc |= rsrc;
			for(unsigned int i(0); i < ecap.getAttributes().size(); ++i)
				if (!matchExisting(ecap.getAttributes()[i]))
					_atts.push_back(&ecap.getAttributes()[i]);
		}
		void setRsrc(const Core::Resource &rsrc) {
			_rsrc = rsrc;
		}
	private: // Disallow assignment operations.
		EvCapAccumulator &operator=(const EvCapAccumulator&);
	};
}

void EventCblCap::_display(const Core::Resource &inRsrc, std::ostream &ostr)
{
	const Resource &arsrcs(ResourceManager::Reference().getAllSystemResource());
	Resource rsrcs(inRsrc);
	if (rsrcs.empty()) rsrcs = arsrcs;

	typedef std::map<Cosmos::KeyToken::Index, EvCapAccumulator> DisplayMap;
	DisplayMap dispMap;

	for(EventHandler::SystemCapabilities::const_iterator 
			sitr(_sysCaps.begin()), esitr(_sysCaps.end()); sitr != esitr; ++sitr) {
		Resource addRsrcs(sitr->first->getRsrcId());
		addRsrcs &= rsrcs;
		if (addRsrcs.any()) 
			for(EventLink::CapabilitySet::const_iterator citr(sitr->second->begin()), 
					ecitr(sitr->second->end()); citr != ecitr; ++citr)
				dispMap[citr->getKey()].accum(addRsrcs, *sitr->first, *citr);
	}
	// Do resource name compression to AllRsrcs/InstrType for display purposes.
	const InstrumentTable::InstrBaseList &itypes = InstrumentTable::getInstrumentTable().getInstrTypes();
	for(DisplayMap::iterator ditr(dispMap.begin()),
			editr(dispMap.end()); ditr != editr; ++ditr)
		if (arsrcs == ditr->second.getRsrc()) 
			ditr->second.setRsrc(arsrcs);
		else 
			for(InstrumentTable::InstrBaseList::const_iterator titr(itypes.begin()),
					etitr(itypes.end()); titr != etitr; ++titr)
				if (ditr->second.getRsrc() == (*titr)->getInstrTypeInfo().getInstrRsrcId())
					ditr->second.setRsrc((*titr)->getInstrTypeInfo().getInstrRsrcId());

	for(DisplayMap::const_iterator ditr(dispMap.begin()),
			editr(dispMap.end()); ditr != editr; ++ditr) {
		ostr<<"Event["<<ditr->first.get().str()
			<<"]:Resources("<<ditr->second.getRsrc()<<")"
			<<std::endl;
		const char *ldr=" Attr:";
		const AccumulatedAtts &acMaps(ditr->second.getAtts());
		for(unsigned int i(0); i < acMaps.size(); ++i, ldr="      ") {
			ostr<<ldr;
			for(EventLink::Capability::AttributeMap::const_iterator citr(acMaps[i]->begin()),
					cend(acMaps[i]->end()); citr != cend; ++citr) {
				ostr<<citr->first.get().str();
				if (!citr->second.empty()) {
					ostr<<"="; const char *sep="";
					for(EventLink::Capability::AttributeSet::const_iterator aitr(citr->second.begin()),
							aend(citr->second.end()); aitr != aend; ++aitr, sep=",")
						ostr<<sep<<aitr->get().str();
				}
				ostr<<";";
			}
			ostr<<std::endl;
		}
	}
}

void EventCblCap::doDisplay(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool)
{
	_display(TesterBusCap::getHWC(cxt).getResource(), std::cout);
}

void EventCblCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	std::stringstream sstr;
	_display(TesterBusCap::getHWC(cxt).getResource(), sstr);
	val = sstr.str();
}

//-------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
EventDbgCap::Factory::Factory():
	CapFactory(_evDbgCapPath.str())
{
	if (this != &_evDbgFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(Event.Debug) only supports singleton existence.",
					 "Multiple existence requested");


	Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory> *fldCb;
	add(fldCb = new Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory>(tFolder,this));
	fldCb->addS(&EventDbgCap::fldrName, &EventDbgCap::getFName, 0, &EventDbgCap::getValFolders);
    fldCb->addB(0, &EventDbgCap::isFldKwn);
    fldCb->addArea(0, &EventDbgCap::getFoldr);

	Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory> *actCb;
	add(actCb = new Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory>(tActive,this));
	actCb->addS(0,0, 0, &EventDbgCap::getActFolders);
    actCb->addB(&EventDbgCap::clrActCnt,0);
    actCb->addI(0,&EventDbgCap::getActCnt,0,&EventDbgCap::getActCnts);

	add(new Cosmos::CapDriverSCallback<EventDbgCap,EventDbgCap::Factory>(tDeleted, this,0,0,0,&EventDbgCap::getDelFolders));    
	add(new Cosmos::CapDriverBCallback<EventDbgCap,EventDbgCap::Factory>(tEnActCs,this,&EventDbgCap::enActCnts,0));

    Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory> *dctCb;
	add(dctCb = new Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory>(tDetect,this));
	dctCb->addS(&EventDbgCap::regMark,&EventDbgCap::getMark);
    dctCb->addI(&EventDbgCap::clrMkCnt,&EventDbgCap::getMkCnt);    

    Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory> *wtfCb;
	add(wtfCb = new Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory>(tDetWait,this));
	wtfCb->addB(&EventDbgCap::clrMkMsg,&EventDbgCap::waitFMrk);
	wtfCb->addD(&EventDbgCap::waitTout,&EventDbgCap::getTout); 

    Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory> *msgCb;
	add(msgCb = new Cosmos::CapDriverAnyCallback<EventDbgCap,EventDbgCap::Factory>(tDetMsg,this));
	msgCb->addS(0, &EventDbgCap::getMkMsg);
	msgCb->addB(&EventDbgCap::clrOnGet,0);
}

EventDbgCap::Factory::~Factory()
{
}

void EventDbgCap::Factory::doInit(Cosmos::CapContext&)
{
}

void EventDbgCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &EventDbgCap::Factory::getDescription() const 
{
	return _evDbgDescription;
}

EventDbgCap *EventDbgCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	EventDbgCap *dvr(static_cast<EventDbgCap*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new EventDbgCap(cxt));
	return dvr;
}

//--------------------------------------------------------------------------------------------		
EventDbgCap::EventDbgCap(Cosmos::CapContext&):
	CapDriver(_evDbgFactory), _waitTout(4), _clrOnChk(true), _clrOnGet(true)
{
}

EventDbgCap::~EventDbgCap()
{
}

//--------------------------------------------------------------------------------------------		
void EventDbgCap::getValFolders(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	TesterBus::EventDebugClient::StringList list;
    _dbgClient.validFolders(list);
	arr.resize(list.size());
	int num=0;
	for(auto const &name : list)
		arr[num++] = name;
}

void EventDbgCap::getActFolders(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	TesterBus::EventDebugClient::StringList list;
    _dbgClient.activeFolders(list);
	arr.resize(list.size());
	int num=0;
	for(auto const &name : list)
		arr[num++] = name;
}

void EventDbgCap::getDelFolders(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	TesterBus::EventDebugClient::StringList list;
    _dbgClient.deletedFolders(list);
	arr.resize(list.size());
	int num=0;
	for(auto const &name : list)
		arr[num++] = name;
}

void EventDbgCap::fldrName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    _fldName = val;
}

void EventDbgCap::getFName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    val = _fldName;
}

void EventDbgCap::isFldKwn(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = _dbgClient.isFolderKnown(_fldName);
}

const Cosmos::CapRoute::Node *EventDbgCap::getFoldr(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext&)
{
    Core::EventFolder *fldr = _dbgClient.getFolder(_fldName); 
    if (fldr) 
        return EventFldCap::Factory::stuff(rhs, *fldr);
    
    std::string tstr;
    static std::string nfld("<emptyName>");    
    COSMOS_USER_THROW(Cosmos::AssertionFailure,
                      (t.extractFull(tstr)+".setS: Non-valid folder"),
                      ("Requested folder="+(_fldName.empty()?nfld:_fldName)));
}

void EventDbgCap::enActCnts(const Cosmos::Token&, bool, Cosmos::CapContext&, bool)
{
    _dbgClient.enableAndClearActiveDetectList();    
}

void EventDbgCap::clrActCnt(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
    _clrOnChk = val;
}

void EventDbgCap::getActCnt(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _dbgClient.getFolderActiveCount(_fldName, _clrOnChk);
}

void EventDbgCap::getActCnts(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
	TesterBus::EventDebugClient::StringList list;
    _dbgClient.validFolders(list);
    arr.resize(list.size());
    int i(0);
    for(auto &fname : list)
        arr[i++] = _dbgClient.getFolderActiveCount(fname, _clrOnChk);
}

void EventDbgCap::regMark(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext&, bool)
{
	int eMsk = 0;
	std::string badToken;
	for(Cosmos::TokenParser tval(val.c_str(),","); !tval.atEnd(); tval.next()) {
		const Cosmos::TokenCode *code(dMrkCodes.find(tval));
		if (code) eMsk |= code->code();
		else if(badToken.empty()) tval.extractName(badToken);
		else badToken += (", " + tval.getPrintable(true));
	}
	if (!badToken.empty()) {
		std::string tstr;
        COSMOS_USER_THROW(Cosmos::AssertionFailure,
                          (t.extractFull(tstr)+".setS: Undefined detect marks"),
                          ("Unknown tokens: "+badToken+", Handled tokens: "+dMrkCodes.list()));
	}
    Core::TesterBus::EventDebugClient::RequestFlags rFlgs=(Core::TesterBus::EventDebugClient::RequestFlags)eMsk;
    if (!_fldName.empty()) 
        _dbgClient.registerMark(rFlgs, _fldName);        
    else {
        TesterBus::EventDebugClient::StringList list;
        _dbgClient.validFolders(list);
        for(auto &fname : list)
            _dbgClient.registerMark(rFlgs, fname);
    }
}

void EventDbgCap::getMark(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val.clear();
	int eMsk = _dbgClient.getMark(_fldName);
	const Cosmos::TokenCode *code(dMrkCodes.find(eMsk));
	if (code) val = code->name();
	else if (eMsk > 0)			// Create list of enabled flags.
		for(int bit(1); (eMsk != 0); bit*=2) 
			if (bit & eMsk) {
				code = dMrkCodes.find(bit);
				if (code) {
					if (!val.empty()) val += ',';
					val += code->name();
				}
				eMsk &= ~bit;		// Knock bit out of mask.
			}
}

void EventDbgCap::clrMkMsg(const Cosmos::Token&, bool, Cosmos::CapContext&, bool)
{
    _dbgClient.clearMarkMsg();
}

void EventDbgCap::clrMkCnt(const Cosmos::Token&, int, Cosmos::CapContext&, bool)
{
    _dbgClient.clearMarkMsg();
}

void EventDbgCap::getMkCnt(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _dbgClient.getMarkCount();
}

void EventDbgCap::waitTout(const Cosmos::Token&, double val, Cosmos::CapContext&, bool)
{
    _waitTout = val;
}

void EventDbgCap::getTout(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
    val = _waitTout;
}

void EventDbgCap::waitFMrk(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    Cosmos::MicroSecDelay tout((unsigned) (_waitTout*1e6)); // Convert to usDelay;
    while(!tout.isDone())
        if (_dbgClient.checkForMark(tout)) {
            val = true;
            return;
        }
    val = _dbgClient.checkForMark(tout); // Do one final check on fall thru
}

void EventDbgCap::clrOnGet(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
    _clrOnGet = val;
}

void EventDbgCap::getMkMsg(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    _dbgClient.getMarkMsg(val, _clrOnGet);
}
                
//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
EventFldCap::Factory::Factory():
	CapFactory(_evFldCapPath.str())
{
	if (this != &_evFldFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(Event.Folder) only supports singleton existence.",
					 "Multiple existence requested");

	Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory> *selCb;
	add(selCb = new Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory>(tSelect,this));
	selCb->addS(&EventFldCap::selectS, 0);
	selCb->addI(&EventFldCap::selectI, 0);

	add(new Cosmos::CapDriverBCallback<EventFldCap,EventFldCap::Factory>(tFFind, this,0,&EventFldCap::findFolder));
	add(new Cosmos::CapDriverSCallback<EventFldCap,EventFldCap::Factory>(tCreate,this,&EventFldCap::newFolder,0));

	add(new Cosmos::CapDriverSCallback<EventFldCap,EventFldCap::Factory>(tFName, this,0,&EventFldCap::getName,0,&EventFldCap::getNames));
	add(new Cosmos::CapDriverSCallback<EventFldCap,EventFldCap::Factory>(tRename,this,&EventFldCap::setName,0));
	add(new Cosmos::CapDriverICallback<EventFldCap,EventFldCap::Factory>(tFUid,this,0,&EventFldCap::getFId,0,&EventFldCap::getFIds));
	add(new Cosmos::CapDriverDCallback<EventFldCap,EventFldCap::Factory>(tTout,this,&EventFldCap::setTimeout,&EventFldCap::getTimeout));

	add(new Cosmos::CapDriverLLCallback<EventFldCap,EventFldCap::Factory>(tThdId,this,0,&EventFldCap::getTId));
	add(new Cosmos::CapDriverBCallback<EventFldCap,EventFldCap::Factory>(tIsAct,this,0,&EventFldCap::isActive));

	Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory> *msgCb;
	add(msgCb = new Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory>(tGetMsg,this));
	msgCb->addArea(0,&EventFldCap::getMsg);
	msgCb->addS(0,0,0,&EventFldCap::getMsgs);
	msgCb->addI(0,0,0,&EventFldCap::getMIds);

	Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory> *newCb;
	add(newCb = new Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory>(tNewMsg,this));
	newCb->addArea(0,&EventFldCap::newMsgA);
	newCb->addS(&EventFldCap::newMsgS,0);

	// Invoke methods.
	add(new Cosmos::CapDriverInvokeCallback<EventFldCap,EventFldCap::Factory>(tAlloc, this,&EventFldCap::doAllocate));
	add(new Cosmos::CapDriverInvokeCallback<EventFldCap,EventFldCap::Factory>(tRegstr,this,&EventFldCap::doRegister));
	add(new Cosmos::CapDriverInvokeCallback<EventFldCap,EventFldCap::Factory>(tReleas,this,&EventFldCap::doRelease));
	add(new Cosmos::CapDriverInvokeCallback<EventFldCap,EventFldCap::Factory>(tClrTM ,this,&EventFldCap::clrHistory));
				
	Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory> *genCb;
	add(genCb = new Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory>(tGenMsg,this));
	genCb->addArea(&EventFldCap::genMsgA,0);
	genCb->addS(&EventFldCap::genMsgS,0);

	Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory> *waitCb;
	add(waitCb = new Cosmos::CapDriverAnyCallback<EventFldCap,EventFldCap::Factory>(tWaitFor,this));
	waitCb->addArea(&EventFldCap::waitMsgA,0);
	waitCb->addS(&EventFldCap::waitMsgS,0);
	waitCb->addB(0,&EventFldCap::waitAny);

	add(new Cosmos::CapDriverICallback<EventFldCap,EventFldCap::Factory>(tGetMHId,this,0,&EventFldCap::getMsgHwId,
                                                                         0,&EventFldCap::getMsgAllIds));

	add(new Cosmos::CapDriverICallback<EventFldCap,EventFldCap::Factory>(tNumTM,this,0,&EventFldCap::getNumMarks));
	add(new Cosmos::CapDriverAreaCallback<EventFldCap,EventFldCap::Factory>(tGetTM,this,0,&EventFldCap::getTimeMark));

	add(new Cosmos::CapDriverSCallback<EventFldCap,EventFldCap::Factory>(tFDisp,this,&EventFldCap::doDisplay,&EventFldCap::getDisplay));
}

EventFldCap::Factory::~Factory()
{
}

void EventFldCap::Factory::doInit(Cosmos::CapContext&)
{
}

void EventFldCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &EventFldCap::Factory::getDescription() const 
{
	return _evFldDescription;
}

EventFldCap *EventFldCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	EventFldCap *dvr(static_cast<EventFldCap*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new EventFldCap(cxt));
	return dvr;
}

const Cosmos::CapRoute::Node *EventFldCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::EventFolder& viewFld)
{
	// Stuff new driver into the context, referencing the given viewFld
	cxt.setDriver(&_evFldFactory, new EventFldCap(cxt, &viewFld));
	return _evFldFactory.getRouteNode(_evFldCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
EventFldCap::EventFldCap(Cosmos::CapContext &cxt, const Core::EventFolder *viewFld):
	CapDriver(_evFldFactory), _cxt(cxt), _selectI(-1), _view(viewFld), _build(0), _waitIndex(0)
{
}

EventFldCap::~EventFldCap()
{
	_cleanout(_cxt);
}

void EventFldCap::_cleanout(Cosmos::CapContext &cxt)
{
	if (_build) {
		if (_build->isRegistered()) // This is an unexpected condition that should not happen if the user 
			_build->releaseFolder(TesterBusCap::getHWC(cxt)); // does things correctly, but silently handle it.

		delete _build;
	}
	_waiter= 0;
	_build = 0;
	_view  = 0;
}

void EventFldCap::_noObjErr(const Cosmos::Token &t, Cosmos::CapContext &cxt, bool isBuilt)
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 ("TesterBus:Event.Folder."+t.str()+" Folder access error"), 
				 (isBuilt?"Build folder not created":"View folder not selected"));
}

//--------------------------------------------------------------------------------------------		
void EventFldCap::getNames(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	// NOTE: It is not thread safe to access another threads list.
	//  UNLESS we are operating in a debug session and the user assures the thread
	//   being accessed is not running.  IE. paused in a debug break point.
	const TesterBus::ThreadInfo::ActiveEvents &actList(TesterBusIf().getThreadInfo().getActiveEvents());
	arr.resize(actList.size());
	int num=0;
	for(TesterBus::ThreadInfo::ActiveEvents::const_iterator itr(actList.begin()); 
		itr != actList.end(); ++itr, ++num)
		arr[num] = (*itr)->getName();
}

void EventFldCap::getFIds (const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
	// NOTE: It is not thread safe to access another threads list.
	//  UNLESS we are operating in a debug session and the user assures the thread
	//   being accessed is not running.  IE. paused in a debug break point.
	const TesterBus::ThreadInfo::ActiveEvents &actList(TesterBusIf().getThreadInfo().getActiveEvents());
	arr.resize(actList.size());
	int num=0;
	for(TesterBus::ThreadInfo::ActiveEvents::const_iterator itr(actList.begin()); 
		itr != actList.end(); ++itr, ++num)
		arr[num] = (*itr)->getUid();
}

void EventFldCap::selectI(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_selectI = val;
	_selectS = "";				// Clear Str selection.
}

void EventFldCap::selectS(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_selectS = val;
	_selectI = -1;
}

void EventFldCap::findFolder(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{

	_cleanout(cxt);				// Clear for switchover.
	val = false;				// Default to not found.
	const TesterBus::ThreadInfo::ActiveEvents &actList(TesterBusIf().getThreadInfo().getActiveEvents());
	for(TesterBus::ThreadInfo::ActiveEvents::const_iterator itr(actList.begin()); itr != actList.end(); ++itr)
		if ((_selectI < 0) ? ((*itr)->getName() == _selectS) : ((*itr)->getUid() == _selectI)) {
			_view = *itr;		// Found folder;
			break;
		}
}

void EventFldCap::newFolder(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool)
{
	_cleanout(cxt);				// Clear for switchover.
	_view = _build = new EventFolder(name);
}
				
void EventFldCap::setName(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	if (!_build)
		_noObjErr(t, cxt, true);

	_build->setName(val);
}

void EventFldCap::getName(const Cosmos::Token &t, std::string &val, Cosmos::CapContext &cxt)
{
	if (_view) val = _view->getName();
	else       val.clear();
}

void EventFldCap::getTId(const Cosmos::Token &t, Cosmos::long64 &val, Cosmos::CapContext &cxt)
{
	if (_view) val = _view->getThreadId();
	else       val = 0;
}

void EventFldCap::getFId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_view) val = _view->getUid();
	else       val = 0;
}

void EventFldCap::isActive(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	if (_view) val = _view->isRegistered();
	else       val = false;
}

void EventFldCap::setTimeout(const Cosmos::Token &t, double val, Cosmos::CapContext &cxt, bool)
{
	if (!_build) 
		_noObjErr(t, cxt, true);

	_build->setWaitForTimeout(val);
}

void EventFldCap::getTimeout(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	if (_view) val = _view->getWaitForTimeout();
	else       val = 0;
}

void EventFldCap::doAllocate(const Cosmos::Token &t, Cosmos::CapContext &cxt)
{
	if (!_build) 
		_noObjErr(t, cxt, true);		

	_build->allocateEvents();
}

void EventFldCap::doRegister(const Cosmos::Token &t, Cosmos::CapContext &cxt)
{
	if (!_build) 
		_noObjErr(t, cxt, true);		

	_build->registerFolder(TesterBusCap::getHWC(cxt));
}

void EventFldCap::clrHistory(const Cosmos::Token &t, Cosmos::CapContext &cxt)
{
	if (!_build) 
		_noObjErr(t, cxt, true);		

	_waitIndex = 0;
	_build->clearHistory(TesterBusCap::getHWC(cxt));
}
				
void EventFldCap::doRelease(const Cosmos::Token &t, Cosmos::CapContext &cxt)
{
	if (!_build) 
		_noObjErr(t, cxt, true);		

	_build->releaseFolder(TesterBusCap::getHWC(cxt));
}
				
void EventFldCap::getMsgs(const Cosmos::Token &t, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	if (!_view) 
		_noObjErr(t, cxt, false);		

	const EventFolder::MessageList &msgs(_view->getMessages());
	arr.resize(msgs.size());
	int n(0);
	for(EventFolder::MessageList::const_iterator itr(msgs.begin()); itr != msgs.end(); ++itr, ++n) 
		arr[n] = (*itr)->getName();
}

void EventFldCap::getMIds(const Cosmos::Token &t, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
	if (!_view) 
		_noObjErr(t, cxt, false);		

	const EventFolder::MessageList &msgs(_view->getMessages());
	arr.resize(msgs.size());
	int n(0);
	for(EventFolder::MessageList::const_iterator itr(msgs.begin()); itr != msgs.end(); ++itr, ++n) 
		arr[n] = (*itr)->getUid();
}

const Cosmos::CapRoute::Node *EventFldCap::getMsg(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
	if (!_view) 
		_noObjErr(t, cxt, false);		

	if (_selectS.empty()) 
		return EventMsgCap::Factory::stuff(rhs, _view->getMessage(_selectI));
	else
		return EventMsgCap::Factory::stuff(rhs, _view->getMessage(Cosmos::PooledString(_selectS.c_str())));
}

void EventFldCap::newMsgS(const Cosmos::Token &t, const std::string &name, Cosmos::CapContext &cxt, bool)
{
	if (!_build) 
		_noObjErr(t, cxt, true);

	_build->createMessage(Cosmos::PooledString(name.c_str()));
}

const Cosmos::CapRoute::Node *EventFldCap::newMsgA(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
	if (!_build) 
		_noObjErr(t, cxt, true);

	if (_selectS.empty())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("TesterBus:Event.Folder."+t.str()+" Creation error"), "Selection name not defined.");

	return EventMsgCap::Factory::stuff(rhs, _build->createMessage(Cosmos::PooledString(_selectS.c_str())));
}

void EventFldCap::genMsgS(const Cosmos::Token &t, const std::string &name, Cosmos::CapContext &cxt, bool vflg)
{
	if (!_view) 
		_noObjErr(t, cxt, false);

	if (!vflg) 
		_view->getMessage(Cosmos::PooledString(name.c_str())).generateEvent(TesterBusCap::getHWC(cxt));
}

void EventFldCap::genMsgA(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
	if (!_build) 
		_noObjErr(t, cxt, true);

	EventMsgCap::Factory::getMsg(rhs).generateEvent(TesterBusCap::getHWC(cxt));
}

void EventFldCap::doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	if (!_view) 
		std::cout<<"Event folder not selected ****"<<std::endl;
	else {
		_view->displayConfig(std::cout);
		_view->displayEvents(std::cout);
	}
}

void EventFldCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	if (!_view) 
		sstr<<"Event folder not selected ****"<<std::endl;
	else {
		_view->displayConfig(sstr);
		_view->displayEvents(sstr);
	}

	val = sstr.str();
}

void EventFldCap::getMsgHwId(const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt)
{
	if (!_view) 
		_noObjErr(t, cxt, false);		

    Core::EventMessage &msg(_selectS.empty() ? _view->getMessage(_selectI) 
                            : _view->getMessage(Cosmos::PooledString(_selectS.c_str())));
	val = msg.getHwId();
}

void EventFldCap::getMsgAllIds(const Cosmos::Token &t, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
	if (!_view) 
		_noObjErr(t, cxt, false);		

    Core::EventMessage &msg(_selectS.empty() ? _view->getMessage(_selectI) 
                            : _view->getMessage(Cosmos::PooledString(_selectS.c_str())));
    arr.resize(1+msg.getGeneratorActions().size()+msg.getActorActions().size());
    int i(0);
	arr[i++] = msg.getHwId();
    for(auto a : msg.getGeneratorActions()) arr[i++] = a->getHwId();
    for(auto a : msg.getActorActions())     arr[i++] = a->getHwId();
}

void EventFldCap::getNumMarks (const Cosmos::Token &t, int &val, Cosmos::CapContext &cxt)
{
	if (!_view) 
		_noObjErr(t, cxt, false);		

	val = _view->getNumMarks();
}

const Cosmos::CapRoute::Node *EventFldCap::getTimeMark(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
	if (!_view) 
		_noObjErr(t, cxt, false);		

	if ((_selectI < 0) || (_selectI >= (int)_view->getNumMarks())) {
		std::stringstream detail;
		if (_view->getNumMarks() > 0)
			detail<<"Selected="<<_selectI<<", legal range(0-"<<_view->getNumMarks()<<")";
		else detail<<"No timeMarks available";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("TesterBus:Event.Folder."+t.str()+" TimeMark access error"), detail.str());
	}
	return EventTmkCap::Factory::stuff(rhs, _view->getMark(_selectI));
}

void EventFldCap::waitMsgS(const Cosmos::Token &t, const std::string &name, Cosmos::CapContext &cxt, bool vflg)
{
	if (!_view) 
		_noObjErr(t, cxt, false);

	if (!_view->isRegistered())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("TesterBus:Event.Folder."+t.str()+" Active error"), 
					 ("Folder "+_view->getName()+" not active"));

	EventMessage &emsg(_view->getMessage(Cosmos::PooledString(name.c_str())));
	if (!_waiter.valid()) _waiter = new EventFolder::WaitForEvent(*_view);

	Cosmos::MicroSecDelay timeOutLimit((unsigned int)(_view->getWaitForTimeout()*1e-6));
	while(true) {
		_waiter->init();
		while (_waitIndex < _view->getNumMarks()) {
			EventTimeMark tMrk(_view->getMark(_waitIndex++));
			if (tMrk.getEventUid() == emsg.getUid())
				break;			// Event occured for our waitFor message.
		}
		if (!_waiter->waitForActivity(timeOutLimit))
			break;			// Event timed-out.
	}

	if (!_view->isRegistered())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("TesterBus:Event.Folder."+t.str()+" Active error"), 
					 ("Folder "+_view->getName()+" not active after wait processing"));
}

void EventFldCap::waitMsgA(const Cosmos::Token &t, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
	if (!_view) 
		_noObjErr(t, cxt, false);

	if (!_view->isRegistered())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("TesterBus:Event.Folder."+t.str()+" Active error"), 
					 ("Folder "+_view->getName()+" not active"));

	EventMessage &emsg(EventMsgCap::Factory::getMsg(rhs));
	if (!_waiter.valid()) _waiter = new EventFolder::WaitForEvent(*_view);

	Cosmos::MicroSecDelay timeOutLimit((unsigned int)(_view->getWaitForTimeout()*1e-6));
	while(true) {
		_waiter->init();
		while (_waitIndex < _view->getNumMarks()) {
			EventTimeMark tMrk(_view->getMark(_waitIndex++));
			if (tMrk.getEventUid() == emsg.getUid())
				break;			// Event occured for our waitFor message.
		}
		if (!_waiter->waitForActivity(timeOutLimit))
			break;			// Event timed-out.
	}

	if (!_view->isRegistered())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("TesterBus:Event.Folder."+t.str()+" Active error"), 
					 ("Folder "+_view->getName()+" not active after wait processing"));
}

void EventFldCap::waitAny(const Cosmos::Token &t, bool &val, Cosmos::CapContext &cxt)
{
	if (!_view) 
		_noObjErr(t, cxt, false);

	if (!_view->isRegistered())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("TesterBus:Event.Folder."+t.str()+" Active error"), 
					 ("Folder "+_view->getName()+" not active"));

	if (!_waiter.valid()) _waiter = new EventFolder::WaitForEvent(*_view);
	Cosmos::MicroSecDelay timeOutLimit((unsigned int)(_view->getWaitForTimeout()*1e-6));
	_waiter->init();
	val = _waiter->waitForActivity(timeOutLimit);

	if (!_view->isRegistered())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("TesterBus:Event.Folder."+t.str()+" Active error"), 
					 ("Folder "+_view->getName()+" not active after wait processing"));
}

//-------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
EventIntCap::Factory::Factory():
	CapFactory(_evIntCapPath.str())
{
	if (this != &_evIntFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(Event.Intent) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverSCallback<EventIntCap,EventIntCap::Factory>(tIName,this,&EventIntCap::bldName,&EventIntCap::getName));
	add(new Cosmos::CapDriverSCallback<EventIntCap,EventIntCap::Factory>(tAName,this,&EventIntCap::setAttr,&EventIntCap::getAttr,0,&EventIntCap::getAttrs));
	add(new Cosmos::CapDriverSCallback<EventIntCap,EventIntCap::Factory>(tAVals,this,&EventIntCap::addVal,0,&EventIntCap::addVals,&EventIntCap::getVals));
	add(new Cosmos::CapDriverSCallback<EventIntCap,EventIntCap::Factory>(tAPars,this,&EventIntCap::parseVal,0));
	add(new Cosmos::CapDriverSCallback<EventIntCap,EventIntCap::Factory>(tIDisp,this,&EventIntCap::doDisplay,&EventIntCap::getDisplay));
}

EventIntCap::Factory::~Factory()
{
}

void EventIntCap::Factory::doInit(Cosmos::CapContext&)
{
}

void EventIntCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &EventIntCap::Factory::getDescription() const 
{
	return _evIntDescription;
}

EventIntCap *EventIntCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	EventIntCap *dvr(static_cast<EventIntCap*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new EventIntCap(0));
	return dvr;
}

const Core::EventMessage::Intent *EventIntCap::Factory::makeIntent(Cosmos::CapContext &cxt)
{
	EventIntCap *dvr(static_cast<EventIntCap*>(cxt.getDriver(&_evIntFactory)));
	if (dvr) return dvr->_makeIntent(cxt);
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" Event.Intent not available"), "");
}

const Cosmos::CapRoute::Node *EventIntCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::EventMessage::Intent &it)
{	// Stuff new driver into the context, referencing the given evMsg
	cxt.setDriver(&_evIntFactory, new EventIntCap(&it));
	return _evIntFactory.getRouteNode(_evIntCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
EventIntCap::EventIntCap(const Core::EventMessage::Intent *it):
	CapDriver(_evCblFactory), _view(it)
{
}

EventIntCap::~EventIntCap()
{
}

//--------------------------------------------------------------------------------------------		
const Core::EventMessage::Intent *EventIntCap::_makeIntent(Cosmos::CapContext &cxt)
{
	if (_view) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent not modifiable."), 
						  "Can only modify attribute values while building new intent.");
	if (_buildName.empty()) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent build name not defined."), 
						  "Intent cannot be constructed without a name defined.");

	const Core::Resource &rsrc(TesterBusCap::getHWC(cxt).getResource());
	if (rsrc.empty()) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent resource not defined."), 
						  "Intent cannot be constructed without a valid resource defined.");

	// Requestor takes ownership.
	EventMessage::Intent *itt(new EventMessage::Intent(Cosmos::PooledString(_buildName.c_str()), rsrc, _buildMap));
	_buildName   = "";
	_selectedAtt = "";
	_buildMap.clear();
	return itt;
}

//--------------------------------------------------------------------------------------------		
void EventIntCap::bldName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_view = 0;					// Clear out current selection.
	_buildName = val;
	if (_selectedAtt.empty())
		_selectedAtt = val;
}

void EventIntCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (!_view) val = _buildName;
	else val = _view->getName();
}

void EventIntCap::setAttr(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_selectedAtt = val;
}

void EventIntCap::getAttr(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _selectedAtt;
}

void EventIntCap::getAttrs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	std::set<std::string> names;
	const EventMessage::Intent::AttributeMap &amap(_view?_view->getAttributes():_buildMap);
	for(EventMessage::Intent::AttributeMap::const_iterator itr(amap.begin()), eitr(amap.end()); itr != eitr; ++itr)
		names.insert(std::string(itr->first));

	int i(0);
	arr.resize(names.size());
	for(std::set<std::string>::const_iterator itr(names.begin()), eitr(names.end()); itr != eitr; ++itr, ++i)
		arr[i] = *itr;
}

void EventIntCap::addVal(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	if (_view) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent not modifiable."), 
						  "Can only modify attribute values while building new intent.");
	if (_selectedAtt.empty()) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent attribute name not defined."), 
						  "Attribute value cannot be set without attrubute name defined.");

	_buildMap[Cosmos::PooledString(_selectedAtt.c_str())].insert(Cosmos::PooledString(val.c_str()));
}

void EventIntCap::parseVal(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	if (_view) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent not modifiable."), 
						  "Can only modify attribute values while building new intent.");
	if (_selectedAtt.empty()) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent attribute name not defined."), 
						  "Attribute value cannot be set without attrubute name defined.");

    // parse attribute string.  Reverse of Core::EventMessage::Intent::printAttributes(std::ostream&);
    //  String structure ; separates attributes
    //                   = separates name=value(s)
    //                   , separates values
    int pos(0), len(val.length());
    while(pos < len) {
        int nxt(val.find_first_of(';', pos)); // Find current section; pos..nxt.
        if (nxt == std::string::npos) nxt = len;
        
        std::string tnam; 
        int vid(pos);
        int eqp(val.find_first_of('=', pos)); // Find = in current section.
        if ((eqp == std::string::npos) || (eqp > nxt)) eqp = nxt;
        else vid = eqp+1; // Location of first value character.

        if (eqp < nxt) tnam = val.substr(pos, eqp-pos);
        if (tnam.empty()) tnam = _buildName; // Take on name of Intent with no TokenName defined.

        Cosmos::PooledString psNam(tnam.c_str());
        while(vid < nxt) {
            int vnx = (val.find_first_of(',', vid)); // Find , for next value.
            if ((vnx == std::string::npos) || (vnx > nxt)) vnx = nxt;
            std::string vnam;
            if (vnx > vid) {
                std::string vnam(val.substr(vid, vnx-vid));
                _buildMap[psNam].insert(Cosmos::PooledString(vnam.c_str()));
            }
            vid = vnx+1;
        }
        pos = nxt+1; // move past ; separator.
    }
}

void EventIntCap::addVals(const Cosmos::Token&, const Cosmos::ConstArrayOfString &arr, int,int, Cosmos::CapContext &cxt, bool)
{
	if (_view) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent not modifiable."), 
						  "Can only modify attribute values while building new intent.");
	if (_selectedAtt.empty()) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent attribute name not defined."), 
						  "Attribute value cannot be set without attrubute name defined.");

	EventMessage::Intent::AttributeSet &vset(_buildMap[Cosmos::PooledString(_selectedAtt.c_str())]);
	for(int i(0); i<arr.size(); ++i)
		vset.insert(Cosmos::PooledString(arr[i].c_str()));
}

void EventIntCap::getVals(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	if (_selectedAtt.empty()) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Event.Intent attribute name not defined."), 
						  "Cannot set attribute values without attrubute name defined.");

	std::set<std::string> names;
	const EventMessage::Intent::AttributeMap &amap(_view?_view->getAttributes():_buildMap);
	EventMessage::Intent::AttributeMap::const_iterator atti(amap.find(Cosmos::PooledString(_selectedAtt.c_str())));
	if (atti == amap.end()) {
		arr.clear();
		return;
	}
	for(EventMessage::Intent::AttributeSet::const_iterator itr(atti->second.begin()),
			eitr(atti->second.end()); itr != eitr; ++itr)
		names.insert(std::string(*itr));

	int i(0);
	arr.resize(names.size());
	for(std::set<std::string>::const_iterator itr(names.begin()), eitr(names.end()); itr != eitr; ++itr, ++i)
		arr[i] = *itr;
}

void EventIntCap::_display(std::ostream &ostr, const Core::Resource &rsrc) 
{
	ostr<<"Build_Intent["<<_buildName<<"]:Resources("<<rsrc<<")==";
	for(EventMessage::Intent::AttributeMap::const_iterator aitr(_buildMap.begin()),
			aendi(_buildMap.end()); aitr != aendi; ++aitr) {
		ostr<<aitr->first;
		if (!aitr->second.empty()) {
			ostr<<"="; const char *sep="";
			for(EventMessage::Intent::AttributeSet::const_iterator vitr(aitr->second.begin()),
					vendi(aitr->second.end()); vitr != vendi; ++vitr, sep=",")
				ostr<<sep<<*vitr;
		}
		ostr<<";"<<std::endl;
	}
}

void EventIntCap::doDisplay(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool)
{
	if (_view) std::cout<<*_view<<std::endl;
	else _display(std::cout, TesterBusCap::getHWC(cxt).getResource());
}

void EventIntCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	std::stringstream sstr;
	if (_view) sstr<<*_view<<std::endl;
	else _display(sstr, TesterBusCap::getHWC(cxt).getResource());
	val = sstr.str();
}

//-------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
EventMsgCap::Factory::Factory():
	CapFactory(_evMsgCapPath.str())
{
	if (this != &_evMsgFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(Event.Message) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverSCallback<EventMsgCap,EventMsgCap::Factory>(tMName,this,0,&EventMsgCap::getName));
	add(new Cosmos::CapDriverSCallback<EventMsgCap,EventMsgCap::Factory>(tMTInfo,this,0,&EventMsgCap::getType));
	add(new Cosmos::CapDriverICallback<EventMsgCap,EventMsgCap::Factory>(tMUid,this,0,&EventMsgCap::getUId));
	add(new Cosmos::CapDriverLLCallback<EventMsgCap,EventMsgCap::Factory>(tThdId,this,0,&EventMsgCap::getTId));
	add(new Cosmos::CapDriverICallback<EventMsgCap,EventMsgCap::Factory>(tEvHwId,this,0,&EventMsgCap::getEHwId));
	add(new Cosmos::CapDriverBCallback<EventMsgCap,EventMsgCap::Factory>(tIsRec,this,0,&EventMsgCap::isRecded));
	add(new Cosmos::CapDriverBCallback<EventMsgCap,EventMsgCap::Factory>(tCpuGen,this,0,&EventMsgCap::isCpuGen));
	add(new Cosmos::CapDriverBCallback<EventMsgCap,EventMsgCap::Factory>(tHasOcd,this,0,&EventMsgCap::hasOcred));
	add(new Cosmos::CapDriverBCallback<EventMsgCap,EventMsgCap::Factory>(tMRdClr,this,&EventMsgCap::setRdClr,0));
	add(new Cosmos::CapDriverBCallback<EventMsgCap,EventMsgCap::Factory>(tHasOcH,this,0,&EventMsgCap::hasOcrHw));
	add(new Cosmos::CapDriverBCallback<EventMsgCap,EventMsgCap::Factory>(tQuiet, this,&EventMsgCap::mkQuiet,&EventMsgCap::isQuiet));

	add(new Cosmos::CapDriverSCallback<EventMsgCap,EventMsgCap::Factory>(tMDoffs,this,&EventMsgCap::setDispOffs,0));
	add(new Cosmos::CapDriverSCallback<EventMsgCap,EventMsgCap::Factory>(tMDActs,this,0,&EventMsgCap::getDispActs));
	add(new Cosmos::CapDriverSCallback<EventMsgCap,EventMsgCap::Factory>(tMDGens,this,0,&EventMsgCap::getDispGens));

	add(new Cosmos::CapDriverInvokeCallback<EventMsgCap,EventMsgCap::Factory>(tClrInt,this,&EventMsgCap::clrIntnt));
	add(new Cosmos::CapDriverInvokeCallback<EventMsgCap,EventMsgCap::Factory>(tGenMsg,this,&EventMsgCap::cpuGen));

	Cosmos::CapDriverAnyCallback<EventMsgCap,EventMsgCap::Factory> *lstCb;
	add(lstCb = new Cosmos::CapDriverAnyCallback<EventMsgCap,EventMsgCap::Factory>(tLstOcd,this));
	lstCb->addArea(0,&EventMsgCap::lastOcrd);
	lstCb->addI(0,&EventMsgCap::lastOcrd);

	Cosmos::CapDriverAnyCallback<EventMsgCap,EventMsgCap::Factory> *dpndCb;
	add(dpndCb = new Cosmos::CapDriverAnyCallback<EventMsgCap,EventMsgCap::Factory>(tMDepnd,this));
	dpndCb->addB(&EventMsgCap::clrDepend,&EventMsgCap::hasDepend);
	dpndCb->addArea(&EventMsgCap::setDepend,&EventMsgCap::getDepend);

	Cosmos::CapDriverAnyCallback<EventMsgCap,EventMsgCap::Factory> *actCb;
	add(actCb = new Cosmos::CapDriverAnyCallback<EventMsgCap,EventMsgCap::Factory>(tActInt,this));
	actCb->addS(&EventMsgCap::setIName,&EventMsgCap::getIName,0,&EventMsgCap::intentActs);
	actCb->addArea(&EventMsgCap::addActor,&EventMsgCap::getActor);

	Cosmos::CapDriverAnyCallback<EventMsgCap,EventMsgCap::Factory> *genCb;
	add(genCb = new Cosmos::CapDriverAnyCallback<EventMsgCap,EventMsgCap::Factory>(tGenInt,this));
	genCb->addS(&EventMsgCap::setIName,&EventMsgCap::getIName,0,&EventMsgCap::intentActs);
	genCb->addArea(&EventMsgCap::addGenerator,&EventMsgCap::getGenerator);

    // For remote (Unison instance) session to identify the EventMessage actions.
    // Return is an array of string: 2 vals per action, IntentName, Slotx[relId]
	add(new Cosmos::CapDriverSCallback<EventMsgCap,EventMsgCap::Factory>(tMAInfo,this,0,0,0,&EventMsgCap::getActions));

	add(new Cosmos::CapDriverSCallback<EventMsgCap,EventMsgCap::Factory>(tMDisp,this,&EventMsgCap::doDisplay,&EventMsgCap::getDisplay));
}


EventMsgCap::Factory::~Factory()
{
}

void EventMsgCap::Factory::doInit(Cosmos::CapContext&)
{
}

void EventMsgCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &EventMsgCap::Factory::getDescription() const 
{
	return _evMsgDescription;
}

EventMsgCap *EventMsgCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	EventMsgCap *dvr(static_cast<EventMsgCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" EventMessage not available"), 
					  "Area only available from a EventFolder");
}

Core::EventMessage &EventMsgCap::Factory::getMsg(Cosmos::CapContext &cxt)
{
	EventMsgCap *dvr(static_cast<EventMsgCap*>(cxt.getDriver(&_evMsgFactory)));
	if (dvr && dvr->_getWMsg()) return *dvr->_getWMsg();
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" writeable EventMessage not available"), "");
}

const Core::EventMessage &EventMsgCap::Factory::getConstMsg(Cosmos::CapContext &cxt)
{
	EventMsgCap *dvr(static_cast<EventMsgCap*>(cxt.getDriver(&_evMsgFactory)));
	if (dvr) return dvr->_getMsg();
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" EventMessage not available"), "");
}

const Cosmos::CapRoute::Node *EventMsgCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::EventMessage &msg)
{	// Stuff new driver into the context, referencing the given evMsg
	cxt.setDriver(&_evMsgFactory, new EventMsgCap(msg));
	return _evMsgFactory.getRouteNode(_evMsgCapPath, cxt);
}

const Cosmos::CapRoute::Node *EventMsgCap::Factory::stuff(Cosmos::CapContext &cxt, Core::EventMessage &msg)
{	// Stuff new driver into the context, referencing the given evMsg
	cxt.setDriver(&_evMsgFactory, new EventMsgCap(msg));
	return _evMsgFactory.getRouteNode(_evMsgCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
EventMsgCap::EventMsgCap(const Core::EventMessage &m):
	CapDriver(_evMsgFactory), _msg(m), _wmsg(0), _rdClr(false)
{
}

EventMsgCap::EventMsgCap(Core::EventMessage &m):
	CapDriver(_evMsgFactory), _msg(m), _wmsg(&m), _rdClr(false)
{
}

EventMsgCap::~EventMsgCap()
{
}

void EventMsgCap::getTId(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext &cxt)
{
	val = _msg.getThreadId();
}

void EventMsgCap::getUId(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = _msg.getUid();
}

void EventMsgCap::getEHwId(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = _msg.getHwId();
}

void EventMsgCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = _msg.getName();
}

void EventMsgCap::getType(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = _msg.typeInfo();
}

void EventMsgCap::isRecded(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = _msg.isRecorded();
}

void EventMsgCap::isCpuGen(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = _msg.isCpuGenerated();
}

void EventMsgCap::hasOcred(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = _msg.hasOccured();
	_rdClr = false;
}

void EventMsgCap::setRdClr(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	_rdClr = val;
}

void EventMsgCap::hasOcrHw(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
    if (!_rdClr) val = _msg.hasOccured(TesterBusCap::getHWC(cxt));
    else {
        val = _msg.hasOccured();
        val |= BusManager::getInstance().getEventHandler().hasEventOccured(TesterBusCap::getHWC(cxt), _msg, true);
        _rdClr = false; // Clear for next usage.
    }
}

void EventMsgCap::mkQuiet(const Cosmos::Token&, bool val, Cosmos::CapContext &cxt, bool)
{
    if (_wmsg != 0) 
        _wmsg->setRecordMode(!val);
    else
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          (cxt.getAreaName()+" EventMessage is const, cannot makeQuiet"), 
                          ("Message:"+std::string(_msg.getName())));
}

void EventMsgCap::isQuiet(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = !_msg.isRecorded();
}

void EventMsgCap::lastOcrd(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = _msg.lastOccuranceIndex();
}

const Cosmos::CapRoute::Node *EventMsgCap::lastOcrd(const Cosmos::Token&, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
	return EventTmkCap::Factory::stuff(rhs, _msg.lastOccurance());
}

void EventMsgCap::clrDepend(const Cosmos::Token&, bool, Cosmos::CapContext &cxt, bool)
{
    if (_wmsg != 0) 
        _wmsg->clearDependOn();
    else
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          (cxt.getAreaName()+" EventMessage is const, cannot clearDependOn"), 
                          ("Message:"+std::string(_msg.getName())));
}

void EventMsgCap::hasDepend(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = _msg.isDependent();
}

void EventMsgCap::setDepend(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    if (_wmsg != 0) 
        _wmsg->dependOn(EventMsgCap::Factory::getConstMsg(val));
    else
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          (cxt.getAreaName()+" EventMessage is const, cannot set DependOn"), 
                          ("Message:"+std::string(_msg.getName())+" dependOn Message:"
                           +std::string(EventMsgCap::Factory::getConstMsg(val).getName())));
}

const Cosmos::CapRoute::Node *EventMsgCap::getDepend(const Cosmos::Token&, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
	return EventMsgCap::Factory::stuff(rhs, _msg.getDependsOn());
}

void EventMsgCap::clrIntnt(const Cosmos::Token&, Cosmos::CapContext &cxt)
{
    _intentName = Cosmos::PooledString();
    if (_wmsg != 0) 
        _wmsg->clearIntent();
    else
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          (cxt.getAreaName()+" EventMessage is const, cannot clearIntent"), 
                          ("Message:"+std::string(_msg.getName())));
}

void EventMsgCap::setIName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_intentName = Cosmos::PooledString(val.c_str());
}

void EventMsgCap::getIName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _intentName;
}

namespace {
    void buildIntentNames(Cosmos::ArrayOfString &arr, const Core::EventMessage::IntentList &ilist) {
        std::set<std::string> names;
        for(auto const utt : ilist) 
            names.insert(std::string(utt->getName()));

        int i(0);
        arr.resize(names.size());
        for(auto const &name : names)
            arr[i] = name;
    }

    //void buildActionInfo(Cosmos::ArrayOfString &arr, const Core::EventMessage::ActionList &alist) {
    //}
}

void EventMsgCap::intentGens(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    buildIntentNames(arr, _msg.getGenerationIntent());
}

void EventMsgCap::intentActs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    buildIntentNames(arr, _msg.getActionIntent());
}

namespace {
    void buildRsrcSegString(std::string &name, const Core::Resource &rsrc) {
        std::string rsrcName;
        const char *sep = "";
        for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr, sep="+") {
            const Core::ResourceItem &rItm(segItr.getFirstResourceItem());
            rsrcName = ("Slot"+std::to_string(rItm.getSlotId())
                        +"["+std::to_string(rItm.getInstrRelativeId())+"]");
            name += sep;
            name += rsrcName;
        }
    }
}

void EventMsgCap::getActions(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    const Core::EventMessage::Intent *last;
    std::map<const Core::EventMessage::Intent*, std::vector<std::string> > atbl, gtbl;
    for(auto const act : _msg.getGeneratorActions()) {
        auto &tbl(gtbl[&act->getIntent()]);
        tbl.push_back(std::string());
        buildRsrcSegString(tbl.back(), act->getResource());
    }
    for(auto const act : _msg.getActorActions()) {
        auto &tbl(atbl[&act->getIntent()]);
        tbl.push_back(std::string());
        buildRsrcSegString(tbl.back(), act->getResource());
    }
    int total(0); // Determine string array size.
    for(auto &info : gtbl) total += info.second.size() +1;
    for(auto &info : atbl) total += info.second.size() +1;

    int i(0); // Stuff the string table.
    arr.resize(total);
    for(auto &info : gtbl) {
        arr[i++] = "G:"+std::string(info.first->getName());
        for(auto &s : info.second) arr[i++] = s;
    }
    for(auto &info : atbl) {
        arr[i++] = "A:"+std::string(info.first->getName());
        for(auto &s : info.second) arr[i++] = s;
    }
}

const Cosmos::CapRoute::Node *EventMsgCap::getActor(const Cosmos::Token&, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
	const EventMessage::IntentList &ilist(_msg.getActionIntent());
	for(EventMessage::IntentList::const_iterator itr(ilist.begin()), eitr(ilist.end()); itr != eitr; ++itr)
		if (_intentName == (*itr)->getName()) 
			return EventIntCap::Factory::stuff(rhs, *(*itr));

	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" EventMessage Intent not available"), 
					  ("Message:"+std::string(_msg.getName())+" does not contain action Intent:"+std::string(_intentName)));
}

void EventMsgCap::addActor(const Cosmos::Token&, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
    if (_wmsg != 0) 
        _wmsg->addIntent(EventIntCap::Factory::makeIntent(rhs), true);
    else
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          (cxt.getAreaName()+" EventMessage is const, cannot add Actor Intent"), 
                          ("Message:"+std::string(_msg.getName())));
}

const Cosmos::CapRoute::Node *EventMsgCap::getGenerator(const Cosmos::Token&, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
	const EventMessage::IntentList &ilist(_msg.getGenerationIntent());
	for(EventMessage::IntentList::const_iterator itr(ilist.begin()), eitr(ilist.end()); itr != eitr; ++itr)
		if (_intentName == (*itr)->getName()) 
			return EventIntCap::Factory::stuff(rhs, *(*itr));

	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" EventMessage Intent not available"), 
					  ("Message:"+std::string(_msg.getName())+" does not contain generation Intent:"+std::string(_intentName)));
}

void EventMsgCap::addGenerator(const Cosmos::Token&, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt)
{
    if (_wmsg != 0) 
        _wmsg->addIntent(EventIntCap::Factory::makeIntent(rhs), false);
    else
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          (cxt.getAreaName()+" EventMessage is const, cannot add Generator Intent"), 
                          ("Message:"+std::string(_msg.getName())));
}

void EventMsgCap::cpuGen(const Cosmos::Token&, Cosmos::CapContext &cxt)
{
    if (_wmsg != 0) 
        _wmsg->generateEvent(TesterBusCap::getHWC(cxt));
    else
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          (cxt.getAreaName()+" EventMessage is const, cannot Generate"), 
                          ("Message:"+std::string(_msg.getName())));
}

void EventMsgCap::setDispOffs(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    _dispOffs = val;
}

void EventMsgCap::getDispActs(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	_msg.displayActs(sstr,_dispOffs);
	val = sstr.str();
}

void EventMsgCap::getDispGens(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	_msg.displayGens(sstr,_dispOffs);
	val = sstr.str();
}

void EventMsgCap::doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	_msg.displayConfig(std::cout);
}

void EventMsgCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	_msg.displayConfig(sstr);
	val = sstr.str();
}

//-------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
EventSysCap::Factory::Factory():
	CapFactory(_evSysCapPath.str())
{
	if (this != &_evSysFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(Event) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverInvokeCallback<EventSysCap,EventSysCap::Factory>(tSyncStat,this,&EventSysCap::syncStat));

	add(new Cosmos::CapDriverSCallback<EventSysCap,EventSysCap::Factory>(tSSysCfg,this,&EventSysCap::doDisplay,&EventSysCap::getDisplay));
	add(new Cosmos::CapDriverSCallback<EventSysCap,EventSysCap::Factory>(tSSysEvt,this,&EventSysCap::doDisplay,&EventSysCap::getDisplay));
	add(new Cosmos::CapDriverSCallback<EventSysCap,EventSysCap::Factory>(tSSysErr,this,&EventSysCap::doDisplay,&EventSysCap::getDisplay));
}

EventSysCap::Factory::~Factory()
{
}

void EventSysCap::Factory::doInit(Cosmos::CapContext&)
{
}

void EventSysCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &EventSysCap::Factory::getDescription() const 
{
	return _evSysDescription;
}

EventSysCap *EventSysCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	EventSysCap *dvr(static_cast<EventSysCap*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new EventSysCap(cxt, BusManager::getInstance().getEventHandler()));
	return dvr;
}

//--------------------------------------------------------------------------------------------		
EventSysCap::EventSysCap(Cosmos::CapContext &cxt, Core::TesterBus::EventHandler &par):
	CapDriver(_evSysFactory), _par(par), _selI(0)
{
}

EventSysCap::~EventSysCap()
{
}

//--------------------------------------------------------------------------------------------		
void getValidFolders(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&)
{
}

void getActivFolders(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&)
{
}

void getDeletFolders(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&)
{
}

//--------------------------------------------------------------------------------------------
void EventSysCap::syncStat(const Cosmos::Token&, Cosmos::CapContext &cxt)
{
    _par.syncronizeState(TesterBusCap::getHWC(cxt));
}

void EventSysCap::_display(const Cosmos::Token &tok, std::ostream &ost)
{
    if (tok == tSSysCfg) _par.displayConfig(ost);
    if (tok == tSSysEvt) _par.displayEvents(ost);
    if (tok == tSSysErr) _par.displayErrors(ost);
}

void EventSysCap::doDisplay(const Cosmos::Token &tok, const std::string&, Cosmos::CapContext&, bool)
{
	_display(tok, std::cout);
}

void EventSysCap::getDisplay(const Cosmos::Token &tok, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	_display(tok, sstr);
	val = sstr.str();
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
EventTmkCap::Factory::Factory():
	CapFactory(_evTmkCapPath.str())
{
	if (this != &_evTmkFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(Event.TimeMark) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverLLCallback<EventTmkCap,EventTmkCap::Factory>(tThdId, this,0,&EventTmkCap::getTid));
	add(new Cosmos::CapDriverICallback<EventTmkCap,EventTmkCap::Factory>(tEvHwId,this,0,&EventTmkCap::getEid));
	add(new Cosmos::CapDriverBCallback<EventTmkCap,EventTmkCap::Factory>(tCpuGen,this,0,&EventTmkCap::isCpuGen));
	add(new Cosmos::CapDriverDCallback<EventTmkCap,EventTmkCap::Factory>(tETime, this,0,&EventTmkCap::getTime));
}

EventTmkCap::Factory::~Factory()
{
}

void EventTmkCap::Factory::doInit(Cosmos::CapContext&)
{
}

void EventTmkCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &EventTmkCap::Factory::getDescription() const 
{
	return _evTmkDescription;
}

EventTmkCap *EventTmkCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	EventTmkCap *dvr(static_cast<EventTmkCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" EventTimeMark not available"), 
					  "Area only available from a EventFolder / EventMessage");
}

const Cosmos::CapRoute::Node *EventTmkCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::EventTimeMark &tmk)
{	// Stuff new driver into the context, referencing the given evMsg
	cxt.setDriver(&_evTmkFactory, new EventTmkCap(tmk));
	return _evTmkFactory.getRouteNode(_evTmkCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
EventTmkCap::EventTmkCap(const Core::EventTimeMark &tm):
	CapDriver(_evTmkFactory), _tMark(tm)
{
}

EventTmkCap::~EventTmkCap()
{
}

void EventTmkCap::getTid(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext&)
{
	val = _tMark.getThreadId();
}

void EventTmkCap::getEid(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _tMark.getEventUid();
}

void EventTmkCap::isCpuGen(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = _tMark.isCpuGenerated();
}

void EventTmkCap::getTime(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _tMark.getTime();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
