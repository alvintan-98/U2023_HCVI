#ifndef _PHOENIX_THCSLOT_CPILOADPORT_H_
#define _PHOENIX_THCSLOT_CPILOADPORT_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  THCTL Slot CPI load port interface.
 * 
*/
#include "config/infrastructures/PhxInfrastruc/databus/CpiFpga.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"

namespace LTXC
{
	namespace Phoenix {

		class ThcSlotLoadPort : public CpiFpga::LoadPort {

			// Use the Shadow Spi as a base class since it contains a SPI_Bus reference
			class SpiBus : public Phoenix::CpiShadowSpi { 
				Core::RegisterBus &_thcRegBus; // This will be the register bus of the THC
				const int _slotId;
			public:
				SpiBus(const Core::InstrumentInfo&, int slotId, Core::RegisterBus&);
				~SpiBus();

				int getSlotId() const { return _slotId; }
				void slotSelect(Core::HWContext&, bool eeAcc);
				void init (Core::HWContext&, int, SpiMode);
				void disable(Core::HWContext&);
				void triggerLoad(Core::HWContext&);

			private: // Disallow copies of any kind.
				SpiBus(const SpiBus&);
				SpiBus &operator=(const SpiBus&);
			};
			SpiBus _spi;

		public:
			ThcSlotLoadPort(const Core::InstrumentInfo&, int slotId, Core::RegisterBus&);
			~ThcSlotLoadPort();
			void setSpiShadow(Core::SPI_Bus &sspi) { if (!_spi.hasShadow()) _spi.setShadow(sspi); }
			Core::SPI_Bus &getSpiBus() { return _spi; }
			int getSlotId() const { return _spi.getSlotId(); }
			void triggerLoad(Core::HWContext &hwc) { _spi.triggerLoad(hwc); }
			
		private: // Disallow copies of any kind.
			ThcSlotLoadPort(const ThcSlotLoadPort&);
			ThcSlotLoadPort &operator=(const ThcSlotLoadPort&);
		};
	}
}

#endif //_PHOENIX_THCSLOT_CPILOADPORT_H_
