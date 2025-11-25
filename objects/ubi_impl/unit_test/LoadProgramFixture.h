#include <string>

struct LoadProgramFixture
{
    LoadProgramFixture(std::string filePath);
    virtual ~LoadProgramFixture();

    int i;
    std::string m_releaseName;
    std::string m_testerName;
};