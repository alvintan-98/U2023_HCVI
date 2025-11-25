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



#include "TestDetails.h"

namespace UnitTest {

class RunScopeBase
{
public:
    inline virtual ~RunScopeBase() {}
};

typedef RunScopeBase * (*runscope_func_type)(const TestDetails &);

// This function sets a function pointer that returns a subclass of type RunScopeBase
// That function will be called before a Test is ran, and then the returned pointer
// will be deleted after the Test finished.
void SetRunScopeCreateInstance(runscope_func_type);

class TestResults;
class TestList;

class Test
{
public:
    Test(char const* testName, char const* suiteName = "DefaultSuite", char const* filename = "", int lineNumber = 0);
    virtual ~Test();
    void Run(TestResults& testResults) const;

    TestDetails const m_details;
    Test* next;
    mutable bool m_timeConstraintExempt;

    static TestList& GetTestList();

private:
    virtual void RunImpl(TestResults& testResults_) const;
    virtual void SetDetails(void) const {};
    Test(Test const&);
    Test& operator =(Test const&);
};


}


