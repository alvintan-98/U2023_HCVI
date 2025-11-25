#ifndef _XSERIES_Vi16_INSTRUMENT_H_
#define _XSERIES_Vi16_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series Vi16Instrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "VI16Board.h"

namespace LTXC
{
	namespace Xseries {

		class VI16BaseInstrument : public Core::Instrument {
		public:
			VI16BaseInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			virtual ~VI16BaseInstrument();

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
			VI16Board _board;

			// Disallow copies of any kind.
			VI16BaseInstrument(const VI16BaseInstrument&);
			VI16BaseInstrument &operator=(const VI16BaseInstrument&);
		};

		//--------------------------------------------------------------------------
		// Separate class type to assure proper TesterBus Instrument Type handling.
		class VI16Instrument : public VI16BaseInstrument {
		public:
			VI16Instrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~VI16Instrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			VI16Instrument(const VI16Instrument&);
			VI16Instrument &operator=(const VI16Instrument&);
		};

		class VI16BInstrument : public VI16BaseInstrument {
		public:
			VI16BInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~VI16BInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			VI16BInstrument(const VI16BInstrument&);
			VI16BInstrument &operator=(const VI16BInstrument&);
		};
	}
}
#endif
