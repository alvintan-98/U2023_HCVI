//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UUT_Block.cpp
// Created: Jul 03, 2007
// Description:
//

#include <UTL_UTest.h>
#include <TestProg.hxx> // for EV_CURTP
#include <UTL_TMBaseExec.h>
#include <UTL_BaseMid.h>
#include "include/PrivacyEnum.h"


using namespace UTL;

////////////////////////////////////////////////////////////////////////////////
//
//  struct UUTB_BuiltInArgInfo
//
////////////////////////////////////////////////////////////////////////////////


//------------------------------------------------------------------------------
// Static initializer for the ArgInfo array.
//
// Note that I'm setting the expression id's to be the negative of the
// index minus 1 -- can't just negate the index because 0 means there is no id
// Note that for the names I took the defines that Test.hxx has -- but "Value" is in
// EVO_ETest.hxx, so just hard code it for now unless I find some other context where
// I need it.
//
UUTB_BuiltInArgInfo UUTB_BuiltInArgInfo::ArgInfo[NUM_ARGS] = {
    //  argId,     name,       typeString, exprType, isInput, defaultValue, exprParentId
    {ENABLE, EVT_TEST_ENABLE_NAME, "", EXPR_BOOLEAN, true, "TRUE", -ENABLE - 1},
    {VALUE, "Value", "", EXPR_NONE, false, "", -VALUE - 1},
    {RESULT, EVT_TEST_RESULT_NAME, "TM_RESULT:", EXPR_ENUM, false, "TM_RESULT:TM_NOTEST", -RESULT - 1},
    {CONTINUE_ON_FAIL, EVT_TEST_CONTINUE_ON_FAIL_NAME, "", EXPR_BOOLEAN, true, "FALSE",
     -CONTINUE_ON_FAIL - 1}};

int UUT_Block::DEVICE_SETUP_PADDING_ROWS = 2;
int UUT_Block::AFTER_SETUP_PADDING_ROW = 1;


//------------------------------------------------------------------------------
// Expression type initialization
//
// Some expression types require initialization of expression tables such as enums
// and units, and/or the presence of shared memory.  So the static initializer above
// initializes the ExprType variable only with its fundemental type, and contains a
// string for more specific type configuration if needed.
void UUTB_BuiltInArgInfo::InitializeExprTypes()
{
    static bool initialized = false;

    if (!initialized)
    {
        for (int arg = 0; arg < NUM_ARGS; arg++)
            ArgInfo[arg].InitializeExprType();

        initialized = true;
    }
}

void UUTB_BuiltInArgInfo::InitializeExprType()
{
    if (!typeString.empty())
        exprType.SetType(typeString.c_str());
}


//------------------------------------------------------------------------------
bool UUTB_BuiltInArgInfo::IsValid() const
{
    return (argId > INVALID_ARG_ID && argId < NUM_ARGS);
}


//------------------------------------------------------------------------------
const char* UUTB_BuiltInArgInfo::GetName() const
{
    return name.c_str();
}

//------------------------------------------------------------------------------
const SharedString* UUTB_BuiltInArgInfo::GetNameSharedString() const
{
    // Note: The only test type that presently uses the built-in args is the EV_UTEST,
    // so that is simply hardcoded in the shared string request below. If in the future
    // there are other types that use these args, then the type will need to be passed in.
    return EV_CURTP->GetSharedStringTable().Submit(EV_SHARED_FLOWNODE, name.c_str());
}


//------------------------------------------------------------------------------
// Local static variable for GetInfo to return if passed a bad index
//
static UUTB_BuiltInArgInfo INVALID_ARG_INFO = {UUTB_BuiltInArgInfo::INVALID_ARG_ID, "", "", EXPR_NONE, false, "", 0};


//------------------------------------------------------------------------------
const UUTB_BuiltInArgInfo& UUTB_BuiltInArgInfo::GetInfo(int which)
{
    InitializeExprTypes();

    if (which > INVALID_ARG_ID && which < NUM_ARGS)
        return ArgInfo[which];
    else
        return INVALID_ARG_INFO;
}

const UUTB_BuiltInArgInfo& UUTB_BuiltInArgInfo::GetInfo(ArgIdentifier which)
{
    return GetInfo((int)which);
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UUTB_BuiltInArgs
//
////////////////////////////////////////////////////////////////////////////////


//------------------------------------------------------------------------------
UUTB_BuiltInArgs::UUTB_BuiltInArgs(UUT_Block* parentBlock)
    : parent(parentBlock)
{
    const SharedString& blockTitle = parentBlock->GetSharedTitle();

    for (int arg = 0; arg < NUM_ARGS; arg++)
    {
        const UUTB_BuiltInArgInfo& argInfo = UUTB_BuiltInArgInfo::GetInfo(arg);

        const SharedString* argName = argInfo.GetNameSharedString();
        Expr*               expr    = new (BASE_SHMINFO) Expr(*parentBlock->GetParent()->GetTestGroupExprParent(), &blockTitle, argName);

        args[arg] = expr;
        RestoreExprDefault((UUTB_BuiltInArgInfo::ArgIdentifier)arg);

        // The parent id is the block number + 1, and then the block has to look for the
        // expr when SetExprChange is called. The only thing the block cares about at
        // present is if a parameter changes 1) for display-if updates and 2) so the
        // method knows it has to param check the next time it executes.
        // Neither of those apply to the built-in args, so for now don't set the parent id.
        expr->SetParentLookupId(parentBlock->GetLookupId());
    }
}


//------------------------------------------------------------------------------
UUTB_BuiltInArgs::~UUTB_BuiltInArgs()
{
    // delete the argument expressions
    for (int arg = 0; arg < NUM_ARGS; arg++)
    {
        delete args[arg].dref();
    }
}


//------------------------------------------------------------------------------
UUTB_BuiltInArgs& UUTB_BuiltInArgs::operator=(const UUTB_BuiltInArgs& other)
{
    const SharedString& blockTitle = parent->GetSharedTitle();

    for (int arg = 0; arg < NUM_ARGS; arg++)
    {
        if (!other.args[arg]->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        {
            const UUTB_BuiltInArgInfo& argInfo = UUTB_BuiltInArgInfo::GetInfo(arg);
            const SharedString*        argName = argInfo.GetNameSharedString();

            Expr* expr = args[arg].dref();
            *expr      = *other.args[arg].dref();
        }
    }

    return *this;
}


//------------------------------------------------------------------------------
Expr* UUTB_BuiltInArgs::GetExpr(int which) const
{
    Expr* expr = NULL;

    if (which >= 0 && which < NUM_ARGS)
        expr = args[which].dref();

    return expr;
}

const ExprType& UUTB_BuiltInArgs::GetExprType(int which) const
{
    static ExprType            default_rtn;
    const UUTB_BuiltInArgInfo& argInfo = UUTB_BuiltInArgInfo::GetInfo(which);

    if (which >= 0 && which < NUM_ARGS)
        return argInfo.exprType;

    return default_rtn;
}


//------------------------------------------------------------------------------
Expr* UUTB_BuiltInArgs::GetExpr(UUTB_BuiltInArgInfo::ArgIdentifier argId) const
{
    return GetExpr((int)argId);
}


//------------------------------------------------------------------------------
bool UUTB_BuiltInArgs::ChangeExpr(int which, const char* newValue)
{
    bool changeSucceeded = false;

    Expr* expr = GetExpr(which);
    if (expr != NULL)
    {
        // if they are clearing the expr, and this is one of the output expr,
        // then restore it to its default
        // note I know the argInfo is good and that which is a valid ArgIdentifer value
        // because GetExpr gave me an expression
        const UUTB_BuiltInArgInfo& argInfo = UUTB_BuiltInArgInfo::GetInfo(which);
        if ((newValue == NULL || *newValue == '\0') && !argInfo.isInput)
        {
            RestoreExprDefault((UUTB_BuiltInArgInfo::ArgIdentifier)which);
            changeSucceeded = true;
        }
        else
            changeSucceeded = expr->Change(newValue);
    }

    return changeSucceeded;
}


//------------------------------------------------------------------------------
void UUTB_BuiltInArgs::RestoreExprDefault(int which, bool execIsFunction)
{
    Expr* expr = GetExpr(which);
    if (expr != NULL)
    {
        const UUTB_BuiltInArgInfo& argInfo = UUTB_BuiltInArgInfo::GetInfo(which);

        // This is what I did in the per-column args in EVO_OldTest that I mimicked from
        // EVO_Test::SetExprAttributes -- I don't know if I need it all or not but it is
        // a good starting point
        bool doOutput = !argInfo.isInput;
        if (argInfo.isInput)
        {
            expr->FixType(argInfo.exprType);
            expr->Change(argInfo.defaultValue.c_str());
        }
        else if (execIsFunction && which == UUTB_BuiltInArgInfo::RESULT)
        {
            // see if Value's type is TM_RESULT
            Expr* valExpr = GetExpr(UUTB_BuiltInArgInfo::VALUE);
            if (valExpr != NULL && ExprTypeIsTmResult(valExpr->GetExprTypeParse()))
            {
                expr->Reset();
                expr->FixType(argInfo.exprType);
                expr->Change("..Value");
                doOutput = false;
            }
        }

        if (doOutput)
        {
            bool isSureTest = parent->GetIsSureTest();
            expr->Reset();
            expr->SetOutputExpr();
            expr->JamType(argInfo.exprType);
            expr->Change((isSureTest && argInfo.argId == UUTB_BuiltInArgInfo::VALUE) ? "&#" : "#");
            expr->SetRunTimeVariant();
            expr->SetStatusFlag(FIXED_LIMITED_PERSISTANCE);
            expr->SetPersistance(PERSIST_DEVICE);

            if (argInfo.exprType.GetType() != EXPR_NONE)
                expr->FixType(argInfo.exprType);

            expr->SetNeedsParse(); // JamType doesn't set this and we may have changed the type

            expr->Jam(argInfo.defaultValue.c_str());
        }
        expr->SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
    }
}


//------------------------------------------------------------------------------
void UUTB_BuiltInArgs::RestoreExprDefault(UUTB_BuiltInArgInfo::ArgIdentifier argId,
                                          bool                               execIsFunction)
{
    RestoreExprDefault((int)argId, execIsFunction);
}


//------------------------------------------------------------------------------
const char* UUTB_BuiltInArgs::GetArgName(int which)
{
    const char*                argName = NULL;
    const UUTB_BuiltInArgInfo& argInfo = UUTB_BuiltInArgInfo::GetInfo(which);
    if (argInfo.IsValid())
        argName = argInfo.GetName();

    return argName;
}


//------------------------------------------------------------------------------
void UUTB_BuiltInArgs::Inherit(const UUTB_BuiltInArgs& inheritFrom)
{
    for (int arg = 0; arg < NUM_ARGS; arg++)
    {
        Expr* expr = args[arg].dref();
        expr->Inherit(inheritFrom.args[arg].dref());
    }
}

void UUTB_BuiltInArgs::Disinherit()
{
    for (int arg = 0; arg < NUM_ARGS; arg++)
    {
        Expr* expr = args[arg].dref();
        expr->Disinherit();
    }
}

void UUTB_BuiltInArgs::MakeLocal()
{
    for (int arg = 0; arg < NUM_ARGS; arg++)
    {
        Expr* expr = args[arg].dref();
        expr->Disinherit();
    }
}

bool UUTB_BuiltInArgs::HasAnyLocalExpr() const
{
    for (int arg = 0; arg < NUM_ARGS; arg++)
    {
        Expr* expr = args[arg].dref();
        if (expr->IsValueLocal())
            return true;
    }

    return false;
}


void UUTB_BuiltInArgs::DoInheritanceBookeepingAfterClone(const UUTB_BuiltInArgs& other)
{
    for (int arg = 0; arg < NUM_ARGS; arg++)
    {
        Expr* expr      = args[arg].dref();
        Expr* otherExpr = other.args[arg].dref();
        expr->DoInheritanceBookeepingAfterClone(otherExpr);
    }
}


//------------------------------------------------------------------------------
void UUTB_BuiltInArgs::DebugDump(FILE* file, unsigned int indent) const
{
    fprintf(file, "%sBlock built-in args:\n", BaseSharedObject::Indent(indent));
    for (int arg = 0; arg < NUM_ARGS; arg++)
    {
        fprintf(file, "%s%s: Expr: ",
                BaseSharedObject::Indent(indent + 1),
                GetArgName(arg));
        Expr* expr = args[arg].dref();
        if (expr == NULL)
            fprintf(file, "is NULL");
        else
            fprintf(file, "%s (%s)", expr->GetValue(NATURAL_FORMAT), expr->to_cmd_line());
        fprintf(file, "\n");
    }
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UUT_Block
//
////////////////////////////////////////////////////////////////////////////////

UUT_ParamDisplayIf::UUT_ParamDisplayIf(UTL_UTestPtr&       parent,
                                       const SharedString* blockName, int lookupId,
                                       const char* exprStr)
    : isDisplayed(false)
    , displayIfExpr(*(parent->GetTestGroupExprParent()), blockName)
{
    if (exprStr != NULL)
    {
        displayIfExpr.Change(exprStr);
        SetExprLookupId(lookupId);
    }
}


UUT_ParamDisplayIf::~UUT_ParamDisplayIf()
{
}


bool UUT_ParamDisplayIf::DisplayParam()
{
    bool display = false;

    int val = displayIfExpr.GetIntValue();
    if (displayIfExpr.GetFundementalType() == EXPR_BOOLEAN && val == 1)
        display = true;

    return display;
}


void UUT_ParamDisplayIf::SetExprLookupId(int lookupId)
{
    displayIfExpr.SetParentLookupId(lookupId);
}


// dnguyen_UTL125834
void UUT_ParamDisplayIf::DebugDump(FILE* file, unsigned int indent)
{
    fprintf(file, "%sParamDisplayIf::\n", BaseSharedObject::Indent(indent));
    fprintf(file, "%sisDisplay = %s\n", BaseSharedObject::Indent(indent + 1), BooleanName(isDisplayed));
    fprintf(file, "%sCondition statement (%s) is %s\n", BaseSharedObject::Indent(indent + 1), displayIfExpr.GetString(),
            BooleanName(DisplayParam()));
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UUT_Block
//
////////////////////////////////////////////////////////////////////////////////


int UUT_Block::InvalidBlockNumber = -1;


//------------------------------------------------------------------------------
// This UUT_Block constructor is in UUT_BlockToolCells so that it can pass in
// the static matrix defined there to the cellInfoMatrix constructor.
//
// UUT_Block::UUT_Block(UTL_UTest &parentTest);


//------------------------------------------------------------------------------
UUT_Block::~UUT_Block()
{
    UTL_UTest* parent = GetParent();
    if (!execObject.IsNull())
    {
        // Clear the display-if array
        int numArgs = execObject->GetNumParams();
        for (int i = 0; i < numArgs; i++)
        {
            if (!paramDisplayIf[i].IsNull())
            {
                UUT_ParamDisplayIf* displayIf = paramDisplayIf[i].dref();
                delete displayIf;
                paramDisplayIf[i].SetNull();
            }
        }

        UTL_BaseMid* midPtr = GetExecObject();
        if (midPtr != NULL)
            midPtr->DelAncestor(parent);

        execObject.dref()->Destruct();
        execObject.SetNull();
    }

    if (execObjectName.dref())
        execObjectName.free();

    // clear out the mid in the flow nodes for this block
    SyncFlowNodeToMid();

    EV_CURTP->UnSetActiveTestBlock();
    if (!BlockBPSet.IsNull())
    {
        BlockBPSet.free();
    }

    ClearDeviceSetup();
    ClearExit();

    int num = GetNumResultsProcessing();
    for (int idx = 0; idx < num; ++idx)
        if (resultsProcessing[idx].dref())
            resultsProcessing[idx].dref()->Destruct();
    resultsProcessing.Zap();

    deviceSetupGroupIds.Zap();

    num = GetSetupVisualInfoSize();
    for (int idx = 0; idx < num; ++idx)
        if (deviceSetupVisualInfo[idx].dref())
            delete deviceSetupVisualInfo[idx].dref();
    deviceSetupVisualInfo.Zap();

    num = GetExitVisualInfoSize();
    for (int idx = 0; idx < num; ++idx)
        if (deviceExitVisualInfo[idx].dref())
            delete deviceExitVisualInfo[idx].dref();
    deviceExitVisualInfo.Zap();

    num = GetDeviceSetupCollapseSize();
    for (int idx = 0; idx < num; ++idx)
        if (deviceSetupCollapseHandler[idx].dref())
            delete deviceSetupCollapseHandler[idx].dref();
    deviceSetupCollapseHandler.Zap();

    num = GetDeviceExitCollapseSize();
    for (int idx = 0; idx < num; ++idx)
        if (deviceExitCollapseHandler[idx].dref())
            delete deviceExitCollapseHandler[idx].dref();
    deviceExitCollapseHandler.Zap();

    // Set the LTE test number cache dirty so it will
    // regenerate the next time it is needed
    if (parent)
        parent->testNumberCacheIsDirty = true;
    Cleanup();
}


//------------------------------------------------------------------------------
void UUT_Block::IsBeingLoadedByTestTool()
{
    if (MatrixRedrawNeeded())
    {
        // true says recreate the entire cell matrix including the first two rows
        // need to do this for inheritance because at load time when the blocks are first
        // created, they are not inherited yet and the static rows the block constructor
        // created will be wrong if this test is inherited
        ReCreateCellMatrix(true);
    }
}


//------------------------------------------------------------------------------
const char* UUT_Block::GetTitle() const
{
    const char* titleStr = title.GetString();
    if (titleStr != NULL)
        return titleStr;
    return "";
}

//------------------------------------------------------------------------------
bool UUT_Block::SetTitle(const char* newTitle, bool propagate,
                         bool forInheritancePropagation)
{
    if (forInheritancePropagation && parent->BlocksAreLocal())
        return true;

    bool titleChanged = false;

    // if the title is the same as what we already have, there's nothing to do
    if (newTitle != NULL && strcmp(newTitle, GetTitle()) == 0)
        return titleChanged;

    EV_String tempTitle;
    titleChanged = true;

    // we always give the block a default "Block#" name so that references to
    // other args in the block as "..MyArg" will work
    if (newTitle == NULL || *newTitle == '\0')
        // create a default title in the format Block#
        tempTitle = CreateUniqueBlockName();
    else
        // This will make sure the name conforms to the rules, modify it so it does if
        // needed, and create a unique name based on that if there is already a block
        // with that name.
        tempTitle = CreateUniqueBlockName(newTitle);

    title.SetString(tempTitle.getString(), BASE_SHARED_SHMINFO);

    // Propagate the exec object change to the tests that inherit from me
    // Note that we don't need to do this at load time
    if (parent->NumInheritsFromMe() > 0 && Expr::GetProcessType() != EXPR_PROC_LOADER)
    {

        // if propagate is true, propagate the new title
        // note that we don't propagate when insert block sets the title because it will
        // propagate the insertion and that will set the title
        if (propagate)
        {
            int numInherits = parent->NumInheritsFromMe();
            for (int fromMe = 0; fromMe < numInherits; fromMe++)
            {
                UTL_UTest* inheritsFromMe      = (UTL_UTest*)(parent->GetInheritsFromMe(fromMe));
                UUT_Block* inheritsFromMeBlock = inheritsFromMe->GetBlock(blockNumber);
                inheritsFromMeBlock->SetTitle(newTitle, true, true);
            }
        }
    }

    // Changes to the title in an inherited block require all blocks in
    // the test to be made local. It's ok to just call this function all the time
    // because it doesn't do anything if the test is not inherited.
    if (!forInheritancePropagation)
        parent->MakeAllInheritedBlocksLocal();

    // If propagate is false, we're going to be sending
    // a BLOCK_INSERTED and STRUCTURE_CHANGED event anyway,
    // no need to send two events for one change.
    if (propagate)
    {
        parent->NotifyCTestsOfChange(EVO_Test::BLOCK_NAME, blockNumber);

        parent->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);
    }


    return titleChanged;
}


//------------------------------------------------------------------------------
void UUT_Block::SetBlockNumber(int num)
{
    if (num == blockNumber)
        return;

    if (num >= 0)
        blockNumber = num;
    else
        blockNumber = InvalidBlockNumber;

    UpdateLookupIds();

    // Since the block number changed, need to update the mid in the flow nodes for
    // this block
    SyncFlowNodeToMid();
}


int UUT_Block::GetLookupId() const
{
    if (!parent.IsNull())
        return parent->GetLookupIdForBlockIndex(blockNumber);
    else
        return 0;
}


void UUT_Block::UpdateLookupIds()
{
    int lookupId = GetLookupId();

    // update the expr lookup id in the display-if expressions
    if (!execObject.IsNull())
    {
        int numArgs = execObject->GetNumParams();
        for (int i = 0; i < numArgs; i++)
        {
            UUT_ParamDisplayIf* paramDisplay = paramDisplayIf[i].dref();
            if (paramDisplay != NULL)
                paramDisplay->SetExprLookupId(lookupId);
        }
    }

    // we need to react to changes in the enable state of the block
    Expr* expr = GetBuiltInArgExpr(0);
    if (expr)
    {
        expr->SetParentLookupId(lookupId);
    }

    if (!execObject.IsNull())
    {
        execObject->SetExprLookupId(lookupId);
    }

    // Update ResultsProcessing exec objects
    int numResultsProcessing = GetNumResultsProcessing();
    for (int rpIndex = 0; rpIndex < numResultsProcessing; ++rpIndex)
    {
        UUT_ResultsProcessing* rsltsProcessing
            = GetResultsProcessing(rpIndex);
        UTL_ResultsProcessingExec* rpExec
            = (rsltsProcessing)
            ? rsltsProcessing->GetExecObjectForLoad()
            : nullptr;
        if (rpExec)
        {
            rpExec->SetExprLookupId(lookupId);
        }
    }
}


//------------------------------------------------------------------------------
void UUT_Block::ExprChangedValue(const EVO_Status& status, const Expr* expr)
{
    // The given expr belongs to this block and has changed
    if (!execObject.IsNull())
    {

        // first see if it is a display-if expr
        bool foundDisplayIf = false;
        int  numArgs        = execObject->GetNumParams();
        for (int i = 0; i < numArgs && !foundDisplayIf; i++)
        {
            UUT_ParamDisplayIf* paramDisplay = paramDisplayIf[i].dref();
            if (paramDisplay != NULL && paramDisplay->IsExpr(expr))
            {
                foundDisplayIf = true;

                // If we are not already in progress of building the cell matrix then
                // see if the display state has changed and if we have a cell matrix built,
                // then it needs to be rebuilt.
                // Discovered in SPR140236 that I can end up in a circular dependency if I
                // react to ChangedExpr or ChangedExprEquation because then when the value of
                // the display-if is retrieved it will go and re-evaluate again, etc.
                // So only check the display-if when the value changes.
                if (!matrixCreationInProgress && status.IsChangeBitSet(EVO_Status::ChangedExprValue))
                {
                    if (paramDisplay->IsDisplayed() != paramDisplay->DisplayParam() && HasCellMatrix())
                    {
                        cellInfoMatrix.Clear(UUT_Block::GetStaticNumRows());
                        InsertRowsAfterHeaderStaticRows();

                        parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
                    }
                }
            }
        }

        // If we didn't find it then it must be one of the parameters of the method
        // find all of our FlowNode ancestors and tell them to mark all the method for
        // this block dirty -- this sets the dirty flag in the evm_MethodPtrRec and that
        // will be checked the next time this block is executed.
        // When I made the change above I noticed I am not reacting to ChangedExprValue
        // here and I think I should be.  I probably copied this code from OldTest and when
        // that was originally written ChangedExprValue didn't exist yet. So I added it.
        // I could just take the status check off altogether because these are the only
        // three status values UUT_Block::ExprChangedValue is called for, but I think it
        // is more explicit to just add it.
        // Also note that in some contexts we will get call 3 times, once for each of
        // these, but since this just sets a dirty flag that's ok.
        if (!foundDisplayIf && (status.IsChangeBitSet(EVO_Status::ChangedExprEquation) || status.IsChangeBitSet(EVO_Status::ChangedExpr) || status.IsChangeBitSet(EVO_Status::ChangedExprValue)) && !expr->IsStatusFlagSet(OUTPUT_EXPR))
        {
            int num_anc = parent->NumAncestors();
            for (int ii = 0; ii < num_anc; ii++)
            {
                BaseStatusObj* anc = parent->GetAncestor(ii);
                if (anc != NULL && anc->GetType() == EV_FLOWNODE)
                {
                    ((EVO_FlowNode*)anc)->SetAncChange(parent.dref(), EVO_Status::ChangedExpr, NULL);
                }
            }

            // also notify any CTest that this test is in that an argument changed
            parent->NotifyCTestsOfChange(EVO_Test::BLOCK_EXPR_CHANGED, blockNumber);
        }
    }
}

stgcore::Privacy UUT_Block::GetUserPrivacy() const
{
    return UserPrivacy;
}

void UUT_Block::SetUserPrivacy(stgcore::Privacy privacy)
{
    UserPrivacy = privacy;
    EV_CURTP->UpdateDerivedPrivacy();
}

stgcore::Privacy UUT_Block::GetDerivedPrivacy() const
{
    return DerivedPrivacy;
}

void UUT_Block::SetDerivedPrivacy(stgcore::Privacy privacy)
{
    DerivedPrivacy = privacy;
}

int UUT_Block::GetNumDerivedPrivacyTrail() const
{
    if (UserPrivacy != stgcore::Privacy::Inherit)
        return 0;

    auto parent = GetParent()->GetTestGroupSharedFlowNodeParent();
    return (parent ? parent->GetNumDerivedPrivacyTrail() + 1 : 0);
}

std::vector<const char*> UUT_Block::GetDerivedPrivacyTrail() const
{
    std::vector<const char*> trail;
    int                      num = GetNumDerivedPrivacyTrail();
    if (num > 0)
    {
        auto parent = GetParent()->GetTestGroupSharedFlowNodeParent();
        if (num > 1)
            trail = parent->GetDerivedPrivacyTrail();
        trail.push_back(parent->GetDisplayName());
    }
    return trail;
}

//-------------------------------------------------------------------------------
bool UUT_Block::MatrixRedrawNeeded() const
{
    bool doCreate = !HasCellMatrix();

    if (!doCreate)
    {
        int paramSize = paramDisplayIf.GetSize();
        for (int i = 0; i < paramSize; i++)
        {
            UUT_ParamDisplayIf* paramDisplay = paramDisplayIf[i].dref();
            if ((paramDisplay != NULL) && (paramDisplay->IsDisplayed() != paramDisplay->DisplayParam()))
            {
                doCreate = true;
                break; // As long as something is changed, redraw the cells
            }
        }
    }
    return doCreate;
}


void UUT_Block::ReCreateCellMatrix(bool includingStaticRows)
{

    if (parent->GetSuppressedRecreationCellMatrix() == false)
    {
        int startingRow = UUT_Block::GetStaticNumRows();
        if (includingStaticRows)
            startingRow = 0;

        cellInfoMatrix.Clear(startingRow);
        CreateCellMatrix(startingRow);
    }
}

//------------------------------------------------------------------------------
const char* UUT_Block::GetBuiltInArgExprStr(int                which,
                                            ev_ExprDisplayMode displayMode) const
{
    const char* exprStr = NULL;

    Expr* expr = builtInArgs.GetExpr(which);
    if (expr != NULL)
        exprStr = expr->DisplayCell(displayMode);

    return exprStr;
}

const char*
UUT_Block::GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::ArgIdentifier argId,
                                ev_ExprDisplayMode                 displayMode) const
{
    return GetBuiltInArgExprStr((int)argId, displayMode);
}


//------------------------------------------------------------------------------
bool UUT_Block::ChangeBuiltInArgExpr(int which, const char* newValue)
{
    bool status = builtInArgs.ChangeExpr(which, newValue);

    // If they cleared the expr and if the exec object is a function, then there is
    // some work to do to restore the defaults.
    if (newValue == NULL || *newValue == '\0')
    {
        UTL_BaseMid* mid = GetExecObject();
        if (mid != NULL && mid->GetType() == EV_MID_FUNC_DESCRIPTOR)
        {
            if (which == UUTB_BuiltInArgInfo::RESULT)
                // the "true says to restore default of "..Value" if appropriate
                builtInArgs.RestoreExprDefault(which, true);
            else if (which == UUTB_BuiltInArgInfo::VALUE)
                // need to restore jam type
                // the "false" says that we are not calling this because of a new exec obj
                SetValueType(false);
        }
    }

    parent->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);

    return status;
}

bool UUT_Block::ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::ArgIdentifier argId,
                                     const char*                        newValue)
{
    return ChangeBuiltInArgExpr((int)argId, newValue);
}


//------------------------------------------------------------------------------
bool UUT_Block::EnableExprIsRTV() const
{
    bool isRTV = false;

    Expr* enabled = builtInArgs.GetExpr(UUTB_BuiltInArgInfo::ENABLE);
    if (enabled != NULL && enabled->IsRunTimeVariant())
        isRTV = true;

    return isRTV;
}

//------------------------------------------------------------------------------
int UUT_Block::NumPhases() const
{
    if (!execObject.IsNull())
        return execObject->GetNumPhases();

    return 0;
}

  // True if the exec is a SureTest test method
bool UUT_Block::GetIsSureTest() const
{
    if (!execObject.IsNull())
        return GetExecObject()->GetIsSureTest();

    return false;
}

//------------------------------------------------------------------------------
const char* UUT_Block::GetExecObjectName() const
{
    const char* objName = NULL;
    if (!execObject.IsNull())
        objName = execObject->GetName();

    return objName;
}


//------------------------------------------------------------------------------
UTL_BaseMid* UUT_Block::GetExecObject() const
{
    UTL_BaseMid* midPtr = NULL;
    if (!execObject.IsNull())
        midPtr = execObject->GetMid();

    return midPtr;
}


//------------------------------------------------------------------------------
bool UUT_Block::PutExecObject(const char* objName, bool makeCellMatrix,
                              bool forLibraryReload)
{
    bool status = true;

    failParamIndex    = -1; // clear
    failParamIndexRow = -1;

    if (objName == NULL || *objName == '\0')
    {
        ClearExecObject();
    }
    else
    {
        BaseSymbol* baseSym = TR_FindSymbol(objName);

        if (baseSym != NULL && (baseSym->GetType() == EV_MID_TM_FAMILY || baseSym->GetType() == EV_MID_FUNC_DESCRIPTOR))
            status = PutExecObject(*(UTL_BaseMid*)baseSym, makeCellMatrix, forLibraryReload);
        else
            status = false;
    }

    EV_CURTP->UpdateDerivedPrivacy();
    return status;
}


bool UUT_Block::PutExecObject(UTL_BaseMid& mid, bool makeCellMatrix,
                              bool forLibraryReload, bool forInheritancePropagation,
                              bool doPropagation)
{
    if (forInheritancePropagation && parent->BlocksAreLocal())
        return true;

    bool status = true;

    failParamIndex = -1; // clear

    // make the new exec object
    UTL_TMBaseExec* newExecObject = NULL;
    if (mid.GetType() == EV_MID_TM_FAMILY)
    {
        // clear expr names to prevent ambiguous name errors
        if (!execObject.IsNull())
            execObject->ClearExprNames(blockNumber);

        newExecObject = new (BASE_SHARED_SHMINFO) UTL_TMFamilyExec(*parent.dref(),
                                                                   (UTL_TMFamily&)mid,
                                                                   GetLookupId(),
                                                                   &title);

        // Check if this is the same exec object as before
        bool        different_object = true;
        const char* new_name         = newExecObject->GetName();
        if ((execObjectName.dref() != NULL) && (new_name != NULL))
        {
            different_object = (strcmp((const char*)execObjectName, new_name)) ? true : false;
        }

        // replace the breakpointset with these breakpoints
        // go to all flownodes that have this block and replace all of them.
        UTL_TMFamily&       tmfamily = (UTL_TMFamily&)mid;
        UTL_BreakpointCore* bp_core  = EV_CURTP->GetBreakpointCore();
        if (bp_core != NULL)
        {
            UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
            if (bpset != NULL)
            {
                if (different_object == true)
                {
                    bpset->ClearBreakpointSet();
                }
                int numbp = tmfamily.NumLocalBreakpoints();
                for (int jj = 0; jj < numbp; jj++)
                {
                    const char* locname = tmfamily.GetLocalBreakpoint(jj);
                    bpset->AddNewBreakpoint(locname, false);
                    bp_core->RegisterLocalBreakpoint(locname);
                }
                // update the parent's BreakpointSet since this set changed.
                UpdateTestBreakpointSet();
            }

            // set the global breakpoints for this method
            UTL_BreakpointSet* globBPSet = EV_CURTP->GetBreakpoints();
            if (globBPSet != NULL)
            {
                int numbp = tmfamily.NumGlobalBreakpoints();
                for (int jj = 0; jj < numbp; jj++)
                {
                    const char* globname = tmfamily.GetGlobalBreakpoint(jj);
                    globBPSet->AddNewBreakpoint(globname, false);
                    bp_core->RegisterBreakpoint(globname);
                }
            }
        }

        if (mid.GetIsSureTest())
        {
            showTagName = true; // For Sure Tests, ensure that tag names are always displayed for "Execute" section
            // If UNO_DeviceSetup objects are not instantiated, instantiate them here
            InstantiateDeviceSetups();
        }
        else
            showTagName = parent->GetShowTagName(); // Else, just based off of UTL_UTest
    }
    else if (mid.GetType() == EV_MID_FUNC_DESCRIPTOR)
    {
        showTagName = parent->GetShowTagName(); // Else, just based off of UTL_UTest
        // clear expr names to prevent ambiguous name errors
        if (!execObject.IsNull())
            execObject->ClearExprNames(blockNumber);

        newExecObject = new (BASE_SHARED_SHMINFO) UTL_FuncCallExec(*parent.dref(),
                                                                   (UTL_FuncDescriptor&)mid,
                                                                   blockNumber + 1,
                                                                   &title);
    }
    else
        status = false;


    bool differentObject = true;
    if (newExecObject != NULL)
    {

        // used below in inheritance support
        bool firstExecObject = execObject.IsNull();

        UTL_TMBaseExec* inheritedFromExec = NULL;
        if (parent->IsInherited())
        {
            UTL_UTest* inheritsFrom = (UTL_UTest*)(parent->GetInheritsFrom());
            if (inheritsFrom->GetBlock(blockNumber)) //hnalband: SPR155812 - added check
            {
                inheritedFromExec = inheritsFrom->GetBlock(blockNumber)->execObject.dref();
            }
        }

        if (execObject.IsNull() && forInheritancePropagation && inheritedFromExec != NULL)
        {
            // this gets taken care of in the CopyParams code if we have a previous exec
            // if not we need to inherit the expr
            newExecObject->Inherit(*inheritedFromExec);
        }
        else if (!execObject.IsNull())
        {
            // copy matching arg expressions from old to new exec object
            // the first "true" tells CopyParams that this is mid replacement
            // the second "true" tells CopyParams that the inheritance should be maintained
            newExecObject->CopyParams(*execObject.dref(), true, true, inheritedFromExec);

            // this cleans up the execObject, the display-if array, the cell matrix,
            // and removes the test as an ancestor of the mid
            // Clear the value and results fields only if the object name has changed
            const char* newName = newExecObject->GetName();
            if (newName && execObjectName.dref())
                differentObject = (strcmp((const char*)execObjectName, newName)) ? true : false;
            ClearExecObject(differentObject);
        }

        execObject = newExecObject;
        if (newExecObject->GetName())
            execObjectName.strcpy(newExecObject->GetName(), BASE_SHARED_SHMINFO);
        else if (execObjectName.dref())
            execObjectName.free();
        mid.AddAncestor(GetParent());

        // update the return value type -- obviously functions will have a return type,
        // but they can set the return type of test methods now too
        // differentObject is true if this is a new object and
        // not just a rebuild of an existing object
        SetValueType(differentObject);
        // if (mid.GetIsSureTest())
        // {
        //     Expr* value = GetValueExpr();
        //     if (value && value->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE)))
        //         value->Change("&#");
        // }

        // update the mid pointer for this block in all the relevant flow nodes
        SyncFlowNodeToMid();

        // fill in new display-if
        int numArgs = execObject->GetNumParams();
        paramDisplayIf.PreSize(numArgs - 1);
        for (int i = 0; i < numArgs; i++)
        {
            const char* displayIfStr = mid.GetParamDisplayIfStr(i);
            if (displayIfStr != NULL)
                paramDisplayIf[i] = new (BASE_SHARED_SHMINFO)
                    UUT_ParamDisplayIf(parent, &title,
                                       GetLookupId(), displayIfStr);
        }

        // Propagate the exec object change to the tests that inherit from me
        // Note that we don't need to do this at load time and we don't do it from the
        // the UUT_Block ctor when it was called from InsertBlock
        if (doPropagation && parent->NumInheritsFromMe() > 0 && Expr::GetProcessType() != EXPR_PROC_LOADER)
        {

            // propagate the change
            int numInherits = parent->NumInheritsFromMe();
            for (int fromMe = 0; fromMe < numInherits; fromMe++)
            {
                UTL_UTest* inheritsFromMe      = (UTL_UTest*)(parent->GetInheritsFromMe(fromMe));
                UUT_Block* inheritsFromMeBlock = inheritsFromMe->GetBlock(blockNumber);
                if (inheritsFromMeBlock->blockNumber >= 0)
                    inheritsFromMeBlock->PutExecObject(mid, makeCellMatrix, false, true);
            }
        }

        // If this was not called for library reload, changes to the exec object in an
        // inherited block require all blocks in the test to be made local.
        if (!firstExecObject && parent->IsInherited() && !forLibraryReload && !forInheritancePropagation)
            parent->MakeAllInheritedBlocksLocal();
        else
        {
            // set all the entries in arrayOfArgIsLocal as needed
            // if we made the blocks local, MakeLocal took care of this, otherwise we
            // need to populate this
            //
            // if we are not inherited, everything is local, otherwise nothing is local
            bool allLocal = false;
            if (!parent->IsInherited())
                allLocal = true;

            //
            // note that this has an entry for every arg because it is indexed with the arg
            // index, but only the entries for the array-of args are meaningful
            int numArgs = GetNumArgs();
            arrayOfArgIsLocal.PreSize(numArgs - 1);
            for (int i = 0; i < numArgs; i++)
                arrayOfArgIsLocal[i] = allLocal;
        }

        // if we were told to create the matrix then do so
        // we do not make the cell matrix at load time (except for the first two rows
        // which are always added by the constructor)
        // when the tool loads in a test object, it calls
        // UTL_UTest::IsBeingLoadedByTestTool() which tells all the blocks to create
        // their matrix
        if (makeCellMatrix)
            ReCreateCellMatrix(true);

        parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
    }

    return status;
}

bool UUT_Block::ClearResultsProcessingFunction(int rpIndex)
{
    auto rsltProcess = GetResultsProcessing(rpIndex);
    if (!rsltProcess)
        return false;

    bool containedArgs = rsltProcess->ClearFunction();
    if (containedArgs)
        ReCreateCellMatrix();

    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
    return true;
}

bool UUT_Block::PutResultsProcessingFunction(int rpIndex, const char *inputValue, bool makeCellMatrix, bool forLibraryReload)
{
    bool rval = false;

    if (inputValue == nullptr || *inputValue == '\0')
        rval = ClearResultsProcessingFunction(rpIndex);
    else
    {
        BaseSymbol* baseSym = TR_FindSymbol(inputValue);

        if (baseSym != nullptr && baseSym->GetType() == EV_MID_FUNC_DESCRIPTOR)
            rval = PutResultsProcessingFunction(rpIndex, *(UTL_BaseMid*)baseSym, makeCellMatrix, forLibraryReload);
        else
            rval = false;
    }

    return rval;
}

bool UUT_Block::PutResultsProcessingFunction(int rpIndex,
    UTL_BaseMid& mid, bool makeCellMatrix,  bool forLibraryReload,
    bool forInheritancePropagation, bool doPropagation
) {
    if (forInheritancePropagation && parent->BlocksAreLocal())
        return true;

    auto rsltProcess = GetResultsProcessing(rpIndex);

    failParamIndex = -1; // clear

    bool firstExecObject = (rsltProcess->GetExecObjectForLoad() == nullptr);

    // make the new exec object
    bool rval = rsltProcess->PutFunction(mid, forInheritancePropagation);

    // Propagate the exec object change to the tests that inherit from me
    if (rval && doPropagation && parent->NumInheritsFromMe() > 0 && (Expr::GetProcessType() != EXPR_PROC_LOADER))
    {
        // propagate the change
        int numInherits = parent->NumInheritsFromMe();
        for (int fromMe = 0; fromMe < numInherits; ++fromMe)
        {
            UTL_UTest* inheritsFromMe      = (UTL_UTest*) (parent->GetInheritsFromMe(fromMe));
            UUT_Block* inheritsFromMeBlock = inheritsFromMe->GetBlock(blockNumber);
            if (inheritsFromMeBlock->blockNumber >= 0)
            {
                inheritsFromMeBlock->PutResultsProcessingFunction(rpIndex, mid, makeCellMatrix, false, true);
                UUT_ResultsProcessing* inheritsFromMeRp = inheritsFromMeBlock->GetResultsProcessing(rpIndex);
                inheritsFromMeRp->Inherit(this, rsltProcess); // Inherit data after mid setter
                // Create cell matrix here because the building processes sets the attributes for inherited cells for tag and comment
                // Hacky, I know, but it do be what it do be
                inheritsFromMeBlock->ReCreateCellMatrix(false);
            }
        }
    }

    // If this was not called for library reload, changes to the exec object in an
    // inherited block require all blocks in the test to be made local.
    if (!firstExecObject && parent->IsInherited() && !forLibraryReload && !forInheritancePropagation)
        parent->MakeAllInheritedBlocksLocal();

    if (makeCellMatrix && !forInheritancePropagation)
        ReCreateCellMatrix(false);

    GetParent()->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);

    return rval;
}


//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
// Results Processing

const char* UUT_Block::GetResultsProcessingExecName(int rpIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return nullptr;
    }
    
    return resultProcessing->GetFunctionName();
}

UTL_BaseMid* UUT_Block::GetResultsProcessingExec(int rpIndex) const
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return nullptr;
    }

    return resultProcessing->GetFunction();
}

bool UUT_Block::SetResultsProcessingExecExpr(int rpIndex, const char* inputValue)
{
    auto resultProcessing = GetResultsProcessing(rpIndex);
    if ((!resultProcessing) && (rpIndex != -1))
    {
        return false;
    }

    // if trying to set a new UUT_ResultsProcessing object, append to current number
    if (rpIndex == -1)
    {
        return InsertResultsProcessingRow(GetNumResultsProcessing(), inputValue);
    }

    return PutResultsProcessingFunction(rpIndex, inputValue);
}

bool UUT_Block::GetResultsProcessingExecIsInherited(int rpIndex)
{
    bool returnValue = false;

    int numResultsProcessing = GetNumResultsProcessing();
    if ((rpIndex >= 0) && (rpIndex < numResultsProcessing))
    {
        auto resultProcessing = GetResultsProcessing(rpIndex);
        if (resultProcessing)
        {
            returnValue = !resultProcessing->IsExecLocal();
        }
    }

    return returnValue;
}

bool UUT_Block::GetResultsProcessingEnableIsInherited(int rpIndex)
{
    bool returnValue = false;

    int numResultsProcessing = GetNumResultsProcessing();
    if ((rpIndex >= 0) && (rpIndex < numResultsProcessing))
    {
        auto resultProcessing = GetResultsProcessing(rpIndex);
        if (resultProcessing)
        {
            returnValue = !resultProcessing->IsEnableLocal();
        }
    }

    return returnValue;
}

const char* UUT_Block::GetResultsProcessingTagName(int rpIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return nullptr;
    }

    const char* rval = resultProcessing->GetTagCStr();
    return rval;
}

bool UUT_Block::SetResultsProcessingTagName(int rpIndex, const char* inputValue, bool forInheritancePropagation)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return false;
    }

    if (forInheritancePropagation && resultProcessing->IsTagLocal())
    {
        return true;
    }

    bool beforeChangeIsLocal = resultProcessing->IsTagLocal();
    auto origTagName = resultProcessing->GetTag();
    bool rval = resultProcessing->SetTag(std::string(inputValue), forInheritancePropagation);

    // look to see if inheritance propogation is needed
    bool inheritedUpdateSuccess = true;
    if (rval)
    {
        if (parent->NumInheritsFromMe() > 0 && Expr::GetProcessType() != EXPR_PROC_LOADER)
        {
            int numInherits = parent->NumInheritsFromMe();
            for (int fromMe = 0; fromMe < numInherits; fromMe++)
            {
                UTL_UTest* inheritsFromMe      = (UTL_UTest*)(parent->GetInheritsFromMe(fromMe));
                UUT_Block* inheritsFromMeBlock = inheritsFromMe->GetBlock(blockNumber);
                inheritedUpdateSuccess = inheritsFromMeBlock->SetResultsProcessingTagName(rpIndex, inputValue, true);
                if (!inheritedUpdateSuccess)
                    break;
                // the return value get cleared on an updated tag
                // re-inherit it
                auto rsltProcInherit = inheritsFromMeBlock->GetResultsProcessing(rpIndex);
                Expr* ee = rsltProcInherit->GetReturnValue();
                if (ee)
                {
                    ee->Inherit(resultProcessing->GetReturnValue());
                }
            }
        }
    }

    // if propagation tag name failed, we need to revert the parent to its original value
    if (!inheritedUpdateSuccess)
    {
        rval = resultProcessing->SetTag(origTagName, forInheritancePropagation);
    }

    // If we modify an inherited tag value, we want to do a Structure changed and recreate the cell matrix
    // because the building of the matrix sets the IS_INHERITED bitwise flag
    if (!beforeChangeIsLocal && resultProcessing->IsTagLocal())
    {
        ReCreateCellMatrix(false);
    }

    parent->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);

    return rval;
}

const char* UUT_Block::GetResultsProcessingEnableStr(int rpIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return nullptr;
    }

    return (resultProcessing->IsEnabled() ? "TRUE" : "FALSE");
}

Expr* UUT_Block::GetResultsProcessingEnableExpr(int rpIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return nullptr;
    }

    return resultProcessing->GetEnableExpr();
}

const ExprType& UUT_Block::GetResultsProcessingEnableExprType(int rpIndex)
{
    static ExprType rval;
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return rval;
    }

    Expr* expr = resultProcessing->GetEnableExpr();
    if (!expr)
    {
        return rval;
    }
    else
    {
        rval = expr->GetExprType();
    }
    
    return rval;
}

bool UUT_Block::SetResultsProcessingEnableExpr(int rpIndex, const char* inputValue, bool forInheritancePropagation)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return false;
    }

    bool rval = resultProcessing->SetEnableExpr(inputValue, forInheritancePropagation);

    // Doing a STRUCTURE_CHANGED here so that UUT_ResultsProcessing::IsEnabled can be used to set the
    // cell's UTL_ToolCellInfo::DISABLED attribute
    ReCreateCellMatrix(false);
    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);

    return rval;
}

const char* UUT_Block::GetResultsProcessingResultStr(int rpIndex, ev_ExprDisplayMode displayMode)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return nullptr;
    }
    
    Expr* expr = resultProcessing->GetReturnValue();
    if (!expr)
    {
        return nullptr;
    }

    return expr->DisplayCell(displayMode);
}

Expr* UUT_Block::GetResultsProcessingResult(int rpIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return nullptr;
    }

    return resultProcessing->GetReturnValue();
}

bool UUT_Block::SetResultsProcessingResult(int rpIndex, const char* inputValue)
{
    bool rval = false;
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
    {
        return rval;
    }
    
    Expr* expr = resultProcessing->GetReturnValue();
    if (!expr)
    {
        return rval;
    }

    rval = expr->Change(inputValue);
    parent->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);
    return rval;
}


const ExprType& UUT_Block::GetResultsProcessingResultExprType(int rpIndex)
{
    static ExprType rval;
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return rval;

    Expr* expr = resultProcessing->GetReturnValue();
    if (!expr)
        return rval;
    else
        rval = expr->GetExprType();
    
    return rval;
}

const char* UUT_Block::GetResultsProcessingExecParamLabel(int rpIndex, int paramIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return "";

    return resultProcessing->GetParamName(paramIndex);
}

const char* UUT_Block::GetResultsProcessingExecParamLabelToolTip(int rpIndex, int paramIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return "";

    auto execObject = resultProcessing->GetFunction();
    return (execObject ? execObject->GetParamTooltipStr(paramIndex) : "");
}

const char* UUT_Block::GetResultsProcessingExecParamLabelDescription(int rpIndex, int paramIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return "";

    auto execObject = resultProcessing->GetFunction();
    return (execObject ? execObject->GetParamDescriptionStr(paramIndex) : "");
}

const char* UUT_Block::GetResultsProcessingExecParamStr(int rpIndex, int paramIndex, ev_ExprDisplayMode displayMode)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return "";

    Expr* expr = resultProcessing->GetParam(paramIndex);
    if (!expr)
        return "";
    
    return expr->DisplayCell(displayMode);
}

Expr* UUT_Block::GetResultsProcessingExecParamExpr(int rpIndex, int paramIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return nullptr;

    return resultProcessing->GetParam(paramIndex);
}

bool UUT_Block::SetResultsProcessingExecParamExpr(int rpIndex, int paramIndex, const char* inputValue)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return false;

    bool rval = resultProcessing->ChangeParamExpr(inputValue, paramIndex);
    parent->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);
    return rval;
}

const ExprType& UUT_Block::GetResultsProcessingExecParamExprType(int rpIndex, int paramIndex)
{
    static ExprType rval;
    auto expr = GetResultsProcessingExecParamExpr(rpIndex, paramIndex);
    if (!expr)
        return rval;

    rval = expr->GetExprType();
    return rval;
}

bool UUT_Block::IsResultsProcessingParamLocal(int rpIndex, int paramIndex)
{
    bool rval = false;
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return rval;

    return resultProcessing->IsParamLocal(paramIndex);
}

const char* UUT_Block::GetResultsProcessingComment(int index)
{
    static std::string rval;
    auto const resultProcessing = GetResultsProcessing(index);
    if (!resultProcessing)
        return nullptr;

    rval = resultProcessing->GetComment();

    return rval.c_str();
}

bool UUT_Block::SetResultsProcessingComment(int rpIndex, const char* inputValue, bool forInheritancePropagation)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return false;

    if (forInheritancePropagation && resultProcessing->IsCommentLocal())
        return true;
    
    bool beforeChangeIsLocal = resultProcessing->IsCommentLocal();
    resultProcessing->SetComment(std::string(inputValue), forInheritancePropagation);

    // look to see if inheritance propogation is needed
    if (parent->NumInheritsFromMe() > 0 && Expr::GetProcessType() != EXPR_PROC_LOADER)
    {
        int numInherits = parent->NumInheritsFromMe();
        for (int fromMe = 0; fromMe < numInherits; fromMe++)
        {
            UTL_UTest* inheritsFromMe      = (UTL_UTest*)(parent->GetInheritsFromMe(fromMe));
            UUT_Block* inheritsFromMeBlock = inheritsFromMe->GetBlock(blockNumber);
            inheritsFromMeBlock->SetResultsProcessingComment(rpIndex, inputValue, true);
        }
    }

    // If we modify an inherited comment value, we want to do a Structure changed and recreate the cell matrix
    // because the building of the matrix sets the IS_INHERITED bitwise flag
    if (!beforeChangeIsLocal && resultProcessing->IsCommentLocal())
        ReCreateCellMatrix(false);
    parent->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);

    return true;
}

int UUT_Block::GetNumResultsProcessing() const
{
    return resultsProcessing.LargestDefined() + 1;
}

UUT_ResultsProcessing* UUT_Block::GetResultsProcessing(int index, const std::string& tagName)
{
    if (index == -1)
        return nullptr;

    UUT_ResultsProcessing* rval = resultsProcessing[index].dref();
    if (rval == nullptr)
        resultsProcessing[index] = rval = new (BASE_SHARED_SHMINFO) UUT_ResultsProcessing(this, tagName);
    else if (!tagName.empty())
        rval->SetTag(tagName);

    return rval;
}

UUT_ResultsProcessing const* UUT_Block::GetResultsProcessing(int index) const
{
    return const_cast<UUT_Block*>(this)->GetResultsProcessing(index);
}

bool UUT_Block::InsertResultsProcessingRow(int index, const char* inputValue)
{
    bool rval = false;
    if (index < 0 || index > GetNumResultsProcessing())
        return rval;
    
    auto resultProcessing = new (BASE_SHARED_SHMINFO) UUT_ResultsProcessing(this);
    SkootchResultsProcessing(index, resultProcessing);

    // propogate skootch before modifications
    if (parent->NumInheritsFromMe() > 0 && Expr::GetProcessType() != EXPR_PROC_LOADER)
    {
        int numInherits = parent->NumInheritsFromMe();
        for (int fromMe = 0; fromMe < numInherits; fromMe++)
        {
            UTL_UTest *inheritsFromMe = (UTL_UTest*)(parent->GetInheritsFromMe(fromMe));
            UUT_Block *inheritsFromMeBlock = inheritsFromMe->GetBlock(blockNumber);
            inheritsFromMeBlock->SkootchResultsProcessing(index);
        }
    }

    rval = PutResultsProcessingFunction(index, inputValue);

    // If error occurred, we can just destruct it and return
    if (!rval)
        DeallocateResultsProcessing(index);

    return rval;
}

void UUT_Block::SkootchResultsProcessing(int skootchIndex, UUT_ResultsProcessing* resultProcessing)
{
    // Skootch resultsProcessing array first, then do breakpoints
    resultsProcessing.Skootch(skootchIndex);
    if (resultProcessing)
    {
        resultsProcessing[skootchIndex] = *resultProcessing;
    }
    else
        resultsProcessing[skootchIndex] = *(new (BASE_SHARED_SHMINFO) UUT_ResultsProcessing(this));

    SkootchBreakpoints(Section::ResultsProcessing, skootchIndex);
}

bool UUT_Block::DeallocateResultsProcessing(int index)
{
    bool rval = false;
        // Index not allocated.  Nothing to do.
    if (index < 0 || index > GetNumResultsProcessing())
        return false;

    resultsProcessing[index].dref()->Destruct();
    resultsProcessing[index].SetNull();
    resultsProcessing.Squeeze(index);
    SqueezeBreakpoints(Section::ResultsProcessing, index);

    if (parent->NumInheritsFromMe() > 0 && Expr::GetProcessType() != EXPR_PROC_LOADER)
    {
        int numInherits = parent->NumInheritsFromMe();
        for (int fromMe = 0; fromMe < numInherits; fromMe++)
        {
            UTL_UTest *inheritsFromMe = (UTL_UTest*)(parent->GetInheritsFromMe(fromMe));
            UUT_Block *inheritsFromMeBlock = inheritsFromMe->GetBlock(blockNumber);
            inheritsFromMeBlock->DeallocateResultsProcessing(index);
        }
    }

    ReCreateCellMatrix(false);
    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);

    return true;
}

bool UUT_Block::TagIsValid(const std::string &tagArg) const
{
    bool tagIsValid = true;
    if (tagArg == "")
        return tagIsValid; // true

    int numArgs = GetNumArgs();
    for (int argIndex = 0; argIndex < numArgs; ++argIndex)
    {
        if (!ArgIsArray(argIndex))
        {
            continue;
        }

        int arrayLength = GetArgArrayLen(argIndex);
        for (int arrayIndex = 0; arrayIndex < arrayLength; ++arrayIndex)
        {
            const char *arrayTagName = GetArrayOfGroupTagName(argIndex, arrayIndex);
            if ((arrayTagName == nullptr) || (*arrayTagName == '\0'))
                continue;

            if (tagArg == arrayTagName)
            {
                tagIsValid = false;
                return tagIsValid;
            }
        }
    }

    int numResultsProcessing = resultsProcessing.LargestDefined() + 1;
    for (int index = 0; index < numResultsProcessing; ++index)
    {
        UUT_ResultsProcessing* rp = resultsProcessing[index].dref();
        if (rp && rp->GetTag() == tagArg)
        {
            tagIsValid = false;
            break;
        }
    }

    if (tagIsValid && parent->IsInherited())
    {
        UTL_UTest* inheritsFrom = (UTL_UTest*)(parent->GetInheritsFrom());
        if (inheritsFrom->GetBlock(blockNumber))
            tagIsValid = inheritsFrom->GetBlock(blockNumber)->TagIsValid(tagArg);
    }

    return tagIsValid;
}

std::string UUT_Block::GetNextResultsProcessingTagName()
{
    std::string tagName = std::string("RP")
        + std::to_string(nextResultsProcessingTagIndex);
    ++nextResultsProcessingTagIndex;
    while (!TagIsValid(tagName))
    {
        tagName = std::string("RP")
            + std::to_string(nextResultsProcessingTagIndex);
        ++nextResultsProcessingTagIndex;
    }

    return tagName;
}

void UUT_Block::ReleaseResultsProcessingTag(const std::string &tagName)
{
    if (tagName.substr(0, 2) != "RP")
    {
        // This is not one of the tags we manage.  Bail.
        return;
    }
    else if ((tagName[2] < '0') || (tagName[2] > '9'))
    {
        // This is not one of the tags we manage.  Bail.
        return;
    }

    int tagIndex = -1;
    try
    {
        tagIndex = std::stoi(tagName.substr(2));
    }
    catch (std::invalid_argument&) {return;}
    catch (std::out_of_range&) {return;}

    // If we got this far, tagIndex is valid.
    if (tagIndex < nextResultsProcessingTagIndex)
    {
        nextResultsProcessingTagIndex = tagIndex;
    }

    return;
}

std::string UUT_Block::GetNextExecuteRowTagName()
{
    std::string tagName = std::string("ER")
        + std::to_string(nextExecuteRowTagIndex);
    ++nextExecuteRowTagIndex;
    while (!TagIsValid(tagName))
    {
        tagName = std::string("ER")
            + std::to_string(nextExecuteRowTagIndex);
        ++nextExecuteRowTagIndex;
    }

    return tagName;
}

void UUT_Block::ReleaseExecuteRowTag(const std::string &tagName)
{
    if (tagName.substr(0, 2) != "ER")
    {
        // This is not one of the tags we manage.  Bail.
        return;
    }
    else if ((tagName[2] < '0') || (tagName[2] > '9'))
    {
        // This is not one of the tags we manage.  Bail.
        return;
    }

    int tagIndex = -1;
    try
    {
        tagIndex = std::stoi(tagName.substr(2));
    }
    catch (std::invalid_argument&) {return;}
    catch (std::out_of_range&) {return;}

    // If we got this far, tagIndex is valid.
    if (tagIndex < nextExecuteRowTagIndex)
    {
        nextExecuteRowTagIndex = tagIndex;
    }

    return;
}


//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
void UUT_Block::SetValueType(bool newExecObj)
{
    UTL_BaseMid* mid = GetExecObject();
    if (mid != NULL && (mid->GetType() == EV_MID_FUNC_DESCRIPTOR || mid->GetType() == EV_MID_TM_FAMILY))
    {
        // set the Value type to match the function/test method return type
        const ExprType& retType = execObject->GetReturnType();
        if (retType.GetType() != EXPR_NONE)
        {
            Expr* value = GetValueExpr();

            // If the arg is a plain BasicVar, then its ExprType is an ANY and JamType barfs
            // if you pass it that.
            if (retType.GetType() != EXPR_ANY)
            {
                // Note: false's are so these don't reset system defaulted
                // Also, I was not fixing the type originally, but when I considered various
                // scenario's where the user changes the Value expr, and what that implied
                // for keeping the Result expr in sync with it (which they also could have
                // changed), this seemed the only manageable solution. I also brought up
                // an ETest and verified that its Value type was fixed.
                // Also note that the JamType will not tell the expr to reparse, but the
                // FixType will.
                value->JamType(retType, false);
                value->FixType(retType, false);
            }
        }
    }

    if (newExecObj)
        // For return types of TM_RESULT, this defaults the Result expr to "..Value"
        // Note that we only do this for new exec objects, not whenever they change
        // the value expression.
        builtInArgs.RestoreExprDefault(UUTB_BuiltInArgInfo::RESULT, true);
}


//------------------------------------------------------------------------------
void UUT_Block::SyncFlowNodeToMid()
{
    // we should always have both a valid parent and a valid block number
    // but go ahead and make sure
    if (!parent.IsNull() && blockNumber != InvalidBlockNumber)
    {
        UTL_BaseMid* mid = GetExecObject();

        // we only need to store the mid in the flow node for test methods, not functions
        // because only test methods have instances that the flow node manages
        if (mid != NULL && mid->GetType() == EV_MID_FUNC_DESCRIPTOR)
            mid = NULL;

        // if we don't have an exec object, or the exec object is a function,
        // then we purposely want to pass in NULL here so that it clears what may have
        // been there before
        parent->FlowNodePutMid(mid, blockNumber);
    }
}


//------------------------------------------------------------------------------
void UUT_Block::ReplaceExecObject(UTL_BaseMid& oldExec, UTL_BaseMid& newExec)
{
    // if my exec object matches the given oldExec, then replace it with newExec
    UTL_BaseMid* currentExecObj = GetExecObject();
    if (currentExecObj == &oldExec)
        // we want to make the cell matrix and tell PutExecObject that this is for
        // library reload (library reload is the only caller of ReplaceExecObject)
        // but this is not for inheritance propagation and we don't want to do
        // inheritance propagation because ReplaceExecObject will get called for
        // everything using the oldExec
        PutExecObject(newExec, true, true, false, false);

    // check resultsProcessing
    int num = GetNumResultsProcessing();
    for (int idx = 0; idx < num; ++idx)
    {
        auto rsltProc = GetResultsProcessing(idx);
        if (!rsltProc)
            continue;

        UTL_BaseMid* cur = rsltProc->GetFunction();
        if (cur == &oldExec)
            PutResultsProcessingFunction(idx, newExec, true, true, false, false);
    }
}


//------------------------------------------------------------------------------
void UUT_Block::ClearExecObject(bool clearValue)
{
    if (!execObject.IsNull())
    {
        // this is used below to determine if there are cells that need
        // to be cleared in the matrix
        int prevNumArgs = execObject->GetNumParams();

        // now clean up
        UTL_BaseMid* oldMid = execObject->GetMid();
        if (oldMid != NULL)
            oldMid->DelAncestor(GetParent());

        execObject->Destruct();
        execObject.SetNull();
        if (execObjectName.dref())
            execObjectName.free();

        // update the mid pointer for this block in all the relevant flow nodes
        SyncFlowNodeToMid();

        // clear the display-if array
        for (int d = 0; d < prevNumArgs; d++)
        {
            if (!paramDisplayIf[d].IsNull())
            {
                UUT_ParamDisplayIf* displayIf = paramDisplayIf[d].dref();
                delete displayIf;
                paramDisplayIf[d].SetNull();
            }
        }

        // restore the value expression and result expressions to their defaults
        if (clearValue)
        {
            builtInArgs.RestoreExprDefault(UUTB_BuiltInArgInfo::RESULT);
            builtInArgs.RestoreExprDefault(UUTB_BuiltInArgInfo::VALUE);
        }
        parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);

        // Clear all the rows that hold the parameters of the previous exec obj
        // CellMatrixParamRow is where they begin
        // UUT_Block::GetStaticNumRows() is where they begin
        if (prevNumArgs > 0)
            cellInfoMatrix.Clear(UUT_Block::GetStaticNumRows());
    }
}


//------------------------------------------------------------------------------
void UUT_Block::ResetValue()
{
    // If the return value is an output expr with a pound sign, then clear the old value
    // Note that it is defaulted to that but the user can change it.
    // We do not need to handle the case where Value is holding a TM_RESULT because
    // when that is the case, ResetResult clears it.
    Expr* value = GetValueExpr();
    if (value && !ExprTypeIsTmResult(value->GetExprType()) && value->IsStatusFlagSet(OUTPUT_EXPR) && value->IsStatusFlagSet(HAS_POUND))
    {
        bool isSystemDefault = value->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));

        ExprFundementalType valType = value->GetJamType().GetType();
        switch (valType)
        {
        case EXPR_INTEGER:
            value->Jam(TR_NO_INT);
            break;
        case EXPR_STRING:
            value->Jam("");
            break;
        case EXPR_ARRAY:
        {
            static ev_ArrayId InvalidArray(FALSE);
            const ExprType*   arrType = value->GetJamType().GetIndirectType();
            if (arrType != NULL && arrType->GetType() == EXPR_ANY_REAL && value->NeedsParse())
            {
                // See comment below in default case about why not jamming for this case
            }
            else
                value->Jam(InvalidArray);
            break;
        }
        case EXPR_OBJECT_REF:
        case EXPR_ANY_OBJECT_REF:
        {
            static BaseSymbol* nullPtr = NULL;
            value->Jam(nullPtr);
            break;
        }
        case EXPR_NONE:
            // don't jam anything until we have a type here --
            // if there is no type then this is either a function that returns void, or
            // it is a test method that either returns no value or has not been run yet
            // when test method values are jammed that is when this jam type is set
            break;
        default:
            if (valType == EXPR_ANY_REAL && value->NeedsParse())
            {
                // If the test method has used the SetValueType API with a Float SV then the
                // JamType will be EXPR_ANY_REAL.  Then if they do something like this
                // "# - SomeValThatIsSeconds"  jamming TR_NO_FLOAT the first time through
                // will cause a problem if the expr needs parse because the units will not
                // be compatible.  Once the first execution completes, BasicVarToExpr will
                // set the JamType when the value is retrieved and translatedThe jam below
                // is ok so long as the expr does not need parse because then the unit
                // checking does not take place.  I am hoping we don't find ourselves in a
                // situation where the expr does need parse and the value does not get
                // reset like it should.
            }
            else
                // for everything else TR_NO_FLOAT should do
                value->Jam(TR_NO_FLOAT);
        }

        if (isSystemDefault)
            value->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    }
}


void UUT_Block::ResetResult()
{
    bool isSystemDefault;

    // If the return value is an output expr with a pound sign and it is a TM_RESULT,
    // then clear the old value. Note that it is defaulted to a pound sign but the
    // user can change it. Also, this is done here instead of in ResetValue because in
    // this case the Value is a TM_RESULT. The Results are reset for all blocks at the
    // start of the test, but the Value is reset only when the block is executed. But
    // if the Value is a TM_RESULT then it seems appropriate to change the Value for
    // those blocks at the start of the test as well.
    Expr* value = GetValueExpr();
    if (value && ExprTypeIsTmResult(value->GetExprType()) && value->IsStatusFlagSet(OUTPUT_EXPR) && value->IsStatusFlagSet(HAS_POUND))
    {
        isSystemDefault = value->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
        value->Jam((int)UTL::TM_NOTEST);
        if (isSystemDefault)
            value->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    }
    // If the result is an output expr with a pound sign, then clear old results
    // Note that it is defaulted to that for test methods and for functions that do not
    // return TM_RESULT (for functions that return TM_RESULT it is defaulted to "..Value"
    // But the user can change this to any expr that resolves to TM_RESULT.
    //
    // Also, this is not what ETest does -- it
    //  1) if there are no enabled sited it jams NO_TEST and returns
    //  2) but before executing, it jams TR_NO_FLOAT, executes, and then jams NO_TEST
    //     into the sites that were not executed.
    // I think this should be the same end result so try this for now
    Expr* result = GetResultExpr();
    if (result && result->IsStatusFlagSet(OUTPUT_EXPR) && result->IsStatusFlagSet(HAS_POUND))
    {
        isSystemDefault = result->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
        result->Jam(UTL::TM_NOTEST);
        if (isSystemDefault)
            result->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    }
}


//------------------------------------------------------------------------------
bool UUT_Block::ExecNeedsInitialized() const
{
    if (!execObject.IsNull())
        return execObject->NeedsInitialized(blockNumber);
    else
        return false;
}

//------------------------------------------------------------------------------
int UUT_Block::GetNumArgs() const
{
    int numArgs = 0;
    if (!execObject.IsNull())
        numArgs = execObject->GetNumParams();

    return numArgs;
}


bool UUT_Block::ArgIsArray(int which) const
{
    bool isArray = false;
    if (!execObject.IsNull())
        isArray = execObject->ParamIsArray(which);

    return isArray;
}


bool UUT_Block::ArgIsExpr(int which) const
{
    bool isExpr = false;
    if (!execObject.IsNull())
        isExpr = execObject->ParamIsExpr(which);

    return isExpr;
}


int UUT_Block::GetArgArrayLen(int which) const
{
    int arrLen = -1;
    if (!execObject.IsNull())
        arrLen = execObject->GetParamArrayLen(which);
    return arrLen;
}


Expr* UUT_Block::GetArg(int argIndex, int arrayIndex) const
{
    Expr* expr = NULL;
    if (!execObject.IsNull())
        expr = execObject->GetParam(argIndex, arrayIndex);

    return expr;
}

const ExprType& UUT_Block::GetArgType(int argIndex) const
{
    static ExprType default_rtn;
    if (!execObject.IsNull())
        return execObject->GetParamType(argIndex);

    return default_rtn;
}


const ExprTypeArray* UUT_Block::GetArgTypes(int argIndex) const
{
    const ExprTypeArray* exprArray = NULL;
    if (!execObject.IsNull())
        exprArray = execObject->GetParamTypes(argIndex);

    return exprArray;
}


ExprFinderMetaObject* UUT_Block::GetArgFinders(int argIndex) const
{
    ExprFinderMetaObject* finders = NULL;
    if (!execObject.IsNull())
        finders = execObject->GetParamFinderMetaData(argIndex);

    return finders;
}


const char* UUT_Block::GetArgName(int which) const
{
    const char* nm = NULL;
    if (!execObject.IsNull())
        nm = execObject->GetParamName(which);

    return nm;
}


const char* UUT_Block::GetArgExprStr(int                which,
                                     ev_ExprDisplayMode displayMode) const
{
    return GetArgExprStr(which, -1, displayMode);
}


const char* UUT_Block::GetArgExprStr(int argIndex, int arrayIndex,
                                     ev_ExprDisplayMode displayMode) const
{
    const char* exprStr = NULL;

    Expr* expr = GetArg(argIndex, arrayIndex);
    if (expr != NULL)
        exprStr = expr->DisplayCell(displayMode);

    return exprStr;
}


bool UUT_Block::ChangeArgExpr(const char* newValue, int argIndex, int arrayIndex)
{
    bool status = false;
    if (!execObject.IsNull())
    {
        // this function will add "&" or "@" appropriately based on the expr type
        // if not appropriate, returns given string
        Expr* expr = execObject->GetParam(argIndex, arrayIndex);
        if (expr != NULL)
        {
            const char* updatedValueStr = expr->GetObjectRefExprStr(newValue);

            status = execObject->ChangeParamExpr(updatedValueStr, argIndex, arrayIndex);
            parent->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);
        }
    }

    return status;
}

SV_TYPE UUT_Block::GetArgSVType(int which) const
{
    SV_TYPE sv_type = SV_TYPE_NONE;
    if (execObject.IsNull())
        return sv_type;

    UTL_BaseMid* base_mid = execObject->GetMid();
    if (!base_mid)
        return sv_type;

    sv_type = base_mid->GetParamSVType(which);
    if (sv_type == SV_TYPE_NONE)
        sv_type = base_mid->GetParamSVArrOfType(which);
    return sv_type;
}

SV_CONFIG UUT_Block::GetArgSVConfig(int which) const
{
    SV_CONFIG sv_config = SV_CONFIG_NONE;
    if (execObject.IsNull())
        return sv_config;

    UTL_BaseMid* base_mid = execObject->GetMid();
    if (!base_mid)
        return sv_config;

    sv_config = base_mid->GetParamSVConfig(which);
    if (sv_config == SV_CONFIG_NONE)
        sv_config = base_mid->GetParamSVArrOfConfig(which);
    return sv_config;
}

const type_info* UUT_Block::GetArgTypeInfo(int which) const
{
    const type_info* t_info = NULL;
    if (execObject.IsNull())
        return t_info;

    UTL_BaseMid* base_mid = execObject->GetMid();
    if (!base_mid)
        return t_info;

    t_info = base_mid->GetParamTypeInfo(which);
    return t_info;
}

ev_ArrayOfExpr* UUT_Block::GetArgArray(int argIndex) const
{
    ev_ArrayOfExpr* ao_expr = NULL;
    if (!execObject.IsNull())
        ao_expr = execObject->GetArrayParam(argIndex);
    return ao_expr;
}

bool UUT_Block::PreSizeArrayOf(int which, int newSize)
{
    bool status = false;
    if (!execObject.IsNull())
        status = execObject->PreSizeArray(which, newSize);
    return status;
}

const char* UUT_Block::GetParamGroupLabel(int whichGroup) const
{
    const char* label = NULL;
    if (whichGroup < paramGroupLabels.GetSize())
        label = paramGroupLabels[whichGroup];
    return label;
}


int UUT_Block::GetColumnIndexForGroupAndParamIndex(int groupIndex, int paramIndex) const
{
    int column = -1;
    if (!execObject.IsNull())
    {
        UTL_BaseMid* mid = execObject->GetMid();
        if (mid != NULL)
        {
            int* parmMap                      = columnMapGroupParamIndex[groupIndex].GetArray();
            int  numArrayOfGroupForParamGroup = 0;
            if (showTagName == true)
                numArrayOfGroupForParamGroup = execObject->GetNumArrayOfGroupForParamGroup(groupIndex);
            int  numParamsInGroup = mid->GetNumParamsInGroup(groupIndex);
            int  numCol           = numParamsInGroup + numArrayOfGroupForParamGroup + 1; // for label
            bool found            = false;
            for (int col = 0; !found && (col < numCol); col++)
            {
                if (parmMap[col] == paramIndex)
                {
                    column = col;
                    found  = true;
                }
            }
        }
    }
    return column;
}

int UUT_Block::GetParamIndexInGroupForColumn(int groupIndex, int column) const
{
    int paramIndex = -1;

    if (!execObject.IsNull())
    {
        UTL_BaseMid* mid = execObject->GetMid();
        if (mid)
        {
            int numGroups = mid->GetNumParamGroups();

            if ((groupIndex >= 0) && (groupIndex < numGroups))
                paramIndex = columnMapGroupParamIndex[groupIndex][column];
        }
    }
    return paramIndex;
}

int UUT_Block::GetArgIndex(const char* argName) const
{
    int argIndex = -1;
    if (!execObject.IsNull())
        argIndex = execObject->GetParamIndex(argName);

    return argIndex;
}


int UUT_Block::GetMaxDataRowsInGroup(int whichGroup, bool takeDisplayIfIntoAccount) const
{
    int numDataRows = 0;

    if (!execObject.IsNull())
    {
        // SPR142138 -- added takeDisplayIfIntoAccount arg to fix array-of problem when a
        // group before it is completely display-if'd off.  Note that presently all of
        // the callers of UUT_Block::GetMaxDataRowsInGroup always pass in true but I
        // decided to add the arg in case it needs to be called in the future in some
        // context where it wants the max rows even for the display-if'd off rows.
        if (takeDisplayIfIntoAccount)
            numDataRows = execObject->GetMaxDataRowsInGroup(whichGroup, &paramDisplayIf);
        else
            numDataRows = execObject->GetMaxDataRowsInGroup(whichGroup);
    }

    return numDataRows;
}


int UUT_Block::FindCellLabelRow(int row, int col) const
{
    int rowIndex = -1;

    int numRows = GetNumCellRows();
    if (row < numRows)
    {
        for (int r = row - 1; r >= 0 && rowIndex == -1; r--)
        {
            const UTL_ToolCellInfo* cellInfo = cellInfoMatrix.GetCellInfo(r, col);
            if (cellInfo != NULL && cellInfo->GetCellType() == UTL_ToolCellInfo::LABEL)
                rowIndex = r;
        }
    }

    return rowIndex;
}

// NOTE THAT True row and col from GUI are passed in here.  The adjustment will be done
// here if there is showTagName field
int UUT_Block::GetArgIndex(int row, int col, int cellLabelRow) const
{
    // this function returns the argIndex that corresponds to the row,col
    // providing that the cell is an argument and that the cell is one of the data
    // cells for that arg
    int argIndex = -1;

    // get the cell type
    const UTL_ToolCellInfo*    cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    UTL_ToolCellInfo::CellType cellType = UTL_ToolCellInfo::NO_CELL;
    if (cellInfo != NULL)
        cellType = cellInfo->GetCellType();

    // the row has to be at or after CellMatrixParamRow and the cell type has to be
    // STRING, EXPR or OBJECT or else this is not an argument data cell
    if (row >= UUT_Block::GetStaticNumRows() && (cellType == UTL_ToolCellInfo::STRING || cellType == UTL_ToolCellInfo::EXPR || cellType == UTL_ToolCellInfo::OBJECT))
    {
        // find the first row in the group -- this is the label row
        // I am making this function private so that I know I am only be called from
        // other block functions and therefore can trust that if they pass me the label
        // row they got it by calling FindCellLabelRow
        int firstRowInGroup = cellLabelRow;
        if (cellLabelRow == -1)
            firstRowInGroup = FindCellLabelRow(row, col);

        // get the group name
        const char* groupName = NULL;
        if (firstRowInGroup >= UUT_Block::GetStaticNumRows())
        {
            // I need to do this so I can call the non-const function GetCellData
            // GetCellData is not const because it is possible to ues the cell data to
            // modify the cell but I am only reading it here. Going through the less direct
            // route of getting the cellInfo from the matrix did not help because
            // ultimately I still end up passing the this ptr to the UTC_CallbackArgs ctor.
            UUT_Block*       nonConstThis = (UUT_Block*)this;
            UTL_ToolCellData cellData     = nonConstThis->GetCellData(firstRowInGroup, 0);
            groupName                     = cellData.GetDisplayString();
        }

        // get the group index
        int groupIndex = -1;
        if (firstRowInGroup != row && groupName != NULL)
        {
            UTL_BaseMid* mid       = execObject->GetMid();
            int          numGroups = mid->GetNumParamGroups();
            for (int g = 0; g < numGroups && groupIndex == -1; g++)
                if (strcmp(groupName, mid->GetParamGroupName(g)) == 0)
                    groupIndex = g;
            if (groupIndex != -1)
            {
                // Adjust column to which param index in group
                int whichParam = GetParamIndexInGroupForColumn(groupIndex, col);
                argIndex       = mid->GetGroupParamIndex(groupIndex, whichParam);
            }
        }
    }

    return argIndex;
}


bool UUT_Block::FindArrayOfGroupBoundaries(int argIndex, int& groupIndex,
                                           int& indexInGroup, int& begIndex,
                                           int& endIndex) const
{
    bool status = false;

    if (!execObject.IsNull())
        status = execObject->FindArrayOfGroupBoundaries(argIndex, groupIndex, indexInGroup,
                                                        begIndex, endIndex);

    return status;
}


// Set/Get name tag for the array-of argument
bool UUT_Block::SetArrayOfGroupTagName(int paramIndex, int arrayOfIndex,
                                       const char* name, bool forInheritancePropagation)
{
    if (forInheritancePropagation && IsArrayOfArgLocal(paramIndex))
        return true;

    bool status = true;

    std::string currentTag = (GetArrayOfGroupTagName(paramIndex, arrayOfIndex)) ?: "";
    if (name == currentTag)
    {
        // Setting the same value we already have.  Do nothing.  It's important
        // that we do this check and bail out in this case because TagIsValid
        // below would fail in this case.
        return status; // true
    }

    if ((GetIsSureTest()) && (!TagIsValid(name)))
    {
        std::string errorMessage = std::string("Provided tag name '") + name
            + "' conflicts with another name within the test block.";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorMessage.c_str(), "", __FILE__, __LINE__);
        status = false;
        return status;
    }

    if (!execObject.IsNull())
    {
        // get all the group boundaries
        int groupIndex   = -1;
        int indexInGroup = -1;
        int beginIndex   = -1;
        int endIndex     = -1;
        status           = FindArrayOfGroupBoundaries(paramIndex, groupIndex, indexInGroup,
                                            beginIndex, endIndex);

        // If tagname is last elem, then append one more empty row
        if (status && arrayOfIndex == GetArgArrayLen(paramIndex))
        {
            int col = GetColumnIndexForGroupAndParamIndex(groupIndex, indexInGroup);

            // this would be the row if the arg is in the first group
            int row = -1;
            if (!GetIsSureTest())
                row = UUT_Block::GetStaticNumRows() + 1 + arrayOfIndex;
            else
            {
                // get number of entry Setup rows since the UTL_BaseMid doesn't really care what is in the cellMatrix
                // an additional 2.  One for the DeviceSetup header and one for the empty last row
                int entrySetupNumRows = GetSetupVisualInfoSize() + UUT_Block::DEVICE_SETUP_PADDING_ROWS + UUT_Block::AFTER_SETUP_PADDING_ROW;
                row = UUT_Block::GetStaticNumRows() + 1 + arrayOfIndex + entrySetupNumRows;
            }

            // If not in the first group, then iterate thru all groups prior to
            // this, get the number of rows for each and use that to compute the row
            //
            // SPR142138 -- true passed to block->GetMaxDataRowsInGroup tells it to
            // take display-if into account so it passes in paramDisplayIf array to
            // the execObject GetMaxDataRowsInGroup so it will ignore any params in
            // the group that are not displayed.
            for (int g = 0; g < groupIndex; g++)
            {
                int numRowsInGroup = GetMaxDataRowsInGroup(g, true);
                if (numRowsInGroup > 0)
                    row += numRowsInGroup + 1; // add one for the label row;
            }

            status = AppendArrayOfElem(row, col);
        }
        if (status == true)
        {
            status = execObject->SetArrayOfGroupTagName(paramIndex, arrayOfIndex, name);
            if ((GetIsSureTest() == true) && (status == true))
            {
                ReleaseExecuteRowTag(currentTag);
            }

            // Propagate this new name to tests that inherit from me
            // Note that we don't need to do this at load time
            if (parent->NumInheritsFromMe() > 0 && Expr::GetProcessType() != EXPR_PROC_LOADER)
            {
                int numInherits = parent->NumInheritsFromMe();
                for (int fromMe = 0; fromMe < numInherits; fromMe++)
                {
                    UTL_UTest* inheritsFromMe      = (UTL_UTest*)(parent->GetInheritsFromMe(fromMe));
                    UUT_Block* inheritsFromMeBlock = inheritsFromMe->GetBlock(blockNumber);
                    inheritsFromMeBlock->SetArrayOfGroupTagName(paramIndex, arrayOfIndex,
                                                                name, true);
                }
            }

            // if we are inherited from something, then array-of row additions,
            // deletions or name changes require making the array-of group local
            if (!forInheritancePropagation)
            {
                for (int colIndex = beginIndex; colIndex <= endIndex; colIndex++)
                {
                    // get arg index
                    int argIndex = execObject->GetMid()->GetGroupParamIndex(groupIndex, colIndex);
                    execObject->MakeLocal(argIndex);
                    arrayOfArgIsLocal[argIndex] = true;
                }
                ReCreateCellMatrix();
            }

            if (status == true)
                parent->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);
        }
    }
    else
        status = false;
    return status;
}


const char* UUT_Block::GetArrayOfGroupTagName(int paramIndex, int arrayOfIndex) const
{
    const char* nameTag = NULL;
    if (!execObject.IsNull())
        nameTag = execObject->GetArrayOfGroupTagName(paramIndex, arrayOfIndex);

    return nameTag;
}


//------------------------------------------------------------------------------
bool UUT_Block::IsEnabled(ev_SiteNumber site) const
{
    bool isEnabled = false;

    // this has to be there because it is always created,
    // if it isn't decided to return false (even thought the default is true)
    // because that means something is wrong
    Expr* enableExpr = builtInArgs.GetExpr(UUTB_BuiltInArgInfo::ENABLE);
    if (enableExpr != NULL)
        isEnabled = (enableExpr->GetIntValue(site) ? true : false);

    return isEnabled;
}


//------------------------------------------------------------------------------
ev_SiteInfo UUT_Block::GetEnabledSites(const ev_SiteInfo& sites)
{
    ev_SiteInfo enabledSites;
    Expr*       enable = GetEnableExpr();
    if (enable)
        // SPR145634 - FlowNode has an enable expr now so added GetEnabledSites to the
        // expression so both it and the Block can use it.
        enabledSites = enable->GetEnabledSites(sites);

    return enabledSites;
}


//------------------------------------------------------------------------------
void UUT_Block::Disinherit()
{
    builtInArgs.Disinherit();

    if (!execObject.IsNull())
        execObject->Disinherit();

    MakeDeviceSetupLocal();
    MakeExitLocal();

    int num = GetNumResultsProcessing();
    for (int idx = 0; idx < num; ++idx)
    {
        auto rsltProc = GetResultsProcessing(idx);
        if (rsltProc)
            rsltProc->Disinherit();
    }

    ReCreateCellMatrix(true);
}

void UUT_Block::MakeLocal()
{
    builtInArgs.MakeLocal();

    if (!execObject.IsNull())
        execObject->MakeLocal();

    MakeDeviceSetupLocal();
    MakeExitLocal();

    int num = GetNumResultsProcessing();
    for (int idx = 0; idx < num; ++idx)
    {
        auto rsltProc = GetResultsProcessing(idx);
        if (rsltProc)
        {
            rsltProc->MakeLocal();
        }
    }

    // set all the entries in arrayOfArgIsLocal to true
    // note that this has an entry for every arg because it is indexed with the arg
    // index, but only the entries for the array-of args are meaningful
    int numArgs = GetNumArgs();
    arrayOfArgIsLocal.PreSize(numArgs - 1);
    for (int i = 0; i < numArgs; i++)
        arrayOfArgIsLocal[i] = 1;
    
    ReCreateCellMatrix(true);
}


bool UUT_Block::IsArrayOfArgLocal(int whichArg)
{
    if (whichArg >= 0 && whichArg < arrayOfArgIsLocal.LargestDefined() + 1)
        return arrayOfArgIsLocal[whichArg];

    return true;
}


bool UUT_Block::IsArrayOfArgLocal(int row, int col)
{
    const UTL_ToolCellInfo* cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (cellInfo != NULL)
        return IsArrayOfArgLocal(cellInfo->GetCellId1());

    return false;
}


bool UUT_Block::HasAnyLocalExpr() const
{
    // check the built-in args
    if (builtInArgs.HasAnyLocalExpr())
        return true;

    // if we are still here, then the built-in args are all inherited
    // so if there is no exec object, then there are no params, so there is nothing local
    if (execObject.IsNull())
        return false;

    // now check the params
    int numParams = execObject->GetNumParams();
    for (int p = 0; p < numParams; p++)
    {
        if (execObject->ParamIsArray(p) && HasAnyLocalArrayOfExpr(p))
            return true;

        if (execObject->ParamIsExpr(p))
        {
            Expr* expr = execObject->GetParam(p);
            if (expr && expr->IsValueLocal())
                return true;
        }
    }

    // Check the ResultsProcessing objects.
    int numResultsProcessing = GetNumResultsProcessing();
    for (int rpIndex = 0; rpIndex < numResultsProcessing; ++rpIndex)
    {
        const UUT_ResultsProcessing* rsltsPorccesing = GetResultsProcessing(rpIndex);
        if (rsltsPorccesing->HasAnyLocalExpr())
        {
            return true;
        }
    }

    return false;
}


bool UUT_Block::HasAnyLocalArrayOfExpr(int whichArg) const
{
    // Note: this is called from two places, above in HasAnyLocalExpr and from
    // UUT_Block::Save.  In both cases the parameters are being iterated so the exec
    // object cannot be NULL in either of those contexts.

    ev_ArrayOfExpr* exprArr = execObject->GetArrayParam(whichArg);
    if (exprArr == NULL)
        return false;

    int arrLen = exprArr->GetLen();
    for (int i = 0; i < arrLen; i++)
    {
        Expr* expr = exprArr->GetElement(i);
        if (expr != NULL && expr->IsValueLocal())
            return true;
    }

    return false;
}


//------------------------------------------------------------------------------
void UUT_Block::CallExecObjErrorHandler(EVO_FlowNode* flownode)
{
    if (!execObject.IsNull())
        execObject->CallErrorHandler(blockNumber, flownode);
}


//------------------------------------------------------------------------------
UTL_BreakpointSet* UUT_Block::GetBlockBreakpointSet()
{
    return BlockBPSet.dref();
}

//------------------------------------------------------------------------------
UTL_BreakpointList UUT_Block::GetBreakpointList()
{
    UTL_BreakpointList bplist;
    UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
    if (bpset != NULL)
    {
        bplist = bpset->GetList(UTL_BPL_Used);
    }
    return bplist;
}


//------------------------------------------------------------------------------
bool UUT_Block::SetBreakpointList(const UTL_BreakpointList& blist)
{
    //Take the given list and set the breakpoints according to the list if the breakpoints exist.
    UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
    if (bpset != NULL)
    {
        bpset->SetFromBreakpointList(blist);
        UpdateTestBreakpointSet();
        return true;
    }
    return false;
}


//------------------------------------------------------------------------------
bool UUT_Block::AddNewBreakpoint(const char* name)
{
    UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
    if (bpset != NULL)
    {
        bpset->AddNewBreakpoint(name, true);
        UpdateTestBreakpointSet();
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
bool UUT_Block::UpdateTestBreakpointSet()
{
    bool               result = false;
    UTL_BreakpointSet* bpset  = GetBlockBreakpointSet();
    if (bpset != NULL)
    {
        UTL_UTest* utest = (UTL_UTest*)GetParent();
        result           = utest->UpdateTestBreakpointSet(*bpset);
    }
    return result;
}


//------------------------------------------------------------------------------
const char* UUT_Block::GetBreakpointState()
{
    UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
    if (bpset != NULL)
    {
        const char* bpstring = bpset->GetToolString();
        return bpstring;
    }
    return "";
}


//------------------------------------------------------------------------------
bool UUT_Block::LoadBreakpointsFromMethod()
{
    bool result = true;
    if (!execObject.IsNull())
    {
        UTL_BaseMid* mid = execObject->GetMid();
        if (mid != NULL)
        {
            if (mid->GetType() == EV_MID_TM_FAMILY)
            {
                UTL_TMFamily*       tmfamily = (UTL_TMFamily*)mid;
                UTL_BreakpointCore* bp_core  = EV_CURTP->GetBreakpointCore();
                if (bp_core != NULL)
                {
                    UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
                    if (bpset != NULL)
                    {
                        bpset->ClearBreakpointSet();
                        int numbp = tmfamily->NumLocalBreakpoints();
                        for (int jj = 0; jj < numbp; jj++)
                        {
                            const char* locname = tmfamily->GetLocalBreakpoint(jj);
                            bpset->AddNewBreakpoint(locname, false);
                            bp_core->RegisterLocalBreakpoint(locname);
                        }
                        // update the parent's BreakpointSet since this set changed.
                        UpdateTestBreakpointSet();
                    }
                }
                UTL_BreakpointSet* globBPSet = EV_CURTP->GetBreakpoints();
                if (globBPSet != NULL)
                {
                    int numbp = tmfamily->NumGlobalBreakpoints();
                    for (int jj = 0; jj < numbp; jj++)
                    {
                        const char* globname = tmfamily->GetGlobalBreakpoint(jj);
                        globBPSet->AddNewBreakpoint(globname, false);
                        bp_core->RegisterBreakpoint(globname);
                    }
                }
            }
        }
    }
    return result;
}

//------------------------------------------------------------------------------
void UUT_Block::RegisterCharacterizationResultEnable(const char* resultName, bool enable)
{
    if (NULL == resultName)
    {
        return;
    }

    int size = charResultEnableNames.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
    {
        const char* name = charResultEnableNames[ii];
        if (NULL != name)
        {
            if (strcmp(resultName, name) == 0)
            {
                charResultEnables[ii] = enable;
                return;
            }
        }
    }
    charResultEnableNames.Submit(size, resultName);
    charResultEnables[size] = enable;
}

//------------------------------------------------------------------------------
void UUT_Block::DeleteCharacterizationResultEnable(const char* resultName)
{
    if (NULL == resultName)
    {
        return;
    }

    int size = charResultEnableNames.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
    {
        const char* name = charResultEnableNames[ii];
        if (NULL != name)
        {
            if (strcmp(resultName, name) == 0)
            {
                charResultEnableNames.Squeeze(ii);
                charResultEnables.Squeeze(ii);
                return;
            }
        }
    }
}

//------------------------------------------------------------------------------
bool UUT_Block::GetCharacterizationResultEnable(const char* resultName)
{
    if (NULL == resultName)
    {
        return false;
    }

    int size = charResultEnableNames.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
    {
        const char* name = charResultEnableNames[ii];
        if (NULL != name)
        {
            if (strcmp(resultName, name) == 0)
            {
                return (1 == charResultEnables[ii]);
            }
        }
    }
    charResultEnableNames.Submit(size, resultName);
    charResultEnables[size] = false;
    return (1 == charResultEnables[size]);
}

bool UUT_Block::CharacterizationResultEnableNameExist(const char* resultName)
{
    if (NULL == resultName)
    {
        return false;
    }

    int size = charResultEnableNames.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
    {
        const char* name = charResultEnableNames[ii];
        if (NULL != name)
        {
            if (strcmp(resultName, name) == 0)
            {
                return true;
            }
        }
    }
    return false;
}

//------------------------------------------------------------------------------
const ShmStringArray& UUT_Block::GetCharacterizationResultEnableNames()
{
    return charResultEnableNames;
}

//------------------------------------------------------------------------------
void UUT_Block::InstantiateDeviceSetups()
{
    if (GetDeviceSetup() == nullptr)
        SetDeviceSetup(new (BASE_SHMINFO) UNO_DeviceSetup());
    if (GetExit() == nullptr)
        SetExit(new (BASE_SHMINFO) UNO_DeviceSetup());
}

//------------------------------------------------------------------------------
UNO_DeviceSetup* UUT_Block::GetDeviceSetup() const
{
    return deviceSetup.dref();
}

//------------------------------------------------------------------------------
void UUT_Block::SetDeviceSetup(UNO_DeviceSetup* setup, bool inherit)
{

    ClearDeviceSetup();

    isDeviceSetupLocal = !inherit;

    if (setup)
    {
        setup->SetCreatedByObjectAccessor(); // flag devicesetup to not be saved
        if (isDeviceSetupLocal && !setup->GetNameSafe()[0])
        {
            auto utest = GetParent();
            const char* uname = (utest) ? utest->GetDisplayName() : nullptr;
            const char* title = GetTitle();
            if (uname && title && *uname && *title)
            {
                std::string name = uname + std::string("_") + title + "_Setup";
                setup->Rename(name.c_str());
            }
        }
        deviceSetup = *setup;
        setup->AddAncestor(this);
    }

    if (Expr::GetProcessType() == EXPR_PROC_LOADER)
        return;

    // propagate to inheritsFromMe
    int num = parent->NumInheritsFromMe();
    for (int inheritsIdx = 0; inheritsIdx < num; ++inheritsIdx)
    {
        UTL_UTest* test  = static_cast<UTL_UTest*>(parent->GetInheritsFromMe(inheritsIdx));
        UUT_Block* block = (test ? test->GetBlock(blockNumber) : nullptr);
        if (block && !block->isDeviceSetupLocal)
            block->SetDeviceSetup(setup, true);
    }
}

//------------------------------------------------------------------------------
void UUT_Block::MakeDeviceSetupLocal()
{
    if (!isDeviceSetupLocal)
    {
        if (!deviceSetup.IsNull())
        {
            deviceSetup.dref()->DelAncestor(this);
            deviceSetup = new ( BASE_SHMINFO ) UNO_DeviceSetup(*deviceSetup.dref());
        }
        else
            deviceSetup = new ( BASE_SHMINFO ) UNO_DeviceSetup();
        // add newly created DeviceSetup to UUT_Block ancestor
        deviceSetup.dref()->AddAncestor(this);
        isDeviceSetupLocal = true;
    }
}

//------------------------------------------------------------------------------
void UUT_Block::ClearDeviceSetup()
{
    auto saveDeviceSetup = GetDeviceSetup();
    deviceSetup.SetNull();
    if (saveDeviceSetup)
    {
        if (isDeviceSetupLocal)
        {
            saveDeviceSetup->Destruct();
            saveDeviceSetup = nullptr;
        }
        else
            saveDeviceSetup->DelAncestor(this);
    }
}

//------------------------------------------------------------------------------
UNO_DeviceSetup* UUT_Block::GetExit() const
{
    return exitSetup.dref();
}

//------------------------------------------------------------------------------
void UUT_Block::SetExit(UNO_DeviceSetup* setup, bool inherit)
{
    ClearExit();

    isExitLocal = !inherit;

    if (setup)
    {
        // if (!setup->GetNameSafe()[0])
        // {
        //     auto utest = GetParent();
        //     auto uname = (utest) ? utest->GetDisplayName() : nullptr;
        //     std::string name = (uname ?: "") + std::string("_") + GetTitle() + "_ExitSetup";
        //     setup->Rename(name.c_str());
        // }
        exitSetup = *setup;
        setup->AddAncestor(this);
    }

    if (Expr::GetProcessType() == EXPR_PROC_LOADER)
        return;

    // propagate to inheritsFromMe
    int num = parent->NumInheritsFromMe();
    for (int inheritsIdx = 0; inheritsIdx < num; ++inheritsIdx)
    {
        UTL_UTest* test  = static_cast<UTL_UTest*>(parent->GetInheritsFromMe(inheritsIdx));
        UUT_Block* block = (test ? test->GetBlock(blockNumber) : nullptr);
        if (block && !block->isExitLocal)
            block->SetExit(setup, true);
    }
}

//------------------------------------------------------------------------------
void UUT_Block::MakeExitLocal()
{
    if (!isExitLocal)
    {
        if (!exitSetup.IsNull())
        {
            exitSetup.dref()->DelAncestor(this);
            exitSetup = new( BASE_SHMINFO ) UNO_DeviceSetup(*exitSetup.dref());
        }
        else
            exitSetup = new( BASE_SHMINFO ) UNO_DeviceSetup();
        // add newly created DeviceSetup to UUT_Block ancestor
        exitSetup.dref()->AddAncestor(this);
        isExitLocal = true;
    }
}

//------------------------------------------------------------------------------
void UUT_Block::ClearExit()
{
    auto saveExitSetup = GetExit();
    exitSetup.SetNull();
    if (saveExitSetup)
    {
        if (isExitLocal)
        {
            saveExitSetup->Destruct();
            saveExitSetup = nullptr;
        }
        else
            saveExitSetup->DelAncestor(this);
    }
}

void UUT_Block::SetAncChange__vtl(BaseStatusObj*    obj,
                                  const EVO_Status& status,
                                  EVO_StatusData*   data)
{
    bool done = false;

    // When doing a destruct (not overlay), obj is the object being deleted.
    // For overlay, obj is a_NullSymbol replacing old object.
    const BaseSymbol* oldobj = (const BaseSymbol*)obj;
    if (status.IsChangeBitSet(EVO_Status::ChangedSubObj) && data)
    {
        auto dataType = data->GetType();
        if (dataType == EVO_StatusData::DeviceSetupStatusData && Expr::GetProcessType() != EXPR_PROC_LOADER)
        {
            DeviceSetupStatusData* deviceSetupStatus = (DeviceSetupStatusData*)data;
            if (obj && !matrixCreationInProgress && deviceSetupStatus->isStructureChange)
            {
                // If this is set, that means a sub-object was deleted
                FindAndCollapseDeletedDeviceSetupSubObject(deviceSetupStatus->rowTag);

                ReCreateCellMatrix(false);
                done = true;
            }
            if (obj && deviceSetupStatus->isCacheRebuilt)
            {
                if (GetDeviceSetup() == oldobj)
                    CacheSetupBreakPoints();

                if (GetExit() == oldobj)
                    CacheExitSetupBreakPoints();

                done = true;
            }
        }
    }
    else if (status.IsChangeBitSet(EVO_Status::DeletedSubObj))
    {
        if (GetDeviceSetup() == oldobj)
        {
            ClearDeviceSetup();
            done = true;
        }
        if (GetExit() == oldobj)
        {
            ClearExit();
            done = true;
        }
    }

    if (!done)
    {
        int num_anc = parent->NumAncestors();
        for (int ii = 0; ii < num_anc; ii++)
        {
            BaseStatusObj* anc = parent->GetAncestor(ii);
            anc->SetAncChange(obj, status, data);
        }
    }
}

//------------------------------------------------------------------------------
void UUT_Block::DebugDump(FILE* file, unsigned int indent)
{
    // if I end up having to auto-gen names then this will always have a title
    // but for now handle a null title
    // ditto about the parent
    const char* blockTitle = title.GetString();
    fprintf(file, "%sBlock Title = %s (block %d in test %s is %s,)\n", Indent(indent),
            (blockTitle == NULL ? "NO NAME" : blockTitle), blockNumber,
            (parent.IsNull() ? "NO PARENT TEST" : parent->GetFullName()),
            (isOpen ? "open" : "closed"));

    builtInArgs.DebugDump(file, indent + 1);

    if (HasCellMatrix() == true)
    {
        if (!getenv("DUMP_CELL_MATRIX"))
            fprintf(file, "%sPlease do--> setenv DUMP_CELL_MATRIX if you want to dump CellMatrix info\n", Indent(indent + 1));
        else
        {
            fprintf(file, "%sBegin Block Cell Matrix:\n", Indent(indent + 1));
            cellInfoMatrix.DebugDump(file, indent + 2);
            fprintf(file, "%sEnd Block Cell Matrix\n", Indent(indent + 1));
        }
    }
    else
        fprintf(file, "%sCellInfoMatrix is empty.\n", Indent(indent + 1));

    if (execObject.IsNull())
        fprintf(file, "%sExec Object is NULL.\n", Indent(indent + 1));
    else
        execObject->DebugDump(file, indent + 1);

    // dnguyen_UTL125834
    fprintf(file, "%sshowTagName = %s\n", Indent(indent + 1), BooleanName(showTagName));
    fprintf(file, "%swrapArgs = %s\n", Indent(indent + 1), BooleanName(wrapArgs));
    fprintf(file, "%sCellMatrixParamRow = %d\n", Indent(indent + 1), UUT_Block::GetStaticNumRows());
    fprintf(file, "%sInvalidBlockNumber = %d\n", Indent(indent + 1), InvalidBlockNumber);

    int paramSize = paramDisplayIf.GetSize();
    int i;
    for (i = 0; i < paramSize; i++)
    {
        UUT_ParamDisplayIf* paramDisplay = paramDisplayIf[i].dref();
        if (paramDisplay != NULL)
            paramDisplay->DebugDump(file, indent + 1);
    }
    int numGroups = paramGroupLabels.GetSize();
    fprintf(file, "%sparamGroupLabel", Indent(indent + 1));
    for (i = 0; i < numGroups; i++)
        fprintf(file, "[%d] = %s\n%s               ", i, paramGroupLabels[i], Indent(indent + 1));

    if (!numGroups)
        fprintf(file, " is NULL");
    fprintf(file, "\n");

    // print the breakpoints for this block
    UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
    if (bpset != NULL)
    {
        fprintf(file, "%s%s TestGroup %s BreakpointSet\n", Indent(indent + 1), blockTitle, GetParent()->GetDisplayName());
        bpset->DebugDump(file, indent + 1);
    }

    // CharacterizationEnableNames
    const ShmStringArray& tempNames = GetCharacterizationResultEnableNames();
    int                   csize     = tempNames.LargestDefined() + 1;
    if (csize > 0)
    {
        fprintf(file, "%s%s TestGroup %s Characterization Enable Settings\n", Indent(indent + 1), blockTitle, GetParent()->GetDisplayName());
        for (int ii = 0; ii < csize; ii++)
        {
            fprintf(file, "%s%s Enable set to %s\n", Indent(indent + 1), tempNames[ii],
                    (GetCharacterizationResultEnable(tempNames[ii]) > 0 ? "true" : "false"));
        }
    }
    fprintf(file, "%sUserPrivacy = %d\n", Indent(indent + 1), static_cast<int>(UserPrivacy));
    fprintf(file, "%sDerivedPrivacy = %d\n", Indent(indent + 1), static_cast<int>(DerivedPrivacy));

    auto setup = GetDeviceSetup();
    fprintf(file, "%sDeviceSetup = %s, isDeviceSetupLocal = %s\n", Indent(indent + 1), (setup ? setup->GetFullName() : ""), (isDeviceSetupLocal ? "True" : "False"));
    setup->DebugDump(file, indent + 2);

    auto exit = GetExit();
    fprintf(file, "%sExit = %s, isExitLocal = %s\n", Indent(indent + 1), (exit ? exit->GetFullName() : ""), (isExitLocal ? "True" : "False"));
    exit->DebugDump(file, indent + 2);

    // Dump results processing functions
    int numResultsProcessing = GetNumResultsProcessing();
    if (numResultsProcessing > 0)
    {
        fprintf(file, "%sNumber of ResultsProcessing = %d\n", Indent(indent + 1), numResultsProcessing);
        for (int idx = 0; idx < numResultsProcessing; ++idx)
        {
            auto rsltProc = GetResultsProcessing(idx);
            if (rsltProc)
                rsltProc->DebugDump(file, indent + 1, idx);
        }
    }

    // Dump row breakpoints
    for (int section = 0; section < NumSections; ++section)
    {
        fprintf(file, "%sBreakpoints for section: %d: ", Indent(indent + 1), section);
        for (int row = 0; row <= singleStepBreakpointEnables[section].LargestDefined(); ++row)
        {
            switch (singleStepBreakpointEnables[section][row])
            {
            case 0: fprintf(file, "[%d] Off, ", row); break;
            case 1: fprintf(file, "[%d] On, ", row); break;
            case 2: fprintf(file, "[%d] Fail, ", row); break;
            default: fprintf(file, "[%d] Unknown, ", row); break;
            }
        }
        fprintf(file, "\n ");
    }
}

bool UUT_Block::IsResultsProcessingTagNameInherited(int rpIndex)
{
    bool returnValue = false;

    int numResultsProcessing = GetNumResultsProcessing();
    if ((rpIndex >= 0) && (rpIndex < numResultsProcessing))
    {
        auto rp = GetResultsProcessing(rpIndex);
        if (rp)
        {
            returnValue = !rp->IsTagLocal();
        }
    }

    return returnValue;
}

bool UUT_Block::IsResultsProcessingCommentInherited(int rpIndex)
{
    bool returnValue = false;

    int numResultsProcessing = GetNumResultsProcessing();
    if ((rpIndex >= 0) && (rpIndex < numResultsProcessing))
    {
        auto rp = GetResultsProcessing(rpIndex);
        if (rp)
        {
            returnValue = !rp->IsCommentLocal();
        }
    }

    return returnValue;
}

