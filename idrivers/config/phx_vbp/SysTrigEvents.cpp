/*************************************************************************\    
* (c) Copyright 2010-2022 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SysTrigEvents.h" // Assure can compile standalone
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"


using namespace LTXC;
using Phoenix::SysTrigEvents;

//-----------------------------------------------------------------------------
namespace {
	enum { SysTrigAct=0, SysTrigGen=64};
    const Cosmos::KeyToken &_systrig(Cosmos::KeyToken::get("SysTrigEvent", false));

	// The ActionCreator for the DataSequence Sync Event.
	class SysTrigEvAcc : public Core::EventLink::ActionCreator {
	public: 
		SysTrigEvAcc(): ActionCreator("SysTrigAcc") {}
		~SysTrigEvAcc() {}
		void createAction(Core::EventMessage&, Core::EventLink&, 
						  const Core::EventLink::Capability&, bool actNGen,
						  const Core::EventMessage::Intent&) const;
		void applicableResources(Core::Resource&, const Core::InstrumentInfo&,
								 const Core::EventLink::Capability&) const;
		const Cosmos::TokenCode *matchUserIntent(const Core::EventMessage::Intent&,
												 const Core::EventLink::Capability&) const;
	private: // Disallow copies of any kind.
		SysTrigEvAcc(const SysTrigEvAcc&);
		SysTrigEvAcc &operator=(const SysTrigEvAcc&);
	};
	//-----------------------------------------------------
	SysTrigEvAcc _systrigEvAcc; // A static <singleton> object.
}

//-----------------------------------------------------------------------
void SysTrigEvAcc::createAction(Core::EventMessage &msg, Core::EventLink &iLink, 
								const Core::EventLink::Capability &evCap, bool actNGen,
								const Core::EventMessage::Intent &utt) const
{
	if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.

	Core::Resource rsrc(iLink.getInstrInfo().getRsrcId());
	rsrc &= utt.getResource();	// Resource represents loadboard pin.

	if (rsrc.empty())
		return;

	msg.addAction(new Phoenix::SysTrigEvents(actNGen, rsrc, utt,
											   static_cast<Phoenix::ImaEvent&>(msg),
											   static_cast<Phoenix::CpiEventLink&>(iLink)), actNGen);
}

void SysTrigEvAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo,
									   const Core::EventLink::Capability &evCap) const
{
	if (&evCap.getActionCreator() != this) 
		rsrc -= rsrc;			// Set to null resource group.
	else {
		rsrc &= iInfo.getRsrcId();
		if (rsrc.any()) {
			Core::Resource ebus("SYSTRIG");
			if (ebus.hasIntersect(rsrc)) rsrc &= ebus;
			else {
				ebus &= iInfo.getRsrcId();
				rsrc = ebus.getFirstResourceItem();
			}
		}
	}
}


//-----------------------------------------------------------------------
void SysTrigEvents::registerToLink(Phoenix::CpiEventLink &link)
{
	Core::EventLink::CapabilitySet caps;
	Core::EventLink::Capability::AttributeTable atTbl;
	atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor,Generator;")));
	caps.insert(Core::EventLink::Capability(_systrig, atTbl, _systrigEvAcc));
	link.addCapabilities(caps); // Inform the event link of our capabilities.
}

//-----------------------------------------------------------------------
SysTrigEvents::SysTrigEvents(bool actNGen, const Core::Resource &rsrc,
								 const Core::EventMessage::Intent &utt, 
								 Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk):
	Action(utt, rsrc), _instrLink(lnk), _parMsg(msg),
	_evId(rsrc.getFirstResourceItem().getInstrRelativeId()-32)
{
}

SysTrigEvents::~SysTrigEvents()
{
}

int SysTrigEvents::getHwId() const
{
    return _parMsg.getHwId();
}

//-----------------------------------------------------------------------
void SysTrigEvents::configure()
{
    // leave the type unconfigured
}

bool SysTrigEvents::validate(std::ostream &errDetail)
{
    return false;
}

void SysTrigEvents::describeMapping(std::ostream &ostr) const
{
    if (_evId & SysTrigGen)
        ostr << "CPUGen" << (_evId-SysTrigGen);
    else
        ostr << "CPUAct" << (_evId-SysTrigAct);
}

//-----------------------------------------------------------------------
