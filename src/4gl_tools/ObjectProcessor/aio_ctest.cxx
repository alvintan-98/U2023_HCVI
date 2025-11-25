////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      aio_ctest.cxx
// Created:     Tuesday November 29, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/29/05       Initial implementation, diana_PMOS_105201
//
////////////////////////////////////////////////////////////////////////////////

#include <sstream>
// #include "aio.tab.h"
// #include "aio_ctest.hxx"
// #include "include/object_load.hxx"
// #include "CodedString.hxx"
#include "Profiler/Region_Timer.hxx"
#include "EVO_CTest.hxx"
#include "UNO_TestGroup.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/ConcurrentTestGroup.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

namespace {
    bool findClock(const std::vector<ProgramData::Field<ProgramData::ConcurrentTestGroup_ClockType>>& clockTypes,
                   const ProgramData::ConcurrentTestGroup_ClockType&                                  clk)
    {
        for (auto&& type : clockTypes)
        {
            if (*type == clk)
                return true;
        }
        return false;
    }

    bool loadDigitalPrimPeriod(const ProgramData::ConcurrentTestGroup_DigitalPrimaryPeriod& primPer, EVO_CTest* ctest, std::ostringstream& errStrm)
    {
        if (!primPer.patternSetup)
            return false;

        // build error message heading
        char               buf[512];
        std::ostringstream strm;

        bool hasT0 = findClock(primPer.clockTypes, ProgramData::ConcurrentTestGroup_ClockType::T0);
        bool hasC0 = findClock(primPer.clockTypes, ProgramData::ConcurrentTestGroup_ClockType::C0);
        bool hasC1 = findClock(primPer.clockTypes, ProgramData::ConcurrentTestGroup_ClockType::C1);
        bool hasC2 = findClock(primPer.clockTypes, ProgramData::ConcurrentTestGroup_ClockType::C2);
        bool hasC3 = findClock(primPer.clockTypes, ProgramData::ConcurrentTestGroup_ClockType::C3);
        if (hasT0)
            strm << "__T0" << " ";
        if (hasC0)
            strm << "__C0" << " ";
        if (hasC1)
            strm << "__C1" << " ";
        if (hasC2)
            strm << "__C2" << " ";
        if (hasC3)
            strm << "__C3" << " ";
        snprintf(buf, 512, "PrimaryPeriod = %s, %s: %s",
                 primPer.patternSetup->name->c_str(), primPer.waveformReference->c_str(), strm.str().c_str());

        BaseSymbol* obj = stgcore::ObjectProcessor::GetReferencedObject(*primPer.patternSetup);
        if (!obj || obj->GetType() != EV_PAT_SETUP)
        {
            errStrm << buf << " PatternSetup not found\n";
            return false;
        }

        if (primPer.clockTypes.empty())
            return true;

        auto waveformRef = primPer.waveformReference->c_str();
        if (hasT0 && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_T0)
            || hasC0 && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_C0)
            || hasC1 && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_C1)
            || hasC2 && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_C2)
            || hasC3 && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_C3))
        {
            errStrm << buf << " Invalid WaveformRef\n";
            return false;
        }

        return true;
    }

    bool loadPrimPeriod(const ProgramData::ConcurrentTestGroup_PrimaryPeriod& primPer, EVO_CTest* ctest, bool isSyncRef, std::ostringstream& errStrm)
    {
        if (!primPer.patternSetup)
            return false;

        // build error message heading
        char       buf[512];
        sprintf(buf, "PrimaryPeriod = %s %s %s :", (primPer.patternSetup ? primPer.patternSetup->name->c_str() : ""),
                isSyncRef ? "__SyncRow" : "__InstrumentRow",
                (primPer.rowName ? primPer.rowName->c_str() : ""));

        BaseSymbol* obj = stgcore::ObjectProcessor::GetReferencedObject(*primPer.patternSetup);
        if (!obj)
        {
            errStrm << buf << " Digital setup not found\n";
            return false;
        }

        ev_type type = obj->GetType();
        if (type != EV_PAT_SEQ && type != EV_PAT_SETUP)
        {
            errStrm << buf << " Invalid digital setup type\n";
            return false;
        }

        if (isSyncRef)
        {
            if (!ctest->SetSyncRefPrimaryPeriod(obj, primPer.rowName->c_str()))
            {
                errStrm << buf << " Invalid row\n";
                return false;
            }
        }
        else if (!ctest->SetInstrPrimaryPeriod(obj, primPer.rowName->c_str()))
        {
            errStrm << buf << " Invalid row\n";
            return false;
        }

        return true;
    }

    EVCT_ExecuteEntry* getEntry(const ProgramData::ConcurrentTestGroup_ExecutionPhase& execution, EVO_CTest* ctest, std::ostringstream& errStrm)
    {
        EVResource         KeyWord(EV_KEYWORD);
        EVCT_ExecuteEntry* entry = nullptr;

        std::string testgrpName = (execution.testGroup && execution.testGroup->name ? *execution.testGroup->name : "");

        EV_String execRef;
        execRef.sprintf("in %s entry, '%s.%s %d', of Concurrent Test %s",
                        "__Execution",
                        testgrpName.c_str(), execution.blockName->c_str(), *execution.phase, ctest->GetDisplayName());

        EV_String testAndExecRef;
        testAndExecRef.sprintf("Test %s %s", testgrpName.c_str(), execRef.getString());

        EV_String objAndExecRef;
        objAndExecRef.sprintf("Object %s %s", testgrpName.c_str(), execRef.getString());

        // I need to load this so that the test has all the info needed to make sure
        // it is a valid entry
        EVO_SharedFlowNode* symb = static_cast<EVO_SharedFlowNode*>(stgcore::ObjectProcessor::GetReferencedObject(*execution.testGroup));
        if (!symb)
            ; //error_msg.concatSprintf("Cannot find %s.\n", testAndExecRef.getString());
        else if (!symb->IsTestGroup())
            errStrm << objAndExecRef.getString() << ", is not a test group object.\n";
        else
        {
            int  sectionIndex = -1;
            int  testIndex    = -1;
            bool foundTest    = ctest->FindTest(symb, sectionIndex, testIndex);

            if (!foundTest)
                errStrm << testAndExecRef.getString() << ", is not in that Concurrent Test\n";
            else
            {
                // It's ok if we don't find the block - the index will be -1, and this will
                // result in a TEST_CONFLICT the first time CheckForTestConflict is run.
                // All the flags are set to dirty at load time, so it will be checked the first
                // time the test is run. But this also means we cannot verify the phase number,
                // so we need to be sure to do that if/when the block is re-resolved.
                EVO_Test* test       = static_cast<EVO_Test*>(symb->GetExecuteObj());
                int       blockIndex = (test ? test->FindBlock(execution.blockName->c_str()) : -1);
                if (blockIndex >= 0 && *execution.phase > test->NumPhases(blockIndex))
                    errStrm << testAndExecRef.getString() << ", does not have " << *execution.phase << " phases.\n";
                else
                    entry = new (BASE_SHMINFO) EVCT_ExecuteEntry(ctest, *symb, sectionIndex, testIndex,
                                                                 blockIndex, execution.blockName->c_str(), *execution.phase);
            }
        }

        return entry;
    }
}

// Register the GetConcurrentTestGroup function (which takes a ConcurrentTestGroup BaseSymbol object as input and
// outputs a ProgramData::ConcurrentTestGroup object) with the central dispatcher.
std::shared_ptr<ProgramData::ConcurrentTestGroup> GetConcurrentTestGroup(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerConcurrentTestGroup(EV_CTESTGROUP, GetConcurrentTestGroup);
}

// in aio_newflow.cxx
extern void LoadFlowNodeBasePre(const ProgramData::Field<ProgramData::FlowNode_Base>& base, EVO_SharedFlowNode* sharedFlowNode, bool loadPost);
extern void LoadFlowNodeBasePost(const ProgramData::Field<ProgramData::FlowNode_Base>& base, EVO_SharedFlowNode* sharedFlowNode);
extern void SaveFlowNodeBase(EVO_SharedFlowNode*, ProgramData::FlowNode_Base&);

void BaseSymbolLoadVisitor::visit(const ProgramData::ConcurrentTestGroup& programDataObject)
{
    if (object->GetType() != EV_CTESTGROUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    if (object->IsLoaded())
        return;

    UNO_CTestGroup* ctestgroup = static_cast<UNO_CTestGroup*>(object);
    ctestgroup->SetLoaded();
    LoadBaseSymbol(programDataObject, ctestgroup);

    LoadFlowNodeBasePre(programDataObject, ctestgroup, !programDataObject.exec);

    if (!programDataObject.exec)
        return;

    auto&      exec  = *programDataObject.exec;
    EVO_CTest* ctest = new (BASE_SHMINFO) EVO_CTest(ctestgroup);

    bool               error = false;
    std::ostringstream errStrm;
    errStrm << "ConcurrentTestGroup " << programDataObject.name << ":\n";

    if (programDataObject.sourceFile)
        ctest->PutAioLoadFromFile(programDataObject.sourceFile->c_str());

    if (exec.comment)
        ctest->PutComment(exec.comment->c_str());

    int idx = 0;
    for (auto&& entry : exec.entries)
    {
        if (entry)
        {
            BaseSymbol* symb = ObjectProcessor::GetReferencedObject(*entry);
            if (symb)
                ctest->PutSetupObject(EVT_ON_ENTRY, symb, idx);
            else
            {
                errStrm << "  Entry[" << idx << "] = " << (entry->name ? entry->name : "") << " is not found";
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
                ctest->PutSetupObject(EVT_ON_EXIT, symb, idx);
            else
            {
                errStrm << "  Exit[" << idx << "] = " << (exitobj->name ? exitobj->name : "") << " is not found";
                error = true;
            }
        }
        ++idx;
    }

    for (auto&& section : exec.sections)
    {
        int sectionIndex = ctest->AddSection(section->name->c_str());
        for (auto&& testgrp : section->testGroups)
        {
            if (testgrp && testgrp->name)
            {
                BaseSymbol* symb = ObjectProcessor::GetReferencedObject(*testgrp);
                if (symb)
                    ctest->AddTestToSection(sectionIndex, testgrp->name->c_str(), false);
            }
        }

        if (section->attribute)
            ctest->SetAttributes(sectionIndex, section->attribute->c_str());
    }

    ctest->UpdateTimingRows(); // create timing rows before setting Primary Period

    for (auto&& primPeriod : exec.digitalPrimaryPeriods)
        if (primPeriod && !loadDigitalPrimPeriod(*primPeriod, ctest, errStrm))
            error = true;

    for (auto&& primPeriod : exec.instrumentPrimaryPeriods)
        if (primPeriod && !loadPrimPeriod(*primPeriod, ctest, false, errStrm))
            error = true;

    for (auto&& primPeriod : exec.syncReferencePrimaryPeriods)
        if (primPeriod && !loadPrimPeriod(*primPeriod, ctest, true, errStrm))
            error = true;

    // AutoCompute handling needs to be done after the section load
    // since the ConfigActualBase depends on the test/Pseq in each
    // section.
    if (exec.autoBasePeriod)
        ctest->SetAutoComputeBase(true);

    if (exec.displayModePeriod)
        ctest->SetDisplayPeriod(true);

    // load the execute entries
    if (!exec.executions.empty())
    {
        for (auto&& execution : exec.executions)
        {
            EVCT_ExecuteEntry* entry = getEntry(*execution, ctest, errStrm);
            if (entry)
                ctest->AddExecuteEntry(entry);
            else
                error = true;
        }

        // tell the execute table to build the serial pointers
        ctest->CreateExecTableSerialLinks();

        // now tell the table to initialize the positional status flag for its entries
        ctest->GetExecuteEntries().ReinitializeStatusFlags();
    }

    // We need to set all the flags dirty so that we run all the conflict checkers
    // before the first execution. Then check for the conflicts that we can do in
    // non-runtime so the state comes up correct when the test is opened.
    ctest->SetStatusFlagsDirty();
    ctest->CheckForNonRuntimeConflicts(false);

    // load port expressions
    idx = 0;
    for (auto&& portExpr : exec.portExpressions)
    {
        if (portExpr)
        {
            Expr* cell = ctest->AllocPort(idx);
            LoadExpression(cell, *portExpr);
            cell->MakeInheritedValueLocal();
        }
        ++idx;
    }

    // load port actions
    idx = 0;
    for (auto&& portActon : exec.portActions)
    {
        if (portActon)
        {
            Expr* cell = ctest->AllocPortAction(idx);
            LoadExpression(cell, *portActon);
            cell->MakeInheritedValueLocal();
        }
        ++idx;
    }

    EVO_FlowNode* flownode = ctestgroup->GetFlowNode(0);
    flownode->PutExecuteObj(ctest);

    if (error)
        tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, errStrm.str().c_str());

    ctest->RecomputeBasePeriod();

    LoadFlowNodeBasePost(programDataObject, ctestgroup);
}

namespace {
    inline bool isEmpty(const char* str) { return (!str || !*str); }

    ProgramData::ConcurrentTestGroup_ClockType convertType(CTestDigitalRow::RowType type)
    {
        switch (type)
        {
        case CTestDigitalRow::Type_T0: return ProgramData::ConcurrentTestGroup_ClockType::T0;
        case CTestDigitalRow::Type_C0: return ProgramData::ConcurrentTestGroup_ClockType::C0;
        case CTestDigitalRow::Type_C1: return ProgramData::ConcurrentTestGroup_ClockType::C1;
        case CTestDigitalRow::Type_C2: return ProgramData::ConcurrentTestGroup_ClockType::C2;
        case CTestDigitalRow::Type_C3: return ProgramData::ConcurrentTestGroup_ClockType::C3;
        }
        return ProgramData::ConcurrentTestGroup_ClockType::T0;
    }

    void savePrimaryPeriods(const EVO_CTest* ctest, ProgramData::ConcurrentTestGroup_Exec& exec)
    {
        // Digital Primary Periods
        std::set<int> done;
        auto&         timingSupport = ctest->GetTimingSupport();
        int           num           = timingSupport.GetNumDigitalRows();
        for (int idx = 0; idx < num; ++idx)
        {
            CTestDigitalRow* row = timingSupport.GetDigitalRow(idx);
            if (!row || !row->GetPrimaryPeriod() || !row->GetPatSetup() || !row->GetPatSetup()->GetName() || done.find(idx) != done.end())
                continue;

            const char* waveformRef = row->GetWaveformRefName();
            if (isEmpty(waveformRef))
                continue;

            ProgramData::ConcurrentTestGroup_DigitalPrimaryPeriod primPer;

            ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(row->GetPatSetup());
            primPer.patternSetup             = static_cast<ProgramData::PatternSetup_Reference*>(&ref);
            primPer.waveformReference        = waveformRef;
            primPer.clockTypes.emplace_back(convertType(row->GetRowType()));

            // search for multiple clocks
            for (int idx2 = idx + 1; idx2 < num; ++idx2)
            {
                CTestDigitalRow* row2 = timingSupport.GetDigitalRow(idx2);
                if (row2 && row2->GetPrimaryPeriod() && row2->GetSectionIndex() == row->GetSectionIndex() && row2->GetPatSetup() == row->GetPatSetup() && row2->GetIndex() == row->GetIndex())
                {
                    done.insert(idx2); // add to the done array
                    primPer.clockTypes.emplace_back(convertType(row2->GetRowType()));
                }
            }

            exec.digitalPrimaryPeriods.emplace_back(primPer);
        }

        // Instrument Primary Periods
        num = timingSupport.GetNumInstrRows();
        for (int idx = 0; idx < num; ++idx)
        {
            CTestInstrRow* row = timingSupport.GetInstrRow(idx);
            if (row && row->GetPrimaryPeriod() && row->GetPatSetup())
            {
                const char* name = row->GetPatSetup()->GetName();
                const char* tag  = row->GetTag();
                if (!isEmpty(name) && !isEmpty(tag))
                {
                    ProgramData::ConcurrentTestGroup_PrimaryPeriod primPer;

                    ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(row->GetPatSetup());
                    primPer.patternSetup             = static_cast<ProgramData::PatternSetup_Reference*>(&ref);
                    primPer.rowName                  = tag;
                    exec.instrumentPrimaryPeriods.emplace_back(primPer);
                }
            }
        }

        // Sync Ref Primary Periods
        num = timingSupport.GetNumSyncRefRows();
        for (int idx = 0; idx < num; ++idx)
        {
            CTestSyncRefRow* row = timingSupport.GetSyncRefRow(idx);
            if (row && row->GetPrimaryPeriod() && row->GetPatSetup())
            {
                const char* name = row->GetPatSetup()->GetName();
                const char* sync = row->GetSyncName();
                if (!isEmpty(name) && !isEmpty(sync))
                {
                    ProgramData::ConcurrentTestGroup_PrimaryPeriod primPer;

                    ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(row->GetPatSetup());
                    primPer.patternSetup             = static_cast<ProgramData::PatternSetup_Reference*>(&ref);
                    primPer.rowName                  = sync;
                    exec.syncReferencePrimaryPeriods.emplace_back(primPer);
                }
            }
        }
    }


    void saveTestCommon(EVO_Test* test, ProgramData::ConcurrentTestGroup_Exec& exec)
    {
        const char* comment = test->GetComment();
        if (comment)
            exec.comment = comment;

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
            for (int idx = 0; idx < size; ++idx)
            {
                BaseSymbol* symbol = exits[idx].dref();
                if (symbol)
                    exec.exits.emplace_back(GetReferenceToBaseSymbol(symbol));
            }
        }

        auto& portExpr = test->GetPortExpr();
        int   start    = portExpr.GetMin();
        int   size     = portExpr.GetLen();
        for (int idx = start; idx < start + size; ++idx)
        {
            Expr* cellInner = portExpr.GetElement(idx);
            if (cellInner && !cellInner->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && cellInner->IsValueLocal())
                exec.portExpressions.emplace_back(GetExpression(cellInner));
        }

        auto& portAction = test->GetPortAction();
        start            = portAction.GetMin();
        size             = portAction.GetLen();
        for (int idx = start; idx < start + size; ++idx)
        {
            Expr* cellInner = portAction.GetElement(idx);
            if (cellInner && !cellInner->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && cellInner->IsValueLocal())
                exec.portActions.emplace_back(GetExpression(cellInner));
        }
    }
}

std::shared_ptr<ProgramData::ConcurrentTestGroup> GetConcurrentTestGroup(const BaseSymbol* object)
{
    tr_check_shm_sem_c                                CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::ConcurrentTestGroup> rval = std::shared_ptr<ProgramData::ConcurrentTestGroup>(new ProgramData::ConcurrentTestGroup());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_CTESTGROUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    UNO_CTestGroup* testgroup = static_cast<UNO_CTestGroup*>(const_cast<BaseSymbol*>(object));

    SaveFlowNodeBase(testgroup, *rval);

    EVO_CTest* ctest = testgroup->GetCTestGroupExecObj();
    if (!ctest)
        return rval;

    auto& exec = *rval->exec;

    // first, save the fields common to all test objects
    saveTestCommon(ctest, exec);

    // Save the test sections
    for (int section = 0; section < ctest->NumSections(); ++section)
    {
        ProgramData::ConcurrentTestGroup_Section sect;
        sect.name = ctest->GetSectionName(section);

        for (int test = 0; test < ctest->GetNumTestsInSection(section); ++test)
        {
            ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(ctest->GetTestGroupShared(section, test));
            sect.testGroups.emplace_back(static_cast<ProgramData::TestGroup_Reference*>(&ref));
        }

        const char* attr = ctest->GetAttributes(section);
        if (attr)
            sect.attribute = attr;

        exec.sections.emplace_back(sect);
    }

    if (ctest->GetDisplayPeriod())
        exec.displayModePeriod = true;

    // Save the primary period, or AutoComputeBase as appropriate
    if (ctest->HasPrimaryPeriod())
        savePrimaryPeriods(ctest, exec);
    else if (ctest->AutoComputeBase())
        exec.autoBasePeriod = true;

    // Save the execute data
    int numExecs = ctest->GetNumExecEntries();
    if (numExecs > 0)
    {
        exec.executions.resize(numExecs);
        auto& executeEntries = ctest->GetExecuteEntries();
        for (int execIndex = 0; execIndex < numExecs; ++execIndex)
        {
            const EVCT_ExecuteEntry* entry = executeEntries.GetEntry(execIndex);
            auto&                    phase = *exec.executions[execIndex];

            ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(entry->GetTestGroupShared());
            phase.testGroup                  = static_cast<ProgramData::TestGroup_Reference*>(&ref);
            if (entry->GetBlockName())
                phase.blockName = entry->GetBlockName();
            phase.phase = entry->GetPhaseNumber();
        }
    }

    return rval;
}

#ifdef LEGACY_ASCII
namespace {
    void addClkStr(std::ostringstream& strm, CTestDigitalRow::RowType type)
  {
    EVResource KeyWord(EV_KEYWORD);

    strm << " ";
        switch (type)
        {
      case CTestDigitalRow::Type_T0: strm << "__T0"; break;
      case CTestDigitalRow::Type_C0: strm << "__C0"; break;
      case CTestDigitalRow::Type_C1: strm << "__C1"; break;
      case CTestDigitalRow::Type_C2: strm << "__C2"; break;
      case CTestDigitalRow::Type_C3: strm << "__C3"; break;
    }
  }
}

bool EVA_CTestSection::Load(EVO_CTest* ctest, EV_String& error_msg)
{
  bool status = true;
  
  int sectionIndex = ctest->AddSection(name);
  
    for (int ii = 0; ii <= tests.get_last(); ii++)
    {
        if (tests[ii] && tests[ii]->IsValid())
        {
      tests[ii]->SetOperationFlag();        /*mark the object to be loaded */
      // I just want to load this so that the test has all the info needed for the
      // ctest to decide if it is valid - but I am just going to use the existing API
      // in EVA_CTest and pass in the test name
            BaseSymbol* sym = tests[ii]->GetObjAndLoad();
      if (sym)
        ctest->AddTestToSection(sectionIndex, tests[ii]->GetObjName(), false);
      //else {
      //  error_msg.concatSprintf("Cannot find Test Group %s referenced in Concurrent "
      //                          "Test Section %s\n", tests[ii]->GetObjName(), name);
      //  status = status && false;
      //}
    }
  }

    if (my_attribute)
        ctest->SetAttributes(sectionIndex, my_attribute);

  return status;
}

EVCT_ExecuteEntry* EVA_CTestExecuteEntry::GetEntry(EVO_CTest* ctest,
                                                   EV_String& error_msg)
{
    EVResource         KeyWord(EV_KEYWORD);
    EVCT_ExecuteEntry* entry = NULL;

  EV_String execRef;
  execRef.sprintf("in %s entry, '%s.%s %d', of Concurrent Test %s",
                  MAKE_KEYWORD(EVA_EXECUTION),
                  test.GetObjName(), blockName, phaseNum, ctest->GetDisplayName());
  
  EV_String testAndExecRef;
  testAndExecRef.sprintf("Test %s %s", test.GetObjName(), execRef.getString());

  EV_String objAndExecRef;
  objAndExecRef.sprintf("Object %s %s", test.GetObjName(), execRef.getString());

  // I need to load this so that the test has all the info needed to make sure
  // it is a valid entry
    EVO_SharedFlowNode* sym = (EVO_SharedFlowNode*)test.GetObjAndLoad();
  if (sym == NULL)
        ; //error_msg.concatSprintf("Cannot find %s.\n", testAndExecRef.getString());
  else if (!sym->IsTestGroup())
    error_msg.concatSprintf("%s, is not a test group object.\n", objAndExecRef.getString());
    else
    {
    int sectionIndex = -1;
    int testIndex = -1;
    bool foundTest = ctest->FindTest(sym, sectionIndex, testIndex);

    if (!foundTest)
      error_msg.concatSprintf("%s, is not in that Concurrent Test\n",
                              testAndExecRef.getString());
        else
        {
      // It's ok if we don't find the block - the index will be -1, and this will
      // result in a TEST_CONFLICT the first time CheckForTestConflict is run.
      // All the flags are set to dirty at load time, so it will be checked the first
      // time the test is run. But this also means we cannot verify the phase number,
      // so we need to be sure to do that if/when the block is re-resolved.
            EVO_Test* test       = (EVO_Test*)sym->GetExecuteObj();
      int blockIndex = (test ? test->FindBlock(blockName) : -1);
            if (blockIndex >= 0 && phaseNum > test->NumPhases(blockIndex))
            {
        error_msg.concatSprintf("%s, does not have %d phases.\n",
                                testAndExecRef.getString(), phaseNum);
      }
            else
            {
                entry = new (BASE_SHMINFO) EVCT_ExecuteEntry(ctest, *sym, sectionIndex, testIndex,
                                              blockIndex, blockName, phaseNum);
      }
    }
  }
    
  return entry;
  return 0;
}

bool EVA_CTestDigitalPrimPeriod::Load(EVO_CTest* ctest, EV_String& errorMsg)
{
    if (!digSetup.IsValid())
        return false;

    // build error message heading
    char               buf[512];
    std::ostringstream strm;
    EVResource         KeyWord(EV_KEYWORD);
    if (clkTypes & Clk_T0)
        strm << MAKE_KEYWORD(EVA_TS_T0) << " ";
    if (clkTypes & Clk_C0)
        strm << MAKE_KEYWORD(EVA_TS_C0) << " ";
    if (clkTypes & Clk_C1)
        strm << MAKE_KEYWORD(UNA_TS_C1) << " ";
    if (clkTypes & Clk_C2)
        strm << MAKE_KEYWORD(UNA_TS_C2) << " ";
    if (clkTypes & Clk_C3)
        strm << MAKE_KEYWORD(UNA_TS_C3) << " ";
  snprintf(buf, 512, "PrimaryPeriod = %s, %s: %s",
           EV_NS(digSetup.GetObjName()), waveformRef, strm.str().c_str());

  digSetup.SetOperationFlag(); // mark the object to be loaded
    BaseSymbol* obj = digSetup.GetObjAndLoad();
    if (!obj || obj->GetType() != EV_PAT_SETUP)
    {
    errorMsg.concatSprintf("%s PatternSetup not found\n", buf);
    return false;
  }

    if ((clkTypes & Clk_T0) && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_T0) || (clkTypes & Clk_C0) && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_C0) || (clkTypes & Clk_C1) && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_C1) || (clkTypes & Clk_C2) && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_C2) || (clkTypes & Clk_C3) && !ctest->SetDigitalPrimaryPeriod(obj, waveformRef, CTestDigitalRow::Type_C3))
    {
    errorMsg.concatSprintf("%s Invalid WaveformRef\n", buf);
    return false;
  }

  return true;
}


bool EVA_CTestPrimPeriod::Load(EVO_CTest* ctest, bool isSyncRef, EV_String& errorMsg)
{
  if (!digSetup.IsValid())
    return false;

  // build error message heading
  EVResource KeyWord(EV_KEYWORD);
  char buf[512];
  sprintf(buf, "PrimaryPeriod = %s %s %s :", EV_NS(digSetup.GetObjName()),
          isSyncRef ? MAKE_KEYWORD(EVA_EV_SYNC_ROW) : MAKE_KEYWORD(EVA_EV_INSTR_ROW),
          row ? row : "");

  digSetup.SetOperationFlag(); // mark the object to be loaded
    BaseSymbol* obj = digSetup.GetObjAndLoad();
    if (!obj)
    {
    errorMsg.concatSprintf("%s Digital setup not found\n", buf);
    return false;
  }

  ev_type type = obj->GetType();
    if (type != EV_PAT_SEQ && type != EV_PAT_SETUP)
    {
    errorMsg.concatSprintf("%s Invalid digital setup type\n", buf);
    return false;
  }

    if (isSyncRef)
    {
        if (!ctest->SetSyncRefPrimaryPeriod(obj, row))
        {
            errorMsg.concatSprintf("%s Invalid row\n", buf);
            return false;
        }
    }
    else if (!ctest->SetInstrPrimaryPeriod(obj, row))
    {
        errorMsg.concatSprintf("%s Invalid row\n", buf);
        return false;
    }

    return true;
}

//------------------------------------------------------------------------------
boolean EVA_CTest::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);
    if (GetShmAddr())
        return TRUE; // Already loaded

  EVO_CTest* ctest_ptr = NULL;
    if (GetName())
    {
    // when it gets here ctest may or may not have a name
    // if anonymous get the object from test group i.e. flow node
        EVO_CTest* an_obj = (EVO_CTest*)TR_FindSymbol(GetName(), GetObjType());
        if (!an_obj)
            an_obj = TR_FindTestGroupCTest(GetName());
        if (an_obj == NULL)
            return FALSE;
    
    boolean request = FALSE;
    boolean overlay = FALSE;
    InternalObjectValue* iov = ObjectProcess::RequestOverlay(an_obj, request,
                                                             overlay);
        if (request && overlay)
        {
      an_obj->Destruct(TRUE);
            an_obj = new (BASE_SHMINFO) EVO_CTest(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
        }

        if (iov)
            delete iov;
    an_obj->ResetOverlay();
    
        if (an_obj->IsLoaded())
            return TRUE;
    an_obj->SetLoaded();
    
        if (request && !overlay)
            return TRUE;
    ctest_ptr = an_obj;
  }
  else
        ctest_ptr = new (BASE_SHMINFO) EVO_CTest(sharedFlowNode);

  EV_ASSERT2(ctest_ptr, "Unable to create %s, %s", ev_GetAsciiTypeStr(GetObjType()),
             EV_NS(GetName()));
  SetShmAddr(ctest_ptr);

    if (GetAioPath())
        ctest_ptr->PutAioPathName(GetAioPath());
    if (GetAioFile())
        ctest_ptr->PutAioFileName(GetAioFile());

  CodedString buf;
  if (GetComment())
    ctest_ptr->PutComment(buf.GetDecodeString(GetComment()));


  if (GetFlavorFilter())
    ctest_ptr->PutFlavorFilter(GetFlavorFilter());

  ctest_ptr->SetUserPrivacy(GetPrivacy());
    
  boolean success = true;
  bool load_status = true;

  EV_String error_msg;
  error_msg.sprintf("ConcurrentTestGroup %s:\n", EV_NS(ctest_ptr->GetDisplayName()));

    for (int kk = 0; kk <= entryObj.get_last(); kk++)
    {
        if (entryObj[kk] && entryObj[kk]->IsValid())
        {
      entryObj[kk]->SetOperationFlag();        /*mark the object to be loaded */
            BaseSymbol* sym = entryObj[kk]->GetObjAndLoad();
      if (sym)
                load_status = (bool)ctest_ptr->PutSetupObject(EVT_ON_ENTRY, sym, kk) && load_status;
            else
            {
        error_msg.concatSprintf("Entry[%d] = %s is not found\n", kk,
                                EV_NS(entryObj[kk]->GetObjName()));
        success = false;
      }
    }
  }
  
    for (int ex = 0; ex <= exitObj.get_last(); ex++)
    {
        if (exitObj[ex] && exitObj[ex]->IsValid())
        {
      exitObj[ex]->SetOperationFlag();        /*mark the object to be loaded */
            BaseSymbol* sym = exitObj[ex]->GetObjAndLoad();
      if (sym)
                load_status = (bool)ctest_ptr->PutSetupObject(EVT_ON_EXIT, sym, ex) && load_status;
            else
            {
        error_msg.concatSprintf("Exit[%d] = %s is not found\n", ex,
                                EV_NS(exitObj[ex]->GetObjName()));
        success = false;
      }
    }
  }
  
  for (int ii = 0; ii <= sections.get_last(); ii++)
    success = sections[ii]->Load(ctest_ptr, error_msg)  && success;

  ctest_ptr->UpdateTimingRows(); // create timing rows before setting Primary Period

  int num = digPrimPeriods.get_last() + 1;
    for (int idx = 0; idx <= num; ++idx)
    {
        EVA_CTestDigitalPrimPeriod* prim = digPrimPeriods[idx];
    if (prim && !prim->Load(ctest_ptr, error_msg))
      success = false;
  }

  num = instrPrimPeriods.get_last() + 1;
    for (int idx = 0; idx <= num; ++idx)
    {
        EVA_CTestPrimPeriod* prim = instrPrimPeriods[idx];
    if (prim && !prim->Load(ctest_ptr, false, error_msg))
      success = false;
  }

  num = syncRefPrimPeriods.get_last() + 1;
    for (int idx = 0; idx <= num; ++idx)
    {
        EVA_CTestPrimPeriod* prim = syncRefPrimPeriods[idx];
    if (prim && !prim->Load(ctest_ptr, true, error_msg))
      success = false;
  }

  // this load flag that says whether or not to treat out-of-sync as an error that
  // prohibits execution is no longer relevant in the Unison implementation where
  // out-of-sync is always an error -- let it load in but ignore it
  //ctest_ptr->SetOutOfSyncIsError(resyncIsErr);
  
  // AutoCompute handling needs to be done after the section load
  // since the ConfigActualBase depends on the test/Pseq in each
  // section.
    if (autoBasePer)
    {
    ctest_ptr->SetAutoComputeBase(true);
  }

  if (displayModePeriod)
    ctest_ptr->SetDisplayPeriod(true);

  // load the execute entries
  int numExecEntries = executeEntries.get_last() + 1;
    if (numExecEntries > 0)
    {
        for (int kk = 0; kk < numExecEntries; kk++)
        {
            EVCT_ExecuteEntry* entry = executeEntries[kk]->GetEntry(ctest_ptr, error_msg);
      if (entry)
        ctest_ptr->AddExecuteEntry(entry);
      else
        success = false;
    }

    // tell the execute table to build the serial pointers
    ctest_ptr->CreateExecTableSerialLinks();

    // now tell the table to initialize the positional status flag for its entries
    ctest_ptr->executeEntries.ReinitializeStatusFlags();
  }

  // We need to set all the flags dirty so that we run all the conflict checkers
  // before the first execution. Then check for the conflicts that we can do in
  // non-runtime so the state comes up correct when the test is opened.
  ctest_ptr->SetStatusFlagsDirty();
  ctest_ptr->CheckForNonRuntimeConflicts(false);

  int pp = 0;
  for (pp = 0; pp <= portExpr.get_last(); pp++)
        if (portExpr[pp] != NULL)
        {
            Expr* cell = ctest_ptr->AllocPort(pp);
      portExpr[pp]->Load(cell);
    }

  for (pp = 0; pp <= portAction.get_last(); pp++)
        if (portAction[pp] != NULL)
        {
            Expr* cell = ctest_ptr->AllocPortAction(pp);
      portAction[pp]->Load(cell);
    }
  
  if (!success) 
    tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR",
                     0, __FILE__, __LINE__, error_msg.getString());
  ctest_ptr->RecomputeBasePeriod();
  return load_status;
  return true;
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void EVO_CTest::Save__vtl(FILE* file, int indent)
{
  Region_Timer rt("EVO_CTest::Save__vtl", __FILE__, __LINE__, 0);

  // CreateEnVisionObject put this in 
  if (file == NULL  &&  Status_NeedSave() == FALSE)
    return;

  EVResource KeyWord(EV_KEYWORD);

    const char* name = GetName();
    if (name)
        fprintf(file, "%s %s {\n", ev_GetAsciiTypeStr(GetType()), name);
    else
        fprintf(file, "%s {\n", ev_GetAsciiTypeStr(GetType()));

    // first, save the fields common to all test objects
    EVO_Test::Save__vtl(file, indent + 1);

    // Save the test sections
    for (int section = 0; section < NumSections(); section++)
    {
        fprintf(file, "%s%s %s { \n", Indent(indent + 1), MAKE_KEYWORD(EVA_SECTION),
            GetSectionName(section));
    for (int test = 0; test < GetNumTestsInSection(section); test++)
            fprintf(file, "%s%s = %s;\n", Indent(indent + 2), ev_GetAsciiTypeStr(EV_TESTGROUP),
              GetTestName(section, test));

    const char* attr = GetAttributes(section);
    if (attr != NULL)
            fprintf(file, "%s%s = \"%s\";\n", Indent(indent + 2), MAKE_KEYWORD(EVA_ATTRIBUTE), attr);
        fprintf(file, "%s} \n", Indent(indent + 1));
  }

  if (displayPeriod)
        fprintf(file, "%s%s = %s;\n", Indent(indent + 1), MAKE_KEYWORD(EVA_DISPLAY_PERIOD),
            MAKE_BOOL_STR(true));
  
  // Save the primary period, or AutoComputeBase as appropriate
  if (HasPrimaryPeriod())
        SavePrimaryPeriods(file, Indent(indent + 1));
  else if (autoComputeBase)
        fprintf(file, "%s%s = %s;\n", Indent(indent + 1),
            MAKE_KEYWORD(EVA_AUTO_BASE_PERIOD), MAKE_BOOL_STR(true));

  // Save the execute data
    if (GetNumExecEntries() > 0)
    {
        fprintf(file, "%s%s { \n", Indent(indent + 1), MAKE_KEYWORD(EVA_EXECUTION));
        for (int execIndex = 0; execIndex < GetNumExecEntries(); execIndex++)
        {
            const EVCT_ExecuteEntry* entry = executeEntries.GetEntry(execIndex);
            fprintf(file, "%s%s = %s %d;\n", Indent(indent + 2), MAKE_KEYWORD(EVA_PM_PHASE),
              entry->GetName(), entry->GetPhaseNumber());
    }
        fprintf(file, "%s}\n", Indent(indent + 1));
  }
  
  fprintf(file, "%s}\n", Indent(indent));
}

//------------------------------------------------------------------------------
void EVO_CTest::SavePrimaryPeriods(FILE* file, const char* indent) const
{
  EVResource KeyWord(EV_KEYWORD);

  // Digital Primary Periods
  std::set<int> done;
  int num = timingSupport.GetNumDigitalRows();
    for (int idx = 0; idx < num; ++idx)
    {
        CTestDigitalRow* row = timingSupport.GetDigitalRow(idx);
        if (!row || !row->GetPrimaryPeriod() || !row->GetPatSetup() || !row->GetPatSetup()->GetName() || done.find(idx) != done.end())
            continue;

        const char* waveformRef = row->GetWaveformRefName();
    if (isEmpty(waveformRef))
      continue;

    std::ostringstream strm;
    addClkStr(strm, row->GetRowType());

    // search for multiple clocks
        for (int idx2 = idx + 1; idx2 < num; ++idx2)
        {
            CTestDigitalRow* row2 = timingSupport.GetDigitalRow(idx2);
            if (row2 && row2->GetPrimaryPeriod() && row2->GetSectionIndex() == row->GetSectionIndex() && row2->GetPatSetup() == row->GetPatSetup() && row2->GetIndex() == row->GetIndex())
            {
        done.insert(idx2); // add to the done array
        addClkStr(strm, row2->GetRowType());
      }
    }

    fprintf(file, "%s%s = %s, %s%s;\n", indent, MAKE_KEYWORD(EVA_PRIMARY_PERIOD),
                  row->GetPatSetup()->GetName(), waveformRef, strm.str().c_str());
  }

  // Instrument Primary Periods
  num = timingSupport.GetNumInstrRows();
    for (int idx = 0; idx < num; ++idx)
    {
        CTestInstrRow* row = timingSupport.GetInstrRow(idx);
        if (row && row->GetPrimaryPeriod() && row->GetPatSetup())
        {
            const char* name = row->GetPatSetup()->GetName();
            const char* tag  = row->GetTag();
      if (!isEmpty(name) && !isEmpty(tag))
        fprintf(file, "%s%s = %s, %s %s;\n", indent, MAKE_KEYWORD(EVA_PRIMARY_PERIOD),
                      name, MAKE_KEYWORD(EVA_EV_INSTR_ROW), tag);
    }
  }

  // Sync Ref Primary Periods
  num = timingSupport.GetNumSyncRefRows();
    for (int idx = 0; idx < num; ++idx)
    {
        CTestSyncRefRow* row = timingSupport.GetSyncRefRow(idx);
        if (row && row->GetPrimaryPeriod() && row->GetPatSetup())
        {
            const char* name = row->GetPatSetup()->GetName();
            const char* sync = row->GetSyncName();
      if (!isEmpty(name) && !isEmpty(sync))
        fprintf(file, "%s%s = %s, %s %s;\n", indent, MAKE_KEYWORD(EVA_PRIMARY_PERIOD),
                      name, MAKE_KEYWORD(EVA_EV_SYNC_ROW), sync);
    }
  }
}
#endif
