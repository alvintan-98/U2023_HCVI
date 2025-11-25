#pragma once

/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series QFVIInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "QFVIBoard.h"

namespace LTXC
{
	namespace Xseries {

		class QFVIInstrument : public Core::Instrument {
		public:
			QFVIInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			virtual ~QFVIInstrument();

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
			BusSM      _myBus;
			QFVIBoard _board;

			// Disallow copies of any kind.
			QFVIInstrument(const QFVIInstrument&);
			QFVIInstrument &operator=(const QFVIInstrument&);
		};

		class QFVIInstrument2 : public QFVIInstrument {
		public:
			QFVIInstrument2(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			virtual ~QFVIInstrument2();

			const std::string &getFactoryName() const;

		private:
			// Disallow copies of any kind.
			QFVIInstrument2(const QFVIInstrument2&);
			QFVIInstrument2 &operator=(const QFVIInstrument2&);
		};


	}
}
