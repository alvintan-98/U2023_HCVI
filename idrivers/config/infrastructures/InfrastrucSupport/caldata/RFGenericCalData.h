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

// This class is a generic skeleton Caldata class for RF32 and related
// instruments that use UTL_RF_CAL_DATA_OBJECT and its clones.  It exists to
// provide the "isValid" method.  The actual instrument cal data are available
// in UTL_RF_CAL_OBJECT, etc.

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {

    class RFGenericCalData : public Core::InstrCal {
    public:
        // singleton.
        static RFGenericCalData &reference(const Core::InstrumentInfo&, std::string, int calMode = Core::InstrCal::PREVIOUS_CALMODE);

        virtual bool isValid() const;
        double getCalDataRevision() const;

        RFGenericCalData(const RFGenericCalData&) = delete; // No copies
        RFGenericCalData &operator=(const RFGenericCalData&) = delete; // No assignment.

    protected:
        RFGenericCalData(const Core::InstrumentInfo&, const std::string&, bool doFinalize=true);
        virtual ~RFGenericCalData();

    private:
        int m_slot;
        std::string m_calFileName;
    };
}
