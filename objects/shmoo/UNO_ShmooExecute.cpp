////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "GhostExec.hxx"
#include "UTLErrorHandlerSA.hxx"
#include "UNO_Shmoo.h"
#include "TestProg.hxx"

#ifdef PHASE_EXEC_LIB
#include "RunTimeData.hxx"
#include "contextStack.hxx"
#include "UTL_ModelInterface.h"
#include "UTL_TestInterfaceSupport.h"
#include "UTL_UTest.h"
#include "UTL_ShmooAlgorithm.h"
#include "UTL_ShmooFormatter.h"
#include "RestoreActiveSites.h"
#include "BasicVarInterface.h"
#include "UtlDatalogMethod.h"
#include "UTL_GenBurstExec.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#include <atomic>
#include <mutex>
#include <condition_variable>

extern int                   ev_i_am_utlrt;
extern bool                  LtxUnitTestProgram;
extern bool                  doExecuteShmooTestGroup(UNO_Shmoo* shmoo, const ShmooPoints& points);
extern EVR_DebuggerNestLevel evR_debugger_nest_level; // for TestTool breakpoint
extern EVR_NestLevel         evR_nest_level;          // for BreakTool breakpoint
#endif

// Functions in this file are valid only in utlrt because they reference data
// in the utlrt virtual memory such as ShmooData, Algorithm, Formatter, ...


// Below is code for UIPC abort support
// It must be thread safe as UIPC happens from another thread
// Fortunately, it will only happen in utlrt so no shared memory
// The behavior is:
// If AbortExecution is called, it checks to see if we are executing
//    Executing is incremented by shmoo or margin execution through the ExecutingContext class
// If we are, we set the abort flag and use a condition variable to wait for execution to finish
// The ExecuteContext class will clear the abort flag once all execution contexts finish
// and then notify the waiting abort thread

#ifdef PHASE_EXEC_LIB
namespace {
    std::atomic<bool> executing {false};
    std::atomic<bool> abort_execution {false};
    struct executing_mutex_data
    {
        std::mutex              mtx;
        std::condition_variable cv;
    };
    executing_mutex_data& executing_mutex()
    {
        static executing_mutex_data* instance = new executing_mutex_data {};
        return *instance;
    }
    __thread bool inExecutingContext = false;

    bool inTestBlockContext()
    {
        return (ev_RunTime.GetActiveTestBlock() != nullptr);
    }
}

bool UNO_Shmoo::IsExecutingShmoo()
{
    return inExecutingContext;
}

UNO_Shmoo::ExecutingContext::ExecutingContext()
    : first(inExecutingContext ? false : true)
{
    // If we are the first ExecutingContext on the stack,
    if (first)
    {
        abort_execution                  = false;
        inExecutingContext               = true;
        auto&                       data = executing_mutex();
        std::lock_guard<std::mutex> lock(data.mtx);
        executing = true;
    }
}

UNO_Shmoo::ExecutingContext::~ExecutingContext()
{
    if (!first)
        return;
    inExecutingContext = false;

    // If we were the first ExecutingContext on the stack:
    auto&                        data = executing_mutex();
    std::unique_lock<std::mutex> lock(data.mtx);
    executing = false;
    // Unlock and notify any threads waiting for execution to finish
    // if we are aborting
    if (abort_execution)
    {
        lock.unlock();
        data.cv.notify_all();
        // Clear the abort flag
    }
}


bool UNO_Shmoo::AbortedExecution()
{
    return abort_execution;
}

#endif

//------------------------------------------------------------------------------
UNO_Shmoo::~UNO_Shmoo()
{
    _title.free();

    int numAxes = GetNumAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        EVO_Axis* axis = _axes[idx].dref();
        if (axis)
            axis->DelAncestor(this);
    }
    _axes.Zap();

    if (!_testGrp.IsNull())
        _testGrp->DelAncestor(this);

    _block.free();
    _algorithm.free();
    _formatter.free();
    _paramCheckMsg.free();

#ifdef PHASE_EXEC_LIB
    if (ev_i_am_utlrt || LtxUnitTestProgram)
        delete _data;
#endif
    EV_CURTP->UpdateDerivedPrivacy();
}

//------------------------------------------------------------------------------
void UNO_Shmoo::Cleanup()
{
#ifdef PHASE_EXEC_LIB
    if (_data)
        _data->Cleanup();
#else
    // send a message to ghost for legacy margin & plot tools
    EV_MsgToGhost(EXEC_SHMOO_CLEANUP, this);
#endif
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::IsScanAlgorithm() const
{
#ifdef PHASE_EXEC_LIB
    const UTL::ShmooAlgorithm* algorithm = GetShmooAlgorithm();
    if (algorithm)
        return (algorithm->GetMaxSearchTransition() == 0);
#endif

    return true;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::DebugDump__vtl(FILE* file, unsigned int indent, const char*) const
{
    BaseSymbol::DebugDump__vtl(file, indent + 1);

    fprintf(file, "%sDebugDump of %s, %s:\n",
            EV_NS(Indent(indent + 1)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));

    fprintf(file, "%sTitle = %s\n", EV_NS(Indent(indent + 1)), EV_NS(GetTitle()));
    fprintf(file, "%sAxisId = %d\n", EV_NS(Indent(indent + 1)), _axisId);

    int num = GetNumAxes();
    fprintf(file, "%sNumAxes = %d\n", EV_NS(Indent(indent + 1)), num);
    for (int idx = 0; idx < num; ++idx)
    {
        const EVO_Axis* axis = GetAxis(idx);
        fprintf(file, "%sAxis[%d]: %s (Id = %d)\n", EV_NS(Indent(indent + 1)),
                idx, (axis ? EV_NS(axis->Id()) : EV_NS(0)), _axisIds[idx]);
    }

    fprintf(file, "%sTestGroupEnable = %s\n", EV_NS(Indent(indent + 1)),
            (_testGrpEnable ? "true" : "false"));

    const EVO_SharedFlowNode* testGrp = GetTestGroup();
    fprintf(file, "%sTestGroup = %s\n", EV_NS(Indent(indent + 1)),
            testGrp ? EV_NS(testGrp->Id()) : EV_NS(0));

    fprintf(file, "%sBlock      = %s\n", EV_NS(Indent(indent + 1)), EV_NS(GetBlock()));
    fprintf(file, "%sByPin      = %s\n", EV_NS(Indent(indent + 1)), (_bypin ? "true" : "false"));
    fprintf(file, "%sAlgorithm  = %s\n", EV_NS(Indent(indent + 1)), EV_NS(GetAlgorithm()));
    fprintf(file, "%sFormatter  = %s\n", EV_NS(Indent(indent + 1)), EV_NS(GetFormatter()));
    fprintf(file, "%sByCharTool = %s\n", EV_NS(Indent(indent + 1)),
            (_byCharTool ? "true" : "false"));
    fprintf(file, "%sHalt       = %s\n", EV_NS(Indent(indent + 1)), (_halt ? "true" : "false"));

    fprintf(file, "%sMcl:\n", EV_NS(Indent(indent + 1)));
    _mcl.DebugDump(file, indent + 2);

    fprintf(file, "%sByPlotTool      = %s\n", EV_NS(Indent(indent + 1)),
            (_byPlotTool ? "true" : "false"));
    fprintf(file, "%sReadable        = %s\n", EV_NS(Indent(indent + 1)),
            (_readable ? "true" : "false"));
    fprintf(file, "%sTestFailCount   = %s\n", EV_NS(Indent(indent + 1)),
            (_testFailCount ? "true" : "false"));
    fprintf(file, "%sSinglePointExec = %s\n", EV_NS(Indent(indent + 1)),
            (_singlePointExec ? "true" : "false"));
    fprintf(file, "%sSinglePoint     = %s\n", EV_NS(Indent(indent + 1)),
            EV_NS(_singlePoint.Print()));
    fprintf(file, "%sDataSpace:\n", EV_NS(Indent(indent + 1)));
    _dataSpace.DebugDump(file, indent + 2);

#ifdef PHASE_EXEC_LIB
    if (ev_i_am_utlrt || LtxUnitTestProgram)
        DebugDumpData(file, indent + 1);
#endif

    fprintf(file, "%sEnd of DebugDump of %s, %s\n",
            EV_NS(Indent(indent)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));
}


#ifdef PHASE_EXEC_LIB

namespace {
    //------------------------------------------------------------------------------
    namespace RestoreList {
        std::vector<UNO_Shmoo*> shmoos;

        void add(UNO_Shmoo* shmoo)
        {
            auto itr = std::find(shmoos.begin(), shmoos.end(), shmoo);
            if (itr != shmoos.end())
            {                                // found
                if (itr == shmoos.end() - 1) // last element
                    return;
                shmoos.erase(itr);
            }
            shmoos.push_back(shmoo);
        }

        void restore(UNO_Shmoo* shmoo)
        {
            auto itr = std::find(shmoos.begin(), shmoos.end(), shmoo);
            if (itr != shmoos.end())
            { // found
                shmoo->Restore(true);
                shmoos.erase(itr);
            }
        }

        void restoreAll()
        {
            for (auto itr = shmoos.rbegin(); itr != shmoos.rend(); ++itr)
                (*itr)->Restore(true);
            shmoos.clear();
        }
    }

    //------------------------------------------------------------------------------
    typedef std::vector<UNO_Shmoo::PluginCallback> callbacks_vector_type;
    callbacks_vector_type&                         pluginCallbacks()
    {
        static callbacks_vector_type* instance = new callbacks_vector_type;
        return *instance;
    }

    //------------------------------------------------------------------------------
    const char* failCycle = "Fail Cycle Count";
    class FailCycleSetup
    {
    public:
        FailCycleSetup(bool setup)
            : _enabled(false)
            , _restore(false)
            , _block(0)
        {
            // check if the fail cycle result is registered
            UUT_Block* block = ev_RunTime.GetActiveTestBlock();
            if (!block || !block->CharacterizationResultEnableNameExist(failCycle))
                return;

            if (block->GetCharacterizationResultEnable(failCycle))
                _enabled = true;
            else if (setup)
            { //// Legacy PlotTools support: enable the result if disabled
                _enabled = true;
                _restore = true;
                _block   = block;
                _block->RegisterCharacterizationResultEnable(failCycle, true);
            }

            // to log the first failing cycle
            if (_enabled && UTL_BurstManager::instance()->GetActivePatSetup())
                UTL_SetCaptFirstFailCycle(true);
        }

        ~FailCycleSetup()
        {
            if (_enabled && UTL_BurstManager::instance()->GetActivePatSetup())
                UTL_SetCaptFirstFailCycle(false);

            if (_restore)
                _block->RegisterCharacterizationResultEnable(failCycle, false);
        }

        bool Enabled() const { return _enabled; }

    private:
        bool       _enabled;
        bool       _restore;
        UUT_Block* _block;
    };

    //------------------------------------------------------------------------------
    class BlockEnableSetup
    {
    public:
        BlockEnableSetup()
            : _enable(0)
        {
        }

        ~BlockEnableSetup()
        {
            if (_enable) // restore enable expr if changed
                _enable->Change(_enableSave.c_str());
        }

        void Enable(UUT_Block* block)
        {
            if (block)
            { // enable block if disabled
                Expr* expr = block->GetEnableExpr();
                if (Disabled(expr))
                {
                    _enable     = expr;
                    _enableSave = expr->GetString();
                    expr->Change("TRUE");
                }
            }
        }

    private:
        bool Disabled(const Expr* enable) const
        {
            if (!enable)
                return false;
            if (enable->IsStatusFlagSet(MULTI_VALUED))
            {
                ev_SiteInfo&    sites = EV_CURTP->GetActiveSites();
                ev_SiteIterator itr(sites);
                for (auto site = itr.Start(); !itr.Done(); site = itr.Next())
                    if (enable->GetIntValue(site) == 0)
                        return true;
            }
            return (enable->GetIntValue() == 0);
        }

        Expr*       _enable;
        std::string _enableSave;
    };

    //------------------------------------------------------------------------------
    class PinInfo
    { // pin info for bypin mode
    public:
        PinInfo(UNO_Shmoo& shmoo, bool pinGrpFirst)
            : _bypinAxis(0)
            , _pinGrpFirst(pinGrpFirst)
            , _index(pinGrpFirst ? -1 : 0)
        {
            processByPinMode(shmoo);
            if (_bypinAxis) // set active axis for SetupContext
                ev_RunTime.RegisterShmooAxis(_bypinAxis);
        }

        ~PinInfo()
        {
            if (_ctestPgid.Valid()) // restore to pingrp if ctest pgid set
                _bypinAxis->RestoreFilter(0);
            if (_bypinAxis) // clear active axis for SetupContext
                ev_RunTime.UnRegisterShmooAxis();
        }

        bool setNextPin(UTL::ShmooData& data)
        {
            return (_pinGrpFirst ? setNextForGrpFirst(data) : setNextForPinFirst(data));
        }

        // expected to be called after setNextPin() when _pinGrpFirst is false
        bool isPin() const { return _index <= _pinArr.size(); }

    private:
        EVO_Axis*        _bypinAxis; // axis used for bypin to change pin filter
        EV_Pgid          _ctestPgid; // pgid if changed for current ctest section
        std::vector<int> _pinArr;
        bool             _pinGrpFirst; // to loop pingrp first
        int              _index;

        void processByPinMode(UNO_Shmoo& shmoo);

        // do individual pins first then pingrp if pinGrpFirst if false
        bool setNextForPinFirst(UTL::ShmooData& data)
        {
            int numPins = _pinArr.size();
            if (_index >= numPins + 1) // 1 for pingrp
                return false;          // no more pins

            data.SetPinIndex(_index < numPins ? _index : -1); // -1 for pingrp

            if (_index < numPins) // change to a single pin
                _bypinAxis->ChangeFilter(0, EV_Pgid(_pinArr[_index]).GetName());
            else // restore to pingrp
                restoreToPinGrp(numPins);
            ++_index;
            return true;
        }

        // do pingrp first then individual pins if pinGrpFirst is true
        bool setNextForGrpFirst(UTL::ShmooData& data)
        {
            int numPins = _pinArr.size();
            if (_index >= numPins)
            {
                restoreToPinGrp(numPins);
                return false; // no more pins
            }

            if (numPins > 0)
                data.SetPinIndex(_index);

            if (_index >= 0 && _index < numPins) // change to a single pin
                _bypinAxis->ChangeFilter(0, EV_Pgid(_pinArr[_index]).GetName());
            ++_index;
            return true;
        }

        void restoreToPinGrp(int numPins)
        {
            if (_ctestPgid.Valid()) // change to pins reduced for ctest if exists
                _bypinAxis->ChangeFilter(0, _ctestPgid.GetExprString());
            else if (numPins > 0) // restore to pingrp
                _bypinAxis->RestoreFilter(0);
        }
    };

    //------------------------------------------------------------------------------
    void PinInfo::processByPinMode(UNO_Shmoo& shmoo)
    {
        EVO_Axis* axis = shmoo.GetAxis(0);
        if (!shmoo.GetByPin() || !axis)
            return;

        _bypinAxis = axis;

        // get pgid
        EV_Pgid pgid = axis->GetFilterPgid(0);

        // build a new pgid if per-pin mode and running ctest and
        // there's any pin not belong to the current section
        bool          created  = false;
        EVO_FlowNode* flownode = ev_RunTime.GetEVOFlowNode();
        if (flownode && flownode->IsCTestGroup())
        { // if ctest
            // check for pins not in the context
            int numPins = pgid.NumPins();
            int idx     = 0;
            for (; idx < numPins; ++idx)
            {
                if (!UTL_CTestIsPinInContext(pgid.GetPin(idx)))
                    break;
            }

            // build a new pgid
            if (idx < numPins)
            {
                EV_Pgid newPgid = EV_CURTP->ev_GetCachedPgid();
                for (idx = 0; idx < numPins; ++idx)
                {
                    if (UTL_CTestIsPinInContext(pgid.GetPin(idx)))
                        newPgid += pgid.GetPgid(idx);
                }
                pgid    = newPgid;
                created = true;
            }
        }

        bool bypin = (pgid.NumPins() > 1);

        // change axis pin filter if new pgid is created
        if (created && pgid.Valid())
        {
            axis->SaveFilter(0); // save current filter
            axis->ChangeFilter(0, pgid.GetExprString());
            _ctestPgid = pgid;
        }
        else if (bypin)
            axis->SaveFilter(0); // save current filter

        // get the pin list if bypin mode
        if (bypin)
        {
            int  numPins = 1;
            int* pins    = pgid.GetPinList(numPins);
            for (int idx = 0; idx < numPins; ++idx)
                _pinArr.push_back(pins[idx]);
        }
    }

    //------------------------------------------------------------------------------
    UNO_Shmoo* curShmoo = 0;
    void       shmooErrorHandler()
    {
        UTL_ErrorTrace trace("shmooErrorHandler()");
        UTL_ErrorLog*  log = UTL_ErrorLog::instance();
        if (!log)
            return;

        // set param check fail if critical error
        for (UTL_ErrorInfoBase* err = log->GetError(0); err; err = log->GetError(0))
        {
            // obtain the severity if unit test since it changes
            // UTL_ERR_CRITICAL to UTL_ERR_WARNING for whatever reason
            if (curShmoo && (err->GetSeverity() == UTL_ERR_CRITICAL || LtxUnitTestProgram && UTL_ErrorInfoBase::ObtainSeverity(err->GetCode()) == UTL_ERR_CRITICAL))
                curShmoo->SetParamCheckFail(true, err->GetDisplayMessage());

            log->DeleteError(0);
        }
    }

    class ErrorSetup
    {
    public:
        ErrorSetup(UNO_Shmoo* shmoo)
            : _installed(shmoo != 0)
        {
            if (!shmoo)
                return;
            shmoo->SetParamCheckFail(false);            // clear param check fail
            UTL_InstallErrorHandler(shmooErrorHandler); // install new handler to log param check fail
            curShmoo = shmoo;
        }

        ~ErrorSetup()
        {
            if (!_installed)
                return;
            UTL_UninstallErrorHandler(); // uninstall new error handler
            shmooErrorHandler();         // process any left over error messages
            curShmoo = 0;
        }

    private:
        bool _installed;
    };

    bool atBreakPoint() { return (evR_nest_level > 1 || evR_debugger_nest_level > 1); }

    //------------------------------------------------------------------------------
    void validateCallbackFunction(char* err, int size, const char* name)
    {
        if (!ev_RunTime.GetEVOFlowNode()) // no active flow node
            snprintf(err, size, "Cannot execute Shmoo %s. Not within valid test context "
                                "or at a Breakpoint.",
                     name);
        else if (!UTL_CallbackFunctionStack::ValidCallback() && !inTestBlockContext())
            snprintf(err, size, "Cannot execute Shmoo %s. No CallbackFunction is defined "
                                "and no active test block for the default callback.",
                     name);
    }

    //------------------------------------------------------------------------------
    EV_TESTPROGSTATE notifyStartOfTest()
    {
        // notify legacy tools including TestTool
        EV_TESTPROGSTATE saveState = EV_CURTP->GetState();
        EV_CURTP->NotifyState(EV_TP_RUNNING);
        EV_CURTP->Notify(EV_START_OF_TEST, 0, 0);
        return saveState;
    }

    //------------------------------------------------------------------------------
    void notifyEndOfTest(EV_TESTPROGSTATE saveState)
    {
        // notify legacy tools including TestTool
        if (saveState != EV_TP_END)
        {
            EV_CURTP->NotifyState(saveState);
            EV_CURTP->Notify(EV_END_OF_TEST, 0);
        }
    }

    //------------------------------------------------------------------------------
    class ExecSetup
    {
    public:
        ExecSetup(const UNO_Shmoo& shmoo, bool notify)
            : _shmoo(shmoo)
        {
            _saveState = (notify ? notifyStartOfTest() : EV_TP_END); // notify legacy tools
            EV_CURTP->RegisterGlobalPlotOrMarginObject(_shmoo);      // register for BreakpointCleanup
        }

        ~ExecSetup()
        {
            EV_CURTP->RemovePlotOrMarginObject(_shmoo); // unregister for BreakpointCleanup
            notifyEndOfTest(_saveState);                // notify legacy tools if requested
        }

    private:
        const UNO_Shmoo& _shmoo;
        EV_TESTPROGSTATE _saveState;
    };

    //------------------------------------------------------------------------------
    class DlogSetup
    {
    public:
        DlogSetup()
            : _saveDlog(UTLDatalogMethod::GetMasterControl())
        {
            UTLDatalogMethod::SetMasterControl(true); // disable all datalog
        }

        ~DlogSetup()
        {
            UTLDatalogMethod::SetMasterControl(_saveDlog); // restore datalog
        }

    private:
        bool _saveDlog;
    };
} // namespace

namespace { //// Legacy PlotTools support
    inline double convResult(UTL::TM_RESULT& res) { return (res == UTL::TM_PASS ? 1.0 : 0.0); }

    double getResultVal(unsigned index, const UTL::ShmooData& data,
                        UTL::SITE site, unsigned x, unsigned y, unsigned z)
    {
        switch (data.GetResultType(index))
        {
        case UTL::ShmooData::VALUE_TMResultM: {
            UTL::TM_RESULT res = data.GetTestResultValue(index, site, x, y, z);
            return convResult(res);
        }

        case UTL::ShmooData::VALUE_IntM:
            return data.GetIntValue(index, site, x, y, z);

        case UTL::ShmooData::VALUE_UnsignedM:
            return data.GetUnsignedValue(index, site, x, y, z);

        case UTL::ShmooData::VALUE_FloatM:
            return data.GetFloatValue(index, site, x, y, z);

        case UTL::ShmooData::VALUE_IntM1D: { // use the first value
            const int *start = 0, *stop = 0;
            data.GetIntArrayValue(start, stop, index, site, x, y, z);
            if (start < stop)
                return *start;
        }

        case UTL::ShmooData::VALUE_UnsignedM1D: { // use the first value
            const unsigned *start = 0, *stop = 0;
            data.GetUnsignedArrayValue(start, stop, index, site, x, y, z);
            if (start < stop)
                return *start;
        }

        case UTL::ShmooData::VALUE_FloatM1D: { // use the first value
            const double *start = 0, *stop = 0;
            data.GetFloatArrayValue(start, stop, index, site, x, y, z);
            if (start < stop)
                return *start;
        }
        }
        return 0.0;
    }
} // namespace


//------------------------------------------------------------------------------
boolean UNO_Shmoo::Execute__vtl()
{
    StackContext stkCtx(this);

    if (_singlePointExec && ByPlotTool())
        return ExecuteCoord(_singlePoint.GetCoord(0), _singlePoint.GetCoord(1));

    // validate the execution context and mode & also algorithm
    if (!Validate(true))
        return false;

    ExecutingContext execCtx;

    DlogSetup dlogSetup; // disable datalog & restore when destructed

    // if TEST_GROUP mode and we are not in a flow node, call doExecuteShmooTestGroup
    // which will handle execution when not in a flow node context.
    // TODO: GetActiveTestBlock == nullptr isn't enough, the user could be sitting
    // TODO: at an after test breakpoint. What we really want is to be able to test
    // TODO: whether we are in EVO_FlowNode::ExecuteFlowNode because it calls
    // TODO: ReleaseTestSegmentContext which will error if called recursively
    if (GetTestGroupEnable() && ev_RunTime.GetActiveTestBlock() == nullptr)
    {
        return doExecuteShmooTestGroup(this, ShmooPoints());
    }
    // CallbackFunction mode
    return Exec();
}

//------------------------------------------------------------------------------
void UNO_Shmoo::BreakpointCleanup__vtl(boolean ghostCleanup)
{
    // if ghostCleanup is true, called for ghost is going down
    // otherwise, called after normal shmoo execution in breakpoint
    if (ghostCleanup)
        Restore(false); // restore axes state & tester
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::ExecuteCoord(unsigned x, unsigned y, unsigned z)
{
    return ExecuteCoord(ShmooPoints {{x, y, z}});
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::ExecuteCoord(const ShmooPoints& points)
{
    StackContext     stkCtx(this);
    ExecutingContext execCtx;

    // validate the execution context and mode
    if (!Validate(false))
        return false;

    DlogSetup dlogSetup; // disable datalog & restore when destructed

    // see Note 1) in Execute__vtl
    if (GetTestGroupEnable())
        return doExecuteShmooTestGroup(this, points);

    // CallbackFunction mode
    return ExecCoord(points);
}

//------------------------------------------------------------------------------
UTL::ShmooData& UNO_Shmoo::GetData()
{
    if (!_data)
        _data = new UTL::ShmooData;

    return *_data;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::Restore()
{
    // restore if in the list
    RestoreList::restore(this);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::Restore(bool exec)
{
    // restore axes to the saved state
    bool restored = false;
    int  numAxes  = GetNumAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        EVO_Axis* axis = GetAxis(idx);
        if (axis)
        {
            axis->Cleanup();
            if (axis->RestoreState())
                restored = true;
        }
    }

    // this happens when the same axis is used in multiple shmoos
    // and some other shmoo using the same axis restored first
    if (!restored)
        return;

    // restore tester
    _mcl.Execute();

    // re-execute TestGroup or Callback if requested
    if (exec)
    {
        EV_TESTPROGSTATE saveState = notifyStartOfTest(); // notify legacy tools
        ExecForRestore();
        notifyEndOfTest(saveState); // notify legacy tools
    }
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetParamCheckFail(bool fail, const char* msg)
{
    _paramCheckFail = fail;
    if (fail && !EmptyStr(msg))
        _paramCheckMsg.strcpy(msg, BASE_SHARED_SHMINFO);
    else
        _paramCheckMsg.free();
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::ExecuteTestGroup(const ShmooPoints& points)
{
    if (IsReset())
        return true;

    EVO_FlowNode*       flownode = ev_RunTime.GetEVOFlowNode(); // active flow node
    EVO_SharedFlowNode* testGrp  = GetTestGroup();
    if (!flownode || !testGrp || flownode != testGrp->GetFirstFlowNode())
        return false;

    // get test info
    int       blockIdx, numBlocks;
    EVO_Test* test = GetTestAndBlock(blockIdx, numBlocks);
    if (!test)
        return false;

    BlockEnableSetup blockSetup; // will restore enable if changed

    UTL_UTest* utest = (test->GetType() == EV_UTEST ? static_cast<UTL_UTest*>(test) : 0);
    if (utest)
    {
        // execute blocks before the defined if any
        ExecuteBlocks(utest, 0, blockIdx);

        // set block index to execute: all blocks if no block defined
        utest->SetExecBlockIndex(blockIdx);

        // enable the block if disabled
        blockSetup.Enable(utest->GetBlock(blockIdx));
    }

    // execute shmoo for a test or block
    // false is not to notify legacy tools since done in doExecuteShmooTestGroup()
    bool ret = (points.empty() ? Exec(false) : ExecCoord(points, false));

    // execute remaining blocks
    if (utest)
        ExecuteBlocks(utest, blockIdx + 1, numBlocks);

    return ret;
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::Validate(bool validateAlgorithm, bool noThrow)
{
    // check if shmoo is already running to prevent nested shmoo execution
    // also check if no axes to execute
    if (EV_CURTP->GetLargestPlotOrMarginObjectId() >= 0 || GetNumAxes() == 0)
        return false;

    SetHalt(false); // reset halt

    if (ByPlotTool())
        _readable = false;

    // CharTool  : at breakpoint - supports CallbackFunction
    //             no breakpoint - supports TestGroup/Block
    // TestMethod: only supports CallbackFunction
    // PlotTool/MarginTool: only supports CallbackFunction at a breakppoint

    int  size = 1024;
    char err[size];
    *err = 0;
    if (atBreakPoint())
    {                                    // BreakTool or TestTool breakpoint
        if (evR_debugger_nest_level > 1) // TestTool breakpoint
            snprintf(err, size, "Cannot execute Shmoo at a procedural breakpoint.");
        else if (GetTestGroupEnable())
        {
            // Check that if we are in TestGroup mode, and a testgroup was named that we are in that test group context.
            EVO_FlowNode* flowNode = ev_RunTime.GetEVOFlowNode();
            // if we are in a test group context, it needs to match the selected test group
            if (!GetTestGroupName().empty() && inTestBlockContext() &&
                (!flowNode || (GetTestGroupName() != flowNode->GetName())))
                snprintf(err, size, "Shmoo can only be executed from within named test group: %s", GetName());
            // If the user specified TestGroup mode and did not specify a TestGroup, we need to be running from
            // within a test.
            else if (GetTestGroupName().empty() && !inTestBlockContext())
                snprintf(err, size, "Shmoo using default TestGroup can only be called from within an active test");
        }
        else // CallbackFunction mode
            validateCallbackFunction(err, size, GetName());
    }
    else
    { // not at a breakpoint
        // if (ByCharTool()) { // supports only TestGroup
        //   if (!GetTestGroupEnable())
        //     snprintf(err, size, "Cannot execute Shmoo %s. "
        //              "CallbackFunction is supported only at a Breakpoint.", GetName());
        //   else if (!GetTestGroup()) // TestGroup mode
        //     snprintf(err, size, "Cannot execute Shmoo %s. No TestGroup is defined.", GetName());
        // }
        // else
        if (GetTestGroupEnable()) // supports only CallbackFunction
        {
            if (!GetTestGroup()) // TestGroup mode
                snprintf(err, size, "Cannot execute Shmoo %s. No TestGroup is defined.", GetName());
            //   snprintf(err, size, "Cannot execute Shmoo %s. "
            //            "TestGroup mode is not supported within the test context.", GetName());
        }
        else // CallbackFunction mode
            validateCallbackFunction(err, size, GetName());
    }

    if (validateAlgorithm && !*err)
    {
        UTL::ShmooAlgorithm* algorithm = GetShmooAlgorithm();
        if (!algorithm)
        {
            const char* algName = GetAlgorithm();
            snprintf(err, size, "Cannot execute Shmoo %s for the invalid Algorithm %s.",
                     GetName(), algName ? algName : "");
        }
        else if (algorithm->GetNumberOfSupportedAxes() < GetNumAxes())
            snprintf(err, size, "Cannot execute Shmoo %s. "
                                "Shmoo has more Axes than what Algorithm %s can support.",
                     GetName(), (algorithm ? (const char*)algorithm->GetName() : ""));
    }

    // Verify that if we're in TestGroup mode
    // and we have a block name set, that it exists on the test group
    if (!*err && GetTestGroupEnable())
    {
        int         blockIdx, numBlocks;
        const char* blockName = GetBlock();
        if (blockName && blockName[0])
        {
            EVO_Test* test = GetTestAndBlock(blockIdx, numBlocks);
            if (blockIdx == -1 || !test)
                snprintf(err, size, "Cannot execute Shmoo %s. "
                                    "Test Group mode required a valid Test Group selection.",
                         GetName());
        }
    }

    if (!*err)
        ValidateByPin(err, size); // validate bypin mode

    if (!*err && !GetName()) // ShmooData cannot access UTL::Shmoo if not named
        sprintf(err, "Cannot execute an anonymous Shmoo. Please name the Shmoo.");

    if (!*err) // no errors
        return true;

    if (ByPlotTool())
        SetHalt(true); // Had to do this so the plotViewTool won't be spawn by the plotDataTool.

    if (noThrow)
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, err, PLOT, __FILE__, __LINE__);
    else
        throw std::runtime_error(err);

    return false;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::ValidateByPin(char* err, int size) const
{
    const EVO_Axis* axis = GetAxis(0);
    if (!_bypin || !axis)
        return;

    // needs valid pins
    EV_Pgid pgid = axis->GetFilterPgid(0);
    if (!pgid.Valid() || pgid.NumPins() < 1)
    {
        snprintf(err, size, "Cannot execute Shmoo %s. By-pin mode requires "
                            "the first Axis to have valid pins.",
                 GetName());
        return;
    }

    // per pin with tracking parameters not supported
    int numVariances = axis->GetNumVariances();
    if (numVariances > 1)
    {
        for (int idx = 1; idx < numVariances; ++idx)
        {
            if (axis->GetFilterPgid(idx).Valid())
            {
                snprintf(err, size, "Cannot execute Shmoo %s. Tracking parameters "
                                    "with pins are not supported in by-pin mode.",
                         GetName());
                return;
            }
        }
    }

    // support 2D/3D bypin if only the 1st axis has pins
    int numAxes = GetNumAxes();
    for (int idx = 1; idx < numAxes; ++idx)
    {
        axis = GetAxis(idx);
        if (!axis)
            continue;

        int numVariances = axis->GetNumVariances();
        for (int vIdx = 0; vIdx < numVariances; ++vIdx)
        {
            if (axis->GetFilterPgid(vIdx).Valid())
            {
                snprintf(err, size, "Cannot execute Shmoo %s. By-pin mode requires "
                                    "only the first Axis to have pins.",
                         GetName());
                return;
            }
        }
    }
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::Exec(bool notify)
{
    ExecSetup exec(*this, notify); // setup to complete properly when destructed

    InitExec(); // initialize

    // this saves the current active sites and restores it when destructed
    // also reloads parameters in destruction if CallbackFunction
    RestoreActiveSites activeSites(EV_CURTP->GetActiveSites(), !GetTestGroupEnable());

    // setup for test fail cycle
    FailCycleSetup failCnt(ByPlotTool() && _testFailCount);

    UTL::ShmooAlgorithm* algorithm = GetShmooAlgorithm(); // get algorithm

    { // for PinInfo scoping
        // process bypin to get the pin list & axis. also save the axis pin filter
        PinInfo pinInfo(*this, true);

        SetupMcl(); // setup Mcl using axes

        // setup ShmooData which first cleanup
        UTL::ShmooData& data = GetData();
        UTL::Shmoo      shmoo(GetName());
        data.Setup(shmoo);

        algorithm->Setup(shmoo, data); // setup Algorithm

        //// Legacy PlotTools support: init legacy container
        double max        = (ByPlotTool() ? InitLegacyContainer(data) : 0.0);
        int    plotPoints = 0;
        double percent = 0.0, oldPercent = 0.0, fivePercent = 0.0;

        // init datalog characterization mode to learn
        UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN, _data);

        // if bypin, change axis pin filter for individual pins first then pingroup
        // otherwise, one loop for pingroup
        bool first = true;
        while (!IsReset() && pinInfo.setNextPin(data))
        {
            SaveAxisState(); // save axes state
            SetupAxes(true); // setup axes

            for (algorithm->Begin(); !IsReset() && algorithm->End() != true; algorithm->Next())
            {
                // get coordinates from algorithm & set to ShmooData and axes
                SetupCoordinates(data, *algorithm);

                ExecutePoint(data);         // execute a point & set result
                ExecPluginCallbacks(false); // execute plugin callback functions

                // update legacy container and notify plottools
                if (ByPlotTool())
                    UpdateLegacyContainer(data, max, plotPoints, percent, oldPercent, fivePercent,
                                          failCnt.Enabled());

                // set datalog characterization mode to execute
                if (first)
                {
                    first = false;
                    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, _data);
                }
            }

            Restore(false); // restore axes state & tester
        }
    }

    CompleteExec(algorithm);
    return true;
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::ExecCoord(const ShmooPoints& points, bool notify)
{
    ExecSetup exec(*this, notify); // setup to complete properly when destructed

    InitExec(); // initialize

    // this saves the current active sites and restores it when destructed
    // also reloads parameters in destruction if CallbackFunction
    RestoreActiveSites activeSites(EV_CURTP->GetActiveSites(), !GetTestGroupEnable());

    // setup for test fail cycle
    FailCycleSetup failCnt(ByPlotTool() && _testFailCount);

    bool atBreakpoint = atBreakPoint();

    { // for PinInfo scoping
        // process bypin to get the pin list & axis. also save the axis pin filter
        PinInfo pinInfo(*this, false);

        UTL::ShmooData& data = GetData();
        UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_EXECUTE, _data);

        //// Legacy PlotTools support
        double max        = (ByPlotTool() ? (data.GetMaxPinIndex() + 2) * points.size() : 0.0);
        int    plotPoints = 0;
        double percent = 0.0, oldPercent = 0.0, fivePercent = 0.0;

        // if bypin, change axis pin filter for individual pins first then pingroup
        // otherwise, one loop for pingroup
        while (!IsReset() && pinInfo.setNextPin(data))
        {
            SaveAxisState();  // save axes state
            SetupAxes(false); // setup axes

            for (auto itr = points.begin(); itr != points.end(); ++itr)
            {
                SetupCoordinates(data, *itr); // setup coord of ShmooData & axes
                ExecutePoint(data);           // execute a point
                ExecPluginCallbacks(false);   // execute plugin callback functions

                if (ByPlotTool())
                    UpdateLegacyContainer(data, max, plotPoints, percent, oldPercent, fivePercent,
                                          failCnt.Enabled());
            }

            // leave the state not restored if the last loop for pingrp at a breakpoint.
            // it will be restored when the user pushes the Restore button.
            // if not then restored in the next Shmoo Execute only if plottool or
            // when it goes out of the breakpoint in ghost.
            if (pinInfo.isPin() || !atBreakpoint)
                Restore(false); // restore axes state & tester
            else                // save to be restored later
                RestoreList::add(this);
        }
    }

    CompleteExec(0, !atBreakpoint);
    return true;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::InitExec()
{
    if (ByPlotTool())
    {
        // restore to the state before re-execute point if last execution was single point
        RestoreLastSinglePoint();
        _readable = true;
    }
}

//------------------------------------------------------------------------------
void UNO_Shmoo::CompleteExec(UTL::ShmooAlgorithm* algorithm, bool restored)
{
    // Notify plugin this Shmoo has finished
    ExecPluginCallbacks(true);

    // turn off datalog characterization mode
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_OFF, _data);

    // cleanup algorithm if used
    if (algorithm)
        algorithm->Cleanup();

    // re-execute TestGroup or Callback if axes are restored
    if (restored)
        ExecForRestore();

    // print out formatter output if not executing from chartool nor plottools
    if (!IsReset() && !ByCharTool() && !ByPlotTool())
    {
        UTL::ShmooFormatter* formatter = GetShmooFormatter();
        // Check that the Shmoo is displayAllowable AND the context is Allowable, too
        // Don't want Shmoo or Test info leaking
        // Not messing with GetShmooFormatter as that's customer API
        if (formatter
            && stgcore::PrivacyWrappers::IsDisplayAccessAllowed(this->GetDerivedPrivacy()) // shmoo ok
            && stgcore::PrivacyWrappers::IsDisplayAccessAllowedInContext()                 // test (block) ok
        )
            formatter->Execute(UTL::Shmoo(GetName()));
    }

    if (ByPlotTool())
        Notify(EV_INTERTOOL, EV_CHANGE, 100); // notify legacy plottool 100% execution
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::IsReset() const
{
    return (_halt || abort_execution || tr_sp->reset_flag != EVs_RUN_MODE);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SaveAxisState()
{
    // save current axis state to restore later
    int numAxes = GetNumAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        EVO_Axis* axis = GetAxis(idx);
        if (axis)
            axis->SaveState();
    }
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetupAxes(bool setupInternal)
{
    int numAxes = GetNumAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        EVO_Axis* axis = GetAxis(idx);
        if (axis)
            axis->Setup(setupInternal);
    }
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetupMcl()
{
    EVO_FlowNode* flownode = ev_RunTime.GetEVOFlowNode();
    if (!flownode)
        return;

    _mcl.AddChild(EV_CURTP->GetPTRanges()); // PinType ranges
    _mcl.AddChild(flownode->GetEntryMcl());

    EV_Mcl* setupMcl = ev_RunTime.GetDigitalMcl(); // PatSetup
    if (setupMcl)
        _mcl.AddChild(*setupMcl);

    EV_Mcl* colMcl = ev_RunTime.GetColumnSetupMcl(); // Test Block Levels
    if (colMcl)
        _mcl.AddChild(*colMcl);

    _mcl.ReadyForReduce();

    int numAxes = GetNumAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        EVO_Axis* axis = GetAxis(idx);
        if (axis)
            axis->Reduce(_mcl);
    }

    _mcl.RemoveRPinFilter();
    _mcl.CloseReduce();

    _mcl.DelChild(EV_CURTP->GetPTRanges());
    _mcl.DelChild(flownode->GetEntryMcl());
    if (setupMcl)
        _mcl.DelChild(*setupMcl);
    if (colMcl)
        _mcl.DelChild(*colMcl);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetupCoordinates(UTL::ShmooData& data, const UTL::ShmooAlgorithm& algorithm)
{
    // setup coord of ShmooData and axis
    int numAxes = GetNumAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        // get coordinate from algorithm
        UnsignedM coord = algorithm.GetCoordinate(idx);

        // set coord to ShmooData
        data.SetAxisCoordinate(idx, coord);

        // set coord to axis
        EVO_Axis* axis = GetAxis(idx);
        if (coord.GetDataConfig() == SV_SCALAR_S)
            axis->Execute(coord.GetScalarValue());
        else
        {
            ev_SiteInfo& sites = EV_CURTP->GetActiveSites();
            if (sites.NumberOfSites() == 1)
                axis->Execute(coord[(SITE)sites.GetFirstValidSite()]);
            else
            {
                Expr expr;
                expr.SetOutputExpr();
                expr.Change("#");
                if (BasicVarToOutputExpr(coord, expr))
                    axis->Execute(expr);
            }
        }
    }
}

//------------------------------------------------------------------------------
void UNO_Shmoo::SetupCoordinates(UTL::ShmooData& data, const ShmooPoint& point)
{
    // setup coord of ShmooData and axis
    int numAxes = GetNumAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        EVO_Axis* axis = GetAxis(idx);
        if (axis)
        {
            int coord;
            switch (idx)
            {
            case 0: coord = point.x; break;
            case 1: coord = point.y; break;
            case 2: coord = point.z; break;
            default: continue;
            }

            data.SetAxisCoordinate(idx, coord);
            axis->Execute(coord);
        }
    }
}

//------------------------------------------------------------------------------
EVO_Test* UNO_Shmoo::GetTest() const
{
    EVO_SharedFlowNode* testGrp = GetTestGroup();
    return (testGrp ? static_cast<EVO_Test*>(testGrp->GetExecuteObj()) : 0);
}

//------------------------------------------------------------------------------
EVO_Test* UNO_Shmoo::GetTestAndBlock(int& blockIdx, int& numBlocks) const
{
    blockIdx  = EVT_EXEC_ALL_BLOCKS; // -1
    numBlocks = 0;

    BaseSymbol* exec = GetTest();
    switch (exec->GetType())
    {
    case EV_UTEST: {
        UTL_UTest*  utest = static_cast<UTL_UTest*>(exec);
        const char* block = GetBlock();
        if (!EmptyStr(block))
        {
            int num = utest->GetNumBlocks();
            for (int idx = 0; idx < num; ++idx)
            {
                const char* title = utest->GetTitle(idx);
                if (title && strcmp(title, block) == 0)
                { // found
                    blockIdx  = idx;
                    numBlocks = num;
                    break;
                }
            }
        }
        return utest;
    }

    case EV_CTEST:
        return static_cast<EVO_Test*>(exec);
    }

    return 0;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::ExecuteBlocks(UTL_UTest* test, int start, int end)
{
    if (start >= end)
        return;

    // setup to prevent recursive characterization
    ExecSetup exec(*this, false);

    RestoreActiveSites activeSites(EV_CURTP->GetActiveSites());
    for (int idx = start; idx < end && !IsReset(); ++idx)
    {
        test->SetExecBlockIndex(idx);
        test->Execute();
    }
}

//------------------------------------------------------------------------------
void UNO_Shmoo::ExecutePoint(UTL::ShmooData& data)
{
    // Reset the characterization count at beginning of each point.
    UTLDatalogMethod::SetCharacterizationCounter(0);

    {
        ErrorSetup err(this); // install new error handler and uninstall at destruction
        _mcl.Execute();       // setup tester using changed axes
    }

    // check param check fail caught by error handler
    if (ParamCheckFailed(data))
        return;

    if (GetTestGroupEnable())
        ExecTestGroup(data);
    else
        ExecCallbackFunction();
}

//------------------------------------------------------------------------------
void UNO_Shmoo::ExecForRestore()
{
    DlogSetup dlogSetup; // disable datalog & restore when destructed

    RestoreActiveSites activeSites(EV_CURTP->GetActiveSites());

    if (GetTestGroupEnable())
    {
        EVO_Test* test = GetTest();
        if (test)
            test->Execute();
    }
    else
        ExecCallbackFunction(false);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::ExecTestGroup(UTL::ShmooData& data)
{
    // if the user specified a test group then use it, otherwise use the
    // parent of the current active block
    EVO_Test* test = GetTest();
    if (!test)
    {
        UUT_Block* block = ev_RunTime.GetActiveTestBlock();
        if (block)
            test = block->GetParent();
    }
    if (!test)
    {
        data.SetValue(0, UTL::TMResultM(UTL::TM_NOTEST));
        return;
    }

    // save the active sites and restore when destructed
    // since the test disables sites if failing
    RestoreActiveSites activeSites(EV_CURTP->GetActiveSites());

    {
        ErrorSetup err(this); // install new error handler and uninstall at destruction
        test->Execute();      // execute test
    }

    // check param check fail caught by error handler
    if (ParamCheckFailed(data))
        return;

    // set test result to ShmooData
    Expr*          expr = test->GetResultPtr();
    UTL::TMResultM res(UTL::TM_NOTEST);
    if (expr)
        ExprToBasicVar(*expr, res, EV_CURTP->GetActiveSites(), &typeid(UTL::TM_RESULT));
    data.SetValue(0, res);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::ExecCallbackFunction(bool updateData)
{
    UUT_Block* block = ev_RunTime.GetActiveTestBlock();
    if (block)
    {
        block->LoadParamsIntoExecObj();
    }

    Expr*          resultExpr = 0;
    UTL::TMResultM res(UTL::TM_NOTEST);
    {
        // install new error handler and uninstall at destruction if updateData is true
        ErrorSetup err(updateData ? this : 0);

        if (UTL_CallbackFunctionStack::ValidCallback())
            res = UTL_CallbackFunctionStack::CallCallbackTMResult();
        else if (block)
        { // execute an active block if no callback defined
            block->Execute(EV_CURTP->GetActiveSites());
            resultExpr = block->GetResultExpr();
        }
    }

    if (!updateData)
        return;

    // check param check fail caught by error handler
    UTL::ShmooData& data = GetData();
    if (ParamCheckFailed(data))
        return;

    if (resultExpr)
        ExprToBasicVar(*resultExpr, res, EV_CURTP->GetActiveSites(), &typeid(UTL::TM_RESULT));

    data.SetValue(0, res); // set result to ShmooData
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::ParamCheckFailed(UTL::ShmooData& data)
{
    // check param check fail caught by error handler
    if (_paramCheckFail)
    {
        data.SetValue(0, UTL::TMResultM(UTL::TM_PARAM_FAIL));

        const char* err = GetParamCheckMsg();
        if (!EmptyStr(err))
            data.SetErrorMessage(err);
    }

    return _paramCheckFail;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::ExecPluginCallbacks(bool done)
{
    UTL::Shmoo shmoo(GetName());
    auto&      callbacks = pluginCallbacks();
    for (auto itr = callbacks.begin(); itr != callbacks.end(); ++itr)
        (*itr)(shmoo, done);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::RestoreLastSinglePoint()
{
    // restore to the state before re-execute point
    RestoreList::restoreAll();
}

//------------------------------------------------------------------------------
bool UNO_Shmoo::SetupByPinContext()
{
    EVO_Axis* axis = ev_RunTime.GetActiveShmooAxis();
    if (axis)
    {
        UTL_ExecPinFilter((int)axis->GetFilterPgid(0));
        return true;
    }

    return false;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::RestoreByPinContext()
{
    UTL_ExecPinFilter(-1, true);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::RegisterCallback(PluginCallback callback)
{
    pluginCallbacks().push_back(callback);
}

//------------------------------------------------------------------------------
void UNO_Shmoo::UnregisterCallback(PluginCallback callback)
{
    auto& callbacks = pluginCallbacks();
    callbacks.erase(std::remove(callbacks.begin(), callbacks.end(), callback));
}

//------------------------------------------------------------------------------
UTL::ShmooAlgorithm* UNO_Shmoo::GetShmooAlgorithm() const
{
    const char* name = GetAlgorithm();

    if (EmptyStr(name)) // use the default if not defined
        name = ShmooAlgorithmName::Scan;

    return ShmooAlgorithmManager::GetAlgorithm(name);
}

//------------------------------------------------------------------------------
UTL::ShmooFormatter* UNO_Shmoo::GetShmooFormatter() const
{
    const char* name = GetFormatter();

    if (EmptyStr(name)) // use the default if not defined
        name = "ASCII_STDOUT";

    UTL::ShmooFormatter* formatter = ShmooFormatterManager::GetFormatter(name);
    if (!formatter)
    {
        char buf[1024];
        snprintf(buf, 1024, "Cannot execute invalid ShmooFormatter %s", name);
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, buf, PLOT, __FILE__, __LINE__);
    }

    return formatter;
}

//------------------------------------------------------------------------------
void UNO_Shmoo::DebugDumpData(FILE* file, unsigned int indent) const
{
    if (!_data)
    {
        fprintf(file, "%sShmooData: Null\n", EV_NS(Indent(indent)));
        return;
    }

    const UTL::ShmooData& data = *_data;
    fprintf(file, "%sShmooData:\n", EV_NS(Indent(indent)));

    int resCnt = data.GetResultCount();
    fprintf(file, "%sResultCount = %d\n", EV_NS(Indent(indent + 1)), resCnt);
    for (int idx = 0; idx < resCnt; ++idx)
    {
        const char* type  = "Invalid";
        const char* units = 0;
        switch (data.GetResultType(idx))
        {
        case UTL::ShmooData::VALUE_TMResultM: type = "TMResultM"; break;
        case UTL::ShmooData::VALUE_IntM: type = "IntM"; break;
        case UTL::ShmooData::VALUE_IntM1D: type = "IntM1D"; break;
        case UTL::ShmooData::VALUE_UnsignedM: type = "UnsignedM"; break;
        case UTL::ShmooData::VALUE_UnsignedM1D: type = "UnsignedM1D"; break;
        case UTL::ShmooData::VALUE_FloatM:
            type  = "FloatM";
            units = data.GetResultUnits(idx);
            break;
        case UTL::ShmooData::VALUE_FloatM1D:
            type  = "FloatM1D";
            units = data.GetResultUnits(idx);
            break;
        }
        fprintf(file, "%sResult[%d]: Name = %s, Type = %s, Units = %s\n",
                EV_NS(Indent(indent + 2)), idx,
                EV_NS(data.GetResultName(idx)), type, (units ? units : ""));
    }

    int maxPinIdx = data.GetMaxPinIndex();
    fprintf(file, "%sMaxPinIndex = %d\n", EV_NS(Indent(indent + 1)), maxPinIdx);

    int steps[3] = {1, 1, 1};
    int numAxes  = data.GetNumberOfAxes();
    fprintf(file, "%sNumberOfAxes = %d\n", EV_NS(Indent(indent + 1)), numAxes);
    for (int idx = 0; idx < numAxes; ++idx)
    {
        int max = data.GetMaxAxisCoordinate(idx);
        fprintf(file, "%sMaxAxisCoordinate[%d] = %d\n", EV_NS(Indent(indent + 2)), idx, max);
        steps[idx] = max + 1;
    }

    if (resCnt == 0 || numAxes == 0) // no result
        return;

    // value
    fprintf(file, "%sValues:\n", EV_NS(Indent(indent + 1)));
    for (int pin = -1; pin <= maxPinIdx; ++pin)
        for (int res = 0; res < resCnt; ++res)
            for (int z = 0; z < steps[2]; ++z)
                for (int y = 0; y < steps[1]; ++y)
                    for (int x = 0; x < steps[0]; ++x)
                    {
                        BasicVar var = data.GetValue(res, x, y, z, pin);
                        fprintf(file, "%sValue[Pin:%d Result:%d X:%d Y:%d Z:%d] = %s\n",
                                EV_NS(Indent(indent + 2)), pin, res, x, y, z,
                                (var.Valid() ? (const char*)var.GetText() : "Invalid"));
                    }

    // error message
    fprintf(file, "%sError Messages:\n", EV_NS(Indent(indent + 1)));
    const ev_SiteInfo& sites = EV_CURTP->GetActiveSites();
    for (int pin = -1; pin <= maxPinIdx; ++pin)
    {
        ev_SiteIterator itr(sites);
        for (ev_SiteNumber sitenum = itr.Start(); !itr.Done(); sitenum = itr.Next())
        {
            UTL::SITE site = UTL::SITE(sitenum);
            for (int z = 0; z < steps[2]; ++z)
                for (int y = 0; y < steps[1]; ++y)
                    for (int x = 0; x < steps[0]; ++x)
                    {
                        if (data.GetTestResultValue(0, site, x, y, z, pin) == UTL::TM_PARAM_FAIL)
                        {
                            const char* err = data.GetErrorMessage(site, x, y, z, pin);
                            if (err && *err)
                                fprintf(file, "%sError[Pin:%d Site: %d X:%d Y:%d Z:%d] = %s\n",
                                        EV_NS(Indent(indent + 2)), pin, sitenum, x, y, z, err);
                        }
                    }
        }
    }
}


////////////////////////////////////////////////////////////////////////////////
// Start of Legacy PlotTools support
//  To be deleted once the new CharacterizationTool is available
////////////////////////////////////////////////////////////////////////////////

double UNO_Shmoo::InitLegacyContainer(const UTL::ShmooData& data)
{
    // clear previous data space
    EVO_DataSpace& dataSpace = GetDataSpace();
    ExprType       type(EXPR_ANY);
    dataSpace.ChangeDataType(type);

    // setup max point
    EVO_Coord maxPoint = EVO_Coord::Origin;
    int       numAxes  = data.GetNumberOfAxes();

    // plottool can handle upto two axes only
    if (numAxes > 2)
        numAxes = 2;

    for (int idx = 0; idx < numAxes; ++idx)
    {
        int numSteps = data.GetMaxAxisCoordinate(idx);
        maxPoint.SetCoord(idx, numSteps);
    }

    // init data space
    if (maxPoint.GetIntVolume() > 0)
    { // has data
        // if test fail count is enabled set to the integer type
        // otherwise set to the default boolean
        ExprType etype(_testFailCount ? EXPR_INTEGER : EXPR_BOOLEAN);

        dataSpace.ChangeDataType(etype);
        dataSpace.ChangeMaxPoint(maxPoint);
    }

    return maxPoint.GetIntVolume();
}

void UNO_Shmoo::UpdateLegacyContainer(const UTL::ShmooData& data,
                                      double max, int& points, double& percent,
                                      double& oldPercent, double& fivePercent,
                                      bool failCycleEnabled)
{
    // in plottools only displayable site is used & has no bypin mode
    UTL::SITE site = UTL::SITE(EV_CURTP->GetDisplayableSite());

    // get current coordinates
    unsigned x       = 0;
    unsigned y       = 0;
    unsigned z       = 0;
    int      numAxes = data.GetNumberOfAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        unsigned coord = data.GetAxisCoordinate(idx)[site];
        switch (idx)
        {
        case 0: x = coord; break;
        case 1: y = coord; break;
        case 2: z = coord; break;
        default: break;
        }
    }

    // get test result
    UTL::TM_RESULT res = UTL::TM_NOTEST;
    if (data.IsValueValid(0, site, x, y, z))
        res = data.GetTestResultValue(0, site, x, y, z);

    double resultVal = 0.0;
    if (_testFailCount)
    { // test fail count enabled
        if (res != UTL::TM_PASS && failCycleEnabled)
        { // get fail count if test failed
            unsigned resultIdx = data.GetResultIndex(failCycle);

            // get test fail count value if valid result exists
            if (resultIdx < data.GetResultCount() && data.IsValueValid(resultIdx, site, x, y, z))
                resultVal = getResultVal(resultIdx, data, site, x, y, z);
        }
        else if (res == UTL::TM_PASS)
            resultVal = INT_MAX;
    }
    else
        resultVal = convResult(res);

    // set param check fail & result value
    EVO_DataSpace& dataSpace = GetDataSpace();
    EVO_Coord      coord(x, y); // plottool can handle upto two axes only
    dataSpace.SetParameterCheck(res == UTL::TM_PARAM_FAIL, coord);
    dataSpace.SetValue(resultVal, coord);

    // notify plottool
    oldPercent = percent;
    percent    = ++points / max;
    fivePercent += percent - oldPercent;
    if (fivePercent >= 0.05)
    {
        Notify(EV_INTERTOOL, EV_CHANGE, (int16)(percent * 100.0));
        while (fivePercent >= 0.05)
            fivePercent -= 0.05;
    }
}

#endif // PHASE_EXEC_LIB
