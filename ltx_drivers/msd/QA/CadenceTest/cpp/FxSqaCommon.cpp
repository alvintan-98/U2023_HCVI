#include <string>
#include "FxSqaCommon.h"
#include "TestExecApi.h"

static const int TEST_LINE_SIZE = 1024;                                    
static const int FAIL_LIST_SIZE = 20;

static char g_lineBuf[TEST_LINE_SIZE];
static char g_resultMsg[2][5] = {"FAIL", "pass"};

struct FailData {
    char testLine[TEST_LINE_SIZE];
};

int g_failCount = 0;
static FailData g_failList[FAIL_LIST_SIZE];

// Format for test result line
// testNumber testMessage pass/FAIL strData 
static char g_lineFmt[] = "%d\t%s\t%s\t%s";

static int g_autoTestNumber = 1;

void LogFail(const char* testLine)
{
    if (g_failCount < FAIL_LIST_SIZE) {
        strcpy(g_failList[g_failCount].testLine, testLine);
    }
    g_failCount++;
}

void PrintMessage(const char* msg, bool result)
{
    printf("%s\n", msg);
//    TraceMessage(msg, MESSAGE_TYPE_INFO);
}

void TestMessage(const char* msg, bool result)
{
    if (!result)
        LogFail(g_lineBuf);
    PrintMessage(msg, result);
}

int ValidTestNumber(int testNumber)
{
    if (0 == testNumber)
        return g_autoTestNumber++;
    else {
        g_autoTestNumber = testNumber + 1;
        return testNumber;
    }
}

bool TestResult(int testNumber, const char* testName, bool result)
{
    int tn = ValidTestNumber(testNumber);
    const char* statusMsg;

    sprintf(g_lineBuf, g_lineFmt, tn, testName, g_resultMsg[result?1:0], "");
    TestMessage(g_lineBuf, result);

    return result;
}

bool TestInt(int testNumber, const char* testName, int value, 
             int expected, const char* fmt)
{
    int tn = ValidTestNumber(testNumber);
    const char* statusMsg;
    bool result = (value == expected);

    char fmtStr[64];
    if (fmt && *fmt)
        sprintf(fmtStr, "%s\t%s", fmt, fmt);
    else
        strcpy(fmtStr, "%d\t%d");

    char dataStr[128];
    sprintf(dataStr, fmtStr, value, expected);

    sprintf(g_lineBuf, g_lineFmt, tn, testName, g_resultMsg[result?1:0], dataStr);
    TestMessage(g_lineBuf, result);

    return result;
}

bool TestLimits(int testNumber, const char* testName, double value, 
                double lowLimit, double highLimit)
{
    int tn = ValidTestNumber(testNumber);
    const char* statusMsg;
    bool result = (value >= lowLimit && value <= highLimit);

    char dataStr[128];
    sprintf(dataStr, "%f\t%f\t%f", value, lowLimit, highLimit);

    sprintf(g_lineBuf, g_lineFmt, tn, testName, g_resultMsg[result?1:0], dataStr);
    TestMessage(g_lineBuf, result);

    return result;
}

bool TestStr(int testNumber, const char* testName, const char* value, const char* expected)
{
    int tn = ValidTestNumber(testNumber);
    const char* statusMsg;
    bool result;
	if (value)
		result = (strcmp(value, expected) == 0);
	else
		result = (expected == NULL) || (*expected == '\0');

    char dataStr[128];
    sprintf(dataStr, "\"%s\"\t\"%s\"", value ? value : "(NULL)", expected? expected : "(NULL)");

    sprintf(g_lineBuf, g_lineFmt, tn, testName, g_resultMsg[result?1:0], dataStr);
    TestMessage(g_lineBuf, result);

    return result;
}


// ignore whitespace
bool TestStrWS(int testNumber, const char* testName, const char* value, const char* expected)
{
    int tn = ValidTestNumber(testNumber);
	
    bool result = true;
	const char *v = value;
	const char *e = expected;
	while(result && v && *v && *e) {
		while (*v && isspace(*v))
			v++;

		while (*e && isspace(*e))
			e++;

		result = (*v == *e);
		e++;
		v++;
	}

    char dataStr[128];
    sprintf(dataStr, "\"%s\"\t\"%s\"", value?value:"(NULL)", expected?expected:"(NULL)");

    sprintf(g_lineBuf, g_lineFmt, tn, testName, g_resultMsg[result?1:0], dataStr);
    TestMessage(g_lineBuf, result);

    return result;	
}

void ClearTestFails()
{
    g_failCount = 0;
}

void PrintTestFails()
{
    if (g_failCount > 0) {
        sprintf(g_lineBuf, "%d tests FAILED", g_failCount);
        PrintMessage(g_lineBuf, false);
        for (int i = 0; i < g_failCount && i < FAIL_LIST_SIZE; i++) {
            PrintMessage(g_failList[i].testLine, false);
        }
    }
    else
        PrintMessage("All tests PASSED", false);
}

