#pragma	once
/*************************************************************************\    
* (c) Copyright 2013 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "config/infrastructures/PhxInfrastruc/databus/SpiCpiRegBus.h"

namespace LTXC
{
	namespace Phoenix {

		class DCTMSmartMatrix : public Core::InstrumentModule {
			Core::JTagFpga _myFpga;
			SpiCpiRegBus   _rawBus;
			Core::RegisterBus &_mtxBus; // The registered version of the rawSBus.

			// registered mirrored status used in checkStatus interface.
			Core::HwStatus::ItemPtr _iMtxErr; // Error detected. (Condition is latched)
			Core::HwStatus::ItemPtr _iMtxBusyDly; // Busy/Delay action in progress.

		public:
			DCTMSmartMatrix(Core::InstrumentInfo&, Core::SPI_Bus&, Core::JTagPort&, 
							Core::RegisterBus&, const XDB::RegisterTable&);
			~DCTMSmartMatrix();

			void finalizeConstruction();

			bool isAlive(Core::HWContext &, std::ostream *str=0) const;
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
			
			void initBus(const Cosmos::BitMask&);
			void createMatrixHwResources();

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// Disallow copies of any kind.
			DCTMSmartMatrix(const DCTMSmartMatrix&);
			DCTMSmartMatrix &operator=(const DCTMSmartMatrix&);
		};
	}
}

