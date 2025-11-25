#ifndef _QAF_TAB_WIDGET_
#define _QAF_TAB_WIDGET_
#include <QMainWindow>
#include <QTabWidget>
#include "QAFRunTestTab.h"
#include "QAFTesterFilterTab.h"
#include "QAFTestModeFilterTab.h"
#include "QAFTestTypeFilterTab.h"
#include "QAFTestProgramFilterTab.h"
#include "QAFTestFixtureFilterTab.h"
#include "QAFSWFilterTab.h"
#include "QAFOutputTab.h"
#include "QAFLogOutputTab.h"
#include "QAFReadMeOutputTab.h"
#include "QAFTable.h"

class QAction;
class QAFMainWindow;
class QAFTable;
class QTabWidget;
class QAFLogOutputTab;
class QAFOutputTab;
class QAFReadMeOutputTab;
class QAFRunTestTab;
class QAFTesterFilterTab;
class QAFTestTypeFilterTab;
class QAFTestModeFilterTab;
class QAFTestFixtureFilterTab;
class QAFTestProgramFilterTab;
class QAFSWFilterTab;

class QAFTabWidget : public QTabWidget
{
    Q_OBJECT
public : 
    QAFTabWidget(QWidget *parent = 0, QAFMainWindow *a_ptr = 0, int  a_iTab = 0);
    virtual ~QAFTabWidget();// {;}
    QAFLogOutputTab *GetLogFileOutputTab() const                 { return m_ptrLogFileOutputTab; }
    QAFReadMeOutputTab *GetReadMeOutputTab() const               { return m_ptrReadMeOutputTab; }
    QAFOutputTab *GetCmdEditorTab() const                        { return m_ptrCmdEditorTab; }
    QAFRunTestTab *GetRunTestTab() const                         { return m_ptrRunTestTab; }
    QAFTesterFilterTab *GetTesterFiltertab() const               { return m_ptrTesterFilterTab; }
    QAFTestTypeFilterTab *GetTestTypeFilterTab() const           { return m_ptrTestTypeFilterTab; }
    QAFTestModeFilterTab *GetTestModeFilterTab() const           { return m_ptrTestModeFilterTab; }
    QAFTestProgramFilterTab *GetTestProgramFilterTab() const     { return m_ptrTestProgramFilterTab; }
    QAFTestFixtureFilterTab *GetTestFixtureFilterTab() const     { return m_ptrTestFixtureFilterTab; }
    //QAFTable *GetTableTab() const                                { return m_ptrTableTab; }
    QAFTable *GetTableTab() const                                { return (QAFTable*)currentWidget(); }
    QAFSWFilterTab *GetSWFiltertab() const                       { return m_ptrSWFilterTab; }
//     std::string GetrTrilliumDir() const                          { return  m_strTrilliumDir; }
    
//     void SetTrilliumDir(const std::string &a_strTrilliumDir);
    
     //void AddTab (QAFTable a_table, QString &a_str);
    QAFRunTestTab *m_ptrRunTestTab; 
   
private slots:
    void OnCurrentTableTabChanged();
    void OnCloseTab(int a_iIndex);
private: 
     
     virtual void CreateEvents();
   
    QAFMainWindow *m_ptrMainWindow;
    
    QAFTesterFilterTab  *m_ptrTesterFilterTab;	
    QAFTestTypeFilterTab  *m_ptrTestTypeFilterTab;	
    QAFTestModeFilterTab  *m_ptrTestModeFilterTab;	
    QAFTestProgramFilterTab  *m_ptrTestProgramFilterTab;
    QAFTestFixtureFilterTab  *m_ptrTestFixtureFilterTab;
    QAFSWFilterTab  *m_ptrSWFilterTab;	
    QAFOutputTab  *m_ptrCmdEditorTab;
    QAFLogOutputTab *m_ptrLogFileOutputTab;
    QAFReadMeOutputTab *m_ptrReadMeOutputTab;
    QAFTable *m_ptrTableTab;
    int m_iTab;
    //     std::string m_strTrilliumDir;
};

#endif   //_QAF_TAB_WIDGET_


