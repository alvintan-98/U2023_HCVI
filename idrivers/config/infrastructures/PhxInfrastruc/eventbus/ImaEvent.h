#ifndef _PHOENIX_IMA_EVENT_MESSAGE_H_
#define _PHOENIX_IMA_EVENT_MESSAGE_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  ImaEvent represents the generic Phoenix extension to the EventMessage:
 *   It adds the Phoenix specific eventType value used in the eventFolder
 *   registration process.
 *
 *   The specialization is provided as part of the Phoenix databus 
 *   so that it is visible to the CpiEventLink. 
 *    
*/
#include "testerbus/eventbus/EventMessage.h"

namespace LTXC
{
	namespace Phoenix {
		class CpiEventLink;

		class ImaEvent : public Core::EventMessage {
		public:
			class Assistant { // Handler assistant.
			protected:
				Assistant() {}
				virtual ~Assistant() {}
			public:
				virtual int getSlotNum(int lnkId) const =0;
				virtual unsigned int getDoneState(int imaId, int doneId) const =0;
			private: // Disallow copies of any kind.
				Assistant(const Assistant&);
				Assistant &operator=(const Assistant&);
			};
		private:
			const Assistant &_handler;
			int _opcType; // Type is determined during allocation.

			const ImaEvent *_dependsOn;

			// Id's are determined at registration time.
			int _assignedId;  // 0 == not defined / not active.
			int _genId; // -1 = not defined

			// Table used for various items based on type.
			//  (EvsLink# matches EvsHandler Rsrc index).
			//  EOpEvent = idTbl[Evslink#]: [] = line 0-7 allocated for slot 
			//  EOpFail  = idTbl[Ima0/1]  : [+0]=F0M0, [+1]=F0M1, [+2]=F1M0, [+3]=F1M1
			//  EOpDone  = idTbl[0]= Ima0 SlotMask, [1] = Ima1 SlotMask
			//  EOpCpuMSync:idTbl[0]= MSync hwId to generate
			std::vector<int> _idTbl;

			// bit-field to contain information communicated by instrument
			int _idAttribute;

			// Accumulation of slots used to determine fail interconnect for CPIq or any
			// CPI that supports more fail busses than the event switch supports (2 global)
			Cosmos::BitMask _slots;

			// Helper to check dependsOn validity
			bool hasInvalidDependsOn(const Core::EventFolder*, const Core::EventFolder&, std::stringstream &err);

			~ImaEvent(); // Only deletable by EventFolder.
		public:
			ImaEvent(Core::EventFolder&, const Cosmos::PooledString&, const Assistant&);

			enum {  // Event coding 
				EOpEvent  = 0, // Types of Phoenix events.
				EOpSync   = 1,
				EOpStart  = 2,
				EOpResume = 3,
				EOpStop   = 4,
				EOpDone   = 5,
				EOpFrame  = 6,
				EOpHwIdIsAssigned=8,// Opcodes below MSync, Assigned ID == HW Id.
				EOpCpuMSync=9,  // Cpu-MasterClock / Moon syncronization command.
				EOpFail   = 16,
				EOpCpuGen = 17,	// Cpu manually generated events.
				EOpCpuPoll= 18,	// Cpu manually polled events. EG. Not-Busy.
				EOpUnalloc= 32
			};

			enum {  // Attribute enum
				EAttrUSeq    = 0, // Micro Seqeuncer attribute
				EAttrUnused  = 1, 
				EAttrInvalid = 32
			};

			int getType() const { return _opcType; }
			const char *typeName(int t=-1) const;
			std::string typeInfo() const;

			// Id's are assigned at registration time.
			int getHwId() const;
			int getAssignedId()  const { return _assignedId; }
			void assignId(int id);  // Id determined with registration.
			
			void addAction(Action*, bool isActor);

			void clearForRebuild(); // Inits type to Undefined.
			void setType(int typ); // First type set sticks.
			bool validateActions(std::ostream&); // Undefined types default to sync.

			void clearLinkIds(int maxNumIds); // 
			void markActive(const CpiEventLink&, bool anyDone=false);

			void setGenId  (const CpiEventLink&, int id); // Last link to set value becomes generator.
			int getGenId() const { return _genId; }

			void setLinkId(int linkIdx, int id); // For EOpEvent type, id = slot# 0-7.
			int getLinkId(int linkIdx) const;

			void setIdAttribute(int bit, bool value); // For instrument to define unique attributes
			bool isIdAttributeSet(int bit) const;

			void setFailGroup(const CpiEventLink&, int grp); // Grp 00,01,10,11 (0-3)
			int getFailMask(const CpiEventLink&, int grp);
			
			const Cosmos::BitMask& getSlots() const { return _slots; }

			bool isDependValid() const; // Checks that event is still registered.
			void dependOn(const EventMessage&); 
			bool isDependent() const; // Checks if we depend on another message.
			const EventMessage &getDependsOn() const;
			void clearDependOn();

			// Display during active (registered) setup.
			void displayActs(std::ostream&, const std::string&) const;
			void displayGens(std::ostream&, const std::string&) const;

		private: // Disallow copies of any kind.
			ImaEvent(const ImaEvent&);
			ImaEvent &operator=(const ImaEvent&);
		};
	}
}
#endif // _PHOENIX_IMA_EVENT_MESSAGE_H_
