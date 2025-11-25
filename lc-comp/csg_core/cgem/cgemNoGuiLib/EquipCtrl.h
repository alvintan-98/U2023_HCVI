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

///wx class wxEvtHandler;
///wx class wxDynamicLibrary;

#define USE_COMPOSITION_FOR_CGEM 1

namespace cgem
{
    // Need to declare the functions inside the cgem namespace for Cnt6

    void cgemPPIDList(void* pvCtx, void* pPPID);
    void cgemNotify(void* pvCtx, int iOp, void* pvOpPrm);
    void cgemEvent(void* pvCtx, const char* pszCEName, bool bPost);
    void cgemAlarmList(void* pvCtx, void* pALNames);
    bool cgemAlarm(void* pvCtx, const char* pszALName, bool bSet,
        bool bNote);
    bool cgemIsAnyAlarmSet(void* pvCtx);
    bool cgemIsRemote(void* pvCtx);
    void cgemGetVarValue(void* pvCtx, const char* pszVarName, 
        void* pValue);
    void cgemSetVarValue(void* pvCtx, const char* pszVarName, 
        const void* pValue, int iCount);
    void cgemSetVarValueDyn(void* pvCtx, const char* pszVarName, 
        const void* pValue);
    const char* cgemGetHSMSDesc(void* pvCtx);
    void cgemARAMSChange(void* pvCtx, const char* pszState,
        bool bIsDownTime);
    signed int cgemGetPPSize(void* pvCtx, const char* pszPPID);
    bool cgemGetPPData(void* pvCtx, const char* pszPPID, 
        unsigned char* pBody, unsigned int uiSize);
    bool cgemWritePPData(void* pvCtx, const char* pszPPID, 
        const unsigned char* pBody, unsigned int uiSize);
    bool cgemPrepReport(void* pvCtx, unsigned int uiRPTID, void* pvData);
    void cgemMapDStoFile(void* pvCtx, const char* pszDSName, 
        void* pFileName);
   
    void cgemOnDiag(void* pvCtx, const char* pszFrom, const char* pszMsg);
    void cgemOnError(void* pvCtx, const char* pszFrom, const char* pszMsg);

    void cgemRequestTerminal(void* pvCtx, const char* pszText);
    void cgemSetPPOperationStatus(void* pvCtx, const char* pszPPID, unsigned int ppOper);

    signed int cgemGetControlState(void* pvCtx);
    bool cgemSetControlState(void* pvCtx, signed int state);
    signed int cgemGetInitControlState(void* pvCtx);
    bool cgemSetInitControlState(void* pvCtx, signed int state);

    bool cgemSetCtrlSubState(void* pvCtx, signed int state);

    signed int cgemGetLinkState(void* pvCtx);
    bool cgemSetLinkState(void* pvCtx, signed int state);
    signed int cgemGetInitLinkState(void* pvCtx);
    bool cgemSetInitLinkState(void* pvCtx, signed int state);

    signed int cgemGetSpoolState(void* pvCtx);
    bool cgemRemovePP(void* pvCtx, const char *ppid);

    bool cgemSendTextMessageToHost(void* pvCtx, const char* pszMsg);
    bool cgemSendTerminalTextMsgAck(void* pvCtx);
    bool cgemUploadPPToHost(void* pvCtx, const char* pszPPID);
    bool cgemDownloadPPFromHost(void* pvCtx, const char* pszPPID);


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
    pfn_cgemOnControlStateChange    pfnOnControlStateChange;
    pfn_cgemOnLinkStateChange       pfnOnLinkStateChange;
    pfn_cgemOnSpoolStateChange      pfnOnSpoolStateChange;
    pfn_cgemOnProcessStateChange    pfnOnProcessStateChange;
    pfn_cgemDisplayTerminalMessage  pfnDisplayTerminalMessage;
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
    friend signed int cgemGetPPSize(void* pvCtx, const char* pszPPID);
    friend bool cgemGetPPData(void* pvCtx, const char* pszPPID, 
        unsigned char* pBody, unsigned int uiSize);
    friend bool cgemWritePPData(void* pvCtx, const char* pszPPID, 
        const unsigned char* pBody, unsigned int uiSize);
    friend bool cgemPrepReport(void* pvCtx, unsigned int uiRPTID, void* pvData);
    friend void cgemMapDStoFile(void* pvCtx, const char* pszDSName, 
        void* pFileName);
   
    friend void cgemOnDiag(void* pvCtx, const char* pszFrom, const char* pszMsg);
    friend void cgemOnError(void* pvCtx, const char* pszFrom, const char* pszMsg);

    friend void cgemRequestTerminal(void* pvCtx, const char* pszText);

    friend signed int cgemGetControlState(void* pvCtx);
    friend bool cgemSetControlState(void* pvCtx, signed int state);
    friend signed int cgemGetInitControlState(void* pvCtx);
    friend bool cgemSetInitControlState(void* pvCtx, signed int state);

    friend bool cgemSetCtrlSubState(void* pvCtx, signed int state);

    friend signed int cgemGetLinkState(void* pvCtx);
    friend bool cgemSetLinkState(void* pvCtx, signed int state);
    friend signed int cgemGetInitLinkState(void* pvCtx);
    friend bool cgemSetInitLinkState(void* pvCtx, signed int state);

    friend signed int cgemGetSpoolState(void* pvCtx);
    friend bool cgemRemovePP(void* pvCtx, const char *ppid);

    friend bool cgemSendTextMessageToHost(void* pvCtx, const char* pszMsg);
    friend bool cgemSendTerminalTextMsgAck(void* pvCtx);
    friend bool cgemUploadPPToHost(void* pvCtx, const char* pszPPID);
    friend bool cgemDownloadPPFromHost(void* pvCtx, const char* pszPPID);

    friend void cgemSetPPOperationStatus(void* pvCtx, const char* pszPPID, unsigned int ppOper);

    static EquipCtrl* getInstance(const char* pszEquipLibName,
        const char* pszCfgFileName, 
        const char* pszRTPath, 
        LogCollector* pLog);

    static void doneInstance(EquipCtrl*& pDrv);

    bool Init(const char* pszCfgFileName);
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

    EquipCtrl(LogCollector* pLog);  ///wx , wxEvtHandler* pEvt);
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
        const char* pszRTPath);

    EquipLibIF m_IF;

///wx    wxDynamicLibrary* m_pDLL;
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
///wx    wxEvtHandler* m_pEvt;
    ARAMSCtrlTSEM* m_pARAMS;

    int m_iCurProcessState;
    int m_iPrevProcessState;
};


/*
#if USE_COMPOSITION_FOR_CGEM

class cgemEvxaCtrl : public EquipCtrl
{

    ///////////////// Overloaded EquipCtrl Callback functions //////////////
   ///
   ///
#if 0
    static void pfnGetVersionStr(<params>);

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

#endif
    ///////////////// Overloaded TSEMApi functions  //////////////
   ///
   ///

    SECS_B onOnlineAck()
    {
        return 0;
    }
    
    SECS_B onOfflineAck()
    {
        return 0;
    }

    virtual SECS_B onTIAC(const char* pszDateTime, SECS_COUNT nFormat)
    {
        return 0;
    }

    virtual SECS_B onPPGNT(const char* pszPPID, SECS_U8 uiLength)
    {
        return 0;
    }

    virtual SECS_B onHostPPSend(const char* pszPPID, 
        const unsigned char* pBody, size_t nSize)
    {
        return 0;
    }

    virtual bool getPPData(const char* pszPPID, unsigned char* pBody, 
        unsigned int uiSize)
    {
        return 0;
    }

    virtual long getPPSize(const char* pszPPID)
    {
        return 0;
    }
    virtual void getPPList(std::list<std::string>& lstPP) {
    }

    virtual void getDSList(std::list<std::string>& lstDS){
    }
    virtual bool writePPData(const char* pszPPID, const unsigned char* pBody, 
       unsigned int uiSize){
        return false;
    }

    virtual bool deletePP(const char* pszPPID) {
        return false;
    }

    virtual void onDSReset() {
    }

    SECS_B onDSSend(const char* pszDSName)
    {
        return 0;
    }

    SECS_B onDSOpen(SECS_U4 uiHandle, const char* pszDSName,
        SECS_U4 uiCkPnt)
    {
        return 0;
    }

    SECS_B onDSRead(SECS_U4 uiHandle, SECS_U4 uiReadLn,
        SECS_U4& uiCkPnt, SECS_B* pBuf, SECS_U4& uiBufLen)
    {
        return 0;
    }

    SECS_B onDSClose(SECS_U4 uiHandle)
    {
        return 0;
    }

    virtual bool deleteDS(const char* pszDSName) {
        return false;
    }
    void mapPPtoFile(const char* pszPPID, std::string& sFileName) {
    }
    void mapDStoFile(const char* DSName, std::string& sFileName) {
    }


 

    ///////////////// Overloaded EquipAPI functions  //////////////
   ///
   ///
#if 0
    void onDiag(const char* pszFrom ,const char* pszMsg) {
    }

    void onError(const char* pszFrom, const char* pszMsg) {
    }

    SECS_B onHostSetECBefore(VID uiID, const CDataItem& diValue) {

        return (SECS_B) NULL;
    }
#endif
};
*/

} //namespace cgem

#endif // #ifndef EquipCtrl_h_included

