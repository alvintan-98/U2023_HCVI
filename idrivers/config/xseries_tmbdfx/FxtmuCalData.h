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

// This class is a generic skeleton Caldata class for FXTMU / TMP.
// It exists to provide the "isValid" method.  The actual instrument cal
// data are available through the legacy interface in the Xseries
// directories.  

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {

  class FxtmuCalData : public Core::InstrCal
  {
  public:
    // singleton.
    static FxtmuCalData &reference(const Core::InstrumentInfo&, int calMode = Core::InstrCal::PREVIOUS_CALMODE);

    virtual bool isValid() const;
    double getCalDataRevision() const;

  private:
    FxtmuCalData(const Core::InstrumentInfo&);
    ~FxtmuCalData();

    // Disallow copies of any kind.
    FxtmuCalData(const FxtmuCalData&);
    FxtmuCalData &operator=(const FxtmuCalData&);

    int m_slot;
  };

}
