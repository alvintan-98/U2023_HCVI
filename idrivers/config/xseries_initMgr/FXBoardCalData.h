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

// This class is a generic skeleton Caldata class for FX digital instruments.
// It exists to provide the "isValid" method.  The actual instrument cal
// data are available through the legacy interface in the Xseries
// directories.  This class is not for use with all Xseries instruments, only
// FX digital (FX1, FX2, etc.)

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {

  class FXBoardCalData : public Core::InstrCal
  {
  public:
    // singleton.
    static FXBoardCalData &reference(const Core::InstrumentInfo&, int calMode = Core::InstrCal::PREVIOUS_CALMODE);

    bool isValid() const;
    double getCalDataRevision() const;

  private:
    FXBoardCalData(const Core::InstrumentInfo&);
    virtual ~FXBoardCalData();

    // Disallow copies of any kind.
    FXBoardCalData(const FXBoardCalData&) = delete;
    FXBoardCalData &operator=(const FXBoardCalData&) = delete;
  };

}
