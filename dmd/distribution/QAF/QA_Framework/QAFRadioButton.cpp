#include <QtGui>
#include "QAFMainWindow.h"
#include "QAFRadioButton.h"


QAFRadioButton::
QAFRadioButton(QWidget *parent, QAFMainWindow *a_ptr) :
                                                    QRadioButton(parent),
                                                    m_ptrMainWindow(a_ptr),
                                                    m_strName(tr("")),
                                                    m_strTagIndex("0")
{
    CreateWidgets();
}

QAFRadioButton::
QAFRadioButton(const  QString &a_strName, const std::string &a_strIndex, QWidget *parent, QAFMainWindow *a_ptr) : 
                                                                                                QRadioButton(parent),
                                                                                                m_ptrMainWindow(a_ptr),
                                                                                                m_strName(a_strName),
                                                                                                m_strTagIndex(a_strIndex)
{
    CreateWidgets();
    CreateEvents();
}

void QAFRadioButton::
CreateWidgets()
{
    setText(m_strName);
    setCheckable(true);
    setChecked(false);  
}

void QAFRadioButton::
CreateEvents()
{
    connect (this, SIGNAL(clicked(bool )), this, SLOT(OnRButtonClicked()));
}

void QAFRadioButton::
SetTagIndex(const std::string &a_strIndex)
{
    m_strTagIndex = a_strIndex;
}

void QAFRadioButton::
OnRButtonClicked()
{
 //   std::cout << text().toStdString() << "  " << m_strName.toStdString() << "  " << m_strTagIndex << std::endl;
    
    m_ptrMainWindow->GetGUIOptions()->SetFixtureTypeOptions(m_strTagIndex);
    
/*    if (m_ptrDoubleOddEven->isChecked()) {
        for (int i = 1; i <= 14; ++i) {
            
        }
        m_ptrMainWindow->GetGUIOptions()->SetFixtureTypeOptions(2, "2");
    }*/
}








