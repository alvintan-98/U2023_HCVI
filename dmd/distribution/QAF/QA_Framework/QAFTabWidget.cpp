#include <QtGui>
#include "QAFTabWidget.h"
#include "QAFMainWindow.h"

QAFTabWidget::QAFTabWidget(QWidget *parent, QAFMainWindow *a_ptr,  int a_iTab)
                                                                        : QTabWidget(parent),
                                                                          m_ptrMainWindow(a_ptr),
                                                                          m_iTab(a_iTab)
                                                                    
{

    if (a_iTab == 0) {

       m_ptrRunTestTab = new QAFRunTestTab(this, m_ptrMainWindow);
       addTab(m_ptrRunTestTab, tr("Run Test"));
       
       m_ptrTesterFilterTab = new QAFTesterFilterTab(this, m_ptrMainWindow);
       addTab(m_ptrTesterFilterTab, tr("Tester Filter"));
       
       m_ptrTestTypeFilterTab = new QAFTestTypeFilterTab(this, m_ptrMainWindow);
       addTab(m_ptrTestTypeFilterTab, tr("Type Filter"));
       
       m_ptrTestModeFilterTab = new QAFTestModeFilterTab(this, m_ptrMainWindow);
       addTab(m_ptrTestModeFilterTab, tr("Mode Filter"));
       
       m_ptrTestProgramFilterTab = new QAFTestProgramFilterTab(this, m_ptrMainWindow);
       addTab(m_ptrTestProgramFilterTab, tr("Program Filter"));
       
       m_ptrTestFixtureFilterTab = new QAFTestFixtureFilterTab(this, m_ptrMainWindow);
       addTab(m_ptrTestFixtureFilterTab, tr("Fixture Filter"));
       
       m_ptrSWFilterTab = new QAFSWFilterTab(this, m_ptrMainWindow);	
       addTab(m_ptrSWFilterTab, tr("SW Filter"));
     }
     else if ( a_iTab == 1 ) {        // 1
        m_ptrTableTab = new QAFTable(this, m_ptrMainWindow);
        m_ptrTableTab->SetTrilliumDir(m_ptrMainWindow->GetFilePathText());
        //AddTab(m_ptrTableTab, tr(getenv("TARGET_NAME")));
        addTab(m_ptrTableTab, tr(getenv("TARGET_NAME")));
        //setCurrentIndex(currentChanged());
        setTabsClosable(true);
     }
     else if (a_iTab == 2)
     {
       setTabPosition(QTabWidget::South);
       
       m_ptrCmdEditorTab = new QAFOutputTab(this, m_ptrMainWindow);
       addTab(m_ptrCmdEditorTab, tr("Cmd Editor"));
       
       m_ptrLogFileOutputTab = new QAFLogOutputTab(this, m_ptrMainWindow);
       addTab(m_ptrLogFileOutputTab, tr("Log Output"));
       
       m_ptrReadMeOutputTab = new QAFReadMeOutputTab(this, m_ptrMainWindow);
       addTab(m_ptrReadMeOutputTab, tr("README.txt"));
     }
    //m_ptrMainWindow->setCentralWidget(this);
        CreateEvents();
}

QAFTabWidget::~QAFTabWidget()
{
    ; //delete m_ptrBuilName;
}

void QAFTabWidget::CreateEvents()
{
    connect(this, SIGNAL(currentChanged(int)), this, SLOT(OnCurrentTableTabChanged()) );
    connect(this, SIGNAL(tabCloseRequested(int)), this, SLOT(OnCloseTab(int)) );
}

void QAFTabWidget::
OnCloseTab(int a_iIndex)
{
//     std::cout << a_iIndex << std::endl;
    if (0 == a_iIndex || !isTabEnabled( a_iIndex - 1) ) {
        return;
    }
    
//     if (0 != a_iIndex) {
    removeTab(a_iIndex);
//     }
}

void QAFTabWidget::
OnCurrentTableTabChanged()
{
        if( m_iTab == 1) { 
            m_ptrMainWindow->SetCurrentFilePath(((QAFTable*)currentWidget())->GetrTrilliumDir());
//             std::cout << "Current Path = " << ((QAFTable*)currentWidget())->GetrTrilliumDir() << std::endl;
            if ( chdir(((QAFTable*)currentWidget())->GetrTrilliumDir().c_str()) )
            {
                QMessageBox msgBoxError;
                std::string errMessage = "ERROR: Failed to change to directory containing Test Cases to run:    " + ((QAFTable*)currentWidget())->GetrTrilliumDir();
                msgBoxError.setIcon(QMessageBox::Critical);
                msgBoxError.setText( errMessage.c_str() );
                msgBoxError.exec();
            }
            
            if ( (((QAFTable*)currentWidget())->rowCount() != 0) ) {
                m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetSelectAllChBox()->setEnabled(true);
                m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetCleanGridButton()->setEnabled(true);
                m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetRunTestsButton()->setEnabled(true);
            }
            else {
                m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetSelectAllChBox()->setEnabled(false);
                m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetSelectAllChBox()->setChecked(false);
                m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetCleanGridButton()->setEnabled(false);
                m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetRunTestsButton()->setEnabled(false);
            }
        } 

}

