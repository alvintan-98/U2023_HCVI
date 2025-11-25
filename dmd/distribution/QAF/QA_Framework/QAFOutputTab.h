#ifndef _QAF_OUTPUT_TAB_
#define _QAF_OUTPUT_TAB_

#include <QMainWindow>
#include "qtermwidget.h"
#include "QAFMainWindow.h"
#include "QAFTextEdit.h"

class QAction;
class QAFMainWindow;
class QAFTextEdit;
class QTermWidget;

class QAFOutputTab : public QWidget
{
    Q_OBJECT
public:
    QAFOutputTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);

    virtual ~QAFOutputTab();// {;}

private:
    void CreateWidgets();
    QAFMainWindow *m_ptrMainWindow;
    QAFTextEdit *m_ptrOutputTEdit;
    QTermWidget *m_ptrConsole;   
};

#endif // _QAF_OUTPUT_TAB_
