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
 *  PD1 instrument configDriver implementation:
 *   CPIn based instrument with a 320 channel - Single Segment topology.
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "PD1Board.h"
#include "MezzModule.h"

namespace LTXC 
{
  namespace Phoenix {

    class PDBase : public Core::Instrument {
    public:
      PDBase(Core::InstrumentId const &, InstrumentPciFabric &, const char *);
      ~PDBase();

      static void identifyUnisonIDrivers();
      virtual std::string const &getInstallDir() const = 0;
      virtual std::string const &getFactoryName() const = 0;

      int getResourceSpaceSize() const;
      void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &);

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

      // Instrument runtime init/reset.
      //  Must iterate for Resource(in HWContext) across all selected slots.
      void initialize(Core::HWContext &);
      void fullReset (Core::HWContext &);

    protected:
      CPInModule _myBus;
      void instantiateDrivers();

      // Instrument one-time configuration per-slot: 
      //       (as referenced by Resource (in HWContext)).
      //  powerOnReset, reset handling to recover from clk resyncing, prior to config.
      //  hwProbe,      find modules and create resources
      //  createSpecialGroups, create special ResourceGroups for the instrument
      //  configFinalize, post FPGA loading cleanup
      void hwProbe(Core::HWContext &);
      void createSpecialGroups();
      void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);

      // Initialize / reset any top-level instrument SW items.
      //  Associated modules should take care of the hardware.
      void selfInit(Core::HWContext &);
      void selfReset(Core::HWContext &);
			
    private:
      PD1Board _board;

      // Disallow copies of any kind.
      PDBase(const PDBase&);
      PDBase &operator=(const PDBase&);
    };

    class PD1Instrument : public PDBase {
    public:
      PD1Instrument(const Core::InstrumentId&, InstrumentPciFabric&);
      ~PD1Instrument();
      std::string const &getInstallDir() const;
      const std::string &getFactoryName() const;

      // Instrument one-time configuration per-type:
      void instantiateDrivers();
      void powerOnReset(Core::HWContext &hwc);  

    private: // Disallow copies of any kind.
      PD1Instrument(const PD1Instrument&);
      PD1Instrument &operator=(const PD1Instrument&);
    };

    class PD2Instrument : public PDBase {
    public:
      PD2Instrument(const Core::InstrumentId&, InstrumentPciFabric&);
      ~PD2Instrument();
      std::string const &getInstallDir() const;
      const std::string &getFactoryName() const;

      // Instrument one-time configuration per-type:
      void instantiateDrivers();
      void powerOnReset(Core::HWContext &hwc);  

    private: // Disallow copies of any kind.
      Pd2xMezzModule _mezzMod;

      PD2Instrument(const PD2Instrument&);
      PD2Instrument &operator=(const PD2Instrument&);
    };
  }
}
