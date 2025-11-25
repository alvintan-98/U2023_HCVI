#ifndef _QAF_LOGOUTPUT_TAB_
#define _QAF_LOGOUTPUT_TAB_

#include <QMainWindow>
#include "QAFMainWindow.h"
#include "QAFTextEdit.h"

class QAction;
class QAFMainWindow;
class QAFTextEdit;
class QAFLogOutputTab : public QWidget
{
    Q_OBJECT
public:
    QAFLogOutputTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFLogOutputTab() {;}
    void AppendToLogOutput(const std::string &str = "");
    void OpenLogFile(const std::string &a_strLogPath);

private:
    void CreateWidgets();
    
    QAFMainWindow *m_ptrMainWindow;
    QAFTextEdit *m_ptrLogOutputTEdit;
       
};

#endif // _QAF_LOGOUTPUT_TAB_
