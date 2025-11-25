#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
/*! @file
 *
 *  Implementation of Phoenix - mmWave MMW_SlotBoard Instrument
 *  This support databus access to the Pamola TopHat assembly
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"
#include "xseries_udc_brick/MMW_SlotBoard.h"

namespace LTXC
{
	namespace Phoenix {

		class MMW_SlotInstrument : public Core::Instrument {
		public:
			MMW_SlotInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~MMW_SlotInstrument();

			void powerOnReset(Core::HWContext&); // hwConfig & initialize needed after this.

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			// Instantiate the MMW_DI_Instrument if the HW is detected.
			void instantiateDependencies(Core::InstrumentConfig::ConfigMode, const Core::InstrumentIDMap&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);

			MMW_SlotInstrument(const MMW_SlotInstrument&) = delete;
			MMW_SlotInstrument &operator=(const MMW_SlotInstrument&) = delete;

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
			AdapterCPIx            _myBus;
			Xseries::BusSM         _xBus;
			Core::InstrumentId     _brdId;
			Xseries::MMW_SlotBoard _board;
		};
	}
}
