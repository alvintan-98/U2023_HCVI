#ifndef TSEMApi_h_included
#define TSEMApi_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       TSEMApi.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        29/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TSEM API.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           29/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipAPIMsg.h"

namespace cgem
{

const int MAX_TSEM_STR = 80;



class TSEMApi : public EquipAPIMsg
{
public:

    /**
    * Constructor.
    */
    TSEMApi(void);
    
    /**
    * Destructor.
    */
    ~TSEMApi(void);

    /**
    * Requests the time from host.
    *
    * @throws   CGEMErr exception.
    */
    eSMStat requestTimeFromHost(std::string& sHostDateTime) throw (CGEMErr);

    /**
    * Sends terminal text message to the host.
    *
    * @param    pszMsg pointer to zero terminated string, represents
    *           the terminal text message, needed to be sent to the host.
    *
    * @param    TID an unsigned char, represents the number of TERMINAL
    *           on which the message should be sent.
    *
    * @param    
    *
    * @return    
    *
    * @throws   CGEMErr exception.
    */
    eSMStat sendTerminalTextMsg(const char* pszMsg, SECS_B TID, 
        SECS_B& ACKC10) throw (CGEMErr);

    /**
    * Sends terminal text message acknowledge to the host.
    *
    * @param    pszMsg pointer to zero terminated string, represents
    *           the terminal text message, needed to be sent to the host.
    *
    * @return   
    *
    * @throws   CGEMErr exception.
    */
    eSMStat sendTerminalTextMsgAck() throw (CGEMErr);

    /**
    * Uploads a Process Program to the host.
    *
    * @param    pszPPID pointer to zero terminated string, represents
    *           the Process Program id, that should be uploaded to the host.
    *
    * @return   
    *
    * @throws   CGEMErr exception.
    */
    eSMStat uploadPPToHost(const char* pszPPID, 
        SECS_B& ACKC7) throw (CGEMErr);

    /**
    * Downloads a Process Program from the host.
    *
    * @param    pszPPID pointer to zero terminated string, represents
    *           the Process Program id, that should be uploaded to the host.
    *
    * @return   
    *
    * @throws   CGEMErr exception.
    */
    eSMStat downloadPPFromHost(const char* pszPPID,
        bool& bWriteStatus) throw (CGEMErr);

    /**
    * Sets the GemPPChangeName, GemPPChangeStatus variables according
    * to performed operation and signal GemPPChangeEvent event 
    * to the host.
    * 
    * @param    pszPPID pointer to zero terminated string, represents
    *           the "modified" pszPPID
    *
    * @param    ppOper code of performed operation
    *
    * @throws   CGEMErr exception.
    */
    void setPPOperationStatus(const char* pszPPID, 
        ePPOperation ppOper) throw (CGEMErr);

    virtual void getPPList(std::list<std::string>& lstPP);

    virtual void getDSList(std::list<std::string>& lstDS);

    virtual bool writePPData(const char* pszPPID, const unsigned char* pBody, 
       unsigned int uiSize);

    virtual bool deletePP(const char* pszPPID);
   
    eSMStat setDSSend(const char* pszDataSetName, 
        SECS_B& ACKC13) throw (CGEMErr);

    eSMStat resetDS() throw (CGEMErr);

    eSMStat downloadDSFromHost(const char* pszDataSetName,
        unsigned int uiHandle = 0) throw (CGEMErr);

    virtual void onDSReset();

    virtual SECS_B onDSSend(const char* pszDSName) throw (CGEMErr);

    virtual SECS_B onDSOpen(SECS_U4 uiHandle, const char* pszDSName,
        SECS_U4 uiCkPnt) throw (CGEMErr);

    virtual SECS_B onDSRead(SECS_U4 uiHandle, SECS_U4 uiReadLn,
        SECS_U4& uiCkPnt, SECS_B* pBuf, SECS_U4& uiBufLen) throw (CGEMErr);

    virtual SECS_B onDSClose(SECS_U4 uiHandle) throw (CGEMErr);

    virtual bool deleteDS(const char* pszDSName);


    const char* getTerminalTextMessage()
    {
        return m_sTerminalText.c_str();
    }

    bool isTerminalTextReceived()
    {
        return m_bTerminalTextReceived;
    }

    virtual void terminalTextRecognized()
    {
        m_bTerminalTextReceived = false;
        m_sTerminalText.erase();
    }

    virtual void mapPPtoFile(const char* pszPPID, std::string& sFileName);
    virtual void mapDStoFile(const char* DSName, std::string& sFileName);

protected:

    void initARAMS() throw (CGEMErr);
    
    virtual SECS_B onCommAck()
    {
        return 0;
    }

    virtual SECS_B onOnlineAck();
    
    virtual SECS_B onOfflineAck();

    virtual SECS_B onTIAC(const char* pszDateTime, SECS_COUNT nFormat);

    virtual SECS_B onPPGNT(const char* pszPPID, SECS_U8 uiLength);

    virtual SECS_B onHostPPSend(const char* pszPPID, 
        const unsigned char* pBody, size_t nSize);

    virtual bool getPPData(const char* pszPPID, unsigned char* pBody, 
        unsigned int uiSize);

    virtual long getPPSize(const char* pszPPID);

#ifdef WIN32
    void addFoundFiletoList(WIN32_FIND_DATA& FileData, 
        std::list<std::string>& lstPP);
#endif

    void getDirContent(const char* pszDirName, 
        std::list<std::string>& lstContent);

    eSMStat openDS(const char* pszDataSetName, SECS_U4 uiHandle,
        SECS_U4 uiChkPoint, SECS_B& ACKC13, SECS_U4& uiRType,
        SECS_U4& uiRecLen) throw (CGEMErr);

    eSMStat readDS(SECS_U4 uiHandle, SECS_U4 uiReadLn, 
        SECS_B& ACKC13, SECS_U4& uiChkPoint, 
        SECS_B* pBuffer, SECS_U4& uiBufLen)
        throw (CGEMErr);

    eSMStat closeDS(SECS_U4 uiHandle, SECS_B& ACKC13) throw (CGEMErr);

    static void* thDownloadDSFromHost(void* pvParam);

    virtual bool validatePP(const char* pszPPID, const unsigned char* pBody, 
        unsigned int uiSize) = 0;

       
    amcl::mt::Mutex m_mutResetDS;
    amcl::mt::Thread* m_thDownloadDS;

    bool m_bResetDS;

    std::string m_sPPExecName;
    std::string m_sPPExecVersion;
    std::string m_sDSName;

    bool m_bTerminalTextReceived;
    std::string m_sTerminalText;

    MapDataSet m_mapDS;
};

class TSEMTestSites
{
public:
	TSEMTestSites(const std::list<unsigned int>& lstSites);
	virtual ~TSEMTestSites();
    
    void setOnce(const std::list<unsigned int>& lstSites);
    bool set(const std::list<unsigned int>& lstSites, bool bEnable);
    void get(std::list<unsigned int>& lstSites);

private:
    void assignDefault();

    std::map<unsigned int, bool> m_mapDefault;
    std::list<unsigned int> m_lstDefault;
    std::list<unsigned int> m_lstSingle;
    bool m_bSingle;
};

}; //namespace cgem

#endif // #ifndef TSEMApi_h_included
