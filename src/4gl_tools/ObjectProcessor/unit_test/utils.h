#pragma once
#include <string>
#include <vector>
#include <boost/filesystem.hpp>
#include <unit_test/LtxSutMacros.h>

namespace fs = boost::filesystem;

std::string DiffFile(const std::string& a, const std::string& b)
{
    std::string           command("/bin/diff -I Unison:SyntaxRevision");
    // TODO: __MidLevel is new syntax in HSI3X and it has seeped its way into U2023_SPR. Remove this ignore directive once HSI3X delivers.
    command += " -I '__Alias Q { __Data = .*; __Direction = Input; __Source = Pat; }'";
    command += " --ignore-all-space " + a + " " + b;
    std::array<char, 128> buffer;
    std::string           result;

    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe)
        throw std::runtime_error("Could not execute " + command);
    while (fgets(buffer.data(), 128, pipe) != NULL)
    {
        result += buffer.data();
    }
    int status = pclose(pipe);
    if (status)
        result += "FAILED: diff command returned fail status. " + command + "\n";

    return result;
}

std::vector<std::pair<std::string, std::string>> compareProgram(const std::string& loaddir, const std::string& savedir)
{
    IMPORT_UT_CONTEXT();
    std::vector<std::pair<std::string, std::string>> rval;
    std::string                                      unaFile;
    fs::recursive_directory_iterator                 unaIt(loaddir);
    fs::recursive_directory_iterator                 end;
    while (unaIt != end)
    {
        if (!fs::is_directory(*unaIt) && (unaIt->path().extension() == ".una" || unaIt->path().extension() == ".uno"))
        {
            const std::string filename = unaIt->path().filename().string();
            auto              diff     = DiffFile(unaIt->path().string(), savedir + "/" + filename);
            CHECK(diff.empty());
            if (!diff.empty())
                std::cout << "diffs for file: " << filename << std::endl
                          << diff << std::endl;
            rval.push_back(make_pair(filename, diff));
        }
        ++unaIt;
    }
    return rval;
}
