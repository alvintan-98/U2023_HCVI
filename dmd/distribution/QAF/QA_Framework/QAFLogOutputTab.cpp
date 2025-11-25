#include <fstream>
#include <QtGui>
#include "QAFLogOutputTab.h"

QAFLogOutputTab::
QAFLogOutputTab(QWidget *parent, QAFMainWindow *a_ptr) : QWidget(parent)
{
               
    m_ptrMainWindow = a_ptr;
    CreateWidgets();

}
void QAFLogOutputTab::
CreateWidgets()
{
    
   m_ptrLogOutputTEdit = new QAFTextEdit(this, m_ptrMainWindow);
   m_ptrLogOutputTEdit->setReadOnly(true);
   QHBoxLayout *hl = new QHBoxLayout();
   hl->addWidget(m_ptrLogOutputTEdit);
   setLayout(hl);

}

void QAFLogOutputTab::
AppendToLogOutput (const std::string& str)
{
    m_ptrLogOutputTEdit->append(tr(str.c_str()));
}

void QAFLogOutputTab::OpenLogFile(const std::string &a_strLogPath) 
{
    std::ifstream logFile(a_strLogPath.c_str());
    std::string line;

    m_ptrLogOutputTEdit->clear();
    m_ptrLogOutputTEdit->append(tr("-------------- " ) + a_strLogPath.c_str() + tr("--------------------------------")); 
    
    if ( logFile) {
        while ( std::getline(logFile, line, '\n') ) {
        m_ptrLogOutputTEdit->append(tr(line.c_str()));
        }
    }


}
