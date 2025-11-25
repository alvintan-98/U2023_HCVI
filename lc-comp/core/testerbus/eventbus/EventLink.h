#ifndef _CORE_TESTERBUS_EVENTLINK_H_
#define _CORE_TESTERBUS_EVENTLINK_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  EventLink:  baseclass pure-virtual object.
 *    The EventLink represents the Event capabilities of an instrument.
 *    Each instrument capable of supporting TesterBus::Events is
 *    expected to provide an EventLink providing:
 *    1.  Set of EventLink::Events
 *          Event defines Name & Attributes.
 *            This is mainly used for iterogating support.
 *          * Fail is a in/out signal also.
 *    2.  Method to process an EventFolder::EventList.
 *          For EventMessages referencing this instrument
 *           EventMessage::Action objects are created and appended
 *            to the eventMessage.  Action objects provide:
 *              allocation/routing control of events on the instrument.
 *              provide setupUp, execute, and clearOut the HW while
 *              the EventMessage is active in the system.
*/
#include <map>
#include <iostream>
#include "EventFolder.h"

namespace LTXC
{
	namespace Core {

		class EventLink {
		public:
			EventLink(const InstrumentInfo&);
			virtual ~EventLink();

			const InstrumentInfo &getInstrInfo() const { return _iInfo; }
			//--------------------------------------------------------
			class ActionCreator;
			class Capability {
			public:
				// An attribute string parsed as: "At1=Val1,Val2,Val3;At2=Val1,Val2..."
				typedef std::set<Cosmos::KeyToken::Index, Cosmos::KeyToken::Index::AlphaSort> AttributeSet;
				typedef std::map<Cosmos::KeyToken::Index, AttributeSet, Cosmos::KeyToken::Index::AlphaSort> AttributeMap;
				typedef std::vector<AttributeMap> AttributeTable;
				static AttributeMap parseAtMap(const std::string&, const AttributeMap &rhs=getEmptyAttMap());
				static AttributeMap &mergeMap(AttributeMap &lhs, const AttributeMap &rhs); // Return mod'd map.
				Capability(const Cosmos::Token&, const std::string&,    const ActionCreator&);
				Capability(const Cosmos::Token&, const AttributeTable&, const ActionCreator&);
				Capability(const Capability&);
				~Capability();
				Capability &operator=(const Capability&);
				static const AttributeMap &getEmptyAttMap();
				static const Capability &getNullCapability();
				const Cosmos::KeyToken        &getKey() const { return *_key; }
				const AttributeTable   &getAttributes() const { return  _att; }
				const ActionCreator &getActionCreator() const { return *_acc;  }
				bool operator<(const Capability &rhs) const { return getKey() < rhs.getKey(); }
			private:
				const Cosmos::KeyToken *_key;
				const ActionCreator *_acc;
				AttributeTable _att;
			};
			typedef std::set<Capability> CapabilitySet;
			const CapabilitySet &getCapabilities() const { return _caps; }

			virtual void addCapabilities(const CapabilitySet&);
			virtual void addCapability(const Capability&);
			//---------------------------------------------------------------
			//---------------------------------------------------------------
			// EventMessage to process, may not actually contain references 
			//  to this instrument.  If so this is a noop effect.
			virtual void createActions(EventMessage&);

			//---------------------------------------------------------------
			// Action creator for the event link, to create and attach EventMessage::Action
			//  During allocate actions the resourced messages are given to the associated 
			//  ActionCreator.  This is allowed to be a singleton object (each-type exists 
			//  once) which then may be attached to many Capabilities. So the given
			//  capability is passed along as part of the createAction interface.
			class ActionCreator {
				const std::string _name;
			public:
				ActionCreator(const std::string &s): _name(s) {}
				virtual ~ActionCreator() {}
				virtual const std::string &getName() const { return _name; }
				virtual void createAction(EventMessage&, EventLink&, const Capability&, 
										  bool actNGen, const EventMessage::Intent&) const =0;
				// Masks the passed in Resource to the applicable resources for the given
				//  EventLink/Capability.  Used mainly for capability display purposes.
				virtual void applicableResources(Resource&, const InstrumentInfo&, const Capability&) const =0;
			private: // Disallow copies of any kind.
				ActionCreator(const ActionCreator&);
				ActionCreator &operator=(const ActionCreator&);
			};
			//---------------------------------------------------------------
		private:
			const InstrumentInfo &_iInfo;
			CapabilitySet         _caps;

			// Disallow copies of any kind.
			EventLink(const EventLink&);
			EventLink &operator=(const EventLink&);
		};
	}
}
#endif // _CORE_TESTERBUS_EVENTLINK_H_
