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

// This class exists to provide the "isValid" method.  The actual DD1096 cal
// data are available through the legacy interface in the DMD services layer.

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {

  class DD1096BoardCalData : public Core::InstrCal
  {
  public:
    // singleton.
    static DD1096BoardCalData &reference(const Core::InstrumentInfo&, int calMode = Core::InstrCal::PREVIOUS_CALMODE);

    bool isValid() const;
    double getCalDataRevision() const;

  private:
    DD1096BoardCalData(const Core::InstrumentInfo&);
    virtual ~DD1096BoardCalData();

    // Disallow copies of any kind.
    DD1096BoardCalData(const DD1096BoardCalData&) = delete;
    DD1096BoardCalData &operator=(const DD1096BoardCalData&) = delete;
  };

}
