////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      aio_utest.cxx
// Created:     Friday June 22, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/22/07       Initial implementation, diana_UTL_114520
//
////////////////////////////////////////////////////////////////////////////////


// #include "aio.tab.h"
// #include "aio_utest.hxx"
// #include "include/object_load.hxx"
#include <UTL_UTest.h>
#include "UNO_TestGroup.hxx"
// #include "CodedString.hxx"
// #include "SourceInfo.hxx"

#include <UTL_BaseMid.h>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/TestGroup.h"
#include "converters/convertBaseObject.h"
#include "include/UTL_TMBaseExec.h"
#include "include/TestProg.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetTestGroup function (which takes a TestGroup BaseSymbol object as input and
// outputs a ProgramData::TestGroup object) with the central dispatcher.
std::shared_ptr<ProgramData::TestGroup> GetTestGroup(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerTestGroup(EV_TESTGROUP, GetTestGroup);
}

struct GroupIndices
{
    int groupIndex;
    int groupBegIndex;
    int groupEndIndex;
    GroupIndices()
        : groupIndex(-1)
        , groupBegIndex(-1)
        , groupEndIndex(-1)
    {
    }
    bool valid() { return (groupIndex >= 0 && groupBegIndex >= 0 && groupBegIndex >= 0); }
};

GroupIndices FindGroup(const ProgramData::TestGroup_ArrayOfGroup& arrayOfGroup, UTL_TMBaseExec* execObj, EV_String& errorString)
{
    GroupIndices groupIndices;

    int numNames     = arrayOfGroup.arrayOfs.size();
    int numRows      = arrayOfGroup.rows.size();
    int indexInGroup = -1;

    // if there were array-of names provided, use them to identify the group
    // if not then so long as one of the rows contains a name we can use that to find
    // the group
    if (numNames > 0)
    {
        for (auto nameField : arrayOfGroup.arrayOfs)
        {
            if (!nameField)
                continue;
            const string& name     = *nameField;
            int           argIndex = execObj->GetParamIndex(name.c_str());
            if (argIndex < 0)
            {
                // arg name was not found in this block
                errorString.concatSprintf("method %s has no such argument named %s.\n ",
                                          execObj->GetName(), name.c_str());
            }
            else
            {
                int thisGroupIndex = -1;
                int status         = execObj->FindArrayOfGroupBoundaries(argIndex, thisGroupIndex,
                                                                 indexInGroup,
                                                                 groupIndices.groupBegIndex, groupIndices.groupEndIndex);
                if (status)
                {
                    if (groupIndices.groupIndex == -1)
                    {
                        groupIndices.groupIndex = thisGroupIndex;
                    }
                    else if (thisGroupIndex != groupIndices.groupIndex)
                    {
                        // make sure this one is in the same group
                        errorString.concatSprintf("argument %s in method %s is not an ArrayOf.\n ",
                                                  name.c_str(), execObj->GetName());
                    }
                }
                else
                {
                    // this arg is not an array-of
                    errorString.concatSprintf("argument named %s is not an ArrayOf.\n ", name.c_str());
                }
            }
        }
    }
    else if (numRows > 0)
    {
        // Just find the first row with an entry and use it to identify the group
        // I don't need to check all the rows for consistency here because the load
        // function does that. I did it for the names array above because the load
        // function doesn't need to do any more with those names.
        for (auto rowField : arrayOfGroup.rows)
        {
            if (!rowField)
                continue;

            const ProgramData::TestGroup_ArrayOfGroupRow& row = *rowField;
            if (!row.elements.empty() && row.elements.front())
            {
                const ProgramData::TestGroup_ArrayOfGroupRowElement& firstRowElement = *row.elements.front();
                std::string                                          argName         = firstRowElement.name.value_or("");
                int                                                  argIndex        = execObj->GetParamIndex(argName.c_str());
                bool                                                 status          = true;
                if (argIndex < 0)
                {
                    // arg name was not found in this block
                    status = false;
                    errorString.concatSprintf("method %s has no such argument named %s.\n ",
                                              execObj->GetName(), argName.c_str());
                }
                else
                {
                    status = execObj->FindArrayOfGroupBoundaries(argIndex, groupIndices.groupIndex,
                                                                 indexInGroup,
                                                                 groupIndices.groupBegIndex, groupIndices.groupEndIndex);
                }
                if (!status)
                {
                    errorString.concatSprintf("argument named %s is not an ArrayOf.\n", argName.c_str());
                }
                // we found a row with an element -- we either have our group boundaries or
                // we had an error -- either way end the loop
                break;
            }
        }
    }
    return groupIndices;
}

bool LoadArrayOfGroup(const ProgramData::TestGroup_ArrayOfGroup& arrayOfGroup, UTL_TMBaseExec* execObj, EV_String& errorString)
{
    UTL_BaseMid* mid    = execObj->GetMid();
    bool         status = true;
    if (mid == NULL)
    {
        // this function is only called if PutExecObject succeeded,
        // so this should never happen
        errorString.concatSprintf("ArrayGroup cannot be loaded, exec object is NULL\n");
        status = false;
    }
    else
        errorString.concatSprintf("ArrayGroup cannot be loaded, ");

    // this initializes member variables groupIndex, groupBegIndex, and groupEndIndex
    GroupIndices groupIndices = FindGroup(arrayOfGroup, execObj, errorString);

    // tell each row to load
    int numRows = arrayOfGroup.rows.size(); // get_last returns last index
    if (numRows > 0 && groupIndices.valid())
    {
        // iterate all the rows and make sure all the entries are args of the block and are
        // in the same group
        int rIndex = 0;
        for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
        {
            if (!arrayOfGroup.rows[rowIndex])
                continue;
            const ProgramData::TestGroup_ArrayOfGroupRow& row(*arrayOfGroup.rows[rowIndex]);
            for (auto elementField : row.elements)
            {
                if (!elementField)
                    continue;
                const ProgramData::TestGroup_ArrayOfGroupRowElement& element(*elementField);
                if (element.name)
                {
                    const std::string& elementName(*element.name);

                    int gIndex    = -1;
                    int indexInG  = -1;
                    int gBegIndex = -1;
                    int gEndIndex = -1;
                    execObj->FindArrayOfGroupBoundaries(elementName.c_str(), gIndex, indexInG,
                                                        gBegIndex, gEndIndex);
                    if (gIndex != groupIndices.groupIndex)
                    {
                        status = false;
                        errorString.concatSprintf("argument named %s in row %d "
                                                  "is not in that ArrayGroup\n",
                                                  elementName.c_str(), rIndex);
                    }
                }
            }
        }

        if (status)
        { // everything is good
            // presize all of the array-ofs in the group
            for (int arrIndex = groupIndices.groupBegIndex; arrIndex <= groupIndices.groupEndIndex; arrIndex++)
            {
                int paramIndex = mid->GetGroupParamIndex(groupIndices.groupIndex, arrIndex);
                execObj->PreSizeArray(paramIndex, numRows);
            }

            // load the args
            for (int rowIndex = 0; rowIndex < numRows && status; rowIndex++)
            {
                if (!arrayOfGroup.rows[rowIndex])
                    continue;
                const ProgramData::TestGroup_ArrayOfGroupRow& row(*arrayOfGroup.rows[rowIndex]);

                if (row.tagName)
                {
                    // There is other processing of the ArrayOf group syntax that tries to be
                    // flexible and not require these arrayOfGroup.arrayOfs.  But in order to guarantee that
                    // we set all the tag names properly, these must in fact be there.  We cannot
                    // take care of the tag names in the 2nd loop below because we could have empty rows.
                    for (auto arrayOfField : arrayOfGroup.arrayOfs)
                    {
                        if (!arrayOfField)
                            continue;
                        const std::string& arrayOfName(*arrayOfField);
                        int                argIndex = execObj->GetParamIndex(arrayOfName.c_str());

                        // Store the tag name
                        std::string tagName(row.tagName.value_or(""));
                        execObj->SetArrayOfGroupTagName(argIndex, rowIndex, tagName.c_str());
                    }
                }
                for (auto elementField : row.elements)
                {
                    if (!elementField)
                        continue;
                    const ProgramData::TestGroup_ArrayOfGroupRowElement& element(*elementField);
                    std::string                                          elementName(element.name.value_or(""));
                    int                                                  argIndex = execObj->GetParamIndex(elementName.c_str());

                    Expr* argExpr = execObj->GetParam(argIndex, rowIndex);
                    if (argExpr && element.expression)
                    {
                        LoadExpression(argExpr, *element.expression);
                        argExpr->MakeInheritedValueLocal();
                    }
                }
            }
        }
    }

    return status;
}

bool LoadArgument(const ProgramData::TestGroup_ExecArgument& argument, UTL_TMBaseExec* execObj, EV_String& errorString)
{
    if (execObj == NULL)
        return false;

    bool status = true;
    // we should either have arg or arrayOfGroup
    if (argument.arrayOfGroup)
    {
        // tell the group to load
        status = LoadArrayOfGroup(*argument.arrayOfGroup, execObj, errorString);
    }
    else if (argument.argumentName)
    {
        // this is a single expression
        int argIndex = execObj->GetParamIndex(argument.argumentName->c_str());
        if (argIndex < 0)
        {
            errorString.concatSprintf("Can't load argument named %s, "
                                      "method %s has no such argument\n",
                                      argument.argumentName->c_str(), execObj->GetName());
            status = false;
        }
        else if (argument.argumentCell)
        {
            Expr* argExpr = execObj->GetParam(argIndex);
            if (argExpr)
            {
                LoadExpression(argExpr, *argument.argumentCell);
                argExpr->MakeInheritedValueLocal();
            }
        }
    }
    return status;
}

static inline bool isEmpty(const char* str) { return (!str || *str == 0); }

static void LoadBlock(const ProgramData::TestGroup_TestBlock& block, UUT_Block* ublock, bool inherited = false)
{
    if (!ublock)
        return;

    if (!inherited && block.title)
        ublock->SetTitle(block.title->c_str());

    // wrapping is off by default so only need to set it if it is true
    if (block.wrapCells && *block.wrapCells)
        ublock->TurnWrappingOn();

    // load the built-in args except for value, we need to load the exec obj first for it
    // SPR132895, move result loading below with value for case where it references value
    if (block.enable && block.enable->inputString)
        ublock->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE, block.enable->inputString->c_str());
    if (block.continueOnFail && block.continueOnFail->inputString)
        ublock->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, block.continueOnFail->inputString->c_str());

    // SPR167510: This is a hack we put in for U1703 and we need to remove it
    // when Unison Program Translation in U1709 includes this translation
    const char* method = (block.methodName ? block.methodName->c_str() : (inherited ? ublock->GetExecObjectName() : 0));
    if (method && strcmp(method, "LTXC::FocusCalibration") == 0)
    {
        auto& ncblock = const_cast<ProgramData::TestGroup_TestBlock&>(block);
        for (auto& arg : ncblock.arguments)
        {
            if (arg && arg->argumentName && *arg->argumentName == "CalibrationFile")
                arg->argumentName = "FixtureCalFileName";
        }
    }

    if (inherited || block.methodName)
    {
        EV_String errorString;
        errorString.sprintf("Failure loading execution object %s into block %s of test %s:\n", block.methodName ? block.methodName->c_str() : "",
                            (ublock->GetTitle() ? ublock->GetTitle() : "<an unnamed block>"),
                            ublock->GetParent()->GetFullName());

        // The false passed into PutExecObject tells it not to create the cell matrix.
        // We don't need that unless the test object is opened in the GUI so no need to
        // incur that overhead or memory usage especially in production mode.
        // The GUI calls a method to tell the test when it is opening it and the matrix
        // will be created then if it doesn't exist yet.
        bool success = (inherited || ublock->PutExecObject(block.methodName->c_str(), false));
        if (success)
        {
            auto& ncblock = const_cast<ProgramData::TestGroup_TestBlock&>(block);
            for (auto&& arg : ncblock.arguments)
            {
                bool argLoaded = LoadArgument(*arg, ublock->GetExecObjectForLoad(), errorString);

                // if an arg does not load, go ahead and try to load the rest,
                // but mark overall success as failed
                if (!argLoaded)
                    success = false;
            }
        }
        else
            errorString.concatSprintf("%s is not a valid execution object\n", block.methodName->c_str());

        if (!success)
            tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR",
                             0, __FILE__, __LINE__, errorString.getString());
    }

    // load the value expr after the exec object because that potentially sets the jam
    // type and that will be needed if the expr is more than just its #
    // SPR132895, move result here to for case where it references value
    if (block.value && block.value->inputString)
        ublock->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::VALUE, block.value->inputString->c_str());
    if (block.result && block.result->inputString)
        ublock->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::RESULT, block.result->inputString->c_str());

    // load the Characterization enables
    for (auto&& charResult : block.characterizationResults)
    {
        if (charResult && !inherited)
            ublock->RegisterCharacterizationResultEnable(charResult->resultName->c_str(), *charResult->enable);
    }

    if (block.privacy)
        ublock->SetUserPrivacy(ProgramData::convert(*block.privacy));

    if (block.setup)
    {
        BaseSymbol* symbol = GetReferencedObject(block.setup.value());
        if (!symbol || symbol->GetType() != EV_DEVICE_SETUP)
            ObjectProcessorError("DeviceSetup %s not found", symbol ? symbol->Id() : "(unknown)");
        else
            ublock->SetDeviceSetup(static_cast<UNO_DeviceSetup*>(symbol));
    }
    if (block.exitSetup)
    {
        BaseSymbol* symbol = GetReferencedObject(block.exitSetup.value());
        if (!symbol || symbol->GetType() != EV_DEVICE_SETUP)
            ObjectProcessorError("DeviceSetup %s not found", symbol ? symbol->Id() : "(unknown)");
        else
            ublock->SetExit(static_cast<UNO_DeviceSetup*>(symbol));
    }
    int index = 0;
    for (auto resultsProcessingField : block.resultsProcessing)
    {
        bool success = true;

        if (!resultsProcessingField)
        {
            ++index;
            continue;
        }

        EV_String errorString;
        if (resultsProcessingField->functionName)
        {
            errorString.sprintf("Failure loading results processing function %s into block %s of test %s:\n", resultsProcessingField->functionName.value().c_str(),
                                (ublock->GetTitle() ? ublock->GetTitle() : "<an unnamed block>"),
                                ublock->GetParent()->GetFullName());
        }
        else
        {
            errorString.sprintf("Failure loading results processing %d into block %s of test %s:\n", index,
                                (ublock->GetTitle() ? ublock->GetTitle() : "<an unnamed block>"),
                                ublock->GetParent()->GetFullName());
        }

        ProgramData::TestGroup_ResultsProcessing const& resultsProcessing = resultsProcessingField.value();
        UUT_ResultsProcessing* rp = ublock->GetResultsProcessing(index, resultsProcessing.tagName.value_or(""));
        if (resultsProcessingField->functionName)
        {
            rp->PutFunction(resultsProcessing.functionName.value().c_str());
        }

        for (auto&& arg : resultsProcessing.arguments)
        {
            if (!arg) continue;
            if (!LoadArgument(arg.value(), rp->GetExecObjectForLoad(), errorString))
            {
                success = false;
            }
        }

        // if (resultsProcessing.tagName)
        // {
        //     if (!rp->SetTag(resultsProcessing.tagName.value()))
        //     {
        //         errorString.concatSprintf("Can't set ResultsProcessing tag to \"%s\"\n",
        //                                   resultsProcessing.tagName.value().c_str());
        //         success = false;
        //     }
        // }

        if (resultsProcessing.comment)
            rp->SetComment(resultsProcessing.comment.value());

        if (resultsProcessing.enable)
        {
            if (resultsProcessing.enable.value().inputString == "TRUE")
            {
                rp->SetEnable(true);
            }
            else
            {
                rp->SetEnable(false);
            }
        }

        if (!success)
        {
            tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR",
                             0, __FILE__, __LINE__, errorString.getString());
        }

        ++index;
    }
}

// in aio_newflow.cxx
extern void LoadFlowNodeBasePre(const ProgramData::Field<ProgramData::FlowNode_Base>& base, EVO_SharedFlowNode* sharedFlowNode, bool loadPost);
extern void LoadFlowNodeBasePost(const ProgramData::Field<ProgramData::FlowNode_Base>& base, EVO_SharedFlowNode* sharedFlowNode);
extern void SaveFlowNodeBase(EVO_SharedFlowNode*, ProgramData::FlowNode_Base&);

void BaseSymbolLoadVisitor::visit(const ProgramData::TestGroup& programDataObject)
{
    if (object->GetType() != EV_TESTGROUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    if (object->IsLoaded())
        return;

    UNO_TestGroup* testgroup = static_cast<UNO_TestGroup*>(object);
    testgroup->SetLoaded();
    LoadBaseSymbol(programDataObject, testgroup);

    LoadFlowNodeBasePre(programDataObject, testgroup, !programDataObject.exec);

    if (!programDataObject.exec)
        return;

    auto&      exec  = *programDataObject.exec;
    UTL_UTest* utest = new (BASE_SHMINFO) UTL_UTest(testgroup);

    bool               error = false;
    std::ostringstream errStrm;
    errStrm << "TestGroup " << programDataObject.name << ":\n";

    if (programDataObject.sourceFile)
        utest->PutAioLoadFromFile(programDataObject.sourceFile->c_str());

    if (exec.comment)
        utest->PutComment(exec.comment->c_str());

    // load inherit first
    bool inherited = false;
    if (exec.inherit)
    {
        // cout << programDataObject.name << " inherit from " << exec.inherit->name << endl;
        BaseSymbol* symb = ObjectProcessor::GetReferencedObject(*exec.inherit);
        if (symb && symb->GetType() == EV_TESTGROUP)
        {
            utest->Inherit(static_cast<EVO_SharedFlowNode*>(symb)->GetTestGroupExecObj(), false);
            inherited = true;
        }
        else
        {
            errStrm << "  Inherit = " << exec.inherit->name << " is not found\n";
            error = true;
        }
    }

    if (inherited)
    {
        // clear inherited setup objects if locals are defined
        if (!exec.masks.empty())
            utest->DelAllSetupObjects(EVT_MASK);
        if (!exec.entries.empty())
            utest->DelAllSetupObjects(EVT_ON_ENTRY);
        if (!exec.exits.empty())
            utest->DelAllSetupObjects(EVT_ON_EXIT);

        // clear inherited blocks if allBlocksLocal is true
        if (exec.allBlocksLocal)
            utest->DeleteAllBlocks();

        // clear inherited ports and port actions if allPortDefsLocal is true
        if (exec.allPortDefsLocal)
            utest->DeleteAllPortDefs();
    }

    int idx = 0;
    for (auto&& mask : exec.masks)
    {
        if (mask)
        {
            BaseSymbol* symb = ObjectProcessor::GetReferencedObject(*mask);
            if (symb)
                utest->PutSetupObject(EVT_MASK, symb, idx);
            else
            {
                errStrm << "  Mask[" << idx << "] = " << (mask->name ? mask->name : "") << " is not found";
                error = true;
            }
        }
        ++idx;
    }

    idx = 0;
    for (auto&& entry : exec.entries)
    {
        if (entry)
        {
            BaseSymbol* symb = ObjectProcessor::GetReferencedObject(*entry);
            if (symb)
                utest->PutSetupObject(EVT_ON_ENTRY, symb, idx);
            else
            {
                errStrm << "Entry[" << idx << "] = " << (entry->name ? entry->name : "") << " is not found\n";
                error = true;
            }
        }
        ++idx;
    }

    idx = 0;
    for (auto&& exitobj : exec.exits)
    {
        if (exitobj)
        {
            BaseSymbol* symb = ObjectProcessor::GetReferencedObject(*exitobj);
            if (symb)
                utest->PutSetupObject(EVT_ON_EXIT, symb, idx);
            else
            {
                errStrm << "Exit[" << idx << "] = " << (exitobj->name ? exitobj->name : "") << " is not found\n";
                error = true;
            }
        }
        ++idx;
    }

    if (!EV_CURTP->GetLoadWithNoBinaries()) // skip loading if no binaries
    {
        idx = 0;
        for (auto&& block : exec.blocks)
        {
            if (!block)
            {
                ++idx;
                continue;
            }

            if (inherited && !exec.allBlocksLocal)
            {
                UUT_Block* ublock = utest->GetBlock(idx);
                if (!ublock)
                {
                    errStrm << "  Block[" << idx << "] is not found in the inherited test " << exec.inherit->name << "\n";
                    error = true;
                    continue;
                }

                bool        valid    = true;
                const char* utitle   = ublock->GetTitle();
                const char* uexec    = ublock->GetExecObjectName();
                auto&       title    = block->title;
                auto&       execName = block->methodName;
                if (!isEmpty(utitle) && title && *title != utitle || isEmpty(utitle) && title)
                {
                    errStrm << "  Block[" << idx << "] Title " << title
                            << " is different from the inherited test " << exec.inherit->name << "\n";
                    valid = false;
                }
                if (!isEmpty(uexec) && execName && *execName != uexec || isEmpty(uexec) && execName)
                {
                    errStrm << "  Block[" << idx << "] TestMethod " << execName
                            << " is different from the inherited test " << exec.inherit->name << "\n";
                    valid = false;
                }

                if (valid)
                    LoadBlock(*block, ublock, true);
                else
                    error = true;
            }
            else
            {
                UUT_Block* newBlock = utest->InsertBlock(idx);
                LoadBlock(*block, newBlock);
            }

            ++idx;
        }
    }

    // load port expressions
    idx = 0;
    for (auto&& portExpr : exec.portExpressions)
    {
        if (portExpr)
        {
            Expr* cell = utest->AllocPort(idx);
            LoadExpression(cell, *portExpr);
            cell->MakeInheritedValueLocal();
        }
        ++idx;
    }

    // make default port 0 or 1 if not defined to be consistent with UTL_UTest::Init__vtl
    if (inherited && exec.allPortDefsLocal)
        utest->InitPorts();

    // load port actions
    idx = 0;
    for (auto&& portActon : exec.portActions)
    {
        if (portActon)
        {
            Expr* cell = utest->AllocPortAction(idx);
            LoadExpression(cell, *portActon);
            cell->MakeInheritedValueLocal();
        }
        ++idx;
    }

    // load the global result if any
    if (exec.globalResult && exec.globalResult->inputString)
        utest->ChangeGlobalResultExpr(exec.globalResult->inputString->c_str());

    EVO_FlowNode* flownode = testgroup->GetFlowNode(0);
    flownode->PutExecuteObj(utest);

    // load breakpoints that are in the test method
    utest->LoadBreakpointsFromMethod();

    if (error)
        tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, errStrm.str().c_str());

    LoadFlowNodeBasePost(programDataObject, testgroup);
}

namespace {
    ProgramData::TestGroup_ResultsProcessing saveResultsProcessing(UUT_ResultsProcessing* resultsProcessing)
    {
        ProgramData::TestGroup_ResultsProcessing rp;

        UTL_ResultsProcessingExec *resultProcessingExec = resultsProcessing->GetExecObjectForLoad();

        if (resultsProcessing->IsExecLocal())
        {
            if (resultProcessingExec)
            {
                auto functionName = resultProcessingExec->GetName();
                if (functionName)
                {
                    rp.functionName = functionName;
                }
            }
        }

        if (resultsProcessing)
        {
            int numParams = resultProcessingExec->GetNumParams();
            for (int paramIdx = 0; paramIdx < numParams; ++paramIdx)
            {
                if (resultProcessingExec->ParamIsExpr(paramIdx))
                {
                    Expr* argExpr = resultProcessingExec->GetParam(paramIdx, -1);
                    const char* argumentName = resultProcessingExec->GetParamName(paramIdx);
                    if (argExpr && argumentName && !argExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && argExpr->IsValueLocal())
                    {
                        ProgramData::TestGroup_ExecArgument arg;
                        arg.argumentName = argumentName;
                        arg.argumentCell = GetExpression(argExpr);
                        rp.arguments.emplace_back(arg);
                    }
                }
            }
        }

        if (resultsProcessing->IsTagLocal())
        {
            auto tagName = resultsProcessing->GetTag();
            if (!tagName.empty())
            {
                rp.tagName = tagName;
            }
        }

        if (resultsProcessing->IsEnableLocal())
        {
            Expr* enableExpr = resultsProcessing->GetEnableExpr();
            if (enableExpr && !enableExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && resultsProcessing->IsEnableLocal())
            {
                rp.enable = GetExpression(enableExpr);
            }
        }
        
        if (resultsProcessing->IsCommentLocal())
        {
            auto comment = resultsProcessing->GetComment();
            if (!comment.empty())
            {
                rp.comment = comment;
            }
        }

        return rp;
    }

    ProgramData::TestGroup_TestBlock saveBlock(UUT_Block* block)
    {
        ProgramData::TestGroup_TestBlock blk;

        const char* name = block->GetTitle();
        if (name && name[0])
            blk.title = name;

        // wrapping is off by default, so only need to save this if it is on
        if (block->GetWrapArgs())
            blk.wrapCells = true;

        // built-in args
        int numArgs = block->GetNumBuiltInArgs();
        for (int idx = 0; idx < numArgs; ++idx)
        {
            const Expr* expr = block->GetBuiltInArgExpr(idx);
            if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && expr->IsValueLocal())
            {
                switch (static_cast<UUTB_BuiltInArgInfo::ArgIdentifier>(idx))
                {
                case UUTB_BuiltInArgInfo::ENABLE:
                    blk.enable = GetExpression(expr);
                    break;
                case UUTB_BuiltInArgInfo::VALUE:
                    blk.value = GetExpression(expr);
                    break;
                case UUTB_BuiltInArgInfo::RESULT:
                    blk.result = GetExpression(expr);
                    break;
                case UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL:
                    blk.continueOnFail = GetExpression(expr);
                    break;
                default:
                    break;
                }
            }
        }

        // Execute object
        auto execObject = block->GetExecObjectForLoad();
        if (execObject)
        {
            blk.methodName = block->GetExecObjectName();

            // save the args in their group order
            // I have to do this because the args in the array-of groups are clustered
            // together and their is no requirement that they be sequential arguments,
            // e.g. I could have and array-of group with arrays named "a", "b", "c", and
            // "a" could be arg 5, "b" could be arg 2, and "c" could be arg 7.
            UTL_BaseMid* mid       = execObject->GetMid();
            int          numGroups = mid->GetNumParamGroups();
            for (int grp = 0; grp < numGroups; ++grp)
            {
                int numInGroup = mid->GetNumParamsInGroup(grp);
                for (int pInGrp = 0; pInGrp < numInGroup; ++pInGrp)
                {
                    // given a group and the index of a parameter relative to the group,
                    // this function returns the corresponding index in the argument list
                    int argIndex = mid->GetGroupParamIndex(grp, pInGrp);

                    if (block->ArgIsExpr(argIndex))
                    {
                        Expr* argExpr = block->GetArg(argIndex);
                        if (argExpr && !argExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && argExpr->IsValueLocal())
                        {
                            ProgramData::TestGroup_ExecArgument arg;
                            arg.argumentName = block->GetArgName(argIndex);
                            arg.argumentCell = GetExpression(argExpr);
                            blk.arguments.emplace_back(arg);
                        }
                    }
                    else if (block->ArgIsArray(argIndex))
                    {
                        // find the end of the group
                        int groupEndIndex = pInGrp;
                        for (int inGroup = pInGrp + 1;
                             block->ArgIsArray(mid->GetGroupParamIndex(grp, inGroup)) && inGroup < numInGroup;
                             ++inGroup)
                            groupEndIndex = inGroup;

                        // SPR146566 - see if any of the arrays in the group have local values
                        bool hasLocal = false;
                        for (int idxInGrp = pInGrp; idxInGrp <= groupEndIndex && !hasLocal; ++idxInGrp)
                        {
                            int argIdx = mid->GetGroupParamIndex(grp, idxInGrp);
                            hasLocal   = block->HasAnyLocalArrayOfExpr(argIdx);
                        }

                        // Save the group if it has any elements -- even if they all have only
                        // default values, we have to save the rows.
                        int numElems = block->GetArgArrayLen(argIndex);
                        if (numElems > 0 && hasLocal)
                        {
                            ProgramData::TestGroup_ExecArgument arg;
                            auto&                               arrGrp = *arg.arrayOfGroup;

                            // output the names of all of the arrays in this group
                            for (int idxInGroup = pInGrp; idxInGroup <= groupEndIndex; ++idxInGroup)
                            {
                                argIndex = mid->GetGroupParamIndex(grp, idxInGroup);
                                arrGrp.arrayOfs.push_back(block->GetArgName(argIndex));
                            }

                            for (int rowElem = 0; rowElem < numElems; rowElem++)
                            {
                                ProgramData::TestGroup_ArrayOfGroupRow row;

                                // Add tagname here...
                                const char* tagname = block->GetArrayOfGroupTagName(argIndex, rowElem);
                                if (!tagname && mid->GetIsSureTest())
                                {
                                    block->SetArrayOfGroupTagName(argIndex, rowElem, block->GetNextExecuteRowTagName().c_str());
                                    row.tagName = block->GetArrayOfGroupTagName(argIndex, rowElem);
                                    EV_WARNING2(0, "%s's execution row is missing a tag name, so it will set to %s.",
                                    blk.methodName.value().c_str(), row.tagName.value().c_str());
                                }
                                else
                                    row.tagName = tagname;

                                for (int idxInGroup = pInGrp; idxInGroup <= groupEndIndex; ++idxInGroup)
                                {
                                    argIndex      = mid->GetGroupParamIndex(grp, idxInGroup);
                                    Expr* argExpr = block->GetArg(argIndex, rowElem);
                                    // if this element is system defaulted or stored in the flow node,
                                    // don't do anything
                                    if (argExpr && !argExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && argExpr->IsValueLocal())
                                    {
                                        ProgramData::TestGroup_ArrayOfGroupRowElement element;
                                        element.name       = block->GetArgName(argIndex);
                                        element.expression = GetExpression(argExpr);
                                        row.elements.emplace_back(element);
                                    }
                                }

                                arrGrp.rows.emplace_back(row);
                            }

                            blk.arguments.emplace_back(arg);
                        }

                        // skip our loop iterator over the params in the group
                        pInGrp = groupEndIndex;
                    }
                }
            }
        }

        // Save out Characterization enables
        const ShmStringArray& blkArray = block->GetCharacterizationResultEnableNames();
        int                   csize    = blkArray.LargestDefined() + 1;
        if (csize > 0)
        {
            blk.characterizationResults.resize(csize);
            for (int idx = 0; idx < csize; ++idx)
            {
                auto& charRes      = *blk.characterizationResults[idx];
                charRes.resultName = (char*)blkArray[idx];
                charRes.enable     = block->GetCharacterizationResultEnable(blkArray[idx]);
            }
        }

        auto privacy = block->GetUserPrivacy();
        if (privacy != stgcore::Privacy::Inherit)
            blk.privacy = ProgramData::convert(privacy);

        auto setup = block->GetDeviceSetup();
        if (setup && setup->getNumRows() > 0 && block->IsDeviceSetupLocal())
        {
            ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(setup, true);
            ref.reference.value()->name.reset(); // don't save autogenerated name
            blk.setup = static_cast<ProgramData::DeviceSetup_Reference*>(&ref);
        }

        auto exitSetup = block->GetExit();
        if (exitSetup && exitSetup->getNumRows() > 0 && block->IsExitLocal())
        {
            ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(exitSetup, true);
            ref.reference.value()->name.reset(); // don't save autogenerated name
            blk.exitSetup = static_cast<ProgramData::DeviceSetup_Reference*>(&ref);
        }

        int numResultProcessing = block->GetNumResultsProcessing();
        for (int i = 0; i < numResultProcessing; ++i)
        {
            UUT_ResultsProcessing* resultsProcessing = block->GetResultsProcessing(i);
            if (resultsProcessing)
            {
                blk.resultsProcessing.emplace_back(saveResultsProcessing(resultsProcessing));
            }
        }
        return blk;
    }

    void saveTestCommon(EVO_Test* test, ProgramData::TestGroup_Exec& exec)
    {
        const char* comment = test->GetComment();
        if (comment)
            exec.comment = comment;

        if (test->IsLocal(EVT_MASK))
        {
            auto& masks = *test->GetObjectArray(EVT_MASK);
            int   size  = masks.LargestDefined() + 1;
            for (int idx = 0; idx < size; ++idx)
            {
                BaseSymbol* mask = masks[idx].dref();
                if (mask)
                {
                    ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(mask);
                    exec.masks.emplace_back(static_cast<ProgramData::Mask_Reference*>(&ref));
                }
                // in old load/save, you can have indexes [0, 1, 3].
                // if mask is null, push in a nullptr and it will be checked in the asciiio writing code
                else
                    exec.masks.emplace_back(nullptr);
            }
        }

        if (test->IsLocal(EVT_ON_ENTRY))
        {
            auto& entries = *test->GetObjectArray(EVT_ON_ENTRY);
            int   size    = entries.LargestDefined() + 1;
            for (int idx = 0; idx < size; ++idx)
            {
                BaseSymbol* symbol = entries[idx].dref();
                if (symbol)
                    exec.entries.emplace_back(GetReferenceToBaseSymbol(symbol));
            }
        }

        if (test->IsLocal(EVT_ON_EXIT))
        {
            auto& exits = *test->GetObjectArray(EVT_ON_EXIT);
            int   size  = exits.LargestDefined() + 1;
            exec.exits.resize(size);
            for (int idx = 0; idx < size; ++idx)
            {
                BaseSymbol* symbol = exits[idx].dref();
                if (symbol)
                    exec.exits[idx] = GetReferenceToBaseSymbol(symbol);
            }
        }

        auto& portExpr = test->GetPortExpr();
        int   start    = portExpr.GetMin();
        int   size     = portExpr.GetLen();
        exec.portExpressions.resize(start + size);
        for (int idx = start; idx < start + size; ++idx)
        {
            Expr* cellInner = portExpr.GetElement(idx);
            if (cellInner && !cellInner->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && cellInner->IsValueLocal())
                exec.portExpressions[idx] = GetExpression(cellInner);
        }

        auto& portAction = test->GetPortAction();
        start            = portAction.GetMin();
        size             = portAction.GetLen();
        exec.portActions.resize(start + size);
        for (int idx = start; idx < start + size; ++idx)
        {
            Expr* cellInner = portAction.GetElement(idx);
            if (cellInner && !cellInner->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && cellInner->IsValueLocal())
                exec.portActions[idx] = GetExpression(cellInner);
        }

        if (test->UsesGlobalResult())
        {
            Expr* globResult = test->GetGlobalResultExpr();
            if (globResult && globResult->IsValueLocal())
                exec.globalResult = GetExpression(globResult);
        }
    }
}

std::shared_ptr<ProgramData::TestGroup> GetTestGroup(const BaseSymbol* object)
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    // if the LoadWithNoBinaries flag is set, just return the original object
    if (EV_CURTP->GetLoadWithNoBinaries())
        return static_pointer_cast<ProgramData::TestGroup>(AsciiIOObjectRegistry::instance().getBaseObject(object));

    std::shared_ptr<ProgramData::TestGroup> rval = std::shared_ptr<ProgramData::TestGroup>(new ProgramData::TestGroup());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_TESTGROUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    UNO_TestGroup* testgroup = static_cast<UNO_TestGroup*>(const_cast<BaseSymbol*>(object));

    SaveFlowNodeBase(testgroup, *rval);

    UTL_UTest* utest = testgroup->GetTestGroupExecObj();
    if (!utest)
        return rval;

    auto& exec = *rval->exec;

    // inherit
    EVO_Test* inherit = utest->GetInheritsFrom();
    if (inherit)
    {
        ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(inherit->GetTestGroupSharedFlowNodeParent());
        exec.inherit                     = static_cast<ProgramData::TestGroup_Reference*>(&ref);

        if (utest->BlocksAreLocal())
            exec.allBlocksLocal = true;

        if (utest->IsPortDefinitionLocal())
            exec.allPortDefsLocal = true;
    }

    // first, save the fields common to all test objects
    saveTestCommon(utest, exec);

    // save the blocks
    // note that the last block is not being saved because it is the dummy block
    // passing argument false to exclude this dummy block
    int numBlocks = utest->GetNumBlocks(false);
    exec.blocks.resize(numBlocks);
    for (int idx = 0; idx < numBlocks; ++idx)
    {
        UUT_Block* block = utest->GetBlock(idx);

        bool areAnyDevicesLocal = (block->IsDeviceSetupLocal() || block->IsExitLocal());
        if (block && (!inherit || block->HasAnyLocalExpr() || areAnyDevicesLocal))
            exec.blocks[idx] = saveBlock(block);
    }

    // TODO
    // copy from ascii string if loaded without .un.so
    // if (numBlocks == 0 && EV_CURTP->GetLoadWithNoBinaries())
    //     copyBlocksFromAscii(this, file, Indent(indent + 1));

    return rval;
}
#ifdef LEGACY_ASCII

namespace {
    std::string getAsciiSection(const std::string& ascii, const std::string& key1,
                                const std::string& key2, size_t& start, bool block)
    {
        size_t blockBegin = 0;
        size_t pos        = start;
        while (1)
        {
            pos = ascii.find(key1, pos);
            if (pos == ascii.npos)
                return "";
            if (pos > 0 && !isspace(ascii[pos - 1]))
                continue;
            if (block)
                blockBegin = pos;
            pos += key1.size();

            pos = ascii.find_first_not_of(" \n\t", pos);
            if (pos == ascii.npos)
                return "";

            if (block)
            { // search index [x]
                if (ascii[pos] != '[')
                    continue;
                ++pos;
                pos = ascii.find("]", pos);
                if (pos == ascii.npos)
                    continue;
                ++pos;

                // find "="
                pos = ascii.find_first_not_of(" \n\t", pos);
                if (pos == ascii.npos)
                    return "";
                if (ascii[pos] != '=')
                    continue;
            }
            else
            {
                if (ascii.compare(pos, key2.size(), key2) != 0)
                    continue;
                pos += key2.size();
            }

            // find the matching '}' of the first '{'
            int    cnt   = 0;
            size_t begin = 0;
            for (pos = ascii.find_first_of("{}", pos); pos != ascii.npos;
                 pos = ascii.find_first_of("{}", pos + 1))
            {
                if (ascii[pos] == '{')
                {
                    ++cnt;
                    if (begin == 0)
                        begin = pos;
                }
                else if (--cnt == 0)
                {
                    start = pos + 1;
                    if (block)
                        return ascii.substr(blockBegin, pos - blockBegin + 1);
                    else
                        return ascii.substr(begin, pos - begin + 1);
                }
            }
            break;
        }
        return "";
    }

    void removeComments(std::string& ascii)
    {
        size_t pos     = 0;
        size_t start   = 0;
        bool   comment = false;
        while (1)
        {
            if (!comment)
            {
                pos = ascii.find("/*", pos);
                if (pos == ascii.npos)
                    break;

                comment = true;
                start   = pos;
                pos += 2;
            }
            else
            {
                pos = ascii.find("*/", pos);
                if (pos == ascii.npos)
                    break;

                ascii.erase(start, pos - start + 2);
                pos     = 0;
                comment = false;
            }
        }

        while (1)
        {
            pos = ascii.find("//");
            if (pos == ascii.npos)
                break;
            ascii.erase(pos, ascii.find('\n', pos) - pos + 1);
        }
    }

    void copyBlocksFromAscii(UTL_UTest* utest, FILE* file, const char* indent)
    {
        // get subflow syntax which has testgroup
        EVO_SharedFlowNode* flownode  = utest->GetTestGroupSharedFlowNodeParent();
        const char*         syntax    = (flownode ? flownode->GetSyntaxString() : 0);
        bool                inSubFlow = false;
        if (!syntax)
        {
            EVO_SharedSubFlow* subflow = (flownode ? flownode->GetSharedSubFlowParent() : 0);
            syntax                     = (subflow ? subflow->GetSyntaxString() : 0);
            if (!syntax)
                return;
            inSubFlow = true;
        }

        std::string testgrp = syntax;
        removeComments(testgrp);

        // get TestGroup section of the name from subflow if in subflow
        if (inSubFlow)
        {
            size_t tpos = 0;
            testgrp     = getAsciiSection(syntax, "__TestGroup", flownode->GetName(), tpos, false);
        }

        // get all blocks from the test group
        size_t pos = 0;
        while (1)
        {
            std::string block = getAsciiSection(testgrp, "__Block", "", pos, true);
            if (block.empty())
                break;
            fprintf(file, "%s%s\n", indent, block.c_str());
        }
    }
}


bool UNA_TMExecArrayOfGroup::FindGroup(UTL_TMBaseExec* execObj, EV_String& errorString)
{
    bool status = true;

    int numNames = arrayOfNames.get_last() + 1;
    int numRows  = rows.get_last() + 1;

    int indexInGroup = -1;

    // if there were array-of names provided, use them to identify the group
    // if not then so long as one of the rows contains a name we can use that to find
    // the group
    if (numNames > 0)
    {
        for (int n = 0; n < numNames && status; n++)
        {
            char* name     = arrayOfNames[n];
            int   argIndex = execObj->GetParamIndex(name);
            if (argIndex < 0)
            {
                // arg name was not found in this block
                status = false;
                errorString.concatSprintf("method %s has no such argument named %s.\n ",
                                          execObj->GetName(), name);
            }
            else
            {
                int thisGroupIndex = -1;
                status             = execObj->FindArrayOfGroupBoundaries(argIndex, thisGroupIndex,
                                                             indexInGroup,
                                                             groupBegIndex, groupEndIndex);
                if (status)
                {
                    if (n == 0)
                    {
                        groupIndex = thisGroupIndex;
                    }
                    else if (thisGroupIndex != groupIndex)
                    {
                        // make sure this one is in the same group
                        errorString.concatSprintf("argument %s in method %s is not an ArrayOf.\n ",
                                                  name, execObj->GetName());
                    }
                }
                else
                {
                    // this arg is not an array-of
                    errorString.concatSprintf("argument named %s is not an ArrayOf.\n ", name);
                    status = false;
                }
            }
        }
    }
    else if (numRows > 0)
    {
        // Just find the first row with an entry and use it to identify the group
        // I don't need to check all the rows for consistency here because the load
        // function does that. I did it for the names array above because the load
        // function doesn't need to do any more with those names.
        for (int r = 0; r < numRows && status; r++)
        {
            UNA_TMExecArrayOfRow* row = rows[r];
            if (row->get_num_elems() > 0)
            {
                UNA_TMExecArrayOfRowElem* rowElem  = row->get_row_elem(0);
                const char*               argName  = rowElem->get_name();
                int                       argIndex = execObj->GetParamIndex(argName);
                if (argIndex < 0)
                {
                    // arg name was not found in this block
                    status = false;
                    errorString.concatSprintf("method %s has no such argument named %s.\n ",
                                              execObj->GetName(), argName);
                }
                else
                {
                    status = execObj->FindArrayOfGroupBoundaries(argIndex, groupIndex,
                                                                 indexInGroup,
                                                                 groupBegIndex, groupEndIndex);
                }
                if (!status)
                {
                    errorString.concatSprintf("argument named %s is not an ArrayOf.\n", argName);
                }

                // we found a row with an element -- we either have our group boundaries or
                // we had an error -- either way end the loop
                break;
            }
        }
    }

    // make sure we found the group
    if (groupIndex < 0)
        status = false;

    return status;
}


bool UNA_TMExecArrayOfGroup::Load(UTL_TMBaseExec* execObj, EV_String& errorString)
{
    bool status = true;

    UTL_BaseMid* mid = execObj->GetMid();
    if (mid == NULL)
    {
        // this function is only called if PutExecObject succeeded,
        // so this should never happen
        errorString.concatSprintf("ArrayGroup cannot be loaded, exec object is NULL\n");
        status = false;
    }
    else
        errorString.concatSprintf("ArrayGroup cannot be loaded, ");

    // this initializes member variables groupIndex, groupBegIndex, and groupEndIndex
    status = FindGroup(execObj, errorString);

    // tell each row to load
    int numRows = rows.get_last() + 1; // get_last returns last index
    if (status && numRows > 0)
    {
        // iterate all the rows and make sure all the entries are args of the block and are
        // in the same group
        for (int rIndex = 0; rIndex < numRows && status; rIndex++)
        {
            UNA_TMExecArrayOfRow* row     = rows[rIndex];
            int                   numArgs = row->get_num_elems();
            for (int arg = 0; arg < numArgs; arg++)
            {
                UNA_TMExecArrayOfRowElem* rowElem = row->get_row_elem(arg);
                const char*               argName = rowElem->get_name();

                int gIndex    = -1;
                int indexInG  = -1;
                int gBegIndex = -1;
                int gEndIndex = -1;
                execObj->FindArrayOfGroupBoundaries(argName, gIndex, indexInG,
                                                    gBegIndex, gEndIndex);
                if (gIndex != groupIndex)
                {
                    status = false;
                    errorString.concatSprintf("argument named %s in row %d "
                                              "is not in that ArrayGroup\n",
                                              argName, rIndex);
                }
            }
        }

        if (status)
        { // everything is good
            // presize all of the array-ofs in the group
            for (int arrIndex = groupBegIndex; arrIndex <= groupEndIndex; arrIndex++)
            {
                int paramIndex = mid->GetGroupParamIndex(groupIndex, arrIndex);
                execObj->PreSizeArray(paramIndex, numRows);
            }

            // load the args
            for (int rIndex = 0; rIndex < numRows && status; rIndex++)
            {
                UNA_TMExecArrayOfRow* row = rows[rIndex];

                // There is other processing of the ArrayOf group syntax that tries to be
                // flexible and not require these arrayOfNames.  But in order to guarantee that
                // we set all the tag names properly, these must in fact be there.  We cannot
                // take care of the tag names in the 2nd loop below because we could have empty rows.
                int numNames = arrayOfNames.get_last() + 1;
                for (int n = 0; n < numNames; n++)
                {
                    int argIndex = execObj->GetParamIndex(arrayOfNames[n]);

                    // Store the tag name
                    execObj->SetArrayOfGroupTagName(argIndex, rIndex, row->get_tag_name());
                }

                int numArgs = row->get_num_elems();
                for (int arg = 0; arg < numArgs; arg++)
                {
                    UNA_TMExecArrayOfRowElem* rowElem  = row->get_row_elem(arg);
                    int                       argIndex = execObj->GetParamIndex(rowElem->get_name());

                    Expr*     argExpr = execObj->GetParam(argIndex, rIndex);
                    EVA_Expr* evaExpr = rowElem->get_expr();
                    if (argExpr && evaExpr)
                    {
                        evaExpr->Load(argExpr);
                        argExpr->MakeInheritedValueLocal();
                    }
                }
            }
        }
    }

    return status;
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UNA_TMExecArg
//
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
bool UNA_TMExecArg::Load(UTL_TMBaseExec* execObj, EV_String& errorString)
{
    bool success = true;

    if (execObj == NULL)
        return false;

    // we should either have arg or arrayOfGroup
    if (arg != NULL)
    {
        // this is a single expression
        const char* argName  = arg->name;
        int         argIndex = execObj->GetParamIndex(argName);
        if (argIndex < 0)
        {
            success = false;
            errorString.concatSprintf("Can't load argument named %s, "
                                      "method %s has no such argument",
                                      argName, execObj->GetName());
        }
        else if (arg->Cell)
        {
            Expr* argExpr = execObj->GetParam(argIndex);
            if (argExpr)
            {
                arg->Cell->Load(argExpr);
                argExpr->MakeInheritedValueLocal();
            }
        }
    }
    else if (arrayOfGroup != NULL)
    {
        // tell the group to load
        success = arrayOfGroup->Load(execObj, errorString);
    }
    else
        success = false;

    return success;
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UNA_UTestBlock
//
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
boolean UNA_UTestBlock::Load(UUT_Block* block, bool inherited)
{
    if (block == NULL)
        return FALSE;

    if (!inherited && titleStr && titleStr[0])
        block->SetTitle(titleStr);

    // wrapping is off by default so only need to set it if it is true
    if (wrapCells)
        block->TurnWrappingOn();

    // load the built-in args except for value, we need to load the exec obj first for it
    // SPR132895, move result loading below with value for case where it references value
    if (enable)
        block->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE, enable->GetString());
    if (continueOnFail)
        block->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL,
                                    continueOnFail->GetString());

    if (inherited || methodName && methodName[0])
    {
        EV_String errorString;
        errorString.sprintf("Failure loading execution object %s into block %s of test %s:\n", methodName,
                            (block->GetTitle() ? block->GetTitle() : "<an unnamed block>"),
                            block->GetParent()->GetFullName());

        // The false passed into PutExecObject tells it not to create the cell matrix.
        // We don't need that unless the test object is opened in the GUI so no need to
        // incur that overhead or memory usage especially in production mode.
        // The GUI calls a method to tell the test when it is opening it and the matrix
        // will be created then if it doesn't exist yet.
        bool loadArgSuccess = true;
        bool success        = (inherited || block->PutExecObject(methodName, false));
        if (success)
        {
            for (int ii = 0; ii <= args.get_last(); ii++)
            {
                bool argLoaded = args[ii]->Load(block->execObject.dref(), errorString);

                // if an arg does not load, go ahead and try to load the rest,
                // but mark overall success as failed
                if (!argLoaded)
                    loadArgSuccess = false;
            }
        }
        else
            errorString.concatSprintf("%s is not a valid execution object\n", methodName);

        if (!success || !loadArgSuccess)
        {
            // TODO: This is part of method argument translation.
            // If it turns out we don't need to support that then delete.
            // If we do need to support it we will need to rework
            if (PreTranslationError::ignoreErrors()) // before TranslateMethodArguments()
            {
                PreTranslationError::setIgnoredErrors();
                loadArgSuccess = true;
            }
        }
        if (!success || !loadArgSuccess)
        {
            tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR",
                             0, __FILE__, __LINE__, errorString.getString());
        }
    }

    // load the value expr after the exec object because that potentially sets the jam
    // type and that will be needed if the expr is more than just its #
    // SPR132895, move result here to for case where it references value
    if (value)
        block->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::VALUE, value->GetString());
    if (result)
        block->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::RESULT, result->GetString());

    // load the Characterization enables
    int numEnables = arrayOfCharResultNames.get_last() + 1;
    for (int ii = 0; ii < numEnables; ii++)
    {
        if (!inherited && arrayOfCharResultNames[ii] && arrayOfCharResultNames[ii][0])
            block->RegisterCharacterizationResultEnable(arrayOfCharResultNames[ii], arrayOfCharEnables[ii]);
    }

    return true;
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UNA_UTest
//
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
boolean UNA_UTest::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr())
        return TRUE; // Already loaded

    UTL_UTest* utest_ptr = NULL;
    if (GetName())
    {
        // when it gets here utest may or may not have a name and
        // if anonymous get the object from test group i.e. flow node
        UTL_UTest* an_obj = (UTL_UTest*)TR_FindSymbol(GetName(), GetObjType());
        if (!an_obj)
            an_obj = TR_FindTestGroupUTest(GetName());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            bool isParsed = an_obj->IsParsed();
            an_obj->Destruct(TRUE);
            an_obj = new (BASE_SHMINFO) UTL_UTest();
            if (iov)
                iov->set_internal_value(an_obj);
            if (isParsed)
                an_obj->SetParsed(); // for utest ascii translation
        }

        if (iov)
            delete iov;
        an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
        an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
        utest_ptr = an_obj;
    }
    else
        utest_ptr = new (BASE_SHMINFO) UTL_UTest(sharedFlowNode);

    if (utest_ptr != NULL)
        SetShmAddr(utest_ptr);

    if (GetAioPath())
        utest_ptr->PutAioPathName(GetAioPath());
    if (GetAioFile())
        utest_ptr->PutAioFileName(GetAioFile());

    CodedString buf;
    if (GetComment())
        utest_ptr->PutComment(buf.GetDecodeString((char*)GetComment()));


    if (GetFlavorFilter())
        utest_ptr->PutFlavorFilter((const char*)GetFlavorFilter());

    utest_ptr->SetUserPrivacy(GetPrivacy());

    bool    success     = true;
    boolean load_status = TRUE;

    EV_String error_msg;
    if (GetName())
        error_msg.sprintf("Test, %s, in %s at %d:\n", EV_NS(GetName()),
                          EV_NS(utest_ptr->GetAioLoadFromFile()),
                          utest_ptr->GetEvaLineNumber());
    else
        error_msg.sprintf("TestGroup %s:\n", sharedFlowNode->GetName());

    // load inherit first
    bool inherited = false;
    if (inherit.IsValid())
    {
        inherit.SetOperationFlag();
        BaseSymbol* sym = inherit.GetObjAndLoad();
        if (sym && sym->GetType() == EV_TESTGROUP)
        {
            utest_ptr->Inherit(((EVO_SharedFlowNode*)sym)->GetTestGroupExecObj(), false);
            inherited = true;
        }
        else
        {
            error_msg.concatSprintf("  Inherit = %s is not found\n", inherit.GetObjName());
            success = false;
        }
    }

    if (inherited)
    {
        // clear inherited setup objects if locals are defined
        if (mask.get_last() >= 0)
            utest_ptr->DelAllSetupObjects(EVT_MASK);
        if (entry.get_last() >= 0)
            utest_ptr->DelAllSetupObjects(EVT_ON_ENTRY);
        if (exit.get_last() >= 0)
            utest_ptr->DelAllSetupObjects(EVT_ON_EXIT);

        // clear inherited blocks if allBlocksLocal is true
        if (allBlocksLocal)
            utest_ptr->DeleteAllBlocks();

        // clear inherited ports and port actions if allPortDefsLocal is true
        if (allPortDefsLocal)
            utest_ptr->DeleteAllPortDefs();
    }

    // load Masks
    for (int kk = 0; kk <= mask.get_last(); kk++)
        if (mask[kk] && mask[kk]->IsValid())
        {
            mask[kk]->SetOperationFlag(); /*mark the object to be loaded */
            BaseSymbol* sym = mask[kk]->GetObjAndLoad();
            if (sym)
                load_status = utest_ptr->PutSetupObject(EVT_MASK, sym, kk) && load_status;
            else
            {
                error_msg.concatSprintf("  Mask[%d] = %s is not found", kk,
                                        EV_NS(mask[kk]->GetObjName()));
                success = false;
            }
        }

    // load entry objects
    for (int kk = 0; kk <= entry.get_last(); kk++)
    {
        if (entry[kk] && entry[kk]->IsValid())
        {
            entry[kk]->SetOperationFlag(); /*mark the object to be loaded */
            BaseSymbol* sym = entry[kk]->GetObjAndLoad();
            if (sym)
                load_status = utest_ptr->PutSetupObject(EVT_ON_ENTRY, sym, kk) && load_status;
            else
            {
                error_msg.concatSprintf("Entry[%d] = %s is not found\n", kk,
                                        EV_NS(entry[kk]->GetObjName()));
                success = false;
            }
        }
    }

    // load exit objects
    for (int ex = 0; ex <= exit.get_last(); ex++)
    {
        if (exit[ex] && exit[ex]->IsValid())
        {
            exit[ex]->SetOperationFlag(); /*mark the object to be loaded */
            BaseSymbol* sym = exit[ex]->GetObjAndLoad();
            if (sym)
                load_status = utest_ptr->PutSetupObject(EVT_ON_EXIT, sym, ex) && load_status;
            else
            {
                error_msg.concatSprintf("Exit[%d] = %s is not found\n", ex,
                                        EV_NS(exit[ex]->GetObjName()));
                success = false;
            }
        }
    }

    // load the blocks
    bool blockErr = false;

    if (!EV_CURTP->GetLoadWithNoBinaries())
    { // skip loading if no binaries
        for (int i = 0; i <= block.get_last(); i++)
            if (block[i])
            {
                if (inherited && !allBlocksLocal)
                {
                    UUT_Block* ublock = utest_ptr->GetBlock(i);
                    if (!ublock)
                    {
                        error_msg.concatSprintf("  Block[%d] is not found in the inherited test %s\n",
                                                i, inherit.GetObjName());
                        success = false;
                    }
                    else
                    {
                        bool        valid  = true;
                        const char* utitle = ublock->GetTitle();
                        const char* uexec  = ublock->GetExecObjectName();
                        const char* title  = block[i]->get_title();
                        const char* exec   = block[i]->get_method();
                        if (!isEmpty(utitle) && !isEmpty(title) && strcmp(utitle, title) != 0 || isEmpty(utitle) && !isEmpty(title))
                        {
                            error_msg.concatSprintf("  Block[%d] Title %s is different from "
                                                    "the inherited test %s\n",
                                                    i, title, inherit.GetObjName());
                            valid = false;
                        }
                        if (!isEmpty(uexec) && !isEmpty(exec) && strcmp(uexec, exec) != 0 || isEmpty(uexec) && !isEmpty(exec))
                        {
                            error_msg.concatSprintf("  Block[%d] TestMethod %s is different from "
                                                    "the inherited test %s\n",
                                                    i, exec, inherit.GetObjName());
                            valid = false;
                        }

                        if (valid)
                            block[i]->Load(ublock, true);
                        else
                        {
                            success  = false;
                            blockErr = true;
                        }
                    }
                }
                else
                {
                    UUT_Block* newBlock = utest_ptr->InsertBlock(i);
                    block[i]->Load(newBlock);
                }
            }
    }

    // load port expressions
    int pp = 0;
    for (pp = 0; pp <= portExpr.get_last(); pp++)
        if (portExpr[pp] != NULL)
        {
            Expr* cell = utest_ptr->AllocPort(pp);
            portExpr[pp]->Load(cell);
            cell->MakeInheritedValueLocal();
        }

    // make default port 0 or 1 if not defined to be consistent with UTL_UTest::Init__vtl
    if (inherited && allPortDefsLocal)
        utest_ptr->InitPorts();

    // load port actions
    for (pp = 0; pp <= portAction.get_last(); pp++)
        if (portAction[pp] != NULL)
        {
            Expr* cell = utest_ptr->AllocPortAction(pp);
            portAction[pp]->Load(cell);
            cell->MakeInheritedValueLocal();
        }

    // load the global result if any
    if (globalResult)
    {
        const char* exprString = globalResult->GetString();
        if (exprString)
            utest_ptr->ChangeGlobalResultExpr(exprString);
    }

    if (!success)
    {
        if (blockErr && PreTranslationError::ignoreErrors()) // before TranslateMethodArguments()
            PreTranslationError::setIgnoredErrors();
        else
            tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR",
                             0, __FILE__, __LINE__, error_msg.getString());
    }

    return load_status;

    return true;
}

//------------------------------------------------------------------------------
boolean UNA_UTest::SetExecObj(BaseSymbol* obj)
{

    if (!obj)
        return false;

    UTL_UTest* utest  = (UTL_UTest*)obj;
    bool       status = true;

    // create the blocks and set exec obj
    for (int idx = 0; idx <= block.get_last(); ++idx)
    {
        UNA_UTestBlock* ublock = block[idx];
        if (ublock)
        {
            UUT_Block*  newBlock = utest->InsertBlock(idx);
            const char* method   = ublock->get_method();
            if (newBlock && method && method[0])
                status = (newBlock->PutExecObject(method, false) && status);
        }
    }

    return status;

    return true;
}


//------------------------------------------------------------------------------
void UTL_UTest::Save__vtl(FILE* file, int indent)
{

    if (file == NULL && Status_NeedSave() == FALSE)
        return;

    EVResource KeyWord(EV_KEYWORD);

    const char* name = GetName();
    if (name)
        fprintf(file, "%s %s {\n", ev_GetAsciiTypeStr(GetType()), name);
    else
        fprintf(file, "%s {\n", ev_GetAsciiTypeStr(GetType()));

    // inherit
    EVO_Test* inherit = GetInheritsFrom();
    if (inherit)
    {
        fprintf(file, "%s%s = %s;\n", Indent(indent + 1),
                MAKE_KEYWORD(EVA_Inherit), inherit->GetDisplayName());

        if (BlocksAreLocal())
            fprintf(file, "%s%s = %s;\n", Indent(indent + 1),
                    MAKE_KEYWORD(UNA_ALLBLOCKS_LOCAL), MAKE_BOOL_STR(true));

        if (IsPortDefinitionLocal())
            fprintf(file, "%s%s = %s;\n", Indent(indent + 1),
                    MAKE_KEYWORD(UNA_ALLPORTDEFS_LOCAL), MAKE_BOOL_STR(true));
    }

    // first, save the fields common to all test objects
    EVO_Test::Save__vtl(file, indent + 1);

    // save the blocks
    // note that the last block is not being saved because it is the dummy block
    // passing argument false to exclude this dummy block
    int numBlocks = GetNumBlocks(false);
    for (int i = 0; i < numBlocks; i++)
    {
        UUT_Block* block = GetBlock(i);
        if (block && (!inherit || block->HasAnyLocalExpr()))
        {
            fprintf(file, "%s%s[%d] = {\n", Indent(indent + 1), MAKE_KEYWORD(EVA_BLOCK), i);
            block->Save(file, indent + 2);
            fprintf(file, "%s}\n", Indent(indent + 1));
        }
    }

    // copy from ascii string if loaded without .un.so
    if (numBlocks == 0 && EV_CURTP->GetLoadWithNoBinaries())
        copyBlocksFromAscii(this, file, Indent(indent + 1));

    fprintf(file, "%s}\n", Indent(indent));
}


//------------------------------------------------------------------------------
// I'd like to put this in the built-in args but I don't think I can reference
// keywords there... If I can figure out how to do that, then move this.
const char* GetBuiltInArgKeyword(int which)
{
    EVResource                         KeyWord(EV_KEYWORD);
    UUTB_BuiltInArgInfo::ArgIdentifier whichArg = (UUTB_BuiltInArgInfo::ArgIdentifier)which;
    switch (whichArg)
    {
    case UUTB_BuiltInArgInfo::ENABLE:
        return MAKE_KEYWORD(EVA_ENABLE_EXPR);
    case UUTB_BuiltInArgInfo::VALUE:
        return MAKE_KEYWORD(EVA_VALUE);
    case UUTB_BuiltInArgInfo::RESULT:
        return MAKE_KEYWORD(EVA_RESULT);
    case UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL:
        return MAKE_KEYWORD(EVA_CONT_ON_FAIL);
    default:
        return "";
    }
}


//------------------------------------------------------------------------------

void UUT_Block::Save(FILE* file, int indent)
{

    if (file == NULL)
        return;

    EVResource  KeyWord(EV_KEYWORD);
    const char* name = GetTitle();
    if (name && name[0])
        fprintf(file, "%s%s = %s;\n", Indent(indent), MAKE_KEYWORD(EVA_TITLE), name);

    if (GetPrivacy() != stgcore::Privacy::Inherit)
        fprintf(file, "%s%s = %s;\n", Indent(indent),
                EV_NS(MAKE_KEYWORD(UNA_PRIVACY)), BaseSymbol::to_string(GetPrivacy()).c_str());

    // wrapping is off by default, so only need to save this if it is on
    if (wrapArgs)
        fprintf(file, "%s%s = %s;\n", Indent(indent), MAKE_KEYWORD(EVA_WRAP_CELLS),
                MAKE_BOOL_STR(true));

    // built-in args
    int numArgs = GetNumBuiltInArgs();
    for (int i = 0; i < numArgs; i++)
    {
        const Expr* expr = GetBuiltInArgExpr(i);
        if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && expr->IsValueLocal())
        {
            fprintf(file, "%s%s = ", Indent(indent), GetBuiltInArgKeyword(i));
            expr->Save(file, 0);
        }
    }

    // Execute object
    if (!execObject.IsNull())
    {
        fprintf(file, "%s%s {\n", Indent(indent), ev_GetAsciiTypeStr(EV_MID_TEST_METHOD));
        fprintf(file, "%s%s = %s;\n", Indent(indent + 1), MAKE_KEYWORD(EVA_NAME),
                GetExecObjectName());

        // save the args in their group order
        // I have to do this because the args in the array-of groups are clustered
        // together and their is no requirement that they be sequential arguments,
        // e.g. I could have and array-of group with arrays named "a", "b", "c", and
        // "a" could be arg 5, "b" could be arg 2, and "c" could be arg 7.
        UTL_BaseMid* mid       = execObject->GetMid();
        int          numGroups = mid->GetNumParamGroups();
        for (int g = 0; g < numGroups; g++)
        {
            int numInGroup = mid->GetNumParamsInGroup(g);
            for (int pInGrp = 0; pInGrp < numInGroup; pInGrp++)
            {
                // given a group and the index of a parameter relative to the group,
                // this function returns the corresponding index in the argument list
                int argIndex = mid->GetGroupParamIndex(g, pInGrp);

                if (ArgIsExpr(argIndex))
                {
                    Expr* argExpr = GetArg(argIndex);
                    if (argExpr && !argExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && argExpr->IsValueLocal())
                    {
                        fprintf(file, "%s%s = ", Indent(indent + 1), GetArgName(argIndex));
                        argExpr->Save(file, 0);
                    }
                }
                else if (ArgIsArray(argIndex))
                {
                    // find the end of the group
                    int groupEndIndex = pInGrp;
                    for (int inGroup = pInGrp + 1;
                         ArgIsArray(mid->GetGroupParamIndex(g, inGroup)) && inGroup < numInGroup;
                         inGroup++)
                        groupEndIndex = inGroup;

                    // SPR146566 - see if any of the arrays in the group have local values
                    bool hasLocal = false;
                    for (int idxInGrp = pInGrp; idxInGrp <= groupEndIndex && !hasLocal; idxInGrp++)
                    {
                        int argIdx = mid->GetGroupParamIndex(g, idxInGrp);
                        hasLocal   = HasAnyLocalArrayOfExpr(argIdx);
                    }

                    // Save the group if it has any elements -- even if they all have only
                    // default values, we have to save the rows.
                    int numElems = GetArgArrayLen(argIndex);
                    if (numElems > 0 && hasLocal)
                    {
                        fprintf(file, "%s%s {\n", Indent(indent + 1), MAKE_KEYWORD(EVA_ARRAY_OF_GROUP));

                        // output the names of all of the arrays in this group
                        for (int idxInGroup = pInGrp; idxInGroup <= groupEndIndex; idxInGroup++)
                        {
                            argIndex = mid->GetGroupParamIndex(g, idxInGroup);
                            fprintf(file, "%s%s = %s;\n", Indent(indent + 2), MAKE_KEYWORD(EVA_ARRAY_OF),
                                    GetArgName(argIndex));
                        }

                        for (int rowElem = 0; rowElem < numElems; rowElem++)
                        {
                            // Add tagname here...
                            const char* tagname = GetArrayOfGroupTagName(argIndex, rowElem);
                            fprintf(file, "%s%s %s {\n", Indent(indent + 2), MAKE_KEYWORD(EVA_ROW),
                                    tagname ? tagname : "");

                            for (int idxInGroup = pInGrp; idxInGroup <= groupEndIndex; idxInGroup++)
                            {
                                argIndex      = mid->GetGroupParamIndex(g, idxInGroup);
                                Expr* argExpr = GetArg(argIndex, rowElem);
                                // if this element is system defaulted or stored in the flow node,
                                // don't do anything
                                if (argExpr && !argExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && argExpr->IsValueLocal())
                                {
                                    fprintf(file, "%s%s = ", Indent(indent + 3), GetArgName(argIndex));
                                    argExpr->Save(file, 0);
                                }
                            }
                            fprintf(file, "%s}\n", Indent(indent + 2));
                        }

                        fprintf(file, "%s}\n", Indent(indent + 1));
                    }

                    // skip our loop iterator over the params in the group
                    pInGrp = groupEndIndex;
                }
            }
        }
        fprintf(file, "%s}\n", Indent(indent));
    }

    // Save out Characterization enables
    const ShmStringArray& blkArray = GetCharacterizationResultEnableNames();
    int                   csize    = blkArray.LargestDefined() + 1;
    if (csize > 0)
    {
        fprintf(file, "%s%s {\n", Indent(indent), MAKE_KEYWORD(EVA_CHARACTERIZATION));
        for (int ii = 0; ii < csize; ii++)
        {
            bool result = GetCharacterizationResultEnable(blkArray[ii]);
            fprintf(file, "%s%s[%d] { %s = \"%s\"; %s = %s; }\n",
                    Indent(indent + 1), MAKE_KEYWORD(EVA_RESULT), ii + 1, MAKE_KEYWORD(EVA_NAME), EV_NS((char*)blkArray[ii]), MAKE_KEYWORD(EVA_ENABLE), MAKE_BOOL_STR(result));
        }
        fprintf(file, "%s}\n", Indent(indent));
    }
}
#endif
