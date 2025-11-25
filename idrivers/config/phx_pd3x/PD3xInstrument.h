#pragma once
/****************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\****************************************************************************/
/*! @file
 *
 *  PD3x instrument 1st version implementation:
 *   PD3x is a CPIq based instrument with a 80 channel, 4-Segment topology.
 *     Where the Segments split the supported channels.
 *     ie. Channels 1-80 on SEG1, 81-160 on SEG2, 161-240 on SEG3, 241-320 on SEG4
 *     The 4 CPI sections, including the pattern generators,
 *     are designed to operate independently,
 *     if they were 4 separate instruments.
 *
 *   The PD3xModuleSection::InstrumentModule is intended to represent the 
 *     PD3x Board HW with associated FPGA's. For this example the board
 *     has 4 identical sections with 80 channels each.
 *     The sections do not contain their own ID, however,
 *     the ID is on the instrument itself.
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
 *     DutSafe (dutSafe) -> places the instrument in DUT safe mode.
 *
 *     check / report Databus/Power/... status errors (checkAndClearStatus) 
 *       -> Errors checked at EndOfDUT Test
 *
 */
#include "core/instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPIqModule.h"
#include "PD3xModuleSection.h"

namespace LTXC {
namespace Phoenix {
namespace PD3xInstr {

    class PD3xBase : public Core::Instrument {
    public:
        PD3xBase(Core::InstrumentId const &, InstrumentPciFabric &);
        ~PD3xBase();

        static void identifyUnisonIDrivers();
        virtual std::string const &getInstallDir() const = 0;
        virtual const std::string &getFactoryName() const = 0;

        int getResourceSpaceSize() const;
        void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &);

        bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

        // Instrument runtime init/reset.
        void initialize(Core::HWContext &);
        void fullReset (Core::HWContext &);
        void fastReset (Core::HWContext &);
        bool dutSafe (Core::HWContext &);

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
        void selfInit(Core::HWContext &);
        void selfReset(Core::HWContext &);
        virtual Core::Instrument::IConfigState hwConfig(Core::HWContext&, ConfigMode cmode = Update);
        virtual void powerOnReset(Core::HWContext&); // hwConfig & initialize needed after this.

    private:
        CPIqModule  _myBus;
        PD3xModuleSection _section1;
        PD3xModuleSection _section2;
        PD3xModuleSection _section3;
        PD3xModuleSection _section4;

        void resetPatMem(Core::HWContext&);
        // Disallow copies of any kind.
        PD3xBase(PD3xBase const &);
        PD3xBase &operator=(PD3xBase const &);
    };

    //--------------------------------------------------------------------------
    // Separate class type to assure proper TesterBus Instrument Type handling.

    class PD3x : public PD3xBase {
    public:
        PD3x(const Core::InstrumentId&, InstrumentPciFabric&);
        ~PD3x();
        std::string const &getInstallDir() const;
        const std::string &getFactoryName() const;
        // Instrument one-time configuration per-type:
        void instantiateDrivers();

    private: // Disallow copies of any kind.
        PD3x(const PD3x &);
        PD3x &operator=(const PD3x &);
    };

} // namespace PD3xInstr
} // namespace Phoenix
} // namespace LTXC
