/*************************************************************************\    
* (c) Copyright 2011-2022 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CPIxBasicUserEvAction.h" // Assure can compile standalone
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"

#include "registers/PHX_XADAPTER.h"

using namespace LTXC;
using Phoenix::CPIxBasicUserEvent;

//-----------------------------------------------------------------------------
CPIxBasicUserEvent::ActionCtr::ActionCtr(int agCode, bool gSync):
	BasicAcc(agCode), genSyncEnable(gSync)
{
}

CPIxBasicUserEvent::ActionCtr::~ActionCtr()
{
}

void CPIxBasicUserEvent::ActionCtr::createAction(Core::EventMessage &msg, Core::EventLink &lnk, 
												 const Core::EventLink::Capability &evCap, bool actNGen,
												 const Core::EventMessage::Intent &utt) const
{
	if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
	const Cosmos::TokenCode *tCode(matchUserIntent(utt,evCap));
	if (!tCode) return;			// No match, nothing to do.
	if (actNGen ? !_segActIds[/*segNum*/1].any() : !_segGenIds[1].any())
		return;					// No input for an actor, or no output for a generator.

	Phoenix::ImaEvent     &iMsg(static_cast<Phoenix::ImaEvent&>(msg));
	Phoenix::CpiEventLink &iLnk(static_cast<Phoenix::CpiEventLink&>(lnk));
	Core::RegisterBus &rbus(iLnk.getInstrInfo().getInstr().getRegisterBusByIndex(1));
	Core::Resource rsrc(iLnk.getInstrInfo().getRsrcId());
	rsrc &= utt.getResource(); // And to instrument resources.
	if ( actNGen && _segActIds[1].any()) 
		msg.addAction(new CPIxBasicUserEvent(*tCode, true,_segActIds[1],_segGenIds[1].first(),
											 rsrc,rbus,utt,iMsg,iLnk,genSyncEnable),true);
	if (!actNGen && _segGenIds[1].any()) 
		msg.addAction(new CPIxBasicUserEvent(*tCode,false,_segGenIds[1],_segActIds[1].first(),
											 rsrc,rbus,utt,iMsg,iLnk,genSyncEnable),false);
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
CPIxBasicUserEvent::CPIxBasicUserEvent(const Cosmos::TokenCode &uId, bool aNg, const Cosmos::BitMask &ids,
									   int otherOfs, const Core::Resource &rsrc, Core::RegisterBus &rbus, 
									   const Core::EventMessage::Intent &utt, ImaEvent &msg, CpiEventLink &lnk, bool gSync):
	CpiBasicUserEvent(uId, aNg, ids, rsrc, rbus, utt, msg, lnk), _otherOfs(otherOfs), genSyncEnable(gSync)
{
}

CPIxBasicUserEvent::~CPIxBasicUserEvent()
{
}

void CPIxBasicUserEvent::setup(Core::HWContext &hwc)
{
	CpiBasicUserEvent::setup(hwc); // Let CPI do the common setup.
	int evId(_aId);
	if (evId < 0) return;

	evId &= 7;					// Mask to id 0-7 value.
	if ((_otherOfs >= 0) && _instrLink.idAllocated(evId + _otherOfs)) {
		std::stringstream detail;
		detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<", type "<<_parMsg.typeName()
			  <<", "<<((_hwEI&GenMask)?"Gen(":"Act(")<<getIntent().getName()<<")";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_instrLink.getInstrInfo().getIndexName()+
					  ".CPIxBasicUserEvent:Setup IO Event setup not allowed."), detail.str());
	}
	else if (_otherOfs >= 0) _instrLink.registerId(evId + _otherOfs);

	using namespace PHX_XADAPTER::SEG1::CPIX; 

	int wdata((_hwEI & ActMask) ? 2 : (genSyncEnable ? 3 : 0));  // enable for actors. instrument driver enables/disables for generators
	wdata |= XSYNCEN_S1_WE;
	wdata <<= (evId*4); // Shift to correct position.

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rbus);
	reg.write(XSYNCEN, wdata);
}

void CPIxBasicUserEvent::release(Core::HWContext &hwc)
{
	int evId(_aId);
	CpiBasicUserEvent::release(hwc); // Let CPI do the common release.
	if (evId < 0) return;

	evId &= 7;
	if (_otherOfs >= 0) _instrLink.releaseId(evId + _otherOfs);

	using namespace PHX_XADAPTER::SEG1::CPIX; 
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rbus);
	reg.write(XSYNCEN, (XSYNCEN_S1_WE<<((evId&7)*4)));
}

//-----------------------------------------------------------------------
