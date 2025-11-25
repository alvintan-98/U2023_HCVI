/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "testerbus/hwaccess/Register.h"
#include "cosmlib/string_util/PooledString.h"
#include "testerbus/xdb/RegTypes.h"

namespace LTXC
{
	namespace Core {
		namespace TestSupport {

			//--------------------------------------------------------------
			// Helper object to account for register / resource interation.
			//  Needed for registers that have more than 1 instance per instrument instance,
			//   and/or that do not live on the registerBus that the resourceItem points to.
			class BaseRegRsrcIter {
				mutable Cosmos::AtomicCounter _refCount;
			protected:
				BaseRegRsrcIter() {}; // Only creatable by sub-class objects.
				virtual ~BaseRegRsrcIter() {}; // Only deletable by destroy method.
			public:
				void incRefCount() const { _refCount.inc(); }
				void destroy() const     { if (_refCount.dec()) delete this; }
				int  getRefCount() const { return _refCount.get(); }
				virtual const ResourceItem &getNextItem(const Resource&, const ResourceItem&) const =0;
				virtual void selectBus(Register &reg, const Resource &rsrc) const { reg.setResource(rsrc); }
				virtual const std::string &getBusName() const; // Default is an empty string
				virtual void initForTest(Register&) const {};
				virtual void restoreAfterTest(Register&) const {};
			private: // Disallow copies of any kind.
				BaseRegRsrcIter(const BaseRegRsrcIter&);
				BaseRegRsrcIter &operator=(const BaseRegRsrcIter&);
			};
			typedef Cosmos::ManagedObjectPointer<BaseRegRsrcIter> RegRsrcIter;

			//--------------------------------------------------------------
			// RegisterObj:  
			//  Diagnostic baseClass object defining a Register within an instrument.
			class RegisterObj {
				friend std::ostream &operator<<(std::ostream&, const RegisterObj&);
			public:
				typedef enum { // Register type related to test capabilities.
					DiagOnly   = 0x00001, // Register is for diag read/write testing. Has no functional runtime-impact.
					BasicTest  = 0x00002, // Register can be used for part of basicTest.
					ExtendTest = 0x00004, // Register will be used in extended test.
					HardWired  = 0x00080, // Register is hardwired, may be used in testing process.
					Bits64     = 0x00100, // Register is 64 bit.
					DoNotTest  = 0x2f600, // Following types are not used for the standard regTest.
					WriteOnly  = 0x00200, // Register is writeOnly
					ReadOnly   = 0x00400, // Register is readOnly
					AddrPointer= 0x01000, // Register is a memHydrant address/pointer related register.
					MemoryPort = 0x02000, // Register is a memHydrant dataPort related register.
					FEffected  = 0x04000, // Register is a functional related register, ie. status.
					RelayCtrl  = 0x08000, // Register is a relay control register.
					NoWireOrRd = 0x10000, // Register does not support wire-or reads.
					WrErrSync  = 0x20000, // Write register/mask value for generic Error sync condition.
					InvertRd   = 0x40000, // Register read data is invert of write data.
					Undefined  = 0
				} TypeFlags;

				RegisterObj(const std::string &modName, unsigned int searchAddr, const RegRsrcIter &rItr=0);
				RegisterObj(const InstrumentTypeInfo&, const std::string &modName, 
							Cosmos::ulong64 msk, int typeFlgs, const XDB::RegisterInfo &testReg, 
							const XDB::RegisterInfo *partnerReg=0, const RegRsrcIter &rItr=0);
				RegisterObj(const RegisterObj&);
				~RegisterObj();

				static const RegisterObj &nullReg();

				// Allows RegObject to be used directly as a set/map index object.
				bool operator<(const RegisterObj&) const;

				//  Default without a RegRsrcIter is 1 per slot.
				const ResourceItem &getNextRsrcItem(const Resource&, const ResourceItem&) const;
				unsigned int getNumRsrcItems(const Resource &rsrc) const;

				const InstrumentTypeInfo &getInstrTypeInfo() const { return _tInfo; }
				const ResourceId   &getRsrcId() const; // Obtained from _tInfo.
				TypeFlags        getTypeFlags() const;
				const std::string &getBusName() const; // Default is an empty string
				const std::string &getModName() const;
				const std::string    &getName() const;
				Cosmos::ulong64       getMask() const;
				unsigned int          getAddr() const;
				bool               hasPartner() const;
				unsigned int   getPartnerAddr() const;

				// Determined from mask value given in construction.
				unsigned int getNibbles() const { return _nibbles; } 

				//---------------------------------------------
				// Establish bus for the given rsrc selecion.
				void selectBus(Register&, const Core::Resource&) const;
				// Following routines all operate on reg object is pointing to the bus/rsrc.
				// Data write/read using 32/64 bit access.
				void dataWrite (Register&, Cosmos::ulong64 data) const;
				Cosmos::ulong64 dataRead(Register&) const;
				// Passed to regrsrc object for any special setup needed for testing
				//  done at beginning / end of test process.  NOT PER ACCESS.
				void initForTest(Register&) const;
				void restoreAfterTest(Register&) const;
				//---------------------------------------------

			private:
				Cosmos::ulong64          _mask;
				unsigned int             _nibbles; // number of nibbles for display
				unsigned int             _addr;    // Fast access address (also for searching).
				TypeFlags                _typeFlags;
				const InstrumentTypeInfo &_tInfo;
				const std::string        &_modName;
				const XDB::RegisterInfo  &_regInfo;

				// For highest bus/data interaction test-converage, 
				//  each register should define a paired register.
				const XDB::RegisterInfo *_partnerReg; // 0 == no partner.
				RegRsrcIter  _rsrcItr;

				//Disallow assignment operations.
				RegisterObj &operator=(const RegisterObj&);
			};
			typedef std::set<RegisterObj> RegisterSet;

			//-------------------------------------------------------------------
			// Basic per-instrument / per-module RegRsrcIter providing the common 
			//  register resource iteration across modules of the instrument,
			//  using the given Module name list and iteration type.
			class ModuleRegRsrcIter : public BaseRegRsrcIter {
				~ModuleRegRsrcIter() {}; // Only deletable by destroy method.
			public:
				typedef enum {
					ByModule = 0x0,   // One Per module.
					FullSet = 0x01, // One per each module resource.
					By2     = 0x02, // Assumes 0,1  select 0;  2,3  select 2; ...
					By4     = 0x04, // Assumes 0-3  select 0;  4-7  select 4; ...
					By8     = 0x08, // Assumes 0-7  select 0;  8-15 select 8; ...
					By16    = 0x10, // Assumes 0-15 select 0; 16-31 select 8; ...
					ByN     = 0xff  // User supplies N in bits 0-7.
				} IterCount;
				typedef std::vector<std::string> ModList; // List of module names.
				ModuleRegRsrcIter(const InstrumentTypeInfo&, IterCount, const ModList&);
				ModuleRegRsrcIter(const InstrumentTypeInfo&, IterCount, const std::string&);
				const ResourceItem &getNextItem(const Resource&, const ResourceItem&) const;
			private:
				const InstrumentTypeInfo &_tInfo;
				IterCount _iCount;
				ModList _modList;

				// Disallow copies of any kind.
				ModuleRegRsrcIter(const ModuleRegRsrcIter&);
				ModuleRegRsrcIter &operator=(const ModuleRegRsrcIter&);
			};

			// Takes a Module Relative BitMask for the rsrc iteration.
			class ModMaskRegRsrcIter : public BaseRegRsrcIter {
				~ModMaskRegRsrcIter() {}; // Only deletable by destroy method.
				void _procMods(const std::string&);
			public:
				typedef std::vector<std::string> ModList; // List of module names.
				ModMaskRegRsrcIter(const InstrumentTypeInfo&, const Cosmos::BitMask&, const ModList&);
				ModMaskRegRsrcIter(const InstrumentTypeInfo&, const Cosmos::BitMask&, const std::string&);
				ModMaskRegRsrcIter(const InstrumentTypeInfo&, const char*, const ModList&);
				ModMaskRegRsrcIter(const InstrumentTypeInfo&, const char*, const std::string&);
				const ResourceItem &getNextItem(const Resource&, const ResourceItem&) const;
			private:
				const InstrumentTypeInfo &_tInfo;
				const Cosmos::BitMask _refMask;
				ModList _modList;

				// Disallow copies of any kind.
				ModMaskRegRsrcIter(const ModMaskRegRsrcIter&);
				ModMaskRegRsrcIter &operator=(const ModMaskRegRsrcIter&);
			};

			// Per-instrument / regBus Global only selection.
			//  Resource iteration provides instrument selection.
			class BusInstrIter : public BaseRegRsrcIter {
				~BusInstrIter() {}; // Only deletable by destroy method.
			public:
				BusInstrIter(const InstrumentTypeInfo&, const std::string &busName);
				const ResourceItem &getNextItem(const Resource&, const ResourceItem&) const;
				void selectBus(Register &reg, const Resource &rsrc) const;
				const std::string &getBusName() const { return _busName; }
			private:
				const InstrumentTypeInfo &_tInfo;
				const std::string _busName;

				// Disallow copies of any kind.
				BusInstrIter(const BusInstrIter&);
				BusInstrIter &operator=(const BusInstrIter&);
			};
		}
	}
}
