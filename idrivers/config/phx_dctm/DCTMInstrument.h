#pragma	once
/*************************************************************************\
 * (c) Copyright 2013 Ltx-Credence Inc, unpublished work.                  *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of X-Series DCTM FRU
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "config/xseries_dctm/DCTMBoard.h"
#include "config/xseries_dctm/AudioRider.h"
#include "DctmBurstReader.h"
#include "DCTMSmartMatrix.h"

namespace LTXC
{
    namespace Phoenix {

        class DCTMInstrument : public Core::Instrument {
		public:
			DCTMInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~DCTMInstrument();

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
			DctmRegisterBus   _bigBus; // Contains the BURST reader
			NativeCPIx         _myBus; // PhxDCTM uses a CPIx natively (new FRU PCB).
			CPIxJTag        _jtag1_E2; // Extension jtag bus's used for matrix and DCTM Hydra/Audio fpgas.
			CPIxJTag        _jtag1_E3;
			Xseries::BusSM      _xBus;
			Xseries::DCTMBoard  _board;	// PhxDCTM only has CPI-ID eeprom.  Legacy Xid chip not included in HW.
			Xseries::AudioRider _audio;
			DCTMSmartMatrix    _matrix;

			// Disallow copies of any kind.
			DCTMInstrument(const DCTMInstrument&);
			DCTMInstrument &operator=(const DCTMInstrument&);
        };
    }
}
