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
 *  Helios SD1 instrument configDriver implementation:
 *   Tailor based BowTie instrument.
 *
 */
#include "core/testerbus/instrument/InstrumentConfig.h"
#include "tailor/config/infrastructure/TailorInstrModule.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPIqModule.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/i2c/I2cEepromT0.h"
#include "SV3RegBus.h"
#include "SV3DModule.h"

namespace LTXC 
{
  namespace Helios {

    class HSI2xBoard : public Core::InstrumentModule {
      Core::JTagFpga _hs2Fpga;
      Core::RegisterBus &_regBus;
      SV3RegBus  _rawA; // Channels 1-16
      SV3RegBus  _rawB; // Channels 17-32
      Core::JTagFpga _seFpga1;
      Core::JTagFpga _seFpga2;
      Core::JTagFpga _seFpga3;
      Core::JTagFpga _seFpga4;

    public:
      HSI2xBoard(
        const Core::InstrumentInfo &instrInfo,
        const std::string &boardName,
        Core::RegisterBus &regBus,
        Core::SPI_Bus &spiBus,
        Core::JTagPort &jtagPort0,
        Core::JTagPort &seFpgaChain);

      virtual ~HSI2xBoard();

      SV3RegBus & getRawA() { return _rawA; }
      SV3RegBus & getRawB() { return _rawB; }

      void finalizeConstruction();
      bool isAlive( Core::HWContext&, std::ostream *str=0) const;
      void configFinalize( Core::HWContext&, Core::InstrumentConfig::ConfigMode cmode);
      // Adds IP defined registers to test set.
      void addTestRegisters(Core::TestSupport::RegisterSet&, const std::string &modName="") const;
      void addTestHydrants(Core::TestSupport::HydrantSet&, const std::string &modName="") const;

    private:
      void selfReset(Core::HWContext &);
    };

    class PmuModule : public Core::InstrumentModule {
    public:
      PmuModule(Core::InstrumentInfo&, Core::I2C_Bus&);
      ~PmuModule();

      const Core::InstrumentId &getId() const { return _modId; }
      LTXC::Core::IdEeprom *findIdEeprom()     { return &_idEp; }
      bool validId(Core::HWContext &hwc)       { return true; }

      bool isAlive(Core::HWContext &hwc, std::ostream *str=0) const;
      void setExistence(bool);

      Core::Eeprom *findEeprom(const std::string&, std::string*);
      void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
 
      // Disallow copies of any kind.
      PmuModule(const PmuModule&) = delete;
      PmuModule &operator=(const PmuModule&) =delete;

    private:
      enum eeDefines { IdSize=256, ScratchStart=0, ScratchSize=IdSize,
                       IdStart=ScratchSize, SpareStart=IdStart+IdSize };

      Core::I2C_EepromT1 _eep;
      Core::IdEeprom     _idEp;
      Core::InstrumentId _modId;
    };

    class HSI2xInstrument : public Core::Instrument {
      LTXC::Phoenix::CPIqModule  _myBus;
      HSI2xBoard _hsi2xBoard;
      PmuModule  _pmuMod;
      SV3DModule _sv3d; // Introspect module;
      bool _pmuExists;
      bool _sv3dExists;

    public:
      HSI2xInstrument(Core::InstrumentId const &, LTXC::Phoenix::InstrumentPciFabric &);
      virtual ~HSI2xInstrument();

      // DUT directly connected to FPGA, Never DUT safe to reload FPGA with loadboard on.
      //bool dutSafe (Core::HWContext&) { return false; }

      // Our required methods to implement.
      static void identifyUnisonIDrivers();

      void instantiateDrivers();
      const std::string &getInstallDir() const;
      const std::string &getFactoryName() const;

      int getResourceSpaceSize() const;
      void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &);
      void createSpecialGroups();

      bool isAlive(Core::HWContext&, std::ostream *str=0) const;
      void configInitialize( Core::HWContext&, Core::InstrumentConfig::ConfigMode cmode);
      void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode cmode);

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

      // Fully initialize / reset module.
      void selfReset(Core::HWContext&);

      // Adds IP defined registers to test set.
      void addTestRegisters(Core::TestSupport::RegisterSet&, const std::string &modName="") const;
      void addTestHydrants(Core::TestSupport::HydrantSet&, const std::string &modName="") const;

      // Instrument runtime init/reset.
      void initialize(Core::HWContext &);
      void selfInit(Core::HWContext &);
      void fullReset (Core::HWContext &);
      void fastReset (Core::HWContext &);
      bool dutSafe (Core::HWContext &);

    protected:
      void hwProbe(Core::HWContext &);

    private:
      // Disallow copies of any kind.
      HSI2xInstrument(const HSI2xInstrument&);
      HSI2xInstrument &operator=(const HSI2xInstrument&);
    };
  }
}
