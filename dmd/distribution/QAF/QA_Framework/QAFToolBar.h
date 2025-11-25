#ifndef _QAF_TOOL_BAR_
#define _QAF_TOOL_BAR_
#include <QMainWindow>
#include <QToolBar>

#include "QAFMenu.h"

class QAction;
class QAFMainWindow;
class QAFMenu;

class QAFToolBar : public QToolBar
{
    Q_OBJECT
public:
    QAFToolBar(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    QAFToolBar(const QString & title, QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFToolBar() {;}
    void AddActions(QAFMainWindow *a_ptr, QToolBar *a_ptrToolBar, QAction *a_ptrAction, const QString &a_strText);
private:
    void CreateActions();
    void CreateToolBars();
    
    QAFMenu* m_ptrMenu;
    QList<QAction*> m_ptrFileActions;
    QList<QAction*> m_ptrToolsActions;
    QList<QAction*> m_ptrHelpActions;
    
    QToolBar *m_ptrFileToolBar;
    QToolBar *m_ptrToolsToolBar;
    QToolBar *m_ptrHelpToolBar;
    
    QAFMainWindow *m_ptrMainWindow;
};




#endif  //_QAF_TOOL_BAR_

