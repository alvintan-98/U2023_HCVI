/**
 * Param.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/ParamInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Parameter; }
class EVO_Parameter;

namespace LTXC
{
    namespace ObjectAccess
    {
        class ParamServantImpl : virtual public LTXC::ObjectAccess::UipcParamServant, virtual public ObjectServantImpl
        {
        public:
            ParamServantImpl(BaseSymbol * ptr);
            virtual ~ParamServantImpl() {}

            EVO_Parameter * GetParam();
            std::string GetSpecName();
        };
    }
}
