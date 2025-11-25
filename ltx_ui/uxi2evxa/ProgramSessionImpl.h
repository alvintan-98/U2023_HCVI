#include "uxi/idl/UxiIf.h"
#include "evxa/ProgramControl.hxx"


//-----------------------------------------------------------------------------
//
// This class implements the ProgramSession servant.
//
//-----------------------------------------------------------------------------

class ProgramSessionImpl : public LTXC::Uxi::ProgramSessionServant
{
public:
    ProgramSessionImpl();
    virtual ~ProgramSessionImpl();

    std::string                         GetLoadTime() CLASS_MEMBER_OVERRIDE;
    void                                AbortLoad() CLASS_MEMBER_OVERRIDE;
    void                                Unload() CLASS_MEMBER_OVERRIDE;
    void                                Overlay(std::string&& ProgramName, bool AutoCompile, bool AutoBins, bool Extref, bool Wait) CLASS_MEMBER_OVERRIDE;
    void                                Save(std::string&& ProgramName, bool NoPrompt) CLASS_MEMBER_OVERRIDE;
    void                                Reset() CLASS_MEMBER_OVERRIDE;
    std::vector<bool>                   GetLoadedSites() CLASS_MEMBER_OVERRIDE;
    void                                SetSelectedSites(std::vector<bool>&& Sites) CLASS_MEMBER_OVERRIDE;
    std::vector<bool>                   GetSelectedSites() CLASS_MEMBER_OVERRIDE;
    void                                ExecuteFocusCal() CLASS_MEMBER_OVERRIDE;
    void                                Start() CLASS_MEMBER_OVERRIDE;
    void                                Restart(bool Wait) CLASS_MEMBER_OVERRIDE;
    bool                                IsRunning() CLASS_MEMBER_OVERRIDE;
    virtual void                        SetProgramName(std::string &&/* ObjName*/ ) CLASS_MEMBER_OVERRIDE;
    void                                ExecuteFlow(LTXC::Uxi::FlowEntryPoint Entry, bool Wait) CLASS_MEMBER_OVERRIDE;
    void                                ExecuteTestFlow(LTXC::Uxi::FlowEntryPoint /* Entry*/ , bool /* Wait*/ ) CLASS_MEMBER_OVERRIDE;
    int32_t                             OpenTool(std::string&& ToolName) CLASS_MEMBER_OVERRIDE;
    int32_t                             OpenObject(std::string&& ObjectName) CLASS_MEMBER_OVERRIDE;
    void                                Pause() CLASS_MEMBER_OVERRIDE;
    void                                Resume() CLASS_MEMBER_OVERRIDE;
    bool                                IsPaused() CLASS_MEMBER_OVERRIDE;
    void                                SetExpression(std::string&& Name, std::string&& Value) CLASS_MEMBER_OVERRIDE;
    void                                SetExpressionMultisite(std::string&& /* Name*/, std::vector<std::string>&& /* Values*/) CLASS_MEMBER_OVERRIDE;
    std::string                         GetExpression(std::string&& Name, LTXC::Uxi::ExpressionDisplayMode DisplayMode) CLASS_MEMBER_OVERRIDE;
    std::string                         TranslateExprString(std::string&& Name) CLASS_MEMBER_OVERRIDE;
    void                                SetOpVars(std::vector<LTXC::Uxi::OpVarStruct>&& OpVars) CLASS_MEMBER_OVERRIDE;
    std::vector<LTXC::Uxi::OpVarStruct> GetOpVars() CLASS_MEMBER_OVERRIDE;
    void                                SetFunctionFailcount(std::string&& Failcount) CLASS_MEMBER_OVERRIDE;
    std::string                         GetFunctionFailcount() CLASS_MEMBER_OVERRIDE;
    void                                SetFlowPolicy(LTXC::Uxi::FlowPolicy Policy) CLASS_MEMBER_OVERRIDE;
    LTXC::Uxi::FlowPolicy               GetFlowPolicy() CLASS_MEMBER_OVERRIDE;
    void                                SetBreak(LTXC::Uxi::DatalogFilter Filter) CLASS_MEMBER_OVERRIDE;
    LTXC::Uxi::DatalogFilter            GetBreak() CLASS_MEMBER_OVERRIDE;
    void                                SetTrace(LTXC::Uxi::DatalogFilter Filter) CLASS_MEMBER_OVERRIDE;
    LTXC::Uxi::DatalogFilter            GetTrace() CLASS_MEMBER_OVERRIDE;
    void                                SetOverride(LTXC::Uxi::DatalogFilter Filter) CLASS_MEMBER_OVERRIDE;
    LTXC::Uxi::DatalogFilter            GetOverride() CLASS_MEMBER_OVERRIDE;
    std::vector<std::string>            GetBreakpointNames() CLASS_MEMBER_OVERRIDE;
    void                                EnableBreakpoint(std::string&& Name, bool Enabled) CLASS_MEMBER_OVERRIDE;
    bool                                IsBreakpointEnabled(std::string&& Name) CLASS_MEMBER_OVERRIDE;
    void                                SetComment(LTXC::Uxi::CommentType Type, std::string&& Comment) CLASS_MEMBER_OVERRIDE;
    std::string                         GetComment(LTXC::Uxi::CommentType Type) CLASS_MEMBER_OVERRIDE;
    void                                SetCounter(int32_t Counter, int32_t Value) CLASS_MEMBER_OVERRIDE;
    std::vector<int32_t>                GetCounters() CLASS_MEMBER_OVERRIDE;
    void                                EnablePerformanceState(LTXC::Uxi::PerformanceState State, bool Enable) CLASS_MEMBER_OVERRIDE;
    bool                                IsPerformanceStateEnabled(LTXC::Uxi::PerformanceState State) CLASS_MEMBER_OVERRIDE;
    std::string                         GetSystemInformation(LTXC::Uxi::InformationType Type) CLASS_MEMBER_OVERRIDE;
    bool                                IsChanged() CLASS_MEMBER_OVERRIDE;
    void                                Exit() CLASS_MEMBER_OVERRIDE;

private:
    EVXAStatus status;
};
