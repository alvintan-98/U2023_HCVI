#pragma once

#include "uipc/SVs.h"

//-----------------------------------------------------------------------------
//
// This class implements the TestToolDebug servant.
//
//-----------------------------------------------------------------------------

class TestToolDebugSessionImpl : public LTXC::Uipc::SVs::BasicVarComServant
{
    public:
        virtual LTXC::Uipc::SVs::BasicVar get(std::string &&input);
};
