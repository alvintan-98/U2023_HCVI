#include <string>
#include <vector>
#include <set>
class Simulator
{
public:
    Simulator(const std::string &releaseName, std::string simType);
    bool start(bool launcher = false);
    bool load(std::string unaFile);
    void cexCmd(std::string);
    std::set<std::string> getTpraList();
    std::set<std::string> getLoadedPlugins();
    bool CheckError();
    bool Unload();
    bool logCheck(std::string waferId, std::string type, bool open = false);
    bool logClear(std::string waferId, std::string type, bool open = false);
    void Stop();
    virtual ~Simulator();

    std::string getName();

private:
    std::string pid;
    std::string releaseName;
    std::string simName;
    std::string shortSimName;
    std::string customerDir;
    std::string simDir;
    void KillSimulator();
    void KillTesterManually();
};

