#pragma once
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *	Independent CPI FrontEnd module. for 3pdi usage.
 *
 *   Common Front end module to support a CPI connected to the CPU by PCIe, without the DMDx backplane.
 *    Requires a PLX6804 device for clock isolation and GPIO-SPI interface to the Cpi code-flash device.
 *
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// config drivers
#include "ICpiFabric.h"

namespace LTXC 
{
	namespace Core {
        class PlxSwitch;
    }
	namespace Phoenix {
        class ClaimablePciDevice;
        class InstrumentPciFabric;

		class ICpiFrontEnd : public Core::InstrumentModule {
            Phoenix::CpiFpga::LoadPort *_loadPort; // Loadport for CPI flash device.
            ICpi::SupportFabric         _pciFabric;

        protected:
            virtual void configFinalize(Core::HWContext& hwc, Core::InstrumentModule::ConfigMode);


        public:
            ICpiFrontEnd(const Core::InstrumentInfo&, Phoenix::ClaimablePciDevice&, 
                         const std::map<int,Phoenix::ClaimablePciDevice*>&,
                         const std::string &name="ICpiFE");
            ~ICpiFrontEnd();
            virtual void finalizeConstruction();

            Phoenix::InstrumentPciFabric &getFabric() { return _pciFabric; }
            virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);
            virtual void displayConfig(Core::HWContext&, std::ostream&, Core::ConfigDisplay::Flags, const std::string&) const;
            virtual bool isAlive(Core::HWContext&, std::ostream *str=0) const;

        private: // Disallow copies of any kind.
            ICpiFrontEnd(const ICpiFrontEnd&);
            ICpiFrontEnd &operator=(const ICpiFrontEnd&);
		};
	}
}

