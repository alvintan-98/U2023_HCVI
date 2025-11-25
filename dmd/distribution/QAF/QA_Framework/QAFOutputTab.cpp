#include <QtGui>
#include "QAFOutputTab.h"

QAFOutputTab::
QAFOutputTab(QWidget *parent, QAFMainWindow *a_ptr) : QWidget(parent)
{
               
    m_ptrMainWindow = a_ptr;
    CreateWidgets();

}

QAFOutputTab::~QAFOutputTab()
{
    delete m_ptrConsole;
}

void QAFOutputTab::
CreateWidgets()
{
    
   if (false)
   {
        m_ptrOutputTEdit = new QAFTextEdit();
        QHBoxLayout *hl = new QHBoxLayout();
        hl->addWidget(m_ptrOutputTEdit);
        setLayout(hl);
    }
    else
    {
        m_ptrConsole = new QTermWidget(1, this);
        m_ptrConsole->setColorScheme(COLOR_SCHEME_GREEN_ON_BLACK);
        m_ptrConsole->setScrollBarPosition(QTermWidget::ScrollBarRight);
        
        QHBoxLayout *hl = new QHBoxLayout();
        hl->addWidget(m_ptrConsole);
        setLayout(hl);
    }

    
}
