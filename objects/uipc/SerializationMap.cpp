/**
 * SerializationMap.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "SerializationMap.h"
#include "UTL_OA_SerMap.h"
#include "UTL_SerMapBaseSymbol.h"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<SERIALIZATION_MAP_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<SerializationMapServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<SERIALIZATION_MAP_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UTL_SerMapBaseSymbol(name.c_str());
        }

        SerializationMapServantImpl::SerializationMapServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }

    }
}
