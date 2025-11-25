// HostCfg.cpp: implementation of the CHostCfg class.
//
//////////////////////////////////////////////////////////////////////

#include <iostream.h>

#include "stdafx.h"
#include "HostCfg.h"

#include "gemErrors.h"

#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/parserInternals.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/*
CHostCfg::CHostCfg()
{
}
*/

CHostCfg::CHostCfg(const std::string& strConfigFileName)
{
    m_strConfigFileName = strConfigFileName;
    ParseSysConfigFile();    
}


CHostCfg::~CHostCfg()
{
    CSMLMap::iterator iterSML;
    for(iterSML = m_SMLMap.begin(); 
        iterSML != m_SMLMap.end(); 
        iterSML++)
    {
        SMLMessage* pSML = (*iterSML).second;
        delete pSML;
    }
}


///////////////////////////////////////////////////////////////////////////////
//  void CHostCfg::ParseSysConfigFile()
//
//  Description:        Parser main function, which determines the appropriate 
//                      structures in configuration file and add an appropriate
//                      object to database
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Function can throw a number of exceptions if parsing 
//                      error is detected
//
//                      The following object definitions are determined 
//                      by parser:
//
//                      EC - Equipment Constant
//                      SV - Status Variable
//                      DV - Data Variable
//                      CE - Collection Event
//                      AL - Alarm
//
//                      For additional information about each type of these 
//                      objects see the SEMI E30.
// 
///////////////////////////////////////////////////////////////////////////////
void CHostCfg::ParseSysConfigFile()
{
    LIBXML_TEST_VERSION
        
    xmlDocPtr doc;
    xmlNodePtr cur;
    
    xmlLineNumbersDefault(1);
    doc = xmlParseFile(m_strConfigFileName.c_str());
    if (doc == NULL ) 
    {
        fprintf(stderr,"document is not parsed successfully. \n");
        throw GemConfError::parse_error();
    }
    xmlValidCtxt cvp;
    
    cvp.userData = (void *) NULL;
    cvp.error    = (xmlValidityErrorFunc) NULL;
    cvp.warning  = (xmlValidityWarningFunc) NULL;
    if (!xmlValidateDocument(&cvp, doc))
    {
        fprintf(stderr,"document not parsed successfully. \n");
        throw GemConfError::parse_error();
    }

    cur = xmlDocGetRootElement(doc);
    
    if (cur == NULL) 
    {
        fprintf(stderr,"empty document\n");
        xmlFreeDoc(doc);
        throw GemConfError::empty_document();
    }
    
    if (xmlStrcmp(cur->name, (const xmlChar *) "SMLMSG")) 
    {
        fprintf(stderr,"document of the wrong type, "\
                       "root node != SMLMSG\n");
        xmlFreeDoc(doc);
        throw GemConfError::wrong_document();
    }
    
    SMLMessage* pData = new SMLMessage;

    cur = cur->xmlChildrenNode;
    while (cur != NULL) 
    {
        //Find Message objects, parse them and store in database
        if ((!xmlStrcmp(cur->name, (const xmlChar *)"Message"))) 
        {
            //expecting Type attribute
            pData->strType = (char *)xmlGetProp(cur, (const xmlChar *)"Type");
            
            cur = cur->xmlChildrenNode;
            xmlNodePtr Message;
            Message = cur;
            while (Message != NULL)
            {
                if ((!xmlStrcmp(Message->name, (const xmlChar *)"Param"))) 
                {
                    //expecting attributes of EC
                    pData->strDescription = (char*)xmlGetProp(Message, 
                                                (const xmlChar *)"Description");
                    pData->strReplyFlag   = (char*)xmlGetProp(Message, 
                                                (const xmlChar *)"ReplyFlag");
                    pData->strNotation    = (char*)xmlGetProp(Message, 
                                                (const xmlChar *)"Notation");
                    pData->strText        = (char*)xmlGetProp(Message, 
                                                (const xmlChar *)"Text");
                
                    InsertToMap(pData);  
                }
                Message = Message->next;
            }
            cur = cur->parent;
        }

        cur = cur->next;
    }
    xmlFreeDoc(doc);
    delete pData;

    fprintf(stdout,"Configuration data read done!\n");
}


///////////////////////////////////////////////////////////////////////////////
//  void CHostCfg::WriteToMap(SMLMessage* pData)
//
//  Description:        Inserts a Message information into the map.
//
//  Arguments:  IN      SMLMessage* pData - 
//                      A pointer to structure represents a message.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
// 
///////////////////////////////////////////////////////////////////////////////
void CHostCfg::InsertToMap(SMLMessage* pData)
{
    SMLMessage* pMsgData = new SMLMessage;
    pMsgData->strDescription = pData->strDescription;
    pMsgData->strNotation = pData->strNotation;
    pMsgData->strReplyFlag = pData->strReplyFlag;
    pMsgData->strText = pData->strText;
    pMsgData->strType = pData->strType;

    std::string strMsgType = pMsgData->strType;

    MSGID msgID = GetSMLId(strMsgType);

    CSMLPair pairSML(msgID, pMsgData);
    std::pair<CSMLMap::iterator, bool> p1 = m_SMLMap.insert(pairSML);
    if (!p1.second)
    {
        char* aaa = "Pair is not inserted";  // << endl;
    }
}


///////////////////////////////////////////////////////////////////////////////
//  CSMLMap* CHostCfg::GetSMLMap()
//
//  Description:        Get pointer to the map from Message ID to SMLMessage 
//                      structure with SML message data.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       CSMLMap*: The pointer to the map from Message ID to SMLMessage
//                      structure with SML message data.
//
//  Comments:           Message ID is determined by the SECS message Stream 
//                      and Function values.
//
///////////////////////////////////////////////////////////////////////////////
CSMLMap* CHostCfg::GetSMLMap()
{
    return &m_SMLMap;
}


//////////////////////////////////////////////////////////////////////////////
//  SMLID CHostCfg::GetSMLId(str strMsgType)
//
//  Description:        Get Message ID by its Type (SnFm line).
//
//  Arguments:  IN      str strMsgType -
//                      The (SECS or SML) Message Type, which is formed out of 
//                      message Stream and Function numbers and has the 
//                      SnFm-type presentation.
//
//              OUT     N/A
//
//  Return Value:       SMLID: The (SECS or SML) message ID.
//
//  Comments:           Message ID is determined by the SECS message Stream 
//                      and Function values.
//
///////////////////////////////////////////////////////////////////////////////
MSGID CHostCfg::GetSMLId(std::string strMsgType) const 
{
    MSGID msgID = 0;
    unsigned int Stream = 0; 
    unsigned int Function = 0;
    const char* pSF = strMsgType.c_str();
    sscanf(pSF, "S%dF%d", &Stream, &Function);

    char szKey[8];
    sprintf(szKey, "%03d%03d", Stream, Function);
    msgID = atoi(szKey);
    return msgID;
}

///////////////////////////////////////////////////////////////////////////////
//  str CHostCfg::GetSMLbyID(SMLID nMsgId)
//
//  Description:        Get SML Message text by the message ID.
//
//  Arguments:  IN      SMLID nMsgId -
//                      The (SECS or SML) Message ID.
//
//              OUT     N/A
//
//  Return Value:       str: The SML message text, corresponding to its ID.
//
//  Comments:           Message ID is determined by the SECS message Stream 
//                      and Function values.
//
///////////////////////////////////////////////////////////////////////////////
std::string CHostCfg::GetSMLbyID(MSGID nMsgId)
{
    CSMLMap::iterator Iterator;
    
    Iterator = m_SMLMap.find(nMsgId);
    if(Iterator == m_SMLMap.end())
    {
        ;//throw GemDBError::variable_not_defined();
    }
    
    SMLMessage* pSMLMsg = (*Iterator).second;
    std::string text = pSMLMsg->strText;

    return text;
}

///////////////////////////////////////////////////////////////////////////////
//  str CHostCfg::GetSMLbyID(SMLID nMsgId)
//
//  Description:        Get SML Message Description by the message ID.
//
//  Arguments:  IN      SMLID nMsgId -
//                      The (SECS or SML) Message ID.
//
//              OUT     N/A
//
//  Return Value:       str: The SML message Description, corresponding to its ID.
//
//  Comments:           Message ID is determined by the SECS message Stream 
//                      and Function values.
//
///////////////////////////////////////////////////////////////////////////////
std::string CHostCfg::GetSMLDescriptionbyID(MSGID nMsgId)
{
    CSMLMap::iterator Iterator;
    
    Iterator = m_SMLMap.find(nMsgId);
    if(Iterator == m_SMLMap.end())
    {
        ;//throw GemDBError::variable_not_defined();
    }
    
    SMLMessage* pSMLMsg = (*Iterator).second;
    std::string text = pSMLMsg->strDescription;

    return text;
}

