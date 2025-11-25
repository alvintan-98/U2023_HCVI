#include <iostream>
#include <fstream>
#include <QtGui>
#include <pthread.h>
#include <limits.h>
#include <sstream>
//#include "QAFMainWindow.h"
#include "QAFRunTestTab.h"
#include "RunTest.h"
#include "QfcFileParser.h"
#include "QfcFileEditor.h"


pthread_mutex_t g_Mutex;

QAFRunTestTab::
QAFRunTestTab(QWidget *parent, QAFMainWindow *a_ptr) 
                                         : QWidget(parent),
                                           m_ptrMainWindow(a_ptr),
                                           m_strRunTestKey(""),
                                           m_strRunTestSimModeKey(""),
                                           m_strRunTestVerboseKey(""),
                                           m_strRunCount("2"),
                                           m_ptrCmd(new QAFCommandLine(0)),
                                           m_ptrThread(new QAFThread(this)),
                                           m_ptrPutTimeVerify(new QAFTestTimeVerify)
{
 
       CreateWidgets();
       CreateEvents();
       m_boolStopTests = false ;
}

QAFRunTestTab::~QAFRunTestTab()
{
    delete m_ptrCmd;
    delete m_ptrThread;
    delete m_ptrPutTimeVerify;
}

void QAFRunTestTab::
CreateWidgets()
{
// Filter Tests Button
    m_ptrFilterTests = new QAFPushButton(tr("FilterTests"));
    m_ptrFilterTests->setToolTip(tr("Reload the test grid using the selected filters"));
    m_ptrFilterTests->setEnabled(true);

// Clean Gread CheckBox
    m_ptrClean = new QAFPushButton(tr("Clean Grid"));
    m_ptrClean->setToolTip(tr("Make clean before running each test listed in the grid"));
// Creating CheckBoxes
    m_ptrSelectAll = new QAFCheckBox(tr("Select All"), tr("Select all test cases from grid"), 0);
    m_ptrSelectAll->setEnabled(false);
//Add Checkbox
    m_ptrAdd = new QAFCheckBox(tr("Add Tests"), tr("Add new filtered tests to grid; Do not clear grid"), 0);
// Clean Gread CheckBox
// m_ptrClean = new QAFCheckBox(tr("Clean Grid"), tr("Make clean before running each test listed in the grid"), 0);
    //m_ptrDebug = new QAFCheckBox(tr("Enable Debug"), tr("Enable Debug Messages when running each test listed in the grid"), 0); TODO
    m_ptrCleanTests = new QAFCheckBox(tr("Clean Test"), tr("Clean test case before running"), 0);
    
    m_ptrFailOnly = new QAFCheckBox(tr("Rerun Failed Only"), tr("Rerun failed tests only"), 0);
    m_ptrPendingOnly = new QAFCheckBox(tr("Run Pending Only"), tr("Run pending tests only"), 0);
    m_ptrSortLoadBoard = new QAFCheckBox(tr("Sort LoadBoard"), tr("Sort by load boards"), 0);
    m_ptrSortLoadBoard->setVisible(false);
    m_ptrSimMode = new QAFCheckBox(tr("Sim"), tr("Running test case in simulation mode"), 0);
    m_ptrVerbose = new QAFCheckBox(tr("Verbose"), tr("Make clean before running each test listed in the grid"), 0);
    m_ptrPUT = new QAFCheckBox(tr("PUT"), tr("Run Performance Unit Tests (.ut)"), 0);
    m_ptrRUNS = new QAFCheckBox(tr("RUNS"), tr("Run Unit Tests N times"), 0);
    
    m_ptrRCount = new QSpinBox();
    m_ptrRCount->setRange(2, 100);
    m_ptrRCount->setEnabled(false);

// run buttons
    m_ptrRunTests = new QAFPushButton(tr("Run Tests"), 0,true);

//     m_ptrCleanTests = new QAFPushButton(tr("Clean Tests"));  TODO
    
// show criteria button        
    m_ptrShowCriteria = new QAFPushButton(tr("Show Criteria"));
    
    //m_ptrStopTests = new QPushButton(QIcon(tr(":/images/exit.png")), tr("Stop"), this); //TODO add it to QAFPushButton class and change the icon

// Filter Invalid TestCases
    m_ptrFilterInvalidTests = new QAFPushButton(tr("Filter\nInvalid Tests"));
    m_ptrFilterInvalidTests->setEnabled(true);
    
// Add Hold Button
    m_ptrHold = new QAFPushButton(tr("Turn update off"), 0, true);
    //m_ptrHold->setEnabled(false);
    
// Add Layout

// first Filter tests    
    QVBoxLayout* v = new QVBoxLayout();
    v->addWidget(m_ptrAdd);
    v->addWidget(m_ptrSelectAll);
    

    QVBoxLayout* v_filter_tests = new QVBoxLayout();
    v_filter_tests->addWidget(m_ptrFilterTests);
    v_filter_tests->addWidget(m_ptrClean);
  //v_filter_tests->addStretch();

    QHBoxLayout *h_1 = new QHBoxLayout();
    h_1->addStretch();
    h_1->addLayout(v);
    //h_1->addStretch();
    h_1->addLayout(v_filter_tests);
    h_1->addStretch();



// run buttons
    QVBoxLayout *v_run = new QVBoxLayout();
    v_run->addWidget(m_ptrVerbose);
    v_run->addWidget(m_ptrSimMode); // change to Sim

    QVBoxLayout* v_run_1 = new QVBoxLayout();
    v_run_1->addWidget(m_ptrPUT);
    v_run_1->addWidget(m_ptrRUNS);

    QVBoxLayout* v_run_2 = new QVBoxLayout();
    v_run_2->addWidget(m_ptrFailOnly);
    v_run_2->addWidget(m_ptrPendingOnly);

    QVBoxLayout* v_run_3 = new QVBoxLayout();
    //v_run_3->addWidget(m_ptrDebug); TODO
    v_run_3->addWidget(m_ptrCleanTests); 
    v_run_3->addWidget(m_ptrSortLoadBoard);

    QHBoxLayout* v_run_4 = new QHBoxLayout();
    //v_run_4->addWidget(m_ptrCleanTests);  //TODO
    v_run_4->addWidget(m_ptrShowCriteria);
    v_run_4->addWidget(m_ptrFilterInvalidTests);
    v_run_4->addWidget(m_ptrHold);
        
    QHBoxLayout* h_2 = new QHBoxLayout();
    h_2->addLayout(v_run);
    h_2->addLayout(v_run_1);
    h_2->addWidget(m_ptrRCount);
    //h_2->addStretch();


    QHBoxLayout* h_3 = new QHBoxLayout();
    h_3->addStretch();
    h_3->addLayout(v_run_2);
    h_3->addStretch();
    h_3->addLayout(v_run_3);
    h_3->addStretch();
    h_3->addLayout(v_run_4);
    h_3->addStretch();

    
// Createing Group Boxes
    
    QGroupBox *g_1 = new QGroupBox();
    g_1->setLayout(h_1);
    
    QGroupBox *g_2 = new QGroupBox();
    g_2->setLayout(h_2);
    
    QGroupBox *g_3 = new QGroupBox();
    g_3->setLayout(h_3);
    
    QGridLayout* h_4 = new QGridLayout();
    h_4->addWidget(m_ptrRunTests, 0, 0);      
    h_4->addWidget(g_2, 0, 1);
    h_4->addWidget(g_3, 0, 2);
    h_4->setColumnStretch(2, 3);
    h_4->setColumnStretch(1, 1);
    h_4->setColumnStretch(0, 1);
    
    QGroupBox *g_4 = new QGroupBox();
    g_4->setLayout(h_4);

    QGridLayout* main_layout = new QGridLayout();
    main_layout->addWidget(g_1, 0, 0);
    main_layout->addWidget(g_4, 0, 1);
    main_layout->setColumnStretch(1, 3);
    main_layout->setColumnStretch(0, 0);
    //QHBoxLayout* main_layout = new QHBoxLayout();
    //main_layout->addWidget(g_1);
    //main_layout->addStretch();
    //main_layout->addWidget(g_4);
    //main_layout->addStretch();

    setLayout(main_layout);
// run options
   
    //QVBoxLayout* v = new QVBoxLayout();
    //v->addWidget(m_ptrAdd);
    //v->addWidget(m_ptrSelectAll);
    //
    //QHBoxLayout* runTests_layout = new QHBoxLayout();
    ////runTests_layout->addStretch();
    //runTests_layout->addLayout(v);
    //runTests_layout->addWidget(m_ptrFilterTests);
    //runTests_layout->addWidget(m_ptrClean);
    //runTests_layout->addWidget(m_ptrDebug);
    ////runTests_layout->addStretch();
    //runTests_layout->addWidget(m_ptrFailOnly);
    //runTests_layout->addWidget(m_ptrPendingOnly);
    //runTests_layout->addWidget(m_ptrSortLoadBoard);
    //runTests_layout->addWidget(m_ptrVerbose);
    //
    //QVBoxLayout* vl = new QVBoxLayout();
    //vl->addWidget(m_ptrPUT);
    //vl->addWidget(m_ptrRUNS);
    //vl->addStretch();
    //
    //runTests_layout->addLayout(vl);
    //runTests_layout->addWidget(m_ptrRCount);
    //runTests_layout->addStretch();
    //runTests_layout->addWidget(m_ptrRunTests);
    //runTests_layout->addWidget(m_ptrCleanTests);
    //runTests_layout->addWidget(m_ptrShowCriteria);
    ////runTests_layout->addWidget(m_ptrStopTests);
    //runTests_layout->addStretch();
    
//setLayout(runTests_layout);   
}
void QAFRunTestTab::
CreateEvents()
{
    //   --- Events -- 
    connect (m_ptrFilterTests, SIGNAL(clicked()), this, SLOT( OnFilterTestsButtonClicked_slot()));  // Fillter Tests Button Clicked 
    connect (m_ptrRunTests, SIGNAL(clicked()), this, SLOT(OnRunTestsButtonClicked()));         // Run Tests Button Clicked
    //connect (m_ptrStopTests, SIGNAL(clicked()), this, SLOT(OnStopTestsButtonClicked()));         // Stop Tests Tests Button Clicked
    connect (m_ptrClean, SIGNAL(clicked()), this, SLOT(OnCleanGridButtonClicked()));      // Clean table contains 
    // if you want to connect to button, define slot in that class
    connect (m_ptrPUT, SIGNAL(stateChanged(int)), this, SLOT(OnEnablePUTCount()));       // PUT Check Box State Changed
    connect (m_ptrRUNS, SIGNAL(stateChanged(int)), this, SLOT(OnEnableRunCount()));      // RUNS Check Box State Changed
    connect (m_ptrVerbose, SIGNAL(stateChanged(int)), this, SLOT(OnStateChangedVerbose()));      // Verbose Check Box State Changed
    connect (m_ptrSimMode, SIGNAL(stateChanged(int)), this, SLOT(OnRunSimModeCBoxSateChanged()));      // SimMod Check Box State Changed
    connect (m_ptrSortLoadBoard, SIGNAL(stateChanged(int)), this, SLOT(OnSortLoadBoardStateChanged()));      // SimMod Check Box State Changed
    connect (m_ptrSelectAll, SIGNAL(stateChanged(int)), this, SLOT(OnSelectAll()));       // Select All Check Box State Changed 
    connect (m_ptrRCount, SIGNAL(valueChanged(int)), this, SLOT(OnValueChangedRCount())); 
    connect (m_ptrShowCriteria, SIGNAL(clicked()), this, SLOT(OnShowCriteriaButtonClicked())); 
    connect (m_ptrFilterInvalidTests, SIGNAL(clicked()), this, SLOT(OnFilterInvalidTestsButtonClicked())); 
    connect (m_ptrHold, SIGNAL(clicked()), this, SLOT(OnHoldButtonClicked())); 
    
    m_ptrThread->init(this);
    connect(m_ptrThread, SIGNAL(ThreadMessageBox(const QString&)), this, SLOT(OnThreadMessageBox(const QString&))); 
}

void QAFRunTestTab::
OnThreadMessageBox(const QString &a_strText)
{
    QMessageBox msgBoxError;
    QString errMessage = "Mount the " + a_strText + " load board ";
    msgBoxError.setIcon(QMessageBox::Warning);
    msgBoxError.setStandardButtons(QMessageBox::Ok | QMessageBox::Abort);
    msgBoxError.setText( errMessage);
    if (msgBoxError.exec() == QMessageBox::Abort)
        m_ptrThread->setAbort(1);
    else
        m_ptrThread->setAbort(0);
        
    m_ptrThread->wakeAllTreads();  
}
    
void QAFRunTestTab::
OnValueChangedRCount()
{
   m_strRunCount = m_ptrRCount->text().toStdString();
   if ( m_ptrRUNS->isChecked() )
   {
        m_strRunTestKey = "-runs " + m_strRunCount;
   }
   else if ( m_ptrPUT->isChecked() ) {
        m_strRunTestKey = "-put " + m_strRunCount;
   }
}

void QAFRunTestTab::
OnSortLoadBoardStateChanged()
{
	if ( m_ptrSortLoadBoard->isChecked() ) {
		m_ptrMainWindow->GetQAFTable()->sortItems (10, Qt::AscendingOrder);
	} else {
		m_ptrMainWindow->GetQAFTable()->setSortingEnabled(false);
		m_ptrMainWindow->GetQAFTable()->setSortingEnabled(true);
	}
}

void QAFRunTestTab::
OnStateChangedVerbose()     //TODO   to add verbose key
{
    if (m_ptrVerbose->isChecked() ) {
        m_strRunTestVerboseKey = " -verbose ";
    } else {
        m_strRunTestVerboseKey = "";
    }
}

void QAFRunTestTab::
OnEnableRunCount()
{

    if (m_ptrRUNS->isChecked() ) {
        m_strRunTestKey = "-runs " + m_strRunCount;
    } else if (!m_ptrPUT->isChecked() && !m_ptrRUNS->isChecked() ) {
        m_strRunTestKey = "";
    }
    
    if (  m_ptrPUT->isChecked() && m_ptrRUNS->isChecked() ) {
        m_ptrPUT->setChecked(false);
    }
    
    m_ptrRCount->setEnabled(m_ptrRUNS->isChecked());
}

void QAFRunTestTab::
OnEnablePUTCount()
{ 
    if (m_ptrPUT->isChecked()) {
        m_strRunTestKey = "-put " + m_strRunCount;
    } else if (!m_ptrPUT->isChecked() && !m_ptrRUNS->isChecked() ) {
        m_strRunTestKey = "";
    }
    
    if (  m_ptrPUT->isChecked() && m_ptrRUNS->isChecked() ) {
        m_ptrRUNS->setChecked(false);
    }
    
    m_ptrRCount->setEnabled(m_ptrPUT->isChecked());
}

void QAFRunTestTab::
OnRunSimModeCBoxSateChanged()
{
    if (m_ptrSimMode->isChecked()) {
        m_strRunTestSimModeKey = " -tester DMD -isSim " ;        //TODO change for all testers types // add "-tester" + getTesterType() "
    }else {
        m_strRunTestSimModeKey = "";
    }
}

void QAFRunTestTab::
OnShowCriteriaButtonClicked()
{
    if (m_ptrMainWindow->GetQAFTable()->currentRow() < 0) {
            //m_ptrShowCriteria->setEnabled(false);     
        return;
    }
    QfcFileEditor *ptrEditor  = new QfcFileEditor(m_ptrMainWindow);
    ptrEditor->show();
    //delete ptrEditor;
    
}
int QAFRunTestTab::AddNewTestCesesOrNo() 
{
    QMessageBox msgBox;
    int ret;
        msgBox.setIcon( QMessageBox::Question );
        msgBox.setText("This will clear the test case grid." );
        msgBox.setInformativeText("Do you want to Continue?");
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
            ret = msgBox.exec();
            switch (ret) {
            case QMessageBox::Yes:
                if (!m_vecTestCases.empty()){
                    m_vecTestCases.clear();
                    m_ptrMainWindow->GetQAFTable()->setRowCount(0);
                }
                break;
            case QMessageBox::No:
                ret = 0;
                break;
            default:
                // should never be reached
                break;
            }
    return ret;
}

void QAFRunTestTab::
OnFilterInvalidTestsButtonClicked()
{
    int iTestsAddCount = 0;
    
    if ( !m_ptrAdd->isChecked() && (m_vecTestCases.size() > 0 ) )
    {
        if ( m_ptrMainWindow->GetQAFTable()->rowCount() <= 0 )
        {
            if (!m_vecTestCases.empty()){
                m_vecTestCases.clear();
                m_ptrMainWindow->GetQAFTable()->setRowCount(0);
            }
        }
        else if (!AddNewTestCesesOrNo())
               return;
    }
        
    if ( chdir(m_ptrMainWindow->GetFilePathText().c_str()) )
    {
      QMessageBox msgBoxError;
      std::string errMessage = "ERROR: Failed to change to directory containing Test Cases to run:    " + m_ptrMainWindow->GetFilePathText();
      msgBoxError.setIcon(QMessageBox::Critical);
      msgBoxError.setText( errMessage.c_str() );
      msgBoxError.exec();
      return;
    }
    
    pid_t tis_pid = getpid();
    char tmpName[32];
    sprintf(tmpName, "/tmp/ut.%d", tis_pid);
    
    std::string tempFile(tmpName), cmd;
    cmd = "find . -name \"*.qfc\" | sed \'s#^.##\' > " + tempFile;
    system (cmd.c_str());
    
    std::ifstream findStream;
    findStream.open(tempFile.c_str());
    
    if( findStream )
    {
        TestCases ob;
        char strLine[1024];
	while ( findStream.getline(strLine, 1024) ) {
		QfcFileParser *ptrParser = new QfcFileParser;
		ptrParser->ReadQfcFile((m_ptrMainWindow->GetFilePathText() + strLine));
		
		if ( ptrParser->isInvalidTestCase()) {
                	ob.m_strTestCases = strLine;
                	ob.m_strRootPath = m_ptrMainWindow->GetFilePathText();
			m_vecTestCases.push_back(ob);
                	iTestsAddCount++;
                	//std::cout << "from fileter tests "<<  m_ptrMainWindow->GetFilePathText() << "   " <<  strLine << std::endl;    //for debug
		}
		delete ptrParser;
        }
      
      findStream.close();
      remove(tempFile.c_str());
    }
    
    if ( iTestsAddCount <= 0 ) {
        QMessageBox msgBox;
        msgBox.setIcon( QMessageBox::Information );
        msgBox.setText("    Zero test cases to add.    " );
        msgBox.exec();
    }

    m_ptrMainWindow->GetQAFTable()->AddUnitTests(m_vecTestCases);
    
// -----------------------------------------------------------
//    Enable Select All checkbox, Run Test Button
// -----------------------------------------------------------

    if (m_ptrMainWindow->GetQAFTable()->rowCount() > 0 ) {
        m_ptrSelectAll->setEnabled(true);
        m_ptrRunTests->setEnabled(true);     
        m_ptrShowCriteria->setEnabled(true);     
        m_ptrClean->setEnabled(true);
    }
}

void QAFRunTestTab::OnFilterTestsButtonClicked_slot()
{
	OnFilterTestsButtonClicked();
}

std::string SplitFileFullname(std::string str)
{
	size_t found;
	found=str.find_last_of("/");
	return str.substr(found+1);
}

std::string SplitFilename(std::string str)
{
	str = SplitFileFullname(str);
	size_t found;
	found=str.find_last_of(".");
	return str.substr(0, found);
}

void QAFRunTestTab::UpdateFixtures()
{
	long long value_long = 0, tmp = 1;
	std::string value_str;
	for (unsigned i = 0; i < m_ptrMainWindow->GetQAFFilterTabs()->GetTestFixtureFilterTab()->m_vecLoadBoard.size(); i++) {
		if (m_ptrMainWindow->GetQAFFilterTabs()->GetTestFixtureFilterTab()->m_vecLoadBoard[i]->isChecked()) {
			if (i == 0) {
				value_long = LLONG_MAX;
				break;
			} else {
				value_long = value_long + tmp;
			}
		}
		if (i > 0) {
			tmp = tmp * 2;
		}
	}
	std::stringstream stream;
	stream << value_long;
	stream >> value_str;
	m_ptrMainWindow->GetGUIOptions()->SetFixtureType(value_str);
}

void QAFRunTestTab::OnFilterTestsButtonClicked(bool with_SQARD)
{
	int iTestsAddCount = 0;
	if (!m_ptrAdd->isChecked() && (m_vecTestCases.size() > 0 )) {
		if ( m_ptrMainWindow->GetQAFTable()->rowCount() <= 0 ) {
			if (!m_vecTestCases.empty()) {
				m_vecTestCases.clear();
				m_ptrMainWindow->GetQAFTable()->setRowCount(0);
			}
		} else if (!AddNewTestCesesOrNo()) {
			return;
		}
	}
	m_ptrMainWindow->SetStatusBarLabelText("Loading...", true);
	if (chdir(m_ptrMainWindow->GetFilePathText().c_str())) {
		QMessageBox msgBoxError;
		std::string errMessage = "ERROR: Failed to change to directory containing Test Cases to run:    " + m_ptrMainWindow->GetFilePathText();
		msgBoxError.setIcon(QMessageBox::Critical);
		msgBoxError.setText(errMessage.c_str());
		msgBoxError.exec();
		return;
	}
	pid_t tis_pid = getpid();
	char tmpName[32];
	sprintf(tmpName, "/tmp/ut.%d", tis_pid);
	
	std::string tempFile(tmpName), cmd;
	cmd = "find . -name \"*.qfc\" | sed \'s#^.##\' > " + tempFile;
	system(cmd.c_str());
	std::ifstream findStream;
	findStream.open(tempFile.c_str());
	if(findStream) {
		TestCases ob;
		char strLine[1024];
		std::vector<TestCases>::iterator vecTestCasesIterator;
		std::vector<std::string>::iterator iter_SQARD;
		while (findStream.getline(strLine, 1024)) {
			QfcFileParser *ptrParser = new QfcFileParser;
			ptrParser->ReadQfcFile((m_ptrMainWindow->GetFilePathText() + strLine));
			UpdateFixtures();
			if (*ptrParser == *m_ptrMainWindow->GetGUIOptions()) {
				ob.m_strTestCases = strLine;
				ob.m_strRootPath = m_ptrMainWindow->GetFilePathText();
				if (with_SQARD) {
					std::string only_name = SplitFilename(ob.m_strTestCases);
					iter_SQARD = std::find(m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.begin(), m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.end(), only_name);
					if (iter_SQARD == m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.end()) {
					} else {
						swap(*iter_SQARD, *(m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.end() - 1));
						m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.pop_back();
						vecTestCasesIterator = std::find(m_vecTestCases.begin(), m_vecTestCases.end(), ob);
						if (vecTestCasesIterator == m_vecTestCases.end()) {
							m_vecTestCases.push_back(ob);
							iTestsAddCount++;
						}
					}
				} else {
					vecTestCasesIterator = std::find(m_vecTestCases.begin(), m_vecTestCases.end(), ob);
					if (vecTestCasesIterator == m_vecTestCases.end()) {
						m_vecTestCases.push_back(ob);
						iTestsAddCount++;
					}
				}
                //std::cout << m_ptrMainWindow->GetFilePathText() << std::endl;
                //std::cout << "from fileter tests "<<  m_ptrMainWindow->GetFilePathText() << "   " <<  strLine << std::endl;    //for debug
			}
			delete ptrParser;
		}
		findStream.close();
		remove(tempFile.c_str());
		if (with_SQARD) {
			if (m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.size() > 0) {
				std::string Text, count;
				std::stringstream ss_tmp;
				ss_tmp << m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.size();
				ss_tmp >> count;
				Text = count + " TestCases were not Found.<BR>";
				unsigned int current_line_size = 0;
				for (unsigned int i = 0; i < m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.size(); i++) {
					if (current_line_size + m_ptrMainWindow->m_ptrMenu->SQARD_test_cases[i].size() > 55) {
						Text = Text + "<BR>";
						current_line_size = 0;
					}
					Text = Text + m_ptrMainWindow->m_ptrMenu->SQARD_test_cases[i];
					if (i < m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.size() - 1) {
						Text = Text + ", ";
					} else {
						Text = Text + ".";
					}
					current_line_size += m_ptrMainWindow->m_ptrMenu->SQARD_test_cases[i].size();
//					std::cout << m_ptrMainWindow->m_ptrMenu->SQARD_test_cases[i] << "\n";
				}
				m_ptrMainWindow->m_ptrMenu->SQARD_test_cases.clear();
				QMessageBox msgBox;
				msgBox.setIcon(QMessageBox::Warning);
				msgBox.setText(Text.c_str());
				msgBox.exec();
			}
		}
	}
	if (iTestsAddCount <= 0) {
		QMessageBox msgBox;
		msgBox.setIcon( QMessageBox::Information );
		msgBox.setText("    Zero test cases to add.    " );
		msgBox.exec();
	}
	
	m_ptrMainWindow->GetQAFTable()->AddUnitTests(m_vecTestCases, iTestsAddCount);
    
// -----------------------------------------------------------
//    Enable Select All checkbox, Run Test Button
// -----------------------------------------------------------
	if (m_ptrMainWindow->GetQAFTable()->rowCount() > 0 ) {
		m_ptrSelectAll->setEnabled(true);
		m_ptrRunTests->setEnabled(true);
		m_ptrShowCriteria->setEnabled(true);
		m_ptrClean->setEnabled(true);
	}
	m_ptrMainWindow->SetStatusBarLabelText("Ready", true);
}

void QAFRunTestTab::
SetEnvVars(const std::string &a_strTargetName)
{
    if (a_strTargetName != getenv("TARGET_NAME") )
    {     
        
        int iStatus = m_ptrCmd->QAFSystemCall( "set_os " + a_strTargetName );

        if ( iStatus == 0 )
        {
            setenv("OLD_NAME", getenv("TARGET_NAME"), 1);
            setenv("TARGET_NAME", a_strTargetName.c_str(), 1);
            setenv("NEW_NAME", getenv("TARGET_NAME"), 1);
            std::string cmd = "source /u/build/source/ccase_env_variables.source.linux";
            iStatus = m_ptrCmd->QAFSystemCall( cmd );
        }
        else{
            QMessageBox msgBoxError;
            std::string errMessage = "Unable to find release /opt/ltx/releases/" + a_strTargetName;
            msgBoxError.setIcon(QMessageBox::Critical);
            msgBoxError.setText( errMessage.c_str() );
            msgBoxError.exec();
        }
    }
}
 
int QAFRunTestTab:: //TODO
LoadBoardMessage(const std::string &a_strMessage)
{
    QMessageBox msgBoxError;
    std::string errMessage = "Unable to find release /opt/ltx/releases/" + a_strMessage;
    msgBoxError.setIcon(QMessageBox::Warning);
    msgBoxError.setText( a_strMessage.c_str() );
     
    return  msgBoxError.exec();
}

// void *func(void *arg)
// {
//     pthread_mutex_lock(&g_Mutex);
//     typedef std::map<int, std::string >::iterator MI;
//     std::map<int, std::string > mapSelectedTestCases;
//     std::string strTempLoadBualrd("None");
//     
//     ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->GetSelectedTestCases(mapSelectedTestCases);
//     ((QAFRunTestTab*)(arg))->m_boolStopTests = false;
//     RunTest *ptrRunTest = new RunTest();
//     ((QAFRunTestTab*)(arg))->StartTimer(1000);   //StartTimer
//     ((QAFRunTestTab*)(arg))->SetTabsEnable(false);
//     
//     ((QAFRunTestTab*)(arg))->SetEnvVars(((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTabTable()->
//     tabText(((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTabTable()->currentIndex()).toStdString());
//     
//     for (MI mi = mapSelectedTestCases.begin(); mi != mapSelectedTestCases.end(); ++mi)
//     {
//        if ( ! ((QAFRunTestTab*)(arg))->m_boolStopTests ) {    
//             if (((QAFRunTestTab*)(arg))->IsNeedToRun((*mi).first) ) {
//                 ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->SetCurrentRow((*mi).first);  
//                 ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText( (*mi).first, 2, "Running");
//                 ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->SetStatusBarLabelText("Testing...");
//                 ptrRunTest->TestInitialaze((*mi).second);
//                 
//                 std::string strLoadBoard = ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->item((*mi).first, 6)->text().toStdString();
//                 std::cout << strTempLoadBualrd << "\t\t" << strLoadBoard << std::endl;
//                 if ( (strLoadBoard != strTempLoadBualrd))
//                 {
//                     std::cout << strTempLoadBualrd << "\t\t" << strLoadBoard << std::endl;
//                     strTempLoadBualrd = strLoadBoard;
// //                    ((QAFRunTestTab*)(arg))->LoadBoardMessage(strLoadBoard);   //TODO
//                 }
//                 
//                 if ( ptrRunTest->RunUnitTest(((QAFRunTestTab*)(arg))->GetRunTestKey(), ((QAFRunTestTab*)(arg))->GetmCleanTests()->isChecked()) ) {
//                     ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 3, "Fail");
//                     ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 5, "Run Time Error");
//                 } 
//                 else if (ptrRunTest->CheckStatus()) {
//                     ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 3, "Pass");
//                 }
//                 else 
//                 {
//                     ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 3, "Fail");
//                     ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 5, "Expects Pass but Failed");
//                 }
//                 
//                 ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 2, "Complete");
//                 ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 7, ptrRunTest->GetLogFile());
//                 ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->SetStatusBarLabelText("Testing Complete");
//         
//                 ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->GetQAFTable()->InsertTableItemText((*mi).first, 4, ptrRunTest->GetTestTime());  
//             }
//         }
//       
//     }
//     ((QAFRunTestTab*)(arg))->SetTabsEnable(true);
//     ((QAFRunTestTab*)(arg))->SetButtonTextState("Run Tests", false);
//     ((QAFRunTestTab*)(arg))->GetQAFMainWindow()->SetStatusBarLabelText("Ready");
//     ((QAFRunTestTab*)(arg))->killTimer(((QAFRunTestTab*)(arg))->GetTimer().timerId());
//      
//     delete ptrRunTest;  
//     pthread_mutex_unlock(&g_Mutex);
//       
//     return 0;
// }

void QAFRunTestTab::
StartTimer(int a_iMsec)
{
    m_Timer.start(a_iMsec, this);
}

void QAFRunTestTab::
timerEvent(QTimerEvent *event)
{
    if ( event->timerId() == m_Timer.timerId() )
    {
        m_ptrMainWindow->GetQAFTable()->UpdateLogOutput();
    }
    else{
        QWidget::timerEvent(event);
    }
    //std::cout << "OK." << std::endl; //TODO
}

bool QAFRunTestTab::
isStartTest()
{
bool isValid = false;
    
    for (int i = 0; i < m_ptrMainWindow->GetQAFTable()->rowCount(); ++i) {
        if ( m_ptrMainWindow->GetQAFTable()->item(i, 0)->checkState() == Qt::Checked) {
            isValid = true;
            break;
        }
    }
    
    if (!isValid){
        QMessageBox msgBox;
        msgBox.setIcon( QMessageBox::Warning );
        msgBox.setText("Please choose at least one Test." );
        msgBox.exec();
    }
    
    return isValid;
}

void QAFRunTestTab::
OnHoldButtonClicked()
{
    if (m_ptrHold->isChecked()) {
        //SetButtonTextState(m_ptrHold, "Release", true);
        m_ptrHold->setText(tr("Turn update on"));
        killTimer(m_Timer.timerId());
     } 
    else {
        SetButtonTextState(m_ptrHold, "Turn update off", false);
        StartTimer(1000);
    }
}

void QAFRunTestTab::
OnRunTestsButtonClicked()
{
 
    if (m_ptrRunTests->isChecked() && isStartTest()) {
        
        m_ptrMainWindow->GetQAFOutputTabs()->setCurrentIndex(1);
        m_ptrRunTests->setText(tr("Stop Testing"));
        m_ptrThread->start(QThread::LowestPriority);
        m_ptrHold->setEnabled(true);
     } 
    else {
        m_boolStopTests = true;
//         m_ptrRunTests->setText(tr("Run Tests"));
        SetButtonTextState(m_ptrRunTests, "Run Tests", false);
    }
}

bool QAFRunTestTab::isPutKeyChecked()
{
    if (m_strRunTestKey.substr(0, 4) == "-put")
        return true;
    else
        return false;
        //m_ptrPutTimeVerify->Init();
}

void QAFRunTestTab::
OnSelectAll()
{
//int row = m_ptrMainWindow->GetQAFTable()->rowCount(); 
    if (m_ptrSelectAll->isChecked()) {
        for (int i = 0; i < m_ptrMainWindow->GetQAFTable()->rowCount(); ++i) {
            m_ptrMainWindow->GetQAFTable()->item(i, 0)->setCheckState(Qt::Checked);
            m_ptrMainWindow->GetQAFTable()->item(i, 7)->setCheckState(Qt::Checked);
        }
    }
    else {
        for (int i = 0; i < m_ptrMainWindow->GetQAFTable()->rowCount(); ++i) {
            m_ptrMainWindow->GetQAFTable()->item(i, 0)->setCheckState(Qt::Unchecked);
            m_ptrMainWindow->GetQAFTable()->item(i, 7)->setCheckState(Qt::Unchecked);
        }
    }
}

//void QAFRunTestTab::
//OnStopTestsButtonClicked()
//{
//    m_boolStopTests = true;   
//}

void QAFRunTestTab::
OnCleanGridButtonClicked()
{
    m_ptrMainWindow->GetQAFTable()->setRowCount(0);
    m_ptrSelectAll->setChecked(false);
    m_ptrSelectAll->setEnabled(false);
    m_ptrClean->setEnabled(false);
    m_ptrRunTests->setEnabled(false);
    m_ptrShowCriteria->setEnabled(false);
    
    if (!m_vecTestCases.empty()){
           m_vecTestCases.clear();
//         std::cout << "Vector size is Now = " << m_vecTestCases.size() << std::endl;   // for debuge
    }
}

void QAFRunTestTab::
SetButtonTextState(QAFPushButton* a_ptrButton, const QString &a_strText, bool a_bIsChecked)
{
    a_ptrButton->setText(a_strText);
    a_ptrButton->setChecked(a_bIsChecked);
}

bool QAFRunTestTab::
IsReRunFailsOnlyChecked()
{
    return m_ptrFailOnly->isChecked();
}

bool QAFRunTestTab::
IsReRunPendingsOnlyChecked()
{
    return m_ptrPendingOnly->isChecked();
}
bool QAFRunTestTab::
IsNeedToRun(int a_iCurrentRow)
{
    //std::cout <<  m_ptrMainWindow->GetQAFTable()->item(a_iCurrentRow, 3)->text().toStdString() << std::endl;
    //std::cout <<  m_ptrMainWindow->GetQAFTable()->item(a_iCurrentRow, 2)->text().toStdString() << std::endl;
    if ( IsReRunFailsOnlyChecked() && IsReRunPendingsOnlyChecked() ) {
        if (m_ptrMainWindow->GetQAFTable()->item(a_iCurrentRow, 3)->text().toStdString() == "Fail" || 
            m_ptrMainWindow->GetQAFTable()->item(a_iCurrentRow, 2)->text().toStdString() == "Pending" )   
        {
            return true; // re run only Pendings and Fails      
        } else {
            return false;
        }
    } 
    else if (IsReRunFailsOnlyChecked() ) { 
        if ( m_ptrMainWindow->GetQAFTable()->item(a_iCurrentRow, 3)->text().toStdString() == "Fail" ) {
            return true; // re run only Fails
        } 
        else {
            return false;
        }
    }
    else if (IsReRunPendingsOnlyChecked() ) { 
        if ( m_ptrMainWindow->GetQAFTable()->item(a_iCurrentRow, 2)->text().toStdString() == "Pending" ) {
            return true; // re run only Fails
        }
         else {
            return false;
        }
        
    }
    else {
        return true;    // re run all
    }
    
}

void QAFRunTestTab::
SetTabsEnable(bool a_bEnable)
{
   int tabCount = m_ptrMainWindow->GetQAFTabTable()->count();
   for (int i = 0; i <= tabCount; ++i) {
       if (i != m_ptrMainWindow->GetQAFTabTable()->currentIndex() ) {
           m_ptrMainWindow->GetQAFTabTable()->setTabEnabled(i, a_bEnable);
       }
   }
}



