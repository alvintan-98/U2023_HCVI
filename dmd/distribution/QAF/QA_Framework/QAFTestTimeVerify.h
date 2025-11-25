#ifndef _QAF_TEST_TIME_VERIFY_
#define _QAF_TEST_TIME_VERIFY_
#include <QFile>

class QAFTestTimeVerify
{
public:
    QAFTestTimeVerify(); 
    ~QAFTestTimeVerify();
    void Init(const std::string &a_strTestName, const std::string &a_strLogFilePath, const std::string &a_strRevision);
    void SetTestName(const std::string &a_strTestName);
    const std::string GetTestName() const { return m_strTestName; }
    double GetAverageTestTime() const;
    void SetLogFilePath(const std::string &a_strLogFilePath);
    int GetCompareResult() const;
    void GetMaxAndAverageTimes(double &a_dMaxTime, double &a_dAverageTime);
    
private:
    void CreateTestTimeFileDir(const std::string &a_strDir);
    void CreateTestTimeFile(const std::string &a_strFile);
    void FindTestNameValid(QFile &a_obFile);
    const std::string GetDate() const;
    void ReplaceString(QFile &a_obFile, const QString &a_qstrBefore, const QString &a_qstrAfter);

    std::string m_strTestName;
    std::string m_strLogFilePath;
    std::string m_strTestTimeFileDirName;
//     std::string m_strTestTimePath;
    double m_dMaxTestTime;
    int m_iRevision;
    mutable double m_dAverageTestTime;
    int m_iResult;
};


#endif // _QAF_TEST_TIME_VERIFY_

