/**
 * SubFlow.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/SubFlowInterface.h"
#include "client_lib/Common.h"

namespace UTL { class SubFlow; }
class EVO_SubFlow;
class EVO_SharedSubFlow;

namespace LTXC
{
    namespace ObjectAccess
    {
        class SubFlowServantImpl : virtual public LTXC::ObjectAccess::SubFlowServant, virtual public ObjectServantImpl
        {
        public:
            SubFlowServantImpl(BaseSymbol * ptr);
            virtual ~SubFlowServantImpl() {}
            virtual LTXC::ObjectAccess::ObjectData Clone(std::string const &);

            AllSubFlowData GetData(const GetDataContext &context);

            UTL::SubFlow & get();
            EVO_SubFlow * getEVO_SubFlow();
            EVO_SharedSubFlow * getEVO_SharedSubFlow();
        };
    }
}
