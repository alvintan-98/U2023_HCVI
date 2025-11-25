#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ClkJesdRegBus.h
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
// WDSP_DIG

#include "instrument_generic/generic/InstrumentModule.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include <map>

namespace LTXC
{
	namespace WDSP_DIG {

		class ClkJesdRegBus : public Core::RegisterBus {
		        Core::InstrumentInfo &_iInfo;
		        Core::RegisterBus &_myBus; // parent register bus
			Cosmos::Mutex &_clkMutex;
			bool _digBus;
			const std::string       _name;
			const Core::ResourceId *_rsrcId;
			Cosmos::BitMask _hwMsk;   // Hw Resources for this bus.

			//--------------------------------------------------
			class SimMirror {
			  std::map<unsigned int, unsigned int> _mirrorMap;

			public:
			  SimMirror() {};
			  ~SimMirror() {};
			  unsigned int read(unsigned int hwaddr);
			  void write  (unsigned int hwaddr, unsigned int value);
			  
			private: // Disallow copying of any type.
			  SimMirror(const SimMirror&);
			  SimMirror &operator=(const SimMirror&);
			};
			SimMirror *_simMirror;
            //--------------------------------------------------            
			//			Core::HwStatus::TagPtr busyTag(Core::Register&, int);

		public:
			ClkJesdRegBus(Core::InstrumentInfo&, Core::RegisterBus&, Cosmos::Mutex&, bool, const std::string&);
			~ClkJesdRegBus();

			void finalizeConstruction();

			std::string getName(bool fullPath=true) const;

			int getBaseRsrc() const;
			const Cosmos::BitMask &getBaseMask() const;
			const Core::ResourceId &getRsrcId() const;

			void setResource(const Core::Resource&, Core::Register&);

			void write  (unsigned int hwaddr, unsigned int value);
			void write64(unsigned int hwaddr, Cosmos::ulong64 value);
			unsigned int read(unsigned int hwaddr);
			Cosmos::ulong64 read64(unsigned int hwaddr);
			void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
			// Scatter / access use default emulator.

			// Tag & Status items access deligates to the parent Bus.
			Core::HwStatus::TagPtr getTag(unsigned int usDly);

			void setupBusInfo(const Cosmos::BitMask &baseMask);
			void assignRsrcId(const Core::ResourceId&);
			void addTestRegisters(Core::TestSupport::RegisterSet&) const;

		private: // Disallow copying of any type.
			ClkJesdRegBus(const ClkJesdRegBus&);
			ClkJesdRegBus &operator=(const ClkJesdRegBus&);
		};
	}
}
