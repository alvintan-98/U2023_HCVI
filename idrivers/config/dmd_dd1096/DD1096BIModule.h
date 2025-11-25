#ifndef _DIAMOND_DD1096_BI_MODULE_H
#define _DIAMOND_DD1096_BI_MODULE_H
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Diamond DD1096 Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the Diamond board
 *    which is then use in the Diamond and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/
#include "instrument_generic/fpga/JTagEepFpga.h"
#include "config/infrastructures/DmdInfrastruc/databus/BusSM.h"

namespace LTXC
{
    namespace Diamond {

		class DD1096BIModule : public Diamond::BusSM {
			// The FPGAs that can be programed for software release updates.
			Core::JTagEepFpga &_BI_Fpga;
			const Core::InstrumentId *_brdId;

		public:
			DD1096BIModule(const Core::InstrumentInfo&, Core::PciDevice &pci, 
						   Core::JTagEepFpga&, Core::RegisterBus &dbus,
						   const Core::InstrumentId *brdId = 0);
			~DD1096BIModule();

			const Core::InstrumentId &getId() const { return (_brdId) ? *_brdId : Diamond::BusSM::getId(); }
			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			void constructJtagChain(Core::JTagPort &chain);

			// Return -1 == use saved page, <-1 set saved page, >= page. 
			static int calcLegacyHwAddr(int hwAddr, int &legacyHwAddr);

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			void selfReset(Core::HWContext&);

			// Disallow copies of any kind.
			DD1096BIModule(const DD1096BIModule&);
			DD1096BIModule &operator=(const DD1096BIModule&);
		};
	}
}
#endif // _DIAMOND_DD1096_BI_MODULE_H
