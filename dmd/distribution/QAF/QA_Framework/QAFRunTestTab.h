#ifndef _QAF_RUN_TEST_TAB_
#define _QAF_RUN_TEST_TAB_
#include <QMainWindow>
#include <QTabWidget>
#include <QMessageBox>
#include <QBasicTimer>
#include <vector>
#include "QAFMainWindow.h"
#include "QAFCheckBox.h"
#include "QAFPushButton.h"
#include "QAFCommandLine.h"
#include "QAFThread.h"
#include "QAFTestTimeVerify.h"

class QAction;
class QAFMainWindow;
class QAFCheckBox;
class QAFPushButton;
class QSpinBox;
class QBasicTimer;
class QAFCommandLine;

class QAFThread; 
    
struct TestCases {
	std::string m_strTestCases;
	std::string m_strRootPath;
	bool operator==(TestCases t1)
	{
		return (m_strRootPath + m_strTestCases == t1.m_strRootPath + t1.m_strTestCases);
	};
};


class QAFRunTestTab : public QWidget
{
    Q_OBJECT
public:
    QAFRunTestTab(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFRunTestTab();// {;}
    //bool isAllSelected () const ;
    //QAFCheckBox* GetAllSelectedCheckBox () const {return m_ptrSelectAll; }// Chanhge name
    QAFCheckBox *GetSelectAllChBox() const       { return m_ptrSelectAll;}
    QAFPushButton *GetCleanGridButton() const    { return m_ptrClean;}
    QAFMainWindow *GetQAFMainWindow() const      { return m_ptrMainWindow; }
    QAFPushButton *GetRunTestsButton() const     { return m_ptrRunTests; }
    QAFPushButton *GetHoldButton() const         { return m_ptrHold; }
    const std::string GetRunTestKey() const      { return m_strRunTestSimModeKey + m_strRunTestKey + m_strRunTestVerboseKey; } 
    QBasicTimer GetTimer() const                 { return m_Timer; }
    QAFCheckBox *GetmCleanTests() const          { return m_ptrCleanTests; }
    QAFCheckBox *GetSortLoadBoard() const       { return m_ptrSortLoadBoard; }
    QAFTestTimeVerify *GetPutTimeVerify() const  { return m_ptrPutTimeVerify; }
    QAFCheckBox* GetSimMode() const              { return m_ptrSimMode; } 
    
    bool IsReRunPendingsOnlyChecked();
    bool IsReRunFailsOnlyChecked();
    bool IsNeedToRun(int a_iCurrentRow);
    bool isStartTest();
    bool isPutKeyChecked();
    void OnFilterTestsButtonClicked(bool with_SQARD = false);
    
    void SetButtonTextState(QAFPushButton* a_ptrButton, const QString &a_strText, bool a_bIsChecked = false);
    void StartTimer(int a_iMsec);
    void SetTabsEnable(bool a_bEnable = true);
    void SetEnvVars(const std::string &a_strTargetName);
     
    int LoadBoardMessage(const std::string &a_strMessage);
    void UpdateFixtures();
    
    bool m_boolStopTests;
    QAFMainWindow *m_ptrMainWindow;
    std::vector<TestCases> m_vecTestCases;
    QAFThread *m_ptrThread;
    QAFCheckBox* m_ptrAdd;

protected :
    virtual void timerEvent(QTimerEvent *event); 
   
private slots:
    void OnFilterTestsButtonClicked_slot();
    /*virtual*/ void OnEnableRunCount();
    /*virtual*/ void OnEnablePUTCount();
    /*virtual*/ void OnStateChangedVerbose();
    /*virtual*/ void OnSortLoadBoardStateChanged();
    /*virtual*/ void OnRunTestsButtonClicked();
    /*virtual*/ void OnCleanGridButtonClicked();
    /*virtual*/ void OnSelectAll();
    /*virtual*/ void OnValueChangedRCount();
    /*virtual*/ void OnRunSimModeCBoxSateChanged();
    /*virtual*/ void OnThreadMessageBox(const QString&);
    /*virtual*/ void OnShowCriteriaButtonClicked();
    /*virtual*/ void OnFilterInvalidTestsButtonClicked();
    /*virtual*/ void OnHoldButtonClicked();
    
private:
    void CreateWidgets();
    virtual void CreateEvents();
    int AddNewTestCesesOrNo();
    
    
    QSpinBox*  m_ptrRCount;
    
    QAFCheckBox* m_ptrSimMode;
    QAFCheckBox* m_ptrVerbose;
    QAFCheckBox* m_ptrPUT;
    QAFCheckBox* m_ptrRUNS;
    QAFCheckBox* m_ptrSelectAll;
    QAFCheckBox* m_ptrCleanTests; 
    QAFCheckBox* m_ptrFailOnly;
    QAFCheckBox* m_ptrPendingOnly;
    QAFCheckBox* m_ptrSortLoadBoard;
    
    QAFPushButton* m_ptrFilterTests;
    QAFPushButton* m_ptrClean;
    QAFPushButton* m_ptrRunTests;
    QAFPushButton* m_ptrShowCriteria;
    QAFPushButton* m_ptrFilterInvalidTests;
    QAFPushButton* m_ptrHold;
    
    std::string m_strRunTestKey;
    std::string m_strRunTestSimModeKey;
    std::string m_strRunTestVerboseKey;
    std::string m_strRunCount;   
    QBasicTimer m_Timer;
    QAFCommandLine *m_ptrCmd;
    QAFTestTimeVerify *m_ptrPutTimeVerify;
 };
 
#endif // _QAF_RUN_TEST_TAB_



