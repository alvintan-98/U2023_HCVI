/*************************************************************************\
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "MP1Events.h" // Assure can compile standalone
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "cosmlib/numeric/EngValue.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Phoenix::MP1Events;
using Phoenix::MP1Event;
using Phoenix::MP1PatCtl;
using Phoenix::MP1PatStart;
using Phoenix::MP1PatBusy;
using Phoenix::MP1PatFail;
using Phoenix::MP1UserEv;
using Phoenix::MP1PatFrame;
using Phoenix::MP1MoonSync;
using namespace PHX_MP1::SEG1;

//#define MP1_DEBUG 1

//-----------------------------------------------------------------------------
namespace {
	enum { MaxTrigDly = PAT::STARTUP_DLY_VAL >> PAT::STARTUP_DLY_VAL_OFFSET };
	enum { MP1UserX = 8,
		   MP1EvOffs   = 32,
		   MP1UserIns  = 40,
		   MP1UserOuts = 48,
		   MP1FailOffs = 38
		   ,ecPatStart = 32	// In-  Start
		   ,ecMTDResum = 33 // In-  MTDResume
		   ,ecPatKill  = 34 // In-  Kill
		   ,ecPatResum = 35 // In-  Resume
		   ,ecPatBusy  = 36 // Flg- Pattern Burst Busy
		   ,ecSeqtFail = 38 // Out- SequentialFail - must be even
                   ,ecPatFrame = 39 // Out- Frame 
		   ,ecUser0Act = 40 // In-  UserTrig0
		   ,ecUser1Act = 41 // In-  UserTrig1
		   ,ecUser2Act = 42 // In-  UserTrig2
		   ,ecUser3Act = 43 // In-  UserTrig3
		   ,ecUser4Act = 44 // In-  UserTrig4
		   ,ecUser5Act = 45 // In-  UserTrig5
		   ,ecUser6Act = 46 // In-  UserTrig6
		   ,ecUser7Act = 47 // In-  UserTrig7
		   ,ecUser0Gen = 48 // Out- UserTrig0
		   ,ecUser1Gen = 49 // Out- UserTrig1
		   ,ecUser2Gen = 50 // Out- UserTrig2
		   ,ecUser3Gen = 51 // Out- UserTrig3
		   ,ecUser4Gen = 52 // Out- UserTrig4
		   ,ecUser5Gen = 53 // Out- UserTrig5
		   ,ecUser6Gen = 54 // Out- UserTrig6
		   ,ecUser7Gen = 55 // Out- UserTrig7
	};
	const Cosmos::BitMask _MP1AllIds("32-55");
	const Cosmos::BitMask _MP1ActIds("40-47");
	const Cosmos::BitMask _MP1GenIds("48-55");

	const Cosmos::KeyToken &_kPatCtrl(Cosmos::KeyToken::get("Pattern", false));
	const Cosmos::KeyToken &_kUsrCtrl(Cosmos::KeyToken::get("User", false));
	const Cosmos::PooledString _pHwEvent("HwEvent");
	const Cosmos::PooledString _pFlGroup("FailGroup");
	const Cosmos::PooledString _pUserEv("User");
	const Cosmos::PooledString _pDly("Delay");
	Cosmos::TokenCodeSet patECmds(false);	// CodeSet for PatternControl Sync event.
	const Cosmos::TokenCode _ePStrA("Start",  ecPatStart&3, patECmds);
	const Cosmos::TokenCode _ePStpA("Stop",   ecPatKill&3,  patECmds);
	const Cosmos::TokenCode _ePKilA("Kill",   ecPatKill&3,  patECmds);
	const Cosmos::TokenCode _ePResA("Resume", ecPatResum&3, patECmds);
	const Cosmos::TokenCode _eMResA("MTDResume", ecMTDResum&3, patECmds);
	Cosmos::TokenCodeSet msyncCmds(false);	// CodeSet for MoonSync Opcode event.
	const Cosmos::TokenCode _eMoonA("MoonAlign",      0x004, msyncCmds);
	const Cosmos::TokenCode _eMoonC("ClearMoonCount", 0x005, msyncCmds);

	Cosmos::TokenCodeSet patEGens(false);	// CodeSet for PatternControl Sync event.
	const Cosmos::TokenCode _ePBsyA("Busy",      0x010, patEGens);
	const Cosmos::TokenCode _ePDonA("Done",      0x010, patEGens);
	const Cosmos::TokenCode _ePFram("Frame",     0x011, patEGens);

	Cosmos::TokenCodeSet patFCodes(false);	// CodeSet for PatternControl Sync event.
	const Cosmos::TokenCode _ePFalS("SequentialFail", 0x020, patFCodes); // F0 line

	Cosmos::TokenCodeSet usrEvCodes(false);	// CodeSet for io user events.
	const Cosmos::TokenCode _eUsrX("UserX",  0x048, usrEvCodes);
	const Cosmos::TokenCode _eUsrY("UserY",  0x049, usrEvCodes);
	const Cosmos::TokenCode _eUsr0("User0",  0x040, usrEvCodes);
	const Cosmos::TokenCode _eUsr1("User1",  0x041, usrEvCodes);
	const Cosmos::TokenCode _eUsr2("User2",  0x042, usrEvCodes);
	const Cosmos::TokenCode _eUsr3("User3",  0x043, usrEvCodes);
	const Cosmos::TokenCode _eUsr4("User4",  0x044, usrEvCodes);
	const Cosmos::TokenCode _eUsr5("User5",  0x045, usrEvCodes);
	const Cosmos::TokenCode _eUsr6("User6",  0x046, usrEvCodes);
	const Cosmos::TokenCode _eUsr7("User7",  0x047, usrEvCodes);

	Cosmos::TokenCodeSet ioEvCodes(patECmds, usrEvCodes); // CodeSet for Input/Output events.
	Cosmos::TokenCodeSet patOpCods(patECmds, msyncCmds);  // CodeSet for Opcode events.
	Cosmos::TokenCodeSet patFSet(patOpCods, patEGens, patFCodes, usrEvCodes); // CodeSet for Pattern control.

	// The ActionCreator for the MP1 pattern control Events.
	class PatControlEvAcc : public Core::EventLink::ActionCreator {
	public:
		PatControlEvAcc(): ActionCreator("MP1:PatControlEvAcc") {}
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

#if defined(MP1_DEBUG)
	bool showDebug(true);
#else
	bool showDebug(false);
#endif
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
		msg.addAction(new Phoenix::MP1UserEv  (*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if (tCode->code() & 0x20)
		msg.addAction(new Phoenix::MP1PatFail (*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if (tCode->code() == _ePStrA.code())
		msg.addAction(new Phoenix::MP1PatStart(*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if ((tCode->code() == _eMoonA.code()) ||
			 (tCode->code() == _eMoonC.code()))
		msg.addAction(new Phoenix::MP1MoonSync(*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if (tCode->code() == 0x11)
		msg.addAction(new Phoenix::MP1PatFrame  (actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else if (tCode->code() < 0x10)
		msg.addAction(new Phoenix::MP1PatCtl  (*tCode, actNGen, dBus, utt, iMsg, iLnk), actNGen);
	else
		msg.addAction(new Phoenix::MP1PatBusy (        actNGen, dBus, utt, iMsg, iLnk), actNGen);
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
MP1Events::MP1Events(const Core::InstrumentInfo &i, InstrumentPciFabric &instrPci, 
                     Core::RegisterBus &s0,
                     Core::RegisterBus &s1, Core::RegisterBus &s2):
    CPInEvents(i, instrPci, s0, s1, s2)
{
}

MP1Events::~MP1Events()
{
}

//-----------------------------------------------------------------------
bool MP1Events::_segAlign(Core::HWContext &hwc, int sId, std::ostream *ostr)
{
	if (ostr == 0) return false; // Only valid in a check mode.

	Core::RegisterBus &bus(getRegisterBus(sId));
	if (!static_cast<CpiRegBus&>(bus.wrappedBus()).isSegEventActive())
		return false;			// Event link not active, skip alignment.

	Core::Register &reg(hwc.getRegister());
	using namespace CPIN_ONLY;
	reg.setRegisterBus(bus);

	reg.setRegisterBus(getRegisterBus(0)); // Enable alignment in cpi segment interface. (Seg0 reg space).
	if (sId == 1) reg.write(CPIN_ONLY::SEG0::CPIN::EV1DBG, CPIN_ONLY::SEG0::CPIN::EV1DBG_ALGN_EN);
	else          reg.write(CPIN_ONLY::SEG0::CPIN::EV2DBG, CPIN_ONLY::SEG0::CPIN::EV2DBG_ALGN_EN);
	reg.read(CPIN_ONLY::SEG0::CPIN::ERX_CSR); // Dummy read to assure data flush on this bus.

	reg.setRegisterBus(bus); // Enable alignment in external segment interface.
	{
		using namespace SEG1::CPIN;
		// Enable alignment mode in external segment.
		reg.write(PAT::MPAT_EVRDBG, PAT::MPAT_EVRDBG_ALGN_EN); // use Drive Pattern FPGA (MPAT) instead of Receive FPGA (XPAT)
		reg.read(PAT::MPAT_EVRDBG); // Dummy read

		// Set Event#2 for 1 to 1 mapping from board to bus, for both In/Out.
		reg.write(EVMAP, (EVMAP_PTR_WE | (2 << EVMAP_PTR_OFFSET) | EVMAP_OUT |
						  EVMAP_EV_WE  | (2 << EVMAP_EV_OFFSET)));
		reg.write(EVMAP, (EVMAP_PTR_WE | (2 << EVMAP_PTR_OFFSET) |
						  EVMAP_EV_WE  | (2 << EVMAP_EV_OFFSET)));
		// ** All ready,
		//  Generate the alignment event. FPGA HardCodes this to event Bit#1.
		reg.write(EVGEN, (EVGEN_EV_WE | (2 << EVGEN_EV_OFFSET)));
		reg.read(EVGEN); 	// Dummy read
	}
	// Read / verify the result.
	unsigned int rstat(reg.read(PAT::MPAT_EVRDBG)); // use Drive Pattern FPGA (MPAT) instead of Receive FPGA (XPAT)
	bool err((rstat & PAT::MPAT_EVRDBG_ALGN_EN) != 0);

	reg.setRegisterBus(getRegisterBus(0)); // Verify result. (Seg0 reg space).
	unsigned int cstat(reg.read((sId == 1) ? SEG0::CPIN::EV1DBG : SEG0::CPIN::EV2DBG));
	err |= ((cstat & ((sId == 1) ? SEG0::CPIN::EV1DBG_ALGN_EN : SEG0::CPIN::EV2DBG_ALGN_EN)) != 0);

	*ostr<<", Slot["<<imaSlot()<<"]:"<<bus.getName(false)
		 <<"="<<std::hex<<rstat<<"/"<<cstat<<std::dec;
	return err;
}

//-----------------------------------------------------------------------
void MP1Event::registerToLink(Phoenix::CpiEventLink &link)
{
	Core::EventLink::CapabilitySet caps;
	Core::EventLink::Capability::AttributeTable atTbl;
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=Event;")
															+_pHwEvent.cString()+"="+ioEvCodes.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=OpCode;Delay=655us;")
															+_pHwEvent.cString()+"="+patOpCods.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Busy;")
															+_pHwEvent.cString()+"="+patEGens.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor,Generator;Type=Fail;")
															+_pFlGroup.cString()+"="+patFCodes.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;")
															+_pUserEv.cString()+"="+usrEvCodes.list()));
        atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;PatternTriggersPerSegment=Trig8;")));       
	caps.insert(Core::EventLink::Capability(_kPatCtrl, atTbl, _patCtlEvAcc));
	link.addCapabilities(caps);
	link.addManagedEventIds(_MP1AllIds);
}

//-----------------------------------------------------------------------
MP1Event::MP1Event(const Core::Resource &rsrc, bool ag, const Core::EventMessage::Intent &itt,
					 Phoenix::ImaEvent &msg, CpiEventLink &lnk):
	Action(itt, rsrc), _instrLink(lnk), _parMsg(msg), _actNGen(ag)
{
}

MP1Event::~MP1Event()
{
}

void MP1Event::configure()
{
	_parMsg.setType(neededType());
}

bool MP1Event::validate(std::ostream &errDetail)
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

void MP1Event::setup(Core::HWContext &hwc)
{
}

void MP1Event::re_arm(Core::HWContext &hwc)
{
}

void MP1Event::release(Core::HWContext&)
{
}

//-----------------------------------------------------------------------
MP1PatCtl::MP1PatCtl(const Cosmos::TokenCode &evId, bool ag, const Core::Resource &rsrc,
					   const Core::EventMessage::Intent &itt,
					   Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
	MP1Event(rsrc, ag, itt, msg, lnk), _evId(evId.code()&7), _trigDly(0), _allocId(-1), _lnkEv(-1)
{
}

MP1PatCtl::~MP1PatCtl()
{
}

int MP1PatCtl::getHwId() const
{
	if (_allocId < 0) return _allocId;
	return _allocId & 3;
}

double MP1PatCtl::getTrigDlyLsb() const // LSB = 10ns based on clockRef50.
{
	return 0.5/Core::TesterBusIf().getMasterClockFreq();
}

void MP1PatCtl::configure()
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

int MP1PatCtl::neededType() const
{
	if ((_trigDly > 0) || (_parMsg.getType() != ImaEvent::EOpEvent)) {
		if      ((_evId & 3) == (ecPatStart&3)) return ImaEvent::EOpStart;
		else if ((_evId & 3) == (ecMTDResum&3)) return ImaEvent::EOpResume;
		else if ((_evId & 3) == (ecPatResum&3)) return ImaEvent::EOpResume;
		else if ((_evId & 3) == (ecPatKill &3)) return ImaEvent::EOpStop;
	}
	return ImaEvent::EOpEvent;	// Direct event sticks once set.
}

bool MP1PatCtl::validate(std::ostream &errDetail)
{
	if (_parMsg.getType() == ImaEvent::EOpUnalloc) { // If unallocated, set to Opcode style event.
		if      ((_evId & 3) == (ecPatStart&3)) _parMsg.setType(ImaEvent::EOpStart);
		else if ((_evId & 3) == (ecMTDResum&3)) _parMsg.setType(ImaEvent::EOpResume);
		else if ((_evId & 3) == (ecPatResum&3)) _parMsg.setType(ImaEvent::EOpResume);
		else if ((_evId & 3) == (ecPatKill &3)) _parMsg.setType(ImaEvent::EOpStop);
	}
	bool err(MP1Event::validate(errDetail));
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

void MP1PatCtl::setup(Core::HWContext &hwc)
{
	_lnkEv   = -1;
        bool isMTDResume = (_evId == (ecMTDResum & 3)) ? true : false;
        int realId = isMTDResume ? (ecPatResum & 3) : _evId;
        _allocId = realId + MP1EvOffs;
	if (!_instrLink.registerId(_allocId)) {
		_allocId = -1;
		std::stringstream detail;
		detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
              <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
			  <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
		COSMOS_USER_THROW(Core::EventAlreadyAllocated,
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".MP1PatCtl:EventSetup event already allocated."), detail.str());
	}

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_instrLink.getRegisterBus(1)); // adapter bus[1] == Seg1.
	int link(_instrLink.evLinkId());
	int eopc(_parMsg.getType());
	if (eopc != ImaEvent::EOpEvent) {
		// No trigger pipeline delay for CPIN / MP1.
		//reg.write(PAT::STARTUP_DLY, (_trigDly<<PAT::STARTUP_DLY_VAL_OFFSET) & PAT::STARTUP_DLY_VAL); // TODO: Put the right register and val here.
		// Write the associate OPID for the associated PTR.
		reg.write(CPIN::EVMAP, CPIN::EVMAP_PTR_WE  | ((((eopc - 1) & 0x7)<<CPIN::EVMAP_PTR_OFFSET) & CPIN::EVMAP_PTR) |
		                       CPIN::EVMAP_OPID_WE | ((_parMsg.getHwId()<<CPIN::EVMAP_OPID_OFFSET) & CPIN::EVMAP_OPID));
	}
	else { 						// Event type control, setup it up.
		_lnkEv = _parMsg.getLinkId(link);
		if (_lnkEv < 0) { // Allocate eventLink id, 0-7 from instrument.
			_lnkEv = _instrLink.allocateEv(true); // Pat control is always an action event.
			if (_lnkEv >= 0) // Inform parent of our linkEv mapping.
				_parMsg.setLinkId(link, (_lnkEv & 0x7));
			else {
				std::stringstream detail;
				detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
                      <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
                      <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
                COSMOS_USER_THROW(Core::EventAlreadyAllocated,
                                  (_instrLink.getInstrInfo().getIndexName()+
                                   ".MP1PatCtl:EventSetup event already allocated."), detail.str());
			}
		}
		if (_lnkEv >= 0) // Map Link event0-7 to segment interface 0-3
			reg.write(CPIN::EVMAP, CPIN::EVMAP_PTR_WE | CPIN::EVMAP_EV_WE |
			                       ((realId <<CPIN::EVMAP_PTR_OFFSET) & CPIN::EVMAP_PTR) |
			                       ((_lnkEv<<CPIN::EVMAP_EV_OFFSET) & 7 & CPIN::EVMAP_EV));
	}
        if (isMTDResume)
            reg.write(PAT::RESUME_CSR, PAT::RESUME_CSR_MOON_WE);                         // disconnect moon counter from resume
        else if (_evId == (ecPatResum & 3))
            reg.write(PAT::RESUME_CSR, PAT::RESUME_CSR_MOON_WE | PAT::RESUME_CSR_MOON);  // connect moon counter to resume
	hwc.usDelay() |= reg.getTag(0).get();
}

void MP1PatCtl::release(Core::HWContext &hwc)
{
        if (_allocId == -1) return;  // not registered for this instance, return
	_instrLink.releaseId(_allocId);
	_instrLink.releaseEv(_lnkEv);
	_lnkEv = _allocId = -1;


	Core::Register &reg(hwc.getRegister());
	// Turn off enable, clear Opc&Dly
	reg.setRegisterBus(_instrLink.getRegisterBus(1)); // adapter bus[1] == Seg1.
	int eopc(_parMsg.getType());
	if (eopc != ImaEvent::EOpEvent) // Clear OPID to 0
		reg.write(CPIN::EVMAP, CPIN::EVMAP_PTR_WE | ((((eopc - 1) & 0x7) << CPIN::EVMAP_PTR_OFFSET) & CPIN::EVMAP_PTR) |
		                       CPIN::EVMAP_OPID_WE);

	hwc.usDelay() |= reg.getTag(0).get();
}

void MP1PatCtl::describeMapping(std::ostream &ostr) const
{
	ostr<<"S"<<_instrLink.getInstrInfo().getSlotId();
	if (_parMsg.getType() == ImaEvent::EOpEvent)
		ostr<<"(E"<<(_lnkEv&7);
	else
		ostr<<"(opc"<<(int)(_parMsg.getType()&0xf);
	if      ((_allocId & 3) == (ecPatStart&3))  ostr<<"=pStr)";
	else if ((_allocId & 3) == (ecMTDResum&3))  ostr<<"=mRes)";
	else if ((_allocId & 3) == (ecPatResum&3))  ostr<<"=pRes)";
	else if ((_allocId & 3) == (ecPatKill &3))  ostr<<"=Kill)";
	else ostr<<"=x)";
}

//-----------------------------------------------------------------------
MP1PatStart::MP1PatStart(const Cosmos::TokenCode &t, bool a, const Core::Resource &r,
						   const Core::EventMessage::Intent &i, ImaEvent &e, CpiEventLink &lnk):
	MP1PatCtl(t,a,r,i,e,lnk),
	patBusy(lnk.getRegisterBus(1).getStatusItem("PATBURST_BUSY"))
{
}

MP1PatStart::~MP1PatStart()
{
}

void MP1PatStart::re_arm(Core::HWContext &hwc)
{
	if (patBusy.valid()) {
		if (patBusy->isSet()) _instrLink.registerId(ecPatBusy);
		else                  _instrLink.releaseId (ecPatBusy);
	}
}

void MP1PatStart::doCpuPostAction(Core::HWContext &hwc)
{
	if (patBusy.valid()) 
		_instrLink.registerId(ecPatBusy);
}

//-----------------------------------------------------------------------
MP1MoonSync::MP1MoonSync(const Cosmos::TokenCode &t, bool a, const Core::Resource &r,
						   const Core::EventMessage::Intent &i, ImaEvent &e, CpiEventLink &lnk):
	MP1Event(r,a,i,e,lnk), _tcode(t.code())
{
}

MP1MoonSync::~MP1MoonSync()
{
}

void MP1MoonSync::configure()
{
	MP1Event::configure();
	_parMsg.setLinkId(0, _tcode); // Set linkId[0] to our required MSync id type.
}

bool MP1MoonSync::validate(std::ostream &errDetail)
{
	if (MP1Event::validate(errDetail)) 
		return true; // Log type issues first.

	if (_parMsg.getLinkId(0) == _tcode)
		return false;  // We are ok to go.

	errDetail<<"Conflicting MSync operand type request."
			 <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			 <<" needs typeCode "<<_tcode<<", actual="<<_parMsg.getLinkId(0)<<" ";
	return true;
}

void MP1MoonSync::setup(Core::HWContext &hwc)
{
	_parMsg.setLinkId(0, _tcode); // Set linkId[0] to our required MSync id type.
}

int MP1MoonSync::getHwId() const
{   // Non allocated event, no HW resources required.
	//  Our object exist only to perform the PreAction / PostAction 
	return 0;
}

void MP1MoonSync::describeMapping(std::ostream&) const 
{  // Nothing to describe.
}

void MP1MoonSync::doCpuPreAction(Core::HWContext &hwc)
{
	using namespace PHX_MP1::SEG1::PAT; //All pins on Seg1
	Core::Register &reg(hwc.getRegister()); // Enable MoonAlign sync to this instrument.
	reg.setRegisterBus(_instrLink.getRegisterBus(1));
	if (_tcode == _eMoonA.code()) 
		reg.write(TGEN_MOON_REF50_CNT, 
				  (TGEN_MOON_REF50_CNT_MSYNC_EN_WE | TGEN_MOON_REF50_CNT_MSYNC_EN));
	else 
		reg.write(PAT_START_MOON_CNT,  
				  (PAT_START_MOON_CNT_MSYNC_EN_WE | PAT_START_MOON_CNT_MSYNC_EN));
		// SPR 154868:  reset the pattern start moon counter, and enable it to
		// start counting.  This register is used for characterization purposes.

	hwc.usDelay() |= reg.getTag(0).get();
}

void MP1MoonSync::doCpuPostAction(Core::HWContext &hwc)
{
	if (_tcode != _eMoonA.code()) return; // PAT_START_MSYNC_EN auto clears.

	using namespace PHX_MP1::SEG1::PAT; //All pins on Seg1
	Core::Register &reg(hwc.getRegister());	// MoonAlign'ed, disable MSync from affecting MoonAlignment.
	reg.setRegisterBus(_instrLink.getRegisterBus(1));
	reg.write(TGEN_MOON_REF50_CNT, TGEN_MOON_REF50_CNT_MSYNC_EN_WE);
	hwc.usDelay() |= reg.getTag(0).get();
}

//-----------------------------------------------------------------------
MP1PatBusy::PBusy::PBusy(Phoenix::CpiEventLink &lnk) :
	Item("MP1BusyWait"), _instrLink(lnk),
	patBusy(lnk.getRegisterBus(1).getStatusItem("PATBURST_BUSY")),
	_active(false)
{
}

MP1PatBusy::PBusy::~PBusy()
{
}

void MP1PatBusy::PBusy::arm(Core::HWContext &hwc)
{
	_active = patBusy.valid();
}

Core::HwStatus::Condition MP1PatBusy::PBusy::activeState() const
{ // Active is only initiated by idAllocation (activation from MP1PatStart action).
	if (!_active) return Core::HwStatus::IsClear;
	if (_instrLink.idAllocated(ecPatBusy)) return Core::HwStatus::IsSet;
	return Core::HwStatus::IsClear;
}

bool MP1PatBusy::PBusy::isSet() const
{ // Do not look at status unless Pattern started.
	if (!_active) return false;

	if (_instrLink.idAllocated(ecPatBusy)) {
		if (patBusy->isSet()) return true;
		_instrLink.releaseId(ecPatBusy); // Clear started & active flag.
		_active = false;
	}
	return false;
}

bool MP1PatBusy::PBusy::operator==(const Item &itm) const
{
	const MP1PatBusy::PBusy *rhs(dynamic_cast<const MP1PatBusy::PBusy*>(&itm));
	if (!rhs) return false;
	return &rhs->_instrLink == &_instrLink && rhs->patBusy.get() == patBusy.get();
}

MP1PatBusy::MP1PatBusy(bool a, const Core::Resource &r, const Core::EventMessage::Intent &i,
						 Phoenix::ImaEvent &e, Phoenix::CpiEventLink &l):
	MP1Event(r,a,i,e,l), _busy(new PBusy(l))
{
}

MP1PatBusy::~MP1PatBusy()
{
}

int MP1PatBusy::getHwId() const
{
	return 0;
}

void MP1PatBusy::re_arm(Core::HWContext &hwc)
{
	_busy->arm(hwc);
}

Core::HwStatus::Event MP1PatBusy::getCpuStatus()
{
	return Core::HwStatus::Event(_busy.get(), _busy->activeState());
}

void MP1PatBusy::describeMapping(std::ostream&) const
{
}

//-----------------------------------------------------------------------
MP1PatFail::MP1PatFail(const Cosmos::TokenCode &failId, bool ag, const Core::Resource &rsrc,
						 const Core::EventMessage::Intent &itt,
						 Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
	MP1Event(rsrc, ag, itt, msg, lnk), _fcode(failId.code() & 3), _allocId(-1)
{
}

MP1PatFail::~MP1PatFail()
{
}

int MP1PatFail::getHwId() const
{
	if (_allocId < 0) return _allocId;
	return _allocId & 1;
}

void MP1PatFail::setup(Core::HWContext &hwc)
{
	_allocId = _fcode+MP1FailOffs;
	if (!_instrLink.registerId(_allocId)) {
		_allocId = -1;
		std::stringstream detail;
        detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
              <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
              <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
        COSMOS_USER_THROW(Core::EventAllocationError,
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".MP1PatCtl:EventSetup failbit already allocated."), detail.str());
	}
	_parMsg.setFailGroup(_instrLink, _fcode); // Group 0 or 1.
}

void MP1PatFail::release(Core::HWContext &hwc)
{
        if (_allocId == -1) return;  // not registered for this instance, return
	_instrLink.releaseId(_allocId);
}

void MP1PatFail::describeMapping(std::ostream&) const
{
}

//-----------------------------------------------------------------------
MP1UserEv::MP1UserEv(const Cosmos::TokenCode &evId, bool ag, const Core::Resource &rsrc,
					   const Core::EventMessage::Intent &itt,
					   Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
	MP1Event(rsrc, ag, itt, msg, lnk), _usrId(evId.code()&0xf), _allocId(-1), _lnkEv(-1)
{
}

MP1UserEv::~MP1UserEv()
{
}

int MP1UserEv::getHwId() const
{
	if (_allocId < 0) return _allocId;
	return _allocId & 7; // Return the assigned ID 0-7 for the slot interface.
}

void MP1UserEv::setup(Core::HWContext &hwc)
{
	_lnkEv   =  -1;
	_allocId = _usrId + (_actNGen ? MP1UserIns : MP1UserOuts);
	if (_usrId & MP1UserX) {
		bool topDown(_usrId & 1); // false(0) allocate lo->hi, true(1) allocate hi->lo
		_allocId = _actNGen ? _instrLink.allocateId(_MP1ActIds, topDown) : _instrLink.allocateId(_MP1GenIds, topDown);
		if (_allocId < 0) {
            std::stringstream detail;
            detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
                  <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
                  <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
            COSMOS_USER_THROW(Core::NoAvailableEvents,
                              (_instrLink.getInstrInfo().getIndexName()+
                               ".MP1PatCtl:EventSetup no available events."), detail.str());
		}
	}
	else if (!_instrLink.registerId(_allocId)) {
		_allocId = -1;
        std::stringstream detail;
        detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
              <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
              <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
        COSMOS_USER_THROW(Core::EventAlreadyAllocated,
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".MP1PatCtl:EventSetup event already allocated."), detail.str());
	}

	Core::Register &reg(hwc.getRegister());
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
			reg.write(CPIN::EVMAP, CPIN::EVMAP_PTR_WE | (_allocId&7)<<CPIN::EVMAP_PTR_OFFSET |
			                       CPIN::EVMAP_EV_WE  | (_lnkEv  &7)<<CPIN::EVMAP_EV_OFFSET);
		}
	}
	else // Setup to generate an event to the EVS.
		if (_parMsg.getGenId() < 0) { // Not assigned yet, be first to take responsibility.
			_lnkEv = _instrLink.allocateEv(false); // Allocate a generation event.
			if (_lnkEv < 0) err = true; // Out of allocatable events.
			else {
				_parMsg.setGenId(_instrLink, (_lnkEv & 0x7));

				// Map Segment user event to Link event0-7.
				reg.write(CPIN::EVMAP, CPIN::EVMAP_PTR_WE  | (_allocId&7)<<CPIN::EVMAP_PTR_OFFSET |
				                       CPIN::EVMAP_OUT     |
				                       CPIN::EVMAP_EV_WE   | (_lnkEv  &7)<<CPIN::EVMAP_EV_OFFSET);
			}
		}
	hwc.usDelay() |= reg.getTag(0).get();
	if (err) {
		_allocId = -1;
        std::stringstream detail;
        detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
              <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
              <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
        COSMOS_USER_THROW(Core::EventAlreadyAllocated,
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".MP1PatCtl:EventSetup event already allocated."), detail.str());
	}
}

void MP1UserEv::release(Core::HWContext &hwc)
{
        if (_allocId == -1) return;  // not registered for this instance, return
	_instrLink.releaseId(_allocId);
	_instrLink.releaseEv(_lnkEv);
	_lnkEv = _allocId = -1;
}

void MP1UserEv::describeMapping(std::ostream &ostr) const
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

MP1PatFrame::MP1PatFrame(bool isActor, const Core::Resource &rsrc, const Core::EventMessage::Intent &utt, Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
        MP1Event(rsrc, isActor, utt, msg, lnk)
{
}

MP1PatFrame::~MP1PatFrame()
{
}

void MP1PatFrame::setup(Core::HWContext& hwc)
{
    int idNum = ecPatFrame;
    if (!_instrLink.registerId(idNum)) {
        std::stringstream detail;
        detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
              <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
              <<", Slot="<<_instrLink.getInstrInfo().getSlotId();
        COSMOS_USER_THROW(Core::EventAllocationError,
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".MP1PatCtl:EventSetup event already allocated."), detail.str());
    }
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_instrLink.getRegisterBus(1)); // adapter bus[1] == Seg1.
    int eopc(_parMsg.getType());
    reg.write(CPIN::EVMAP, CPIN::EVMAP_PTR_WE | CPIN::EVMAP_OUT | ((((eopc - 1) & 0x7) << CPIN::EVMAP_PTR_OFFSET) & CPIN::EVMAP_PTR) |
                     CPIN::EVMAP_OPID_WE | ((_parMsg.getHwId() << CPIN::EVMAP_OPID_OFFSET) & CPIN::EVMAP_OPID));
    _parMsg.markActive(_instrLink);
}

void MP1PatFrame::release(Core::HWContext& hwc)
{
    if (ecPatFrame == -1) return;  // not registered for this instance, return
    _instrLink.releaseId(ecPatFrame);
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_instrLink.getRegisterBus(1)); // adapter bus[1] == Seg1.
    int eopc(_parMsg.getType());
    reg.write(CPIN::EVMAP, CPIN::EVMAP_PTR_WE | CPIN::EVMAP_OUT | ((((eopc - 1) & 0x7) << CPIN::EVMAP_PTR_OFFSET) & CPIN::EVMAP_PTR) | CPIN::EVMAP_OPID_WE);
}

void MP1PatFrame::describeMapping(std::ostream& ostr) const
{
    ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()<<"(F=0)";
}

int MP1PatFrame::getHwId() const
{
    return -1;
}

//-----------------------------------------------------------------------
