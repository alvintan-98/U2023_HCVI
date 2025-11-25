#pragma once

#include "uxi/UxiIf.h"


//-----------------------------------------------------------------------------
//
// This class implements the ProgramUnload servant.
//
//-----------------------------------------------------------------------------

class ProgramSessionImpl : public LTXC::Uxi::ProgramSessionServant
{
public:
    ProgramSessionImpl();
    virtual ~ProgramSessionImpl();
    virtual std::string GetLoadTime() override;
    virtual void AbortLoad() override;
    virtual void Unload() override;
    virtual void Overlay(std::string &&ProgramName, bool AutoCompile, bool AutoBins, bool Extref, bool Wait) override;
    virtual void Save(std::string &&ProgramName, bool NoPrompt) override;
    virtual void Reset() override;
    virtual std::vector<bool> GetLoadedSites() override;
    virtual void SetSelectedSites(std::vector<bool> &&Sites) override;
    virtual std::vector<bool> GetSelectedSites() override;
    virtual void SetDisplaySite(int32_t /* displaySite*/ ) override;
    virtual int32_t GetDisplaySite() override;
    virtual int32_t GetSharedMemorySegment() override;
    virtual void ExecuteFocusCal() override;
    virtual void Start() override;
    virtual void StartInstance() override;
    virtual void Restart(bool Wait) override;
    virtual void RestartInstance(bool Wait) override;
    virtual bool IsRunning() override; 
    virtual void SetProgramName(std::string &&/* ObjName*/ ) override;
    virtual bool IsReadyForOnLoad() override;
    virtual void ExecuteFlow(LTXC::Uxi::FlowEntryPoint Entry, bool Wait) override;
    virtual void ExecuteFlowInstance(LTXC::Uxi::FlowEntryPoint Entry, bool Wait) override;
    virtual void ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint /* Entry*/ , bool /* Wait*/ ) override;
    virtual void ExecuteTestFlowInstance(LTXC::Uxi::FlowEntryPoint /* Entry*/ , bool /* Wait*/ ) override;
    virtual int32_t OpenTool(std::string &&ToolName) override;
    virtual int32_t OpenObject(std::string &&ObjectName) override;
    virtual void Pause() override;
    virtual void Resume() override;
    virtual bool IsPaused() override;
    virtual void SetExpression(std::string &&Name, std::string &&Value) override;
    virtual void SetExpressionMultisite(std::string&& /* Name*/, std::vector<std::string>&& /* Values*/) override;
    virtual std::string GetExpression(std::string &&Name, LTXC::Uxi::ExpressionDisplayMode DisplayMode) override;
    virtual std::string TranslateExprString(std::string &&Name) override;
    virtual void SetOpVars(std::vector<LTXC::Uxi::OpVarStruct> &&OpVars) override;
    virtual std::vector<LTXC::Uxi::OpVarStruct> GetOpVars() override;
    virtual void SetFunctionFailcount(std::string &&Failcount) override;
    virtual std::string GetFunctionFailcount() override;
    virtual void SetFlowPolicy(LTXC::Uxi::FlowPolicy Policy) override;
    virtual LTXC::Uxi::FlowPolicy GetFlowPolicy() override;
    virtual void SetBreak(LTXC::Uxi::DatalogFilter Filter) override;
    virtual LTXC::Uxi::DatalogFilter GetBreak() override;
    virtual void SetTrace(LTXC::Uxi::DatalogFilter Filter) override;
    virtual LTXC::Uxi::DatalogFilter GetTrace() override;
    virtual void SetOverride(LTXC::Uxi::DatalogFilter Filter) override;
    virtual LTXC::Uxi::DatalogFilter GetOverride() override;
    virtual std::vector<std::string> GetBreakpointNames() override;
    virtual void EnableBreakpoint(std::string &&Name, bool Enabled) override;
    virtual bool IsBreakpointEnabled(std::string &&Name) override;
    virtual std::vector<int32_t> GetInstancesAtBreakpoint() override;
    virtual std::string GetCurrentBreakpointMessage(int32_t /* instance*/ ) override;
    virtual void ContinueFromBreakpoint(int32_t /* instance*/ ) override;
    virtual void SetComment(LTXC::Uxi::CommentType Type, std::string &&Comment) override;
    virtual std::string GetComment(LTXC::Uxi::CommentType Type) override;
    virtual void SetCounter(int32_t Counter, int32_t Value) override;
    virtual std::vector<int32_t> GetCounters() override;
    virtual void EnablePerformanceState(LTXC::Uxi::PerformanceState State, bool Enable) override;
    virtual bool IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState State) override;
    virtual std::string GetSystemInformation(LTXC::Uxi::InformationType Type) override;
    virtual bool IsChanged() override;
    virtual void Exit() override;

    static void SetReadyForOnLoadFlow();
private:
    static std::atomic<bool> readyForOnLoadFlowFlag;
};
