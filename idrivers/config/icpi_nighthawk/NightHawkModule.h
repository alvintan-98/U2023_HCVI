#ifndef _ICPISUPPORT_NIGHTHAWK_MODULE_H_
#define _ICPISUPPORT_NIGHTHAWK_MODULE_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *   Independent CPI:: NightHawk module.
 *    Owns the NightHawk functional contents.
 *     FPGA definition.
 *     Functional reset / status control.
 *
*/
#include "NightHawkPciFE.h" // Depends on front-end module for FPGA Flash access.

namespace LTXC {
	namespace ICpiSupport {

		class NightHawkModule : public Core::InstrumentModule {
			Core::SPI_FlashX25 _lcrfCode;
			Core::SpiFlashFpga _lcrfFpga; // SPI flash loaded FPGA, accessed via CPI Spi1 bus.
			Core::RegisterBus &_myBus;

			// registered mirrored status used in checkStatus interface.
			Core::HwStatus::ItemPtr _iStatusErr;
			Core::HwStatus::ItemPtr _iStatusHwBsy;

		public:
			NightHawkModule(const Core::InstrumentInfo&, Core::RegisterBus&, NightHawkPciFE::GpioLoadPort&);
			~NightHawkModule();

			const std::string &getUniqueId() const { return _lcrfCode.getUid(); }
			Core::Eeprom *findEeprom(const std::string&, std::string*);

			bool isAlive(Core::HWContext &, std::ostream *str=0) const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

			void addTestRegisters(Core::TestSupport::RegisterSet &) const;
			void addTestHydrants(Core::TestSupport::HydrantSet &) const;

			void setJTagDev(Core::JTagDevice*);
			static const Core::JTagDevice::DevControl &getJTagDevControl();

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext &);
			void selfReset(Core::HWContext &);

			// Disallow copies of any kind.
			NightHawkModule(NightHawkModule const &);
			NightHawkModule &operator=(NightHawkModule const &);
		};
	}
}
#endif // _ICPISUPPORT_NIGHTHAWK_MODULE_H_
