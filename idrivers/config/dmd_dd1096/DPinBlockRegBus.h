#ifndef _DIAMOND_DPIN96_BLOCK_REGBUS_H_
#define _DIAMOND_DPIN96_BLOCK_REGBUS_H_
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  DPin Register director to the Diamond TesterBus::RegisterBus object.
 *   ** This object subclasses the DmdRegisterBus (DmdBus) 
 *     providing DCM-Scrambler DMA read capability.
 *
 *   A reference to our wrapped self is obtained at establishPlxBus time.
 *   This is used to properly have the register writes used as part
 *    of the Dma process be included in any traceing setups.
 *
*/
#include "config/infrastructures/DmdInfrastruc/databus/DmdRegisterBus.h"
#include "DPinSimRegMapper.h"

namespace LTXC
{
    namespace Diamond {

		class DPinBlockRegBus : public DmdRegisterBus {
		public:
			DPinBlockRegBus(Core::PciDevice&);
			virtual ~DPinBlockRegBus();

			// Our key added capability.
			void dmaRead(unsigned int, Cosmos::ArrayOfInt &data);

			//-----------------------------------------------------------------
			class RegStarter {
				DPinSimRegMapper *_simMapper; // SimMapper not used in real mode.
				DmdRegisterBus   *_baseBus; // Base reg bus.
				Core::RegisterBus &_dmdBus; // The register bus returned, possibly shadowed.
			public:
				RegStarter(const Core::InstrumentInfo&, Core::PciDevice&);
				~RegStarter();

				Core::RegisterBus &getBus() { return _dmdBus; }

			private:
				RegStarter(const RegStarter&);
				RegStarter &operator=(const RegStarter&);
			};
			//-----------------------------------------------------------------

		private: // Disallow copying of any type.
			DPinBlockRegBus(const DPinBlockRegBus&);
			DPinBlockRegBus &operator=(const DPinBlockRegBus&);
		};
    }
}
#endif //_DIAMOND_DPIN96_BLOCK_REGBUS_H_
