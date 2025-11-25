/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 *
 * InstrumentInfo is designed to contain all top-level information of an
 *  instrument in a *LOW* cohesion manner to eliminate cross dependency issues.
 * 
 *  It contains basic slot/register information, for direct accessing of 
 *  slot/instrument information.  Most instrument configuration objects 
 *  const-reference this when they need to directly access the instrument.
 *
 *  As a referenced object InstrumentInfo is only dependent on CosmLib.
 *
 *****************************************************************************
 *  Users of this object are required to include the appropriate include
 *   to access any of the objects obtained from these interfaces.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <map>
#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include "cosmlib/token/TokenTree.h"
#include "InstrumentId.h"
#include <string>

namespace LTXC
{
	namespace Core {

		namespace ConfigDisplay {
			typedef enum {
				DispNone = 0, 
				Id   = 0x01, Config= 0x02, Errors= 0x04,
				BusSM= 0x10, Mods=   0x20, Fpgas=  0x40, Extra= 0x80, 
				Name= 0x100,  Raw= 0x0800,
				Normal= 0x7f, AllInfo= 0x1ff, ExtraRaw= 0x0880,
				ModeMask= 0x00FF, FlagMask= 0xF000,
				InXml=0x8000
			} Flags;
		}
		namespace TesterBus {
			class InstrumentTable;
		}

		class Instrument;
		class InstrumentBase;
		class InstrumentId;
		class InstrumentPogoMap;
		class ItaFactory;

		class ResourceId;
		typedef std::vector<Instrument *> InstrumentList;
        typedef std::map<std::string, std::set<std::string> > AttributeMap;

		//-------------------------------------------------------------------------
		//-------------------------------------------------------------------------
		class InstrumentTypeInfo {
			const int         _typeId; // System assign typeId.
			const std::string _typeName;
			const std::string _className;
			const std::string _factoryName;
			const std::string _installDir;

			InstrumentList    _instrList;
			Cosmos::BitMask   _slotList;
			const ResourceId *_rsrcId; // All resources for this InstrType.

			typedef Cosmos::TokenTree<ItaFactory> FactoryTree;
			FactoryTree _factoryTree;

			// The instrumentTable can call the private setRsrcId(), and addInstr methods.
			friend class TesterBus::InstrumentTable; 
			void setRsrcId(const ResourceId &typeId);
			int  addInstr(int slotId, Instrument *instr);

		public:
			InstrumentTypeInfo(const std::string &typeName,
							   const std::string &className,
							   const std::string &factoryName,
							   const std::string &installDir);
			~InstrumentTypeInfo();

			static const InstrumentTypeInfo &getNullInfo();

			int                     getTypeId() const { return _typeId; }
			const std::string    &getTypeName() const { return _typeName; }
			const std::string   &getClassName() const { return _className; }
			const std::string &getFactoryName() const { return _factoryName; }
			const std::string  &getInstallDir() const { return _installDir; }

			const Cosmos::BitMask       &getSlotList() const { return _slotList; }
			const InstrumentList  &getInstrumentList() const { return _instrList; }

			// Return RsrcId for all resources on this instrument type.
			//  Will issue an exception if called prior to SystemConfig initialization.
			const ResourceId &getInstrRsrcId() const;

			//------------------------------------------------------
			// Ita registered drivers for this instrument type.
			//  Add will issue an exception if Factory name is over/reloaded.
			void addFactory(ItaFactory&);
			//  Get will issue an exception if the named item does not exist.
			ItaFactory  &getFactory(const Cosmos::Token&) const;
			//  Find will return a null pointer if the named item does not exist.
			ItaFactory *findFactory(const Cosmos::Token&) const;
			void getFactoryList(std::vector<std::string>&) const;
			bool factoriesInstantiated() const;
			//------------------------------------------------------

			void displayConfig(std::ostream &str) const;

		private: // Disallow copies of any kind.
			InstrumentTypeInfo(const InstrumentTypeInfo&);
			InstrumentTypeInfo &operator=(const InstrumentTypeInfo&);
		};

		//-------------------------------------------------------------------------
		//-------------------------------------------------------------------------
		class InstrumentInfo {
			// Helper function for printing.
			friend std::ostream &operator<<(std::ostream &str, const InstrumentInfo &rhs);

			const int _itemId;	// System assigned itemId.

			// The Instrument updates the name, transitionMap, rsrcList, atMap, and itself reference.
			friend class Instrument;
			InstrumentId        _instrId;
			std::string         _name;
			std::string         _uniqueId;
			std::string         _indexName;
			InstrumentBase     *_parent;
			InstrumentPogoMap  *_pogoMap;
			Cosmos::BitMask     _rsrcList; // The system assigned resources.

			// The instrumentTable updates the slot/rsrc/rsrcId and typeInfo fields.
			InstrumentTypeInfo *_typeInfo;
			const   ResourceId *_rsrcId; // All resources for this Instr instance (slot), includes slot#.
			const   ResourceId *_managedId; // All user managed resources for this Instr instance.
			int                 _baseRsrc;
			int            _instanceIndex; // Index of self in type. typeInfo().instrList[_instanceIndex] == this->instr.
			int                 _slotId; // System assign slotId (itemId).

			AttributeMap   _atMap; // Instrument level attributes.

			// The instrumentTable can call the private setBaseAddr(), setRsrcId(), and addInstr methods.
			friend class TesterBus::InstrumentTable; 
			void setTypeInfo(InstrumentTypeInfo *tInfo);
			void setSlotId  (int sNum);
			void setBaseRsrc(int rNum);
			void setInstanceIndex(int idx);
			void setRsrcId(const ResourceId &rsrcId, const ResourceId &managedId);
			void addAttributes(const AttributeMap&);

		public:
			InstrumentInfo(InstrumentTypeInfo *tInfo=0);
			~InstrumentInfo();

			static const InstrumentInfo &getNullInfo();

			const Cosmos::BitMask &getRsrcList() const;
			const InstrumentId          &getId() const;
			const std::string         &getName() const;
			const std::string         &getVRev() const;
			const std::string     &getUniqueId() const;

			const std::string    &getIndexName() const; // Slot0 / Port0 / RFGen0 / ...
			std::string            getPathName() const; // <partName>:<indexName>

			//ITA::InstrFactory &getFactory(const char *name) const { return _typeInfo->getFactory(name); }

			const InstrumentTypeInfo &getTypeInfo() const;
			InstrumentBase          &getInstrBase() const;
			Instrument                  &getInstr() const;
			const InstrumentPogoMap   &getPogoMap() const;

			InstrumentTypeInfo &accessTypeInfo();

			const std::set<std::string> &getAttribute(const std::string &token) const;
			virtual bool testAttribute(const std::string &token, const std::string &value) const {
				return (getAttribute(token).count(value) != 0); }

			int getInstanceIndex() const; // Index of self in InstrumentTypeInfo.
			int getInstrTypeId() const;
			int getInstrItemId() const;
			int      getSlotId() const;
			int    getBaseRsrc() const;

			// Return RsrcId for all resources on this slot/instrument instance, includes slot#.
			//  Will issue an exception if called prior to SystemConfig initialization.
			const ResourceId     &getRsrcId() const;

			// Return ManagedResources for this slot/instrument instance.
			//  This matches the instrument->getRsrcList definition of its managed resources.
			const ResourceId &getManagedResources() const;

			// Special instanciation:: Intended for board detection and test-case usage only.
			InstrumentInfo(int slot, int baseRsrc, InstrumentTypeInfo *tInfo=0);

		private: // Disallow copies of any kind.
			InstrumentInfo(const InstrumentInfo&);
			InstrumentInfo &operator=(const InstrumentInfo&);
		};
	}
}

