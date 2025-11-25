#ifndef _QAF_TEST_MODE_FILTER_TAB_
#define _QAF_TEST_MODE_FILTER_TAB_

#include <QMainWindow>
#include "QAFMainWindow.h"
#include "QAFCheckBox.h"
class QAction;
class QAFMainWindow;
class QAFCheckBox;

class  QAFTestModeFilterTab : public QWidget
{
    Q_OBJECT
public:
    QAFTestModeFilterTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFTestModeFilterTab() {;}
    
    bool IsOnlineModeChecked () const;
    bool IsOfflineModeChecked() const;
    
private slots:
    /*virtual*/ void OnCheckBoxOnlineModeStateChanged();
    /*virtual*/ void OnCheckBoxOfflineModeStateChanged();
    

private:
    void CreateWidgets();
    virtual void CreateEvents();
        
    QAFMainWindow *m_ptrMainWindow;   
    QAFCheckBox* m_ptrOnlineMode;
    QAFCheckBox* m_ptrOfflineMode;
    
};

#endif // _QAF_TEST_MODE_FILTER_TAB_

