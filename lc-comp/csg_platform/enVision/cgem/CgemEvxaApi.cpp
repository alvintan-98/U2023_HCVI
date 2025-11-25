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

#include "cgemInitializer.h"
#include "cgemCmdProcessor.h"
#include "cgemInterface.h"  // for WriteToCgemLog

//#include "cgemSIMPP.h"
#include "TSEMProcessState.h"
//#include "cgemSIMFrm.h"
//#include "cgemSIMCfg.h"

#include "secsapi.h"
#include "cgem.h"

#include <iostream>

using namespace cgem;
using namespace amcl::mt;

namespace
{
    const char g_szVERSION[]    = "1.0.0.1";
    const char g_szNAME[]       = "libcgemSIM";  // TODO: << decide some name (and in general see if we need that cgemGetName() call at all
    const char g_szDESC[]       = "Tester Simulator";
   
    const cgemCB* g_pCB         = NULL;
    TSEMProcessState* g_pPS     = NULL;
    cgemCfg* g_pCFG             = NULL;
//    cgemSIMFrm* g_pFrm          = NULL;
}


#if 1
    static cgemCommandProcessor* g_pCmdProcessor = NULL;   // Put it here to manage its contruction/destruction point
#endif

const char* cgemEvxaAPI::cgemGetVersionStr()
{
    return g_szVERSION;
}

const char* cgemEvxaAPI::cgemGetName()
{
    return g_szNAME;
}

const char* cgemEvxaAPI::cgemGetDesc()
{
    return g_szDESC;
}

int cgemEvxaAPI::cgemInitEquipLib(const cgemCB* pCB, const char* pszRTPath)
{
    int iRet = 0;
    g_pCB   = pCB;

    try
    {
        g_pCFG  = new cgemCfg(pszRTPath);
        g_pPS   = new TSEMProcessState(pCB);
        #if 1
            g_pCmdProcessor = new cgemCommandProcessor(g_pCB, g_pCFG, g_pPS, "cgemEVXA");
        #endif
//        g_pFrm  = new cgemSIMFrm(g_pCB, g_pCFG, g_pPS,
//            _("cgemSIM"), wxPoint(-1, -1), wxSize(-1, -1), 
//            wxDEFAULT_FRAME_STYLE & 
//            ~(wxRESIZE_BORDER |wxMAXIMIZE_BOX | wxCLOSE_BOX));

//        g_pFrm->Show(false);
    }
    catch(CGEMErr& gErr)
    {
//        wxMessageBox(wxString::FromAscii(gErr.what()), 
//            _("cgemSIM"), wxICON_ERROR);
        std::cerr << gErr.what() << std::endl;

        iRet = -1;
    }

    return iRet;
}

int cgemEvxaAPI::cgemDoneEquipLib()
{
    //close and cleanup the simulator window
//    if(g_pFrm)
//    {
//        g_pFrm->setCloseFlag(true);
//        if(g_pFrm->Close())
//        {
//            delete g_pFrm;
//        }
//        else
//        {
//            return -1;
//        }
//    }
    delete g_pPS;
    delete g_pCFG;
    #if 0
        g_pCmdProcessor->Destroy();
    #endif

    return 0;
}

bool cgemEvxaAPI::cgemCanClose()
{
//    if(g_pFrm)
//    {
//        return g_pFrm->canClose();
//    }
    return true;
}

bool cgemEvxaAPI::cgemShowEqConsole(bool bShow)
{
//    if(g_pFrm)
//    {
//        return g_pFrm->Show(bShow);
//    }
//    return false;
    return true;
}

int cgemEvxaAPI::cgemHostRC(const char* pszRCMD, const void* pMsgIN, 
               void* pMsgOUT, unsigned char& HACK)
{
    cgemASSERT_r((pszRCMD != NULL), HCACK_OTHER);
    cgemASSERT_r((pMsgIN != NULL), HCACK_OTHER);
    cgemASSERT_r((pMsgOUT != NULL), HCACK_OTHER);

    const CDataItem& diCommand = *(const CDataItem*)pMsgIN;
    CDataItem& diRespond = *(CDataItem*)pMsgOUT;  

    writeToCgemLog("cgemHostRC command: %s\n", (NULL != pszRCMD ? pszRCMD : "NULL"));

    //============================================
    // NOTE! : TSEM 122 requires PP_SELEC be rpocessed in S2F49 istead of S2F41
    if(strcmp(pszRCMD, "PP_SELECT") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_PP_SELECT(diCommand, diRespond);
//        HACK = g_pFrm->proc_PP_SELECT(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "PP_UPDATE") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_PP_UPDATE(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "SINGLE") == 0)  // , "START") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_START(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "START_LOT") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_LOT_START(diCommand, diRespond);
    }

    else if(strcmp(pszRCMD, "START-EXEC") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_START_EXEC(diCommand, diRespond);
    }
//    else if(strcmp(pszRCMD, "STOP-EXEC") == 0)
//    {
//        HACK = g_pFrm->proc_STOP_EXEC(diCommand, diRespond);
//    }
    else if(strcmp(pszRCMD, "ABORT_LOAD") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_ABORT_LOAD(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "UNLOAD") == 0   ||   0 == strcmp(pszRCMD, "STOP")   ||   0 == strcmp(pszRCMD, "ABORT"))
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_STOP(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "PAUSE") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_PAUSE(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "RESUME") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_RESUME(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "RESET") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_RESET(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "RESTART_TESTER") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_RESTART_TESTER(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "SHUTDOWN") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_SHUT_DOWN(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "LOCAL") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_LOCAL(diCommand, diRespond);
    }
//    else if(strcmp(pszRCMD, "SINGLE_START") == 0)
//    {
//        HACK = cgemCommandProcessor::GetInstancePtr()->proc_SINGLE_START(diCommand, diRespond);
//    }
    else if(strcmp(pszRCMD, "END_LOT") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_END_LOT(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "OPEN_STDF") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_OPEN_STDF(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "CLOSE_STDF") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_CLOSE_STDF(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "START_POLLING") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_START_POLLING(diCommand, diRespond);
    }
#if 0 // STOP POLLING
    else if(strcmp(pszRCMD, "STOP_POLLING") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_STOP_POLLING(diCommand, diRespond);
    }
#endif
    else
    {
        //Command does not exist
//        HACK = HCACK_CMD_NOT_EXIST;
    }
    
    writeToCgemLog("cgemHostRC at end for command: %s\n", (NULL != pszRCMD ? pszRCMD : "NULL"));
    return 0;
}

int cgemEvxaAPI::cgemHostERC(const char* pszRCMD, const void* pMsgIN, 
                void* pMsgOUT, unsigned char& HACK)
{
    cgemASSERT_r((pszRCMD != NULL), HCACK_OTHER);
    cgemASSERT_r((pMsgIN != NULL), HCACK_OTHER);
    cgemASSERT_r((pMsgOUT != NULL), HCACK_OTHER);
    cgemASSERT_r(cgemCommandProcessor::GetInstancePtr(), HCACK_OTHER);

    const CDataItem& diCommand = *(const CDataItem*)pMsgIN;
    CDataItem& diRespond = *(CDataItem*)pMsgOUT;        

    writeToCgemLog("cgemHostERC command: %s\n", (NULL != pszRCMD ? pszRCMD : "NULL"));

    if(strcmp(pszRCMD, "PP_SELECT") == 0)
    {
        HACK = cgemCommandProcessor::GetInstancePtr()->proc_PP_SELECT(diCommand, diRespond);
//        HACK = g_pFrm->proc_PP_SELECT(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "DEFINE-DATALOG-PLAN") == 0)
    {
//        HACK = g_pFrm->proc_DEFINE_DATALOG_PLAN(diCommand, diRespond);
    }
    else if(strcmp(pszRCMD, "START") == 0)
    {
//        HACK = g_pFrm->proc_START(diCommand, diRespond);
    }
    else
    {
        //Command does not exist
        HACK = HCACK_CMD_NOT_EXIST;
    }

    writeToCgemLog("cgemHostERC at end for command: %s\n", (NULL != pszRCMD ? pszRCMD : "NULL"));

    return 0;
}

bool cgemEvxaAPI::cgemPPValidate(const char* pszPPID, 
                    const unsigned char* pBody, 
                    unsigned int uiSize)
{
/// ATTENTION!!! Need modification???!
#if 0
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
//        g_pFrm->logInfo(gemErr.what());
        std::cerr << gErr.what() << std::endl;
    }
    return bRet;
#endif

    return true;
}

const char* cgemEvxaAPI::cgemGetProcessStateDesc(int iProcessState)
{
    return g_pPS->getProcessStateDesc((eTSEMState)iProcessState);
}

const char* cgemEvxaAPI::cgemGetProcessStateEvent(int iProcessState)
{
    return g_pPS->getProcessStateEventName((eTSEMState)iProcessState);
}

bool cgemEvxaAPI::cgemGoRemote()
{
    std::cout << "Notify tester, go Remote" << std::endl;
    return true;
}

bool cgemEvxaAPI::cgemGoLocal()
{
    std::cout << "Notify tester, go Local" << std::endl;
    return true;
}

void cgemEvxaAPI::cgemUpdatePPIDList()
{
//    g_pFrm->updatePPIDList();
}

unsigned char cgemEvxaAPI::cgemHostSetECBefore(const char* pszVarName, const void* pValue)
{
//    return g_pFrm->hostSetECBefore(pszVarName, pValue);
    return 0;
}

void cgemEvxaAPI::cgemHostSetECAfter(const char* pszVarName, const void* pValue)
{
//    g_pFrm->hostSetECAfter(pszVarName, pValue);
}

bool cgemEvxaAPI::cgemGetARAMSCode(const char* pszRequestedCode, char* pszEqCode)
{
//    return g_pFrm->getARAMSCode(pszRequestedCode, pszEqCode);
    return false;
}


void cgemEvxaAPI::cgemOnControlStateChange(int previousState, int currentState)
{
    cgemCommandProcessor::GetInstancePtr()->controlStateChange(previousState, currentState);
}

void cgemEvxaAPI::cgemOnLinkStateChange(int previousState, int currentState)
{
    cgemCommandProcessor::GetInstancePtr()->linkStateChange(previousState, currentState);
}

void cgemEvxaAPI::cgemOnSpoolStateChange(int previousState, int currentState)
{
    cgemCommandProcessor::GetInstancePtr()->spoolStateChange(previousState, currentState);
}

void cgemEvxaAPI::cgemOnProcessStateChange(int curState, const char* stateStr)
{
    cgemCommandProcessor::GetInstancePtr()->processStateChange(curState, stateStr);
}

bool cgemEvxaAPI::cgemDisplayTerminalMessage(const char* pszTermMessage)
{
    return cgemCommandProcessor::GetInstancePtr()->displayTerminalMessage(pszTermMessage);
}

