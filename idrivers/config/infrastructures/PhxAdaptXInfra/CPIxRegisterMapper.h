#ifndef _PHOENIX_CPIX_REG_MAPPER_H_
#define _PHOENIX_CPIX_REG_MAPPER_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * CPIx register bus mapper.
 *   It contains the mapping interfaces to the Xseries Huge / Big RegisterBus objects.
 *   The registerBus objects are implmented thru the raw Seg1 registerBus.
 *   Allowing the Big/Huge bus to be shadowed independently for proper datalogging.
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"

namespace LTXC
{
    namespace Phoenix {

		class CPIxRegisterMapper { 
		public:
			typedef enum { Generic= 3, // Generic = Cable & HSIO for StandaloneAdapter any Read/Write.
						   BigOnly=0, CableMode=1, HSIOHuge=2, FXHuge=4, 
						   CPIxp=8  // CPIxp = StepBus/Event IO changes. Could support Huge, but no Cable.
			} StrapMode;

			class Remapper : public Core::RegisterBus {

				CPIxRegisterMapper *_parent;
				CpiRegBus *_baseSeg;

				const XDB::RegisterTable *_regTbl;
				const Core::ResourceId *_rsrcId; // Assigned rsrcId.
				typedef std::map<unsigned int, Core::SwRegister*> SwRegMap;
				SwRegMap _swRegTable;

			protected:
				Cosmos::BitMask _baseMsk; // Our supported resource mask.

				Remapper();
				virtual ~Remapper();

				CPIxRegisterMapper &parent() const { return *_parent; }
				CpiRegBus &cpiSegBus() const { return *_baseSeg; }

			public:
				void setParent(CPIxRegisterMapper&, CpiRegBus&);

				int getBaseRsrc() const;
				const Core::ResourceId &getRsrcId() const; // NullRsrc is default.
				const Cosmos::BitMask &getBaseMask() const;

				void setResource(const Core::Resource&, Core::Register&);
				// Basic re-direction interfaces to segBus.
				void write(unsigned int hwaddr, unsigned int);
				void write64(unsigned int hwaddr, Cosmos::ulong64);
				unsigned int read(unsigned int hwaddr);
				Cosmos::ulong64 read64(unsigned int hwaddr);
				void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
				void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
				void dmaScatter(const Core::ConstDmaScatterArray&);
				void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);
				void memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt&);
				void memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt&);

				const XDB::RegisterTable &getRegisterTable();
				void updateRegTable(const XDB::RegisterTable &);

				// Special handling via Seg1 functionality.
				Core::HwStatus::TagPtr getTag(unsigned int usDly);
				bool statusItemExists(const std::string&) const;
				Core::HwStatus::ItemPtr getStatusItem(const std::string&);
				void getStatusItems(Cosmos::ArrayOfString&) const;
				//Core::HwStatus::ItemPtr registerStatusItem(Core::HwRegisterStatus::Pointer);

				// Special director handling.
				virtual void assignRsrcId(const Core::ResourceId&);
				void tracerMark(const std::string&);
				void setupBusInfo(const Cosmos::BitMask&);
				bool isEquivRegBus(const Core::RegisterBus&) const;

				// Data sequencer methods
				Core::DataSequencer* createDataSequencer();
				int getDataSeqUid();
				unsigned int adjustDataSeqHwAddr(unsigned int);

				// Used to construct DmaScatterData table data to match HW needs.
				void formatScatterData(Core::DmaScatterData&, unsigned int hwAddr, unsigned int val);
				void extractScatterData(const Core::DmaScatterData&, unsigned int &hwAddr, unsigned int &val);

			private: // Disallow copying of any type.
				Remapper(const Remapper&);
				Remapper &operator=(const Remapper&);
			};

			class BigRemapper : public Remapper {
				bool _bus2;
			protected:
				void clearBurstError();
				void burstRead(Core::DmaAccessBuffer&, unsigned int hwaddr, Cosmos::ArrayOfInt&);
			public:
				unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);
				std::string determineRegisterName(unsigned int hwaddr);
				std::string getName(bool fullPath=true) const;
				BigRemapper(bool bus2=false);
				virtual ~BigRemapper();
			private: // Disallow copying of any type.
				BigRemapper(const BigRemapper&);
				BigRemapper &operator=(const BigRemapper&);
			};

			class HugeRemapper : public Remapper {
			public:
				unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);
				void setResource(const Core::Resource&, Core::Register&);
				void assignRsrcId(const Core::ResourceId&);
				HugeRemapper();
				virtual ~HugeRemapper();
				std::string getName(bool fullPath=true) const;
				std::string determineRegisterName(unsigned int hwaddr);
			private: // Disallow copying of any type.
				HugeRemapper(const HugeRemapper&);
				HugeRemapper &operator=(const HugeRemapper&);
			};

			CPIxRegisterMapper(CpiRegBus &seg1, InstrumentPciFabric&, StrapMode mode, BigRemapper *spclBus=0);
			virtual ~CPIxRegisterMapper();

			bool hasBus2()    const { return (_mode & CableMode); }
			bool hasHugeBus() const { return (_mode & (HSIOHuge | FXHuge)); }

			Core::RegisterBus &getHugeBus();
			Core::RegisterBus &getBigBus(bool);

			const Cosmos::BitMask &getBigMask(bool) const;
			const Cosmos::BitMask &getHugeMask() const;

			bool validateStrapping(Core::Register&); // Read strapping mode and verify matches requested mode.

			void updateRegTbl(const XDB::RegisterTable &regs, bool hugebus2);

			// Assign resource mask to associated registerBus's.
			void setBigMask(const Cosmos::BitMask&, bool);
			void setHugeMask(const Cosmos::BitMask&);

		private:
			InstrumentPciFabric &_instrPci;
			CpiRegBus   &_seg1;
			int          _mode;
			BigRemapper  _lclBus1;
			BigRemapper &_bigBus1; // Bus1 to use, valid in all modes.
			BigRemapper  _bigBus2; // Valid in Mode 1
			HugeRemapper _hugeBus; // Valid in Mode 2/3

			// Disallow copying of any type.
			CPIxRegisterMapper(const CPIxRegisterMapper&);
			CPIxRegisterMapper &operator=(const CPIxRegisterMapper&);
		};
    }
}
#endif //_PHOENIX_CPIX_REG_MAPPER_H_
