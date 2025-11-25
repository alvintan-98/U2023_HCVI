#ifndef _CORE_SPIFLASH_LOADER_H_
#define _CORE_SPIFLASH_LOADER_H_
/*************************************************************************\    
* (c) Copyright 2009-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * SPI Flash FPGA image loader.
 *
*/
#include "instrument_generic/fpga/FpgaLoader.h"

namespace LTXC
{
	namespace Core {

		class SpiFlashLoader : public Core::FpgaLoader {
			bool _mirInv;

		public:
			SpiFlashLoader(bool);
			virtual ~SpiFlashLoader();

			static void refreshImages(bool clearAll=true);

			bool validateFile();
			bool loadFpga(Core::HWContext&, Core::FpgaList &fpgaList, Core::FpgaList &withErrors);

		private: // Disallow copies of any kind.
			SpiFlashLoader(const SpiFlashLoader&);
			SpiFlashLoader &operator=(const SpiFlashLoader&);
		};
	}
}

#endif //_CORE_SPIFLASH_LOADER_H_
