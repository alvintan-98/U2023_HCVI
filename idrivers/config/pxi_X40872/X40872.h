#pragma once

///////////////////////////////////////////////////////////////////////////////
// X40872 - Quad 4 to 1 RF Multiplexer 3GHz 50 Ohm MCX

#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PxiInfrastruc/BusSM.h"

namespace LTXC {
	namespace PxiRack {

		class X40872 : public Core::Instrument {
		public:
		    X40872(Core::InstrumentId const &);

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

			~X40872(); // Only deletable from baseclass methods

			// Disallow copies of any kind
			X40872(X40872 const &);
			X40872 &operator=(X40872 const &);
		};
	}
}
