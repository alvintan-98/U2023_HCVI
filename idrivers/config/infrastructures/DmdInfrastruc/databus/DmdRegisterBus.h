#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  DmdRegisterBus
 *
*/
#include "DmdPciDevice.h"
#include "DmdSimRegMapper.h"

namespace LTXC
{
	namespace Diamond {

		class DmdRegisterBus : public Core::RegisterBus {
		protected:
			Diamond::DmdPciDevice *_dmdPci;
			const Core::ResourceId *_rsrcId;
			Core::RegisterBus *_plxBus;
			void *_memMap;
			int _addrMask;
			unsigned int _tagRegAddr;

			// Register info: Table of known registers on the segment.
			const XDB::RegisterTable *_regTbl;
			
		public:
			// DMD registers can use up to 16 Mbyte address space.
			enum { FuncMask = 0x00FFFFFC }; // The two LSB's are always zero.

			DmdRegisterBus(Core::PciDevice&, unsigned int tagRegAddr = 0);
			virtual ~DmdRegisterBus();


			virtual bool dmaEnabled(bool rdMode) const;
			virtual void establishPlxBus(Core::RegisterBus&);

			std::string getName(bool fullPath=true) const;
			int getBaseRsrc() const;
			const Core::ResourceId &getRsrcId() const;
			void assignRsrcId(const Core::ResourceId&);

			virtual void setResource(const Core::Resource&, Core::Register&);
			virtual void write  (unsigned int hwaddr, unsigned int value);
			virtual unsigned int read(unsigned int hwaddr);

			// DmdDriver using Plx9656 Dma capabilities.
			virtual void dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			virtual void dmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt&);
			virtual void memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt&);
			virtual void memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt&);

			// No direct HW support.  Let baseclass emulate to read/write.
			//void write64(unsigned int hwaddr, Cosmos::ulong64);
			//volatile Cosmos::ulong64 read64(unsigned int hwaddr);
			//void dmaScatter(const Core::ConstDmaScatterArray&);
			//void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);

			Core::HwStatus::TagPtr getTag(unsigned int usDly);
			virtual unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);

			void updateRegTable(const XDB::RegisterTable &);
			const XDB::RegisterTable &getRegisterTable();
			std::string determineRegisterName(unsigned int hwaddr);

			//-----------------------------------------------------------------
			//-----------------------------------------------------------------
			class RegStarter {
				DmdRegisterBus *_baseBus;
				Core::RegisterBus &_dmdBus; // The register bus returned, possibly shadowed.
			public:
				RegStarter(Core::PciDevice&, DmdSimRegMapper&, unsigned int tagRegAddr = 0); // SimMapper not used in real mode.
				~RegStarter();

				Core::RegisterBus &getBus() { return _dmdBus; }

			private:
				RegStarter(const RegStarter&);
				RegStarter &operator=(const RegStarter&);
			};
			//-----------------------------------------------------------------

		private: // Disallow copying of any type.
			DmdRegisterBus(const DmdRegisterBus&);
			DmdRegisterBus &operator=(const DmdRegisterBus&);
		};
	}
}
