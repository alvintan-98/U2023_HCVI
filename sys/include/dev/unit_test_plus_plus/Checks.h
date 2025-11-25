#pragma once

/*************************************************************************\
* Copyright (c) 2006 Noel Llopis and Charles Nicholson                    *
*                                                                         *
* Permission is hereby granted, free of charge, to any person obtaining   *
* a copy of this software and associated documentation files (the         *
* "Software"), to deal in the Software without restriction, including     *
* without limitation the rights to use, copy, modify, merge, publish,     *
* distribute, sublicense, and/or sell copies of the Software, and to      *
* permit persons to whom the Software is furnished to do so, subject to   *
* the following conditions:                                               *
*                                                                         *
* The above copyright notice and this permission notice shall be included *
* in all copies or substantial portions of the Software.                  *
*                                                                         *
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,         *
* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF      *
* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  *
* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY    *
* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,    *
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE       *
* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                  *
\*************************************************************************/


#include "TestResults.h"
#include "MemoryOutStream.h"
#include "Config.h"
#include <iostream>

namespace UnitTest {

// This is used to guardband the limits in AreClose(). By default the GuardBand is 1 (100%)
// To tighten the limits set guardband to 0.9, 0.8,... (90 or 80 percent)

inline double getGuardBand()
{
    static double gBand = 1.0; // default to no Guardband.  in AreClose()
    static bool done = false;
    if (!done) {
        done = true;
        const char *check = getenv("CHECK_CLOSE_GUARDBAND");
        if (check) {
            gBand = atof(check);
            std::cout << " CHECK_CLOSE_GUARDBAND changed to " << gBand << std::endl;
        }
    }
    return gBand;
}

template< typename Value >
bool Check(Value const value)
{
    return !!value; // doing double negative to avoid silly VS warnings
}


template< typename Expected, typename Actual >
void CheckEqual(TestResults& results, Expected const & expected, Actual const & actual, TestDetails const& details)
{
    if (!(actual == expected))
    {
        UnitTest::MemoryOutStream stream;
        stream << "Expected " << expected << " but was " << actual;

        results.OnTestFailure(details, stream.GetText());
    }
}

void CheckEqual(TestResults& results, char const* expected, char const* actual, TestDetails const& details);

void CheckEqual(TestResults& results, char* expected, char* actual, TestDetails const& details);

void CheckEqual(TestResults& results, char* expected, char const* actual, TestDetails const& details);

void CheckEqual(TestResults& results, char const* expected, char* actual, TestDetails const& details);

template< typename Expected, typename Actual, typename Tolerance >
bool AreClose(Expected const & expected, Actual const & actual, Tolerance const & tolerance)
{
  double gBand=  getGuardBand();
  return (actual >= (expected - (tolerance * gBand))) && (actual <= (expected + (tolerance * gBand)));
}

template< typename Expected, typename Actual, typename Tolerance >
void CheckClose(TestResults& results, Expected const & expected, Actual const & actual, Tolerance const & tolerance,
                TestDetails const& details)
{
    if (!AreClose(expected, actual, tolerance))
    { 
        UnitTest::MemoryOutStream stream;
        stream << "Expected " << expected << " +/- " << tolerance << " but was " << actual;

        results.OnTestFailure(details, stream.GetText());
    }
}

template< typename Min, typename Max, typename Actual >
bool AreRange(Min const & min, Max const & max, Actual const & actual)
{
    return (actual >= min) && (actual <= max);
}

template< typename Min, typename Max, typename Actual >
void CheckRange(TestResults& results, Min const & min, Max const & max, Actual const & actual,
                TestDetails const& details)
{
    if (!AreRange(min, max, actual))
    { 
        UnitTest::MemoryOutStream stream;
        stream << "Defined min " << min << ", defined max " << max << ", actual " << actual;

        results.OnTestFailure(details, stream.GetText());
    }
}

template< typename Expected, typename Actual >
void CheckArrayEqual(TestResults& results, Expected const expected, Actual const actual,
                int const count, TestDetails const& details)
{
    bool equal = true;
    for (int i = 0; i < count; ++i)
        equal &= (expected[i] == actual[i]);

    if (!equal)
    {
        UnitTest::MemoryOutStream stream;
        stream << "Expected [ ";
        for (int i = 0; i < count; ++i)
            stream << expected[i] << " ";
        stream << "] but was [ ";
        for (int i = 0; i < count; ++i)
            stream << actual[i] << " ";
        stream << "]";

        results.OnTestFailure(details, stream.GetText());
    }
}

template< typename Expected, typename Actual, typename Tolerance >
bool ArrayAreClose(Expected const & expected, Actual const & actual, int const count, Tolerance const & tolerance)
{
    bool equal = true;
    for (int i = 0; i < count; ++i)
        equal &= AreClose(expected[i], actual[i], tolerance);
    return equal;
}

template< typename Expected, typename Actual, typename Tolerance >
void CheckArrayClose(TestResults& results, Expected const expected, Actual const actual,
                   int const count, Tolerance const tolerance, TestDetails const& details)
{
    bool equal = ArrayAreClose(expected, actual, count, tolerance);

    if (!equal)
    {
        UnitTest::MemoryOutStream stream;
        stream << "Expected [ ";
        for (int i = 0; i < count; ++i)
            stream << expected[i] << " ";
        stream << "] +/- " << tolerance << " but was [ ";
        for (int i = 0; i < count; ++i)
            stream << actual[i] << " ";
        stream << "]";

        results.OnTestFailure(details, stream.GetText());
    }
}

template< typename Expected, typename Actual, typename Tolerance >
void CheckArray2DClose(TestResults& results, Expected const expected, Actual const actual,
                   int const rows, int const columns, Tolerance const tolerance, TestDetails const& details)
{
    bool equal = true;
    for (int i = 0; i < rows; ++i)
        equal &= ArrayAreClose(expected[i], actual[i], columns, tolerance);

    if (!equal)
    {
        UnitTest::MemoryOutStream stream;
        stream << "Expected [ ";    
        for (int i = 0; i < rows; ++i)
        {
            stream << "[ ";
            for (int j = 0; j < columns; ++j)
                stream << expected[i][j] << " ";
            stream << "] ";
        }
        stream << "] +/- " << tolerance << " but was [ ";
        for (int i = 0; i < rows; ++i)
        {
            stream << "[ ";
            for (int j = 0; j < columns; ++j)
                stream << actual[i][j] << " ";
            stream << "] ";
        }
        stream << "]";

        results.OnTestFailure(details, stream.GetText());
    }
}


 bool CheckFilesMatch(std::string const datafile, std::string const goldfile, bool const exact);

template< typename Datafile, typename Goldfile, typename Exact >
void CheckFile(TestResults& results, Datafile const & datafile, Goldfile const & goldfile, Exact const & exact, TestDetails const& details)
{
    if (!CheckFilesMatch(datafile, goldfile, exact))
    { 
        UnitTest::MemoryOutStream stream;
        stream << "Files" << datafile << " and " << goldfile << " do not match";

        results.OnTestFailure(details, stream.GetText());
    }
}

}
