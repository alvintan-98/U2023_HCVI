#pragma once

#include "BasicVars.h"
#include "typeinfo"
#include "SVs.h"

namespace LTXC
{
    UTL::SV_TYPE GetType(LTXC::Uipc::SVs::TYPE type);
    UTL::SV_CONFIG GetConfig(LTXC::Uipc::SVs::CONFIG cfg);
    void MakeBasicVar(Uipc::SVs::BasicVar const & val, UTL::BasicVar & ret);
}
