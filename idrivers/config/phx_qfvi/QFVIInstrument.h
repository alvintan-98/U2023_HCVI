#pragma once
/*************************************************************************\
* (c) Copyright 2010-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of X-Series QFVI FRU
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "QFVIModule.h" // Specialize module with 4 additional channel CPLD's
#include "QfviBurstReader.h"
#include "QFVISmartMatrix.h"

namespace LTXC
{
	namespace Phoenix {

		class QFVIInstrument : public Core::Instrument {
		public:
			QFVIInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~QFVIInstrument();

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
			QfviRegisterBus  _bigBus; // Contains the BURST reader
			NativeCPIx        _myBus;
			CPIxJTag       _jtag1_E2;  // Extension jtag bus's used for matrix and DCTM BI.
			CPIxJTag       _jtag1_E3;
			Xseries::BusSM     _xBus;
			QFVIModule        _board;
			QFVISmartMatrix  _matrix;

			// Disallow copies of any kind.
			QFVIInstrument(const QFVIInstrument&);
			QFVIInstrument &operator=(const QFVIInstrument&);
		};
	}
}
