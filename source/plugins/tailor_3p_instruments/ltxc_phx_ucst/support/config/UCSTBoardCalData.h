#pragma once
/*************************************************************************\
* (c) Copyright 2016-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data
// for one GX1 board through the Unison XML infrastructure

#include "plugins/tailor_3p_instruments/ltxc_phx_ucst/config/UcstCommon.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {
  namespace TailorUcst {

    class UCSTBoardCalData : public Core::InstrCal
    {
    public:
      // singleton.
      static UCSTBoardCalData &reference(const Core::InstrumentInfo&, int calMode = Core::InstrCal::PREVIOUS_CALMODE);

      double getCalDataRevision() const;

      struct PathRes : public Core::InstrCal::Double {
        PathRes(Core::InstrCal::Characterizer::List&);
        const double &getDefault(int slot, int idx = 0) const;
      };

      PathRes pathRes;

    private:
      UCSTBoardCalData(const Core::InstrumentInfo&);
      ~UCSTBoardCalData();

      // Disallow copies of any kind.
      UCSTBoardCalData(const UCSTBoardCalData&);
      UCSTBoardCalData &operator=(const UCSTBoardCalData&);
    };
  }
}
