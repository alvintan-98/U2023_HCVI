#ifndef _PHOENIX_DIGHSB_INSTRUMENT_H_
#define _PHOENIX_DIGHSB_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of X-Series DIGHSB FRU
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"
#include "xseries_dighsb/DIGHSBBoard.h"
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "DigBurstReader.h"

namespace LTXC
{
	namespace Phoenix {

		class DIGHSBInstrument : public Core::Instrument {
		public:
			DIGHSBInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~DIGHSBInstrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void powerOnReset(Core::HWContext&); // hwConfig & initialize needed after this.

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
			DigHsbRegisterBus   _bigBus; // Contains the BURST reader
			AdapterCPIx          _myBus;
			Xseries::BusSM       _xBus;
			Core::InstrumentId   _brdId;
			Xseries::DIGHSBBoard _board;

			// Disallow copies of any kind.
			DIGHSBInstrument(const DIGHSBInstrument&);
			DIGHSBInstrument &operator=(const DIGHSBInstrument&);
		};
	}
}
#endif // _PHOENIX_DIGHSB_INSTRUMENT_H_
