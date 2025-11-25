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
 *  HP34401A gpib based DVM
 *
 *   Object currently is only used for config/inventory purposes.  
 *
*/
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/RackInfrastruc/BusSM.h"

namespace LTXC {
	namespace ExtRack {

		class HP34401A : public Core::Instrument {
		public:
			HP34401A(Core::InstrumentId const &, const ExtItf::BusInfo &busInfo, const ExtItf::ExternalInstrument&);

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

			~HP34401A(); // Only deletable from baseclass methods

			// Disallow copies of any kind
			HP34401A(HP34401A const &);
			HP34401A &operator=(HP34401A const &);
		};
	}
}
