#include "uxi/idl/UxiIf.h"


//-----------------------------------------------------------------------------
//
// This class implements the TesterSession servant.
//
//-----------------------------------------------------------------------------

class TesterSessionImpl : public LTXC::Uxi::TesterSessionServant
{
public:
    TesterSessionImpl(const std::string& testerName);
    virtual ~TesterSessionImpl();

    virtual bool IsLoaded() override;
    virtual bool IsReady() override;

    virtual std::string GetUserName() override;
    virtual std::string GetProgramName() override;
    virtual std::string GetProgramPath() override;
    virtual std::string GetReleaseName() override;
    virtual std::string GetBuildNumber() override;
    virtual bool        IsInstance() override;
    virtual std::string GetTesterInventory() override;
    virtual std::string GetDefaultFileFilter(LTXC::Uxi::FileFilterType Type) override;
    virtual int         LoadProgram(std::string&& ProgramName, std::vector<std::string>&& Args) override;
    virtual void        NewProgram(std::string&& ProgramName, std::vector<std::string>&& Args) override;
    virtual int32_t     StartTool(std::vector<std::string>&& Args) override;
    virtual void        SetOperationMode(LTXC::Uxi::OperationMode Mode) override;
    virtual void        StartDiagnostics(std::vector<std::string>&& Args) override;
    virtual void        Exit() override;

private:
    std::string testerName;
};
