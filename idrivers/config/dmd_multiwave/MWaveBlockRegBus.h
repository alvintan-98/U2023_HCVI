#ifndef _DIAMOND_MWAVE_BLOCK_REGBUS_H_
#define _DIAMOND_MWAVE_BLOCK_REGBUS_H_
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  MultiWave Register director to the Diamond TesterBus::RegisterBus object.
 *   ** This object subclasses the DmdRegisterBus (DmdBus) 
 *     providing MWave MasterMode DMA read capability of capture memory.
 *
 *   A reference to our traced self is obtained at establishPlxBus time.
 *   This is used to properly have the register writes used as part
 *    of the Dma process be included in any traceing setups.
 *
*/
#include "config/infrastructures/DmdInfrastruc/databus/DmdRegisterBus.h"

namespace LTXC
{
    namespace Diamond {

		class MWaveBlockRegBus : public DmdRegisterBus {
		public:
			MWaveBlockRegBus(Core::PciDevice&);
			~MWaveBlockRegBus();

			// Our key added capability.
			void dmaRead(unsigned int, Cosmos::ArrayOfInt &data);

		private: // Disallow copying of any type.
			MWaveBlockRegBus(const MWaveBlockRegBus&);
			MWaveBlockRegBus &operator=(const MWaveBlockRegBus&);
		};
    }
}
#endif //_DIAMOND_MWAVE_BLOCK_REGBUS_H_
