#pragma once
/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  HP3458A gpib based DVM
 *
 *   Object currently is only used for config/inventory purposes.  
 *
*/
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/RackInfrastruc/BusSM.h"

namespace LTXC {
	namespace ExtRack {

		class HP3458A : public Core::Instrument {
		public:
			HP3458A(Core::InstrumentId const &, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument&);

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			std::string const &getFactoryName() const;

			void hwProbe(Core::HWContext &);
			void createSpecialGroups();
			void instantiateDrivers();

			void initialize(Core::HWContext &);
			void fullReset (Core::HWContext &);
			void fastReset (Core::HWContext &);

		private:
			BusSM bus;

			~HP3458A(); // Only deletable from baseclass methods

			// Disallow copies of any kind
			HP3458A(HP3458A const &);
			HP3458A &operator=(HP3458A const &);
		};
	}
}
