#include <QtGui>
#include "QAFMainWindow.h"
#include "QAFToolBar.h"

QAFToolBar::QAFToolBar(QWidget *parent, QAFMainWindow *a_ptr) : QToolBar(parent)
{
    m_ptrMainWindow = a_ptr;   
    CreateActions();
    CreateToolBars();
   //AddActions(a_ptr, m_ptrFileToolBar, m_ptrFileAction, tr("AAAAA"));
   //AddActions(a_ptr, m_ptrFileToolBar, m_ptrFileAction, tr("BBBB"));

}
void QAFToolBar::
CreateActions()
{
    // m_ptrFileActions =  m_ptrMainWindow->m_ptrMenu->m_ptrFileMenu->actions();   
    m_ptrFileActions =  m_ptrMainWindow->GetQAFMenu()->GetFileMenuActions();	
    m_ptrToolsActions = m_ptrMainWindow->GetQAFMenu()->GetToolsMenuActions();	
    m_ptrHelpActions =  m_ptrMainWindow->GetQAFMenu()->GetHelpMenuActions();	
}
void QAFToolBar::
CreateToolBars()
{
    typedef QList<QAction*>::iterator QLI;
    m_ptrFileToolBar = m_ptrMainWindow->addToolBar(tr("File"));
    for (QLI li = m_ptrFileActions.begin(); li != m_ptrFileActions.end(); ++li) {
        m_ptrFileToolBar->addAction(*li);
    }
    m_ptrToolsToolBar = m_ptrMainWindow->addToolBar(tr("Tools"));
    for (QLI li = m_ptrToolsActions.begin(); li != m_ptrToolsActions.end(); ++li) {
        m_ptrToolsToolBar->addAction(*li);
    }
    m_ptrHelpToolBar = m_ptrMainWindow->addToolBar(tr("Help"));
    for (QLI li = m_ptrHelpActions.begin(); li != m_ptrHelpActions.end(); ++li) {
        m_ptrHelpToolBar->addAction(*li);
    }
}
//QAFToolBar::QAFToolBar(const QString & title, QWidget *parent, QAFMainWindow *a_ptr) : QToolBar(title, parent)
//{
//    m_ptrFileToolBar = a_ptr->addToolBar(tr("File"));
//    m_ptrToolsToolBar = a_ptr->addToolBar(tr("Tools"));
//    m_ptrHelpToolBar = a_ptr->addToolBar(tr("Help"));
//}
//void QAFToolBar::AddActions(QAFMainWindow *a_ptr, QToolBar *a_ptrToolBar, QAction *a_ptrAction, const QString &a_strText)
//{
//   a_ptrAction = new QAction(a_ptr);
//   a_ptrAction->setText(a_strText);
//   m_ptrFileToolBar->addAction(a_ptrAction);
//}
//
