#ifndef _PHOENIX_DMD_REGISTERDIRECTOR_H_
#define _PHOENIX_DMD_REGISTERDIRECTOR_H_
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * CPId Register director to the Diamond TesterBus::RegisterBus object.
 * ** This is the object all DMD::Instrument register transactions pass thru.
 *
 *   For Diamond instruments, this object is the registered RegisterBus 
 *   object ** which should not be shadowed for tracing / etc **. 
 *   This object intercepts register reads / writes and directs them
 *   to the underlying Diamond RegisterBus object (writes / DMA) or the 
 *   CPId readAssist mechanism provided via the CPId Seg1 RegisterBus.
 *  
 *   Required for when we want to capture the Diamond Instrument register writes for Data Sequencer.
 *   See http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/Software/PhoenixOfUnison.ppt
 *   Slide:  Core::TesterBus - Overall HW interface
 *
 *   Per Charles Ko: the Register access is in class CSCCDeviceDriver
 *   /vobs/dmd/system/src/device/CDeviceDriver.cpp
 *
 *   For ReadAssist re-mapping if / when nessesary.
 *   See http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/Architecture./Read_Assist_minutes_2010-07-19.doc
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/DmdInfrastruc/databus/DmdSimRegMapper.h"

namespace LTXC
{
    namespace Phoenix {

		class DmdRegisterDirector : public Core::RegisterBus {
		protected:
			Core::PciDevice &_pciDev; // Plx9656 device
			void *_memMap; // Bar2 mapped DMD instrument space.
			int _addrMask;

			Cosmos::AtomicCounter _pioWrCount; // Write counter.

			const XDB::RegisterTable *_regTbl; // Dmd known registers.
			const Core::ResourceId *_rsrcId; // Assigned rsrcId.

			Core::RegisterBus *_baseSeg;  // For poller and data sequencer access.

		public:
			DmdRegisterDirector(Core::PciDevice&);
			virtual ~DmdRegisterDirector();

			bool dmaEnabled(bool rdMode) const;
			virtual void establishSegBus(Phoenix::CpiRegBus&);
			std::string getName(bool fullPath=true) const;

			static const std::string &rootName();

			int getBaseRsrc() const;
			const Core::ResourceId &getRsrcId() const;
			void assignRsrcId(const Core::ResourceId&);

			void setResource(const Core::Resource&, Core::Register&);

			// Direct mapped interfaces to Bar2 space.
			void write(unsigned int hwaddr, unsigned int);
			void write64(unsigned int hwaddr, Cosmos::ulong64);
			// Direct mapped Bar2 space, or uses Phx-DmdDriver for Seg1 ReadAssist.
			unsigned int read(unsigned int hwaddr);
			Cosmos::ulong64 read64(unsigned int hwaddr);

			// Phx-DmdDriver using Plx9656 Dma capabilities.
			void dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			void dmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt&);
			void memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt&);
			void memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt&);

			// Re-directed through CPId, using formatScatterData method.
			void dmaScatter(const Core::ConstDmaScatterArray&);
			// Used to construct DmaScatterData table data to match HW needs.
			void formatScatterData(Core::DmaScatterData&, unsigned int hwAddr, unsigned int val);
			void extractScatterData(const Core::DmaScatterData&, unsigned int &hwAddr, unsigned int &val);

			// Re-directed through CPId, using formatDmaBufferAddr method.
			void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);
			// Used to properly format the DmaAccessBuffer address for indirect CPId usage.
			bool serializeDmaBufferAccess(enum Core::BufferedAccessElemTypes, unsigned int, unsigned int);
			unsigned int formatDmaBufferAddr(unsigned int);
			unsigned int extractDmaBufferAddr(unsigned int);

			// Special handling via Seg1 functionality.
			Core::HwStatus::TagPtr getTag(unsigned int usDly);
			bool statusItemExists(const std::string&) const;
			Core::HwStatus::ItemPtr getStatusItem(const std::string&);
			void getStatusItems(Cosmos::ArrayOfString&) const;
			Core::HwStatus::ItemPtr registerStatusItem(Core::HwRegisterStatus::Pointer);

			std::string determineRegisterName(unsigned int hwaddr);
			const XDB::RegisterTable &getRegisterTable();
			void updateRegTable(const XDB::RegisterTable &);

			unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);

			// Data sequencer methods
			virtual Core::DataSequencer* createDataSequencer();
			virtual int getDataSeqUid();
			virtual unsigned int adjustDataSeqHwAddr(unsigned int);

			//------------------------------------------------------
			//------------------------------------------------------
			class RegStarter {
				DmdRegisterDirector *_baseBus;
				Core::RegisterBus &_dmdBus; // The register bus returned, possibly shadowed.
			public:
				RegStarter(Core::PciDevice&, Diamond::DmdSimRegMapper&); // SimMapper not used in real mode.
				~RegStarter();

				Core::RegisterBus &getBus() { return _dmdBus; }

			private:
				RegStarter(const RegStarter&);
				RegStarter &operator=(const RegStarter&);
			};
			//------------------------------------------------------

		private: // Disallow copying of any type.
			DmdRegisterDirector(const DmdRegisterDirector&);
			DmdRegisterDirector &operator=(const DmdRegisterDirector&);
		};
    }
}
#endif //_PHOENIX_DMD_REGISTERDIRECTOR_H_
