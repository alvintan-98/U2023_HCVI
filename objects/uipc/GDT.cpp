/**
 * GDT.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "GDT.h"
#include "EVO_GDT.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<GDT_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<GDTServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<GDT_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_GDT(name.c_str());
        }

        GDTServantImpl::GDTServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
      
    }
}
