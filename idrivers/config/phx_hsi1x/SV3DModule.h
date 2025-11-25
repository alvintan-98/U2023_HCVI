#pragma once
/*************************************************************************\    
* (c) Copyright 2016-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Helios module wrapper for Introspect SV3D module.
*/
#include "core/testerbus/instrument/InstrumentConfig.h"
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"

namespace LTXC
{
  namespace Helios {

    class SV3DModule : public Core::InstrumentModule {
      Core::InstrumentConfig &_parent; // Helios mainBoard reference.
      Core::InstrumentId _modId; // ID info extracted from FPGA interface
      Core::JTagFpga _myFpga; // Introspec FPGA
      Core::RegisterBus *_busA; // Channels  1-16
      Core::RegisterBus *_busB; // Channels 17-32
      Core::JTagPort &_jport;

    public:
      SV3DModule(const Core::InstrumentInfo&, Core::InstrumentConfig&, Core::JTagPort&);
      ~SV3DModule() {}

      const Core::InstrumentId &getId() const { return _modId; }
      bool hasTemp(bool) const { return true; }
      double getTemp(Core::HWContext&, bool) const;
      bool isAlive(Core::HWContext&, std::ostream *str=0) const;
      void writeABreg(Core::HWContext&, unsigned int addr, unsigned int data);
      void writeABreg(Core::HWContext&, unsigned int addr, unsigned int data, bool tx16Mode);

      void setExistence(bool doesExist, Core::RegisterBus&, Core::RegisterBus&);

      Core::RegisterBus &busA() { return *_busA; }
      Core::RegisterBus &busB() { return *_busB; }

      void selfReset(Core::HWContext&);
      void selfReset(Core::HWContext&, bool tx16Mode);

    private:
      void configInitialize(Core::HWContext&, Core::InstrumentConfig::ConfigMode cmode);
      void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
      void getFwRevision(Core::HWContext&, unsigned int&);
      unsigned int _readABreg(Core::HWContext&, unsigned int addr);
      unsigned int _readABreg(Core::HWContext&, unsigned int addr, bool tx16Mode);

    private: // Disallow copies of any kind.
      SV3DModule(const SV3DModule&);
      SV3DModule &operator=(const SV3DModule&);
    };
  }
}

