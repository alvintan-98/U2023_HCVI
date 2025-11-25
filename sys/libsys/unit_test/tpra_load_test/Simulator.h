#include <string>
#include <vector>
#include <set>
class Simulator
{
public:
    Simulator(const std::string &releaseName, std::string simType);
    bool start(bool launcher = false);
    bool load(std::string unaFile);
    std::set<std::string> getTpraList();
    std::set<std::string> getLoadedPlugins();
    bool CheckError();
    bool Unload();
    void Run();
    bool Stop();
    virtual ~Simulator();

    std::string getName();

private:
    std::string pid;
    std::string releaseName;
    std::string simName;
    std::string shortSimName;
    std::string customerDir;
    std::string simDir;
    bool loaded;
    void KillSimulator();
    void KillTesterManually();
};

