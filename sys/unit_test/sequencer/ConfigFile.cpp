//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

#include "ConfigFile.h"
#include <iostream>
#include <stdexcept>
#include <sstream>
#include <unistd.h>
#include <string.h>

using namespace std;

extern string getTime();


ConfigFile::ConfigFile(const string& directory, const string& configFilename)
{
    // Any config file?

    if (access(configFilename.c_str(), R_OK) != 0)
        return;

    cerr << "ut_sequencer " << getTime() << ": using config file " << configFilename << endl;

    if (configFilename == "unison_config")
        return; // No need for a specific config file, the default is ok.

    // Remember what we are going to do so that the destructor can undo it.

    linkedFilename = directory + "/unison_config";

    // Make a link from the specific config file.

    (void)unlink(linkedFilename.c_str()); // Get rid of any old file.
    if (symlink(configFilename.c_str(), linkedFilename.c_str()) != 0)
    {
        std::stringstream strm;
        strm << "linking " << configFilename << " to " << linkedFilename << " failed: " << (strerror(errno) ?: "unknown reason") << '\n';
        throw runtime_error(strm.str());
    }
}


ConfigFile::~ConfigFile()
{
    if (!linkedFilename.empty())
        unlink(linkedFilename.c_str());
}
