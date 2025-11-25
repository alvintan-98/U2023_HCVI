#include "UTL_UTest.h"
#include "TestProg.hxx"
#include "UTL_BaseMid.h"
#include "UTL_TMBaseExec.h"
#include <map>

using namespace std;

bool UUT_Block::stopOnNextBreakpoint               = false;
int  UUT_Block::NumSections                        = 6;
void (*UUT_Block::breakpointFunction)(const char*) = nullptr;

namespace {
    std::map<UUT_Block::Section, std::string> sectionName = {
        {UUT_Block::Section::Setup, "Setup"},
        {UUT_Block::Section::AfterSetup, "AfterSetup"},
        {UUT_Block::Section::Exec, "Exec"},
        {UUT_Block::Section::ExitSetup, "Exit"},
        {UUT_Block::Section::ResultsProcessing, "ResultsProcessing"},
        {UUT_Block::Section::AfterTest, "AfterTest"}};

    int sectionIndex(UUT_Block::Section section)
    {
        return static_cast<int>(section);
    }

#ifdef PHASE_EXEC_LIB
    ostream& operator<<(ostream& out, UUT_Block::Section section)
    {
        out << sectionName[section];
        return out;
    }

    bool anySiteFail(Expr* result)
    {
        ev_SiteIterator siteLoop(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = siteLoop.Start(); !siteLoop.Done(); site = siteLoop.Next())
            if (result->GetIntValue(site) == UTL::TM_FAIL)
                return true;
        return false;
    }
#endif
}

// BreakpointContext static initialization
UUT_Block::Section UUT_Block::BreakpointContext::section;
UUT_Block*         UUT_Block::BreakpointContext::block = nullptr;

UUT_Block::BreakpointContext::BreakpointContext(UUT_Block& blockArg, Section sectionArg)
{
    block   = &blockArg;
    section = sectionArg;
}

UUT_Block::BreakpointContext::~BreakpointContext()
{
    block = nullptr;
}

// Return whether the breakpoint is Off, On or Fail only
UUT_Block::BreakpointState UUT_Block::GetBreakpointEnableState(Section section, int index) const
{
    if (index < 0 && index >= singleStepBreakpointEnables[sectionIndex(section)].GetSize())
        return BreakpointState::Off;
    if (singleStepBreakpointEnables[sectionIndex(section)][index] < 0 || singleStepBreakpointEnables[sectionIndex(section)][index] > 2)
        return BreakpointState::Off;
    return static_cast<BreakpointState>(singleStepBreakpointEnables[sectionIndex(section)][index]);
}

// Returns the state which should be displayed in the GUI for this breakpoint
UUT_Block::BreakpointState UUT_Block::GetBreakpointDisplayState(Section section, int index) const
{
    if (!IsBreakpointAvailable(section, index))
        return BreakpointState::Unavailable;

    UTL_BreakpointCore* core = EV_CURTP->GetBreakpointCore();
    auto globalBpMode = (core->GetMode() == UTL_BPM_On);
    switch (GetBreakpointEnableState(section, index))
    {
        case BreakpointState::Off: return BreakpointState::Off;
        case BreakpointState::On: return (globalBpMode ? BreakpointState::On : BreakpointState::OnDisabled);
        case BreakpointState::FailOnly: return (globalBpMode ? BreakpointState::FailOnly : BreakpointState::FailOnlyDisabled);
        default: return BreakpointState::Unavailable;
    }
    return BreakpointState::Unavailable;
}

// Evaluate whether or not we should stop at the current breakpoint
bool UUT_Block::IsBreakpointEnabled(UUT_Block::Section section, int index)
{
    bool rval = false;
#if PHASE_EXEC_LIB
    UTL_BreakpointCore* core = EV_CURTP->GetBreakpointCore();
    bool globalBreakpointEnabled = (core->GetMode() == UTL_BPM_On);
    bool globalBreakpointOnFail = (core->GetMode() == UTL_BPM_OnFail);

    if (index < 0 && index >= singleStepBreakpointEnables[sectionIndex(section)].GetSize())
        return false; // illegal breakpoint

    //
    // Break On failed block level first, whether due to break on fail mode or the OnFail named breakpoint
    if (section == Section::AfterTest && (globalBreakpointOnFail || (globalBreakpointEnabled && core->Test("OnFail"))))
    {
        rval |= anySiteFail(GetResultExpr());
    }
    //
    // Break on mode
    else if (globalBreakpointEnabled)
    {
        //
        // Named breakpoint support
        if ((section == Section::AfterTest && core->Test("AfterTest")) ||
            (section == Section::AfterSetup && core->Test("AfterSetup")))
        {
            rval = true;
        }
        //
        // Row breakpoints
        else
        {
            // if row breakpoint is enabled
            BreakpointState bpState = GetBreakpointEnableState(section,index);
            if (bpState == BreakpointState::On)
            {
                rval = true;
            }
            // fail only row breakpoints
            else if (bpState == BreakpointState::FailOnly)
            {
                if (section == Section::Exec)
                {
                    UTL_BaseMid* mid = GetExecObject();
                    if (mid && mid->GetType() == EV_MID_TM_FAMILY)
                    {
                        UTL_TMFamilyExec*     exec   = static_cast<UTL_TMFamilyExec*>(execObject.dref());
                        UTL::EnumM<UTL::TM_RESULT> result = exec->GetRowResult(blockNumber, index);
                        rval                         = result.AnyEqual(UTL::TM_FAIL);
                    }
                }
                else if (section == Section::ResultsProcessing)
                {
                    UUT_ResultsProcessing const* rp = GetResultsProcessing(index);
                    if (rp)
                    {
                        UTL::EnumM<UTL::TM_RESULT> result;
                        ExprToBasicVar(*rp->GetReturnValue(), result);
                        rval                         = result.AnyEqual(UTL::TM_FAIL);
                    }
                }
                else if (section == Section::AfterTest)
                {
                    rval = anySiteFail(GetResultExpr());
                }
            }
        }
    }
#endif
    return rval;
}

// Static version, relies on the BreakpointContext being set
bool UUT_Block::IsBreakpointEnabled(int index)
{
    if (BreakpointContext::block)
        return BreakpointContext::block->IsBreakpointEnabled(BreakpointContext::section, index);

    return false;
}

// Set the breakpoint enable state for this row.
void UUT_Block::SetBreakpointEnable(UUT_Block::Section section, int index, UUT_Block::BreakpointState state)
{
    if (IsBreakpointAvailable(section, index) && 
        (state == BreakpointState::On || state == BreakpointState::Off || 
        (section != Section::Setup && state == BreakpointState::FailOnly)))
    {
        singleStepBreakpointEnables[sectionIndex(section)][index] = static_cast<int>(state);
    }
    else
    {
        ostringstream errMsg;
        errMsg << "SetBreakpointEnable: attempted to set illega breakpoint.";
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
    }
}

void UUT_Block::DisableAllSureTestBreakpoints()
{
    for (auto const& section : sectionName)
        DisableAllBreakpoints(section.first);
}

// Clear breakpoint enables for this block
void UUT_Block::DisableAllBreakpoints(UUT_Block::Section section)
{
    int numRows = singleStepBreakpointEnables[sectionIndex(section)].LargestDefined() + 1;
    for (int index = 0; index < numRows; ++index)
        if (IsBreakpointAvailable(section, index))
            SetBreakpointEnable(section, index, BreakpointState::Off);
}

// Evaluate whether or not to stop at the current breakpoint and enter the breakpoint
// state if so
void UUT_Block::BreakIfEnabled(UUT_Block::Section section, int index, std::string tagName)
{
#if PHASE_EXEC_LIB
    if (!EV_CURTP->GetBlockBreakpointIsStopped() && (stopOnNextBreakpoint || IsBreakpointEnabled(section, index)))
    {
        class raii
        {
        public:
            raii(UUT_Block::Section section, int index, UUT_Block* block)
            {
                EV_CURTP->SetBlockBreakpointContext(static_cast<int>(section),
                                                    block, index);
            }
            ~raii() { EV_CURTP->ClearBlockBreakpointContext(); }
        } myRaii(section, index, this);

        stopOnNextBreakpoint = false;

        if (breakpointFunction)
        {
            ostringstream breakMsg;
            breakMsg << "Break in " << GetParent()->GetDisplayName() << "." << GetTitle() << "." << section;

            if (section == Section::Exec)
            {
                // This is so when stopping at an exec row we can see the results of the
                // rows which have already executed.
                UTL_TMFamilyExec*     exec   = static_cast<UTL_TMFamilyExec*>(execObject.dref());
                if (exec)
                {
                    exec->UnloadParams(blockNumber);
                    const char* rowTagName = execObject->GetArrayOfGroupTagName(0, index);
                    if (rowTagName)
                        tagName = std::string(rowTagName);
                }
            }

            if (!tagName.empty())
                breakMsg << " " << tagName;
            else if (section != Section::AfterSetup && section != Section::AfterTest)
                breakMsg << " row: " << index;

            EV_CURTP -> GlobalUpdate (EV_GLOBAL_REFRESH);
            breakpointFunction(breakMsg.str().c_str());
        }
    }
#endif
}

// Static version, relies on the BreakpointContext being set
void UUT_Block::BreakIfEnabled(int index, std::string tagName)
{
    if (BreakpointContext::block)
        BreakpointContext::block->BreakIfEnabled(BreakpointContext::section, index, tagName);
}

// Set which rows can have breakpoints
void UUT_Block::DeclareBreakpointRows(UUT_Block::Section section, const std::set<int>& breakpoint_rows)
{
    // wipe out previous
    singleStepBreakpointRows[sectionIndex(section)].Zap();
    int largest = *std::max_element(breakpoint_rows.begin(), breakpoint_rows.end());
    for (int index = 0; index <= largest; ++index)
        singleStepBreakpointRows[sectionIndex(section)][index] = (breakpoint_rows.count(index)) ? TRUE : FALSE;
}

// True if this is a legal row on which to put a breakpoint
bool UUT_Block::IsBreakpointAvailable(UUT_Block::Section section, int index) const
{
    bool rval = false;
    // default case. Nothing has been declares, so assume every
    // row is eligible for a breakpoint
    if (singleStepBreakpointRows[sectionIndex(section)][0] == -1)
        rval = true;
    else if (index >= 0 && index < singleStepBreakpointRows[sectionIndex(section)].GetSize())
        rval = (singleStepBreakpointRows[sectionIndex(section)][index] == 1);
    return rval;
}

// Usually this will be EV_BreakPoint other than unit testing
void UUT_Block::InitializeBreakpointFunction(void (*new_breakpoint_function)(const char*))
{
    breakpointFunction = new_breakpoint_function;
}

// Return the testgroup / block / section / rowIndex of where we are currently stopped in a breakpoint
bool UUT_Block::GetBreakpointContext(std::string& testgroup, int& blockNumber, Section& section, int& rowIndex)
{
    int        sectionContext;
    UUT_Block* blockContext;
    int        indexContext;
    bool       stopped = EV_CURTP->GetBlockBreakpointContext(sectionContext, blockContext, indexContext);
    if (stopped && blockContext)
    {
        blockNumber      = blockContext->GetBlockNumber();
        UTL_UTest* utest = blockContext->GetParent();
        if (utest)
            testgroup = utest->GetDisplayName() ?: "";
        if (sectionContext >= 0)
            section = static_cast<UUT_Block::Section>(sectionContext);
        rowIndex = indexContext;
    }
    return stopped;
}

void UUT_Block::SkootchBreakpoints(Section section, int index)
{
    if (IsBreakpointAvailable(section, index))
    {
        singleStepBreakpointRows[sectionIndex(section)].Skootch(index);
        singleStepBreakpointEnables[sectionIndex(section)].Skootch(index);
    }
}

void UUT_Block::SkootchBreakpoints(int index)
{
    if (BreakpointContext::block)
        BreakpointContext::block->SkootchBreakpoints(BreakpointContext::section, index);
}

void UUT_Block::SqueezeBreakpoints(Section section, int index)
{
    if (IsBreakpointAvailable(section, index))
    {
        singleStepBreakpointRows[sectionIndex(section)].Squeeze(index);
        singleStepBreakpointEnables[sectionIndex(section)].Squeeze(index);
    }
}

void UUT_Block::SqueezeBreakpoints(int index)
{
    if (BreakpointContext::block)
        BreakpointContext::block->SqueezeBreakpoints(BreakpointContext::section, index);
}
