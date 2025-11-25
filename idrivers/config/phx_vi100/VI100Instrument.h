#pragma once
/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  VI100_16 and VI100_32 instruments implementation derived from VI100Base
 *  VI100_16 and VI100_32 must be of separate class type to assure proper TesterBus Instrument Type handling.
 */

#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "testerbus/instrument/InstrumentId.h"
#include "config/infrastructures/PhxInfrastruc/configurator/ClaimableDevice.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/instrument/InstrumentConfig.h"
#include "VicModule.h"
#include <memory>

namespace LTXC {
    namespace PHX_VI100 {
        // this class is to mask errors that were being reported because CPIn 1.5.4 didn't correctly handle the case of missing data sequencer memory.
        // With CPIn 1.6.1 and the boards reworked to tell that firmware that the data sequencer memory is not installed the CPI FW should no longer be reporting errors about the missing data sequencer memory.
        // remove this class when it is proven to be good without the actions of this class.
        /*class VI100CPInModule : public Phoenix::CPInModule
        {
        public:
            VI100CPInModule(Core::InstrumentInfo const &, Phoenix::InstrumentPciFabric &);
            virtual ~VI100CPInModule();
            bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) override;
        private:
            bool      isVI100_16; // true VI100_16, false VI100_32
            unsigned int variationId;

            VI100CPInModule(VI100CPInModule const &) = delete;
			VI100CPInModule &operator=(VI100CPInModule const &) = delete;
        };*/

        class VI100Base : public Core::Instrument
        {
        public:
            VI100Base(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci, unsigned minVariationId);
            ~VI100Base();

            static void identifyUnisonIDrivers();
            virtual const std::string &getInstallDir() const = 0;
            virtual const std::string &getFactoryName() const = 0;

            virtual int getResourceSpaceSize() const = 0;
            virtual void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

            virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

            // Instrument runtime init/reset.
            //  Must iterate for Resource(in HWContext) across all selected slots.
            virtual void initialize(Core::HWContext&);
            virtual void fullReset (Core::HWContext&);
            virtual void fastReset (Core::HWContext&);

            // Instrument one-time configuration per-slot:
            //       (as referenced by Resource(in HWContext).
            //  createSpecialGroups, create special ResourceGroups for the instrument
            // moved to public since it is declared as such in the base class
            virtual void createSpecialGroups();

        protected:
            Phoenix::CPInModule _myBus;   // DataBus-SystemMonitor HW module.
            std::unique_ptr<VicModule> _pSection2; // CPIn has 2 segments, whether it's active or not

            // Instrument one-time configuration per-type:
            virtual void instantiateDrivers();

            // Instrument one-time configuration per-slot:
            //       (as referenced by Resource(in HWContext).
            //  powerOnReset, reset handling to recover from clk resyncing, prior to config.
            //  hwProbe,     find modules and create resources
            //  configFinal, post FPGA loading cleanup
            // void powerOnReset(Core::HWContext &hwc) { base-class provides: getBus.powerOnReset(hwc); }
            virtual void hwProbe(Core::HWContext&);
            virtual void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

            // Initialize / reset any top-level instrument SW items.e
            //  Associated modules should take care of the hardware.
            virtual void selfInit(Core::HWContext &);
            virtual void selfReset(Core::HWContext &);

            //virtual void displayExtra(Core::HWContext&, std::ostream &str, 
            //						  Core::ConfigDisplay::Flags flags, const std::string &offs) const;

        private:
            VicModule _section1;
            unsigned const minVariationId;

            virtual void createSpecialGroupsForPortA();

            // disallow copies of any kind.
            VI100Base(VI100Base const &) = delete;
            VI100Base &operator=(VI100Base const &) = delete;
        };

        class VI100_16 : public VI100Base
        {
        public:
            VI100_16(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci);
            ~VI100_16();

            std::string const &getInstallDir() const;
            std::string const &getFactoryName() const;
            int getResourceSpaceSize() const;

        private: // disallow copies of any kind.
            VI100_16(VI100_16 const &) = delete;
            VI100_16 &operator=(VI100_16 const &) = delete;
        };

        class VI100_32 : public VI100Base
        {
        public:
            VI100_32(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci);
            ~VI100_32();

            std::string const &getInstallDir() const;
            std::string const &getFactoryName() const;
            int getResourceSpaceSize() const;

        private:
            // disallow copies of any kind.
            VI100_32(VI100_32 const &) = delete;
            VI100_32 &operator=(VI100_32 const &) = delete;
        };
    }
}
