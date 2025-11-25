#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  ChezModule HW management Module.
 *   This objects primary responsibility is to provide a health status and
 *   assist the FPGA load process by defining the FPGA and associated JTagDevice.
 *   It implements:
 *     <constructor> -> instantiate / register FPGA / JTag device(s)
 *                      matching HW topology.
 *                      register status poll items for alarm / busy check support.
 *
 *     isAlive()             -> Fpga is data access is working
 *     checkAndClearStatus() -> Display any latched (and clear) data path
 *                              / alarm conditions (temp/power) warnings.
 *     configFinalize() -> runs after FPGA load and saves FPGA HW Rev info.
 *
 *     selfInit() / selfReset() ->
 *       Reset == Clear any possible lockup conditions
 *                WITHOUT persistent DataLoss.
 *                IE. DO not clear pattern memories.
 *       Init == RESET + Persistent memory initialization.
 *               Reload CalData from file / eeprom as needed.
 *
 *   There are many other methods provided by the base class:
 *     InstrumentConfig -> InstrumentModule which can be overriden
 *                         when further specializations are needed.
 *
*/
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "core/instrument_generic/fpga/JTagFpga.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"

namespace LTXC {
    namespace Phoenix {
        namespace PHX_AT1x_INSTRUMENT {
            // The at1x FPGA provides I2C interface for WFMS ADC sample clock generator programming
            class AT1xI2cBus : public CpiI2c {
                // Provide our adjusted register address to the CpiI2c base class.
                unsigned int _calcFunc(unsigned int func);

            public:
                AT1xI2cBus(Cosmos::Mutex&, int portId, const std::string &name, Core::RegisterBus&);
                ~AT1xI2cBus();

            private: // Disallow copies of any kind.
                AT1xI2cBus(const AT1xI2cBus&);
                AT1xI2cBus &operator=(const AT1xI2cBus&);
            };

            class AT1xModuleSection : public Core::InstrumentModule {
                Core::JTagFpga     _myFpga;
                Core::RegisterBus &_myBus;

                // The at1x I2C and SPI (expected in future) serial busses are both on the same segment so
                // the SW will deal with them using a common data-flow interlock mechanism so the interfaces are only used 1 at a time.
                Cosmos::Mutex _serialBusMutex;

                // The at1x FPGA provides I2C interface for WFMS ADC sample clock generator programming
                AT1xI2cBus _i2cWfmsBus0;

                // registered mirrored status used in checkStatus interface.
                Core::HwStatus::ItemPtr _iBdmsBusy; // BDMS_BUSY
                Core::HwStatus::ItemPtr _iWfmsBusy; // WFMS_BUSY
                Core::HwStatus::ItemPtr _iTDBusy;   // TD_DBUSY
                Core::HwStatus::ItemPtr _iSWBusy;   // SW_BUSY
                Core::HwStatus::ItemPtr _isLinBusy; // LIN_BUSY

            public:
                AT1xModuleSection(const Core::InstrumentInfo &, Core::RegisterBus &, Core::JTagPort &);
                ~AT1xModuleSection();
                void finalizeConstruction();

                bool validId(Core::HWContext &) { return true; }
                bool isAlive(Core::HWContext &, std::ostream *str = 0) const;

                bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

                // Databus integrity check support (BusSmash items).
                void addTestRegisters(Core::TestSupport::RegisterSet &) const;
                void addTestHydrants(Core::TestSupport::HydrantSet &) const;

            private:
                // One time call after FPGA loading to finalize the config.
                void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
                // Initialize / reset our hw.
                void selfInit(Core::HWContext &);
                void selfReset(Core::HWContext &);

                // Disallow copies of any kind.
                AT1xModuleSection(AT1xModuleSection const &);
                AT1xModuleSection &operator=(AT1xModuleSection const &);
            };
        }
    }
}
