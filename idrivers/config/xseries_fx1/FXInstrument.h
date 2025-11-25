#ifndef _XSERIES_FX_INSTRUMENT_H_
#define _XSERIES_FX_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series FXInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "FXBoard.h"

namespace LTXC
{
	namespace Xseries {

		class FXInstrument : public Core::Instrument {
		public:
			FXInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			virtual ~FXInstrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;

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
			FXBoard _board;

			// Disallow copies of any kind.
			FXInstrument(const FXInstrument&);
			FXInstrument &operator=(const FXInstrument&);
		};

		//--------------------------------------------------------------------------
		// Separate class type to assure proper TesterBus Instrument Type handling.
		class TH_PECFXInstrument : public FXInstrument {
		public:
			TH_PECFXInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_PECFXInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_PECFXInstrument(const TH_PECFXInstrument&);
			TH_PECFXInstrument &operator=(const TH_PECFXInstrument&);
		};

		class TH_FACFXInstrument : public FXInstrument {
		public:
			TH_FACFXInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_FACFXInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_FACFXInstrument(const TH_FACFXInstrument&);
			TH_FACFXInstrument &operator=(const TH_FACFXInstrument&);
		};
	}
}
#endif
