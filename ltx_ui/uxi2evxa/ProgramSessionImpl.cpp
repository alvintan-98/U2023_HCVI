#include <string.h>
#include "ProgramSessionImpl.h"
#include "BridgeStateNotification.h"
#include "StatePublisherImpl.h"
#include "common.h"
#include "evxa/MutexSupport.hxx"

using namespace std;
using namespace LTXC;


extern ProgramControl*          programControl;
extern BridgeStateNotification* stateNotification;
extern StatePublisherImpl*      statePublisher;


ProgramSessionImpl::ProgramSessionImpl()
{
}


ProgramSessionImpl::~ProgramSessionImpl()
{
}

string ProgramSessionImpl::GetLoadTime()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string result = programControl->getStartTime();
    throwIfStatusNotOk(programControl);
    return result;
}

void ProgramSessionImpl::AbortLoad()
{
    stateNotification->clearProgramUnloaded();

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->abortLoad(EVXA::NO_WAIT, 0);
    throwIfStatusNotOk(programControl);
}

void ProgramSessionImpl::Unload()
{
    stateNotification->clearProgramUnloaded();

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->unload(EVXA::NO_WAIT, 0, false);
    throwIfStatusNotOk(programControl);
}

void ProgramSessionImpl::Overlay(string&& ProgramName, bool AutoCompile, bool AutoBins, bool Extref, bool Wait)
{
    stateNotification->clearProgramReady();

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->overlay(ProgramName.c_str(), AutoCompile, AutoBins,
                            Extref, EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isProgramReady);
}


void ProgramSessionImpl::Save(string&& ProgramName, bool NoPrompt)
{
    string save_cmd = ProgramName;
#if UNISON_RELEASE >= 1709
    if (NoPrompt)
        save_cmd += " -justSave";
#endif

    stateNotification->clearProgramSaved();

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->save(save_cmd.c_str(), EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    stateNotification->waitFor(&BridgeStateNotification::isProgramSaved);
}


void ProgramSessionImpl::Reset()
{
    programControl->reset("");
    throwIfStatusNotOk(programControl);
}


vector<bool> ProgramSessionImpl::GetLoadedSites()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    int array_size = programControl->getNumberOfLoadedSites();
    throwIfStatusNotOk(programControl);

    vector<bool> loadedSites(array_size);
    loadedSites[0] = false; // Unused, but initialize for valgrind

    int* site_array = programControl->getLoadedSites();
    throwIfStatusNotOk(programControl);

    for (int i = 1; i < array_size; i++)
        loadedSites[i] = !!site_array[i];

    return loadedSites;
}


void ProgramSessionImpl::SetSelectedSites(vector<bool>&& Sites)
{
    int array_size = Sites.size();
    int site_array[array_size];

    site_array[0] = 0; // Unused, but initialize for valgrind
    for (int i = 1; i < array_size; i++)
        site_array[i] = Sites[i];

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setSelectedSites(array_size, site_array);
    throwIfStatusNotOk(programControl);
}


vector<bool> ProgramSessionImpl::GetSelectedSites()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    // this should really be the maxsite of the adapterboard, but EVXA doesn't
    // have a way to get that information.  So we'll just use the number of
    // loaded sites.
    int array_size = programControl->getNumberOfLoadedSites();
    int selected_sites_size = programControl->getNumberOfSelectedSites();
    throwIfStatusNotOk(programControl);

    vector<bool> selectedSites(array_size);
    selectedSites[0] = false; // Unused, but initialze for valgrind

    int* site_array = programControl->getSelectedSites();
    throwIfStatusNotOk(programControl);

    for (int i = 1; i < selected_sites_size; i++)
        selectedSites[i] = !!site_array[i];

    return selectedSites;
}


void ProgramSessionImpl::ExecuteFocusCal()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->recalibrateTester();
    throwIfStatusNotOk(programControl);
}


void ProgramSessionImpl::Start()
{
    stateNotification->clearProgramReady();

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->start(EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);
}


void ProgramSessionImpl::Restart(bool Wait)
{
    stateNotification->clearProgramReady();

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->restart(EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isProgramReady);
}

bool ProgramSessionImpl::IsRunning()
{
    if (stateNotification->programServerUp())
        return statePublisher->GetTesterStateHistory().isRunning;
    return false;
}

void ProgramSessionImpl::SetProgramName(string&& ObjName)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    std::string objectName(std::move(ObjName));
    // setProgramName in ProgramControl is declared incorrectly and we can't change it for compatibility reasons
    programControl->setProgramName(const_cast<char*>(("'" + objectName + "'").c_str()));
    throwIfStatusNotOk(programControl);
}

static evo_flow_entry_point getEvoFep(LTXC::Uxi::FlowEntryPoint Entry)
{
    switch (Entry)
    {
    case LTXC::Uxi::FlowEntryPoint::OnStart: return EVOF_ON_START;
    case LTXC::Uxi::FlowEntryPoint::OnRestart: return EVOF_ON_RESTART;
    case LTXC::Uxi::FlowEntryPoint::OnLoad: return EVOF_ON_LOAD;
    case LTXC::Uxi::FlowEntryPoint::OnUnload: return EVOF_ON_UNLOAD;
    case LTXC::Uxi::FlowEntryPoint::OnReset: return EVOF_ON_RESET;
    case LTXC::Uxi::FlowEntryPoint::OnRuntimeError: return EVOF_ON_RUNTIME_ERROR;
    case LTXC::Uxi::FlowEntryPoint::OnHalt: return EVOF_ON_HALT;
    case LTXC::Uxi::FlowEntryPoint::OnFault: return EVOF_ON_FAULT;
    case LTXC::Uxi::FlowEntryPoint::OnPowerDown: return EVOF_ON_POWERDOWN;
    case LTXC::Uxi::FlowEntryPoint::OnBeginLot: return EVOF_ON_BEGIN_LOT;
    case LTXC::Uxi::FlowEntryPoint::OnEndLot: return EVOF_ON_END_LOT;
    case LTXC::Uxi::FlowEntryPoint::OnDebug: return EVOF_ON_DEBUG;
    case LTXC::Uxi::FlowEntryPoint::OnGpibSrq: return EVOF_ON_GPIB_SRQ;
    case LTXC::Uxi::FlowEntryPoint::OnInitFlow: return EVOF_ON_INIT_FLOW;
    case LTXC::Uxi::FlowEntryPoint::OnAfterBin: return EVOF_ON_AFTER_BIN;
    case LTXC::Uxi::FlowEntryPoint::StartOfWafer: return EVOF_START_OF_WAFER;
    case LTXC::Uxi::FlowEntryPoint::EndOfWafer: return EVOF_END_OF_WAFER;
    case LTXC::Uxi::FlowEntryPoint::BinOverflow: return EVOF_BIN_OVERFLOW;
    case LTXC::Uxi::FlowEntryPoint::Suspend: return EVOF_SUSPEND;
    case LTXC::Uxi::FlowEntryPoint::Resume: return EVOF_RESUME;
    case LTXC::Uxi::FlowEntryPoint::UserCal: return EVOF_USR_CAL;
#if UNISON_RELEASE >= 510
    case LTXC::Uxi::FlowEntryPoint::OnEndOfSite: return EVOF_ON_END_OF_SITE;
#endif
    case LTXC::Uxi::FlowEntryPoint::UserDef0: return EVOF_USR_DEF_0;
    case LTXC::Uxi::FlowEntryPoint::UserDef1: return EVOF_USR_DEF_1;
    case LTXC::Uxi::FlowEntryPoint::UserDef2: return EVOF_USR_DEF_2;
    case LTXC::Uxi::FlowEntryPoint::UserDef3: return EVOF_USR_DEF_3;
    case LTXC::Uxi::FlowEntryPoint::UserDef4: return EVOF_USR_DEF_4;
    case LTXC::Uxi::FlowEntryPoint::UserDef5: return EVOF_USR_DEF_5;
    case LTXC::Uxi::FlowEntryPoint::UserDef6: return EVOF_USR_DEF_6;
    case LTXC::Uxi::FlowEntryPoint::UserDef7: return EVOF_USR_DEF_7;
    case LTXC::Uxi::FlowEntryPoint::UserDef8: return EVOF_USR_DEF_8;
    case LTXC::Uxi::FlowEntryPoint::UserDef9: return EVOF_USR_DEF_9;
    default: return EVOF_NOT_ENTRY_POINT;
    }
}


void ProgramSessionImpl::ExecuteFlow(Uxi::FlowEntryPoint Entry, bool Wait)
{
    stateNotification->clearProgramReady();

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    evo_flow_entry_point evo_fep = getEvoFep(Entry);
    programControl->executeFlow(evo_fep, EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isProgramReady);
}

void ProgramSessionImpl::ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint Entry , bool Wait )
{
    stateNotification->clearProgramReady();

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    evo_flow_entry_point evo_fep = getEvoFep(Entry);
    programControl->executeTestFlow(evo_fep, EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isProgramReady);
}

int32_t ProgramSessionImpl::OpenTool(string&& ToolName)
{
    EVX_Tool evx_tool;
    if (ToolName == "axisTool")
        evx_tool = EVX_axis;
    else if (ToolName == "binTool")
        evx_tool = EVX_bin;
    else if (ToolName == "configurationTool")
        evx_tool = EVX_config;
    else if (ToolName == "dataViewer")
        evx_tool = EVX_dataviewer;
    else if (ToolName == "packageTool")
        evx_tool = EVX_device;
    else if (ToolName == "errorTool")
        evx_tool = EVX_error;
    else if (ToolName == "expressionTool")
        evx_tool = EVX_expr;
    else if (ToolName == "flowTool")
        evx_tool = EVX_flow;
    else if (ToolName == "hardwareTool")
        evx_tool = EVX_hardware;
    else if (ToolName == "levelsTool")
        evx_tool = EVX_levels;
    else if (ToolName == "logTool")
        evx_tool = EVX_log;
    else if (ToolName == "methodTool")
        evx_tool = EVX_method;
    else if (ToolName == "MicroFlowTool")
        evx_tool = EVX_microflow;
    else if (ToolName == "objectManagerTool")
        evx_tool = EVX_objectmanager;
    else if (ToolName == "operatorTool")
        evx_tool = EVX_operator;
    else if (ToolName == "patternTool")
        evx_tool = EVX_pattern;
    /*else if (ToolName == "patternTool")
        evx_tool = EVX_pattern_edit;*/
    else if (ToolName == "dticon -file")
        evx_tool = EVX_photo_edit;
    else if (ToolName == "plotDataTool")
        evx_tool = EVX_plot_data;
    else if (ToolName == "plotViewTool")
        evx_tool = EVX_plot_view2d;
    else if (ToolName == "PatternSequenceTool")
        evx_tool = EVX_pseq;
    else if (ToolName == "specTool")
        evx_tool = EVX_spec;
    else if (ToolName == "testTool")
        evx_tool = EVX_test;
    else if (ToolName == "triggerTool")
        evx_tool = EVX_trigger;
    else if (ToolName == "varyTool")
        evx_tool = EVX_vary;
    else if (ToolName == "captureTool")
        evx_tool = EVX_wf_capture;
    else if (ToolName == "wafermapTool")
        evx_tool = EVX_wafer;
    else if (ToolName == "waveformTool")
        evx_tool = EVX_waveform;
    else if (ToolName == "wfcellTool")
        evx_tool = EVX_wfcell;
    else if (ToolName == "pinStateTool")
        evx_tool = EVX_pinstate;
    else if (ToolName == "marginTool")
        evx_tool = EVX_margin;
    else if (ToolName == "exprContextTool")
        evx_tool = EVX_expr_context;
    else if (ToolName == "breakTool")
        evx_tool = EVX_break;
    else if (ToolName == "memoryTool")
        evx_tool = EVX_memory;
    else if (ToolName == "bitmapTool")
        evx_tool = EVX_bitmap;
    else if (ToolName == "xterm")
        evx_tool = EVX_reserved;
    else if (ToolName == "patternDebugTool")
        evx_tool = EVX_pattern_debug;
    else if (ToolName == "graphicalDebugTool")
        evx_tool = EVX_gdt;
    else if (ToolName == "patternSetupTool")
        evx_tool = EVX_psetup;
#if UNISON_RELEASE >= 420
    else if (ToolName == "TestTool")
        evx_tool = EVX_ide;
#endif
    else if (ToolName == "spareTool10")
        evx_tool = EVX_spare_10;
    else if (ToolName == "awt")
        evx_tool = EVX_awt;
    else if (ToolName == "localEditor")
        evx_tool = EVX_local_editor;
    else if (ToolName == "realTimeStats")
        evx_tool = EVX_rts;
#if UNISON_RELEASE >= 420
    else if (ToolName == "smcplus")
        evx_tool = EVX_smcplus;
#endif
    else
        throw runtime_error("ProgramSessionImpl::OpenTool: Failed to convert string to EVX_Tool.");

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->startTool(evx_tool, 1, (char*)"", (char*)"", (char*)"");
    throwIfStatusNotOk(programControl);

    return 0;
}


int32_t ProgramSessionImpl::OpenObject(string&& ObjectName)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_Tool evx_tool = EVX_last_tool;
    programControl->startTool(evx_tool, 1, (char*)"", (char*)"", (char*)ObjectName.data());
    throwIfStatusNotOk(programControl);

    return 0;
}


void ProgramSessionImpl::Pause()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->pause();
    throwIfStatusNotOk(programControl);
}


void ProgramSessionImpl::Resume()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->resume();
    throwIfStatusNotOk(programControl);
}


bool ProgramSessionImpl::IsPaused()
{
    if (stateNotification->programServerUp())
        return statePublisher->GetTesterStateHistory().isRobotPaused;
    return false;
}


void ProgramSessionImpl::SetExpression(string&& Name, string&& Value)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setExpression(Name.c_str(), Value.c_str());
    throwIfStatusNotOk(programControl);
}

void ProgramSessionImpl::SetExpressionMultisite(std::string&& Name, std::vector<std::string>&& Values)
{
    // mulitsite setExpression exprValues are sized for number of selected sites +1.
    // and start at index 1 (sites are 1-based).
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setExpression(Name, Values);
    throwIfStatusNotOk(programControl);
}

string ProgramSessionImpl::GetExpression(string&& Name, Uxi::ExpressionDisplayMode DisplayMode)
{
    EVX_EXPR_DISPLAY_MODE edisplayMode = EVX_SHOW_EXPRESSION;

    // We do not want a default case in this switch statement so that we
    // will explictly get compile errors if new enums have been added.

    switch (DisplayMode)
    {
    case LTXC::Uxi::ExpressionDisplayMode::Expression:
        edisplayMode = EVX_SHOW_EXPRESSION;
        break;
    case LTXC::Uxi::ExpressionDisplayMode::Value:
        edisplayMode = EVX_SHOW_VALUE;
        break;
    case LTXC::Uxi::ExpressionDisplayMode::MultiValue:
        edisplayMode = EVX_SHOW_MULTI_VALUE;
        break;
    case LTXC::Uxi::ExpressionDisplayMode::MultiRange:
        edisplayMode = EVX_SHOW_MULTI_RANGE;
        break;
    }

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    const char* exprValue = programControl->getExpression(Name.c_str(), edisplayMode);

    throwIfStatusNotOk(programControl);
    return exprValue;
}


string ProgramSessionImpl::TranslateExprString(string&& Name)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    char* exprValue = programControl->translate_expr_string((char*)Name.c_str());

    throwIfStatusNotOk(programControl);
    return exprValue;
}


void ProgramSessionImpl::SetOpVars(vector<Uxi::OpVarStruct>&& OpVars)
{
    int          length    = OpVars.size();
    OpVarStruct* opVarList = new OpVarStruct[length];
    for (int i = 0; i < length; i++)
    {
        opVarList[i].name             = strdup(OpVars[i].name.c_str());
        opVarList[i].value_expression = strdup(OpVars[i].valueExpression.c_str());
        opVarList[i].value_value      = strdup(OpVars[i].valueValue.c_str());
        opVarList[i].value_multivalue = strdup(OpVars[i].valueMultivalue.c_str());
        opVarList[i].value_multirange = strdup(OpVars[i].valueMultirange.c_str());
        opVarList[i].comment          = strdup(OpVars[i].comment.c_str());
        opVarList[i].direction        = (int)OpVars[i].direction;
        opVarList[i].mode             = (int)OpVars[i].mode;
        opVarList[i].internal         = OpVars[i].internal;
    }

    stateNotification->clearOpVarSet();

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();
    status = programControl->setOpVarList(opVarList, length);

    for (int i = 0; i < length; i++)
    {
        free(opVarList[i].name);
        free(opVarList[i].value_expression);
        free(opVarList[i].value_value);
        free(opVarList[i].value_multivalue);
        free(opVarList[i].value_multirange);
        free(opVarList[i].comment);
    }

    throwIfStatusNotOk(programControl);

    stateNotification->waitFor(&BridgeStateNotification::isOpVarSet);

    delete[] opVarList;
}


vector<Uxi::OpVarStruct> ProgramSessionImpl::GetOpVars()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    int length = programControl->getNumOpVars();
    throwIfStatusNotOk(programControl);

    OpVarStruct* opVarList;
    opVarList = programControl->getOpVarList();
    throwIfStatusNotOk(programControl);

    vector<LTXC::Uxi::OpVarStruct> opVars(length);

    for (int i = 0; i < length; i++)
    {
        opVars[i].name            = opVarList[i].name;
        opVars[i].valueExpression = opVarList[i].value_expression;
        opVars[i].valueValue      = opVarList[i].value_value;
        opVars[i].valueMultivalue = opVarList[i].value_multivalue;
        opVars[i].valueMultirange = opVarList[i].value_multirange;
        opVars[i].comment         = opVarList[i].comment;
        opVars[i].direction       = (Uxi::OpVarDirection)opVarList[i].direction;
        opVars[i].mode            = (Uxi::OpVarMode)opVarList[i].mode;
        opVars[i].internal        = opVarList[i].internal;

        delete[] opVarList[i].name;
        delete[] opVarList[i].value_expression;
        delete[] opVarList[i].value_value;
        delete[] opVarList[i].value_multivalue;
        delete[] opVarList[i].value_multirange;
        delete[] opVarList[i].comment;
    }

    delete[] opVarList;
    return opVars;
}


void ProgramSessionImpl::SetFunctionFailcount(string&& Failcount)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setFunctionFailcount(Failcount.c_str());
    throwIfStatusNotOk(programControl);
}


string ProgramSessionImpl::GetFunctionFailcount()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    const char* failCount = programControl->getFunctionFailcount();

    throwIfStatusNotOk(programControl);
    return failCount;
}


void ProgramSessionImpl::SetFlowPolicy(LTXC::Uxi::FlowPolicy Policy)
{
    EVX_FlowPolicy policy = EVX_FlowPolicyFastBin;
    switch (Policy)
    {
    case LTXC::Uxi::FlowPolicy::FastBin: policy = EVX_FlowPolicyFastBin; break;
    case LTXC::Uxi::FlowPolicy::RunToEnd: policy = EVX_FlowPolicyRunToEnd; break;
    case LTXC::Uxi::FlowPolicy::OverrideFails: policy = EVX_FlowPolicyOverrideFails; break;
    case LTXC::Uxi::FlowPolicy::OverrideTrigger: policy = EVX_FlowPolicyOverrideTrigger; break;
    }

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setFlowPolicy(policy);
    throwIfStatusNotOk(programControl);
}


LTXC::Uxi::FlowPolicy ProgramSessionImpl::GetFlowPolicy()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_FlowPolicy policy = programControl->getFlowPolicy();
    throwIfStatusNotOk(programControl);

    switch (policy)
    {
    case EVX_FlowPolicyFastBin:
        return LTXC::Uxi::FlowPolicy::FastBin;
    case EVX_FlowPolicyRunToEnd:
        return LTXC::Uxi::FlowPolicy::RunToEnd;
    case EVX_FlowPolicyOverrideFails:
        return LTXC::Uxi::FlowPolicy::OverrideFails;
    case EVX_FlowPolicyOverrideTrigger:
        return LTXC::Uxi::FlowPolicy::OverrideTrigger;
    }

    throw runtime_error("Unknown return value");
}


void ProgramSessionImpl::SetBreak(LTXC::Uxi::DatalogFilter Filter)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setBreak(convertUxiToEvxa(Filter));
    throwIfStatusNotOk(programControl);
}


LTXC::Uxi::DatalogFilter ProgramSessionImpl::GetBreak()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_Filter filter = programControl->getBreak();
    throwIfStatusNotOk(programControl);

    return convertEvxaToUxi(filter);
}


void ProgramSessionImpl::SetTrace(LTXC::Uxi::DatalogFilter Filter)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setTrace(convertUxiToEvxa(Filter));
    throwIfStatusNotOk(programControl);
}


LTXC::Uxi::DatalogFilter ProgramSessionImpl::GetTrace()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_Filter filter = programControl->getTrace();
    throwIfStatusNotOk(programControl);

    return convertEvxaToUxi(filter);
}


void ProgramSessionImpl::SetOverride(LTXC::Uxi::DatalogFilter Filter)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setOverride(convertUxiToEvxa(Filter));
    throwIfStatusNotOk(programControl);
}


LTXC::Uxi::DatalogFilter ProgramSessionImpl::GetOverride()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_Filter filter = programControl->getOverride();
    throwIfStatusNotOk(programControl);

    return convertEvxaToUxi(filter);
}


vector<string> ProgramSessionImpl::GetBreakpointNames()
{
#if UNISON_RELEASE >= 432
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_BREAKPOINT_LIST list = programControl->getBreakpointList();
    throwIfStatusNotOk(programControl);

    vector<string> names;
    for (auto it = list.begin(); it != list.end(); ++it)
        names.push_back(it->name);

    return names;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


void ProgramSessionImpl::EnableBreakpoint(string&& Name, bool Enabled)
{
#if UNISON_RELEASE >= 432
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setBreakpointStatus(Name.c_str(), Enabled);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


bool ProgramSessionImpl::IsBreakpointEnabled(string&& Name)
{
#if UNISON_RELEASE > 184
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enabled = programControl->getBreakpointStatus(Name.c_str());
    throwIfStatusNotOk(programControl);

    return enabled;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


static EVX_COMMENT_TYPE convertUxiToEvxa(LTXC::Uxi::CommentType Type)
{
    EVX_COMMENT_TYPE evxaType = EVX_CommentProgramHeader;
    ;

    // We do not want a default case in this switch statement so that we
    // will explictly get compile errors if new enums have been added.

    switch (Type)
    {
    case Uxi::CommentType::CommentProgramHeader:
        evxaType = EVX_CommentProgramHeader;
        break;
    case Uxi::CommentType::CommentProgramComment:
        evxaType = EVX_CommentProgramComment;
        break;
    case Uxi::CommentType::CommentDatalogHeader:
        evxaType = EVX_CommentDatalogHeader;
        break;
    case Uxi::CommentType::CommentDatalogComment:
        evxaType = EVX_CommentDatalogComment;
        break;
    case Uxi::CommentType::CommentSummaryHeader:
        evxaType = EVX_CommentSummaryHeader;
        break;
    case Uxi::CommentType::CommentSummaryComment:
        evxaType = EVX_CommentSummaryComment;
        break;
    case Uxi::CommentType::CommentInitializationHeader:
        evxaType = EVX_CommentInitializationHeader;
        break;
    case Uxi::CommentType::CommentInitializationComment:
        evxaType = EVX_CommentInitializationComment;
        break;
    }

    return evxaType;
}


void ProgramSessionImpl::SetComment(LTXC::Uxi::CommentType Type, string&& Comment)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setComments(convertUxiToEvxa(Type), Comment.c_str());
    throwIfStatusNotOk(programControl);
}


string ProgramSessionImpl::GetComment(LTXC::Uxi::CommentType Type)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string comment = programControl->getComments(convertUxiToEvxa(Type));
    throwIfStatusNotOk(programControl);

    return comment;
}


void ProgramSessionImpl::SetCounter(int32_t Counter, int32_t Value)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setCounterValue(Counter, Value);
    throwIfStatusNotOk(programControl);
}


vector<int32_t> ProgramSessionImpl::GetCounters()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    int numCounters = programControl->getNumberCounters();
    throwIfStatusNotOk(programControl);

    vector<int32_t> counters;
    for (int i = 0; i < numCounters; ++i)
    {
        counters.push_back(programControl->getCounterValue(i));
        throwIfStatusNotOk(programControl);
    }

    return counters;
}


void ProgramSessionImpl::EnablePerformanceState(LTXC::Uxi::PerformanceState State, bool Enable)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    switch (State)
    {
    case Uxi::PerformanceState::PerformanceParameter:
        programControl->setPerformanceState(EVX_PerformanceParameter, Enable);
        break;
    case Uxi::PerformanceState::PerformanceOverrideConfiguration:
        programControl->setPerformanceState(EVX_PerformanceOverrideConfiguration, Enable);
        break;
    case Uxi::PerformanceState::PerformanceFlownodeSpecs:
        programControl->setPerformanceState(EVX_PerformanceFlownodeSpecs, Enable);
        break;
    case Uxi::PerformanceState::PerformanceUseStoredStates:
        programControl->setPerformanceState(EVX_PerformanceUseStoredStates, Enable);
        break;
    case Uxi::PerformanceState::PerformanceShowAllExecTime:
        programControl->setShowAllExecTime(Enable);
        break;
    case Uxi::PerformanceState::PerformancePatternSequenceCache:
        programControl->setPerformanceState(EVX_PerformancePseqCache, Enable);
        break;
    case Uxi::PerformanceState::PerformanceTpaLoadFlag:
        programControl->setPerformanceState(EVX_PerformanceTpaLoadFlag, Enable);
        break;
    case Uxi::PerformanceState::PerformanceBackgroundExecution:
        if (Enable)
            programControl->enableMainBackgroundResults();
        else
            programControl->disableMainBackgroundResults();
        break;
#if UNISON_RELEASE >= 510
    case Uxi::PerformanceState::PerformanceTransientCurrentDetect:
        programControl->setTransientDetect("CurrentEnable", Enable);
        break;
    case Uxi::PerformanceState::PerformanceTransientVoltageDetect:
        programControl->setTransientDetect("VoltageEnable", Enable);
#endif
        break;
    default:
        throwUnsupportedError(__PRETTY_FUNCTION__);
        break;
    }

    throwIfStatusNotOk(programControl);
}


bool ProgramSessionImpl::IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState State)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enabled = false;

    switch (State)
    {
    case Uxi::PerformanceState::PerformanceParameter:
        enabled = programControl->getPerformanceState(EVX_PerformanceParameter);
        break;
    case Uxi::PerformanceState::PerformanceOverrideConfiguration:
        enabled = programControl->getPerformanceState(EVX_PerformanceOverrideConfiguration);
        break;
    case Uxi::PerformanceState::PerformanceFlownodeSpecs:
        enabled = programControl->getPerformanceState(EVX_PerformanceFlownodeSpecs);
        break;
    case Uxi::PerformanceState::PerformanceUseStoredStates:
        enabled = programControl->getPerformanceState(EVX_PerformanceUseStoredStates);
        break;
    case Uxi::PerformanceState::PerformanceShowAllExecTime:
        enabled = programControl->getShowAllExecTime();
        break;
    case Uxi::PerformanceState::PerformancePatternSequenceCache:
        enabled = programControl->getPerformanceState(EVX_PerformancePseqCache);
        break;
    case Uxi::PerformanceState::PerformanceTpaLoadFlag:
        enabled = programControl->getPerformanceState(EVX_PerformanceTpaLoadFlag);
        break;
    case Uxi::PerformanceState::PerformanceBackgroundExecution:
        enabled = programControl->getMainBackgroundResults();
        throwIfStatusNotOk(programControl);
        break;
    case Uxi::PerformanceState::PerformanceTransientCurrentDetect:
#if UNISON_RELEASE >= 510
        enabled = programControl->getTransientDetect("CurrentEnable");

        // Added due to a bug: IPC_MSG::close_read, unused data ... gobbling
        // getTransientDetect returns correct value, but it sets the
        // EVXAStatus to the fail state.

        programControl->clearStatus();
#else
        throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
        break;
    case Uxi::PerformanceState::PerformanceTransientVoltageDetect:
#if UNISON_RELEASE >= 510
        enabled = programControl->getTransientDetect("VoltageEnable");

        // Added due to a bug: IPC_MSG::close_read, unused data ... gobbling
        // getTransientDetect returns correct value, but it sets the
        // EVXAStatus to the fail state.

        programControl->clearStatus();
#else
        throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
        break;
    }

    throwIfStatusNotOk(programControl);
    return enabled;
}


string ProgramSessionImpl::GetSystemInformation(LTXC::Uxi::InformationType Type)
{
    EVX_PERFORMANCE_TYPE evxaType = EVX_PerformanceSMSize;

    // We do not want a default case in this switch statement so that we will
    // explictly get compile errors if new enums have been added.

    switch (Type)
    {
    case Uxi::InformationType::InformationSMSize:
        evxaType = EVX_PerformanceSMSize;
        break;
    case Uxi::InformationType::InformationVMSize:
        evxaType = EVX_PerformanceVMSize;
        break;
    case Uxi::InformationType::InformationProgramSize:
        evxaType = EVX_PerformanceProgramSize;
        break;
    case Uxi::InformationType::InformationStoredStates:
        evxaType = EVX_PerformanceStoredStates;
        break;
    case Uxi::InformationType::InformationProgramLoad:
        evxaType = EVX_PerformanceProgramLoad;
        break;
    case Uxi::InformationType::InformationPatternLoad:
        evxaType = EVX_PerformancePatternLoad;
        break;
    case Uxi::InformationType::InformationTimingResolve:
        evxaType = EVX_PerformanceTimingResolve;
        break;
    case Uxi::InformationType::InformationFocusCalibration:
        evxaType = EVX_PerformanceFocusCalibration;
        break;
    case Uxi::InformationType::InformationFirstExecution:
        evxaType = EVX_Performance1stExecution;
        break;
    case Uxi::InformationType::InformationExecution:
        evxaType = EVX_PerformanceExecution;
        break;
    }

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string info = programControl->getPerformanceString(evxaType);
    throwIfStatusNotOk(programControl);

    return info;
}


bool ProgramSessionImpl::IsChanged()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool changed = programControl->isEnvisionProgramChanged();
    throwIfStatusNotOk(programControl);

    return changed;
}

// Exit utlrt
void ProgramSessionImpl::Exit()
{
    Unload();
}
