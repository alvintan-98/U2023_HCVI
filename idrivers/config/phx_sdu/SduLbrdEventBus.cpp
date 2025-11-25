/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SduLbrdEventBus.h" // Assure can compile standalone
#include "SDUGlobals.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"

#include "registers/SDU.h"

using namespace LTXC;
using Phoenix::SduLbrdEventBus;

//-----------------------------------------------------------------------------
namespace {
	enum { EvAact=0, EvBact=1, EvAgen=2, EvBgen=3, EvUsrX=4, SduEvOffs=32 };
	const Cosmos::BitMask _lbrdEventAllocMask("32-35"); 
	const Cosmos::BitMask _lbrdEvActIds("32,33");
	const Cosmos::BitMask _lbrdEvGenIds("34,35");

	const Cosmos::KeyToken &_kLbEvBus(Cosmos::KeyToken::get("LbrdEvent", false));
	const Cosmos::KeyToken &_kUsrCtrl(Cosmos::KeyToken::get("User", false));
	const Cosmos::PooledString _pHwEvent("HwEvent");
	const Cosmos::PooledString _pLbrdEv(_kLbEvBus.getName().c_str());
	const Cosmos::PooledString _pUserEv(_kUsrCtrl.getName().c_str());
	Cosmos::TokenCodeSet lbECodes;	// CodeSet for DataSequence Sync event.
	const Cosmos::TokenCode _eUsrX ("UserX",  EvUsrX, lbECodes);
	const Cosmos::TokenCode _eLbEvA("EventA", EvAact, lbECodes);
	const Cosmos::TokenCode _eLbEvB("EventB", EvBact, lbECodes);

	// The ActionCreator for the DataSequence Sync Event.
	class SduLbrdEvAcc : public Core::EventLink::ActionCreator {
	public: 
		SduLbrdEvAcc(): ActionCreator("SDU:LbrdEvBusAcc") {}
		~SduLbrdEvAcc() {}
		void createAction(Core::EventMessage&, Core::EventLink&, 
						  const Core::EventLink::Capability&, bool actNGen,
						  const Core::EventMessage::Intent&) const;
		void applicableResources(Core::Resource&, const Core::InstrumentInfo&,
								 const Core::EventLink::Capability&) const;
		const Cosmos::TokenCode *matchUserIntent(const Core::EventMessage::Intent&,
												 const Core::EventLink::Capability&) const;
	private: // Disallow copies of any kind.
		SduLbrdEvAcc(const SduLbrdEvAcc&);
		SduLbrdEvAcc &operator=(const SduLbrdEvAcc&);
	};
	//-----------------------------------------------------
	SduLbrdEvAcc _sduLbEvAcc; // A static <singleton> object.
}

//-----------------------------------------------------------------------
void SduLbrdEvAcc::createAction(Core::EventMessage &msg, Core::EventLink &iLink, 
								const Core::EventLink::Capability &evCap, bool actNGen,
								const Core::EventMessage::Intent &utt) const
{
	if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
	const Cosmos::TokenCode *tCode(matchUserIntent(utt,evCap));
	if (!tCode) return;			// No match, nothing to do.

	// SDU EventBus control is in the SDU Fpga on seg1.
	Core::Resource rsrc(iLink.getInstrInfo().getRsrcId());
	rsrc &= utt.getResource();	// Resource represents loadboard pin.
	msg.addAction(new Phoenix::SduLbrdEventBus(*tCode, actNGen, rsrc, utt,
											   static_cast<Phoenix::ImaEvent&>(msg),
											   static_cast<Phoenix::CpiEventLink&>(iLink)), actNGen);
}

void SduLbrdEvAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo,
									   const Core::EventLink::Capability &evCap) const
{
	if (&evCap.getActionCreator() != this) 
		rsrc -= rsrc;			// Set to null resource group.
	else {
		rsrc &= iInfo.getRsrcId();
		if (rsrc.any()) {
			Core::Resource ebus(RSC_GRP_SDUSYNC);
			if (ebus.hasIntersect(rsrc)) rsrc &= ebus;
			else {
				ebus &= iInfo.getRsrcId();
				rsrc = ebus.getFirstResourceItem();
			}
		}
	}
}

const Cosmos::TokenCode *SduLbrdEvAcc::matchUserIntent(const Core::EventMessage::Intent &utt,
													   const Core::EventLink::Capability &evCap) const
{
	if (evCap.getKey() != _kLbEvBus) return 0; // Only match with our registered capability set.

	Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
	aItr = utt.getAttributes().find(_pLbrdEv);
	if (aItr != utt.getAttributes().end()) { // Allow definition as: LbrdEvent=<x>
		if (aItr->second.empty()) return 0; // No value name.
		return lbECodes.find(aItr->second.begin()->cString());
	}
	aItr = utt.getAttributes().find(_pUserEv);
	if (aItr != utt.getAttributes().end()) { // Allow definition as: User=UserX.
		if (aItr->second.empty()) return 0; // No value name.
		if (_eUsrX == aItr->second.begin()->cString()) return &_eUsrX;
		return 0;
	}
	aItr = utt.getAttributes().find(_pHwEvent);
	if (aItr == utt.getAttributes().end()) return 0;	// Not defined.
	if (aItr->second.empty()) return 0; // No value name.
	return lbECodes.find(aItr->second.begin()->cString()); // Allow definition as: HwEvent=<x>.
}

//-----------------------------------------------------------------------
void SduLbrdEventBus::registerToLink(Phoenix::CpiEventLink &link)
{
	Core::EventLink::CapabilitySet caps;
	Core::EventLink::Capability::AttributeTable atTbl;
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=Event;")
															+_pHwEvent.cString()+"="+lbECodes.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;")
															+_pUserEv.cString()+"="+_eUsrX.str()));
	caps.insert(Core::EventLink::Capability(_kLbEvBus, atTbl, _sduLbEvAcc));
	link.addCapabilities(caps); // Inform the event link of our capabilities.
	link.addManagedEventIds(_lbrdEventAllocMask); // Also add our allocation bits for runtime management.
}

//-----------------------------------------------------------------------
SduLbrdEventBus::SduLbrdEventBus(const Cosmos::TokenCode &evId, bool actNGen, const Core::Resource &rsrc,
								 const Core::EventMessage::Intent &utt, 
								 Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
	Action(utt, rsrc), _instrLink(lnk), _parMsg(msg),  // UserX = Let Resource select ID.
	_evId(((evId.code()&EvUsrX)?(rsrc.getFirstResourceItem().getInstrRelativeId()&1)
		   :evId.code()) + (actNGen?0:EvAgen)), _allocId(-1), _lnkEv(-1)
{
}

SduLbrdEventBus::~SduLbrdEventBus()
{
}

int SduLbrdEventBus::getHwId() const
{
	if (_allocId < 0) return _allocId;
	return _allocId & 1;
}

//-----------------------------------------------------------------------
void SduLbrdEventBus::configure()
{
	_parMsg.setType(ImaEvent::EOpEvent);
}

bool SduLbrdEventBus::validate(std::ostream &errDetail)
{
	if (_parMsg.getType() == ImaEvent::EOpEvent)
		return false;

	errDetail<<"Conflicting type request."
			 <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			 <<" is type '"<<_parMsg.typeName()
			 <<"', Intent["<<getIntent().getName()
			 <<"] requires '"<<_parMsg.typeName(ImaEvent::EOpDone)<<"' ";
	return true;
}

//-----------------------------------------------------------------------
void SduLbrdEventBus::setup(Core::HWContext &hwc)
{
	_lnkEv = _allocId = -1;

	if (!_instrLink.registerId(_evId+SduEvOffs)) {
		std::stringstream detail;
		detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<", type "<<_parMsg.typeName()
			  <<", "<<((_evId&EvAgen)?"Gen(":"Act(")<<getIntent().getName()<<")";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_instrLink.getInstrInfo().getIndexName()+
					  ".SduLbrd:EventSetup event already allocated."), detail.str());
	}
	else _allocId = _evId+SduEvOffs;

	bool err(false);
	if (_evId & EvAgen) {
		if (_parMsg.getGenId() < 0) { // Not assigned yet, be first to take responsibility.
			_lnkEv = _instrLink.allocateEv(false); // Allocate a generation event.
			if (_lnkEv < 0) err = true; // Out of allocatable events.
			else { 
				_parMsg.setGenId(_instrLink, (_lnkEv & 0x7));

				using namespace SDU::SEG1::CPIN;
				using namespace SDU::SEG1::SDU;
				Core::Register &reg(hwc.getRegister());
				reg.setResource(getResource());
				// Map Segment0,1 to Link event0-7.
				reg.write(EVMAP, (EVMAP_PTR_WE  | (_evId&1)<<EVMAP_PTR_OFFSET |
								  EVMAP_OUT |
								  EVMAP_EV_WE   | (_lnkEv&7)<<EVMAP_EV_OFFSET));
				// Assure hardwire of loadBoard 0-7 to segLink 0/0.
				reg.write(EVNTI_CSR, (EVNTI_CSR_SEL0_WE | EVNTI_CSR_SEL1_WE |
								  EVNTI_CSR_SEL2_WE | EVNTI_CSR_SEL3_WE | 
								  EVNTI_CSR_SEL4_WE | EVNTI_CSR_SEL5_WE | 
								  EVNTI_CSR_SEL6_WE | EVNTI_CSR_SEL7_WE));
				// Disable output so loadboard signal is visible.
				reg.write(EVNTO_CSR, (EVNTO_CSR_SEL0_WE  | EVNTO_CSR_SEL1_WE  |
								  EVNTO_CSR_OE0_WE   | EVNTO_CSR_OE1_WE));
			}
		}
	}
	else {
		int link(_instrLink.evLinkId());
		_lnkEv = _parMsg.getLinkId(link);
		if (_lnkEv < 0) { // Allocate eventLink id, 0-7 from instrument.
			_lnkEv = _instrLink.allocateEv(true);
			if (_lnkEv < 0) err = true;
			else 			// Inform parent of our linkEv mapping.
				_parMsg.setLinkId(link, _lnkEv);
		}
		if (_lnkEv >= 0) {
			Core::Register &reg(hwc.getRegister());
			using namespace SDU::SEG1::CPIN;
			using namespace SDU::SEG1::SDU;
			reg.setResource(getResource());
			// Map Link event0-7 to segment interface 0,1
			reg.write(EVMAP, (EVMAP_PTR_WE | (_evId&1)<<EVMAP_PTR_OFFSET |
							  EVMAP_EV_WE  | (_lnkEv&7)<<EVMAP_EV_OFFSET));
		}
	}

	if (err) { // Link event allocation error.
		std::stringstream detail;
		detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<", type "<<_parMsg.typeName()
			  <<", "<<((_evId&EvAgen)?"Gen(":"Act(")<<getIntent().getName()<<")";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_instrLink.getInstrInfo().getIndexName()+
					  ".SduLbrd:EventSetup No link events available."), detail.str());
	}
}

void SduLbrdEventBus::release(Core::HWContext &hwc)
{
        if (_allocId == -1) return;  // not registered for this instance, return
	_instrLink.releaseId(_allocId);
	_instrLink.releaseEv(_lnkEv);
}

void SduLbrdEventBus::describeMapping(std::ostream &ostr) const
{
	if (_evId & EvAgen) {
		ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
			<<"(lb"<<(char)('A'+(int)(_allocId&1))<<"=";
		if (_lnkEv < 0) ostr<<"x)";
		else ostr <<"E"<<(_lnkEv&7)<<")";
	}
	else
		ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
			<<"(E"<<(_lnkEv&7)<<"=lb"<<(char)('A'+(int)(_allocId&1))<<")";
}

//-----------------------------------------------------------------------
