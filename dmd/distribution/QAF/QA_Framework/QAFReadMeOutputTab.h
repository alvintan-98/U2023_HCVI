#ifndef _QAF_READMEOUTPUT_TAB_
#define _QAF_READMEOUTPUT_TAB_

#include <QMainWindow>
#include "QAFMainWindow.h"
#include "QAFTextEdit.h"

class QAction;
class QAFMainWindow;
class QAFTextEdit;
class QAFReadMeOutputTab : public QWidget
{
    Q_OBJECT
public:
    QAFReadMeOutputTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFReadMeOutputTab() {;}
    void OpenReadMeFile(const std::string &a_strReadMePath);

private:
    void CreateWidgets();
    
    QAFMainWindow *m_ptrMainWindow;
    QAFTextEdit *m_ptrReadMeOutputTEdit;
       
};

#endif // _QAF_READMEOUTPUT_TAB_
