#ifndef _PHOENIX_CPIX_ASSIGNABLE_BIGBUS_H_
#define _PHOENIX_CPIX_ASSIGNABLE_BIGBUS_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Instrument assignable BigBus register wrapper, 
 *   used to take the BigBus register objects OWN'd by the RF32 adapter
 *   and allow them to be assigned to the installed Slot instrument (RF Brick)
 *       where the given register bus name/path refers to the assigned RF brick itself.
 *
*/
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/resource/Resource.h"

namespace LTXC
{
    namespace Phoenix {

		class AssignableBigBus : public Core::RegisterBus {
			RegisterBus &_bigBus;			
			const Core::InstrumentInfo *_instrInfo;  
			
		public:
			AssignableBigBus(Core::RegisterBus&);
			~AssignableBigBus();

			void assignInstr(const Core::InstrumentInfo &iInfo);
			const Core::InstrumentInfo &getInstrInfo() const;
			std::string getName(bool fullPath=true) const;

			// All baseclass interfaces implemented as passthru.

			const Core::ResourceId &getRsrcId() const;
			int getBaseRsrc() const;

			void setResource(const Core::Resource&, Core::Register&);

			void write(unsigned int hwaddr, unsigned int);
			unsigned int read(unsigned int hwaddr);
			void write64(unsigned int hwaddr, Cosmos::ulong64);
			Cosmos::ulong64 read64(unsigned int hwaddr);

			void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
			void dmaScatter(const Core::ConstDmaScatterArray&);
			void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);

			void memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt&);
			void memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt&);

			Core::HwStatus::TagPtr getTag(unsigned int usDly);

			Core::HwStatus::ItemPtr getStatusItem(const std::string&);
			void getStatusItems(Cosmos::ArrayOfString&) const; // Return list of names.
			Core::HwStatus::ItemPtr registerStatusItem(Core::HwRegisterStatus::Pointer);

			void traceCheck(Core::Register&);
			void tracerMark(const std::string&);
			unsigned int mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register&, bool vflg);
			std::string determineRegisterName(unsigned int hwaddr);
			const XDB::RegisterTable &getRegisterTable(); // Default is an empty table.

			const Core::RegisterBus &wrappedBus() const;
			Core::RegisterBus       &wrappedBus();

			void assignRsrcId(const Core::ResourceId&);
			bool isEquivRegBus(const Core::RegisterBus&) const;

			int getDataSeqUid();
			Core::DataSequencer* createDataSequencer();
			unsigned int adjustDataSeqHwAddr(unsigned int);

		private: // Disallow copying of any type.
			AssignableBigBus(const AssignableBigBus&);
			AssignableBigBus &operator=(const AssignableBigBus&);
		};
	}
}

#endif // _PHOENIX_CPIX_ASSIGNABLE_BIGBUS_H_
