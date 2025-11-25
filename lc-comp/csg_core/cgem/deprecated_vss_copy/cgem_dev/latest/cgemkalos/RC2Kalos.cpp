//-----------------------------------------------------------------------------
//
//  Workfile:       RC2Kalos.cpp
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
//
//  Date:           12/7/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "StdAfx.h"
#include "RC2Kalos.h"
#include "WndMsg.h"
#include "VarCfgItem.h"
#include <winsock2.h>

#include "hwconf.h"
#include "kplan.h"

RC2Kalos::RC2Kalos()
{
    m_thWndRecv = NULL;
    m_thCheckCoreSoft = NULL;
    m_thStartExec = NULL;
    m_thStopExec = NULL;
    m_thTargetPoll = NULL;
    m_thConnectRT = NULL;
    m_thPPSelect = NULL;
	m_thStart = NULL;
	m_thStop = NULL;
	m_thAbort = NULL;
	m_thPause = NULL;
	m_thResume = NULL;
	m_thCalibrate = NULL;


    m_hwndCGEM = NULL;
    m_hwndRecv = NULL;

    m_lpfnOldWndProc = NULL;

    m_CurProcessState = POWER_OFF;
    m_PrevProcessState = POWER_OFF;
    m_PrevProcessingState = POWER_OFF;

    m_bExit = false;

    m_bTargetPoll = false;
    m_bStopExecCalled = false;
	m_bStartCalled = false;

	m_bRuntimeErrorAlarm = false;
	m_bIsShutdownReceived = false;

	m_bIsAbortCalled = false;
}

RC2Kalos::~RC2Kalos()
{
    if (!m_bExit)
	{
		done();
	}
}

bool RC2Kalos::init()
{
    bool bRet = false;
 
    try
    {
		//getting the process states descriptions
		const VarCfgItem* pVarItem = m_pEquipCntl->getVarCfgItem("GemProcessStateDesc");
		uint32 uiMaxLen = pVarItem->getMaxCount();

		char* pszValue = new char[uiMaxLen];
		SECS_COUNT nPos = m_pEquipCntl->getVarValue(pVarItem->getName(), pszValue);
		pszValue[nPos] = '\0';

		bRet = fillProcessStateDesc(pszValue);
		
		delete[] pszValue;

		if (bRet)
		{
			m_hQuitEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
			if(m_hQuitEvent)
			{
				bRet = switchTo(WORKSTATION_READY);

				//start KALOS initialization procedure
				//  1. Creating a hidden window, which will receive 
				//     notification messages from KNET dll
				//  2. Creating a thread which will monitor the system for a 
				//     set of objects, that indicate TTarget and FrntPanel 
				//     are runing and then connect to KALOS

				m_thWndRecv = new Thread(wndRecvMsgLoop, this);
				m_thCheckCoreSoft = new Thread(kalos_checkCoreSoftware, this);

				//we do not need to perform Hardware version check here,
				//The hardware version will be available after successfull
				//connection to the kalos runtime
				kalos_updateTesterInfo(false);
			}
		}
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, 
            "RC2C", E.what());
    }
    
    
    return bRet;
}


void RC2Kalos::done()
{
	m_bExit = true;

    //set local mode in any case because CGEM is closing
    KEnablePopupIntercept(FALSE);

    if(m_hwndRecv)
    {
        //PostMessage(m_hwndRecv, WM_QUIT, 0, 0);
        SetEvent(m_hQuitEvent);
        CloseHandle(m_hQuitEvent);
    }
	    
    delete m_thCheckCoreSoft;
    m_thCheckCoreSoft = NULL;
    
    delete m_thStartExec;
    m_thStartExec = NULL;

    delete m_thStopExec;
    m_thStopExec = NULL;

    delete m_thTargetPoll;
    m_thTargetPoll = NULL;

    delete m_thConnectRT;
    m_thConnectRT = NULL;
    
    delete m_thPPSelect;
    m_thPPSelect = NULL;

	delete m_thStart;
    m_thStart = NULL;

	delete m_thStop;
    m_thStop = NULL;

	delete m_thAbort;
    m_thAbort = NULL;

	delete m_thPause;
    m_thPause = NULL;

	delete m_thResume;
    m_thResume = NULL;

	delete m_thCalibrate;
    m_thCalibrate = NULL;

	delete m_thWndRecv;
    m_thWndRecv = NULL;
}

const char* RC2Kalos::getStateEventName(eKalosState state)
{
    if (state == POWER_OFF)
        return "PowerOff";
    else if (state == WORKSTATION_READY)
        return "WorkstationReady";
    else if (state == INIT)
        return "Init";
    else if (state == IDLE)
        return "Idle";
    else if (state == IDLE_WITH_ALARMS)
        return "IdleWithAlarms";
    else if (state == SETTING_UP)
        return "SettingUp";
    else if (state == READY)
        return "Ready";
    else if (state == WORKING)
        return "Working";
    else if (state == PAUSING)
        return "Pausing";
    else if (state == PAUSED)
        return "Paused";
    else if (state == CHECKING)
        return "Checking";
    else if (state == ALARM_PAUSED)
        return "AlarmPaused";
    else if (state == ABORTING)
        return "Aborting";
    else if (state == STOPPING)
        return "Stopping";
    else if (state == END_OF_TEST)
        return "EndOfTest";
    else
        return "Unknown";
}

const char* RC2Kalos::getStateName(eKalosState state)
{
    if (state == POWER_OFF)
        return "POWER_OFF";
    else if (state == WORKSTATION_READY)
        return "WORKSTATION_READY";
    else if (state == INIT)
        return "INIT";
    else if (state == IDLE)
        return "IDLE";
    else if (state == IDLE_WITH_ALARMS)
        return "IDLE_WITH_ALARMS";
    else if (state == SETTING_UP)
        return "SETTING_UP";
    else if (state == READY)
        return "READY";
    else if (state == WORKING)
        return "WORKING";
    else if (state == PAUSING)
        return "PAUSING";
    else if (state == PAUSED)
        return "PAUSED";
    else if (state == CHECKING)
        return "CHECKING";
    else if (state == ALARM_PAUSED)
        return "ALARM_PAUSED";
    else if (state == ABORTING)
        return "ABORTING";
    else if (state == STOPPING)
        return "STOPPING";
    else if (state == END_OF_TEST)
        return "END_OF_TEST";
    else
        return "UNKNOWN";
}

bool RC2Kalos::switchTo(eKalosState newState)
{
    bool bRet = false;
    if (canSwitchTo(newState))
    {
        m_prot.lock();
        m_PrevProcessState = m_CurProcessState;
        m_CurProcessState = newState;
        m_prot.unlock();

        if (m_CurProcessState == SETTING_UP ||
            m_CurProcessState == READY ||
            m_CurProcessState == WORKING ||
            m_CurProcessState == END_OF_TEST)
        {
            m_PrevProcessingState = newState;
        }
        
        try
        {
			//NOTE: since we keep the values of process states in the XML file
			//we need to do this stupid conversion.
			SECS_U1 curState = getProcessStateID(getStateName(m_CurProcessState));
			SECS_U1 pervState = getProcessStateID(getStateName(m_PrevProcessState));

            m_pEquipCntl->setEvent(getStateEventName(newState));

            m_pEquipCntl->getLog()->add(DiagL05, "PSCH", 
               "Current process state: %s", getStateName(newState));

            ///note that it is obligatory to call this function
            //when the process state is changed, it will 
            //set appropriate variable values and signal an event
            //to the host that process state is changed
            setProcessState(curState, pervState);
                     
            //send notification to main window
            if (IsWindow(m_hwndCGEM))
            {
                SendMessage(m_hwndCGEM, WM_PROCESSSTATECHANGE, 
                    (WPARAM)getStateName(newState), NULL);
            }

            bRet = true;
        }
        catch(CGEMErr& E)
        {
            m_pEquipCntl->getLog()->add(PrgError, 
                "PSCH", E.what());
        }
                    
    }

    return bRet;
}

void RC2Kalos::setProcessStateTriggerEvent(const char* pszEventName)
{
    try
    {
        m_pEquipCntl->setEvent(pszEventName);
        m_pEquipCntl->getLog()->add(DiagL03, "PSTG", pszEventName);
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "PSTG", 
            "Unable to set trigger event: %s", E.what());
    }   
}

bool RC2Kalos::canSwitchTo(eKalosState newState)
{
    bool bRet = false;

    //TSEM process states transition table
    switch (newState)
    {
        case POWER_OFF:
        {
            if( m_CurProcessState == 0)
            {
                bRet = true;
            }
        }
        break;
        case WORKSTATION_READY:
        {
            if( m_CurProcessState == POWER_OFF ||
                m_CurProcessState == INIT ||
                m_CurProcessState == IDLE_WITH_ALARMS ||
                m_CurProcessState == IDLE)
            {
                bRet = true;
            }
        }
        break;
        case INIT:
        {
            if( m_CurProcessState == WORKSTATION_READY)
            {
                bRet = true;
            }
        }
        break;
        case IDLE:
        {
            if( m_CurProcessState == INIT ||
                m_CurProcessState == STOPPING ||
                m_CurProcessState == ABORTING ||
                m_CurProcessState == IDLE_WITH_ALARMS ||
                m_CurProcessState == SETTING_UP)
            {
                bRet = true;
            }
        }
        break;
        case IDLE_WITH_ALARMS:
        {
            if( m_CurProcessState == IDLE)
            {
                bRet = true;
            }
        }
        break;
        case SETTING_UP:
        {
            if( m_CurProcessState == IDLE ||
                m_CurProcessState == CHECKING)
            {
                bRet = true;
            }
        }
        break;
        case READY:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == END_OF_TEST ||
                m_CurProcessState == CHECKING)
            {
                bRet = true;
            }
        }
        break;
        case WORKING:
        {
            if( m_CurProcessState == READY ||
                m_CurProcessState == CHECKING)
            {
                bRet = true;
            }
        }
        break;
        case PAUSING:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == READY ||
                m_CurProcessState == WORKING ||
                m_CurProcessState == END_OF_TEST)
            {
                bRet = true;
            }
        }
        break;
        case PAUSED:
        {
            if( m_CurProcessState == PAUSING ||
                m_CurProcessState == CHECKING ||
                m_CurProcessState == ALARM_PAUSED)
            {
                bRet = true;
            }
        }
        break;
        case CHECKING:
        {
            if( m_CurProcessState == PAUSED)
            {
                bRet = true;
            }
        }
        break;
        case ALARM_PAUSED:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == READY ||
                m_CurProcessState == WORKING ||
                m_CurProcessState == END_OF_TEST ||
                m_CurProcessState == PAUSED ||
                m_CurProcessState == PAUSING ||
                m_CurProcessState == CHECKING)
            {
                bRet = true;
            }
        }
        break;
        case ABORTING:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == READY ||
                m_CurProcessState == WORKING ||
                m_CurProcessState == END_OF_TEST ||
                m_CurProcessState == PAUSED ||
                m_CurProcessState == PAUSING ||
                m_CurProcessState == CHECKING ||
                m_CurProcessState == ALARM_PAUSED ||
                m_CurProcessState == STOPPING)
            {
                bRet = true;
            }
        }
        break;
        case STOPPING:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == READY ||
                m_CurProcessState == WORKING ||
                m_CurProcessState == END_OF_TEST ||
                m_CurProcessState == PAUSED ||
                m_CurProcessState == PAUSING ||
                m_CurProcessState == CHECKING ||
                m_CurProcessState == ALARM_PAUSED)
            {
                bRet = true;
            }
        }
        break;
        case END_OF_TEST:
        {
            if( m_CurProcessState == WORKING ||
                m_CurProcessState == CHECKING)
            {
                bRet = true;
            }
        }
        break;
        default:
        {
        }
        break;
    }
    
    return bRet;
}

void RC2Kalos::noteLinkStateChange(eCGLinkState PrevState,
                                   eCGLinkState CurState)
{
    if (IsWindow(m_hwndCGEM))
    {
		static eCGLinkState linkState;
		linkState = CurState;
        
		PostMessage(m_hwndCGEM, WM_LINKSTATECHANGE, (WPARAM)&linkState, NULL);
    }
    RC2Equip::noteLinkStateChange(PrevState, CurState);
}

bool RC2Kalos::noteControlStateChange(eCGControlState PrevState, 
                                      eCGControlState CurState)
{
    if(CurState == cgOnlineLocal)
    {
        KEnablePopupIntercept(FALSE);
    }
    else if(CurState == cgOnlineRemote)
    {
        KEnablePopupIntercept(TRUE);
    }

    if (IsWindow(m_hwndCGEM))
    {
        static eCGControlState cntlState;
        cntlState = CurState;

        PostMessage(m_hwndCGEM, WM_CONTROLSTATECHANGE, (WPARAM)&cntlState, NULL);
    }

    RC2Equip::noteControlStateChange(PrevState, CurState);

    return true;
}

void RC2Kalos::noteSpoolStateChange(eCGSpoolState PrevState,
                                    eCGSpoolState CurState)
{
    if (IsWindow(m_hwndCGEM))
    {
		
		static eCGSpoolState spoolState;
		spoolState = CurState;			

        PostMessage(m_hwndCGEM, WM_SPOOLSTATECHANGE, (WPARAM)&spoolState, NULL);
    }
    RC2Equip::noteSpoolStateChange(PrevState, CurState);
}

void RC2Kalos::noteVarValueChange(VID uiVarID)
{
    //do noting
}

SECS_B RC2Kalos::terminalDisplaySingle(SECS_B TID, 
                                       const char* pszText)
{
    SECS_B ACKC10 = 2;  //0 - Accepted for display
                        //1 - Message will not be displayed
                        //2 - Terminal not available
                        //3-63 Reserved
    if (IsWindow(m_hwndCGEM))
    {
        SendMessage(m_hwndCGEM, WM_TERMINALMESSAGE, (WPARAM)pszText, NULL);
        terminalTextReceived();

        ACKC10 = 0;
    }
    
    return ACKC10;
}

SECS_B RC2Kalos::terminalDisplayMulti(SECS_B TID, 
                                      std::list<std::string>& lstTextLines)
{
    SECS_B ACKC10 = 2;  //0 - Accepted for display
                        //1 - Message will not be displayed
                        //2 - Terminal not available
                        //3-63 Reserved

    if (IsWindow(m_hwndCGEM))
    {
        std::string sWholeMessage;
        std::list<std::string>::iterator iter;

        for (iter = lstTextLines.begin(); 
             iter != lstTextLines.end(); 
             ++iter)
        {
            sWholeMessage += (*iter) + "\r\n";
        }
        
        SendMessage(m_hwndCGEM, WM_TERMINALMESSAGE, 
            (WPARAM)sWholeMessage.c_str(), NULL);

        terminalTextReceived();

        ACKC10 = 0;
    }

    return ACKC10;
}   

bool RC2Kalos::validatePP(const char* PPID, unsigned char* pBody, 
                          uint32 uiSize)
{
    bool bRet = false;  
   
    // KALOS tester Process Program validation
    
    // The process program for KALOS series testers consist of two parts
    // 1. KALOS project file (KPJ) name(with absolute path, also network 
    //    names are supported in UNC format)
    // 2. Program Selection (also called config)
    // These two entities are delimited by semicolon

    std::basic_string <char>::size_type pos;
    static const std::basic_string <char>::size_type npos = -1;

    std::string strPP = (const char*)pBody;
    std::string strTestProgram;
    std::string strConfig;

    pos = strPP.find(";",0);
    if (pos != npos)
    {
        //step 1: define KPJ and Configuration
        strTestProgram = strPP.substr(0, pos);
        strConfig = strPP.substr(pos+1);
        
        //step 2: check, if strTestProgram exist
        FILE* pp = NULL;
        if((pp = fopen(strTestProgram.c_str(), "r")) != NULL)
        {
            fflush(pp);
            fclose(pp);

            //step 3: check, if configuration exist
            char* sections = new char[MAX_KALOS_SECT];
            if ((GetPrivateProfileSectionNames(sections, MAX_KALOS_SECT - 1, 
                                               strTestProgram.c_str())) != 0)
            {
                bool bCorrectConfig = false;
                char* psect = sections;
                while (*psect != '\0' &&
                        !bCorrectConfig)
                {
                    if (strcmp(strConfig.c_str(), psect) == 0)
                    {
                        bCorrectConfig = true;
                        
                        //verification is OK
                        bRet = true;
                    }
                    psect += strlen(psect) + 1; 
                }
            }
            delete[] sections;
        }
    }
    return bRet;   
}

void RC2Kalos::readStrValue(VID uiID, CDataItem& diVal, std::string& sVal)
{
    char* pBuf = NULL;
    try
    {
        SECS_COUNT nCount = diVal.GetCount();
        pBuf = new char[nCount + 1];

        nCount = diVal.GetFirstValue(SEMI_A, pBuf);
        pBuf[nCount] = '\0';

        sVal = pBuf;

    }
    catch(SECSError::SECS_error& ES)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2V",  
            "Error getting variable %u received value: %s", 
            uiID, ES.ExDescription());
    }
    delete[] pBuf;    
}

SECS_BYTE RC2Kalos::getEAC(VID uiID, CDataItem& diValue)
{
    SECS_BYTE  EAC = 0; // return code 
                        // 0 - accepted
                        // 1 - denied, at least one constant does not exist
                        // 2 - denied, busy
                        // 3 - denied, at least one constant out of range
                        // 4-63 - reserved, other equipment specific error
    
    if (m_CurProcessState != WORKSTATION_READY &&
        m_CurProcessState != INIT)
    {
        try
        {
            const VarCfgItem* pVarItem = m_pEquipCntl->getVarCfgItem(uiID);
            std::string sVal = "";

            if(strcmp(pVarItem->getName(), "OperatorName") == 0)
            {
                readStrValue(uiID, diValue, sVal);
                KSetOperator(sVal.c_str());
            }
            else if(strcmp(pVarItem->getName(), "Comment") == 0)
            {
                readStrValue(uiID, diValue, sVal);
                KSetComment(sVal.c_str());
            }
            else if(strcmp(pVarItem->getName(), "UserComment") == 0)
            {
                readStrValue(uiID, diValue, sVal);
                KSetUserComment(sVal.c_str());
            }
            else if(strcmp(pVarItem->getName(), "DeviceName") == 0)
            {
                readStrValue(uiID, diValue, sVal);
                KSetDevice(sVal.c_str());
            }
            else if(strcmp(pVarItem->getName(), "LotID") == 0)
            {
                readStrValue(uiID, diValue, sVal);
                KSetLotNum(sVal.c_str());
            }
            else
            {
                //other variables processing goes here
            }
        }
        catch(CGEMErr& E)
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2V",  
                "Error getting variable %u parameters: %s", uiID, E.what());
            EAC = 1;
        }
    }
    else
    {
        EAC = 2;
    }

    

    return EAC;
}

eHCACK RC2Kalos::hostRemoteCommand(CDataItem& diCommand, 
                                   CDataItem& diRespond)
{
    eHCACK HCACK = HCACK_OTHER;   

    char* pszCmdName = NULL;
    char* pszParamName = NULL; //used for PP-SELECT Command only

    try
    {
        SECS_COUNT nCount = diCommand.GetFirstValue(SEMI_L);
        if (nCount == 2)
        {
            nCount = diCommand.GetNextCount();

            //reading the command name
            pszCmdName = new char[nCount + 1];
            pszCmdName[nCount] = 0;

            diCommand.GetNextValue(SEMI_A, pszCmdName);
			m_pEquipCntl->getLog()->add(DiagL03, "RC2C",  
				"Received %s command from host", pszCmdName);
            
            //DETERMINE the COMMAND to be processed
           
            if (strcmp(pszCmdName, "START-EXEC") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
					if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = kalos_cmdStartExec();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
            else
            if (strcmp(pszCmdName, "STOP-EXEC") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
					if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = kalos_cmdStopExec();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
            else
            if (strcmp(pszCmdName, "PP-SELECT") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 1)
                {
                    nCount = diCommand.GetNextValue(SEMI_L);
                    if (nCount == 2)
                    {
                        nCount = diCommand.GetNextCount();
                    
                        char* pszParamName = new char[nCount+1];
                    
                        nCount = diCommand.GetNextValue(SEMI_A, pszParamName);
                        pszParamName[nCount] = 0;
                    
                        if(strcmp(pszParamName, "PPID") == 0)
                        {
                            char szPPName[MAX_PATH + 1];             
                            nCount = diCommand.GetNextValue(SEMI_A, szPPName);
                            szPPName[nCount] = '\0';
							
							if(m_pEquipCntl->getControlState() == cgOnlineRemote)
							{
								//Command has one parameter
								HCACK = kalos_cmdPPSelect(szPPName);
							}
							else
							{
								HCACK = HCACK_CAN_NOT_PERFORM_NOW;
							}
                        }
                        else
                        {
                            HCACK = HCACK_WRONG_PARAM;
                        }
                        delete[] pszParamName;
                    }
                    else
                    {
                        HCACK = HCACK_WRONG_PARAM;
                    }
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
			else
            if (strcmp(pszCmdName, "START") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
					if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = kalos_cmdStart();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
			else
            if (strcmp(pszCmdName, "STOP") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
					if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = kalos_cmdStop();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
			else
            if (strcmp(pszCmdName, "ABORT") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
					if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = kalos_cmdAbort();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
			else
            if (strcmp(pszCmdName, "PAUSE") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
					if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = kalos_cmdPause();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
			else
            if (strcmp(pszCmdName, "RESUME") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
                    if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = kalos_cmdResume();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
			else
            if (strcmp(pszCmdName, "CALIBRATE") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
                    if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = kalos_cmdCalibrate();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
			else
            if (strcmp(pszCmdName, "LOCAL") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
                    if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = kalos_cmdGoLocal();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
			//Uncomment the code below to enable REMOTE command
			
			else
            if (strcmp(pszCmdName, "REMOTE") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
                    if(m_pEquipCntl->getControlState() == cgOnlineLocal)
					{
						//Command has no parameters
						HCACK = kalos_cmdGoRemote();
					}
					else
					{
						HCACK = HCACK_CAN_NOT_PERFORM_NOW;
					}
                }
                else
                {
                    HCACK = HCACK_WRONG_PARAM;
                }
            }
			
			else
			{
				HCACK = HCACK_CMD_NOT_EXIST;
			}
        }
        else
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in hostRemoteCommand function, wrong SECS message");
        }
    }
    catch (SECSError::SECS_error) 
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
            "Error in hostRemoteCommand function, SECS error");
    }


    if (HCACK == HCACK_WRONG_PARAM)
    {
        //return the same message
        diRespond = diCommand;
    }
    
    m_pEquipCntl->getLog()->add(DiagL03, "RC2C", "%s %s", pszCmdName,
        SECSHelper::getHCACKDesc((SECS_B)HCACK));

    delete[] pszCmdName;
    delete[] pszParamName;

    return HCACK;
}

int RC2Kalos::wndRecvMsgLoop(void* pvParam, Event* pEvent)
{
    RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);

    // Install the CBT hook
	// Hook the thread immediately before, and unhook it immediately 
    // after CreateWindow call since the hook procedure can only process window 
    // creation notifications.
	HHOOK hook = SetWindowsHookEx(WH_CBT, CBTProc, 0, GetCurrentThreadId());
	assert(hook);
    
	// Pass a pair consisting of RC2Kalos object pointer and hook as lpParam
	std::pair<RC2Kalos*, HHOOK>val (pRC, hook);

    // Create window
    pRC->m_hwndRecv = CreateWindow("STATIC", RECV_WND_NAME,
        WS_POPUP, 0, 0, 0, 0, NULL, NULL, NULL, &val);

    // Unhook, since the hook is no more required
	UnhookWindowsHookEx(hook);
        
    if(pRC->m_hwndRecv != NULL)
    {
        pRC->m_lpfnOldWndProc = (WNDPROC)SetWindowLong(pRC->m_hwndRecv,
            GWL_WNDPROC, (DWORD)WindowProcHelper);

        //hide window
        ShowWindow(pRC->m_hwndRecv, SW_HIDE);

        BOOL bQuit = FALSE;
                        
        // message loop to process user input 
        while(!bQuit) 
        { 
            DWORD dwResult = MsgWaitForMultipleObjectsEx(1, &pRC->m_hQuitEvent,
                INFINITE, QS_ALLINPUT, 0);

            switch (dwResult)
            {
                case WAIT_OBJECT_0:
                {
                    bQuit = TRUE;
                }
                break;
                
                case WAIT_OBJECT_0 + 1:
                {
                    MSG msg; 
                    while(PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
                    {
                        if (msg.message == WM_QUIT)
                        {
                            bQuit = TRUE;
                        }
                        else
                        {
                            TranslateMessage(&msg);
                            DispatchMessage(&msg); 
                        }
                    }
                }
                break;
            }
        } 
        DestroyWindow(pRC->m_hwndRecv);
    }

    return 0;
}


LRESULT CALLBACK RC2Kalos::WindowProc(HWND hWnd, WORD Message,
                                      WPARAM wParam, LPARAM lParam)
{
    switch(Message)
    {
        case WM_DESTROY:
            PostQuitMessage(0); 
            break;

		case KM_MSGBOX_INTERCEPT:	
			kalos_processPopupMsg((int)wParam, (int)lParam);
			break;

        case KM_KNET_RUNTIME_NOTIFY_SHUTDOWN:
            kalos_processShutdown();
            break;

        case KM_TEST_LOAD_START:
            kalos_processLoadStart();
            break;

        case KM_TEST_LOAD_PROGRAM_FAIL:
        case KM_TEST_LOAD_DEVICELIB_FAIL:
            kalos_processLoadFail();
            break;

        case KM_TEST_LOAD_PROGRAM:
            kalos_processLoadEnd();
            break;

        case KM_TEST_SET_OPERATOR:
            kalos_processSetOperatorName();
            break;

        case KM_TEST_SET_COMMENT:
            kalos_processSetComment();
            break;

        case KM_TEST_SET_USERCOMMENT:
            kalos_processSetUserComment();
            break;

        case KM_TEST_SET_LOTNUM:
            kalos_processSetLotNum();
            break;

        case KM_TEST_SET_DEVICE:
            kalos_processSetDeviceName();
            break;

        case KM_TEST_RESULT:
            kalos_processTestResult();
            break;

        case KM_TEST_PAUSE_AUTOTEST:
            kalos_processPause();
            break;

        case KM_TEST_RESUME_AUTOTEST:
            kalos_processResume();
            break;

        case KM_TEST_SET_ALARM:
            kalos_processSetYieldAlarm();
            break;

        case KM_TEST_CLEAR_ALARM:
            kalos_processClearYieldAlarm();
            break;

        case KM_TEST_ERROR:
            kalos_processSetRuntimeErrorAlarm();
            break;

        case KM_TEST_START_OF_WAFER:
            kalos_processStartOfWafer(wParam);
            break;

        case KM_TEST_END_OF_WAFER:
            kalos_processEndOfWafer();
            break;

        case KM_TEST_END_OF_LOT:
            kalos_processEndOfLot();
            break;

        case KM_TEST_ABORT_TESTING:
            kalos_processAbort();
            break;
    }

    return CallWindowProc(m_lpfnOldWndProc, hWnd, Message, wParam, lParam);
}

LRESULT CALLBACK WindowProcHelper(HWND hWnd, WORD Message,
                                  WPARAM wParam, LPARAM lParam)
{
    // Get a RC2Kalos pointer associated with this window
	RC2Kalos* pRC = (RC2Kalos*)GetWindowLong(hWnd, GWL_USERDATA);
	assert(pRC);
	
    // Redirect messages to the window procedure of the associated window
	return pRC->WindowProc(hWnd, Message, wParam, lParam);
}

LRESULT CALLBACK CBTProc(int code, WPARAM wParam, LPARAM lParam)
{
    // The CBT hook procedure
    // It is called during CreateWindow call before WindowProc receives any messages
    // Its job is to set per-window RC2Kalos pointer to the one passed through 
    // lpParam to CreateWindow

	if (code != HCBT_CREATEWND) 
    {
		return 0;
	}
	// Grab a pointer passed to CreateWindow as lpParam
	std::pair<RC2Kalos*, HHOOK>* pVal = (std::pair<RC2Kalos*, HHOOK>*) 
        LPCBT_CREATEWND(lParam)->lpcs->lpCreateParams;
    
    if(pVal)
    {
        // Only handle this window if it wasn't handled before, 
        // to prevent re-hooking windows when CreateWindow is called recursively
	    // ie, when we create windows from a WM_CREATE handler
	    if (pVal->first) 
        {
		    // Stash the associated RC2Kalos pointer, 
            // which is the first member of the pair, 
            // into per-window data area
		    SetWindowLong((HWND)wParam, GWL_USERDATA, (long) pVal->first);
		    
            // Mark this window as handled
		    pVal->first = 0;
	    }
	    // Call the next hook in chain, using the second member of the pair
	    return CallNextHookEx(pVal->second, code, wParam, lParam);
    }
    else
    {
        return 0;
    }
}

int RC2Kalos::kalos_checkCoreSoftware(void* pvParam, Event* pEvent)
{
    RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);

//we use undesired "goto" in this function since it is easier to understand
//how this function works and it is more effective in this case.
startCheck:
    
	//reset the shutdown flag
	pRC->m_bIsShutdownReceived = false;

    // we need to wait until TTarget creates a mutex
    bool    bIsTTargetExist = false;
    HANDLE  hMutex_ttarget  = NULL;
        
    while (!bIsTTargetExist)
    {
        if ((hMutex_ttarget = OpenMutex(MUTEX_ALL_ACCESS, FALSE, MUT_TTARGET)))
        {
            bIsTTargetExist = true;
            CloseHandle(hMutex_ttarget);
        }

        if (pRC->m_bExit)
        {
            return 1;
        }

        Sleep(MUTEX_WAIT_TIMEOUT);
    }   
    
    //Change process state and notify host
    if (pRC->m_CurProcessState == WORKSTATION_READY &&
        pRC->canSwitchTo(INIT))
    {
        pRC->setProcessStateTriggerEvent(TRG_START_EXEC_BEGIN);
        pRC->switchTo(INIT);
    }

    bool    bIsFPanelExist  = false;
    HANDLE  hMutex_fpanel   = NULL;

    //waiting until frontpanel is also available or
    //the ttarget is closed
    while (!bIsFPanelExist && bIsTTargetExist)
    {
        if ((hMutex_fpanel = OpenMutex(MUTEX_ALL_ACCESS, FALSE, MUT_FPANEL)))
        {
            bIsFPanelExist = true;
            CloseHandle(hMutex_fpanel);
        }
       
        //we still need to check TTARGET mutex
        if ((hMutex_ttarget = OpenMutex(MUTEX_ALL_ACCESS, FALSE, MUT_TTARGET)))
        {
            CloseHandle(hMutex_ttarget);
        }
        else
        {
            bIsTTargetExist = false;            
        }
        
        if (pRC->m_bExit)
        {
            return 1;
        }

        Sleep(MUTEX_WAIT_TIMEOUT);
    }
    
    //if both mutexes are exists, connecting runtime
    if (bIsTTargetExist && bIsFPanelExist)
    {
        //wait a little until front panel is ready
        Sleep(500);
        if (pRC->knet_ConnectRuntime(pRC->m_hwndRecv))
        {
            Sleep(500);
            //Change process state and notify host
            if (pRC->m_CurProcessState == INIT &&
                pRC->canSwitchTo(IDLE))
            {
				pRC->kalos_updateTesterInfo();

                pRC->setProcessStateTriggerEvent(TRG_START_EXEC_END);
                pRC->switchTo(IDLE);
                
       
//we use undesired "goto" in this function since it is easier to understand
//how this function works and it is more effective in this case.                
startWatch:
                //WATCHDOG
                bool bIsFPanelNotExist  = false;

                while (!bIsFPanelNotExist)
                {
                    Sleep(MUTEX_WAIT_TIMEOUT);

                    if (!(hMutex_fpanel = OpenMutex(MUTEX_ALL_ACCESS, FALSE, MUT_FPANEL)))
                    {
                        bIsFPanelNotExist = true;
                    }
                    else
                    {
                        CloseHandle(hMutex_fpanel);
                    }
                    
                    if (pRC->m_bExit)
                    {
                        return 1;
                    }
                }

				if((!pRC->m_bIsShutdownReceived && pRC->m_CurProcessState == IDLE) ||
					pRC->m_CurProcessState != IDLE)
				{
					pRC->kalos_processSetCoreSoftwareAlarm();
				}

                if ((pRC->m_CurProcessState == IDLE ||
                     pRC->m_CurProcessState == IDLE_WITH_ALARMS) &&
                     pRC->canSwitchTo(WORKSTATION_READY))
                {
                    pRC->setProcessStateTriggerEvent(TRG_STOP_EXEC_BEGIN);
				}
                
                bool bIsTTargetNotExist = false;
                while (bIsFPanelNotExist && !bIsTTargetNotExist)
                {
                    if ((hMutex_fpanel = OpenMutex(MUTEX_ALL_ACCESS, FALSE, MUT_FPANEL)))
                    {
                        bIsFPanelNotExist = false;
                        CloseHandle(hMutex_fpanel);
                    }
    
                    if (!(hMutex_ttarget = OpenMutex(MUTEX_ALL_ACCESS, FALSE, MUT_TTARGET)))
                    {
                        bIsTTargetNotExist = true;
                    }
                    else
                    {
                        CloseHandle(hMutex_ttarget);
                    }

                    if (pRC->m_bExit)
                    {
                        return 1;
                    }

                    Sleep(MUTEX_WAIT_TIMEOUT);
                }

                if (bIsTTargetNotExist && bIsFPanelNotExist)
                {
                    if ((pRC->m_CurProcessState == IDLE ||
                         pRC->m_CurProcessState == IDLE_WITH_ALARMS) &&
                         pRC->canSwitchTo(WORKSTATION_READY))
                    {
                        pRC->setProcessStateTriggerEvent(TRG_STOP_EXEC_END);
                        pRC->switchTo(WORKSTATION_READY);
					}
                    
                    pRC->m_bStopExecCalled = false;

                    //runtime is disconnected, we need to start check
                    //core software procedure again
                    
                    goto startCheck;
                }
                else
                {
					if (pRC->m_CurProcessState == IDLE || 
						pRC->m_CurProcessState == IDLE_WITH_ALARMS)
					{
						pRC->setProcessStateTriggerEvent(TRG_STOP_EXEC_FAIL);
					}

					if(pRC->m_CurProcessState == ALARM_PAUSED)
					{
						KResetTest();
					}
					pRC->kalos_processClearCoreSoftwareAlarm();
                
                    //frontpanel is restarted, so STOP-EXEC is canceled
                    //and we need to start watchdog again
                    goto startWatch;
                }
            }
			else
			{
				if(pRC->m_CurProcessState == ALARM_PAUSED)
				{
					KResetTest();
				}
				pRC->kalos_processClearCoreSoftwareAlarm();

				goto startWatch;
			}
        }
        else
        {
            pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
                "Failed to connect K2 runtime! Check environment settings!");

            pRC->kalos_startExecFailed();
            Sleep(5000);
            
            //runtime connection was unsuccessful(probably environment settings 
            //are incorrect, we need to start check core software procedure again
            goto startCheck;
        }
    }
    else
    {
        pRC->kalos_startExecFailed();

        //TTarget was closed during waiting for FrontPanel presence
        //so the START-EXEC is failed and we need to start check core 
        //software procedure again
        goto startCheck;
    }
    
    return 0;
}


void RC2Kalos::kalos_startExecFailed()
{
    //Change process state and notify host
    if (m_CurProcessState == INIT && 
        canSwitchTo(WORKSTATION_READY))
    {
        setProcessStateTriggerEvent(TRG_START_EXEC_FAIL);
        switchTo(WORKSTATION_READY);
    }
}


bool RC2Kalos::knet_ConnectRuntime(HWND hWndReceiver)
{
    bool bRet = true;
    
    if(m_thConnectRT)
    {
        delete m_thConnectRT;
        m_thConnectRT = NULL;
    }

    m_thConnectRT = new Thread(knet_ConnectRuntimeThread, hWndReceiver);
    
    return bRet;
}

int RC2Kalos::knet_ConnectRuntimeThread(void* pvParam, Event* pEvent)
{
    HWND hWndReceiver = (HWND)pvParam;
    assert(hWndReceiver);

    if (KConnectRuntime() == K_OKAY)
    {
        KNotifyEvents(hWndReceiver);
        KNotifyShutdown(hWndReceiver);
    }

    return 0;
}

void RC2Kalos::knet_ShutdownExecutive()
{
    
    KSendAppShutdown();
    
    HWND hWnd;

    if ((hWnd = FindWindow(NULL, _T("Target Manager Viewer"))))
    {
        PostMessage(hWnd, KM_CLOSE_TTARGET, 0, 0);
    }
}

void RC2Kalos::kalos_processPopupMsg(int iMsgOffset, int iMsgSize)
{
	char szMsg[4096];
	char szTitle[1024];

	KGetPopupMsg(iMsgOffset, iMsgSize, szMsg, szTitle);
	
	m_pEquipCntl->getLog()->add(DiagL03, "RC2K", szMsg);
}

void RC2Kalos::kalos_processShutdown()
{
    if(!m_bIsShutdownReceived)
    {
        m_bIsShutdownReceived = true;   
	    m_pEquipCntl->getLog()->add(DiagL03, "RC2K", "Runtime shutdown received");
    }
}

void RC2Kalos::kalos_updateTesterInfo(bool bGetHardwareInfo)
{

	try
	{
		//Getting the software version
		LPCTSTR kSoftwareVersion = (LPCTSTR)KGetKnetVersion();

		m_pEquipCntl->setVarValue("KalosSoftwareVersion", kSoftwareVersion, 
			strlen(kSoftwareVersion));

			
		if(bGetHardwareInfo)
		{
			//Getting the ProbeCard ID
			char szSerial[DIB_SERIAL_LEN + 1];

			KSearchDib();
			int nRet = DibGetSerial(0, szSerial, sizeof(szSerial));
		
			//NVM doesn't exist
			if (nRet == -1)
			{
				m_pEquipCntl->setVarValue("ProbeCardID", "N/A", 3);
			}
			else
			{
				if (!strcmp(szSerial, _T("\0")))
				{
					m_pEquipCntl->setVarValue("ProbeCardID", "N/A", 3);
				}
				else
				{
					m_pEquipCntl->setVarValue("ProbeCardID", szSerial, strlen(szSerial));
				}
			}

			//Getting the hardware version
			LPCTSTR kSystemName = (LPCTSTR)CfgGetSystemName(NULL);

			if (strcmp(kSystemName, "\0"))
			{
				m_pEquipCntl->setVarValue("KalosHardwareVersion", kSystemName, 
					strlen(kSystemName));
			}
			else
			{
				m_pEquipCntl->setVarValue("KalosHardwareVersion", "N/A", 3);
			}
		}
		else
		{
			m_pEquipCntl->setVarValue("ProbeCardID", "N/A", 3);
			m_pEquipCntl->setVarValue("KalosHardwareVersion", "N/A", 3);
		}

		//Getting the host ID
		char szHostName[65];
		int retv = gethostname(szHostName, 64);
		if (retv)
		{
			m_pEquipCntl->setVarValue("KalosTesterID", "N/A", 3);
		}
		else
		{
			m_pEquipCntl->setVarValue("KalosTesterID", szHostName, strlen(szHostName));
		}
	}
	catch(CGEMErr& e)
	{
		m_pEquipCntl->getLog()->add(PrgError, "RC2C", e.what());
	}
}

void RC2Kalos::kalos_processLoadStart()
{
    if (m_CurProcessState == IDLE && canSwitchTo(SETTING_UP))
    {
        setProcessStateTriggerEvent(TRG_PP_SELECT_BEGIN);
        switchTo(SETTING_UP);
    }
    else
    {
        //if program is reloaded in states other than IDLE sending of 
        //stop is needed before load in order to switch to IDLE state
        if(strcmp(KGetCurrentProgramName(),"") != 0)
        {
            setProcessStateTriggerEvent(TRG_STOP_BEGIN);
            switchTo(STOPPING);
            
            setProcessStateTriggerEvent(TRG_STOP_END);
            switchTo(IDLE);
            
            setProcessStateTriggerEvent(TRG_PP_SELECT_BEGIN);
            switchTo(SETTING_UP);
        }
    }   
}

void RC2Kalos::kalos_processLoadFail()
{
    if (canSwitchTo(IDLE))
    {
        setProcessStateTriggerEvent(TRG_PP_SELECT_FAIL);
        switchTo(IDLE);

        kalos_setPPVar(NULL);
        m_sPPExecName.erase();
    }   
}

void RC2Kalos::kalos_processLoadEnd()
{
    DI_DEVICE_INFO devinfo;

    int iDevInfo = KGetDeviceInfo(&devinfo);
    
    //const char* pszPrgName = KGetCurrentProgramName();
    //if (_tcscmp(pszPrgName, "\0") != 0 &&
    //    iDevInfo == K_OKAY &&
    //    _tcscmp(devinfo.model, "Simulation") != 0)

    if (iDevInfo == K_OKAY && 
        (devinfo.type == DI_PROBER || devinfo.type == DI_HANDLER) &&
        devinfo.testMode == DI_AUTO_TEST)
    {
        if (canSwitchTo(READY))
        {
            setProcessStateTriggerEvent(TRG_PP_SELECT_END);
            switchTo(READY);
            
            /*
            const char* pszPPName = KGetCurrentProgramName();
            const char* pszPPSelection = KGetKpjSelection();

            //need to set GemPPExecName variable
            char* pszNameConfig = new char[strlen(pszPPName) + 
                strlen(pszPPSelection) + 2];
            
            sprintf(pszNameConfig, "%s %s", pszPPName, pszPPSelection);

            m_pEquipCntl->getLog()->add(DiagL03, "RC2K", 
                "Test program '%s' is loaded", pszNameConfig);

            */

            kalos_setPPVar(m_sPPExecName.c_str());
            m_sPPExecName.erase();
            
            //delete[] pszNameConfig;
        }
    }
    else
    {
        if (canSwitchTo(IDLE))
        {
            setProcessStateTriggerEvent(TRG_PP_SELECT_FAIL);
            switchTo(IDLE);
                        
            KGemUnloadProgram();

            kalos_setPPVar(NULL);
        }
    }
}

void RC2Kalos::kalos_processSetOperatorName()
{
    const char* pszValue = KGetOperator();
    
    try
    {
        m_pEquipCntl->setVarValue("OperatorName", 
            pszValue, strlen(pszValue));
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error setting 'OperatorName' value: %s", E.what());
    }
}

void RC2Kalos::kalos_processSetComment()
{
    const char* pszValue = KGetComment();
    
    try
    {
        m_pEquipCntl->setVarValue("Comment", 
            pszValue, strlen(pszValue));
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error setting 'Comment' value: %s", E.what());
    }
}

void RC2Kalos::kalos_processSetUserComment()
{
    const char* pszValue = KGetUserComment();
    
    try
    {
        m_pEquipCntl->setVarValue("UserComment", 
            pszValue, strlen(pszValue));
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error setting 'UserComment' value: %s", E.what());
    }
}

void RC2Kalos::kalos_processSetLotNum()
{
    const char* pszValue = KGetLotNum();
    
    try
    {
        m_pEquipCntl->setVarValue("LotID", 
            pszValue, strlen(pszValue));
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error setting 'LotID' value: %s", E.what());
    }
}

void RC2Kalos::kalos_processSetDeviceName()
{
    const char* pszValue = KGetDevice();
    
    try
    {
        m_pEquipCntl->setVarValue("DeviceName", 
            pszValue, strlen(pszValue));
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error setting 'DeviceName' value: %s", E.what());
    }
}

void RC2Kalos::kalos_processTestResult()
{
    if ((m_CurProcessState == READY) &&
         canSwitchTo(WORKING))
    {
        setProcessStateTriggerEvent(TRG_START_BEGIN);

		DI_DEVICE_INFO devinfo;
		int ret;
		if((ret = KGetDeviceInfo(&devinfo)) == K_OKAY &&
			_tcscmp(devinfo.model, "Simulation") != 0)
		{
			if (canSwitchTo(WORKING))
			{
                setProcessStateTriggerEvent(TRG_START_END);
				switchTo(WORKING);
			}
		}
		else
		{
			if (canSwitchTo(ALARM_PAUSED))
			{
                setProcessStateTriggerEvent(TRG_START_FAIL);
                switchTo(ALARM_PAUSED);
			}
		}
    }
}

void RC2Kalos::kalos_processPause()
{
    if ((m_CurProcessState == SETTING_UP ||
         m_CurProcessState == READY ||
         m_CurProcessState == WORKING ||
         m_CurProcessState == END_OF_TEST) &&
         canSwitchTo(PAUSING))
    {
        setProcessStateTriggerEvent(TRG_PAUSE_BEGIN);
        switchTo(PAUSING);
            
        // wait until pause finished
        // 
        module_set mset;

        bool bOK = false;
        while(!bOK)
        {
            mset = KGetFPModuleMaskSet();
            if (KSetModuleMask(mset) == K_OKAY)
            {
                bOK = true;
            }
            Sleep(MODULES_POOL_TIMEOUT);
        }

        //pause is finished
        if (canSwitchTo(PAUSED))
        {
            setProcessStateTriggerEvent(TRG_PAUSE_END);
            switchTo(PAUSED);
        }
    }
}

void RC2Kalos::kalos_processResume()
{
    if ((m_CurProcessState == PAUSED) &&
         canSwitchTo(CHECKING))
    {
        setProcessStateTriggerEvent(TRG_RESUME_BEGIN);
        switchTo(CHECKING);

        if (canSwitchTo(WORKING) ||
            canSwitchTo(SETTING_UP) || 
            canSwitchTo(READY) ||
            canSwitchTo(END_OF_TEST))
        {
            setProcessStateTriggerEvent(TRG_RESUME_END);
            switchTo(m_PrevProcessingState);
        }

        if (!KBusyTesting())
        {
            if(canSwitchTo(END_OF_TEST))
            {
                switchTo(END_OF_TEST);
                switchTo(READY);
            }
        }
    }
}

void RC2Kalos::kalos_processSetYieldAlarm()
{
    try
    {
        m_pEquipCntl->setAlarm("YieldMonitor");
		switchTo(ALARM_PAUSED);
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error setting 'YieldMonitor' alarm: %s", E.what());
    }
}

void RC2Kalos::kalos_processClearYieldAlarm()
{
    try
    {
        m_pEquipCntl->clearAlarm("YieldMonitor");
		switchTo(PAUSED);
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error clearing 'YieldMonitor' alarm: %s", E.what());
    }
}

void RC2Kalos::kalos_processSetRuntimeErrorAlarm()
{
    try
    {
        m_pEquipCntl->setAlarm("RuntimeError");
		if(m_CurProcessState == IDLE)
		{
			switchTo(IDLE_WITH_ALARMS);
		}
		else
		{
			switchTo(ALARM_PAUSED);
		}
		m_bRuntimeErrorAlarm = true;
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error setting 'RuntimeError' alarm: %s", E.what());
    }
}

void RC2Kalos::kalos_processSetCoreSoftwareAlarm()
{
	try
    {
        m_pEquipCntl->setAlarm("CoreSoftware");
		if(m_CurProcessState == IDLE)
		{
			switchTo(IDLE_WITH_ALARMS);
		}
		else
		{
			switchTo(ALARM_PAUSED);
		}
		m_bRuntimeErrorAlarm = true;
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error setting 'CoreSoftware' alarm: %s", E.what());
    }
}

void RC2Kalos::kalos_processClearCoreSoftwareAlarm()
{
    try
    {
        m_pEquipCntl->clearAlarm("CoreSoftware");
		switchTo(IDLE);
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2K", 
            "Error clearing 'CoreSoftware' alarm: %s", E.what());
    }
}

void RC2Kalos::kalos_processStartOfWafer(WPARAM wParam)
{
    if(wParam == -1)
    {
        setProcessStateTriggerEvent(TRG_LOT_START);
    }
    else
    {
        setProcessStateTriggerEvent(TRG_WAFER_START);
    }
}

void RC2Kalos::kalos_processEndOfWafer()
{
    setProcessStateTriggerEvent(TRG_WAFER_END);
}

void RC2Kalos::kalos_processEndOfLot()
{
    setProcessStateTriggerEvent(TRG_WAFER_END);

    if(canSwitchTo(END_OF_TEST))
    {
        switchTo(END_OF_TEST);
        switchTo(READY);
    }
}

void RC2Kalos::kalos_processAbort()
{
    if ((m_CurProcessState == SETTING_UP ||
         m_CurProcessState == READY ||
         m_CurProcessState == WORKING ||
         m_CurProcessState == END_OF_TEST ||
         m_CurProcessState == CHECKING ||
         m_CurProcessState == PAUSING ||
         m_CurProcessState == PAUSED ||
         m_CurProcessState == ALARM_PAUSED || 
		 m_CurProcessState == STOPPING))
    {
		if(m_bIsAbortCalled)
		{
            setProcessStateTriggerEvent(TRG_ABORT_BEGIN);
			switchTo(ABORTING);
		}
		else
		{
            setProcessStateTriggerEvent(TRG_STOP_BEGIN);
			switchTo(STOPPING);
		}
        
		if(!m_bIsShutdownReceived)
		{
			//wait until stop operation finished
			bool bModuleStop        = false;
			bool bAllModulesStop    = false;

			module_set mset = KGetFPModuleMaskSet();
			while (!bAllModulesStop)
			{
				bAllModulesStop = true;
				for (int i = 0; i < MAX_MODULES; i++)
				{
					if(MODULE_ISSET(&mset,i))
					{
						if(KGetState(i) == TestEnd)
						{
							bModuleStop = true;
						}
						else
						{
							bModuleStop = false;
						}
						bAllModulesStop = bAllModulesStop && bModuleStop;
						Sleep(MODULES_POOL_TIMEOUT);
					} 
				}
			}
		}

        if (canSwitchTo(IDLE))
        {
            if(m_bIsAbortCalled)
			{
				setProcessStateTriggerEvent(TRG_ABORT_END);
			}
			else
			{
				setProcessStateTriggerEvent(TRG_STOP_END);
			}
            m_bIsAbortCalled = false;
            switchTo(IDLE);    
		}

        KGemUnloadProgram();
    
        //need to set GemPPExecName variable
        kalos_setPPVar(NULL);
    }
	else if(m_CurProcessState == IDLE_WITH_ALARMS)
	{
		switchTo(IDLE);	
	}

	if(m_bRuntimeErrorAlarm)
	{
		m_pEquipCntl->clearAlarm("RuntimeError");
		m_bRuntimeErrorAlarm = false;
	}
}

void RC2Kalos::kalos_setPPVar(const char* pszValue)
{
    try
    {
        if(pszValue == NULL)
        {
            m_pEquipCntl->setVarValue("GemPPExecName", 
                NULL, 0);
        }
        else
        {
            m_pEquipCntl->setVarValue("GemPPExecName", 
                pszValue, strlen(pszValue));
        }
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2V", 
            "Error setting 'GemPPExecName' value: %s", E.what());
    }
}

bool RC2Kalos::kalos_getModulesSet(ModulesSet& mset)
{
    char buffer[MAX_MODULE_MASK_LENGTH];

    const char* pszFileName = m_pEquipCntl->getDeviceConfigFileName();
    UINT nActualLength = GetPrivateProfileString("MODULES",
                                                 "ActiveModuleMask",
                                                 NULL, 
                                                 buffer, 
                                                 MAX_MODULE_MASK_LENGTH, 
                                                 pszFileName);
    if(nActualLength)
    {
        // Check of symbols
        for (char* pCheckBuffer = buffer; *pCheckBuffer != NULL; pCheckBuffer++)
        {
            if (isspace(*pCheckBuffer) || isdigit(*pCheckBuffer))
            {
                continue;
            }
            else if (isalpha(*pCheckBuffer) && 
                (*pCheckBuffer >= 'A' && *pCheckBuffer <= 'F') || 
                (*pCheckBuffer >= 'a' && *pCheckBuffer <= 'f')) 
            {
                continue;
            }
            else
            {
                int iErrorCharacter = pCheckBuffer - buffer;
                return FALSE;
            }
        }
        
        //  Get module mask values
        char* pBuffer = buffer;
        int nFieldCount = 0;
        size_t iSize = sizeof(mset.ActiveModuleMask[0]) * MAX_MODULES;
        memset(mset.ActiveModuleMask, 0, iSize);
        
        for (UINT i = 0; i < MAX_MODULES; i++)  
        {
            char subBuffer[MAX_MODULE_MASK_LENGTH];
            int inf = 0; 
            int il = sscanf(pBuffer,"%s%n", subBuffer, &inf);
            int iLength = strlen(subBuffer);

            if( iLength > 8)    // According to 32 bits
            {
                return FALSE;
            }

            UINT uValue;
            sscanf(subBuffer,"%Xl", &uValue);
            mset.ActiveModuleMask[i] = uValue;
            nFieldCount++;
            pBuffer += inf;
            
            while( *pBuffer==' ' || *pBuffer=='\t')
            {
                pBuffer++;
            }
            if( strlen(pBuffer) == 0 )
            {
                break;
            }
        }

        mset.MaskSize = nFieldCount;
    }
    else
    {
        mset.MaskSize = 0;
    }
    
    return TRUE;   
}

eHCACK RC2Kalos::kalos_cmdGoRemote()
{
    eHCACK ret = HCACK_OTHER;

    if (m_pEquipCntl->getControlState() == cgOnlineRemote)
    {
        //do not process command if state is already remote
        ret = HCACK_REJECT;
    }
    else
    {
        KEnablePopupIntercept(TRUE);
        eCGStateErr stateRet = m_pEquipCntl->goRemote();
		if(stateRet == cgSE_OK)
		{
			ret = HCACK_OK;
		}
		else
		{
			m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
				CGStatesDesc::getStateErrDesc(stateRet));
		}
    }
   
    return ret;
}

eHCACK RC2Kalos::kalos_cmdGoLocal()
{
    eHCACK ret = HCACK_OTHER;

    if (m_pEquipCntl->getControlState() == cgOnlineLocal)
    {
        //do not process command if state is already remote
        ret = HCACK_REJECT;
    }
    else
    {
        KEnablePopupIntercept(FALSE);
        eCGStateErr stateRet = m_pEquipCntl->goLocal();
		if(stateRet == cgSE_OK)
		{
			ret = HCACK_OK;
		}
		else
		{
			m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
				CGStatesDesc::getStateErrDesc(stateRet));
		}
    }
   
    return ret;
}

eHCACK RC2Kalos::kalos_cmdStartExec()
{
    eHCACK ret = HCACK_OTHER;

    if (m_CurProcessState == WORKSTATION_READY &&
        canSwitchTo(INIT))
    {
        try
        {
            if (m_thStartExec)
            {
                delete m_thStartExec;
                m_thStartExec = NULL;
            }

            m_thStartExec = new Thread(kalos_cmdStartExecThread, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in kalos_cmdStartExec function, sync object error");
        }
    }
    else if (m_CurProcessState == IDLE)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}



int RC2Kalos::kalos_cmdStartExecThread(void* pvParam, Event* pEvent)
{
    RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);


    pRC->setProcessStateTriggerEvent(TRG_START_EXEC_BEGIN);
    pRC->switchTo(INIT);

    //  StartExec procedure
    //
    //  First of all we need to run a TTarget.exe process, 
    //  then we will run a thread, which will run until all 
    //  modules are ready. This thread will signal a calling thread 
    //  that all targets are ready. At the end we need to 
    //  start FrontPanel
    
    //determine how much modules comprise the system
    pRC->kalos_getModulesSet(pRC->m_ModulesSet);

    TCHAR szKalosBin[MAX_PATH + 1];
    TCHAR szTTarget[MAX_PATH + 1];
    TCHAR szFPanel[MAX_PATH + 1];
    
    GetEnvironmentVariable("KALOS_BIN", szKalosBin, MAX_PATH);
    
    _tcscpy(szTTarget, szKalosBin);
    _tcscat(szTTarget, _T("\\TTarget.exe"));

    _tcscpy(szFPanel, szKalosBin);
    _tcscat(szFPanel, _T("\\FrntPanel.exe"));

    STARTUPINFO si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);

    PROCESS_INFORMATION pi;

    if(!CreateProcess(szTTarget, NULL, NULL, NULL,
        FALSE, DETACHED_PROCESS | NORMAL_PRIORITY_CLASS, 
        NULL, NULL, &si, &pi))
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, 
            "RC2C", "Unable to spawn TTarget.exe process!");
        
        pRC->kalos_startExecFailed();
        return 0;
    }

    HANDLE h[2];
    HANDLE hEvent;
    //Creating events in non-signaled state
    hEvent = CreateEvent(NULL, FALSE, FALSE, _T("tgtr_fail"));
    if(!hEvent)
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, 
            "RC2C", "Unable to create event tgtr_fail!");
        pRC->knet_ShutdownExecutive();
        pRC->kalos_startExecFailed();

        return 0;
    }
    h[0] = hEvent;

    hEvent= CreateEvent(NULL, FALSE, FALSE, _T("tgtr_successful"));
    if(!hEvent)
    {
        CloseHandle(h[0]);
        pRC->m_pEquipCntl->getLog()->add(PrgError, 
            "RC2C", "Unable to create event tgtr_successful!");
        pRC->knet_ShutdownExecutive();
        pRC->kalos_startExecFailed();

        return 0;
    }
    h[1] = hEvent;
    
    //tested in TargetsPoll thread
    pRC->m_bTargetPoll = true;

    //Running a thread, which will poll all targets and wait until all
    //targets are ready
    try
    {
        if(pRC->m_thTargetPoll)
        {
            delete pRC->m_thTargetPoll;
            pRC->m_thTargetPoll = NULL;
        }

        pRC->m_thTargetPoll = new Thread(pRC->kalos_targetPollThread, pRC);

        //Wait until all targets initialization is finished
        DWORD dwResult = WaitForMultipleObjects(2, h, FALSE, INFINITE);
        
		if(pRC->m_bExit)
		{
			//possibly application is closed before targets are ready
			return 0;
		}

        pRC->m_bTargetPoll = false;
        
        switch (dwResult)
        {
            case WAIT_FAILED:
            case WAIT_OBJECT_0:
				CloseHandle(h[0]);
				CloseHandle(h[1]);
              
				pRC->m_pEquipCntl->getLog()->add(PrgError, 
					"RC2C", "tgtr_fail event signalled!");
				pRC->knet_ShutdownExecutive();
				pRC->kalos_startExecFailed();
                return 0;

            case WAIT_OBJECT_0 + 1:
                break;
        }

        //Targets are ready, but we need to wait before starting FrontPanel,
        //otherwise "Module 0: unknown KNET return" message box can 
        //appear when starting FrontPanel
        Sleep(FP_START_AFTER_POOL_TIMEOUT);

        STARTUPINFO siFP;
        memset(&siFP, 0, sizeof(siFP));
        siFP.cb = sizeof(siFP);

        PROCESS_INFORMATION piFP;

        if(!CreateProcess(szFPanel, NULL, NULL, NULL,
            FALSE, DETACHED_PROCESS | NORMAL_PRIORITY_CLASS, 
            NULL, NULL, &siFP, &piFP))
        {
            CloseHandle(h[0]);
            CloseHandle(h[1]);
            
            pRC->m_pEquipCntl->getLog()->add(PrgError,
                "RC2C", "Unable to spawn FrntPanel.exe process!");
            pRC->knet_ShutdownExecutive();
            pRC->kalos_startExecFailed();
            
            return 0;
        }
    }
    catch(CGEMErr& E)
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", E.what());
    }
    
    CloseHandle(h[0]);
    CloseHandle(h[1]);

    return 0;
}

int RC2Kalos::kalos_targetPollThread(void* pvParam, Event* pEvent)
{
    RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);

    int aModules_Count = pRC->m_ModulesSet.MaskSize;
    module_set m_set;

    BOOL bIsAllInit = FALSE;
    while(!bIsAllInit && pRC->m_bTargetPoll)
    {
        KGetActiveModuleMaskSet(&m_set);
        
        BOOL bTargets = TRUE;
        
        for(int i = 0; i < MAX_MODULES; i++)
        {
            bool n1 = !RC2_MODISSET(&pRC->m_ModulesSet, i);
            bool n2 = !MODULE_ISSET(&m_set, i);

            bTargets = bTargets && (n1 == n2);
        }
        if (bTargets)
        {
            bIsAllInit = TRUE;
        }

        if (pRC->m_bExit)
        {
            break;
        }

        Sleep(TARGET_POOL_TIMEOUT);
    }
        
        
    if (bIsAllInit)
    {
        //Opening already existing handle
        HANDLE hEvent = OpenEvent(EVENT_MODIFY_STATE, FALSE, 
            _T("tgtr_successful"));

        if(GetLastError() == ERROR_SUCCESS)
        {
            SetEvent(hEvent);
        }
    }
    else
    {
        //Opening already existing handle
        HANDLE hEvent = OpenEvent(EVENT_MODIFY_STATE, FALSE, 
            _T("tgtr_fail"));
        
        if(GetLastError() == ERROR_SUCCESS)
        {
            SetEvent(hEvent);
        }
    }
        
    return 0;
}

eHCACK RC2Kalos::kalos_cmdStopExec()
{
    eHCACK ret = HCACK_OTHER;

    if ((m_CurProcessState == IDLE ||
         m_CurProcessState == IDLE_WITH_ALARMS) &&
         canSwitchTo(WORKSTATION_READY) && !m_bStopExecCalled)
    {
        try
        {
            //this flag will prevent from  reentry to this function if previously
            //this function was called. Flag will reset in appropriate thread 
            //function when operation is finish or in the following catch block.
            m_bStopExecCalled = true;

            if (m_thStopExec)
            {
                delete m_thStopExec;
                m_thStopExec = NULL;
            }

            m_thStopExec = new Thread(kalos_cmdStopExecThread, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in kalos_cmdStopExec function, sync object error");

            m_bStopExecCalled = false;
        }
    }
    else if (m_CurProcessState == WORKSTATION_READY)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

int RC2Kalos::kalos_cmdStopExecThread(void* pvParam, Event* pEvent)
{
    RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);

    pRC->knet_ShutdownExecutive();

    return 0;
}


eHCACK RC2Kalos::kalos_cmdPPSelect(const char* pszPPName)
{
    eHCACK ret = HCACK_OTHER;
        
    if (m_CurProcessState == IDLE && canSwitchTo(SETTING_UP) &&
        !m_bStopExecCalled)
    {
        char* pszName = NULL;
        PPSelectPrm* pPrm = NULL;
        try
        {
            m_sPPExecName = pszPPName;

            //this string will be deleted in called thread
            pszName = new char[strlen(pszPPName) + 1];
            strcpy(pszName, pszPPName);

            if (m_thPPSelect)
            {
                delete m_thPPSelect;
                m_thPPSelect = NULL;
            }

            //this will be deleted in called thread
            pPrm = new PPSelectPrm;
            pPrm->pRC = this;
            pPrm->pszPPID = pszName;

            m_thPPSelect = new Thread(kalos_cmdPPSelectThread, pPrm);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncError::SyncError) 
        {
            m_sPPExecName.erase();
            
            delete[] pszName;
            delete pPrm;

            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in kalos_cmdPPSelectThread function, sync object error");
        }
    }
    else if (m_CurProcessState == SETTING_UP ||
             m_CurProcessState == READY)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

int RC2Kalos::kalos_cmdPPSelectThread(void* pvParam, Event* pEvent)
{
    PPSelectPrm* pPrm = (PPSelectPrm*)pvParam;
    assert(pPrm);

    RC2Kalos* pRC = pPrm->pRC;
    char* pszPPName = pPrm->pszPPID;

    //perform ppselect operation
    int nSize = pRC->getPPSize(pszPPName);
    char* pszBody = NULL;
    if (nSize > 0)
    {
        pszBody = new char[nSize + 1];
        memset(pszBody, 0, nSize + 1);
        if(pRC->getPPData(pszPPName, (unsigned char*)pszBody, nSize))
        {
            // tokenize the string (it should consist of two parts, kpj file full path 
            // and program selection in kpj.
            LPTSTR pszPrgName = strtok(pszBody,";\n\r");
            LPTSTR pszProgramSelection = strtok( NULL, ";\n\r");

            if (pszPrgName && pszProgramSelection)
            {
                // we don't proceed the return of KLoadProgram because we 
                // receive appropriate messages about completion of 
                // this operation
                KLoadProgram(pszPrgName, pszProgramSelection);
            }
            else
            {
                pRC->kalos_processLoadStart();
                pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                    "Can not load '%s' process program, wrong pp data", pszPPName);
                pRC->kalos_processLoadFail();
            }
        }
        else
        {
            pRC->kalos_processLoadStart();
            pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Can not load '%s' process program, pp read error", pszPPName);
            pRC->kalos_processLoadFail();
        }
    }
    else
    {
        pRC->kalos_processLoadStart();
        pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
            "Can not load '%s' process program, size error", pszPPName);
        pRC->kalos_processLoadFail();
    }
    delete[] pszBody;
    delete[] pszPPName;
    delete pPrm;
    
    return 0;
}

eHCACK RC2Kalos::kalos_cmdStart()
{
    eHCACK ret = HCACK_OTHER;
	
	if (m_CurProcessState == READY &&
		canSwitchTo(WORKING) && !m_bStartCalled)
    {
        try
        {
            //this flag will prevent from  reentry to this function if previously
            //this function was called. Flag will reset in appropriate thread 
            //function when operation is finish or in the following catch block.
            m_bStartCalled = true;

			if (m_thStart)
			{
				delete m_thStart;
				m_thStart = NULL;	
			}
            m_thStart = new Thread(kalos_cmdStartThread, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in kalos_cmdStart function, sync object error");
            
			m_bStartCalled = false;
        }
    }
    else if (m_CurProcessState == WORKING)
	{
        ret = HCACK_REJECT;
	}
    else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}
	
	return ret;
}

int RC2Kalos::kalos_cmdStartThread(void* pvParam, Event* pEvent)
{
	RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);

	int iRet = KGemStartTest();

    if(iRet != K_OKAY)
    {
        pRC->setProcessStateTriggerEvent(TRG_START_FAIL);
        
		pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
			"KGemStartTest() returned err %d", iRet);	
	}
	
	pRC->m_bStartCalled = false;    

    return 0;
}

eHCACK RC2Kalos::kalos_cmdStop()
{
    eHCACK ret = HCACK_OTHER;
	
	if ((m_CurProcessState == SETTING_UP ||
         m_CurProcessState == READY ||
         m_CurProcessState == WORKING ||
         m_CurProcessState == END_OF_TEST ||
         m_CurProcessState == CHECKING ||
         m_CurProcessState == PAUSING ||
         m_CurProcessState == PAUSED ||
         m_CurProcessState == ALARM_PAUSED) &&
         canSwitchTo(STOPPING))
    {
        try
        {
			if (m_thStop)
			{
				delete m_thStop;
				m_thStop = NULL;	
			}

			m_bIsAbortCalled = false;

            m_thStop = new Thread(kalos_cmdStopThread, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in kalos_cmdStop function, sync object error");
        }
    }
    else if (m_CurProcessState == STOPPING)
	{
        ret = HCACK_REJECT;
	}
    else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}
	
	return ret;
}

int RC2Kalos::kalos_cmdStopThread(void* pvParam, Event* pEvent)
{
	RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);

    /*
    if(pRC->m_bIsAbortCalled)
    {
        pRC->setProcessStateTriggerEvent(TRG_ABORT_BEGIN);
    }
    else
    {
        pRC->setProcessStateTriggerEvent(TRG_STOP_BEGIN);
    }
    */
    
    if (pRC->m_CurProcessState == PAUSED)
	{
		KGemResumeAutotesting();
	}

    if(KResetTest() != K_OKAY)
	{
        if(pRC->m_bIsAbortCalled)
        {
            pRC->setProcessStateTriggerEvent(TRG_ABORT_FAIL);
        }
        else
        {
            pRC->setProcessStateTriggerEvent(TRG_STOP_FAIL);
        }
		
        pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
			"Error performing KResetTest()");	
	}
	else
	{
		pRC->m_bStartCalled = false;
	}

    return 0;
}

eHCACK RC2Kalos::kalos_cmdAbort()
{
    eHCACK ret = HCACK_OTHER;
	
	if ((m_CurProcessState == SETTING_UP ||
         m_CurProcessState == READY ||
         m_CurProcessState == WORKING ||
         m_CurProcessState == END_OF_TEST ||
         m_CurProcessState == CHECKING ||
         m_CurProcessState == PAUSING ||
         m_CurProcessState == PAUSED ||
         m_CurProcessState == ALARM_PAUSED || 
		 m_CurProcessState == STOPPING) &&
         canSwitchTo(ABORTING))
    {
        try
        {
			if (m_thAbort)
			{
				delete m_thAbort;
				m_thAbort = NULL;	
			}

			m_bIsAbortCalled = true;
            m_thAbort = new Thread(kalos_cmdStopThread, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in kalos_cmdAbort function, sync object error");
        }
    }
    else if (m_CurProcessState == ABORTING)
	{
        ret = HCACK_REJECT;
	}
    else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}
	
	return ret;
}

eHCACK RC2Kalos::kalos_cmdPause()
{
    eHCACK ret = HCACK_OTHER;
    if ((m_CurProcessState == WORKING) &&
		 canSwitchTo(PAUSING))
    {
        try
        {
			if (m_thPause)
			{
				delete m_thPause;
				m_thPause = NULL;	
			}
            m_thPause = new Thread(kalos_cmdPauseThread, this);
            ret = HCACK_DEFERRED_RUN;
		}
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in kalos_cmdPause function, sync object error");
        }
    }
    else if (m_CurProcessState == PAUSING ||
			 m_CurProcessState == PAUSED)
	{
        ret = HCACK_REJECT;
	}
    else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}

    return ret;
}

int RC2Kalos::kalos_cmdPauseThread(void* pvParam, Event* pEvent)
{
	RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);

	KGemPauseAutotesting();

	return 0;
}

eHCACK RC2Kalos::kalos_cmdResume()
{
    eHCACK ret = HCACK_OTHER;
    if ((m_CurProcessState == PAUSED) &&
		 canSwitchTo(CHECKING))
    {
        try
        {
			if (m_thResume)
			{
				delete m_thResume;
				m_thResume = NULL;	
			}
            m_thResume = new Thread(kalos_cmdResumeThread, this);
            ret = HCACK_DEFERRED_RUN;
		}
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in kalos_cmdResume function, sync object error");
        }
    }
    else if (m_CurProcessState == CHECKING)
	{
        ret = HCACK_REJECT;
	}
    else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}

    return ret;
}

int RC2Kalos::kalos_cmdResumeThread(void* pvParam, Event* pEvent)
{
	RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);

	KGemResumeAutotesting();

	return 0;
}

eHCACK RC2Kalos::kalos_cmdCalibrate()
{
	eHCACK ret = HCACK_OTHER;
    if ((m_CurProcessState == IDLE))
    {
        try
        {
			if (m_thCalibrate)
			{
				delete m_thCalibrate;
				m_thCalibrate = NULL;	
			}
            m_thCalibrate = new Thread(kalos_cmdCalibrateThread, this);
            ret = HCACK_DEFERRED_RUN;
		}
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                "Error in kalos_cmdCalibrate function, sync object error");
        }
    }
    else if (m_CurProcessState == CHECKING)
	{
        ret = HCACK_REJECT;
	}
    else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}

    return ret;
}

int RC2Kalos::kalos_cmdCalibrateThread(void* pvParam, Event* pEvent)
{
	RC2Kalos* pRC = (RC2Kalos*)pvParam;
    assert(pRC);

	bool bRet = false;
	
	pRC->setProcessStateTriggerEvent(TRG_CALIBRATE_BEGIN);
		
	if (KSearchDib() == K_OKAY)
	{
		if(!KBusyTesting())
		{
			module_set mset_FP = KGetFPModuleMaskSet();
			module_set mset_DibCal;
			int kdib = KExecDIBCal(&mset_DibCal);
			if(kdib == K_OKAY)
			{
				if (mset_FP.modules_count == mset_DibCal.modules_count)
				{
					module_set mset_DibCalPassed;
					kdib = KCheckDIBCal(&mset_DibCal,&mset_DibCalPassed);
					if (kdib == K_OKAY)
					{
						if (mset_FP.modules_count == mset_DibCalPassed.modules_count)
						{
							bRet = true;
						}
					}
					else
					{
						pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
							"Error in kalos_cmdCalibrateThread function, KCheckDIBCal() failed");
					}
				}
			}
			else
			{
				pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
					"Error in kalos_cmdCalibrateThread function, KExecDIBCal() failed");
			}
		}
		else
		{
			pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
				"Error in kalos_cmdCalibrateThread function, busy testing");
		}
	}
	else
	{
		pRC->m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
			"Error in kalos_cmdCalibrateThread function, KSearchDib() failed");
	}

	if (bRet)
	{
		pRC->setProcessStateTriggerEvent(TRG_CALIBRATE_END);
	}
	else
	{
		pRC->setProcessStateTriggerEvent(TRG_CALIBRATE_FAIL);
	}
	return bRet;
}

bool RC2Kalos::fillProcessStateDesc(const char* pszDescValues)
{
	bool bRet = false;
	if (pszDescValues)
	{	
		char* pszProcessStates = new char[strlen(pszDescValues) + 1];
		
		strcpy(pszProcessStates, pszDescValues);

		//tokenize the pszProcessStates
		char seps[]   = " ,;\t\n\r";
		char *tokenPS;
		tokenPS = strtok(pszProcessStates, seps);

		std::list<std::string> lstProcessStates;
    
		while (tokenPS != NULL)
		{
			//Reading ID and Process State
			lstProcessStates.push_back(tokenPS);
			//Get next ID and Process State
			tokenPS = strtok(NULL, seps);
		}
   
	    delete[] pszProcessStates;
	
		std::list<std::string>::iterator iter;

		char sep[]   = ":";

		char szProcessState[MAX_PROCESS_STATE_STR + 1];

		for(iter = lstProcessStates.begin(); 
			iter != lstProcessStates.end(); 
			++iter)
		{
			strncpy(szProcessState, (*iter).c_str(), MAX_PROCESS_STATE_STR);
			tokenPS = strtok(szProcessState, sep);

			int iID = atoi(tokenPS);
			tokenPS = strtok(NULL, sep);

			std::string sName = tokenPS;

			m_mapProcessStates[sName] = iID;
		}

		bRet = true;
	}

	return bRet;
}

uint32 RC2Kalos::getProcessStateID(const char* pszDescValues)
{
	uint32 uiRet = 0;

	if (pszDescValues)
	{
		std::map<std::string, int>::iterator iter;
		iter = m_mapProcessStates.find(pszDescValues);

		if(iter != m_mapProcessStates.end())
		{
			uiRet = (*iter).second;
		}
	}
	return uiRet;
}
