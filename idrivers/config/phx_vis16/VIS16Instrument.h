#ifndef _PHOENIX_VIS16_INSTRUMENT_H_
#define _PHOENIX_VIS16_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of Diamond VIS16 FRU
 *
 */
#include "dmd_vis16/VIS16Board.h"
#include "dmd_vis16/VIS16BIModule.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptDInfra/AdapterCPId.h"
#include "config/infrastructures/PhxAdaptDInfra/DmdRegisterDirector.h"
#include "config/infrastructures/PhxAdaptDInfra/BIFpga.h"

namespace LTXC
{
	namespace Phoenix {

		class VIS16Instrument : public Core::Instrument {
		public:
			VIS16Instrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~VIS16Instrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);
			void selfInit (Core::HWContext&);

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();

                        // Handle powerOn reset special to wait for FPGA flash load to complete
                        void powerOnReset(Core::HWContext&);
			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			void selfFinalReset(Core::HWContext&);

		private:
			DmdRegisterDirector::RegStarter _dmdAccess;
			AdapterCPId         _myBus;
			Phoenix::BIFpga     _BIFpga;
			Diamond::VIS16BIModule _BI;
			Core::InstrumentId  _brdId;
			Diamond::VIS16Board _board;

			// Disallow copies of any kind.
			VIS16Instrument(const VIS16Instrument&);
			VIS16Instrument &operator=(const VIS16Instrument&);
		};
	}
}
#endif // _PHOENIX_VIS16_INSTRUMENT_H_
