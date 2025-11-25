#include <QtGui>
#include "QAFTesterFilterTab.h"

QAFTesterFilterTab::
QAFTesterFilterTab(QWidget *parent, QAFMainWindow *a_ptr) : QWidget(parent)
{
        m_ptrMainWindow = a_ptr;
	CreateWidgets();  
	CreateEvents();
}

void QAFTesterFilterTab::
CreateWidgets()
{
	
	m_ptrD10 = new QAFCheckBox(tr("D10"), tr("D10 Tests"), 0);
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(1, "1");
	m_ptrD10->setChecked(true);

	m_ptrXSeries = new QAFCheckBox(tr("X-Series"), tr("X-Series Tests"), 0);
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(2, "2");
	m_ptrXSeries->setChecked(true);

	m_ptrPhoenix = new QAFCheckBox(tr("Diamondx"), tr("Diamondx Tests"), 0);
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(4, "4");
	m_ptrPhoenix->setChecked(true);

	m_ptrSimulator = new QAFCheckBox(tr("Simulator"), tr("Simulator Tests"), 0);
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(8, "8");
	m_ptrSimulator->setChecked(true);

	QHBoxLayout* tester_filter_layout = new QHBoxLayout();
	tester_filter_layout->addWidget(m_ptrD10);
	tester_filter_layout->addWidget(m_ptrXSeries);
	tester_filter_layout->addWidget(m_ptrPhoenix);
	tester_filter_layout->addWidget(m_ptrSimulator);
	tester_filter_layout->addStretch();

	setLayout(tester_filter_layout);
}
void QAFTesterFilterTab::
CreateEvents()
{
	connect (m_ptrD10, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxD10StateChanged()));
	connect (m_ptrXSeries, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxXSeriesStateChanged()));
	connect (m_ptrPhoenix, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxPhoenixStateChanged()));
	connect (m_ptrSimulator, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxSimulatorStateChanged()));
}
void QAFTesterFilterTab:: 
OnCheckBoxD10StateChanged() 
{
    if (m_ptrD10->isChecked()) {
    
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(1, "1");
    }
    else{
    
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(1, "0");
    }
}
void QAFTesterFilterTab:: 
OnCheckBoxXSeriesStateChanged() 
{

    if (m_ptrXSeries->isChecked()) {
    
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(2, "2");
    }
    else{
    
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(2, "0");
    }
}
void QAFTesterFilterTab:: 
OnCheckBoxPhoenixStateChanged()
{
    if (m_ptrPhoenix->isChecked()) {
    
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(4, "4");
    }
    else{
    
        m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(4, "0");
    }
}

void QAFTesterFilterTab:: OnCheckBoxSimulatorStateChanged()
{
	if (m_ptrSimulator->isChecked()) {
		m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(8, "8");
	} else {
		m_ptrMainWindow->GetGUIOptions()->SetTesterTypeOptions(8, "0");
	}
}

