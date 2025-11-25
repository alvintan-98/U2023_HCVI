/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CpiHwDirectEvAction.h" // Assure can compile standalone
#include "CpiEventLink.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::CpiHwDirectEvent;

//-----------------------------------------------------------------------------
namespace {
	const Cosmos::PooledString _pHwEvent("HwEvent");
	const Cosmos::KeyToken &_kHwDir(Cosmos::KeyToken::get("HwDirect", false));

	Cosmos::TokenCodeSet hwEvnts(false);	// CodeSet for Events (Act/Gen)
	const Cosmos::TokenCode _eHwe0("HwEv0", 0x00, hwEvnts);
	const Cosmos::TokenCode _eHwe1("HwEv1", 0x01, hwEvnts);
	const Cosmos::TokenCode _eHwe2("HwEv2", 0x02, hwEvnts);
	const Cosmos::TokenCode _eHwe3("HwEv3", 0x03, hwEvnts);
	const Cosmos::TokenCode _eHwe4("HwEv4", 0x04, hwEvnts);
	const Cosmos::TokenCode _eHwe5("HwEv5", 0x05, hwEvnts);
	const Cosmos::TokenCode _eHwe6("HwEv6", 0x06, hwEvnts);
	const Cosmos::TokenCode _eHwe7("HwEv7", 0x07, hwEvnts);

	Cosmos::TokenCodeSet hwOpc(false);	// CodeSet for Opcode (actor only).
	const Cosmos::TokenCode _eHwo1("HwOpc1", CpiHwDirectEvent::OSync, hwOpc);
	const Cosmos::TokenCode _eHwo2("HwOpc2", CpiHwDirectEvent::OStrt, hwOpc);
	const Cosmos::TokenCode _eHwo3("HwOpc3", CpiHwDirectEvent::OResu, hwOpc);
	const Cosmos::TokenCode _eHwo4("HwOpc4", CpiHwDirectEvent::OStop, hwOpc);
	const Cosmos::TokenCode _eHwo5("HwOpc5", CpiHwDirectEvent::ODone, hwOpc);
	const Cosmos::TokenCode _eHwo6("HwOpc6", CpiHwDirectEvent::OFram, hwOpc);

	Cosmos::TokenCodeSet hwDone(false);	// CodeSet for Done (generate only)
	const Cosmos::TokenCode _eHwD0("HwGenD0", CpiHwDirectEvent::DGen0, hwDone);
	const Cosmos::TokenCode _eHwD1("HwGenD1", CpiHwDirectEvent::DGen1, hwDone);
	const Cosmos::TokenCode _eHwD2("HwGenD2", CpiHwDirectEvent::DGen2, hwDone);
	const Cosmos::TokenCode _eHwD3("HwGenD3", CpiHwDirectEvent::DGen3, hwDone);

	Cosmos::TokenCodeSet allCodes(hwEvnts, hwOpc, hwDone);
}

//-----------------------------------------------------------------------
void CpiHwDirectEvent::registerToLink(Phoenix::CpiEventLink &link, const Core::EventLink::ActionCreator &acc,
									  const Core::EventLink::Capability::AttributeMap &evAtts,
									  const Core::EventLink::Capability::AttributeMap &opAtts)
{
	// Common DataSequencer capability for all CPI types.
	Core::EventLink::Capability::AttributeTable atTbl;
	atTbl.push_back(Core::EventLink::Capability::parseAtMap((std::string("Class=Actor,Generator;Type=Event;")+
															 _pHwEvent.cString()+"="+hwEvnts.list()),evAtts));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap((std::string("Class=Actor;Type=Opcode;")+
															 _pHwEvent.cString()+"="+hwOpc.list()),opAtts));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap((std::string("Class=Generator;Type=Done;")+
															 _pHwEvent.cString()+"="+hwDone.list())));
	Core::EventLink::CapabilitySet caps;
	caps.insert(Core::EventLink::Capability(_kHwDir, atTbl, acc));
	link.addCapabilities(caps);
}

const Cosmos::TokenCode *CpiHwDirectEvent::matchUserIntent(const Core::EventMessage::Intent &utt,
														   const Core::EventLink::Capability &evCap)
{
	if (evCap.getKey() != _kHwDir) return 0; // Only match with our registered capability set.

	Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
	aItr = utt.getAttributes().find(Cosmos::PooledString(_kHwDir.getName().c_str()));
	if (aItr != utt.getAttributes().end()) { // Allow definition as: HwDirect=HwEv#/HwOpc#
		if (aItr->second.empty()) return 0; // No value name.
		return allCodes.find(aItr->second.begin()->cString());
	}
	if (_kHwDir != utt.getName().cString()) return 0; // HwDirect;HwEvent=HwEv#/HwOpc#
	aItr = utt.getAttributes().find(_pHwEvent);	// Allow definition as: HwEvent=HwEv#/HwOpc#.
	if (aItr == utt.getAttributes().end()) return 0;	// Not defined.
	if (aItr->second.empty()) return 0; // No value name.
	return allCodes.find(aItr->second.begin()->cString());
}

//-----------------------------------------------------------------------
CpiHwDirectEvent::CpiHwDirectEvent(const Cosmos::TokenCode &evId, bool actNGen, 
								 const Core::Resource &segRsrc, const Core::EventMessage::Intent &utt, 
								 Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum) :
	Action(utt, segRsrc), _instrLink(lnk), _parMsg(msg), _segNum(segNum),
	_hwEI(evId.code() + (actNGen?0:GenCode) + ((segNum-1) * Seg2Mask)), _lnkEv(-1)
{
}

CpiHwDirectEvent::~CpiHwDirectEvent()
{
}

int CpiHwDirectEvent::getHwId() const
{
	if (_lnkEv < 0) return -1;
	return _hwEI;
}

//-----------------------------------------------------------------------
void CpiHwDirectEvent::configure()
{
	if ((_hwEI & CodeMask) == DGenCode)	// Reg write generation of DoneOPC
		_parMsg.setType(ImaEvent::EOpDone);
	else if ((_hwEI & CodeMask) != OpcCode) // Event In/Out.
		_parMsg.setType(ImaEvent::EOpEvent);
	else if (_hwEI == OSync) 	// Opcode In.
		_parMsg.setType(ImaEvent::EOpSync);
	else if (_hwEI == OStrt) 
		_parMsg.setType(ImaEvent::EOpStart);
	else if (_hwEI == OResu) 
		_parMsg.setType(ImaEvent::EOpResume);
	else if (_hwEI == OStop) 
		_parMsg.setType(ImaEvent::EOpStop);
	else if (_hwEI == ODone) 
		_parMsg.setType(ImaEvent::EOpDone);
	else if (_hwEI == OFram) 
		_parMsg.setType(ImaEvent::EOpFrame);
}

bool CpiHwDirectEvent::validate(std::ostream &errDetail)
{
	int need(ImaEvent::EOpEvent); // Need type (Event/Opc).
	if ((_hwEI & CodeMask) == DGenCode)
		need = ImaEvent::EOpDone;
	else if ((_hwEI & CodeMask) == OpcCode)
		switch(_hwEI) {
		case OSync: need = ImaEvent::EOpSync;   break;
		case OStrt: need = ImaEvent::EOpStart;  break;
		case OResu: need = ImaEvent::EOpResume; break;
		case OStop: need = ImaEvent::EOpStop;   break;
		case ODone: need = ImaEvent::EOpDone;   break;
		case OFram: need = ImaEvent::EOpFrame;   break;
		default:    need = ImaEvent::EOpUnalloc; break;
		}

	if (_parMsg.getType() == need)
		return false;

	errDetail<<"Conflicting type request."
			 <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			 <<" is type '"<<_parMsg.typeName()
			 <<"', Intent["<<getIntent().getName()
			 <<"] requires '"<<_parMsg.typeName(need)<<"' ";
	return true;
}

//-----------------------------------------------------------------------
void CpiHwDirectEvent::setup(Core::HWContext &hwc)
{
	_lnkEv = -1; // Init our assigned id.

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_instrLink.getRegisterBus(_segNum));
	using namespace CPIN_ONLY::SEG1::CPIN; // Same reg, seg1/2/3/4

	bool err (false);
	if (_hwEI & GenCode) { // Setup event generation to the EVS.
		if (_hwEI & DGen0) { // Done event generation. Add ourself to Active mask.		   
			_parMsg.markActive(_instrLink);

			reg.write(EVMAP, (EVMAP_PTR_WE | (_hwEI&3)<<EVMAP_PTR_OFFSET |
							  EVMAP_OUT | EVMAP_OPID_WE | 
							  ((_parMsg.getHwId()<<EVMAP_OPID_OFFSET)&EVMAP_OPID)));

			// FIXME XXXX Setup local or'ing if needed.
		}
		else { // Setup regGeneration #.
			if (_parMsg.getGenId() < 0) { // Not assigned yet, be first to take responsibility.
				_lnkEv = _instrLink.allocateEv(false); // Allocate a generation event.
				if (_lnkEv < 0) err = true; // Out of allocatable events.
				else {
					_parMsg.setGenId(_instrLink, (_lnkEv & 0x7));
					// Map Segment event 0-7 (from EVGen) to Link event0-7.
					reg.write(EVMAP, (EVMAP_PTR_WE  | (_hwEI&7)<<EVMAP_PTR_OFFSET |
									  EVMAP_OUT |
									  EVMAP_EV_WE   | (_lnkEv&7)<<EVMAP_EV_OFFSET));
				}
			}
		}
	}
	else { // Setup action mapping based on input event from EVS.
		if (_hwEI & OpcCode) { // Setup OpcCode match#.
			_parMsg.markActive(_instrLink);
			int eopc(_parMsg.getType());
			int ptr((eopc == ImaEvent::EOpEvent) ? 0 : ((eopc - 1) & 0x7));
			reg.write(EVMAP, (EVMAP_PTR_WE | ((ptr << EVMAP_PTR_OFFSET) & EVMAP_PTR) |
			                  EVMAP_OPID_WE | ((_parMsg.getHwId() << EVMAP_OPID_OFFSET) & EVMAP_OPID)));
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
			if (_lnkEv >= 0) 
				reg.write(EVMAP, (EVMAP_PTR_WE  | (_hwEI&7)<<EVMAP_PTR_OFFSET |
				                  EVMAP_EV_WE   | (_lnkEv&7)<<EVMAP_EV_OFFSET));
		}
	}

	if (err) { // Link event allocation error.
		std::stringstream detail;
		detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<", type "<<_parMsg.typeName()
			  <<", "<<((_hwEI&GenCode)?"Gen(":"Act(")<<getIntent().getName()<<")";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_instrLink.getInstrInfo().getIndexName()+
					  ".CpiHwDirect:EventSetup No link events available."), detail.str());
	}
}

void CpiHwDirectEvent::release(Core::HWContext &hwc)
{
	_instrLink.releaseEv(_lnkEv);
	_lnkEv = -1;
	if (!(_hwEI & GenCode) && (_hwEI & OpcCode)) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_instrLink.getRegisterBus(_segNum));
		using namespace CPIN_ONLY::SEG1::CPIN; // Same reg, seg1/2/3/4
		int eopc(_parMsg.getType());
		int ptr((eopc == ImaEvent::EOpEvent) ? 0 : ((eopc - 1) & 0x7));
		reg.write(EVMAP, (EVMAP_PTR_WE | ((ptr << EVMAP_PTR_OFFSET) & EVMAP_PTR) |
		                  EVMAP_OPID_WE));

		// FIXME XXXX Undo local or'ing if needed.
	}
}

void CpiHwDirectEvent::describeMapping(std::ostream &ostr) const
{
	if (_hwEI & GenCode) { // generate event
		if (_hwEI & DGen0) // CPU:RegisterWrite to generate done sync.
			ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
				<<"(gen"<<(char)('A'+(int)(_hwEI&3))<<"=id)";
		else
			ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
				<<"(u"<<(int)(_hwEI&7)<<"=E"<<(_lnkEv&7)<<")";
	}
	else { // action event
		if (_hwEI & OpcCode)
			ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
				<<"(opc"<<(int)(_hwEI&7)<<")";
		else
			ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
				<<"(E"<<(_lnkEv&7)<<"=u"<<(int)(_hwEI&7)<<")";
	}
}

//-----------------------------------------------------------------------
