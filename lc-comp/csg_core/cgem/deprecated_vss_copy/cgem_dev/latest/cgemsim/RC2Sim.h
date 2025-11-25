 #ifndef RC2Sim_h_included
#define RC2Sim_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       RC2Sim.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           26/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Implements a GEM compliant equipment simulator
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           26/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "RC2Equip.h"
#include "Threads.h"
#include "SECSHelper.h"

#define CMD_START_EXEC_TIMEOUT      1500
#define CMD_STOP_EXEC_TIMEOUT       1500
#define CMD_PPSELECT_TIMEOUT        2000
#define CMD_START_TIMEOUT           50
#define CMD_STOP_TIMEOUT            50
#define CMD_PAUSE_TIMEOUT           500
#define CMD_RESUME_TIMEOUT          50
#define CMD_ABORT_TIMEOUT           50

#define WK_DIE_TIME                 50
#define WK_SITE_COUNT               1
#define WK_DIE_PER_WAFER            256
#define WK_WAFER_COUNT              3

enum eSIMState 
{ 
    POWER_OFF, 
    WORKSTATION_READY, 
    INIT, 
    IDLE, 
    IDLE_WITH_ALARMS,
    SETTING_UP, 
    READY, 
    WORKING, 
    PAUSING, 
    PAUSED, 
    CHECKING, 
    ALARM_PAUSED, 
    ABORTING, 
    STOPPING, 
    END_OF_TEST
}; 

class RC2Sim;

struct PPSelectPrm
{
    RC2Sim* pRC;
    char* pszPPID;
};

class RC2Sim : public RC2Equip
{
public:

    RC2Sim();
    ~RC2Sim();

    bool init();

    virtual bool validatePP(const char* PPID, unsigned char* pBody, 
        uint32 uiSize);

    virtual eHCACK hostRemoteCommand(CDataItem& diCommand, 
        CDataItem& diRespond);
    
    virtual SECS_B terminalDisplaySingle(SECS_B TID, const char* pszText);
    
    virtual SECS_B terminalDisplayMulti(SECS_B TID, 
        std::list<std::string>& lstTextLines);

    eHCACK cmdStartExec();
    eHCACK cmdStopExec();
    eHCACK cmdPPSelect(const char* pszPPName);
    eHCACK cmdStart();
    eHCACK cmdStop();
    eHCACK cmdPause();
    eHCACK cmdResume();
    eHCACK cmdAbort();

private:
    void terminate();
    bool switchTo(eSIMState newState);
    bool canSwitchTo(eSIMState newState);
    const char* getStateName(eSIMState state);

    static int cmdStartExecThread(void* pvParam, Event* pEvent = NULL);
    static int cmdStopExecThread(void* pvParam, Event* pEvent = NULL);
    static int cmdPPSelectThread(void* pvParam, Event* pEvent = NULL);
    static int cmdStartThread(void* pvParam, Event* pEvent = NULL);
    static int cmdStopThread(void* pvParam, Event* pEvent = NULL);
    static int cmdPauseThread(void* pvParam, Event* pEvent = NULL);
    static int cmdResumeThread(void* pvParam, Event* pEvent = NULL);
    static int cmdAbortThread(void* pvParam, Event* pEvent = NULL);
    static int workingThread(void* pvParam, Event* pEvent = NULL);
    
    Thread* m_pStartExecThread;
    Thread* m_pStopExecThread;
    Thread* m_pPPSelectThread;
    Thread* m_pStartThread;
    Thread* m_pStopThread;
    Thread* m_pPauseThread;
    Thread* m_pResumeThread;
    Thread* m_pAbortThread;
    Thread* m_pWorking;

    bool m_bStopExecCalled;
    bool m_bStartCalled;
    bool m_bGlobalPause;

    eSIMState   m_CurProcessState;
    eSIMState   m_PrevProcessState;
    eSIMState   m_PrevProcessingState;

    Mutex       m_prot;
};

#endif //#ifndef RC2Sim_h_included

