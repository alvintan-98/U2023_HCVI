/**
 * FunctionCall.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/FunctionCallInterface.h"
#include "client_lib/Common.h"

namespace UTL { class FunctionCall; }
class UTL_FunctionCall;

namespace LTXC
{
    namespace ObjectAccess
    {
        class FunctionCallServantImpl : virtual public LTXC::ObjectAccess::FunctionCallServant, virtual public ObjectServantImpl
        {
        public:
            FunctionCallServantImpl(BaseSymbol * ptr);
            virtual ~FunctionCallServantImpl() {}

            UTL_FunctionCall * GetUTL_FunctionCall();
        };
    }
}
