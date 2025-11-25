//-----------------------------------------------------------------------------
//
//  Workfile:       RC2Sim.cpp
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

//  Date:           19 Feb, 2005
//  Author:         Armen Margaryan
//  Comment:        A modification is made to allow all remote commands 
//                  return the HCACK first and then send collection event 
//                  reports. 
//
//  Date:           27/01/2005
//  Author:         Armen Margaryan
//  Comment:        workingThread thread blocking problem due to 
//                  Thread::sleep() corrected.
//
//  Date:           26/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "RC2Sim.h"
#include <iostream>

RC2Sim::RC2Sim() : RC2Equip()
{
    m_CurProcessState = POWER_OFF;
    m_PrevProcessState = POWER_OFF;
    m_PrevProcessingState = POWER_OFF;
    
    m_bStopExecCalled = false;
    m_bStartCalled = false;

    m_pStartExecThread = NULL;
    m_pStopExecThread = NULL;
    m_pPPSelectThread = NULL;
    m_pStartThread = NULL;
    m_pStopThread = NULL;
    m_pPauseThread = NULL;
    m_pResumeThread = NULL;
    m_pAbortThread = NULL;
    m_pWorking = NULL;

    m_bGlobalPause = false;
}

RC2Sim::~RC2Sim()
{
    terminate();
}

bool RC2Sim::init()
{
    return switchTo(WORKSTATION_READY);
}

const char* RC2Sim::getStateName(eSIMState state)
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

bool RC2Sim::switchTo(eSIMState newState)
{
    bool bRet = false;
    if (canSwitchTo(newState))
    {
        m_prot.lock();
        m_PrevProcessState = m_CurProcessState;
        m_CurProcessState = newState;
        m_prot.unlock();

        m_pEquipCntl->getLog()->add(DiagL05, "R2SM", 
            "Current process state: %s", getStateName(newState));

        if (m_CurProcessState == SETTING_UP ||
            m_CurProcessState == READY ||
            m_CurProcessState == WORKING ||
            m_CurProcessState == END_OF_TEST)
        {
            m_PrevProcessingState = newState;
        }
        
        try
        {
            m_pEquipCntl->setEvent(getStateName(newState));

            //note that it is obligatory to call this function
            //when the process state is changed, it will 
            //set appropriate variable values and signal an event
            //to the host that process state is changed
            setProcessState(m_CurProcessState, m_PrevProcessState);

            
            bRet = true;
        }
        catch(CGEMErr& E)
        {
            m_pEquipCntl->getLog()->add(PrgError, 
                "R2SM", E.what());
        }
                    
    }

    return bRet;
}

bool RC2Sim::canSwitchTo(eSIMState newState)
{
    bool bRet = false;

    m_prot.lock();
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
    m_prot.unlock();
    return bRet;
}

bool RC2Sim::validatePP(const char* PPID, unsigned char* pBody, 
                        uint32 uiSize)
{
    bool bRet = false;

    //the process program for simulator contains the 
    //name of currently existing in the equipment's file system
    //file. During validation we figure out if we can open
    //this file and if so, we suppose, that the process program is valid.

    //Of course, for real equipment the process program and its content
    //can be quite different and analyzed differently.
    
    if (uiSize <= PATH_MAX)
    {
        std::basic_string <char>::size_type pos = 0;

	    std::string sPP = (const char*)pBody;
        std::string sFileName;
        
        pos = sPP.find(";", 0);
        if (pos != std::string::npos)
        {
            sFileName = sPP.substr(0, pos);
        }
        else
        {
            sFileName = sPP;
        }

        FILE* pp = NULL; 
        if((pp = fopen(sFileName.c_str(), "rb")) != NULL )
        {
            bRet = true;
            fclose(pp);
        }
    }

    return bRet;
}


eHCACK RC2Sim::hostRemoteCommand(CDataItem& diCommand, 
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
			m_pEquipCntl->getLog()->add(Info, "R2SM",  
				"Received %s command from host", pszCmdName);
            
            
			if (strcmp(pszCmdName, "START-EXEC") == 0)
			{
				//processing the command if parameters are correct
				nCount = diCommand.GetNextValue(SEMI_L);
				if (nCount == 0)
				{
                    if(m_pEquipCntl->getControlState() == cgOnlineRemote)
                    {
                        //Command has no parameters
					    HCACK = cmdStartExec();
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
					    HCACK = cmdStopExec();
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
				//PP-SELECT param format is:
				//<L 1
				//  <L 2
				//      <A "PPID">
				//      <A [PPNAME]>
				//  >
				//>
            
				//processing the command if parameters are correct
				nCount = diCommand.GetNextValue(SEMI_L);
				if (nCount == 1)
				{
					nCount = diCommand.GetNextValue(SEMI_L);
					if (nCount == 2)
					{
						nCount = diCommand.GetNextCount();
						pszParamName = new char[nCount + 1];
						pszParamName[nCount] = 0;
                    
						nCount = diCommand.GetNextValue(SEMI_A, pszParamName);
						if(strcmp(pszParamName, "PPID") == 0)
						{
							char szPPName[MAX_PPID + 1];             
							nCount = diCommand.GetNextValue(SEMI_A, szPPName);
							szPPName[nCount] = 0;

                            if(m_pEquipCntl->getControlState() == cgOnlineRemote)
                            {
							    HCACK = cmdPPSelect(szPPName);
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
					    HCACK = cmdStart();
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
					    HCACK = cmdStop();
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
					    HCACK = cmdPause();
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
					    HCACK = cmdResume();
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
					    HCACK = cmdAbort();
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
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
                "Error in hostRemoteCommand function, wrong SECS message");
        }
    }
    catch (SECSError::SECS_error) 
    {
        m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in hostRemoteCommand function, SECS error");
    }


    if (HCACK == HCACK_WRONG_PARAM)
    {
        //return the same message
        diRespond = diCommand;
    }

    m_pEquipCntl->getLog()->add(Info, "R2SM", "%s %s", pszCmdName,
        SECSHelper::getHCACKDesc((SECS_B)HCACK));

    delete[] pszCmdName;
    delete[] pszParamName;

    return HCACK;
}

SECS_B RC2Sim::terminalDisplaySingle(SECS_B TID, const char* pszText)
{
    std::cout << (int)TID << " " << pszText << std::endl;
    
    //note that we call base class
    return RC2Equip::terminalDisplaySingle(TID, pszText);
}

SECS_B RC2Sim::terminalDisplayMulti(SECS_B TID, 
                                    std::list<std::string>& lstTextLines)
{
    std::list<std::string>::iterator iter;

    for (iter = lstTextLines.begin(); iter != lstTextLines.end(); ++iter)
    {
        std::cout << (int)TID << " " << *iter << std::endl;
    }
    
    //note that we call base class
    return RC2Equip::terminalDisplayMulti(TID, lstTextLines);
}


eHCACK RC2Sim::cmdStartExec()
{
    eHCACK ret = HCACK_OTHER;

    if (m_CurProcessState == WORKSTATION_READY &&
        canSwitchTo(INIT))
    {
        try
        {
            if (m_pStartExecThread)
            {
                delete m_pStartExecThread;
                m_pStartExecThread = NULL;
            }

            m_pStartExecThread = new Thread(cmdStartExecThread,
                this);

            ret = HCACK_DEFERRED_RUN;
        }
        catch (CGEMErr& E) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
                "Error in cmdStartExec function, sync object error");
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

eHCACK RC2Sim::cmdStopExec()
{
    eHCACK ret = HCACK_OTHER;

    if ((m_CurProcessState == WORKSTATION_READY ||
         m_CurProcessState == IDLE ||
         m_CurProcessState == IDLE_WITH_ALARMS)&&
         canSwitchTo(WORKSTATION_READY) && !m_bStopExecCalled)
    {
        try
        {
            //this flag will prevent from reentry to this function 
            //if previously this function was called. 
            //Flag will reset in appropriate thread function 
            //when operation is finished or in the following catch block.
            m_bStopExecCalled = true;

            if (m_pStopExecThread)
            {
                delete m_pStopExecThread;
                m_pStopExecThread = NULL;
            }

            m_pStopExecThread = new Thread(cmdStopExecThread,
                this);

            ret = HCACK_DEFERRED_RUN;
        }
        catch (CGEMErr& E) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
            
            m_bStopExecCalled = false;
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
                "Error in cmdStopExec function, sync object error");
            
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

eHCACK RC2Sim::cmdPPSelect(const char* pszPPName)
{
    eHCACK ret = HCACK_OTHER;

    if (m_CurProcessState == IDLE &&
        canSwitchTo(SETTING_UP))
    {
        PPSelectPrm* pPrm = NULL;
        try
        {
            if (m_pPPSelectThread)
            {
                delete m_pPPSelectThread;
                m_pPPSelectThread = NULL;
            }
            
            //this will be deleted in called thread
            pPrm = new PPSelectPrm;
            pPrm->pRC = this;
            
            //this will be deleted in called thread
            pPrm->pszPPID = new char[strlen(pszPPName) + 1];
            strcpy(pPrm->pszPPID, pszPPName);

            m_pPPSelectThread = new Thread(cmdPPSelectThread,
                pPrm);

            ret = HCACK_DEFERRED_RUN;
        }
        catch (CGEMErr& E) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
            
            delete[] pPrm->pszPPID;
            delete pPrm;
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
                "Error in cmdPPSelect function, sync object error");
            
            delete[] pPrm->pszPPID;
            delete pPrm;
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

eHCACK RC2Sim::cmdStart()
{
    eHCACK ret = HCACK_OTHER;

    if (m_CurProcessState == READY &&
        canSwitchTo(WORKING) && !m_bStartCalled)
    {
        try
        {
            //this flag will prevent from reentry to this function 
            //if previously this function was called. 
            //Flag will reset in appropriate thread function 
            //when operation is finished or in the following catch block.
            m_bStartCalled = true;
            
            if (m_pStartThread)
            {
                delete m_pStartThread;
                m_pStartThread = NULL;
            }

            m_pStartThread = new Thread(cmdStartThread,
                this);

            ret = HCACK_DEFERRED_RUN;
        }
        catch (CGEMErr& E) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
            
            m_bStartCalled = false;
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
                "Error in cmdStart function, sync object error");
            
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

eHCACK RC2Sim::cmdStop()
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

            if (m_pStopThread)
            {
                delete m_pStopThread;
                m_pStopThread = NULL;
            }

            m_pStopThread = new Thread(cmdStopThread,
                this);

            ret = HCACK_DEFERRED_RUN;
        }
        catch (CGEMErr& E) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
                "Error in cmdStop function, sync object error");
        }
    }
    else if (m_CurProcessState == STOPPING ||
             m_CurProcessState == IDLE)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

eHCACK RC2Sim::cmdPause()
{
    eHCACK ret = HCACK_OTHER;

    //TSEM allows to PAUSE in the following STATES:
    //SETTING_UP, READY, WORKING, END_OF_TEST
    ///However, we will allow to pause only in WORKING
    //state, since we have a loop only there in this simulator

    //if ((m_CurProcessState == SETTING_UP ||
    //    m_CurProcessState == READY ||
    //    m_CurProcessState == WORKING ||
    //    m_CurProcessState == END_OF_TEST) && 
    //    canSwitchTo(PAUSING))

    if (m_CurProcessState == WORKING && 
        canSwitchTo(PAUSING))
    {
        try
        {
            if (m_pPauseThread)
            {
                delete m_pPauseThread;
                m_pPauseThread = NULL;
            }

            m_pPauseThread = new Thread(cmdPauseThread,
                this);

            ret = HCACK_DEFERRED_RUN;
        }
        catch (CGEMErr& E) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
                "Error in cmdPause function, sync object error");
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

eHCACK RC2Sim::cmdResume()
{
    eHCACK ret = HCACK_OTHER;

    if (m_CurProcessState == PAUSED && 
        canSwitchTo(CHECKING))
    {
        try
        {
            if (m_pResumeThread)
            {
                delete m_pResumeThread;
                m_pResumeThread = NULL;
            }

            m_pResumeThread = new Thread(cmdResumeThread,
                this);

            ret = HCACK_DEFERRED_RUN;
        }
        catch (CGEMErr& E) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
                "Error in cmdResume function, sync object error");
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

eHCACK RC2Sim::cmdAbort()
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
         m_CurProcessState == STOPPING ) &&
         canSwitchTo(ABORTING))
    {
        try
        {
            if (m_pAbortThread)
            {
                delete m_pAbortThread;
                m_pAbortThread = NULL;
            }

            m_pAbortThread = new Thread(cmdAbortThread,
                this);

            ret = HCACK_DEFERRED_RUN;
        }
        catch (CGEMErr& E) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
        }
        catch (SyncError::SyncError) 
        {
            m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
                "Error in cmdAbort function, sync object error");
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

int RC2Sim::cmdStartExecThread(void* pvParam, Event* pEvent)
{
    RC2Sim* pRC = (RC2Sim*)pvParam;
    
    try
    {
        pRC->m_pEquipCntl->setEvent("STARTEXEC-BEGIN");
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "START-EXEC begin");
        
        pRC->switchTo(INIT);

        //wait to simulate that command is executing
        pEvent->wait(CMD_START_EXEC_TIMEOUT);

        if (pRC->canSwitchTo(IDLE))
        {
            pRC->m_pEquipCntl->setEvent("STARTEXEC-END");
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                    "START-EXEC end");

            pRC->switchTo(IDLE);
        }
        else
        {
            pRC->m_pEquipCntl->setEvent("STARTEXEC-FAILED");
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                "START-EXEC failed");
            
            pRC->switchTo(WORKSTATION_READY);
        }
    }
    catch (CGEMErr& E) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
    }
    catch (SyncError::SyncError) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in cmdStartExecThread thread, sync object error");
    }

    return 0;
}

int RC2Sim::cmdStopExecThread(void* pvParam, Event* pEvent)
{
    RC2Sim* pRC = (RC2Sim*)pvParam;
    
    try
    {
        pRC->m_pEquipCntl->setEvent("STOPEXEC-BEGIN");
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "STOPEXEC-EXEC begin");


        //wait to simulate that command is executing
        pEvent->wait(CMD_STOP_EXEC_TIMEOUT);

        if (pRC->canSwitchTo(WORKSTATION_READY))
        {
            pRC->m_pEquipCntl->setEvent("STOPEXEC-END");
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                    "STOP-EXEC end");

            pRC->switchTo(WORKSTATION_READY);
        }
        else
        {
            pRC->m_pEquipCntl->setEvent("STOPEXEC-FAILED");
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                "STOP-EXEC failed");
        }
    }
    catch (CGEMErr& E) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
    }
    catch (SyncError::SyncError) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in cmdStopExecThread thread, sync object error");
    }

    pRC->m_bStopExecCalled = false;

    return 0;
}

int RC2Sim::cmdPPSelectThread(void* pvParam, Event* pEvent)
{
    PPSelectPrm* pPrm = (PPSelectPrm*)pvParam;
    RC2Sim* pRC = pPrm->pRC;
    char* pszPPID = pPrm->pszPPID;

    try
    {
        pRC->m_pEquipCntl->setEvent("PPSELECT-BEGIN");
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "PP-SELECT begin");

        pRC->switchTo(SETTING_UP);


        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "Loading %s PP, will take %u msec", 
            pszPPID, CMD_PPSELECT_TIMEOUT);
    
        //wait to simulate that command is executing
        if (!pEvent->wait(CMD_PPSELECT_TIMEOUT))
        {
            if (pRC->canSwitchTo(READY))
            {
                try
                {
                    //note that it is obligatory to call the function below
                    //since GEM standard requires to set GemPPExecName
                    //variable value according to the selected PP
                    pRC->setPPExecVar(pszPPID);
            
                    pRC->m_pEquipCntl->setEvent("PPSELECT-END");
                    pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                        "PP-SELECT end");

                    pRC->switchTo(READY);
                }
                catch(CGEMErr& E)
                {
                    pRC->m_pEquipCntl->setEvent("PPSELECT-FAILED");
                    pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", E.what());

                    pRC->switchTo(ALARM_PAUSED);
                }

            }
            else
            {
                pRC->m_pEquipCntl->setEvent("PPSELECT-FAILED");
                pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                    "PP-SELECT failed");
            }
        }
        else
        {
            pRC->m_pEquipCntl->getLog()->add(Warning, "R2SM", 
                    "Loading of %s PP was canceled", pszPPID);
        }
    }
    catch (CGEMErr& E) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
    }
    catch (SyncError::SyncError) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in cmdPPSelectThread thread, sync object error");
    }
    
    delete[] pszPPID;
    delete pPrm;

    return 0;
}

int RC2Sim::cmdStartThread(void* pvParam, Event* pEvent)
{
    RC2Sim* pRC = (RC2Sim*)pvParam;
    
    try
    {
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "START begin");
     
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "Starting of PP, will take %u msec", 
            CMD_START_TIMEOUT);

        pRC->m_pEquipCntl->setEvent("START-BEGIN");

        //wait to simulate that command is executing
        if (!pEvent->wait(CMD_START_TIMEOUT))
        {
            if (pRC->canSwitchTo(WORKING))
            {
                pRC->m_pEquipCntl->setEvent("START-END");
                pRC->m_pEquipCntl->getLog()->add(DiagL05, "R2SM", 
                        "START end");

                pRC->switchTo(WORKING);

                if (pRC->m_pWorking)
                {
                    delete pRC->m_pWorking;
                    pRC->m_pWorking = NULL;
                }

                pRC->m_pWorking = new Thread(pRC->workingThread, pRC);
            }
            else
            {
                pRC->m_pEquipCntl->setEvent("START-FAILED");
                pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                    "START failed");
            }
        }
        else
        {
            pRC->m_pEquipCntl->getLog()->add(Warning, "R2SM", 
                    "Starting of PP was canceled");
        }
    }
    catch (CGEMErr& E) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
    }
    catch (SyncError::SyncError) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in cmdStartThread thread, sync object error");
    }
    
    pRC->m_bStartCalled = false;

    return 0;
}

int RC2Sim::cmdStopThread(void* pvParam, Event* pEvent)
{
    RC2Sim* pRC = (RC2Sim*)pvParam;
    
    try
    {
        pRC->m_pEquipCntl->setEvent("STOP-BEGIN");
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "STOP begin");
            
        pRC->switchTo(STOPPING);

        //wait to simulate that command is executing
        pEvent->wait(CMD_STOP_TIMEOUT);

        if (pRC->canSwitchTo(IDLE))
        {
            //this will terminate the PP-SELECT thread gracefully
            if (pRC->m_pPPSelectThread)
            {
                delete pRC->m_pPPSelectThread;
                pRC->m_pPPSelectThread = NULL;
            }

            //this will terminate the START thread gracefully
            if (pRC->m_pStartThread)
            {
                delete pRC->m_pStartThread;
                pRC->m_pStartThread = NULL;
            }

            //this will terminate the WORKING thread gracefully
            if (pRC->m_pWorking)
            {
                delete pRC->m_pWorking;
                pRC->m_pWorking = NULL;
            }

            pRC->m_pEquipCntl->setEvent("STOP-END");
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                    "STOP end");

            pRC->switchTo(IDLE);
        }
        else
        {
            pRC->m_pEquipCntl->setEvent("STOP-FAILED");
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                "STOP failed");
        }
    }
    catch (CGEMErr& E) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
    }
    catch (SyncError::SyncError) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in cmdStopThread thread, sync object error");
    }

    return 0;
}

int RC2Sim::cmdPauseThread(void* pvParam, Event* pEvent)
{
    RC2Sim* pRC = (RC2Sim*)pvParam;
    
    try
    {
        pRC->m_pEquipCntl->setEvent("PAUSE-BEGIN");
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "PAUSE begin");

        pRC->switchTo(PAUSING);

        //wait to simulate that command is executing
        if (!pEvent->wait(CMD_PAUSE_TIMEOUT))
        {
            if (pRC->canSwitchTo(PAUSED))
            {
                pRC->m_pEquipCntl->setEvent("PAUSE-END");
                pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                        "PAUSE end");

                pRC->m_bGlobalPause = true;

                pRC->switchTo(PAUSED);
            }
        }
        else
        {
            pRC->m_pEquipCntl->getLog()->add(Warning, "R2SM", 
                    "Pause was canceled"); 
        }
    }
    catch (CGEMErr& E) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
    }
    catch (SyncError::SyncError) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in cmdPauseThread thread, sync object error");
    }

    return 0;
}

int RC2Sim::cmdResumeThread(void* pvParam, Event* pEvent)
{
    RC2Sim* pRC = (RC2Sim*)pvParam;
    
    try
    {
        pRC->m_pEquipCntl->setEvent("RESUME-BEGIN");
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "RESUME begin");

        pRC->switchTo(CHECKING);

        //wait to simulate that command is executing
        if (!pEvent->wait(CMD_RESUME_TIMEOUT))
        {
            if (pRC->canSwitchTo(WORKING) ||
                pRC->canSwitchTo(SETTING_UP) ||
                pRC->canSwitchTo(READY) ||
                pRC->canSwitchTo(END_OF_TEST))
            {
                pRC->m_pEquipCntl->setEvent("RESUME-END");
                pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                        "RESUME end");

                pRC->m_bGlobalPause = false;

                pRC->switchTo(pRC->m_PrevProcessingState);
            }
        }
        else
        {
            pRC->m_pEquipCntl->getLog()->add(Warning, "R2SM", 
                    "Resume was canceled"); 
        }
    }
    catch (CGEMErr& E) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
    }
    catch (SyncError::SyncError) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in cmdResumeThread thread, sync object error");
    }

    return 0;
}

int RC2Sim::cmdAbortThread(void* pvParam, Event* pEvent)
{
    RC2Sim* pRC = (RC2Sim*)pvParam;
    
    try
    {
        pRC->m_pEquipCntl->setEvent("ABORT-BEGIN");
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
            "ABORT begin");

        pRC->switchTo(ABORTING);

        //wait to simulate that command is executing
        pEvent->wait(CMD_ABORT_TIMEOUT);

        if (pRC->canSwitchTo(IDLE))
        {
            //this will terminate the PP-SELECT thread gracefully
            if (pRC->m_pPPSelectThread)
            {
                delete pRC->m_pPPSelectThread;
                pRC->m_pPPSelectThread = NULL;
            }

            //this will terminate the START thread gracefully
            if (pRC->m_pStartThread)
            {
                delete pRC->m_pStartThread;
                pRC->m_pStartThread = NULL;
            }

            //this will terminate the WORKING thread gracefully
            if (pRC->m_pWorking)
            {
                delete pRC->m_pWorking;
                pRC->m_pWorking = NULL;

                pRC->m_bGlobalPause = false;
            }
            
            pRC->m_pEquipCntl->setEvent("ABORT-END");
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                    "ABORT end");

            pRC->switchTo(IDLE);
        }
        else
        {
            pRC->m_pEquipCntl->setEvent("STOP-FAILED");
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", 
                "ABORT failed");
        }
    }
    catch (CGEMErr& E) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
    }
    catch (SyncError::SyncError) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in cmdAbortThread thread, sync object error");
    }

    return 0;
}

int RC2Sim::workingThread(void* pvParam, Event* pEvent)
{
    RC2Sim* pRC = (RC2Sim*)pvParam;
    
    try
    {
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", "Lot started");
        for (int i = 0; i < WK_WAFER_COUNT; i++)
        {
            if (i == 0)
            {
                pRC->m_pEquipCntl->setEvent("LOT-START");
            }
        
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", "Wafer %d started", i);

            for (int j = 0; j < WK_DIE_PER_WAFER / WK_SITE_COUNT; j++)
            {
                if (j == 0)
                {
                    pRC->m_pEquipCntl->setEvent("WAFER-START");
                }
            
                //simulate the die testing 
                //(total wait time is nDieTime * nSiteCount)
                if (pEvent->wait(WK_DIE_TIME * WK_SITE_COUNT))
                {
                    //exit immediately
                    return 0;
                }
            
                pRC->m_pEquipCntl->setEvent("BinInfoAvailable");
                
                while (pRC->m_bGlobalPause)
                {
                    //we will be here if during working
                    //pause is called
                    //Thread::sleep(10);

                    if (pEvent->wait(10))
                    {
                        //exit immediately
                        return 0;
                    }
                }
                

                if (j == (WK_DIE_PER_WAFER - 1))
                {
                    pRC->m_pEquipCntl->setEvent("WAFER-END");
                }
            }
            pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", "Wafer %d end", i);
            if (i == (WK_WAFER_COUNT - 1))
            {
                pRC->m_pEquipCntl->setEvent("LOT-END");
            }
        }
        pRC->m_pEquipCntl->getLog()->add(Info, "R2SM", "Lot end");
        
        pRC->switchTo(END_OF_TEST);
        pRC->switchTo(READY);
    }
    
    catch (CGEMErr& E) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", E.what());
    }
    catch (SyncError::SyncError) 
    {
        pRC->m_pEquipCntl->getLog()->add(PrgError, "R2SM", 
            "Error in workingThread thread, sync object error");
    }

    return 0;
}

void RC2Sim::terminate()
{
    
    m_bGlobalPause = false;

    if (m_pStartExecThread)
    {
        delete m_pStartExecThread;
        m_pStartExecThread = NULL;
    }

    if (m_pStopExecThread)
    {
        delete m_pStopExecThread;
        m_pStopExecThread = NULL;
    }

    if (m_pPPSelectThread)
    {
        delete m_pPPSelectThread;
        m_pPPSelectThread = NULL;
    }

    if (m_pStartThread)
    {
        delete m_pStartThread;
        m_pStartThread = NULL;
    }

    if (m_pStopThread)
    {
        delete m_pStopThread;
        m_pStopThread = NULL;
    }

    if (m_pPauseThread)
    {
        delete m_pPauseThread;
        m_pPauseThread = NULL;
    }

    if (m_pResumeThread)
    {
        delete m_pResumeThread;
        m_pResumeThread = NULL;
    }

    if (m_pAbortThread)
    {
        delete m_pAbortThread;
        m_pAbortThread = NULL;
    }

    if (m_pWorking)
    {
        delete m_pWorking;
        m_pWorking = NULL;
    }
}


