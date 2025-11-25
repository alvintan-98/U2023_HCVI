#ifndef _PHOENIX_HVVI_INSTRUMENT_H_
#define _PHOENIX_HVVI_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of X-Series HVVI FRU
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "config/xseries_hvvi/HVVIBoard.h"
#include "HVVISmartMatrix.h"

namespace LTXC
{
	namespace Phoenix {

		class HVVIInstrument : public Core::Instrument {
		public:
			HVVIInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~HVVIInstrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;
			const std::string &getMarketingName() const;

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
			// CPIxRegisterMapper::BigRemapper _bigBus;
			NativeCPIx      _myBus;
			CPIxJTag        _jtag1_E0;  // Extension jtag bus's used for matrix and DCTM BI.
			Xseries::BusSM       _xBus;
			Xseries::HVVIBoard _board;
			HVVISmartMatrix   _matrix;

			// Disallow copies of any kind.
			HVVIInstrument(const HVVIInstrument&);
			HVVIInstrument &operator=(const HVVIInstrument&);
		};
	}
}
#endif // _PHOENIX_HVVI_INSTRUMENT_H_
