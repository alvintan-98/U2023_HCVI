#pragma once
/*************************************************************************\    
* (c) Copyright 2015-2015 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix TailorInstrument top-level instrument.
 *   This is always instanciated for any Tailor instrument type.
 *   
*/
#include "TuxedoModule.h"
#include "PluginModuleId.h"
#include "TailorInstrModule.h"

namespace LTXC 
{
  namespace Tailor {

    class TailorCPInEvents : public Phoenix::CPInEvents {
      // virtual bool _segAlign(Core::HWContext&, int, std::ostream*);
      virtual bool _downStreamSegAlign(Core::HWContext&, int, std::ostream*);
    public:
      TailorCPInEvents(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric&, Core::RegisterBus&, Core::RegisterBus&, Core::RegisterBus&);
      ~TailorCPInEvents();

      void registerExtender(TailorInstrModule::EventExtender &evExt) { _timEvExt = &evExt; }

    private: // Disallow copies of any kind.
      TailorCPInEvents(const TailorCPInEvents&);
      TailorCPInEvents &operator=(const TailorCPInEvents&);

      TailorInstrModule::EventExtender *_timEvExt; // Defaults to 0.
    };

    class TailorCPInModule : public Phoenix::CPInModule {
    public:
      TailorCPInModule(Core::InstrumentInfo const &, Phoenix::InstrumentPciFabric &);
      virtual ~TailorCPInModule();

      //---------------------------------------------------------------
      //  All public methods operate on an individual/per-slot/instance.
      //---------------------------------------------------------------
      Phoenix::CpiEventLink &getEventLink() { return _eventLink; }

    private:
      TailorCPInEvents _eventLink; // Event Link control for slot.

    private: // Disallow copies of any kind.
      TailorCPInModule(TailorCPInModule const &);
      TailorCPInModule &operator=(TailorCPInModule const &);
    };

    class TailorInstrument : public TailorSupportInstrument {
      TailorCPInModule     _myBus; // Tailor CPIn access
      TuxedoModule        _tuxedo; // The Tuxedo powerMonitor / PCIe switch and USB host.
      PluginId          _bowtieID; // BowTie instrID access
      PluginId          _tophatID; // TopHat instrID access

      TailorInstrModule   *_BTMod; // BowTie TailorInstrModule = Only exists if a valid 
      TailorInstrModule   *_THMod; // TopHat TailorInstrModule = Only exists if a valid 
      Core::IdEeprom   *_idMapper; // Created after we determine who our parent is.
      
      // Number of resources this instrument needs, 
      unsigned int   _neededRsrcs; // if over limit will trigger configError.

    public:
      TailorInstrument(const Core::InstrumentId&, Phoenix::InstrumentPciFabric&);
      ~TailorInstrument(); // TailorInstrument is never subclassed.

      static void identifyUnisonIDrivers();
      const std::string &getInstallDir() const;
      const std::string &getFactoryName() const;

      static const Core::InstrumentId &simTuxedoId(); // Tuxedo Id (factoryName) used for simulation mode
      static const Core::InstrumentId &simClipOnId(); // ClipOn Id (factoryName) used for simulation mode

      int getResourceSpaceSize() const;
      void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs);

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

      // createSpecialGroups, create special ResourceGroups for the instrument
      void createSpecialGroups();

      // Instrument runtime init/reset.
      void initialize(Core::HWContext&);
      void fullReset (Core::HWContext&);
      void fastReset (Core::HWContext&);

      void displayExtra(Core::HWContext&, std::ostream&, 
                        Core::ConfigDisplay::Flags, const std::string&) const;

      // Returns top-most interface for the instrument.
      TailorHwInterface &getTailorHwInterface();

    private:
      // Instrument one-time configuration per-type:
      void instantiateDrivers();

      // Instrument one-time configuration per-slot:
      //  hwProbe,     find modules and create resources.
      //   createSpecialGroups, create special Resource Groups for the instrument.
      //  configFinal, post FPGA loading cleanup.
      void hwProbe(Core::HWContext&);
      void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

      // Disallow copies of any kind.
      TailorInstrument(const TailorInstrument&);
      TailorInstrument &operator=(const TailorInstrument&);
    };
  }
}
