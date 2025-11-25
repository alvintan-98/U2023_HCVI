#ifndef FXSQACOMMON_H
#define FXSQACOMMON_H

extern int g_failCount;

int ValidTestNumber(int testNumber);

void LogFail(const char* testLine);

bool TestResult(int testNumber, const char* testName, bool result);

bool TestInt(int testNumber, const char* testName, int value, 
             int expected, const char* fmt = NULL);

bool TestLimits(int testNumber, const char* testName, double value, 
                double lowLimit, double highLimit);

bool TestStr(int testNumber, const char* testName, const char* value, const char* expected);

// ignore whitespace
bool TestStrWS(int testNumber, const char* testName, const char* value, const char* expected);

void ClearTestFails();
void PrintTestFails();

#endif //FXSQACOMMON_H

