#ifndef _CORE_SPIFLASH_FPGA_H_
#define _CORE_SPIFLASH_FPGA_H_
/*************************************************************************\    
* (c) Copyright 2009-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * SPI Flash memory loaded FPGA, possibly JTag visible.
 *
 *  If the user registers the JTag device, the FPGA is JTAG visible 
 *   but is loaded via the SPI flash device by default.
 *     FpgaParser returns a SRecParser with bytes inverted.
 *   Users access the JTagFpga::getFpgaLoader to load the device directly through the JTag device.
 *
*/
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/spi/SpiFlash.h"

namespace LTXC
{
	namespace Core {

		class SpiFlashFpga : public Core::JTagFpga {
			Core::Fpga::LoadAssist *_loadPort;
			Core::SpiFlash &_flashDev;
			bool _mirrorInv;
		public: 
			//------------------------------------------------------------------
			SpiFlashFpga(const Core::InstrumentInfo&, const std::string &name, Core::SpiFlash&, Core::Fpga::LoadAssist *ld=0, bool mirrorInv = true);
			virtual ~SpiFlashFpga();

			virtual Core::SpiFlash          &getProgFlash() const { return _flashDev; }
			virtual Core::Fpga::LoadAssist *getLoadAssist() const { return _loadPort; }

			virtual Core::FpgaLoader *getFpgaLoader() const;
			void refreshImageCache() const;

			virtual bool isLoadCompatible(Core::Fpga const *rhs) const;
			virtual bool isProgrammed(Core::HWContext&) const;

			virtual void print(std::ostream &str, bool allInfo=true) const; // Always print name / rev info.

		private: // Disallow copies of any kind.
			SpiFlashFpga(const SpiFlashFpga&);
			SpiFlashFpga &operator=(const SpiFlashFpga&);
		};
	}
}

#endif //_CORE_SPIFLASH_FPGA_H_
