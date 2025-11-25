/**
 * Pin.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "Pin.h"
#include "Device.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<PIN_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<PinServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<PIN_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_Pin(name.c_str());
        }

        PinServantImpl::PinServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
