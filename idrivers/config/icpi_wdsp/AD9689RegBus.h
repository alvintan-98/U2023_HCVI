#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AD9689RegBus.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CATFISH

#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "instrument_generic/testsupport/RegisterObj.h"
#include <map>

namespace LTXC
{
	namespace WDSP_DIG {

		class AD9689RegBus : public Core::RegisterBus {
			const Core::InstrumentInfo &_iInfo;
		        Phoenix::CpiSpi &_spiBus; // Spi port
			Core::RegisterBus &_rBus;
			Core::HwStatus::ItemPtr    _busyFlg; // Busy link

			const std::string       _name;
			const Core::ResourceId *_rsrcId;
			Cosmos::BitMask _hwMsk;   // Hw Resources for this bus.
			void _write(Core::HWContext&, unsigned int, unsigned int);
			unsigned int savRcode;

			//--------------------------------------------------
			class SimMirror {
			  std::map<unsigned int, unsigned int> _mirrorMap;
			  unsigned int _bitCode;

			public:
			  SimMirror(unsigned int bitCode) { _bitCode = bitCode; };
			  ~SimMirror() {};
			  unsigned int read(unsigned int hwaddr, unsigned int);
			  void write  (unsigned int hwaddr, unsigned int value, unsigned int);
			  
			private: // Disallow copying of any type.
			  SimMirror(const SimMirror&);
			  SimMirror &operator=(const SimMirror&);
			};
			SimMirror *_simMirror1;
			SimMirror *_simMirror2;
            //--------------------------------------------------            
			Core::HwStatus::TagPtr busyTag(Core::Register&, int);

		public:
			AD9689RegBus(const Core::InstrumentInfo&, Phoenix::CpiSpi&, Core::RegisterBus&, const std::string&);
			~AD9689RegBus();

			void finalizeConstruction(Core::HwStatus::ItemPtr&);

			std::string getName(bool fullPath=true) const;
			const Core::InstrumentInfo &getInstrInfo() const;

			int getBaseRsrc() const;
			const Cosmos::BitMask &getBaseMask() const;
			const Core::ResourceId &getRsrcId() const;

			void setResource(const Core::Resource&, Core::Register&);

			unsigned int mapToHw(unsigned int addr, Core::RegisterBus::RegException&, Core::Register&, bool) { return addr; }

			void write  (unsigned int hwaddr, unsigned int value);
			void write64(unsigned int hwaddr, Cosmos::ulong64 value);
			unsigned int read(unsigned int hwaddr);
			Cosmos::ulong64 read64(unsigned int hwaddr);
			void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
			// Scatter / access use default emulator.

			// Tag & Status items access deligates to the parent Bus.
			Core::HwStatus::TagPtr getTag(unsigned int usDly);
			bool statusItemExists(const std::string&) const;
			Core::HwStatus::ItemPtr getStatusItem(const std::string&);
			void getStatusItems(Cosmos::ArrayOfString&) const; // Return list of names.

			// Throw exception. Status definition is not allowed, must be done on parent Bus.
			Core::HwStatus::ItemPtr registerStatusItem(Core::HwRegisterStatus::Pointer);

			void setupBusInfo(const Cosmos::BitMask &baseMask);
			void assignRsrcId(const Core::ResourceId&);
			void addTestRegisters(Core::TestSupport::RegisterSet&) const;

		private: // Disallow copying of any type.
			AD9689RegBus(const AD9689RegBus&);
			AD9689RegBus &operator=(const AD9689RegBus&);
		};
	}
}
