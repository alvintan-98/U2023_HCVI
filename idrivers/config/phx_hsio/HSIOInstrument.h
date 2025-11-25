#ifndef _PHOENIX_HSIO_INSTRUMENT_H_
#define _PHOENIX_HSIO_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2011 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of X-Series HSIO FRU
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"
#include "xseries_hsio/HSIOBoard.h"
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "HsioBurstReader.h"

namespace LTXC
{
        namespace Phoenix {
		class HSIOInstrument : public Core::Instrument {
		public:
			HSIOInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~HSIOInstrument();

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
			// Initialize our hw.
			void selfInit(Core::HWContext&);

		private:
			HSIOBigRegisterBus  _bigBus; // Contains the BURST reader
			NativeCPIx            _myBus;
			Xseries::BusSM      _xBus;
			Xseries::HSIOBoard  _board;  // PhxHsio only has CPI-ID eeprom.  Legacy Xid chip not included in HW.

			void _powerOnReset(Core::HWContext&);
			void _enableHugeSpace(Core::HWContext&);

			// Disallow copies of any kind.
			HSIOInstrument(const HSIOInstrument&);
			HSIOInstrument &operator=(const HSIOInstrument&);
		};
	}
}
#endif // _PHOENIX_HSIO_INSTRUMENT_H_
