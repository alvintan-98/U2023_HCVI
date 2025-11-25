//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPCPIn.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   WDSP_DIG CPIn Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "WDSPCPIn.h" // 1st include to assure can compile standalone.

#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using LTXC::WDSP_DIG::WDSPCPIn;

namespace {
	class MappedEvCreator : public Phoenix::CPIxBasicUserEvent::ActionCtr {
		//          WDSP-EvLink    XAdapter-EvLink
		typedef std::map<Core::EventLink*, Phoenix::CpiEventLink*> EvMap;
		EvMap _mapIInfo;
	public: 
		MappedEvCreator():
			ActionCtr(Phoenix::CpiBasicUserEvent::ActMask) { }
		~MappedEvCreator() {}
		void createAction(Core::EventMessage &msg, Core::EventLink &lnk, 
						  const Core::EventLink::Capability &evCap, bool actNGen,
						  const Core::EventMessage::Intent &utt) const {
			if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
			const Cosmos::TokenCode *tCode(Phoenix::CpiBasicUserEvent::matchUserIntent(utt,evCap));
			if (!tCode)   return; // No match, nothing to do.
			if (!actNGen) return; // WDSP only has actor.

			Core::Resource rsrc(lnk.getInstrInfo().getRsrcId()); // Get WDSP resources.
			rsrc &= utt.getResource(); // And to instrument resources.
			if (!rsrc.any()) return;

			EvMap::const_iterator mItr(_mapIInfo.find(&lnk));
			if (mItr == _mapIInfo.end()) return; 

			Phoenix::ImaEvent     &iMsg(static_cast<Phoenix::ImaEvent&>(msg));
			Phoenix::CpiEventLink &iLnk(*mItr->second); // EventLink and Registerbus is from the XAdapter slot.
			Core::RegisterBus &rbus(iLnk.getInstrInfo().getInstr().getRegisterBusByIndex(1));
			if ( actNGen && _segActIds[1].any()) 
				msg.addAction(new Phoenix::CPIxBasicUserEvent(*tCode, true,_segActIds[1],_segGenIds[1].first(),
															  rsrc,rbus,utt,iMsg,iLnk,genSyncEnable), true);
		}
		void mapToCpix(Phoenix::CpiEventLink &self, Phoenix::CpiEventLink &cpix) {
			_mapIInfo[&self] = &cpix;
			ActionCtr::registerToLink(self);
		}

	private: // Disallow copies of any kind.
		MappedEvCreator(const MappedEvCreator&);
		MappedEvCreator &operator=(const MappedEvCreator&);
	};
	MappedEvCreator _userEvents;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPCPIn class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPCPIn::WDSPCPIn
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
WDSPCPIn::WDSPCPIn(const Core::InstrumentInfo& info, WDSPPciFE &pciFE):
    CPInModule(info, pciFE.getFabric()),
    _pciFE(pciFE),
	_mappedLink(info, pciFE.getFabric()),
    _slotOwner(0)
{ 
}
WDSPCPIn::~WDSPCPIn()
{ 
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPCPIn::getSlotId
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int WDSPCPIn::getSlotId() const 
{ 
	if (Phoenix::CPInModule::getSlotId() < 0) {
        if (_slotOwner != 0) return _slotOwner->getSlotId();
        return 21; // should never happen, but keep stuff from crashing.
    }
    return Phoenix::CPInModule::getSlotId(); 
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPCPIn::initEvents(int slot)
{ 
	Core::Instrument *xAdpInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	if (xAdpInstr)
		_userEvents.mapToCpix(getEventLink(), static_cast<Phoenix::CpiEventLink&>(xAdpInstr->getBus().getEventLink()));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
WDSPCPIn::MappedEvLink::MappedEvLink(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &instrPci):
	CpiEventLink(iInfo, instrPci, Core::RegisterBus::getNullBus(), Core::RegisterBus::getNullBus())
{
}

WDSPCPIn::MappedEvLink::~MappedEvLink()
{
}

void WDSPCPIn::MappedEvLink::defaultSetup(Core::HWContext&)
{
	clearAllocations();
}
