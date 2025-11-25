#ifndef libcgemWrap_h_included
#define libcgemWrap_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       libcgemWrap.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/5/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    CGEM compliant equipment library wrapper interface 
//                  declaration.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/5/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/* Define NULL pointer value */
#ifndef NULL
    #ifdef __cplusplus
        #define NULL 0
    #else
        #define NULL ((void*)0)
    #endif
#endif

extern "C"
{

enum eNotifyType
{
    cgemNotify_PSChange_Before,
    cgemNotify_PSChange_After,
};

typedef void (*pfn_cgemPPIDList)        (void* pvCtx, void* pPPID);
typedef void (*pfn_cgemAlarmList)       (void* pvCtx, void* pALNames);
typedef bool (*pfn_cgemAlarm)           (void* pvCtx, const char* pszALName, 
                                         bool bSet, bool bNote);
typedef bool (*pfn_cgemIsAnyAlarmSet)   (void* pvCtx);
typedef void (*pfn_cgemEvent)           (void* pvCtx, const char* pszCEName,
                                         bool bNote);
typedef void (*pfn_cgemNotify)          (void* pvCtx, int iOp, void* pvOpPrm);
typedef void (*pfn_cgemOnMsg)           (void* pvCtx, const char* pszFrom, 
                                         const char* pszMsg);
typedef bool (*pfn_cgemIsRemote)        (void* pvCtx);
typedef void (*pfn_cgemGetVarValue)     (void* pvCtx, const char* pszVarName, 
                                         void* pValue);
typedef void (*pfn_cgemSetVarValue)     (void* pvCtx, const char* pszVarName, 
                                         const void* pValue, int iCount);
typedef void (*pfn_cgemSetVarValueDyn)  (void* pvCtx, const char* pszVarName, 
                                         const void* pValue);

typedef const char* (*pfn_cgemGetHSMSDesc)(void* pvCtx);
typedef void (*pfn_cgemARAMSChange)     (void* pvCtx, const char* pszState,
                                         bool bIsDownTime);

typedef signed int (*pfn_cgemGetPPSize)       (void* pvCtx, const char* pszPPID);

typedef bool (*pfn_cgemGetPPData)       (void* pvCtx, const char* pszPPID, 
                                         unsigned char* pBody, 
                                         unsigned int uiSize);

typedef bool (*pfn_cgemWritePPData)     (void* pvCtx, const char* pszPPID, 
                                         const unsigned char* pBody, 
                                         unsigned int uiSize);

typedef bool (*pfn_cgemPrepReport)      (void* pvCtx, unsigned int uiRPTID, 
                                         void* pvData);

typedef void (*pfn_cgemMapDStoFile)     (void* pvCtx, const char* pszDSName, 
                                         void* pFileName);

typedef void (*pfn_cgemRequestTerminal) (void* pvCtx, const char* pszText);

typedef signed int (*pfn_cgemGetControlState) (void* pvCtx);
typedef bool (*pfn_cgemSetControlState) (void* pvCtx, signed int state);
typedef signed int (*pfn_cgemGetInitControlState) (void* pvCtx);
typedef bool (*pfn_cgemSetInitControlState) (void* pvCtx, signed int state);

typedef bool (*pfn_cgemSetCtrlSubState) (void* pvCtx, signed int state);

typedef signed int (*pfn_cgemGetLinkState)    (void* pvCtx);
typedef bool (*pfn_cgemSetLinkState)    (void* pvCtx, signed int state);
typedef signed int (*pfn_cgemGetInitLinkState)    (void* pvCtx);
typedef bool (*pfn_cgemSetInitLinkState)    (void* pvCtx, signed int state);

typedef signed int (*pfn_cgemGetSpoolState)   (void* pvCtx);
typedef bool (*pfn_cgemRemovePP)        (void* pvCtx, const char* ppid);

typedef bool (*pfn_SendTextToHost)      (void* pvCtx, const char* msg);
typedef bool (*pfn_SendTermTextMsgAck)  (void* pvCtx);
typedef bool (*pfn_UploadPPToHost)      (void* pvCtx, const char* ppid);
typedef bool (*pfn_DownloadPPFromHost)   (void* pvCtx, const char* ppid);

typedef void (*pfn_cgemSetPPOperationStatus)  (void* pvCtx, const char* ppid, unsigned int ppOper);

struct cgemCB
{
    void*                   m_pvCtx;
    pfn_cgemPPIDList        m_pfnPPIDList;
    pfn_cgemAlarmList       m_pfnAlarmList;
    pfn_cgemAlarm           m_pfnAlarm;
    pfn_cgemIsAnyAlarmSet   m_pfnIsAnyAlarmSet;
    pfn_cgemEvent           m_pfnEvent;
    pfn_cgemNotify          m_pfnNotify;
    pfn_cgemOnMsg           m_pfnOnDiag;
    pfn_cgemOnMsg           m_pfnOnError;
    pfn_cgemIsRemote        m_pfnIsRemote;
    pfn_cgemGetVarValue     m_pfnGetVarValue;
    pfn_cgemSetVarValue     m_pfnSetVarValue;
    pfn_cgemSetVarValueDyn  m_pfnSetVarValueDyn;
    pfn_cgemGetHSMSDesc     m_pfnGetHSMSDesc;
    pfn_cgemARAMSChange     m_pfnARAMSChange;
    pfn_cgemGetPPSize       m_pfnGetPPSize;
    pfn_cgemGetPPData       m_pfnGetPPData;
    pfn_cgemWritePPData     m_pfnWritePPData;
    pfn_cgemPrepReport      m_pfnPrepReport;
    pfn_cgemMapDStoFile     m_pfnMapDStoFile;
    pfn_cgemRequestTerminal m_pfnRequestTerminal;
    pfn_cgemGetControlState m_pfnGetControlState;
    pfn_cgemSetControlState m_pfnSetControlState;
    pfn_cgemGetInitControlState m_pfnGetInitControlState;
    pfn_cgemSetInitControlState m_pfnSetInitControlState;
    pfn_cgemSetCtrlSubState m_pfnSetCtrlSubState;
    pfn_cgemGetLinkState    m_pfnGetLinkState;
    pfn_cgemSetLinkState    m_pfnSetLinkState;
    pfn_cgemGetInitLinkState    m_pfnGetInitLinkState;
    pfn_cgemSetInitLinkState    m_pfnSetInitLinkState;
    pfn_cgemGetSpoolState   m_pfnGetSpoolState;
    pfn_cgemRemovePP        m_pfnRemovePP;
    pfn_SendTextToHost      m_pfnSendTextToHost;
    pfn_SendTermTextMsgAck      m_pfnSendTermTextMsgAck;
    pfn_UploadPPToHost      m_pfnUploadPPToHost;
    pfn_DownloadPPFromHost  m_pfnDownloadPPFromHost;
    pfn_cgemSetPPOperationStatus  m_pfnSetPPOperationStatus;
};

struct cgemPS
{
    int m_iCurProcessState;
    int m_iPrevProcessState;
    int m_iPrevProcessingState;
};

const char* cgemGetVersionStr();
const char* cgemGetName();
const char* cgemGetDesc();

int cgemInitEquipLib(const cgemCB* pCB, const char* pszRTPath);
int cgemDoneEquipLib();
bool cgemCanClose();
bool cgemShowEqConsole(bool bShow);

int cgemHostRC(const char* pszRCMD, const void* pMsgIN, 
               void* pMsgOUT, unsigned char& HACK);
int cgemHostERC(const char* pszRCMD, const void* pMsgIN, 
                void* pMsgOUT, unsigned char& HACK);

bool cgemPPValidate(const char* pszPPID, const unsigned char* pBody, 
                    unsigned int uiSize);

const char* cgemGetProcessStateDesc(int iProcessState);
const char* cgemGetProcessStateEvent(int iProcessState);

bool cgemGoRemote();
bool cgemGoLocal();

void cgemUpdatePPIDList();
unsigned char cgemHostSetECBefore(const char* pszVarName, const void* pValue);
void cgemHostSetECAfter(const char* pszVarName, const void* pValue);
bool cgemGetARAMSCode(const char* pszRequestedCode, char* pszEqCode);

void cgemOnControlStateChange(int prevState, int curState);
void cgemOnLinkStateChange(int prevState, int curState);
void cgemOnSpoolStateChange(int prevState, int curState);
void cgemOnProcessStateChange(int curState, const char* stateStr);
bool cgemDisplayTerminalMessage(const char* pszTermMessage);

typedef const char* (*pfn_cgemGetVersionStr)();
typedef const char* (*pfn_cgemGetName)();
typedef const char* (*pfn_cgemGetDesc)();

typedef int (*pfn_cgemInitEquipLib)(const cgemCB* pCB, const char* pszRTPath);
typedef int (*pfn_cgemDoneEquipLib)();
typedef bool (*pfn_cgemCanClose)();

typedef bool (*pfn_cgemShowEqConsole)(bool bShow);

typedef int (*pfn_cgemHostRC)(const char* pszRCMD, const void* pMsgIN, 
                              void* pMsgOUT, unsigned char& HACK);
typedef int (*pfn_cgemHostERC)(const char* pszRCMD, const void* pMsgIN, 
                               void* pMsgOUT, unsigned char& HACK);

typedef bool (*pfn_cgemPPValidate)(const char* pszPPID, 
    const unsigned char* pBody, unsigned int uiSize);

typedef const char* (*pfn_cgemGetProcessStateDesc)(int iProcessState);
typedef const char* (*pfn_cgemGetProcessStateEvent)(int iProcessState);
typedef bool (*pfn_cgemGoRemote)();
typedef bool (*pfn_cgemGoLocal)();

typedef void (*pfn_cgemUpdatePPIDList)();
typedef unsigned char (*pfn_cgemHostSetECBefore)(const char* pszVarName, 
                                                 const void* pValue);
typedef void (*pfn_cgemHostSetECAfter)(const char* pszVarName, 
                                       const void* pValue);

typedef bool (*pfn_cgemGetARAMSCode)(const char* pszRequestedCode, 
                                     char* pszEqCode);

typedef void (*pfn_cgemOnControlStateChange)(int prevState, int curState);
typedef void (*pfn_cgemOnLinkStateChange)(int prevState, int curState);
typedef void (*pfn_cgemOnSpoolStateChange)(int prevState, int curState);
typedef void (*pfn_cgemOnProcessStateChange)(int curState, const char* stateStr);
typedef bool (*pfn_cgemDisplayTerminalMessage)(const char* pszTermMessage);

}; //extern "C"


#endif // #ifndef libcgemWrap_h_included
