#include "string"

using namespace std;


//-----------------------------------------------------------------------------
//
// Checks if the string ends with the suffix
//
//-----------------------------------------------------------------------------

bool endsWith(const string &str, const string &suffix)
{
    if (str.size() < suffix.size())
        return false;

    return str.compare(str.size() - suffix.size(), suffix.size(), suffix) == 0;
}

