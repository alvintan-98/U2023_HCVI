#pragma once
/****************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *  MP1 instrument 1st version implementation:
 *   MP1 CPI based instrument with a 48 channel - Dual Segment topology.
 *     Where the DualSegments split the supported channels.
 *     IE. Channels 0-23 on Segment1, Channels 24-47 on Segment2.
 *
 *     Coded to fully hande a CPIn as a DiamondX system instrument.
 *     Includes a stubbed out MP1Module
 *     to provide a MP1 template to make full instrument.
 *
 *   The MP1Module::InstrumentModule is intended to represent the 
 *     MP1 Board HW with associated FPGA's. For this example the board
 *     has two identical sections with 24 channels each.
 *     Being on the main board of the instrument this module does 
 *     NOT contain an ID as this comes from the instrument itself.
 *
 *   The RelayModule::InstrumentModule is intended to represent a
 *     (possibly optional) plug-on module with an ID and no FPGA.
 *     Each of these modules are using one of the available 
 *     I2c links for ID and device programming.
 *
 *
 *   The top-level instrument object (this class) is what pulls all
 *     the pieces together and orchestrates how they are:
 *
 *     instanciation -> Construct objects to describe the configuration
 *       of the instrument in terms of Modules(Id / FPGA / JTagDevice).
 *       construct JTag chain which matches physical structure of HW.
 *       define generic Eeprom devices used internal data (calibration?)
 *       data storage, and registration of objects to allow debug tool access.
 *
 *     identified (hwProbed -> read subModule ID's, verify existence),
 *
 *     configured (hwConfig -> configInitialize / Load Fpgas / configFinalize),
 *
 *     setup Resource name definitition (createSpecialGroups) 
 *       -> names match Unison AdatperBoard for resource/HW linkup.
 *
 *     load drivers (instantiateDrivers) -> load unison property drivers.
 *       <identifyUnisonDrivers> -> extended validation on other system types.
 *
 *     initialized (initialize) -> Set HW to init state 
 *       (clear deep memories / destroy testProgram persistent data).
 *
 *     HW reset (fullReset) -> unlock HW from any state without destroying
 *       persistent testprogram data.
 *
 *     FastReset (fastReset) -> perform quick reset at StartOfTest.
 *
 *     check / report Databus/Power/... status errors (checkAndClearStatus) 
 *       -> Errors checked at EndOfDUT Test
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "MP1BusSM.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "cosmos/cosmlib/thread_support/AsyncFifo.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include "cosmos/cosmlib/numeric/AutoValues.h"
#include "cosmos/cosmlib/thread_support/Mutex.h"
#include "cosmos/cosmlib/string_util/PooledString.h"
#include "core/testerbus/eventbus/EventLink.h"
#include "cosmos/cosmlib/token/Token.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "MP1Module.h"

namespace LTXC {
  namespace Phoenix {
    namespace MP1Instr {

      class MP1CPI : public Core::Instrument
      {
      public:
        MP1CPI(Core::InstrumentId const &, InstrumentPciFabric &);
        ~MP1CPI();

        static void identifyUnisonIDrivers();
        std::string const &getInstallDir() const;
        std::string const &getFactoryName() const;

        int getResourceSpaceSize() const;
        void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &);

        bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

        // Instrument runtime init/reset.
        //  Must iterate for Resource(in HWContext) across all selected slots.
        void initialize(Core::HWContext &);
        void fullReset (Core::HWContext &);
        void fastReset (Core::HWContext &);

      protected:
        // Instrument one-time configuration per-type:
        void instantiateDrivers();

        // Instrument one-time configuration per-slot: 
        //       (as referenced by Resource (in HWContext)).
        //  powerOnReset, reset handling to recover from clk resyncing, prior to config.
        //  hwProbe,      find modules and create resources
        //  createSpecialGroups, create special ResourceGroups for the instrument
        //  configFinalize, post FPGA loading cleanup
        // void powerOnReset(Core::HWContext &hwc) { base-class provides: getBus.powerOnReset(hwc); }
        void hwProbe(Core::HWContext &);
        void createSpecialGroups();
        void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);

        // Initialize / reset any top-level instrument SW items.
        //  Associated modules should take care of the hardware.
        //void selfInit(Core::HWContext &);
        void selfReset(Core::HWContext &);

      private:
        MP1BusSM _myBus; // DataBus-SystemMonitor HW module
        MP1Module _board;

        Core::InstrumentModule _simpMod; // Raw module, but why??

        // Disallow copies of any kind.
        MP1CPI(MP1CPI const &);
        MP1CPI &operator=(MP1CPI const &);
      };
    }
  }
}
