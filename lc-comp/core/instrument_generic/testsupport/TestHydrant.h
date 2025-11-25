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

#include "RegisterObj.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/resource/Resource.h"

namespace LTXC
{
	namespace Core {
		namespace TestSupport {

			//--------------------------------------------------------------
			//--------------------------------------------------------------
			// Helper object for control of a TestHydrant.
			//  On a   TestHydrant represents the address register.
			//  On a LFSR Hydrant represents the control/status register
			//    and computes the next value given a value.
			class BaseHydControlReg {
				mutable Cosmos::AtomicCounter _refCount;
			protected:
				BaseHydControlReg() {}; // Only creatable by sub-class objects.
				virtual ~BaseHydControlReg() {}; // Only deletable by destroy method.
			public:
				void incRefCount() const { _refCount.inc(); }
				void destroy() const     { if (_refCount.dec()) delete this; }
				int  getRefCount() const { return _refCount.get(); }

				virtual bool isLfsr() const { return false; }
				virtual bool isBlkMem() const { return false; }
				virtual unsigned int nextValue(unsigned int val) const { return ~val + 1; }
				virtual bool getErrorStatus(Register&) const { return false; }
				virtual void initForTest(Register&, unsigned int addrOrSeed, bool wFlg) const =0;
				virtual unsigned int maxMemSize()    const =0; // In 32bit words.
				virtual unsigned int minAccessSize() const { return 1; }
				virtual unsigned int getWordAccessCount(Register&, unsigned int startAddr,
														unsigned int writeSize) const { return 0; }

				// For special control register access support.
				virtual bool needsControlledWr(bool dmaReq) const { return false; }
				virtual bool needsControlledRd(bool dmaReq) const { return false; }
				virtual void doControlledWr(Register&, bool dmaReq, const Cosmos::ConstArrayOfInt&) const { }
				virtual void doControlledRd(Register&, bool dmaReq, Cosmos::ArrayOfInt&) const { }

			private: // Disallow copies of any kind.
				BaseHydControlReg(const BaseHydControlReg&);
				BaseHydControlReg &operator=(const BaseHydControlReg&);
			};
			typedef Cosmos::ManagedObjectPointer<BaseHydControlReg> HydControlReg;

			// Test Hydrant:  
			//   Diagnostic baseClass object defining a memory hydrant type 
			//   of interface that can support DMA write/read operations.
			//
			//   A testHydrant is any register which:
			//   1. Can deterministically set a buffer positioning reference.
			//   2. DataPort, where access (Read/Write) advances to the next expect data value.
			//   Optionally read-back the access size (memories only)
			//   ** Class based on the historic BusSmash internal MemData structure.
			//
			//   Is intended to support:
			//     memory (Write/Read) interface. Address / Data, 
			//      where TestControl = Address Reg.
			//     LFSR (prbs) type interface.    Set Seed, Clear Err, Write/Read block data. 
			//      where TestControl = LFSR Status register.

			class TestHydrant { 
				const std::string &_name;
				RegisterObj   _dataReg;
				HydControlReg _ctrlReg;
				RegisterObj   _readReg;

			public:
				TestHydrant(const std::string &name, const RegisterObj &dataReg =RegisterObj::nullReg());
				TestHydrant(const std::string &name, const RegisterObj &dataReg,
							const HydControlReg&, const RegisterObj *readReg=0);
				TestHydrant(const TestHydrant&);
				~TestHydrant();

				// Allows TestHydrant to be used directly as a set/map index object.
				bool operator<(const TestHydrant&) const;

				const std::string &getName() const;
				const std::string &getBusName() const;
				const RegisterObj &writePort() const;  // Write / initialization.
				const RegisterObj &readPort() const;

				// Config info derived from the dataReg RegisterObj.
				const InstrumentTypeInfo &getInstrTypeInfo() const;
				const ResourceId &getRsrcId() const;
				unsigned int getNumRsrcItems(const Resource&) const;
				const ResourceItem &getNextRsrcItem(const Resource&, const ResourceItem&) const;

				bool isLfsr() const;
				const BaseHydControlReg *lfsrControl() const;
				const BaseHydControlReg &getControl() const;
				unsigned int maxMemSize() const; 
				unsigned int minAccessSize() const;
				unsigned int getWordAccessCount(Register&, unsigned int startAddr,
												unsigned int writeSize) const;
				bool getErrorStatus(Register&) const;

				void initForTest(Register&, unsigned int addrOrSeed, bool wFlg) const;

			private: // Disallow copies of any kind.
				TestHydrant &operator=(const TestHydrant&);
			};
			typedef std::set<TestHydrant> HydrantSet;

			//-------------------------------------------------------------------
			//-------------------------------------------------------------------
			// Basic inc and readback address register pointer with a minSize of 1.
			class BasicMemAddrReg : public BaseHydControlReg {
			protected:
				const RegisterObj _addrReg;
				unsigned int _maxSize;
				unsigned int _mskEnable;

				virtual ~BasicMemAddrReg(); // Only deletable by destroy method.
			public:
				BasicMemAddrReg(const RegisterObj&, unsigned int maxSize, unsigned int maskEnable =0);
				void initForTest(Register&, unsigned int, bool) const;
				unsigned int maxMemSize()    const { return _maxSize; }
				unsigned int minAccessSize() const { return 1; }
				unsigned int getWordAccessCount(Register&, unsigned int startAddr,
												unsigned int writeSize) const;
			private: // Disallow copies of any kind.
				BasicMemAddrReg(const BasicMemAddrReg&);
				BasicMemAddrReg &operator=(const BasicMemAddrReg&);
			};

			class MemBlkHydCtrl : public BaseHydControlReg {
			protected:
				int _memSize;
				virtual ~MemBlkHydCtrl() { }		// Only deletable by destroy method.
			public:
				MemBlkHydCtrl(int sz): _memSize(sz) { }
				bool isBlkMem() const { return true; }
				void initForTest(Core::Register &reg, unsigned int addr, bool wflg) const { }
				unsigned int maxMemSize() const { return _memSize; }
				unsigned int getWordAccessCount(Core::Register&, unsigned int, unsigned int wSize) const { 
					return wSize; } // Mem block access has no-way from Hw to determine access size.
			private: // Disallow copies of any kind.
				MemBlkHydCtrl(const MemBlkHydCtrl&);
				MemBlkHydCtrl &operator=(const MemBlkHydCtrl&);
			};
		}
	}
}

