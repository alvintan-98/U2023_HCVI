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
//  Description:    ASL Series dependent class used to communicate with cgem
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

//ASL Series process states
enum eAslState 
{ 
    POWER_OFF,          //Power off 
    WORKSTATION_READY,  //Workstation ready 
    INIT,               //Init 
	NON_PRODUCTION_MODE,//Non production mode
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
    END_OF_TEST,        //End of test
    ABORTING,            //Aborting 
    IDLE_WITH_ALARMS    //Idle with Alarms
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

#define TRG_LOGIN_SUCCESS "LOGIN-SUCCESS"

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
    RC2ASL_VATE_CNTL_INSTANCE,	/*Error while initializing VATE controller object, second instance*/
	RC2ASL_PSI_ERR,				/*Error while initializing Process States*/
	RC2ASL_PSS_ERR,				/*Error while setting the Process State*/
	RC2ASL_UNKNOWN_ERR			/*Unknown error*/
};

#define MIN_SITES_NUM 1
#define MAX_SITES_NUM 256


/**
* ASL Series dependent class used to communicate with cgem
*/
class RC2Asl : public RC2Equip  
{
//AslCtrl callbacks
friend void MessageFromAsl(short lparam);
friend void StringFromAsl(short nID, LPCTSTR sMes);
friend void IntFromAsl(short nID, short nVal);

public:
	RC2Asl();
	virtual ~RC2Asl();

    int init();

	bool done();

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
	
    void asl_processLoginSuccess();
	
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

    void asl_processAbortBegin();
	void asl_processAbortEnd();
	
	void asl_processPauseBegin();
	void asl_processPauseEnd();
	
	void asl_processResumeBegin();
		
	void asl_processWaferEnd();

	void asl_processAlarmOn(short nVal);
	void asl_processAlarmOff(short nVal);
    void asl_processScheme(short nVal);

    void asl_processBinNumberInt(short nVal);
    void asl_processSiteNumber(short nVal);
    void asl_processXCoord(short nVal);
    void asl_processYCoord(short nVal);
	
	void asl_processGoLocal();

	void asl_setStrVarValue(const char* pszVarName, 
		const char* pszVarValue);
    
    void asl_sendEventReport(const char* pszCEID);

	//remote commands
	eHCACK asl_cmdStartExec();
	eHCACK asl_cmdStopExec();
	eHCACK asl_cmdPPSelect(const char* pszPPName);
	eHCACK asl_cmdStart();
	eHCACK asl_cmdNewLot();
    eHCACK asl_cmdNewLot(CDataItem& diParam);
	eHCACK asl_cmdCloseLot();
	eHCACK asl_cmdStop();
    eHCACK asl_cmdAbort();
	eHCACK asl_cmdPause();
	eHCACK asl_cmdResume();
	eHCACK asl_cmdGoLocal();
	eHCACK asl_cmdGoRemote();
	eHCACK asl_cmdSetupHandler(const std::string& sName, 
		int iSiteNum, int iCategory, const std::list<int>& lstSite, 
		bool bActiveSites);
	void   asl_procSetupHandler(const std::string& sRCMD,
		CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    eHCACK asl_cmdSetSTDFString(const char* pszStrName, 
        const char* pszStrValue);
		
	//helpers
	void addErrDescToLog(const char* szFrom, const char* szErrDesc, int iErr);
    eHCACK validateS2F41ParamName(CDataItem& diParam, const char* pszParamName);

	void readSTR(CDataItem& di, 
        std::string& sStr, int iMaxLen = -1) const throw (SECSError::SECS_error);

	void readLIST_I4(CDataItem& di, std::list<int>& lstInt, int iMaxLen = -1);
	
	void processCP(CDataItem& diCommand, 
        std::string& sRCMD) throw (SECSError::SECS_error);

	bool composeSiteMask(bool bSitesListGiven, const std::list<int>& lstSites, 
					 int iMaxSites, int iMinSites, std::string& sSitesMask);

	bool getVATEVersion(std::string& sVersion);
		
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
    
    std::string m_sPPExecName;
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
