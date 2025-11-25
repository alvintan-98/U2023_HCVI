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
#include "FlowNodeInterface.h"
namespace LTXC
{
    namespace UBI
    {
        struct TestGroupPort
        {
            LTXC::UBI::ExpressionValue Expr;
            LTXC::UBI::ExpressionValue Action;

            TestGroupPort();
            TestGroupPort(const TestGroupPort&);
            TestGroupPort(const LTXC::UBI::ExpressionValue &Expr, const LTXC::UBI::ExpressionValue &Action);
            TestGroupPort& operator=(const TestGroupPort&);
        };

        struct TestGroupBlock
        {
            std::string Title;
            LTXC::UBI::ExpressionValue Enabled;
            /**
            TODO: Fill in exec object data
            */
            std::string ExecObjectName;
            LTXC::UBI::ExpressionValue Value;
            LTXC::UBI::ExpressionValue Result;
            LTXC::UBI::ExpressionValue ContinueOnFail;

            TestGroupBlock();
            TestGroupBlock(const TestGroupBlock&);
            TestGroupBlock(const std::string &Title, const LTXC::UBI::ExpressionValue &Enabled, const std::string &ExecObjectName, const LTXC::UBI::ExpressionValue &Value, const LTXC::UBI::ExpressionValue &Result, const LTXC::UBI::ExpressionValue &ContinueOnFail);
            TestGroupBlock& operator=(const TestGroupBlock&);
        };

        struct TestGroupResult
        {
            std::string Name;
            bool Enabled;

            TestGroupResult();
            TestGroupResult(const TestGroupResult&);
            TestGroupResult(const std::string &Name, bool Enabled);
            TestGroupResult& operator=(const TestGroupResult&);
        };

        struct AllTestGroupData : public BaseDataType
        {
            /**
            Entry objects - can be FunctionCall, Levels, PatternSetup, PinState, SyncTable
            */
            std::vector<LTXC::UBI::UBIReference> EntryObjects;
            /**
            Exit objects - can be FunctionCall, Levels, PinState
            */
            std::vector<LTXC::UBI::UBIReference> ExitObjects;
            /**
            Masks
            */
            std::vector<LTXC::UBI::UBIReference> SpecMasks;
            /**
            Result Expr
            */
            LTXC::UBI::ExpressionValue ResultExpr;
            /**
            TestMethod result (ie. TM_NOTEST, etc)
            */
            LTXC::UBI::ExpressionValue TestResult;
            /**
            TestGroup to inherit from
            */
            LTXC::UBI::UBIReference InheritGroup;
            /**
            We can reuse the flownode spec struct
            */
            std::vector<LTXC::UBI::FlowNodeSpecCategory> Specs;
            /**
            Whether or not this test group is enabled
            */
            LTXC::UBI::ExpressionValue Enabled;
            /**
            Major id
            */
            LTXC::UBI::ExpressionValue MajorId;
            /**
            Exit ports
            */
            std::vector<LTXC::UBI::TestGroupPort> Ports;
            /**
            Blocks
            */
            std::vector<LTXC::UBI::TestGroupBlock> Blocks;
            /**
            List of block names
            */
            std::vector<std::string> BlockNames;
            /**
            List of results, used for shmoos
            */
            std::vector<LTXC::UBI::TestGroupResult> Results;

            AllTestGroupData();
            AllTestGroupData(const AllTestGroupData&);
            AllTestGroupData(const std::vector<LTXC::UBI::UBIReference> &EntryObjects, const std::vector<LTXC::UBI::UBIReference> &ExitObjects, const std::vector<LTXC::UBI::UBIReference> &SpecMasks, const LTXC::UBI::ExpressionValue &ResultExpr, const LTXC::UBI::ExpressionValue &TestResult, const LTXC::UBI::UBIReference &InheritGroup, const std::vector<LTXC::UBI::FlowNodeSpecCategory> &Specs, const LTXC::UBI::ExpressionValue &Enabled, const LTXC::UBI::ExpressionValue &MajorId, const std::vector<LTXC::UBI::TestGroupPort> &Ports, const std::vector<LTXC::UBI::TestGroupBlock> &Blocks, const std::vector<std::string> &BlockNames, const std::vector<LTXC::UBI::TestGroupResult> &Results);
            AllTestGroupData& operator=(const AllTestGroupData&);
        };

        class UBITestGroup : public UBIBaseSymbol
        {
        public:
            UBITestGroup();
            UBITestGroup(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBITestGroup(const LTXC::Uipc::Object &obj);
            UBITestGroup &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBITestGroup();

            static const uint32_t uipcClassId = 1448957397U;

            LTXC::UBI::AllTestGroupData GetData(const LTXC::UBI::GetDataContext &context); 
        };

        class UBITestGroupServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBITestGroupServant();
            virtual ~UBITestGroupServant();

            static const uint32_t uipcClassId = 1448957397U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual LTXC::UBI::AllTestGroupData GetData(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBITestGroupServant(const UBITestGroupServant &) = delete;
            UBITestGroupServant &operator=(const UBITestGroupServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::TestGroupPort &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::TestGroupPort &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::TestGroupPort> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::TestGroupPort";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::TestGroupPort & obj, Func && func)
            {
                func("Expr", obj.Expr);
                func("Action", obj.Action);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::TestGroupBlock &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::TestGroupBlock &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::TestGroupBlock> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::TestGroupBlock";
            static const size_t numElements = 6;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::TestGroupBlock & obj, Func && func)
            {
                func("Title", obj.Title);
                func("Enabled", obj.Enabled);
                func("ExecObjectName", obj.ExecObjectName);
                func("Value", obj.Value);
                func("Result", obj.Result);
                func("ContinueOnFail", obj.ContinueOnFail);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::TestGroupResult &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::TestGroupResult &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::TestGroupResult> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::TestGroupResult";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::TestGroupResult & obj, Func && func)
            {
                func("Name", obj.Name);
                func("Enabled", obj.Enabled);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllTestGroupData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllTestGroupData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllTestGroupData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllTestGroupData";
            static const size_t numElements = 13;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllTestGroupData & obj, Func && func)
            {
                func("EntryObjects", obj.EntryObjects);
                func("ExitObjects", obj.ExitObjects);
                func("SpecMasks", obj.SpecMasks);
                func("ResultExpr", obj.ResultExpr);
                func("TestResult", obj.TestResult);
                func("InheritGroup", obj.InheritGroup);
                func("Specs", obj.Specs);
                func("Enabled", obj.Enabled);
                func("MajorId", obj.MajorId);
                func("Ports", obj.Ports);
                func("Blocks", obj.Blocks);
                func("BlockNames", obj.BlockNames);
                func("Results", obj.Results);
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
        template <> struct traits< ::LTXC::UBI::UBITestGroup> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBITestGroup";
            static const size_t numElements = 1;
            static constexpr const char * names[1] = { "GetData", };
        };
    }
}
#endif

