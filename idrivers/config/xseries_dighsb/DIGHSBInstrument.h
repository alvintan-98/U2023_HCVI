#ifndef _XSERIES_DIGHSB_INSTRUMENT_H_
#define _XSERIES_DIGHSB_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series DIGHSBInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "DIGHSBBoard.h"

namespace LTXC
{
	namespace Xseries {

		class DIGHSBInstrument : public Core::Instrument {
		public:
			DIGHSBInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~DIGHSBInstrument();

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
			DIGHSBBoard _board;

			// Disallow copies of any kind.
			DIGHSBInstrument(const DIGHSBInstrument&);
			DIGHSBInstrument &operator=(const DIGHSBInstrument&);
		};
	}
}
#endif
