//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

#include "ErrorFile.h"
#include <iostream>
#include <sstream>
#include <unistd.h>
#include <string.h>

using namespace std;

extern string getTime();


ErrorFile::ErrorFile(const string& directory, const string& utName, const string& configFile)
{
    size_t typePos = configFile.find(".");
    if (typePos == string::npos)
        return; // No need for a tester-specific error file.

    // errFilename will be "xyz.err"

    size_t extPos      = utName.find(".ut");
    string name = utName.substr(0, extPos);
    string errName = name + ".err";
    string errFilename = directory + '/' + errName;

    // srcFilename will be "xyz.err.type"

    string srcFilename = errName;
    srcFilename += configFile.substr(typePos, configFile.length());

    string srcFullPath = directory + '/' + srcFilename;

    // Copy the tester-specific error file if necessary.

    if (access(srcFullPath.c_str(), R_OK) != 0)
        return; // No tester-specific error file found.

    (void)unlink(errFilename.c_str());
    int status = symlink(srcFilename.c_str(), errFilename.c_str());
    if (status != 0)
    {
        std::stringstream strm;
        strm << "failed to link " << srcFilename << " to " << errFilename << ": " << (strerror(errno) ? : "unknown error") << '\n';
        throw runtime_error(strm.str());
    }

    cerr << "ut_sequencer " << getTime() << ": using error file " << srcFilename << endl;

    // Remember what we did so that the destructor can undo it.

    linkedFilename = errFilename;
}


ErrorFile::~ErrorFile()
{
    if (!linkedFilename.empty())
        unlink(linkedFilename.c_str());
}
