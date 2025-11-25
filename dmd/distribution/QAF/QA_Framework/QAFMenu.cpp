#include <iostream>
#include <QtGui>
#include <sys/stat.h>
#include <errno.h>
#include <dirent.h>
#include <unistd.h>
//#include "qstring.h"
#include "QAFMainWindow.h"
#include "QAFMenu.h"
#include "QAFTabWidget.h"
#include "QAFTable.h"
#include "QAFChooseNewBuild.h"
#include "QAFChooseTestPass.h"
#include "QAFEditMaxTimeDlg.h"
#include <fstream>

QAFMenu::QAFMenu(QWidget *parent, QAFMainWindow *a_ptr) : 
                                                        QMenu(parent),
                                                        m_ptrMainWindow(a_ptr),
                                                        m_iTabNum(0),
                                                        m_iIndex(0),
							m_TestPassState(0),
                                                        m_iYesToAllStatus(0)
{
//	m_ptrMainWindow = a_ptr;

//	mysql_host = "mysqldev";
//	mysql_user = "sqadev";
//	mysql_password = "taskuser";
//	mysql_db = "sqatest2";
	RaedSQARDSettings();
	CreateActions(a_ptr); 
	CreateEvents();
	CreateMenues(a_ptr);
}

QAFMenu::~QAFMenu()
{
    //delete m_ptrNewBuild;
}

void QAFMenu::RaedSQARDSettings()
{
	char buf[FILENAME_MAX];
	if (readlink("/proc/self/exe", buf, sizeof(buf)) == -1) {
		return;
	}
	std::string str_sqard_config = buf;
	str_sqard_config = str_sqard_config.substr(0, (str_sqard_config.find_last_of('/')));
	str_sqard_config.append("/sqard.ini");
	if (!(access(str_sqard_config.c_str(), R_OK) == F_OK)) {
		str_sqard_config = "/vobs/dmd/distribution/QAF/sqard.ini";
	}
	std::string type, sep;
	std::ifstream in(str_sqard_config.c_str());
	in >> type >> sep >> mysql_host;
//	std::cout << type << " " << sep << " " << mysql_host << "\n";
	in >> type >> sep >> mysql_user;
//	std::cout << type << " " << sep << " " << mysql_user << "\n";
	in >> type >> sep >> mysql_password;
//	std::cout << type << " " << sep << " " << mysql_password << "\n";
	in >> type >> sep >> mysql_db;
//	std::cout << type << " " << sep << " " << mysql_db << "\n";
	in >> type >> sep >> mysql_url;
//	std::cout << type << " " << sep << " " << mysql_url << "\n";
	in.close();
}
 
void QAFMenu::CreateActions(QAFMainWindow *a_ptr)
{

//New 
    m_ptrNewAction = new QAction(a_ptr);
    m_ptrNewAction->setText(tr("&New"));
    m_ptrNewAction->setIcon(QIcon(tr(":/images/new.png")));
    m_ptrNewAction->setShortcut(QKeySequence::New);
    m_ptrNewAction->setToolTip(tr("Creating New table????"));

//Open
    m_ptrOpenAction = new QAction(a_ptr);
    m_ptrOpenAction->setText(tr("&Open"));
    m_ptrOpenAction->setIcon(QIcon(tr(":images/open.png")));
    m_ptrOpenAction->setShortcut(QKeySequence::Open);
    m_ptrOpenAction->setToolTip(tr("Fill Table from file"));

//Save
    m_ptrSaveAction = new QAction(a_ptr);
    m_ptrSaveAction->setText(tr("&Save"));
    m_ptrSaveAction->setIcon(QIcon(tr(":/images/save.png")));
    m_ptrSaveAction->setShortcut(QKeySequence::Save);
    m_ptrSaveAction->setToolTip(tr("Save Results"));

//SaveAs
    m_ptrSaveAsAction = new QAction(a_ptr);
    m_ptrSaveAsAction->setText(tr("Save&As"));
    m_ptrSaveAsAction->setIcon(QIcon(tr(":images/filesaveas.png")));
    m_ptrSaveAsAction->setShortcut(QKeySequence::SaveAs);
    m_ptrSaveAsAction->setToolTip(tr("Save Results with new name"));

///Load
//    QKeySequence qks = QKeySequence(tr("Ctrl+L, Ctrl+l"));
    m_ptrLoadAction = new QAction(a_ptr);
    m_ptrLoadAction->setText(tr("&Load"));
    m_ptrLoadAction->setIcon(QIcon(tr(":images/loading.png")));
    m_ptrLoadAction->setShortcut(QKeySequence(Qt::CTRL + Qt::Key_L));
    m_ptrLoadAction->setToolTip(tr("Load the test cases from the SQARD"));

///Upload
    m_ptrUploadAction = new QAction(a_ptr);
    m_ptrUploadAction->setText(tr("&Upload"));
    m_ptrUploadAction->setIcon(QIcon(tr(":images/uploading.png")));
    m_ptrUploadAction->setShortcut(QKeySequence::Underline);
    m_ptrUploadAction->setToolTip(tr("Upload the results to the SQARD"));
    m_ptrUploadAction->setEnabled(true);

//Exit
    m_ptrExitAction = new QAction(a_ptr);
    m_ptrExitAction->setText(tr("&Exit"));
    m_ptrExitAction->setIcon(QIcon(tr(":/images/exit.png")));
    m_ptrExitAction->setShortcut(QKeySequence::Close);
    m_ptrExitAction->setToolTip(tr("Exit..."));

//Online Help
    m_ptrOnlineHelpAction = new QAction(a_ptr);
    m_ptrOnlineHelpAction->setText(tr("Online &Help"));
    m_ptrOnlineHelpAction->setIcon(QIcon(tr(":/images/help.png")));
    m_ptrOnlineHelpAction->setShortcut(tr("Ctrl+h"));
    m_ptrOnlineHelpAction->setToolTip(tr("QAF Help document"));

//About	QAF
    m_ptrAboutQAFAction = new QAction(a_ptr);
    m_ptrAboutQAFAction = new QAction(a_ptr);
    m_ptrAboutQAFAction->setText(tr("&About QAF"));
    m_ptrAboutQAFAction->setIcon(QIcon(tr(":images/help.png")));
    m_ptrAboutQAFAction->setShortcut(tr("Ctrl+a"));
    m_ptrAboutQAFAction->setToolTip(tr("About QAF"));

//setenv command
    m_ptrSetEnvCmdAction = new QAction(a_ptr);
    m_ptrSetEnvCmdAction->setText(tr("&setenv command"));
    m_ptrSetEnvCmdAction->setIcon(QIcon(tr(":images/setenv.png")));
//    m_ptrSetEnvCmdAction->setShortcut();
//    m_ptrSetEnvCmdAction->setToolTip(tr("setenv variables"));

// Kill all processes 

    m_ptrKillAllAction = new QAction(a_ptr);
    m_ptrKillAllAction->setText(tr("&Kill all"));
    m_ptrKillAllAction->setIcon(QIcon(tr(":/images/stop.png")));
    m_ptrKillAllAction->setToolTip(tr("Kill All Processes"));
    
// Restart Tester 
    m_ptrRestartTester = new QAction(a_ptr);
    m_ptrRestartTester->setText(tr("&Restart Tester"));
    m_ptrRestartTester->setIcon(QIcon(tr(":/images/restart_tester.png")));
    m_ptrRestartTester->setToolTip(tr("Restart Tester"));
 
//  Open and Edit test_time.csv file        
    m_ptrEditTestTimeCSVAction = new QAction(a_ptr);
    m_ptrEditTestTimeCSVAction->setText(tr("&Edit test_time.csv"));
    m_ptrEditTestTimeCSVAction->setIcon(QIcon(tr(":images/csvFileEdit.png")));
    m_ptrEditTestTimeCSVAction->setToolTip(tr("Open and Edit test_time.csv file"));
}

void QAFMenu::
CreateMenues(QAFMainWindow* a_ptr)
{
//File
    m_ptrFileMenu = a_ptr->menuBar()->addMenu(tr("&File"));
    m_ptrFileMenu->addAction(m_ptrNewAction); 
    m_ptrFileMenu->addAction(m_ptrOpenAction); 
    m_ptrFileMenu->addAction(m_ptrSaveAction); 
    m_ptrFileMenu->addAction(m_ptrSaveAsAction); 
    m_ptrFileMenu->addAction(m_ptrExitAction); 
//Tools   
    m_ptrToolsMenu = a_ptr->menuBar()->addMenu(tr("&Tools"));
    m_ptrToolsMenu->addAction(m_ptrSetEnvCmdAction);
    m_ptrToolsMenu->addAction(m_ptrKillAllAction);
    m_ptrToolsMenu->addAction(m_ptrRestartTester);
    m_ptrToolsMenu->addAction(m_ptrEditTestTimeCSVAction);

//SQARD   
    m_ptrSQARDMenu = a_ptr->menuBar()->addMenu(tr("&SQARD"));
    m_ptrSQARDMenu->addAction(m_ptrLoadAction);
    m_ptrSQARDMenu->addAction(m_ptrUploadAction);

//Help
    m_ptrHelpMenu = a_ptr->menuBar()->addMenu(tr("&Help"));
    m_ptrHelpMenu->addAction(m_ptrOnlineHelpAction);
    m_ptrHelpMenu->addAction(m_ptrAboutQAFAction);
}

// create events for each action
void QAFMenu::
CreateEvents()
{
    connect(m_ptrKillAllAction, SIGNAL(triggered()), this, SLOT(OnKillAllActionTriggered())); // killing all processes
    connect(m_ptrRestartTester, SIGNAL(triggered()), this, SLOT(OnRestartTesterActionTriggered())); // Restart Tester
    connect(m_ptrEditTestTimeCSVAction, SIGNAL(triggered()), this, SLOT(OnEditTestTimeCSVActionTriggered())); // Open and Edit test_time.csv file
    connect(m_ptrNewAction, SIGNAL(triggered()), this, SLOT(OnNewActionTriggered()));         // Create new Build
    connect(m_ptrExitAction, SIGNAL(triggered()), this, SLOT(OnExitActionTriggered()));       // Exit QA Framework
    connect(m_ptrSaveAction, SIGNAL(triggered()), this, SLOT(OnSaveActionTriggered()));       // Save results in CSV file and choosed log files 
    connect(m_ptrSaveAsAction, SIGNAL(triggered()), this, SLOT(OnSaveAsActionTriggered()));   // SaveAs results in CSV file and choosed log files 
    connect(m_ptrLoadAction, SIGNAL(triggered()), this, SLOT(OnLoadActionTriggered()));   // Load TestCases from server 
    connect(m_ptrUploadAction, SIGNAL(triggered()), this, SLOT(OnUploadActionTriggered()));   // Upload all selected rows to server 
    connect(m_ptrOpenAction, SIGNAL(triggered()), this, SLOT(OnOpenActionTriggered()));       // Open results from CSV file
}

const QList<QAction*> QAFMenu::
GetFileMenuActions() const
{
    return m_ptrFileMenu->actions();
}

const QList<QAction*> QAFMenu::
GetToolsMenuActions() const
{
    return m_ptrToolsMenu->actions();
}

const QList<QAction*> QAFMenu::
GetSQARDMenuActions() const
{
    return m_ptrSQARDMenu->actions();
}

const QList<QAction*> QAFMenu::
GetHelpMenuActions() const
{
    return m_ptrHelpMenu->actions();
}

std::string SplitTestCasePath(std::string str)
{
	size_t found;
	found=str.find_last_of("/");
	return str.substr(0, found+1);
}

std::string SplitTestCaseFullname(std::string str)
{
	size_t found;
	found=str.find_last_of("/");
	return str.substr(found+1);
}

std::string SplitTestCasename(std::string str)
{
	str = SplitTestCaseFullname(str);
	size_t found;
	found=str.find_last_of(".");
	return str.substr(0, found);
}

const int QAFMenu::QAFSystemCall( const std::string &a_strCommand )
{
    if( a_strCommand.empty() ) return 0;
    static std::string BEG_TCSH( "/bin/tcsh -c \"" );
    static std::string END_TCSH( "\"" );
    std::string comm( BEG_TCSH + a_strCommand + END_TCSH );
    return system( comm.c_str() );
}

const int QAFMenu::KillTool(const std::string &a_strToolName, const std::string &a_strSearchString)
{
  if( a_strToolName.empty() ) return 1;
   
   std::string command( "ps auxwww | grep " + a_strToolName + " | grep -v \"grep\\|Xvnc\" " );
   if( !a_strSearchString.empty() ) command.append( "| grep " + a_strSearchString );
   command.append( " | awk '{print $2}'" );
   std::stringstream ss_buf;
   
   CommandStringStream( command, ss_buf );
   
   int pid = 0;
   while(( ss_buf >> pid ) && ( pid > 0 ))
   {
      kill( pid, SIGKILL );
      if( a_strToolName.compare( "optool" ) == 0 )
      {
         std::stringstream ss_pid;
         ss_pid << pid;
         KillTool( "dataviewer", ss_pid.str() );
      }
   }
   
   return 0;
}

const int QAFMenu::CommandStringStream(const std::string a_strCommand, std::stringstream &ss_buf)
{
   if( a_strCommand.empty() ) return 0;

   char buf[2048] = "";
   ss_buf.str( "" );

   FILE* file = popen( a_strCommand.c_str(), "r" );
   while( file && fgets( buf, 2048, file ))
   {
      int len = strlen( buf );
      if( buf[len-1] == '\n' ) buf[len-1] = '\0';
      ss_buf << buf << " ";
   }
   if( file ) pclose( file );
   return 1;
}

void QAFMenu::
OnRestartTesterActionTriggered()
{  
    QMessageBox msgBox;
    msgBox.setIcon( QMessageBox::Question );
    msgBox.setText("This will take few second" );
    msgBox.setInformativeText("Are you sure you want to Restart tester?" );
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msgBox.setDefaultButton(QMessageBox::Yes);

    if (QMessageBox::Yes == msgBox.exec()) {
        std::string cmd = "ps auxwww | grep nicmond | grep -v \"grep | Xvnc\" | awk '{print $13}'";
        std::stringstream ss_buf;
        CommandStringStream( cmd, ss_buf );
        std::string strRestartTester =  "restart_tester " + ss_buf.str();   // + " -unload_timeout 10";
        
        if (ss_buf.str().compare(" ") == 0){
            char hostID[HOST_NAME_MAX];
            if ( (gethostname( hostID, sizeof(hostID) ) == 0 ) && (!m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetSimMode()->isChecked())){
                std::string temp = hostID;
                strRestartTester =  "restart_tester " + temp;   // + " -unload_timeout 10";
                system(strRestartTester.c_str());
            }
            else
            {
                QMessageBox errorMsg;
                errorMsg.setIcon( QMessageBox::Critical );
                errorMsg.setText("Can't find Simulator Name" );
                errorMsg.setStandardButtons(QMessageBox::Ok);
                errorMsg.exec();
            }
         }
         else{
              system(strRestartTester.c_str());
         }
         //std::cout << "Sim Name is = " << ss_buf.str() << std::endl;    // TODO this line is needed only for debug
    }
} 

void QAFMenu::
OnKillAllActionTriggered()
{
    QMessageBox msgBox;
    msgBox.setIcon( QMessageBox::Question );
    msgBox.setText("This will take few second" );
    msgBox.setInformativeText("Are you sure you want to Kill all processes?");
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msgBox.setDefaultButton(QMessageBox::Yes);

    if (QMessageBox::Yes == msgBox.exec()) {
/*       std::string simName;
        std::string fullSimName;
        const char* defaultUserName = "SQA";
        char host[HOST_NAME_MAX];
        gethostname(host, sizeof(host));
        simName = host;
        simName.append( "_ut_" );
        char *tmpLoginName = getlogin();
        fullSimName = (tmpLoginName != NULL) ? tmpLoginName : defaultUserName;
        fullSimName += "_" + simName;
        fullSimName =  simName;    
        KillTool( fullSimName, "" );*/
        
/*        std::string cmd = "ps auxwww | grep nicmond | grep -v \"grep | Xvnc\" | awk '{print $13}'";
        std::stringstream ss_buf;
        CommandStringStream( cmd, ss_buf );
        std::string killTester =  "restart_tester -k " + ss_buf.str() + " -unload_timeout 10";*/
    
/*        KillTool("optool", "");
        KillTool("errorTool", "");
        KillTool("ObjectProcessor", "");            
        KillTool("binTool", "");
        KillTool( g_strUitTestName, "" );*/
        
/*        if (ss_buf.str().compare(" ") == 0){
            QMessageBox errorMsg;
            errorMsg.setIcon( QMessageBox::Critical );
            errorMsg.setText("Can't find Simulator Name" );
            errorMsg.setStandardButtons(QMessageBox::Ok);
            errorMsg.exec();
        }
        else{
            system(killTester.c_str());
        }*/
        
        //std::cout << "Sim Name is = " << ss_buf.str() << std::endl;     // TODO this line is needed only for debug
        
            std::ifstream killProcess;
            killProcess.open(GetKillTesterFileDir().c_str());
            std::string line;
            
            if( killProcess )
            {
               while ( std::getline(killProcess, line, '\n') )
               {
                  //std::cout << line << std::endl; 
                  usleep(500);
                  KillTool(line, "");
               }
               KillTool( g_strUitTestName, "" );
            }
            killProcess.close();
            system("sh -c evrm");
    }    
}

void QAFMenu::
OnEditTestTimeCSVActionTriggered()
{
    QAFEditMaxTimeDlg ob;
    ob.show();
    ob.exec();
}

void QAFMenu::
OnNewActionTriggered()
{

// call this function in Tab Widget
//       QAFChooseNewBuild *m_ptrNewBuild = new QAFChooseNewBuild();
    m_ptrNewBuild->show();

    if (m_ptrNewBuild->exec()) {
        if ( m_ptrNewBuild->GetBuildVersion() != "" ){

            //m_ptrMainWindow->GetQAFTabTable()->SetTrilliumDir(m_ptrNewBuild->GetBuildVersionPath());
            if ( m_ptrMainWindow->GetQAFTabTable()->tabText(m_iTabNum).toStdString() == "development" ){
                m_ptrMainWindow->GetQAFTabTable()->setTabText(m_iTabNum, m_ptrNewBuild->GetBuildVersion().c_str());
                m_ptrMainWindow->SetCurrentFilePath( m_ptrNewBuild->GetBuildVersionPath());
                if( chdir(m_ptrNewBuild->GetBuildVersionPath().c_str()) )
                {
                    QMessageBox msgBoxError;
                    std::string errMessage = "ERROR: Failed to change to directory containing Test Cases to run:    " + m_ptrNewBuild->GetBuildVersionPath();
                    msgBoxError.setIcon(QMessageBox::Critical);
                    msgBoxError.setText( errMessage.c_str() );
                    msgBoxError.exec();
                }      
            }
            else{
                ++m_iTabNum;
                QAFTable *ptrTemp = m_ptrMainWindow->GetQAFTabTable()->GetTableTab();
                ptrTemp =  new QAFTable(this, m_ptrMainWindow);
//                 g_vecTable.push_back(ptrTemp);
                ptrTemp->SetTrilliumDir(m_ptrNewBuild->GetBuildVersionPath());
                m_ptrMainWindow->GetQAFTabTable()->addTab(ptrTemp, tr(m_ptrNewBuild->GetBuildVersion().c_str()));
                m_ptrMainWindow->GetQAFTabTable()->setCurrentIndex(m_iTabNum);
            }
        }
    }
}

const std::string QAFMenu::
IntToStdString(const int a_iValue) const
{
    std::stringstream ssString;
    ssString << a_iValue;
    return ssString.str();
}


const int QAFMenu::
FindFiles(const std::string &a_strDirName, const std::string &a_strFileName)
{
int iStatus = -1;//a_iStatus;

    DIR *dir = opendir(a_strDirName.c_str());
    if ( dir ){
        struct dirent *env;
        while ( (env = readdir(dir)) != NULL )
        {
            if ( a_strFileName == env->d_name ){
                
                if ( (m_iYesToAllStatus != QMessageBox::YesToAll) && (m_iYesToAllStatus != QMessageBox::NoToAll) ){
                    std::string strWarning("This folder already contains a file named ");
                    strWarning.append("\"" + a_strFileName + "\": " );
                    QMessageBox SemFileMsg;
                    SemFileMsg.setIcon( QMessageBox::Warning );
                    SemFileMsg.setText(strWarning.c_str());
                    SemFileMsg.setInformativeText("Would you like to keep the both files?");
                    SemFileMsg.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::NoToAll | QMessageBox::YesToAll);
                    SemFileMsg.setDefaultButton(QMessageBox::Yes);
                    m_iYesToAllStatus = SemFileMsg.exec();
                }
               
                if ( m_iYesToAllStatus == QMessageBox::No || m_iYesToAllStatus == QMessageBox::NoToAll )
                    iStatus = -1;
                else
                    iStatus = 0;
                
                    
                break;
            }
        }
    }
    else{
        std::cout << "Error opening directory " << dir << std::endl;
    }
    (void) closedir(dir);
    
    return iStatus;
}

void QAFMenu::
CreateLogFileDir(const std::string &a_strDir)
{
    std::string tempLogFileDir = a_strDir;
    DIR *dir = opendir(tempLogFileDir.c_str());
    if ( !dir ){
        if (0 != mkdir(tempLogFileDir.c_str(), 0777)){
            std::string strError("ERROR: unable to create \"");
            strError.append(" Logs \": ");
            QMessageBox errMmsg;
            errMmsg.setIcon( QMessageBox::Critical);
            errMmsg.setText(strError.c_str());
            errMmsg.setInformativeText(strerror(errno));
            errMmsg.exec();
        }
    }
}

template< class T > 
const int QAFMenu::
CopyLogFiles(const T *a_ptrObject, const std::string &a_strToDir, const int a_iRow, const int a_iStatus)
{
  int iStatus = a_iStatus;
  
        CreateLogFileDir(a_strToDir);
       
        if ( a_ptrObject->item(a_iRow, 7)->checkState() == Qt::Checked )
        {
            std::string strCopyTo = a_strToDir + a_ptrObject->item(a_iRow, 7)->text().toStdString();
            std::ifstream in(a_ptrObject->GetLogFilePath(a_iRow).c_str());
            if ( in ) {
                if (0 == FindFiles(a_strToDir, a_ptrObject->item(a_iRow, 7)->text().toStdString())) {
                    m_iIndex++;
                    strCopyTo.append("_" + IntToStdString(m_iIndex));
                }
                std::ofstream out(strCopyTo.c_str());
                out << in.rdbuf();
                out.close();
		
		std::string test_name = SplitTestCasename(a_ptrObject->GetLogFilePath(a_iRow));
		std::string test_path = SplitTestCasePath(a_ptrObject->GetLogFilePath(a_iRow));
		std::string cp_error_log_from = test_path + "error.log";
		std::string cp_error_log_to = a_strToDir + test_name + ".error.log";
		std::string command = "cp -f " + cp_error_log_from + " " + cp_error_log_to;
		QAFSystemCall(command);
            }
            else {
                if (iStatus != QMessageBox::YesToAll ){
                    std::string strLogError("ERROR: unable to create \"");
                    strLogError.append(a_ptrObject->item(a_iRow, 7)->text().toStdString() + "\": \n" + strerror(errno));
                    QMessageBox LogFileErrMsgBox;
                    LogFileErrMsgBox.setIcon( QMessageBox::Critical );
                    LogFileErrMsgBox.setText(strLogError.c_str());
                    LogFileErrMsgBox.setInformativeText("Do you want to continue?");
                    LogFileErrMsgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::YesToAll );
                    LogFileErrMsgBox.setDefaultButton(QMessageBox::Yes);
                    iStatus = LogFileErrMsgBox.exec(); 
                    if (QMessageBox::No == iStatus) 
                        iStatus = 0;
                }
            }
            in.close();
        }
        
     return iStatus;
}

void  QAFMenu::
CreateCsvFile(const std::string &a_strPath, const std::string &a_strBuildName)
{
//     std::string strDateTime = "-" + GetDateTime(); 
	std::string strCsvFile =  a_strPath;
	strCsvFile.append(a_strBuildName/* + ".csv"*/);
	QFile CsvFile(strCsvFile.c_str());
	if (CsvFile.open(QFile::WriteOnly | QFile::Truncate)) {
		QTextStream data(&CsvFile);
		QStringList strList;
//         std::string strTempTrilDir = m_ptrMainWindow->GetQAFTabTable()->GetTableTab()->GetrTrilliumDir();
		strList << "Build Version" << m_ptrMainWindow->GetQAFTabTable()->tabText(m_ptrMainWindow->GetQAFTabTable()->currentIndex()).toStdString().c_str();
		data << strList.join(",") + "\n";
		strList.clear();
		strList << "Root Directory" << m_ptrMainWindow->GetQAFTabTable()->GetTableTab()->GetrTrilliumDir().c_str();
		data << strList.join(",") + "\n";
		int rowCount = m_ptrMainWindow->GetQAFTabTable()->GetTableTab()->rowCount();
		int colCount = m_ptrMainWindow->GetQAFTabTable()->GetTableTab()->columnCount();
		int iStatus = 1;  //QMessageBox::Yes;
		for (int i = 0; i < rowCount; ++i) {
			strList.clear();
			for (int j = 0; j < colCount - 4; ++j) { //avoid hidden columns
				strList << m_ptrMainWindow->GetQAFTabTable()->GetTableTab()->item(i, j)->text();
			}
			data << strList.join(",") + "\n";
			if (iStatus) {
				std::string strLogDir(a_strPath + "Logs/" /*+ strDateTime +"/"*/);
				iStatus = CopyLogFiles(m_ptrMainWindow->GetQAFTabTable()->GetTableTab(), strLogDir, i, iStatus );
			}
		}
		CsvFile.close();
	}
}

void QAFMenu::CopyCsvFiles(const std::string &a_strPath)
{
	if (PUT_test_cases.size() < 1) {
		return;
	}
	std::string command;
	std::string to = a_strPath + "PUT_data/";
	command = "mkdir " + to;
	QAFSystemCall(command);
	for (unsigned int i = 0; i < PUT_test_cases.size(); i++) {
		command = "cp -f " + PUT_test_cases[i] + "PUT_*.csv " + to;
		QAFSystemCall(command);
		command = "cp -f " + PUT_test_cases[i] + "PUT_*.txt " + to;
		QAFSystemCall(command);
	}
}

void QAFMenu::
OnSaveAsActionTriggered()
{
	QString qstrCsvFilePath = QFileDialog:: getSaveFileName(this, 
		tr("Save Directory QA Framework"), getenv("HOME"), tr("*.csv"));
	if (qstrCsvFilePath.isEmpty()) {
		return;
	}
	QApplication::setOverrideCursor(Qt::WaitCursor);
	if(qstrCsvFilePath.mid(qstrCsvFilePath.length()-4, qstrCsvFilePath.length()) != ".csv") {
		qstrCsvFilePath.append(".csv");
	}
	if (QFile::exists(qstrCsvFilePath)) {
		int ret = QMessageBox::warning(this, tr("QA Framework"),
			tr("File %1 already exists. \nDo you want to overwrite it?")
			.arg(qstrCsvFilePath), QMessageBox::Yes | QMessageBox::Default,
			QMessageBox::No | QMessageBox::Escape);
		if (ret == QMessageBox::No) {
			return;
		}
	}
	std::string strPath = qstrCsvFilePath.toStdString();
	std::string strFileName = strPath.substr((strPath.find_last_of('/') + 1), strPath.size());

	CreateCsvFile(strPath.substr(0, (strPath.find_last_of('/') + 1)),strFileName);
	CreateSysconFile(strPath.substr(0, (strPath.find_last_of('/'))), GetDateTime());
	CopyCsvFiles(strPath.substr(0, (strPath.find_last_of('/') + 1)));
	
	QApplication::restoreOverrideCursor();
}

void QAFMenu::OnLoadActionTriggered()
{
	if (!CheckConnection()) {
		QMessageBox msgBox;
        	msgBox.setIcon(QMessageBox::Critical);
        	msgBox.setText("Can't connect to Database.");
		msgBox.setStandardButtons(QMessageBox::Ok);
        	if (msgBox.exec() == QMessageBox::Ok) {
			return;
		}
	}
	m_ptrTester = new QAFChooseTestPass(this, true);
}

std::string QAFMenu::GetProfilerLogPath(std::string path)
{
	std::string pwd, result, cmd;
	std::stringstream ss_buf;
	pwd =  m_ptrMainWindow->GetFilePathText() + "/" + path;
	std::cout << "PWD = " << pwd << "\n";
	cmd = "ls " + pwd + " | grep - | grep `date +%G`";
	std::cout << cmd << std::endl;
	CommandStringStream(cmd, ss_buf);
	while (ss_buf >> result);
	std::cout << "LogFolderName = " << result << "\n";
	return pwd + result;
}

void QAFMenu::RunParser(std::string test_case, std::string log_folder)
{
	std::string TestPassID = m_ptrTester->GetTestPassID();
	std::string result;
	std::string cmd = "/user/tools/LINUX/Development/put/parser.py -y -s -p " + test_case + " -i " + TestPassID + " " + log_folder;
	std::cout << cmd << std::endl;
	std::stringstream ss_buf;
	CommandStringStream(cmd, ss_buf);
}

void QAFMenu::RunAllParser()
{
	std::string TestCaseFullName, TestCaseName, TestCasePath, Result, ProfilerLogPath, LogDir;
	std::string DateTime, Query, Date, Time, Text, c;
	std::stringstream ss_buf;
	int updated = 0, not_completed = 0;
	m_ptrMainWindow->SetStatusBarLabelText("Uploading...", true);
	for (int i = 0; i < m_ptrMainWindow->GetQAFTable()->rowCount(); ++i) {
        	if ( m_ptrMainWindow->GetQAFTable()->item(i, 7)->checkState() == Qt::Checked) {
			if (m_ptrMainWindow->GetQAFTable()->GetRowColTestPath(i, 2) == "Complete") {
				TestCaseFullName = m_ptrMainWindow->GetQAFTable()->item(i, 0)->text().toStdString();
				std::cout << "TestCaseFullName = " << TestCaseFullName << std::endl;
				TestCaseFullName = TestCaseFullName.substr(1);
				std::cout << "TestCaseFullName = " << TestCaseFullName << std::endl;
				TestCaseName = SplitTestCasename(TestCaseFullName);
				std::cout << "TestCaseName = " << TestCaseName << std::endl;
				TestCasePath = SplitTestCasePath(TestCaseFullName);
				std::cout << "TestCasePath = " << TestCasePath << std::endl;
				LogDir = GetProfilerLogPath(TestCasePath);
				std::cout << "LogDir = " << LogDir << std::endl;
				RunParser(TestCaseName, LogDir);
				updated++;
			} else {
				not_completed++;
			}
		}
	}
	m_ptrMainWindow->SetStatusBarLabelText("Done", true);
	ss_buf << updated;
	ss_buf >> c;
	if (updated == 1) {
			Text = c + " PUT result is succesfully Uploaded.";
	} else {
			Text = c + " PUT results are succesfully Uploaded.";
	}
	QMessageBox msgBox;
       	msgBox.setIcon(QMessageBox::Information);
       	msgBox.setText(Text.c_str());
	msgBox.setStandardButtons(QMessageBox::Ok);
       	if (msgBox.exec() == QMessageBox::Ok) {
		m_ptrMainWindow->SetStatusBarLabelText("Ready", true);
		return;
	}	
}

void QAFMenu::OnUploadActionTriggered()
{
	std::string message;
	bool haveCompleted = false, haveIncompleted = false;
	for (int i = 0; i < m_ptrMainWindow->GetQAFTable()->rowCount(); ++i) {
        	if ( m_ptrMainWindow->GetQAFTable()->item(i, 7)->checkState() == Qt::Checked) {
			if ( m_ptrMainWindow->GetQAFTable()->GetRowColTestPath(i, 2) == "Complete") {
				haveCompleted = true;
				if (haveIncompleted) break;
			} else {
				haveIncompleted = true;
				if (haveCompleted) break;
			}
		}
	}
	if (!haveCompleted) {
		QMessageBox msgBox;
        	msgBox.setIcon(QMessageBox::Warning);
        	msgBox.setText("Please choose at least one Completed Test.");
		msgBox.setStandardButtons(QMessageBox::Ok);
		msgBox.setDefaultButton(QMessageBox::Ok);
        	if (msgBox.exec() == QMessageBox::Ok) {
			return;
		}
	}
 	if (haveIncompleted) {
		QMessageBox msgBox;
        	msgBox.setIcon(QMessageBox::Question);
        	msgBox.setText("Some selected test cases were not run.\nWill store only Non Pending tests.");
		msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        	if (msgBox.exec() == QMessageBox::Cancel) {
			return;
		}
	}
	if (!CheckConnection()) {
		QMessageBox msgBox;
        	msgBox.setIcon(QMessageBox::Critical);
        	msgBox.setText("Can't connect to Database.");
		msgBox.setStandardButtons(QMessageBox::Ok);
        	if (msgBox.exec() == QMessageBox::Ok) {
			m_ptrMainWindow->show();
			return;
		}
	}
	int status = GetTestPassLoadStatus();
	if (status == 2) { //PUT TestPass
		std::cout << "Uploading PUT TestPass...\n";
		RunAllParser();
	} else if (status == 1 ) { // TestPass
		std::cout << "Uploading TestPass...\n";
		UploadAllToSQARD();
	} else {
//		std::cout << "Uploading To SQARD...\n";
		m_ptrTester = new QAFChooseTestPass(this, false);
	}
}

bool QAFMenu::CheckConnection()
{
	std::string Query, Result = "555";
	m_ptrMainWindow->SetStatusBarLabelText("Connecting...", true);
	Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'show databases;' | grep " + mysql_db;
	std::stringstream ss_buf;
	CommandStringStream(Query, ss_buf);
	while (ss_buf >> Result) {
		if (Result == mysql_db) {
			m_ptrMainWindow->SetStatusBarLabelText("Connected", true);
			return true;
		}
	}
	m_ptrMainWindow->SetStatusBarLabelText("Connection Failed", true);
	return false;
}

const std::string QAFMenu::
GetDateTime() const
{
  std::string strDate_Time;
  char chBuff[50];

   time_t tim=time(NULL);
   tm *now=localtime(&tim);
   snprintf(chBuff, sizeof(chBuff), "%02d%02d%04d_%02d%02d%02d",
            now->tm_mday,
            now->tm_mon+1,
            now->tm_year+1900,
            now->tm_hour,
            now->tm_min,
            now->tm_sec );

   strDate_Time = chBuff;
   return strDate_Time;
}

const std::string QAFMenu::
GetSysconDir() const
{
    char buf[FILENAME_MAX];
    if (readlink("/proc/self/exe", buf, sizeof(buf)) == -1) {
        return "";
    }

    std::string strSysconPath =  buf;
    strSysconPath = strSysconPath.substr(0, (strSysconPath.find_last_of('/')));
    
    std::string strFile = strSysconPath + "/syscon_request";
    if (!(access(strFile.c_str(), R_OK) == F_OK))
    { 
        strSysconPath = "/vobs/dmd/distribution/QAF";
    }
    
//     std::cout << strSysconPath << std::endl;
    return strSysconPath;
}

const std::string QAFMenu::
GetKillTesterFileDir() const
{
    char buf[FILENAME_MAX];
    if (readlink("/proc/self/exe", buf, sizeof(buf)) == -1) {
        return "";
    }

    std::string strKillTester =  buf;
    strKillTester = strKillTester.substr(0, (strKillTester.find_last_of('/')));
    
    strKillTester.append("/KillTester.cfg");
    if (!(access(strKillTester.c_str(), R_OK) == F_OK))
    { 
        strKillTester = "/vobs/dmd/distribution/QAF/KillTester.cfg";
    }
    
    return strKillTester;
}

void QAFMenu::
CreateSysconFile(const std::string &a_strDir, const std::string &a_strDateTime)
{
    std::string strCmd("expect " + GetSysconDir() + "/syscon_request >& ");
    strCmd.append(a_strDir + "/syscon_" + a_strDateTime/*GetDateTime()*/ + ".txt");
//     std::cout << strCmd << std::endl;
    
    if (QAFSystemCall(strCmd) != 0){
            std::string strSysconError("ERROR: unable to find \"");
            strSysconError.append("syscon_request \":");
            QMessageBox msgBoxSysconError;
            msgBoxSysconError.setIcon( QMessageBox::Critical);
            msgBoxSysconError.setText(strSysconError.c_str());
            msgBoxSysconError.setInformativeText(strerror(errno));
            msgBoxSysconError.exec();
    }
    
}

void QAFMenu::
AddUnitTestsFromCsv(int a_iRow, const QStringList &a_RowText)
{
    m_ptrMainWindow->GetQAFTable()->setRowCount(a_iRow+1);
    
    m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 0, a_RowText[0].toStdString(), 1);
    m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 1, a_RowText[1].toStdString());
    m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 2, a_RowText[2].toStdString());
    m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 3, a_RowText[3].toStdString());
    m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 4, a_RowText[4].toStdString());
    m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 5, a_RowText[5].toStdString());
    m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 6, a_RowText[6].toStdString());
    m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 7, a_RowText[7].toStdString(), 1);
    m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 8, a_RowText[8].toStdString());
    
    if (a_RowText[6].toStdString() == "None" ) {
        m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 9,"AAA");
    }
    else{
        m_ptrMainWindow->GetQAFTable()->SetTableItem(a_iRow, 9, a_RowText[6].toStdString());
    }
     
}

const int QAFMenu::
CdDirectory(const std::string &a_strPath) const
{
    int iStatus = 0;
    if ( (iStatus = chdir(a_strPath.c_str())) )
    {
        QMessageBox msgBoxError;
        std::string errMessage = "ERROR: Failed to change to directory containing Test Cases to run:    " + a_strPath;
        msgBoxError.setIcon(QMessageBox::Critical);
        msgBoxError.setText( errMessage.c_str() );
        msgBoxError.exec();
    }
    
    return iStatus;    
}
int QAFMenu::
SystemCall( const std::string &a_strCommand )
{
    if( a_strCommand.empty() ) return 0;
    static std::string BEG_TCSHM( "/bin/tcsh -c \"" );
    static std::string END_TCSHM( "\"" );
    std::string comm( BEG_TCSHM + a_strCommand + END_TCSHM );
    return system( comm.c_str() );
}

int QAFMenu::
SetTarget(const std::string &a_strTargetName)
{
int iStatus = 0;
    if (a_strTargetName != getenv("TARGET_NAME") )
    {     
        int iStatus = SystemCall( "set_os " + a_strTargetName );

        if ( iStatus == 0 )
        {
            setenv("OLD_NAME", getenv("TARGET_NAME"), 1);
            setenv("TARGET_NAME", a_strTargetName.c_str(), 1);
            setenv("NEW_NAME", getenv("TARGET_NAME"), 1);
            std::string cmd = "source /u/build/source/ccase_env_variables.source.linux";
            iStatus = SystemCall( cmd );
            m_ptrMainWindow->GetQAFTabTable()->setTabText(m_ptrMainWindow->GetQAFTabTable()->currentIndex(), a_strTargetName.c_str());
        }
        else{
            QMessageBox msgBoxError;
            std::string errMessage = "Unable to find release /opt/ltx/releases/" + a_strTargetName;
            msgBoxError.setIcon(QMessageBox::Critical);
            msgBoxError.setText( errMessage.c_str() );
            msgBoxError.exec();
        }
    }
  return iStatus;
}

void QAFMenu::
EnableButtons() const
{
    if (m_ptrMainWindow->GetQAFTable()->rowCount() > 0 ) {
        m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetSelectAllChBox()->setEnabled(true);
        m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetRunTestsButton()->setEnabled(true);     
        m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetCleanGridButton()->setEnabled(true);
    }
}

void  QAFMenu::
OpenCsvFile(const std::string &a_strPath)
{
    std::string strBuildName = "";
    std::string strRootDirectory = "";
    std::string strCsvFile =  a_strPath;
    m_ptrMainWindow->GetQAFTable()->setRowCount(0);
    EnableButtons();
    QFile CsvFile(strCsvFile.c_str());
    if (CsvFile.open(QFile::ReadOnly))
    {
        QTextStream data(&CsvFile);
        QString text;
        QStringList rows;
        QStringList columns;       
        text=data.readLine();       // read in file
        rows = text.split(',');
        strBuildName = rows[1].toStdString(); 
        SetTarget(strBuildName);
        text=data.readLine();
        rows = text.split(',');
        strRootDirectory = rows[1].toStdString();
        m_ptrMainWindow->SetCurrentFilePath(strRootDirectory);
        
        if (CdDirectory(strRootDirectory)) {
            CsvFile.close();
            return;
        }
          
        int iRow = 0;
        while (!data.atEnd()){ 
            text = data.readLine();
            rows = text.split(',');
            AddUnitTestsFromCsv(iRow, rows);
            ++iRow;
        }
        EnableButtons();     
        CsvFile.close();
    }
}

void QAFMenu::
OnOpenActionTriggered()
{
    static std::string strFileName("");
        strFileName = QFileDialog::getOpenFileName(this, tr("Open File"), getenv("HOME"), tr("(*.csv)")).toStdString();
        if (strFileName.empty())
            return;
    QApplication::setOverrideCursor(Qt::WaitCursor);    
        
        OpenCsvFile(strFileName);
        
    QApplication::restoreOverrideCursor();
}

void QAFMenu::OnSaveActionTriggered()
{
	static std::string strDirPath("");
	if (strDirPath.empty()) {
		strDirPath = QFileDialog::getExistingDirectory(this, tr("Select Directory"), 
			getenv("HOME")).toStdString();
                if (strDirPath.empty()) {
			return;
		}
	}
	QApplication::setOverrideCursor(Qt::WaitCursor);
	m_iIndex = 0;
	m_iYesToAllStatus = 0;
//----------------------------------------------------   
	std::string strDateTime = GetDateTime();
	char host[HOST_NAME_MAX];
	gethostname(host, sizeof(host));
	std::string strHostName_DateTime(host);
	strHostName_DateTime.append("_" + strDateTime + "/");
//------------------------------------------------------
	std::string strCarentTabName = m_ptrMainWindow->GetQAFTabTable()->tabText(m_ptrMainWindow->
		GetQAFTabTable()->currentIndex()).toStdString();
	std::string strNewDir(strDirPath);  //(getenv("HOME"));
	strNewDir.append("/"+ strCarentTabName);
	
	DIR *dir = opendir(strNewDir.c_str());
	if (dir) {
		strNewDir.append("/" + strHostName_DateTime);
		if (!mkdir(strNewDir.c_str(), 0777)) {
			CreateCsvFile(strNewDir + "/", strCarentTabName + ".csv");
		}
	} else {
		if (0 != mkdir(strNewDir.c_str(), 0777)) {
			strDirPath = "";
			std::string strError("ERROR: unable to create \"");
			strError.append(strCarentTabName + "\": ");
			QMessageBox msgBoxMkdirError;
			msgBoxMkdirError.setIcon( QMessageBox::Critical);
			msgBoxMkdirError.setText(strError.c_str());
			msgBoxMkdirError.setInformativeText(strerror(errno));
			msgBoxMkdirError.exec();
		} else {
			strNewDir.append("/" + strHostName_DateTime);
			if (!mkdir(strNewDir.c_str(), 0777)) {
				CreateCsvFile(strNewDir + "/", strCarentTabName + ".csv");
			}
		}
	}
	(void) closedir(dir);
	CreateSysconFile(strNewDir, strDateTime);
	CopyCsvFiles(strNewDir.substr(0, (strNewDir.find_last_of('/') + 1)));
	QApplication::restoreOverrideCursor();
}

void QAFMenu::OnExitActionTriggered()
{
    QMessageBox msgBox;
        msgBox.setIcon( QMessageBox::Question );
        msgBox.setText("Are you sure you want to quit?" );
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        msgBox.setDefaultButton(QMessageBox::Yes);
        
        if (QMessageBox::Yes == msgBox.exec()) {
            exit(0);
        }
}

int QAFMenu::GetTestPassLoadStatus() const 
{
	return m_TestPassState;
}

void QAFMenu::SetTestPassLoadStatus(int status) 
{
	std::string TestPassID = m_ptrTester->GetTestPassID();
	std::string title;
	if (status == 1) {
		std::cout << "TestPass is loaded.\n";
		title = "(" + TestPassID + ") TestPass is loaded";
	} else {
		std::cout << "PUT TestPass is loaded.\n";
		title = "(" + TestPassID + ") PUT TestPass is loaded";
	}
	m_ptrMainWindow->setWindowTitle(tr(title.c_str()));
	m_TestPassState = status;
}

bool QAFMenu::GetOnlyNotRun() const 
{
	return m_OnlyNotRun;
}

void QAFMenu::SetOnlyNotRun(bool status) 
{
	m_OnlyNotRun = status;
}

void QAFMenu::UploadAllToSQARD() 
{
	std::string TestCaseName, Result, Comment, Username, Pending_id, Failure_reason;
	std::string DateTime, Query, Date, Time, Text, c;
	std::stringstream ss_buf1, ss_buf2, ss_buf3, ss_buf4, ss_buf5, ss_buf6, ss_buf7;
	int updated = 0, not_found = 0, cannot_update = 0, tmp;
	m_ptrMainWindow->SetStatusBarLabelText("Uploading...", true);

	Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT CURDATE()'";
	CommandStringStream(Query, ss_buf1);
	ss_buf1 >> Date;
	Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT CURTIME()'";
	CommandStringStream(Query, ss_buf2);
	ss_buf2 >> Time;
	Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT test_failure_reasons.Test_failure_reason_id FROM test_failure_reasons WHERE Test_failure_reason_name = \"Pending\"'";
	std::cout << Query << "\n";
	CommandStringStream(Query, ss_buf7);
	ss_buf7 >> Pending_id;
	DateTime = Date + " " + Time;
	Query = "whoami";
	CommandStringStream(Query, ss_buf3);
	ss_buf3 >> Username;
	std::vector<std::string> SQARD_test_cases;
	for (int i = 0; i < m_ptrMainWindow->GetQAFTable()->rowCount(); ++i) {
        	if ( m_ptrMainWindow->GetQAFTable()->item(i, 7)->checkState() == Qt::Checked) {
			if ( m_ptrMainWindow->GetQAFTable()->GetRowColTestPath(i, 2) == "Complete") {
				TestCaseName = m_ptrMainWindow->GetQAFTable()->item(i, 0)->text().toStdString();
				Result = m_ptrMainWindow->GetQAFTable()->item(i, 3)->text().toStdString();
				Comment = "";
				if (Result == "Fail") {
					// SPR 149197
					Failure_reason = Pending_id;
				} else {
					Failure_reason = "";
				}
				tmp = UploadToSQARD( TestCaseName, Result, Comment, DateTime, Username, Failure_reason);
				if (tmp < 0) {
					SQARD_test_cases.push_back(SplitTestCasename(TestCaseName));
				} else if (tmp == 0) {
					cannot_update++;
				} else {
					updated++;
				}
			}
		}
	}
	not_found = SQARD_test_cases.size();
	if (updated) {
		ss_buf4 << updated;
		ss_buf4 >> c;
		if (updated == 1) {
			Text = c + " Result is succesfully Uploaded.";
		} else {
			Text = c + " Results are succesfully Uploaded.";
		}
	}
	if (cannot_update) {
		if ((updated > 0) || (not_found > 0)) {
			Text += "<BR>";
		}
		ss_buf5 << cannot_update;
		ss_buf5 >> c;
		if (cannot_update == 1) {
			Text += c + " Result is not Updated!.";
		} else {
			Text += c + " Results are not Updated!.";
		}
		
	}
	if (not_found) {
		if (updated) {
			Text += "<BR>";
		}
		ss_buf6 << not_found;
		ss_buf6 >> c;
		if (not_found == 1) {
			Text += c + " Testcase is not Found.<BR>";
		} else {
			Text += c + " Testcases are not Found.<BR>";
		}
		int current_line_size = 0;
		for (int i = 0; i < not_found; i++) {
			if (current_line_size + SQARD_test_cases[i].size() > 55) {
				Text = Text + "<BR>";
				current_line_size = 0;
			}
			Text = Text + SQARD_test_cases[i];
			if (i < not_found - 1) {
				Text = Text + ", ";
			} else {
				Text = Text + ".";
			}
			current_line_size += SQARD_test_cases[i].size();
//			std::cout << SQARD_test_cases[i] << "\n";
		}
	}
	m_ptrMainWindow->SetStatusBarLabelText("Done", true);
	QMessageBox msgBox;
       	msgBox.setIcon(QMessageBox::Information);
       	msgBox.setText(Text.c_str());
	msgBox.setStandardButtons(QMessageBox::Ok);
       	if (msgBox.exec() == QMessageBox::Ok) {
		m_ptrMainWindow->SetStatusBarLabelText("Ready", true);
		return;
	}
}

int QAFMenu::UploadToSQARD(std::string test_case_name, std::string status_str, std::string comment_str, std::string date_str, std::string username_str, std::string failure_reason_str) 
{
// -1 = Not Found, 0 = Not Update, 1 = Updated
	std::string TestCaseName, TestPassID, TesterName;
	std::string Status, DateTime, Query, Date, Time;
	std::stringstream ss_buf1, ss_buf2, ss_buf3, ss_buf4;
	int Count, Count_all, Count_not_run;
	if (status_str == "Pass") {
		Status = "1";
	} else if (status_str == "Fail") {
		Status = "2";
	} else {
		return -1;
	}
	TestPassID = m_ptrTester->GetTestPassID();
	TesterName = m_ptrTester->GetTesterName();
	TestCaseName = SplitTestCasename(test_case_name);
//	Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT COUNT(*) FROM test_pass_results WHERE Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\" AND test_pass_results.Status <> \"1\" AND test_pass_results.Status <> \"2\" AND Test_case_name = \"" + TestCaseName + "\"'";
	Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT COUNT(test_cases.Test_case_name) FROM test_pass_results WHERE test_pass_results.Test_case_id = test_cases.Test_case_id AND Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\" AND test_pass_results.Status <> \"1\" AND test_pass_results.Status <> \"2\" AND test_cases.Test_case_name = \"" + TestCaseName + "\"'";
	CommandStringStream(Query, ss_buf1);
	ss_buf1 >> Count_not_run;
//	Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT COUNT(*) FROM test_pass_results WHERE Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\" AND Test_case_name = \"" + TestCaseName + "\"'";
	Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT COUNT(test_cases.Test_case_name) FROM test_pass_results, test_cases WHERE test_pass_results.Test_case_id = test_cases.Test_case_id AND Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\" AND test_cases.Test_case_name = \"" + TestCaseName + "\"'";
	CommandStringStream(Query, ss_buf2);
	ss_buf2 >> Count_all;
	if (Count_all == 0) {
		return -1;
	}
	if (comment_str.size() > 1) {
		Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'UPDATE test_pass_results, test_cases SET test_pass_results.Status = \"" + Status + "\", test_pass_results.Date_last_updated = \"" + date_str + "\", test_pass_results.Comment = \"" + comment_str + "\", test_pass_results.User_name = \"" + username_str + "\", test_pass_results.failure_reason = \"" + failure_reason_str + "\" WHERE test_pass_results.Test_case_id = test_cases.Test_case_id AND Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\" AND test_cases.Test_case_name = \"" + TestCaseName + "\"'";
	} else {
		Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'UPDATE test_pass_results, test_cases SET test_pass_results.Status = \"" + Status + "\", test_pass_results.Date_last_updated = \"" + date_str + "\", test_pass_results.User_name = \"" + username_str + "\", test_pass_results.failure_reason = \"" + failure_reason_str + "\" WHERE test_pass_results.Test_case_id = test_cases.Test_case_id AND Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\" AND test_cases.Test_case_name = \"" + TestCaseName + "\"'";
	}
	CommandStringStream(Query, ss_buf3);

	Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT COUNT(*) FROM test_pass_results, test_cases WHERE test_pass_results.Test_case_id = test_cases.Test_case_id AND Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\" AND test_pass_results.Status = \"" + Status + "\" AND test_pass_results.Date_last_updated = \"" + date_str +"\" AND test_cases.Test_case_name = \"" + TestCaseName + "\"'";
	CommandStringStream(Query, ss_buf4);
	ss_buf4 >> Count;
	if (Count < 1) {
		return 0;
	}
	return 1;
}

void QAFMenu::LoadFromSQARD() 
{
	bool OnlyNotRun;
	std::string Query, Result, TestPassID, TesterName, tmp_file_name = "/tmp/qf.txt";
	TestPassID = m_ptrTester->GetTestPassID();
	TesterName = m_ptrTester->GetTesterName();
	OnlyNotRun = m_ptrTester->OnlyNotRunIsChecked();
	m_ptrMainWindow->SetStatusBarLabelText("Loading...", true);
	int status = GetTestPassLoadStatus();
	std::string json = m_ptrTester->GetJSON();
	if (OnlyNotRun) {
		Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT test_cases.Test_case_name FROM test_pass_results AS tp1, test_cases WHERE Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\" AND tp1.Test_case_id = test_cases.Test_case_id AND NOT EXISTS (SELECT Test_case_name FROM test_pass_results WHERE Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\" AND (test_pass_results.Status = \"1\" OR test_pass_results.Status = \"2\" OR test_pass_results.Status = \"3\") AND Test_case_name = tp1.Test_case_name)' > " + tmp_file_name;
	} else {
		Query = "mysql -u " + mysql_user + " -p" + mysql_password + " -h " + mysql_host + " " + mysql_db + " -N -s -e 'SELECT test_cases.Test_case_name FROM test_pass_results, test_cases WHERE test_pass_results.Test_case_id = test_cases.Test_Case_id AND Test_pass_id = \"" + TestPassID + "\" AND Tester_name = \"" + TesterName + "\";' > " + tmp_file_name;
	}
	std::stringstream ss_buf;
	CommandStringStream(Query, ss_buf);
	std::ifstream is(tmp_file_name.c_str());
	while (std::getline(is, Result)) {
		if (status == 2 && OnlyNotRun) {
			if (m_ptrTester->get_test_status(json, Result) == 0) {
				SQARD_test_cases.push_back(Result);
			}
		} else {
			SQARD_test_cases.push_back(Result);
		}
	}
	is.close();
	m_ptrMainWindow->SetStatusBarLabelText("Done", true);
	m_ptrMainWindow->m_ptrTabWidget->m_ptrRunTestTab->OnFilterTestsButtonClicked(true);
	SQARD_test_cases.clear();
	m_ptrMainWindow->SetStatusBarLabelText("Ready", true);
}

//void QAFMenu::AddActions(QAFMainWindow *a_ptr, QMenu *a_ptrMenu, QAction *a_ptrAction, const QString &a_strText)
//{
//   a_ptrAction = new QAction(a_ptr);
//   a_ptrAction->setText(a_strText);
//   a_ptrMenu->addAction(a_ptrAction);
//}

