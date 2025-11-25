#pragma once
/*************************************************************************\    
* (c) Copyright 2013-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  SpiCpiRegBus - A Spi based register bus object.
 *   It provides a Core::RegisterBus interface using a Cpi-Spi link.  
 *   Includes data-sequencer support using the underlying Cpi capabilities.
 *
*/

#include "instrument_generic/testsupport/TestHydrant.h"
#include "testerbus/hwaccess/SimRegMirror.h"
#include "CpiRegisterBus.h"

namespace LTXC
{
	namespace Phoenix {

		class SpiCpiRegBus : public Core::RegisterBus {
			Core::SPI_Bus &_spiBus;
			CpiRegBus &_cpiReg;

			const std::string _name;
			const Core::ResourceId *_rsrcId;

            int _spiSpeed;
			//-----------------------------------------
			//  Supported resources and hwMask for the used resources.
			const bool _isSiteLess; // Use siteMask for resources in not siteLess.
			unsigned int _spiRegOffset;
			Cosmos::BitMask _baseMsk; // Resources that report to this bus. (getBaseMask);
			Cosmos::BitMask _hwMsk; // HW resource that physically exist in HW, for setResource()
			unsigned int _funcMask; // Func assignment
			unsigned int _rsrcMask; // Rsrc assignment
			unsigned int _rsrcOffs; //  bit shift offset.
			enum { 
				WriteOPC = 0x8000, // Write Operation code
				FullMask = 0x7FFF, // 15 bit rsrc/func select.
				AllRsrc  = 0x7FFF, // All rsrcs - hardwired
				RmskRsrc = 0x7FFE, // RsrcMask select
				NoopRsrc = 0x7FFD, // Noop select
				GlblOnly = 0x6000, // RsrcSelect = Global only, 8192 functions
				Grp12Cfg = 0x7800, // RsrcSelect = Rsrcs 0-12,  2048 functions
				Grp28Cfg = 0x7C00, // RsrcSelect = Rsrcs 0-28,  1024 functions
				Grp60Cfg = 0x7E00, // RsrcSelect = Rsrcs 0-62,   512 functions 
				Gr124Cfg = 0x7F00, // RsrcSelect = Rsrcs 0-124,  256 functions
				Gr252Cfg = 0x7F80, // RsrcSelect = Rsrcs 0-252,  128 functions
				Gr508Cfg = 0x7F30, // RsrcSelect = Rsrcs 0-508,   64 functions
				G1020Cfg = 0x7FE0  // RsrcSelect = Rsrcs 0-1020,  32 functions
			};
			//-----------------------------------------
			// Register info: Table of known registers.
			const XDB::RegisterTable *_regTbl;

            //--------------------------------------------------
            class SimMirror : public Core::SimRegMirror {
                SpiCpiRegBus &_parent;
                void defineRsrcRegs(const XDB::RegisterTable &,XDB::RegisterTable::FuncSet&);
                void insertRsrcRegs(const XDB::RegisterTable &);
                void determineIList(unsigned int, const Core::SimRegMirror::SimReg*, Cosmos::BitMask&);
            public:
                SimMirror(SpiCpiRegBus&);
                ~SimMirror();
                void setupBusInfo();
            private: // Disallow copying of any type.
                SimMirror(const SimMirror&);
                SimMirror &operator=(const SimMirror&);
            };
			SimMirror *_simMirror;
            //--------------------------------------------------            

		public:
			SpiCpiRegBus(Core::SPI_Bus&, Core::RegisterBus&, const std::string&, int speed, 
				     bool isSiteLess=true, 
				     const XDB::RegisterTable &rtbl = XDB::RegisterTable::nullTable(),
				     unsigned int spiRegOffset = 0);
			~SpiCpiRegBus();

			std::string getName(bool fullPath=true) const;
			const Core::InstrumentInfo &getInstrInfo() const { return _cpiReg.getInstrInfo(); }

			int getBaseRsrc() const;
			const Core::ResourceId &getRsrcId() const;

			virtual void setResource(const Core::Resource&, Core::Register&);
			// Write/read/status are all 16bit only interfaces.
			virtual void write  (unsigned int hwaddr, unsigned int value);
			virtual unsigned int read(unsigned int hwaddr);

			// Dma operate as packed data.
			virtual void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			virtual void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);

			// Scatter / access use default emulator.
			//virtual void dmaScatter(const Core::ConstDmaScatterArray&);
			//virtual void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);

			// Tag & Status items access deligates to the parent Bus.
			Core::HwStatus::TagPtr getTag(unsigned int usDly);
			bool statusItemExists(const std::string&) const;
			Core::HwStatus::ItemPtr getStatusItem(const std::string&);
			void getStatusItems(Cosmos::ArrayOfString&) const; // Return list of names.
			// Throw exception. Status definition is not allowed, must be done on parent Bus.
			Core::HwStatus::ItemPtr registerStatusItem(Core::HwRegisterStatus::Pointer);

			virtual void setupBusInfo(const Cosmos::BitMask &baseMask, const Cosmos::BitMask &hwMsk);
			void assignRsrcId(const Core::ResourceId&);
			void configFinalize(Core::HWContext&); // Do final mapping to HW, after FPGA is loaded.

			unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);
			virtual void updateRegTable(const XDB::RegisterTable &);
			std::string determineRegisterName(unsigned int hwaddr);
			const XDB::RegisterTable &getRegisterTable();

			const Cosmos::BitMask &getBaseMask() const { return _baseMsk; }

			//-----------------------------------------------------------
			// LFSR Test support for BusSmashing the SpiBus link.
			//  Handles the SpiIP 16 bit LFSR with 32 bit hydrant access
			class Lfsr16HydCtrl : public Core::TestSupport::BaseHydControlReg {
				~Lfsr16HydCtrl(); // Only deletable by destroy method.
			public:
				Lfsr16HydCtrl(const Core::TestSupport::RegisterObj &dreg, 
							const Core::TestSupport::RegisterObj &creg, unsigned int statMsk);
				bool isLfsr() const { return true; }
				unsigned int nextValue(unsigned int currVal) const;
				void initForTest(Core::Register&, unsigned int addr, bool) const;
				bool getErrorStatus(Core::Register&) const;
				unsigned int maxMemSize() const { return 0xffffffff; }

				// 32 bit access with 16 bit interface needs special handling.
				bool needsControlledWr(bool dmaReq) const { return true; }
				bool needsControlledRd(bool dmaReq) const { return true; }
				void doControlledWr(Core::Register&, bool dmaReq, const Cosmos::ConstArrayOfInt&) const;
				void doControlledRd(Core::Register&, bool dmaReq, Cosmos::ArrayOfInt&) const;
			private:
				unsigned short _next16(unsigned short) const;

				const Core::TestSupport::RegisterObj _lfsrDat;
				const Core::TestSupport::RegisterObj _lfsrCsr;
				unsigned int _statusMsk;
				// Disallow copies of any kind.
				Lfsr16HydCtrl(const Lfsr16HydCtrl&);
				Lfsr16HydCtrl &operator=(const Lfsr16HydCtrl&);
			};

			// Adds IP defined registers to test set.
            //  ** Module name required if this is a resource base RegisterBus.
			void addTestRegisters(Core::TestSupport::RegisterSet&, const std::string &modName="") const;
			void addTestHydrants(Core::TestSupport::HydrantSet&, const std::string &modName="") const;

			// Data sequencer methods
			virtual Core::DataSequencer *createDataSequencer();
			virtual int getDataSeqUid();

		private: // Disallow copying of any type.
			SpiCpiRegBus(SpiCpiRegBus const &) = delete;
			SpiCpiRegBus &operator=(SpiCpiRegBus const &) = delete;
		};
	}
}
