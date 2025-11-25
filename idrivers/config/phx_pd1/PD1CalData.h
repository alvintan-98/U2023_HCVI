#pragma once
/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data
// for one PD board through the Unison XML infrastructure

#include "config/phx_pd1/PD1Globals.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {
  namespace PD {
    // The enum constants are used as array indexes.
    // Do not change their values.
    enum { // PD measure voltage ranges. Single Force range use the same enum
      RANGEV_2p5V = 0,
      RANGEV_5V,
      RANGEV_10V, // measure and force
      RANGEV_20V,
      RANGEV_MAX
    };
    enum {LOAD_CONTINUITY = 0, LOAD_LEAKAGE, LOAD_MAX};

    class PDCalData : public Core::InstrCal
    {
    public:
      // singleton.
      static PDCalData &reference(Core::InstrumentInfo const &info, int calMode = Core::InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);

      // The value this returns needs to change with the revision of the structure.
      // The XML nature of the data (eeprom and file) should isolate issues transparently
      //  however if revision mapping is needed at "load" time, the developer can create a
      //  Core::CalData::RevHandler for the associated cal element to provide translation.
      double getCalDataRevision() const;

      struct Ppmu : public Core::InstrCal::Branch {
        Ppmu(Core::InstrCal::Characterizer::List&);

        Core::InstrCal::DArray fv;
        Core::InstrCal::DArray fvHv;
        Core::InstrCal::DArray mv;
        Core::InstrCal::Double resistor;
      };

      // sub-class members are declared as public, so the cal program(s) can
      // refer to them by name.  Their member data is private, however, so data
      // integrity is maintained.
      Ppmu ppmu; // PPMU Cal

      // each bit of useDefaults defines whether runtime should use the default cal values or the calibrated cal values (unset).
      // used for diags only
      // enum defines each bit (starting at 0)
      enum {PPMU_FV=0, PPMU_MV, PPMU_RESISTOR};
      Cosmos::BitMask useDefaults;

    private:
      PDCalData(const Core::InstrumentInfo&);
      ~PDCalData();

      // Disallow copies of any kind.
      PDCalData(PDCalData const &);
      PDCalData &operator=(PDCalData const &);
    };
  }
}
