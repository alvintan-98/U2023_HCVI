//-----------------------------------------------------------------------------
//
//  Workfile:       libcgemD10.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/5/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    libcgemD10 interface DLL.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/5/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include <wx/file.h>
#include <wx/filename.h>
#include "libcgemD10.h"
#include "cgemD10PP.h"
#include "TSEMProcessState.h"
#include "cgemD10Frm.h"
#include "cgemD10Cfg.h"
#include "D10Ctrl.h"

#include <cassert>
#include "secsapi.h"
#include "cgem.h"

using namespace cgem;
using namespace amcl;

namespace
{
    const char g_szVERSION[]    = "1.0.0.1";
    const char g_szNAME[]       = "libcgemD10";
    const char g_szDESC[]       = "Diamond Series Integrated Controller";
   
    const cgemCB* g_pCB         = NULL;
    TSEMProcessState* g_pPS     = NULL;
    cgemD10Cfg* g_pCFG          = NULL;
}

const char* cgemGetVersionStr()
{
    return g_szVERSION;
}

const char* cgemGetName()
{
    return g_szNAME;
}

const char* cgemGetDesc()
{
    return g_szDESC;
}

int cgemInitEquipLib(const cgemCB* pCB, const char* pszRTPath)
{
    int iRet = 0;
    g_pCB   = pCB;

    try
    {
        D10Ctrl::getInstance();
        g_pCFG  = new cgemD10Cfg(pszRTPath);
        g_pPS   = new TSEMProcessState(pCB);
        cgemD10Frm* pFrm  = cgemD10Frm::createInstance(g_pCB, g_pCFG, g_pPS,
            _("cgemD10"), wxPoint(-1, -1), wxSize(-1, -1), 
            wxDEFAULT_FRAME_STYLE & 
            ~(wxRESIZE_BORDER |wxMAXIMIZE_BOX | wxCLOSE_BOX));

        pFrm->Show(false);
    }
    catch(CGEMErr& gErr)
    {
        wxMessageBox(gErr.what(), "cgemD10", wxICON_ERROR);
        iRet = -1;
    }

    return iRet;
}

int cgemDoneEquipLib()
{
    //close and cleanup the D10 window
    cgemD10Frm* pFrm  = cgemD10Frm::getInstance();
    if(pFrm)
    {
        pFrm->setCloseFlag(true);
        if(pFrm->Close())
        {
            cgemD10Frm::destroyInstance(pFrm);
        }
        else
        {
            return -1;
        }
    }
    delete g_pPS;
    g_pPS = NULL;

    delete g_pCFG;
    g_pCFG = NULL;

    return 0;
}

bool cgemCanClose()
{
    cgemD10Frm* pFrm  = cgemD10Frm::getInstance();
    if(pFrm)
    {
        return pFrm->canClose();
    }
    return true;
}

bool cgemShowEqConsole(bool bShow)
{
    cgemD10Frm* pFrm  = cgemD10Frm::getInstance();
    if(pFrm)
    {
        return pFrm->Show(bShow);
    }
    return false;
}

int cgemHostRC(const char* pszRCMD, const void* pMsgIN, 
               void* pMsgOUT, unsigned char& HACK)
{
    assert(pszRCMD != NULL);
    assert(pMsgIN != NULL);
    assert(pMsgOUT != NULL);

    const CDataItem& diCommand = *(const CDataItem*)pMsgIN;
    CDataItem& diRespond = *(CDataItem*)pMsgOUT;        

    if(strcmp(pszRCMD, "START-EXEC") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_START_EXEC(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "STOP-EXEC") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_STOP_EXEC(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "ABORT") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_ABORT(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "STOP") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_STOP(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "PAUSE") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_PAUSE(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "RESUME") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_RESUME(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "SET-DATALOG-VALUES") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_SET_DATALOG_VALUES(diCommand, 
            diRespond);
    }
    else if(strcmp(pszRCMD, "SET-USER-DATALOG-VALUES") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_SET_USER_DATALOG_VALUES(diCommand, 
            diRespond);
    }
    else if(strcmp(pszRCMD, "CLI-SEND") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_CLI_SEND(diCommand, diRespond);
    }
    else
    {
        //Command does not exist
        HACK = HCACK_CMD_NOT_EXIST;
    }

    return 0;
}

int cgemHostERC(const char* pszRCMD, const void* pMsgIN, 
                void* pMsgOUT, unsigned char& HACK)
{
    assert(pszRCMD != NULL);
    assert(pMsgIN != NULL);
    assert(pMsgOUT != NULL);

    const CDataItem& diCommand = *(const CDataItem*)pMsgIN;
    CDataItem& diRespond = *(CDataItem*)pMsgOUT;        

    if(strcmp(pszRCMD, "PP-SELECT") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_PP_SELECT(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "START") == 0)
    {
        HACK = cgemD10Frm::getInstance()->proc_START(diCommand, diRespond);
    }
    else
    {
        //Command does not exist
        HACK = HCACK_CMD_NOT_EXIST;
    }

    return 0;
}

bool cgemPPValidate(const char* pszPPID, 
                    const unsigned char* pBody, 
                    unsigned int uiSize)
{
    bool bRet = false;

    //check, if pBody is a valid D10 Process Program
    try
    {
        cgemD10PP pp((char*)pBody);
        if (pp.getType() == "cgemD10_PP" &&
            pp.getVersion() == "1.0.0.0")
        {
            if(wxFileName::FileExists(pp.getJobFile()))
            {
                bRet = true;
            }
        }
    }
    catch(CGEMErr& gemError)
    {
    }
    return bRet;
}

const char* cgemGetProcessStateDesc(int iProcessState)
{
    return g_pPS->getProcessStateDesc((eTSEMState)iProcessState);
}

const char* cgemGetProcessStateEvent(int iProcessState)
{
    return g_pPS->getProcessStateEventName((eTSEMState)iProcessState);
}

bool cgemGoRemote()
{
    return cgemD10Frm::getInstance()->goRemote();
}

bool cgemGoLocal()
{
    return cgemD10Frm::getInstance()->goLocal();
}

void cgemUpdatePPIDList()
{
    cgemD10Frm::getInstance()->updatePPIDList();
}

unsigned char cgemHostSetECBefore(const char* pszVarName, const void* pValue)
{
    return cgemD10Frm::getInstance()->hostSetECBefore(pszVarName, pValue);
}

void cgemHostSetECAfter(const char* pszVarName, const void* pValue)
{
    cgemD10Frm::getInstance()->hostSetECAfter(pszVarName, pValue);
}

bool cgemGetARAMSCode(const char* pszRequestedCode, char* pszEqCode)
{
    return cgemD10Frm::getInstance()->getARAMSCode(pszRequestedCode, pszEqCode);
}
