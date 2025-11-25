#ifndef _PHOENIX_DPS16_INSTRUMENT_H_
#define _PHOENIX_DPS16_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of Diamond DPS16 FRU
 *
 */
#include "dmd_dps16/DPS16Board.h"
#include "dmd_dps16/DPS16BIModule.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptDInfra/AdapterCPId.h"
#include "config/infrastructures/PhxAdaptDInfra/DmdRegisterDirector.h"
#include "config/infrastructures/PhxAdaptDInfra/BIFpga.h"

namespace LTXC
{
	namespace Phoenix {

		class DPS16Instrument : public Core::Instrument {
		public:
			DPS16Instrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~DPS16Instrument();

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

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private:
			DmdRegisterDirector::RegStarter _dmdAccess;
			AdapterCPId         _myBus;
			Phoenix::BIFpga     _BIFpga;
			Phoenix::BIFpga     _ICFpga;
			Diamond::DPS16BIModule _BI;
			Core::InstrumentId  _brdId;
			Diamond::DPS16Board _board;

			// Disallow copies of any kind.
			DPS16Instrument(const DPS16Instrument&);
			DPS16Instrument &operator=(const DPS16Instrument&);
		};
	}
}
#endif // _PHOENIX_DPS16_INSTRUMENT_H_
