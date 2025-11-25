#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data
// for one DPS1x board through the Unison XML infrastructure

#include "config/phx_dps1/DPS1Globals.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {
  namespace DPS1 {
    // The enum constants are used as array indexes.
    enum { // DPS1 measure current ranges.
      RANGEI_20uA = 0,
      RANGEI_200uA,
      RANGEI_2mA,
      RANGEI_20mA,
      RANGEI_200mA,
      RANGEI_2A,
      RANGEI_8A,
      RANGEI_MAX
    };
    enum { // DPS1 measure voltage ranges.
      RANGEMV_4V = 0,
      RANGEMV_8V,
      RANGEMV_MAX
    };
    enum { // DPS1 force voltage ranges.
      RANGEFV_1_5V = 0,
      RANGEFV_6V,
      RANGEFV_MAX
    };

    class DPS1CalData : public Core::InstrCal
    {
    public:
      // singleton.
      static DPS1CalData &reference(Core::InstrumentInfo const &info, int calMode = Core::InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);

      // The value this returns needs to change with the revision of the structure.
      // The XML nature of the data (eeprom and file) should isolate issues transparently
      //  however if revision mapping is needed at "load" time, the developer can create a
      //  Core::CalData::RevHandler for the associated cal element to provide translation.
      double getCalDataRevision() const;

      // sub-class members are declared as public, so the cal program(s) can
      // refer to them by name.  Their member data is private, however, so data
      // integrity is maintained.
      class Resistor : public Core::InstrCal::Double {
      public:
        Resistor(Core::InstrCal::Characterizer::List &parent);
        ~Resistor() {}

        const double &getDefault(int idx = 0) const;

      private: // Disallow copies of any kind.
        Resistor(Resistor const &) = delete;
        Resistor &operator=(Resistor const &) = delete;
      };

      Resistor resistor;
      Core::InstrCal::DArray mv;
      Core::InstrCal::DArray mi;
      Core::InstrCal::DArray fv;
      Core::InstrCal::DArray ilimit;

      // each bit of useDefaults defines whether runtime should use the default cal values or the calibrated cal values (unset).
      // used for diags only
      // enum defines each bit (starting at 0)
      enum {DPS_RESISTOR=0, DPS_MV, DPS_MI, DPS_FV, DPS_ILIMIT};
      Cosmos::BitMask useDefaults;

    private:
      DPS1CalData(const Core::InstrumentInfo&);
      ~DPS1CalData();

      // Disallow copies of any kind.
      DPS1CalData(DPS1CalData const &) = delete;
      DPS1CalData &operator=(DPS1CalData const &) = delete;
    };
  }
}
