#pragma once
/****************************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *
 */
#include "core/instrument_generic/generic/Instrument.h"
#include "at1xCPIqModule.h"
#include "at1xModule.h"

namespace LTXC {
    namespace Phoenix {
        namespace PHX_AT1x_INSTRUMENT {
            class AT1xBase : public Core::Instrument {
            public:
                AT1xBase(Core::InstrumentId const &, Phoenix::InstrumentPciFabric &, const int& AT1xType);
                ~AT1xBase();

                // required method based on /vobs/sys/3pdi/doc/TesterBus.dox
                // This method registers the Unison HwResourceType description and IDriver names.  This method is called 
                // when the instrument library is loaded, prior to any instrument instantiation.  This typically occurs 
                // as part of step2 in the bootTP startup sequence. 
                static void identifyUnisonIDrivers();
                // The following 2 methods are required implementation from child class, to return the requested informations
                virtual std::string const &getInstallDir() const = 0;
                virtual const std::string &getFactoryName() const = 0;
                // Resource assignment (Cpu visible) by the TesterBus.
                int getResourceSpaceSize() const;
                // This method returns the threadable groups that this instrument supports.  
                // For a typical instrument this information is provided via the LTXC supplied 
                // InstrumentBusSM module for the system family type. This method is called 
                // during startup, to establish the Threadable Resource Table for the SW.
                void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &);

                // Checks for any instrument errors to record them in the error status mechanism.
                bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

                // Instrument runtime init/reset.
                void initialize(Core::HWContext &);
                void fullReset (Core::HWContext &);

            protected:
                // Instantiate any instrument related dependencies (prior to resource assignment).
                // Instrument one-time configuration per-type:
                void instantiateDrivers();

                // Instrument one-time configuration per-slot: 
                //       (as referenced by Resource (in HWContext)).
                //  powerOnReset, reset handling to recover from clk resyncing, prior to config.
                //  hwProbe,      find modules and create resources
                //  createSpecialGroups, create special ResourceGroups for the instrument
                //  configFinalize, post FPGA loading cleanup
                // void powerOnReset(Core::HWContext &hwc) { base-class provides: getBus.powerOnReset(hwc); }
                // 
                // This is required to probe the hw configuration, determining any plugon modules and to identify 
                // the active resources, registering them with the method: registerRsrcList(const Cosmos::BitMask&). 
                // The instrument needs to create any specialized ResourceItems needed, and stuff them into the _instrRsrcs table.  
                // The base-class will handle creation of generic ResourceItem's for all the active resources, not existing in 
                // the _instrRsrc table when this method returns.  This method is called as part of step4 in the bootTP startup 
                // sequence.
                void hwProbe(Core::HWContext &);
                // This is optional. At the instrument level this is called as first step in the instrument configuration 
                // sequence prior to configuration of any sub-module.  This method is called as part of step6 in the
                // bootTP startup sequence.
                void createSpecialGroups();
                // For a CPI-BusSM based instrument this is a required specialization. It is optional from an object standpoint.  
                // At the instrument level this is called as the last step in the instrument configuration process after all 
                // sub-modules have completed configuration.  For a CPI based instrument this is required to initiate the 
                // CPI-StatusPoller state-machine.  This method is called as part of step6 in the bootTP startup sequence.
                void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
                // Initialize / reset any top-level instrument SW items.
                //  Associated modules should take care of the hardware.
                void selfInit(Core::HWContext &);
                void selfReset(Core::HWContext &);

            private:
                int _at1xType;
                AT1xCPIqModule  _myBus;
                AT1xModuleSection _section1;
                AT1xModuleSection _section2;
                AT1xModuleSection _section3;
                AT1xModuleSection _section4;
                // Disallow copies of any kind.
                AT1xBase(AT1xBase const &);
                AT1xBase &operator=(AT1xBase const &);
            };

            class AT1xInstrument : public AT1xBase {
            public:
                AT1xInstrument(const Core::InstrumentId&, Phoenix::InstrumentPciFabric&);
                ~AT1xInstrument();
                std::string const &getInstallDir() const;
                const std::string &getFactoryName() const;
                // Instrument one-time configuration per-type:
                void instantiateDrivers();
            private: 
                // Disallow copies of any kind.
                AT1xInstrument(const AT1xInstrument&);
                AT1xInstrument &operator=(const AT1xInstrument&);
            };
        }
    }
}
