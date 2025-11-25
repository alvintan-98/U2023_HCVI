/**
 * PinType.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "PinType.h"
#include "UnisonVars.h"
#include "UTL_OA_PinType.h"
#include "Device.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<PIN_TYPE_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<PinTypeServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<PIN_TYPE_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_PinType(name.c_str());
        }

        PinTypeServantImpl::PinTypeServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
    }
}
