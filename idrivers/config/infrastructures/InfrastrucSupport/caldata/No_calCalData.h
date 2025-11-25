#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is the no-cal data class for instruments which don't require
// calibration.  Although the hardware does not require calibration, this
// class exists to make cal expired checking work correctly.  Every instrument
// needs a Core::InstrCal derived class with an isValid() member function.
// For instruments such as SDU, DIBU, etc. it always returns true.  See SPR
// 158540 for further details.

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {

  class No_calCalData : public Core::InstrCal
  {
  public:
    // singleton.
    static No_calCalData &reference(const Core::InstrumentInfo&, int calMode = Core::InstrCal::PREVIOUS_CALMODE);

    virtual bool isValid() const {return true;};
    double getCalDataRevision() const;

  private:
    No_calCalData(const Core::InstrumentInfo&);
    ~No_calCalData();

    // Disallow copies of any kind.
    No_calCalData(const No_calCalData&);
    No_calCalData &operator=(const No_calCalData&);
  };

}
