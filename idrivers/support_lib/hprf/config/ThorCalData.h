#pragma once
/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "config/infrastructures/InfrastrucSupport/caldata/RFGenericCalData.h"
#include <string>

namespace LTXC {
    const unsigned maxThorSites = 8;
    class ThorCalData : public RFGenericCalData {
    public:
        static ThorCalData &reference(const Core::InstrumentInfo&, std::string tibSerial,
              std::string encSerial, int encNum, int calMode = Core::InstrCal::PREVIOUS_CALMODE);
        void setSerial(unsigned enclosure, std::string serial);
        const std::string getSerial(unsigned enclosure) const;
        virtual bool isValid() const;
        void setInstalled(unsigned enclosure, bool installed);
        const bool isInstalled(unsigned enclosure) const;

    protected:
        ThorCalData(const Core::InstrumentInfo&, std::string);
        ~ThorCalData();

    private:
        // Disallow copies of any kind.
        ThorCalData(const ThorCalData&);
        ThorCalData &operator=(const ThorCalData&);

        std::string tibSerial;    // TIB or HPRF serial #
        bool installedSite[maxThorSites];
        std::string enclSerial[maxThorSites];
    };
}
