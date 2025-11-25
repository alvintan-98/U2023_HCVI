/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DPinEvents.h" // Assure can compile standalone
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "cosmlib/numeric/EngValue.h"
#include "config/infrastructures/PhxAdaptDInfra/AdapterCPId.h"

#include "registers/DPIN96.h"

using namespace LTXC;
using Phoenix::DPinEvent;
using Phoenix::DPinPatCtl;
using Phoenix::DPinPatStart;
using Phoenix::DPinMoonSync;
using Phoenix::DPinPatBusy;
using Phoenix::DPinPatFail;
using Phoenix::DPinPatFrame;
using Phoenix::DPinUserEv;

//-----------------------------------------------------------------------------
namespace {
	enum { MaxTrigDly = (PHX_DPIN96::SEG1::CPID::DIATRGDLY_DLY >> PHX_DPIN96::SEG1::CPID::DIATRGDLY_DLY_OFFSET) };
	enum { DPinUserX = 8,
		   DPinEvOffs   = 32,
		   DPinUserIns  = 32, // This aligns user 0 action with UserTrig4, i.e. 32+4 = 36
		   DPinUserOuts = 40,
		   DPinFailOffs = 50
		   ,ecPatStart = 32	// In-  PatStart
                   ,ecMTDResum = 33 // In-  MTDResume
		   ,ecPatKill  = 34 // In-  PatKill
		   ,ecPatResum = 35 // In-  PatResume
		   ,ecUser4Act = 36 // In-  UserTrig4
		   ,ecUser5Act = 37 // In-  UserTrig5
		   ,ecUser6Act = 38 // In-  UserTrig6
		   ,ecUser7Act = 39 // In-  UserTrig7
		   ,ecUser0Gen = 40 // Out- UserTrig0
		   ,ecUser1Gen = 41 // Out- UserTrig1
		   ,ecUser2Gen = 42 // Out- UserTrig2
		   ,ecUser3Gen = 43 // Out- UserTrig3
		   ,ecUser4Gen = 44 // Out- UserTrig4
		   ,ecUser5Gen = 45 // Out- UserTrig5
		   ,ecUser6Gen = 46 // Out- UserTrig6
		   ,ecUser7Gen = 47 // Out- UserTrig7
		   ,ecOmniBsy0 = 48 // Flg- Omni0 Started
		   ,ecOmniBsy1 = 49 // Flg- Omni1 Started
		   ,ecSeqtFail = 50 // Out- SequentialFail
		   ,ecPresFail = 51 // Out- PresentFail
                   ,ecPatFrame = 52 // Out- Pat Frame
	};
	const Cosmos::BitMask _dpinAllIds("32-52");
	const Cosmos::BitMask _dpinActIds("36-39");
	const Cosmos::BitMask _dpinGenIds("40-46");	// removed UserTrig7 - reserved for Frame instruction

	const Cosmos::KeyToken &_kPatCtrl(Cosmos::KeyToken::get("Pattern", false));
	const Cosmos::KeyToken &_kUsrCtrl(Cosmos::KeyToken::get("User", false));
	const Cosmos::PooledString _pHwEvent("HwEvent");
	const Cosmos::PooledString _pFlGroup("FailGroup");
	const Cosmos::PooledString _pUserEv("User");
	const Cosmos::PooledString _pDly("Delay");
	Cosmos::TokenCodeSet patECmds(false);	// CodeSet for PatternControl Sync event.
	const Cosmos::TokenCode _ePStrA("PatStart",   ecPatStart&3, patECmds);
	const Cosmos::TokenCode _ePStpA("PatStop",    ecPatKill&3,  patECmds);
	const Cosmos::TokenCode _ePKilA("PatKill",    ecPatKill&3,  patECmds);
	const Cosmos::TokenCode _ePResA("PatResume",  ecPatResum&3, patECmds);
	const Cosmos::TokenCode _ePStrB("Start",      ecPatStart&3, patECmds);
	const Cosmos::TokenCode _ePStpB("Stop",       ecPatKill&3,  patECmds);
	const Cosmos::TokenCode _ePKilB("Kill",       ecPatKill&3,  patECmds);
	const Cosmos::TokenCode _ePResB("Resume",     ecPatResum&3, patECmds);
	const Cosmos::TokenCode _eMResA("MTDResume",  ecMTDResum&3, patECmds);
	Cosmos::TokenCodeSet msyncCmds(false);	// CodeSet for MoonSync Opcode event.
	const Cosmos::TokenCode _eMoonA("MoonAlign",      0x004, msyncCmds);
	const Cosmos::TokenCode _eMoonC("ClearMoonCount", 0x005, msyncCmds);

	Cosmos::TokenCodeSet patEGens(false);	// CodeSet for PatternControl Sync event.
	const Cosmos::TokenCode _ePBsyA("PatBusy",   0x010, patEGens);
	const Cosmos::TokenCode _ePDonA("PatDone",   0x010, patEGens);
	const Cosmos::TokenCode _ePBsyB("Busy",      0x010, patEGens);
	const Cosmos::TokenCode _ePDonB("Done",      0x010, patEGens);
	const Cosmos::TokenCode _ePFram("Frame",     0x011, patEGens);

	Cosmos::TokenCodeSet patFCodes(false);	// CodeSet for PatternControl Sync event.
	const Cosmos::TokenCode _ePFalS("SequentialFail", 0x020, patFCodes); // F0 line
	const Cosmos::TokenCode _ePFalP("PresentFail",    0x021, patFCodes); // F1 line

	Cosmos::TokenCodeSet ioUEvnts(false);	// CodeSet for io user events.
	const Cosmos::TokenCode _eUsrX("UserX",  0x048, ioUEvnts);
	const Cosmos::TokenCode _eUsrY("UserY",  0x049, ioUEvnts);
	const Cosmos::TokenCode _eUsr4("User4",  0x044, ioUEvnts);
	const Cosmos::TokenCode _eUsr5("User5",  0x045, ioUEvnts);
	const Cosmos::TokenCode _eUsr6("User6",  0x046, ioUEvnts);
	const Cosmos::TokenCode _eUsr7("User7",  0x047, ioUEvnts);

	Cosmos::TokenCodeSet ooUEvnts(false);	// Additional out only User events.
	const Cosmos::TokenCode _eUsr0("User0",  0x040, ooUEvnts);
	const Cosmos::TokenCode _eUsr1("User1",  0x041, ooUEvnts);
	const Cosmos::TokenCode _eUsr2("User2",  0x042, ooUEvnts);
	const Cosmos::TokenCode _eUsr3("User3",  0x043, ooUEvnts);

	Cosmos::TokenCodeSet inEvCodes(patECmds, ioUEvnts);	 // CodeSet for Input events.
	Cosmos::TokenCodeSet patOpCods(patECmds, msyncCmds); // CodeSet for Opcode events.
	Cosmos::TokenCodeSet usrEvCodes(ioUEvnts, ooUEvnts); // CodeSet for User type events.
	Cosmos::TokenCodeSet patFSet(patOpCods, patEGens, patFCodes, usrEvCodes); // CodeSet for Pattern control.

	// The ActionCreator for the DPin pattern control Events.
	class PatControlEvAcc : public Core::EventLink::ActionCreator {
	public: 
		PatControlEvAcc(): ActionCreator("DPin:PatControlEvAcc") {}
		~PatControlEvAcc() {}
		void createAction(Core::EventMessage&, Core::EventLink&, 
						  const Core::EventLink::Capability&, bool actNGen,
						  const Core::EventMessage::Intent&) const;
		void applicableResources(Core::Resource&, const Core::InstrumentInfo&,
								 const Core::EventLink::Capability&) const;
		const Cosmos::TokenCode *matchUserIntent(const Core::EventMessage::Intent&,
												 const Core::EventLink::Capability&) const;
	private: // Disallow copies of any kind.
		PatControlEvAcc(const PatControlEvAcc&);
		PatControlEvAcc &operator=(const PatControlEvAcc&);
	};
	//-----------------------------------------------------
	PatControlEvAcc _patCtlEvAcc; // A static <singleton> object.
}

//-----------------------------------------------------------------------
void PatControlEvAcc::createAction(Core::EventMessage &msg, Core::EventLink &lnk, 
								   const Core::EventLink::Capability &evCap, bool actNGen,
								   const Core::EventMessage::Intent &utt) const
{
	if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
	const Cosmos::TokenCode *tCode(matchUserIntent(utt, evCap));
	if (!tCode) return;			// No match, nothing to do.

	// PatternControl control is from the dmdBus.
	Phoenix::ImaEvent     &iMsg(static_cast<Phoenix::ImaEvent&>(msg));
	Phoenix::CpiEventLink &iLnk(static_cast<Phoenix::CpiEventLink&>(lnk));
	Core::Resource dBus(iLnk.getInstrInfo().getRsrcId());
	dBus &= utt.getResource();	// Resource represents user related Dut pins.
	if (tCode->code() & 0x40)
		msg.addAction(new Phoenix::DPinUserEv  (*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if (tCode->code() & 0x20) 
		msg.addAction(new Phoenix::DPinPatFail (*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if (tCode->code() == _ePStrA.code())
		msg.addAction(new Phoenix::DPinPatStart(*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if ((tCode->code() == _eMoonA.code()) ||
			 (tCode->code() == _eMoonC.code()))
		msg.addAction(new Phoenix::DPinMoonSync(*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if (tCode->code() == 0x11) 
		msg.addAction(new Phoenix::DPinPatFrame(actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if (tCode->code() < 0x10) 
		msg.addAction(new Phoenix::DPinPatCtl  (*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else 
		msg.addAction(new Phoenix::DPinPatBusy (        actNGen, dBus, utt, iMsg, iLnk), actNGen);
}

void PatControlEvAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo,
										  const Core::EventLink::Capability &evCap) const
{
	if (&evCap.getActionCreator() != this) 
		rsrc -= rsrc;			// Set to null resource group.
	else {
		rsrc &= iInfo.getRsrcId();
		if (rsrc.any())			// Truncate to single resource (first on slot).
			rsrc = rsrc.getFirstResourceItem();
	}
}

const Cosmos::TokenCode *PatControlEvAcc::matchUserIntent(const Core::EventMessage::Intent &utt,
														  const Core::EventLink::Capability &evCap) const
{
	if (evCap.getKey() != _kPatCtrl) return 0; // Only match with our registered capability set.

	Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
	aItr = utt.getAttributes().find(Cosmos::PooledString(_kPatCtrl.getName().c_str()));
	if (aItr != utt.getAttributes().end()) { // Allow definition as: Pattern=<Code>.
		if (aItr->second.empty()) return 0; // No value name.
		return patFSet.find(aItr->second.begin()->cString());
	}
	aItr = utt.getAttributes().find(_pFlGroup);
	if (aItr != utt.getAttributes().end()) { // Allow definition as: FailGroup=<FCode>.
		if (aItr->second.empty()) return 0; // No value name.
		return patFCodes.find(aItr->second.begin()->cString());
	}
	aItr = utt.getAttributes().find(_pUserEv);
	if (aItr != utt.getAttributes().end()) { // Allow definition as: User=<UserEv>.
		if (aItr->second.empty()) return 0; // No value name.
		return usrEvCodes.find(aItr->second.begin()->cString());
	}
	// Check for attribute: HwEvent=<Code>.
	aItr = utt.getAttributes().find(_pHwEvent);
	if (aItr == utt.getAttributes().end()) return 0;	// Not defined.
	if (aItr->second.empty()) return 0; // No value name.
	// Allow intentName to be Pattern; with attribute: HwEvent=<Code>.
	if (_kPatCtrl == utt.getName().cString())
		return patFSet.find(aItr->second.begin()->cString());
	// Allow intentName to be User; with attribute: HwEvent=<User#>.
	if (_kUsrCtrl == utt.getName().cString())
		return usrEvCodes.find(aItr->second.begin()->cString());
	return 0;
}


//-----------------------------------------------------------------------
void DPinEvent::registerToLink(Phoenix::CpiEventLink& link)
{
	Core::EventLink::CapabilitySet caps;
	Core::EventLink::Capability::AttributeTable atTbl;
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=Event;")
                                                            + _pHwEvent.cString() + "=" + inEvCodes.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=OpCode;Delay=655us;")
                                                            + _pHwEvent.cString() + "=" + patOpCods.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Busy;")
                                                            + _pHwEvent.cString() + "=" + patEGens.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor,Generator;Type=Fail;")
                                                            + _pFlGroup.cString() + "=" + patFCodes.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;")
                                                            + _pUserEv.cString() + "=" + usrEvCodes.list()));
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;PatternTriggersPerSegment=Trig1;")));       
	caps.insert(Core::EventLink::Capability(_kPatCtrl, atTbl, _patCtlEvAcc));
	link.addCapabilities(caps);
	link.addManagedEventIds(_dpinAllIds);
}

namespace {
	const Core::ResourceId *_omni0RId(0);
	const Core::ResourceId *_omni1RId(0);
}

//-----------------------------------------------------------------------
DPinEvent::DPinEvent(const Core::Resource &rsrc, bool ag, const Core::EventMessage::Intent &itt, 
					 Phoenix::ImaEvent &msg, CpiEventLink &lnk):
	Action(itt, rsrc), _instrLink(lnk), _parMsg(msg), _actNGen(ag)
{
	if (!_omni0RId) { 
		// Assure Omni resourceId's are available.  System assures they be valid by the time
		//  we are created.  Otherwise instrument we are attached too, would not exist.
		AdapterCPId &busSM(static_cast<AdapterCPId&>(lnk.getInstrInfo().getInstr().getBus()));
		if (busSM.getDmdBus().statusItemExists("OMNI0:PG_BUSY")) {
			_omni0RId = &Core::ResourceManager::Reference().getResourceId("DD1096_Omni0");
			_omni1RId = &Core::ResourceManager::Reference().getResourceId("DD1096_Omni1");
		}
		else
			_omni0RId = _omni1RId = &Core::ResourceManager::Reference().getNullResourceItem();
	}
}

DPinEvent::~DPinEvent()
{
}

void DPinEvent::configure()
{
	_parMsg.setType(neededType());
}

bool DPinEvent::validate(std::ostream &errDetail)
{
	if (validMode() && (_parMsg.getType() == neededType()))
		return false;

	errDetail<<"Conflicting type request."
			 <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			 <<" is "<<(_actNGen?"actor(":"generator(")<<_parMsg.typeName()
			 <<"), Intent["<<getIntent().getName()
			 <<"] requires "<<(validMode()?"(":(_actNGen?"generator(":"actor("))
			 <<_parMsg.typeName(neededType())<<") ";
	return true;
}

void DPinEvent::setup(Core::HWContext &hwc)
{
}

void DPinEvent::re_arm(Core::HWContext &hwc)
{
}

void DPinEvent::release(Core::HWContext&)
{
}

//-----------------------------------------------------------------------
DPinPatCtl::DPinPatCtl(const Cosmos::TokenCode &evId, bool ag, const Core::Resource &rsrc,
					   const Core::EventMessage::Intent &itt, 
					   Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
	DPinEvent(rsrc, ag, itt, msg, lnk), _evId(evId.code()&7), _trigDly(0), _allocId(-1), _lnkEv(-1)
{
}

DPinPatCtl::~DPinPatCtl()
{
}

int DPinPatCtl::getHwId() const
{
	if (_allocId < 0) return _allocId;
	return _allocId & 3;
}

double DPinPatCtl::getTrigDlyLsb() const // LSB = 10ns based on clockRef50.
{
	return 0.5/Core::TesterBusIf().getMasterClockFreq();
}

void DPinPatCtl::configure()
{
	Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
	aItr = getIntent().getAttributes().find(_pDly);
	if (aItr != getIntent().getAttributes().end()) {
		if (aItr->second.empty()) _trigDly = -1; // Force validate err if no value.
		else 
			_trigDly = (int) (Cosmos::SecondsValue(aItr->second.begin()->cString(), -1) / getTrigDlyLsb());
	}

	// Setting Msg type deferred to validation time. Allow others to code to opcode / event.
}

int DPinPatCtl::neededType() const
{
	if ((_trigDly > 0) || (_parMsg.getType() != ImaEvent::EOpEvent)) {
		if      ((_evId & 3) == (ecPatStart&3)) return ImaEvent::EOpStart;
		else if ((_evId & 3) == (ecMTDResum&3)) return ImaEvent::EOpResume;
		else if ((_evId & 3) == (ecPatResum&3)) return ImaEvent::EOpResume;
		else if ((_evId & 3) == (ecPatKill &3)) return ImaEvent::EOpStop;
	}
	return ImaEvent::EOpEvent;	// Direct event sticks once set.
}

bool DPinPatCtl::validate(std::ostream &errDetail)
{
	if (_parMsg.getType() == ImaEvent::EOpUnalloc) { // If unallocated, set to Opcode style event.
		if      ((_evId & 3) == (ecPatStart&3)) _parMsg.setType(ImaEvent::EOpStart);
		else if ((_evId & 3) == (ecMTDResum&3)) _parMsg.setType(ImaEvent::EOpResume);
		else if ((_evId & 3) == (ecPatResum&3)) _parMsg.setType(ImaEvent::EOpResume);
		else if ((_evId & 3) == (ecPatKill &3)) _parMsg.setType(ImaEvent::EOpStop);
	}
	bool err(DPinEvent::validate(errDetail));
	if ((_trigDly < 0) || (_trigDly > MaxTrigDly)) {
		_trigDly = 0;
		std::string dstr("<-->");
		Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
		aItr = getIntent().getAttributes().find(_pDly);
		if (aItr != getIntent().getAttributes().end() && !aItr->second.empty())
			dstr = aItr->second.begin()->cString();
		errDetail<<"Invalid delay value. Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
				 <<"', Intent["<<getIntent().getName()<<"] Delay='"<<dstr
				 <<"', Max="<<Cosmos::SecondsValue(+MaxTrigDly*getTrigDlyLsb())<<" ";
		err = true; 
	}
	return err;
}

void DPinPatCtl::setup(Core::HWContext &hwc)
{
	_lnkEv   = -1;
    bool isMTDResume = (_evId == (ecMTDResum & 3)) ? true : false;
    int realId = isMTDResume ? (ecPatResum & 3) : _evId;
    _allocId = realId + DPinEvOffs;
	if (!_instrLink.registerId(_allocId)) {
		std::stringstream detail;
        detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<" ("<<_allocId
               <<"), Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
		_allocId = -1;
        COSMOS_USER_THROW(Core::EventAllocationError, 
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".DPinPatCtl:EventSetup event already allocated."), detail.str());
	}

	Core::Register &reg(hwc.getRegister());
	using namespace PHX_DPIN96::SEG1::CPID;
	reg.setRegisterBus(_instrLink.getRegisterBus(1)); // adapter bus[1] == Seg1.
	int link(_instrLink.evLinkId());
	int eopc(_parMsg.getType());
	if (eopc != ImaEvent::EOpEvent) {
		reg.write(DIATRGDLY, (DIATRGDLY_PTR_WE | DIATRGDLY_DAT_WE | DIATRGDLY_EN
							  | ((realId   <<DIATRGDLY_PTR_OFFSET) & DIATRGDLY_PTR)
							  | ((eopc    <<DIATRGDLY_OPC_OFFSET) & DIATRGDLY_OPC)
							  | ((_trigDly<<DIATRGDLY_DLY_OFFSET) & DIATRGDLY_DLY)));
		// Write the associate OPID for the associated PTR.
		reg.write(EVMAP, (EVMAP_PTR_WE | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) |
		                  EVMAP_OPID_WE | ((_parMsg.getHwId() << EVMAP_OPID_OFFSET) & EVMAP_OPID)));
	}
	else { 						// Event type control, setup it up.
		_lnkEv = _parMsg.getLinkId(link);
		if (_lnkEv < 0) { // Allocate eventLink id, 0-7 from instrument.
			_lnkEv = _instrLink.allocateEv(true); // Pat control is always an action event.
			if (_lnkEv >= 0) // Inform parent of our linkEv mapping.
				_parMsg.setLinkId(link, (_lnkEv & 0x7));
			else {
                std::stringstream detail;
                detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
                       <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
                       <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
                COSMOS_USER_THROW(Core::EventAllocationError, 
                                  (_instrLink.getInstrInfo().getIndexName()+
                                   ".DPinPatCtl:EventSetup event already allocated."), detail.str());
			}
		}
		if (_lnkEv >= 0) // Map Link event0-7 to segment interface 0-3
			reg.write(EVMAP, (EVMAP_PTR_WE | EVMAP_EV_WE  
							  | ((realId <<EVMAP_PTR_OFFSET) & EVMAP_PTR)
							  | ((_lnkEv<<EVMAP_EV_OFFSET) & 7 & EVMAP_EV)));
	}
	if (isMTDResume)
		reg.write(RESUME_CSR, RESUME_CSR_MOON_WE);                          // disconnect moon counter from resume
	else if (_evId == (ecPatResum & 3))
		reg.write(RESUME_CSR, RESUME_CSR_MOON_WE | RESUME_CSR_MOON);        // connect moon counter to resume
	hwc.usDelay() |= reg.getTag(0).get();
}

void DPinPatCtl::release(Core::HWContext &hwc)
{
        if (_allocId == -1) return;  // not registered for this instance, return
	_instrLink.releaseId(_allocId);
	_instrLink.releaseEv(_lnkEv);
	_lnkEv = _allocId = -1;

	Core::Register &reg(hwc.getRegister());
	using namespace PHX_DPIN96::SEG1::CPID;	// Turn off enable, clear Opc&Dly
	reg.setRegisterBus(_instrLink.getRegisterBus(1)); // adapter bus[1] == Seg1.
	reg.write(DIATRGDLY, (DIATRGDLY_PTR_WE | DIATRGDLY_DAT_WE
						  | ((_evId<<DIATRGDLY_PTR_OFFSET) & DIATRGDLY_PTR)));
	int eopc(_parMsg.getType());
	if (eopc != ImaEvent::EOpEvent) // Clear OPID to 0
		reg.write(EVMAP, (EVMAP_PTR_WE | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) |
		                  EVMAP_OPID_WE));

	hwc.usDelay() |= reg.getTag(0).get();
}

void DPinPatCtl::describeMapping(std::ostream &ostr) const
{
	ostr<<"S"<<_instrLink.getInstrInfo().getSlotId();
	if (_parMsg.getType() == ImaEvent::EOpEvent)
		ostr<<"(E"<<(_lnkEv&7);
	else
		ostr<<"(opc"<<(int)(_parMsg.getType()&0xf);
	if      ((_allocId & 3) == (ecPatStart&3)) ostr<<"=pStr)";
	else if ((_allocId & 3) == (ecPatResum&3)) ostr<<"=pRes)";
	else if ((_allocId & 3) == (ecPatKill &3)) ostr<<"=Kill)";
	else ostr<<"=x)";
}

//-----------------------------------------------------------------------
DPinPatStart::DPinPatStart(const Cosmos::TokenCode &t, bool a, const Core::Resource &r, 
						   const Core::EventMessage::Intent &i, ImaEvent &e, CpiEventLink &lnk):
	DPinPatCtl(t,a,r,i,e,lnk)
{
	Core::RegisterBus &dmdBus(static_cast<AdapterCPId&>(lnk.getInstrInfo().getInstr().getBus()).getDmdBus());
	if (r.hasIntersect(*_omni0RId)) _omni0Busy = dmdBus.getStatusItem("OMNI0:PG_BUSY");
	if (r.hasIntersect(*_omni1RId)) _omni1Busy = dmdBus.getStatusItem("OMNI1:PG_BUSY");
}

DPinPatStart::~DPinPatStart()
{
}

void DPinPatStart::re_arm(Core::HWContext &hwc)
{
	if (_omni0Busy.valid() && hwc.getResource().hasIntersect(*_omni0RId)) {
		if (_omni0Busy->isSet()) _instrLink.registerId(ecOmniBsy0);
		else                     _instrLink.releaseId (ecOmniBsy0);
	}
	if (_omni1Busy.valid() && hwc.getResource().hasIntersect(*_omni1RId)) {
		if (_omni1Busy->isSet()) _instrLink.registerId(ecOmniBsy1);
		else                     _instrLink.releaseId (ecOmniBsy1);
	}
}

void DPinPatStart::doCpuPostAction(Core::HWContext &hwc)
{
	if (_omni0Busy.valid() && hwc.getResource().hasIntersect(*_omni0RId)) 
		_instrLink.registerId(ecOmniBsy0);
	if (_omni1Busy.valid() && hwc.getResource().hasIntersect(*_omni1RId))
		_instrLink.registerId(ecOmniBsy1);
}

//-----------------------------------------------------------------------
DPinMoonSync::DPinMoonSync(const Cosmos::TokenCode &t, bool a, const Core::Resource &r, 
						   const Core::EventMessage::Intent &i, ImaEvent &e, CpiEventLink &lnk):
	DPinEvent(r,a,i,e,lnk), _tcode(t.code())
{
}

DPinMoonSync::~DPinMoonSync()
{
}

void DPinMoonSync::configure()
{
	DPinEvent::configure();
	_parMsg.setLinkId(0, _tcode); // Set linkId[0] to our required MSync id type.
}

bool DPinMoonSync::validate(std::ostream &errDetail)
{
	if (DPinEvent::validate(errDetail)) 
		return true; // Log type issues first.

	if (_parMsg.getLinkId(0) == _tcode)
		return false;  // We are ok to go.

	errDetail<<"Conflicting MSync operand type request."
			 <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			 <<" needs typeCode "<<_tcode<<", actual="<<_parMsg.getLinkId(0)<<" ";
	return true;
}

void DPinMoonSync::setup(Core::HWContext &hwc)
{
	_parMsg.setLinkId(0, _tcode); // Set linkId[0] to our required MSync id type.
}

int DPinMoonSync::getHwId() const
{   // Non allocated event, no HW resources required.
	//  Our object exist only to perform the PreAction / PostAction 
	return 0;
}

void DPinMoonSync::describeMapping(std::ostream&) const 
{  // Nothing to describe.
}

void DPinMoonSync::doCpuPreAction(Core::HWContext &hwc)
{
	using namespace PHX_DPIN96::SEG1::CPID;
	Core::Register &reg(hwc.getRegister()); // Enable MoonAlign sync to this instrument.
	reg.setRegisterBus(_instrLink.getRegisterBus(1)); // Seg1 access.
	if (_tcode == _eMoonA.code()) 
		reg.write(MOON_CTL, 
				  (MOON_CTL_MSYNC_EN_WE | MOON_CTL_MSYNC_EN));
	else 
		reg.write(PAT_ST_MCNT, 
				  (PAT_ST_MCNT_MSYNC_EN_WE | PAT_ST_MCNT_MSYNC_EN));

	hwc.usDelay() |= reg.getTag(0).get();
}

void DPinMoonSync::doCpuPostAction(Core::HWContext &hwc)
{
	// CPId/DPIN MSync enables auto-clear, no need to write any HW.
}

//-----------------------------------------------------------------------
DPinPatBusy::PBusy::PBusy(const Core::Resource &r, Phoenix::CpiEventLink &lnk):
	Item("DD1096BusyWait"), _instrLink(lnk), _active(0)
{
	Core::RegisterBus &dmdBus(static_cast<AdapterCPId&>(lnk.getInstrInfo().getInstr().getBus()).getDmdBus());
	if (r.hasIntersect(*_omni0RId)) _omni0Busy = dmdBus.getStatusItem("OMNI0:PG_BUSY");
	if (r.hasIntersect(*_omni1RId)) _omni1Busy = dmdBus.getStatusItem("OMNI1:PG_BUSY");
}

DPinPatBusy::PBusy::~PBusy()
{
}

void DPinPatBusy::PBusy::arm(Core::HWContext &hwc) 
{
	_active = 0;
	if (_omni0Busy.valid() && hwc.getResource().hasIntersect(*_omni0RId)) _active |= 1;
	if (_omni1Busy.valid() && hwc.getResource().hasIntersect(*_omni1RId)) _active |= 2;
}

Core::HwStatus::Condition DPinPatBusy::PBusy::activeState() const
{ // Active is only initiated by idAllocation (activation from DPinPatStart action).
	if (!_active) return Core::HwStatus::IsClear;
	if ((_active & 1) && _instrLink.idAllocated(ecOmniBsy0)) return Core::HwStatus::IsSet;
	if ((_active & 2) && _instrLink.idAllocated(ecOmniBsy1)) return Core::HwStatus::IsSet;
	return Core::HwStatus::IsClear;
}

bool DPinPatBusy::PBusy::isSet() const
{ // Do not look at status unless Omni started.
	if (!_active) return false;
	if ((_active & 1) && _instrLink.idAllocated(ecOmniBsy0)) {
		if (_omni0Busy->isSet()) return true;
		_instrLink.releaseId(ecOmniBsy0); // Clear started & active flag.
		_active &= ~1;
	}
	if ((_active & 2) && _instrLink.idAllocated(ecOmniBsy1)) {
		if (_omni1Busy->isSet()) return true;
		_instrLink.releaseId(ecOmniBsy1); // Clear started & active flag.
		_active &= ~2;
	}
	return false;
}

bool DPinPatBusy::PBusy::operator==(const Item &itm) const
{
	const DPinPatBusy::PBusy *rhs(dynamic_cast<const DPinPatBusy::PBusy*>(&itm));
	if (!rhs) return false;
	return ((&rhs->_instrLink == &_instrLink) && 
			(rhs->_omni0Busy.get() == _omni0Busy.get()) &&
			(rhs->_omni1Busy.get() == _omni1Busy.get()));
}

DPinPatBusy::DPinPatBusy(bool a, const Core::Resource &r, const Core::EventMessage::Intent &i, 
						 Phoenix::ImaEvent &e, Phoenix::CpiEventLink &l):
	DPinEvent(r,a,i,e,l), _busy(new PBusy(r,l))
{
}

DPinPatBusy::~DPinPatBusy()
{
}

int DPinPatBusy::getHwId() const
{
	return 0;
}

void DPinPatBusy::re_arm(Core::HWContext &hwc)
{
	_busy->arm(hwc);
}

Core::HwStatus::Event DPinPatBusy::getCpuStatus()
{
	return Core::HwStatus::Event(_busy.get(), _busy->activeState());
}

void DPinPatBusy::describeMapping(std::ostream&) const
{
}

//-----------------------------------------------------------------------
DPinPatFail::DPinPatFail(const Cosmos::TokenCode &failId, bool ag, const Core::Resource &rsrc,
						 const Core::EventMessage::Intent &itt, 
						 Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
	DPinEvent(rsrc, ag, itt, msg, lnk), _fcode(failId.code() & 3), _allocId(-1)
{
}

DPinPatFail::~DPinPatFail()
{
}

int DPinPatFail::getHwId() const
{
	if (_allocId < 0) return _allocId;
	return _allocId & 1;
}

void DPinPatFail::setup(Core::HWContext &hwc)
{
	_allocId = _fcode+DPinFailOffs;
	if (!_instrLink.registerId(_allocId)) {
        std::stringstream detail;
        detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<" ("<<_allocId
               <<"), Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
		_allocId = -1;
        COSMOS_USER_THROW(Core::EventAllocationError, 
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".DPinPatCtl:EventSetup failbit already allocated."), detail.str());
	}
	_parMsg.setFailGroup(_instrLink, _fcode); // Group 0 or 1.
}

void DPinPatFail::release(Core::HWContext &hwc)
{
         if (_allocId == -1) return;  // not registered for this instance, return
	_instrLink.releaseId(_allocId);
}

void DPinPatFail::describeMapping(std::ostream&) const
{
}

//-----------------------------------------------------------------------
DPinUserEv::DPinUserEv(const Cosmos::TokenCode &evId, bool ag, const Core::Resource &rsrc,
					   const Core::EventMessage::Intent &itt, 
					   Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
	DPinEvent(rsrc, ag, itt, msg, lnk), _usrId(evId.code()&0xf), _allocId(-1), _lnkEv(-1)
{
}

DPinUserEv::~DPinUserEv()
{
}

bool DPinUserEv::validMode() const
{
    return !_actNGen || (_usrId > 3); // Codes 0-3 are only valid for generator.
}

int DPinUserEv::getHwId() const
{
	if (_allocId < 0) return _allocId;
	return _allocId & 7; // Return the assigned ID 0-7 for the slot interface.
}

void DPinUserEv::setup(Core::HWContext &hwc)
{
	_lnkEv   =  -1;
	_allocId = _usrId + (_actNGen ? DPinUserIns : DPinUserOuts);
	if (_usrId & DPinUserX) {
		bool topDown(_usrId & 1); // false(0) allocate lo->hi, true(1) allocate hi->lo
		_allocId = _actNGen ? _instrLink.allocateId(_dpinActIds, topDown) : _instrLink.allocateId(_dpinGenIds, topDown);
		if (_allocId < 0) {
            std::stringstream detail;
            detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
                   <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
                   <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
            COSMOS_USER_THROW(Core::NoAvailableEvents,
                              (_instrLink.getInstrInfo().getIndexName()+
                               ".DPinPatCtl:EventSetup no available events."), detail.str());
		}
	}
	else if (!_instrLink.registerId(_allocId)) {
        std::stringstream detail;
        detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<" ("<<_allocId
               <<"), Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
		_allocId = -1;
        COSMOS_USER_THROW(Core::EventAlreadyAllocated,
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".DPinUserEv:EventSetup event already allocated."), detail.str());
	}

	Core::Register &reg(hwc.getRegister());
	using namespace PHX_DPIN96::SEG1::CPID;
	reg.setRegisterBus(_instrLink.getRegisterBus(1)); // adapter bus[1] == Seg1.

	bool err(false);
	if (_actNGen) { // Setup action based on input event from EVS.
		int link(_instrLink.evLinkId());
		_lnkEv = _parMsg.getLinkId(link);
		if (_lnkEv < 0) { // Allocate eventLink id, 0-7 from instrument.
			_lnkEv = _instrLink.allocateEv(true);
			if (_lnkEv < 0) err = true;
			else 			// Inform parent of our linkEv mapping.
				_parMsg.setLinkId(link, (_lnkEv & 0x7));
		}
		if (_lnkEv >= 0) {
			reg.write(EVMAP, (EVMAP_PTR_WE | (_allocId&7)<<EVMAP_PTR_OFFSET |
							  EVMAP_EV_WE  | (_lnkEv&7)<<EVMAP_EV_OFFSET));
		}
	}
	else // Setup to generate an event to the EVS.
		if (_parMsg.getGenId() < 0) { // Not assigned yet, be first to take responsibility.
			_lnkEv = _instrLink.allocateEv(false); // Allocate a generation event.
			if (_lnkEv < 0) err = true; // Out of allocatable events.
			else {
				_parMsg.setGenId(_instrLink, (_lnkEv & 0x7));

				// Map Segment user event to Link event0-7.
				reg.write(EVMAP, (EVMAP_PTR_WE  | (_allocId&7)<<EVMAP_PTR_OFFSET |
								  EVMAP_OUT |
								  EVMAP_EV_WE   | (_lnkEv&7)<<EVMAP_EV_OFFSET));
			}
		}
	hwc.usDelay() |= reg.getTag(0).get();

	if (err) {
		std::stringstream detail;
        detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
               <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
		COSMOS_USER_THROW(Core::EventAllocationError, 
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".DPinUserEv:EventSetup event already allocated."), detail.str());
	}
}

void DPinUserEv::release(Core::HWContext &hwc)
{
        if (_allocId == -1) return;  // not registered for this instance, return
	_instrLink.releaseId(_allocId);
	_instrLink.releaseEv(_lnkEv);
	_lnkEv = _allocId = -1;
}

void DPinUserEv::describeMapping(std::ostream &ostr) const
{
	if (!_actNGen) { // generate event
		ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
			<<"(u"<<(int)(_allocId&7)<<"=";
		if (_lnkEv < 0) ostr<<"x)";
		else ostr <<"E"<<(_lnkEv&7)<<")";
	}
	else { // action event
		ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
			<<"(E"<<(_lnkEv&7)<<"=u"<<(int)(_allocId&7)<<")";
	}
}

//-----------------------------------------------------------------------

DPinPatFrame::DPinPatFrame(bool isActor, const Core::Resource &rsrc, const Core::EventMessage::Intent &utt, Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
        DPinEvent(rsrc, isActor, utt, msg, lnk)
{
}

DPinPatFrame::~DPinPatFrame()
{
}

void DPinPatFrame::setup(Core::HWContext& hwc)
{
    using namespace PHX_DPIN96::SEG1::CPID;
    int idNum = ecPatFrame;
    if (!_instrLink.registerId(idNum)) {
        std::stringstream detail;
        detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
               <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
		COSMOS_USER_THROW(Core::EventAllocationError, 
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".DPinPatFrame:EventSetup event already allocated."), detail.str());
    }
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_instrLink.getRegisterBus(1)); // adapter bus[1] == Seg1.
    int eopc(_parMsg.getType());
    reg.write(EVMAP, EVMAP_PTR_WE | EVMAP_OUT | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) |
                     EVMAP_OPID_WE | ((_parMsg.getHwId() << EVMAP_OPID_OFFSET) & EVMAP_OPID));
    _parMsg.markActive(_instrLink);
}

void DPinPatFrame::release(Core::HWContext& hwc)
{
    if (ecPatFrame == -1) return;  // not registered for this instance, return
    using namespace PHX_DPIN96::SEG1::CPID;
    _instrLink.releaseId(ecPatFrame);
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_instrLink.getRegisterBus(1)); // adapter bus[1] == Seg1.
    int eopc(_parMsg.getType());
    reg.write(EVMAP, EVMAP_PTR_WE | EVMAP_OUT | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) | EVMAP_OPID_WE);
}

void DPinPatFrame::describeMapping(std::ostream& ostr) const
{
    ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()<<"(F=0)";
}

int DPinPatFrame::getHwId() const
{
    return -1;
}

//-----------------------------------------------------------------------
