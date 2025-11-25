#include <algorithm>
#include <vector>
#include <string>

using namespace std;


//-----------------------------------------------------------------------------
//
// This function splits a string into separate words based on the delimiters.
//
//-----------------------------------------------------------------------------

vector<string> split(const string &input, const string &delims)
{
    vector<string> output;
    auto first = input.begin();
    auto second = first;

    while (second != input.end())
    {
        second = find_first_of(first, input.end(),
                               delims.begin(), delims.end());

        if (second != first)
            output.push_back(string(first, second));

        if (second != input.end())
            first = second + 1;
    }

    return output;
}


