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
//  Description:    ASL Series dependent class used to communicate with cgem
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           29 Nov, 2010
//  Author:         Armen Margaryan
//  Comment:        Replaced MAX_STDF_MIR_NAME_LEN by MAX_STDF_RECORD_LEN 
//                  because MAX_STDF_MIR_NAME_LEN in no more defined
//
//  Date:           28 Nov, 2008
//  Author:         Armen Margaryan
//  Comment:        Added support for setting STDF strings from the GEM host.
//                  Added notification for "please wait..." message
//                  coming from ASL's test program
//                  
//  Date:           1 April, 2005
//  Author:         Armen Margaryan
//  Comment:        Multiple changes to support VATE 6.x, including new
//                  alarms, parametric NEW-LOT command, etc.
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
#include "ALCfgItem.h"

#include <winsock2.h>
#include <algorithm>
#include <bitset>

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

		case LOGIN_SUCCESS:
			g_rc2asl.asl_processLoginSuccess();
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

        case GEM_ABORT_BEGIN:
			g_rc2asl.asl_processAbortBegin();
            break;

		case GEM_ABORT_SUCCESS:
			g_rc2asl.asl_processAbortEnd();
            break;

		case PAUSE_BEGIN:
			g_rc2asl.asl_processPauseBegin();
            break;

		case PAUSE_SUCCESS:
			g_rc2asl.asl_processPauseEnd();
            break;

		case RESUME:
			g_rc2asl.asl_processResumeBegin();
            break;

		case WAFER_END:
			g_rc2asl.asl_processWaferEnd();
            break;

		case GEM_ASL_GO_LOCAL:
            g_rc2asl.asl_processGoLocal();
			break;

		case SETUP_HANDLER_BEGIN:
            g_rc2asl.asl_sendEventReport("SETUP-HANDLER-BEGIN");
			break;

		case SETUP_HANDLER_SUCCESS:
            g_rc2asl.asl_sendEventReport("SETUP-HANDLER-END");
			break;

		case SETUP_HANDLER_FAIL:
            g_rc2asl.asl_sendEventReport("SETUP-HANDLER-FAILED");
			break;

        case GEM_EVENT_WAIT_OFF:
            g_rc2asl.asl_sendEventReport("WAIT-MESSAGE-OFF");
			break;

		default:
			g_rc2asl.m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
				"UNKNOWN MESSAGE from ASL: ID=%hd", lparam);
            break;
	}
}

void StringFromAsl(short nID, LPCTSTR sMes)
{
	switch(nID)
    {
		case GEM_STRID_ERROR_MES:
			g_rc2asl.asl_setStrVarValue("LastErrorMsg", sMes);
            g_rc2asl.asl_sendEventReport("ErrorMsgFromVATE");
			break;
            
        case GEM_STRID_RT_INFO_MES:
			g_rc2asl.asl_setStrVarValue("LastInfoMsg", sMes);
            g_rc2asl.asl_sendEventReport("InfoMsgFromVATE");
			break;

        case GEM_STRID_RT_WARNING_MES:
			g_rc2asl.asl_setStrVarValue("LastWarningMsg", sMes);
            g_rc2asl.asl_sendEventReport("WarningMsgFromVATE");
			break;

		case GEM_STRID_PROG_NAME:
			g_rc2asl.asl_setStrVarValue("ProgName", sMes);
			break;

        case GEM_STRID_LIMSET_NAME:
			g_rc2asl.asl_setStrVarValue("ProgLimitSet", sMes);
			break;

		case GEM_STRID_LOTID_NAME:
			g_rc2asl.asl_setStrVarValue("LotID", sMes);
            g_rc2asl.asl_sendEventReport("LotIDSet");
			break;

		case GEM_STRID_OPERATOR_NAME:
			g_rc2asl.asl_setStrVarValue("OperatorName", sMes);
			break;

		case GEM_STRID_HANDLER_NAME:
			g_rc2asl.asl_setStrVarValue("RobotName", sMes);
            g_rc2asl.asl_sendEventReport("RobotDeviceSet");
			break;

	    case GEM_STRID_YIELD:
			g_rc2asl.asl_setStrVarValue("Yield", sMes);
			break;
            
		case GEM_STRID_BIN:
			g_rc2asl.asl_setStrVarValue("BinNumber", sMes);
			break;


        case GEM_STRID_NEXT_SERIAL:
			g_rc2asl.asl_setStrVarValue("NextSerialNumber", sMes);

            //the GEM_STRID_NEXT_SERIAL message is the last in the 
            //GEM_STRID_YIELD, GEM_STRID_BIN, GEM_STRID_NEXT_SERIAL group
            //When we receive this message we send an event report to the 
            //host to notify that the binning information is ready
            g_rc2asl.asl_sendEventReport("BinInfoAvailable");
			break;
            
		case GEM_STRID_NUM_WAFERS:
			g_rc2asl.m_pEquipCntl->getLog()->add(DiagL03, "RC2C",
				"Number of wafers = %s", sMes);
			break;

		case GEM_STRID_MISSING_WAFERS:
			g_rc2asl.m_pEquipCntl->getLog()->add(DiagL03, "RC2C",
				"Missing wafers = %s", sMes);
			break;

		case GEM_STRID_ACTIVE_SITES:
			g_rc2asl.m_pEquipCntl->getLog()->add(DiagL03, "RC2C",
				"Active sites = %s", sMes);
			break;

        case GEM_STRID_EVENT_WAIT_ON:
            g_rc2asl.asl_setStrVarValue("WaitMessageOn", sMes);
            g_rc2asl.asl_sendEventReport("WAIT-MESSAGE-ON");
            break;

		default:
			g_rc2asl.m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
				"UNKNOWN STRING VALUE from ASL: ID=%hd", nID);
			break;
	}

}

void IntFromAsl(short nID, short nVal)
{
    switch(nID)
    {
		case GEM_SCHEME:
			g_rc2asl.asl_processScheme(nVal);
			break;

		case GEM_ALARM_ON:
			g_rc2asl.asl_processAlarmOn(nVal);
			break;

		case GEM_ALARM_OFF:
			g_rc2asl.asl_processAlarmOff(nVal);
			break;

        case GEM_SITE_NUMBER:
			g_rc2asl.asl_processSiteNumber(nVal);
			break;

        case GEM_BIN_NUMBER:
			g_rc2asl.asl_processBinNumberInt(nVal);
			break;

        case GEM_X_COORDINATE:
			g_rc2asl.asl_processXCoord(nVal);
			break;

        case GEM_Y_COORDINATE:
			g_rc2asl.asl_processYCoord(nVal);
			break;

		case GEM_ASL_INTF_VER:
			g_rc2asl.m_pEquipCntl->getLog()->add(DiagL03, "RC2C",
				"ASL Interface version: VER=%hd", nVal);
			break;

		case GEM_NUM_SITES:
			g_rc2asl.m_pEquipCntl->getLog()->add(DiagL03, "RC2C",
				"Number of sites = %hd", nVal);
			break;
		
		default:
			g_rc2asl.m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
				"UNKNOWN INT VALUE from ASL: ID=%hd", nVal);
			break;
	}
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
            BOOL b3 = ExportF4(&IntFromAsl);
			if ((b1 && b2 && b3))
			{
				//2. Create control object
				m_pAslCtrl = CAslCtrl::Instate();
			
				//3. Init control object and prepare pipe
				//   Control object generated error message if any. 
                int iAslCtrlInit = m_pAslCtrl->Init();
				if(iAslCtrlInit == eInitOK)
				{ 
                    //Send binning info
                    m_pAslCtrl->SetStatusSendInfo(TRUE);
                    
                    //Set login name
                    const VarCfgItem* pVarItem = 
						m_pEquipCntl->getVarCfgItem("LoginName");
                    
                    char* pszLoginName = 
						new char[pVarItem->getMaxCount() + 1];
                    SECS_COUNT nCount = m_pEquipCntl->getVarValue(pVarItem->getID(), 
						pszLoginName);
					
                    pszLoginName[nCount] = '\0';
                   
                                                                  
				    if(!m_pAslCtrl->SetLoginName(pszLoginName))
				    {
					    iRet = RC2ASL_VATE_CNTL_ERR;      
				    }

                    delete[] pszLoginName;

                    SECS_U1 nVal = 0;
                    m_pEquipCntl->getVarValue("SkipSystemReset", &nVal);

                    m_pAslCtrl->SetSkipResetSystem(nVal);

					//Set networked mode
					char szPath[MAX_PATH + 1];
                    nCount = m_pEquipCntl->getVarValue("NetConfigPath", szPath);
					szPath[nCount] = '\0';
					m_pAslCtrl->SetNetConfigPath(szPath);

					//set SOFTREV var value;
					std::string sVATEVer = "5.2";
					getVATEVersion(sVATEVer);

					m_pEquipCntl->setVarValue("GemSoftRev", 
						sVATEVer.c_str(), sVATEVer.length());
						

					if(switchTo(WORKSTATION_READY))
					{
						iRet = RC2_OK;
					}
					else
					{
						iRet = RC2ASL_PSS_ERR;
					}
				}
				else if(iAslCtrlInit == eErrorAslActive)
				{
					iRet = RC2ASL_VATE_STARTED_ERR;	
				}
                else if(iAslCtrlInit == eErrorInstance2)
				{
					iRet = RC2ASL_VATE_CNTL_INSTANCE;	
				}
                else
                {
                    iRet = RC2ASL_VATE_CNTL_ERR;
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

bool RC2Asl::done()
{
    bool bRet = true;
    if (m_pAslCtrl)
    {
        if(m_pAslCtrl->IsRemote())
		{	
            if(m_pAslCtrl->GoLocal() == 0)
            {
                bRet = false;
            }
        }
        if(bRet)
        {
            m_pAslCtrl->Disconnect();
            m_pAslCtrl = NULL;
        }
    }
    return bRet;
}

bool RC2Asl::getVATEVersion(std::string& sVersion)
{
	char base_path[_MAX_PATH] = {0};
	char exe_path[_MAX_PATH] = {0};

	char* vate_base = getenv("CSC_VATE_BASE");
	if (vate_base)
	{
		strcpy(base_path, vate_base);
	}
	else
	{
		strcpy(base_path,"c:\\asl_nt");
	}

	strcpy(exe_path, base_path);
	strcat(exe_path, "\\system\\bin\\asl.exe ");

	DWORD handle = 0;
	DWORD dwSize = GetFileVersionInfoSize(exe_path, &handle);
	
	void* buf = malloc(dwSize);
	if (!GetFileVersionInfo(exe_path, 0, dwSize, buf))
	{
		free(buf);
		return false;
	}

	void* pvoid = NULL;
	UINT len = 0;
	if (!VerQueryValue(buf, "\\", &pvoid, &len))
	{
		free(buf);
		return false;
	}

	VS_FIXEDFILEINFO* pVerInfo = (VS_FIXEDFILEINFO*)pvoid;
	WORD w1 = HIWORD(pVerInfo->dwFileVersionMS);
	WORD w2 = LOWORD(pVerInfo->dwFileVersionMS);
	
	free(buf);

	std::string sVerTemp;
	format(sVerTemp, "%hu.%hu", w1, w2);

	if(sVerTemp.length() > 6)
	{
		sVersion.assign(sVerTemp.begin(), 6);
	}
	else
	{
		sVersion = sVerTemp;
	}

	return true;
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

            //signal actual process state event
     		m_pEquipCntl->setEvent(getStateEventName(newState));

            m_pEquipCntl->getLog()->add(DiagL05, "PSCH", 
                "Current process state: %s", getStateName(newState));

			performStateSpecificTask(newState);

            //NOTE: it is obligatory to call this function
            //when the process state is changed, it will 
            //set appropriate variable value and signal an event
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
            m_pEquipCntl->getLog()->add(PrgError, "PSCH", E.what());
        }
    }

    return bRet;
}

void RC2Asl::performStateSpecificTask(eAslState state)
{
    if(m_CurProcessState == WORKSTATION_READY)
    {
        //check if there is some set alarm
        std::list<VID> lstALID;
        m_pEquipCntl->getALIDList(lstALID);

        std::list<VID>::iterator iter;
        for (iter = lstALID.begin(); iter != lstALID.end(); ++iter)
        {
            const ALCfgItem* pItem = m_pEquipCntl->getALCfgItem(*iter);
            if(pItem->getAlarmStatus())
            {
                m_pEquipCntl->clearAlarm(*iter);
            }
        }

        m_Scheme = eManual;
    }
    else if(m_CurProcessState == IDLE)
    {
        //check if there is some set alarm
        std::list<VID> lstALID;
        m_pEquipCntl->getALIDList(lstALID);

        std::list<VID>::iterator iter;
        for (iter = lstALID.begin(); iter != lstALID.end(); ++iter)
        {
            const ALCfgItem* pItem = m_pEquipCntl->getALCfgItem(*iter);
            if(pItem->getAlarmStatus())
            {
                switchTo(IDLE_WITH_ALARMS);
                break;
            }
        }
    }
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
        m_pEquipCntl->getLog()->add(DiagL03, "RCEV", pszEventName);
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
                m_CurProcessState == NON_PRODUCTION_MODE ||
                m_CurProcessState == IDLE ||
                m_CurProcessState == IDLE_WITH_ALARMS)
            {
                bRet = true;
            }
        }
        break;
        case NON_PRODUCTION_MODE:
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
                m_CurProcessState == IDLE_WITH_ALARMS ||
                m_CurProcessState == STOPPING ||
                m_CurProcessState == SETTING_UP_PP ||
                m_CurProcessState == ABORTING)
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
			if (m_Scheme == eManual)
			{
			    //eManual
				if( m_CurProcessState == SETTING_UP_PP ||
                    m_CurProcessState == SETTING_UP_LOT ||
				    m_CurProcessState == END_OF_TEST)
				{
					bRet = true;
				}	
			}
			else
			{
                //eIntelligentHandler, eIntelligentProber, 
                //eSimpleParallelProber, eSimpleHandler
                if( m_CurProcessState == SETTING_UP_PP ||
                    m_CurProcessState == SETTING_UP_LOT ||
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
            if( m_CurProcessState == SETTING_UP_LOT)
            {
                bRet = true;
            }
        }
        break;
		case STARTING:
        {
            if (m_Scheme == eManual)
			{
                //eManual
                if( m_CurProcessState == READY ||
                    m_CurProcessState == END_OF_TEST)
                {
                    bRet = true;
                }
            }
            else
            {
                //eIntelligentHandler, eIntelligentProber, 
                //eSimpleParallelProber, eSimpleHandler
                if( m_CurProcessState == READY)
                {
                    bRet = true;
                }                
            }
        }
        break;
        case WORKING:
        {
            if (m_Scheme == eManual)
			{
                //eManual
                if( m_CurProcessState == STARTING )
                {
                    bRet = true;
                }
            }
            else
            {
                //eIntelligentHandler, eIntelligentProber, 
                //eSimpleParallelProber, eSimpleHandler
                if( m_CurProcessState == STARTING ||
                    m_CurProcessState == PAUSED)
                {
                    bRet = true;
                }                
            }
        }
        break;
        case PAUSING:
        {
            if (m_Scheme == eSimpleHandler ||
                m_Scheme == eIntelligentHandler ||
                m_Scheme == eIntelligentProber ||
                m_Scheme == eSimpleParallelProber)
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
            if (m_Scheme == eSimpleHandler ||
                m_Scheme == eIntelligentHandler ||
                m_Scheme == eIntelligentProber ||
                m_Scheme == eSimpleParallelProber)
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
            if (m_Scheme == eSimpleHandler ||
                m_Scheme == eIntelligentHandler ||
                m_Scheme == eIntelligentProber ||
                m_Scheme == eSimpleParallelProber)
			{
                if( m_CurProcessState == WORKING || 
                    m_CurProcessState == STARTING ||
                    m_CurProcessState == PAUSED || 
                    m_CurProcessState == SETTING_UP_PP)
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
            if (m_Scheme == eManual)
			{
                if( m_CurProcessState == SETTING_UP_LOT ||
                    m_CurProcessState == READY ||
				    m_CurProcessState == STARTING ||
                    m_CurProcessState == WORKING ||
                    m_CurProcessState == END_OF_TEST)
                {
                    bRet = true;
                }
            }
            else
            {
                //eIntelligentHandler, eIntelligentProber, 
                //eSimpleParallelProber, eSimpleHandler
                if( m_CurProcessState == SETTING_UP_PP ||
                    m_CurProcessState == SETTING_UP_LOT ||
                    m_CurProcessState == READY ||
					m_CurProcessState == STARTING ||
					m_CurProcessState == WORKING ||
                    m_CurProcessState == ALARM_PAUSED ||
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
        case ABORTING:
        {
            if (m_Scheme == eManual)
			{
                if( m_CurProcessState == SETTING_UP_LOT ||
                    m_CurProcessState == READY ||
				    m_CurProcessState == STARTING ||
                    m_CurProcessState == WORKING ||
                    m_CurProcessState == END_OF_TEST)
                {
                    bRet = true;
                }
            }
            else
            {
                //eIntelligentHandler, eIntelligentProber, 
                //eSimpleParallelProber, eSimpleHandler
                if( m_CurProcessState == SETTING_UP_PP ||
                    m_CurProcessState == SETTING_UP_LOT ||
                    m_CurProcessState == READY ||
					m_CurProcessState == STARTING ||
					m_CurProcessState == WORKING ||
                    m_CurProcessState == ALARM_PAUSED ||
                    m_CurProcessState == PAUSED ||
                    m_CurProcessState == PAUSING ||
                    m_CurProcessState == LOT_CLOSING ||
                    m_CurProcessState == END_OF_TEST ||
                    m_CurProcessState == STOPPING)
                {
                    bRet = true;
                }
            }
        }
        break;

        case END_OF_TEST:
        {
			if (m_Scheme == eManual)
			{
				if( m_CurProcessState == WORKING)
				{
					bRet = true;
				}
			}
            else
            {
                //eIntelligentHandler, eIntelligentProber, 
                //eSimpleParallelProber, eSimpleHandler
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
            if (m_Scheme == eManual)
			{
                //do nothing
            }
            else
			{
                //eIntelligentHandler, eIntelligentProber, 
                //eSimpleParallelProber, eSimpleHandler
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

        SendMessage(m_hwndCGEM, WM_LINKSTATECHANGE, (WPARAM)&linkState, NULL);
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

			SendNotifyMessage(m_hwndCGEM, WM_CONTROLSTATECHANGE, 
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

        SendNotifyMessage(m_hwndCGEM, WM_SPOOLSTATECHANGE, (WPARAM)&spoolState, NULL);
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
    
    pos = sPP.find(";", 0);
    if (pos != -1)
    {
        //step 1: define PRG and limitset
        std::string sTestProgram = sPP.substr(0, pos);
        std::string sLimSet = sPP.substr(pos + 1);
                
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
				if(m_pAslCtrl->SetOperName(sVal.c_str()) != TRANS_OK)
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
        else if(strcmp(pVarItem->getName(), "LoginName") == 0)
        {
			//LoginName can be set in any state 
			std::string sVal = "";
			readStrValue(uiID, diValue, sVal);
			if(!m_pAslCtrl->SetLoginName(sVal.c_str()))
			{
				//unable to set the value of LoginName
				EAC = 4;
			}
        }
        else if(strcmp(pVarItem->getName(), "SkipSystemReset") == 0)
        {
			//SkipSystemReset can be set in any state 
			SECS_U1 nVal = 0;
			readU1Value(uiID, diValue, nVal);
            m_pAslCtrl->SetSkipResetSystem(nVal);
        }
		else if(strcmp(pVarItem->getName(), "NetConfigPath") == 0)
        {
			//NetConfigPath can be set in any state 
			std::string sVal = "";
			readStrValue(uiID, diValue, sVal);
			m_pAslCtrl->SetNetConfigPath(sVal.c_str());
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
        canSwitchTo(NON_PRODUCTION_MODE))
    {
        setProcessStateTriggerEvent(TRG_FAIL_MODE_ON);
        switchTo(NON_PRODUCTION_MODE);
    }
}

void RC2Asl::asl_processFailModeOff()
{
	if (m_CurProcessState == NON_PRODUCTION_MODE &&
        canSwitchTo(INIT))
    {
        setProcessStateTriggerEvent(TRG_FAIL_MODE_OFF);
        switchTo(INIT);
    }
}

void RC2Asl::asl_processStopExecBegin()
{
	if (canSwitchTo(INIT))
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

void RC2Asl::asl_processLoginSuccess()
{
	if (m_CurProcessState == INIT &&
        canSwitchTo(IDLE))
    {
        setProcessStateTriggerEvent(TRG_LOGIN_SUCCESS);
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
        asl_setStrVarValue("GemPPExecName", m_sPPExecName.c_str());
        m_sPPExecName.erase();
        
        setProcessStateTriggerEvent(TRG_PP_SELECT_END);
        switchTo(SETTING_UP_LOT);
    }
}

void RC2Asl::asl_processPPSelectFail()
{
	if (m_CurProcessState == SETTING_UP_PP &&
        canSwitchTo(IDLE))
    {
        asl_setStrVarValue("GemPPExecName", NULL);
        m_sPPExecName.erase();

        setProcessStateTriggerEvent(TRG_PP_SELECT_FAIL);
        switchTo(IDLE);
    }
}

void RC2Asl::asl_processNewLotBegin()
{
	bool bSwitchTo = false;

	if (m_Scheme == eManual)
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
	if (canSwitchTo(READY))
	{
        setProcessStateTriggerEvent(TRG_NEW_LOT_END);
		switchTo(READY);
	}
}

void RC2Asl::asl_processLotEnd()
{
    if (m_Scheme == eManual)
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
			//switchTo(READY);
		}
	}
}


void RC2Asl::asl_processLotCloseBegin()
{
	if (m_Scheme != eManual)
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
	if (m_Scheme != eManual)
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

	if (m_Scheme == eManual)
	{
        //eManual
        if ((m_CurProcessState == READY || 
            m_CurProcessState == END_OF_TEST) &&
            canSwitchTo(STARTING))
        {
			bSwitchTo = true;
        }
    }
    else
    {
        if (m_CurProcessState == READY &&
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
	
    if (m_Scheme == eManual)
    {
        if ((m_CurProcessState == SETTING_UP_LOT ||
             m_CurProcessState == READY ||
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
        if ((m_CurProcessState == SETTING_UP_PP ||
             m_CurProcessState == SETTING_UP_LOT ||
             m_CurProcessState == READY ||
			 m_CurProcessState == STARTING ||
             m_CurProcessState == WORKING ||
             m_CurProcessState == PAUSING ||
             m_CurProcessState == PAUSED ||
             m_CurProcessState == ALARM_PAUSED ||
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

void RC2Asl::asl_processAbortBegin()
{
	bool bSwitchTo = false;
	
    if (m_Scheme == eManual)
    {
        if ((m_CurProcessState == SETTING_UP_LOT ||
             m_CurProcessState == READY ||
			 m_CurProcessState == STARTING ||
             m_CurProcessState == WORKING ||
             m_CurProcessState == END_OF_TEST ||
             m_CurProcessState == STOPPING) &&
             canSwitchTo(ABORTING))
        {
            bSwitchTo = true;
        }
    }
    else
    {
        if ((m_CurProcessState == SETTING_UP_PP ||
             m_CurProcessState == SETTING_UP_LOT ||
             m_CurProcessState == READY ||
			 m_CurProcessState == STARTING ||
             m_CurProcessState == WORKING ||
             m_CurProcessState == PAUSING ||
             m_CurProcessState == PAUSED ||
             m_CurProcessState == ALARM_PAUSED ||
             m_CurProcessState == LOT_CLOSING ||
             m_CurProcessState == END_OF_TEST ||
             m_CurProcessState == STOPPING) &&
             canSwitchTo(ABORTING))
        {
            bSwitchTo = true;
        }
    }

	if (bSwitchTo)
    {
        setProcessStateTriggerEvent(TRG_ABORT_BEGIN);
        switchTo(ABORTING);
    }
}

void RC2Asl::asl_processAbortEnd()
{
	if (m_CurProcessState == ABORTING &&
		canSwitchTo(IDLE))
    {
        setProcessStateTriggerEvent(TRG_ABORT_END);
        switchTo(IDLE);
        
        //need to clear GemPPExecName variable
        asl_setStrVarValue("GemPPExecName", NULL);
    }
}

void RC2Asl::asl_processPauseBegin()
{
	if (m_Scheme != eManual)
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
    if (m_Scheme != eManual)
    {
        if (canSwitchTo(PAUSED))
        {
            setProcessStateTriggerEvent(TRG_PAUSE_END);
            switchTo(PAUSED);
        }
    }
}

void RC2Asl::asl_processResumeBegin()
{
	if (m_Scheme != eManual)
    {
        if (canSwitchTo(WORKING))
        {
            setProcessStateTriggerEvent(TRG_RESUME_BEGIN);
            setProcessStateTriggerEvent(TRG_RESUME_END);
			switchTo(m_PrevProcessingState);
        }
    }
}

void RC2Asl::asl_processWaferEnd()
{
	if (m_Scheme != eManual)
    {
		setProcessStateTriggerEvent(TRG_WAFER_END);
    }
}

void RC2Asl::asl_processAlarmOn(short nVal)
{
	try
	{
		if (canSwitchTo(ALARM_PAUSED) ||
            canSwitchTo(IDLE_WITH_ALARMS))
		{
            switch(nVal)
            {
                case eYieldAlarm:
                    m_pEquipCntl->setAlarm("YieldMonitor");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "YieldMonitor alarm set");
                    break;
                case eDefectiveProg:
                    m_pEquipCntl->setAlarm("DefectiveProg");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "DefectiveProg alarm set");
                    break;
                case eStartingAlarm:
                    m_pEquipCntl->setAlarm("StartFail");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "StartFail alarm set");
                    break;
                case eRunTimeAlarm:
                    m_pEquipCntl->setAlarm("RuntimeError");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "RuntimeError alarm set");
                    break;
                case eDialogAlarm:
                    m_pEquipCntl->setAlarm("DialogAlarm");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "DialogAlarm alarm set");
                    break;
                case eTestExeCloseAlarm:
                    m_pEquipCntl->setAlarm("TestExeClose");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "TestExeClose alarm set");
                    break;
                case eAslExeCloseAlarm:
                    m_pEquipCntl->setAlarm("AslExeClose");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "AslExeClose alarm set");
                    break;

                default:
                    m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                        "Unknown AlarmSet received");
            }
            if(canSwitchTo(ALARM_PAUSED))
            {
                switchTo(ALARM_PAUSED);
            }
            else
            {
                switchTo(IDLE_WITH_ALARMS);
            }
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
			"Error setting alarm: %s", E.what());
	}	
}

void RC2Asl::asl_processAlarmOff(short nVal)
{
	try
	{
		if (canSwitchTo(PAUSED) || 
            canSwitchTo(IDLE))
		{
            switch(nVal)
            {
                case eYieldAlarm:
                    m_pEquipCntl->clearAlarm("YieldMonitor");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "YieldMonitor alarm clear");
                    break;
                case eDefectiveProg:
                    m_pEquipCntl->clearAlarm("DefectiveProg");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "DefectiveProg alarm clear");
                    break;
                case eStartingAlarm:
                    m_pEquipCntl->clearAlarm("StartFail");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "StartFail alarm clear");
                    break;
                case eRunTimeAlarm:
                    m_pEquipCntl->clearAlarm("RuntimeError");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "RuntimeError alarm clear");
                    break;
                case eDialogAlarm:
                    m_pEquipCntl->clearAlarm("DialogAlarm");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "DialogAlarm alarm clear");
                    break;
                case eTestExeCloseAlarm:
                    m_pEquipCntl->clearAlarm("TestExeClose");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "TestExeClose alarm clear");
                    break;
                case eAslExeCloseAlarm:
                    m_pEquipCntl->clearAlarm("AslExeClose");
                    m_pEquipCntl->getLog()->add(DiagL03, "RCAL", "AslExeClose alarm clear");
                    break;

                default:
                    m_pEquipCntl->getLog()->add(PrgError, "RC2C", 
                        "Unknown AlarmClear received");
            }
            if(canSwitchTo(PAUSED))
            {
                switchTo(PAUSED);
            }
            else
            {
                switchTo(IDLE);
            }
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
			"Error clearing alarm: %s", E.what());
	}	
}

void RC2Asl::asl_processScheme(short nVal)
{
    m_Scheme = (Device_scheme)nVal;

    try
    {
        m_pEquipCntl->setVarValue("DeviceScheme", &nVal);
    }
    catch(CGEMErr& E)
	{
		m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
			"Error setting 'DeviceScheme' DV value: %s", E.what());
	}	
}

void RC2Asl::asl_processBinNumberInt(short nVal)
{
    try
    {
        m_pEquipCntl->setVarValue("BinNumberInt", &nVal);
    }
    catch(CGEMErr& E)
	{
		m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
			"Error setting 'BinNumberInt' DV value: %s", E.what());
	}
}

void RC2Asl::asl_processSiteNumber(short nVal)
{
    try
    {
        m_pEquipCntl->setVarValue("SiteNumber", &nVal);
    }
    catch(CGEMErr& E)
	{
		m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
			"Error setting 'SiteNumber' DV value: %s", E.what());
	}
}

void RC2Asl::asl_processXCoord(short nVal)
{
    try
    {
        m_pEquipCntl->setVarValue("XCoord", &nVal);
    }
    catch(CGEMErr& E)
	{
		m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
			"Error setting 'XCoord' DV value: %s", E.what());
	}
}

void RC2Asl::asl_processYCoord(short nVal)
{   
    try
    {
        m_pEquipCntl->setVarValue("YCoord", &nVal);
    }
    catch(CGEMErr& E)
	{
		m_pEquipCntl->getLog()->add(PrgError, "RC2A", 
			"Error setting 'YCoord' DV value: %s", E.what());
	}
}

void RC2Asl::asl_processGoLocal()
{
	if(m_pEquipCntl->getControlState() == cgOnlineRemote)
    {
		if(!m_bLocalCalled)
		{	
			m_pEquipCntl->goLocal();
			m_pEquipCntl->getLog()->add(DiagL03, "RC2C", 
                "ASL forces switch to local mode");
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

void RC2Asl::asl_sendEventReport(const char* pszCEID)
{
    assert(pszCEID);
    try
    {
        m_pEquipCntl->setEvent(pszCEID);
        m_pEquipCntl->getLog()->add(DiagL03, "RCEV", pszCEID);
    }
    catch(CGEMErr& E)
    {
        m_pEquipCntl->getLog()->add(PrgError, "RC2V", 
            "Error sending '%s' event report: %s", pszCEID, E.what());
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
                
                if(m_Scheme == eIntelligentHandler || 
                   m_Scheme == eIntelligentProber)
                {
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
                else if(m_Scheme == eSimpleHandler)
                {
                    if (nCount == 1)
                    {
					    if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					    {
                            //Command has one parameter
						    HCACK = asl_cmdNewLot(diCommand);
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
                else if(m_Scheme == eSimpleParallelProber)
                {
                    if (nCount == 4)
                    {
					    if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					    {
                            //Command has four parameters
						    HCACK = asl_cmdNewLot(diCommand);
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
                    HCACK = HCACK_CAN_NOT_PERFORM_NOW;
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
            if (strcmp(pszCmdName, "ABORT") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 0)
                {
					if(m_pEquipCntl->getControlState() == cgOnlineRemote)
					{
						//Command has no parameters
						HCACK = asl_cmdAbort();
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

			else
            if (strcmp(pszCmdName, "SETUP-HANDLER") == 0)
            {
                asl_procSetupHandler(pszCmdName, diCommand, diRespond, HCACK);
            }
            else
            if (strcmp(pszCmdName, "SET-STDF-STRING") == 0)
            {
                //processing the command if parameters are correct
                nCount = diCommand.GetNextValue(SEMI_L);
                if (nCount == 2)
                {
                    nCount = diCommand.GetNextValue(SEMI_L);
                    if (nCount == 2)
                    {
                        nCount = diCommand.GetNextCount();
                        
                        char* pszParamName = new char[nCount+1];
                        
                        nCount = diCommand.GetNextValue(SEMI_A, pszParamName);
                        pszParamName[nCount] = 0;
                        
                        if(strcmp(pszParamName, "STR_NAME") == 0)
                        {
                            char szStrName[MAX_STDF_RECORD_LEN + 1];             
                            nCount = diCommand.GetNextValue(SEMI_A, szStrName);
                            szStrName[nCount] = '\0';

                            nCount = diCommand.GetNextValue(SEMI_L);
                            if (nCount == 2)
                            {
                                nCount = diCommand.GetNextCount();
                                
                                char* pszParamValue = new char[nCount+1];
                                
                                nCount = diCommand.GetNextValue(SEMI_A, pszParamValue);
                                pszParamValue[nCount] = 0;

                                if(strcmp(pszParamValue, "STR_VALUE") == 0)
                                {
                                    char szStrValue[MAX_STDF_VALUE_LEN + 1];             
                                    nCount = diCommand.GetNextValue(SEMI_A, szStrValue);
                                    szStrValue[nCount] = '\0';

                                    if(m_pEquipCntl->getControlState() == cgOnlineRemote)
                                    {
                                        HCACK = asl_cmdSetSTDFString(szStrName, szStrValue);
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

                                delete[] pszParamValue;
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
    
    m_pEquipCntl->getLog()->add(DiagL03, "RC2C", "%s %s", pszCmdName,
        SECSHelper::getHCACKDesc((SECS_B)HCACK));

    delete[] pszCmdName;
    delete[] pszParamName;

    return HCACK;
}

void RC2Asl::readSTR(CDataItem& di, std::string& sString, int iMaxLen) const
throw (SECSError::SECS_error)
{
    eSEMISecsType type = di.GetNextDataType();
    if (type == SEMI_A) 
    {
        //SEMI_A
        SECS_COUNT nCount = di.GetNextDataCount();
		if(iMaxLen >= 0)
		{
			if(nCount > iMaxLen)
			{
				throw SECSError::illegal_data_item_error();
			}
		}
        char* pszRCMD = new char[nCount+1];

        nCount = di.GetNextValue(type, pszRCMD);
        pszRCMD[nCount] = '\0';
        sString = pszRCMD;
        
        delete[] pszRCMD;
    }
    else
    {
        throw SECSError::illegal_data_item_error();
    }
}

void RC2Asl::readLIST_I4(CDataItem& di, 
						 std::list<int>& lstInt, 
						 int iMaxLen)
{
	eSEMISecsType type = di.GetNextDataType();
	if (type != SEMI_L) 
	{
		throw SECSError::illegal_data_item_error();
	}

	SECS_COUNT nCount = di.GetNextValue(SEMI_L);
	if((iMaxLen >= 0) && (nCount > iMaxLen))
	{
		throw SECSError::illegal_data_item_error();
	}

	SECS_I4 iVal;
	for(int i = 0; i < nCount; ++i)
	{
		di.GetNextValue(SEMI_I4, &iVal);
		lstInt.push_back(iVal);
	}
}

void RC2Asl::processCP(CDataItem& diCommand, std::string& sCPNAME)
throw (SECSError::SECS_error)
{
    SECS_COUNT nCount = diCommand.GetNextValue(SEMI_L);
    if(nCount != 2)
    {
        throw SECSError::illegal_data_item_error();
    }

    readSTR(diCommand, sCPNAME);
}

bool RC2Asl::composeSiteMask(bool bSitesListGiven, const std::list<int>& lstSites, 
					 int iMaxSites, int iMinSize, std::string& sSitesMask)
{
	std::list<int> lstTemp = lstSites;

	//sort and pack the list
	lstTemp.sort();
	lstTemp.unique();

	bool bRet = false;
	if(!bSitesListGiven)
	{
		sSitesMask = "";
		bRet = true;		
	}
	else
	{
		if(lstSites.empty())
		{
			sSitesMask = "All";
			bRet = true;	
		}
		else
		{
			if(iMaxSites > MAX_SITES_NUM) 
			{
				return false;
			}


			std::list<int>::const_iterator itMin = 
				std::min_element(lstSites.begin(), lstSites.end());

			std::list<int>::const_iterator itMax = 
				std::max_element(lstSites.begin(), lstSites.end());
			

			if(*itMin >= MIN_SITES_NUM  && *itMax <= MAX_SITES_NUM)
			{
				std::bitset<MAX_SITES_NUM> bset(0);

				std::list<int>::const_iterator iterList;
				for(iterList = lstSites.begin(); 
					iterList != lstSites.end(); 
					++iterList)
				{
					bset.set(*iterList - 1);
				}

				char szHex[MAX_SITES_NUM];
				memset(szHex, '0', MAX_SITES_NUM);
				
				char chHex = 0;
				int iHexPos = sizeof(szHex) - 1;
				for (int i = 0; i < MAX_SITES_NUM; i = i + 4)
				{
					chHex = bset[i] + (bset[i + 1] << 1) + 
						(bset[i + 2] << 2) + (bset[i + 3] << 3);

					szHex[iHexPos--] = (chHex < 10 ? chHex + 48 : chHex + 55);
				}
				sSitesMask.assign(szHex, sizeof(szHex));

				std::string::size_type ind;
				ind = sSitesMask.find_first_not_of("0", 0);
				sSitesMask.erase(0, ind);

				m_pEquipCntl->getLog()->add(DiagL03, "RC2C", 
					"Composed sites mask: '%s'", sSitesMask.c_str());
				
				bRet = true;
			}
		}
	}

	return bRet;
}

void RC2Asl::asl_procSetupHandler(const std::string& sRCMD,
                       CDataItem& diCommand, 
                       CDataItem& diRespond, 
                       eHCACK& HCACK)
{
	std::string sName;
	std::list<int> lstSite;
	int iSiteNum = -1;
	int iCategory = 0;
	bool bSitesListGiven = false;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "ACTIVESITELIST")
        {
			readLIST_I4(diCommand, lstSite);
			lstSite.sort();
			lstSite.unique();

			bSitesListGiven = true;
        }
        else if(sCPNAME == "ROBOTNAME")
        {
			readSTR(diCommand, sName);
        }
        else if(sCPNAME == "SITENUM")
        {
			diCommand.GetNextValue(SEMI_I4, &iSiteNum);
        }
		else if(sCPNAME == "CATEGORY")
        {
            diCommand.GetNextValue(SEMI_I4, &iCategory);
        }
        else
        {
            HCACK = HCACK_WRONG_PARAM;
			return;
        }
    }

    if(m_pEquipCntl->getControlState() == cgOnlineRemote)
    {
        HCACK = asl_cmdSetupHandler(sName, iSiteNum, iCategory, 
			lstSite, bSitesListGiven);
    }
    else
    {
        HCACK = HCACK_CAN_NOT_PERFORM_NOW;
    }
}

eHCACK RC2Asl::asl_cmdSetupHandler(const std::string& sName, 
								   int iSiteNum, 
								   int iCategory,
								   const std::list<int>& lstSite,
								   bool bSitesListGiven)
{
	eHCACK ret = HCACK_OTHER;

	if (m_CurProcessState == SETTING_UP_LOT ||
		m_CurProcessState == READY ||
		m_CurProcessState == PAUSED ||
		m_CurProcessState == END_OF_TEST)
	{
		std::string sSties;
		if(composeSiteMask(bSitesListGiven, lstSite, iSiteNum, 1, sSties))
		{
			int iErrCode = m_pAslCtrl->SetupHandler(sName.c_str(), iSiteNum, 
				iCategory, (char*)sSties.c_str());

			if(iErrCode == TRANS_OK)
			{
				ret = HCACK_DEFERRED_RUN;
			}
			else
			{
				addErrDescToLog("RC2C", "SetupHandler()", iErrCode);
			}
		}
		else
		{
			addErrDescToLog("RC2C", "composeSiteMask()", 0);
		}
	}
	else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}

	return ret;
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
			addErrDescToLog("RC2C", "LaunchAsl()", FALSE);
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

    if (canSwitchTo(INIT) && !m_bStopExecCalled &&
        (m_CurProcessState == IDLE || m_CurProcessState == IDLE_WITH_ALARMS))
    {
		int iErrCode = m_pAslCtrl->CloseAsl();
        if (iErrCode == TRANS_OK)
		{
            ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "CloseAsl()", iErrCode);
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
                    //store the PPID in order to set GemPPExecName variable value
                    //after successful load
                    m_sPPExecName = pszPPName;
                    
					int iErrCode = m_pAslCtrl->LoadProgram(pszPrgName, pszLimitSet);
					if(iErrCode == TRANS_OK)
					{
						ret = HCACK_DEFERRED_RUN;
					}
					else
					{
						addErrDescToLog("RC2C", "LoadProgram()", iErrCode);
					}
				}
			}
        }
        delete[] pszBody;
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
         //canSwitchTo(STARTING) && !m_bStartCalled)
         canSwitchTo(STARTING))
    {
		int iErrCode = m_pAslCtrl->StartProgram();
        if(iErrCode == TRANS_OK)
		{
			//this flag will prevent from  reentry to this 
			//function if previously
			//this function was called. 
			//m_bStartCalled = true;

			ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "StartProgram()", iErrCode);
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
         m_CurProcessState == SETTING_UP_LOT) &&
         canSwitchTo(SETTING_UP_LOT))
    {
		int iErrCode = m_pAslCtrl->NewLot();
        if (iErrCode == TRANS_OK)
		{
            ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "NewLot()", iErrCode);
		}
    }
    else
	{
        ret = HCACK_CAN_NOT_PERFORM_NOW;
	}

    return ret;
}

eHCACK RC2Asl::asl_cmdNewLot(CDataItem& diParam)
{
    eHCACK ret = HCACK_OK;
        
    ret = validateS2F41ParamName(diParam, "LOTID");

    if(ret == HCACK_OK)
    {
        char szLotID[MAX_LOTID_STR_LEN + 1];
        SECS_COUNT nCount = diParam.GetNextValue(SEMI_A, szLotID);
        szLotID[nCount] = '\0';

        if(m_Scheme == eManual || 
           m_Scheme == eSimpleHandler)
        {
            //stop parsing parameters and call the new lot with one 
            //parameter
            if ((m_CurProcessState == END_OF_TEST||
                 m_CurProcessState == PAUSED ||
                 m_CurProcessState == READY ||
                 m_CurProcessState == SETTING_UP_LOT) &&
                 canSwitchTo(SETTING_UP_LOT))
            {
				int iErrCode = m_pAslCtrl->NewLot(szLotID);
                if (iErrCode == TRANS_OK)
		        {
                    ret = HCACK_DEFERRED_RUN;
		        }
		        else
		        {
                    addErrDescToLog("RC2C", "NewLot(1)", iErrCode);
                    ret = HCACK_OTHER;
		        }
            }
            else
	        {
                ret = HCACK_CAN_NOT_PERFORM_NOW;
	        }
        }
        else
        {
            ret = validateS2F41ParamName(diParam, "WAFERID");
            if(ret == HCACK_OK)
            {
                char szWaferID[MAX_SUBLOTID_STR_LEN + 1];
                nCount = diParam.GetNextValue(SEMI_A, szWaferID);
                szWaferID[nCount] = '\0';

                ret = validateS2F41ParamName(diParam, "WAFCNT");
                if(ret == HCACK_OK)
                {
                    SECS_U4 WafCnt;
                    nCount = diParam.GetNextValue(SEMI_U4, &WafCnt);

                    ret = validateS2F41ParamName(diParam, "MISWAF");
                    if(ret == HCACK_OK)
                    {
                        char szMisWaf[MAX_MISWAFERS_STR_LEN+ 1];
                        nCount = diParam.GetNextValue(SEMI_A, szMisWaf);
                        szMisWaf[nCount] = '\0';

                        //stop parsing parameters and call the new lot with one 
                        //parameter
                        if ((m_CurProcessState == END_OF_TEST||
                             m_CurProcessState == PAUSED ||
                             m_CurProcessState == READY ||
                             m_CurProcessState == SETTING_UP_LOT) &&
                             canSwitchTo(SETTING_UP_LOT))
                        {
							int iErrCode = m_pAslCtrl->NewLot(szLotID, szWaferID, WafCnt, szMisWaf);
                            if (iErrCode == TRANS_OK)
		                    {
                                ret = HCACK_DEFERRED_RUN;
		                    }
		                    else
		                    {
			                    addErrDescToLog("RC2C", "NewLot(4)", iErrCode);
                                ret = HCACK_OTHER;
		                    }
                        }
                        else
	                    {
                            ret = HCACK_CAN_NOT_PERFORM_NOW;
	                    }
                    }
                }
            }
        }
    }
   

    return ret;
}

eHCACK RC2Asl::validateS2F41ParamName(CDataItem& diParam, 
                                      const char* pszParamName)
{
    assert(pszParamName != NULL);
    
    eHCACK ret = HCACK_WRONG_PARAM;
    
    SECS_COUNT nCount = diParam.GetNextValue(SEMI_L);
    if (nCount == 2)
    {
        nCount = diParam.GetNextCount();

        char* pszTemp = new char[nCount + 1];

        nCount = diParam.GetNextValue(SEMI_A, pszTemp);
        pszTemp[nCount] = 0;
    
        if(strcmp(pszTemp, pszParamName) == 0)
        {
            ret = HCACK_OK;
        }

        delete[] pszTemp;
    }

    return ret;

}

eHCACK RC2Asl::asl_cmdCloseLot()
{
	eHCACK ret = HCACK_OTHER;

	if (m_Scheme == eIntelligentHandler ||
        m_Scheme == eIntelligentProber || 
        m_Scheme == eSimpleParallelProber ||
        m_Scheme == eSimpleHandler)
    {
		if ((m_CurProcessState == PAUSED||
			 m_CurProcessState == WORKING) &&
			 canSwitchTo(LOT_CLOSING))
		{
			int iErrCode = m_pAslCtrl->CloseLot();
			if (iErrCode == TRANS_OK)
			{
				ret = HCACK_DEFERRED_RUN;
			}
			else
			{
				addErrDescToLog("RC2C", "CloseLot()", iErrCode);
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
		ret = HCACK_CAN_NOT_PERFORM_NOW;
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
		int iErrCode = m_pAslCtrl->StopProgram();
        if(iErrCode == TRANS_OK)
		{
			ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "StopProgram()", iErrCode);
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

eHCACK RC2Asl::asl_cmdAbort()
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
         m_CurProcessState == ALARM_PAUSED ||
         m_CurProcessState == STOPPING) &&
         canSwitchTo(ABORTING))
    {
		int iErrCode = m_pAslCtrl->AbortProgram();
        if(iErrCode == TRANS_OK)
		{
			ret = HCACK_DEFERRED_RUN;
		}
		else
		{
			addErrDescToLog("RC2C", "AbortProgram()", iErrCode);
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

eHCACK RC2Asl::asl_cmdPause()
{
	eHCACK ret = HCACK_OTHER;

	
    if ((m_CurProcessState == WORKING) &&
		 canSwitchTo(PAUSING))
	{
        if (m_Scheme == eSimpleHandler ||
            m_Scheme == eIntelligentHandler ||
            m_Scheme == eIntelligentProber || 
            m_Scheme == eSimpleParallelProber)
        {
			int iErrCode = m_pAslCtrl->PauseProgram();
		    if(iErrCode == TRANS_OK)
		    {
			    ret = HCACK_DEFERRED_RUN;
		    }
		    else
		    {
			    addErrDescToLog("RC2C", "PauseProgram()", iErrCode);
		    }
        }
        else
        {
            
            //eManual
            ret = HCACK_CMD_NOT_EXIST;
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

eHCACK RC2Asl::asl_cmdResume()
{
	eHCACK ret = HCACK_OTHER;

    if (m_CurProcessState == PAUSED)
	{
        if (m_Scheme == eSimpleHandler ||
            m_Scheme == eIntelligentHandler ||
            m_Scheme == eIntelligentProber || 
            m_Scheme == eSimpleParallelProber)
        {   
			int iErrCode = m_pAslCtrl->ResumeProgram();
		    if(iErrCode == TRANS_OK)
		    {
			    ret = HCACK_DEFERRED_RUN;
		    }
		    else
		    {
			    addErrDescToLog("RC2C", "ResumeProgram()", iErrCode);
		    }
        }
        else
        {
            //eManual
            ret = HCACK_CMD_NOT_EXIST;
        }
	}
	else
	{
		ret = HCACK_CAN_NOT_PERFORM_NOW;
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

eHCACK RC2Asl::asl_cmdSetSTDFString(const char* pszStrName, 
                                    const char* pszStrValue)
{
    eHCACK ret = HCACK_OTHER;
    
    if ((m_CurProcessState == READY ||
        m_CurProcessState == WORKING ||
        m_CurProcessState == PAUSED))
    {
        int iErrCode = m_pAslCtrl->SetSTDFString(pszStrName, pszStrValue);
        if(iErrCode == TRANS_OK)
        {
            ret = HCACK_OK;
        }
        else
        {
            addErrDescToLog("RC2C", "SetSTDFString()", iErrCode);
        }
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }
    return ret;
}

void RC2Asl::addErrDescToLog(const char* szFrom, 
							 const char* szErrDesc, 
							 int iErr)
{
	m_pEquipCntl->getLog()->add(PrgError, szFrom, "Error in %s: errcode %d", 
		szErrDesc, iErr);
}

const char* RC2Asl::getStateEventName(eAslState state)
{
    if (state == POWER_OFF)
        return "PowerOff";
    else if (state == WORKSTATION_READY)
        return "WorkstationReady";
    else if (state == INIT)
        return "Init";
    else if (state == NON_PRODUCTION_MODE)
        return "NonProductionMode";
	else if (state == IDLE)
        return "Idle";
    else if (state == IDLE_WITH_ALARMS)
        return "IdleWithAlarms";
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
    else if (state == ABORTING)
        return "Aborting";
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
    else if (state == NON_PRODUCTION_MODE)
        return "NON_PRODUCTION_MODE";
	else if (state == IDLE)
        return "IDLE";
    else if (state == IDLE_WITH_ALARMS)
        return "IDLE_WITH_ALARMS";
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
    else if (state == ABORTING)
        return "ABORTING";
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
    else if(err == RC2ASL_VATE_CNTL_INSTANCE)
	{
		return "Error while initializing connection to VATE, second controller instance";
	}
	else if(err == RC2ASL_VATE_CNTL_ERR)
	{
		return "Error while initializing VATE controller object";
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