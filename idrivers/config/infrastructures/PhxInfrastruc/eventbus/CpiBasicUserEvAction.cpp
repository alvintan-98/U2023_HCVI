/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CpiBasicUserEvAction.h" // Assure can compile standalone
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"

#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::CpiBasicUserEvent;

//-----------------------------------------------------------------------------
namespace {
	const Cosmos::KeyToken &_kUsrCtrl(Cosmos::KeyToken::get("User", false));
	const Cosmos::PooledString _pHwEvent("HwEvent");
	Cosmos::TokenCodeSet usrEvnts(false);	// CodeSet for User events.
	const Cosmos::TokenCode _eUsr0("User0",  0x00, usrEvnts);
	const Cosmos::TokenCode _eUsr1("User1",  0x01, usrEvnts);
	const Cosmos::TokenCode _eUsr2("User2",  0x02, usrEvnts);
	const Cosmos::TokenCode _eUsr3("User3",  0x03, usrEvnts);
	const Cosmos::TokenCode _eUsr4("User4",  0x04, usrEvnts);
	const Cosmos::TokenCode _eUsr5("User5",  0x05, usrEvnts);
	const Cosmos::TokenCode _eUsr6("User6",  0x06, usrEvnts);
	const Cosmos::TokenCode _eUsr7("User7",  0x07, usrEvnts);
	const Cosmos::TokenCode _eUsrX("UserX",  CpiBasicUserEvent::XMask, usrEvnts);
	const Cosmos::TokenCode _eUsrY("UserY",  CpiBasicUserEvent::XMask+1, usrEvnts);

	Cosmos::BitMask inMsk ("0-7");
	Cosmos::BitMask outMsk("8-15");

	// User Event starting addresses (see comments in CpiBasicUserEvAction.h)
	// Element [0] for Seg0 is not used                            { Seg0 Seg1 Seg2 Seg3 Seg4}
	const int aOffs[CpiBasicUserEvent::BasicAcc::LAST_SEGMENT+1] = {   0,  32,  48,  96, 112 };
}

//-----------------------------------------------------------
CpiBasicUserEvent::BasicAcc::BasicAcc(int agCode, int numSegments)
	: ActionCreator("CpiBasicEvent"), numSegments(numSegments)
{
	for (int segNum = 1; segNum <= numSegments; ++segNum) {
		if (agCode & ActMask) _segActIds[segNum]  = inMsk;
		if (agCode & GenMask) _segGenIds[segNum] = outMsk;
		int offset = aOffs[segNum];
		_segActIds[segNum].shift(offset);
		_segGenIds[segNum].shift(offset);
	}
}

CpiBasicUserEvent::BasicAcc::~BasicAcc()
{
}

void CpiBasicUserEvent::BasicAcc::createAction(Core::EventMessage &msg, Core::EventLink &lnk, 
											   const Core::EventLink::Capability &evCap, bool actNGen,
											   const Core::EventMessage::Intent &utt) const
{
	if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
	const Cosmos::TokenCode *tCode(matchUserIntent(utt,evCap));
	if (!tCode) return;			// No match, nothing to do.

	Phoenix::ImaEvent     &iMsg(static_cast<Phoenix::ImaEvent&>(msg));
	Phoenix::CpiEventLink &iLnk(static_cast<Phoenix::CpiEventLink&>(lnk));
	for (int segNum = 1; segNum <= LAST_SEGMENT; ++segNum) {
		if ( !_segActIds[segNum].any() &&  !_segGenIds[segNum].any())
			continue;

		Core::RegisterBus &rbus(iLnk.getInstrInfo().getInstr().getRegisterBusByIndex(segNum));
		Core::Resource segRsrc((numSegments > 1) ? rbus.getRsrcId() : iLnk.getInstrInfo().getRsrcId());
		segRsrc &= utt.getResource(); // And with the selected instrument resources.
		if ( !segRsrc.any()) {
			continue;
		}
		int const segId((numSegments > 1) ? segNum : 0);
		if ( actNGen )
			msg.addAction(new CpiBasicUserEvent(*tCode, true, _segActIds[segNum],segRsrc,rbus,utt,iMsg,iLnk, segId), true);
		if (!actNGen )
			msg.addAction(new CpiBasicUserEvent(*tCode,false, _segGenIds[segNum],segRsrc,rbus,utt,iMsg,iLnk, segId),false);
	}
}

// Called for each slot; Returns one resource from each segment.
void CpiBasicUserEvent::BasicAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo,
													  const Core::EventLink::Capability &evCap) const
{
	if (&evCap.getActionCreator() != this) 
		rsrc -= rsrc;			// Set to null resource group.
	else
		rsrc &= iInfo.getRsrcId(); // Verify instrument is selected.
	if (!rsrc.any())
		return;

    if (numSegments == 1) {
        rsrc = rsrc.getFirstResourceItem();
        return;
    }

	// Get the first resource out of each segment
	Core::Resource retVal;
	for (int segNum = 1; segNum <= LAST_SEGMENT; ++segNum) {
		if ( !_segActIds[segNum].any() &&  !_segGenIds[segNum].any())
			continue;

		Core::RegisterBus &segBus(iInfo.getInstr().getRegisterBusByIndex(segNum));
		Core::Resource segRsrc(segBus.getRsrcId());
		segRsrc &= rsrc;
		retVal += segRsrc.getFirstResourceItem(); // Null rsrcItem if no content.
	}
	rsrc = retVal;
}

void CpiBasicUserEvent::BasicAcc::registerToLink(CpiEventLink &lnk, const Core::EventLink::Capability::AttributeMap &ats)
{
	Core::EventLink::Capability::AttributeTable atTbl;
	std::string cstr("Class="); 
	const char *sep="";
	for (int segNum = 1; segNum <= LAST_SEGMENT; ++segNum) {
		if (_segActIds[segNum].any()) {
			cstr += "Actor"; sep = ","; break;
		}
	}
	for (int segNum = 1; segNum <= LAST_SEGMENT; ++segNum) {
		if (_segGenIds[segNum].any()) {
			cstr += sep; cstr += "Generator"; break;
		}
	}
	atTbl.push_back(Core::EventLink::Capability::parseAtMap((cstr+";Type=Event;"+_pHwEvent.cString()+
															 "="+usrEvnts.list()), ats));
	Core::EventLink::CapabilitySet caps;
	caps.insert(Core::EventLink::Capability(_kUsrCtrl, atTbl, *this));
	lnk.addCapabilities(caps);
	for (int segNum = 1; segNum <= LAST_SEGMENT; ++segNum) {
		if (_segActIds[segNum].any()) lnk.addManagedEventIds(_segActIds[segNum]);
		if (_segGenIds[segNum].any()) lnk.addManagedEventIds(_segGenIds[segNum]);
	}
}

//-----------------------------------------------------------------------
const Cosmos::TokenCode *CpiBasicUserEvent::matchUserIntent(const Core::EventMessage::Intent &utt,
															const Core::EventLink::Capability &evCap)
{
	if (evCap.getKey() != _kUsrCtrl) return 0; // Only match with our registered capability set.

	Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
	aItr = utt.getAttributes().find(Cosmos::PooledString(_kUsrCtrl.getName().c_str()));
	if (aItr != utt.getAttributes().end()) { // Allow definition as: User=<Code>.
		if (aItr->second.empty()) return 0; // No value name.
		return usrEvnts.find(aItr->second.begin()->cString());
	}
	if (_kUsrCtrl != utt.getName().cString()) return 0;
	// Allow intentName to be User; with attribute: HwEvent=<Code>.
	aItr = utt.getAttributes().find(_pHwEvent);
	if (aItr == utt.getAttributes().end()) return 0;	// Not defined.
	if (aItr->second.empty()) return 0; // No value name.
	return usrEvnts.find(aItr->second.begin()->cString());
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
CpiBasicUserEvent::CpiBasicUserEvent(const Cosmos::TokenCode &uId, bool aNg, const Cosmos::BitMask &ids,
                                     const Core::Resource &rsrc, Core::RegisterBus &rbus, 
                                     const Core::EventMessage::Intent &utt, ImaEvent &msg, CpiEventLink &lnk, int segId) :
	Action(utt, rsrc), _instrLink(lnk), _parMsg(msg), _rbus(rbus),
	_hwEI(uId.code() + (aNg?ActMask:GenMask)), _idSet(ids),
    _allocCount(lnk.getEvCounter(msg,segId)),
    _lnkEv(-1), _aId(-1), segId(segId)
{
}

CpiBasicUserEvent::~CpiBasicUserEvent()
{
}

int CpiBasicUserEvent::getHwId() const
{
	if (_aId < 0) return _aId;
	return _aId & CodeMask; // Return the assigned ID 0-7 for the slot interface.
}

void CpiBasicUserEvent::configure()
{
	_parMsg.setType(ImaEvent::EOpEvent);
}

bool CpiBasicUserEvent::validate(std::ostream &errDetail)
{
	if (_parMsg.getType() == ImaEvent::EOpEvent)
		return false;

	errDetail<<"Conflicting type request. "
			 <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			 <<" is type '"<<_parMsg.typeName()
			 <<"', Intent["<<getIntent().getName()
			 <<"] requires '"<<_parMsg.typeName(ImaEvent::EOpEvent)<<"' ";
	return true;
}

void CpiBasicUserEvent::setup(Core::HWContext &hwc)
{
	_lnkEv = _aId = -1; // Init our assigned id.

	_aId = (_hwEI&CodeMask) + _idSet.first();
	if (_hwEI & XMask) {
		bool topDown(_hwEI & 1); // false(0) allocate lo->hi, true(1) allocate hi->lo
		_aId = _instrLink.allocateId(_idSet, topDown);
		if (_aId < 0) {
			std::stringstream detail;
			detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
				  <<"("<<_idSet<<")"
				  <<", type "<<_parMsg.typeName()
				  <<", "<<((_hwEI&GenMask)?"Gen(":"Act(")<<getIntent().getName()<<")";
			if (segId) detail<<", Segment "<<segId;
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (_instrLink.getInstrInfo().getIndexName()+
						  ".CpiBasicUserEvent:Setup no available events."), detail.str());
		}
	}
	else if (!_instrLink.registerId(_aId)) { // User Event reallocation / usage error.
		std::stringstream detail;
		detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			  <<"("<<_aId<<")"
			  <<", type "<<_parMsg.typeName()
			  <<", "<<((_hwEI&GenMask)?"Gen(":"Act(")<<getIntent().getName()<<")";
		if (segId) detail<<", Segment "<<segId;
		_aId = -1;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_instrLink.getInstrInfo().getIndexName()+
					  ".CpiBasicUserEvent:Setup event already allocated."), detail.str());
	}

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rbus);
	using namespace CPIN_ONLY::SEG1::CPIN; // Same reg exists in seg1/2/3/4/5

	bool err(false);
	if (_hwEI & ActMask) { // Setup action based on input event from EVS.
		int link(_instrLink.evLinkId());
		_lnkEv = _parMsg.getLinkId(link);
		if (_lnkEv < 0) { // Allocate eventLink id, 0-7 from instrument.
			_lnkEv = _allocCount.allocateEv(true);
			if (_lnkEv < 0) err = true;
			else 			// Inform parent of our linkEv mapping.
				_parMsg.setLinkId(link, (_lnkEv & 0x7));
		}
		if (_lnkEv >= 0) 
			reg.write(EVMAP, (EVMAP_PTR_WE | (_aId&7)<<EVMAP_PTR_OFFSET |
							  EVMAP_EV_WE  | (_lnkEv&7)<<EVMAP_EV_OFFSET));
	}
	else // Setup to generate an event to the EVS.
	{
		if (_parMsg.getGenId() < 0) { // Not assigned yet, be first to take responsibility.
			_lnkEv = _allocCount.allocateEv(false); // Allocate a generation event.
			if (_lnkEv < 0) err = true; // Out of allocatable events.
			else {
				_parMsg.setGenId(_instrLink, (_lnkEv & 0x7));

				// Map Segment user event to Link event0-7.
				reg.write(EVMAP, (EVMAP_PTR_WE  | (_aId&7)<<EVMAP_PTR_OFFSET |
								  EVMAP_OUT |
								  EVMAP_EV_WE   | (_lnkEv&7)<<EVMAP_EV_OFFSET));
			}
		}
	}

	if (err) { // Link event allocation error.
		std::stringstream detail;
		detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			  <<"("<<_aId<<")"
			  <<", type "<<_parMsg.typeName()
			  <<", "<<((_hwEI&GenMask)?"Gen(":"Act(")<<getIntent().getName()<<")";
		if (segId) detail<<", Segment "<<segId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_instrLink.getInstrInfo().getIndexName()+
					  ".CpiBasicUserEvent:Setup No link events available."), detail.str());
	}
}

void CpiBasicUserEvent::release(Core::HWContext &hwc)
{
        if (_aId == -1) return;
	_allocCount.releaseEv(_lnkEv);
	_instrLink.releaseId(_aId);
	_lnkEv = _aId = -1; // Clear our assigned id's.
}

void CpiBasicUserEvent::describeMapping(std::ostream &ostr) const
{
	ostr<<"S"<<_instrLink.getInstrInfo().getSlotId();
	if (_hwEI & GenMask) { // generate event
		ostr<<"(u";
		if (_aId < 0) ostr<<"x";
		else ostr<<(int)(_aId&7);
		if (segId) ostr<<"."<<segId;
		ostr<<"=E";
		if (_lnkEv < 0) ostr<<"x";
		else ostr <<(int)(_lnkEv&7);
		ostr<<")";
	}
	else { // action event
		ostr<<"(E";
		if (_lnkEv < 0) ostr<<"x";
		else ostr << (int)(_lnkEv&7);
		ostr<<"=u";
		if (_aId < 0) ostr<<"x";
		else ostr<<(int)(_aId&7);
		if (segId) ostr<<"."<<segId;
		ostr<<")";
	}
}

//-----------------------------------------------------------------------
