#ifndef _QAF_TEST_PROGRAM_FILTER_TAB_
#define _QAF_TEST_PROGRAM_FILTER_TAB_

#include <QMainWindow>
#include "QAFMainWindow.h"
#include "QAFCheckBox.h"


class QAction;
class QAFMainWindow;
class QAFCheckBox;
class QSpinBox;
class  QAFTestProgramFilterTab : public QWidget
{
    Q_OBJECT
public:
    QAFTestProgramFilterTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFTestProgramFilterTab() {;}
    
//     bool IsDmdExeChecked () const;
//     bool IsDscChecked() const ;

private slots:
    /*virtual*/ void OnCheckBoxHUTstateChanged();
    /*virtual*/ void OnCheckBoxAUTstateChanged();
    /*virtual*/ void OnCheckBoxFUTstateChanged();
    /*virtual*/ void OnCheckBoxDUTstateChanged();
    /*virtual*/ void OnCheckBoxPUTstateChanged();
    /*virtual*/ void OnCheckBoxVUTstateChanged();
    /*virtual*/ void OnCheckBoxGUTstateChanged();
    
    /*virtual*/ void OnCheckBoxDmdExeStateChanged();
    /*virtual*/ void OnCheckBoxDscStateChanged();
    /*virtual*/ void OnCheckBoxApgcStateChanged();
    /*virtual*/ void OnCheckBoxLinkStateChanged();
    /*virtual*/ void OnCheckBoxScriptStateChanged();
    
private:
    void CreateWidgets();
    virtual void CreateEvents();
    
    QAFMainWindow *m_ptrMainWindow;   
    QAFCheckBox* m_ptrDmdExe;
    QAFCheckBox* m_ptrDsc;
    QAFCheckBox* m_ptrApgc;
    QAFCheckBox* m_ptrLink;
    QAFCheckBox* m_ptrScript;
    QAFCheckBox* m_ptrHUT;
    QAFCheckBox* m_ptrAUT;
    QAFCheckBox* m_ptrVUT;
    QAFCheckBox* m_ptrPUT;
    QAFCheckBox* m_ptrDUT;
    QAFCheckBox* m_ptrFUT;    
    QAFCheckBox* m_ptrGUT; 
    
};

#endif // _QAF_TEST_PROGRAM_FILTER_TAB_


