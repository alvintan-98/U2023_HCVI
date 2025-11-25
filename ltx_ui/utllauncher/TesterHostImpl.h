#include "uxi/TesterHost.h"
#include "WebServer.h"


extern void throwErrno(const std::string &message, int errorNum);

struct SimInfo
{
    std::string name;
    pid_t  pid;
};

class TesterHostImpl : public LTXC::Uii::TesterHostServant
{
public:
    TesterHostImpl(WebServer &webServer);
    ~TesterHostImpl();

    std::vector<std::string> GetDefaultSimulators(std::string &&ReleaseName) override;
    std::string              GetUsername() override;
    std::string              GetHomeDirectory() override;
    std::vector<std::string> GetUserGroups() override;
    std::vector<std::string> GetReleases() override;
    std::vector<LTXC::Uii::Session> GetRunningSessions() override;
    std::string              GetRunningRelease(std::string &&TesterName) override;
    std::string              GetLoadedProgram(std::string &&TesterName) override;

    std::string              GetDefaultRelease() override;
    std::string              GetTpraRelease(std::string &&Unafile) override;

    std::vector<std::string> GetSimulators() override;
    std::string              GetTesterName() override;

    void CopySimulator(std::string &&ReleaseName,
                       std::string &&SourceSim,
                       std::string &&DestSim) override;
    std::string CreateEmptySimulator() override;

    LTXC::Uii::DirectoryEntry GetFileInfo(std::string &&Path) override;
    std::vector<LTXC::Uii::DirectoryEntry> ReadDirectory(std::string &&Path) override;
    void MakeDirectory(std::string &&Path) override;
    void RemoveDirectory(std::string &&Path) override;
    LTXC::Uii::FileInputOutput Open(std::string &&path, LTXC::Uii::FileAccessFlag flag, int32_t mode) override;
    bool RemoveFile(std::string &&path) override;
    void RemoveFileAtExit(std::string &&Path) override;
    std::string CanonicalizePath(std::string &&Path) override;

	void Restart(std::string &&ReleaseName,
                 std::string &&TesterName,
                 std::string &&Options,
                 std::string &&LogFile) override;
    void Connect(std::string &&TesterName,
                 int Timeout) override;
	void Kill(std::string &&ReleaseName,
              std::string &&TesterName,
              std::string &&Options,
              std::string &&LogFile,
              bool Wait) override;

    std::string LookupService(std::string &&Service) override;

    std::string ExpandCommand(std::string &&Command, std::vector<LTXC::Uii::NameValuePair> &&Args) override;
    std::vector<std::string> GetCommandParameters(std::string &&Command) override;
    LTXC::Uii::ExecuteResult Execute(std::string &&Command, std::vector<LTXC::Uii::NameValuePair> &&Args) override;
    int StartExecute(std::string &&Command, std::vector<LTXC::Uii::NameValuePair> &&Args, const LTXC::Uii::ExecuteCallback &Callback) override; 
    void Signal(int ProcessId, int SignalNumber, bool SendToChildren) override; 

    virtual std::string GetServerConfigSetting(std::string &&settingName) override;
    virtual std::string GetTempFilename() override;

private:
    std::vector<SimInfo> getOurSimulatorDirs();
    void killOurSimulator();
    void removeSimulators();
    void removeQueuedFiles();
    bool stat(const std::string &path, LTXC::Uii::DirectoryEntry &entry);
    
    WebServer &webServer;
    std::string testerName; // Set by call to Connect

    std::vector<std::string> filesToBeRemoved;
};

