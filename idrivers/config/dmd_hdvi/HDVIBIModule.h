#ifndef _DIAMOND_HDVI_BI_MODULE_H
#define _DIAMOND_HDVI_BI_MODULE_H
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Diamond HDVI Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the Diamond board
 *    which is then use in the Diamond and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/
#include "config/infrastructures/DmdInfrastruc/databus/BusSM.h"
#include "config/infrastructures/DmdInfrastruc/databus/DmdSimRegMapper.h"
#include "instrument_generic/fpga/JTagFpga.h"

namespace LTXC
{
    namespace Diamond {

		class HDVIBIModule : public Diamond::BusSM {
			// The FPGAs that can be programed for software release updates.
			Core::JTagFpga &_BI_Fpga;
			const Core::InstrumentId *_brdId;

		public:
			HDVIBIModule(const Core::InstrumentInfo&, Core::PciDevice &pci, 
						 Core::JTagFpga&, Core::RegisterBus &dbus,
						 const Core::InstrumentId *brdId = 0);
			~HDVIBIModule();

			const Core::InstrumentId &getId() const { return (_brdId) ? *_brdId : Diamond::BusSM::getId(); }
			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			void constructJtagChain(Core::JTagPort &chain);

			static DmdSimRegMapper &getSimMapper();

		protected:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// Disallow copies of any kind.
			HDVIBIModule(const HDVIBIModule&);
			HDVIBIModule &operator=(const HDVIBIModule&);
		};
	}
}
#endif // _DIAMOND_HDVI_BI_MODULE_H
