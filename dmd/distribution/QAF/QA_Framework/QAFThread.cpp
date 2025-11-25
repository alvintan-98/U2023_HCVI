// #include <QtGui>
#include <iostream>
#include <QtCore>
// #include <QWaitCondition>
#include "QAFDefine.h"
#include "QAFThread.h"
#include "QAFRunTestTab.h"
#include <stdlib.h> //for setenv

QAFThread::QAFThread(QObject *parent) : 
                                       QThread(parent),
                                       m_iAbort(0)
{
	m_ptrObject = 0;
	m_current_loadboard = "";
	m_current_loadboard_number = 0;
}

void QAFThread::wakeAllTreads()
{
  ob.wakeAll();
}

void QAFThread::init(QAFRunTestTab *a_ptrObject)
{
    m_ptrObject = a_ptrObject;
}

void QAFThread::setAbort(int a_iAbort)
{
    m_iAbort = a_iAbort;
}

std::string SplitFilePath(std::string str)
{
//	str = SplitFileFullname(str);
	size_t found;
	found=str.find_last_of("/");
	return str.substr(0, found+1);
}

const int CommandStringStream(const std::string a_strCommand, std::stringstream &ss_buf)
{
	if(a_strCommand.empty()) return 0;
	char buf[2048] = "";
	ss_buf.str( "" );
	FILE* file = popen( a_strCommand.c_str(), "r" );
	while(file && fgets( buf, 2048, file)) {
		int len = strlen(buf);
		if (buf[len-1] == '\n') buf[len-1] = '\0';
		ss_buf << buf << " ";
	}
	if (file) pclose(file);
	return 1;
}


void QAFThread::GetEnvProfiler()
{
	char * value;
	value = getenv("LTXC_UT_PROFILER");
	if (value != NULL) {
		m_env_profiler = true;
	} else {
		m_env_profiler = false;
	} 
}

void QAFThread::SetEnvProfiler(bool value)
{
	if (value) {
		setenv("LTXC_UT_PROFILER", "1", 1);
	} else {
		unsetenv("LTXC_UT_PROFILER");
	}
}

void QAFThread::UndoEnvProfiler()
{
	if (m_env_profiler) {
		SetEnvProfiler(true);
	} else {
		SetEnvProfiler(false);
	}
}

void QAFThread::run()
{
	QMutex mutex, mutex1;
	mutex1.lock();
	typedef std::map<int, std::string >::iterator MI;
	std::map<int, std::string > mapSelectedTestCases;
	std::string strTempLoadBoard("None");
	int tmp_loadboard_number = 0;
	int test_pass_status = 0;
	
	std::string resultTestPath;
	std::string resultTestCase;
	std::string resultTestType;
	std::string resultTestStatus;
	std::string resultTestResult;
	std::string resultTestTime;
	std::string resultTestFailReason;
	std::string resultLoadBoard;
	std::string resultFileName;

	m_ptrObject->GetQAFMainWindow()->GetQAFTable()->GetSelectedTestCases(mapSelectedTestCases);
	m_ptrObject->m_boolStopTests = false;
	
	m_ptrObject->StartTimer(1000);   //StartTimer
	m_ptrObject->SetTabsEnable(false);
	
	m_ptrObject->SetEnvVars(m_ptrObject->GetQAFMainWindow()->GetQAFTabTable()->tabText(m_ptrObject->GetQAFMainWindow()->GetQAFTabTable()->currentIndex()).toStdString());

	test_pass_status = m_ptrObject->m_ptrMainWindow->GetQAFMenu()->GetTestPassLoadStatus();
	GetEnvProfiler(); // Saving prewious value of Profiler status
	if (test_pass_status == 2) {
	        std::cout << "Activating Profiler for PUT test pass ...\n";
		SetEnvProfiler(true); // Activating Profiler
	} else {
	        std::cout << "Deactivating Profiler for normal test pass ...\n";
		SetEnvProfiler(false); // Deactivating Profiler
	} 
	
	for (MI mi = mapSelectedTestCases.begin(); mi != mapSelectedTestCases.end(); ++mi) {
		if (!m_ptrObject->m_boolStopTests) {
			RunTest *ptrRunTest = new RunTest();
			if (m_ptrObject->IsNeedToRun((*mi).first) ) {
				m_ptrObject->GetQAFMainWindow()->GetQAFTable()->SetCurrentRow((*mi).first);
				m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText( (*mi).first, 2, "Running");
				m_ptrObject->GetQAFMainWindow()->SetStatusBarLabelText("Testing...");
		//------------------------------------------------------------------------
				std::string strLoadBoard = m_ptrObject->GetQAFMainWindow()->GetQAFTable()->item((*mi).first, 6)->text().toStdString();
				std::string tmp_string = m_ptrObject->GetQAFMainWindow()->GetQAFTable()->item((*mi).first, 11)->text().toStdString();
				tmp_loadboard_number = atoi(tmp_string.c_str());
				strTempLoadBoard = m_current_loadboard;
		//		tmp_loadboard_number = m_current_loadboard_number;
				if ((!(m_current_loadboard_number & tmp_loadboard_number)) && (!m_ptrObject->GetSimMode()->isChecked())) {
					mutex.lock();
					strTempLoadBoard = strLoadBoard;
					bool e = !strcmp(strTempLoadBoard.c_str(), m_current_loadboard.c_str());
					if (!e) {
						m_current_loadboard = strTempLoadBoard;
					}
					emit ThreadMessageBox(strLoadBoard.c_str());
					ob.wait(&mutex);
					mutex.unlock();
					if (m_iAbort != 0) {
						m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 2, "Pending");
						m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 3, "N/A");
						m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 4, "N/A");
						m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 5, "N/A");
						break;
					}
				}
//				std::cout << m_current_loadboard_number << " = current, ";
//				std::cout << tmp_loadboard_number << " = tmp\n";
				m_current_loadboard_number = tmp_loadboard_number;
                //------------------------------------------------------------------------
				ptrRunTest->TestInitialaze((*mi).second);
				
				if (ptrRunTest->RunUnitTest(m_ptrObject->GetRunTestKey(), m_ptrObject->GetmCleanTests()->isChecked(), m_ptrObject->GetSimMode()->isChecked())) {
					resultTestResult = "Fail";
					resultTestFailReason = "Run Time Error";
//					SPR 150520
//					m_ptrObject->m_boolStopTests = true; 
				} else if (ptrRunTest->CheckStatus() == QAF_UNIT_TEST_ERR) {
					resultTestResult = "Fail";
					resultTestFailReason = "Unit Test Error or Unknown Error:";
				} else if (ptrRunTest->CheckStatus() == QAF_PASS) {
					resultTestResult = "Pass";
					resultTestFailReason = "";
				} else if (ptrRunTest->CheckStatus() == QAF_XPCT_PASS_ERR) {
					resultTestResult = "Fail";
					resultTestFailReason = "Expected PASS but got FAIL";
				} else if (ptrRunTest->CheckStatus() == QAF_XPCT_FAIL_ERR) {
					resultTestResult = "Fail";
					resultTestFailReason = "Expected FAIL but got PASS";
				} else {
					resultTestResult = "Fail";
					resultTestFailReason = "Unit Test Error or Unknown Error:";
				}
				resultTestStatus = "Complete";
				resultTestTime = ptrRunTest->GetTestTime();
				m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 2, resultTestStatus);
				m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 3, resultTestResult);
				m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 4, resultTestTime);
				m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 5, resultTestFailReason);
				m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 7, ptrRunTest->GetLogFile());
				m_ptrObject->GetQAFMainWindow()->SetStatusBarLabelText("Testing Complete");
//-------------------------------------------------- SPR 135150------------------------------------------------------
				if (m_ptrObject->isPutKeyChecked() && (m_ptrObject->GetQAFMainWindow()->GetQAFTable()->item((*mi).first, 3)->text()) == "Pass") {    //TODO
					m_ptrObject->GetPutTimeVerify()->Init(ptrRunTest->GetUnitTestName(), ptrRunTest->GetLogFilePath(), ptrRunTest->GetMaxTestTime());
					if (m_ptrObject->GetPutTimeVerify()->GetCompareResult()) {
						double dMaxTime = 0.0, dAverageTime = 0.0;
						m_ptrObject->GetPutTimeVerify()->GetMaxAndAverageTimes(dMaxTime, dAverageTime);
						QFile logFile(ptrRunTest->GetLogFilePath().c_str());
						if (logFile.open(QFile::WriteOnly | QFile::Append)) {
							QTextStream data(&logFile);
							QString tempMax,tempAver;
							QString qstrErrorString = "\n\nPerformance Error:    Max Test Time = " +
								tempMax.setNum(dMaxTime) + ",    Average Test Time =  " + tempAver.setNum(dAverageTime);
							data << qstrErrorString + "\n";
							logFile.close();
						}
						m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 3, "Fail");
						m_ptrObject->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 5, "Performance");
					} 
				}
//--------------------------------------------------------------------------------------------------------
				if (m_ptrObject->isPutKeyChecked()) {
					resultTestCase = m_ptrObject->GetQAFMainWindow()->GetQAFTable()->item((*mi).first, 0)->text().toStdString();
//					std::cout << "TestCase = " << resultTestCase << "\n";
					resultTestPath = SplitFilePath(resultTestCase);
//					std::cout << "TestPath = " << resultTestPath << "\n";
					for (int d = 0; d < m_ptrObject->m_vecTestCases.size() ; d++) {
						if (m_ptrObject->m_vecTestCases[d].m_strTestCases == resultTestCase) {
							resultTestPath = m_ptrObject->m_vecTestCases[d].m_strRootPath + resultTestPath;
						}
					}
//					std::cout << "TestPath = " << resultTestPath << "\n\n";
					m_ptrObject->GetQAFMainWindow()->GetQAFMenu()->PUT_test_cases.push_back(resultTestPath);
				}
				delete ptrRunTest;
			}
		}
	}
	m_ptrObject->SetTabsEnable(true);
	m_ptrObject->SetButtonTextState(m_ptrObject->GetRunTestsButton(), "Run Tests", false);
	m_ptrObject->SetButtonTextState(m_ptrObject->GetHoldButton(), "Turn update off", false);
	m_ptrObject->GetHoldButton()->setEnabled(false);
	m_ptrObject->GetQAFMainWindow()->SetStatusBarLabelText("Ready");
	m_ptrObject->killTimer(m_ptrObject->GetTimer().timerId());
	mutex1.unlock();
	UndoEnvProfiler();
	//QThread::exec();
	quit();
}

