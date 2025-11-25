#ifndef _XSERIES_AWGHSB_INSTRUMENT_H_
#define _XSERIES_AWGHSB_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series AWGHSBInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "AWGHSBBoard.h"

namespace LTXC
{
	namespace Xseries {

		class HSBInstrument : public Core::Instrument {
		public:
			HSBInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			virtual ~HSBInstrument();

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

            virtual bool isSwg() const { return false; }

		private:
			BusSM      _myBus;
			AWGHSBBoard _board;

			// Disallow copies of any kind.
			HSBInstrument(const HSBInstrument&);
			HSBInstrument &operator=(const HSBInstrument&);
		};

		//--------------------------------------------------------------------------
		// Separate class type to assure proper TesterBus Instrument Type handling.
		class AWGHSBInstrument : public HSBInstrument {
		public:
			AWGHSBInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~AWGHSBInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			AWGHSBInstrument(const AWGHSBInstrument&);
			AWGHSBInstrument &operator=(const AWGHSBInstrument&);
		};

		class SWGHSBInstrument : public HSBInstrument {
		public:
			SWGHSBInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~SWGHSBInstrument();
			const std::string &getFactoryName() const;
            bool isSwg() const { return true; }
		private:			// Disallow copies of any kind.
			SWGHSBInstrument(const SWGHSBInstrument&);
			SWGHSBInstrument &operator=(const SWGHSBInstrument&);
		};
	}
}
#endif
