#pragma once
/*************************************************************************\
* (c) Copyright 2022-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "/vobs/sys/include/unit_test/UnitTestDebug.h"
#include "testerbus/resource/Resource.h"

namespace
{

std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

int32_t intVar(const char* name, int result = 0)
{
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_INT)
        {
            result = int32_t(expr.GetIntValue()[*ActiveSites.Begin()]);
        }
    }

    return result;
}

bool boolVar(const char* name, bool result = true)
{
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_BOOL)
        {
            result = bool(expr.GetBoolValue()[*ActiveSites.Begin()]);
        }
    }
    return result;
}

bool isLearnMode()
{
    static char *tmp = getenv("LTX_UT_ERROR_HANDLER");
    if (tmp)
        return true;
    return false;
}

int32_t verboseLevel()
{
    static char *tmp = getenv("VERBOSE");
    int32_t verboseLevel = intVar("Verbose", 1);

    if (tmp)
        verboseLevel = max(verboseLevel, (int32_t) strtol(tmp, 0, 10));

    return verboseLevel;
}

void dprintf(const char* format, ...)
{
    if (verboseLevel() >= 1)
    {
        char s[1024];
        va_list arglist;
        va_start(arglist, format);
        int size = vsnprintf(s, 1024, format, arglist);
        cout<<s;
        va_end(arglist);
    }
}

class PrologueEpilogue
{
public:
    PrologueEpilogue(string fileName, uint32_t lineNo, string testName, int doNotSkipFlag)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if (boolVar(mTestName.c_str(), true) && doNotSkipFlag)
        {
            mEnabled = true;
            cout << "TEST(" << mTestName << "):" << mLineNo << " begin" << std::endl;
        }
        else
        {
            mEnabled = false;
            if (!boolVar(mTestName.c_str(), true))
                cout << "TEST(" << mTestName << "):" << mLineNo << " skipping... The test is disabled." << std::endl;
            else
                cout << "TEST(" << mTestName << "):" << mLineNo << " skipping... Test is skipped due to negative results of previous tests." << std::endl;
        }
    }

    ~PrologueEpilogue()
    {
        if (mEnabled)
        {
            cout << "TEST(" << mTestName << "):" << mLineNo << " end" << std::endl;
            cout << endl;
        }
    }

public:
    bool mEnabled;
    std::string mFileName;
    uint32_t mLineNo;
    std::string mTestName;
};
}
