#ifndef EquipCtrl_h_included
#define EquipCtrl_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       EquipCtrl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        26/5/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Equipment Controller Class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           26/5/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "libcgemIF.h"
#include "TSEMApi.h"

class wxEvtHandler;
class wxDynamicLibrary;

namespace cgem
{

class LogCollector;
class ARAMSCtrlTSEM;

struct EquipLibIF
{
    pfn_cgemGetVersionStr           pfnGetVersionStr;
    pfn_cgemGetName                 pfnGetName;
    pfn_cgemGetDesc                 pfnGetDesc;
    pfn_cgemInitEquipLib            pfnInitEquipLib;
    pfn_cgemDoneEquipLib            pfnDoneEquipLib;
    pfn_cgemCanClose                pfnCanClose;
    pfn_cgemShowEqConsole           pfnShowEqConsole;
    pfn_cgemHostRC                  pfnHostRC;
    pfn_cgemHostERC                 pfnHostERC;
    pfn_cgemPPValidate              pfnPPValidate;
    pfn_cgemGetProcessStateDesc     pfnGetProcessStateDesc;
    pfn_cgemGetProcessStateEvent    pfnGetProcessStateEvent;
    pfn_cgemGoRemote                pfnGoRemote;
    pfn_cgemGoLocal                 pfnGoLocal;
    pfn_cgemUpdatePPIDList          pfnUpdatePPIDList;
    pfn_cgemHostSetECBefore         pfnHostSetECBefore;
    pfn_cgemHostSetECAfter          pfnHostSetECAfter;
    pfn_cgemGetARAMSCode            pfnGetARAMSCode;
};

class EquipCtrl : public TSEMApi
{
public:

    friend void cgemPPIDList(void* pvCtx, void* pPPID);
    friend void cgemNotify(void* pvCtx, int iOp, void* pvOpPrm);
    friend void cgemEvent(void* pvCtx, const char* pszCEName, bool bPost);
    friend void cgemAlarmList(void* pvCtx, void* pALNames);
    friend bool cgemAlarm(void* pvCtx, const char* pszALName, bool bSet,
        bool bNote);
    friend bool cgemIsAnyAlarmSet(void* pvCtx);
    friend bool cgemIsRemote(void* pvCtx);
    friend void cgemGetVarValue(void* pvCtx, const char* pszVarName, 
        void* pValue);
    friend void cgemSetVarValue(void* pvCtx, const char* pszVarName, 
        const void* pValue, int iCount);
    friend void cgemSetVarValueDyn(void* pvCtx, const char* pszVarName, 
        const void* pValue);
    friend const char* cgemGetHSMSDesc(void* pvCtx);
    friend void cgemARAMSChange(void* pvCtx, const char* pszState,
        bool bIsDownTime);
    friend long cgemGetPPSize(void* pvCtx, const char* pszPPID);
    friend bool cgemGetPPData(void* pvCtx, const char* pszPPID, 
        unsigned char* pBody, unsigned int uiSize);
    friend bool cgemPrepReport(void* pvCtx, unsigned int uiRPTID, void* pvData);
    friend void cgemMapDStoFile(void* pvCtx, const char* pszDSName, 
        void* pFileName);
   
    friend void cgemOnDiag(void* pvCtx, const char* pszFrom, const char* pszMsg);
    friend void cgemOnError(void* pvCtx, const char* pszFrom, const char* pszMsg);

    static EquipCtrl* getInstance(const char* pszEquipLibName,
        const char* pszCfgFileName, 
        const char* pszRTPath, 
        LogCollector* pLog, 
        wxEvtHandler* pEvt) throw (CGEMErr);

    static void doneInstance(EquipCtrl*& pDrv);

    virtual void onDiag(const char* pszFrom, const char* pszMsg);
    virtual void onError(const char* pszFrom, const char* pszMsg);

    const char* getDesc()
    {
        if(m_IF.pfnGetDesc)
        {
            return m_IF.pfnGetDesc();
        }
        else
        {
            return "N/A";
        }
    }

    ARAMSCtrlTSEM* getARAMS()
    {
        return m_pARAMS;
    }

    bool getARAMSCode(const char* pszRequestedCode, char* pszEqCode);

    int getCurProcessState()
    {
        return m_iCurProcessState;
    }

    int getPrevProcessState()
    {
        return m_iPrevProcessState;
    }

    const char* getProcessStateDesc(int iProcessState)
    {
        if(m_IF.pfnGetProcessStateDesc)
        {
            return m_IF.pfnGetProcessStateDesc(iProcessState);
        }
        else
        {
            return "N/A";
        }
    }

    bool canCloseEquipLib()
    {
        if(m_IF.pfnCanClose)
        {
            return m_IF.pfnCanClose();
        }
        else
        {
            return true;
        }
    }

    bool showEqConsole(bool bShow)
    {
        if(m_IF.pfnShowEqConsole)
        {
            return m_IF.pfnShowEqConsole(bShow);
        }
        else
        {
            return false;
        }
    }

    virtual void updateEquipLibPPIDList();

protected:

    EquipCtrl(LogCollector* pLog, wxEvtHandler* pEvt);
    virtual ~EquipCtrl();

    EquipCtrl& operator = (const EquipCtrl& other);
    EquipCtrl(const EquipCtrl& other);

    virtual bool onControlStateChange(eCGControlState prevState, 
        eCGControlState curState);

    virtual void onLinkStateChange(eCGLinkState prevState, 
        eCGLinkState curState);

    virtual void onSpoolStateChange(eCGSpoolState prevState, 
        eCGSpoolState curState);

    virtual void onProcessStateChangeBefore(void* pvPrm);
    virtual void onProcessStateChangeAfter(void* pvPrm);

    virtual SECS_B onTermDispSingle(SECS_B TID, 
        const char* pszText);

    virtual SECS_B onTermDispMulti(SECS_B TID, 
        std::list<std::string>& lstTextLines);

    virtual SECS_B onHostSetECBefore(VID uiID, const CDataItem& diValue);
    virtual void onHostSetECAfter(VID uiID, const CDataItem& diValue);

    virtual eMsgErr onHostRemoteCommand(const CDataItem& diCommand, 
        CDataItem& diRespond, unsigned char& HCACK);

    virtual eMsgErr onHostRemoteCommandEnh(const CDataItem& diCommand, 
        CDataItem& diRespond, unsigned char& HCACK);

    virtual bool validatePP(const char* pszPPID, const unsigned char* pBody, 
        unsigned int uiSize);

    virtual void initEquipLib(const char* pszEquipLibName,
        const char* pszRTPath) throw (CGEMErr);

    EquipLibIF m_IF;

    wxDynamicLibrary* m_pDLL;
    cgemCB m_cgemCB;
    

private:
    
    void doneEquipLib();

    void wrongRCParam(const std::string& sRCMD,
        const char* pszDesc, unsigned char& HCACK);

    void proc_RESET_ACCUMULATORS(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, 
        unsigned char& HCACK);

    void proc_ARAMS_STATE_CHANGE(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, 
        unsigned char& HCACK);

    void proc_GO_REMOTE(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, 
        unsigned char& HCACK);

    void proc_GO_LOCAL(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, 
        unsigned char& HCACK);

    unsigned char onCmd_RESET_ACCUMULATORS();

    unsigned char onCmd_ARAMS_STATE_CHANGE(const std::string& sState,
        unsigned int uiSymptomID, const std::string& sSymptomText);

    unsigned char onCmd_GO_REMOTE();
    unsigned char onCmd_GO_LOCAL();

    LogCollector* m_pLog;
    wxEvtHandler* m_pEvt;
    ARAMSCtrlTSEM* m_pARAMS;

    int m_iCurProcessState;
    int m_iPrevProcessState;
};

} //namespace cgem

#endif // #ifndef EquipCtrl_h_included

