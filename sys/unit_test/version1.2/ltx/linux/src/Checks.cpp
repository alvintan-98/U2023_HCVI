#include "Checks.h"
#include <cstring>
#include <iostream>
#include <fstream>

namespace UnitTest {

namespace {

void CheckStringsEqual(TestResults& results, char const* const expected, char const* const actual, 
                       TestDetails const& details)
{
    if (std::strcmp(expected, actual))
    {
        UnitTest::MemoryOutStream stream;
        stream << "Expected " << expected << " but was " << actual;

        results.OnTestFailure(details, stream.GetText());
    }
}

}


void CheckEqual(TestResults& results, char const* const expected, char const* const actual,
                TestDetails const& details)
{
    CheckStringsEqual(results, expected, actual, details);
}

void CheckEqual(TestResults& results, char* const expected, char* const actual,
                TestDetails const& details)
{
    CheckStringsEqual(results, expected, actual, details);
}

void CheckEqual(TestResults& results, char* const expected, char const* const actual,
                TestDetails const& details)
{
    CheckStringsEqual(results, expected, actual, details);
}

void CheckEqual(TestResults& results, char const* const expected, char* const actual,
                TestDetails const& details)
{
    CheckStringsEqual(results, expected, actual, details);
}


bool CheckFilesMatch(std::string const datafile, std::string const goldfile, bool const exact)
{
    bool different = false;
    std::ifstream datastr(datafile.c_str(), std::ifstream::in);
    std::ifstream goldstr(goldfile.c_str(), std::ifstream::in);

    while (!goldstr.eof() && !different) {

        std::string goldline;
        getline(goldstr, goldline);

        // if data file is empty, it's shorter and we're done
        if (datastr.eof())
            different = true;

        else {
            std::string dataline;

            if (exact) {
                // compare one line
                getline(datastr, dataline);
                if (goldline.compare(dataline) != 0)
                    different = true;
            }
            else {
                // look for a matching line, ignoring lines that don't match
                bool linematch = false;
                while (!datastr.eof() && !linematch) {
                    getline(datastr, dataline);
                    if (goldline.compare(dataline) == 0)
                        linematch = true;
                }
                
                // if no matching line, files are different
                if (!linematch)
                    different = true;
            }              
        }
    }

    // for exact match, if data file has more lines, it's longer and different
    // for subset, extra lines in the file don't matter
    if (exact && !datastr.eof())
        different = true;
    
    datastr.close();
    goldstr.close();
    return !different;

}


} //namespace

