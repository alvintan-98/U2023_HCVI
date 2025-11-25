/**
 * Flow.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <string>
#include "Flow.h"
#include "SubFlow.h"
#include "FunctionCall.h"
#include "ObjectManager.h"
#include "UTL_OA_Flow.h"
#include "UTL_OA_SubFlow.h"
#include "NewFlow.hxx"
#include "EVResource.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<FLOW_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<FlowServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<FLOW_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_Flow(name.c_str());
        }

        FlowServantImpl::FlowServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {
        }

        ObjectData FlowServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);

            auto * ptr   = GetEVO_Flow();
            auto * clone = new(BASE_SHMINFO) EVO_Flow(*ptr);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");

            return data->first;
        }
        
	UTL::Flow & FlowServantImpl::Get()
        {
            return cast<UTL::Flow>();
        }

        EVO_Flow * FlowServantImpl::GetEVO_Flow()
        {
            EVO_Flow * flow = static_cast<EVO_Flow*>(getBaseSymbol());
            if (!flow)
                throw std::runtime_error("Invalid object");
            return flow;
        }

        namespace
        {
            std::vector<ObjectData> GetFlowEntries(EVO_Flow * ptr, GetDataContext const & context)
            {
                std::vector<ObjectData> ret;
                ret.reserve(EVOF_LAST_EVENT);

                ObjectData emptyObj = ObjectData();

                for (int idx = 0; idx < EVOF_LAST_EVENT; ++idx)
                {
                    EVO_SubFlow *subflow = ptr->GetEntryPoint(static_cast<evo_flow_entry_point>(idx));

                    // add empty object if subflow not defined
                    if (!subflow || !subflow->GetDisplayName())
                    {
                        ret.push_back(emptyObj);
                        continue;
                    }

                    // add subflow
                    UTL::SubFlow obj(subflow->GetDisplayName());
                    if (!obj.Valid())
                        throw std::runtime_error("Invalid SubFlow");

                    auto subflowObj = ObjectManagerServantImpl::instance()->serve(obj);
                    ret.push_back(subflowObj);
                }

                return ret;
            }
        }


        AllFlowData FlowServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetEVO_Flow();
            auto & obj = Get();

            AllFlowData ret = AllFlowData();
            ret.Name          = obj.GetName().operator const char *();
            ret.Comment       = ptr->GetComment() ? : "";
            ret.EntrySubFlows = GetFlowEntries(ptr, context);

            auto *progConfig = reinterpret_cast<const BaseSymbol *>(ptr->GetProgramConfig());
            if (progConfig)
            {
                const char *name = progConfig->GetName();
                if (name && *name)
                {
                    auto obj = UTL::Object::Find(name);
                    if (obj.Valid() && obj.GetType() == UTL::OBJ_FUNCTION_CALL)
                    ret.ProgramConfig = ObjectManagerServantImpl::instance()->serve(obj);
                }
            }

            ret.TransactionId = ptr->GetTransactionId();

            return ret;
        }

         void FlowServantImpl::SetComment(const std::string &Comment)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * flow = GetEVO_Flow();
            SetProcessTypeAsUI ui;
            flow->PutComment(Comment.c_str());
        }

        void FlowServantImpl::SetSubFlow(const std::string &EntryPoint, const std::string &SubFlow)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            EVResource rsrc(EV_FLOW);
            int index = rsrc.GetResourceLabelIndex(EntryPoint.c_str());
            if (index < 0)
            {
                throw std::runtime_error("Invalid EntryPoint");
            }

            BaseSymbol *subflow = 0;
            if (!SubFlow.empty())
            {
                subflow = TR_FindDisplaySymbol(SubFlow.c_str(), EV_SUBFLOW);
                if (!subflow)
                    throw std::runtime_error("Invalid SubFlow");
            }

            auto * flow = GetEVO_Flow();
            SetProcessTypeAsUI ui;
            flow->PutEntryPoint(static_cast<EVO_SubFlow *>(subflow),
                                static_cast<evo_flow_entry_point>(index));
        }

        void FlowServantImpl::SetSubFlow(const std::string &EntryPoint, const LTXC::Uipc::Object &SubFlow)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(SubFlow.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid SubFlow");

            auto subflow = dynamic_cast<SubFlowServantImpl*>(servant.get());
            if (!subflow)
                throw std::runtime_error("Invalid SubFlow");
            
            auto subflowPtr = subflow->getEVO_SubFlow();
            if (!subflowPtr)
                throw std::runtime_error("Invalid SubFlow");

            EVResource rsrc(EV_FLOW);
            int index = rsrc.GetResourceLabelIndex(EntryPoint.c_str());
            if (index < 0)
                throw std::runtime_error("Invalid EntryPoint");

            auto * flow = GetEVO_Flow();
            SetProcessTypeAsUI ui;
            flow->PutEntryPoint(subflowPtr, static_cast<evo_flow_entry_point>(index));
        }

        void FlowServantImpl::SetProgramConfig(const std::string &FuncCall)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            BaseSymbol *funcCall = 0;
            if (!FuncCall.empty())
            {
                funcCall = TR_FindSymbol(FuncCall.c_str(), EV_FUNCTION_CALL);
                if (!funcCall)
                    throw std::runtime_error("Invalid FunctionCall");
            }

            auto * flow = GetEVO_Flow();
            SetProcessTypeAsUI ui;
            flow->SetProgramConfig(reinterpret_cast<UTL_FunctionCall *>(funcCall));
        }

        void FlowServantImpl::SetProgramConfig(const LTXC::Uipc::Object &FuncCall)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(FuncCall.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid FunctionCall");

            auto funcCall = dynamic_cast<FunctionCallServantImpl*>(servant.get());
            if (!funcCall)
                throw std::runtime_error("Invalid FunctionCall");
            
            auto funcCallPtr = funcCall->GetUTL_FunctionCall();
            if (!funcCallPtr)
                throw std::runtime_error("Invalid FunctionCall");

            auto * flow = GetEVO_Flow();
            SetProcessTypeAsUI ui;
            flow->SetProgramConfig(funcCallPtr);
        }
    }
}
