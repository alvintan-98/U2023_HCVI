//#include "wxprec.h"
//#include "cgemGUIApp.h"

//class LogCollector {
//public:
//    void add(char *, char *, char *) {}
//    
//};

#include "EquipCtrl.h"
#include "CfgEquip.h"
#include "SMControl.h"
#include "LogCollector.h"
// #include "cgemGUIid.h"
#include "ARAMSCtrlTSEM.h"
#include "SECSHelper.h"
//#include "libcgemEvxa.h"

//#include <wx/dynlib.h>
//#include <wx/event.h>
#include <iostream>


using namespace cgem;

namespace
{
const char g_szFROM[] = "ECTRL";
}


void cgem::cgemPPIDList(void* pvCtx, void* pPPID)
{
    assert(pvCtx != NULL);
    assert(pPPID != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    std::list<std::string>* plstPPID = (std::list<std::string>*)pPPID;
    
    pObj->getPPList(*plstPPID);
}

void cgem::cgemNotify(void* pvCtx, int iOp, void* pvOpPrm)
{   
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;

    if(iOp == cgemNotify_PSChange_Before)
    {
        pObj->onProcessStateChangeBefore(pvOpPrm);
    }
    else if(iOp == cgemNotify_PSChange_After)
    {
        pObj->onProcessStateChangeAfter(pvOpPrm);
    }
    else
    {
        std::string sMsg;
        format(sMsg, "Unknown notify callback %d", iOp);
        pObj->onError(g_szFROM, sMsg.c_str());
    }
}

void cgem::cgemEvent(void* pvCtx, const char* pszCEName, bool bPost)
{
    assert(pvCtx != NULL);
    assert(pszCEName != NULL);
    
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    try
    {
        if(bPost)
        {
            pObj->getCfg()->noteEvent(pszCEName);
        }
        else
        {
            SECS_B ACKC6 = 1;
            pObj->getCfg()->setEvent(pszCEName, ACKC6);
        }
    }
    catch(CGEMErr& gemError)
    {
        pObj->onError(g_szFROM, gemError.what());
    }
}

void cgem::cgemAlarmList(void* pvCtx, void* pALNames)
{
    assert(pvCtx != NULL);
    assert(pALNames != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    std::list<std::string>* plstALNames = (std::list<std::string>*)pALNames;

    ListVID lstALID;

    pObj->getCfg()->getALIDList(lstALID);
    
    ListVID::iterator iter;
    const CfgItemAL* pAL = NULL;
    for(iter = lstALID.begin(); iter != lstALID.end(); ++iter)
    {
        pAL = pObj->getCfg()->getCfgItemAL(*iter);
        plstALNames->push_back(pAL->getName());
    }
}

bool cgem::cgemAlarm(void* pvCtx, const char* pszALName, bool bSet, bool bNote)
{
    assert(pvCtx != NULL);
    assert(pszALName != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;

    VID nID= pObj->getCfg()->getALID(pszALName);
    const CfgItemAL* pAL = pObj->getCfg()->getCfgItemAL(nID);

    bool bRet = false;
    if(pAL->getAlarmStatus() != bSet)
    {
        if(bNote)
        {
            pObj->getCfg()->noteAlarm(pszALName, bSet);
        }
        else
        {
            pObj->getCfg()->setAlarm(pszALName, bSet);
        }
        
        bRet = true;
    }

    return bRet;
}

bool cgem::cgemIsAnyAlarmSet(void* pvCtx)
{
    assert(pvCtx != NULL);
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;

    return pObj->getCfg()->isAnyAlarmSet();
}

bool cgem::cgemIsRemote(void* pvCtx)
{   
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    if(pObj->m_pSMControl->getState() == cgOnlineRemote)
    {
        return true;
    }
    return false;
}

signed int cgem::cgemGetControlState(void* pvCtx)
{   
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    return (signed int)pObj->getControlState();
}

bool cgem::cgemSetControlState(void* pvCtx, signed int state)
{
    if (NULL == pvCtx) return false;

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;

    signed int curState = (signed int)pObj->getControlState();
    if (curState == state) return true;

    bool online = ((curState == cgOnlineLocal) || (curState == cgOnlineRemote) || (curState == cgAttemptOnline));
    eCGStateErr es = cgSE_Unknown;

    // if      (cgCntlPowerOn == state)   es = pObj
    if      (cgEquipOffline == state)  es = pObj->goOffline();
    else if (cgAttemptOnline == state) es = pObj->goOnline();
    // else if (cgHostOffline == state)   es = pObj
    else if (cgOnlineLocal == state) {
        if (!online) es = pObj->goOnline();
        else es = cgSE_OK;
           
        if (cgSE_OK == es) es = pObj->goLocal();
    }
    else if (cgOnlineRemote == state) {
        if (!online) es = pObj->goOnline();
        else es = cgSE_OK;
           
        if (cgSE_OK == es) es = pObj->goRemote();
    }

    return (cgSE_OK == es);

}

signed int cgem::cgemGetInitControlState(void* pvCtx)
{   
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    return (signed int)pObj->getInitControlState();
}

bool cgem::cgemSetInitControlState(void* pvCtx, signed int state)
{
    if (NULL == pvCtx) return false;

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;

    return (cgSE_OK == pObj->setInitControlState((eCGControlState) state));
}

bool cgem::cgemSetCtrlSubState(void* pvCtx, signed int state)
{
    if (NULL == pvCtx) return false;

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    eCGStateErr es = cgSE_Unknown;

    if      (cgOnlineLocal == state)   es = pObj->goLocal();
    else if (cgOnlineRemote == state)  es = pObj->goRemote();
    
    return (cgSE_OK == es);
}



signed int cgem::cgemGetLinkState(void* pvCtx)
{   
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    signed int l_state = (signed int)pObj->getLinkState();
    return l_state;
}

bool cgem::cgemSetLinkState(void* pvCtx, signed int state)
{
    if (NULL == pvCtx) return false;

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    eCGStateErr es = cgSE_Unknown;

    if      (cgLinkEnabledComm == state)    es = pObj->enableLink();
    // else if (cgLinkDisabled == state)       es = pObj->disableLink();
    // else if (cgLinkEnabledNotComm == state) es = pObj->disableLink();
    else                                    es = pObj->disableLink();
    return (cgSE_OK == es);
}

signed int cgem::cgemGetInitLinkState(void* pvCtx)
{   
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    signed int l_state = (signed int)pObj->getInitCommState();
    if (cgCommEnabled == l_state) l_state = cgLinkEnabledComm;
    else l_state = cgLinkDisabled;
    return l_state;
}

bool cgem::cgemSetInitLinkState(void* pvCtx, signed int state)
{
    if (NULL == pvCtx) return false;

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;

    bool ok = false;
    try {
        ok = (cgSE_OK == pObj->setInitCommState((state == cgLinkEnabledComm) ? cgCommEnabled : cgCommDisabled));
    } catch (...) {}

    return ok;
}


signed int cgem::cgemGetSpoolState(void* pvCtx)
{   
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    return (signed int)pObj->getSpoolState();
}

void cgem::cgemGetVarValue(void* pvCtx, const char* pszVarName, void* pValue)
{
    assert(pvCtx != NULL);
    assert(pszVarName != NULL);
    assert(pValue != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    pObj->getCfg()->getVarValue(pszVarName, pValue);
}

void cgem::cgemSetVarValue(void* pvCtx, const char* pszVarName, 
    const void* pValue, int iCount)
{
    assert(pvCtx != NULL);
    assert(pszVarName != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    pObj->getCfg()->setVarValue(pszVarName, pValue, iCount);
}

void cgem::cgemSetVarValueDyn(void* pvCtx, const char* pszVarName, 
                              const void* pValue)
{
    assert(pvCtx != NULL);
    assert(pszVarName != NULL);
    assert(pValue != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    const CDataItem* pdiValue = (const CDataItem*)pValue;

    pObj->getCfg()->setVarValueDyn(pszVarName, *pdiValue);
}

const char* cgem::cgemGetHSMSDesc(void* pvCtx)
{
    assert(pvCtx != NULL);
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    return pObj->getHSMSDesc();
}

void cgem::cgemARAMSChange(void* pvCtx, const char* pszState,
                             bool bIsDownTime)
{
    assert(pvCtx != NULL);
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;

    static bool bPrevDowntime = false;

    if(bIsDownTime)
    {
        DowntimeData dt;

        if(pObj->getCfg()->isAnyAlarmSet())
        {   
            pObj->getCfg()->getVarValue("GemAlarmId", &dt.m_uiAlarmID);
            if(dt.m_uiAlarmID)
            {
                const CfgItemAL* pAL = 
                    pObj->getCfg()->getCfgItemAL(dt.m_uiAlarmID);
                dt.m_sAlarmText = pAL->getALTX();
                dt.m_sDowntimeData = pAL->getALTX();
            }
        }

        static char szStrVal[512]; //buffer length should be enough 
        
        SECS_COUNT nCount = pObj->getCfg()->getVarValue("TsemOperatorID", 
            szStrVal);
        szStrVal[nCount] = '\0';

        pObj->getCfg()->setVarValue("AramsARAMSInfo", szStrVal, nCount);
        pObj->m_pARAMS->switchTo(pszState, true, 0, NULL, &dt);
        
        bPrevDowntime = true;
    }
    else
    {
        if(bPrevDowntime)
        {
            static char szOperID[] = "N/A";
            static size_t iSize = strlen(szOperID);
            pObj->getCfg()->setVarValue("AramsARAMSInfo", szOperID, iSize);
            bPrevDowntime = false;
        }
        
        pObj->m_pARAMS->switchTo(pszState, true);
    }
}

signed int cgem::cgemGetPPSize(void* pvCtx, const char* pszPPID)
{
    assert(pvCtx != NULL);
    assert(pszPPID != NULL);
    
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    return pObj->getPPSize(pszPPID);
}

bool cgem::cgemGetPPData(void* pvCtx, const char* pszPPID, 
                         unsigned char* pBody, unsigned int uiSize)
{
    assert(pvCtx != NULL);
    assert(pszPPID != NULL);
    assert(pBody != NULL);
    
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    return pObj->getPPData(pszPPID, pBody, uiSize);
}

bool cgem::cgemWritePPData(void* pvCtx, const char* pszPPID, 
                           const unsigned char* pBody, unsigned int uiSize)
{
    assert(pvCtx != NULL);
    assert(pszPPID != NULL);
    assert(pBody != NULL);
    
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    return pObj->writePPData(pszPPID, pBody, uiSize);
}

bool cgem::cgemRemovePP(void* pvCtx, const char *ppid)
{
    assert(pvCtx != NULL);

    if (NULL == ppid) return false;

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    return (signed int)pObj->deletePP(ppid);
}

bool cgem::cgemSendTextMessageToHost(void* pvCtx, const char* pszMsg)
{
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    if ((NULL == pszMsg) || (NULL == pObj)) return false;

    SECS_B ACKC10 = 0; //0 = Accepted for display
                       //1 = Message will not be displayed
                       //2 = Terminal not available
                       //3-63 Reserved


    eSMStat ret = pObj->sendTerminalTextMsg(pszMsg, 0, ACKC10);

    bool ok = true;

    if (SM_OK == ret) {
       if (0 != ACKC10) ok = false;
    }
    else if (SM_SPOOLED == ret) {
        ok = true;
    }
    else ok = false;

    return ok;
}

bool cgem::cgemSendTerminalTextMsgAck(void* pvCtx)
{
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    if (NULL == pObj) return false;

    bool ok = false;

    try {
        eSMStat ret = pObj->sendTerminalTextMsgAck();
        ok = ((SM_OK == ret) || (SM_SPOOLED == ret));
    } catch (...) {}

    return ok;
}

bool cgem::cgemUploadPPToHost(void* pvCtx, const char* pszPPID)
{
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    if ((NULL == pszPPID) || (NULL == pObj)) return false;

    bool ok = true;

    return ok;
}

bool cgem::cgemDownloadPPFromHost(void* pvCtx, const char* pszPPID)
{
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    if ((NULL == pszPPID) || (NULL == pObj)) return false;

    bool ok = true;

    return ok;
}
 

bool cgem::cgemPrepReport(void* pvCtx, unsigned int uiRPTID, void* pvData)
{
    assert(pvCtx != NULL);
    assert(pvData != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    CDataItem* pDI = (CDataItem*)pvData;

    bool bRet = true;
    try
    {
        pObj->getCfg()->prepareIndividualReport(uiRPTID, *pDI, false);
    }
    catch (CGEMErr&) 
    {
        bRet = false;
    }   

    return bRet;
}

void cgem::cgemMapDStoFile(void* pvCtx, const char* pszDSName, 
                           void* pFileName)
{
    assert(pvCtx != NULL);
    assert(pszDSName != NULL);   
    assert(pFileName != NULL);   

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    std::string* psValue = (std::string*)pFileName;

    pObj->mapDStoFile(pszDSName, *psValue);
}

void cgem::cgemOnDiag(void* pvCtx, const char* pszFrom, const char* pszMsg)
{
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    pObj->onDiag(pszFrom, pszMsg);
}

void cgem::cgemOnError(void* pvCtx, const char* pszFrom, const char* pszMsg)
{
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    pObj->onError(pszFrom, pszMsg);
}

void cgem::cgemRequestTerminal(void* pvCtx, const char* pszText)
{
    assert(pvCtx != NULL);

    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    pObj->getCfg()->requestTerminal(pszText);
}


void cgem::cgemSetPPOperationStatus(void* pvCtx, const char* pszPPID, unsigned int ppOper)
{
    assert(pszPPID != NULL);
    assert(cgem::CreatePP <= ppOper   &&   ppOper <= cgem::DeletePP);
    
    EquipCtrl* pObj = (EquipCtrl*)pvCtx;
    pObj->setPPOperationStatus(pszPPID, (ePPOperation)ppOper);
}

EquipCtrl::EquipCtrl(LogCollector* pLog)     ///wx , wxEvtHandler* pEvt)
///wx    : m_pDLL(NULL)
    : m_pLog(pLog)
///wx    , m_pEvt(pEvt)
    , m_pARAMS(NULL)
    , m_iCurProcessState(0)
    , m_iPrevProcessState(0)
{
    memset(&m_IF, 0, sizeof(m_IF));
    memset(&m_cgemCB, 0, sizeof(m_cgemCB));
}

EquipCtrl::~EquipCtrl()
{
}

EquipCtrl* g_pDrvInstance = NULL;

EquipCtrl* EquipCtrl::getInstance(const char* pszEquipLibName,
                                  const char* pszCfgFileName,
                                  const char* pszRTPath, 
                                  LogCollector* pLog)
///wx                                  wxEvtHandler* pEvt)
{
//    assert(pszEquipLibName != NULL);
    assert(pszCfgFileName != NULL);
    assert(pszRTPath != NULL);
    assert(pLog != NULL);
///wx    assert(pEvt != NULL);

    if (NULL != g_pDrvInstance) return g_pDrvInstance;

    try
    {
        g_pDrvInstance = new EquipCtrl(pLog); ///wx , pEvt);

//        g_pDrvInstance->init(pszCfgFileName, "" /*pszEquipLibName*/, pszRTPath);
        g_pDrvInstance->init(pszCfgFileName, pszEquipLibName, pszRTPath);
                
        g_pDrvInstance->m_pARAMS = ARAMSCtrlTSEM::getInstance(g_pDrvInstance);
    }
    catch(CGEMErr&)
    {
        doneInstance(g_pDrvInstance);
        throw;
    }
    catch(...)
    {
        doneInstance(g_pDrvInstance);
        throw;
    }
    return g_pDrvInstance;
}

void EquipCtrl::doneInstance(EquipCtrl*& pDrv)
{
    if(pDrv)
    {
        pDrv->doneEquipLib();
        
        //equip library may use ARAMS
        ARAMSCtrlTSEM::doneInstance(pDrv->m_pARAMS);

        pDrv->done();
               
        delete pDrv;
        pDrv = NULL;
    }
}

void EquipCtrl::initEquipLib(const char* pszEquipLibName, 
    const char* pszRTPath)
{
    std::string sMsg;
    format(sMsg, "Loading the '%s' equipment library", pszEquipLibName);
    onDiag(g_szFROM, sMsg.c_str());

/*
    m_pDLL = new wxDynamicLibrary(pszEquipLibName);

    if(!m_pDLL->IsLoaded())
    {
        std::string sErrMsg;
        format(sErrMsg, "Failed to load the '%s' equipment library!", 
            pszEquipLibName);
        throw CGEMErr(sErrMsg);
    }

    std::vector<wxString> vecSyms;
    vecSyms.push_back("cgemGetVersionStr");
    vecSyms.push_back("cgemGetName");
    vecSyms.push_back("cgemGetDesc");
    vecSyms.push_back("cgemInitEquipLib");
    vecSyms.push_back("cgemDoneEquipLib");
    vecSyms.push_back("cgemCanClose");
    vecSyms.push_back("cgemShowEqConsole");
    vecSyms.push_back("cgemHostRC");
    vecSyms.push_back("cgemHostERC");
    vecSyms.push_back("cgemPPValidate");
    vecSyms.push_back("cgemGetProcessStateDesc");
    vecSyms.push_back("cgemGetProcessStateEvent");
    vecSyms.push_back("cgemGoRemote");
    vecSyms.push_back("cgemGoLocal");
    vecSyms.push_back("cgemUpdatePPIDList");
    vecSyms.push_back("cgemHostSetECBefore");
    vecSyms.push_back("cgemHostSetECAfter");
    vecSyms.push_back("cgemGetARAMSCode");
    vecSyms.push_back("cgemOnControlStateChange");
    vecSyms.push_back("cgemOnLinkStateChange");
    vecSyms.push_back("cgemOnSpoolStateChange");
    vecSyms.push_back("cgemOnProcessStateChange");
    vecSyms.push_back("cgemDisplayTerminalMessage");

    size_t i;

#if wxCHECK_VERSION(2,5,4)
    for(i = 0; i < vecSyms.size(); ++i)
    {
        if(!m_pDLL->HasSymbol(vecSyms[i]))
        {
            std::string sErrMsg;
            format(sErrMsg, "Error: '%s' symbol is not defined in the"
                " '%s' equipment library!", vecSyms[i].c_str(), 
                pszEquipLibName);
            throw CGEMErr(sErrMsg);
        }
    }
#endif

    //WARNING:  the order below is very important, since the vecSyms
    //          array is used to retrieve the symbols from a DLL.
    i = 0;
    m_IF.pfnGetVersionStr = (pfn_cgemGetVersionStr)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnGetName = (pfn_cgemGetName)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnGetDesc = (pfn_cgemGetDesc)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnInitEquipLib = (pfn_cgemInitEquipLib)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnDoneEquipLib = (pfn_cgemDoneEquipLib)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnCanClose = (pfn_cgemCanClose)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnShowEqConsole = (pfn_cgemShowEqConsole)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnHostRC = (pfn_cgemHostRC)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnHostERC = (pfn_cgemHostERC)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnPPValidate = (pfn_cgemPPValidate)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnGetProcessStateDesc = 
        (pfn_cgemGetProcessStateDesc)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnGetProcessStateEvent = 
        (pfn_cgemGetProcessStateEvent)m_pDLL->GetSymbol(vecSyms[i++]);

    m_IF.pfnGoRemote = (pfn_cgemGoRemote)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnGoLocal = (pfn_cgemGoLocal)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnUpdatePPIDList = 
        (pfn_cgemUpdatePPIDList)m_pDLL->GetSymbol(vecSyms[i++]);

    m_IF.pfnHostSetECBefore = 
        (pfn_cgemHostSetECBefore)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnHostSetECAfter = 
        (pfn_cgemHostSetECAfter)m_pDLL->GetSymbol(vecSyms[i++]);

    m_IF.pfnGetARAMSCode = 
        (pfn_cgemGetARAMSCode)m_pDLL->GetSymbol(vecSyms[i++]);

    m_IF.pfnOnControlStateChange = 
        (pfn_cgemOnControlStateChange)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnOnLinkStateChange = 
        (pfn_cgemOnLinkStateChange)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnOnSpoolStateChange = 
        (pfn_cgemOnSpoolStateChange)m_pDLL->GetSymbol(vecSyms[i++]);
    m_IF.pfnOnProcessStateChange = 
        (pfn_cgemOnProcessStateChange)m_pDLL->GetSymbol(vecSyms[i++]);

    m_IF.pfnDisplayTerminalMessage = 
        (pfn_cgemDisplayTerminalMessage)m_pDLL->GetSymbol(vecSyms[i++]);


    if(!(m_IF.pfnGetVersionStr && 

       m_IF.pfnGetName && 
       m_IF.pfnGetDesc && 
       m_IF.pfnInitEquipLib &&
       m_IF.pfnDoneEquipLib &&
       m_IF.pfnCanClose &&
       m_IF.pfnShowEqConsole &&
       m_IF.pfnHostRC &&
       m_IF.pfnHostERC &&
       m_IF.pfnPPValidate &&
       m_IF.pfnGetProcessStateDesc &&
       m_IF.pfnGetProcessStateEvent&&
       m_IF.pfnGoRemote &&
       m_IF.pfnGoLocal &&
       m_IF.pfnUpdatePPIDList &&
       m_IF.pfnHostSetECBefore &&
       m_IF.pfnHostSetECAfter &&
       m_IF.pfnGetARAMSCode &&
       m_IF.pfnOnControlStateChange &&
       m_IF.pfnOnLinkStateChange &&
       m_IF.pfnOnSpoolStateChange &&
       m_IF.pfnOnProcessStateChange &&
       m_IF.pfnDisplayTerminalMessage
      ))
    {
        std::string sErrMsg;
        format(sErrMsg, "One or more required symbols are not defined in the"
            " '%s' equipment library!", pszEquipLibName);
        throw CGEMErr(sErrMsg);
    }
*/

    // A temporary hack to pass EquipLibIF* pointer to this class without changing
    // base class in cgem2.so (for to keep it still usable for original cgemGUI).
    // (aararaty)
        assert(0 == strcmp(pszEquipLibName, "cgemEvxaHack"));

    EquipLibIF* pIF = *((EquipLibIF**)(pszEquipLibName + 14));

    m_IF.pfnGetVersionStr            = pIF->pfnGetVersionStr;
    m_IF.pfnGetName                  = pIF->pfnGetName;
    m_IF.pfnGetDesc                  = pIF->pfnGetDesc;
    m_IF.pfnInitEquipLib             = pIF->pfnInitEquipLib;
    m_IF.pfnDoneEquipLib             = pIF->pfnDoneEquipLib;
    m_IF.pfnCanClose                 = pIF->pfnCanClose;
    m_IF.pfnShowEqConsole            = pIF->pfnShowEqConsole;
    m_IF.pfnHostRC                   = pIF->pfnHostRC;
    m_IF.pfnHostERC                  = pIF->pfnHostERC;
    m_IF.pfnPPValidate               = pIF->pfnPPValidate;
    m_IF.pfnGetProcessStateDesc      = pIF->pfnGetProcessStateDesc;
    m_IF.pfnGetProcessStateEvent     = pIF->pfnGetProcessStateEvent;
    m_IF.pfnGoRemote                 = pIF->pfnGoRemote;
    m_IF.pfnGoLocal                  = pIF->pfnGoLocal;
    m_IF.pfnUpdatePPIDList           = pIF->pfnUpdatePPIDList;
    m_IF.pfnHostSetECBefore          = pIF->pfnHostSetECBefore;
    m_IF.pfnHostSetECAfter           = pIF->pfnHostSetECAfter;
    m_IF.pfnGetARAMSCode             = pIF->pfnGetARAMSCode;
    m_IF.pfnOnControlStateChange     = pIF->pfnOnControlStateChange;
    m_IF.pfnOnLinkStateChange        = pIF->pfnOnLinkStateChange;
    m_IF.pfnOnSpoolStateChange       = pIF->pfnOnSpoolStateChange;
    m_IF.pfnOnProcessStateChange     = pIF->pfnOnProcessStateChange;
    m_IF.pfnDisplayTerminalMessage   = pIF->pfnDisplayTerminalMessage;


    m_cgemCB.m_pvCtx                  = this;
    m_cgemCB.m_pfnPPIDList            = &cgemPPIDList;
    m_cgemCB.m_pfnOnError             = &cgemOnError;
    m_cgemCB.m_pfnOnDiag              = &cgemOnDiag;
    m_cgemCB.m_pfnNotify              = &cgemNotify;
    m_cgemCB.m_pfnEvent               = &cgemEvent;
    m_cgemCB.m_pfnAlarmList           = &cgemAlarmList;
    m_cgemCB.m_pfnAlarm               = &cgemAlarm;
    m_cgemCB.m_pfnIsAnyAlarmSet       = &cgemIsAnyAlarmSet;
    m_cgemCB.m_pfnIsRemote            = &cgemIsRemote;
    m_cgemCB.m_pfnGetVarValue         = &cgemGetVarValue;
    m_cgemCB.m_pfnSetVarValue         = &cgemSetVarValue;
    m_cgemCB.m_pfnSetVarValueDyn      = &cgemSetVarValueDyn;
    m_cgemCB.m_pfnGetHSMSDesc         = &cgemGetHSMSDesc;
    m_cgemCB.m_pfnARAMSChange         = &cgemARAMSChange;
    m_cgemCB.m_pfnGetPPSize           = &cgemGetPPSize;
    m_cgemCB.m_pfnGetPPData           = &cgemGetPPData;
    m_cgemCB.m_pfnWritePPData         = &cgemWritePPData;
    m_cgemCB.m_pfnRequestTerminal     = &cgemRequestTerminal;

    m_cgemCB.m_pfnGetControlState     = &cgemGetControlState;
    m_cgemCB.m_pfnSetControlState     = &cgemSetControlState;
    m_cgemCB.m_pfnGetInitControlState = &cgemGetInitControlState;
    m_cgemCB.m_pfnSetInitControlState = &cgemSetInitControlState;

    m_cgemCB.m_pfnSetCtrlSubState     = &cgemSetCtrlSubState;

    m_cgemCB.m_pfnGetLinkState        = &cgemGetLinkState;
    m_cgemCB.m_pfnSetLinkState        = &cgemSetLinkState;
    m_cgemCB.m_pfnGetInitLinkState    = &cgemGetInitLinkState;
    m_cgemCB.m_pfnSetInitLinkState    = &cgemSetInitLinkState;

    m_cgemCB.m_pfnGetSpoolState       = &cgemGetSpoolState;
    m_cgemCB.m_pfnRemovePP            = &cgemRemovePP;
    m_cgemCB.m_pfnSendTextToHost      = &cgemSendTextMessageToHost;
    m_cgemCB.m_pfnSendTermTextMsgAck  = &cgemSendTerminalTextMsgAck;
    m_cgemCB.m_pfnUploadPPToHost      = &cgemUploadPPToHost;
    m_cgemCB.m_pfnDownloadPPFromHost  = &cgemDownloadPPFromHost;
    m_cgemCB.m_pfnSetPPOperationStatus = &cgemSetPPOperationStatus;

//    std::string sLib;
//    format(sLib, "The '%s %s' is loaded.",  
//        m_IF.pfnGetName(), m_IF.pfnGetVersionStr());
//    onDiag(g_szFROM, sLib.c_str());
    
    int iRet = m_IF.pfnInitEquipLib(&m_cgemCB, pszRTPath);
    if(iRet)
    {
        std::string sErrMsg;
        format(sErrMsg, "Equipment library initialization error: %d!", iRet);
        throw CGEMErr(sErrMsg);
    }
}

void EquipCtrl::doneEquipLib()
{
    if(m_IF.pfnDoneEquipLib)
    {
        int iRet = m_IF.pfnDoneEquipLib();
        if(iRet != 0)
        {
            std::string sErrMsg;
            format(sErrMsg, "Equipment deinitialization error: %d!", iRet);
            onError(g_szFROM, sErrMsg.c_str());

            return;
        }
    }

///wx    delete m_pDLL;
///wx    m_pDLL = NULL;

    memset(&m_IF, 0, sizeof(m_IF));
}

void EquipCtrl::updateEquipLibPPIDList()
{
    if(m_IF.pfnUpdatePPIDList)
    {
        m_IF.pfnUpdatePPIDList();
    }
}

void EquipCtrl::onDiag(const char* pszFrom, const char* pszMsg)
{
    if (m_pLog) m_pLog->add(Diag, pszFrom, pszMsg);
    else std::cout << pszFrom << " : " << pszMsg << std::endl;
}

void EquipCtrl::onError(const char* pszFrom, const char* pszMsg)
{
    if(m_pLog) m_pLog->add(Errr, pszFrom, pszMsg);
    else std::cerr << pszFrom << " : " << pszMsg << std::endl;
}

bool EquipCtrl::onControlStateChange(eCGControlState prevState,
                                     eCGControlState curState)
{
    bool bRet = false;

    // ST "standard" "PreviousControlState" ST Variable support
    m_pCfg->setVarValue("GemPreviousControlState", (SECS_U1*)(&prevState), 1);

    if(curState == cgOnlineLocal)
    {
        bRet = m_IF.pfnGoLocal();
    }
    else if(curState == cgOnlineRemote)
    {
        bRet = m_IF.pfnGoRemote();
    }
    else
    {
        //other control states are accepted
        bRet = true;
    }

    // We pass the notification onto the evxa client so
    // it can notify other evxa tools such as optool.
    m_IF.pfnOnControlStateChange(prevState, curState);

    if(m_bDiag)
    {
        std::string sMsg;
        format(sMsg, "Control state: %s", 
            CGStatesDesc::getControlStateDesc(curState));

        onDiag(g_szFROM, sMsg.c_str());
    }

    return bRet;
}

void EquipCtrl::onLinkStateChange(eCGLinkState prevState,
                                  eCGLinkState curState)
{
    // We pass the notification onto the evxa client so
    // it can notify other evxa tools such as optool.
    m_IF.pfnOnLinkStateChange(prevState, curState);

    if(m_bDiag)
    {
        std::string sMsg;
        format(sMsg, "Link state: %s", 
            CGStatesDesc::getLinkStateDesc(curState));

        onDiag(g_szFROM, sMsg.c_str());
    }
}

void EquipCtrl::onSpoolStateChange(eCGSpoolState prevState,
                                   eCGSpoolState curState)
{
    // We pass the notification onto the evxa client so
    // it can notify other evxa tools such as optool.
    m_IF.pfnOnSpoolStateChange(prevState, curState);

    if(m_bDiag)
    {
        std::string sMsg;
        format(sMsg, "Spool state: %s", 
            CGStatesDesc::getSpoolStateDesc(curState));

        onDiag(g_szFROM, sMsg.c_str());
    }
}

void EquipCtrl::onProcessStateChangeBefore(void* pvPrm)
{
    
}

void EquipCtrl::onProcessStateChangeAfter(void* pvPrm)
{
    cgemPS* pPS = (cgemPS*)pvPrm;
    assert(pPS != NULL);

    m_iCurProcessState = pPS->m_iCurProcessState;
    m_iPrevProcessState = pPS->m_iPrevProcessState;

    SECS_U1 curState = m_iCurProcessState;
    SECS_U1 pervState = m_iPrevProcessState;

    #if 0
    // Excluded for ST
    m_pCfg->noteEvent(m_IF.pfnGetProcessStateEvent(m_iCurProcessState));
    #endif

    /*
    if(m_bDiag)
    {
        std::string sMsg;
        format(sMsg, "Process state: %s", 
            m_IF.pfnGetProcessStateDesc(m_iCurProcessState));
        onDiag(g_szFROM, sMsg.c_str());
    }
    */

    //when we change the process state it is necessary to perform
    //the following steps:
    //1. Set the GemProcessState SV
    //2. Set the GemPreviousProcessState SV
    //3. Signal the GemProcessStateChange to the host
    m_pCfg->setVarValue("GemProcessState", &curState);
    m_pCfg->setVarValue("GemPreviousProcessState", &pervState);

    m_IF.pfnOnProcessStateChange(m_iCurProcessState, m_IF.pfnGetProcessStateDesc(m_iCurProcessState));


    m_pCfg->noteEvent("GemProcessStateChange");
}

SECS_B EquipCtrl::onTermDispSingle(SECS_B TID, const char* pszText)
{
    SECS_B ACKC10 = 2;  //0 - Accepted for display
    //1 - Message will not be displayed
    //2 - Terminal not available
    //3-63 Reserved
    
    m_sTerminalText.erase();
    m_sTerminalText = pszText;
    m_bTerminalTextReceived = true;


    if(m_IF.pfnDisplayTerminalMessage)
    {
        // Return: True  - Message displayed
        // Return: False - Message not displayed
        if (m_IF.pfnDisplayTerminalMessage(pszText)) ACKC10 = 0;
        else ACKC10 = 1;
    }

    return ACKC10;
}

SECS_B EquipCtrl::onTermDispMulti(SECS_B TID,
                                  std::list<std::string>& lstTextLines)
{
    SECS_B ACKC10 = 2;  //0 - Accepted for display
    //1 - Message will not be displayed
    //2 - Terminal not available
    //3-63 Reserved

    m_sTerminalText.erase();
    std::list<std::string>::iterator iter;
    for (iter = lstTextLines.begin(); 
        iter != lstTextLines.end(); 
        ++iter)
    {
        m_sTerminalText += (*iter) + "\r\n";
    }

    m_bTerminalTextReceived = true;
    
    if(m_IF.pfnDisplayTerminalMessage)
    {
        // Return: True  - Message displayed
        // Return: False - Message not displayed
        if (m_IF.pfnDisplayTerminalMessage(m_sTerminalText.c_str())) ACKC10 = 0;
        else ACKC10 = 1;
    }

    return ACKC10;
} 

SECS_B EquipCtrl::onHostSetECBefore(VID uiID, const CDataItem& diValue)
{
    SECS_BYTE  EAC = 0; // return code 
    // 0 - accepted
    // 1 - denied, at least one constant does not exist
    // 2 - denied, busy
    // 3 - denied, at least one constant out of range
    // 4-63 - reserved, other equipment specific error

    try
    {
        const CfgItemVAR* pVarItem = getCfg()->getCfgItemVAR(uiID);
        EAC = m_IF.pfnHostSetECBefore(pVarItem->getName(), &diValue);
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error getting variable %u parameters: %s", 
            uiID, GErr.what());
        onError("K3API", sErrDesc.c_str());

        EAC = 1;
    }
    return EAC;
}

void EquipCtrl::onHostSetECAfter(VID uiID, const CDataItem& diValue)
{
    try
    {
        const CfgItemVAR* pVarItem = getCfg()->getCfgItemVAR(uiID);
        m_IF.pfnHostSetECAfter(pVarItem->getName(), &diValue);
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error getting variable %u parameters: %s", 
            uiID, GErr.what());
        onError("K3API", sErrDesc.c_str());
    }
}

void EquipCtrl::wrongRCParam(const std::string& sRCMD,
                             const char* pszDesc, 
                             unsigned char& HCACK)
{
    std::string sErrDesc;
    format(sErrDesc, "%s %s", sRCMD.c_str(), pszDesc);
    onError(g_szFROM, sErrDesc.c_str());

    HCACK = HCACK_WRONG_PARAM;   
}

eMsgErr EquipCtrl::onHostRemoteCommand(const CDataItem& diCommand, 
                                       CDataItem& diRespond, 
                                       unsigned char& HCACK)
{
    eMsgErr ret = S9_OK;

    try
    {
        SECS_COUNT nCount = diCommand.GetFirstValue(SEMI_L);
        if (nCount != 2)
        {
            onError(g_szFROM, "Error in onHostRemoteCommand(),"
                " wrong SECS2 message");
            return S9_IDN;
        }

        //STEP1: read RCMD
        std::string sRCMD;
        readSEMI_A(diCommand, sRCMD);


        // ST "standard" support for "PreviousCommand" SV variable
        char szCmdName9[10]; //buffer length should be enough
        strncpy(szCmdName9,sRCMD.c_str(), 9);
        szCmdName9[9] = '\0';
        m_pCfg->setVarValue(ST_PREVIOUSCOMMAND_SV_VID, szCmdName9, strlen(szCmdName9));

        if(m_bDiag)
        {
            std::string sMsg;
            format(sMsg, "Received the '%s' command from the Host", 
                sRCMD.c_str());
            onDiag(g_szFROM,  sMsg.c_str());
        }

        if (sRCMD == "ResetAccumulators")
        {
            proc_RESET_ACCUMULATORS(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "ARAMSStateChange")
        {
            proc_ARAMS_STATE_CHANGE(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "GO-REMOTE")
        {
            proc_GO_REMOTE(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "GO-LOCAL")
        {
            proc_GO_LOCAL(sRCMD, diCommand, diRespond, HCACK);
        }
        else
        {
            //other commands will be processed by equipment-dependent
            //library
            m_IF.pfnHostRC(sRCMD.c_str(), &diCommand, &diRespond, HCACK);
        }

        if(m_bDiag)
        {
            std::string sMsg;
            format(sMsg, "%s command returned: %u", sRCMD.c_str(), 
                HCACK);
            onDiag(g_szFROM,  sMsg.c_str());
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        ret = S9_IDN;
        std::string sErrDesc;
        format(sErrDesc, "Error in onHostRemoteCommand(): %s",
            MErr.ExDescription());
        onError(g_szFROM, sErrDesc.c_str());
    }
    catch (CGEMErr& GErr)
    {
        HCACK = HCACK_OTHER;
        std::string sErrDesc;
        format(sErrDesc, "Error in onHostRemoteCommand(): %s",
            GErr.what());
        onError(g_szFROM, sErrDesc.c_str());
    }

    return ret;
}

eMsgErr EquipCtrl::onHostRemoteCommandEnh(const CDataItem& diCommand, 
                                          CDataItem& diRespond, 
                                          unsigned char& HCACK)
{
    eMsgErr ret = S9_OK;

    try
    {
        SECS_COUNT nCount = diCommand.GetFirstValue(SEMI_L);
        if (nCount != 4)
        {
            onError(g_szFROM, "Error in onHostRemoteCommandEnh(),"
                " wrong SECS message");
            return S9_IDN;
        }

        //STEP 1: read DATAID
        const SECS_U4* pU4DataID = readDATAID(diCommand);
        if(pU4DataID) // ST "standard" support for "DataID" SV variable
        {
            m_pCfg->setVarValue(ST_DATAID_SV_VID, pU4DataID, 1);
        }

        //STEP2: read OBJSPEC
        std::string sObjSpec;
        readSEMI_A(diCommand, sObjSpec);

        //STEP3: read RCMD
        std::string sRCMD;
        readSEMI_A(diCommand, sRCMD);

        if(m_bDiag)
        {
            std::string sMsg;
            format(sMsg, "Received the '%s' enhanced command from the Host", 
                sRCMD.c_str());
            onDiag(g_szFROM,  sMsg.c_str());
        }

        //will be processed by equipment-dependent library
        m_IF.pfnHostERC(sRCMD.c_str(), &diCommand, &diRespond, HCACK);

        if(m_bDiag)
        {
            std::string sMsg;
            format(sMsg, "%s command returned: %u", sRCMD.c_str(), 
                HCACK);
            onDiag(g_szFROM,  sMsg.c_str());
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        ret = S9_IDN;
        std::string sErrDesc;
        format(sErrDesc, "Error in onHostRemoteCommandEnh(): %s",
            MErr.ExDescription());
        onError(g_szFROM, sErrDesc.c_str());
    }
    catch (CGEMErr& GErr)
    {
        HCACK = HCACK_OTHER;
        std::string sErrDesc;
        format(sErrDesc, "Error in onHostRemoteCommandEnh(): %s",
            GErr.what());
        onError(g_szFROM, sErrDesc.c_str());
    }

    return ret;
}

void EquipCtrl::proc_RESET_ACCUMULATORS(const std::string& sRCMD,
                                    const CDataItem& diCommand, 
                                    CDataItem& diRespond, 
                                    unsigned char& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        HCACK = onCmd_RESET_ACCUMULATORS();
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

unsigned char EquipCtrl::onCmd_RESET_ACCUMULATORS()
{
    unsigned char ret = HCACK_OTHER;

    try
    {
        getARAMS()->resetAccumulators();
        ret = HCACK_OK;
    }
    catch (CGEMErr& GErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error in onCmd_RESET_ACCUMULATORS function: %s",
            GErr.what());
        onError(g_szFROM, sErrDesc.c_str());
    }

    return ret;
}

void EquipCtrl::proc_ARAMS_STATE_CHANGE(const std::string& sRCMD,
                                        const CDataItem& diCommand, 
                                        CDataItem& diRespond, 
                                        unsigned char& HCACK)
{
    bool bARAMSCode = false;
    std::string sARAMSCode;
    unsigned int uiSymptomID;
    std::string sSymptomText;
    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "ARAMSCode")
        {
            if(diCommand.GetNextDataType() == SEMI_A)
            {
                readSEMI_A(diCommand, sARAMSCode);
            }
            else
            {
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
            bARAMSCode = true;
        }
        else if(sCPNAME == "SympID")
        {   
            if(diCommand.GetNextDataType() == SEMI_U4)
            {
                diCommand.GetNextValueEx(SEMI_U4, &uiSymptomID, 1);
            }
            else
            {
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
        }
        else if(sCPNAME == "SympText")
        {
            if(diCommand.GetNextDataType() == SEMI_A)
            {
                readSEMI_A(diCommand, sSymptomText);
            }
            else
            {
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
        }
        else
        {
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bARAMSCode)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("ARAMSCode", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        HCACK = onCmd_ARAMS_STATE_CHANGE(sARAMSCode, 
            uiSymptomID, sSymptomText); 
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

unsigned char EquipCtrl::onCmd_ARAMS_STATE_CHANGE(const std::string& sState,
                                           unsigned int uiSymptomID, 
                                           const std::string& sSymptomText)
{
    unsigned char ret = HCACK_OTHER;

    try
    {
        char szEqCode[CODE_F + 1] = {0};
        
        if(getARAMSCode(sState.c_str(), szEqCode))
        {
            if(getARAMS()->switchTo(szEqCode, 
                false, uiSymptomID, sSymptomText.c_str(), NULL, true))
            {
                ret = HCACK_OK;
            }
            else
            {
                ret = HCACK_REJECT;
            }
        }
        else
        {
            ret = HCACK_REJECT;       
        }
    }
    catch (CGEMErr& GErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error in onCmd_ARAMS_STATE_CHANGE function: %s",
            GErr.what());
        onError(g_szFROM, sErrDesc.c_str());
    }

    return ret;
}

void EquipCtrl::proc_GO_REMOTE(const std::string& sRCMD,
                               const CDataItem& diCommand, 
                               CDataItem& diRespond, 
                               unsigned char& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        HCACK = onCmd_GO_REMOTE();
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

unsigned char EquipCtrl::onCmd_GO_REMOTE()
{
    unsigned char ret = HCACK_CAN_NOT_PERFORM_NOW;

    if (getControlState() == cgOnlineRemote)
    {
        //do not process command if state is already remote
        ret = HCACK_REJECT;
    }
    else
    {
        eCGStateErr stateRet = goRemote();
        if(stateRet == cgSE_OK)
        {
            ret = HCACK_OK;
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Error in onCmd_GO_REMOTE function: %s",
                CGStatesDesc::getStateErrDesc(stateRet));
            onError(g_szFROM, sErrDesc.c_str());
        }
    }

    return ret;
}

void EquipCtrl::proc_GO_LOCAL(const std::string& sRCMD,
                              const CDataItem& diCommand, 
                              CDataItem& diRespond, 
                              unsigned char& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        HCACK = onCmd_GO_LOCAL();
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

unsigned char EquipCtrl::onCmd_GO_LOCAL()
{
    unsigned char ret = HCACK_CAN_NOT_PERFORM_NOW;

    if (getControlState() == cgOnlineLocal)
    {
        //do not process command if state is already local
        ret = HCACK_REJECT;
    }
    else
    {
        eCGStateErr stateRet = goLocal();
        if(stateRet == cgSE_OK)
        {
            ret = HCACK_OK;
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Error in onCmd_GO_LOCAL function: %s",
                CGStatesDesc::getStateErrDesc(stateRet));
            onError(g_szFROM, sErrDesc.c_str());
        }
    }

    return ret;
}

bool EquipCtrl::validatePP(const char* pszPPID, 
                           const unsigned char* pBody, 
                           unsigned int uiSize)
{
    return m_IF.pfnPPValidate(pszPPID, pBody, uiSize);
}

bool EquipCtrl::getARAMSCode(const char* pszRequestedCode, char* pszEqCode)
{
    return m_IF.pfnGetARAMSCode(pszRequestedCode, pszEqCode);
}


