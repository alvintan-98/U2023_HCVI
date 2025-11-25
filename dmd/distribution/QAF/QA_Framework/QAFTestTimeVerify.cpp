#include <iostream> //TODO
#include <fstream>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include <QMessageBox>
#include <QTextStream>

#include "QAFTestTimeVerify.h"


QAFTestTimeVerify::QAFTestTimeVerify() :
                                        m_strTestName(""),
                                        m_strLogFilePath(""),
                                        m_strTestTimeFileDirName(""),
                                        m_dMaxTestTime(0.0),
                                        m_iRevision(0),
                                        m_dAverageTestTime(0.0),
                                        m_iResult(0)
                                        
{
 
}

QAFTestTimeVerify::~QAFTestTimeVerify()
{
 ;
}

void QAFTestTimeVerify::Init(const std::string &a_strTestName, const std::string &a_strLogFilePath, const std::string &a_strRevision)
{
    m_strTestName = a_strTestName;
    m_strLogFilePath = a_strLogFilePath;
    m_iRevision = atoi(a_strRevision.c_str());
    char host[HOST_NAME_MAX];
    gethostname(host, sizeof(host));
    std::string strHostName(host);

    std::string strCsvFile =  "/opt/ltx/testers/test_time.csv";
    CreateTestTimeFileDir("/opt/ltx/testers/" + strHostName);
    CreateTestTimeFile("/opt/ltx/testers/" + strHostName + "/summary/test_time.csv");
}

void QAFTestTimeVerify::CreateTestTimeFileDir(const std::string &a_strDir)
{
    std::string tempHostNameDir = a_strDir;
    DIR *dir = opendir(tempHostNameDir.c_str());
    if ( !dir ){
        if (0 != mkdir(tempHostNameDir.c_str(), 0777)){
            std::string strError("ERROR: unable to create \"");
            strError.append(tempHostNameDir + " : ");
            QMessageBox errMmsg;
            errMmsg.setIcon( QMessageBox::Critical);
            errMmsg.setText(strError.c_str());
            errMmsg.setInformativeText(strerror(errno));
            errMmsg.exec();
        }
        static std::string tempSymmaryDir = tempHostNameDir + "/" + "summary";   
        CreateTestTimeFileDir(tempSymmaryDir);
    }
}

void QAFTestTimeVerify::CreateTestTimeFile(const std::string &a_strFile)
{
    m_strTestTimeFileDirName = a_strFile;
    
    QFile CsvFile(a_strFile.c_str());
    if (!CsvFile.exists())
    {
        if (CsvFile.open(QFile::WriteOnly | QFile::Truncate))
        {
            QTextStream data(&CsvFile);
            QStringList strList;
            
            strList << "Test Case Name" << "Max Test Time" << "Revision" << "Last Update" << "Build Name" << "Comments";
            data << strList.join(",") + "\n";
            strList.clear();
    
            CsvFile.close();
        }
    }
    FindTestNameValid(CsvFile);
}

void QAFTestTimeVerify::GetMaxAndAverageTimes(double &a_dMaxTime, double &a_dAverageTime)
{
    a_dMaxTime = m_dMaxTestTime;
    a_dAverageTime = m_dAverageTestTime;
}

void QAFTestTimeVerify::FindTestNameValid(QFile &a_obFile)
{
bool isValid = false;
m_iResult = 0;
int iRev = 0;
QString qstrBefore = "";
QString qstrAfter = "";

    if (a_obFile.open(QFile::ReadWrite))
    {   
        m_dAverageTestTime = GetAverageTestTime();
        m_dMaxTestTime = m_dAverageTestTime + m_dAverageTestTime * 0.05;
        QString tempRevision, tempMaxTestTime;

        QTextStream testTimedata(&a_obFile);
        QStringList strListRous;
        QString qstrTestName;
               
        while (!testTimedata.atEnd()){ 
            qstrTestName = testTimedata.readLine();
            strListRous = qstrTestName.split(',');

            if (strListRous[0].toStdString() == m_strTestName)
            {
                if (strListRous[2].toDouble() < m_iRevision)
                {
                    qstrBefore = qstrTestName;

                    std::string tempComent = "The revision in  \".qfc\" was more than in test_time.csv";
                    strListRous = QStringList() << m_strTestName.c_str() << tempMaxTestTime.setNum(m_dMaxTestTime) << tempRevision.setNum(m_iRevision)
                        << GetDate().c_str() << getenv("TARGET_NAME") << tempComent.c_str();
                    
                    qstrAfter = strListRous.join(",") + "\n";
                    
                    iRev = 1;
                    m_iResult = 0;
                }
                else
                {
                    if (strListRous[1].toDouble() < GetAverageTestTime())
                    {
                        m_dMaxTestTime = strListRous[1].toDouble();
                        m_iResult = 1;
                    }
                }
                
                isValid = true;
                break;
            }
            else
            {
                isValid = false;
            }
            
        }

        if (!isValid)
        {
            strListRous.clear(); 
            strListRous << m_strTestName.c_str() << tempMaxTestTime.setNum(m_dMaxTestTime) << tempRevision.setNum(m_iRevision) << GetDate().c_str() << getenv("TARGET_NAME") 
             << "The expected value was not found and the actual value has been added to the golden data file";
            testTimedata << strListRous.join(",") + "\n";
            m_iResult = 0;
        }
    }
    a_obFile.close();
    
    if( iRev == 1 )
    {
       ReplaceString(a_obFile, qstrBefore, qstrAfter);
       m_iResult = 0;
       iRev = 0; 
    }
}

void QAFTestTimeVerify::ReplaceString(QFile &a_obFile, const QString &a_qstrBefore, const QString &a_qstrAfter)
{
std::string strTempFile(m_strTestTimeFileDirName + "temp");    
    
    if (a_obFile.open(QFile::ReadWrite))
    {
        QTextStream testTimedata(&a_obFile);
        QString qstrTestName;
        qstrTestName = testTimedata.readAll();
        int indexLoginStrToDelete  = qstrTestName.indexOf(a_qstrBefore);
        QString endOfString = "\n";
        int leightOfLogin = a_qstrBefore.size() + endOfString.size();
        qstrTestName.remove(indexLoginStrToDelete, leightOfLogin);
        qstrTestName.insert(indexLoginStrToDelete, a_qstrAfter);
        a_obFile.resize(0);
        testTimedata << qstrTestName;
        a_obFile.close();
    }

    
}

double QAFTestTimeVerify::GetAverageTestTime() const
{
    std::ifstream logFile(m_strLogFilePath.c_str());
    std::string line;
    std::string tempAverag(" \tAverage Test Time = ");
    double dAverageTestTime = 0.0;
    char buf[10000];
    
    if ( logFile) {
        while ( !logFile.eof() ) {
            logFile.getline(buf, sizeof(buf));
            line = buf;
            if (line.substr(0, tempAverag.length()) == tempAverag) {
                dAverageTestTime = atof(line.substr(tempAverag.length(), line.find_last_of(' ')).c_str());
                break;
            }
        }
        logFile.close();
    }
    else {
        std::cout << "Can't open log file !!!" << std::endl;
    }
    return dAverageTestTime;
}

void QAFTestTimeVerify::SetLogFilePath(const std::string &a_strLogFilePath)
{
    m_strLogFilePath = a_strLogFilePath;
}

void QAFTestTimeVerify::SetTestName(const std::string &a_strTestName)
{
    m_strTestName = a_strTestName;
}

int QAFTestTimeVerify::GetCompareResult() const
{
    return m_iResult;
}

const std::string QAFTestTimeVerify::GetDate() const
{
  std::string strDate;
  char chBuff[50];
  
   time_t tim=time(NULL);
   tm *now=localtime(&tim);
   snprintf(chBuff, sizeof(chBuff), "%02d/%02d/%04d",
            now->tm_mday, 
            now->tm_mon+1,
            now->tm_year+1900);
        
   strDate = chBuff;
   return strDate;
}








