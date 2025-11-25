#include "uipc/UipcClient.h"
#include "uipc/UipcException.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcTraits.h"
#include <string>
#include <vector>

#pragma once

#ifndef SUPPORTS_OVERRIDE_AND_CONSTEXPR
#if __linux__ && !defined(__clang__)
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR ((__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__) > 40600)
#else
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR 1
#endif
#endif
#ifndef CLASS_MEMBER_OVERRIDE
#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
#define CLASS_MEMBER_OVERRIDE override
#else
#define CLASS_MEMBER_OVERRIDE
#endif
#endif

#include "CommonInterface.h"
#include "BaseSymbolInterface.h"
namespace LTXC
{
    namespace UBI
    {
        /**
        interface UipcSpec;
        */
        struct FlowNodePort
        {
            /**
            FlowNode this port points to
            */
            LTXC::UBI::UBIReference Obj;
            /**
            Sites that went out this port
            */
            std::vector<int32_t> Sites;

            FlowNodePort();
            FlowNodePort(const FlowNodePort&);
            FlowNodePort(const LTXC::UBI::UBIReference &Obj, const std::vector<int32_t> &Sites);
            FlowNodePort& operator=(const FlowNodePort&);
        };

        struct FlowNodeSpecCategory
        {
            LTXC::UBI::UBIReference Spec;
            LTXC::UBI::ExpressionValue Category;

            FlowNodeSpecCategory();
            FlowNodeSpecCategory(const FlowNodeSpecCategory&);
            FlowNodeSpecCategory(const LTXC::UBI::UBIReference &Spec, const LTXC::UBI::ExpressionValue &Category);
            FlowNodeSpecCategory& operator=(const FlowNodeSpecCategory&);
        };

        struct AllFlowNodeData : public BaseDataType
        {
            /**
            Execution object, such as the test group, etc, of this node:
            */
            LTXC::UBI::UBIReference ExecuteObject;
            /**
            Calibration Object
            */
            LTXC::UBI::UBIReference CalibrationObject;
            /**
            List of output ports
            */
            std::vector<LTXC::UBI::FlowNodePort> Ports;
            /**
            List of Spec objects for this node
            */
            std::vector<LTXC::UBI::FlowNodeSpecCategory> Specs;
            /**
            Whether or not this node is enabled
            */
            LTXC::UBI::ExpressionValue Enabled;
            /**
            Major id
            */
            LTXC::UBI::ExpressionValue MajorId;
            /**
            The legacy Spreadsheet displayed Cumulative time
            */
            LTXC::UBI::ExpressionValue LastExecTime;
            LTXC::UBI::ExpressionValue CumulativeTime;
            /**
            If this flow is a sync point
            */
            bool IsSyncPoint;

            AllFlowNodeData();
            AllFlowNodeData(const AllFlowNodeData&);
            AllFlowNodeData(const LTXC::UBI::UBIReference &ExecuteObject, const LTXC::UBI::UBIReference &CalibrationObject, const std::vector<LTXC::UBI::FlowNodePort> &Ports, const std::vector<LTXC::UBI::FlowNodeSpecCategory> &Specs, const LTXC::UBI::ExpressionValue &Enabled, const LTXC::UBI::ExpressionValue &MajorId, const LTXC::UBI::ExpressionValue &LastExecTime, const LTXC::UBI::ExpressionValue &CumulativeTime, bool IsSyncPoint);
            AllFlowNodeData& operator=(const AllFlowNodeData&);
        };

        class UBIFlowNode : public UBIBaseSymbol
        {
        public:
            UBIFlowNode();
            UBIFlowNode(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIFlowNode(const LTXC::Uipc::Object &obj);
            UBIFlowNode &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIFlowNode();

            static const uint32_t uipcClassId = 4009556944U;

            LTXC::UBI::AllFlowNodeData GetData(const LTXC::UBI::GetDataContext &context); 
            void SetMajorId(const std::string &val); 
            void SetSyncPoint(bool val); 
            void SetEnabled(const std::string &val); 
            /**
            void SetCalibrationObject(in UipcCalibration val);
            */
            void ClearCalibrationObject(); 
            void SetPort(uint32_t port, const LTXC::UBI::UBIFlowNode &node); 
            void ClearPort(uint32_t port); 
        };

        class UBIFlowNodeServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBIFlowNodeServant();
            virtual ~UBIFlowNodeServant();

            static const uint32_t uipcClassId = 4009556944U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual LTXC::UBI::AllFlowNodeData GetData(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetMajorId(std::string &&/* val*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetSyncPoint(bool /* val*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetEnabled(std::string &&/* val*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            void SetCalibrationObject(in UipcCalibration val);
            */
            virtual void ClearCalibrationObject() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetPort(uint32_t /* port*/ , const LTXC::UBI::UBIFlowNode &/* node*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void ClearPort(uint32_t /* port*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIFlowNodeServant(const UBIFlowNodeServant &) = delete;
            UBIFlowNodeServant &operator=(const UBIFlowNodeServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::FlowNodePort &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::FlowNodePort &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::FlowNodePort> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::FlowNodePort";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::FlowNodePort & obj, Func && func)
            {
                func("Obj", obj.Obj);
                func("Sites", obj.Sites);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::FlowNodeSpecCategory &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::FlowNodeSpecCategory &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::FlowNodeSpecCategory> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::FlowNodeSpecCategory";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::FlowNodeSpecCategory & obj, Func && func)
            {
                func("Spec", obj.Spec);
                func("Category", obj.Category);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllFlowNodeData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllFlowNodeData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllFlowNodeData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllFlowNodeData";
            static const size_t numElements = 9;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllFlowNodeData & obj, Func && func)
            {
                func("ExecuteObject", obj.ExecuteObject);
                func("CalibrationObject", obj.CalibrationObject);
                func("Ports", obj.Ports);
                func("Specs", obj.Specs);
                func("Enabled", obj.Enabled);
                func("MajorId", obj.MajorId);
                func("LastExecTime", obj.LastExecTime);
                func("CumulativeTime", obj.CumulativeTime);
                func("IsSyncPoint", obj.IsSyncPoint);
            }
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBIFlowNode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIFlowNode";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "GetData", "SetMajorId", "SetSyncPoint", "SetEnabled", "ClearCalibrationObject", "SetPort", "ClearPort", };
        };
    }
}
#endif

