/**
 * SubFlow.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>

#include "SubFlow.h"
#include "ObjectManager.h"

#include "UTL_OA_SubFlow.h"
#include "UTL_OA_FlowNode.h"
#include "NewFlow.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<SUBFLOW_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<SubFlowServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<SUBFLOW_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_SubFlow(name.c_str());
        }

        SubFlowServantImpl::SubFlowServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
        UTL::SubFlow & SubFlowServantImpl::get()
        {
            return cast<UTL::SubFlow>();
        }

        EVO_SubFlow * SubFlowServantImpl::getEVO_SubFlow()
        {
            BaseSymbol * sym = getBaseSymbol();
            if (!sym)
                throw std::runtime_error("Invalid object");
            EVO_SharedSubFlow * sharedSubFlow = static_cast<EVO_SharedSubFlow*>(sym);
            EVO_SubFlow * subFlow = sharedSubFlow->GetFirstSubFlow();
            if (!subFlow)
                throw std::runtime_error("Invalid object");
            return subFlow;
        }

        EVO_SharedSubFlow * SubFlowServantImpl::getEVO_SharedSubFlow()
        {
            BaseSymbol * sym = getBaseSymbol();
            if (!sym)
                throw std::runtime_error("Invalid object");
            EVO_SharedSubFlow * sharedSubFlow = static_cast<EVO_SharedSubFlow*>(sym);
            return sharedSubFlow;
        }

        ObjectData SubFlowServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);
            
            auto * ptr = getEVO_SharedSubFlow();

            auto * clone = ptr->CloneSubFlow(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");
            return data->first;
        }

        namespace
        {
            std::vector<ObjectData> GetNodes(EVO_SubFlow & obj)
            {
                std::vector<ObjectData> ret;

                auto count = obj.GetNumberOfNodes();
                ret.reserve(count);

                for(decltype(count) it = 0; it < count; ++it)
                {
                    EVO_FlowNode * node = obj.GetFlowNode(it);
                    if (!node)
                        continue;

                    if (!node->GetDisplayName())
                        throw std::runtime_error("SubFlow has anonymous FlowNode");

                    auto nodeData = ObjectManagerServantImpl::instance()->serve(node);

                    ret.push_back(nodeData);
                }

                return ret;
            }

            ObjectData GetStartNode(EVO_SubFlow & obj)
            {
                ObjectData ret = ObjectData();
                auto start = obj.GetStartState();
                auto num = obj.GetNumberOfNodes();
                if (start >= num)
                    return ret;

                EVO_FlowNode * node = obj.GetFlowNode(start);
                if (!node)
                    return ret;

                if (!node->GetName())
                    throw std::runtime_error("SubFlow has anonymous start FlowNode");

                ret = ObjectManagerServantImpl::instance()->serve(node);
                return ret;
            }
        }

        AllSubFlowData SubFlowServantImpl::GetData(const GetDataContext &context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_SubFlow();
            auto & obj = get();

            AllSubFlowData ret = AllSubFlowData();

            ret.Name = obj.GetName().operator const char *();
            ret.Comment = ptr->GetComment() ? : "";
            ret.Nodes = GetNodes(*ptr);
            ret.StartNode = GetStartNode(*ptr);

            ret.TransactionId = ptr->GetTransactionId();
            return ret;
        }

    }
}
