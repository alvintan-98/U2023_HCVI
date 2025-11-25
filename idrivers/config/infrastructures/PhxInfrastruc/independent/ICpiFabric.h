#ifndef _PHOENIX_ICPI_SUPPORT_FABRIC_
#define _PHOENIX_ICPI_SUPPORT_FABRIC_
/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix::ICpi::SupportFabric
 *   Provides a stubbed out InstrumentPciFabric for a PciDevice only environment.
 *   Allows a CPI<> device to operate in an independent databus only access mode.
 *   
 *   This with the ICpi::InstrumentFactory allows CPI based instruments to 
 *    be usable on any CPU (system type) with a PCIe interface.
 *
 * 
*/
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentPciFabric.h"

namespace LTXC {

	namespace Phoenix {
		namespace ICpi {

			class SupportFabric : public InstrumentPciFabric {
			public:
				//---------------------------------------------------------
				// SPI-Bus for accessing CPI code-flash.
				//  provided for instrument usage where needed.
				// ** Interface is not fail-safe, requires functioning CPI.
				// ** Corruption of code-flash will require cable load, after CPI becomes non-functional.
				// Only provides loading of flash.  Triggering flash-reload 
				//  needs instrument specific support or power-cycle.
				class ICpi_CodeSpi : public Phoenix::CpiSpi {
				public: 
					ICpi_CodeSpi(Cosmos::Mutex&, Core::RegisterBus&);
					~ICpi_CodeSpi();
					void init (Core::HWContext&, int, Core::SPI_Bus::SpiMode);
					void disable(Core::HWContext&);
				private: // Disallow copies of any kind.
					ICpi_CodeSpi(const ICpi_CodeSpi&);
					ICpi_CodeSpi &operator=(const ICpi_CodeSpi&);
				};
				//------------------------------------------------

				// Instrument fabric entry.
				SupportFabric(const Core::InstrumentInfo&, ClaimablePciDevice&, 
							  InterfaceType, CpiFpga::LoadPort *lp=0);
				// Configurator identity / unconfigured module entry.
				SupportFabric(ClaimablePciDevice&); 
				virtual ~SupportFabric();
                virtual const std::string &kernelRev() const;

			private: // Disallow copying of any type.
				SupportFabric(const SupportFabric&);
				SupportFabric &operator=(const SupportFabric&);
			};
		}
	}
}
#endif // _PHOENIX_ICPI_SUPPORT_FABRIC_
