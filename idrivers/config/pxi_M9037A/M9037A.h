#pragma once

///////////////////////////////////////////////////////////////////////////////
// M9037A - Embedded Keysight PXI Controller

#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PxiInfrastruc/BusSM.h"

namespace LTXC {
	namespace PxiRack {

		class M9037A : public Core::Instrument {
		public:
		    M9037A(Core::InstrumentId const &);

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

			~M9037A(); // Only deletable from baseclass methods

			// Disallow copies of any kind
			M9037A(M9037A const &);
			M9037A &operator=(M9037A const &);
		};
	}
}
