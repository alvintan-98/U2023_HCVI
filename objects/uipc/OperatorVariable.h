/**
 * OperatorVariable.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/OperatorVariableInterface.h"
#include "client_lib/Common.h"

namespace UTL { class OpVar; }
class EVO_Option;

namespace LTXC
{
    namespace ObjectAccess
    {
        class OperatorVariableServantImpl : virtual public LTXC::ObjectAccess::UipcOperatorVariableServant, virtual public ObjectServantImpl
        {
        public:
            OperatorVariableServantImpl(BaseSymbol * ptr);
            virtual ~OperatorVariableServantImpl() {}

        };
    }
}
