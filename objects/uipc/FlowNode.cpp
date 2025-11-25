/**
 * FlowNode.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "FlowNode.h"
#include "Calibration.h"
#include "Spec.h"
#include "EnumSupport.h"
#include "ObjectManager.h"

#include "UTL_OA_FlowNode.h"

#include "Test.hxx"
#include "NewFlow.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<FLOWNODE_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<FlowNodeServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<FLOWNODE_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_FlowNode(name.c_str());
        }

        FlowNodeServantImpl::FlowNodeServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }

        // Delete the shared flownode, not the flownode
        void FlowNodeServantImpl::Delete()
        {
            ShmSemaphore sem;
            if (!valid())
                return;

            auto * ptr = getEVO_FlowNode();
            if (!ptr)
                throw std::runtime_error("Invalid FlowNode");

            auto * sharedNodePtr = ptr->GetSharedFlowNode();
            if (!sharedNodePtr)
                throw std::runtime_error("Invalid FlowNode");

            clear();

            sharedNodePtr->Destruct();
        }

        namespace
        {
            std::string GetObjectName(EVO_FlowNode & obj)
            {
                return obj.GetDisplayName() ? : "";
            }

            std::vector<FlowNodePort> GetPorts(EVO_FlowNode & obj)
            {
                std::vector<FlowNodePort> ret;

                auto numConnections = obj.NumOfChildren();
                ret.reserve(numConnections);
                
                std::vector<std::vector<SITE>> portSites;
                portSites.resize(numConnections);
                for (UTL::SiteIter sit = UTL::LoadedSites.Begin(); !sit.End(); ++sit)
                {
                    UTL::SITE utlSite = *sit;
                    ev_SiteNumber evSite = static_cast<ev_SiteNumber>(utlSite);
                    SITE uipcSite = ConvertSite(utlSite);
                    int val = obj.GetPortSelect(evSite);
                    // Skip invalid ports
                    if (val < 0 || val >= portSites.size())
                        continue;

                    portSites[val].push_back(uipcSite);
                }

                for(int it = 0; it < numConnections; ++it)
                {
                    EVO_FlowNode * node = obj.GetChild(it);
                    if (!node)
                    {
                        ret.push_back(FlowNodePort{ObjectData{}, std::string(), portSites[it]});
                        continue;
                    }
                    if (!node->GetDisplayName())
                        throw std::runtime_error("SubFlow has anonymous FlowNode");

                    auto nodeData = ObjectManagerServantImpl::instance()->serve(node);

                    std::string displayName = GetObjectName(*node);

                    ret.push_back(FlowNodePort { nodeData, displayName, portSites[it] });
                }

                return ret;
            }

            std::vector<FlowNodeSpecCategory> GetSpecsImpl(EVO_FlowNode & obj, GetDataContext const & context)
            {
                std::vector<FlowNodeSpecCategory> ret;

                auto sharedFlowNode = obj.GetSharedFlowNode();
                if (!sharedFlowNode)
                    return ret;
                
                ev_SpecPairArray & specs = sharedFlowNode->GetSpecCatArray();
                auto count = specs.GetNumPairs();
                ret.reserve(count);

                for (int it = 0; it < count; ++it)
                {
                    EVO_Spec *spec = specs.GetSpec(it);
                    if (!spec)
                        continue;

                    Expr * catExpr = specs.GetCatNumExpr(it);

                    ret.push_back(FlowNodeSpecCategory{
                        ObjectManagerServantImpl::instance()->serve(spec),
                        GetExpressionValues(catExpr, context)
                    });
                }
                return ret;
            }

            ObjectData GetExecutionObject(EVO_FlowNode & obj)
            {
                if (obj.IsTestGroupType())
                {
                    auto sharedFlowNode = obj.GetSharedFlowNode();
                    return ObjectManagerServantImpl::instance()->serve(sharedFlowNode);
                }

                BaseSymbol * ptr = obj.GetExecuteObj();
                if (!ptr)
                    return ObjectData();

                if (ptr->GetType() == EV_SUBFLOW)
                    ptr = static_cast<EVO_SubFlow*>(ptr)->GetSharedSubFlow();

                return ObjectManagerServantImpl::instance()->serve(ptr);
            }

            ObjectData GetCalibrationObject(EVO_FlowNode & obj)
            {
                ObjectData ret;
                BaseSymbol * ptr = obj.GetCalObj();
                if (!ptr)
                    return ret;

                ret = ObjectManagerServantImpl::instance()->serve(ptr);
                return ret;
            }
        }

        std::vector<FlowNodeSpecCategory> FlowNodeServantImpl::GetSpecs(GetDataContext const & context)
        {
            std::vector<FlowNodeSpecCategory> ret;
            auto * ptr = getEVO_FlowNode();
            if (!ptr)
                return ret;
            ret = GetSpecsImpl(*ptr, context);
            return ret;
        }

        ExpressionValue FlowNodeServantImpl::GetEnabled(GetDataContext const & context)
        {
            ExpressionValue ret = ExpressionValue();
            auto * ptr = getEVO_FlowNode();
            if (!ptr)
                return ret;
            ret = GetExpressionValues(&(ptr->GetEnableExpr()), context);
            return ret;
        }

        ExpressionValue FlowNodeServantImpl::GetMajorId(GetDataContext const & context)
        {
            ExpressionValue ret = ExpressionValue();
            auto * ptr = getEVO_FlowNode();
            if (!ptr)
                return ret;

            auto majorIdExpr = ptr->GetTestIDExpr();
            ret = GetExpressionValues(majorIdExpr, context);
            if (majorIdExpr && majorIdExpr->GetFundementalType() == EXPR_REAL &&
                !majorIdExpr->IsStatusFlagSet(MULTI_VALUED))
            {
                double majorIdVal = majorIdExpr->GetValue();
                std::stringstream strm;
                strm.precision(0);
                strm << std::fixed << majorIdVal;
                ret.Range = strm.str();
            }
            return ret;
        }


        AllFlowNodeData FlowNodeServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_FlowNode();
            auto & obj = get();

            AllFlowNodeData ret = AllFlowNodeData();

            ret.ExecuteObject = GetExecutionObject(*ptr);
            ret.CalibrationObject = GetCalibrationObject(*ptr);
            ret.Ports = GetPorts(*ptr);
            ret.Specs = GetSpecsImpl(*ptr, context);
            ret.Enabled = GetExpressionValues(&(ptr->GetEnableExpr()), context);

            ret.MajorId = GetMajorId(context);

            ret.LastExecTime = GetExpressionValues(ptr->GetLastExecTimeExpr(), context);
            ret.CumulativeTime = GetExpressionValues(ptr->GetCumulativeTimeExpr(), context);
            ret.IsSyncPoint = ptr->IsSyncPoint();

            // Put this last so that transactionId gets populated after all of the other calls
            getBaseData(ret);
            return ret;
        }
        
        UTL::FlowNode & FlowNodeServantImpl::get()
        {
            return cast<UTL::FlowNode>();
        }

        EVO_FlowNode * FlowNodeServantImpl::getEVO_FlowNode()
        {
            EVO_FlowNode * ptr = static_cast<EVO_FlowNode*>(getBaseSymbol());
            if (!ptr)
                throw std::runtime_error("Invalid object");
            return ptr;
        }

        void FlowNodeServantImpl::SetMajorId(const std::string &val)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_FlowNode();

            SetProcessTypeAsUI ui;
            ptr->SetTestID(val.c_str());
        }

        void FlowNodeServantImpl::SetSyncPoint(bool val)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_FlowNode();

            SetProcessTypeAsUI ui;
            ptr->SetSyncPoint(val);
        }

        void FlowNodeServantImpl::SetEnabled(const std::string &val)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_FlowNode();

            SetProcessTypeAsUI ui;
            ptr->SetEnableExpr(val.c_str());
        }

        void FlowNodeServantImpl::SetCalibrationObject(const LTXC::Uipc::Object &val)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_FlowNode();
            
            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(val.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid Calibration object");
            auto calObj = dynamic_cast<CalibrationServantImpl*>(servant.get());
            if (!calObj)
                throw std::runtime_error("Invalid Calibration object");

            auto * calPtr = calObj->GetCalibration();
            if (!calPtr)
                throw std::runtime_error("Invalid Calibration object");

            SetProcessTypeAsUI ui;
            ptr->PutCalObj(calPtr);
        }

        void FlowNodeServantImpl::ClearCalibrationObject()
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_FlowNode();
            SetProcessTypeAsUI ui;
            ptr->ClearCalObj();
        }

        void FlowNodeServantImpl::SetPort(uint32_t port, const LTXC::Uipc::Object &node)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_FlowNode();

            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(node.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid FlowNode");
            auto nodeObj = dynamic_cast<FlowNodeServantImpl*>(servant.get());
            if (!nodeObj)
                throw std::runtime_error("Invalid FlowNode");

            auto * nodePtr = nodeObj->getEVO_FlowNode();
            if (!nodePtr)
                throw std::runtime_error("Invalid FlowNode");

            auto * sharedNodePtr = nodePtr->GetSharedFlowNode();
            if (!sharedNodePtr)
                throw std::runtime_error("Invalid FlowNode");


            SetProcessTypeAsUI ui;
            ClearPort(port);
            ptr->PutNode(port, sharedNodePtr->GetState());
        }

        void FlowNodeServantImpl::ClearPort(uint32_t port)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_FlowNode();

            SetProcessTypeAsUI ui;

            // This is based on evDisconnectFlownode from the legacy flow tool
            ev_InstanceExitPort* oldPort = ptr->ObtainExitPort( port );
            if (!oldPort)
                return;
            int keepUIFPort = oldPort->GetUIFPort();
            ptr->CutNode ( port );
            ev_InstanceExitPort* newPort = ptr->ObtainExitPort( port );
            newPort->PutUIFPort( keepUIFPort );
        }

        void FlowNodeServantImpl::SetSpec(const LTXC::Uipc::Object &spec, const std::string &cat)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = getEVO_FlowNode();
            
            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(spec.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid Spec object");
            auto specObj = dynamic_cast<SpecServantImpl*>(servant.get());
            if (!specObj)
                throw std::runtime_error("Invalid Spec object");

            auto * specPtr = specObj->GetSpec();
            if (!specPtr)
                throw std::runtime_error("Invalid Spec object");

            SetProcessTypeAsUI ui;

            if ( ptr->GetCatNum(specPtr) != -1 )  // free up spec pair if need be...
                ptr->DeleteSpecPair(specPtr);

            // If the cat is blank, we've already cleared the pair, so return
            if (cat.empty())
                return;

            ptr->AddSpecPair(specPtr, cat.c_str());
        }
    }
}
