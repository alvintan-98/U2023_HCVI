#pragma once
/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data
// for one PADPS1 board through the Unison XML infrastructure

#include "config/xseries_padps1/PADps1Globals.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {
  namespace PADPS1 {
    // The enum constants are used as array indexes.
    enum { // PADPS1 force voltage ranges.
      RANGEFV_4V = 0,
      RANGEFV_8V,
      RANGEFV_16V,
      RANGEFV_MAX
    };
    enum { // PADPS1 force and measure current ranges.
      RANGEI_2p5uA = 0, // in regdef but not supported by sw
      RANGEI_5uA,
      RANGEI_50uA,
      RANGEI_500uA,
      RANGEI_5mA,
      RANGEI_50mA,
      RANGEI_1A,
      RANGEI_MAX
    };
    enum { // PADPS1 measure voltage ranges.
      RANGEMV_2V = 0, // in regdef but not supported by sw
      RANGEMV_4V,
      RANGEMV_8V,
      RANGEMV_16V,
      RANGEMV_MAX
    };

  double const iSrcClampsDefault[Core::InstrCal::COEFF_GO_MAX] = { 0.05, 1.00 };

  double const iSinkClampsDefault[Core::InstrCal::COEFF_GO_MAX] = { -0.05, 1.00 };

  double const vPosClampsDefault[Core::InstrCal::COEFF_GO_MAX] = { 200e-3, 1.00 };

  double const vNegClampsDefault[Core::InstrCal::COEFF_GO_MAX] = { -200e-3, 1.00 };


    class PADps1CalData : public Core::InstrCal
    {
    public:
      // singleton.
      static PADps1CalData &reference(Core::InstrumentInfo const &info, int calMode = Core::InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);

      // The value this returns needs to change with the revision of the structure.
      // The XML nature of the data (eeprom and file) should isolate issues transparently
      //  however if revision mapping is needed at "load" time, the developer can create a
      //  Core::CalData::RevHandler for the associated cal element to provide translation.
      double getCalDataRevision() const;

      Core::InstrCal::DArray mv;
      Core::InstrCal::DArray mi;
      Core::InstrCal::DArray fv;
      Core::InstrCal::DArray fi;

      // each bit of useDefaults defines whether runtime should use the default cal values or the calibrated cal values (unset).
      // used for diags only
      // enum defines each bit (starting at 0)
      enum {DPS_MV=0, DPS_MI, DPS_FV, DPS_FI};
      Cosmos::BitMask useDefaults;

    private:
      PADps1CalData(const Core::InstrumentInfo&);
      ~PADps1CalData();

      // Disallow copies of any kind.
      PADps1CalData(PADps1CalData const &);
      PADps1CalData &operator=(PADps1CalData const &);
    };
  }
}
