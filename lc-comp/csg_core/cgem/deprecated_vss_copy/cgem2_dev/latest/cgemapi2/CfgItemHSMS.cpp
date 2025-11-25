//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemHSMS.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file  
//                  DEVICE section parser (HSMS driver configuration).
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           13/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "CfgItemHSMS.h"

const char szITEM_DEVICE_PRM[]      = "prm";
const char szPROP_DEVICE_ID[]       = "DeviceID";
const char szPROP_NET_PORT[]        = "NetPort";
const char szPROP_MSGBUF_SIZE[]     = "MsgBufferSize";
const char szPROP_MSGBUF_COUNT[]    = "MsgBuffersCount";
const char szPROP_SPOOL_COUNT[]     = "MaxSpooledCount";
const char szPROP_T3[]              = "T3";
const char szPROP_T7[]              = "T7";

using namespace cgem;

CfgItemHSMS::CfgItemHSMS(const xmlNodePtr& XMLNode) 
throw (CGEMErr)
{
    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)szITEM_DEVICE_PRM))) 
        {
            parseXMLNode(cur);
        }
        cur = cur->next;
    }
}

CfgItemHSMS::~CfgItemHSMS()
{
}

void CfgItemHSMS::parseXMLNode(xmlNodePtr& XMLNode) throw (CGEMErr)
{
    char* pszData = NULL; 
    char* pszStop = NULL; 

    /**
    * ATTENTION:    the code below assumes, that the configuration
    *               data, stored in the XML file uses lower 128 
    *               characters of ASCII, therefore it is compatible
    *               with UTF-8 and it is safe to to convert from 
    *               xmlChar* (unsigned char*) to char*. Conversion from
    *               char* to unsigned char* seems to be always safe.
    */
    
    /**
    * DeviceID value.
    */

    //get
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_DEVICE_ID);
    long lDevID = strtol(pszData, &pszStop, 10);

    //validate
    if (*pszStop != '\0' || lDevID  < 0 || lDevID > 32767)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s, %s", 
            szPROP_DEVICE_ID, pszData, 
            "Expecting a number in [0,32767] range!");

        xmlFree(pszData);
        throw CGEMErr(sErrDesc);
    } 

    //store
    m_nId = (short)lDevID;

    xmlFree(pszData);

    /**
    * NetPort value.
    */

    //get
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_NET_PORT);
    long lNetPort = strtol(pszData, &pszStop, 10);

    //validate
    if (*pszStop != '\0' || lNetPort  < 0 || lNetPort > 65535)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_NET_PORT, pszData, 
            "Expecting a number in [0,65535] range!");

        xmlFree(pszData);
        throw CGEMErr(sErrDesc);
    }

    //store
    m_unNetPort = (unsigned short)lNetPort;

    xmlFree(pszData);

    /**
    * MsgBufferSize value.
    */

    //get
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_MSGBUF_SIZE);
    unsigned long ulBufSize = strtoul(pszData, &pszStop, 10);

    //validate
    if (*pszStop != '\0' || ulBufSize > 8388607)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_MSGBUF_SIZE, pszData, 
            "Expecting a number in [0,8388607] range!");

        xmlFree(pszData);
        throw CGEMErr(sErrDesc);
    }
    
    //store
    m_ulBufSize = ulBufSize;

    xmlFree(pszData);

    /**
    * MsgBuffersCount value.
    */

    //get
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_MSGBUF_COUNT);
    unsigned long ulBufCount = strtoul(pszData, &pszStop, 10);

    //validate
    if (*pszStop != '\0' || ulBufCount > 1024)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_MSGBUF_COUNT, pszData, 
            "Expecting a number in [0,1024] range!");

        xmlFree(pszData);
        throw CGEMErr(sErrDesc);
    }

    //store
    m_ulBufCount = ulBufCount;
    
    xmlFree(pszData);

    /**
    * MaxSpooledCount value.
    */

    //get
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_SPOOL_COUNT);
    unsigned long ulMaxSpooledCount = strtoul(pszData, &pszStop, 10);

    //validate
    if (*pszStop != '\0' || ulMaxSpooledCount > 1024)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_SPOOL_COUNT, pszData, 
            "Expecting a number in [0,1024] range!");

        xmlFree(pszData);
        throw CGEMErr(sErrDesc);
    }

    //store
    m_ulMaxSpooledCount = ulMaxSpooledCount;

    xmlFree(pszData);

    /**
    * T3 value.
    */

    //get
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_T3);
    
    unsigned long ulT3 = strtoul(pszData, &pszStop, 10);

    //validate
    if (*pszStop != '\0' || ulT3 < 1 || ulT3 > 120)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_T3, pszData, 
            "Expecting a number in [1,120] range!");

        xmlFree(pszData);
        throw CGEMErr(sErrDesc);
    }

    //store
    m_ulT3 = ulT3;
    
    xmlFree(pszData);

    /**
    * T7 value.
    */

    //get
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_T7);

    unsigned long ulT7 = strtoul(pszData, &pszStop, 10);

    //validate
    if (*pszStop != '\0' || ulT7 < 1 || ulT7 > 240)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_T7, pszData, 
            "Expecting a number in [1,240] range!");

        xmlFree(pszData);
        throw CGEMErr(sErrDesc);
    }

    //store
    m_ulT7 = ulT7;

    xmlFree(pszData);
}
