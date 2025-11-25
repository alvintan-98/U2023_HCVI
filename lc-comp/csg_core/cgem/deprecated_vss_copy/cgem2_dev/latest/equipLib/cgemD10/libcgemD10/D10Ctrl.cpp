//-----------------------------------------------------------------------------
//
//  Workfile:       D10Ctrl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/8/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    D10 system controller.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/8/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "wxprec.h"
#include "D10Ctrl.h"
#include "cgemD10Frm.h"
#include <iostream>

using namespace CSC::Datalog;
using namespace CSC::Remote;
using namespace amcl::mt;

D10Ctrl* D10Ctrl::m_instance = 0;
bool D10Ctrl::m_bControlModeChanged = false;
Mutex D10Ctrl::m_mutControlMode;
Event D10Ctrl::m_evtControlMode;

D10Ctrl::D10Ctrl()
    : m_bPauseStopped(false)
    , m_bBusy(false)
{
}

D10Ctrl::~D10Ctrl() 
{
}

void D10Ctrl::onInitStatus(InitStatus status, const std::string& error)
{
    if(isBusy())
    {
        std::string sErr("The Test Executive is Busy");
        cgemD10Frm::getInstance()->opFailed(g_szSTART_EXEC_FAILED, 
            "D10TestExecutiveBusy", g_szD10_EXCEPTION_VAR, sErr);
    }
    else
    {
        if(status == InitCompleted)
        {
            cgemD10Frm::getInstance()->opStatus(g_szSTART_EXEC_END);
            cgemD10Frm::getInstance()->switchPS(IDLE);
        }
        else
        {
            cgemD10Frm::getInstance()->opFailed(g_szSTART_EXEC_FAILED, 
                "D10TestExecutive", g_szD10_EXCEPTION_VAR, error);
        }
    }
}

void D10Ctrl::onDisconnect()
{
    cgemD10Frm::getInstance()->setAlarm("D10ConnectionLost");
}

void D10Ctrl::onTesterBusy(bool busy)
{
}

void D10Ctrl::onText(TextType type, const std::string& text)
{
    if(isBusy())
    {
        return;
    }

    if(type == Warning || type == Error)
    {
        cgemD10Frm::getInstance()->logWarn(text.c_str());
    }
    else
    {
        cgemD10Frm::getInstance()->logInfo(text.c_str());
    }
}

void D10Ctrl::onLoadStatus(LoadStatus status, const std::string& error)
{
    if(isBusy())
    {
        return;
    }

    switch (status)
    {
        case LoadStarted:
        {
            cgemD10Frm::getInstance()->opStatus(g_szPP_SELECT_BEGIN);
            cgemD10Frm::getInstance()->switchPS(SETTING_UP);
        }
        break;
        case LoadCompleted:
        {
            cgemD10Frm::getInstance()->opStatus(g_szPP_SELECT_END);
            cgemD10Frm::getInstance()->switchPS(READY);
        } 
        break; 
        case LoadAborted:
        {
            cgemD10Frm::getInstance()->opStatus(g_szPP_SELECT_FAILED);
            cgemD10Frm::getInstance()->switchPS(IDLE);
        }
        break;
        case LoadError: 
        {
            cgemD10Frm::getInstance()->opStatus(g_szPP_SELECT_FAILED);
            //we will not transition to the ALARM_PAUSED, because the program
            //is not loaded, so we return to IDLE and generate an alarm
            cgemD10Frm::getInstance()->switchPS(IDLE);
            cgemD10Frm::getInstance()->setAlarm("D10JobLoadError");
        }
        break; 
    }
}

void D10Ctrl::onRunStatus(RunStatus status, const std::string& error)
{
    if(isBusy())
    {
        return;
    }

    switch (status)
    {
        case RunStarted:
            cgemD10Frm::getInstance()->opStatus(g_szSTART_BEGIN);
            cgemD10Frm::getInstance()->opStatus(g_szSTART_END);
            cgemD10Frm::getInstance()->switchPS(EXECUTING);
            break;

        case RunCompleted:
            //cgemD10Frm::getInstance()->switchPS(READY);
            break;

        case RunStopping:
            m_bPauseStopped = true;
            if(cgemD10Frm::getInstance()->isAbortCalled())
            {
                cgemD10Frm::getInstance()->opStatus(g_szABORT_BEGIN);
                cgemD10Frm::getInstance()->switchPS(ABORTING);
            }
            else
            {
                cgemD10Frm::getInstance()->opStatus(g_szSTOP_BEGIN);
                cgemD10Frm::getInstance()->switchPS(STOPPING);
            }
            break;
        
        case RunStopped:
            m_bPauseStopped = false;
            if(cgemD10Frm::getInstance()->isAbortCalled())
            {
                cgemD10Frm::getInstance()->opStatus(g_szABORT_END);
            }
            else
            {
                cgemD10Frm::getInstance()->opStatus(g_szSTOP_END);
            }
            cgemD10Frm::getInstance()->switchPS(IDLE);
            break;

        case RunPausing:
            cgemD10Frm::getInstance()->opStatus(g_szPAUSE_BEGIN);
            cgemD10Frm::getInstance()->switchPS(PAUSING);
            break;
        
        case RunPaused:
        {
            eTSEMState st = cgemD10Frm::getInstance()->m_pPS->getCurProcessState();
            if(st == EXECUTING)
            {
                cgemD10Frm::getInstance()->opStatus(g_szPAUSE_BEGIN);
                cgemD10Frm::getInstance()->switchPS(PAUSING);
            }
            cgemD10Frm::getInstance()->opStatus(g_szPAUSE_END);
            cgemD10Frm::getInstance()->switchPS(PAUSED);
        }
        break;
        
        case RunContinued:
        {
            eTSEMState st = cgemD10Frm::getInstance()->m_pPS->getPrevProcessingProcessState();
            if(st == SETTING_UP)
            {
                cgemD10Frm::getInstance()->opStatus(g_szRESUME_BEGIN);
                cgemD10Frm::getInstance()->switchPS(CHECKING);
                cgemD10Frm::getInstance()->opStatus(g_szRESUME_END);
                cgemD10Frm::getInstance()->switchPS(st);
            }
            else if(st == EXECUTING)
            {
                if(!m_bPauseStopped)
                //if(!cgemD10Frm::getInstance()->isPauseStopped())
                {
                    cgemD10Frm::getInstance()->opStatus(g_szRESUME_BEGIN);
                    cgemD10Frm::getInstance()->switchPS(CHECKING);
                    cgemD10Frm::getInstance()->opStatus(g_szRESUME_END);
                    cgemD10Frm::getInstance()->switchPS(READY);
                    cgemD10Frm::getInstance()->opStatus(g_szSTART_BEGIN);
                    cgemD10Frm::getInstance()->opStatus(g_szSTART_END);
                    cgemD10Frm::getInstance()->switchPS(st);
                }
            }
            else if(st == READY)
            {
                cgemD10Frm::getInstance()->opStatus(g_szRESUME_BEGIN);
                cgemD10Frm::getInstance()->switchPS(CHECKING);
                cgemD10Frm::getInstance()->opStatus(g_szRESUME_END);
                cgemD10Frm::getInstance()->switchPS(st);
            }
            else
            {
                cgemD10Frm::getInstance()->logErrr("Unable to switch the"
                    " Process State after resume");
            }
        }   
        break;
        
        case RunError:
            cgemD10Frm::getInstance()->opStatus(g_szSTART_FAILED);
        break;
    }
}

void D10Ctrl::onLotStart(const LotInformationRecord& lotInfo,
  const SiteInformationRecord& siteInfo)
{   
    if(isBusy())
    {
        return;
    }
    
    cgemD10Frm::getInstance()->opStatus(g_szLOT_START);
}

void D10Ctrl::onLotStart(const LotInformationRecord& lotInfo,
  const SiteInformationRecord& siteInfo,
  const MapConfigurationRecord& mapConfig)
{
    if(isBusy())
    {
        return;
    }
        
    cgemD10Frm::getInstance()->opStatus(g_szLOT_START);
}

void D10Ctrl::onLotEnd(
  const std::vector<TestSummaryRecord>& testSummaries,
  const std::vector<HardBinSummaryRecord>&hardBinSummaries,
  const std::vector<SoftBinSummaryRecord>&softBinSummaries,
  const std::vector<DeviceSummaryRecord>&deviceSummaries,
  const LotResultRecord& lotResult)
{
    if(isBusy())
    {
        return;
    }
        
    cgemD10Frm::getInstance()->opStatus(g_szLOT_END);

    eTSEMState st = cgemD10Frm::getInstance()->m_pPS->getCurProcessState();
    if(st == EXECUTING)
    {
        cgemD10Frm::getInstance()->switchPS(READY);
    }
}

void D10Ctrl::onMapStart(const MapInformationRecord& mapInfo)
{
    if(isBusy())
    {
        return;
    }
}

void D10Ctrl::onMapEnd(const MapResultRecord& mapResult)
{
    if(isBusy())
    {
        return;
    }
}

void D10Ctrl::onSitesReady(const std::vector<unsigned int>&
      siteNumbers)
{
    if(isBusy())
    {
        return;
    }
}

void D10Ctrl::onEot()
{
    if(isBusy())
    {
        return;
    }

    cgemD10Frm::getInstance()->updateDUTResults(m_lstResults);
    m_lstResults.clear();
}

void D10Ctrl::onDeviceStart(const DeviceInformationRecord& deviceInfo)
{
    if(isBusy())
    {
        return;
    }
}

void D10Ctrl::onDeviceEnd(const DeviceResultRecord& deviceResult)
{
    if(isBusy())
    {
        return;
    }

    m_lstResults.push_back(deviceResult);
}

void D10Ctrl::onSublotStart(const SublotInformationRecord& sublotInfo)
{
    if(isBusy())
    {
        return;
    }
    
    cgemD10Frm::getInstance()->opStatus(g_szWAFER_START);
}

void D10Ctrl::onSublotEnd(const SublotResultRecord& sublotResult)
{
    if(isBusy())
    {
        return;
    }

    cgemD10Frm::getInstance()->opStatus(g_szWAFER_END);
}

void D10Ctrl::onTSEMControlMode(TSEMControlMode newMode)
{
    if(newMode == TSEMRemote)
    {
        cgemD10Frm::getInstance()->logInfo("REMOTE mode is chosen");
    }
    else
    {
        cgemD10Frm::getInstance()->logInfo("LOCAL mode is chosen");
    }

    /*
    MutexLock lock(m_mutControlMode);
    m_bControlModeChanged = true;
    m_evtControlMode.signal();
    */
}

void D10Ctrl::onTestExecState(TestExecState state)
{
    if(state == Loading || state == Running || state == Paused)
    {
        m_bBusy = true;
    }
    else
    {
        m_bBusy = false;
    }
}

