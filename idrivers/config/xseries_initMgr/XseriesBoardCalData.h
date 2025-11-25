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

// This class is a generic skeleton Caldata class for Xseries instruments.
// It exists to provide the "isValid" method.  The actual instrument cal
// data are available through the legacy interface in the Testscape
// directories.  This class is not for use with all Xseries instruments, only
// those whose calibration derives from the testscape CObject class (e.g. Ovi,
// Hcovi, etc.).

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {

  class XseriesBoardCalData : public Core::InstrCal
  {
  public:
    // singleton.
    static XseriesBoardCalData &reference(const Core::InstrumentInfo&, std::string boardName, int calMode = Core::InstrCal::PREVIOUS_CALMODE);

    bool isValid() const;
    double getCalDataRevision() const;

  private:
    XseriesBoardCalData(const Core::InstrumentInfo&, std::string);
    virtual ~XseriesBoardCalData();

    // Disallow copies of any kind.
    XseriesBoardCalData(const XseriesBoardCalData&) = delete;
    XseriesBoardCalData &operator=(const XseriesBoardCalData&) = delete;

    std::string m_boardName;
  };

}
