//-----------------------------------------------------------------------------
//
//  Workfile:       libcgemSIM.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/5/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    libcgemSIM interface DLL.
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
#include "libcgemSIM.h"
#include "cgemSIMPP.h"
#include "TSEMProcessState.h"
#include "cgemSIMFrm.h"
#include "cgemSIMCfg.h"

#include <cassert>
#include "secsapi.h"
#include "cgem.h"

using namespace cgem;
using namespace amcl::mt;

namespace
{
    const char g_szVERSION[]    = "1.0.0.1";
    const char g_szNAME[]       = "libcgemSIM";
    const char g_szDESC[]       = "Tester Simulator";
   
    const cgemCB* g_pCB         = NULL;
    TSEMProcessState* g_pPS     = NULL;
    cgemSIMCfg* g_pCFG          = NULL;
    cgemSIMFrm* g_pFrm          = NULL;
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
        g_pCFG  = new cgemSIMCfg(pszRTPath);
        g_pPS   = new TSEMProcessState(pCB);
        g_pFrm  = new cgemSIMFrm(g_pCB, g_pCFG, g_pPS,
            _("cgemSIM"), wxPoint(-1, -1), wxSize(-1, -1), 
            wxDEFAULT_FRAME_STYLE & 
            ~(wxRESIZE_BORDER |wxMAXIMIZE_BOX | wxCLOSE_BOX));

        g_pFrm->Show(false);
    }
    catch(CGEMErr& gErr)
    {
        wxMessageBox(wxString::FromAscii(gErr.what()), 
            _("cgemSIM"), wxICON_ERROR);
        iRet = -1;
    }

    return iRet;
}

int cgemDoneEquipLib()
{
    //close and cleanup the simulator window
    if(g_pFrm)
    {
        g_pFrm->setCloseFlag(true);
        if(g_pFrm->Close())
        {
            delete g_pFrm;
        }
        else
        {
            return -1;
        }
    }
    delete g_pPS;
    delete g_pCFG;

    return 0;
}

bool cgemCanClose()
{
    if(g_pFrm)
    {
        return g_pFrm->canClose();
    }
    return true;
}

bool cgemShowEqConsole(bool bShow)
{
    if(g_pFrm)
    {
        return g_pFrm->Show(bShow);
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
        HACK = g_pFrm->proc_START_EXEC(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "STOP-EXEC") == 0)
    {
        HACK = g_pFrm->proc_STOP_EXEC(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "ABORT") == 0)
    {
        HACK = g_pFrm->proc_ABORT(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "STOP") == 0)
    {
        HACK = g_pFrm->proc_STOP(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "PAUSE") == 0)
    {
        HACK = g_pFrm->proc_PAUSE(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "RESUME") == 0)
    {
        HACK = g_pFrm->proc_RESUME(diCommand, diRespond);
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
        HACK = g_pFrm->proc_PP_SELECT(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "DEFINE-DATALOG-PLAN") == 0)
    {
        HACK = g_pFrm->proc_DEFINE_DATALOG_PLAN(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "START") == 0)
    {
        HACK = g_pFrm->proc_START(diCommand, diRespond);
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

    try
    {
        //check, if pBody is a valid XML
        cgemSIMPP pp((char*)pBody);
        if (pp.getType() == "cgemSIM_PP" &&
            pp.getVersion() == "1.0.0.0")
        {
            if(pp.getProgram().size() != 0 &&
                pp.getProjectFile().size() != 0)
            {
                bRet = true;
            }
        }
    }
    catch(CGEMErr& gemErr)
    {
        g_pFrm->logInfo(gemErr.what());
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
    return g_pFrm->goRemote();
}

bool cgemGoLocal()
{
    return g_pFrm->goLocal();
}

void cgemUpdatePPIDList()
{
    g_pFrm->updatePPIDList();
}

unsigned char cgemHostSetECBefore(const char* pszVarName, const void* pValue)
{
    return g_pFrm->hostSetECBefore(pszVarName, pValue);
}

void cgemHostSetECAfter(const char* pszVarName, const void* pValue)
{
    g_pFrm->hostSetECAfter(pszVarName, pValue);
}

bool cgemGetARAMSCode(const char* pszRequestedCode, char* pszEqCode)
{
    return g_pFrm->getARAMSCode(pszRequestedCode, pszEqCode);
}
