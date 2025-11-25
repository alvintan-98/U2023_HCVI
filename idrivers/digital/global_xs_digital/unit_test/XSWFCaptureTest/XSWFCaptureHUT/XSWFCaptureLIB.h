#pragma once
#include <Unison.h> 

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <map>
#include <algorithm>


////////////////////////////////////////////////////////////////////////////////
using namespace std;

namespace
{
////////////////////////////////////////////////////////////////////////////////
#define LOCAL static
#define CHECK_FALSE(x) CHECK(x == false)
////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "
#define cerror cout<<__FILE__ << ":" << __LINE__ << ": error: "
////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction);
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)
////////////////////////////////////////////////////////////////////////////////
#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
#if 1
LOCAL void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag);

#define BREAKPOINT(name, failFlag)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name), failFlag)

#endif

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
#if 1
LOCAL std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}
#endif



////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
LOCAL void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag)
{
    char msg[512];
    char any[512];
    char byFunc[512];
    char byLabel[512];

    snprintf(msg, 512, "Breakpoint \"%s\" at TEST(%s):%i", label, func, line);

    snprintf(any, 512, "%s", "Any");
    if (RunTime.BreakpointActive(any))
    {
        // RunTime.Breakpoint(any, msg);
    }

    snprintf(byFunc, 512, "%s", label);
    if (RunTime.BreakpointActive(byFunc))
    {
        //RunTime.Breakpoint(byFunc, msg);
    }

    snprintf(byLabel, 512, "TEST(%s)", func);
    if (RunTime.BreakpointActive(byLabel))
    {
        //RunTime.Breakpoint(byLabel, msg);
    }

    if (BoolS("DumpOnFail") && failFlag)
    {

        cout << endl;
    }

    if (RunTime.BreakpointActive("OnFail") && failFlag)
    {

        cout << msg << endl;

        RunTime.Breakpoint("OnFail", msg);
    }
    else if (BoolS("CompaundBreakpoins"))
    {
        if (RunTime.BreakpointActive(byFunc) && RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
    }
    else
    {
        if (RunTime.BreakpointActive(any))
        {
            cout << msg << endl;
            RunTime.Breakpoint(any, msg);
        }
        if (RunTime.BreakpointActive(byFunc))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byFunc, msg);
        }

        if (RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
    }
}


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " begin   " << mTestName << std::endl;
        }
        else
        {
            cout << mFileName << ":" << mLineNo << " skipping " << mTestName << std::endl;
        }
    }

    ~EntryExitMessage()
    {
        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " end     " << mTestName << std::endl;
        }
        cout << std::endl;
    }

private:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};

}
