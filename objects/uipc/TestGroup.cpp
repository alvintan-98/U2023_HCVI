#include "TestGroup.h"
#include "FlowNode.h"
#include "ObjectManager.h"

#include "UTL_OA_TestGroup.h"

#include "Test.hxx"
#include "UTL_UTest.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<TEST_GROUP_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<TestGroupServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<TEST_GROUP_OBJECT>::CreateObject(std::string const &)
        {
            throw std::runtime_error("TestGroup can not be created through UIPC");
        }

        UTL::TestGroup & TestGroupServantImpl::get()
        {
            return cast<UTL::TestGroup>();
        }

        TestGroupServantImpl::TestGroupServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }

        namespace
        {
            std::vector<std::string> GetBlockNamesVector(UTL::TestGroup const & obj)
            {
                std::vector<std::string> retVal;

                auto count = obj.GetNumberOfBlocks();
                retVal.reserve(count);
                for(decltype(count) it = 0; it < count; ++it)
                {
                    retVal.push_back(obj.GetBlockTitle(it).operator const char *());
                }

                return retVal;
            }


            std::vector<LTXC::ObjectAccess::TestGroupResult> GetResultsVector(UTL::TestGroup const & obj)
            {
                std::vector<LTXC::ObjectAccess::TestGroupResult> retVal;

                auto names = obj.GetCharacterizationResultNames();
                auto count = names.GetSize();
                retVal.reserve(count);
                for(decltype(count) it = 0; it < count; ++it)
                {
                    auto name = names[it];
                    const char * cname = name;

                    retVal.push_back(LTXC::ObjectAccess::TestGroupResult { 
                        cname,
                        obj.GetCharacterizationResultEnable(cname)
                    });
                }

                return retVal;
            }

            std::vector<ObjectData> GetSetupObjects(UTL_UTest & obj, evt_object_type type)
            {
                std::vector<ObjectData> ret;

                auto count = obj.GetNumOfSetupObjects(type);
                ret.reserve(count);
                for(decltype(count) it = 0; it < count; ++it)
                {
                    ObjectData data  = ObjectData();
                    BaseSymbol * ptr = obj.GetSetupObject(type, it);
                    if (ptr)
                        data = ObjectManagerServantImpl::instance()->serve(ptr);
                    ret.push_back(std::move(data));
                }

                return ret;
            }

            std::vector<TestGroupPort> GetPorts(UTL_UTest & obj, GetDataContext const & context)
            {
                std::vector<TestGroupPort> ret;

                auto exprCount = obj.GetNumOfPortExprs();
                auto actionCount = obj.GetNumOfPortActions();

                auto count = std::max(exprCount, actionCount);
                ret.reserve(count);
                for(decltype(count) it = 0; it < count; ++it)
                {
                    ExpressionValue exprVal {}, actionVal {};
                    if (it < exprCount)
                    {
                        auto * expr = obj.GetPortPtr(it);
                        if (expr)
                            exprVal = GetExpressionValues(expr, context);
                    }
                    if (it < actionCount)
                    {
                        auto * expr = obj.GetPortActionPtr(it);
                        if (expr)
                            actionVal = GetExpressionValues(expr, context);
                    }
                    ret.push_back(TestGroupPort{std::move(exprVal), std::move(actionVal)});
                }

                return ret;
            }

            std::vector<TestGroupBlock> GetBlocks(UTL_UTest & obj, GetDataContext const & context)
            {
                std::vector<TestGroupBlock> ret;

                auto count = obj.GetNumBlocks(false);
                ret.reserve(count);
                for(decltype(count) it = 0; it < count; ++it)
                {
                    TestGroupBlock block = TestGroupBlock();
                    UUT_Block * blockPtr = obj.GetBlock(it);
                    block.Title = blockPtr->GetTitle() ? : "";
                    block.Enabled = GetExpressionValues(blockPtr->GetEnableExpr(), context);
                    block.ExecObjectName = blockPtr->GetExecObjectName() ? : "";
                    block.Value = GetExpressionValues(blockPtr->GetValueExpr(), context);
                    block.Result = GetExpressionValues(blockPtr->GetResultExpr(), context);
                    block.ContinueOnFail = GetExpressionValues(blockPtr->GetContinueOnFailExpr(), context);
                    ret.push_back(std::move(block));
                }

                return ret;
            }

            ObjectData GetInheritGroup(UTL_UTest & obj)
            {
                ObjectData ret = ObjectData();

                if (!obj.IsInherited())
                    return ret;

                EVO_Test * test = obj.GetInheritsFrom();
                if (!test)
                    return ret;

                BaseSymbol * parent = test->GetTestGroupSharedFlowNodeParent();
                if (!parent)
                    return ret;

                ret = ObjectManagerServantImpl::instance()->serve(parent);

                return ret;
            }
        }

        AllTestGroupData TestGroupServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            EVO_SharedFlowNode * sharedNode = static_cast<EVO_SharedFlowNode*>(getBaseSymbol());
            if (!sharedNode->IsTestGroup())
                throw std::runtime_error("Invalid TestGroup");
            UTL_UTest * ptr = static_cast<UTL_UTest*>(sharedNode->GetExecuteObj());
            if (!ptr)
                throw std::runtime_error("Invalid TestGroup");
            if (ptr->GetType() != EV_UTEST)
                throw std::runtime_error("Invalid TestGroup");

            auto const & obj = get();

            AllTestGroupData ret = AllTestGroupData();

            ret.Name = sharedNode->GetName();
            ret.Comment = sharedNode->GetComment() ? : "";

            // Shmoo stuff
            ret.BlockNames = GetBlockNamesVector(obj);
            ret.Results = GetResultsVector(obj);

            EVO_FlowNode * node = sharedNode->GetFirstFlowNode();
            if (!node)
                throw std::runtime_error("TestGroup is invalid");

            auto nodeServant = GetObjectData(*uipcGetServer(), node);
            if (!nodeServant)
                throw std::runtime_error("TestGroup is invalid");

            auto nodePtr = std::dynamic_pointer_cast<FlowNodeServantImpl>(nodeServant->second);
            if (!nodePtr)
                throw std::runtime_error("TestGroup is invalid");

            auto & nodeObj = *nodePtr;

            // Copy what we want from the flownode data
            ret.Specs = std::move(nodeObj.GetSpecs(context));
            ret.Enabled = std::move(nodeObj.GetEnabled(context));
            ret.MajorId = std::move(nodeObj.GetMajorId(context));

            ret.EntryObjects = GetSetupObjects(*ptr, EVT_ON_ENTRY);
            ret.ExitObjects = GetSetupObjects(*ptr, EVT_ON_EXIT);
            ret.SpecMasks = GetSetupObjects(*ptr, EVT_MASK);

            ret.ResultExpr = GetExpressionValues(ptr->GetGlobalResultExpr(), context);

            ret.TestResult = GetExpressionValues(ptr->GetResultPtr(), context);

            ret.Ports = GetPorts(*ptr, context);

            ret.Blocks = GetBlocks(*ptr, context);

            ret.InheritGroup = GetInheritGroup(*ptr);

            ret.TransactionId = sharedNode->GetTransactionId();

            return ret;
        }

        std::vector<std::string> TestGroupServantImpl::GetBlockNames()
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto const & obj = get();
            return GetBlockNamesVector(obj);
        }

        void TestGroupServantImpl::RegisterResult(const std::string &name, bool enabled)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();

            obj.RegisterCharacterizationResult(name.c_str(), enabled);
        }

        void TestGroupServantImpl::DeleteResult(const std::string &name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();

            obj.DeleteCharacterizationResult(name.c_str());
        }
    }
}
