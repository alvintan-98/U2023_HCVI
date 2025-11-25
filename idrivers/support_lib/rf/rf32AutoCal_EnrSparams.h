#pragma once
//------------------------------------------------------------------------------------
// RF32AutoCal Enr Sparam cal access.
// derived from rf_lb_factors.h 2018-05-03 jfulco
//------------------------------------------------------------------------------------
#include "rf_lb_main.h"

namespace RFS
{
    class RF32AutoCal_EnrSparams : public LB_ENRSPARAMETERS {
        void _forceCompileErrorIfNotDefined() {}
    public:
        RF32AutoCal_EnrSparams();
        ~RF32AutoCal_EnrSparams();
        bool Init(const std::string &path);
        SPFrequencies GetCharacterization(double freq);
        RF32AutoCal_EnrSparams(const RF32AutoCal_EnrSparams&) = delete; // No copies
        RF32AutoCal_EnrSparams &operator=(const RF32AutoCal_EnrSparams&) = delete; // No assignment
    private:
        SPData _enrsparams;
    };
};
