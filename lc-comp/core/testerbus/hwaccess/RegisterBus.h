#ifndef _CORE_TESTERBUS_REGISTERBUS_H_
#define _CORE_TESTERBUS_REGISTERBUS_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  RegisterBus provides the implementation layer to the system hardware.
 *    The RegisterBus is to be subclassed by the various implementations.
 *
 *    TesterItf                       TesterItf
 *    +Register ----[BusManager]----> +RegisterBus[Implementation]
 *                                     +Simulator(RegMirror/Behavioral)
 *                                     +RealHwDriver
 *
 *    There will typically be three implementations per BusType:
 *      1.  SIM  registerMirrorSimulator, using a simple register data Mirror.
 *      2.  SIM  hwModelSimulator, linking to a hw simulator (verilog/behavioral/...)
 *      3.  REAL hardwareInterface, for real hardware usage.
 *     Item 1 is used in the typical off-line customer environment.
 *     Item 2 is usually only used internally.
 *
 *    For the Phoenix system there is 1 RegisterBus per CPI segment.
 *     This applies to the adapter boards also.
 *    For Diamond it is expected there will be 1 per Instrument.
 *    For ASLx there will be 1 that represents the hsBox for the system.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "testerbus/manager/TesterItf.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/token/Token.h"
#include <map>
#include <iostream>
#include "DmaDataLayout.h"
#include "HwStatus.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/thread_support/AtomicCounter.h"

namespace LTXC
{
	namespace XDB { class RegisterTable; }
	namespace Core {
		typedef Cosmos::ConstBasicArray<DmaScatterData> ConstDmaScatterArray;
		typedef Cosmos::BasicArray<BufferedAccessData> BufferedAccessArray;

		class Resource;
		class ResourceId;
		class Register;
		class SwRegister;
		class DmaAccessBuffer;
		class TransRegisterBus;
		class DataSequencer;

		class RegisterBus : public TesterBus::TesterItf {
			const int _uid;           // System assigned unique ID.
			RegisterBus *_tracedSelf; // System traced version of self, used for logging when enabled.

			typedef std::map<std::string, HwRegisterStatus::Pointer, 
				Cosmos::KeyToken::caseLessStrComp> HwStatusMap;
			HwStatusMap _knownStatusItems;

		public:
			static RegisterBus &getNullBus(); // Returns a null (bit-bucket driver).

			int getUid() const { return _uid; }
			virtual std::string getName(bool fullPath=true) const =0;

			virtual void traceCheck(Register&) {} // Quick tracing check call at Register.setResource / setBus time.

			// Associated Resources this bus is in control of.
			//  Null / 0 indicates no association.
			virtual const ResourceId &getRsrcId() const; // NullRsrc is default.
			virtual const Cosmos::BitMask &getBaseMask() const;
			virtual int getBaseRsrc() const;

			// Convert resource to a series of hwaddr writes in the given Register object.
			virtual void setResource(const Resource&, Register&) =0;

			virtual void write(unsigned int hwaddr, unsigned int) = 0;
			virtual unsigned int read(unsigned int hwaddr) = 0;
			virtual void write64(unsigned int hwaddr, Cosmos::ulong64);
			virtual Cosmos::ulong64 read64(unsigned int hwaddr);

			// Return a dataflow tag.
			virtual HwStatus::TagPtr getTag(unsigned int usDly) =0;

			// Return a registered StatusItem (it is an exception if not known).
			virtual bool statusItemExists(const std::string&) const;
			virtual HwStatus::ItemPtr getStatusItem(const std::string&);
			virtual void getStatusItems(Cosmos::ArrayOfString&) const; // Return list of names.

			// Status items must have atomic / non itrusive register access.  These will be 
			//  used in interupt drivers.  If this is not possible do not register item.
			// The returned item is the resultant object. Which could replace the given object.
			virtual HwStatus::ItemPtr registerStatusItem(HwRegisterStatus::Pointer);

			// Default is to convert these to Read/Writes.
			virtual void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			virtual void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
			virtual void dmaScatter(const ConstDmaScatterArray&); // formatted by scattedAccess methods.
			virtual void dmaAccess (const DmaAccessBuffer&, Cosmos::ArrayOfInt&);

			// Memory-Block Write/Read, uses incrementing address to for each array element.
			virtual void memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt&);
			virtual void memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt&);

			virtual void updateRegTable(const XDB::RegisterTable &);

			// Calculate the HwAddress of the func/rsrc, converting to a SwRegister Exception if needed.
			class RegException {
				RegisterBus *_tracer;
				SwRegister *_swr;
			public:
				RegException(): _tracer(0), _swr(0) {}
				virtual ~RegException();
				SwRegister *operator->() const;
				operator bool() const { return _swr != 0; }
				void setSwReg(SwRegister *sr) { _swr= sr; }
				void markOpen(RegisterBus &tracer);
			private: // Disallow copies of any kind.
				RegException(const RegException&);
				RegException &operator=(const RegException&);
			};
			virtual void tracerMark(const std::string&);
			virtual unsigned int mapToHw(unsigned int funcC, RegException&, Register&, bool vflg);
			virtual std::string determineRegisterName(unsigned int hwaddr);
			virtual const XDB::RegisterTable &getRegisterTable(); // Default is an empty table.

			// To access true HW related bus (non-wrapped).
			//  Should not be used for register access as tracing is lost.
			//  Intented for usage for mode control from CAP style interfaces.
			// ** All non-hwAccess interfaces default to wrapped bus pass-thru.
			virtual const RegisterBus &wrappedBus() const { return *this; }
			virtual RegisterBus       &wrappedBus()       { return *this; }
			RegisterBus &tracedSelf() { return *_tracedSelf; } // Always valid.

			// Used by instrument instantiation to register the instrument specific Bus's
			//  The return is the register object to use, which may be wrapped with a 
			//  shadow/tracer based on the test-program / process startup conditions.
			RegisterBus &registerToBusManager();

			// Our assigned RegBus-ResourceId, filled by ResourceManager for rsrc'd Buses.
			//  Can be assigned a more meaning full "named resource" later on if needed.
			virtual void assignRsrcId(const ResourceId&);

			// Check equivalency of two register busses. For supporting wrapped register busses
			virtual bool isEquivRegBus(const RegisterBus&) const;

			// DataSequencer methods for our bus
			virtual DataSequencer* createDataSequencer();
			virtual int getDataSeqUid();
			virtual unsigned int adjustDataSeqHwAddr(unsigned int);
			virtual void setWrappedBus(Core::RegisterBus *myBus);

			// Used to construct DmaAccess / DmaScatterData table data to match HW needs.
			virtual bool serializeDmaBufferAccess(enum BufferedAccessElemTypes, unsigned int needSize, unsigned int tblSize);
			virtual unsigned int formatDmaBufferAddr(unsigned int); // Insertion to buffer.
			virtual unsigned int extractDmaBufferAddr(unsigned int); // Extraction / emulation from buffer
			virtual void formatScatterData(DmaScatterData&, unsigned int hwAddr, unsigned int val);
			virtual void extractScatterData(const DmaScatterData&, unsigned int &hwAddr, unsigned int &val);
		
		protected:
			friend class TesterBus::BusManager; // Only the BusManager can delete a RegisterBus.

			RegisterBus();
			virtual ~RegisterBus();

			RegisterBus &tracedRef(RegisterBus &bus) { return bus.tracedSelf(); } // Always valid.

		private: // Disallow copying of any type.
			RegisterBus(const RegisterBus&);
			RegisterBus &operator=(const RegisterBus&);

			// Helper for dmaAccess
			void processBufferedAccess(const BufferedAccessArray &buf, int size, Cosmos::ArrayOfInt &rdArr);
		};
	}
}

#endif // _CORE_TESTERBUS_REGISTERBUS_H_
