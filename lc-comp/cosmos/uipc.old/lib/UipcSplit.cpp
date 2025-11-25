#include "UipcSplit.h"
#include <algorithm>

using namespace std;


//-----------------------------------------------------------------------------
//
// Splits a string into separate parts
//
//-----------------------------------------------------------------------------

vector<string> LTXC::Uipc::split(const string& input, const string& delims)
{
    vector<string> output;
    auto           first  = input.begin();
    auto           second = first;

    while (second != input.end())
    {
        second = find_first_of(first, input.end(),
                               delims.begin(), delims.end());

        output.push_back(string(first, second));
        if (second != input.end())
            first = second + 1;
    }

    return output;
}
