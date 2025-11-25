/**
 * Flow.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/FlowNodeInterface.h"
#include "client_lib/Common.h"

namespace UTL { class FlowNode; }
class EVO_FlowNode;

namespace LTXC
{
    namespace ObjectAccess
    {
        class FlowNodeServantImpl : virtual public LTXC::ObjectAccess::FlowNodeServant, virtual public ObjectServantImpl
        {
        public:
            FlowNodeServantImpl(BaseSymbol * ptr);
            virtual ~FlowNodeServantImpl() {}
            
            // Override delete so it deletes the shared flownode
            virtual void Delete();

            AllFlowNodeData GetData(const GetDataContext &context);
            
            void SetMajorId(const std::string &val);
            void SetSyncPoint(bool val);
            void SetEnabled(const std::string &val);
            void SetCalibrationObject(const LTXC::Uipc::Object &val);
            void ClearCalibrationObject();
            void SetPort(uint32_t port, const LTXC::Uipc::Object &node);
            void ClearPort(uint32_t port);
            void SetSpec(const LTXC::Uipc::Object &spec, const std::string &cat);
            

            // API To support TestGroup
            std::vector<FlowNodeSpecCategory> GetSpecs(const GetDataContext &context);
            ExpressionValue GetEnabled(const GetDataContext &context);
            ExpressionValue GetMajorId(const GetDataContext &context);

            UTL::FlowNode & get();
            EVO_FlowNode * getEVO_FlowNode();
        };
    }
}
