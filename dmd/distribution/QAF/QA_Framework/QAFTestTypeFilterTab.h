#ifndef _QAF_TEST_TYPE_FILTER_TAB_
#define _QAF_TEST_TYPE_FILTER_TAB_
#include <QMainWindow>
//#include <QTabWidget>
#include "QAFMainWindow.h"
#include "QAFCheckBox.h"

class QAction;
class QAFMainWindow;
class QAFCheckBox;

class  QAFTestTypeFilterTab : public QWidget
{
    Q_OBJECT
public:
    QAFTestTypeFilterTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFTestTypeFilterTab() {;}
    
    bool IsFunctinalTestChecked () const; 
    bool IsRegressionTestChecked () const; 
    bool IsPerformanceTestChecked () const;

private slots:
    /*virtual*/ void OnCheckBoxFunctionalStateChanged();
    /*virtual*/ void OnCheckBoxRegressionStateChanged();
    /*virtual*/ void OnCheckBoxPerformanceStateChanged();  
    
private:
    void CreateWidgets();
    virtual void CreateEvents();
    
    QAFMainWindow *m_ptrMainWindow;   
    
    QAFCheckBox* m_ptrFunctional;
    QAFCheckBox* m_ptrRegression;
    QAFCheckBox* m_ptrPerformance;
};

#endif // _QAF_TEST_TYPE_FILTER_TAB_

