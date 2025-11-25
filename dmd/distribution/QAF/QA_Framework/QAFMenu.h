#ifndef _QAF_MENU_
#define _QAF_MENU_
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <ctype.h>
#include <time.h>

#include <stdio.h>
#include <sys/utsname.h>   
#include <sys/times.h>     
#include <vector>

#include <string>
#include <sstream>
#include <fstream>
#include <iostream>

#include <QMainWindow>
#include <QMenu>

//#include "QAFMainWindow.h"
//#include "QAFTabWidget.h"

class QAction;
class QAFMainWindow;
class QAFTabWidget;

class QAFChooseNewBuild;
class QAFChooseTestPass;

class QAFMenu : public QMenu
{
    Q_OBJECT
public:
    QAFMenu(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFMenu();// {;}
    
    const QList<QAction*> GetFileMenuActions() const;
    const QList<QAction*> GetToolsMenuActions() const;
    const QList<QAction*> GetSQARDMenuActions() const;
    const QList<QAction*> GetHelpMenuActions() const;
    int GetTestPassLoadStatus() const;
    void SetTestPassLoadStatus(int status);
    bool GetOnlyNotRun() const;
    void SetOnlyNotRun(bool status);
    std::vector<std::string> SQARD_test_cases;
    std::vector<std::string> PUT_test_cases;

public slots:
    /*virtual*/ void OnKillAllActionTriggered();
private slots:
    /*virtual*/ void OnRestartTesterActionTriggered();
    /*virtual*/ void OnEditTestTimeCSVActionTriggered();
    /*virtual*/ void OnNewActionTriggered();
    /*virtual*/ void OnExitActionTriggered();
    /*virtual*/ void OnSaveActionTriggered();
    /*virtual*/ void OnSaveAsActionTriggered();
    /*virtual*/ void OnLoadActionTriggered();
    /*virtual*/ void OnUploadActionTriggered();
    /*virtual*/ void OnOpenActionTriggered();
    //void AddActions(QAFMainWindow *a_ptr, QMenu *a_ptrMenu, QAction *a_ptrAction, const QString &a_strText);
private:
   
    const int QAFSystemCall( const std::string &a_strCommand );
    const int KillTool(const std::string &a_strToolName, const std::string &a_strSearchString);
    const int CommandStringStream(const std::string a_strCommand, std::stringstream &ss_buf);
    void CreateActions(QAFMainWindow *a_ptr);
    void CreateMenues(QAFMainWindow *a_ptr);
    void CreateEvents();
    void CreateCsvFile(const std::string &a_strFile, const std::string &a_strBuildName);
    void CopyCsvFiles(const std::string &a_strPath);
    void CreateSysconFile(const std::string &a_strDir, const std::string &a_strDateTime);
    void OpenCsvFile(const std::string &a_strPath);
    void AddUnitTestsFromCsv(int a_iRow, const QStringList &a_RowText);
    template< class T > 
    const int CopyLogFiles(const T *a_ptrObject, const std::string &a_strToDir, const int a_iRow = 0, const int a_iStatus = 0);
    const std::string IntToStdString(const int a_iValue) const;    
    const int FindFiles(const std::string &a_strDirName, const std::string &a_strFileName);
    void CreateLogFileDir(const std::string &a_strDir);
    const std::string GetDateTime() const;
    const std::string GetSysconDir() const;
    const std::string GetKillTesterFileDir() const;
    const int CdDirectory(const std::string &a_strPath) const; 
    void EnableButtons() const;
    int SetTarget(const std::string &a_strTargetName);
    int SystemCall( const std::string &a_strCommand );

    void RaedSQARDSettings();
    bool CheckConnection();
    void UploadAllToSQARD();
    std::string GetProfilerLogPath(std::string path);
    void RunAllParser();
    void RunParser(std::string, std::string);
    int UploadToSQARD(std::string test_case_name, std::string status_str, std::string comment_str, std::string date_str, std::string username_str, std::string failure_reason);
    void LoadFromSQARD();
    int m_TestPassState; // 0 = Not Loaded; 1 = Test Pass is loaded; 2 = PUT Test Pass is loaded;
    bool m_OnlyNotRun;
    
    QAFMainWindow *m_ptrMainWindow;   
    
    QMenu *m_ptrFileMenu;
    QAction *m_ptrNewAction;
    QAction *m_ptrOpenAction;
    QAction *m_ptrSaveAction;
    QAction *m_ptrSaveAsAction;
    QAction *m_ptrExitAction;
    
    QMenu *m_ptrHelpMenu;
    QAction *m_ptrOnlineHelpAction;
    QAction *m_ptrAboutQAFAction;
    
    QMenu *m_ptrToolsMenu;
    QAction *m_ptrSetEnvCmdAction;
    QAction *m_ptrKillAllAction;
    QAction *m_ptrRestartTester;
    QAction *m_ptrEditTestTimeCSVAction;

    QMenu *m_ptrSQARDMenu;
    QAction *m_ptrLoadAction;
    QAction *m_ptrUploadAction;
    
    QAFChooseNewBuild *m_ptrNewBuild;
    QAFChooseTestPass *m_ptrTester;
    int m_iTabNum;
    int m_iIndex;
    int m_iYesToAllStatus;

    std::string mysql_host;
    std::string mysql_user;
    std::string mysql_password;
    std::string mysql_db;
    std::string mysql_url;

    friend class QAFChooseTestPass;
};
#endif // _QAF_MENU_




