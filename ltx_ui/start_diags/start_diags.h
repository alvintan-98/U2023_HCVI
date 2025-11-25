#ifndef START_DIAGS_H
#define START_DIAGS_H

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include <evxa/StateNotification.hxx>

#define CHECK_REV_NONE            0
#define CHECK_REV_RESTART_TESTER  1
#define CHECK_REV_EXIT            2
//---- Tester objects structure ------------------------------
class StartDiagsStateNotification : public StateNotification
{
public:
  StartDiagsStateNotification(const TestheadConnection &thc):StateNotification(thc) {}
  void testerReady(void);
  void testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char *msg_txt);
 
};

class TesterObjectsStruct 
{
public:
  TesterConnection *Tester;
  TestheadConnection *cxnPtr;
  ProgramControl *Program;
  StartDiagsStateNotification *statePtr;
  TesterObjectsStruct();
  ~TesterObjectsStruct();
  int createTesterObjects(char *testerName);
  void deleteTesterObjects();
};

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma interface "start_diagsApp.h"
#endif

class start_diagsDialog;

class start_diagsApp: public wxApp
{    
    DECLARE_CLASS( start_diagsApp )
    DECLARE_EVENT_TABLE()

public:
    start_diagsApp();
    virtual ~start_diagsApp();
    virtual bool OnInit();
    virtual int OnExit();
    void PostMessage(const char* szMsg);
    void SetEnableAbortBtn(bool bState);
    void SetGaugePosition(int iPos);
    void CloseMainDlg();
    start_diagsDialog* m_Dialog;
private:
    bool CreateMainActionsThread();
    bool CreateTesterKillThread();
    void InitProgressMessages();

    pthread_t m_TesterStartThread;
    pthread_t m_TesterKillThread;

    int m_iGauge;
};

DECLARE_APP(start_diagsApp)

#endif  //START_DIAGS_H

