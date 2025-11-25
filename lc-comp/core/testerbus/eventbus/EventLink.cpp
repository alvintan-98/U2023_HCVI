/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "EventLink.h" // Assure can build standalone.

using namespace LTXC;
using Core::EventLink;

//-----------------------------------------------------------------------
namespace {
	class NoopActCtr : public EventLink::ActionCreator {
	public:
		NoopActCtr(): ActionCreator("NoopCreator") {}
		~NoopActCtr() {}
		void createAction(Core::EventMessage&, Core::EventLink&, 
						  const Core::EventLink::Capability&, bool, 
						  const Core::EventMessage::Intent&) const {}
		void applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo, 
								 const Core::EventLink::Capability &evCap) const {
			if (&evCap.getActionCreator() != this) 
				rsrc -= rsrc;			// Set to null resource group.
			else 
				rsrc &= iInfo.getRsrcId();
		}
	private: // Disallow copies of any kind.
		NoopActCtr(const NoopActCtr&);
		NoopActCtr &operator=(const NoopActCtr&);
	};
	NoopActCtr _noopAcc;
	EventLink::Capability::AttributeMap _emptyAttMap;
	EventLink::Capability _nullCapability("", "", _noopAcc);
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
const EventLink::Capability::AttributeMap &EventLink::Capability::getEmptyAttMap()
{
	return _emptyAttMap;
}

EventLink::Capability::AttributeMap &EventLink::Capability::mergeMap(EventLink::Capability::AttributeMap &lhs, 
																	 const EventLink::Capability::AttributeMap &rhs)
{
	if ((&lhs != &rhs) && !rhs.empty())
		for(AttributeMap::const_iterator itr(rhs.begin()), etr(rhs.end()); itr != etr; ++itr)
			lhs[itr->first].insert(itr->second.begin(), itr->second.end());

	return lhs;
}

EventLink::Capability::AttributeMap EventLink::Capability::parseAtMap(const std::string &str, 
																	  const EventLink::Capability::AttributeMap &toMrg)
{
	AttributeMap amap;
	for(unsigned int i(0); i < str.length(); ) {
		bool err(false);
		size_t t(str.find("=",i));
		size_t v(str.find(";",i));
		if (v == str.npos) v = str.length();
		if ((t > v) || (t == str.npos))
			t = v; // Handle simple tokens as standalone attributes.
		if (t>i) {
			const Cosmos::KeyToken &key(Cosmos::KeyToken::get(str.substr(i,t-i).c_str(),false));
			amap[key];  		// insert attribute into table.
			i = t+1;			// Point to values.
			if (v>i) {
				std::string vals(str.substr(i,v-i));
				for(Cosmos::TokenParser tpar(vals.c_str(),","); !tpar.atEnd(); tpar.next())
					amap[key].insert(Cosmos::KeyToken::get(tpar,false));
				i = v+1;		// Point to next token.

				if (!amap[key].size()) err=true;
			}
		}
		else err=true;
		if (err) {
			std::stringstream detail;
			detail<<"String:"<<str;
			COSMOS_THROW(Cosmos::RuntimeError, 
						 "EventLink::Capability::parseAtMap parse error", detail.str());
		}
	}
	return mergeMap(amap, toMrg);
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
EventLink::Capability::Capability(const Cosmos::Token &n, const std::string &str,
								  const Core::EventLink::ActionCreator &acc):
	_key(&Cosmos::KeyToken::get(n,false)), _acc(&acc)
{
	_att.push_back(parseAtMap(str));
}

EventLink::Capability::Capability(const Cosmos::Token &n, 
								  const EventLink::Capability::AttributeTable &tbl,
								  const Core::EventLink::ActionCreator &acc):
	_key(&Cosmos::KeyToken::get(n,false)), _acc(&acc), _att(tbl)
{
}

EventLink::Capability::Capability(const EventLink::Capability &rhs):
	_key(rhs._key), _acc(rhs._acc), _att(rhs._att)
{
}

EventLink::Capability &EventLink::Capability::operator=(const EventLink::Capability &rhs)
{
	if (this != &rhs) {
		_key = rhs._key;
		_acc = rhs._acc;
		_att = rhs._att;
	}
	return *this;
}

EventLink::Capability::~Capability()
{
}

const EventLink::Capability &EventLink::Capability::getNullCapability()
{
	return _nullCapability;
}

//-----------------------------------------------------------------------
EventLink::EventLink(const Core::InstrumentInfo &i):
	_iInfo(i) 
{
}

EventLink::~EventLink()
{
}

void EventLink::addCapabilities(const EventLink::CapabilitySet &ncaps)
{
	for(CapabilitySet::const_iterator itr(ncaps.begin()), eitr(ncaps.end()); itr != eitr; ++itr)
		_caps.insert(*itr);
}

void EventLink::addCapability(const EventLink::Capability &cap)
{
	_caps.insert(cap);
}

void EventLink::createActions(Core::EventMessage &msg)
{
	const Core::ResourceId &instrRId(getInstrInfo().getRsrcId());

	// For ActorEvents, match to the slot, then have actionCreator add actions.
	const Core::EventMessage::IntentList &aList(msg.getActionIntent());
	for(unsigned int i(0); i < aList.size(); ++i) 
		if (aList[i]->getResource().hasIntersect(instrRId))
			for(CapabilitySet::const_iterator cItr(_caps.begin()), 
					eItr(_caps.end()); cItr != eItr; ++cItr)
				cItr->getActionCreator().createAction(msg, *this, *cItr, true, *aList[i]);

	// For GenerationEvents, match to the slot, then have actionCreator add actions.
	const Core::EventMessage::IntentList &gList(msg.getGenerationIntent());
	for(unsigned int i(0); i < gList.size(); ++i) 
		if (gList[i]->getResource().hasIntersect(instrRId))
			for(CapabilitySet::const_iterator cItr(_caps.begin()), 
					eItr(_caps.end()); cItr != eItr; ++cItr)
				cItr->getActionCreator().createAction(msg, *this, *cItr, false, *gList[i]);
}

//-----------------------------------------------------------------------
