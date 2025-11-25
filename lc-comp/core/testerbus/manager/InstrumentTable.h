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
 *  InstrumentTable container for the known Tester Instruments.
 *
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <map>
#include <array>
#include <vector>
#include "cosmlib/bitmask/BitMask.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "TesterItf.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {

			class InstrumentTable : public TesterItf {
			public:
				static InstrumentTable &getInstrumentTable();

				typedef std::vector<InstrumentBase*> InstrBaseList;
				int getNumInstruments() const { return _instrList.size(); }
				int getNumInstrTypes()  const { return _instrTypes.size();	}
				const InstrBaseList &getInstruments() const { return _instrList; }
				const InstrBaseList &getInstrTypes()  const { return _instrTypes; }

				void displayConfig(std::ostream &str, 
								   ConfigDisplay::Flags flags = ConfigDisplay::Normal,
								   const std::string &offs = "") const;

				//-----------------------------------------------------------------------
				const Cosmos::BitMask &getAllSlots() const { return _slotMask; }
				Cosmos::BitMask getSlots(const InstrumentBase*) const;
				InstrumentList getInstruments(const Cosmos::BitMask &rsrcList) const;
				Instrument    *getInstrument(int slotId) const;
				InstrumentBase *getInstrBase(int slotId) const;

				//-----------------------------------------------------------------------
				bool printCfgMsg() const { return _printCfgMsg; }
				void disablePrintCfgMsg() { _printCfgMsg = false; }

				//-----------------------------------------------------------------------
				// Clear instrument table contents.
				void clear();

				//-----------------------------------------------------------------------
				void add(int slotId, InstrumentBase *instrObj);
				void assignResources(); // After all config is done, perform resource allocation.

				//-----------------------------------------------------------------------
				// Register/create runtime Drivers for all instruments.
				void registerDrivers();

				//-----------------------------------------------------------------------
				// Helper methods for ResourceManager to set the Instrument ResourceIds.
				//  These fields are only externally updatable by the InstrumentTable object.
				void setInstrTypeRsrcId(InstrumentBase*, const ResourceId&) const;
				void setInstrItemRsrcId(InstrumentBase*, const ResourceId&, const ResourceId &managedId) const;

				//-----------------------------------------------------------------------
				// Helpers to establish instrument info for shadowed instrument types.
				//   A loadboard is a typical shadowed instrument, where a handler is
				//   used to shadow an instrument which can be dynamically deleted / created.
				void setShadowInstrInfo(const InstrumentInfo&, InstrumentBase *shadowInstr);

				// Helpers for tracking labels of slots
				// Example of Labels are "DMD", "PHX", "XSeries"
				// Examples:
				//     <  label  ;  slots  >
				//     <  "DMD"  ; 0       >    
				//     <  "PHX"  ; 0,1,2,23>
				//     <"Xseries"; 1       >
				//     < "GPIB"  ; 23      >    
				//  Descriptions:
				//  - Slot0 is labeled DMD and PHX thus Slot0 contains an adapted Diamond Board ted on Phoenix
				//  - Slot1 is labeled Xseries and PHX thus Slot1 contains an adapted Xseries Board on Phoenix
				//  - Slot2 is labeled PHX thus Slot2 contains a native Phoenix Board
				//  - Slot23 is labeled GPIB and PHX thus Slot23 contains a GPIB instrument on Phoenix
				void setLabel(std::string const &label, Cosmos::BitMask const &slotMask);
				Cosmos::BitMask getLabeledSlots(std::string const &label) const;
				std::string getLabelNames(int slot=-1) const;

			private:
				InstrumentTable();
				~InstrumentTable();

				//---------------------------------------------------------------
				// SlotId / Instrument map.
				typedef std::array<InstrumentBase *, 256> InstrTbl;
				InstrTbl _instrTbl; // The instrument table.

				//---------------------------------------------------------------
				// InstrId / Instrument map.
				typedef std::map<std::string, InstrumentTypeInfo *> ITypeTbl;
				ITypeTbl _iTypeTbl;

				// Label / slotMask map.
				typedef std::map<std::string, Cosmos::BitMask> LabelMap;
				LabelMap _labelMap;

				InstrBaseList   _instrList;
				InstrBaseList   _instrTypes;
				Cosmos::BitMask _slotMask;
				bool            _lockedForUpdate;

				void _removeFromLists(InstrumentBase *instr);
				void _addToLists     (InstrumentBase *instr);
				InstrumentTypeInfo &_setTypeInfo(InstrumentBase *instr);

				//---------------------------------------------------
				// Print configuring msg or not in the new config
				bool _printCfgMsg;

				//---------------------------------------------------
				// Disallow implicitly generated methods.
				InstrumentTable(const InstrumentTable&);
				InstrumentTable &operator=(const InstrumentTable&);
			};
		}
	}
}
