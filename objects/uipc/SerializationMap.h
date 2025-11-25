/**
 * SerializationMap.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/SerializationMapInterface.h"
#include "client_lib/Common.h"

namespace UTL { class SerMap; }
class UTL_SerMapBaseSymbol;

namespace LTXC
{
    namespace ObjectAccess
    {
        class SerializationMapServantImpl : virtual public LTXC::ObjectAccess::UipcSerializationMapServant, virtual public ObjectServantImpl
        {
        public:
            SerializationMapServantImpl(BaseSymbol * ptr);
            virtual ~SerializationMapServantImpl() {}

        };
    }
}
