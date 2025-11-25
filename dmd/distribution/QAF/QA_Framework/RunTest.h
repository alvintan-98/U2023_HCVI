#ifndef _RUN_TEST_
#define _RUN_TEST_

#include <QMainWindow>
#include <iostream> 
#include "QAFMainWindow.h"
#include "QfcFileParser.h"


class QfcFileParser;

class RunTest 
{

public:
    RunTest();
    virtual ~RunTest();
    void TestInitialaze(const std::string &a_strTestPath);
    int RunUnitTest(const std::string &a_strKey = "", bool a_bIsClean = false, bool a_bIsSim = false);
    int CheckStatus();
    const std::string GetUnitTestName() const  { return m_strUnitTestName; }
    const std::string GetScriptName() const    { return m_strScriptName; }
    const std::string GetTestDir() const       { return m_strTestDir; } 
    const std::string GetTestType() const      { return m_strTestType; } 
    const std::string GetLogFile() const       { return m_strLogFile; }
    const std::string GetLogFilePath() const   { return (m_strTestDir + m_strLogFile); }
    const std::string GetTestKey() const       { return m_strTestKey; }
    const std::string GetQfcFilePath() const   { return (m_strTestDir + m_strQfcFile); }
    const std::string GetQfcFile() const       { return m_strQfcFile; }
    const std::string GetReadMeFile() const    { return m_strReadMeFile; }
    const std::string GetTestTime() const      { return m_strTestTime; }   
    const long long GetLoadBoardNumber() const { return m_ptrQfcFileParser->GetLoadBoardNumber(); }
    const std::string GetLoadBoardName() const { return m_ptrQfcFileParser->GetLoadBoardName(); }
    const std::string GetTestStatus() const    { return m_strTestStatus; }
    const std::string GetMaxTestTime() const   { return m_ptrQfcFileParser->GetMaxTestTime(); }
    
    void SetTestKey(const std::string &a_strKey);
    void SetUnitTestDir(const std::string &a_strTestPath);
    void SetTesterStartupTime( double a_dTesterTime );        
    
    double timeval_diff(struct timeval *a_start_time, struct timeval *a_end_time);
    void QfcParser();    
   
private:    
    QfcFileParser *m_ptrQfcFileParser; 
    std::string m_strUnitTestPath;    
    std::string m_strUnitTestName;
    std::string m_strScriptName;
    std::string m_strTestDir;
    std::string m_strTestKey;
    std::string m_strTestType;
    std::string m_strLogFile;
    std::string m_strTestStatus;
    std::string m_strQfcFile;
    std::string m_strReadMeFile;
    double m_dTesterStTime;
    std::string m_strTestTime;
};

#endif // _RUN_TEST_

