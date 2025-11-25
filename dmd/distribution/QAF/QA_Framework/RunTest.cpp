#include <fstream>
#include <QtGui>
#include <sys/time.h>
#include "QAFDefine.h"
#include "RunTest.h"


RunTest::
RunTest()
      : m_strUnitTestName(""),
        m_strScriptName(""),
        m_strTestDir(""),
        m_strTestKey(""), 
        m_strTestType(""), 
        m_strLogFile(""),
        m_strTestStatus(""),
        m_strQfcFile(""),
        m_dTesterStTime(0),
        m_strTestTime("0")
{
    m_ptrQfcFileParser = new QfcFileParser();
}

void RunTest::
TestInitialaze(const std::string &a_strTestPath)
{
    //std::cout << "Unit Test Path  " << m_strUnitTestPath << std::endl;     // For Debug   TODO
    
    m_strQfcFile = a_strTestPath.substr((a_strTestPath.find_last_of('/') + 1), a_strTestPath.size());
    //std::cout << "QFC file Name   " << m_strQfcFile << std::endl;      // For Debug   TODO
    //
    m_strTestDir = m_strUnitTestPath + a_strTestPath.substr(0,(a_strTestPath.find_last_of('/') + 1));
    //std::cout << "Dir Name   " << m_strTestDir << std::endl;      // For Debug   TODO
    
    m_strUnitTestName = m_strQfcFile;
    m_strUnitTestName.erase(m_strUnitTestName.length() - 3, m_strUnitTestName.length());
    m_strUnitTestName.append("ut");    
      // std::cout << "Test Name   " << m_strUnitTestName << std::endl;      // For Debug   TODO
    m_strScriptName = m_strQfcFile;
    m_strScriptName.erase(m_strScriptName.length() - 3, m_strScriptName.length());
    m_strScriptName.append("scr");    

      
/*    m_strTestType = m_strUnitTestName.substr(0, m_strUnitTestName.find_last_of('.'));
    m_strTestType = m_strTestType.substr(m_strTestType.size() - 3, m_strTestType.size());
   // std::cout << "Type " << m_strTestType << std::endl;*/
    
    m_strLogFile = m_strUnitTestName;
    m_strLogFile.erase(m_strLogFile.length() - 2, m_strLogFile.length());
    m_strLogFile.append("log");
   // std::cout << "Log File Name   " << m_strLogFile << std::endl;      // For Debug   TODO
    
    m_strReadMeFile = m_strTestDir + "README.txt";
    //std::cout << "README.txt File Name   " << m_strReadMeFile << std::endl;      // For Debug   TODO
    //std::cout << "QFC file Name   " << m_strTestDir + m_strQfcFile << std::endl;      // For Debug   TODO
    m_ptrQfcFileParser->ReadQfcFile(m_strTestDir + m_strQfcFile);
    
    m_strTestType = m_ptrQfcFileParser->GetProgramTypeName();
    m_strTestStatus = m_ptrQfcFileParser->GetTestStatus();   // std::cout << "Type " << m_strTestType << std::endl;
    
}

void RunTest::SetUnitTestDir(const std::string &a_strTestPath)
{
    m_strUnitTestPath = a_strTestPath;
}

std::string DoubleToString(double a_dValue)
{
    std::ostringstream out;
    out << a_dValue;
    
    return out.str();
}

double RunTest::timeval_diff(struct timeval *a_start_time, struct timeval *a_end_time)
{
    double dMtime = 0.0;
    long lSeconds = 0, lUseconds = 0;
    
    lSeconds  = a_end_time->tv_sec  - a_start_time->tv_sec;
    lUseconds = a_end_time->tv_usec - a_start_time->tv_usec;
    dMtime = (((lSeconds) * 1000 + lUseconds/1000) /*+ 0.5*/) / 1000.0;
    
    m_strTestTime = DoubleToString(dMtime);
//     std::cout << "Test Time is = " << m_strTestTime << std::endl;      // TODO for debug

    return dMtime;
}

void RunTest::SetTesterStartupTime( double a_dTesterTime )
{
    m_dTesterStTime = a_dTesterTime;
}
 
int RunTest::
RunUnitTest(const std::string &a_strKey, bool a_bIsClean, bool a_bIsSim)
{
struct timeval obStartTesterTime,
                obEndTesterTime;

int iStatus = -1;
m_strTestKey = a_strKey;
std::string strCmd = "";
        
    gettimeofday(&obStartTesterTime, NULL);  
    if (chdir(m_strTestDir.c_str())) {
        std::cout << std::endl << "ERROR: Failed to change to directory containing Criteria File: " << std::endl;
        iStatus = 0;
        return iStatus;
    }
    else{
        
        if (a_bIsClean){
            std::string strMakeClean = m_strUnitTestName;
            strMakeClean.erase(strMakeClean.length() -2, strMakeClean.length());
            strMakeClean.append("make");
            strCmd = "sh -c \"make -f " + strMakeClean + " clean" "\" "; 
//             std::cout << strCmd << std::endl;
            iStatus= system(strCmd.c_str());
        }
        
        std::cout << "For Unit Test  Log (see: " << m_strLogFile << ")" << std::endl;
        
        //std::cout << "TESTER TYPE =  " << m_ptrQfcFileParser->GetTesterType() << std::endl;            //TODO
        if (a_bIsSim)
        {
            if ( (m_ptrQfcFileParser->GetTesterType() != "1") && (m_ptrQfcFileParser->GetTesterType() != "") )
            {
                m_strTestKey.replace(9, 3, "FX1");
            }
            else {
                m_strTestKey.replace(9, 3, "DMD");
            }
        }
        strCmd = "sh -c \"./" + m_strUnitTestName + " " + m_strTestKey + "\" >& " + m_strLogFile;
        
        if ( m_ptrQfcFileParser->GetProgramTypeName().compare("Script") == 0 )
        {
          strCmd = "sh -c \"source " + m_strScriptName + " " + "\" >& " + m_strLogFile;
          //std::cout << "This is Script   " << std::endl; 
        }
        
        //std::cout << strCmd.c_str() << std::endl;     //TODO
        g_strUitTestName = m_strUnitTestName;         
        iStatus = system(strCmd.c_str());

    }
    
    gettimeofday(&obEndTesterTime, NULL);
    SetTesterStartupTime( timeval_diff(&obStartTesterTime, &obEndTesterTime) );

	if (!a_bIsSim) {
		std::string copy_error_log_command;
		copy_error_log_command = "cp -f /opt/ltx_nic/log/error.log error.log";
		std::cout << copy_error_log_command << "\n";
		system(copy_error_log_command.c_str());
	}
    
    return iStatus;    // if iStatus == 0 then ERROR 
}

void RunTest::
SetTestKey(const std::string &a_strKey)
{
    m_strTestKey = a_strKey;
}

int RunTest::
CheckStatus ()
{
/*    std::string strLogFilePath = m_strTestDir + m_strLogFile;
    std::ifstream logFile(strLogFilePath.c_str());
    std::string line;
    if ( logFile) {
        while ( !logFile.eof() ) {
            logFile >> line ;
            if (line == "FAILURE:") {
                return 0;
            }
        }
    }
    else {
        std::cout << "Can't open log file !!!" << std::endl;
    }
    logFile.close();
 */
    int iStatus = -1;
    std::string strLogFilePath = m_strTestDir + m_strLogFile;
    std::ifstream logFile(strLogFilePath.c_str());
    std::string line;

    bool isPass = false, isFail = false;
    int iTestResultType  =  atoi(m_ptrQfcFileParser->GetTestResultType().c_str());
//     std::cout << "iTestResultType = " << iTestResultType << std::endl;
    if ( logFile) {
        const int iBuffSize = 1024;
        char buff[iBuffSize];
        while ( !logFile.eof() ) {
            logFile >> line ;
            if (line == "FAILURE:") {
                logFile.getline(buff, iBuffSize);
                line = buff;
                if ((int)line.find("out of") != -1) {
                    isFail = true; 
                }
            }
            else if (line == "Success:") {
                logFile.getline(buff, iBuffSize);
                line = buff;
                if ((int)line.find("passed") != -1) {
                    isPass = true; 
                }
            }
            
        }
        
     }
    else {
        std::cout << "Can't open log file !!!" << std::endl;
    }
    logFile.close();
 
    if (!isPass && !isFail)
    {
        iStatus = QAF_UNIT_TEST_ERR;
    }
    else if ( iTestResultType == QA_EXPECT_PASS ) {
        if ( isPass && !isFail ){
            iStatus = QAF_PASS;
        }
        else
            iStatus = QAF_XPCT_PASS_ERR;
        
    }
    else if ( iTestResultType == QA_EXPECT_FAIL ){
        if ( !isPass && isFail )
            iStatus = QAF_PASS;
        else
            iStatus = QAF_XPCT_FAIL_ERR;
    }
    
    
    return iStatus;
}

RunTest::~RunTest()
{
    delete m_ptrQfcFileParser;
}
