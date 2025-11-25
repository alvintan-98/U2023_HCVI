#include "ProgramSessionImpl.h"
#include "Ghost.hxx"
#include "envif.hxx"
#include "GhostExec.hxx"
#include "utlrt.h"
#include "enVaccessLib.hxx"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#include "mtplib/mtbf_log.hxx"
#include "expr.hxx"
#include "UxiNotify.h"
#include "Device.hxx"
#include <mtplib/nicif_client.hxx>
#include <mtplib/enVaccessLib_Client.hxx>
#include "SubflowSyncPublisherImpl.h"
#include <filesystem>


extern NICIF_CLIENT *nicif_client;      // Defined in envif_init.cxx
using namespace std;
using namespace LTXC;
using namespace stgcore::uxi_impl;

extern void            preExit();
extern bool            IsProgramRunning();
extern ENVIF_EXIT_TYPE exit_type;
extern void            WaitForObjectProcessorDone();
extern void            evtc_reset();
std::atomic<bool>       ProgramSessionImpl::readyForOnLoadFlowFlag(false);

namespace {
    const bool InstanceExecution(true);
    const bool NonInstanceExecution(false);
    inline bool isProgramLoaded() { return tr_sp->load_executed; }
    inline bool isTesterPaused() { return tr_sp->is_paused; }

    // temporarily override the expression process type to UI
    // so expressions get processed eagerly. This is to match the
    // behavior of evxa.
    class OverrideExpressionProcessType
    {
    public:
        OverrideExpressionProcessType() {
            savedProcessType = Expr::GetProcessType();
            Expr::SetProcessType(EXPR_PROC_UI);
        }
        ~OverrideExpressionProcessType() { 
            Expr::SetProcessType(savedProcessType);
        }
    private:
            ExprProcessType savedProcessType;
    };

    evo_flow_entry_point getEvoFep(LTXC::Uxi::FlowEntryPoint Entry)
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
        case LTXC::Uxi::FlowEntryPoint::OnEndOfSite: return EVOF_ON_END_OF_SITE;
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

    map<string, EVX_Tool> toolMap = {
        {"axisTool", EVX_axis},
        {"binTool", EVX_bin},
        {"configurationTool", EVX_config},
        {"dataViewer", EVX_dataviewer},
        {"dataviewer", EVX_dataviewer}, // a case-insensitive match
        {"packageTool", EVX_device},
        {"errorTool", EVX_error},
        {"expressionTool", EVX_expr},
        {"flowTool", EVX_flow},
        {"hardwareTool", EVX_hardware},
        {"levelsTool", EVX_levels},
        {"logTool", EVX_log},
        {"methodTool", EVX_method},
        {"MicroFlowTool", EVX_microflow},
        {"objectManagerTool", EVX_objectmanager},
        {"operatorTool", EVX_operator},
        {"patternTool", EVX_pattern},
        /*{"patternTool" , EVX_pattern_edit},*/
        {"dticon -file", EVX_photo_edit},
        {"plotDataTool", EVX_plot_data},
        {"plotViewTool", EVX_plot_view2d},
        {"PatternSequenceTool", EVX_pseq},
        {"specTool", EVX_spec},
        {"testTool", EVX_test},
        {"triggerTool", EVX_trigger},
        {"varyTool", EVX_vary},
        {"captureTool", EVX_wf_capture},
        {"wafermapTool", EVX_wafer},
        {"waveformTool", EVX_waveform},
        {"wfcellTool", EVX_wfcell},
        {"pinStateTool", EVX_pinstate},
        {"marginTool", EVX_margin},
        {"exprContextTool", EVX_expr_context},
        {"breakTool", EVX_break},
        {"memoryTool", EVX_memory},
        {"bitmapTool", EVX_bitmap},
        {"xterm", EVX_reserved},
        {"patternDebugTool", EVX_pattern_debug},
        {"graphicalDebugTool", EVX_gdt},
        {"patternSetupTool", EVX_psetup},
        {"TestTool", EVX_ide},
        {"spareTool10", EVX_spare_10},
        {"awt", EVX_awt},
        {"localEditor", EVX_local_editor},
        {"realTimeStats", EVX_rts},
        {"smcplus", EVX_smcplus}};

    void EndExecutionCallback()
    {
        if (tr_sp->instanceExecution)
        {
            stgcore::SubflowSync::endOfTest();     // signal miuserver that we are at end of test
            stgcore::SubflowSync::waitAtEndOfTest();
        }
    }
    void OnBreakpointCallback()
    {
        if (tr_sp->instanceExecution)
            stgcore::SubflowSync::setSelectedSites(0); // signal miuserver to skip this instance
    }
    void OnResetCallback()
    {
        if (tr_sp->instanceExecution)
            stgcore::SubflowSync::notifyReset();   // signal miuserver that we are at reset
    }
}

ProgramSessionImpl::ProgramSessionImpl()
{
    stgcore::GhostCallbacks::instance().registerEndExecutionCallback(EndExecutionCallback);
    stgcore::GhostCallbacks::instance().registerOnBreakpointCallback(OnBreakpointCallback);
    stgcore::GhostCallbacks::instance().registerOnResetCallback(OnResetCallback);
}

ProgramSessionImpl::~ProgramSessionImpl()
{
}

string ProgramSessionImpl::GetLoadTime()
{
    return (EV_CURTP->GetLoadTime() ?: "");
}


void ProgramSessionImpl::AbortLoad()
{
    // Send StateNotification that ABORT_LOAD occurred.
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_ABORT_LOAD, "Program Abort Load");
    Unload();
}


void ProgramSessionImpl::Unload()
{
    // This is how envif exits.
    UtlrtSignals::exitMainLoop();
}


void ProgramSessionImpl::Overlay(string&& ProgramName, bool AutoCompile, bool AutoBins, bool Extref, bool Wait)
{
    // FAPROCFIXME: what to do with Wait?
    if (Wait)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " Wait argument not yet implemented");

    if (access(ProgramName.c_str(), F_OK) == -1)
        throw runtime_error("File not found: " + ProgramName);

    if (access(ProgramName.c_str(), R_OK) == -1)
        throw runtime_error("File not readable: " + ProgramName);

    EAL_overlay_filename(const_cast<char*>(ProgramName.c_str()), AutoCompile, AutoBins, Extref);
}


void ProgramSessionImpl::Save(string&& ProgramName, bool NoPrompt)
{
    filesystem::path programPath(ProgramName);
    if (!programPath.has_extension())
        programPath.replace_extension("una");

    string save_cmd = "-s " + programPath.string();
    if (NoPrompt)
        save_cmd += " -justSave";

    envif_save_tp(const_cast<char*>(save_cmd.c_str()));
}


void ProgramSessionImpl::Reset()
{
    evtc_reset();
}


vector<bool> ProgramSessionImpl::GetLoadedSites()
{
    STS sts;
    int numSites = (tr_sp->isInstanced()) ? EAL_GetNumberOfLoadedSitesModule(sts) : EAL_GetNumberOfLoadedSites(sts);
    int maxSite = EV_CURTP->GetActiveLoadboard() ? static_cast<Loadboard*>(EV_CURTP->GetActiveLoadboard())->GetMaxSite() + 1 : numSites;
    int siteArray[numSites];
    if (tr_sp->isInstanced())
        EAL_GetLoadedSitesModule(numSites, siteArray, sts);
    else
        EAL_GetLoadedSites(numSites, siteArray, sts);

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    vector<bool> sites(maxSite, false);
    for (int idx = 1; idx < numSites; ++idx)
        sites[idx] = (siteArray[idx] != 0);
    return sites;
}


void ProgramSessionImpl::SetSelectedSites(vector<bool>&& Sites)
{
    int array_size = Sites.size();
    int site_array[array_size];

    site_array[0] = 0; // Unused, but initialize for valgrind
    for (int idx = 1; idx < array_size; ++idx)
        site_array[idx] = Sites[idx];

    STS sts;
    EAL_SetSelectedSites(array_size, site_array, sts);
}


vector<bool> ProgramSessionImpl::GetSelectedSites()
{
    STS sts;
    int numSites = tr_sp->isInstanced() ? EAL_GetNumberOfSelectedSitesModule(sts) : EAL_GetNumberOfSelectedSites(sts);
    int maxSite = EV_CURTP->GetActiveLoadboard() ? static_cast<Loadboard*>(EV_CURTP->GetActiveLoadboard())->GetMaxSite() + 1: numSites;
    int siteArray[numSites];
    if (tr_sp->isInstanced())
        EAL_GetSelectedSitesModule(numSites, siteArray, sts);
    else
        EAL_GetSelectedSites(numSites, siteArray, sts);

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    vector<bool> sites(maxSite, false);
    for (int idx = 1; idx < numSites; ++idx)
        sites[idx] = (siteArray[idx] != 0);
    return sites;
}

void ProgramSessionImpl::SetDisplaySite(int32_t displaySite ) 
{
    SharedMemory::lock shmLock;
    EV_CURTP->SetDisplayableSite(displaySite);
}

int32_t ProgramSessionImpl::GetDisplaySite() 
{
    SharedMemory::lock shmLock;
    return EV_CURTP->GetDisplayableSite();
}

int32_t ProgramSessionImpl::GetSharedMemorySegment() 
{
    return tr_sp ? tr_sp->tcid : -1;
}

void ProgramSessionImpl::ExecuteFocusCal()
{
    STS sts;
    EAL_recalibrate_tester(sts);
}


void ProgramSessionImpl::Start()
{
    EAL_test(NonInstanceExecution);
}

void ProgramSessionImpl::StartInstance()
{
    EAL_test(InstanceExecution);
}

void ProgramSessionImpl::Restart(bool Wait)
{
    STS sts;
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForStateNotifyEvent(EVX_PROGRAM_STATE::EVX_PROGRAM_READY);

    EAL_retest(NonInstanceExecution, sts);

    if (Wait)
        waitFuture.get();
}

void ProgramSessionImpl::RestartInstance(bool Wait)
{
    STS sts;
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForStateNotifyEvent(EVX_PROGRAM_STATE::EVX_PROGRAM_READY);

    EAL_retest(InstanceExecution, sts);

    if (Wait)
        waitFuture.get();
}

bool ProgramSessionImpl::IsReadyForOnLoad()
{
    return readyForOnLoadFlowFlag;
}

bool ProgramSessionImpl::IsRunning()
{
    return IsProgramRunning();
}

void ProgramSessionImpl::SetProgramName(std::string &&ObjName )
{
    if (ObjName.empty())
        throw runtime_error(string(__PRETTY_FUNCTION__) + ": Empty program name");

    // Notify utlmon (nicif) of the new name, this is where GetProgramName() will get it from.
    STS sts;
    if(nicif_client)
        nicif_client->set_program_name(ObjName.c_str(), sts);

    SetExpression("TestProgData.ObjName", "'" + move(ObjName) + "'");

}

void ProgramSessionImpl::ExecuteFlow(LTXC::Uxi::FlowEntryPoint Entry, bool Wait)
{
    STS sts;
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForStateNotifyEvent(EVX_PROGRAM_STATE::EVX_PROGRAM_READY);

    EAL_execute_flow(getEvoFep(Entry), NonInstanceExecution, sts);

    if (Wait)
        waitFuture.get();
}


void ProgramSessionImpl::ExecuteFlowInstance(LTXC::Uxi::FlowEntryPoint Entry, bool Wait)
{
    STS sts;
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForStateNotifyEvent(EVX_PROGRAM_STATE::EVX_PROGRAM_READY);

    EAL_execute_flow(getEvoFep(Entry), InstanceExecution, sts);

    if (Wait)
        waitFuture.get();
}


void ProgramSessionImpl::ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint Entry , bool Wait )
{
    STS sts;
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForStateNotifyEvent(EVX_PROGRAM_STATE::EVX_PROGRAM_READY);

    auto err = EAL_execute_test_flow(getEvoFep(Entry), NonInstanceExecution, sts);
    if (err)
        throw runtime_error(string("ExecuteTestFlow: ") + std::string(err.value()));

    if (Wait)
        waitFuture.get();
}

void ProgramSessionImpl::ExecuteTestFlowInstance(LTXC::Uxi::FlowEntryPoint Entry , bool Wait )
{
    STS sts;
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForStateNotifyEvent(EVX_PROGRAM_STATE::EVX_PROGRAM_READY);

    auto err = EAL_execute_test_flow(getEvoFep(Entry), InstanceExecution, sts);
    if (err)
        throw runtime_error(string("ExecuteTestFlow: ") + std::string(err.value()));

    if (Wait)
        waitFuture.get();
}


int32_t ProgramSessionImpl::OpenTool(string&& ToolName)
{
    auto itr = toolMap.find(ToolName);
    if (itr == toolMap.end())
        throw runtime_error(string(__PRETTY_FUNCTION__) + ": Failed to convert " + ToolName + " to EVX_Tool.");

    EAL_spawn_tool(itr->second, 1, (char*)"", (char*)"", (char*)"");
    return 0;
}


int32_t ProgramSessionImpl::OpenObject(string&& ObjectName)
{
    EAL_spawn_tool(EVX_last_tool, 1, (char*)"", (char*)"", ObjectName.c_str());
    return 0;
}


void ProgramSessionImpl::Pause()
{
    if (!isProgramLoaded())
        throw runtime_error(string(__PRETTY_FUNCTION__) + ": No program is loaded.");
    if (isTesterPaused())
        throw runtime_error(string(__PRETTY_FUNCTION__) + ": Tester is already in PAUSE state.");

    STS sts;
    EAL_pause(sts);
}


void ProgramSessionImpl::Resume()
{
    if (!isProgramLoaded())
        throw runtime_error(string(__PRETTY_FUNCTION__) + ": No program is loaded.");
    if (!isTesterPaused())
        throw runtime_error(string(__PRETTY_FUNCTION__) + ": Tester is NOT in PAUSE state.");

    STS sts;
    EAL_resume(sts);
}


bool ProgramSessionImpl::IsPaused()
{
    return isTesterPaused();
}


void ProgramSessionImpl::SetExpression(string&& Name, string&& Value)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change
    STS sts;
    EAL_set_expression(Name.c_str(), Value.c_str(), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}


void ProgramSessionImpl::SetExpressionMultisite(std::string&& Name, std::vector<std::string>&& Values)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change
    STS sts;
    EAL_set_expression(move(Name), move(Values), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

string ProgramSessionImpl::GetExpression(string&& Name, LTXC::Uxi::ExpressionDisplayMode DisplayMode)
{
    // We do not want a default case in this switch statement so that we
    // will explictly get compile errors if new enums have been added.

    ev_ExprDisplayMode dispMode = ev_ShowExpr;
    switch (DisplayMode)
    {
    case LTXC::Uxi::ExpressionDisplayMode::Expression:
        dispMode = ev_ShowExpr;
        break;
    case LTXC::Uxi::ExpressionDisplayMode::Value:
        dispMode = ev_ShowValue;
        break;
    case LTXC::Uxi::ExpressionDisplayMode::MultiValue:
        dispMode = ev_ShowMultiValue;
        break;
    case LTXC::Uxi::ExpressionDisplayMode::MultiRange:
        dispMode = ev_ShowMultiRange;
        break;
    }

    STS         sts;
    const char* expr_value;
    EAL_get_expression(Name.c_str(), dispMode, expr_value, sts);

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    return (expr_value ?: "");
}


string ProgramSessionImpl::TranslateExprString(string&& Name)
{
    char client_buffer[PATH_MAX + 14];
    char expr_name[PATH_MAX + 1];
    char scratch_buffer[PATH_MAX + 14];

    char* ptr1    = client_buffer;
    char* ptr2    = nullptr;
    char* exprPtr = nullptr;
    int   diff    = 0;

    strncpy(client_buffer, Name.c_str(), PATH_MAX);
    client_buffer[PATH_MAX] = '\0';

    // SPR 94186: Support working directory (".") translations at this level
    if ((client_buffer[0] == '.') && (exprPtr = getenv("PWD")))
    {
        strcpy(scratch_buffer, &client_buffer[1]);
        sprintf(client_buffer, "%s%s", exprPtr, scratch_buffer);
    }

    // Check for '${variable}' strings and translate as needed
    while ((ptr1 = strstr(client_buffer, "${")))
    {
        ptr2 = strstr(ptr1, "}");

        // The input has a "${", but no trailing "}". Bail!
        if (!ptr2)
        {
            fprintf(stderr, "WARNING: Found '${' but missing trailing '}' in string "
                            "translation.(ltx/evxa)\n");
            break;
        }

        // Grab the expr name
        if (ptr2 > ptr1)
            diff = (ptr2 - ptr1);
        else
            diff = (ptr1 - ptr2);

        diff = diff - 2; // Ignore the "${" characters
        strncpy(expr_name, ptr1 + 2, diff);
        expr_name[diff] = '\0';

        // Expression values can only be queried if a program is loaded.
        string expr;
        if (isProgramLoaded())
        {
            // First, see if this is a normal expression.
            expr = GetExpression(expr_name, Uxi::ExpressionDisplayMode::Value);
            if (expr.empty())
            {
                // getExpression failed.  Now try it with the "TestProgData." prefix...
                sprintf(scratch_buffer, "TestProgData.%s", expr_name);
                expr = GetExpression(scratch_buffer, Uxi::ExpressionDisplayMode::Value);
            }
        }

        if (expr.empty())
        {
            // getExpression failed again.  See if the string is an environment
            // variable...
            expr = (getenv(expr_name) ?: "");
        }

        // Hack alert!! This function is usually called via UserDlog.evso/evtc.
        // In this scope, HEAD is not defined as an env variable, although the
        // cals/chks still use $HEAD in their expression string. Since we only
        // support 1 head moving forward, set this to 1 always.
        if (expr.empty() && strcmp(expr_name, "HEAD") == 0)
            expr = "1";

        // Copy the converted contents into the translated buffer
        sprintf(scratch_buffer, "%s%s", expr.c_str(), (ptr2 + 1));
        strcpy(ptr1, scratch_buffer);

        ptr1 = strstr(client_buffer, "${");
    }

    // SPR 74855: Remove any spaces in the string before returning
    // This string will eventually be used to open a file client.
    ptr1 = client_buffer;
    while ((ptr2 = strchr(ptr1, ' ')))
    {
        // Handle if this is the last character
        if (*(ptr2 + 1) == '\0')
            *ptr2 = '\0';
        else
            strcpy(ptr2, ptr2 + 1);
    }

    return (client_buffer);
}


void ProgramSessionImpl::SetOpVars(vector<LTXC::Uxi::OpVarStruct>&& OpVars)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change
    int         length = OpVars.size();
    OpVarStruct opVarList[length];
    for (int idx = 0; idx < length; ++idx)
    {
        opVarList[idx].name             = strdup(OpVars[idx].name.c_str());
        opVarList[idx].value_expression = strdup(OpVars[idx].valueExpression.c_str());
        opVarList[idx].value_value      = strdup(OpVars[idx].valueValue.c_str());
        opVarList[idx].value_multivalue = strdup(OpVars[idx].valueMultivalue.c_str());
        opVarList[idx].value_multirange = strdup(OpVars[idx].valueMultirange.c_str());
        opVarList[idx].comment          = strdup(OpVars[idx].comment.c_str());
        opVarList[idx].direction        = (int)OpVars[idx].direction;
        opVarList[idx].mode             = (int)OpVars[idx].mode;
        opVarList[idx].internal         = OpVars[idx].internal;
    }

    STS sts;
    EAL_set_OpVar_list(opVarList, length, sts);

    for (int idx = 0; idx < length; ++idx)
    {
        free(opVarList[idx].name);
        free(opVarList[idx].value_expression);
        free(opVarList[idx].value_value);
        free(opVarList[idx].value_multivalue);
        free(opVarList[idx].value_multirange);
        free(opVarList[idx].comment);
    }
}


vector<LTXC::Uxi::OpVarStruct> ProgramSessionImpl::GetOpVars()
{
    STS          sts;
    int          length    = EAL_num_OpVar(sts);
    OpVarStruct* opVarList = EAL_get_OpVar_list(length, sts);

    vector<LTXC::Uxi::OpVarStruct> opVars(length);
    for (int idx = 0; idx < length; ++idx)
    {
        opVars[idx].name            = opVarList[idx].name;
        opVars[idx].valueExpression = opVarList[idx].value_expression;
        opVars[idx].valueValue      = opVarList[idx].value_value;
        opVars[idx].valueMultivalue = opVarList[idx].value_multivalue;
        opVars[idx].valueMultirange = opVarList[idx].value_multirange;
        opVars[idx].comment         = opVarList[idx].comment;
        opVars[idx].direction       = (Uxi::OpVarDirection)opVarList[idx].direction;
        opVars[idx].mode            = (Uxi::OpVarMode)opVarList[idx].mode;
        opVars[idx].internal        = opVarList[idx].internal;

        free(opVarList[idx].name);
        free(opVarList[idx].value_expression);
        free(opVarList[idx].value_value);
        free(opVarList[idx].value_multivalue);
        free(opVarList[idx].value_multirange);
        free(opVarList[idx].comment);
    }

    delete[] opVarList;
    return opVars;
}


void ProgramSessionImpl::SetFunctionFailcount(string&& Failcount)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change
    STS sts;
    EAL_set_function_failcount(Failcount.c_str(), sts);
}


string ProgramSessionImpl::GetFunctionFailcount()
{
    SharedMemory::lock shmLock;
    ostringstream      strm;
    strm << EV_CURTP->GetDlgFuncFails();
    return strm.str();
}


void ProgramSessionImpl::SetFlowPolicy(LTXC::Uxi::FlowPolicy Policy)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change

    Uxi::DatalogFilter override = Uxi::DatalogFilter::Off;
    bool               fastbin  = true;
    switch (Policy)
    {
    case Uxi::FlowPolicy::FastBin:
        override = Uxi::DatalogFilter::Off;
        fastbin  = true;
        break;
    case Uxi::FlowPolicy::RunToEnd:
        override = Uxi::DatalogFilter::Off;
        fastbin  = false;
        break;
    case Uxi::FlowPolicy::OverrideFails:
        override = Uxi::DatalogFilter::On;
        fastbin  = false;
        break;
    case Uxi::FlowPolicy::OverrideTrigger:
        override = Uxi::DatalogFilter::Trigger;
        fastbin  = false;
        break;
    }

    SetExpression("TestProgData.evFastBinning", (fastbin ? "TRUE" : "FALSE"));
    SetOverride(override);
}


LTXC::Uxi::FlowPolicy ProgramSessionImpl::GetFlowPolicy()
{
    switch (GetOverride())
    {
    case Uxi::DatalogFilter::Off:
    {
        string fastbin = GetExpression("TestProgData.evFastBinning", Uxi::ExpressionDisplayMode::Value);
        return (fastbin == "TRUE" ? Uxi::FlowPolicy::FastBin : Uxi::FlowPolicy::RunToEnd);
    }
    case Uxi::DatalogFilter::On:
        return Uxi::FlowPolicy::OverrideFails;
    case Uxi::DatalogFilter::Trigger:
        return Uxi::FlowPolicy::OverrideTrigger;
    default:
        break;
    }

    return Uxi::FlowPolicy::RunToEnd;
}


void ProgramSessionImpl::SetBreak(LTXC::Uxi::DatalogFilter Filter)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change
    EVX_Filter evxaFilter;
    switch (Filter)
    {
    case Uxi::DatalogFilter::On:
        evxaFilter = EVX_FilterOn;
        break;
    case Uxi::DatalogFilter::Off:
        evxaFilter = EVX_FilterOff;
        break;
    case Uxi::DatalogFilter::Fail:
        evxaFilter = EVX_FilterFail;
        break;
    case Uxi::DatalogFilter::Trigger:
        evxaFilter = EVX_FilterTrigger;
        break;
    case Uxi::DatalogFilter::Clear:
        evxaFilter = EVX_FilterClear;
        break;
    default:
        return;
    }
    EAL_set_break(evxaFilter);
}


LTXC::Uxi::DatalogFilter ProgramSessionImpl::GetBreak()
{
    switch (EAL_get_break())
    {
    case EVX_FilterOff:
        return Uxi::DatalogFilter::Off;
    case EVX_FilterOn:
        return Uxi::DatalogFilter::On;
    case EVX_FilterFail:
        return Uxi::DatalogFilter::Fail;
    }
    return Uxi::DatalogFilter::Off;
}


void ProgramSessionImpl::SetTrace(LTXC::Uxi::DatalogFilter Filter)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change
    EVX_Filter evxaFilter;
    switch (Filter)
    {
    case Uxi::DatalogFilter::On:
        evxaFilter = EVX_FilterOn;
        break;
    case Uxi::DatalogFilter::Off:
        evxaFilter = EVX_FilterOff;
        break;
    case Uxi::DatalogFilter::Fail:
        evxaFilter = EVX_FilterFail;
        break;
    case Uxi::DatalogFilter::Trigger:
        evxaFilter = EVX_FilterTrigger;
        break;
    default:
        return;
    }
    EAL_set_trace(evxaFilter);
}


LTXC::Uxi::DatalogFilter ProgramSessionImpl::GetTrace()
{
    switch (EAL_get_trace())
    {
    case EVX_FilterOff:
        return Uxi::DatalogFilter::Off;
    case EVX_FilterOn:
        return Uxi::DatalogFilter::On;
    case EVX_FilterFail:
        return Uxi::DatalogFilter::Fail;
    case EVX_FilterTrigger:
        return Uxi::DatalogFilter::Trigger;
    }
    return Uxi::DatalogFilter::Off;
}


void ProgramSessionImpl::SetOverride(LTXC::Uxi::DatalogFilter Filter)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change
    EVX_Filter filter;
    switch (Filter)
    {
    case Uxi::DatalogFilter::Off:
        filter = EVX_FilterOff;
        break;
    case Uxi::DatalogFilter::On:
        filter = EVX_FilterOn;
        break;
    case Uxi::DatalogFilter::Trigger:
        filter = EVX_FilterTrigger;
        break;
    case Uxi::DatalogFilter::Fail:
        filter = EVX_FilterFail;
        break;
    default:
        return;
    }
    EAL_set_override(filter);
}


LTXC::Uxi::DatalogFilter ProgramSessionImpl::GetOverride()
{
    switch (EAL_get_override())
    {
    case EVX_FilterOn:
        return Uxi::DatalogFilter::On;
    case EVX_FilterOff:
        return Uxi::DatalogFilter::Off;
    case EVX_FilterFail:
        return Uxi::DatalogFilter::Fail;
    case EVX_FilterTrigger:
        return Uxi::DatalogFilter::Trigger;
    }
    return LTXC::Uxi::DatalogFilter::Off;
}


vector<string> ProgramSessionImpl::GetBreakpointNames()
{
    EVX_BREAKPOINT_LIST list;
    EAL_getBreakpointList(list);

    vector<string> names;
    names.reserve(list.size());
    for (auto itr = list.begin(); itr != list.end(); ++itr)
        names.push_back(itr->name);
    return names;
}


void ProgramSessionImpl::EnableBreakpoint(string&& Name, bool Enabled)
{
    EAL_setBreakpointStatus(Name.c_str(), Enabled);
}


bool ProgramSessionImpl::IsBreakpointEnabled(string&& Name)
{
    int enabled = 0;
    EAL_getBreakpointStatus(Name.c_str(), enabled);
    return enabled;
}

std::vector<int32_t> ProgramSessionImpl::GetInstancesAtBreakpoint()
{
    std::vector<int32_t> instances;
    // if we are at a breakpoint, return a non-empty vector
    if (EV_CURTP->AtBreakPoint())
    {
        instances.push_back(-1);
    }
    return instances;
}

std::string ProgramSessionImpl::GetCurrentBreakpointMessage(int32_t /* instance*/ )
{
    SharedMemory::lock shmLock;
    int break_size = EV_CURTP->GetBreakSize();
	Chrptr1dArray *breakArray = EV_CURTP->GetBreakStack();
    int break_array_size = (breakArray ? breakArray->GetSize() : -1);
    if (break_size < 0 || break_size >= break_array_size)
        return "";

	char *str = (*breakArray)[break_size].dref();
    return (str ?: "");
}

void ProgramSessionImpl::ContinueFromBreakpoint(int32_t /* instance*/ )
{
    if (EV_CURTP->AtBreakPoint())
        EV_Command(EXEC_CONTINUE);
}

void ProgramSessionImpl::SetComment(LTXC::Uxi::CommentType Type, string&& Comment)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change
    switch (Type)
    {
    case Uxi::CommentType::CommentProgramHeader:
        EV_CURTP->SetTPHeader(Comment.c_str());
        break;
    case Uxi::CommentType::CommentProgramComment:
        EV_CURTP->SetTPComment(Comment.c_str());
        break;
    case Uxi::CommentType::CommentDatalogHeader:
        EV_CURTP->SetDlgHeader(Comment.c_str());
        break;
    case Uxi::CommentType::CommentDatalogComment:
        EV_CURTP->SetDlgComment(Comment.c_str());
        break;
    case Uxi::CommentType::CommentSummaryHeader:
        EV_CURTP->SetSumHeader(Comment.c_str());
        break;
    case Uxi::CommentType::CommentSummaryComment:
        EV_CURTP->SetSumComment(Comment.c_str());
        break;
    case Uxi::CommentType::CommentInitializationHeader:
        EV_CURTP->SetInitHeader(Comment.c_str());
        break;
    case Uxi::CommentType::CommentInitializationComment:
        EV_CURTP->SetInitComment(Comment.c_str());
        break;
    default:
        break;
    }
}


string ProgramSessionImpl::GetComment(LTXC::Uxi::CommentType Type)
{
    SharedMemory::lock shmLock;
    switch (Type)
    {
    case Uxi::CommentType::CommentProgramHeader:
        return (EV_CURTP->GetTPHeader() ?: "");
    case Uxi::CommentType::CommentProgramComment:
        return (EV_CURTP->GetTPComment() ?: "");
    case Uxi::CommentType::CommentDatalogHeader:
        return (EV_CURTP->GetDlgHeader() ?: "");
    case Uxi::CommentType::CommentDatalogComment:
        return (EV_CURTP->GetDlgComment() ?: "");
    case Uxi::CommentType::CommentSummaryHeader:
        return (EV_CURTP->GetSumHeader() ?: "");
    case Uxi::CommentType::CommentSummaryComment:
        return (EV_CURTP->GetSumComment() ?: "");
    case Uxi::CommentType::CommentInitializationHeader:
        return (EV_CURTP->GetInitHeader() ?: "");
    case Uxi::CommentType::CommentInitializationComment:
        return (EV_CURTP->GetInitComment() ?: "");
    default:
        return "";
    }
}


void ProgramSessionImpl::SetCounter(int32_t Counter, int32_t Value)
{
    SharedMemory::lock shmLock;
    OverrideExpressionProcessType oept; // eager process expression change
    EV_CURTP->SetCounter(Counter, Value);
}


vector<int32_t> ProgramSessionImpl::GetCounters()
{
    SharedMemory::lock shmLock;
    int                numCounters = EV_CURTP->GetCounterSize();

    vector<int32_t> counters;
    counters.reserve(numCounters);
    for (int idx = 0; idx < numCounters; ++idx)
        counters.push_back(EV_CURTP->GetCounter(idx));

    return counters;
}


void ProgramSessionImpl::EnablePerformanceState(LTXC::Uxi::PerformanceState State, bool Enable)
{
    STS sts;
    switch (State)
    {
    case Uxi::PerformanceState::PerformanceParameter:
        EAL_set_performance_state(EVX_PerformanceParameter, Enable, sts);
        break;
    case Uxi::PerformanceState::PerformanceOverrideConfiguration:
        EAL_set_performance_state(EVX_PerformanceOverrideConfiguration, Enable, sts);
        break;
    case Uxi::PerformanceState::PerformanceFlownodeSpecs:
        EAL_set_performance_state(EVX_PerformanceFlownodeSpecs, Enable, sts);
        break;
    case Uxi::PerformanceState::PerformanceUseStoredStates:
        EAL_set_performance_state(EVX_PerformanceUseStoredStates, Enable, sts);
        break;
    case Uxi::PerformanceState::PerformanceShowAllExecTime:
        EAL_set_ShowAllExecTime(Enable, sts);
        break;
    case Uxi::PerformanceState::PerformancePatternSequenceCache:
        EAL_set_performance_state(EVX_PerformancePseqCache, Enable, sts);
        break;
    case Uxi::PerformanceState::PerformanceTpaLoadFlag:
        EAL_set_performance_state(EVX_PerformanceTpaLoadFlag, Enable, sts);
        break;
    case Uxi::PerformanceState::PerformanceBackgroundExecution:
        if (Enable)
            EAL_enableMainBackgroundResults(sts);
        else
            EAL_disableMainBackgroundResults(sts);
        break;
    case Uxi::PerformanceState::PerformanceTransientCurrentDetect:
        EAL_set_TransientDetect("CurrentEnable", Enable, sts);
        break;
    case Uxi::PerformanceState::PerformanceTransientVoltageDetect:
        EAL_set_TransientDetect("VoltageEnable", Enable, sts);
        break;
    default:
        throw runtime_error(string("The following API is not supported in the current release: ") + __PRETTY_FUNCTION__);
    }

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}


bool ProgramSessionImpl::IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState State)
{
    bool enabled = false;
    STS  sts;

    switch (State)
    {
    case Uxi::PerformanceState::PerformanceParameter:
        enabled = EAL_get_performance_state(EVX_PerformanceParameter, sts);
        break;
    case Uxi::PerformanceState::PerformanceOverrideConfiguration:
        enabled = EAL_get_performance_state(EVX_PerformanceOverrideConfiguration, sts);
        break;
    case Uxi::PerformanceState::PerformanceFlownodeSpecs:
        enabled = EAL_get_performance_state(EVX_PerformanceFlownodeSpecs, sts);
        break;
    case Uxi::PerformanceState::PerformanceUseStoredStates:
        enabled = EAL_get_performance_state(EVX_PerformanceUseStoredStates, sts);
        break;
    case Uxi::PerformanceState::PerformanceShowAllExecTime:
        enabled = EAL_get_ShowAllExecTime(sts);
        break;
    case Uxi::PerformanceState::PerformancePatternSequenceCache:
        enabled = EAL_get_performance_state(EVX_PerformancePseqCache, sts);
        break;
    case Uxi::PerformanceState::PerformanceTpaLoadFlag:
        enabled = EAL_get_performance_state(EVX_PerformanceTpaLoadFlag, sts);
        break;
    case Uxi::PerformanceState::PerformanceBackgroundExecution:
        enabled = EAL_getMainBackgroundResults(sts);
        break;
    case Uxi::PerformanceState::PerformanceTransientCurrentDetect:
        enabled = EAL_get_TransientDetect("CurrentEnable", sts);
        break;
    case Uxi::PerformanceState::PerformanceTransientVoltageDetect:
        enabled = EAL_get_TransientDetect("VoltageEnable", sts);
        break;
    }

    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    return enabled;
}


string ProgramSessionImpl::GetSystemInformation(LTXC::Uxi::InformationType Type)
{
    // We do not want a default case in this switch statement so that we will
    // explictly get compile errors if new enums have been added.

    EVX_PERFORMANCE_TYPE evxaType = EVX_PerformanceSMSize;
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

    STS         sts;
    const char* str = EAL_get_performance_string(evxaType, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    return (str ?: "");
}


bool ProgramSessionImpl::IsChanged()
{
    return EV_CURTP->changed;
}

// Exit utlrt
void ProgramSessionImpl::Exit()
{
    Unload();
}

void ProgramSessionImpl::SetReadyForOnLoadFlow()
{
    readyForOnLoadFlowFlag = true;
}
