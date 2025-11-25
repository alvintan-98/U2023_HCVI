#include <fstream>
#include <QtGui>
#include "QAFReadMeOutputTab.h"

QAFReadMeOutputTab::
QAFReadMeOutputTab(QWidget *parent, QAFMainWindow *a_ptr) : QWidget(parent)
{
               
    m_ptrMainWindow = a_ptr;
    CreateWidgets();
//     m_ptrReadMeOutputTEdit->moveCursor(QTextCursor::Start);

}
void QAFReadMeOutputTab::
CreateWidgets()
{
    
   m_ptrReadMeOutputTEdit = new QAFTextEdit(this, m_ptrMainWindow);
   m_ptrReadMeOutputTEdit->setReadOnly(true);
   QHBoxLayout *hl = new QHBoxLayout();
   hl->addWidget(m_ptrReadMeOutputTEdit);
   setLayout(hl);

}

void QAFReadMeOutputTab::
OpenReadMeFile(const std::string &a_strReadMePath) 
{
    std::ifstream logFile(a_strReadMePath.c_str());
    std::string line;

    m_ptrReadMeOutputTEdit->clear();
    m_ptrReadMeOutputTEdit->append(tr("-------------- " ) + a_strReadMePath.c_str() + tr("--------------------------------")); 
    
    if ( logFile) {
        while ( std::getline(logFile, line, '\n') ) {
        m_ptrReadMeOutputTEdit->append(tr(line.c_str()));
        }
    }
    else{
        m_ptrReadMeOutputTEdit->append("No Such file !!!");
    }
    m_ptrReadMeOutputTEdit->moveCursor(QTextCursor::Start);

}
