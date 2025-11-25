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
 *  Implementation of X-Series QTMPInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "QTMPBoard.h"
#include "TmuRider.h"

namespace LTXC
{
	namespace Xseries {

		class QTMPBaseInstrument : public Core::Instrument {
		public:
			QTMPBaseInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			virtual ~QTMPBaseInstrument();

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
			QTMPBoard _board;
			TmuRider  _tmuA;
			TmuRider  _tmuB;

			// Disallow copies of any kind.
			QTMPBaseInstrument(const QTMPBaseInstrument&);
			QTMPBaseInstrument &operator=(const QTMPBaseInstrument&);
		};

		//--------------------------------------------------------------------------
		// Separate class type to assure proper TesterBus Instrument Type handling.
		class QTMPInstrument : public QTMPBaseInstrument {
		public:
			QTMPInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~QTMPInstrument();
			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			QTMPInstrument(const QTMPInstrument&);
			QTMPInstrument &operator=(const QTMPInstrument&);
		};

		class QTMUInstrument : public QTMPBaseInstrument {
		public:
			QTMUInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~QTMUInstrument();
			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			QTMUInstrument(const QTMUInstrument&);
			QTMUInstrument &operator=(const QTMUInstrument&);
		};
	}
}
