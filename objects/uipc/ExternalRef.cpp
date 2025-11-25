/**
 * BreakPoint.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "ExternalRef.h"
#include "EVO_ExternalRef.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<EXTERNAL_REF_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<ExternalRefServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<EXTERNAL_REF_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_ExternalRef(/*name.c_str()*/);
        }

        ExternalRefServantImpl::ExternalRefServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
