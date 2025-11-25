// HISTORY:
//   07-16-97  RST  Adding Region Timer.
#include <memory.h>
// #include <aio.tab.h>
// #include <aio_utest.hxx>
// #include "include/object_load.hxx"
// #include <aio_ctest.hxx>
// #include "CodedString.hxx"
#include <UTL_UTest.h>
// #include "SourceInfo.hxx"

#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/Flow.h"
#include "program_data/FlowNode.h"
#include "program_data/SubFlow.h"
#include "program_data/TestGroup.h"
#include "include/UTL_FunctionCall.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetFlow function (which takes a Flow BaseSymbol object as input and
// outputs a ProgramData::Flow object) with the central dispatcher.
std::shared_ptr<ProgramData::Flow>     GetFlow(const BaseSymbol* object);
std::shared_ptr<ProgramData::SubFlow>  GetSubFlow(const BaseSymbol* object);
std::shared_ptr<ProgramData::FlowNode> GetFlowNode(const BaseSymbol* object);
void                                   PostLoadSubFlow();

namespace {
    RegisterFactoryFunction  registerFlow(EV_NEW_FLOW, GetFlow);
    RegisterFactoryFunction  registerSubFlow(EV_SHARED_SUBFLOW, GetSubFlow);
    RegisterFactoryFunction  registerFlowNode(EV_SHARED_FLOWNODE, GetFlowNode);
    RegisterPostLoadFunction registerSubFlowPostLoad(EV_SHARED_SUBFLOW, PostLoadSubFlow);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Flow& programDataObject)
{
    if (object->GetType() != EV_NEW_FLOW)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    if (object->IsLoaded())
        return;

    EVO_Flow* flow = static_cast<EVO_Flow*>(object);
    flow->SetLoaded();
    LoadBaseSymbol(programDataObject, flow);

    for (auto&& epoint : programDataObject.entryPoints)
    {
        if (!epoint)
            continue;

        EVO_SharedSubFlow* shared = static_cast<EVO_SharedSubFlow*>(ObjectProcessor::GetReferencedObject(*epoint->subflow, true));
        if (shared && shared->GetType() == EV_SHARED_SUBFLOW)
        {
            EVO_SubFlow* subflow = shared->GetSubFlow(0);
            flow->PutEntryPoint(subflow, (evo_flow_entry_point)*epoint->entry);
        }
    }

    if (programDataObject.mask)
    {
        BaseSymbol* mask = ObjectProcessor::GetReferencedObject(*programDataObject.mask, true, true);
        if (mask && mask->GetType() == EV_MASK)
            flow->PutMask(static_cast<EVO_Mask*>(mask));
    }

    if (programDataObject.notify)
        flow->SetNotifyOnTest(*programDataObject.notify);

    if (programDataObject.programConfiguration)
    {
        BaseSymbol* funccall = ObjectProcessor::GetReferencedObject(*programDataObject.programConfiguration, true, true);
        if (funccall)
            flow->SetProgramConfig(static_cast<UTL_FunctionCall*>(funccall));
    }
}

std::shared_ptr<ProgramData::Flow> GetFlow(const BaseSymbol* object)
{
    tr_check_shm_sem_c                 CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::Flow> rval = std::shared_ptr<ProgramData::Flow>(new ProgramData::Flow());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_NEW_FLOW)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    EVO_Flow* flow = static_cast<EVO_Flow*>(const_cast<BaseSymbol*>(object));

    for (int idx = 0; idx < EVOF_LAST_EVENT; ++idx)
    {
        EVO_SubFlow* subflow = flow->GetEntryPoint((evo_flow_entry_point)idx);
        if (subflow && !subflow->Is_Reserved())
        {
            ProgramData::Flow_Entry entry;
            entry.entry = static_cast<ProgramData::Flow_EntryPoint>(idx);

            ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(subflow->GetSharedSubFlow());
            entry.subflow                    = static_cast<ProgramData::SubFlow_Reference*>(&ref);
            rval->entryPoints.push_back(entry);
        }
    }

    const EVO_Mask* mask = flow->GetMask();
    if (mask)
    {
        ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(mask);
        rval->mask                       = static_cast<ProgramData::Mask_Reference*>(&ref);
    }

    rval->notify = flow->GetNotifyOnTest();

    const UTL_FunctionCall* progConfig = flow->GetProgramConfig();
    if (progConfig && progConfig->GetName())
    {
        ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(progConfig);
        rval->programConfiguration       = static_cast<ProgramData::FunctionCall_Reference*>(&ref);
    }

    return rval;
}

namespace {
    std::vector<std::pair<const ProgramData::SubFlow&, EVO_SubFlow*>> postLoadTestGroups;
    std::vector<std::pair<const ProgramData::SubFlow&, EVO_SubFlow*>> postLoadCTestGroups;

    inline EVO_SharedFlowNode* findSharedFlowNode(const char* name)
    {
        BaseSymbol* obj = TR_FindSymbol(name);
        return (EVO_SharedFlowNode*)(obj && EVO_SharedFlowNode::IsSharedFlowNodeType(obj->GetType()) ? obj : 0);
    }

    bool loadPortConnections(const std::vector<ProgramData::Field<ProgramData::SubFlow_PortConnection>>& portConnections,
                             EVO_SharedSubFlow* sharedSubFlow, std::ostringstream& errStrm)
    {
        bool success = true;

        for (auto&& conn : portConnections)
        {
            if (!conn)
                continue;

            const char* msg       = "  PortConnections: Cannot find Node ";
            char        err[1024] = "";

            const char*         fromName = conn->fromNode->name->c_str();
            EVO_SharedFlowNode* from     = findSharedFlowNode(fromName);
            if (!from || from->GetSharedSubFlowParent() != sharedSubFlow)
            {
                snprintf(err, 1024, "%s%s\n", msg, fromName);
                errStrm << err;
                success = false;
                continue;
            }

            const char*         toName = conn->toNode->name->c_str();
            EVO_SharedFlowNode* to     = findSharedFlowNode(toName);
            if (!to || to->GetSharedSubFlowParent() != sharedSubFlow)
            {
                snprintf(err, 1024, "%s%s\n", msg, toName);
                errStrm << err;
                success = false;
                continue;
            }

            int port = *conn->fromPort;
            if (port < 0 || port > from->GetExitPortMapLargestDefined())
            {
                snprintf(err, 1024, "%s%s Port[%d]\n", msg, fromName, port);
                errStrm << err;
                success = false;
            }
            else
                from->GetFlowNode(0)->PutNode(port, to->GetState(), ev_False);
        }

        sharedSubFlow->ConnectFlowNode();
        return success;
    }

    bool loadPortConnAndStartNode(const ProgramData::SubFlow& pdSubFlow, EVO_SharedSubFlow* sharedSubFlow)
    {
        std::ostringstream errStrm;
        {
            char err[4096] = "";
            snprintf(err, 4096, "%s, %s, in\n %s at %d\n",
                     ev_GetAsciiTypeStr(EV_SHARED_SUBFLOW), (pdSubFlow.name ? pdSubFlow.name->c_str() : ""),
                     sharedSubFlow->GetAioLoadFromFile(), sharedSubFlow->GetEvaLineNumber());
            errStrm << err;
        }

        // load port connections to exit port maps
        bool success = loadPortConnections(pdSubFlow.portConnections, sharedSubFlow, errStrm);

        // load start node
        if (pdSubFlow.startNode)
        {
            const char*         name  = pdSubFlow.startNode->name->c_str();
            EVO_SharedFlowNode* start = findSharedFlowNode(name);
            if (!start || start->GetSharedSubFlowParent() != sharedSubFlow)
            {
                char err[1024];
                sprintf(err, "StartNode: Can not find Node %s", name);
                errStrm << err;
                success = false;
            }
            else
                sharedSubFlow->SetStartState(start->GetState());
        }

        if (!success)
            tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errStrm.str().c_str());
        return success;
    }

    struct InheritNodeData
    {
        ProgramData::ObjectReference objRef;
        EVO_SubFlow*                 evoSubflow;
        int                          nodeIdx;
    };

    void getInheritedTestGroups(const ProgramData::SubFlow& pdSubFlow, EVO_SubFlow* subflow,
                                std::map<BaseSymbol*, InheritNodeData>& nodeMap)
    {
        int idx = 0;
        for (auto itr = pdSubFlow.nodes.begin(); itr != pdSubFlow.nodes.end(); ++itr, ++idx)
        {
            auto& node = *itr;
            if (!node || !node->reference)
                continue;

            const std::shared_ptr<ProgramData::BaseObject>& obj = *node->reference;
            if (*obj->unisonType != ProgramData::UnisonType::TestGroup)
                continue;

            BaseSymbol* symb = stgcore::ObjectProcessor::GetReferencedObject(obj);
            if (symb && symb->IsLoaded())
                continue;

            // if inherit is found and has not been loaded yet, add to the list to load later
            auto testgrp = std::static_pointer_cast<ProgramData::TestGroup>(obj);
            if (testgrp->exec && testgrp->exec->inherit)
            {
                BaseSymbol* inherit = TR_FindSymbol(testgrp->exec->inherit->name->c_str());
                if (inherit && inherit->GetType() == EV_TESTGROUP && !inherit->IsLoaded())
                {
                    nodeMap.emplace(symb, InheritNodeData {*node, subflow, idx});
                    continue;
                }
            }

            // load testgroup
            EVO_SharedFlowNode* sharedFlowNode = static_cast<EVO_SharedFlowNode*>(stgcore::ObjectProcessor::GetReferencedObject(*node, true));
            sharedFlowNode->SetState(idx);
            subflow->PutFlowNode(sharedFlowNode->GetFlowNode(0));
        }
    }

    void loadInheritedTestGroup(const ProgramData::ObjectReference& node, BaseSymbol* current,
                                std::map<BaseSymbol*, InheritNodeData>& nodeMap)
    {
        std::shared_ptr<ProgramData::TestGroup> testgrp;
        if (node.reference)
            testgrp = std::static_pointer_cast<ProgramData::TestGroup>(*node.reference);
        else if (node.name)
            testgrp = std::static_pointer_cast<ProgramData::TestGroup>(stgcore::ObjectProcessor::GetBaseObjectFromName(*node.name));

        BaseSymbol* inherit = (testgrp && testgrp->exec && testgrp->exec->inherit ? TR_FindSymbol(testgrp->exec->inherit->name->c_str()) : nullptr);

        if (inherit == current) // found circular dependency
        {
            char buf[512];
            snprintf(buf, 512, "%s cannot inherit from %s due to circular dependency",
                     node.name->c_str(), testgrp->exec->inherit->name->c_str());
            tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);

            testgrp->exec->inherit.reset(); // clear so it doesn't get the error during load
        }
        else if (inherit && !inherit->IsLoaded())
            loadInheritedTestGroup(stgcore::ObjectProcessor::GetReferenceToBaseSymbol(inherit), current, nodeMap);

        // load testgroup
        EVO_SharedFlowNode* sharedFlowNode = static_cast<EVO_SharedFlowNode*>(stgcore::ObjectProcessor::GetReferencedObject(node, true));
        InheritNodeData&    data           = nodeMap[sharedFlowNode];
        sharedFlowNode->SetState(data.nodeIdx);
        data.evoSubflow->PutFlowNode(sharedFlowNode->GetFlowNode(0));
    }

    void loadCTestGroup(const ProgramData::SubFlow& pdSubFlow, EVO_SubFlow* subflow)
    {
        int idx = 0;
        for (auto&& node : pdSubFlow.nodes)
        {
            if (node && node->reference && *(*node->reference)->unisonType == ProgramData::UnisonType::ConcurrentTestGroup)
            {
                EVO_SharedFlowNode* sharedFlowNode = static_cast<EVO_SharedFlowNode*>(stgcore::ObjectProcessor::GetReferencedObject(*node, true));
                sharedFlowNode->SetState(idx);
                subflow->PutFlowNode(sharedFlowNode->GetFlowNode(0));
            }
            ++idx;
        }

        // load port connections and start node
        loadPortConnAndStartNode(pdSubFlow, subflow->GetSharedSubFlow());
    }
}

void BaseSymbolLoadVisitor::visit(const ProgramData::SubFlow& programDataObject)
{
    if (object->GetType() != EV_SHARED_SUBFLOW)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    if (object->IsLoaded())
        return;

    EVO_SharedSubFlow* sharedSubFlow = static_cast<EVO_SharedSubFlow*>(object);
    EVO_SubFlow*       subflow       = sharedSubFlow->GetSubFlow(0);

    sharedSubFlow->SetLoaded();
    LoadBaseSymbol(programDataObject, sharedSubFlow);

    bool hasCTestGroup = false;
    bool hasInherit    = false;
    int  idx           = 0;
    for (auto itr = programDataObject.nodes.begin(); itr != programDataObject.nodes.end(); ++itr, ++idx)
    {
        if (!*itr || !(*itr)->reference)
            continue;

        auto& node = **itr;

        const std::shared_ptr<ProgramData::BaseObject>& obj = *node.reference;
        switch (*obj->unisonType)
        {
        case ProgramData::UnisonType::ConcurrentTestGroup:
            hasCTestGroup = true;
            break;

        case ProgramData::UnisonType::TestGroup:
        {
            auto testgrp = std::static_pointer_cast<ProgramData::TestGroup>(obj);
            if (testgrp->exec && testgrp->exec->inherit)
            {
                hasInherit = true;
                ObjectProcessor::GetReferencedObject(node, false); // create BaseSymbol without loading
                break;
            }
            // continue to next if no inherit
        }

        default:
            EVO_SharedFlowNode* sharedFlowNode = static_cast<EVO_SharedFlowNode*>(ObjectProcessor::GetReferencedObject(node));
            sharedFlowNode->SetState(idx);
            subflow->PutFlowNode(sharedFlowNode->GetFlowNode(0));
            break;
        }
    }

    if (hasCTestGroup)
        postLoadCTestGroups.emplace_back(programDataObject, subflow);
    else if (hasInherit)
        postLoadTestGroups.emplace_back(programDataObject, subflow);
    else
        // load port connections and start node
        loadPortConnAndStartNode(programDataObject, sharedSubFlow);

    // if NameFormat is not defined default is set
    sharedSubFlow->PutNameFormat((programDataObject.nameFormat ? programDataObject.nameFormat->c_str() : nullptr), false);

    // name anonymous flow nodes using NameFormat
    sharedSubFlow->RenameFlowNodes(false);

    if (programDataObject.verifyBin)
        sharedSubFlow->SetVerifyBin(*programDataObject.verifyBin);

    for (auto&& background : programDataObject.backgrounds)
        if (background)
        {
            int bIdx = sharedSubFlow->AllocBack();
            if (background->string)
                sharedSubFlow->PutBackStr(bIdx, background->string->c_str());

            int vIdx = 0;
            for (auto&& val : background->values)
                sharedSubFlow->PutBackInt(bIdx, vIdx++, *val);
        }
}

void PostLoadSubFlow()
{
    // get the list of inherited testgroups to load and also loads nodes if possible
    std::map<BaseSymbol*, InheritNodeData> nodeMap;
    for (auto& subflowPair : postLoadTestGroups)
        getInheritedTestGroups(subflowPair.first, subflowPair.second, nodeMap);

    // load inherited testgroups
    for (auto& node : nodeMap)
    {
        if (!node.first->IsLoaded())
            loadInheritedTestGroup(node.second.objRef, node.first, nodeMap);
    }

    // load port connections and start node
    for (auto& subflowPair : postLoadTestGroups)
        loadPortConnAndStartNode(subflowPair.first, subflowPair.second->GetSharedSubFlow());

    // load ctest group nodes
    for (auto& subflowPair : postLoadCTestGroups)
        loadCTestGroup(subflowPair.first, subflowPair.second);

    postLoadTestGroups.clear();
    postLoadCTestGroups.clear();
}

std::shared_ptr<ProgramData::SubFlow> GetSubFlow(const BaseSymbol* object)
{
    tr_check_shm_sem_c                    CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::SubFlow> rval = std::shared_ptr<ProgramData::SubFlow>(new ProgramData::SubFlow());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_SHARED_SUBFLOW)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    EVO_SharedSubFlow* subflow = static_cast<EVO_SharedSubFlow*>(const_cast<BaseSymbol*>(object));

    // name anonymous flow nodes using NameFormat
    subflow->RenameFlowNodes(false);

    int numNodes = subflow->GetFlowNodeLargestDefined() + 1;
    for (int idx = 0; idx < numNodes; ++idx)
    {
        EVO_SharedFlowNode* node = subflow->GetSharedFlowNode(idx);
        if (node)
            rval->nodes.emplace_back(GetReferenceToBaseSymbol(node, true));
    }

    const char* format = subflow->GetNameFormat();
    if (format && strcmp(format, EVO_SharedSubFlow::GetDefaultNameFormat()) != 0)
        rval->nameFormat = format;

    if (subflow->GetStartState() >= 0)
    {
        EVO_SharedFlowNode* start = subflow->GetSharedFlowNode(subflow->GetStartState());
        if (start->GetName())
            rval->startNode = GetReferenceToBaseSymbol(start);
    }

    if (!subflow->GetVerifyBin())
        rval->verifyBin = false;

    // save port connections by collecting info from exit port maps
    for (int idx = 0; idx < numNodes; ++idx)
    {
        EVO_SharedFlowNode* node = subflow->GetSharedFlowNode(idx);
        if (!node)
            continue;

        for (int port = 0; port < node->NumOfChildren(); ++port)
        {
            ev_SharedExitPort* map = node->GetExitPortMap(port);
            if (!map || map->GetChildState() < 0 || !subflow->GetSharedFlowNode(map->GetChildState()))
                continue;

            ProgramData::SubFlow_PortConnection conn;
            conn.fromNode->name = node->GetName();
            conn.fromPort       = port;
            conn.toNode->name   = subflow->GetSharedFlowNode(map->GetChildState())->GetName();
            rval->portConnections.emplace_back(conn);
        }
    }

    int size = subflow->GetFlowBackSize();
    for (int idx = 0; idx < size; ++idx)
    {
        Background* back = subflow->GetFlowBack(idx);
        if (back)
        {
            ProgramData::Background background;
            const char*             string = back->GetString();
            if (string && *string)
                background.string = string;

            int numInts = back->NumOfBackInts();
            for (int iIdx = 0; iIdx < numInts; ++iIdx)
                background.values.push_back(back->GetInt(iIdx));

            rval->backgrounds.emplace_back(background);
        }
    }

    return rval;
}

void LoadFlowNodeBasePost(const ProgramData::Field<ProgramData::FlowNode_Base>& base, EVO_SharedFlowNode* sharedFlowNode)
{
    if (!base)
        return;

    EVO_FlowNode* flownode = sharedFlowNode->GetFlowNode(0);

    if (base->suspend)
    {
        BaseSymbol* suspend = stgcore::ObjectProcessor::GetReferencedObject(*base->suspend, true, true);
        flownode->PutSuspendObj(suspend);
    }

    if (base->calibration)
    {
        EVO_Calibration* cal = static_cast<EVO_Calibration*>(stgcore::ObjectProcessor::GetReferencedObject(*base->calibration, true, true));
        flownode->PutCalObj(cal);
    }

    if (base->x && base->y)
        sharedFlowNode->Move(*base->x, *base->y);

    if (base->portSelect && !base->portSelect->empty())
        flownode->SetPortSelect(base->portSelect->c_str());
    else if (!flownode->GetExecuteObj())
        flownode->SetPortSelect("0");
}

void LoadFlowNodeBasePre(const ProgramData::Field<ProgramData::FlowNode_Base>& base, EVO_SharedFlowNode* sharedFlowNode, bool loadPost)
{
    if (!base)
        return;

    EVO_FlowNode* flownode  = sharedFlowNode->GetFlowNode(0);
    auto&         exitPorts = base->exitPorts;
    int           idx       = exitPorts.size() - 1;
    for (auto itr = exitPorts.rbegin(); itr != exitPorts.rend(); ++itr, --idx)
    {
        if (!*itr)
            continue;

        auto& exitPort = **itr;
        if (exitPort.action)
            flownode->SetAction(idx, exitPort.action->c_str());
        flownode->PutPortUIF(idx, (exitPort.position ? *exitPort.position : -1));
    }

    if (base->inputPosition)
        sharedFlowNode->PutUIF(*base->inputPosition);

    for (auto&& pair : base->specPairs)
    {
        if (!pair || !pair->spec)
            continue;

        EVO_Spec* spec = static_cast<EVO_Spec*>(stgcore::ObjectProcessor::GetReferencedObject(*pair->spec, true, true));
        sharedFlowNode->AddSpecPair(spec);
        Expr* expr = sharedFlowNode->GetCatNumExpr(spec);
        LoadExpression(expr, *pair->categoryExpression);
    }

    if (base->testId)
        flownode->SetTestID(base->testId->c_str());

    if (base->enable && base->enable->inputString)
        sharedFlowNode->SetEnableExpr(base->enable->inputString->c_str());

    if (base->portNumber)
        sharedFlowNode->SetPortNumber(*base->portNumber);

    if (base->syncPoint)
        sharedFlowNode->SetSyncPoint(*base->syncPoint);
    
    if (base->alignmentAnchor)
        sharedFlowNode->SetAlignmentAnchor(*base->alignmentAnchor);

    if (loadPost)
        LoadFlowNodeBasePost(base, sharedFlowNode);
}


void BaseSymbolLoadVisitor::visit(const ProgramData::FlowNode& programDataObject)
{
    if (object->GetType() != EV_SHARED_FLOWNODE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    if (object->IsLoaded())
        return;

    EVO_SharedFlowNode* sharedFlowNode = static_cast<EVO_SharedFlowNode*>(object);
    sharedFlowNode->SetLoaded();
    LoadBaseSymbol(programDataObject, sharedFlowNode);

    LoadFlowNodeBasePre(programDataObject, sharedFlowNode, !programDataObject.exec);

    if (!programDataObject.exec)
        return;

    BaseSymbol*   exec     = ObjectProcessor::GetReferencedObject(*programDataObject.exec, true, true);
    EVO_FlowNode* flownode = sharedFlowNode->GetFlowNode(0);
    flownode->PutExecuteObj(exec);

    LoadFlowNodeBasePost(programDataObject, sharedFlowNode);
}

void SaveFlowNodeBase(EVO_SharedFlowNode* flownode, ProgramData::FlowNode_Base& base)
{
    base.x = flownode->GetX();
    base.y = flownode->GetY();

    int numExitPorts = flownode->GetExitPortMapLargestDefined() + 1;
    base.exitPorts.resize(numExitPorts);
    for (int idx = 0; idx < numExitPorts; ++idx)
    {
        ev_SharedExitPort* map = flownode->GetExitPortMap(idx);
        if (map)
        {
            ProgramData::FlowNode_ExitPort exitPort;
            const char*                    action = map->GetActionStr();
            if (action && *action)
                exitPort.action = action;

            if (map->GetUIFPort() != -1)
                exitPort.position = map->GetUIFPort();

            base.exitPorts[idx] = exitPort;
        }
    }

    if (flownode->GetUIF() != -1)
        base.inputPosition = flownode->GetUIF();

    auto& specCat = flownode->GetSpecCatArray();
    int   size    = specCat.LargestDefined() + 1;
    if (size > 0 && !flownode->IsCTestGroup())
    {
        for (int idx = 0; idx < size; ++idx)
        {
            ev_SpecPair* specPair = specCat[idx].dref();
            if (!specPair)
                continue;

            EVO_Spec* spec = specPair->GetSpecSheet();
            if (spec)
            {
                Expr*       cat      = specPair->GetCatNumExpr();
                const char* specName = spec->GetName();
                if (specName)
                {
                    ProgramData::FlowNode_SpecPair pair;
                    pair.spec->name         = specName;
                    pair.categoryExpression = GetExpression(cat);
                    base.specPairs.emplace_back(pair);
                }
            }
        }
    }

    if (flownode->GetTestIDStr())
        base.testId = flownode->GetTestIDStr();

    // we really don't need to save this if the user never changed it but it is more
    // overhead  to figure that out - so save it all the time for now
    const Expr& enableExpr = flownode->GetEnableExpr();
    base.enable            = GetExpression(&enableExpr);

    const char* saveStr = flownode->GetPortSelectSaveStr();
    if (saveStr)
        base.portSelect = saveStr;

    if (flownode->GetPortNumber() >= 0)
        base.portNumber = flownode->GetPortNumber();

    if (flownode->IsSyncPoint())
        base.syncPoint = true;

    if (flownode->IsAlignmentAnchor())
        base.alignmentAnchor = true;

    BaseSymbol* symbol = flownode->GetSuspendObj();
    if (symbol)
    {
        ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(symbol);
        base.suspend                     = static_cast<ProgramData::SuspendState_Reference*>(&ref);
    }

    symbol = flownode->GetCalObj();
    if (symbol && (symbol != EVO_Calibration::GetStandardCalObject()) && !symbol->Is_Reserved() && !flownode->IsCTestGroup())
    {
        ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(symbol);
        base.calibration                 = static_cast<ProgramData::Calibration_Reference*>(&ref);
    }
}

std::shared_ptr<ProgramData::FlowNode> GetFlowNode(const BaseSymbol* object)
{
    tr_check_shm_sem_c                     CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::FlowNode> rval = std::shared_ptr<ProgramData::FlowNode>(new ProgramData::FlowNode());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_SHARED_FLOWNODE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    EVO_SharedFlowNode* flownode = static_cast<EVO_SharedFlowNode*>(const_cast<BaseSymbol*>(object));

    SaveFlowNodeBase(flownode, *rval);

    BaseSymbol* symbol = flownode->GetExecuteObj();
    if (symbol)
    {
        if (symbol->GetType() != EV_SUBFLOW)
            rval->exec = GetReferenceToBaseSymbol(symbol);
        else
        {
            EVO_SharedSubFlow* shared = ((EVO_SubFlow*)symbol)->GetSharedSubFlow();
            rval->exec                = GetReferenceToBaseSymbol(shared);
        }
    }

    return rval;
}

#ifdef LEGACY_ASCII

using namespace std;

boolean EVA_NewFlow::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


    if (GetShmAddr() != NULL)
        return TRUE;

    TR_DEBUG0(EV_OBJLOAD, BIT_16, FALSE, "ENTER EVA_NewFlow::Load()");

    EVO_Flow*  flow = NULL;
    EVResource evr(EV_NEW_FLOW);
    boolean    set_active_flow = FALSE;

    if (GetName() != NULL)
    {
        EVO_Flow* an_obj = (EVO_Flow*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            BaseSymbol* active_flow = EV_CURTP->GetActiveNewFlow();
            if (an_obj == active_flow)
                set_active_flow = TRUE;

            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_Flow(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
        } // if request overlay and do overlay

        if (iov)
            delete iov;
        an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
        an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
        flow = an_obj;
    }
    else
    {
        TR_DEBUG1(EV_OBJLOAD, BIT_17, FALSE, "\tCreating %s",
                  ev_GetAsciiTypeStr(EV_NEW_FLOW));
        flow = new (BASE_SHMINFO) EVO_Flow();
    }

    tr_assert(flow != NULL);
    SetShmAddr(flow);

    if (GetAioPath() != NULL)
        flow->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        flow->PutAioFileName(GetAioFile());

    CodedString buf;
    TR_DEBUG0(EV_OBJLOAD, BIT_17, FALSE, "\tPuting the comment");
    if (GetComment() != NULL)
        flow->PutComment(buf.GetDecodeString(GetComment()));

    if (GetFlavorFilter() != NULL)
        flow->PutFlavorFilter(GetFlavorFilter());

    TR_DEBUG0(EV_OBJLOAD, BIT_17, FALSE, "\tDoing entrypoints");
    for (int i = 0; i < NUM_OF_ENTRYPOINTS; i++)
    {
        if (EntryPoint[i].IsValid())
        {
            EntryPoint[i].SetOperationFlag();
            EVO_SharedSubFlow* shared_entry = (EVO_SharedSubFlow*)EntryPoint[i].GetObjAndLoad();
            if (shared_entry == NULL)
                shared_entry = (EVO_SharedSubFlow*)EntryPoint[i].GetForwardRef();
            TR_DEBUG2(EV_OBJLOAD, BIT_17, FALSE,
                      "\t\tPutting shared node %s into %d",
                      shared_entry->Id(), i);

            if (shared_entry->GetType() == EV_SHARED_SUBFLOW)
            {
                EVO_SubFlow* entry_point = shared_entry->GetSubFlow(0);
                TR_DEBUG3(EV_OBJLOAD, BIT_17, FALSE,
                          "\t\tPutting entrypoint %s with shared %s into %d",
                          entry_point->Id(), shared_entry, i);
                flow->PutEntryPoint(entry_point, (evo_flow_entry_point)i);
            }
        }
    }

    if (Mask.IsValid())
    {
        Mask.SetOperationFlag();
        BaseSymbol* symbol = Mask.GetObjAndLoad();
        if (symbol == NULL)
            symbol = Mask.GetForwardRef();
        TR_DEBUG1(EV_OBJLOAD, BIT_18, FALSE,
                  "\t\tPuting mask object %s",
                  symbol->Id());
        if (symbol->GetType() == EV_MASK)
            flow->PutMask((EVO_Mask*)symbol);
    }

    if (LoopExpr != NULL)
    {
        TR_DEBUG0(EV_OBJLOAD, BIT_17, FALSE, "\tPuting loop expr");
        Expr* loopexpr = flow->GetLoopExpr();
        tr_assert(loopexpr != NULL);
        LoopExpr->Load(loopexpr);
    }

    TR_DEBUG1(EV_OBJLOAD, BIT_17, FALSE,
              "\tSetting NotifyOnTest to %d", Notify);
    flow->SetNotifyOnTest(Notify);

    /* Add the ProgramConfig functioncall object */
    if (ProgramConfig.IsValid())
    {
        TR_DEBUG0(EV_OBJLOAD, BIT_18, FALSE, "\t\tPutting MicroFlow Object");
        ProgramConfig.SetOperationFlag(); /*mark the object to be loaded */
        UTL_FunctionCall* sym = (UTL_FunctionCall*)ProgramConfig.GetObjAndLoad();
        if (sym == NULL)
            sym = (UTL_FunctionCall*)ProgramConfig.GetForwardRef();
        flow->SetProgramConfig(sym);
    }

    // overlaying the flow, set the active flow to the new symbol
    if (set_active_flow)
        EV_CURTP->SetActiveNewFlow(flow);

    TR_DEBUG0(EV_OBJLOAD, BIT_16, FALSE, "EXIT EVA_NewFlow::Load()");


    return TRUE;
}

boolean EVA_SubFlow::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


    if (GetShmAddr() != NULL)
        return TRUE;

    TR_DEBUG0(EV_OBJLOAD, BIT_16, FALSE, "ENTER EVA_SubFlow::Load()");

    EVO_SharedSubFlow* shared_sub = NULL;
    EVO_SubFlow*       subflow    = NULL;
    EVResource         evr(EV_SUBFLOW);

    if (GetName() != NULL)
    {
        // object should already exist for new ObjectProcessor
        EVO_SharedSubFlow* an_obj = (EVO_SharedSubFlow*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            // create an array which contains a boolean that defines whether
            // a instance is used or not. This will be used to recreate the
            // subflow instances after destructing the object.
            int      num_instances = an_obj->GetNumInstances();
            boolean* instance_used = new boolean[num_instances];
            int      index         = 0;
            for (index = 0; index < num_instances; index++)
            {
                if (an_obj->GetSubFlow(index) != NULL)
                    instance_used[index] = TRUE;
            }

            bool isParsed = an_obj->IsParsed();
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag

            // recreate all the instances that were contained in the object
            for (index = 0; index < num_instances; index++)
            {
                if (instance_used[index])
                {
                    subflow = new (BASE_SHMINFO) EVO_SubFlow((shared_sub == NULL) ? GetName() : NULL, shared_sub, TRUE, index);
                    if (shared_sub == NULL)
                        shared_sub = subflow->GetSharedSubFlow();
                }
            }

            delete[] instance_used;

            an_obj = shared_sub;
            if (iov)
                iov->set_internal_value(an_obj);
            if (isParsed)
                an_obj->SetParsed(); // for utest ascii translation
        }                            // if request overlay and do overlay

        if (iov)
            delete iov;
        an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
        an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
        shared_sub = an_obj;

        // It's possible for the shared subflow to contain many subflows
        // I'm not sure how that happens -- it doesn't look as if there
        // can be more than one at this point, but I can't be entirely sure
        // of that -- may need to revisit this if there can be more than
        // one and figure out which one is the right one for this load
        if (subflow == NULL)
            subflow = shared_sub->GetSubFlow(0);
    }
    else
    {
        TR_DEBUG1(EV_OBJLOAD, BIT_17, FALSE, "\tCreating %s",
                  ev_GetAsciiTypeStr(EV_SUBFLOW));
        subflow    = new (BASE_SHMINFO) EVO_SubFlow();
        shared_sub = subflow->GetSharedSubFlow();
    }

    tr_assert(shared_sub != NULL);
    SetShmAddr(shared_sub);

    if (GetAioPath() != NULL)
        shared_sub->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        shared_sub->PutAioFileName(GetAioFile());

    CodedString buf;
    if (GetComment() != NULL)
    {
        TR_DEBUG0(EV_OBJLOAD, BIT_17, FALSE, "\tPuting comment");
        shared_sub->PutComment(buf.GetDecodeString(GetComment()));
    }

    if (GetFlavorFilter() != NULL)
    {
        TR_DEBUG0(EV_OBJLOAD, BIT_17, FALSE, "\tPuting FlavorFilter");
        shared_sub->PutFlavorFilter(GetFlavorFilter());
    }

    TR_DEBUG0(EV_OBJLOAD, BIT_17, FALSE, "\tPuting SharedFlowNodes");

    // load nodes which are not concurrent test group type nor inherited test group
    // because it depends on other test group nodes
    bool hasCTestGroup = false;
    bool hasInherit    = false;
    int  total         = Node.get_last() + 1;
    for (int i = 0; i < total; ++i)
    {
        if (!Node[i])
            continue;

        // update flow node port ids with NodeIdMap if exists
        UpdateNodePortId((EVA_FlowNode*)Node[i]);

        ev_type type = Node[i]->GetObjType();
        switch (type)
        {
        case EV_CTESTGROUP:
            hasCTestGroup = true;
            break;

        case EV_TESTGROUP:
        {
            EVA_Object* obj = ((EVA_FlowNode*)Node[i])->GetExecPtr();
            if (obj && ((UNA_UTest*)obj)->getInherit().IsValid())
            {
                hasInherit = true;
                break;
            }
            // continue to next if has no inherit
        }

        default:
            Node[i]->SetOperationFlag();
            EVO_SharedFlowNode* shared_node = (EVO_SharedFlowNode*)Node[i]->GetShmAddrLoad();

            // clear the parsed flag if any errors are ignored during pre-translation.
            // it will be reparsed and generate the same errors if no translation is done.
            if (type == EV_TESTGROUP && PreTranslationError::hasIgnoredErrors() && shared_sub->IsParsed())
            {
                shared_sub->ResetParsed();
                PreTranslationError::setIgnoredErrors(false);
            }

            TR_DEBUG2(EV_OBJLOAD, BIT_17, FALSE,
                      "\t\tPutting shared node %s into %d",
                      shared_node->Id(), i);
            shared_node->SetState(i);
            subflow->PutFlowNode(shared_node->GetFlowNode(0));
            break;
        }
    }

    bool success = true;
    if (hasCTestGroup)
        // add this sub flow for post loading of ctest group
        // it will also load port connections and start node after loading ctest group
        ObjectProcess::add_for_PostLoadProcess(subflow, this, true);
    else if (hasInherit)
        // add this sub flow for post loading of inherited test groups
        // it will also load port connections and start node after loading test groups
        ObjectProcess::add_for_PostLoadProcess(subflow, this, false);
    else
        // load port connections and start node
        success = LoadPortConnAndStartNode(shared_sub);

    // if NameFormat is not defined default is set
    char errMsg[1024];
    if (NameFormat && !EVO_SharedSubFlow::CheckNameFormat(NameFormat, errMsg))
        EV_AIO_ERR_0(errMsg);
    else
    shared_sub->PutNameFormat(NameFormat, false);

    // name anonymous flow nodes using NameFormat
    shared_sub->RenameFlowNodes(false);

    TR_DEBUG1(EV_OBJLOAD, BIT_17, FALSE, "\tSetting VerifyBin to %d", VerifyBin);
  	shared_sub->SetVerifyBin(VerifyBin);

    TR_DEBUG1(EV_OBJLOAD, BIT_17, FALSE,
	      "\tSetting UserDefaultCal to %d", UsrDefCalId);
    for (int i = 0; i <= Back.get_last(); i++)
        if (Back[i])
        {
	int which = shared_sub->AllocBack();
            if (Back[i]->GetStr() != NULL)
	    shared_sub->PutBackStr(which, Back[i]->GetStr());
	for (int j = 0; j < Back[i]->GetNumOfVals(); j++)
	    shared_sub->PutBackInt(which, j, Back[i]->GetVal(j));
    }

    TR_DEBUG0(EV_OBJLOAD, BIT_16, FALSE, "EXIT EVA_SubFlow::Load()");
    return success;

    return true;
}

bool EVA_SubFlow::LoadCTestGroup(EVO_SubFlow* subflow)
{

    // load ctest group nodes
    int total = Node.get_last() + 1;
    for (int i = 0; i < total; ++i)
    {
        if (Node[i] && Node[i]->GetObjType() == EV_CTESTGROUP)
        {
            Node[i]->SetOperationFlag();
            EVO_SharedFlowNode* shared_node = (EVO_SharedFlowNode*)Node[i]->GetShmAddrLoad();
	    shared_node->SetState(i);
	    subflow->PutFlowNode(shared_node->GetFlowNode(0));
	}
    }

    // load port connections and start node
    return LoadPortConnAndStartNode(subflow->GetSharedSubFlow());

    return true;
}

void EVA_SubFlow::DeleteNodes()
{
    int total = Node.get_last() + 1;
    for (int i = 0; i < total; ++i)
       delete Node[i];
}

bool EVA_SubFlow::LoadInheritedTestGroups(void* objMap)
{

    // get the list of inherited flow nodes to load
    // also loads nodes if possible
    InheritedNodeMap nodes;
    typedef std::map<BaseSymbol*, void*> ObjectMap;
    ObjectMap*                           subflows = (ObjectMap*)objMap;
    for (ObjectMap::iterator itr = subflows->begin(); itr != subflows->end(); ++itr)
    {
        EVA_SubFlow* eva = (EVA_SubFlow*)(*itr).second;
        if (eva)
            eva->GetInheritedTestGroups((EVO_SubFlow*)(*itr).first, nodes);
    }

    // load inherited flow nodes
    for (InheritedNodeMap::iterator itr = nodes.begin(); itr != nodes.end(); ++itr)
    {
        EVA_FlowNode* node = (*itr).first;
        if (!node->GetShmAddr()) // not loaded yet
            node->LoadInheritedTestGroup(node, nodes);
    }

    // load port connections and start node
    bool ret = true;
    for (ObjectMap::iterator itr = subflows->begin(); itr != subflows->end(); ++itr)
    {
        EVA_SubFlow* eva = (EVA_SubFlow*)(*itr).second;
        if (eva && !eva->LoadPortConnAndStartNode(((EVO_SubFlow*)(*itr).first)->GetSharedSubFlow()))
           ret = false;
    }

    return ret;

    return true;
}

void EVA_SubFlow::GetInheritedTestGroups(EVO_SubFlow* subflow, InheritedNodeMap& nodes)
{

    // load inherited test group nodes
    int total = Node.get_last() + 1;
    for (int i = 0; i < total; ++i)
    {
        EVA_FlowNode* node = (EVA_FlowNode*)Node[i];
        if (!node || node->GetObjType() != EV_TESTGROUP || node->GetShmAddr())
            continue;

        UNA_UTest* exec = (UNA_UTest*)node->GetExecPtr();
        if (exec && exec->getInherit().IsValid())
        {
            const char* name    = exec->getInherit().GetObjName();
            EVA_Object* inherit = EVA_ObjectList::instance()->Find(name);

            // if inherit is found in the eva list and has not been loaded yet
            // add to the list to load later
            if (inherit && inherit->GetObjType() == EV_TESTGROUP && !inherit->GetShmAddr())
            {
                nodes[node] = InheritedNode(subflow, this, i);
                continue;
            }

            // load
            node->SetOperationFlag(); 
            EVO_SharedFlowNode* shared = (EVO_SharedFlowNode*)node->GetShmAddrLoad();
            shared->SetState(i);
            subflow->PutFlowNode(shared->GetFlowNode(0));
        }
    }
}

void EVA_FlowNode::LoadInheritedTestGroup(EVA_FlowNode* current, InheritedNodeMap& nodes)
{

    UNA_UTest*  exec    = (UNA_UTest*)Exec.GetPtr();
    const char* name    = exec->getInherit().GetObjName();
    EVA_Object* inherit = EVA_ObjectList::instance()->Find(name);

    if (inherit == current)
    { // found circular dependency
        char buf[512];
        snprintf(buf, 512, "%s cannot inherit from %s due to circular dependency",
                 GetName(), name);
        tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);

        exec->clear_inherit(); // clear so it doesn't get the error during load
    }
    else if (inherit && !inherit->GetShmAddr())
        ((EVA_FlowNode*)inherit)->LoadInheritedTestGroup(current, nodes);

    // load
    SetOperationFlag(); 
    EVO_SharedFlowNode* shared = (EVO_SharedFlowNode*)GetShmAddrLoad();
    InheritedNode&      info   = nodes[this];
    shared->SetState(info.nodeIdx);
    info.evoSubflow->PutFlowNode(shared->GetFlowNode(0));
}

boolean EVA_FlowNode::
Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


    if (GetShmAddr() != NULL)
        return TRUE;

    TR_DEBUG0(EV_OBJLOAD, BIT_16, FALSE, "ENTER EVA_FlowNode::Load()");

    EVO_SharedFlowNode* shared_node = NULL;
    EVO_FlowNode* flownode = NULL;
    EVResource evr(EV_FLOWNODE);
    ev_type type = GetObjType();

    if (GetName() != NULL)
    {
      // object should already exist for new ObjectProcessor
        shared_node = (EVO_SharedFlowNode*)TR_FindSymbol(GetName(), type);
      
      // NOTE: in all the other object load functions, if we don't find
      // the object in the symbol table already we consider that an error.
      // But named flownodes can be contained inside the subflows and
      // they need to load at this point via calls made from the subflow load
      // function. 
        if (shared_node)
      {
         EVO_SharedFlowNode* an_obj = shared_node;
         boolean request = FALSE;
         boolean overlay = FALSE;
         InternalObjectValue* iov
                = ObjectProcess::RequestOverlay(an_obj, request, overlay);
            if (request && overlay)
         {
                an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
                flownode = new (BASE_SHMINFO) EVO_FlowNode(type, GetName());
            an_obj = flownode->GetSharedFlowNode();
                if (iov)
                    iov->set_internal_value(an_obj);
            } // if request overlay and do overlay

            if (iov)
                delete iov;
            an_obj->ResetOverlay();
            if (an_obj->IsLoaded())
                return TRUE;
            an_obj->SetLoaded();
            if (request && !overlay)
                return TRUE;
         shared_node = an_obj;
            if (flownode == NULL)
                flownode = shared_node->GetFlowNode(0);
        }
        else
        {
            flownode    = new (BASE_SHMINFO) EVO_FlowNode(type, GetName());
	shared_node = flownode->GetSharedFlowNode();
      } // object is not found, but there is name
    }
    else
    {
        TR_DEBUG1(EV_OBJLOAD, BIT_17, FALSE, "\tCreating %s",
                  ev_GetAsciiTypeStr(EV_NEW_FLOW));
	
        flownode    = new (BASE_SHMINFO) EVO_FlowNode(type);
	shared_node = flownode->GetSharedFlowNode();	
    }
    
    tr_assert(shared_node != NULL);
    SetShmAddr(shared_node);

    if (GetAioPath() != NULL)
	shared_node->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
	shared_node->PutAioFileName(GetAioFile());	

    CodedString buf;
    TR_DEBUG0(EV_OBJLOAD, BIT_17, FALSE, "\tPuting the comment");
    if (GetComment() != NULL)
	shared_node->PutComment(buf.GetDecodeString(GetComment()));

    if (GetFlavorFilter() != NULL)
	shared_node->PutFlavorFilter(GetFlavorFilter());

    for (int port = OutputPort.get_last(); port >= 0; port--)
    {   /* do the connections */
	EVA_ExitPort* connect = OutputPort[port];
	if (connect != NULL)
	{
      const char* action = connect->GetAction();
	    if (action != NULL)
	    	flownode->SetAction(port, buf.GetDecodeString(action));

	    int to = connect->GetTo();
	    if (to >= 0)
              flownode->PutNode(port, to, ev_False);

	    // no value checking to force port instance creation even when port is empty
	    flownode->PutPortUIF(port, connect->GetUIFPort());
	}
    }

    if (UIFInfo >= 0)
    {
	TR_DEBUG1(EV_OBJLOAD, BIT_19, FALSE,
		  "\t\tSetting UIFGraphicalValue to %d", UIFInfo);
	shared_node->PutUIF(UIFInfo);
    }

    TR_DEBUG0(EV_OBJLOAD, BIT_19, FALSE, "\t\t\t\tDoing SpecPairs");
    for (int j = 0; j <= Pair.get_last(); j++)
        if (Pair[j])
        {
	EVA_SpecPair* pair = Pair[j];
	tr_assert(pair != NULL);
	if (pair->GetSpec().IsValid())
	{
	    pair->GetSpec().SetOperationFlag();
                EVO_Spec* spec = (EVO_Spec*)pair->GetSpec().GetObjAndLoad();
	    if (spec == NULL)
                    spec = (EVO_Spec*)pair->GetSpec().GetForwardRef();
							
	    if (pair->GetCatName() != NULL)
	    {
		char buf_inner[256];
		sprintf(buf_inner, "%s.%s", 
			EV_NS(spec->GetName()), EV_NS(pair->GetCatName()));
                    shared_node->AddSpecPair(spec, buf_inner);
	    }
	    else if (pair->GetCatExpr() != NULL)
	    {
		shared_node->AddSpecPair(spec);
		Expr* catexpr = shared_node->GetCatNumExpr(spec);
		pair->GetCatExpr()->Load(catexpr);
	    }
	}
    }

    if (TestID && *TestID)
    {
	TR_DEBUG1(EV_OBJLOAD, BIT_19, FALSE, "\t\tSetting TestID to %s", TestID);
	flownode->SetTestID(buf.GetDecodeString(TestID));
    }

    if (EnableExpr != NULL)
      shared_node->SetEnableExpr(EnableExpr->GetString());

    if (PortNumber >= 0)
    {
	TR_DEBUG1(EV_OBJLOAD, BIT_19, FALSE, "\t\tSetting PortNumber to %d",
		  PortNumber);
	shared_node->SetPortNumber(PortNumber);
    }
	
	shared_node->SetSyncPoint(SyncPoint);

    if (Exec.IsValid())
    {
        // set test expr parent if anonymous utest or ctest object
        EVA_Object* obj = Exec.GetPtr();
        if (obj)
        {
            switch (obj->GetObjType())
            {
            case EV_UTEST: ((UNA_UTest*)obj)->setSharedFlowNode(shared_node); break;
            case EV_CTEST: ((EVA_CTest*)obj)->setSharedFlowNode(shared_node); break;
                default: break;
            }
        }

	Exec.SetOperationFlag(); /* mark the object to be loaded */
        BaseSymbol* exec = Exec.GetObjAndLoad();
	if (exec == NULL)
	    exec = Exec.GetForwardRef();
	boolean LoadExec = TRUE;
	TR_DEBUG1(EV_OBJLOAD, BIT_19, FALSE, "\tPuting exec %s", exec->Id());
	if (LoadExec)
	    flownode->PutExecuteObj(exec);
	if (EVT_OBJ_IS_UTEST(exec))
        {
            if (exec->IsLoaded()) // new syntax of anonymous utest
                ProcessUTest(flownode);
            else                  // old syntax using test name
                // add this flow node for post processing of utest
                ObjectProcess::add_for_PostLoadProcess(flownode, this);
	}
    }


    if (Suspend.IsValid())
    {
	Suspend.SetOperationFlag(); /* mark the object to be loaded */
	BaseSymbol* suspend = Suspend.GetObjAndLoad();
	if (suspend == NULL)
	    suspend = Suspend.GetForwardRef();
	TR_DEBUG1(EV_OBJLOAD, BIT_19, FALSE, "\tPuting suspend %s", suspend->Id());
	flownode->PutSuspendObj(suspend);
    }

    if (CalObject.IsValid())
    {
        CalObject.SetOperationFlag();
        EVO_Calibration* cal = (EVO_Calibration*)CalObject.GetObjAndLoad();
        if (cal == NULL)
            cal = (EVO_Calibration*)CalObject.GetForwardRef();
        flownode->PutCalObj(cal);
    }
    
    if ((X != INT_MIN) || (Y != INT_MIN))
    {
	TR_DEBUG2(EV_OBJLOAD, BIT_19, FALSE,
		  "\t\t\tSetting coords to (%d,%d)", X, Y);
	shared_node->Move(X, Y);
    }
    
    if (PortSelect != NULL && *PortSelect != '\0')
    {
	TR_DEBUG1(EV_OBJLOAD, BIT_19, FALSE, "\t\tSetting PortSelect to %s",
		  PortSelect);
	flownode->SetPortSelect(buf.GetDecodeString(PortSelect));
    }
    else if (flownode->GetExecuteObj() == NULL)
    {
        flownode->SetPortSelect("0");
    }
    

    return TRUE;
}

bool EVA_FlowNode::ProcessUTest(EVO_FlowNode* flownode)
{

    bool status = true;

    // load breakpoints that are in the test method
    UTL_UTest* utest = (UTL_UTest*)flownode->GetExecuteObj();
    utest->LoadBreakpointsFromMethod();

    // This is to convert the old syntax of limit struct block args in flow nodes.
    // Load the EV_ExprParamCacheArray containing the test block arguments
    // that are stored on the flownode..
    // These are only relevant for UTest exec objects, so if we have them for 
    // something else, then something is wrong, ignore them
    EVO_SharedFlowNode* shared_node = flownode->GetSharedFlowNode();
    int lastBlock = BlockArgs.get_last();
    for (int block = 0; block <= lastBlock; block++)
    {
        UNA_FNodeBlockArgs* blockArgs = BlockArgs[block];
        if (blockArgs != NULL)
        {
            const char* blockName = blockArgs->GetBlockName();
        if (blockName == NULL)
          // something is wrong -- just continue
          continue;

            UUT_Block* UBlock = utest->GetBlock(blockName);
            if (UBlock == NULL)
            {
          // did not find block in test
          EV_AIO_ERR_3("Block named %s in FlowNode %s does not match the "
                       "name of any block in Test %s", 
                       blockName, shared_node->GetName(), utest->GetName());
          status = false;
          continue;
        }

        int blockNum = UBlock->GetBlockNumber();
        if (blockNum < 0)
          // something is wrong -- just continue
          continue;

        int numArgs = blockArgs->GetNumArgs();
            for (int blockArg = 0; blockArg < numArgs; blockArg++)
            {
                char*     argName = blockArgs->GetArgName(blockArg);
                EVA_Expr* evaExpr = blockArgs->GetExpr(blockArg);
          if (argName == NULL  ||  evaExpr == NULL)
            // something is wrong -- just continue
            continue;

          int argIndex = UBlock->GetArgIndex(argName);

          // Ok, if we got an argIndex from the block, then the block
          // name/arg name matched a block in the test, now make sure the
          // expr type matches. 
          // Note we do it this way (instead of just saving out the
          // indices into the Asci) to give user's max editing
          // flexibility. E.g. they can hand edit their test object,
          // change its mid exec object, etc, and as long as we find an
          // arg with the same name and type in a block with the same
          // name then we will use it. 
                if (argIndex >= 0)
                {
            Expr expr;

            // Suppress the error reporting if this expr does not parse
            // If the LimitTable is in a csv file then it hasn't been
            // read in yet.  If there really is something wrong with it,
            // we will just have to let if fault the first time they try
            // to get the value.
            ErrorMgmt dummy("LoadFlowNode");
            Expr::SuspendErrorReports();
            evaExpr->Load(&expr);

                    const ExprType& loadedType   = expr.GetType();
                    const ExprType& blockArgType = UBlock->GetArgType(argIndex);
            if (loadedType == blockArgType)
              // By setting the expr into the block, it will come back
              // around and fill this FlowNode cache -- I need to do it
              // this way because the Test object is the expression's
              // parent, not the FlowNode.
              UBlock->ChangeArgExpr(evaExpr->GetString(), argIndex);
                    else
                    {
              EV_AIO_ERR_4("Argument %s in Block %s in FlowNode %s does "
                           "not match the type of the corresponding "
                           "argument in that block in Test %s", 
                           argName, blockName,
                           shared_node->GetName(), utest->GetName());
              status = false;
            }

            // resume error reporting that was suspended above
            Expr::ResumeErrorReports();

          } // have arg in both block and ascii
                else
                {
            // we did not find the arg in the block
            EV_AIO_ERR_4("Argument %s in Block %s in FlowNode %s does "
                         "not match the name of any argument "
                         "in corresponding block in Test %s", 
                         argName, blockName,
                         shared_node->GetName(), utest->GetName());
              status = false;
          }
        } // end iterate block args read in

        // The above code loaded the non-arrayof args, now load the arrayof args
        int numArrayArgs = blockArgs->GetNumArrayArgs();
            for (int arrArg = 0; arrArg < numArrayArgs; arrArg++)
            {
                char* argName = blockArgs->GetArrayArgName(arrArg);
          if (argName == NULL)
            // something is wrong -- just continue
            continue;

          int argIndex = UBlock->GetArgIndex(argName);

          // Ok, if we got an argIndex from the block, then the block
          // name/arg name matched a block in the test. Iterate the array.
                if (argIndex >= 0)
                {
            int numElems = blockArgs->GetNumElemInArrayArg(arrArg);
                    for (int arrElem = 0; arrElem < numElems; arrElem++)
                    {
                        EVA_Expr* evaExpr      = blockArgs->GetArrayExpr(arrArg, arrElem);
              int arrElemIndex = blockArgs->GetArrayIndex(arrArg, arrElem);
              if (evaExpr == NULL  ||  arrElemIndex < 0)
                // something is wrong -- just continue
                continue;

              // make sure expr has the correct type
              Expr expr;
              ErrorMgmt dummy("LoadFlowNode");
              Expr::SuspendErrorReports();  // see comment where we do this above
              evaExpr->Load(&expr);
                        const ExprType& loadedType   = expr.GetType();
                        const ExprType& blockArgType = UBlock->GetArgType(argIndex);

              if (loadedType == blockArgType)
                // By setting the expr into the block, it will come back
                // around and fill this FlowNode cache -- I need to do it
                // this way because the Test object is the expression's
                // parent, not the FlowNode.
                UBlock->ChangeArgExpr(evaExpr->GetString(), argIndex, arrElem);
                        else
                        {
                EV_AIO_ERR_4("Argument %s in Block %s in FlowNode %s does "
                             "not match the type of the corresponding "
                             "argument in that block in Test %s", 
                             argName, blockName,
                             shared_node->GetName(), utest->GetName());
                status = false;
              }

              // resume error reporting that was suspended above
              Expr::ResumeErrorReports();

            } // end iteration of array elements

          } // have array arg in both block and ascii
                else
                {
            // we did not find the arg in the block
            EV_AIO_ERR_4("Argument %s in Block %s in FlowNode %s does "
                         "not match the name of any argument "
                         "in corresponding block in Test %s", 
                         argName, blockName,
                         shared_node->GetName(), utest->GetName());
            status = false;
          }
        } // end iterate block array args read in

      } // blockArgs != NULL
    } // end iterate all block args

    return status;

    return true;
}


bool EVA_SubFlow::
    LoadPortConnections(EVO_SharedSubFlow* shared_sub, VNamePool& error_msg)
{

    boolean success = TRUE;

    for (int n = 0; n <= PortConnections.get_last(); ++n)
    {
        const char* msg       = "  PortConnections: Cannot find Node ";
	char err[1024] = "";
        if (PortConnections[n] == NULL)
	    continue;

        EVA_PortConnection* conn     = PortConnections[n];
        const char*         fromName = conn->GetFromNode().GetObjName();
        EVO_SharedFlowNode* from     = findSharedFlowNode(fromName);
        if (from == NULL || from->GetSharedSubFlowParent() != shared_sub)
        {
	    sprintf(err, "%s%s", msg, fromName);
	    error_msg.AddName(err);
	    success = FALSE;
	    continue;
	}

        const char*         toName = conn->GetToNode().GetObjName();
        EVO_SharedFlowNode* to     = findSharedFlowNode(toName);
        if (to == NULL || to->GetSharedSubFlowParent() != shared_sub)
        {
	    sprintf(err, "%s%s", msg, toName);
	    error_msg.AddName(err);
	    success = FALSE;
	    continue;
	}

	int port = conn->GetFromPort();
        if (port < 0 || port > from->GetExitPortMapLargestDefined())
        {
	    sprintf(err, "%s%s Port[%d]", msg, fromName, port);
	    error_msg.AddName(err);
	    success = FALSE;
	}
	else
	    from->GetFlowNode(0)->PutNode(port, to->GetState(), ev_False);
    }

    shared_sub->ConnectFlowNode();

    return success;

    return true;
}

bool EVA_SubFlow::LoadPortConnAndStartNode(EVO_SharedSubFlow* shared_sub)
{

    VNamePool error_msg;
    {
       char err[4096] = "";
       sprintf(err, "%s, %s, in\n %s at %d\n",
	       EV_NS(ev_GetAsciiTypeStr(GetObjType())), EV_NS(GetName()),
	       EV_NS(shared_sub->GetAioLoadFromFile()), shared_sub->GetEvaLineNumber());
       error_msg.AddName(err);
    }

    // load port connections to exit port maps
    bool success = LoadPortConnections(shared_sub, error_msg);
    
    // load start node
    if (StartNode.IsValid())
    {
        const char*         name  = StartNode.GetObjName();
        EVO_SharedFlowNode* start = findSharedFlowNode(name);
        if (start == NULL || start->GetSharedSubFlowParent() != shared_sub)
        {
	    char err[1024];
	    sprintf(err, "StartNode: Can not find Node %s", name);
            error_msg.AddName(err);
            success = false;
	}
	else
            shared_sub->SetStartState(start->GetState());
    }
    else if (StartState >= 0)
    {
        int id = GetMappedNodeId(StartState);
        if (id >= 0)
            shared_sub->SetStartState(id);
    }

    if (!success) 
        tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR",
			 0, __FILE__, __LINE__, error_msg.GetOneBigString());
    return success;

    return true;
}


void EVO_SharedFlowNode::
Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    EVResource KeyWord(EV_KEYWORD);
    EVResource cal_type(EV_MID_TEST_METHOD);

    const char* name_str = GetName();
    FILE* obj_file_ptr = NULL;

    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
	return;

    if (IsTestGroupType())
        fprintf(obj_file_ptr, "%s%s", EV_NS(Indent(indent)),
                EV_NS(ev_GetAsciiTypeStr(GetType())));
    else
        fprintf(obj_file_ptr, "%s%s", EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_NODE)));

    /* second, save the specific object's fields */
    fprintf(obj_file_ptr, " %s {\n", (name_str ? name_str : ""));

    CodedString buf;
    const char* comment	= GetComment();
    if (comment != NULL && *comment != '\0')
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
		EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));
    
    if (GetFlavorFilter() != NULL && *(GetFlavorFilter()) != '\0')
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
		EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));
    
    fprintf(obj_file_ptr, "%s%s = (%d,%d);\n",
            EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_XCOORD)), portX, portY);

    int i = 0;
    for (i = 0; i <= ExitPortMap.LargestDefined(); i++)
    {
	ev_SharedExitPort* map = ExitPortMap[i].dref();
	if (map != NULL)
	{
            fprintf(obj_file_ptr, "%s%s[%d] {\n",
                    EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_PORT)), i);

	    const char* action = map->GetActionStr(); 
	    if (action != NULL && *action != '\0')
                fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                        EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_PORT_ACTION)),
			EV_NS(buf.GetEncodeString(action)));

	    if (map->GetUIFPort() != -1)
                fprintf(obj_file_ptr, "%s%s = %d;\n",
                        EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_PORT_POSITION)), map->GetUIFPort());

            fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
	}
    }

    if (UIFGraphicalValue != -1)
        fprintf(obj_file_ptr, "%s%s = %d;\n",
                EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_INPUT_POSITION)), UIFGraphicalValue);

    int size = SpecCat.LargestDefined() + 1;
    if (size > 0 && !IsCTestGroup())
    {
        fprintf(obj_file_ptr, "%s%s {\n", 
                EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_SPEC_PAIRS)));
        for (i = 0; i < size; i++)
        {
            ev_SpecPair* spec_pair = SpecCat[i].dref();
            if (spec_pair != NULL)
            {
                EVO_Spec* spec = spec_pair->GetSpecSheet();
                if (spec != NULL)
                {
                    Expr* cat = spec_pair->GetCatNumExpr();
                    const char* spec_name = spec->GetName();
                    if (spec_name != NULL)
                    {
                        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 2)), EV_NS(spec_name));
                        cat->Save(obj_file_ptr, indent + 2);
                    }
                }
            }
        }
        fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
    }

    if (GetTestIDStr())
    {
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_TEST_ID)),
                EV_NS(buf.GetEncodeString(GetTestIDStr())));
    }

    // we really don't need to save this if the user never changed it but it is more
    // overhead  to figure that out - so save it all the time for now
    const Expr& enableExpr = GetEnableExpr();
    fprintf(obj_file_ptr, "%s%s = ", Indent(indent + 1), MAKE_KEYWORD(EVA_ENABLE_EXPR));
    enableExpr.Save(obj_file_ptr, 0);

    const char* save_str = GetPortSelectSaveStr();
    if (save_str)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
	EV_NS(MAKE_KEYWORD(EVA_PORT_SELECT)), save_str);

    if (PortNumber >= 0)
        fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)),
		EV_NS(MAKE_KEYWORD(EVA_PORT_NUMBER)), PortNumber);
    
    if (SyncPoint == TRUE)
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_SYNC_POINT)), MAKE_BOOL_STR(true));

    BaseSymbol* symbol = GetExecuteObj();
    if (symbol != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_EXEC)));
	if (symbol->GetType() != EV_SUBFLOW)
	{
	    if (symbol->GetName() != NULL)
                fprintf(obj_file_ptr, "%s;\n", EV_NS(symbol->GetName()));
	    else
                symbol->Save(obj_file_ptr, indent + 1);
	}
	else
	{
            EVO_SharedSubFlow* shared = ((EVO_SubFlow*)symbol)->GetSharedSubFlow();
	    if (shared->GetName() != NULL)
                fprintf(obj_file_ptr, "%s;\n", EV_NS(shared->GetName()));
	    else
                shared->Save(obj_file_ptr, indent + 1);
	}
    }

    symbol = GetSuspendObj();
    if (symbol != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_SUSPEND_OBJ)));
	if (symbol->GetName() != NULL)
            fprintf(obj_file_ptr, "%s;\n", EV_NS(symbol->GetName()));
	else
            symbol->Save(obj_file_ptr, indent + 1);
    }

    symbol = GetCalObj();
    if ((symbol != NULL) && (symbol != EVO_Calibration::GetStandardCalObject()) && (symbol->Is_Reserved() == FALSE) && !IsCTestGroup())
    {
        fprintf(obj_file_ptr, "%s%s = ", 
                EV_NS(Indent(indent + 1)),
                EV_NS(ev_GetAsciiTypeStr(EV_CALIBRATION)));
        if (symbol->GetName() != NULL)
            fprintf(obj_file_ptr, "%s;\n", EV_NS(symbol->GetName()));
        else
            symbol->Save(obj_file_ptr, indent + 1);
    }
    
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}

void EVO_SharedSubFlow::
Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    EVResource         KeyWord(EV_KEYWORD);

    const char* name_str = GetName();
    FILE* obj_file_ptr = NULL;

    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
	return;

    /* second, save the specific object's fields */
    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)),
	    EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));

    CodedString buf;
    const char* comment	= GetComment();
    if (comment != NULL && *comment != '\0')
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
		EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));
    
    if (GetFlavorFilter() != NULL && *(GetFlavorFilter()) != '\0')
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
		EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));

    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent (indent+1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    // name all empty flow nodes if exist
    RenameFlowNodes(false);

    int i = 0;
    for (i = 0; i <= FlowNodeShared.LargestDefined(); i++)
    {
	EVO_SharedFlowNode* node = FlowNodeShared[i].dref();
	if (node != NULL)
            node->Save(obj_file_ptr, indent + 1);
    }

    const char* format = GetNameFormat();
    if (format && strcmp(format, EVO_SharedSubFlow::GetDefaultNameFormat()) != 0)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_NAME_FORMAT)), format);

    if (StartState >= 0)
    {
        EVO_SharedFlowNode* start = FlowNodeShared[StartState].dref();
	if (start->GetName())
            fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_START_NODE)), start->GetName());
    }
    if (!VerifyBin)
    {
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
            EV_NS(MAKE_KEYWORD(EVA_VERIFY_BIN)), MAKE_BOOL_STR(false));
    }
    
    // save port connections by collecting info from exit port maps
    bool hasPortConnection = false;
    for (i = 0; i <= FlowNodeShared.LargestDefined(); i++)
    {
	EVO_SharedFlowNode* node = FlowNodeShared[i].dref();
	if (node == NULL)
	    continue;

        for (int port = 0; port < node->NumOfChildren(); port++)
        {
	    ev_SharedExitPort* map = node->GetExitPortMap(port);
	    if (map == NULL || map->GetChildState() < 0 || FlowNodeShared[map->GetChildState()].dref() == NULL)
		continue;

            if (!hasPortConnection)
            {
		hasPortConnection = true;
                fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent + 1)),
			EV_NS(MAKE_KEYWORD(EVA_PORT_CONNECTIONS)));
	    }
            fprintf(obj_file_ptr, "%s%s %s[%d] = %s;\n", EV_NS(Indent(indent + 2)),
		    node->GetName(), EV_NS(MAKE_KEYWORD(EVA_PORT)), port,
		    FlowNodeShared[map->GetChildState()].dref()->GetName());
	}
    }
    if (hasPortConnection)
        fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));

    int size = FlowBack.GetSize();
    for (i = 0; i < size; i++)
    {
	Background* back = FlowBack[i].dref();
	if (back != NULL)
	{
            fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_BACKGROUND)));
	    const char* string = back->GetPrintString();
	    if (string != NULL && *string != '\0')
                fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 2)),
			EV_NS(MAKE_KEYWORD(EVA_KW_STRING)), EV_NS(string));
	    
	    int num_back_ints = back->NumOfBackInts();
	    if (num_back_ints > 0)
	    {
                fprintf(obj_file_ptr, "%s%s = (%d", EV_NS(Indent(indent + 2)),
			EV_NS(MAKE_KEYWORD(EVA_DATA)), back->GetInt(0));
                for (int j = 1; j < num_back_ints; j++)
		    fprintf(obj_file_ptr, ",%d", back->GetInt(j));
                fprintf(obj_file_ptr, ");\n");
	    }
            fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
	}
    }
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}

void EVO_Flow::
Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    EVResource KeyWord(EV_KEYWORD);

    const char* name_str = GetName();
    FILE* obj_file_ptr = NULL;

    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
	return;

    /* second, save the specific object's fields */
    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)),
	    EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));

    CodedString buf;
    const char* comment	= GetComment();
    if (comment != NULL && *comment != '\0')
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
		EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));
    
    if (GetFlavorFilter() != NULL && *(GetFlavorFilter()) != '\0')
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
		EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));

    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent (indent+1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    EVResource evr(EV_FLOW);
    int size = evr.GetNumOfResources();
    for (int i = 0; i < size; i++)
    {
	EVO_SubFlow* subflow = EntryPoint[i].dref();
	if ((subflow != NULL) && (subflow->Is_Reserved() == FALSE))
	{
            fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)),
		    EV_NS(evr.GetResourceLabel(i)));

	    EVO_SharedSubFlow* shared = subflow->GetSharedSubFlow(); 
	    if (shared->GetName() != NULL)
                fprintf(obj_file_ptr, "%s;\n", EV_NS(shared->GetName()));
	    else
                shared->Save(obj_file_ptr, indent + 1);
	}
    }
    
    EVO_Mask* mask = (EVO_Mask*)MaskPtr.dref();
    if (mask != NULL)
    {
	const char* mask_name = mask->GetName();
	if (mask_name != NULL && *mask_name != '\0')
            fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
		    EV_NS(ev_GetAsciiTypeStr(EV_MASK)), EV_NS(mask_name));
	else
            mask->Save(obj_file_ptr, indent + 1);
    }

    fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
            EV_NS(MAKE_KEYWORD(EVA_LOOP_NOTIFY)), MAKE_BOOL_STR(NotifyOnTest));

    const UTL_FunctionCall* programConfig = GetProgramConfig();
    if (programConfig != NULL)
    {
        if (programConfig->GetName() != NULL)
        {
            fprintf(obj_file_ptr, "%s%s %s;\n", 
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_PROGRAMCONFIG)),
                    EV_NS(programConfig->GetName()));
        }
    }
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}

void EVO_SubFlow::
    Save__vtl(FILE*, int)
{
}

void EVO_FlowNode::
    Save__vtl(FILE*, int)
{
}
#endif
