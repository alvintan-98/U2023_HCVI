//-----------------------------------------------------------------------------
//
//  Workfile:       RC2Asl.cpp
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
//  Date:           25 Feb., 2005
//  Author:         Armen Margaryan
//  Comment:        Dialog appearing alarm is added.
//
//  Date:           12/7/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "StdAfx.h"
#include "RC2Asl.h"
#include "WndMsg.h"
#include "VarCfgItem.h"

#include <winsock2.h>

//see cgemaslDlg.cpp file
extern RC2Asl g_rc2asl;


void MessageFromAsl(short lparam)
{
	switch(lparam)
    {
		case START_EXEC_BEGIN:
            g_rc2asl.asl_processStartExecBegin();
            break;

		case START_EXEC_SUCCESS:
            g_rc2asl.asl_processStartExecEnd();
            break;

		case START_EXEC_FAIL:
            g_rc2asl.asl_processStartExecFail();
            break;

		case GEM_FAIL_MODE_ON:
			g_rc2asl.asl_processFailModeOn();
            break;
			
        case GEM_FAIL_MODE_OFF:
            g_rc2asl.asl_processFailModeOff();
            break;
		
		case STOP_EXEC_BEGIN:
			g_rc2asl.asl_processStopExecBegin();
            break;

		case STOP_EXEC_SUCCESS:
			g_rc2asl.asl_processStopExecEnd();
            break;

		case STOP_EXEC_FAIL:
			g_rc2asl.asl_processStopExecFail();
            break;

		case PP_SELECT_BEGIN:
			g_rc2asl.asl_processPPSelectBegin();
            break;
			
		case PP_SELECT_SUCCESS:
			g_rc2asl.asl_processPPSelectEnd();
            break;

		case PP_SELECT_FAIL:
			g_rc2asl.asl_processPPSelectFail();
            break;

		case NEW_LOT_BEGIN:
			g_rc2asl.asl_processNewLotBegin();
            break;

		case NEW_LOT_SUCCESS:
			g_rc2asl.asl_processNewLotEnd();
            break;

		case LOT_END:
			g_rc2asl.asl_processLotEnd();
            break;

		case LOT_CLOSE_BEGIN:
			g_rc2asl.asl_processLotCloseBegin();
            break;

		case LOT_CLOSE_SUCCESS:
			g_rc2asl.asl_processLotCloseEnd();
            break;

		case START_BEGIN:
			g_rc2asl.asl_processStartBegin();
            break;

		case START_SUCCESS:
			g_rc2asl.asl_processStartEnd();
            break;

		case START_FAIL:
			g_rc2asl.asl_processStartFail();
            break;

		case STOP_BEGIN:
			g_rc2asl.asl_processStopBegin();
            break;

		case STOP_SUCCESS:
			g_rc2asl.asl_processStopEnd();
            break;

		case STOP_FAIL:
			g_rc2asl.asl_processStopFail();
            break;

		case PAUSE_BEGIN:
			g_rc2asl.asl_processPauseBegin();
            break;

		case PAUSE_SUCCESS:
			g_rc2asl.asl_processPauseEnd();
            break;

		case PAUSE_FAIL:
			g_rc2asl.asl_processPauseFail();
            break;

		case RESUME:
			g_rc2asl.asl_processResumeBegin();
            break;

		case RESUME_FAIL:
			g_rc2asl.asl_processResumeFail();
            break;
		
		case WAFER_END:
			g_rc2asl.asl_processWaferEnd();
            break;

		case GEM_ALARM_ON:
			g_rc2asl.asl_processAlarmOn();
            break;

		case GEM_ALARM_OFF:
			g_rc2asl.asl_processAlarmOff();
            break;

		case GEM_SET_DIAL_ALARM:
			g_rc2asl.asl_processSetDialAlarm();
            break;

		case GEM_DEL_DIAL_ALARM:
			g_rc2asl.asl_processClearDialAlarm();
            break;

		case GEM_ALARM_STOP_PROG:
			g_rc2asl.asl_processAlarmStopProg();
            break;

		case GEM_IS_WAFER_TESTING:
			g_rc2asl.asl_processIsWaferTesting();
            break;

		case GEM_PROBER_CONTROL:
			g_rc2asl.asl_processProberControl();
            break;

		case GEM_AUTOSTART_ON_NEWLOT:
			g_rc2asl.asl_processAutostartOnNewLot();
            break;

		case GEM_IS_SIMPLE_TESTING:
			g_rc2asl.asl_processIsSimpleTesting();
            break;

		case GEM_IS_MANUAL_HANDLER:
			g_rc2asl.asl_processIsManualHandler();
            break;

		case GEM_ENABLE_END_LOT_WO_UPDATE:
			g_rc2asl.asl_processEnableEOLWOUpdate();
            break;

		case GEM_ASL_GO_LOCAL:
			//g_rc2asl.asl_processGoLocal();
			break;

		case GEM_ASL_GO_REMOTE:
			break;

		case GEM_ASL_GO_LOCAL_FAILED:
		case GEM_ASL_GO_REMOTE_FAILED:
			break;
		
		default:
			g_rc2asl.m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
				"UNKNOWN MESSAGE from ASL");
            break;
	}
}

void StringFromAsl(short nID, LPCTSTR sMes)
{
	switch(nID)
    {
		case GEM_STRID_ERROR_MES:
			g_rc2asl.asl_setStrVarValue("LastErrorMsg", sMes);
			break;

		case GEM_STRID_PROG_NAME:
			g_rc2asl.asl_setStrVarValue("ProgName", sMes);
			break;

		case GEM_STRID_LOTID_NAME:
			g_rc2asl.asl_setStrVarValue("LotID", sMes);
			break;

		case GEM_STRID_LIMSET_NAME:
			g_rc2asl.asl_setStrVarValue("ProgLimitSet", sMes);
			break;

		case GEM_STRID_OPERATOR_NAME:
			g_rc2asl.asl_setStrVarValue("OperatorName", sMes);
			break;

		case GEM_STRID_HANDLER_NAME:
			g_rc2asl.asl_setStrVarValue("HandlerName", sMes);
			break;

		case GEM_STRID_NEXT_SERIAL:
			g_rc2asl.asl_setStrVarValue("NextSerialNumber", sMes);
			break;
		
		case GEM_STRID_YIELD:
			g_rc2asl.asl_setStrVarValue("Yield", sMes);
			break;

		case GEM_STRID_BIN:
			g_rc2asl.asl_setStrVarValue("BinNumber", sMes);
			break;

		default:
			g_rc2asl.m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
				"UNKNOWN STRING VALUE from ASL");
			break;
	}

}

BOOL IsRemote()
{
	BOOL bRet = g_rc2asl.m_pAslCtrl->IsRemote();


	g_rc2asl.m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
				"IS REMOTE CALLED: %d", bRet);

	return bRet;	
}

RC2Asl::RC2Asl()
{
	m_pAslCtrl = NULL;

	m_bStopExecCalled = false;
	m_bLocalCalled = false;
}

RC2Asl::~RC2Asl()
{
    
}

int RC2Asl::init()
{
    int iRet = RC2ASL_UNKNOWN_ERR;
	
	std::string sVal;
	
	//getting the process states descriptions
	if (getStrVarValueByName("GemProcessStateDesc", sVal))
	{
		if (fillProcessStateDesc(sVal.c_str()))
		{
			//start ASL initialization procedure
			//1. Register callback functions
			BOOL b1 = ExportF1(&MessageFromAsl);
			BOOL b2 = ExportF2(&StringFromAsl);
			BOOL b3 = ExportF3(&IsRemote);
			if ((b1 && b2 && b3))
			{
				//2. Create control object
				m_pAslCtrl = CAslCtrl::Instate();

				//3. Check if there is a previously 
				//   established connection to ASL exist
				if(!m_pAslCtrl->IsAslActive())
				{
					//4. Init control object and prepare pipe
					//   Control object generated error message if any. 
					if(m_pAslCtrl->Init())
					{ 
						iRet = readConfig();

						if(switchTo(WORKSTATION_READY))
						{
							iRet = RC2_OK;
						}
						else
						{
							iRet = RC2ASL_PSS_ERR;
						}
					}
					else
					{
						iRet = RC2ASL_VATE_CNTL_ERR;	
					}
				}
				else
				{
					iRet = RC2ASL_VATE_STARTED_ERR;
				}
			}
			else
			{
				iRet = RC2ASL_CB_ERR;
			}
		}
		else
		{
			iRet = RC2ASL_PSI_ERR;
		}
	}
	else
	{	
		iRet = RC2ASL_PSI_ERR;
	}
	
	
    return iRet;
}

void RC2Asl::done()
{
    if (m_pAslCtrl)
    {
        m_pAslCtrl->GoLocal();
        m_pAslCtrl->Disconnect();
        m_pAslCtrl = NULL;
    }
}

int RC2Asl::readConfig()
{
	int iRet = RC2ASL_UNKNOWN_ERR;
	int iVal = 0;

	const char* pszFileName = m_pEquipCntl->getDeviceConfigFileName();
	
	//Reading the device scheme parameter from configuration file
	iVal = GetPrivateProfileInt("DEVICE_SCHEME", "Value", 
		0, pszFileName);
	
	//Setting the device scheme
	if(m_pAslCtrl->SetScheme(iVal))
	{
		m_Scheme = (Device_scheme)iVal;
		
		//Reading the autostart parameter from configuration file
		iVal = GetPrivateProfileInt("AUTOSTART", "Value", 
			0, pszFileName);

		//Setting the autostart
		if (m_pAslCtrl->SetAutoStartForNewLot(iVal))
		{
			//Reading the sendinfo parameter from configuration file
			iVal = GetPrivateProfileInt("SENDINFO", "Value", 
				0, pszFileName);

			if(m_pAslCtrl->SetStatusSendInfo(iVal))
			{
			
				char szLotID[MAX_LOTID_STR_LEN + 1];

				//Reading the default lot id parameter
				GetPrivateProfileString("DEFAULT_LOT_PARAM", "LotID", "", 
					szLotID, MAX_LOTID_STR_LEN, pszFileName);

				//Setting the lot id
				if (m_pAslCtrl->SetLotId(szLotID))
				{
					char szSubLotID[MAX_SUBLOTID_STR_LEN + 1];

					//Reading the default lot id parameter
					GetPrivateProfileString("DEFAULT_LOT_PARAM", "SubLotName", "", 
						szSubLotID, MAX_SUBLOTID_STR_LEN, pszFileName);

					//Setting the sublot id
					if (m_pAslCtrl->SetSubLotId(szSubLotID))
					{
						//Reading the wafer number parameter
						iVal = GetPrivateProfileInt("DEFAULT_LOT_PARAM", "TotalWaferNum", 
							0, pszFileName);

						//Setting the wafer number
						if(m_pAslCtrl->SetWaferNumber(iVal))
						{
							char szMisWafers[MAX_MISWAFERS_STR_LEN + 1];

							//Reading the missing wafers parameter
							GetPrivateProfileString("DEFAULT_LOT_PARAM", "MissingWafers", "", 
								szMisWafers, MAX_MISWAFERS_STR_LEN, pszFileName);
							
							//Setting the missing wafers
							if (m_pAslCtrl->SetMissingWafers(szMisWafers))
							{
								iRet = RC2_OK;
							}
							else
							{
								iRet = RC2ASL_MIS_WAF_PRM_ERR;
							}
						}
						else
						{
							iRet = RC2ASL_WAF_NUM_PRM_ERR;
						}
					}
					else
					{
						iRet = RC2ASL_SUBLOT_ID_PRM_ERR;
					}
				}
				else
				{
					iRet = RC2ASL_LOT_ID_PRM_ERR;
				}
			}
			else
			{
				iRet = RC2ASL_SENDINFO_PRM_ERR;
			}
		}
		else
		{
			iRet = RC2ASL_AUTOSTART_PRM_ERR;
		}
	}
	else
	{
		iRet = RC2ASL_SCHEME_PRM_ERR;
	}

	return iRet;
	
}

bool RC2Asl::switchTo(eAslState newState)
{
    bool bRet = false;
    if (canSwitchTo(newState))
    {
        m_prot.lock();
        m_PrevProcessState = m_CurProcessState;
        m_CurProcessState = newState;
        m_prot.unlock();

        m_pEquipCntl->getLog()->add(DiagL05, "PSCH", 
            "Current process state: %s", getStateName(newState));

        //send notification to main window
        if (IsWindow(m_hwndCGEM))
        {
            SendMessage(m_hwndCGEM, WM_PROCESSSTATECHANGE, 
                (WPARAM)getStateName(newState), NULL);
        }

        if (m_CurProcessState == SETTING_UP_PP ||
            m_CurProcessState == READY ||
            m_CurProcessState == WORKING ||
            m_CurProcessState == END_OF_TEST)
        {
            m_PrevProcessingState = newState;
        }
        
        try
        {
			//since we keep the values of process states in the XML file
			//we need to do this stupid conversion.
			SECS_U1 curState = getProcessStateID(getStateName(m_CurProcessState));
			SECS_U1 pervState = getProcessStateID(getStateName(m_PrevProcessState));

            //NOTE: it is obligatory to call this function
            //when the process state is changed, it will 
            //set appropriate variable value and signal an event
            //to the host that process state is changed
            setProcessState(curState, pervState);

            //signal actual process state event
     		m_pEquipCntl->setEvent(getStateEventName(newState));

			performStateSpecificTask(newState);
            bRet = true;
        }
        catch(CGEMErr& E)
        {
            m_pEquipCntl->getLog()->add(PrgError, "PSCH", E.what());
        }
    }

    return bRet;
}

void RC2Asl::performStateSpecificTask(eAslState state)
{
	/*	
	if (state == WORKING)
	{
		
		SECS_U1 val;
		
		if (getNumVarValueByName("SendInfo", SEMI_U1, val))
		{
			if(!m_pAslCtrl->SetStatusSendInfo(1))
			{
				m_pEquipCntl->getLog()->add(PrgError, "RCEV", 
					"Unable to set SendInfo value");
			}
			else
			{
				m_pEquipCntl->getLog()->add(Info, "RCEV", 
					"SendInfo value is set");
			}
		}
	}
	*/
	
}

bool RC2Asl::getStrVarValueByName(const char* pszName, 
								  std::string& sVal)
{
	bool bRet = false;
	
	char* pszValue = NULL;

	try
	{
		//getting the variable
		const VarCfgItem* pVarItem = m_pEquipCntl->getVarCfgItem(pszName);
		uint32 uiMaxLen = pVarItem->getMaxCount();

		pszValue = new char[uiMaxLen];
		SECS_COUNT nPos = m_pEquipCntl->getVarValue(pVarItem->getName(), pszValue);
		pszValue[nPos] = '\0';

		sVal = pszValue;

		bRet = true;
	}
	catch(CGEMErr& E)
	{
		m_pEquipCntl->getLog()->add(PrgError, "RC2C", E.what());
	}

	delete[] pszValue;
	
	return bRet;
}

template <typename T> 
bool RC2Asl::getNumVarValueByName(const char* pszName, eSEMISecsType varType, T& value)
{
	bool bRet = false;
	try
	{
		if(varType != SEMI_L &&
		   varType != SEMI_A &&
		   varType != SEMI_J &&
		   varType != SEMI_UNKNOWN)
		{
			const VarCfgItem* pVarItem = m_pEquipCntl->getVarCfgItem(pszName);
			if(pVarItem->getDataType() == varType)
			{
				m_pEquipCntl->getVarValue(pszName, &value);
				bRet = true;
			}
		}
	}
	catch(CGEMErr& E)
	{
		m_pEquipCntl->getLog()->add(PrgError, "RC2C", E.what());
	}

	return bRet;
}

void RC2Asl::setProcessStateTriggerEvent(const char* pszEventName)
{
    try
    {
        m_pEquipCntl->setEvent(pszEventName);
        m_pEquipCntl->getLog()->add(Info, "RCEV", pszEventName);
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RCEV", 
            "Unable to set trigger event: %s", E.what());
    }   
}

bool RC2Asl::canSwitchTo(eAslState newState)
{
	bool bRet = false;

    m_prot.lock();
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
                m_CurProcessState == INIT)
            {
                bRet = true;
            }
        }
        break;
        case INIT:
        {
            if( m_CurProcessState == WORKSTATION_READY ||
                m_CurProcessState == FAIL_INIT ||
                m_CurProcessState == IDLE)
            {
                bRet = true;
            }
        }
        break;
        case FAIL_INIT:
        {
            if( m_CurProcessState == INIT)
            {
                bRet = true;
            }
        }
        break;
        case IDLE:
        {
            if( m_CurProcessState == INIT ||
                m_CurProcessState == STOPPING ||
                m_CurProcessState == SETTING_UP_PP)
            {
                bRet = true;
            }
        }
        break;
        case SETTING_UP_PP:
        {
            if( m_CurProcessState == IDLE)
            {
                bRet = true;
            }
        }
        break;
        case SETTING_UP_LOT:
        {
			if (m_Scheme == eManualCont)
			{
				if( m_CurProcessState == SETTING_UP_PP ||
				    m_CurProcessState == PAUSED)
				{
					bRet = true;
				}
			}
            else if (m_Scheme == eManual)
			{
                if( m_CurProcessState == SETTING_UP_PP ||
				    m_CurProcessState == END_OF_TEST)
				{
					bRet = true;
				}
            }
			else
			{
                //eSimpleAutoHandler, eWaferAutoProber, 
				//eWaferManualProber
				if( m_CurProcessState == SETTING_UP_PP ||
					m_CurProcessState == PAUSED ||
					m_CurProcessState == END_OF_TEST)
				{
					bRet = true;
				}
			}
        }
        break;
        case READY:
        {
            if( m_CurProcessState == SETTING_UP_LOT ||
				m_CurProcessState == STARTING)
            {
                bRet = true;
            }
        }
        break;
		case STARTING:
        {
            if (m_Scheme == eManualCont ||
                m_Scheme == eSimpleAutoHandler ||
                m_Scheme == eWaferAutoProber ||
                m_Scheme == eWaferManualProber)
			{
                if( m_CurProcessState == READY)
                {
                    bRet = true;
                }
            }
            else
            {
                //eManual
                if( m_CurProcessState == READY ||
                    m_CurProcessState == END_OF_TEST)
                {
                    bRet = true;
                }
            }
        }
        break;
        case WORKING:
        {
            if (m_Scheme == eManualCont ||
                m_Scheme == eSimpleAutoHandler ||
                m_Scheme == eWaferAutoProber ||
                m_Scheme == eWaferManualProber)
			{
                if( m_CurProcessState == STARTING ||
                    m_CurProcessState == PAUSED)
                {
                    bRet = true;
                }
            }
            else
            {
                //eManual
                if( m_CurProcessState == STARTING )
                {
                    bRet = true;
                }
            }
        }
        break;
        case PAUSING:
        {
            if (m_Scheme == eManualCont ||
                m_Scheme == eSimpleAutoHandler ||
                m_Scheme == eWaferAutoProber ||
                m_Scheme == eWaferManualProber)
			{
                if( m_CurProcessState == WORKING )
                {
                    bRet = true;
                }
            }
            /*
            else
            {
                //eManual
                //do nothing
            }
            */
        }
        break;
        case PAUSED:
        {
            if (m_Scheme == eManualCont ||
                m_Scheme == eSimpleAutoHandler ||
                m_Scheme == eWaferAutoProber ||
                m_Scheme == eWaferManualProber)
			{
                if( m_CurProcessState == PAUSING ||
                    m_CurProcessState == ALARM_PAUSED)
                {
                    bRet = true;
                }
            }
            /*
            else
            {
                //eManual
                //do nothing
            }
            */
        }
        break;
        case ALARM_PAUSED:
        {
            if (m_Scheme == eManualCont ||
                m_Scheme == eSimpleAutoHandler ||
                m_Scheme == eWaferAutoProber ||
                m_Scheme == eWaferManualProber)
			{
                if( m_CurProcessState == WORKING)
                {
                    bRet = true;
                }
            }
            /*
            else
            {
                //eManual
                //do nothing
            }
            */
        }
        break;
        case STOPPING:
        {
            if (m_Scheme == eManualCont)
			{
                if( m_CurProcessState == READY ||
				    m_CurProcessState == STARTING ||
                    m_CurProcessState == WORKING ||
                    m_CurProcessState == PAUSED ||
                    m_CurProcessState == PAUSING)
                {
                    bRet = true;
                }
            }
            else if (m_Scheme == eManual)
            {
                if( m_CurProcessState == READY ||
				    m_CurProcessState == STARTING ||
                    m_CurProcessState == WORKING ||
                    m_CurProcessState == END_OF_TEST)
                {
                    bRet = true;
                }
            }
            else
            {
                //eSimpleAutoHandler, eWaferAutoProber, 
				//eWaferManualProber
				if( m_CurProcessState == READY ||
					m_CurProcessState == STARTING ||
					m_CurProcessState == WORKING ||
                    m_CurProcessState == PAUSED ||
                    m_CurProcessState == PAUSING ||
                    m_CurProcessState == LOT_CLOSING ||
                    m_CurProcessState == END_OF_TEST)
				{
					bRet = true;
				}
            }
        }
        break;
        case END_OF_TEST:
        {
			if (m_Scheme == eManualCont)
			{
				//do nothing
			}
			else if (m_Scheme == eManual)
			{
				if( m_CurProcessState == WORKING)
				{
					bRet = true;
				}
			}
            else
            {
                //eSimpleAutoHandler, eWaferAutoProber, 
				//eWaferManualProber
				if( m_CurProcessState == LOT_CLOSING ||
                    m_CurProcessState == WORKING)
                {
                    bRet = true;
                }
            }
        }
        break;
        case LOT_CLOSING:
        {
            if (m_Scheme == eSimpleAutoHandler ||
                m_Scheme == eWaferAutoProber ||
                m_Scheme == eWaferManualProber)
			{
                if( m_CurProcessState == PAUSED ||
                    m_CurProcessState == WORKING)
                {
                    bRet = true;
                } 
            }
        }
        break;
        default:
        {
        }
        break;
    }
    m_prot.unlock();

	return bRet;
}

void RC2Asl::noteLinkStateChange(eCGLinkState PrevState,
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

bool RC2Asl::noteControlStateChange(eCGControlState PrevState, 
                                    eCGControlState CurState)
{
	bool bRet = false;

    if(CurState == cgOnlineLocal)
    {
		//trying to go OnlineLocal
		if(m_pAslCtrl->IsRemote())
		{	

			m_bLocalCalled = true;
			
			//the ASL is in remote state
			bRet = (m_pAslCtrl->GoLocal() != 0);
			if(bRet)
			{
				m_bLocalCalled = false;
			}
		}
		else
		{
			bRet = true;
		}
    }
    else if(CurState == cgOnlineRemote)
    {
		//trying to go OnlineRemote
		if(!m_pAslCtrl->IsRemote())
		{
			//the ASL is in local state
			bRet = (m_pAslCtrl->GoRemote() != 0);
		}
		else
		{
			bRet = true;
		}
    }
	else
	{
		//other control states are accepted
		bRet = true;
	}

	if (bRet)
	{
		if (IsWindow(m_hwndCGEM))
		{
			static eCGControlState cntlState;
			cntlState = CurState;

			PostMessage(m_hwndCGEM, WM_CONTROLSTATECHANGE, 
				(WPARAM)&cntlState, NULL);
		}

		RC2Equip::noteControlStateChange(PrevState, CurState);
	}

    return bRet;
}

void RC2Asl::noteSpoolStateChange(eCGSpoolState PrevState,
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

void RC2Asl::noteVarValueChange(VID uiVarID)
{
    //do noting
}

SECS_B RC2Asl::terminalDisplaySingle(SECS_B TID, 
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

SECS_B RC2Asl::terminalDisplayMulti(SECS_B TID, 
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

bool RC2Asl::validatePP(const char* PPID, unsigned char* pBody, 
						uint32 uiSize)
{
    bool bRet = false;  
    // ASL tester Process Program validation
    
    // The process program for ASL-1000 series testers consist of two parts
    // 1. ASL program (PRG) name(with absolute path, also network 
    //    names are supported in UNC format)
    // 2. Limit Set
    // These two entities are delimited by semicolon
    // We suppose that the ASL Process Program is valid if appropriate
    // PRG file exist and it contains the appropriate limitset

    std::basic_string <char>::size_type pos = 0;

	std::string sPP = (const char*)pBody;
    std::string sTestProgram;
    std::string sLimSet;

    pos = sPP.find(";", 0);
    if (pos != -1)
    {
        //step 1: define PRG and limitset
        sTestProgram = sPP.substr(0, pos);
        sLimSet = sPP.substr(pos + 1);
        
        //step 2: check, if limitset exist
        if(m_pAslCtrl->IsProgramValid(sTestProgram.c_str()))
        {
            for (int i = 0; i < m_pAslCtrl->m_pStrArray->GetSize(); ++i)
            {
                CString sCurrentLimitSet = m_pAslCtrl->m_pStrArray->GetAt(i);
                if (sCurrentLimitSet.CompareNoCase(sLimSet.c_str()) == 0)
                {
                    //we have found a limitset, break the loop
                    bRet = true;
                    break;
                }
            }
        }
    }
    return bRet;
}

void RC2Asl::readStrValue(VID uiID, CDataItem& diVal, std::string& sVal)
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

void RC2Asl::readU1Value(VID uiID, CDataItem& diVal, SECS_U1& val)
{
    try
    {
        SECS_COUNT nCount = diVal.GetFirstValue(SEMI_U1, &val);
    }
    catch(SECSError::SECS_error& ES)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2V",  
            "Error getting variable %u received value: %s", 
            uiID, ES.ExDescription());
    }
}

bool RC2Asl::fillProcessStateDesc(const char* pszDescValues)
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

uint32 RC2Asl::getProcessStateID(const char* pszDescValues)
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

SECS_BYTE RC2Asl::getEAC(VID uiID, CDataItem& diValue)
{
    SECS_BYTE  EAC = 0; // return code 
                        // 0 - accepted
                        // 1 - denied, at least one constant does not exist
                        // 2 - denied, busy
                        // 3 - denied, at least one constant out of range
                        // 4-63 - reserved, other equipment specific error
    
    
    try
    {
        const VarCfgItem* pVarItem = m_pEquipCntl->getVarCfgItem(uiID);

		if(strcmp(pVarItem->getName(), "OperatorName") == 0)
        {
			if(m_CurProcessState == IDLE)
			{
				//OperatorName can be set only in IDLE state 
				std::string sVal = "";
				readStrValue(uiID, diValue, sVal);
				if(!m_pAslCtrl->SetOperName(sVal.c_str()))
				{
					//unable to set the value of OperatorName
					EAC = 4;
				}
			}
			else
			{
				EAC = 2;
			}
        }
		else if(strcmp(pVarItem->getName(), "LotID") == 0)
		{
			if (m_CurProcessState != WORKSTATION_READY &&
				m_CurProcessState != INIT && 
				m_CurProcessState != FAIL_INIT)
			{
				//LotID can be set in any state except
				//WORKSTATION_READY, INIT, FAIL_INIT
				std::string sVal = "";
				readStrValue(uiID, diValue, sVal);

				if(!m_pAslCtrl->SetLotId(sVal.c_str()))
				{
					//unable to set the value of LotID
					EAC = 4;
				}
			}
			else
			{
				EAC = 2;
			}
		}
		else
		{
			//other EC processing goes here
		}

    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2V",  
            "Error getting variable %u parameters: %s", uiID, E.what());
        EAC = 1;
    }
    
    return EAC;
}

void RC2Asl::asl_processStartExecBegin()
{
	if (m_CurProcessState == WORKSTATION_READY && 
		canSwitchTo(INIT))
    {
        setProcessStateTriggerEvent(TRG_START_EXEC_BEGIN);
        switchTo(INIT);
    }
}

void RC2Asl::asl_processStartExecEnd()
{
	if (m_CurProcessState == INIT &&
        canSwitchTo(IDLE))
    {
        setProcessStateTriggerEvent(TRG_START_EXEC_END);
        switchTo(IDLE);
    }
}

void RC2Asl::asl_processStartExecFail()
{
	if (m_CurProcessState == INIT &&
        canSwitchTo(WORKSTATION_READY))
    {
        setProcessStateTriggerEvent(TRG_START_EXEC_FAIL);
        switchTo(WORKSTATION_READY);
    }
}

void RC2Asl::asl_processFailModeOn()
{
	if (m_CurProcessState == INIT &&
        canSwitchTo(FAIL_INIT))
    {
        setProcessStateTriggerEvent(TRG_FAIL_MODE_ON);
        switchTo(FAIL_INIT);
    }
}

void RC2Asl::asl_processFailModeOff()
{
	if (m_CurProcessState == FAIL_INIT &&
        canSwitchTo(INIT))
    {
        setProcessStateTriggerEvent(TRG_FAIL_MODE_OFF);
        switchTo(INIT);
    }
}

void RC2Asl::asl_processStopExecBegin()
{
	if (m_CurProcessState == IDLE && 
		canSwitchTo(INIT))
    {
        setProcessStateTriggerEvent(TRG_STOP_EXEC_BEGIN);
        m_bStopExecCalled = true;
        switchTo(INIT);
    }
}

void RC2Asl::asl_processStopExecEnd()
{
	if (m_CurProcessState == INIT &&
        canSwitchTo(WORKSTATION_READY))
    {
        setProcessStateTriggerEvent(TRG_STOP_EXEC_END);
        m_bStopExecCalled = false;
        switchTo(WORKSTATION_READY);
    }
}

void RC2Asl::asl_processStopExecFail()
{
	if (m_CurProcessState == INIT &&
        canSwitchTo(IDLE))
    {
        setProcessStateTriggerEvent(TRG_STOP_EXEC_FAIL);
        switchTo(IDLE);

		m_bStopExecCalled = false;
    }
}

void RC2Asl::asl_processPPSelectBegin()
{
	if (m_CurProcessState == IDLE && 
		canSwitchTo(SETTING_UP_PP))
    {
        setProcessStateTriggerEvent(TRG_PP_SELECT_BEGIN);
        switchTo(SETTING_UP_PP);
    }
}

void RC2Asl::asl_processPPSelectEnd()
{
	if (m_CurProcessState == SETTING_UP_PP &&
        canSwitchTo(SETTING_UP_LOT))
    {
        setProcessStateTriggerEvent(TRG_PP_SELECT_END);
        switchTo(SETTING_UP_LOT);
    }
}

void RC2Asl::asl_processPPSelectFail()
{
	if (m_CurProcessState == SETTING_UP_PP &&
        canSwitchTo(IDLE))
    {
        setProcessStateTriggerEvent(TRG_PP_SELECT_FAIL);
        switchTo(IDLE);
    }
}

void RC2Asl::asl_processNewLotBegin()
{
	bool bSwitchTo = false;

	if (m_Scheme == eManualCont)
	{
		if (m_CurProcessState == PAUSED &&
			canSwitchTo(SETTING_UP_LOT))
		{
			bSwitchTo = true;
		}
	}
    else if (m_Scheme == eManual)
	{   
        if (m_CurProcessState == END_OF_TEST &&
            canSwitchTo(SETTING_UP_LOT))
		{
			bSwitchTo = true;
		}
    }   
	else
	{
		if (canSwitchTo(SETTING_UP_LOT))
		{
			bSwitchTo = true;
		}
	}
	
	if (bSwitchTo)
	{
        setProcessStateTriggerEvent(TRG_NEW_LOT_BEGIN);
		switchTo(SETTING_UP_LOT);
	}	
}

void RC2Asl::asl_processNewLotEnd()
{
	bool bSwitchTo = false;

	if (m_Scheme == eManualCont)
	{
		if (m_CurProcessState == SETTING_UP_LOT &&
			canSwitchTo(READY))
		{
			bSwitchTo = true;
		}
    }
	else
	{
		if (canSwitchTo(READY))
		{
			bSwitchTo = true;
		}
	}

	if (bSwitchTo)
	{
        setProcessStateTriggerEvent(TRG_NEW_LOT_END);
		switchTo(READY);
	}	
}

void RC2Asl::asl_processLotEnd()
{
	if (m_Scheme == eManualCont)
	{
		//do nothing
	}
    else if (m_Scheme == eManual)
    {
        if (m_CurProcessState == WORKING &&
			canSwitchTo(END_OF_TEST))
		{
            setProcessStateTriggerEvent(TRG_LOT_END);
			switchTo(END_OF_TEST);
		}
    }
	else
	{
		if(canSwitchTo(END_OF_TEST))
		{
            setProcessStateTriggerEvent(TRG_LOT_END);

			switchTo(END_OF_TEST);
			switchTo(READY);
		}
	}
}


void RC2Asl::asl_processLotCloseBegin()
{
	if (m_Scheme == eManualCont ||
		m_Scheme == eManual)
	{
        //do nothing
	}
	else
	{
        if ((m_CurProcessState == WORKING ||
             m_CurProcessState == PAUSED) &&
			 canSwitchTo(LOT_CLOSING))
		{
            setProcessStateTriggerEvent(TRG_CLOSE_LOT_BEGIN);
			switchTo(LOT_CLOSING);
		}
		
	}
}

void RC2Asl::asl_processLotCloseEnd()
{
	if (m_Scheme == eManualCont ||
		m_Scheme == eManual)
	{
        //do nothing
	}
	else
	{
        if (m_CurProcessState == LOT_CLOSING &&
			canSwitchTo(END_OF_TEST))
		{
            setProcessStateTriggerEvent(TRG_CLOSE_LOT_END);
			switchTo(END_OF_TEST);
		}
	}
}

void RC2Asl::asl_processStartBegin()
{
	bool bSwitchTo = false;

	if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber ||
        m_Scheme == eWaferManualProber)
	{
        if (m_CurProcessState == READY &&
            canSwitchTo(STARTING))
        {
			bSwitchTo = true;
        }   
    }
    else
    {
        //eManual
        if ((m_CurProcessState == READY || 
            m_CurProcessState == END_OF_TEST) &&
            canSwitchTo(STARTING))
        {
			bSwitchTo = true;
        }
    }

	if (bSwitchTo)
	{
        setProcessStateTriggerEvent(TRG_START_BEGIN);
		switchTo(STARTING);
	}	
}

void RC2Asl::asl_processStartEnd()
{
	if (canSwitchTo(WORKING))
    {
        setProcessStateTriggerEvent(TRG_START_END);
        m_bStartCalled = false;
        switchTo(WORKING);
    }
}

void RC2Asl::asl_processStartFail()
{
	if (m_CurProcessState == STARTING &&
		canSwitchTo(READY))
    {
        setProcessStateTriggerEvent(TRG_START_FAIL);
        switchTo(READY);
    }
}

void RC2Asl::asl_processStopBegin()
{
	bool bSwitchTo = false;

	if (m_Scheme == eManualCont)
	{
        if ((m_CurProcessState == READY ||
			 m_CurProcessState == STARTING ||
             m_CurProcessState == WORKING ||
             m_CurProcessState == PAUSING ||
             m_CurProcessState == PAUSED) &&
             canSwitchTo(STOPPING))
        {
            bSwitchTo = true;
        }
    }
    else if (m_Scheme == eManual)
    {
        if ((m_CurProcessState == READY ||
			 m_CurProcessState == STARTING ||
             m_CurProcessState == WORKING ||
             m_CurProcessState == END_OF_TEST) &&
             canSwitchTo(STOPPING))
        {
            bSwitchTo = true;
        }
    }
    else
    {
        if ((m_CurProcessState == READY ||
			 m_CurProcessState == STARTING ||
             m_CurProcessState == WORKING ||
             m_CurProcessState == PAUSING ||
             m_CurProcessState == PAUSED ||
             m_CurProcessState == LOT_CLOSING ||
             m_CurProcessState == END_OF_TEST) &&
             canSwitchTo(STOPPING))
        {
            bSwitchTo = true;
        }
    }

	if (bSwitchTo)
    {
        setProcessStateTriggerEvent(TRG_STOP_BEGIN);
        switchTo(STOPPING);
    }
}

void RC2Asl::asl_processStopEnd()
{
	if (m_CurProcessState == STOPPING &&
		canSwitchTo(IDLE))
    {
        setProcessStateTriggerEvent(TRG_STOP_END);
        switchTo(IDLE);
        
        //need to clear GemPPExecName variable
        asl_setStrVarValue("GemPPExecName", NULL);
    }
}

void RC2Asl::asl_processStopFail()
{
	m_pEquipCntl->getLog()->add(PrgError, "RC2C", "STOP failed");
}

void RC2Asl::asl_processPauseBegin()
{
	if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber ||
        m_Scheme == eWaferManualProber)
    {
        if ((m_CurProcessState == WORKING) &&
             canSwitchTo(PAUSING))
        {
            setProcessStateTriggerEvent(TRG_PAUSE_BEGIN);
            switchTo(PAUSING);
        }
    }
}

void RC2Asl::asl_processPauseEnd()
{
	if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber ||
        m_Scheme == eWaferManualProber)
    {
        if (canSwitchTo(PAUSED))
        {
            setProcessStateTriggerEvent(TRG_PAUSE_END);
            switchTo(PAUSED);
        }
    }
}

void RC2Asl::asl_processPauseFail()
{
	m_pEquipCntl->getLog()->add(PrgError, "RC2C", "PAUSE failed");
}

void RC2Asl::asl_processResumeBegin()
{
	if (m_Scheme == eManualCont || 
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber ||
        m_Scheme == eWaferManualProber)
    {
        if (canSwitchTo(WORKING))
        {
            setProcessStateTriggerEvent(TRG_RESUME_BEGIN);
            setProcessStateTriggerEvent(TRG_RESUME_END);
			switchTo(m_PrevProcessingState);
        }
    }
}

void RC2Asl::asl_processResumeFail()
{
	m_pEquipCntl->getLog()->add(PrgError, "RC2C", "RESUME failed");
}

void RC2Asl::asl_processWaferEnd()
{
	if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber ||
        m_Scheme == eWaferManualProber)
    {
		setProcessStateTriggerEvent(TRG_WAFER_END);
    }
}

void RC2Asl::asl_processAlarmOn()
{
	if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber ||
        m_Scheme == eWaferManualProber)
    {

		try
		{
			if (canSwitchTo(ALARM_PAUSED))
			{
                m_pEquipCntl->setAlarm("YieldMonitor");
				switchTo(ALARM_PAUSED);
			}
			else
			{
				m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
					"Unable to switch to ALARM_PAUSED state");
			}
		}
		catch(CGEMErr& E)
		{
			m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
				"Error setting 'YieldMonitor' alarm: %s", E.what());
		}	
    }
}

void RC2Asl::asl_processAlarmOff()
{
	if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber ||
        m_Scheme == eWaferManualProber)
    {

		try
		{
			if (canSwitchTo(PAUSED))
			{
                m_pEquipCntl->clearAlarm("YieldMonitor");
				switchTo(PAUSED);
			}
			else
			{
				m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
					"Unable to switch to PAUSED state");
			}

		}
		catch(CGEMErr& E)
		{
			m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
				"Error clearing 'YieldMonitor' alarm: %s", E.what());
		}	
    }
}

void RC2Asl::asl_processSetDialAlarm()
{
    if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber ||
        m_Scheme == eWaferManualProber)
    {

		try
		{
			if (canSwitchTo(ALARM_PAUSED))
			{
                m_pEquipCntl->setAlarm("DialogAlarm");
				switchTo(ALARM_PAUSED);
			}
			else
			{
				m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
					"Unable to switch to ALARM_PAUSED state");
			}
		}
		catch(CGEMErr& E)
		{
			m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
				"Error setting 'DialogAlarm' alarm: %s", E.what());
		}	
    }
}	

void RC2Asl::asl_processClearDialAlarm()
{
    if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber ||
        m_Scheme == eWaferManualProber)
    {

		try
		{
			if (canSwitchTo(PAUSED))
			{
                m_pEquipCntl->clearAlarm("DialogAlarm");
				switchTo(PAUSED);
			}
			else
			{
				m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
					"Unable to switch to PAUSED state");
			}

            if (canSwitchTo(WORKING))
			{
				switchTo(WORKING);
			}
			else
			{
				m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
					"Unable to switch to WORKING state");
			}

		}
		catch(CGEMErr& E)
		{
			m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
				"Error clearing 'DialogAlarm' alarm: %s", E.what());
		}	
    }
}	

void RC2Asl::asl_processAlarmStopProg()
{
	m_pEquipCntl->getLog()->add(Info, 
		"RC2C", "Stop alarm is set");
}

void RC2Asl::asl_processIsWaferTesting()
{
	m_pEquipCntl->getLog()->add(Info, 
		"RC2C", "Wafer testing mode");
}

void RC2Asl::asl_processProberControl()
{
	m_pEquipCntl->getLog()->add(Info, 
		"RC2C", "Prober control is set");
}

void RC2Asl::asl_processAutostartOnNewLot()
{
	m_pEquipCntl->getLog()->add(Info, 
		"RC2C", "Autostart on new lot is set");
}

void RC2Asl::asl_processIsSimpleTesting()
{
	m_pEquipCntl->getLog()->add(Info, 
		"RC2C", "Simple testing mode is set");
}

void RC2Asl::asl_processIsManualHandler()
{
	m_pEquipCntl->getLog()->add(Info, 
		"RC2C", "Manual handler mode is set");
}

void RC2Asl::asl_processEnableEOLWOUpdate()
{
	m_pEquipCntl->getLog()->add(Info, 
		"RC2C", "Enable EOL w/o update is set");
}

void RC2Asl::asl_processGoLocal()
{
	if(m_pEquipCntl->getControlState() == cgOnlineRemote)
    {
		if(!m_bLocalCalled)
		{	
			m_pEquipCntl->goLocal();
			m_pEquipCntl->getLog()->add(Info, "RC2C", "ASL forces switch to local mode");
		}
	}
}

void RC2Asl::asl_setStrVarValue(const char* pszVarName, 
						const char* pszVarValue)
{
	assert(pszVarName != NULL);

	try
    {
        if(pszVarValue == NULL)
        {
            m_pEquipCntl->setVarValue(pszVarName, 
                NULL, 0);
        }
        else
        {
            m_pEquipCntl->setVarValue(pszVarName, 
                pszVarValue, strlen(pszVarValue));
        }
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2V", 
            "Error setting %s value: %s", pszVarName, E.what());
    }	
}

eHCACK RC2Asl::hostRemoteCommand(CDataItem& diCommand,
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
			m_pEquipCntl->getLog()->add(Info, "RC2C",  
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
						HCACK = asl_cmdStartExec();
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
						HCACK = asl_cmdStopExec();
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
								HCACK = asl_cmdPPSelect(szPPName);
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
						HCACK = asl_cmdStart();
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
            if (strcmp(pszCmdName, "NEW-LOT") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
					if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = asl_cmdNewLot();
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
            if (strcmp(pszCmdName, "CLOSE-LOT") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
					if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = asl_cmdCloseLot();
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
						HCACK = asl_cmdStop();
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
						HCACK = asl_cmdPause();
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
						HCACK = asl_cmdResume();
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
						HCACK = asl_cmdGoLocal();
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
						HCACK = asl_cmdGoRemote();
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

			//Otherwise the command does not exist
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
    
    m_pEquipCntl->getLog()->add(Info, "RC2C", "%s %s", pszCmdName,
        SECSHelper::getHCACKDesc((SECS_B)HCACK));

    delete[] pszCmdName;
    delete[] pszParamName;

    return HCACK;
}

eHCACK RC2Asl::asl_cmdStartExec()
{
	eHCACK ret = HCACK_OTHER;

    if (m_CurProcessState == WORKSTATION_READY &&
        canSwitchTo(INIT))
    {
        if (m_pAslCtrl->LaunchAsl())
		{
            ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "LaunchAsl()");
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

eHCACK RC2Asl::asl_cmdStopExec()
{
    eHCACK ret = HCACK_OTHER;

    if ((m_CurProcessState == IDLE) &&
         canSwitchTo(INIT) && !m_bStopExecCalled)
    {
        if (m_pAslCtrl->CloseAsl())
		{
            ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "CloseAsl()");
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

eHCACK RC2Asl::asl_cmdPPSelect(const char* pszPPName)
{
    eHCACK ret = HCACK_OTHER;
        
    if (m_CurProcessState == IDLE && 
		canSwitchTo(SETTING_UP_PP))
    {
        int iSize = getPPSize(pszPPName);
        char* pszBody = NULL;
        if (iSize > 0)
        {
            pszBody = new char[iSize + 1];
            memset(pszBody, 0, iSize + 1);
            if(getPPData(pszPPName, (unsigned char*)pszBody, iSize))
			{
				// tokenize the string (it should consist of two parts, 
				// prg file full path and limitset name.
				LPTSTR pszPrgName = strtok(pszBody,";\n\r");
				LPTSTR pszLimitSet = strtok(NULL, ";\n\r");

				if(pszPrgName && pszLimitSet)
				{
					// we don't proceed the return of LoadProgram 
					// because we receive appropriate messages
					// about completion of this operation
					if(m_pAslCtrl->LoadProgram(pszPrgName, pszLimitSet))
					{
						ret = HCACK_DEFERRED_RUN;
					}
					else
					{
						addErrDescToLog("RC2C", "LoadProgram()");
					}
				}
			}
        }
    }
    else if (m_CurProcessState == SETTING_UP_PP)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

eHCACK RC2Asl::asl_cmdStart()
{
	eHCACK ret = HCACK_OTHER;
	
    if ((m_CurProcessState == READY ||
         m_CurProcessState == END_OF_TEST) &&
         canSwitchTo(STARTING) && !m_bStartCalled)
    {
        if(m_pAslCtrl->StartProgram())
		{
			//this flag will prevent from  reentry to this 
			//function if previously
			//this function was called. 
			m_bStartCalled = true;

			ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "StartProgram()");
		}
    }
    else if (m_CurProcessState == STARTING)
	{
        ret = HCACK_REJECT;
	}
    else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}

    return ret;
}

eHCACK RC2Asl::asl_cmdNewLot()
{
	eHCACK ret = HCACK_OTHER;

	if ((m_CurProcessState == END_OF_TEST||
         m_CurProcessState == PAUSED ||
         m_CurProcessState == READY) &&
         canSwitchTo(SETTING_UP_LOT))
    {
        if (m_pAslCtrl->NewLot(1))
		{
            ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "NewLot(1)");
		}
    }
    else if (m_CurProcessState == SETTING_UP_LOT)
	{
        ret = HCACK_REJECT;
	}
    else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}

    return ret;
}

eHCACK RC2Asl::asl_cmdCloseLot()
{
	eHCACK ret = HCACK_OTHER;

	if (m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber || 
        m_Scheme == eWaferManualProber)
    {
		if ((m_CurProcessState == PAUSED||
			 m_CurProcessState == WORKING) &&
			 canSwitchTo(LOT_CLOSING))
		{
			if (m_pAslCtrl->CloseLot())
			{
				ret = HCACK_DEFERRED_RUN;
			}
			else
			{
				addErrDescToLog("RC2C", "CloseLot()");
			}
		}
		else if (m_CurProcessState == LOT_CLOSING)
		{
			ret = HCACK_REJECT;
		}
		else
		{
			ret = HCACK_CAN_NOT_PERFORM_NOW;
		}
	}
	else
	{
		ret = HCACK_CMD_NOT_EXIST;
	}

    return ret;
}

eHCACK RC2Asl::asl_cmdStop()
{
	eHCACK ret = HCACK_OTHER;

	if ((m_CurProcessState == SETTING_UP_PP ||
         m_CurProcessState == SETTING_UP_LOT ||
         m_CurProcessState == READY ||
         m_CurProcessState == STARTING ||
         m_CurProcessState == WORKING ||
         m_CurProcessState == LOT_CLOSING ||
         m_CurProcessState == END_OF_TEST ||
         m_CurProcessState == PAUSING ||
         m_CurProcessState == PAUSED ||
         m_CurProcessState == ALARM_PAUSED) &&
         canSwitchTo(STOPPING))
    {
        if(m_pAslCtrl->StopProgram())
		{
			ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "StopProgram()");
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

eHCACK RC2Asl::asl_cmdPause()
{
	eHCACK ret = HCACK_OTHER;

	if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber || 
        m_Scheme == eWaferManualProber)
    {
        if ((m_CurProcessState == WORKING) &&
			 canSwitchTo(PAUSING))
		{
			if(m_pAslCtrl->PauseProgram())
			{
				ret = HCACK_DEFERRED_RUN;
			}
			else
			{
				addErrDescToLog("RC2C", "PauseProgram()");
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
    }
    else
    {
        //eManual
        ret = HCACK_CMD_NOT_EXIST;
    }

    return ret;
}

eHCACK RC2Asl::asl_cmdResume()
{
	eHCACK ret = HCACK_OTHER;

	if (m_Scheme == eManualCont ||
        m_Scheme == eSimpleAutoHandler ||
        m_Scheme == eWaferAutoProber || 
        m_Scheme == eWaferManualProber)
    {
        if (m_CurProcessState == PAUSED)
		{
			if(m_pAslCtrl->ResumeProgram())
			{
				ret = HCACK_DEFERRED_RUN;
			}
			else
			{
				addErrDescToLog("RC2C", "ResumeProgram()");
			}
		}
		else
		{
			ret = HCACK_CAN_NOT_PERFORM_NOW;
		}
    }
    else
    {
        //eManual
        ret = HCACK_CMD_NOT_EXIST;
    }

    return ret;
}


eHCACK RC2Asl::asl_cmdGoLocal()
{
    eHCACK ret = HCACK_OTHER;

    if (m_pEquipCntl->getControlState() == cgOnlineLocal)
    {
        //do not process command if state is already remote
        ret = HCACK_REJECT;
    }
    else
    {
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

eHCACK RC2Asl::asl_cmdGoRemote()
{
    eHCACK ret = HCACK_OTHER;

    if (m_pEquipCntl->getControlState() == cgOnlineRemote)
    {
        //do not process command if state is already remote
        ret = HCACK_REJECT;
    }
    else
    {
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

void RC2Asl::addErrDescToLog(const char* szFrom, const char* szErrDesc)
{
	m_pEquipCntl->getLog()->add(PrgError, szFrom, "Error in %s", szErrDesc);
}

const char* RC2Asl::getStateEventName(eAslState state)
{
    if (state == POWER_OFF)
        return "PowerOff";
    else if (state == WORKSTATION_READY)
        return "WorkstationReady";
    else if (state == INIT)
        return "Init";
    else if (state == FAIL_INIT)
        return "FailInit";
	else if (state == IDLE)
        return "Idle";
    else if (state == SETTING_UP_PP)
        return "SettingUpPP";
    else if (state == SETTING_UP_LOT)
        return "SettingUpLot";
    else if (state == READY)
        return "Ready";
	else if (state == STARTING)
        return "Starting";
    else if (state == WORKING)
        return "Working";
	else if (state == LOT_CLOSING)
        return "LotClosing";
    else if (state == PAUSING)
        return "Pausing";
    else if (state == PAUSED)
        return "Paused";
    else if (state == ALARM_PAUSED)
        return "AlarmPaused";
    else if (state == STOPPING)
        return "Stopping";
    else if (state == END_OF_TEST)
        return "EndOfTest";
    else
        return "Unknown";
}

const char* RC2Asl::getStateName(eAslState state)
{
    if (state == POWER_OFF)
        return "POWER_OFF";
    else if (state == WORKSTATION_READY)
        return "WORKSTATION_READY";
    else if (state == INIT)
        return "INIT";
    else if (state == FAIL_INIT)
        return "FAIL_INIT";
	else if (state == IDLE)
        return "IDLE";
    else if (state == SETTING_UP_PP)
        return "SETTING_UP_PP";
    else if (state == SETTING_UP_LOT)
        return "SETTING_UP_LOT";
    else if (state == READY)
        return "READY";
	else if (state == STARTING)
        return "STARTING";
    else if (state == WORKING)
        return "WORKING";
	else if (state == LOT_CLOSING)
        return "LOT_CLOSING";
    else if (state == PAUSING)
        return "PAUSING";
    else if (state == PAUSED)
        return "PAUSED";
    else if (state == ALARM_PAUSED)
        return "ALARM_PAUSED";
    else if (state == STOPPING)
        return "STOPPING";
    else if (state == END_OF_TEST)
        return "END_OF_TEST";
    else
        return "UNKNOWN";
}

const char* RC2Asl::getErrorDesc(int err)
{
	if (err == RC2_OK)
	{
		return "The command completed successfully";
	}
	else if(err == RC2ASL_CB_ERR)
	{
		return "Error while registering callback functions for VATE controller object";
	}
	else if(err == RC2ASL_VATE_STARTED_ERR)
	{
		return "Error while initializing connection to VATE, already started";
	}
	else if(err == RC2ASL_VATE_CNTL_ERR)
	{
		return "Error while initializing VATE controller object";
	}
	else if(err == RC2ASL_MIS_WAF_PRM_ERR)
	{
		return "Error while setting missing wafers parameter";
	}
	else if(err == RC2ASL_WAF_NUM_PRM_ERR)
	{
		return "Error while setting wafers number parameter";
	}
	else if(err == RC2ASL_SUBLOT_ID_PRM_ERR)
	{
		return "Error while setting Sublot ID parameter";
	}
	else if(err == RC2ASL_LOT_ID_PRM_ERR)
	{
		return "Error while setting Lot ID parameter";
	}
	else if(err == RC2ASL_AUTOSTART_PRM_ERR)
	{
		return "Error while setting AutoStart for New Lot parameter";
	}
	else if(err == RC2ASL_SCHEME_PRM_ERR)
	{
		return "Error while setting Scheme parameter";
	}
	else if(err == RC2ASL_PSS_ERR)
	{
		return "Error while setting the process state";
	}
	else if(err == RC2ASL_PSI_ERR)
	{
		return "Error while initializing process states";
	}
	else
	{
		return "Unknown error";
	}
}