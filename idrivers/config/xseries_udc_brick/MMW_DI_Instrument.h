#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series (PAX) RF-UDC_Instrument
 *  This is an Updown converter interposer that sits between a set of existing RFPort
 *  and provides an UDC_Port with Upconverted source and Downconverted measure.
 *
 *   Each Udc instrument requires two dedicated LO generators for the conversion.
 *    LO gen1 goes to standard RFPort.
 *    LO gen2 is dedicated to the UDC[1] Upconversion process.
 *    LO gen3 is dedicated to the UDC[1] Downconversion process.
 *    LO gen4 is dedicated to the UDC[2] Upconversion process.
 *    LO gen5 is dedicated to the UDC[2] Downconversion process.
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC
{
	namespace Xseries {

		class UDC_Instrument : public Core::Instrument {
		public:
			UDC_Instrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~UDC_Instrument();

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

			bool addRsUdcModule(unsigned int modId, const std::string &serNum);

			UDC_Instrument(const UDC_Instrument&) = delete; // Disallow copies of any kind.
			UDC_Instrument &operator=(const UDC_Instrument&) = delete;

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
			void selfInit(Core::HWContext&);

		private:
			BusSM                 _myBus;
			RF_ModuleSupportBoard _board;
		};
	}
}
