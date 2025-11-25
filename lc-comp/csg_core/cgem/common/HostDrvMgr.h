#ifndef HostDrvMgr_h_included
#define HostDrvMgr_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HostDrvMgr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    HostDrvMgr class manages HSMS driver configured as 'host'
//					and allows to send and receive SECS and SML messages. Do not 
//                  use this class directly in user applications, use HostCntl
//                  class instead of this class.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/11/2012
//  Author:         Hakob Nalbandyan
//  Comment:        Updated logSendReceiveMsg() to support SML log out also
//					In sendMsgAndWait(), Dispatch(), msgProcess() functions
//					changed logSendReceiveMsg() calls.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define TRACEOFF

#define _WINSOCK2API_

#include "HSMSDevice.h"
#include "secsapi.h"
#include "SMLMsg.h"

//do not include these header files BEFORE HSMSDevice.h, 
//winsock redefinitions problem
#include "TypeDef.h"
#include "HostCfgItem.h"
#include "SysCfgItem.h"
#include "MsgParam.h"
#include "Threads.h"
#include "Logger.h"

#include "NoteEstabComm.h"
#include "NoteSendRecv.h"
#include "NoteEventReport.h"
#include "NoteAlarmReport.h"
#include "NoteTerminalMsg.h"
#include "NoteS9Error.h"
#include "NoteUpdateUI.h"

#include <map>
#include <list>

#define MAX_EQUIP_DESC 128
#define WRONG_HANDLE -1

typedef uint32 Ticket;

typedef std::map<Ticket, MsgParam*, std::less<Ticket> > MapTicket;
typedef std::pair<Ticket, MsgParam*> PairTicket;

struct ASMsg
{
	struct Hdr
	{
		SECS_BYTE S;
		SECS_BYTE F;
		SECS_BIT  W;
		Ticket	  T;
	}hdr;
    CDataItem data;

	ASMsg(){hdr.S = 0; hdr.F = 0; hdr.W = 0; hdr.T = 0;}
};

typedef bool (*ProcessFunction)(int iHandle, ASMsg& msgRecv, 
                                ASMsg& msgSend, void* pvNotify);

class HostDrvMgr;

struct AsyncProcessMsg
{
   HostDrvMgr* pEquipMgr;
   ProcessFunction pFunc;
   char* pMsgBuffer;
   uint32 uiMsgBufferSize;
};

struct PFunc
{
    ProcessFunction pFunc;
    bool bIsSync;
};

typedef std::map<StreamFunc, PFunc, std::less<Ticket> > MapPFunc;
typedef std::pair<StreamFunc, PFunc> PairPFunc;

typedef CHSMSDevice::INIT_DATA_PARAMS HSMSParam;

//send message error codes
enum smError
{
    SendOk,
    SendAborted,
    SendFailed,
    SendFailedSecondary,
    SendFailedTerm,
	SendFailedNoGemConnection,
    SendTimeout,
    AllocErr,
    NoMoreBuffers,
    EncodingErr,
    DecodingErr,
    SendReplyAllocErr,
    UnexpectedTicket,
    SendErr
};

//dispatch error codes
enum dmRetCode
{
    DispSync,
    DispSyncErr,
    DispAsync,
    DispAsyncErr,
    DispUnexpected,
    DispFailed,
    DispUnknownErr
};

class HostDrvMgr : public CDrvMgr  
{
public:
	HostDrvMgr();
	virtual ~HostDrvMgr();

    void init(SysCfgItem* pSysCfg, HostCfgItem* pCfg, Logger* pLog);
    void run();
    void done();

    const HostCfgItem* getConfig()
    {return m_pCfg;}

    virtual bool Dispatch(char* pMsgBuffer, uint32 uiMsgBufferSize);
    virtual void ErrorNotify(eHSMSERRORS error, uint32 nTicket = 0);
    
	virtual void MsgDeliveryNotify(unsigned int nTicket, char Stream,
		char Function, const char* msg = NULL);

    virtual void TicketNotify(uint32 nTicket, int iSyn);
    virtual void TicketNotifyEx(char* pBuf, unsigned int nBufSize, 
        unsigned int nBytesSend, unsigned int nTicket, int bSynch);
    virtual void MsgProcessError(eGEMERRORS error, char* pBuf);
    virtual bool GetMsgBack(char* ptr_send_data, uint32 nBytesSend);
    const char* getDescription() const {return m_szDesc;}

    bool runSendAsync(PTH_START ThreadFunction, void* pvParam);

    smError sendSECSMsg(const ASMsg& sendMsg, ASMsg& recvMsg);
    smError sendSMLMsg(const std::string& sendMsg, 
        std::string& recvMsg, ASMsg* recvMsgDI = NULL);
    
    Logger* getLogger() const{return m_pLog;}
	bool addMsgHandler(SECS_BYTE S, SECS_BYTE F, 
        ProcessFunction pFunc, bool bProcessSync = true);

    HSMSParam getHSMSParam() const
    {return m_idp;}
    
    static const char* getSendErrorDesc(smError err);

	CHSMSDevice* getHSMSDrv();

	bool isConnectionEstablished() const 
    {return m_bIsConnEstab;}

	void setHandle(int iHandle)
    {m_iHandle = iHandle;}

	int getHandle() const 
    {return m_iHandle;} 
	
    void setUserData(void* pvData)
    {m_pvData = pvData;}

    void* getUserData()
    {return m_pvData;}

	void setNoteEstabComm(NoteEstabComm* pEstabComm)
    {m_pEstabComm = pEstabComm;}

	void setNoteSendRecv(NoteSendRecv* pSendRecv)
    {m_pSendRecv = pSendRecv;}

    void setNoteEventReport(NoteEventReport* pEventReport)
    {m_pEventReport = pEventReport;}

    void setNoteAlarmReport(NoteAlarmReport* pAlarmReport)
    {m_pAlarmReport = pAlarmReport;}

    void setNoteTerminalMsg(NoteTerminalMsg* pTerminalMsg)
    {m_pTerminalMsg = pTerminalMsg;}

    void setNoteS9Error(NoteS9Error* pS9Error)
    {m_pS9Error = pS9Error;}

    void setNoteUpdateUI(NoteUpdateUI* pUpdateUI)
    {m_pUpdateUI = pUpdateUI;}

    NoteUpdateUI* getNoteUpdateUI()
    {return m_pUpdateUI;}
        
private:
    smError isSendAllowed(const ASMsg::Hdr& hdr);
	bool isS1F14Received(CSECSMsg* pRecvMsg);
	bool isS1F14Received(ASMsg& recvMsg);
    
    bool processS1F13(CDataItem& di);
    bool processS1F14(CDataItem& di);
            
    smError getSendMsgBuffer(SECS_BYTE** ppMsgBuffer, 
        uint32* puiMsgBufferSize, uint32 uiNeededSize = 0);

	void terminateAllWaitingSends();

    smError sendMsgAndWait(CSECSMsg& secsMsgSend, 
        CSECSMsg** ppsecsMsgRecv, BOOL* pbIsSent, uint32* puiTicket);

	bool returnMsgBufferBack(uint32 uiTicket);
	bool returnMsgBufferBack(char* pMsgBuffer, uint32 uiMsgBufferSize);

    dmRetCode dispatchSecondary(CSECSMsg& msg);
    
	void logSendReceiveMsg(const ASMsg::Hdr& hdr, bool bIsReceived,
		bool bIsSync, const char* pszDescription = NULL);
	void logSendReceiveMsg(CSECSMsg secsMsg, bool bIsReceived,
		bool bIsSync, const char* pszDescription = NULL);

    void logMsgError(const ASMsg::Hdr& hdr, const char* pszDescription);
    
	static int msgProcess(void* pvParam, Event* pEvent = NULL);
    static void validityCheck(HostDrvMgr* pMgr, char* pBuf, 
        uint32 uiBufferSize);


    HSMSParam m_idp;
	HostCfgItem* m_pCfg;
    SysCfgItem* m_pSysCfg;

    bool m_bRun;
    bool m_bQuit;
	CHSMSDevice* m_pDrv;
	char m_szDesc[MAX_EQUIP_DESC];
    char m_szMDLN[7];
    char m_szSOFTREV[7];

	Mutex m_mutexTicket;
    Mutex m_mutSenderLocker;
    
    MapTicket m_mapTicket;
    MapPFunc m_mapPFunc;
    Mutex m_mutexPFunc;
    Logger* m_pLog;
    ThreadMgr* m_pThreadMgr;

	bool m_bIsConnEstab;
	int m_iHandle;

    void* m_pvData;

	NoteEstabComm* m_pEstabComm;
	NoteSendRecv* m_pSendRecv;
    NoteEventReport* m_pEventReport;
    NoteAlarmReport* m_pAlarmReport;
    NoteTerminalMsg* m_pTerminalMsg;
    NoteS9Error* m_pS9Error;
    NoteUpdateUI* m_pUpdateUI;
};

#endif // #ifndef HostDrvMgr_h_included
