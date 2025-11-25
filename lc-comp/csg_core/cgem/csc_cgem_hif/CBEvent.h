#ifndef CBEvent_h_included
#define CBEvent_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CBEvent.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/3/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    callback events.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/3/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "secsapi.h"
#include <string>

enum CBEventType
{
    CBEV_NOTYPE,
    CBEV_CONNECT,
    CBEV_DISCONNECT,
    CBEV_AL,
    CBEV_TR,
    CBEV_CE,
    CBEV_TERM_TEXT,
};

class CBEvent
{
public:

    virtual ~CBEvent()
    {
    }

    CBEventType getType() const
    {
        return m_Type;
    }

protected:
    CBEvent(CBEventType nType = CBEV_NOTYPE)
        : m_Type(nType)
    {
    }
    
    CBEventType m_Type;
};

class CBEventConnect : public CBEvent
{
public:
    CBEventConnect()
        : CBEvent(CBEV_CONNECT)
    {
    }
};

class CBEventDisconnect : public CBEvent
{
public:
    CBEventDisconnect()
        : CBEvent(CBEV_DISCONNECT)
    {
    }
};

class CBEventAL : public CBEvent
{
public:
    CBEventAL(SECS_B ALCD, SECS_U4 ALID, const std::string& ALTX)
        : CBEvent(CBEV_AL)
        , m_ALCD(ALCD)
        , m_ALID(ALID)
        , m_ALTX(ALTX)
    {
    }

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

private:

    SECS_B m_ALCD;
    SECS_U4 m_ALID;
    std::string m_ALTX;
};

class CBEventTR : public CBEvent
{
public:
    CBEventTR(SECS_U4 TRID, SECS_U4 SMPLN, const std::string& STIME,
        const CDataItem& SVVals)
        : CBEvent(CBEV_TR)
        , m_TRID(TRID)
        , m_SMPLN(SMPLN)
        , m_STIME(STIME)
        , m_SVVals(SVVals)
    {
    }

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

private:

    SECS_U4 m_TRID;
    SECS_U4 m_SMPLN;
    std::string m_STIME;
    CDataItem m_SVVals;
};

class CBEventCE : public CBEvent
{
public:
    CBEventCE(bool bAnnonated, SECS_U4 CEID, const CDataItem& RPVals)
        : CBEvent(CBEV_CE)
        , m_bAnnotated(bAnnonated)
        , m_CEID(CEID)
        , m_RPVals(RPVals)
    {
    }

    bool isAnnotated() const
    {
        return m_bAnnotated;
    }

    SECS_U4 getCEID() const
    {
        return m_CEID;
    }

    const CDataItem& getRPVals() const
    {
        return m_RPVals;
    }

private:

    bool m_bAnnotated;
    SECS_U4 m_CEID;
    CDataItem m_RPVals;
};

class CBEventTermText : public CBEvent
{
public:
    CBEventTermText(SECS_B TID, const std::string& sTEXT)
        : CBEvent(CBEV_TERM_TEXT)
        , m_TID(TID)
        , m_sTEXT(sTEXT)
    {
    }

    SECS_B getTID() const
    {
        return m_TID;
    }

    const std::string& getTEXT() const
    {
        return m_sTEXT;
    }

private:
    
    SECS_B m_TID;
    std::string m_sTEXT;
};

#endif // #ifndef CBEvent_h_included
