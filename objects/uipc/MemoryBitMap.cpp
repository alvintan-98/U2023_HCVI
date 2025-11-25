/**
 * MemoryBitMap.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "MemoryBitMap.h"
#include "UTL_OA_BitMap.h"
#include "MemoryBitMap.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<MEMORY_BITMAP_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<MemoryBitMapServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<MEMORY_BITMAP_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EV_BitMapContainer(name.c_str());
        }

        MemoryBitMapServantImpl::MemoryBitMapServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
