#ifndef MsgSECS2Def_h_included
#define MsgSECS2Def_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       MsgSECS2Def.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/2/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    SECS2 messages definitions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/2/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MsgSECS2.h"
#include "secsapi.h"
#include <string>

namespace amcl
{
namespace sock
{
namespace hsms
{

class HostRecvS1F1 : public MsgSECS2Recv
{
public:
    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen);
    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen, 
        size_t& nMsgLen) const;
};

class HostRecvS1F13 : public MsgSECS2Recv
{
public:
    HostRecvS1F13()
        : m_MDLN("N/A")
        , m_SOFTREV("N/A")
        , m_COMMACK(1)
    {
    }
    
    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen);
    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen, 
        size_t& nMsgLen) const;

    const std::string& getMDLN() const
    {
        return m_MDLN;
    }

    const std::string& getSOFTREV() const
    {
        return m_SOFTREV;
    }

    void setCommAck(SECS_B val)
    {
        m_COMMACK = val;
    }

private:
    std::string m_MDLN;
    std::string m_SOFTREV;

    SECS_B      m_COMMACK;
};

class HostRecvS2F17 : public MsgSECS2Recv
{
public:
    HostRecvS2F17()
        : m_b16ByteFormat(true)
    {

    }
    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen);
    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen, 
        size_t& nMsgLen) const;

    void set16ByteFormat(bool b16ByteFormat)
    {
        m_b16ByteFormat = b16ByteFormat;
    }

private:
    
    bool m_b16ByteFormat;
};

class HostRecvS5F1 : public MsgSECS2Recv
{
public:
    HostRecvS5F1()
        : m_ALCD(0)
        , m_ALID(0)
        , m_ACKC5(1)
    {
    }

    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen);
    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen, 
        size_t& nMsgLen) const;

    SECS_B getALCD() const
    {
        return m_ALCD;
    }

    SECS_U4 getALID() const
    {
        return m_ALID;
    }

    const std::string& getALTX() const
    {
        return m_ALTX;
    }

    void setACKC5(SECS_B val)
    {
        m_ACKC5 = val;
    }

private:
    SECS_B      m_ALCD;
    SECS_U4     m_ALID;
    std::string m_ALTX;

    SECS_B      m_ACKC5;
};

class HostRecvS6F1 : public MsgSECS2Recv
{
public:
    HostRecvS6F1()
        : m_TRID(0)
        , m_SMPLN(0)
        , m_ACKC6(1)
    {
    }

    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen);
    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen, 
        size_t& nMsgLen) const;

    SECS_U4 getTRID() const
    {
        return m_TRID;
    }

    SECS_U4 getSMPLN() const
    {
        return m_SMPLN;
    }

    const std::string& getSTIME() const
    {
        return m_STIME;
    }

    const CDataItem& getSVVals() const
    {
        return m_SVVals;
    }

    void setACKC6(SECS_B val)
    {
        m_ACKC6 = val;
    }

private:
    SECS_U4 m_TRID;
    SECS_U4 m_SMPLN;
    std::string m_STIME;
    CDataItem m_SVVals;

    SECS_B  m_ACKC6;
};

class HostRecvS6F11 : public MsgSECS2Recv
{
public:
    HostRecvS6F11()
        : m_CEID(0)
        , m_ACKC6(1)
    {
    }

    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen);
    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen, 
        size_t& nMsgLen) const;

    SECS_U4 getCEID() const
    {
        return m_CEID;
    }

    const CDataItem& getRPVals() const
    {
        return m_RPVals;
    }

    void setACKC6(SECS_B val)
    {
        m_ACKC6 = val;
    }

private:
    SECS_U4 m_CEID;
    CDataItem m_RPVals;
    
    SECS_B  m_ACKC6;
};

class HostRecvS7F3 : public MsgSECS2Recv
{
public:
    HostRecvS7F3()
        : m_ACKC7(1)
    {
    }

    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen);
    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen, 
        size_t& nMsgLen) const;

    const std::string& getPPID() const
    {
        return m_PPID;
    }

    const std::string& getPPBODY() const
    {
        return m_PPBODY;
    }

    void setACKC7(SECS_B val)
    {
        m_ACKC7 = val;
    }

private:
    std::string m_PPID;
    std::string m_PPBODY;

    SECS_B  m_ACKC7;
};

class HostRecvS7F5 : public MsgSECS2Recv
{
public:
    HostRecvS7F5()
        : m_bSuccess(false)
    {
    }

    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen);
    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen, 
        size_t& nMsgLen) const;

    const std::string& getPPID() const
    {
        return m_PPID;
    }

    void setPPBODY(const std::string& PPBODY)
    {
        m_PPBODY = PPBODY;
    }

    void setSuccessStatus(bool bSuccess)
    {
        m_bSuccess = bSuccess;
    }

private:
    std::string m_PPID;
 
    std::string m_PPBODY;
    bool  m_bSuccess;
};

class HostRecvS10F1 : public MsgSECS2Recv
{
public:
    HostRecvS10F1()
        : m_TID(0)
        , m_TEXT("N/A")
        , m_ACKC10(2)
    {
    }

    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen);
    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen, 
        size_t& nMsgLen) const;

    SECS_B getTID() const
    {
        return m_TID;
    }

    const std::string& getTEXT() const
    {
        return m_TEXT;
    }

    void setACKC10(SECS_B val)
    {
        m_ACKC10 = val;
    }

private:
    SECS_B m_TID;
    std::string m_TEXT;

    SECS_B  m_ACKC10;
    //0 = Accepted for display
    //1 = Message will not be displayed
    //2 = Terminal not available
};

class HostSendS1F3 : public MsgSECS2Send
{
public:

    HostSendS1F3()
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setVID(const std::list<SECS_U4>& lstVID)
    {
        m_lstVID = lstVID;
    }

    const CDataItem& getVarVals() const
    {
        return m_diVals;
    }

private:

    std::list<SECS_U4> m_lstVID;
    CDataItem m_diVals;
};

class HostSendS1F13 : public MsgSECS2Send
{
public:
    HostSendS1F13()
        : m_COMMACK(1)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    const std::string& getMDLN() const
    {
        return m_MDLN;
    }
    
    const std::string& getSOFTREV() const
    {
        return m_SOFTREV;
    }

    SECS_B getCOMMACK() const
    {
        return m_COMMACK;
    }

private:
    std::string m_MDLN;
    std::string m_SOFTREV;
    SECS_B      m_COMMACK;
};

class HostSendS1F15 : public MsgSECS2Send
{
public:
    HostSendS1F15()
        : m_OFLACK(1)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    SECS_B getOFLACK() const
    {
        return m_OFLACK;
    }

private:
    SECS_B      m_OFLACK;
    // 0 = OFF-LINE Acknowledge
    // 1-63 Reserved
};

class HostSendS1F17 : public MsgSECS2Send
{
public:
    HostSendS1F17()
        : m_ONLACK(1)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    SECS_B getONLACK() const
    {
        return m_ONLACK;
    }

private:
    SECS_B      m_ONLACK;
    // 0 = ON-LINE Accepted
    // 1 = ON-LINE Not Allowed
    // 2 = Equipment Already ON-LINE
    // 3-63 Reserved
};

class HostSendS2F15 : public MsgSECS2Send
{
public:
    
    typedef struct 
    {
        SECS_U4 m_ECID;
        CDataItem* m_pECVAL;
    } ECVAL;

    HostSendS2F15()
        : m_EAC(1)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setValues(const std::list<ECVAL>& lstVals)
    {
        m_lstVals = lstVals;
    }

    SECS_B getEAC() const
    {
        return m_EAC;
    }

private:
    
    std::list<ECVAL> m_lstVals;
    
    SECS_B m_EAC;
    // 0 = Acknowledge
    // 1 = Denied. At least one constant does not exist
    // 2 = Denied. Busy
    // 3 = Denied. At least one constant out of range
    // >3 = Other equipment-specific error
    // 4-63 Reserved
};

class HostSendS2F17 : public MsgSECS2Send
{
public:
    HostSendS2F17()
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    const std::string& getTIME() const
    {
        return m_TIME;
    }

private:
    std::string m_TIME;
};

class HostSendS2F31 : public MsgSECS2Send
{
public:
    HostSendS2F31()
        : m_TIACK(1)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setTIME(const std::string& sTIME)
    {
        m_TIME = sTIME;
    }

    SECS_B getTIACK() const
    {
        return m_TIACK;
    }

private:
    SECS_B      m_TIACK;
    // 0 = OK
    // 1 = Error, not done
    // 2-63 Reserved
    
    std::string m_TIME;
};

class HostSendS2F33 : public MsgSECS2Send
{
public:
    HostSendS2F33()
        : m_DATAID(0)
        , m_DRACK(0)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setParams(SECS_U4 DATAID, const CDataItem* diParams)
    {
        m_DATAID = DATAID;

        if(diParams == NULL)
        {
            m_diParams.SetFirstValue(SEMI_L, NULL, 0);
        }
        else
        {
            m_diParams = *diParams;
        }
    }

    SECS_B getDRACK() const
    {
        return m_DRACK;
    }

private:
    SECS_U4 m_DATAID;
    CDataItem m_diParams;
    
    SECS_B  m_DRACK; 
    //0 = Accept
    //1 = Denied. Insufficient space
    //2 = Denied. Invalid format
    //3 = Denied. At least one RPTID already defined
    //4 = Denied. At least VID does not exist
    //>4 = Other errors
    //5-63 Reserved
};

class HostSendS2F35 : public MsgSECS2Send
{
public:
    HostSendS2F35()
        : m_DATAID(0)
        , m_LRACK(0)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setParams(SECS_U4 DATAID, const CDataItem* diParams)
    {
        m_DATAID = DATAID;

        if(diParams == NULL)
        {
            m_diParams.SetFirstValue(SEMI_L, NULL, 0);
        }
        else
        {
            m_diParams = *diParams;
        }
    }

    SECS_B getLRACK() const
    {
        return m_LRACK;
    }

private:
    SECS_U4 m_DATAID;
    CDataItem m_diParams;

    SECS_B  m_LRACK; 
    // 0 = Accepted
    // 1 = Denied. Insufficient space
    // 2 = Denied. Invalid format
    // 3 = Denied. At least one CEID link already defined
    // 4 = Denied. At least one CEID does not exist
    // 5 = Denied. At least one RPTID does not exist
    // >5 = Other errors
    // 6-63 Reserved
};

class HostSendS2F37 : public MsgSECS2Send
{
public:
    HostSendS2F37()
        : m_CEED(false)
        , m_ERACK(0)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setParams(SECS_BOOL CEED, const CDataItem* diParams)
    {
        m_CEED = CEED;

        if(diParams == NULL)
        {
            m_diParams.SetFirstValue(SEMI_L, NULL, 0);
        }
        else
        {
            m_diParams = *diParams;
        }
    }

    SECS_B getERACK() const
    {
        return m_ERACK;
    }

private:
    SECS_BOOL m_CEED;
    //FALSE = Disable
    //TRUE = Enable

    CDataItem m_diParams;

    SECS_B  m_ERACK; 
    // 0 = Accepted
    // 1 = Denied. At least one CEID does not exist
    // >1 = Other Errors
    // 2-63 Reserved
};

class HostSendS2F41 : public MsgSECS2Send
{
public:
    HostSendS2F41()
        : m_sRCMD("N/A")
        , m_HCACK(1)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setRCMD(const std::string& sRCMD)
    {
        m_sRCMD = sRCMD;
    }

    void setParamsIn(const CDataItem* params)
    {
        if(params == NULL)
        {
            m_diCmdParamsIn.SetFirstValue(SEMI_L, NULL, 0);
        }
        else
        {
            m_diCmdParamsIn = *params;
        }
    }

    SECS_B getHCACK() const
    {
        return m_HCACK;
    }

    const CDataItem& getParamsOut() const
    {
        return m_diCmdParamsOut;
    }

private:
    std::string m_sRCMD;
    CDataItem m_diCmdParamsIn;

    CDataItem m_diCmdParamsOut;
    SECS_B  m_HCACK; 
    //0 = Acknowledge, command has been performed
    //1 = Command does not exist
    //2 = Cannot perform now
    //3 = At least one parameter is invalid
    //4 = Acknowledge, command will be performed with 
    //    completion signaled later by an event
    //5 = Rejected, Already in Desired Condition
    //6 = No such object exists
    //7-63 Reserved

};

class HostSendS2F49 : public MsgSECS2Send
{
public:
    HostSendS2F49()
        : m_DATAID(0)
        , m_sObjSpec("")
        , m_sRCMD("N/A")
        , m_HCACK(1)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setDATAID(SECS_U4 DATAID)
    {
        m_DATAID = DATAID;
    }

    void setObjSpec(const std::string& sObjSpec)
    {
        m_sObjSpec = sObjSpec;
    }

    void setRCMD(const std::string& sRCMD)
    {
        m_sRCMD = sRCMD;
    }

    void setParamsIn(const CDataItem* params)
    {
        if(params == NULL)
        {
            m_diCmdParamsIn.SetFirstValue(SEMI_L, NULL, 0);
        }
        else
        {
            m_diCmdParamsIn = *params;
        }
    }

    SECS_B getHCACK() const
    {
        return m_HCACK;
    }

    const CDataItem& getParamsOut() const
    {
        return m_diCmdParamsOut;
    }

private:
    SECS_U4 m_DATAID;
    std::string m_sObjSpec;
    std::string m_sRCMD;
    CDataItem m_diCmdParamsIn;

    CDataItem m_diCmdParamsOut;
    SECS_B  m_HCACK; 
    //0 = Acknowledge, command has been performed
    //1 = Command does not exist
    //2 = Cannot perform now
    //3 = At least one parameter is invalid
    //4 = Acknowledge, command will be performed with 
    //    completion signaled later by an event
    //5 = Rejected, Already in Desired Condition
    //6 = No such object exists
    //7-63 Reserved
};

class HostSendS6F23 : public MsgSECS2Send
{
public:
    HostSendS6F23()
        : m_RSDC(1)
        , m_RSDA(2)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setRSDC(SECS_U1 val)
    {
        m_RSDC = val;
    }

    SECS_B getRSDA() const
    {
        return m_RSDA;
    }

private:
    SECS_U1 m_RSDC; //0 - transmit, 1 - purge

    SECS_B  m_RSDA; //0 = OK, 1 = Denied, busy try later
                    //2 = Denied, spooled data does not exist
                    //3-63 Reserved
};

class HostSendS7F3 : public MsgSECS2Send
{
public:
    HostSendS7F3()
        : m_ACKC7(1)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    bool setPPParams(const char* pszPPID, const char* pPPBody, 
        SECS_COUNT nBodySize) 
    {
        if(pszPPID == NULL || pPPBody == NULL || nBodySize <= 0)
        {
            return false;
        }

        m_PPID = pszPPID;
        m_PPBODY.assign(pPPBody, nBodySize);

        return true;
    }
   
    SECS_B getACKC7() const
    {
        return m_ACKC7;
    }

private:
    std::string m_PPID;
    std::string m_PPBODY;
    SECS_COUNT  m_BodySize;
  
    SECS_B      m_ACKC7;
};

class HostSendS7F5 : public MsgSECS2Send
{
public:
    HostSendS7F5()
        : m_bStat(false)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    bool setPPID(const char* pszPPID) 
    {
        if(pszPPID == NULL)
        {
            return false;
        }

        m_PPID = pszPPID;
        return true;
    }

    bool getStat() const
    {
        return m_bStat;
    }

    const std::string& getPPID() const
    {
        return m_PPID;
    }

    const std::string& getPPBODY() const
    {
        return m_PPBODY;
    }

private:
    std::string m_PPID;
    std::string m_PPBODY;

    bool        m_bStat;
};

class HostSendSxFy : public MsgSECS2Send
{
public:
    HostSendSxFy()
        : m_S(0)
        , m_F(0)
        , m_W(false)
    {
    }

    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen);

    void setDataIn(u_char S, u_char F, bool W, const CDataItem* pDI) 
    {
        m_S = S;
        m_F = F;
        m_W = W;
        m_pdiDataIn = pDI;
    }

    const CDataItem& getDataOut() const
    {
        return m_diDataOut;
    }

private:
    u_char m_S;
    u_char m_F;
    bool   m_W;
    const CDataItem* m_pdiDataIn;
    CDataItem m_diDataOut;
};

}; //namespace hsms
}; //namespace sock
}; //namespace amcl


#endif // #ifndef MsgSECS2Def_h_included
