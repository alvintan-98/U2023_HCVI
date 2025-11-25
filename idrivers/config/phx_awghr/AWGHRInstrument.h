#ifndef _PHOENIX_AWGHR_INSTRUMENT_H_
#define _PHOENIX_AWGHR_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of X-Series AWGHR FRU
 *
 */
#include "xseries_awghr/AWGHRBoard.h"
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"

namespace LTXC
{
	namespace Phoenix {

		class AWGHRInstrument : public Core::Instrument {
		public:
			AWGHRInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~AWGHRInstrument();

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

		private:
			AdapterCPIx         _myBus;
			Xseries::BusSM      _xBus;
			Core::InstrumentId  _brdId;
			Xseries::AWGHRBoard _board;

			// Disallow copies of any kind.
			AWGHRInstrument(const AWGHRInstrument&);
			AWGHRInstrument &operator=(const AWGHRInstrument&);
		};
	}
}
#endif // _PHOENIX_AWGHR_INSTRUMENT_H_
