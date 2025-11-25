/**
 * ConcurrentTestGroup.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/ConcurrentTestGroupInterface.h"
#include "client_lib/Common.h"

class UNO_CTestGroup;

namespace LTXC
{
    namespace ObjectAccess
    {
        class ConcurrentTestGroupServantImpl : virtual public LTXC::ObjectAccess::UipcConcurrentTestGroupServant, virtual public ObjectServantImpl
        {
        public:
            ConcurrentTestGroupServantImpl(BaseSymbol * ptr);
            virtual ~ConcurrentTestGroupServantImpl() {}

        };
    }
}
