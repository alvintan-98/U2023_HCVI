#include <QtGui>
#include "QAFTestTypeFilterTab.h"

QAFTestTypeFilterTab::
QAFTestTypeFilterTab(QWidget *parent, QAFMainWindow *a_ptr) : QWidget(parent)
{
    m_ptrMainWindow = a_ptr;
    CreateWidgets();
    CreateEvents();
            
    m_ptrMainWindow->GetGUIOptions()->SetTestTypeOptions(1, "1");
    m_ptrMainWindow->GetGUIOptions()->SetTestTypeOptions(2, "2");
    m_ptrMainWindow->GetGUIOptions()->SetTestTypeOptions(3, "4");
}
void QAFTestTypeFilterTab::
CreateWidgets()
{
    
    m_ptrFunctional = new QAFCheckBox(tr("Functional"), tr("Run Functional Tests"), 0);
    m_ptrFunctional->setChecked(true);
    
    m_ptrRegression = new QAFCheckBox(tr("Regression"), tr("Run Regression Tests"), 0);
    m_ptrRegression->setChecked(true);
    
    m_ptrPerformance = new QAFCheckBox(tr("Performance"), tr("Run Performance Tests"), 0);
    m_ptrPerformance->setChecked(true);
    
    QHBoxLayout* test_type_filter_layout = new QHBoxLayout;
    test_type_filter_layout->addWidget(m_ptrFunctional);
    test_type_filter_layout->addWidget(m_ptrRegression);
    test_type_filter_layout->addWidget(m_ptrPerformance);
    test_type_filter_layout->addStretch();
    
    setLayout(test_type_filter_layout);
}

void QAFTestTypeFilterTab::
CreateEvents()
{
        //   --- Events -- 
    connect (m_ptrFunctional, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxFunctionalStateChanged()));       // Functional Check Box State Changed
    connect (m_ptrRegression, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxRegressionStateChanged()));       // Regression Check Box State Changed
    connect (m_ptrPerformance, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxPerformanceStateChanged()));      // Performance Check Box State Changed
}

void QAFTestTypeFilterTab::
OnCheckBoxFunctionalStateChanged()
{
    if (m_ptrFunctional->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetTestTypeOptions(1, "1");
    }
    else{
        m_ptrMainWindow->GetGUIOptions()->SetTestTypeOptions(1, "0");    
    }
}

void QAFTestTypeFilterTab::
OnCheckBoxRegressionStateChanged()
{
    if (m_ptrRegression->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetTestTypeOptions(2, "2");
    }
    else{
        m_ptrMainWindow->GetGUIOptions()->SetTestTypeOptions(2, "0");    
    }
}

void QAFTestTypeFilterTab::
OnCheckBoxPerformanceStateChanged()
{
    if (m_ptrPerformance->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetTestTypeOptions(3, "4");
    }
    else{
        m_ptrMainWindow->GetGUIOptions()->SetTestTypeOptions(3, "0");    
    }
}
    
bool QAFTestTypeFilterTab::IsFunctinalTestChecked () const
{
    return m_ptrFunctional->isChecked(); 
}
bool QAFTestTypeFilterTab::IsRegressionTestChecked () const
{
    return m_ptrRegression->isChecked();
}
bool QAFTestTypeFilterTab::IsPerformanceTestChecked () const
{
    return m_ptrPerformance->isChecked();
}
