/**
 * SyncTable.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/SyncTableInterface.h"
#include "client_lib/Common.h"

namespace UTL { class SyncTable; }
class EVO_SyncReference;

namespace LTXC
{
    namespace ObjectAccess
    {
        class SyncTableServantImpl : virtual public LTXC::ObjectAccess::UipcSyncTableServant, virtual public ObjectServantImpl
        {
        public:
            SyncTableServantImpl(BaseSymbol * ptr);
            virtual ~SyncTableServantImpl() {}

        };
    }
}
