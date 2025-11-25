#include <iostream>
#include <sstream>

#include <boost/filesystem.hpp>
namespace fs = boost::filesystem;

int main(int argc, char * argv[])
{
    fs::path wsToolPath = fs::read_symlink("/proc/self/exe").parent_path() / "WorkspaceTool";
    try
    {
        if (!fs::exists(wsToolPath))
            throw std::runtime_error("Could not find WorkspaceTool");
        
        wsToolPath = fs::canonical(wsToolPath);

        setenv("QT_XCB_FORCE_SOFTWARE_OPENGL", "1", 1);
        std::string strPath = wsToolPath.string();
        const char * cstrPath = strPath.c_str();
        argv[0] = const_cast<char *>(cstrPath);
        return execvp(cstrPath, argv);
    }
    catch(std::exception & ex)
    {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
}
