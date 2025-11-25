/**
 * BreakPoint.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "BreakPoint.h"
#include "UTL_Breakpoint.h"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<BREAK_POINT_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<BreakPointServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<BREAK_POINT_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UTL_Breakpoint(name.c_str());
        }

        BreakPointServantImpl::BreakPointServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
