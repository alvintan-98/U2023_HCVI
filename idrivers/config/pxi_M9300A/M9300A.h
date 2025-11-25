#pragma once

///////////////////////////////////////////////////////////////////////////////
// M9300A - Keysight Frequency Reference 10 / 100MHz

#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PxiInfrastruc/BusSM.h"

namespace LTXC {
	namespace PxiRack {

		class M9300A : public Core::Instrument {
		public:
		    M9300A(Core::InstrumentId const &);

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

			~M9300A(); // Only deletable from baseclass methods

			// Disallow copies of any kind
			M9300A(M9300A const &);
			M9300A &operator=(M9300A const &);
		};
	}
}
