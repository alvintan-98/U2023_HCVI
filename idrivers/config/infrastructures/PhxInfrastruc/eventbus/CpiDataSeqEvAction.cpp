
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CpiDataSeqEvAction.h" // Assure can compile standalone
#include "CpiEventLink.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::CpiDataSeqEvent;

//-----------------------------------------------------------------------------
namespace {
	const Cosmos::PooledString _pHwEvent("HwEvent");
	const Cosmos::KeyToken &_kDSeq(Cosmos::KeyToken::get("DataSeq", false));

	enum {
		GenMask =0x04,
			DoneA_Act=0x00, DoneB_Act=0x01, DoneC_Act=0x02, DoneD_Act=0x03,
			DoneA_Gen=0x04, DoneB_Gen=0x05, DoneC_Gen=0x06, DoneD_Gen=0x07, CodeMask=0x07,
		SyncMask=0x10,
			SyncA_Act=0x10, SyncB_Act=0x11, SyncC_Act=0x12, SyncD_Act=0x13,
			SyncA_Gen=0x14, SyncB_Gen=0x14, SyncC_Gen=0x16, SyncD_Gen=0x17,
		SegMask=0x60,
			Seg1Mask= 0x00, Seg2Mask= 0x20, Seg3Mask=0x40,  Seg4Mask= 0x60
	};
	Cosmos::TokenCodeSet dSeqDCodes;	// Done CodeSet
	const Cosmos::TokenCode _eDSync0("DoneA", DoneA_Act, dSeqDCodes);
	const Cosmos::TokenCode _eDSync1("DoneB", DoneB_Act, dSeqDCodes);
	const Cosmos::TokenCode _eDSync2("DoneC", DoneC_Act, dSeqDCodes);
	const Cosmos::TokenCode _eDSync3("DoneD", DoneD_Act, dSeqDCodes);
	Cosmos::TokenCodeSet dSeqECodes;	// Sync CodeSet
	const Cosmos::TokenCode _eEvent0("SyncA", SyncA_Act, dSeqECodes);
	const Cosmos::TokenCode _eEvent1("SyncB", SyncB_Act, dSeqECodes);
	const Cosmos::TokenCode _eEvent2("SyncC", SyncC_Act, dSeqECodes);
	const Cosmos::TokenCode _eEvent3("SyncD", SyncD_Act, dSeqECodes);
	Cosmos::TokenCodeSet allCodes(dSeqDCodes, dSeqECodes);

	// See comments in in CpiBasicUserEvAction.h about resource reservations
	const Cosmos::BitMask _seg0DSqIds;
	const Cosmos::BitMask _seg1DSqIds("16-23");
	const Cosmos::BitMask _seg2DSqIds("24-31");
	const Cosmos::BitMask _seg3DSqIds("72-79");
	const Cosmos::BitMask _seg4DSqIds("80-87");
	const Cosmos::BitMask _seg5DSqIds("88-95");
	const Cosmos::BitMask *segNumDSqIds[6] = { &_seg0DSqIds, &_seg1DSqIds, &_seg2DSqIds, &_seg3DSqIds, &_seg4DSqIds, &_seg5DSqIds };
}

//-----------------------------------------------------------------------
void CpiDataSeqEvent::registerToLink(Phoenix::CpiEventLink &link, const Core::EventLink::ActionCreator &acc, int numSegments)
{
	// Common DataSequencer capability for all CPI types.
	Core::EventLink::CapabilitySet caps;
	Core::EventLink::Capability::AttributeTable atTbl;
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor,Generator;Type=Done;")+
															_pHwEvent.cString()+"="+dSeqDCodes.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor,Generator;Type=Event;")+
															_pHwEvent.cString()+"="+dSeqECodes.list()));
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=Opcode;")+
															_pHwEvent.cString()+"="+dSeqECodes.list()));
	caps.insert(Core::EventLink::Capability(_kDSeq, atTbl, acc));

	link.addCapabilities(caps);
	for (int segNum = 1; segNum <= numSegments; ++segNum) {
		link.addManagedEventIds(*segNumDSqIds[segNum]);
	}
}

const Cosmos::TokenCode *CpiDataSeqEvent::matchUserIntent(const Core::EventMessage::Intent &utt,
														  const Core::EventLink::Capability &evCap)
{
	if (evCap.getKey() != _kDSeq) return 0; // Only match with our registered capability set.

	Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
	aItr = utt.getAttributes().find(Cosmos::PooledString(_kDSeq.getName().c_str()));
	if (aItr != utt.getAttributes().end()) { // Allow definition as: DataSeq=Done#/Sync#
		if (aItr->second.empty()) return 0; // No value name.
		return allCodes.find(aItr->second.begin()->cString());
	}
	if (_kDSeq != utt.getName().cString()) return 0; // DataSeq;HwEvent=Done#/Sync#
	aItr = utt.getAttributes().find(_pHwEvent);	// Allow definition as: HwEvent=Done#/Event#.
	if (aItr == utt.getAttributes().end()) return 0;	// Not defined.
	if (aItr->second.empty()) return 0; // No value name.
	return allCodes.find(aItr->second.begin()->cString());
}

//-----------------------------------------------------------------------
CpiDataSeqEvent::CpiDataSeqEvent(const Cosmos::TokenCode &evId, bool actNGen, 
								 const Core::Resource &segRsrc, const Core::EventMessage::Intent &utt, 
								 Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum)
	: Action(utt, segRsrc), _instrLink(lnk), _parMsg(msg)
	, _segNum(segNum)
	, _dseqEI(evId.code() + (actNGen?0:GenMask) + ((segNum-1) * Seg2Mask)) // _dseqEI is unique across all segments
	,_lnkEv(-1), _aId(-1), _shrId(-1)
{
}

CpiDataSeqEvent::~CpiDataSeqEvent()
{
}

int CpiDataSeqEvent::getHwId() const 
{
	if (_aId < 0) return _aId;
	return _aId & 3;
}

void CpiDataSeqEvent::setShrId(int i)
{
	if (_shrId < 0) _shrId = i;
}

//-----------------------------------------------------------------------
void CpiDataSeqEvent::configure()
{
	if (_dseqEI & SyncMask)  // Select type (Event/Done).
		_parMsg.setType(ImaEvent::EOpEvent);
	else
		_parMsg.setType(ImaEvent::EOpDone);
}

bool CpiDataSeqEvent::validate(std::ostream &errDetail)
{
	int need(ImaEvent::EOpDone); // Need type (Event/Done).
	if (_dseqEI & SyncMask) need = ImaEvent::EOpEvent;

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
void CpiDataSeqEvent::setup(Core::HWContext &hwc)
{
	_lnkEv = _aId = _shrId = -1; // Init our assigned id.

	int seqCode(_dseqEI & CodeMask);
	_aId = seqCode + segNumDSqIds[_segNum]->first();
	if (!_instrLink.registerId(_aId)) { // DataSequencer Event reallocation / usage error.
		std::stringstream detail;
		detail
			<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			<<"("<<_aId<<")"
			<<", type "<<_parMsg.typeName()
			<<", "<<((_dseqEI&GenMask)?"Gen(":"Act(")<<getIntent().getName()<<")";
		_aId = -1;  // Indicates err.
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_instrLink.getInstrInfo().getIndexName()+
					  ".CpiDataSeq:EventSetup event already allocated."), detail.str());
	}
}

void CpiDataSeqEvent::setupFinalize(Core::HWContext &hwc)
{
	if (_aId < 0) return; // Error in setup, nothing to finalize.

	Core::Register &reg(hwc.getRegister()); // Use site-less bus access.
	reg.setRegisterBus(_instrLink.getRegisterBus(_segNum));
	using namespace CPIN_ONLY::SEG1::CPIN; // Same reg, seg1/2/3/4

	bool err(false);
	if (_dseqEI & GenMask) { // Setup CPU:DataSeq to generate an event to the EVS.
		if (_dseqEI & SyncMask) { // Setup event mapping to Sync #.
			if (_parMsg.getGenId() < 0) { // Not assigned yet, be first to take responsibility.
				_lnkEv = _instrLink.allocateEv(false); // Allocate a generation event.
				if (_lnkEv < 0) err = true; // Out of allocatable events.
				else {
					_parMsg.setGenId(_instrLink, (_lnkEv & 0x7));

					// Map Segment event 0-3 (from DSeq) to Link event0-7.
					reg.write(EVMAP, (EVMAP_PTR_WE  | (_dseqEI&3)<<EVMAP_PTR_OFFSET |
									  EVMAP_OUT |
									  EVMAP_EV_WE   | (_lnkEv&7)<<EVMAP_EV_OFFSET));
				}
			}
		}
		else { // Done event generation. Add ourself to Active mask.		   
			_parMsg.markActive(_instrLink);
			if (_shrId < 0) { // Determine ShareId for local or'ing.
				_shrId = 0; // Init to no sharing needed.
				const Core::EventMessage::ActionList &alist(_parMsg.getGeneratorActions());
				const Core::ResourceId &slotRId(_instrLink.getInstrInfo().getRsrcId());
				for(unsigned int i(0); i < alist.size(); ++i) 
					if ((alist[i] != this) && alist[i]->getResource().hasIntersect(slotRId.getMask())) {
						CpiDataSeqEvent *sibling(dynamic_cast<CpiDataSeqEvent*>(alist[i]));
						if (sibling) {
							// There can only be one DataSequence usage per segment so use 
							// the segId of the first segment action to get to this code.
							_shrId = _segNum; // Our segId becomes the share ID.
							sibling->setShrId(_shrId); // Pass to others on this slot.
						}
					}
			}

			// Map DSeq genDone0-3  to Link DoneId #.
			reg.write(EVMAP, (EVMAP_PTR_WE | (_dseqEI&3)<<EVMAP_PTR_OFFSET |
							  EVMAP_OUT | EVMAP_OPID_WE | 
							  ((_shrId<<EVMAP_SHRID_OFFSET)&EVMAP_SHRID) |
							  ((_parMsg.getHwId()<<EVMAP_OPID_OFFSET)&EVMAP_OPID)));
		}
	}
	else { // Setup CPI:DataSeq to take action based on input event from EVS.
		if (_dseqEI & SyncMask) { // Setup event mapping to Sync #.
			int link(_instrLink.evLinkId());
			_lnkEv = _parMsg.getLinkId(link);
			if (_lnkEv < 0) { // Allocate eventLink id, 0-7 from instrument.
				_lnkEv = _instrLink.allocateEv(true);
				if (_lnkEv < 0) err = true;
				else 			// Inform parent of our linkEv mapping.
					_parMsg.setLinkId(link, _lnkEv);
			}
			if (_lnkEv >= 0) // Map DSeq genDone0-3  to Link DoneId #.
				reg.write(EVDSQ, (EVDSQ_PTR_WE | (_dseqEI&3)<<EVDSQ_PTR_OFFSET |
								  EVDSQ_OPC_WE | (_lnkEv&7<<EVDSQ_EV_OFFSET)));
		}
		else {
			_parMsg.markActive(_instrLink);

			// Map DSeq genDone0-3  to Link DoneId #.
			reg.write(EVDSQ, (EVDSQ_PTR_WE | (_dseqEI&3)<<EVDSQ_PTR_OFFSET |
							  EVDSQ_OPC_WE | (ImaEvent::EOpDone << EVDSQ_OPC_OFFSET) | 
							  ((_parMsg.getHwId()<<EVDSQ_EV_OFFSET)&EVDSQ_EV)));
		}
	}

	if (err) { // Link event allocation error.
		std::stringstream detail;
		detail
			<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
			<<"("<<_aId<<")"
			<<", type "<<_parMsg.typeName()
			<<", "<<((_dseqEI&GenMask)?"Gen(":"Act(")<<getIntent().getName()<<")";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_instrLink.getInstrInfo().getIndexName()+
					  ".CpiDataSeq:EventSetup No link events available."), detail.str());
	}
}

void CpiDataSeqEvent::release(Core::HWContext &hwc)
{
         if (_aId == -1) return;
	_instrLink.releaseEv(_lnkEv);
	_instrLink.releaseId(_aId);

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_instrLink.getRegisterBus(_segNum));
	using namespace CPIN_ONLY::SEG1::CPIN; // Same reg, seg1/2/3/4
	// Map DSeq genDone0-3  to Link DoneId #.
	reg.write(EVMAP, (EVMAP_PTR_WE | (_dseqEI&3)<<EVMAP_PTR_OFFSET |
	                  EVMAP_OUT | EVMAP_OPID_WE));
	_lnkEv = _aId = _shrId = -1; // Clear our assigned id's.
}

void CpiDataSeqEvent::describeMapping(std::ostream &ostr) const
{
	if (_dseqEI & GenMask) { // CPU:DataSeq generate event
		if (_dseqEI & SyncMask) { // CPU:DataSeq generate sync
			ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
				<<"(ds"<<(char)('A'+(int)(_dseqEI&3))<<"=";
			if (_lnkEv < 0) ostr<<"x)";

			else ostr <<"E"<<(_lnkEv&7)<<")";
		}
		else {
			ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
				<<"(ds"<<(char)('A'+(int)(_dseqEI&3));
			if (_shrId > 0) ostr<<"."<<_shrId;
			ostr<<"=id)";
		}
	}
	else { // CPI:DataSeq action 
		if (_dseqEI & SyncMask) // event To Sync#
			ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
				<<"(E"<<(_lnkEv&7)<<"=ds"<<(char)('A'+(int)(_dseqEI&3))<<")";
		else
			ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
				<<"(id=ds"<<(char)('A'+(int)(_dseqEI&3))<<")";
	}
}

//-----------------------------------------------------------------------
