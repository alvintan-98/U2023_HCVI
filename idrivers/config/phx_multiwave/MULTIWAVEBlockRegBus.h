#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  MultiWave Register director to the Phoenix TesterBus::RegisterBus object.
 *   ** This object subclasses the DmdRegisterDirector (DmdBus) 
 *     providing MWave MasterMode DMA read capability of capture memory.
 *
 *   A reference to our traced self is obtained at establishSegBus time.
 *   This is used to properly have the register writes used as part
 *    of the Dma process be included in any traceing setups.
 *
*/
#include "config/infrastructures/PhxAdaptDInfra/DmdRegisterDirector.h"

namespace LTXC {
  namespace Phoenix {

		class MULTIWAVEBlockRegBus : public DmdRegisterDirector {
		public:
			MULTIWAVEBlockRegBus(Core::PciDevice&);
			~MULTIWAVEBlockRegBus();

			// Our key added capability.
			void dmaRead (unsigned int, Cosmos::ArrayOfInt &data);

		private: // Disallow copying of any type.
			MULTIWAVEBlockRegBus(MULTIWAVEBlockRegBus const &) = delete;
			MULTIWAVEBlockRegBus &operator=(MULTIWAVEBlockRegBus const &) = delete;
		};
  }
}
