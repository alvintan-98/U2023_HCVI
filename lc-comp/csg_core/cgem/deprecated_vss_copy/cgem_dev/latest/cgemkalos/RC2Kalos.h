#ifndef RC2Kalos_h_included
#define RC2Kalos_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       RC2Kalos.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.1
//
//  Date:           12/7/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Kalos 2 dependent class used to communicate with cgem
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           7/10/2004
//  Author:         Armen Margaryan
//  Comment:        Added fillProcessStateDesc() and getProcessStateID() 
//					functions. These functions are used to read the process
//					states descriptions and values from GEM configuration file.
//					This functionaly was requested by A. Gilligan
//
//  Date:           12/7/2004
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

#include "knet.h"			// Knet support
#include "dib.h"			// NVM support

//KALOS 2 process states
enum eKalosState 
{ 
    POWER_OFF,          //Power off process state
    WORKSTATION_READY,  //Workstation ready process state
    INIT,               //Init process state
    IDLE,               //Idle process state
    IDLE_WITH_ALARMS,   //Idle with alarms process state
    SETTING_UP,         //Setting up process state
    READY,              //Ready process state
    WORKING,            //Working process state
    PAUSING,            //Pausing process state
    PAUSED,             //Paused process state
    CHECKING,           //Checking process state
    ALARM_PAUSED,       //Alarm paused process state 
    ABORTING,           //Aborting process state
    STOPPING,           //Stopping process state
    END_OF_TEST         //End of test process state
}; 


/**
* Max string lenght, which represents section names in KPJ file.
* The KPJ file has a structure of Windows standard INI files.
*/
#define MAX_KALOS_SECT 2001

/**
* Timeout value (in milliseconds), used during TTARGET and FrontPanel 
* applications unique mutexes polling
*/
#define MUTEX_WAIT_TIMEOUT 10

/**
* KNET messages receiver window name
*/
#define RECV_WND_NAME "cgemkalos_hidden_receiver"

/**
* A unique mutex, created by TTARGET application, which indicates 
* that this application is started
*/
#define MUT_TTARGET "TTARGET"

/**
* A unique mutex, created by Front Panel application, which indicates 
* that this application is started
*/
#define MUT_FPANEL "FrntPanel"

/**
* Kalos 2 targets polling timeout value (in milliseconds)
*/
#define TARGET_POOL_TIMEOUT 300

/**
* Timeout value (in milliseconds), which should be passed after
* all Kalos 2 targets are ready, so the FrontPanle application 
* can be started
*/
#define FP_START_AFTER_POOL_TIMEOUT 2000

/**
* Kalos 2 modules polling timeout
*/
#define MODULES_POOL_TIMEOUT 10

/**
* START-EXEC operation trigger event name
*/
#define TRG_START_EXEC_BEGIN "STARTEXEC-BEGIN"
#define TRG_START_EXEC_END "STARTEXEC-END"
#define TRG_START_EXEC_FAIL "STARTEXEC-FAILED"

/**
* STOP-EXEC operation trigger event name
*/
#define TRG_STOP_EXEC_BEGIN "STOPEXEC-BEGIN"
#define TRG_STOP_EXEC_END "STOPEXEC-END"
#define TRG_STOP_EXEC_FAIL "STOPEXEC-FAILED"

/**
* PP-SELECT operation trigger event name
*/
#define TRG_PP_SELECT_BEGIN "PPSELECT-BEGIN"
#define TRG_PP_SELECT_END "PPSELECT-END"
#define TRG_PP_SELECT_FAIL "PPSELECT-FAILED"

/**
* STOP operation trigger event name
*/
#define TRG_STOP_BEGIN "STOP-BEGIN"
#define TRG_STOP_END "STOP-END"
#define TRG_STOP_FAIL "STOP-FAILED"

/**
* ABORT operation trigger event name
*/
#define TRG_ABORT_BEGIN "ABORT-BEGIN"
#define TRG_ABORT_END "ABORT-END"
#define TRG_ABORT_FAIL "ABORT-FAILED"

/**
* START operation trigger event name
*/
#define TRG_START_BEGIN "START-BEGIN"
#define TRG_START_END "START-END"
#define TRG_START_FAIL "START-FAILED"

/**
* PAUSE operation trigger event name
*/
#define TRG_PAUSE_BEGIN "PAUSE-BEGIN"
#define TRG_PAUSE_END "PAUSE-END"
#define TRG_PAUSE_FAIL "PAUSE-FAILED"

/**
* RESUME operation trigger event name
*/
#define TRG_RESUME_BEGIN "RESUME-BEGIN"
#define TRG_RESUME_END "RESUME-END"
#define TRG_RESUME_FAIL "RESUME-FAILED"

/**
* CALIBRATE operation trigger event name
*/
#define TRG_CALIBRATE_BEGIN "CALIBRATE-BEGIN"
#define TRG_CALIBRATE_END "CALIBRATE-END"
#define TRG_CALIBRATE_FAIL "CALIBRATE-FAILED"

/**
* LOT start trigger event name
*/
#define TRG_LOT_START "LOT-START"

/**
* LOT end trigger event name
*/
#define TRG_LOT_END "LOT-END"

/**
* WAFER start trigger event name
*/
#define TRG_WAFER_START "WAFER-START"

/**
* WAFER end trigger event name
*/
#define TRG_WAFER_END "WAFER-END"

/**
* MAX Kalos 2 modules mask length
*/
#define MAX_MODULE_MASK_LENGTH 256

/**
* Structure represents Kalos 2 modules
*/
struct ModulesSet
{
    DWORD       MaskSize;
    DWORD       ActiveModuleMask[MAX_MODULES];
};

/**
* Macros, used to determine is n's module active or not
*/
#define RC2_MODISSET(p, n) ((p)->ActiveModuleMask[(n)/32] & (0x80000000 >> ((n) % (32))))

/**
* Kalos 2 dependent class used to communicate with cgem
*/
class RC2Kalos : public RC2Equip  
{
public:
	RC2Kalos();
	virtual ~RC2Kalos();

    bool init();

	void done();

    void setRecieverWnd(HWND hwnd)
    {
        m_hwndCGEM = hwnd;
    }

    virtual void noteLinkStateChange(eCGLinkState PrevState, 
        eCGLinkState CurState);

    virtual bool noteControlStateChange(eCGControlState PrevState, 
        eCGControlState CurState);

    virtual void noteSpoolStateChange(eCGSpoolState PrevState, 
        eCGSpoolState CurState);

    virtual void noteVarValueChange(VID uiVarID);

    virtual SECS_B terminalDisplaySingle(SECS_B TID, 
        const char* pszText);

    virtual SECS_B terminalDisplayMulti(SECS_B TID, 
        std::list<std::string>& lstTextLines);

    virtual bool validatePP(const char* PPID, 
        unsigned char* pBody, uint32 uiSize);

    virtual SECS_BYTE getEAC(VID uiID, CDataItem& diValue);

    virtual eHCACK hostRemoteCommand(CDataItem& diCommand, 
        CDataItem& diRespond);

    LRESULT CALLBACK WindowProc(HWND hWnd, WORD Message, 
        WPARAM wParam, LPARAM lParam);

private:
    static int wndRecvMsgLoop(void* pvParam, Event* pEvent = NULL);
    static int kalos_checkCoreSoftware(void* pvParam, Event* pEvent = NULL);
    
    bool knet_ConnectRuntime(HWND hWndReceiver);
    static int knet_ConnectRuntimeThread(void* pvParam, Event* pEvent = NULL);

    void knet_ShutdownExecutive();
	void kalos_updateTesterInfo(bool bGetHardwareInfo = true);

    void kalos_startExecFailed();

	void kalos_processPopupMsg(int iMsgOffset, int iMsgSize);
    void kalos_processShutdown();
    void kalos_processLoadStart();
    void kalos_processLoadFail();
    void kalos_processLoadEnd();
    void kalos_processSetOperatorName();
    void kalos_processSetComment();
    void kalos_processSetUserComment();
    void kalos_processSetLotNum();
    void kalos_processSetDeviceName();
    void kalos_processTestResult();
    void kalos_processPause();
    void kalos_processResume();
    void kalos_processSetYieldAlarm();
    void kalos_processClearYieldAlarm();
    void kalos_processSetRuntimeErrorAlarm();
	void kalos_processSetCoreSoftwareAlarm();
	void kalos_processClearCoreSoftwareAlarm();
    void kalos_processStartOfWafer(WPARAM wParam);
    void kalos_processEndOfWafer();
    void kalos_processEndOfLot();
    void kalos_processAbort();

	eHCACK kalos_cmdGoRemote();
	eHCACK kalos_cmdGoLocal();

    eHCACK kalos_cmdStartExec();
    static int kalos_cmdStartExecThread(void* pvParam, Event* pEvent = NULL);
    static int kalos_targetPollThread(void* pvParam, Event* pEvent = NULL);

    eHCACK kalos_cmdStopExec();
    static int kalos_cmdStopExecThread(void* pvParam, Event* pEvent = NULL);

    eHCACK kalos_cmdPPSelect(const char* pszPPName);
    static int kalos_cmdPPSelectThread(void* pvParam, Event* pEvent = NULL);

	eHCACK kalos_cmdStart();
	static int kalos_cmdStartThread(void* pvParam, Event* pEvent = NULL);

	eHCACK kalos_cmdStop();
	eHCACK kalos_cmdAbort();
	static int kalos_cmdStopThread(void* pvParam, Event* pEvent = NULL);
	
	eHCACK kalos_cmdPause();
	static int kalos_cmdPauseThread(void* pvParam, Event* pEvent = NULL);

	eHCACK kalos_cmdResume();
	static int kalos_cmdResumeThread(void* pvParam, Event* pEvent = NULL);

	eHCACK kalos_cmdCalibrate();
	static int kalos_cmdCalibrateThread(void* pvParam, Event* pEvent = NULL);

    void kalos_setPPVar(const char* pszValue);
    bool kalos_getModulesSet(ModulesSet& mset);

    void readStrValue(VID uiID, CDataItem& diVal, std::string& sVal);


    bool switchTo(eKalosState newState);
    bool canSwitchTo(eKalosState newState);
    const char* getStateEventName(eKalosState state);
    const char* getStateName(eKalosState state);

	bool fillProcessStateDesc(const char* pszDescValues);
	uint32 getProcessStateID(const char* pszDescValues);
	
    void setProcessStateTriggerEvent(const char* pszEventName);

    eKalosState m_CurProcessState;
    eKalosState m_PrevProcessState;
    eKalosState m_PrevProcessingState;

    Mutex       m_prot;

    Thread*     m_thWndRecv;
    Thread*     m_thCheckCoreSoft;

    Thread*     m_thStartExec;
    Thread*     m_thStopExec;
    Thread*     m_thTargetPoll;
    Thread*     m_thConnectRT;
    Thread*     m_thPPSelect;
	Thread*     m_thStart;
	Thread*     m_thStop;
	Thread*     m_thAbort;
	Thread*     m_thPause;
	Thread*     m_thResume;
	Thread*     m_thCalibrate;

    HWND        m_hwndRecv;

    HANDLE      m_hQuitEvent;
    WNDPROC     m_lpfnOldWndProc;

    HWND        m_hwndCGEM;

    bool        m_bExit;

    ModulesSet  m_ModulesSet;

    bool        m_bTargetPoll;
    bool        m_bStopExecCalled;
	bool        m_bStartCalled;

	bool		m_bRuntimeErrorAlarm;
	bool		m_bIsShutdownReceived;
	bool		m_bIsAbortCalled;

	std::map<std::string, int> m_mapProcessStates;
    
    std::string m_sPPExecName;
};


/**
* structure, used to pass process program name to the thread function,
* which loads the process program
*/
struct PPSelectPrm
{
    RC2Kalos* pRC;
    char* pszPPID;
};

LRESULT CALLBACK WindowProcHelper(HWND hWnd, WORD Message, 
                            WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK CBTProc(int code, WPARAM wParam, LPARAM lParam);

#endif // #ifndef RC2Kalos_h_included
