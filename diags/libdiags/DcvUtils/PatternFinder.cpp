#include "UnisonPlugin.h"
#include <vector>
namespace DCV
{
    std::string GetPatternFilePath(const std::string &instrument, const std::string &name)
    {
        std::string fileName = name;
        std::vector<std::string> PatternPath = UTL::Plugin::GetDiagnosticPatternPaths(instrument);
        if(PatternPath.size())
        {
            if(fileName.empty()) return PatternPath[0]+ "/"; 
            fileName = (PatternPath[0] + "/" + fileName);
            return fileName;
        }
        return "";
    }
}

