#include <QtGui>
#include <QMainWindow>
#include "QAFMainWindow.h"
#include "QAFTestModeFilterTab.h"
//#include "QfcFileParser.h"

QAFTestModeFilterTab::
QAFTestModeFilterTab(QWidget *parent, QAFMainWindow *a_ptr) : QWidget(parent)
{
       
    m_ptrMainWindow = a_ptr;
    CreateWidgets();
    CreateEvents();
    
    m_ptrMainWindow->GetGUIOptions()->SetTesterModeOptions(1, "1");
    m_ptrMainWindow->GetGUIOptions()->SetTesterModeOptions(2, "2");    
}
void QAFTestModeFilterTab::
CreateWidgets()
{
    
    m_ptrOnlineMode = new QAFCheckBox(tr("Online"), tr("Run Online Tests"), 0);
    m_ptrOnlineMode->setChecked(true);
    
    m_ptrOfflineMode = new QAFCheckBox(tr("Offline"), tr("Run Offline Tests"), 0);
    m_ptrOfflineMode->setChecked(true);
    
    QHBoxLayout* test_mode_layout = new QHBoxLayout;
    test_mode_layout->addWidget(m_ptrOnlineMode);
    test_mode_layout->addWidget(m_ptrOfflineMode);
    test_mode_layout->addStretch();
    
    setLayout(test_mode_layout);
}

void QAFTestModeFilterTab::
CreateEvents()
{
    //   --- Events -- 
    connect (m_ptrOnlineMode, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxOnlineModeStateChanged()));       // OnlineMode Check Box State Changed
    connect (m_ptrOfflineMode, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxOfflineModeStateChanged()));     // OfflineMode Check Box State Changed
    
}

void QAFTestModeFilterTab::
OnCheckBoxOnlineModeStateChanged()
{
    if (m_ptrOnlineMode->isChecked()) {
    
        m_ptrMainWindow->GetGUIOptions()->SetTesterModeOptions(2, "2");
    }
    else{
    
        m_ptrMainWindow->GetGUIOptions()->SetTesterModeOptions(2, "0");
    }
}

void QAFTestModeFilterTab::
OnCheckBoxOfflineModeStateChanged()
{
    if (m_ptrOfflineMode->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetTesterModeOptions(1, "1");
    }
    else{
        m_ptrMainWindow->GetGUIOptions()->SetTesterModeOptions(1, "0");
    }
}

bool QAFTestModeFilterTab::
IsOnlineModeChecked () const
{
    return m_ptrOnlineMode->isChecked();
}
bool QAFTestModeFilterTab::
IsOfflineModeChecked() const
{
    return m_ptrOfflineMode->isChecked();
}



