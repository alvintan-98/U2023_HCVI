//-----------------------------------------------------------------------------
//
//  Workfile:       HostCfgItem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HostCfgItem class represents host application configuration
//                  data.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/4/2005
//  Author:         Armen Margaryan
//  Comment:        HostCfgItem now can read/write configuration data from a 
//                  from/to a configuration file.
//
//  Date:           12/12/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "HostCfgItem.h"

const char szITEM_ROOT[]            = "FAHCONF";
const char szITEM_HOST_DATA[]       = "HostData";
const char szPROP_DEVICE_ID[]       = "EqDeviceID";
const char szPROP_NET_ADDR[]        = "EqNetAddress";
const char szPROP_NET_PORT[]        = "EqNetPort";
const char szPROP_MSGBUF_SIZE[]     = "MsgBufferSize";
const char szPROP_MSGBUF_COUNT[]    = "MsgBuffersCount";
const char szPROP_T3[]              = "T3";
const char szPROP_T5[]              = "T5";
const char szPROP_T6[]              = "T6";
const char szPROP_CA[]              = "CA";

using namespace cgem;

HostCfgItem::HostCfgItem(const HostCfgParam& HostParam)
throw (CGEMErr)
{
    m_nId = strToDeviceID(HostParam.pszDeviceID);
    m_sId = HostParam.pszDeviceID;

    m_nNetPort = strToNetPort(HostParam.pszNetPort);
    m_sNetPort = HostParam.pszNetPort;

    m_sNetAddress = strToNetAddress(HostParam.pszNetAddress);

    m_ulBufSize = strToMsgBufSize(HostParam.pszMsgBufSize);
    m_sBufSize = HostParam.pszMsgBufSize;

    m_ulBufVectorSize = strToMsgBufCount(HostParam.pszMsgBufCount);
    m_sBufVectorSize = HostParam.pszMsgBufCount;

    m_ulT3 = strToT3(HostParam.pszT3);
    m_sT3 = HostParam.pszT3;

    m_ulT5 = strToT5(HostParam.pszT5);
    m_sT5 = HostParam.pszT5;

    m_ulT6 = strToT6(HostParam.pszT6);
    m_sT6 = HostParam.pszT6;

    m_ulCA = strToCA(HostParam.pszCA);
    m_sCA = HostParam.pszCA;

    //create description string
    format(m_sDescStr, "%s:%u:%u", getNetAddress(), getNetPort(), getId());
}


HostCfgItem::HostCfgItem(const xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    parseContent(XMLNode);
}

HostCfgItem::HostCfgItem(const char* pszConfigFile)
throw (CGEMErr)
{
    loadXML(pszConfigFile);
}

void HostCfgItem::saveAsXML(const char* pszXMLFileName) 
throw (CGEMErr)
{
        
    xmlDocPtr doc = createXML();
    
    //saving as file
    xmlKeepBlanksDefault(0);
    int iRet = xmlSaveFormatFile(pszXMLFileName, doc, 1); 

    if (iRet == -1)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: %s write error", pszXMLFileName);
        throw CGEMErr(sErrDesc);
    }
    
    xmlFreeDoc(doc);
}

void HostCfgItem::getXMLAsString(std::string& sXMLContent) 
throw (CGEMErr)
{
    xmlDocPtr doc = createXML();
    xmlKeepBlanksDefault(0);

    xmlChar *xmlbuff;
    int buffersize;

    xmlDocDumpFormatMemory(doc, &xmlbuff, &buffersize, 1);

    sXMLContent = (char *) xmlbuff;

    /*
    * Free associated memory.
    */
    xmlFree(xmlbuff);
    xmlFreeDoc(doc);
}

xmlDocPtr HostCfgItem::createXML() 
throw (CGEMErr)
{
    xmlDocPtr doc = xmlNewDoc((const xmlChar *)"1.0");

    //creating document root
    doc->children = xmlNewDocNode(doc, NULL, 
        (const xmlChar *)szITEM_ROOT, NULL);

    xmlNodePtr cur = xmlGetLastChild(doc->children);
    
    //creating document item
    cur = xmlNewChild(doc->children, NULL, 
        (const xmlChar *)szITEM_HOST_DATA, NULL);
    
    //creating itme parameters(properties)
    xmlSetProp(cur, (const xmlChar *)szPROP_DEVICE_ID, 
        (const xmlChar *)m_sId.c_str());

    xmlSetProp(cur, (const xmlChar *)szPROP_NET_PORT, 
        (const xmlChar *)m_sNetPort.c_str());

    xmlSetProp(cur, (const xmlChar *)szPROP_NET_ADDR, 
        (const xmlChar *)m_sNetAddress.c_str());

    xmlSetProp(cur, (const xmlChar *)szPROP_MSGBUF_SIZE, 
        (const xmlChar *)m_sBufSize.c_str());
    
    xmlSetProp(cur, (const xmlChar *)szPROP_MSGBUF_COUNT, 
        (const xmlChar *)m_sBufVectorSize.c_str());

    xmlSetProp(cur, (const xmlChar *)szPROP_T3, 
        (const xmlChar *)m_sT3.c_str());

    xmlSetProp(cur, (const xmlChar *)szPROP_T5, 
        (const xmlChar *)m_sT5.c_str());

    xmlSetProp(cur, (const xmlChar *)szPROP_T6, 
        (const xmlChar *)m_sT6.c_str());

    xmlSetProp(cur, (const xmlChar *)szPROP_CA, 
        (const xmlChar *)m_sCA.c_str());    

    return doc;
}

void HostCfgItem::loadXML(const char* pszConfigFile) 
throw (CGEMErr)
{
    //LIBXML_TEST_VERSION
        
    xmlDocPtr doc;
    xmlNodePtr cur;
   
    xmlLineNumbersDefault(1);
    
    doc = xmlParseFile(pszConfigFile);
    if (doc == NULL ) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: %s parse error", pszConfigFile);
        throw CGEMErr(sErrDesc);
    }
 
    cur = xmlDocGetRootElement(doc);
    
    if (cur == NULL) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is empty", pszConfigFile);
        throw CGEMErr(sErrDesc);
    }
    
    if (xmlStrcmp(cur->name, (const xmlChar*)szITEM_ROOT)) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is wrong", pszConfigFile);
        throw CGEMErr(sErrDesc);
    }

    cur = cur->xmlChildrenNode;
    
    try
    {
        do 
        {
            if (xmlStrcmp(cur->name, (const xmlChar*)szITEM_HOST_DATA) == 0)
            {
                parseContent(cur);  
                break;
            }
            cur = cur->next;

        }while (cur != NULL);

    }
    catch(CGEMErr&)
    {
        xmlFreeDoc(doc);
        throw;
    }

    xmlFreeDoc(doc);
}

void HostCfgItem::parseContent(const xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    char* pszData = NULL; 

    /**
    * ATTENTION:    the code below assumes, that the configuration
    *               data, stored in the XML file uses lower 128 
    *               characters of ASCII, therefore it is compatible
    *               with UTF-8 and it is safe to to convert from 
    *               xmlChar* (unsigned char*) to char*. Conversion from
    *               char* to unsigned char* seems to be always safe.
    */
    try
    {
        //get EqDeviceID value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_DEVICE_ID);
        m_nId = strToDeviceID(pszData);
        m_sId = pszData;

        xmlFree(pszData);

        //get EqNetAddress value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_NET_ADDR);
        m_sNetAddress = strToNetAddress(pszData);

        xmlFree(pszData);

        //get EqNetPort value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_NET_PORT);
        m_nNetPort = strToNetPort(pszData);
        m_sNetPort = pszData;
    
        xmlFree(pszData);

        //get MsgBufferSize value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_MSGBUF_SIZE);
        m_ulBufSize = strToMsgBufSize(pszData);

        m_sBufSize = pszData;

        xmlFree(pszData);

        //get MsgBuffersCount value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_MSGBUF_COUNT);
        m_ulBufVectorSize = strToMsgBufCount(pszData);
        m_sBufVectorSize = pszData;
    
        xmlFree(pszData);

        //get T3 value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_T3);
        m_ulT3 = strToT3(pszData);
        m_sT3 = pszData;
   
        xmlFree(pszData);

        //get T5 value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_T5);
        m_ulT5 = strToT5(pszData);
        m_sT5 = pszData;
   
        xmlFree(pszData);

        //get T6 value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_T6);
        m_ulT6 = strToT6(pszData);
        m_sT6 = pszData;
   
        xmlFree(pszData);

        //get CA value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_CA);
        m_ulCA = strToCA(pszData);
        m_sCA = pszData;
   
        xmlFree(pszData);
    }
    catch(CGEMErr&)
    {
        xmlFree(pszData);
        throw;
    }
       
    //create description string
    format(m_sDescStr, "%s:%u:%u", getNetAddress(), getNetPort(), getId());
}

short HostCfgItem::strToDeviceID(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    long lDevID = strtol(pszData, &pszStop, 10);
    
    //validate EqDeviceID value
    if (*pszStop != '\0' || lDevID  < 0 || lDevID > 32767)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s, %s", 
            szPROP_DEVICE_ID, pszData, 
            "Expecting a number in [0,32767] range.");

        throw CGEMErr(sErrDesc);
    } 
    
    return (short)lDevID;
}

const char* HostCfgItem::strToNetAddress(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);

    //validate EqNetAddress value
    if(!isIPAddressValid(pszData))
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_NET_ADDR, pszData, 
            "Expecting a correct IP address (xxx.xxx.xxx.xxx).");
        
        throw CGEMErr(sErrDesc);
    }
    return pszData;
}

unsigned short HostCfgItem::strToNetPort(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    long lNetPort = strtol(pszData, &pszStop, 10);
    
    //validate EqNetPort value
    if (*pszStop != '\0' || lNetPort  < 0 || lNetPort > 65535)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_NET_PORT, pszData, 
            "Expecting a number in [0,65535] range.");
    
        throw CGEMErr(sErrDesc);
    }

    return (unsigned short)lNetPort;
}

unsigned long HostCfgItem::strToMsgBufSize(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    unsigned long ulBufSize = strtoul(pszData, &pszStop, 10);

    //validate MsgBufferSize value
    if (*pszStop != '\0' || ulBufSize > 8388607)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_MSGBUF_SIZE, pszData, 
            "Expecting a number in [0,8388607] range.");

        throw CGEMErr(sErrDesc);
    }

    return ulBufSize;
}

unsigned long HostCfgItem::strToMsgBufCount(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    unsigned long ulBufVectorSize = strtoul(pszData, &pszStop, 10);

    //validate MsgBuffersCount value
    if (*pszStop != '\0' || ulBufVectorSize > 100)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_MSGBUF_COUNT, pszData, 
            "Expecting a number in [0,100] range.");

        throw CGEMErr(sErrDesc);
    }
    return ulBufVectorSize;
}

unsigned long HostCfgItem::strToT3(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    unsigned long ulT3 = strtoul(pszData, &pszStop, 10);

    //validate T3 value
    if (*pszStop != '\0' || ulT3 < 1 || ulT3 > 120)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_T3, pszData, 
            "Expecting a number in [1,120] range.");

        throw CGEMErr(sErrDesc);
    }
    return ulT3;
}

unsigned long HostCfgItem::strToT5(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    unsigned long ulT5 = strtoul(pszData, &pszStop, 10);

    //validate T5 value
    if (*pszStop != '\0' || ulT5 < 1 || ulT5 > 240)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_T5, pszData, 
            "Expecting a number in [1,240] range.");

        throw CGEMErr(sErrDesc);
    }
    return ulT5;
}

unsigned long HostCfgItem::strToT6(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    unsigned long ulT6 = strtoul(pszData, &pszStop, 10);

    //validate T6 value
    if (*pszStop != '\0' || ulT6 < 1 || ulT6 > 240)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_T6, pszData, 
            "Expecting a number in [1,240] range.");

        throw CGEMErr(sErrDesc);
    }
    return ulT6;
}

unsigned long HostCfgItem::strToCA(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    unsigned long ulCA = strtoul(pszData, &pszStop, 10);

    //validate CA value
    if (*pszStop != '\0' || ulCA < 1 || ulCA > 30)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_CA, pszData, 
            "Expecting a number in [1,30] range.");

        throw CGEMErr(sErrDesc);
    }
    return ulCA;
}

bool HostCfgItem::isIPAddressValid(const std::string& sIPAddress)
{
    bool bRet = false;
    std::vector<std::string> vecTokens;

    unsigned int uiCount = tokenize(sIPAddress, ".", vecTokens);

    if (uiCount == 4)
    {
        unsigned int i;

        for (i = 0; i < uiCount; ++i)
        {
            char* pszStop = NULL; 

            long lTest =  strtol(vecTokens[i].c_str(), &pszStop, 10);

            if(*pszStop != '\0' || vecTokens[i][0] == '+' || 
                lTest < 0 || lTest > 255)
            {
                //the value is NOT a number/correct number, which represents
                //a part of IP address.
                break;
            }
        }

        if (i == uiCount)
        {
            bRet = true;
        }

    }
    return bRet;   
}