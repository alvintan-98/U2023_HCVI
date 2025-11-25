#include "ExpiringLicenseCheck.h"
#include "stgcore/licensing/client/Licensing.h"

#include "dev/UnisonErrors.h"

#include <sstream>

namespace stgcore { namespace Licensing {
    // SPR181506
    void CheckAndWarnAboutExpiringLicenses(bool development)
    {
        // If options.cfg has [licensing] disable_expiration_warnings = true
        // CheckForExpiringLicenses returns an empty feature list
        auto data = stgcore::Licensing::CheckForExpiringLicenses();
        if (data.messages.empty())
            return;

        // Advisory does not pop up error tool, warning does
        auto warningType = UTL_ERR_CODE::UTL_ERR_GENERIC_WARNING;
        if (development || data.simulation)
            warningType = UTL_ERR_CODE::UTL_ERR_GENERIC_ADVISORY;

        for (auto& msg : data.messages)
        {
            std::stringstream strm;
            strm << msg;
            UTL_ReportError(warningType, strm.str().c_str());
        }

        if (development || data.simulation)
        {
            std::stringstream strm;
            strm << "License features are expiring soon. See previous ";
            if (data.messages.size() == 1)
                strm << "advisory";
            else
                strm << data.messages.size() << " advisories";
            strm << " for details.";

            UTL_ReportError(UTL_ERR_CODE::UTL_ERR_GENERIC_OK_DIALOG, strm.str().c_str());
        }
    }
}}
