//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
#include <UTL_UTest.h>
#include <UTL_TMBaseExec.h>
#include <UTL_BaseMid.h>
#include <RunTimeData.hxx>
#include <contextStack.hxx>
#include <UtlDatalogMethod.h>
#include <Profiler/Region_Timer.hxx>
#if PHASE_EXEC_LIB
#include "TMFamily.h"
#include <etic/EVe_Sites.hxx>
#include <RestoreActiveSites.h>
#include <UNO_TestGroup.hxx>
#include <utl_LimitStruct.h>
#include <UTL_LimitTable.h>
#include <UTL_ModelInterface.h>
#include "include/ExternalVarSupport.h"
#include "valgrind/callgrind.h"
#include "WriteDebugLog.h"
#endif

namespace
{
    bool do_callgrind = getenv("DO_CALLGRIND_TEST_EXEC");
}
// NOTE: I only need TM_RESULT, but I can't include GlobalEnums.h by itself because
// it creates EnumS typedefs for everything.  Since Mark is immovable on this include 
// file topic, I will unfortunately have to include the Unison world.

#undef TC

#include <vector>

using namespace std;

/////////////////////////////////////////////////////////////////////////////////
//
//                     Static helper functions
//

#ifdef PHASE_EXEC_LIB

using namespace stgcore;
namespace {
    void WriteBlockDebugLog(UUT_Block const& blockObject)
    {
        std::stringstream strm;
        strm << "TestGroup: " << "\"" << blockObject.GetParent()->GetDisplayName() << "\", ";
        strm << "Block: " << "\"" << blockObject.GetTitle() << "\", ";
        strm << "Execute: " << "\"" << blockObject.GetExecObjectName() << "\"";
        if (DebugLog::WriteDebugLog(strm.str(), DebugLog::IndentionLevel::Indent0) == false)
            UTL_ReportWarning("Failed to write to Debug IO Stream");
    }

    void WriteGroupSectionDebugLog(std::string const& message)
    {
        if (DebugLog::WriteDebugLog(message, DebugLog::IndentionLevel::Indent1) == false)
            UTL_ReportWarning("Failed to write to Debug IO Stream");
    }

#ifdef UNUSED_CODE
    std::string GetBlockResultsProcessingRowResultString(UUT_ResultsProcessing* resultsProcessing)
    {
        std::stringstream strm;
        Expr* resultExprValue = resultsProcessing->GetReturnValue();
        if (!resultExprValue)
            strm << "Result Error";
        else
            strm << "Result: " << resultExprValue->GetOutputRefDisplayString() << " (" << resultExprValue->DisplayCell(ev_ExprDisplayMode::ev_ShowExpr) << ")";
        return strm.str();
    }
#endif

    std::string GetBlockResultsProcessingRowParamsString(UUT_ResultsProcessing* resultsProcessing)
    {
        std::stringstream strm;
        auto numParams = resultsProcessing->GetNumParams();
        for (int ii = 0; ii < numParams; ++ii)
        {
            Expr* expr = resultsProcessing->GetParam(ii);
            if (expr == nullptr)
            {
                strm << "Invalid parameter at index: " << std::to_string(ii) << "\n";
                continue;
            }

            // Param Name
            const char* paramName = resultsProcessing->GetParamName(ii);
            strm << (paramName ? paramName : "Invalid Parameter: ");

            // Param value
            UTL::BasicVar basicVar;
            const char* paramValue = nullptr;
            // If expr is an output ref expression, get UTL::BasicVar text
            // Else, just get from expr directly
            if (IsExprReferenceType(*expr) && ExprToBasicVar(*expr, basicVar) == true)
                paramValue = basicVar.GetText();
            else
                paramValue = expr->DisplayCell(ev_ShowValue);

            strm << ": " << (paramValue != nullptr ? paramValue : "(Unassigned)") << "\n";
        }
        return strm.str();
    }

    void WriteBlockResultsProcessingRow(UUT_ResultsProcessing* resultsProcessing, UTL::EnumM<UTL::TM_RESULT> const& rpResult)
    {
        std::stringstream strm;
        strm << resultsProcessing->GetTag() << ": Executed Result Row UTL_Function \"" << resultsProcessing->GetFunctionName()  << "\"";
        if (DebugLog::WriteDebugLog(strm.str(), DebugLog::IndentionLevel::Indent2) == false)
        {
            UTL_ReportWarning("Failed to write to Debug IO Stream");
            return;
        }

        // Result
        std::string resultsProcessingResult = "Result: ";
        resultsProcessingResult += (rpResult.GetText() != nullptr ? std::string(rpResult.GetText()) : std::string("Invalid Return"));
        if (DebugLog::WriteDebugLog(resultsProcessingResult, DebugLog::IndentionLevel::Indent3) == false)
        {
            UTL_ReportWarning("Failed to write to Debug IO Stream");
            return;
        }

        // Params
        if (DebugLog::WriteDebugLog("Params:", DebugLog::IndentionLevel::Indent3) == false)
        {
            UTL_ReportWarning("Failed to write to Debug IO Stream");
            return;
        }
        std::string resultsProcessingParams = GetBlockResultsProcessingRowParamsString(resultsProcessing);
        if (DebugLog::WriteDebugLog(resultsProcessingParams, DebugLog::IndentionLevel::Indent4) == false)
        {
            UTL_ReportWarning("Failed to write to Debug IO Stream");
            return;
        }
    }

    void WriteBlockResultsProcessingSkippedLog(UUT_ResultsProcessing* resultsProcessing)
    {
        std::stringstream strm;
        strm << resultsProcessing->GetTag() << ": Skipping Result Row UTL_Function call \"" << resultsProcessing->GetFunctionName()  << "\"";
        if (DebugLog::WriteDebugLog(strm.str(), DebugLog::IndentionLevel::Indent2) == false)
            UTL_ReportWarning("Failed to write to Debug IO Stream");
    }
}
extern void EV_BreakPoint (const char *name);

class InitializeBreakpointFunctionInstantiator
{
public:
    InitializeBreakpointFunctionInstantiator()
    {
        UUT_Block::InitializeBreakpointFunction(EV_BreakPoint);
    }
    ~InitializeBreakpointFunctionInstantiator() {}
} initializeBreakpointFunctionInstantiator;

// This one is to encapsulate "reset" functionality
// that will be changing when it is refactored (I think sometime in Unison).
static bool TestProgIsInRunMode()
{
  return (tr_sp->reset_flag == EVs_RUN_MODE);
}


static void SetActiveSites(const ev_SiteInfo &sites)
{
  // This is a legacy Etic but it has been updated properly for Unison.
  //
  // However, it does communicate with the TPA and that means that if I want to be
  // able to execute tests and blocks from my unit tests I need to not call this in
  // that context. Once the TPA removal is complete, and its functionality if folded
  // into utlrt, then this check can be removed.
  extern bool LtxUnitTestProgram;
  if (LtxUnitTestProgram) return;

  set_active_sites(sites);
}
#endif // PHASE_EXEC_LIB

#ifdef PHASE_EXEC_LIB
static int findClosingBrace(const string &str, size_t pos)
{
  size_t end  = pos;
  int open = 0;
  while (1) {
    end = str.find_first_of("{}", end + 1);
    if (end == string::npos)
      return -1;

    if (str[end] == '{') ++open;
    else                 --open; // '}'

    if (open == 0) // found closing brace
      return end;
  }
  return -1;
}

static bool GetNextBlockStr(string &blkStr, const string &syntax,
                            int &curPos, ostringstream &strm)
{
  // search the start of block
  size_t pos = syntax.find("__Block", curPos);
  if (pos == string::npos)
    return false;

  // find block's closing brace
  int end = findClosingBrace(syntax, pos);
  if (end < 0)
    return false;

  // copy characters before the block if any
  if (curPos < pos)
    strm << syntax.substr(curPos, pos - curPos);

  curPos = end + 1;
  blkStr = syntax.substr(pos, end - pos + 1);
  return true;
}

static void SearchUTests(const string &syntax, vector<string> &nameArr,
                         vector<int> &startArr, vector<int> &lenArr)
{
  const char *testGrp = "__TestGroup";
  int grpLen = strlen(testGrp) + 1;
  int grpEnd = 0;
  while (1) {
    size_t pos = syntax.find(testGrp, grpEnd);
    if (pos == string::npos)
      return;

    size_t start = syntax.find("{", pos + grpLen);
    if (start == string::npos)
      return;

    // find the test group name
    string name = syntax.substr(pos + grpLen, start - 1);
    while (1) {
      size_t space = name.find_first_of(" \t\n\r");
      if (space == string::npos)
        break;
      name.erase(space);
    }
    if (name.empty())
      return;

    // find the closing brace of the test group
    pos    = start + 1;
    grpEnd = findClosingBrace(syntax, start - 1);
    if (grpEnd < 0)
      return;

    // search __Exec = __Test { ... }

    pos = syntax.find("__Exec", pos);
    if (pos == string::npos)
      continue;

    pos = syntax.find("=", pos);
    if (pos == string::npos)
      continue;

    pos = syntax.find("__Test", pos);
    if (pos == string::npos)
      continue;

    size_t testStart = syntax.find("{", pos + 1);
    if (testStart == string::npos)
      continue;

    int testEnd = findClosingBrace(syntax, testStart - 1);
    if (testEnd > 0) { // found
      nameArr.push_back(name);
      startArr.push_back(testStart);
      lenArr.push_back(testEnd - testStart + 1);
    }
  }
}

static Expr *FindInheritAnc(Expr *expr)
{
  Expr *from = const_cast<Expr *>(expr->GetInheritsFrom());
  if (from) {
    if (from->IsInherited())
      return FindInheritAnc(from);
    return from;
  }

  return expr;
}
#endif


// TODO when ETests are translated: 
// This is the logic that ETest used in its Execute function for cumulating the
// overall test result from the block results.
//    int blockResult = result->GetIntValue(site);
//    int orderedResult = OrderedResult(blockResult);
//    if (orderedResult > OrderedResult(cumulativeBlockResult[site]))
//      cumulativeBlockResult[site] = blockResult;
// See the OrderedResult below, the result of which is to make the failure with the
// largest value win. But the behavior of legacy C++Tests is that the first failure
// wins, and that is what Gary and Ian want the unison behavior to be. But when we
// get to the point of translating legacy ETests, we need to create a GlobalResult
// expression into the translated ETests that mimics its legacy behavior. 
// I'm leaving this here for reference so that hopefully we don't forget to do that.
//
/*
const int FAILING_RESULT_MIN = 100;
const int FAILING_RESULT_MAX = 0x7fffffff;
inline bool FAILING_RESULT(int val)
{
  return val >= FAILING_RESULT_MIN;
}

static int OrderedResult(int val)
{
  switch ( (UTL::TM_RESULT)val ) {
    case UTL::TM_NOTEST :   return 0;     // return 0 so any result replaces it
    case UTL::TM_PASS :      return 1;
    case TR_NO_INT : return FAILING_RESULT_MAX;
  }

  int result = FAILING_RESULT_MIN + val;
  return FAILING_RESULT(result) ? result : FAILING_RESULT_MAX;
}
*/

inline bool FAILING_RESULT(int val)
{
  bool failed = true;
  switch  ( (UTL::TM_RESULT)val ) {
    case UTL::TM_NOTEST :
    case UTL::TM_PASS :
      failed = false;
  }
  return failed;
}


/////////////////////////////////////////////////////////////////////////////////
//
//        UUT_Block Execution Support Functions
//
/////////////////////////////////////////////////////////////////////////////////
bool UUT_Block::ExecInitialize(const ev_SiteInfo &sites, bool force)
{
  bool initStatus = false;

#ifdef PHASE_EXEC_LIB
  UTL_TMBaseExec *exec = execObject.dref();
  if (execObject.IsNull())
    return true;

  // 2/15/2013, SPR145506 -- to unload output params when ParamCheck or Initialize
  // are called from the tool.  While working on this SPR I discovered that way back
  // in Feb 2011, in SPR133184, I added the sites argument and this if statement
  // below but neglected to check the force argument. Hence I broke running
  // Initialize from the menu in TestTool. Fixed now.
  if (!force && (!exec->NeedsInitialized(blockNumber) || sites.NumberOfSites() <= 0))
    return true;

  // This code should not set result or value of the block.
  // See notes about this in UTL_UTest::ExecParamCheck.
  initStatus = exec->ExecInitialize(blockNumber, force);

#endif

  return initStatus;
}

static const int negative_minorid_step_min = 100;
static const int positive_minorid_step_min = 10;

static int GetNextIncrement(int step, bool is_negative)
{
  if (is_negative && (step < negative_minorid_step_min)) {
    int rem = negative_minorid_step_min % step;
    int ret = (rem == 0) ? negative_minorid_step_min : negative_minorid_step_min + (step - rem);
    return ret;
  }
  return step;
}

// this code iterates all the params of all the blocks in the test looking for params 
// with the "needs-minor-id-init" attribute set that have a value
int UTL_UTest::FindAvailableMinorId()
{
  int newId = 0;
  int numBlocks = GetNumBlocks(false);
  vector<int> assigned_ids;
  //bool has_negative_ids = false;
  for (int b = 0; b < numBlocks; b++) {
    // see if we have any parameters with the "needs-minor-id-init" attribute set
    UUT_Block *block = blocks[b].dref();
    UTL_BaseMid *mid = block->GetExecObject();
    if (mid  &&  mid->SomeParamNeedsMinorIdInit()) {
      int numArgs = block->GetNumArgs();
      for (int i = 0; i < numArgs; i++) {
        if (mid->ParamNeedsMinorIdInit(i)) {
          // make sure the param is not an array-of -- not supporting this attribute
          // on those yet, and get its value
          if (block->ArgIsExpr(i)) {
            Expr *expr = block->GetArg(i);

            // I know this is an integer because the attribute is not accepted otherwise
            int exprVal = expr->GetIntValue();
            if (exprVal != TR_NO_INT) {
              assigned_ids.push_back(exprVal);
              /*if (exprVal < 0)
                has_negative_ids = true;*/
            }
          }
        }
      }
    }
  }
  if (assigned_ids.size() > 1) {
    int min = 0x7FFFFFFF;
    int max = 0;
    int max_index = -1;
		// figure out the order of the id assignments
    vector<int> orders(assigned_ids.size(), 0);
    int i1 = 0;
    for (i1 = 0; i1 < assigned_ids.size(); i1++) {
      int id1 = assigned_ids[i1];
      if (id1 < 0)
        id1 = ~id1;
      if (id1 < min)
        min = id1;
      if (id1 > max) {
        max = id1;
	max_index = i1;
      }
      for (int i2 = i1 + 1; i2 < assigned_ids.size(); i2++) {
        if (i1 != i2) {
          int id2 = assigned_ids[i2];
          if (id2 < 0)
            id2 = ~id2;
          if (id1 > id2)
            orders[i1]++;
          else
            orders[i2]++;
        }
      }
    }
    vector<int> order_index(assigned_ids.size(), 0);
    for (i1 = 0; i1 < order_index.size(); i1++)
      order_index[orders[i1]] = i1;
		// figure out the spacing
    vector<int> spacing(assigned_ids.size(), 0);
    int space_min = 0x7FFFFFFF;
    int space_max = 0;
    int max_space_index = 0;
    int lastid = 0;
    for (i1 = 0; i1 < order_index.size(); i1++) {
      int order = order_index[i1];
      if ((order >= 0) && (order < assigned_ids.size())) {
        int idnext = assigned_ids[order];
        if (idnext < 0)
          idnext = ~idnext;
        if (i1 > 0) {
          int space = idnext - lastid;
          spacing[i1] = space;
          if ((space > 0) && (space < space_min))
            space_min = space;
          if (space > space_max) {
            space_max = space;
            max_space_index = order_index[i1 - 1];
	  }
        }
        lastid = idnext;
      }
    }
		// find a safe value
    bool max_negative = ((max_index >= 0) && (max_index < assigned_ids.size()) && (assigned_ids[max_index] < 0)) ? true : false;
    if (space_min < 0x7FFFFFFF) { 			// they have some spacing
      if (space_max == space_min)			// they've got something uniform going
        newId = max + GetNextIncrement(space_max, max_negative);
      else if ((space_max % space_min) == 0)		// they are multiples of the same LSB, use space min
        newId = max + GetNextIncrement(space_min, max_negative);
      else if (space_max <= positive_minorid_step_min) 			// add positive_minorid_step_min to the largest and get out
        newId = max + GetNextIncrement(positive_minorid_step_min, max_negative);
      else if (space_max > (space_min * 10)) {		// decade difference in range, numbers all over
        if (max_space_index < assigned_ids.size()) {
          newId = assigned_ids[max_space_index];
          if (newId < 0)
            newId = ~newId + ((space_min > negative_minorid_step_min) ? space_min : negative_minorid_step_min);
          else
            newId = newId + ((space_min > positive_minorid_step_min) ? space_min : positive_minorid_step_min);
        }
      }
      else
          newId = max + GetNextIncrement((space_min >= positive_minorid_step_min) ? space_min : space_max, max_negative);       // everything is grouped, follow along
    }
    else
      newId = max + GetNextIncrement(positive_minorid_step_min, max_negative);		// multiple same IDs so add positive_minorid_step_min and get out
  }
  else if (assigned_ids.size() > 0) {
    int first_id = assigned_ids[0];
    if (first_id < 0)
      newId = ~first_id + negative_minorid_step_min;
    else
      newId = first_id + positive_minorid_step_min;
  }
  return newId;
}



bool UUT_Block::ExecParamCheck(const ev_SiteInfo &sites, bool force, 
                               bool isBeingCalledFromTool)
{
  bool paramCheckStatus = false;

#ifdef PHASE_EXEC_LIB
  UTL_TMBaseExec *exec = execObject.dref();
  if (execObject.IsNull())
    return true;

  // 2/15/2013, SPR145506 -- to unload output params when ParamCheck or Initialize
  // are called from the tool.  While working on this SPR I discovered that way back
  // in Feb 2011, in SPR133184, I added the sites argument and this if statement
  // below but neglected to check the force argument. Hence I broke running
  // ParamCheck from the menu in TestTool. Fixed now.
  //
  // Also, note that I think that force and isBeingCalledFromTool are redundant. They
  // were added for different reasons, but I am pretty sure that this function is
  // always called with either both false or both true. I don't want to risk
  // collapsing them though in this SPR. 
  if (!force  &&  !isBeingCalledFromTool)
  {
      if (sites.NumberOfSites() <= 0)
         return true;

      // this should be run after checking 'sites' because it could cause unwanted side effects if executed when 'sites' is empty
      if (!exec->NeedsParamCheck(blockNumber))
         return true;
  }

  // clear ParamCheck failure
  if (failParamIndex >= 0) {
    failParamIndex = -1; // clear index
    failParamIndexRow = -1;
    if (HasCellMatrix()) // recreate cell matrix to clear PARAM_CHECK_FAILED
      ReCreateCellMatrix();
  }

  paramCheckStatus = exec->ExecParamCheck(blockNumber, force, isBeingCalledFromTool);

  // force == false means that we did not come from the tool and we should save
  // the results of a failing param check.
  if (!force && !paramCheckStatus)
    exec->JamResult(GetResultExpr(), EV_CURTP->GetEnabledSites());

  // Make sure all rows have a tag name
  if (GetIsSureTest() && GetNumArgs() > 0 && ArgIsArray(0))
  {
    int arrayLength = GetArgArrayLen(0);
    for (int arrayIndex = 0; arrayIndex < arrayLength; ++arrayIndex)
    {
        const char *arrayTagName = GetArrayOfGroupTagName(0, arrayIndex);
        if ((arrayTagName == nullptr) || (*arrayTagName == '\0'))
        {
            std::ostringstream errorMessage;
            errorMessage << "Block " << GetTitle() << ": SureTest row " << arrayIndex << " is missing a tag name.";
            UTL_ReportError(UTL_ERR_INVALID_SETUP, errorMessage.str().c_str());
        }
    }
  }

    // see if we have any parameters with the "needs-minor-id-init" attribute set
    UTL_BaseMid *mid = GetExecObject();
    if (mid  &&  mid->SomeParamNeedsMinorIdInit()) {
      int numParams = mid->GetNumParameters();
      for (int i = 0; i < numParams; i++) {
        if (mid->ParamNeedsMinorIdInit(i)) {
          // make sure the param is not an array-of -- not supporting this attribute
          // on those yet, and get its value
          if (exec->ParamIsExpr(i)) {
            Expr *expr = exec->GetParam(i);

            // I know this is an integer because the attribute is not accepted otherwise
            if (expr != NULL && expr->GetIntValue() == TR_NO_INT  &&  !parent.IsNull()) {
              UTL_UTest *anc = 0;
              if (expr->IsInherited()) { // find ancestor
                expr = FindInheritAnc(expr);
                BaseSymbol *obj = (expr ? expr->GetBaseSymbol() : 0);
                if (obj)
                  anc = static_cast<EVO_SharedFlowNode *>(obj)->GetTestGroupExecObj();
              }
              if (!anc)
                anc = parent.dref();

              int newId = anc->FindAvailableMinorId();
              
              EV_String idAsString;
              idAsString.sprintf("%d", newId);
              expr->Change(idAsString.getString());
            }
          }
        }
      }
    }

#endif

  return paramCheckStatus;
}

bool UUT_Block::ExecPrepareOnLoad(const ev_SiteInfo &sites)
{
  bool prepareStatus = false;

#ifdef PHASE_EXEC_LIB
  UTL_TMBaseExec *exec = execObject.dref();
  if (execObject.IsNull() ||  
      sites.NumberOfSites() <= 0)
    return true;

  // This code should not set result or value of the block.
  // See notes about this in UTL_UTest::ExecParamCheck.
  prepareStatus = exec->ExecPrepareOnLoad(blockNumber);

#endif

  return prepareStatus;
}


bool UUT_Block::ExecPrepareOnDemand(const ev_SiteInfo &sites)
{
  bool prepareStatus = false;

#ifdef PHASE_EXEC_LIB
  UTL_TMBaseExec *exec = execObject.dref();
  if (execObject.IsNull() ||  
      sites.NumberOfSites() <= 0)
    return true;

  // This code should not set result or value of the block.
  // See notes about this in UTL_UTest::ExecParamCheck.
  prepareStatus = exec->ExecPrepareOnDemand(blockNumber);

#endif

  return prepareStatus;
}

// anonymous namespace used to handle the setting and unsetting of UUT_Block
// used specifically in case of exceptions so that the destructor gets called in every scenario
namespace {
#ifdef PHASE_EXEC_LIB
    struct SetAndClearActiveTestBlock
    {
        SetAndClearActiveTestBlock(UUT_Block * ptr)
        : ptr(ptr)
        {
            EV_CURTP->SetActiveTestBlock(ptr);
        }
        ~SetAndClearActiveTestBlock()
        {
            EV_CURTP->UnSetActiveTestBlock();

        }
            UUT_Block * ptr;
    };
#endif
}

void UUT_Block::Execute(ev_SiteInfo &sites)
{
#ifdef PHASE_EXEC_LIB
  ProfilerTimer pt( "Test Block", __FILE__, __LINE__, GetTitle() );

  class EstablishProfilerContextIfSureTest
  {
    public:
    EstablishProfilerContextIfSureTest(bool IsSureTest, const char* contextName) : context(nullptr) { 
        if (IsSureTest) 
            context = new UTL::ProfilerContext(contextName); 
    }
    ~EstablishProfilerContextIfSureTest() { delete context; }
    UTL::ProfilerContext* context;
  } establishProfilerContextIfSureTest(GetIsSureTest(), GetTitle());

  // Set the breakpoint context for this block (this will automatically close when
  // this goes out of scope)
  SetAndClearActiveTestBlock cleanup { this };
  UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
  if (bpset != NULL) {
      UTL_BreakpointContext breakpoint_context( *bpset );
      ExecuteInContext(sites);
  }
  else {
      ExecuteInContext(sites);
  }
#endif
}



void UUT_Block::ExecuteInContext(ev_SiteInfo &sites)
{
#ifdef PHASE_EXEC_LIB
  // This Jams the appropriate "no value" value for Value's type
  // Note that the result was reset for all the blocks at the start of 
  // the test execution.
  ResetValue();

  // if there were no sites passed in, no exec object, return
  if (sites.NumberOfSites() <= 0  || 
      execObject.IsNull())
    return;

  // Reset the characterization count at beginning of each block
  UTLDatalogMethod::SetCharacterizationCounter(0);

  // set the list of sites to what's being executed for the block
  // note that this is a legacy Etic but has been updated properly for Unison
  SetActiveSites(sites);

  std::shared_ptr<UTL::CallbackFunction> callbackFunction;
  bool isSureTest = GetIsSureTest();
  if (isSureTest)
  {
        // Write Top level debug log if enabled
        if (EV_CURTP->GetDebugLogEnable())
            WriteBlockDebugLog(*this);

    callbackFunction = std::make_shared<UTL::CallbackFunction>(ShmooSureTestCallback);
    auto deviceSetup = GetDeviceSetup();
    if (deviceSetup)
    {
        BreakpointContext breakpointContext(*this, Section::Setup);
        deviceSetup->Execute();
    }
    {
        BreakpointContext breakpointContext(*this, Section::AfterSetup);
        BreakIfEnabled(Section::AfterSetup, 0);
    }
  }

  // Execute the execObject - note that if the exec object is a TMFamily, then
  // ParamCheck and Initialize are handled by the UTL_TMFamilyExec::Execute function 
  //
  // Note that I am not putting a ProfilerTimer here because I need discreet timers
  // for each high level piece of the execution model and that logic is in the executor.
  int generation = EV_CURTP->GetCurrentGeneration();
  UTL_TMBaseExec *exec = execObject.dref();
  if (exec)
  {
      if (isSureTest && EV_CURTP->GetDebugLogEnable())
          WriteGroupSectionDebugLog(std::string("Execute:"));

      BreakpointContext breakpointContext(*this, Section::Exec);
      exec->Execute(blockNumber);
  }

  // if the generation counter changed, the user modified the site list
  // in the test (by changing the active adapterboard). In this case, use
  // the active site list instead of the original sitelist that was passed in
  if (EVO_Flow::IsDoingOnLoadFlow() && generation != EV_CURTP->GetCurrentGeneration())
      sites = EV_CURTP->GetEnabledSites();

  // Functions only have a return value, Methods can return both a value and a result.
  // In both cases, the values are stored in the UTL_TMBaseExec object and these
  // Jam functions do the jam into the given expr if it is appropriate and if the
  // expr are outputs with pound signs.
  exec->JamReturnValue(GetValueExpr(), sites);
  exec->JamResult(GetResultExpr(), sites);

  ExecuteResultsProcessing(false);


  if (isSureTest)
  {
      BreakpointContext breakpointContext(*this, Section::AfterTest);
      BreakIfEnabled(Section::AfterTest, 0);
  }

  auto exitSetup = GetExit();
  if (exitSetup && isSureTest)
  {
      BreakpointContext breakpointContext(*this, Section::ExitSetup);
      exitSetup->Execute();
  }

#endif
}


void UUT_Block::Execute(ev_BlockExecInfo &execInfo, const ev_SiteInfo &activeSites)
{
#ifdef PHASE_EXEC_LIB
  ProfilerTimer pt( "Test Block", __FILE__, __LINE__, GetTitle() );
  
  // Set the breakpoint context for this block (this will automatically close when
  // this goes out of scope)
  //
  // FIXME -- THIS IS WRONG -- THE BP NEED TO COME OUT OF THE TestGroup for this Test
  // THE ActiveFlowNode is the ConcurrentTest
  // BUT I CAN'T fix this until I we finish the TestGroup
  UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
  if (bpset != NULL) {
      UTL_BreakpointContext breakpoint_context( *bpset );
      ExecuteInContext(execInfo, activeSites);
  }
  else {
      ExecuteInContext(execInfo, activeSites);
  }
#endif
}


void UUT_Block::ExecuteInContext(ev_BlockExecInfo &execInfo, 
                                 const ev_SiteInfo &activeSites)
{
  #ifdef PHASE_EXEC_LIB
  // This Jams the appropriate "no value" value for Value's type
  // Note that the result was reset for all the blocks at the start of 
  // the test execution.
  ResetValue();

  // if there were no sites passed in, no exec object, return
  if (activeSites.NumberOfSites() <= 0  || 
      execObject.IsNull())
    return;

  // set the list of sites to what's being executed for the block
  // note that this is a legacy Etic but has been updated properly for Unison
  SetActiveSites(activeSites);

  // Execute the execObject - note that if the exec object is a TMFamily, then
  // ParamCheck and Initialize are handled by the UTL_TMFamilyExec::Execute function 
  //
  // Note that I am not putting a ProfilerTimer here because I need discreet timers
  // for each high level piece of the execution model and that logic is in the executor.
  UTL_TMBaseExec *exec = execObject.dref();
  exec->ExecutePhase(execInfo);

  // NOTE: I am not handling the possiblity of the Generation counter changing,
  // i.e. the AdaptorBoard changing, because I don't think they should do this from a 
  // ConcurrentTest.

  // Functions only have a return value, Methods can return both a value and a result.
  // In both cases, the values are stored in the UTL_TMBaseExec object and these
  // Jam functions do the jam into the given expr if it is appropriate and if the
  // expr are outputs with pound signs.
  if (execInfo.LastPhase) {
    exec->JamReturnValue(GetValueExpr(), activeSites);
    exec->JamResult(GetResultExpr(), activeSites);
  }

#endif
}

void UUT_Block::ExecuteResultsProcessing(bool forDebug)
{
#ifdef PHASE_EXEC_LIB
  bool isSureTest = GetIsSureTest();
  int numResultsProcessing = GetNumResultsProcessing();
  if (numResultsProcessing > 0 && isSureTest)
  {
    UTL_ProtectSureTestAPIContext cxtNoIDriverCalls;
    ProfilerTimer pt( "Results Processing", __FILE__, __LINE__, GetTitle() );
    if (EV_CURTP->GetDebugLogEnable())
        WriteGroupSectionDebugLog(std::string("Results:"));
    // Iterate through the ResultsProcessing objects and execute them.
    // Accumulate the results as we go through them.
    const ev_SiteInfo& sites = EV_CURTP->GetActiveSites();
    ev_multi_int32 cumulativeTestResult = (int)UTL::TM_NOTEST;
    ev_SiteInfo    blockEnabledSites    = GetEnabledSites(sites);
    Expr*          result               = GetResultExpr();

    for (int resultsProcessingIndex = 0; resultsProcessingIndex < numResultsProcessing; ++resultsProcessingIndex)
    {
        UUT_ResultsProcessing* resultsProcessing = GetResultsProcessing(resultsProcessingIndex);
        if (!resultsProcessing->IsEnabled())
        {
            if (EV_CURTP->GetDebugLogEnable())
                WriteBlockResultsProcessingSkippedLog(resultsProcessing);
            continue;
        }

        UTL::EnumM<UTL::TM_RESULT> rpSiteResults = resultsProcessing->Execute();
        ev_SiteIterator siteLoop(blockEnabledSites);
        for (ev_SiteNumber site = siteLoop.Start(); !siteLoop.Done(); site = siteLoop.Next())
        {
            int rpResult    = rpSiteResults[static_cast<UTL::SITE>(site)];
            int blockResultInt = result->GetIntValue(site);
            bool blockResult = (blockResultInt == UTL::TM_PASS || blockResultInt == UTL::TM_NOTEST);

            if (rpResult != UTL::TM_NOTEST && blockResult)
                cumulativeTestResult[site] = rpResult;
            else
                cumulativeTestResult[site] = blockResultInt;
        }

        result->Jam(cumulativeTestResult, EV_CURTP->GetEnabledSites());

        if (EV_CURTP->GetDebugLogEnable())
            WriteBlockResultsProcessingRow(resultsProcessing, rpSiteResults);
        // break after complete execution completion
        if (!forDebug)
            BreakIfEnabled(Section::ResultsProcessing, resultsProcessingIndex, resultsProcessing->GetTag());
    }
  }
#endif
}

void UUT_Block::LoadParamsIntoExecObj()
{
#ifdef PHASE_EXEC_LIB
  UTL_BaseMid *mid = GetExecObject();
  if (mid && mid->GetType() == EV_MID_TM_FAMILY) {
    UTL_TMBaseExec *exec = execObject.dref();
    if (exec)
      ((UTL_TMFamilyExec *)exec)->LoadParamsIntoExecObj(blockNumber);
  }
#endif
}

UTL::StringS UUT_Block::TranslateArgs(const std::string &str)
{
#ifdef PHASE_EXEC_LIB
  UTL_BaseMid *mid = GetExecObject();
  if (mid && mid->GetType() == EV_MID_TM_FAMILY) {
    UTL_TMBaseExec *exec = execObject.dref();
    if (exec)
      return exec->TranslateArgs(str);
  }
#endif

  return UTL::UTL_VOID;
}

void UUT_Block::SetParamCheckFail(const UTL::BasicVar &value)
{
#ifdef PHASE_EXEC_LIB
  UTL_BaseMid *mid = GetExecObject();
  if (!mid || mid->GetType() != EV_MID_TM_FAMILY)
    return;

  UTL_TMBaseExec *exec = execObject.dref();
  if (exec) {
    int idx = ((UTL_TMFamilyExec *)exec)->FindParamIndex(blockNumber, value);
    if (idx >= 0 && idx != failParamIndex) {
      failParamIndex = idx;

      if (HasCellMatrix()) {
        ReCreateCellMatrix();
        parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
      }
    }
  }
#endif
}

void UUT_Block::SetParamCheckFail(const UTL::BasicVar &arrayofValue, int rowIndex)
{
#ifdef PHASE_EXEC_LIB
  UTL_BaseMid *mid = GetExecObject();
  if (!mid || mid->GetType() != EV_MID_TM_FAMILY)
    return;

  UTL_TMBaseExec *exec = execObject.dref();
  if (exec) {
    int idx = ((UTL_TMFamilyExec *)exec)->FindParamIndex(blockNumber, arrayofValue);
    if (idx >= 0 && idx != failParamIndex) {
      failParamIndex = idx;

      // make sure this is really an arrayof and if it is set the row index
      if (ArgIsArray(idx))
        failParamIndexRow = rowIndex;

      if (HasCellMatrix()) {
        ReCreateCellMatrix();
        parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
      }
    }
  }
#endif
}

void UUT_Block::SetParamCheckFail(const UTL::Object &value)
{
#ifdef PHASE_EXEC_LIB
  UTL_BaseMid *mid = GetExecObject();
  if (!mid || mid->GetType() != EV_MID_TM_FAMILY)
    return;

  UTL_TMBaseExec *exec = execObject.dref();
  if (exec) {
    int idx = ((UTL_TMFamilyExec *)exec)->FindParamIndex(blockNumber, value);
    if (idx >= 0 && idx != failParamIndex) {
      failParamIndex = idx;

      if (HasCellMatrix()) {
        ReCreateCellMatrix();
        parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
      }
    }
  }
#endif
}

bool UUT_Block::DebugExecuteBlock(bool isShmoo)
{
#ifdef PHASE_EXEC_LIB
    // Initialize Result
    ResetResult();
    // Execute Exec section
    UTL_TMFamilyExec *exec = static_cast<UTL_TMFamilyExec*>(execObject.dref());
    if (exec)
    {
        exec->ExecuteBlock(blockNumber, isShmoo);
        exec->JamResult(GetResultExpr(), EV_CURTP->GetEnabledSites());
    }
    // Execute Results Processing
    ExecuteResultsProcessing(true);
#endif
    return true;
}

bool UUT_Block::ExecuteDebugMethod()
{
// #ifdef PHASE_EXEC_LIB
//     UTL_TMFamilyExec *exec = static_cast<UTL_TMFamilyExec*>(execObject.dref());
//     exec->ExecuteDebug(blockNumber);
// #endif
    return true;
}

bool UUT_Block::DebugExecuteRow(int rowIndex, bool isShmoo)
{
#ifdef PHASE_EXEC_LIB
    UTL_TMFamilyExec *exec = static_cast<UTL_TMFamilyExec*>(execObject.dref());
    exec->ExecuteRow(blockNumber, rowIndex, isShmoo);
    EV_CURTP -> GlobalUpdate (EV_GLOBAL_REFRESH);
#endif
    return true;
}

bool UUT_Block::DebugAndExecuteRow(int rowIndex, bool debugAndExecute)
{
#ifdef PHASE_EXEC_LIB
    UTL_TMFamilyExec *exec = static_cast<UTL_TMFamilyExec*>(execObject.dref());
    exec->ExecuteDebug(blockNumber, rowIndex, debugAndExecute);
    if (debugAndExecute)
        EV_CURTP -> GlobalUpdate (EV_GLOBAL_REFRESH);
#endif
    return true;
}

bool UUT_Block::DebugExecuteResultsProcessingRow(int rowIndex)
{
#ifdef PHASE_EXEC_LIB
    // TODO: Check we are in the same block context
    UUT_ResultsProcessing* resultsProcessing = GetResultsProcessing(rowIndex);
    if (resultsProcessing->IsEnabled())
    {
        UTL::EnumM<UTL::TM_RESULT> rpSiteResults = resultsProcessing->Execute();
        EV_CURTP -> GlobalUpdate (EV_GLOBAL_REFRESH);
    }
#endif
    return true;
}

UTL::StringS UUT_Block::DebugDisplayValue(int rowIndex, UTL::StringS const& parameterName)
{
    UTL::StringS rval;
#ifdef PHASE_EXEC_LIB
    UTL_TMFamilyExec *exec = static_cast<UTL_TMFamilyExec*>(execObject.dref());
    rval = exec->ExecuteDisplayValue(blockNumber, rowIndex, parameterName);

    if (!rval.Valid() || rval.Length() == 0)
    {
        int numParams = execObject->GetNumParams();
        int paramIndex;
        for (paramIndex = 0; paramIndex < numParams; ++paramIndex)
            if (execObject->GetParamName(paramIndex) == parameterName)
                break;

        Expr* paramExpr = execObject->GetParam(paramIndex, rowIndex);
        if (!paramExpr)
            return rval;

        const ev_SiteInfo& sites = EV_CURTP->GetActiveSites();
        UTL::BasicVar paramBasicVar;
        ExprToBasicVar(*paramExpr, paramBasicVar, sites, NULL, false, true);
        rval = UTL_UTest::DefaultValueDisplayFormat((const char*)parameterName, paramBasicVar).c_str();
    }
#endif
    return rval;
}

UTL::TMResultM UUT_Block::ShmooSureTestCallback()
{
    UTL::TMResultM rval;
#ifdef PHASE_EXEC_LIB
    int section;
    UUT_Block* block;
    int index;
    if (EV_CURTP->GetBlockBreakpointContext(section, block, index))
    {
        // Save Block result
        UTL::TMResultM savedBlockResults;
        const std::type_info& result_type_info = typeid(UTL::TM_RESULT);
        Expr* blockResultExpr = block->GetResultExpr();
        ExprToBasicVar(*blockResultExpr, savedBlockResults, &result_type_info);

        if (static_cast<Section>(section) == Section::Exec && block && block->GetIsSureTest())
        {
            int resultIndex = block->GetArgIndex("Result");
            Expr* resultExpr = block->GetArg(resultIndex, index);

            // Execute DeviceSetup
            auto deviceSetup = block->GetDeviceSetup();
            if (deviceSetup)
                deviceSetup->Execute();

            // Execute Row
            block->DebugExecuteRow(index, true);
            ExprToBasicVar(*resultExpr, rval, &result_type_info);
        }
        else if (static_cast<Section>(section) == Section::AfterTest && block && block->GetIsSureTest())
        {
            // Execute DeviceSetup
            auto deviceSetup = block->GetDeviceSetup();
            if (deviceSetup)
                deviceSetup->Execute();

            // Execute Block
            block->DebugExecuteBlock(true);
            // Get the results
            ExprToBasicVar(*blockResultExpr, rval, &result_type_info);
        }
        // Restore Block result      
        BasicVarToOutputExpr(savedBlockResults, *blockResultExpr);
    }

#endif
    return rval;
}


/////////////////////////////////////////////////////////////////////////////////
//
//        UTL_UTest Execution Support Functions
//
/////////////////////////////////////////////////////////////////////////////////

#ifdef PHASE_EXEC_LIB
extern void UTL_ResetMinorId();


class RegisterTestBlock	// This helps make code exception safe.
{
public:
	RegisterTestBlock(UUT_Block *block)
	{
		ev_RunTime.RegisterTestBlock(block);
	}

	~RegisterTestBlock()
	{
		ev_RunTime.UnRegisterTestBlock();
	}
};
#endif

void UTL_UTest::ExecParamCheck__vtl()
{
#ifdef PHASE_EXEC_LIB
  Region_Timer rt("UTL_UTest::ExecParamCheck__vtl", __FILE__, __LINE__, this);

  // Note: This is intentionally not updating the test result with ParamCheck results.
  //
  // This function only gets called when the user presses the ParamCheck button in
  // the tool. In that context, it is not appropriate for the test result to be
  // updated for this param check. The test result should be updated with PARAM_FAIL
  // only if a param check fails when it is done as part of execution, and that does 
  // not come through this function. That is handled via UTL_TMBaseExec::Execute.
  //

  int startBlock = 0;
  int numBlocks = GetNumBlocks(false);

  // see if we are suppose to execute one specific block
  if (execBlockIndex >= 0) {
    if (execBlockIndex >= numBlocks) return;  // bad block number

    startBlock = execBlockIndex;
    numBlocks = execBlockIndex + 1;
  }

  // This context object puts itself into a stack that ev_RuntimeData uses to get the 
  // block/column number out of
  ev_SiteInfo enabledSites(EV_CURTP->GetEnabledSites());
  ev_TM_LocalContext globalContext;
  for (int b = startBlock; b < numBlocks; b++) {
    UUT_Block *block = GetBlock(b);
    if (block != NULL) {
      RegisterTestBlock rtb(block);
      globalContext.Column = b;
      
      // The first true is to force the ParamCheck even if ParamCheck doesn't think
      // it is needed (again because the user explicitly is running this from the tool).
      // The second true ultimately tells  ParamCheck that it is being run from the
      // tool because in that context it does not want to lock down the dirty flag.
      block->ExecParamCheck(enabledSites, true, true);
    }
  }
#endif
}

boolean UTL_UTest::Execute__vtl()
{
  boolean result = FALSE;

#ifdef PHASE_EXEC_LIB
if (do_callgrind)
{
    CALLGRIND_START_INSTRUMENTATION;
}
  // Push BaseSymbol ptr onto stack for error messages
  StackContext stkCtx(this);
  Region_Timer rt("UTL_UTest::Execute__vtl", __FILE__, __LINE__, this);

  // if there are no blocks, just set the test result and return
  if (GetNumBlocks(false) == 0) {
    Expr *result = GetResultPtr();
    if (result) {
      bool isSystemDefault = 
        result->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    
      // If we have a GlobalResult expr, then use to set the test result, otherwise
      // set the result to NO_TEST
      Expr* globResult = GetGlobalResultExpr();
      if (globResult != NULL)
        result->Jam(*globResult, EV_CURTP->GetEnabledSites());
      else 
        result->Jam((int)UTL::TM_NOTEST, EV_CURTP->GetEnabledSites());
      
      if (isSystemDefault)
        result->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    }
    return TRUE;
  }

  // Set the breakpoint context for this block (this will automatically close when
  // this goes out of scope)
  EV_CURTP->SetActiveTest(this);
  UTL_BreakpointSet* bpset = GetTestBreakpointSet();
  if (bpset != NULL) {
      UTL_BreakpointContext breakpoint_context( *bpset );
      result = ExecuteInContext();
  }
 // Code here

if (do_callgrind)
{
    CALLGRIND_STOP_INSTRUMENTATION;
    CALLGRIND_DUMP_STATS_AT("UTest");
}
 #endif
  return result;
}

#ifdef PHASE_EXEC_LIB
namespace
{
    // Check to make sure the test number cache is up to date for this test group
    // before leaving the execution context.
    struct CheckTestNumberCache
    {
        CheckTestNumberCache(UTL_UTest * ptr) : ptr(ptr) {}
        ~CheckTestNumberCache()
        {
            ptr->GetTestNumbers();
        }
        UTL_UTest * ptr;
    };
}
#endif

#ifdef PHASE_EXEC_LIB
namespace
{
    class SaveRestoreTestGroupContext
    {
    private:
        ev_SiteInfo selectedSites;
        ev_SiteInfo enabledSites;
        ev_SiteInfo activeSites;
        EVR_RuntimeData savedRuntTime;
        EV_DigitalBase *savedDigitalBasePtr;

    public:
        SaveRestoreTestGroupContext(const ev_SiteInfo& failed)
        {
            savedRuntTime = ev_RunTime;  // Save the run-time data object
            savedDigitalBasePtr = EV_CURTP->GetActiveDigital ();
            ev_RunTime.Zap();            // Clear the run-time data object
            selectedSites = EV_CURTP->GetSelectedSites();
            enabledSites = EV_CURTP->GetEnabledSites();
            activeSites = EV_CURTP->GetActiveSites();

            EV_CURTP->GetSelectedSites() = failed;
            UTL_ResyncUnisonSites();
        }
        ~SaveRestoreTestGroupContext()
        {
            EV_CURTP->GetSelectedSites() = selectedSites;
            EV_CURTP->GetEnabledSites() = enabledSites;
            EV_CURTP->GetActiveSites() = activeSites;
            UTL_ResyncUnisonSites();
            ev_RunTime = savedRuntTime;  // Restore the run-time data object
            EV_CURTP->SetActiveDigital(savedDigitalBasePtr); // Restore active digital in TestProg
        }
    };
}
#endif

boolean UTL_UTest::ExecuteInContext()
{
#ifdef PHASE_EXEC_LIB    
  CheckTestNumberCache updateTestNumberCacheContext(this);

  ev_SiteInfo enabledSites(EV_CURTP->GetEnabledSites());
  ev_SiteInfo activeSites(enabledSites);
  EVO_FlowNode *testGroupFN = GetTestGroupFlowNode();

  // this saves enabled sites and restores it to active sites when destructed
  RestoreActiveSites sites(enabledSites);

  // see if we are suppose to execute one specific block
  int startBlock = 0;
  int numBlocks = GetNumBlocks(false);
  if (execBlockIndex >= 0) {
    if (execBlockIndex >= numBlocks) return FALSE;  // bad block number

    startBlock = execBlockIndex;
    numBlocks = execBlockIndex + 1;
  }

  // NOTE:
  // For now I am using the legacy entry points because they are somewhat engrained
  // into the existing execution framework.  I may want to consider creating new
  // unison entry points and making some sort of translation layer so that this code
  // can reference the unison entry points. That might make things cleaner when 
  // legacy enVision goes away. On the other hand I will probably be retired by then
  // and it will be someone else's problem (haha).
  //
  if (GetEntryPoint() == evm_BaseTestMethod::STARTUP  ||
      (GetEntryPoint() == evm_BaseTestMethod::MAKE_READY  &&  TestProgIsInRunMode())) {

    // STARTUP is called only from selecting Initialize from the GUI menu
    //
    // MAKE_READY is called with one of the stages below from EVO_Flow::ExecPrep__vtl()
    // as part of the code that executes the OnLoad flow. 
    // It is called just before the OnLoad flow executes with EVt_PRE_SETUP,
    // and it is called after the OnLoad flow executes with EVt_POST_ON_LOAD or
    // EVt_POST_ON_DEMAND, depending on the value of the TpaLoadFlag. There is a
    // toggle that controls that flag in the Performance window of optool.
    ev_TM_LocalContext globalContext;
    bool paramCheckStatus = true, initializeStatus = true;

    for (int b = startBlock; b < numBlocks; b++) {
      UUT_Block *block = GetBlock(b);
      if (block != NULL) {
        // Get the enabled sites for this block filtered against the active sites
        // We get it here and pass it to Block ParamCheck and Initialize below
        // so that the value from the block's enabled expr is only retrieved once.
        // That's so if the enabled expr is user function, i.e. it will be volatile,
        // we only execute the function once for STARTUP flow walk.
        ev_SiteInfo blockEnabledSites = block->GetEnabledSites(activeSites);

        globalContext.Column = b;
        RegisterTestBlock rtb(block);
        if (GetEntryPoint() == evm_BaseTestMethod::STARTUP || 
            evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_PRE_SETUP || 
            evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_POST_ON_LOAD)
        {
            if (block->ExecParamCheck(blockEnabledSites) == false) // param check only actually runs if it needs to
            {
                // skip this test until param gets fixed
                testGroupFN->SetParamCheckStatus (EVT_ParamCheckFailed);
                continue; // bail if param check fails
            }
        }
        if (GetEntryPoint() == evm_BaseTestMethod::STARTUP || 
            evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_POST_ON_LOAD)
        {
            // Note: this assumes that the only way to get here with an entry point
            // of startup is selecting "Initialize" from the GUI, so we want to force
            // ExecInitialize to occur in that case.
            bool force = (evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_INITIALIZE);
            if (block->ExecInitialize(blockEnabledSites, force) == false)
                continue; // bail if initialize fails
        }            
        if (GetEntryPoint() == evm_BaseTestMethod::MAKE_READY && 
            evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_POST_ON_LOAD)
            block->ExecPrepareOnLoad(blockEnabledSites);
        if (GetEntryPoint() == evm_BaseTestMethod::MAKE_READY && 
            evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_POST_ON_DEMAND)
            block->ExecPrepareOnDemand(blockEnabledSites);
      }
    }
    // Note: this is just an indicator that the execution requested was performed
    // it is not a status of whether that execution was successful
    return TRUE;
  }

  // MAKE_READY and EXECUTE are the only two relevant entry points
  if (GetEntryPoint() != evm_BaseTestMethod::EXECUTE)
    return FALSE;
  UTL_ResetMinorId();
  UTLDatalogMethod::DoCollection("StartTestNode");

  // Reset each block result                       
  for (int b = startBlock; b < numBlocks; b++) {   
    UUT_Block *block = GetBlock(b);                
    if (block != NULL) {                           
      block->ResetResult();                        
    }                                              
  }                                                

  // This context object puts itself into a stack that ev_RuntimeData uses to get the 
  // block/column number out of
  ev_TM_LocalContext globalContext;

  // Note that SPR127693 has us initialize this to TM_PASS and SPR140184 changed it
  // back to TM_NOTEST
  ev_multi_int32 cumulativeTestResult = (int)UTL::TM_NOTEST;

  // Defined in Ghost.cxx, true when global sampling & active limit table sampling is enabled
  extern bool LTESamplingEnabled;

  for (int b = startBlock; 
       b < numBlocks  && TestProgIsInRunMode() && activeSites.NumberOfSites() > 0; 
       b++) {
    UUT_Block *block = GetBlock(b);
    if (block != NULL) {
      // If we're doing sampling, and this block is to be skipped, skip it.
      if (LTESamplingEnabled && !block->needsToExecute)
          continue;

      // Get the enabled sites for this block filtered against the active sites
      // We get it here and pass it to Block ParamCheck, Initialize and Execute
      // so that the value from the block's enabled expr is only retrieved once.
      // That's so if the enabled expr is user function, i.e. it will be volatile,
      // we don't execute the function 3 times for one execution of the block.
      ev_SiteInfo blockEnabledSites = block->GetEnabledSites(activeSites);

      globalContext.Column = b;
      RegisterTestBlock rtb(block);
      UTLDatalogMethod::DoCollection("StartTestBlock");

      if (block->ExecParamCheck(blockEnabledSites) == false)
      {
          testGroupFN->SetParamCheckStatus (EVT_ParamCheckFailed); // flag to skip this test until param gets fixed
          UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "Skipping test execution due to ParameterCheck failure."); // will throw exception
      }
      else if (block->ExecInitialize(blockEnabledSites)) {
          int generation = EV_CURTP->GetCurrentGeneration();
          block->Execute(blockEnabledSites); // execute only if initialize and param check pass

          // sbadalya 151182 12-16-2013
          // if background checking is enabled
          if (EV_CURTP->GetTransientDetect("VoltageEnable") || EV_CURTP->GetTransientDetect("CurrentEnable"))
          {
              // Generate the TransientDetect driver event
              UTL_ProcessEvent(UTL_TRANSIENT_DETECT_EVENT);
          }

          // if the generation counter changed, the user modified the site list
          // in the test (by changing the active adapterboard). In this case, use
          // the enabled site list instead of the original enabled sitelist
          if (EVO_Flow::IsDoingOnLoadFlow() && generation != EV_CURTP->GetCurrentGeneration())
          {
              enabledSites = EV_CURTP->GetEnabledSites();
              sites.updateSites (enabledSites);          // restore to the new active sitelist
              activeSites = enabledSites;
              blockEnabledSites = enabledSites;
          }
          // update the overall test result and remove failing sites from activeSites
          // as appropriate based on this block's result 
          Expr *result = block->GetResultExpr();
          Expr *continueOnFail = block->GetContinueOnFailExpr();
          ev_SiteIterator siteLoop(blockEnabledSites);
          ev_SiteInfo failedSites;
          for (ev_SiteNumber site = siteLoop.Start(); !siteLoop.Done(); site = siteLoop.Next()) {
            int blockResult = result->GetIntValue(site);
            int cumResult = cumulativeTestResult[site];
            if (cumResult == UTL::TM_NOTEST  ||
                (FAILING_RESULT(blockResult)  &&  !FAILING_RESULT(cumResult)))
              cumulativeTestResult[site] = blockResult;

            if (FAILING_RESULT(blockResult))
            {
              bool isContinueOnFail = (continueOnFail->GetIntValue(site) != 0);

              // not to execute the OnEndSite subflow
              // if both ContinueOnFail and BypassOnEndSite are true
              if (!isContinueOnFail || !EV_CURTP->GetBypassOnEndSite())
                failedSites.AddSite(site);

              if (!isContinueOnFail)
                activeSites.RemoveSite(site);
            }
          }

          if (((EVO_Flow *)(EV_CURTP->GetActiveNewFlow()))
              && (((EVO_Flow *)(EV_CURTP->GetActiveNewFlow()))->GetEntryPoint(EVOF_ON_END_OF_SITE))
              && (failedSites.NumberOfSites() > 0) && !EVO_Flow::IsDoingOnEndSite())
          {
              // save state of active/enabled/selected sites
              SaveRestoreTestGroupContext restoreSites(failedSites);
              ((EVO_Flow *)(EV_CURTP->GetActiveNewFlow()))->ExecuteEvent(EVOF_ON_END_OF_SITE);
              // restore state of active/enabled/selected sites outside this context
          }    
      }
      SetBlockRegistrationClosed(block);
    }
  }
  UUT_Block::stopOnNextBreakpoint = false; // so we don't stop at the start of the next test group 
  // Update the context flag for the output params in the parent flow nodes of this
  // test -- this test is now in context in the active one, and not in the rest.
  EVO_FlowNode *activeFn = ev_RunTime.GetEVOFlowNode();
  int numAnc = NumAncestors();
  for (int ii = 0; ii < numAnc; ii++) {
    BaseStatusObj* anc = GetAncestor(ii);
    if (anc != NULL  &&  anc->GetType() == EV_FLOWNODE) {
      EVO_FlowNode *fnAnc = (EVO_FlowNode*)anc;
      if (fnAnc == activeFn)
        fnAnc->SetOutputParamsInContext(true);
      else 
        fnAnc->SetOutputParamsInContext(false);
    }
  }

  // This increments a counter in the base class and is set in a consistent manner in 
  // all the legacy test objects. But I can't find anyone using it,, i.e. there are
  // no callers to GetTestCount(). But go ahead and set it to be consistent.
  SetTestCount();

  // update the overall test result
  Expr *result = GetResultPtr();
  if (result) {
    bool isSystemDefault = 
      result->IsStatusFlagSet(ExprStatusType(SYSTEM_DEFAULTED_VALUE));

    // If we have a GlobalResult expr, then use to set the test result, otherwise
    // use the cumulated block results.
    Expr* globResult = GetGlobalResultExpr();
    if (globResult != NULL)
      result->Jam(*globResult, enabledSites);
    else 
      result->Jam(cumulativeTestResult, enabledSites);

    if (isSystemDefault)
      result->SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
  }

  // return active sites to what was enabled before this execution
  // by destruction of RestoreActiveSites

  return TRUE;
#else
  return FALSE;
#endif
}

void UTL_UTest::ExecuteBlock__vtl(ev_BlockExecInfo &execInfo, 
                                  const ev_SiteInfo &activeSites, 
                                  ev_multi_int32 &cumulativeTestResults)
{
#ifdef PHASE_EXEC_LIB

  // Push BaseSymbol ptr onto stack for error messages
  StackContext stkCtx(this);
  Region_Timer rt("UTL_UTest::Execute__vtl", __FILE__, __LINE__, this);

  // This function should only be called for the Execute entry point -- if we get
  // anything else just return.
  evm_BaseTestMethod::TMFunction entry_point = GetEntryPoint();
  if (entry_point != evm_BaseTestMethod::EXECUTE)
    return;

  // Set the breakpoint context for this block (this will automatically close when
  // this goes out of scope)
  // If we don't have an active flownode then don't execute.  We're not suppose to have
  // a NULL bpset for Test.
  //
  EV_CURTP->SetActiveTest(this);
  UTL_BreakpointSet* bpset = GetTestBreakpointSet();
  if (bpset != NULL) {
      UTL_BreakpointContext breakpoint_context( *bpset );
      ExecuteBlockInContext(execInfo, activeSites, cumulativeTestResults);
  }
  
 #endif
}

void UTL_UTest::ExecuteBlockInContext(ev_BlockExecInfo &execInfo, 
                                      const ev_SiteInfo &activeSites, 
                                      ev_multi_int32 &cumulativeTestResults)
{
#ifdef PHASE_EXEC_LIB

  int blockNum = execInfo.BlockIndex;
  UUT_Block *block = GetBlock(blockNum);
  if (block == NULL)
    return;

  // I only need to do this the first time we enter this Test
  if (execInfo.FirstBlock == TRUE  &&  execInfo.FirstPhase()) {
    UTL_ResetMinorId();
    UTLDatalogMethod::DoCollection("StartTestNode");
  }

  // Note -- I do not need to reset the block results here because CTest calls the
  // InitResults__vtl function.

  if (TestProgIsInRunMode() && activeSites.NumberOfSites() > 0) {
    ev_TM_LocalContext globalContext;
    globalContext.Column = blockNum;

    RegisterTestBlock rtb(block);

    // Only do this the first time we enter this block, 
    if (execInfo.FirstPhase())
      UTLDatalogMethod::DoCollection("StartTestBlock");

    // ETest IGNORES the ENABLE and always executes the block when run concurrently
    // because it only put the block in its exec table if it was enabled, and the
    // state of the exec table is what we were suppose to execut.
    // That is not the model we are implementing now -- always put the blocks in the
    // exec table and check the enable here everytime we run.
    ev_SiteInfo blockEnabledSites = block->GetEnabledSites(activeSites);

    bool initialized = false;
    if (execInfo.FirstPhase()) {
      if (block->ExecParamCheck(blockEnabledSites) == false) {
        EVO_FlowNode *active_flow = ev_RunTime.GetEVOFlowNode();

        // flag to skip this test until param gets fixed
        active_flow->SetParamCheckStatus (EVT_ParamCheckFailed);

        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "Skipping test execution due to ParameterCheck failure."); // will throw exception
      }
      initialized = block->ExecInitialize(blockEnabledSites);
    }
    else if (!block->ExecNeedsInitialized())
      // If ParamCheck failed we aborted the execution, but if initialized failed we
      // simply did not execute the first phase. So we need to check it here for the
      // subsequent phases.
      initialized = true;

    if (initialized) {
      // Note -- I am not putting in the adaptor board generation check -- why would
      // they switch adaptor boards in a CTest...

      block->Execute(execInfo, blockEnabledSites);

      if (execInfo.FirstBlock == TRUE)
        SetTestCount();

      if (execInfo.LastPhase == TRUE) {
        // update the cumulative result we were passed based on block result
        // the CTest takes care of removing failing sites from activeSites
        // based on this result and takes the ContinueOnFail into account
        Expr *result = block->GetResultExpr();

        ev_SiteIterator siteLoop(blockEnabledSites);
        for (ev_SiteNumber site = siteLoop.Start(); 
             !siteLoop.Done(); site = siteLoop.Next()) {
          int blockResult = result->GetIntValue(site);
          int cumResult = cumulativeTestResults[site];
          if (cumResult == UTL::TM_NOTEST  ||
              (FAILING_RESULT(blockResult)  &&  !FAILING_RESULT(cumResult)))
            cumulativeTestResults[site] = blockResult;
        }

        // We don't update the overall test result here because CTest calls
        // UpdateResult__vtl to do that when it is done.
      }
    }

    // There is code in UTest::Execute that tells the FN its output params are in
    // context. I do not want to add that here yet because I may end up yanking all
    // that code as part of the TestGroup work.
  }

#endif
}


bool UTL_UTest::TranslateAscii(ostringstream &strm, const char *syntaxStr)
{
#ifdef PHASE_EXEC_LIB
    if (GetNumBlocks(false) < 1)
       return false;

    // get the syntax string to translate if not provided
    const char *str = syntaxStr ? syntaxStr : GetSyntaxString();
    if (!str)
      return false;

    std::string syntax = str;
    bool translated = false;
    int  curPos     = 0;
    int  numBlocks  = GetNumBlocks(false);

    // for each block
    for (int idx = 0; idx < numBlocks; ++idx) {
      UUT_Block *blk = GetBlock(idx);
      if (!blk)
        continue;

      // get the next block string "__Block[x] { ... }"
      string blkStr;
      if (!GetNextBlockStr(blkStr, syntax, curPos, strm)) // not found block string
        break;

      // translate the string
      UTL::StringS newStr = blk->TranslateArgs(blkStr);

      // copy the translated string if valid, otherwise copy the original
      if (newStr.Valid() && newStr.Length() > 0) {
        strm << newStr;
        translated = true;
      }
      else
        strm << blkStr;
    }

    // save the new syntax string and clear the parsed flag to reparse the string
    if (translated) {
      // copy rest of string
      if (curPos < syntax.length())
        strm << syntax.substr(curPos);

      if (!syntaxStr) {
        SetSyntaxString(strm.str().c_str());
        ResetStatus(EVO_SymStatus::IsParsed);
      }
      return true;
    }

    // Note: blocks are cleared in ObjectProcess::doUTestPartialLoad() in preparation 
    // to be re-loaded.  Has to be done there so destructing expr remove themselves
    // from the parse_error_list.

#endif
    return false;
}

void UTL_UTest::TranslateAscii(UTL_UTest *test)
{
#ifdef PHASE_EXEC_LIB
  if (test) {
      ostringstream strm;
      test->TranslateAscii(strm);
      return;
  }

  int max = TR_GetNumOfNames(EV_UTEST, 0, 0, TRUE);
  if (max < 1)
    return;

  // get all utests
  BaseSymbol *objects[max];
  int numTests = EV_GetObjectPtrList(objects, max, EV_UTEST, 0, TRUE);

  // for each utest
  for (int idx = 0; idx < numTests; ++idx) {
    UTL_UTest *test = (UTL_UTest *)objects[idx];
    if (test) {
      ostringstream strm;
      test->TranslateAscii(strm);
    }
  }
#endif
}

void UTL_UTest::TranslateTestGroupAscii()
{
#ifdef PHASE_EXEC_LIB
  int maxSubFlow = TR_GetNumOfNames(EV_SHARED_SUBFLOW);
  int maxTestGrp = TR_GetNumOfNames(EV_TESTGROUP);

  if (maxSubFlow > 0) { // translate subflows
    // get all subflows
    BaseSymbol *objects[maxSubFlow];
    int numSubFlows = EV_GetObjectPtrList(objects, maxSubFlow, EV_SHARED_SUBFLOW);

    // for each subflow
    for (int idx = 0; idx < numSubFlows; ++idx) {
      EVO_SharedSubFlow *subflow = (EVO_SharedSubFlow *)objects[idx];
      if (!subflow || !subflow->GetSyntaxString())
        continue;

      int numNodes = subflow->GetFlowNodeLargestDefined() + 1;
      if (numNodes <= 0)
        continue;

      // search all utest groups in the subflow
      string         str = subflow->GetSyntaxString();
      vector<string> nameArr;
      vector<int>    startArr, lenArr;
      SearchUTests(str, nameArr, startArr, lenArr);
      int size = nameArr.size();
      if (size == 0) // no test group found
        continue;

      typedef map<int, string> NewStr;
      NewStr translated;

      // translate utest groups
      for (int nIdx = 0; nIdx < numNodes; ++nIdx) {
        EVO_SharedFlowNode *flownode = subflow->GetSharedFlowNode(nIdx);
        if (!flownode)
          continue;

        UTL_UTest *test = flownode->GetTestGroupExecObj();
        if (!test)
          continue;

        string testGrpName = flownode->GetName();
        for (int arrIdx = 0; arrIdx < size; ++arrIdx) {
          if (nameArr[arrIdx] == testGrpName) { // found in the array
            string        testStr = str.substr(startArr[arrIdx], lenArr[arrIdx]);
            ostringstream strm;
            if (test->TranslateAscii(strm, testStr.c_str()))
              translated[arrIdx] = strm.str();
            break;
          }
        }
      }

      if (!translated.empty()) { // translated
        // replace the old string with the new
        for (NewStr::reverse_iterator itr = translated.rbegin();
             itr != translated.rend(); ++itr) {
          int idx = itr->first;
          str.replace(startArr[idx], lenArr[idx], itr->second);
        }

        subflow->SetSyntaxString(str.c_str());
        subflow->ResetParsed();
      }
    }
  }

  if (maxTestGrp > 0) { // translate testgroups
    // get all testgroups
    BaseSymbol *objects[maxTestGrp];
    int numTestGroups = EV_GetObjectPtrList(objects, maxTestGrp, EV_TESTGROUP);

    // for each testgroup
    for (int idx = 0; idx < numTestGroups; ++idx) {
      UNO_TestGroup *testGrp = (UNO_TestGroup *)objects[idx];
      if (!testGrp || !testGrp->GetSyntaxString())
        continue;

      // translate utest
      ostringstream  strm;
      UTL_UTest     *test = testGrp->GetTestGroupExecObj();
      if (test && test->TranslateAscii(strm, testGrp->GetSyntaxString())) {
        testGrp->SetSyntaxString(strm.str().c_str());
        testGrp->ResetParsed();
      }
    }
  }
#endif
}


//------------------------------------------------------------------------------
// LTE Sampling & skipping support

#ifdef PHASE_EXEC_LIB

struct BlockExecData
{
    BlockExecData()
        : testNumbers()
        , limitStructs()
        , closed(false)
    {}
    
    void reset()
    {
        testNumbers.clear();
        limitStructs.clear();
        closed = false;
    }

    bool CheckIfGoingToRun() const
    {
        // We execute if this block hasn't executed yet
        // or if there was nothing registered for it
        if (!closed || limitStructs.empty())
            return true;

        // Or if a limit struct in this block is activated
        for(auto const & ls : limitStructs)
        {
            if (ls->Activated())
                return true;
        }
        return false;
    }
    boost::container::flat_set<int> testNumbers;
    boost::container::flat_set<UTL_LimitStruct*> limitStructs;
    bool closed;
};

struct TestExecData
{
    TestExecData()
        : allTestNumbers()
        , transactionId(0)
    {}
    void reset()
    {
        allTestNumbers.clear();
    }

    // All currently cached test numbers
    boost::container::flat_set<int> allTestNumbers;

    size_t transactionId;
};

//------------------------------------------------------------------------------
// Note that this is not thread safe as written
TestExecData & UTL_UTest::GetExecData() const
{
    if (!execData)
        execData = new TestExecData{};
    auto transactionId = EV_CURTP->GetTestNumberCacheTransactionCount();
    if (execData->transactionId != transactionId)
    {
        execData->transactionId = transactionId;
        ClearTestNumbers();
    }
    return *execData;
}

//------------------------------------------------------------------------------
// Note that this is not thread safe as written
BlockExecData & UUT_Block::GetExecData() const
{
    if (!execData)
        execData = new BlockExecData{};
    return *execData;
}

//------------------------------------------------------------------------------
void UTL_UTest::RegisterTestNumber(
    int block_index,
    int test_number,
    utl_LimitStruct * ls)
{
    UUT_Block * blockPtr = GetBlock(block_index);
    if (!blockPtr)
        return;

    auto & blockData = blockPtr->GetExecData();
    auto & data = GetExecData();

    // If we've already done this block, registration is closed
    if (blockData.closed)
        return;

    blockData.testNumbers.insert(test_number);
    if (ls)
    {
        UTL_LimitStruct * lsPtr = ls->GetLimitStruct(false);
        if (lsPtr)
            blockData.limitStructs.insert(lsPtr);
    }

    // Update the overall test number list
    auto it = data.allTestNumbers.lower_bound(test_number);
    if (it == data.allTestNumbers.end() || *it != test_number)
    {
        testNumbers[testNumbers.LargestDefined()+1] = test_number;
        data.allTestNumbers.insert(it, test_number);
    }

}

//------------------------------------------------------------------------------
void UTL_UTest::SetBlockRegistrationClosed(UUT_Block * blockPtr)
{
    auto & blockData = blockPtr->GetExecData();
    blockData.closed = true;
}

//------------------------------------------------------------------------------
void UTL_UTest::ClearTestNumbers() const
{
    auto & data = GetExecData();
    data.reset();
    auto numBlocks = GetNumBlocks(false);
    for (decltype(numBlocks) it = 0; it < numBlocks; ++it)
    {
        UUT_Block *blockPtr = GetBlock(it);
        if (!blockPtr)
            continue;
        auto & blockData = blockPtr->GetExecData();
        blockData.reset();
    }
    testNumbers.Memory_Destroy();
}

//------------------------------------------------------------------------------
void UTL_UTest::ClearTestNumbers(int block_index) const
{
    {
        UUT_Block * blockPtr = GetBlock(block_index);
        if (!blockPtr)
            return;

        auto & blockData = blockPtr->GetExecData();
        blockData.reset();
    }

    auto & data = GetExecData();
    // Clear the current list of all numbers
    data.allTestNumbers.clear();
    testNumbers.Memory_Destroy();
    testNumberCacheIsDirty = true;
}

//------------------------------------------------------------------------------
boost::container::flat_set<int> const & UTL_UTest::GetTestNumbers() const
{
    if (testNumberCacheIsDirty)
    {
        auto & data = GetExecData();
        testNumbers.Memory_Destroy();
        data.allTestNumbers.clear();
        // Iterate over all blocks and insert their test numbers
        // into the list of all test numbers
        auto numBlocks = GetNumBlocks(false);
        for (decltype(numBlocks) it = 0; it < numBlocks; ++it)
        {
            UUT_Block const * blockPtr = GetBlock(it);
            if (!blockPtr)
                continue;
            auto & blockData = blockPtr->GetExecData();

            auto & testNumbers = blockData.testNumbers;
            data.allTestNumbers.insert(testNumbers.begin(), testNumbers.end());
        }
        testNumberCacheIsDirty = false;

        for(auto test_number : data.allTestNumbers)
        {
            testNumbers[testNumbers.LargestDefined()+1] = test_number;
        }
    }
    return GetExecData().allTestNumbers;
}

std::set<UNO_DeviceSetup*> UTL_UTest::GetDeviceSetups() const
{
    set<UNO_DeviceSetup*> setups;
    int                numBlocks = GetNumBlocks(false);
    for (int idx = 0; idx < numBlocks; ++idx)
    {
        UUT_Block const* block = GetBlock(idx);
        if (!block || !block->GetIsSureTest())
            continue;

        auto setup = block->GetDeviceSetup();
        if (setup)
            setups.insert(setup);

        auto exitSetup = block->GetExit();
        if (exitSetup)
            setups.insert(exitSetup);
    }

    return setups;
}
#endif

//------------------------------------------------------------------------------
bool UTL_UTest::CheckIfGoingToRun() const
{
#ifdef PHASE_EXEC_LIB
    needsToExecuteBlocks = false;
    // Defined in Ghost.cxx
    extern bool LTESamplingEnabled;
    if (!LTESamplingEnabled)
        return true;

    // If we have no blocks, always execute:
    auto numBlocks = GetNumBlocks(false);
    if (!numBlocks)
        return true;

    auto & data = GetExecData();

    bool toRun = false;
    // Check each block to see if we need to run
    for (decltype(numBlocks) it = 0; it < numBlocks; ++it)
    {
        UUT_Block * blockPtr = GetBlock(it);
        if (!blockPtr)
            continue;

        // If a block hasn't been registered, 
        // or if the limit struct list contains an activated limit struct
        // we run
        auto & blockData = blockPtr->GetExecData();
        if (blockData.CheckIfGoingToRun())
        {
            blockPtr->needsToExecute = true;
            toRun = true;
        }
        else
            blockPtr->needsToExecute = false;
    }
    needsToExecuteBlocks = toRun;
    return toRun;
#else
    return false;
#endif
}

bool UTL_UTest::GetConfigAsYAML(std::vector<std::string> const& testMethods, std::string const& yamlLocation)
{
    bool rval = false;
#ifdef PHASE_EXEC_LIB
    rval = true;
    std::ofstream configStrm(yamlLocation);
    configStrm << UTL_BaseMid::GetConfigYAMLHeader();
    for (auto const& testMethod : testMethods)
    {
        UTL_BaseMid* baseMid = nullptr;
        try
        {
            auto baseSymbol = TR_FindSymbol(testMethod.c_str());
            if (!baseSymbol)
            {
                return false;
            }

            baseMid = static_cast<UTL_BaseMid*>(baseSymbol);
            if (!baseMid)
            {
                return false;
            }
        }
        catch(std::exception&)
        {
            return false;
        }

        auto configString = baseMid->GetConfigAsYAML(0);
        configStrm << configString;
        if (configString.find("unsupported") != std::string::npos)
        {
            rval = false;
            break;
        }
    }
    configStrm.close();
#endif
    return rval;
}


//------------------------------------------------------------------------------
// Cleanup when in exec lib:
void UUT_Block::Cleanup()
{
#ifdef PHASE_EXEC_LIB
  delete execData;
#endif
}

//------------------------------------------------------------------------------
// Cleanup when in exec lib:
void UTL_UTest::Cleanup()
{
#ifdef PHASE_EXEC_LIB
  delete execData;
#endif
}

/// @brief This is the tool-side entry point to invoke a test group's block re-execution
///
/// @return Returns TRUE if calling the test group's block re-execution on the utlrt side was
/// successful, FALSE otherwise.
boolean UTL_UTest::ExecuteBlock(int blockIndex)
{
    Region_Timer rt("UTL_UTest::ExecuteBlock", __FILE__, __LINE__, this);
    boolean returnValue = FALSE; // Default value if we're not in PHASE_EV_LIB.

#if defined(PHASE_EV_LIB)

    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores
    //   it had)
    DebugMethodTransport *debugMethodTransport = new(BASE_SHMINFO) DebugMethodTransport(this, DebugMethodTransport::Action::ExecuteBlock, blockIndex, -1, "");
    SharedMemory::reverse_lock reverseShmMutex;
    if (debugMethodTransport->ExecuteSync() != FALSE)
    {
        // If debugMethodTransport.result is FALSE then something in the object
        // lookups failed in utlrt.  See CustomAction__vtl below.
        returnValue = debugMethodTransport->result;
    } // else returnValue is already FALSE and that's the correct value.
    delete debugMethodTransport;

#endif

    return returnValue;
}


/// @brief This is the tool-side entry point to invoke a test method's debug
/// callback.
///
/// @return Returns TRUE if calling the TestIP callback on the utlrt side was
/// successful, FALSE otherwise.
boolean UTL_UTest::DebugMethod(int blockIndex)
{
    Region_Timer rt("UTL_UTest::DebugMethod", __FILE__, __LINE__, this);
    boolean returnValue = FALSE; // Default value if we're not in PHASE_EV_LIB.

#if defined(PHASE_EV_LIB)

    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores
    //   it had)
    DebugMethodTransport *debugMethodTransport = new(BASE_SHMINFO) DebugMethodTransport(this, DebugMethodTransport::Action::InvokeDebugCallback, blockIndex, -1, "");
    SharedMemory::reverse_lock reverseShmMutex;
    if (debugMethodTransport->ExecuteSync() != FALSE)
    {
        // If debugMethodTransport.result is FALSE then something in the object
        // lookups failed in utlrt.  See CustomAction__vtl below.
        returnValue = debugMethodTransport->result;
    } // else returnValue is already FALSE and that's the correct value.
    delete debugMethodTransport;

#endif

    return returnValue;
}

/// @brief This is the tool-side entry point to invoke a test method's debug
/// callback.
///
/// @return Returns TRUE if calling the TestIP callback on the utlrt side was
/// successful, FALSE otherwise.
boolean UTL_UTest::ExecuteRow(int blockIndex, int rowIndex)
{
    Region_Timer rt("UTL_UTest::ExecuteRow", __FILE__, __LINE__, this);
    boolean returnValue = FALSE; // Default value if we're not in PHASE_EV_LIB.

#if defined(PHASE_EV_LIB)

    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores
    //   it had)
    DebugMethodTransport *debugMethodTransport = new(BASE_SHMINFO) DebugMethodTransport(this, DebugMethodTransport::Action::ExecuteRow, blockIndex, rowIndex, "");
    SharedMemory::reverse_lock reverseShmMutex;
    if (debugMethodTransport->ExecuteSync() != FALSE)
    {
        // If debugMethodTransport.result is FALSE then something in the object
        // lookups failed in utlrt.  See CustomAction__vtl below.
        returnValue = debugMethodTransport->result;
    } // else returnValue is already FALSE and that's the correct value.
    delete debugMethodTransport;
#endif

    return returnValue;
}
/// @brief This is the tool-side entry point to invoke a test method's debug
/// callback.
///
/// @return Returns TRUE if calling the TestIP callback on the utlrt side was
/// successful, FALSE otherwise.
boolean UTL_UTest::DebugAndExecuteRow(int blockIndex, int rowIndex, bool debugAndExecute)
{
    Region_Timer rt("UTL_UTest::DebugAndExecuteRow", __FILE__, __LINE__, this);
    boolean returnValue = FALSE; // Default value if we're not in PHASE_EV_LIB.

#if defined(PHASE_EV_LIB)

    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores
    //   it had)
    DebugMethodTransport *debugMethodTransport = new(BASE_SHMINFO) DebugMethodTransport(this, DebugMethodTransport::Action::DebugAndExecuteRow, blockIndex, rowIndex, "", {}, "", debugAndExecute);
    SharedMemory::reverse_lock reverseShmMutex;
    if (debugMethodTransport->ExecuteSync() != FALSE)
    {
        // If debugMethodTransport.result is FALSE then something in the object
        // lookups failed in utlrt.  See CustomAction__vtl below.
        returnValue = debugMethodTransport->result;
    } // else returnValue is already FALSE and that's the correct value.
    delete debugMethodTransport;
#endif

    return returnValue;
}

/// @brief This is the tool-side entry point to invoke a test method's debug
/// callback.
///
/// @return Returns TRUE if calling the TestIP callback on the utlrt side was
/// successful, FALSE otherwise.
boolean UTL_UTest::ExecuteResultsProcessingRow(int blockIndex, int rowIndex)
{
    Region_Timer rt("UTL_UTest::ExecuteResultsProcessingRow", __FILE__, __LINE__, this);
    boolean returnValue = FALSE; // Default value if we're not in PHASE_EV_LIB.

#if defined(PHASE_EV_LIB)

    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores
    //   it had)
    DebugMethodTransport *debugMethodTransport = new(BASE_SHMINFO) DebugMethodTransport(this, DebugMethodTransport::Action::ExecuteResultsProcessingRow, blockIndex, rowIndex, "");
    SharedMemory::reverse_lock reverseShmMutex;
    if (debugMethodTransport->ExecuteSync() != FALSE)
    {
        // If debugMethodTransport.result is FALSE then something in the object
        // lookups failed in utlrt.  See CustomAction__vtl below.
        returnValue = debugMethodTransport->result;
    } // else returnValue is already FALSE and that's the correct value.
    delete debugMethodTransport;
#endif

    return returnValue;
}

/// @brief This is the tool-side entry point to invoke a test method's debug
/// callback.
///
/// @return Returns TRUE if calling the TestIP callback on the utlrt side was
/// successful, FALSE otherwise.
UTL::StringS UTL_UTest::DisplayValue(int blockIndex, int rowIndex, const std::string parameterName)
{
    Region_Timer rt("UTL_UTest::DisplayValue", __FILE__, __LINE__, this);
    UTL::StringS returnValue = ""; // Default value if we're not in PHASE_EV_LIB.

#if defined(PHASE_EV_LIB)

    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores
    //   it had)
    DebugMethodTransport *debugMethodTransport = new(BASE_SHMINFO) DebugMethodTransport(this, DebugMethodTransport::Action::DisplayValue, blockIndex, rowIndex, parameterName);

    SharedMemory::reverse_lock reverseShmMutex;
    if (debugMethodTransport->ExecuteSync() != FALSE)
    {
        // If debugMethodTransport.result is FALSE then something in the object
        // lookups failed in utlrt.  See CustomAction__vtl below.
        const char* displayValue = debugMethodTransport->displayValue.GetStringSafe();
        returnValue = displayValue;
    } // else returnValue is already FALSE and that's the correct value.
    delete debugMethodTransport;

#endif

    return returnValue;
}

/// @brief This is the utlrt-side handler for invoking a test method yaml dump
/// callback.
///
/// @param objectDataTransport A reference to the DebugMethodTransport on the
///   tool side that was used to invoke this call.
///
/// @return This function returns no value, but it sets the value of the result
/// member variable of the DebugMethodTransport object to TRUE if calling the
/// test method's callback was successful and FALSE if not.
boolean UTL_UTest::DumpMethodsYAML(std::vector<std::string> const testMethods, std::string const yamlFileLocation)
{
    // Region_Timer rt("UTL_UTest::DumpMethodsYAML", __FILE__, __LINE__, nullptr);
    boolean returnValue = FALSE; // Default value if we're not in PHASE_EV_LIB.

#if defined(PHASE_EV_LIB)

    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores
    //   it had)
    DebugMethodTransport *debugMethodTransport = new(BASE_SHMINFO) DebugMethodTransport(this, DebugMethodTransport::Action::DumpMethod, 0, -1, "", testMethods, yamlFileLocation);

    SharedMemory::reverse_lock reverseShmMutex;
    if (debugMethodTransport->ExecuteSync() != FALSE)
    {
        // If debugMethodTransport.result is FALSE then something in the object
        // lookups failed in utlrt.  See CustomAction__vtl below.
        returnValue = debugMethodTransport->result;
    } // else returnValue is already FALSE and that's the correct value.
    delete debugMethodTransport;

#endif

    return returnValue;
}

/// @brief This is the utlrt-side handler for invoking a test method yaml dump
/// callback.
///
/// @param objectDataTransport A reference to the DebugMethodTransport on the
///   tool side that was used to invoke this call.
///
/// @return This function returns no value, but it sets the value of the result
/// member variable of the DebugMethodTransport object to TRUE if calling the
/// test method's callback was successful and FALSE if not.
void UTL_UTest::CustomAction__vtl(ev_ObjectDataTransport &objectDataTransport)
{
    Region_Timer rt("UTL_UTest::CustomAction__vtl", __FILE__, __LINE__, this);

    DebugMethodTransport &debugMethodTransport
        = static_cast<DebugMethodTransport&>(objectDataTransport);
    debugMethodTransport.result = FALSE; // Assume failure until success.

#if defined(PHASE_EXEC_LIB)

    UUT_Block *block = GetBlock(debugMethodTransport.blockIndex);
    if (block != nullptr)
    {
        switch(debugMethodTransport.action)
        {
        case DebugMethodTransport::Action::ExecuteBlock:
        {
            debugMethodTransport.result = block->DebugExecuteBlock(false);
            break;
        }
        case DebugMethodTransport::Action::InvokeDebugCallback:
        {
            debugMethodTransport.result = block->ExecuteDebugMethod();
            break;
        }
        case DebugMethodTransport::Action::ExecuteRow:
        {
            debugMethodTransport.result = block->DebugExecuteRow(debugMethodTransport.rowIndex);
            break;
        }
        case DebugMethodTransport::Action::DebugAndExecuteRow:
        {
            debugMethodTransport.result = block->DebugAndExecuteRow(debugMethodTransport.rowIndex, debugMethodTransport.debugAndExecute);
            break;
        }
        case DebugMethodTransport::Action::ExecuteResultsProcessingRow:
        {
            debugMethodTransport.result = block->DebugExecuteResultsProcessingRow(debugMethodTransport.rowIndex);
            break;
        }
        case DebugMethodTransport::Action::DisplayValue:
        {
            int row = debugMethodTransport.rowIndex;
            const char* parameter = debugMethodTransport.parameter.GetStringSafe();
            UTL::StringS rval = block->DebugDisplayValue(row, parameter);
            const char* readableRval = (const char*)rval;
            debugMethodTransport.displayValue.strcpy(readableRval, BASE_SHARED_SHMINFO);
            break;
        }
        case DebugMethodTransport::Action::DumpMethod:
        {
            std::vector<std::string> testMethodsVector {};
            for (int ii = 0; ii < debugMethodTransport.testMethods.LargestDefined() + 1; ++ii)
            {
                testMethodsVector.push_back(debugMethodTransport.testMethods[ii]);
            }
            debugMethodTransport.result = GetConfigAsYAML(testMethodsVector, debugMethodTransport.yamlLocation.GetStringSafe());
            break;
        }
        }
    }

#endif

}

#ifdef PHASE_EXEC_LIB
namespace {

template <class T>
std::string formatScalarSValue(const T& value)
{
    return static_cast<const char *>(value.GetText());
}

template <>
std::string formatScalarSValue(const UTL::BoolS& value)
{
    return (value == true ? "TRUE" : "FALSE");
}

template <>
std::string formatScalarSValue(const UTL::BasicEnumS& value)
{
    std::string getTextValue = static_cast<const char *>(value.GetText());
    size_t colonPos = getTextValue.find(':');
    colonPos = (colonPos == std::string::npos) ? 0 : colonPos + 2;
    return getTextValue.substr(colonPos);
}

template <>
std::string formatScalarSValue(const int& value)
{
    return std::to_string(value);
}

template <>
std::string formatScalarSValue(const unsigned int& value)
{
    return std::to_string(value);
}

template <>
std::string formatScalarSValue(const double& value)
{
    // Note: Take advantage of the special formatting
    // in the FloatS::GetText() function. Could be performance
    // issues.
    return formatScalarSValue(UTL::FloatS(value));
}

template <>
std::string formatScalarSValue(const bool& value)
{
    return (value == true ? "TRUE" : "FALSE");
}

std::string formatParamName(const std::string& paramName, const UTL::BasicVar& value)
{
    ostringstream rval;
    std::string typeName = UTL_SV_Helpers::TypeConfigToExternal(value.GetType(), value.GetConfig());
    typeName = typeName.substr(typeName.rfind(":") + 1);
    rval << paramName << " (" << typeName << ")";
    return rval.str();
}

template <class T>
std::string GetScalarS(const std::string& paramName, const T& value) 
{
    ostringstream rval;
    rval << "<tr><th valign=paramName, bottom><b>" << formatParamName(paramName, value) << "</b></th></tr>";

    rval << "<tr>";
    rval << "<td><code>" << formatScalarSValue(value) << "</code></td>";
    rval << "</tr>";
    return rval.str();
}

template <class T>
std::string GetScalarM(const std::string& paramName, const T& value)
{
    ostringstream rval;

    ev_SiteInfo selectedSites = EV_CURTP->GetSelectedSites();
    int numSites = selectedSites.NumberOfSites();
    rval << "<tr><th valign=paramName, bottom colspan=" << numSites << "><b>" << formatParamName(paramName, value) << "</b></th></tr>";
    rval << "<tr>";
    for (int index = 0; index < numSites; ++index)
        rval << "<th valign=bottom><b>" << "Site" << index+1 << "</b></th>";
    rval << "</tr>";

    rval << "<tr>";
    for (int index = 0; index < numSites; ++index)
    {
        auto copy = value[UTL::SITE(index+1)];
        rval << "<td><code>" << formatScalarSValue(copy) << "</code></td>";
    }
    rval << "</tr>";
    
    return rval.str();
}

template <>
std::string GetScalarM(const std::string& paramName, const UTL::PinM& value)
{
    ostringstream rval;

    ev_SiteInfo selectedSites = EV_CURTP->GetSelectedSites();
    int numSites = selectedSites.NumberOfSites();
    rval << "</th><th valign=paramName, bottom><b>" << formatParamName(paramName, value) << "</b></th></tr>";

    rval << "<tr>";
    rval << "<td align=left>" << value.GetName() << "</td>";
    rval << "</tr>";
    
    return rval.str();
}

template <class T>
std::string GetArrayS1D(const std::string& paramName, const T& value)
{
    ostringstream rval;
    int arrayLength = value.GetSize();

    rval << "<tr><th valign=paramName, bottom><b>Index</b></th><th valign=paramName, bottom><b>" << formatParamName(paramName, value) << "</b></th></tr>";

    for (int index = 0; index < arrayLength; ++index)
    {
        rval << "<tr>";
        auto copy = value[index];
        rval << "<th align=right><b>" << index << "</b></th><td><code>" << formatScalarSValue(copy) << "</code></td>";
        rval << "</tr>";
    }
    return rval.str();
}

template <class T>
std::string GetArrayM1D(const std::string& paramName, const T& value)
{
    ostringstream rval;
    int arrayLength = value.GetSize();
    ev_SiteInfo selectedSites = EV_CURTP->GetSelectedSites();
    int numSites = selectedSites.NumberOfSites();

    rval << "<tr><th></th><th valign=paramName, bottom colspan=" << numSites << "><b>" << formatParamName(paramName, value) << "</b></th></tr>";
    rval << "<tr>";
    rval << "<th valign=paramName, bottom><b>Index</b></th>";
    for (int index = 0; index < numSites; ++index)
        rval << "<th valign=bottom><b>" << "Site" << index+1 << "</b></th>";
    rval << "</tr>";

    for (int index = 0; index < arrayLength; ++index)
    {
        auto mValue = value[index];
        rval << "<tr>" << "<th align=right><b>" << index << "</b></th>";
        for (int siteIndex = 0; siteIndex < numSites; ++siteIndex)
            rval << "<td><code>" << formatScalarSValue(mValue[UTL::SITE(siteIndex+1)]) << "</code></td>";
        rval << "</tr>";
    }
    return rval.str();
}

std::string GetListM(const std::string& paramName, const UTL::PinML& value)
{
    ostringstream rval;
    int arrayLength = value.GetNumPins();

    rval << "<tr><th valign=paramName, bottom><b>" << formatParamName(paramName, value) << "</b></th></tr>";
    for (int index = 0; index < arrayLength; ++index)
    {
        rval << "<tr>";
        const UTL::PinM& pin = value[index];
        rval << "<td align=left>" << pin.GetName() << "</td>";
        rval << "</tr>";
    }
    return rval.str();
}

} // anonymous namespace
#endif
std::string UTL_UTest::DefaultValueDisplayFormat(const std::string& paramName, const UTL::BasicVar& value)
{
    ostringstream rval;
#ifdef PHASE_EXEC_LIB
    UTL::SV_TYPE   svType   = value.GetType();
    UTL::SV_CONFIG svConfig = value.GetConfig();

    rval << "<table border=1 cellpadding=2>";

    switch (svConfig)
    {
    case UTL::SV_SCALAR_S: {
            switch (svType) {
            case UTL::SV_INT:        rval << GetScalarS(paramName, static_cast<const UTL::IntS&>(value)); break;
            case UTL::SV_UINT:       rval << GetScalarS(paramName, static_cast<const UTL::UnsignedS&>(value)); break;
            case UTL::SV_FLOAT:      rval << GetScalarS(paramName, static_cast<const UTL::FloatS&>(value)); break;
            case UTL::SV_BOOL:       rval << GetScalarS(paramName, static_cast<const UTL::BoolS&>(value)); break;
            case UTL::SV_STRING:     rval << GetScalarS(paramName, static_cast<const UTL::StringS&>(value)); break;
            case UTL::SV_ENUM:       rval << GetScalarS(paramName, static_cast<const UTL::BasicEnumS&>(value)); break;
            }
            break;
        }
    case UTL::SV_SCALAR_M: {
            switch (svType) {
            case UTL::SV_INT:        rval << GetScalarM(paramName, static_cast<const UTL::IntM&>(value)); break;
            case UTL::SV_UINT:       rval << GetScalarM(paramName, static_cast<const UTL::UnsignedM&>(value)); break;
            case UTL::SV_FLOAT:      rval << GetScalarM(paramName, static_cast<const UTL::FloatM&>(value)); break;
            case UTL::SV_BOOL:       rval << GetScalarM(paramName, static_cast<const UTL::BoolM&>(value)); break;
            case UTL::SV_STRING:     rval << GetScalarM(paramName, static_cast<const UTL::StringM&>(value)); break;
            case UTL::SV_PIN:        rval << GetScalarM(paramName, static_cast<const UTL::PinM&>(value)); break;
            case UTL::SV_ENUM:       rval << GetScalarM(paramName, static_cast<const UTL::BasicEnumM&>(value)); break;
            }
            break;
        }
    case UTL::SV_ARRAY_S1D:
    {
        switch (svType) {
        case UTL::SV_INT:        rval << GetArrayS1D(paramName, static_cast<const UTL::IntS1D&>(value)); break;
        case UTL::SV_UINT:       rval << GetArrayS1D(paramName, static_cast<const UTL::UnsignedS1D&>(value)); break;
        case UTL::SV_FLOAT:      rval << GetArrayS1D(paramName, static_cast<const UTL::FloatS1D&>(value)); break;
        case UTL::SV_BOOL:       rval << GetArrayS1D(paramName, static_cast<const UTL::BoolS1D&>(value)); break;
        case UTL::SV_STRING:     rval << GetArrayS1D(paramName, static_cast<const UTL::StringS1D&>(value)); break;
        case UTL::SV_ENUM:       rval << GetArrayS1D(paramName, static_cast<const UTL::BasicEnumS1D&>(value)); break;
        }
        break;
    }
    case UTL::SV_ARRAY_M1D:
    {
        switch (svType) {
        case UTL::SV_INT:        rval << GetArrayM1D(paramName, static_cast<const UTL::IntM1D&>(value)); break;
        case UTL::SV_UINT:       rval << GetArrayM1D(paramName, static_cast<const UTL::UnsignedM1D&>(value)); break;
        case UTL::SV_FLOAT:      rval << GetArrayM1D(paramName, static_cast<const UTL::FloatM1D&>(value)); break;
        case UTL::SV_BOOL:       rval << GetArrayM1D(paramName, static_cast<const UTL::BoolM1D&>(value)); break;
        case UTL::SV_STRING:     rval << GetArrayM1D(paramName, static_cast<const UTL::StringM1D&>(value)); break;
        case UTL::SV_ENUM:       rval << GetArrayM1D(paramName, static_cast<const UTL::BasicEnumM1D&>(value)); break;
        }
        break;
    }
    case UTL::SV_LIST_M:
        if (value.GetType() == UTL::SV_PIN)
            rval << GetListM(paramName, static_cast<const UTL::PinML&>(value));
        else
        {
            rval << "<tr><th valign=bottom><b>" << formatParamName(paramName, value) << "</b></th></tr>";
            rval << "<tr><td>-</td>";
        }
        break;
    // Unsupported
    default:
        rval << "<tr><th valign=bottom><b>" << formatParamName(paramName, value) << "</b></th></tr>";
        rval << "<tr><td>-</td>";
        break;
    }
    rval << "</span></table>";
#endif
    return rval.str();
}
