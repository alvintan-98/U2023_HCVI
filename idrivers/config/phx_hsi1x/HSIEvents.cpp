/*************************************************************************\
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*
 * History:
 *   20130812 Lew Mullen
 *     Copied from ../phx_mpt/MP1Events.cpp@@/main/MPT_integration/3
*/

#include "HSIEvents.h" // Assure can compile standalone
#include "cosmlib/numeric/EngValue.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "instrument_generic/generic/Instrument.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/phx_hsi1x/HeliosGlobals.h"

using namespace LTXC;
using namespace Phoenix;
using namespace PHX_HSI2x;                   // for register definitions
using namespace SEG1;
using namespace SEG1::CPIN;



namespace LTXC {
namespace PHX_HSI2x {

//-----------------------------------------------------------------------------
namespace {
  // _trigDly Should not be used. PAT_START_INST_T0 is programmed partly at init and partly in the cal applicator
    enum { MaxTrigDly = 0 };  //(STG::PAT_START_INST_T0_DAT >> STG::PAT_START_INST_T0_DAT_OFFSET) };

	// See comments in in CpiBasicUserEvAction.h about resource reservations

    enum {  HSIUserX       = 8,
            HSIPatCtlOffs  = 40 // 12 HSIPatCtl events 4 per segment 40-43
    };
    
	// HSI-specific:
	const int UserActSegOffs[2] = {-1,  32 }; // 8 per segment
	const int PatCtlSegOffs[2]  = {-1, 40 }; // 4 per segment
	const int PatBsySegOffs[2]  = {-1, 48 }; // 1 per segment


    enum {  ecSeg1PatStart     = HSIPatCtlOffs,  // In-  PatStart
            ecSeg1PatKill,                       // In-  PatKill
            ecSeg1PatResum                       // In-  PatResume
	};

	// User Action
	const Cosmos::BitMask _emptyBitMask;

	const Cosmos::BitMask _Seg1UserActIds("32-39");
	const Cosmos::BitMask *_UserActIds[2] = { &_emptyBitMask, &_Seg1UserActIds };


	// Pattern control, busy:
	const Cosmos::BitMask _HSIPatCtlIds("40-43");

	const Cosmos::BitMask _HSIAllIds(
		_Seg1UserActIds | _HSIPatCtlIds
	);

	const Cosmos::KeyToken &_kPatCtrl(Cosmos::KeyToken::get("Pattern", false));
	const Cosmos::KeyToken &_kUsrCtrl(Cosmos::KeyToken::get("User", false));
	const Cosmos::PooledString _pHwEvent("HwEvent");
	const Cosmos::PooledString _pUserEv("User");
	const Cosmos::PooledString _pDly("Delay");

	// The bits in position 0x070 of tCode->code()) are used to select the event type:
	// 0x000 = Pattern input events
	Cosmos::TokenCodeSet patECmds(false);	// CodeSet for PatternControl Sync event.
	const Cosmos::TokenCode _ePStrA("PatStart",  ecSeg1PatStart&3, patECmds);
	const Cosmos::TokenCode _ePStpA("PatStop",   ecSeg1PatKill&3,  patECmds);
	const Cosmos::TokenCode _ePKilA("PatKill",   ecSeg1PatKill&3,  patECmds);
	const Cosmos::TokenCode _ePResA("PatResume", ecSeg1PatResum&3, patECmds);
	const Cosmos::TokenCode _ePStrB("Start",     ecSeg1PatStart&3, patECmds);
	const Cosmos::TokenCode _ePStpB("Stop",      ecSeg1PatKill&3,  patECmds);
	const Cosmos::TokenCode _ePKilB("Kill",      ecSeg1PatKill&3,  patECmds);
	const Cosmos::TokenCode _ePResB("Resume",    ecSeg1PatResum&3, patECmds);

	Cosmos::TokenCodeSet msyncCmds(false);	// CodeSet for MoonSync Opcode event.
	const Cosmos::TokenCode _eMoonA("MoonAlign",      0x004, msyncCmds);
	const Cosmos::TokenCode _eMoonC("ClearMoonCount", 0x005, msyncCmds);

	// 0x010 = Pattern output events
	Cosmos::TokenCodeSet patEGens(false);	// CodeSet for PatternControl Sync event.
	const Cosmos::TokenCode _ePBsyA("PatBusy",   0x010, patEGens);
	const Cosmos::TokenCode _ePDonA("PatDone",   0x010, patEGens);
	const Cosmos::TokenCode _ePBsyB("Busy",      0x010, patEGens);
	const Cosmos::TokenCode _ePDonB("Done",      0x010, patEGens);

	// 0x020 = Pattern Fail events
	Cosmos::TokenCodeSet patFCodes(false);	// CodeSet for PatternControl Sync event.

	// 0x040 = User events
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

	Cosmos::TokenCodeSet ioEvCodes(patECmds, usrEvCodes);	 // CodeSet for Input/Output events.
	Cosmos::TokenCodeSet patOpCods(patECmds, msyncCmds);	 // CodeSet for Opcode events.
	Cosmos::TokenCodeSet patFSet(patOpCods, patEGens, patFCodes, usrEvCodes); // CodeSet for Pattern control.

	// The ActionCreator for the HSI pattern control Events.
	class PatControlEvAcc : public Core::EventLink::ActionCreator {
	public: 
		PatControlEvAcc(): ActionCreator("HSI2x:PatControlEvAcc") {}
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
// Called for each slot; breaks up the request into one or more segment action objects;
// each action object is independent and independently added to the EventMessage.
void PatControlEvAcc::createAction(Core::EventMessage &msg, Core::EventLink &lnk, 
								   const Core::EventLink::Capability &evCap, bool actNGen,
								   const Core::EventMessage::Intent &utt) const
{
	if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
	const Cosmos::TokenCode *tCode(matchUserIntent(utt, evCap));
	if (!tCode) return;			// No match, nothing to do.

	Phoenix::ImaEvent     &iMsg(static_cast<Phoenix::ImaEvent&>(msg));
	Phoenix::CpiEventLink &iLnk(static_cast<Phoenix::CpiEventLink&>(lnk));
	Core::Resource dBus(iLnk.getInstrInfo().getRsrcId());

	for (int segNum = 1; segNum <= 1; ++segNum) {

		Core::RegisterBus &segBus(iLnk.getInstrInfo().getInstr().getRegisterBusByIndex(segNum));
		Core::Resource segRsrc(segBus.getRsrcId());
		segRsrc &= utt.getResource();
		if (segRsrc.empty()) {
			continue; // to next segNum
		}

		if (!segBus.statusItemExists("SV3D_BUSY"))
			continue;
		const Core::HwStatus::ItemPtr bsy(segBus.getStatusItem("SV3D_BUSY"));
		if ( !bsy.valid())
			continue;

		if (tCode->code() & 0x40) {
			// 0x04x = User events
                    msg.addAction(new HSIUserEv  (*tCode, actNGen, segRsrc, utt, iMsg, iLnk, segNum), actNGen);
		} else if (tCode->code() == _ePStrA.code()) {
			// 0x000 = PatStart input
			msg.addAction(new HSIPatStart(*tCode, actNGen, segRsrc, utt, iMsg, iLnk, segNum), actNGen);
		} else if ((tCode->code() == _eMoonA.code()) ||
				   (tCode->code() == _eMoonC.code())) {
			// "MoonAlign"
			msg.addAction(new HSIMoonSync(*tCode, actNGen, segRsrc, utt, iMsg, iLnk, segNum), actNGen);
		} else if (tCode->code() < 0x10)  {
			// Other pattern Inputs: 0x002=PatStop, 0x003=PatResume
			msg.addAction(new HSIPatCtl  (*tCode, actNGen, segRsrc, utt, iMsg, iLnk, segNum), actNGen);
		} else if (tCode->code() == 0x10) {
			// 0x010 = PatBusy
			msg.addAction(new HSIPatBusy (        actNGen, segRsrc, utt, iMsg, iLnk, segNum), actNGen);
                }
	}

}

// Called for each slot; Returns one resource from each segment.
void PatControlEvAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo,
										  const Core::EventLink::Capability &evCap) const
{
	if (&evCap.getActionCreator() != this) 
		rsrc -= rsrc;			// Set to null resource group.
	else {
		rsrc &= iInfo.getRsrcId();
		if (rsrc.empty()) {
			return;
		}

		// Get the first resource out of each segment
		Core::Resource retVal;
		for (int segNum = 1; segNum <= 1; ++segNum)
		{

			Core::RegisterBus &segBus(iInfo.getInstr().getRegisterBusByIndex(segNum));
			Core::Resource segRsrc(segBus.getRsrcId());
			segRsrc &= rsrc;
			if (segRsrc.empty()) {
				continue; // to next segNum
			}

			const Core::HwStatus::ItemPtr bsy(segBus.getStatusItem("SV3D_BUSY"));
			if ( !bsy.valid())
				continue;

			Core::RsrcItemIter rItr(segRsrc);
			if (!rItr.atEnd()) {
				retVal += (*rItr); // Add the first resource from the segment
			}
		}
		rsrc = retVal;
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
// Called once per slot
void HSIEvent::registerToLink(Phoenix::CpiEventLink &link)
{
	Core::EventLink::CapabilitySet caps;
	Core::EventLink::Capability::AttributeTable atTbl;
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=Event;")	+_pHwEvent.cString()+"="+ioEvCodes.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=OpCode;Delay=327.675uS;")	+_pHwEvent.cString()+"="+patOpCods.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Busy;") +_pHwEvent.cString()+"="+patEGens.list()));
        //       	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;PatternTriggersPerSegment=Trig8;")));
	caps.insert(Core::EventLink::Capability(_kPatCtrl, atTbl, _patCtlEvAcc));
	link.addCapabilities(caps);
	link.addManagedEventIds(_HSIAllIds);
}

//-----------------------------------------------------------------------
// HSIEvent objects (and derived objects), are one-per-segment.
// The passed=in resource never applies to multiple segments
HSIEvent::HSIEvent(const Core::Resource &rsrc, bool isActor, const Core::EventMessage::Intent &utt,
					 Phoenix::ImaEvent &msg, CpiEventLink &lnk, int segNum):
	Action(utt, rsrc), _instrLink(lnk), _parMsg(msg), _actNGen(isActor), _segNum(segNum), _actionBus(rsrc.getFirstResourceItem().getRegisterBus())
{
}

HSIEvent::~HSIEvent()
{
}

void HSIEvent::configure()
{
	_parMsg.setType(neededType());
}

bool HSIEvent::validate(std::ostream &errDetail)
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

void HSIEvent::setup(Core::HWContext &hwc)
{
}

void HSIEvent::re_arm(Core::HWContext &hwc)
{
}

void HSIEvent::release(Core::HWContext&)
{
}

//-----------------------------------------------------------------------
HSIPatCtl::HSIPatCtl(const Cosmos::TokenCode &evId, bool isActor, const Core::Resource &rsrc,
					   const Core::EventMessage::Intent &utt, 
					   Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum):
	HSIEvent(rsrc, isActor, utt, msg, lnk, segNum), _evId(evId.code()&7), _trigDly(0), _allocId(-1), _lnkEv(-1)
{
}

HSIPatCtl::~HSIPatCtl()
{
}

int HSIPatCtl::getHwId() const
{
	if (_allocId < 0) return _allocId;
	return _allocId & 3;
}

// Returns the LSB of the PAT_START_INST_T0 register; 5nS nominal (at clockRef50 = 50MHz)
double HSIPatCtl::getTrigDlyLsb() const
{
	double masterPeriod = 1.0/Core::TesterBusIf().getMasterClockFreq(); // ~20nS
	return masterPeriod / 4.0; // ~5nS
}

void HSIPatCtl::configure()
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

int HSIPatCtl::neededType() const
{
	if ((_trigDly > 0) || (_parMsg.getType() != ImaEvent::EOpEvent)) {
		// OK to use the "Seg1" enums, because we are only looking at the 3 LSB'a
		if      ((_evId & 3) == (ecSeg1PatStart&3)) return ImaEvent::EOpStart;
		else if ((_evId & 3) == (ecSeg1PatResum&3)) return ImaEvent::EOpResume;
		else if ((_evId & 3) == (ecSeg1PatKill &3)) return ImaEvent::EOpStop;
	}
	return ImaEvent::EOpEvent;	// Direct event sticks once set.
}

bool HSIPatCtl::validate(std::ostream &errDetail)
{
	if (_parMsg.getType() == ImaEvent::EOpUnalloc) { // If unallocated, set to Opcode style event.
		// OK to use the "Seg1" enums, because we are only looking at the 3 LSB'a
		if      ((_evId & 3) == (ecSeg1PatStart&3)) _parMsg.setType(ImaEvent::EOpStart);
		else if ((_evId & 3) == (ecSeg1PatResum&3)) _parMsg.setType(ImaEvent::EOpResume);
		else if ((_evId & 3) == (ecSeg1PatKill &3)) _parMsg.setType(ImaEvent::EOpStop);
	}
	bool err(HSIEvent::validate(errDetail));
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

void HSIPatCtl::setup(Core::HWContext &hwc)
{
	_lnkEv   = -1;
        bool isMTDResume = false;
        int realId = isMTDResume ? (ecSeg1PatResum & 3) : _evId;
	_allocId = realId + PatCtlSegOffs[_segNum];
	if ( !_instrLink.registerId(_allocId)) {
		std::stringstream detail;
		detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<" ("<<_allocId
               <<"), Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
               <<", Segment "<<_segNum;
		_allocId = -1;
		COSMOS_USER_THROW(Core::EventAlreadyAllocated, 
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".HSIPatCtl:EventSetup event already allocated."), detail.str());
	}

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_actionBus);
	int link(_instrLink.evLinkId());
	int eopc(_parMsg.getType());
	if (eopc != ImaEvent::EOpEvent)
	{
		// _trigDly is an integer number of 5nS LSB's (at 50Mhz MasterClock)
	  // PAT_START_INST_T0 should not be written here. There are two fields, the DAT field is a hard coded (in HSIBoardSection selfInit())
	  // value which is characterized as the difference in time of pipeline stages between DPIN and HSI
	  // The second field, is the HSI slot to slot difference, which is handled by the HSICal Applicator
	  //		reg.write(STG::PAT_START_INST_T0, (_trigDly << STG::PAT_START_INST_T0_DAT_OFFSET) & STG::PAT_START_INST_T0_DAT);
		// Write the associate OPID for the associated PTR.
		reg.write(EVMAP, (EVMAP_PTR_WE  | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) |
						  EVMAP_OPID_WE | ((_parMsg.getHwId()  << EVMAP_OPID_OFFSET) & EVMAP_OPID)));
	}
	else
	{ 						// Event type control, setup it up.
		_lnkEv = _parMsg.getLinkId(link);
		if (_lnkEv < 0) { // Allocate eventLink id, 0-7 from instrument.
			_lnkEv = _instrLink.allocateEv(true); // Pat control is always an action event.
			if (_lnkEv >= 0) // Inform parent of our linkEv mapping.
				_parMsg.setLinkId(link, (_lnkEv & 0x7));
			else {
				std::stringstream detail;
                detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<" ("<<_allocId
                       <<"), Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
                       <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
                       <<", Segment "<<_segNum;
				COSMOS_USER_THROW(Core::EventAlreadyAllocated, 
                                  (_instrLink.getInstrInfo().getIndexName()+
                                   ".HSIPatCtl:EventSetup event already allocated."), detail.str());
			}
		}
		if (_lnkEv >= 0) // Map Link event0-7 to segment interface 0-3
		{
			unsigned int data = 
				EVMAP_PTR_WE | ((realId <<EVMAP_PTR_OFFSET) & EVMAP_PTR) |
				EVMAP_EV_WE  | ((_lnkEv<<EVMAP_EV_OFFSET) & 7 & EVMAP_EV);
			reg.write(EVMAP, data);
		}
	}
	hwc.usDelay() |= reg.getTag(0).get();
}

void HSIPatCtl::release(Core::HWContext &hwc)
{
        if (_allocId == -1) return;  // not registered for this instance, return
	_instrLink.releaseId(_allocId);
	_instrLink.releaseEv(_lnkEv);
	_lnkEv = _allocId = -1;

	Core::Register &reg(hwc.getRegister());
	// Turn off enable, clear Opc&Dly
	reg.setRegisterBus(_actionBus);
	int eopc(_parMsg.getType());
	if (eopc != ImaEvent::EOpEvent) // Clear OPID to 0
		reg.write(EVMAP, (EVMAP_PTR_WE | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) |
						  EVMAP_OPID_WE));

	hwc.usDelay() |= reg.getTag(0).get();
}

void HSIPatCtl::describeMapping(std::ostream &ostr) const
{
	ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()<<"."<<_segNum;
	if (_parMsg.getType() == ImaEvent::EOpEvent)
		ostr<<"(E"<<(_lnkEv&7);
	else
		ostr<<"(opc"<<(int)(_parMsg.getType()&0xf);
	// OK to use the "Seg1" enums, because we are only looking at the 3 LSB'a
	if      ((_allocId & 3) == (ecSeg1PatStart&3))  ostr<<"=pStr)";
	else if ((_allocId & 3) == (ecSeg1PatResum&3))  ostr<<"=pRes)";
	else if ((_allocId & 3) == (ecSeg1PatKill &3))  ostr<<"=Kill)";
	else ostr<<"=x)";
}

//-----------------------------------------------------------------------
HSIPatStart::HSIPatStart(const Cosmos::TokenCode &evId, bool isActor, const Core::Resource &rsrc,
						   const Core::EventMessage::Intent &utt, ImaEvent &msg, CpiEventLink &lnk, int segNum)
	: HSIPatCtl(evId,isActor,rsrc,utt,msg,lnk,segNum),
	patBusy(rsrc.getRegisterBus().getStatusItem("SV3D_BUSY"))
{
}

HSIPatStart::~HSIPatStart()
{
}

void HSIPatStart::re_arm(Core::HWContext &hwc)
{
	if (!patBusy.valid())
		return;

	int idNum = PatBsySegOffs[_segNum];
	if (patBusy->isSet())
		_instrLink.registerId(idNum);
	else
		_instrLink.releaseId (idNum);
}

void HSIPatStart::doCpuPostAction(Core::HWContext &hwc)
{
	if (!patBusy.valid()) 
		return;

	int idNum = PatBsySegOffs[_segNum];
	_instrLink.registerId(idNum);
}

//-----------------------------------------------------------------------
HSIMoonSync::HSIMoonSync(const Cosmos::TokenCode &t, bool a, const Core::Resource &r,
						 const Core::EventMessage::Intent &i, Phoenix::ImaEvent &e, CpiEventLink &lnk, int segNum):
	HSIEvent(r,a,i,e,lnk,segNum), _tcode(t.code())
{
}

HSIMoonSync::~HSIMoonSync()
{
}

void HSIMoonSync::configure()
{
	HSIEvent::configure();
	_parMsg.setLinkId(0, _tcode); // Set linkId[0] to our required MSync id type.
}

bool HSIMoonSync::validate(std::ostream &errDetail)
{
	if (HSIEvent::validate(errDetail)) 
		return true; // Log type issues first.

	if (_parMsg.getLinkId(0) == _tcode)
		return false;  // We are ok to go.

	errDetail<<"Conflicting MSync operand type request."
			 <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			 <<" needs typeCode "<<_tcode<<", actual="<<_parMsg.getLinkId(0)<<" ";
	return true;
}

void HSIMoonSync::setup(Core::HWContext &hwc)
{
	_parMsg.setLinkId(0, _tcode); // Set linkId[0] to our required MSync id type.
}

int HSIMoonSync::getHwId() const
{   // Non allocated event, no HW resources required.
	//  Our object exist only to perform the PreAction / PostAction 
	return 0;
}

void HSIMoonSync::describeMapping(std::ostream&) const 
{  // Nothing to describe.
}

void HSIMoonSync::doCpuPreAction(Core::HWContext &hwc)
{ 
	using namespace LTXC::PHX_HSI2x::SEG1::HS2;
	Core::Register &reg(hwc.getRegister());// Enable MoonAlign sync to this segment.
	reg.setRegisterBus(_actionBus);
	if (_tcode == _eMoonA.code()) 
		reg.write(MOON_REF50_CNT, 
				  (MOON_REF50_CNT_MSYNC_EN_WE | MOON_REF50_CNT_MSYNC_EN));
	else
		reg.write(PAT_START_MOON_CNT,
				  (PAT_START_MOON_CNT_MSYNC_EN_WE | PAT_START_MOON_CNT_MSYNC_EN));

	hwc.usDelay() |= reg.getTag(0).get();
}

void HSIMoonSync::doCpuPostAction(Core::HWContext &hwc)
{
	// GX MSync enables auto-clear, no need to write any HW.
}

//-----------------------------------------------------------------------
HSIPatBusy::PBusy::PBusy(const Core::Resource &rsrc, Phoenix::CpiEventLink &lnk, int segNum) :
	Item("HSIBusyWait"), _instrLink(lnk), _segNum(segNum),
	patBusy(rsrc.getRegisterBus().getStatusItem("SV3D_BUSY")), _active(false)
{
}

HSIPatBusy::PBusy::~PBusy()
{
}

void HSIPatBusy::PBusy::arm(Core::HWContext &hwc)
{
	_active = patBusy.valid();
}

Core::HwStatus::Condition HSIPatBusy::PBusy::activeState() const
{ // Active is only initiated by idAllocation (activation from HSIPatStart action).
	if (!_active)
		return Core::HwStatus::IsClear;
	int idNum = PatBsySegOffs[_segNum];
	if (_instrLink.idAllocated(idNum))
		return Core::HwStatus::IsSet;
	return Core::HwStatus::IsClear;
}

bool HSIPatBusy::PBusy::isSet() const
{ // Do not look at status unless Pattern started.
	if (!_active)
		return false;

	int idNum = PatBsySegOffs[_segNum];
	if (_instrLink.idAllocated(idNum)) {
		if (patBusy->isSet())
			return true;
		_instrLink.releaseId(idNum); // Clear started & active flag.
		_active = false;
	}
	return false;
}

bool HSIPatBusy::PBusy::operator==(const Item &itm) const
{
	const HSIPatBusy::PBusy *rhs(dynamic_cast<const HSIPatBusy::PBusy*>(&itm));
	if (!rhs) return false;
	return &rhs->_instrLink == &_instrLink && rhs->patBusy.get() == patBusy.get();
}

HSIPatBusy::HSIPatBusy(bool isActor, const Core::Resource &rsrc, const Core::EventMessage::Intent &utt,
						 Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum)
	: HSIEvent(rsrc,isActor,utt,msg,lnk,segNum), _busy(new PBusy(rsrc, lnk, segNum))
{
}

HSIPatBusy::~HSIPatBusy()
{
}

int HSIPatBusy::getHwId() const
{
	return 0;
}

void HSIPatBusy::re_arm(Core::HWContext &hwc)
{
	_busy->arm(hwc);
}

Core::HwStatus::Event HSIPatBusy::getCpuStatus()
{
	return Core::HwStatus::Event(_busy.get(), _busy->activeState());
}

void HSIPatBusy::describeMapping(std::ostream&) const
{
}


//-----------------------------------------------------------------------
HSIUserEv::HSIUserEv(const Cosmos::TokenCode &evId, bool ag, const Core::Resource &rsrc,
					   const Core::EventMessage::Intent &itt,
					   Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum):
	HSIEvent(rsrc, ag, itt, msg, lnk, segNum), _usrId(evId.code()&0xf), _allocId(-1), _lnkEv(-1)
{
}

HSIUserEv::~HSIUserEv()
{
}

int HSIUserEv::getHwId() const
{
	if (_allocId < 0) return _allocId;
	return _allocId & 7; // Return the assigned ID 0-7 for the slot interface.
}

void HSIUserEv::setup(Core::HWContext &hwc)
{
    if (_actNGen == false) return;

	_lnkEv   =  -1;
	_allocId = _usrId + UserActSegOffs[_segNum];
	if (_usrId & HSIUserX) {
		bool topDown(_usrId & 1); // false(0) allocate lo->hi, true(1) allocate hi->lo
		_allocId =  _instrLink.allocateId(*_UserActIds[_segNum], topDown);
		if (_allocId < 0) {
				std::stringstream detail;
                detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
                       <<", Intent["<<getIntent().getName()<< "]:Act=" <<_parMsg.typeName()
                       <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
                       <<", Segment "<<_segNum;
				COSMOS_USER_THROW(Core::NoAvailableEvents, 
                                  (_instrLink.getInstrInfo().getIndexName()+
                                   ".HSIPatCtl:EventSetup no available events."), detail.str());
		}
	}
	else if (!_instrLink.registerId(_allocId)) {
		_allocId = -1;
        std::stringstream detail;
        detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
               <<", Intent["<<getIntent().getName()<<"]:Act="<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
               <<", Segment "<<_segNum;
        COSMOS_USER_THROW(Core::EventAlreadyAllocated, 
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".HSIPatCtl:EventSetup event already allocated."), detail.str());
	}

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_actionBus);

	bool err(false);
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

	hwc.usDelay() |= reg.getTag(0).get();

	if (err) {
		_allocId = -1;
        std::stringstream detail;
        detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
               <<", Intent["<<getIntent().getName()<<"]:Act="<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
               <<", Segment "<<_segNum;
        COSMOS_USER_THROW(Core::EventAlreadyAllocated, 
                          (_instrLink.getInstrInfo().getIndexName()+
                           ".HSIPatCtl:EventSetup event already allocated."), detail.str());
	}
}

void HSIUserEv::release(Core::HWContext &hwc)
{
        if (_allocId == -1) return;  // not registered for this instance, return
	_instrLink.releaseId(_allocId);
	_instrLink.releaseEv(_lnkEv);
	_lnkEv = _allocId = -1;
}

void HSIUserEv::describeMapping(std::ostream &ostr) const
{
    if (_actNGen == false) return;

    // action event
    ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
        <<"(E"<<(_lnkEv&7)<<"=u"<<(int)(_allocId&7)<<"."<<_segNum<<")";
}

}; // end namespace PHX_HSI
}; // end namespace LTXC
