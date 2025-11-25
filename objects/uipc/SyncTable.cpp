/**
 * SyncTable.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "SyncTable.h"
#include "UTL_OA_SyncTable.h"
#include "EVO_SyncReference.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<SYNC_TABLE_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<SyncTableServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<SYNC_TABLE_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_SyncReference(name.c_str());
        }

        SyncTableServantImpl::SyncTableServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
