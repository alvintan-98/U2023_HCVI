#include <QtGui>
#include "QAFTestProgramFilterTab.h"

QAFTestProgramFilterTab::
QAFTestProgramFilterTab(QWidget *parent, QAFMainWindow *a_ptr) : QWidget(parent)
{

    m_ptrMainWindow = a_ptr;
    
    CreateWidgets();
    CreateEvents();
    
//     m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(0, "0");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(1, "1");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(2, "2");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(3, "4");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(4, "8");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(5, "16");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(6, "32");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(7, "64");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(8, "128");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(9, "256");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(10, "512");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(11, "1024");
    m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(12, "2048");
}

void QAFTestProgramFilterTab::
CreateWidgets()
{
                            
    m_ptrDmdExe = new QAFCheckBox(tr("dmdExe"), tr("run dmdexe tests"), 0);
    m_ptrDmdExe->setChecked(true);
    
    m_ptrDsc = new QAFCheckBox(tr("dsc"), tr("run dsc tests"), 0);
    m_ptrDsc->setChecked(true);
    
    m_ptrApgc = new QAFCheckBox(tr("apgc"), tr("run apgc tests"), 0);
    m_ptrApgc->setChecked(true);
    
    m_ptrLink = new QAFCheckBox(tr("Link"), tr("run link tests"), 0);
    m_ptrLink->setChecked(true);
                
    m_ptrScript = new QAFCheckBox(tr("Script"), tr("run script tests"), 0);
    m_ptrScript->setChecked(true);
                
    m_ptrHUT = new QAFCheckBox(tr("HUT"), tr("run hardware unit tests (.ut)"), 0);
    m_ptrHUT->setChecked(true);
                
    m_ptrAUT = new QAFCheckBox(tr("AUT"), tr("run application unit tests (.ut)"), 0);
    m_ptrAUT->setChecked(true);
    
    m_ptrFUT = new QAFCheckBox(tr("FUT"), tr("run application unit tests (.ut)"), 0);
    m_ptrFUT->setChecked(true);

    m_ptrDUT = new QAFCheckBox(tr("DUT"), tr("run application unit tests (.ut)"), 0);
    m_ptrDUT->setChecked(true);

    m_ptrPUT = new QAFCheckBox(tr("PUT"), tr("run application unit tests (.ut)"), 0);
    m_ptrPUT->setChecked(true);

    m_ptrVUT = new QAFCheckBox(tr("VUT"), tr("run application unit tests (.ut)"), 0);
    m_ptrVUT->setChecked(true);

    m_ptrGUT = new QAFCheckBox(tr("GUT"), tr("run application unit tests (.ut)"), 0);
    m_ptrGUT->setChecked(true);
    
// laying out test  program filters 
    QHBoxLayout* test_program_ptrfilter_layout = new QHBoxLayout();
    test_program_ptrfilter_layout->addWidget(m_ptrDmdExe);
    test_program_ptrfilter_layout->addWidget(m_ptrDsc);
    test_program_ptrfilter_layout->addWidget(m_ptrApgc);
    test_program_ptrfilter_layout->addWidget(m_ptrLink);
    test_program_ptrfilter_layout->addWidget(m_ptrScript);
    test_program_ptrfilter_layout->addWidget(m_ptrHUT);
    test_program_ptrfilter_layout->addWidget(m_ptrAUT);
    test_program_ptrfilter_layout->addWidget(m_ptrFUT);
    test_program_ptrfilter_layout->addWidget(m_ptrDUT);
    test_program_ptrfilter_layout->addWidget(m_ptrPUT);
    test_program_ptrfilter_layout->addWidget(m_ptrVUT);
    test_program_ptrfilter_layout->addWidget(m_ptrGUT);
    test_program_ptrfilter_layout->addStretch();
    
    setLayout(test_program_ptrfilter_layout);
}

void QAFTestProgramFilterTab::
CreateEvents()
{
    //   --- Events -- 
    connect (m_ptrHUT, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxHUTstateChanged()));        // HUT Check Box State Changed
    connect (m_ptrAUT, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxAUTstateChanged()));        // AUT Check Box State Changed
    connect (m_ptrFUT, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxFUTstateChanged()));        // HUT Check Box State Changed
    connect (m_ptrDUT, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxDUTstateChanged()));        // HUT Check Box State Changed
    connect (m_ptrPUT, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxPUTstateChanged()));        // HUT Check Box State Changed
    connect (m_ptrVUT, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxVUTstateChanged()));        // HUT Check Box State Changed
    connect (m_ptrGUT, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxGUTstateChanged()));        // GUT Check Box State Changed
    
    connect (m_ptrDmdExe, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxDmdExeStateChanged()));  // DmdExe Check Box State Changed
    connect (m_ptrDsc, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxDscStateChanged()));        // Dsc Check Box State Changed    
    connect (m_ptrApgc, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxApgcStateChanged()));      // Argc Check Box State Changed    
    connect (m_ptrLink, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxLinkStateChanged()));      // Link Check Box State Changed    
    connect (m_ptrScript, SIGNAL(stateChanged(int)), this, SLOT(OnCheckBoxScriptStateChanged()));  // Script Check Box State Changed    
  
}

void QAFTestProgramFilterTab::OnCheckBoxDmdExeStateChanged()
{
    if (m_ptrDmdExe->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(1, "1");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(1, "0");
    }
}

void QAFTestProgramFilterTab::OnCheckBoxDscStateChanged()
{
    if (m_ptrDsc->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(2, "2");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(2, "0");
    }
}

void QAFTestProgramFilterTab::OnCheckBoxApgcStateChanged()
{
    if (m_ptrApgc->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(3, "4");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(3, "0");
    }
}

void QAFTestProgramFilterTab::OnCheckBoxLinkStateChanged()
{
    if (m_ptrLink->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(4, "8");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(4, "0");
    }
}

void QAFTestProgramFilterTab::OnCheckBoxScriptStateChanged()
{
    if (m_ptrScript->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(5, "16");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(5, "0");
    }
}

void QAFTestProgramFilterTab::OnCheckBoxHUTstateChanged()
{
    if (m_ptrHUT->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(6, "32");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(6, "0");
    }
}

void QAFTestProgramFilterTab::OnCheckBoxAUTstateChanged()
{
    if (m_ptrAUT->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(7, "64");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(7, "0");
    }
}

void QAFTestProgramFilterTab::OnCheckBoxFUTstateChanged()
{
    if (m_ptrFUT->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(8, "128");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(8, "0");
    }

}

void QAFTestProgramFilterTab::OnCheckBoxDUTstateChanged()
{
    if (m_ptrDUT->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(9, "256");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(9, "0");
    }

}

void QAFTestProgramFilterTab::OnCheckBoxPUTstateChanged()
{
    if (m_ptrPUT->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(10, "512");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(10, "0");
    }

}

void QAFTestProgramFilterTab::OnCheckBoxVUTstateChanged()
{
    if (m_ptrVUT->isChecked()) {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(11, "1024");
    }
    else {
        m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(11, "0");
    }

}

void QAFTestProgramFilterTab::OnCheckBoxGUTstateChanged()
{
	if (m_ptrGUT->isChecked()) {
		m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(12, "2048");
	} else {
		m_ptrMainWindow->GetGUIOptions()->SetProgramTypeOptions(12, "0");
	}
}

// Filter Tests Tab slots




