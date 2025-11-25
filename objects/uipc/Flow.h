/**
 * Flow.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/FlowInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Flow; }
class EVO_Flow;

namespace LTXC
{
    namespace ObjectAccess
    {
        class FlowServantImpl : virtual public LTXC::ObjectAccess::FlowServant, virtual public ObjectServantImpl
        {
        public:
            FlowServantImpl(BaseSymbol * ptr);
            virtual ~FlowServantImpl() {}
            virtual LTXC::ObjectAccess::ObjectData Clone(std::string const &);

            virtual AllFlowData GetData(GetDataContext const &);

            virtual void SetComment(const std::string &Comment);

            virtual void SetSubFlow(const std::string &EntryPoint, const std::string &Subflow);
            virtual void SetSubFlow(const std::string &EntryPoint, const LTXC::Uipc::Object &Subflow);

            virtual void SetProgramConfig(const std::string &FuncCall);
            virtual void SetProgramConfig(const LTXC::Uipc::Object &FuncCall);

            UTL::Flow & Get();
            EVO_Flow  * GetEVO_Flow();
        };
    }
}
