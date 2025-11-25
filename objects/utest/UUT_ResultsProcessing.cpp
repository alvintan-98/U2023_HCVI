#include <UTL_UTest.h>
#include <TestProg.hxx> // for EV_CURTP
#include <UTL_TMBaseExec.h>
#include <UTL_BaseMid.h>
#include "include/PrivacyEnum.h"

#include <sstream>

using namespace UTL;

//==============================================================================
// UUT_ResultsProcessing

UUT_ResultsProcessing::UUT_ResultsProcessing(UUT_Block* parent, const std::string &tagName)
    : BaseStatusObj(EV_UTEST_RESULTS_PROCESSING)
    , parent(parent)
    , tag()
    , tagIsLocal(true)
    , comment()
    , commentIsLocal(true)
    , exec()
    , execIsLocal(true)
    , enableIsLocal(true)
    , returnValueName("Result", BASE_SHARED_SHMINFO)
{
    UUT_Block *block = GetBlock();

    if ((tagName != "") && (block->TagIsValid(tagName)))
    {
        SetTag(tagName, false);
    }
    else
    {
        SetTag(block->GetNextResultsProcessingTagName(), false);
    }
}

// Refer UUT_Block copy constructor for argument description
UUT_ResultsProcessing::UUT_ResultsProcessing(const UUT_ResultsProcessing& other, UUT_Block& otherBlock, const char* newTag, bool inherit, bool maintainInheritance, bool doExecObjPropagation)
    : BaseStatusObj(EV_UTEST_RESULTS_PROCESSING)
    , parent(otherBlock)
    , comment(other.comment, BASE_SHARED_SHMINFO)
    , returnValueName("Result", BASE_SHARED_SHMINFO)
{
    if (!inherit && newTag && *newTag)
    {
        tag.SetString(newTag, BASE_SHARED_SHMINFO);
        tagIsLocal = true;
    }
    else
    {
        tag.SetString(other.tag.GetString(), BASE_SHARED_SHMINFO);
        tagIsLocal = !inherit;
    }

    // Create Enable expression
    Expr* enableExpr = nullptr;
    {
        const SharedString* argName = EV_CURTP->GetSharedStringTable().Submit(EV_SHARED_FLOWNODE, EVT_TEST_ENABLE_NAME);
        enable = new(BASE_SHARED_SHMINFO) Expr(*GetUTest()->GetTestGroupExprParent(), &otherBlock.GetSharedTitle(), argName, &tag);
        enable->SetParentLookupId(GetBlock()->GetLookupId());
        enable->FixType(EXPR_BOOLEAN);
        enableExpr = enable.dref();
    }

    if (inherit)
    {
        comment.strcpy(other.comment.dref(), BASE_SHARED_SHMINFO);
        commentIsLocal = false;

        if (enableExpr)
            enableExpr->Inherit(other.enable.dref()); // Inherit
        enableIsLocal = false;
    }
    else
    {
        commentIsLocal = true;
        enableIsLocal = true;
        if (enableExpr)
            *enableExpr = *other.GetEnableExpr(); // Copy
    }

    if (other.exec.IsNull())
    {
        return;
    }

    UTL_TMBaseExec* otherExec = other.exec.dref();
    UTL_BaseMid*    mid       = otherExec->GetMid();

    if (!mid)
        return;
        
    PutFunction(*mid);

    // inherit/copy the params
    if (inherit)
    {
        if (!exec.IsNull())
            exec->Inherit(*otherExec);
        execIsLocal = false;
    }
    else
    {
        // the "false" tells CopyParams that this is not for mid replacement
        exec->CopyParams(*otherExec, false, maintainInheritance);
        execIsLocal = true;
    }

    if (inherit)
    {
        // cout << "Constructor Inherit Create Expr (" << GetUTest()->GetTestGroupExprParent()->GetName() << "." << (const char*)(otherBlock.GetSharedTitle()) << "." << (const char*)returnValueName << "." << (const char*)tag << ")" << endl;
        Expr *expr = new(BASE_SHARED_SHMINFO) Expr(*GetUTest()->GetTestGroupExprParent(), &otherBlock.GetSharedTitle(), &returnValueName, &tag);
        expr->SetOutputExpr();
        expr->Inherit(other.GetReturnValue());
        returnValue = expr;
    }

    // // set all the entries in arrayOfArgIsLocal to false if inheriting, trueotherwise
    // // note that this has an entry for every arg because it is indexed with the arg
    // // index, but only the entries for the array-of args are meaningful
    // int numArgs = GetNumArgs();
    // arrayOfArgIsLocal.PreSize(numArgs - 1);
    // for (int i = 0; i < numArgs; i++)
    //     arrayOfArgIsLocal[i] = !inherit;
}

UUT_ResultsProcessing::~UUT_ResultsProcessing()
{
    comment.free();

    auto* midPtr = GetFunction();
    if (midPtr)
        midPtr->DelAncestor(GetUTest());

    if (!exec.IsNull())
    {
        exec.dref()->Destruct();
    }

    UUT_Block *block = GetBlock();
    block->ReleaseResultsProcessingTag(GetTag());

    if (!returnValue.IsNull()) {
        delete returnValue.dref();
        returnValue.SetNull();
    }
}

bool UUT_ResultsProcessing::SetTag(std::string const& tagArg, bool forInheritancePropagation)
{
    bool status = true;

    std::string currentTag = (tag.GetString()) ?: "";
    if (tagArg == currentTag)
    {
        // Setting the same value we already have.  Do nothing.  It's important
        // that we do this check and bail out in this case because TagIsValid
        // below would fail in this case.
        if (!forInheritancePropagation)
        {
            tagIsLocal = true;
        }
        return status; // true
    }

    UUT_Block *block = GetBlock();
    // We have to check the tag here, but we can't set it here.  If we set it
    // here and then do inheritance propagation below, the inherited RP will
    // detect that the incoming tag isn't valid (beacause it checks its parent)
    // and make its tag local instead of setting it.  Set the tag at the end of
    // the function later.
    bool okToSetTag = false;
    if (block->TagIsValid(tagArg))
    {
        okToSetTag = true;
    }
    else
    {
        if (forInheritancePropagation)
        {
            // Setting this tag was valid in the parent (otherwise we wouldn't
            // be receiving it), but it conflicts with one of our local tags.
            // We can't affect the parent, so what we need to do in this case
            // is make our tag local and be done with it.
            tagIsLocal = true;
            return status; // true
        }
        else
        {
            std::string currentBlockContext
                = GetUTest()->GetDisplayName() + std::string(".")
                + GetBlock()->GetTitle();
            std::string errorMessage = std::string("Provided tag name '") + tagArg
                + "' conflicts with another name within test block: " + currentBlockContext;
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorMessage.c_str(), "", __FILE__, __LINE__);
            status = false;
            return status;
        }
    }
    if (!forInheritancePropagation)
    {
        tagIsLocal = true;
    }
    auto execPtr = exec.dref();
    if (execPtr)
    {
        // We have to update the expressions on the exec, so destroy it and
        // recreate it.
        UTL_FuncDescriptor* func = execPtr->GetFuncDescriptor();
        PutFunction(*func, forInheritancePropagation);
        execPtr->Destruct();
    }

    UTL_UTest* utest = GetUTest();
    if ((status) && (utest->NumInheritsFromMe() > 0)
        && (Expr::GetProcessType() != EXPR_PROC_LOADER)
    ) {
        int numResultsProcessing = block->GetNumResultsProcessing();
        int blockRpIndex = 0;
        for (int rpIndex = 0; rpIndex < numResultsProcessing; ++rpIndex)
        {
            if (block->GetResultsProcessing(rpIndex) == this)
            {
                blockRpIndex = rpIndex;
                break;
            }
        }

        int numInherits = utest->NumInheritsFromMe();
        for (int fromMe = 0; fromMe < numInherits; ++fromMe)
        {
            UTL_UTest* inheritsFromMe      = (UTL_UTest*)(utest->GetInheritsFromMe(fromMe));
            UUT_Block* inheritsFromMeBlock = inheritsFromMe->GetBlock(block->GetBlockNumber());
            status &= inheritsFromMeBlock->SetResultsProcessingTagName(blockRpIndex, tagArg.c_str(), true);
        }
    }

    if (okToSetTag == true)
    {
        tag.SetString(tagArg.c_str(), BASE_SHARED_SHMINFO);
        block->ReleaseResultsProcessingTag(currentTag);
    }

    // Create the "Result" expression to hold the output.
    // TODO: Save/Restore previous value of result
    // cout << "SetTag Create Expr (" << GetUTest()->GetTestGroupExprParent()->GetName() << "." << (const char*)(parent->GetSharedTitle()) << "." << (const char*)returnValueName << "." << (const char*)tag << ")" << endl;
    Expr *expr = new(BASE_SHARED_SHMINFO) Expr(*GetUTest()->GetTestGroupExprParent(), &parent->GetSharedTitle(), &returnValueName, &tag);
    expr->SetOutputExpr();
    expr->Change("&#");
    expr->SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
    expr->JamType("TM_RESULT:");
    expr->FixType("TM_RESULT:");
    expr->SetRunTimeVariant();
    expr->SetStatusFlag(FIXED_LIMITED_PERSISTANCE);
    expr->SetPersistance(PERSIST_DEVICE);
    returnValue = expr;

    // configure enable expression
    // TODO: Save/Restore previous value of enable
    const SharedString* argName = EV_CURTP->GetSharedStringTable().Submit(EV_SHARED_FLOWNODE, EVT_TEST_ENABLE_NAME);
    enable = new(BASE_SHARED_SHMINFO) Expr(*GetUTest()->GetTestGroupExprParent(), &parent->GetSharedTitle(), argName, &tag);
    enable->FixType(EXPR_BOOLEAN);
    enable->Change("TRUE");
    enable->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    // TODO: Update the block expr changed function to respond to this expression if necessary
    enable->SetParentLookupId(block->GetLookupId());

    return status;
}

std::string UUT_ResultsProcessing::GetTag()
{
    return tag.GetString() ?: "";
}

const char* UUT_ResultsProcessing::GetTagCStr()
{
    return tag.GetString();
}

void UUT_ResultsProcessing::SetComment(std::string const& commentArg, bool forInheritancePropagation)
{
    comment.strcpy(commentArg.c_str(), BASE_SHARED_SHMINFO);
    if (!forInheritancePropagation)
    {
        commentIsLocal = true;
    }
}

std::string UUT_ResultsProcessing::GetComment()
{
    return comment.dref() ?: "";
}

const char* UUT_ResultsProcessing::GetFunctionName() const
{
    UTL_BaseMid* mid = GetFunction();
    if (mid)
        return mid->GetName();
    return nullptr;
}

UTL_BaseMid* UUT_ResultsProcessing::GetFunction() const
{
    auto execObject = exec.dref();
    if (execObject)
        return execObject->GetMid();
    return nullptr;
}

// At load time we don't make the cell matrix
bool UUT_ResultsProcessing::PutFunction(const char* objName)
{
    bool status = true;

    if (objName == NULL || *objName == '\0')
    {
        ClearFunction();
    }
    else
    {
        BaseSymbol* baseSym = TR_FindSymbol(objName);

        if (baseSym != NULL && baseSym->GetType() == EV_MID_FUNC_DESCRIPTOR)
        {
            status = PutFunction(*(UTL_BaseMid*)baseSym);
        }
        else
        {
            status = false;
        }
    }

    return status;
}

bool UUT_ResultsProcessing::PutFunction(UTL_BaseMid& mid, bool forInheritancePropagation)
{
    bool status = true;

    if (mid.GetType() != EV_MID_FUNC_DESCRIPTOR)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
            "Attempted to put a non function call exec into a result processing function.",
            "", __FILE__, __LINE__);
        return false;
    }
    // UTL_FuncDescriptor *functionDescriptor = dynamic_cast<UTL_FuncDescriptor*>(&mid);
    UTL_FuncDescriptor *functionDescriptor = (UTL_FuncDescriptor *)&mid;
    std::string returnType = (functionDescriptor->GetReturnTypeStr() ? functionDescriptor->GetReturnTypeStr() : "");
    if (!returnType.empty() && returnType != "EnumM<TM_RESULT>")
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
            "Attempted to put a function call exec without a EnumM<TM_RESULT> return type into a result processing function.",
            "", __FILE__, __LINE__);
        return false;
    }

    // failParamIndex = -1; // clear

    if (!forInheritancePropagation)
    {
        execIsLocal = true;
    }
    UTL_ResultsProcessingExec* oldExecObject = exec.dref();

    // make the new exec object
    UTL_ResultsProcessingExec* newExecObject = NULL;

    // UUT_Block uses the block number + 1 when allocating UTL_FuncCallExec
    // objects, so we'll use that pattern here too.
    newExecObject = new (BASE_SHARED_SHMINFO) UTL_ResultsProcessingExec(
        *GetUTest(),
        (UTL_FuncDescriptor&)mid,
        GetBlock()->GetBlockNumber() + 1,
        &GetBlock()->GetSharedTitle(),
        &tag);


    // bool differentObject = true;
    if (newExecObject != NULL)
    {
        // Copy parameters from the old exec or from the inheritance parent
        UTL_TMBaseExec* inheritedFromExec = NULL;
        if (oldExecObject)
        {
            // copy matching arg expressions from old to new exec object
            // the first "true" tells CopyParams that this is mid replacement
            // the second "true" tells CopyParams that the inheritance should be maintained
            newExecObject->CopyParams(*oldExecObject, true, true, inheritedFromExec);

            // this cleans up the resultsProcessingFunctionCalls[index], the display-if array, the cell matrix,
            // and removes the test as an ancestor of the mid
            // Clear the value and results fields only if the object name has changed
            string newName(newExecObject->GetName() ?: "");
            string oldName(oldExecObject->GetName() ?: "");
            // differentObject = oldName != newName;
            // ClearExecObject(oldName != newName);
        }

        // Update the exec object
        exec = newExecObject;
        mid.AddAncestor(GetUTest());
    }

    return status;
}

void UUT_ResultsProcessing::ReplaceFunction(UTL_BaseMid& oldExec, UTL_BaseMid& newExec)
{
    UTL_BaseMid* cur = GetFunction();
    if (cur == &oldExec)
    {
        PutFunction(newExec);
    }
}

bool UUT_ResultsProcessing::ClearFunction(bool clearReturnValue)
{
    bool containedArgs = false;
    if (exec.IsNull())
    {
        return containedArgs;
    }

    // this is used below to determine if there are cells that need
    // to be cleared in the matrix
    containedArgs = GetNumParams() > 0 ? true : false;

    // now clean up
    UTL_BaseMid* oldMid = exec->GetMid();
    if (oldMid != NULL)
    {
        oldMid->DelAncestor(GetUTest());
    }

    exec->Destruct();
    exec.SetNull();

    if (clearReturnValue)
    {
        Expr* expr = GetReturnValue();
        if (expr)
        {
            expr->SetOutputExpr();
            expr->Change("&#");
            expr->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
            expr->JamType("TM_RESULT:");
            expr->FixType("TM_RESULT:");
        }
    }

    return containedArgs;
}

UTL_UTest* UUT_ResultsProcessing::GetUTest()
{
    return parent->GetParent();
}

UUT_Block* UUT_ResultsProcessing::GetBlock()
{
    return parent.dref();
}

void UUT_ResultsProcessing::DebugDump(FILE* file, unsigned int indent, int idx)
{
    fprintf(file, "%sResultsProcessing[%d]\n", Indent(indent), idx);
    fprintf(file, "%sTag         = %s\n", Indent(indent + 1), GetTag().c_str());
    fprintf(file, "%sComment     = %s\n", Indent(indent + 1), GetComment().c_str());

    if (exec.IsNull())
    {
        fprintf(file, "%sExec is Null.\n", Indent(indent + 1));
    }
    else
    {
        exec->DebugDump(file, indent + 1);
    }
}

int UUT_ResultsProcessing::GetNumParams() const
{
    int numParams = 0;

    if (!exec.IsNull())
    {
        numParams = exec->GetNumParams();
    }

    return numParams;
}

bool UUT_ResultsProcessing::ParamIsExpr(int which) const
{
    bool isExpr = false;

    if (!exec.IsNull())
    {
        isExpr = exec->ParamIsExpr(which);
    }

    return isExpr;
}

bool UUT_ResultsProcessing::ParamIsArray(int which) const
{
    bool isArray = false;

    if (!exec.IsNull())
    {
        isArray = exec->ParamIsArray(which);
    }

    return isArray;
}

int UUT_ResultsProcessing::GetParamArrayLen(int which) const
{
    int arrayLength = -1;

    if (!exec.IsNull())
    {
        arrayLength = exec->GetParamArrayLen(which);
    }

    return arrayLength;
}

UTL::SV_TYPE UUT_ResultsProcessing::GetParamSVType(int which) const
{
    SV_TYPE svType = SV_TYPE_NONE;

    if (!exec.IsNull())
    {
        UTL_BaseMid* mid = exec->GetMid();
        if (mid != NULL)
        {
            svType = mid->GetParamSVType(which);
        }
    }

    return svType;
}

UTL::SV_CONFIG UUT_ResultsProcessing::GetParamSVConfig(int which) const
{
    SV_CONFIG svConfig = SV_CONFIG_NONE;

    if (!exec.IsNull())
    {
        UTL_BaseMid* mid = exec->GetMid();
        if (mid != NULL)
        {
            svConfig = mid->GetParamSVConfig(which);
        }
    }

    return svConfig;
}

const std::type_info* UUT_ResultsProcessing::GetParamTypeInfo(int which) const
{
    const type_info *typeInfo = NULL;

    if (!exec.IsNull())
    {
        UTL_BaseMid* mid = exec->GetMid();
        if (mid != NULL)    
        {
            typeInfo = mid->GetParamTypeInfo(which);
        }
    }

    return typeInfo;
}

const char* UUT_ResultsProcessing::GetParamTypeStr(int which) const
{
    const char *typeStr = NULL;

    if (!exec.IsNull())
    {
        UTL_BaseMid* mid = exec->GetMid();
        if (mid != NULL)    
        {
            typeStr = mid->GetParamTypeStr(which);
        }
    }

    return typeStr;
}

Expr* UUT_ResultsProcessing::GetParam(int paramIndex, int arrayIndex) const
{
    Expr *expr = NULL;

    if (!exec.IsNull())
    {
        expr = exec->GetParam(paramIndex, arrayIndex);
    }

    return expr;
}

const ExprType &UUT_ResultsProcessing::GetParamType(int paramIndex) const
{
    static ExprType staticExprType;

    if (!exec.IsNull())
    {
        return exec->GetParamType(paramIndex);
    }

    return staticExprType;
}

ExprFinderMetaObject* UUT_ResultsProcessing::GetParamFinders(int paramIndex) const
{
    ExprFinderMetaObject *finders = NULL;
    if (!exec.IsNull())
    {
        finders = exec->GetParamFinderMetaData(paramIndex);
    }

    return finders;
}

const char* UUT_ResultsProcessing::GetParamName(int which) const
{
    const char *parameterName = NULL;
    if (!exec.IsNull())
    {
        parameterName = exec->GetParamName(which);
    }

    return parameterName;
}

const char* UUT_ResultsProcessing::GetParamExprStr(int which,
                            ev_ExprDisplayMode displayMode) const
{
    return GetParamExprStr(which, -1, displayMode);
}

const char* UUT_ResultsProcessing::GetParamExprStr(int paramIndex, int arrayIndex,
                            ev_ExprDisplayMode displayMode) const
{
    const char *exprStr = NULL;

    Expr *expr = GetParam(paramIndex, arrayIndex);
    if (expr != NULL)
    {
        exprStr = expr->DisplayCell(displayMode);
    }

    return exprStr;
}

bool UUT_ResultsProcessing::ChangeParamExpr(const char *newValue, int paramIndex, int arrayIndex)
{
    bool status = false;
    if (!exec.IsNull())
    {
        // this function will add "&" or "@" appropriately based on the expr type
        // if not appropriate, returns given string
        Expr *expr = exec->GetParam(paramIndex, arrayIndex);
        const char *updatedValueStr = expr->GetObjectRefExprStr(newValue);

        status = exec->ChangeParamExpr(updatedValueStr, paramIndex, arrayIndex);
    }

    return status;
}

bool UUT_ResultsProcessing::Valid() const
{
    // true if the function exec object is set, and all the input parameters have values
    bool valid = false;
    if (!exec.IsNull())
    {
        // for now just let valid mean it has a function
        // if all the input args also need to have values, then need to add some api 
        // to UTL_TMBaseExec 
        valid = true;
        // valid = exec.InputParamsAllSet();
    }

    return valid;
}

UTL::SV_TYPE UUT_ResultsProcessing::GetReturnSVType() const
{
    SV_TYPE svType = SV_TYPE_NONE;

    UTL_FuncDescriptor *midPtr = dynamic_cast<UTL_FuncDescriptor*>(GetFunction());
    if (midPtr != NULL)
    {
        svType = midPtr->GetReturnSVType();
    }

    return svType;
}

UTL::SV_CONFIG UUT_ResultsProcessing::GetReturnSVConfig() const
{
    SV_CONFIG svConfig = SV_CONFIG_NONE;

    UTL_FuncDescriptor *midPtr = dynamic_cast<UTL_FuncDescriptor*>(GetFunction());
    if (midPtr != NULL)
    {
        svConfig = midPtr->GetReturnSVConfig();
    }

    return svConfig;
}

UTL::EnumM<TM_RESULT> UUT_ResultsProcessing::Execute()
{
    UTL_ResultsProcessingExec *rpExec = GetExecObjectForLoad();
    if (rpExec)
    {
        ProfilerTimer pt("ResultsProcessing Row", __FILE__, __LINE__, rpExec->GetName());
        if (rpExec->Execute())
        {
            const UTL::EnumM<TM_RESULT> &functionCallReturnValue = rpExec->GetReturnValue().GetEnumM();
            if (BasicVarToOutputExpr(functionCallReturnValue, *returnValue.dref()))
                return functionCallReturnValue;
        }
    }
    // If we made it this far, the execution failed.
    return UTL::EnumM<TM_RESULT>(TM_FAIL);
}

bool UUT_ResultsProcessing::HasAnyLocalExpr() const
{
    // if we are still here, then the built-in args are all inherited
    // so if there is no exec object, then there are no params, so there is nothing local
    if (exec.IsNull())
    {
        return false;
    }
    const Expr* enableExpr = GetEnableExpr();
    if (enableExpr && enableExpr->IsValueLocal())
        return true;

    // now check the params
    int numParams = exec->GetNumParams();
    for (int paramIndex = 0; paramIndex < numParams; ++paramIndex)
    {
        // ResultsProcessing objects don't support ArrayOf parameters, so no
        // need to check for that.
        if (exec->ParamIsExpr(paramIndex))
        {
            Expr* expr = exec->GetParam(paramIndex);
            if ((expr) && (expr->IsValueLocal()))
            {
                return true;
            }
        }
    }

    return false;
}

bool UUT_ResultsProcessing::IsParamLocal(int paramIndex) const
{
    int numParams = exec->GetNumParams();
    if (paramIndex < 0 || paramIndex >= numParams)
        return false;

    Expr* ee = exec->GetParam(paramIndex);
    if (!ee)
        return false;
    
    return ee->IsValueLocal();
}

bool UUT_ResultsProcessing::IsLocal() const
{
    bool anyLocals = (tagIsLocal || commentIsLocal || execIsLocal || enableIsLocal);
    return ((anyLocals) || (HasAnyLocalExpr()));
}

void UUT_ResultsProcessing::Inherit(UUT_Block* otherBlock, UUT_ResultsProcessing* otherResultsProcessing)
{
    tag.SetString(otherResultsProcessing->tag.GetString(), BASE_SHARED_SHMINFO);
    tagIsLocal = false;

    comment.strcpy(otherResultsProcessing->comment.dref(), BASE_SHARED_SHMINFO);
    commentIsLocal = false;

    if (!exec.IsNull() && !otherResultsProcessing->exec.IsNull())
        exec->Inherit(*otherResultsProcessing->exec.dref());
    execIsLocal = false;

    if (otherResultsProcessing->GetEnableExpr())
    {
        Expr *expr = new (BASE_SHARED_SHMINFO) Expr(*GetUTest()->GetTestGroupExprParent(), &otherBlock->GetSharedTitle(), &returnValueName, &tag);
        expr->Inherit(otherResultsProcessing->GetEnableExpr());
        enable = expr;
    }

    // cout << "Inherit function Create Expr (" << GetUTest()->GetTestGroupExprParent()->GetName() << "." << ((const char *)otherBlock->GetSharedTitle()) << "." << (const char*)returnValueName << "." << (const char*)tag << ")" << endl;
    Expr* expr = new (BASE_SHARED_SHMINFO) Expr(*GetUTest()->GetTestGroupExprParent(), &otherBlock->GetSharedTitle(), &returnValueName, &tag);
    expr->SetOutputExpr();
    expr->Inherit(otherResultsProcessing->GetReturnValue());
    returnValue = expr;
}

void UUT_ResultsProcessing::Disinherit()
{
    tagIsLocal = true;
    commentIsLocal = true;
    enableIsLocal = true;
    Expr* enableExpr = GetEnableExpr();
    if (enableExpr)
        enableExpr->MakeInheritedValueLocal();

    if (!exec.IsNull())
    {
        exec->Disinherit();
        execIsLocal = true;
    }
}

void UUT_ResultsProcessing::MakeLocal()
{
    tagIsLocal = true;
    commentIsLocal = true;
    // TODO: Is the local flag redundant with the expression IsLocal?
    enableIsLocal = true;
    Expr* enableExpr = GetEnableExpr();
    if (enableExpr)
        enableExpr->MakeInheritedValueLocal();

    if (!exec.IsNull())
    {
        exec->MakeLocal();
        execIsLocal = true;
    }
}

bool UUT_ResultsProcessing::SetEnableExpr(const char* inputValue, bool forInheritancePropagation)
{
    if (!inputValue || *inputValue == '\0')
        return false;

    std::string containerString = inputValue;
    if (containerString != "TRUE" && containerString != "FALSE")
        return false;

    SetEnable((containerString == "TRUE" ? true : false), forInheritancePropagation);
    return true;
}

bool UUT_ResultsProcessing::IsEnabled() const
{
    const Expr* enableExpr = GetEnableExpr();
    return (enableExpr ? (bool)enableExpr->GetIntValue() : false);
}

void UUT_ResultsProcessing::SetEnable(bool enabled, bool forInheritancePropagation)
{
    Expr* enableExpr = GetEnableExpr();
    if (!enableExpr)
    {
        const SharedString* argName = EV_CURTP->GetSharedStringTable().Submit(EV_SHARED_FLOWNODE, EVT_TEST_ENABLE_NAME);
        enable = new(BASE_SHARED_SHMINFO) Expr(*GetUTest()->GetTestGroupExprParent(), &parent->GetSharedTitle(), argName, &tag);
        enable->FixType(EXPR_BOOLEAN);
        enable->SetParentLookupId(GetBlock()->GetLookupId());
        enableExpr = GetEnableExpr();
    }

    const char* enabledStr = (enabled ? "TRUE" : "FALSE");
    enableExpr->Change(enabledStr);

    if (!forInheritancePropagation)
    {
        enableExpr->MakeInheritedValueLocal();
        enableIsLocal = true;
    }
}

