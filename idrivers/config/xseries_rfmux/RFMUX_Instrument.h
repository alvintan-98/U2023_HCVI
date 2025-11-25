/*
 * @file RFMUX_Instrument.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          12/13/2022           Created skeleton config driver based on HMM.
 *
 */

#pragma once
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "instrument_generic/generic/Instrument.h"
#include "RFMUX_Msb.h"
#include "RFMUX_MSBConfigHelper.h"

namespace LTXC
{
	namespace Xseries
	{
		class RFMUX_Instrument : public Core::Instrument
		{
		public:
			RFMUX_Instrument(const Core::InstrumentId &, Core::RegisterBus &, Core::RegisterBus *);
			~RFMUX_Instrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

			// Instrument runtime init/reset.
			void initialize(Core::HWContext &);
			void fullReset(Core::HWContext &);
			void fastReset(Core::HWContext &);

			RFMUX_Instrument(const RFMUX_Instrument &) = delete; // Disallow copies of any kind.
			RFMUX_Instrument &operator=(const RFMUX_Instrument &) = delete;

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext &);
			void createSpecialGroups();
			void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
			void selfInit(Core::HWContext &);

		public:
			BusSM _myBus; // This maintains id at eep[0-255] to maintain consistency with any release.
			RFMUX_Msb _board;
			MSBConfigHelper _msbHelper;

			bool _dualBrick; //is source RF system single or dual brick / do we have 2 or 4 modules installed?
		};
	}
}
