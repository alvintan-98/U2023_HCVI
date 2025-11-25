#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  Implementation of Diamond DIBUInstrument
 *
 */
#include "config/infrastructures/DmdInfrastruc/databus/BusSM.h"
#include "config/infrastructures/DmdInfrastruc/databus/DmdRegisterBus.h"
#include "config/infrastructures/DmdInfrastruc/loadboard/LoadBoardHandler.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "DIBUBoard.h"

namespace LTXC
{
	namespace Diamond {

		class DIBUInstrument : public Core::Instrument {
		public:
			DIBUInstrument(const Core::InstrumentId&, Core::PciDevice&);
			~DIBUInstrument();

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
			void instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &simInstrIDs);

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private:
			DmdRegisterBus::RegStarter _regAccess;
			BusSM _myBus;
			DIBUBoard _board;
			LoadBoardHandler *_lbrdHandler;

			// Disallow copies of any kind.
			DIBUInstrument(const DIBUInstrument&);
			DIBUInstrument &operator=(const DIBUInstrument&);
		};
	}
}
