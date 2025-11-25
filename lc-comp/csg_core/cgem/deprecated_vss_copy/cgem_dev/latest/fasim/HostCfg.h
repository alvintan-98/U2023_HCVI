//*****************************************************************************
//
//  Revision Information:
//
//  ---------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          28.12.04 12:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The function std::string GetSMLDescriptionbyID(MSGID nMsgId) 
//                  is added
//  ---------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.02.04 17:17 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      HostCfg.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/02/04
//
//  Author:         Victor Dallakyan
//
//  Description:    CFASim configuration file parser class declaration.
//                  The parser is based on free libxml library
//
//-----------------------------------------------------------------------------

#if !defined(AFX_HOSTCFG_H__8203CA90_87AD_4330_BC6E_F46FF70F26A0__INCLUDED_)
#define AFX_HOSTCFG_H__8203CA90_87AD_4330_BC6E_F46FF70F26A0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// HostCfg.h: interface for the CHostCfg class.
//
//////////////////////////////////////////////////////////////////////

#pragma warning(disable:4786)

#include <map>
#include <list>

#include <string>

//GEM variable string data structure
/*
<!DOCTYPE SMLMSG [
    <!ELEMENT SMLMSG (Message)*>
    
    <!ELEMENT Message (Param)>
    <!ATTLIST Message 
        Type          ID #REQUIRED
    >
    <!ELEMENT Param   (#PCDATA)>
    <!ATTLIST Param 
        Description	 	CDATA #REQUIRED
    	ReplyFlag	 	(yes|no) "no"
    	Notation		(SML|BINARY) "SML"
    	Text			CDATA #REQUIRED
    >
*/

/** 
* structure, which contains SML message properties in configuration xml-file.
* This xml-file holds SML messages which used for sending reply messages to 
* Equipment.
*/
struct SMLMessage
{
    std::string strType; 
    std::string strDescription;
    std::string strReplyFlag;
    std::string strNotation;
    std::string strText;
};

//declaration
typedef unsigned int                                        MSGID;
typedef std::map<MSGID, SMLMessage*, std::less<MSGID> >     CSMLMap;
typedef std::pair<MSGID, SMLMessage*>                       CSMLPair;

typedef std::list<std::string>                              LIST_SML;


class CHostCfg  
{
private:
    CSMLMap         m_SMLMap;
    std::string             m_strConfigFileName;

public:
/**
* CHostCfg object constructor which is used to process received SECS message.
*
* @param strConfigFileName XML type file name for SECS messages in SML notation.
*
*/
    CHostCfg(const std::string& strConfigFileName);

/**
* CHostCfg object destructor.
*/
	virtual ~CHostCfg();

private:
    void ParseSysConfigFile();
    void InsertToMap(SMLMessage* pData);

public:
/**
* Get pointer to the map from Message ID to SMLMessage structure 
* with SML message data.
*
* @return The pointer to the map from Message ID to SMLMessage structure.
*/
    CSMLMap* GetSMLMap();
    
/**
* Get Message ID by its Type (SnFm line).
*
* @param strMsgType The (SECS or SML) Message Type, which is formed out of 
* message Stream and Function numbers and has the SnFm-type presentation.
*
* @return The (SECS or SML) message ID.
*/
    MSGID GetSMLId(std::string strMsgType) const;

/**
* Get SML Message text by the message ID.
*
* @param nMsgId The (SECS or SML) Message ID.
*
* @return The SML message text, corresponding to its ID.
*/
    std::string   GetSMLbyID(MSGID nMsgId);

/**
* Get SML Message Description by the message ID.
*
* @param nMsgId The (SECS or SML) Message ID.
*
* @return The SML message Description, corresponding to its ID.
*/
    std::string GetSMLDescriptionbyID(MSGID nMsgId);
};

#endif // !defined(AFX_HOSTCFG_H__8203CA90_87AD_4330_BC6E_F46FF70F26A0__INCLUDED_)
