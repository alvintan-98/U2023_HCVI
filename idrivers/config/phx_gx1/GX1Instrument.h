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
 *  GX1 (Stinger) instrument 1st version implementation:
 *   GX1 is a CPIq based instrument with a 64 channel, 3-Segment topology.
 *     Where the Segments split the supported channels.
 *     ie. Channels 0-63 on SEG1, 64-127 on SEG2, 128-191 on SEG3
 *     The 3 CPI sections, including the pattern generators,
 *     are designed to operate independently,
 *     if they were 3 separate instruments.
 *
 *   The GX1BoardHWSection::InstrumentModule is intended to represent the 
 *     GX1 Board HW with associated FPGA's. For this example the board
 *     has 3 identical sections with 64 channels each.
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
#include "GX1BoardSection.h"

namespace LTXC {
  namespace Phoenix {
    namespace GX1Instr {

      class GX1Base : public Core::Instrument {
      public:
        GX1Base(Core::InstrumentId const &, InstrumentPciFabric &);
        ~GX1Base();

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
        GX1BrdHwSection _section1;
        GX1BrdHwSection _section2;
        GX1BrdHwSection _section3;

	void resetPatMem(Core::HWContext&);
        // Disallow copies of any kind.
        GX1Base(GX1Base const &);
        GX1Base &operator=(GX1Base const &);
      };

      //--------------------------------------------------------------------------
      // Separate class type to assure proper TesterBus Instrument Type handling.
      class GX1_128 : public GX1Base {
      public:
	GX1_128(const Core::InstrumentId&, InstrumentPciFabric&);
	~GX1_128();
	std::string const &getInstallDir() const;
	const std::string &getFactoryName() const;
      private: // Disallow copies of any kind.
	GX1_128(const GX1_128&);
	GX1_128 &operator=(const GX1_128&);
      };

      class GX1_256 : public GX1Base {
      public:
	GX1_256(const Core::InstrumentId&, InstrumentPciFabric&);
	~GX1_256();
	std::string const &getInstallDir() const;
	const std::string &getFactoryName() const;
      private: // Disallow copies of any kind.
	GX1_256(const GX1_256&);
	GX1_256 &operator=(const GX1_256&);
      };
    }
  }
}
