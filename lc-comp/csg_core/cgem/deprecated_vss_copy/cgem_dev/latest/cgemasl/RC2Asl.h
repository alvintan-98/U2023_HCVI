#ifndef RC2Asl_h_included
#define RC2Asl_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       RC2Asl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           12/7/2004
//
//  Author:         Armen Margaryan
//
//  Description:    ASL 1000 dependent class used to communicate with cgem
//
//-----------------------------------------------------------------------------
//
//  Modification history:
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

#include "aslctrl.h"

//ASL 1000 process states
enum eAslState 
{ 
    POWER_OFF,          //Power off 
    WORKSTATION_READY,  //Workstation ready 
    INIT,               //Init 
	FAIL_INIT,			//Fail init 
    IDLE,               //Idle 
    SETTING_UP_PP,      //Setting up process program 
	SETTING_UP_LOT,     //Setting up lot 
    READY,              //Ready 
	STARTING,           //Starting 
    WORKING,            //Working 
	LOT_CLOSING,		//Lot closing 
    PAUSING,            //Pausing 
    PAUSED,             //Paused 
    ALARM_PAUSED,       //Alarm paused  
    STOPPING,           //Stopping 
    END_OF_TEST         //End of test 
}; 

/**
* START-EXEC operation trigger event name
*/
#define TRG_START_EXEC_BEGIN "STARTEXEC-BEGIN"
#define TRG_START_EXEC_END "STARTEXEC-END"
#define TRG_START_EXEC_FAIL "STARTEXEC-FAILED"

/**
* FAILMODE trigger event name
*/
#define TRG_FAIL_MODE_ON "FAIL-MODE-ON"
#define TRG_FAIL_MODE_OFF "FAIL-MODE-OFF"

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
* NEW-LOT operation trigger event name
*/
#define TRG_NEW_LOT_BEGIN "NEWLOT-BEGIN"
#define TRG_NEW_LOT_END "NEWLOT-END"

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
* CLOSELOT trigger event name
*/
#define TRG_CLOSE_LOT_BEGIN "CLOSELOT-BEGIN"
#define TRG_CLOSE_LOT_END "CLOSELOT-END"

/**
* WAFER start trigger event name
*/
#define TRG_WAFER_START "WAFER-START"

/**
* WAFER end trigger event name
*/
#define TRG_WAFER_END "WAFER-END"

enum RC2Err
{
	RC2_OK,						/*RC2 command completed w/o an error*/
	RC2ASL_CB_ERR,				/*Error while registering callback functions 
								  for ASL controller object*/
	RC2ASL_VATE_STARTED_ERR,	/*Error while initializing connection 
								  to VisATE, already started*/
	RC2ASL_VATE_CNTL_ERR,		/*Error while initializing VATE controller object*/
	RC2ASL_MIS_WAF_PRM_ERR,		/*Error while setting missing wafers parameter*/
	RC2ASL_WAF_NUM_PRM_ERR,		/*Error while setting wafers number parameter*/
	RC2ASL_SUBLOT_ID_PRM_ERR,	/*Error while setting Sublot ID parameter*/
	RC2ASL_LOT_ID_PRM_ERR,		/*Error while setting Lot ID parameter*/
	RC2ASL_AUTOSTART_PRM_ERR,	/*Error while setting AutoStart for New Lot parameter*/
	RC2ASL_SENDINFO_PRM_ERR,	/*Error while setting SendInfo parameter*/
	RC2ASL_SCHEME_PRM_ERR,		/*Error while setting Scheme parameter*/
	RC2ASL_PSI_ERR,				/*Error while initializing Process States*/
	RC2ASL_PSS_ERR,				/*Error while setting the Process State*/
	RC2ASL_UNKNOWN_ERR			/*Unknown error*/
};



/**
* ASL 1000 dependent class used to communicate with cgem
*/
class RC2Asl : public RC2Equip  
{
//AslCtrl callbacks
friend void MessageFromAsl(short lparam);
friend void StringFromAsl(short nID, LPCTSTR sMes);
friend BOOL IsRemote();

public:
	RC2Asl();
	virtual ~RC2Asl();

    int init();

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

	static const char* getErrorDesc(int err);

	CAslCtrl* getASLCtrl()
	{
		return m_pAslCtrl;
	}

private:
	int readConfig();
    bool switchTo(eAslState newState);
    bool canSwitchTo(eAslState newState);
    const char* getStateEventName(eAslState state);
    const char* getStateName(eAslState state);
    void setProcessStateTriggerEvent(const char* pszEventName);

	void readStrValue(VID uiID, CDataItem& diVal, 
		std::string& sVal);

	void readU1Value(VID uiID, CDataItem& diVal, 
		SECS_U1& val);

	bool getStrVarValueByName(const char* pszName, 
		std::string& sVal);

	template <typename T> 
	bool getNumVarValueByName(const char* pszName, eSEMISecsType varType, T& value);

	bool fillProcessStateDesc(const char* pszDescValues);
	uint32 getProcessStateID(const char* pszDescValues);

	void performStateSpecificTask(eAslState state);

	//AslCtrl message process functions
	void asl_processStartExecBegin();
	void asl_processStartExecEnd();
	void asl_processStartExecFail();
	
	void asl_processFailModeOn();
	void asl_processFailModeOff();
	
	void asl_processStopExecBegin();
	void asl_processStopExecEnd();
	void asl_processStopExecFail();
	
	void asl_processPPSelectBegin();
	void asl_processPPSelectEnd();
	void asl_processPPSelectFail();

	void asl_processNewLotBegin();
	void asl_processNewLotEnd();

	void asl_processLotEnd();

	void asl_processLotCloseBegin();
	void asl_processLotCloseEnd();

	void asl_processStartBegin();
	void asl_processStartEnd();
	void asl_processStartFail();

	void asl_processStopBegin();
	void asl_processStopEnd();
	void asl_processStopFail();

	void asl_processPauseBegin();
	void asl_processPauseEnd();
	void asl_processPauseFail();

	void asl_processResumeBegin();
	void asl_processResumeFail();

	void asl_processSetDialAlarm();
	void asl_processClearDialAlarm();

	void asl_processWaferEnd();

	void asl_processAlarmOn();
	void asl_processAlarmOff();

	void asl_processAlarmStopProg();

	void asl_processIsWaferTesting();

	void asl_processProberControl();

	void asl_processAutostartOnNewLot();

	void asl_processIsSimpleTesting();

	void asl_processIsManualHandler();

	void asl_processEnableEOLWOUpdate();

	void asl_processGoLocal();

	void asl_setStrVarValue(const char* pszVarName, 
		const char* pszVarValue);

	//remote commands
	eHCACK asl_cmdStartExec();
	eHCACK asl_cmdStopExec();
	eHCACK asl_cmdPPSelect(const char* pszPPName);
	eHCACK asl_cmdStart();
	eHCACK asl_cmdNewLot();
	eHCACK asl_cmdCloseLot();
	eHCACK asl_cmdStop();
	eHCACK asl_cmdPause();
	eHCACK asl_cmdResume();
	eHCACK asl_cmdGoLocal();
	eHCACK asl_cmdGoRemote();

	//helpers
	void addErrDescToLog(const char* szFrom, const char* szErrDesc);

	bool m_bStopExecCalled;
	bool m_bStartCalled;
	bool m_bLocalCalled;


    eAslState m_CurProcessState;
    eAslState m_PrevProcessState;
    eAslState m_PrevProcessingState;

	Mutex     m_prot;
	HWND      m_hwndCGEM;
	CAslCtrl* m_pAslCtrl;
	Device_scheme   m_Scheme;

	std::map<std::string, int> m_mapProcessStates;
};


/**
* structure, used to pass process program name to the thread function,
* which loads the process program
*/
struct PPSelectPrm
{
    RC2Asl* pRC;
    char* pszPPID;
};


#endif // #ifndef RC2Asl_h_included
