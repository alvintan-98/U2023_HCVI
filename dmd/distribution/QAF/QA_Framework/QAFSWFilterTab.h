#ifndef _QAF_SW_FILTER_TAB_
#define _QAF_SW_FILTER_TAB_

#include <QMainWindow>
#include "QAFMainWindow.h"

class QAction;
class QAFMainWindow;
class QComboBox;

class  QAFSWFilterTab : public QWidget
{
    Q_OBJECT
public:
    QAFSWFilterTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    
    virtual ~QAFSWFilterTab() {;}

private:
    void CreateWidgets();
    QAFMainWindow *m_ptrMainWindow;   
    QComboBox* m_ptrSWFilter;
};

#endif // _QAF_SW_FILTER_TAB_

