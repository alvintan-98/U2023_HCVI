#include <string>

//-----------------------------------------------------------------------------
//
// RAII class to clean up simulator directories
//
//-----------------------------------------------------------------------------

class Simulator
{
public:
    Simulator(bool isMain, const std::string &utPath);
    Simulator(Simulator && ot);
    Simulator(const Simulator&) =delete;
    Simulator& operator=(const Simulator&) =delete;
    ~Simulator();

private:
    std::string simName;
};

