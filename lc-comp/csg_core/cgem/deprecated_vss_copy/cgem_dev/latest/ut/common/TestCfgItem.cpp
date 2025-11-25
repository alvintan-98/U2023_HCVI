//-----------------------------------------------------------------------------
//
//  Workfile:       TestCfgItem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TestCfgItem class represents test application configuration
//                  data.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include <cassert>
#include "TestCfgItem.h"
#include "strMisc.h"

#ifdef WIN32
    #include <direct.h>
#else
    #include <unistd.h>
#endif

using namespace fah;

TestCfgItem::TestCfgItem(const TestCfgParam& TestParam)
throw (FAHErr)
{
    m_ulWaitSF = strToWaitSF(TestParam.pszWaitSF);
    m_sWaitSF = TestParam.pszWaitSF;

    m_ulEstabCommDelay = strToWaitSF(TestParam.pszEstabCommDelay);
    m_sEstabCommDelay = TestParam.pszEstabCommDelay;

    m_ulT3 = strToT3(TestParam.pszT3);
    m_sT3 = TestParam.pszT3;
}


TestCfgItem::TestCfgItem(const xmlNodePtr& XMLNode)
throw (FAHErr)
{
    parseContent(XMLNode);
}

TestCfgItem::TestCfgItem(const char* pszConfigFile)
throw (FAHErr)
{
    loadXML(pszConfigFile);
}

void TestCfgItem::saveAsXML(const char* pszXMLFileName) 
throw (FAHErr)
{
    xmlDocPtr doc = xmlNewDoc((const xmlChar *)"1.0");

    //creating document root
    doc->children = xmlNewDocNode(doc, NULL, 
        (const xmlChar *)szITEM_TEST_ROOT, NULL);

    xmlNodePtr cur = xmlGetLastChild(doc->children);
    
    //creating document item
    cur = xmlNewChild(doc->children, NULL, 
        (const xmlChar *)szITEM_EQTEST_DATA, NULL);
    
    //creating itme parameters(properties)
    xmlSetProp(cur, (const xmlChar *)szPROP_EQTEST_WAITSF, 
        (const xmlChar *)m_sWaitSF.c_str());

    xmlSetProp(cur, (const xmlChar *)szPROP_EQTEST_ESTABCOMMDELAY, 
        (const xmlChar *)m_sEstabCommDelay.c_str());
   
    xmlSetProp(cur, (const xmlChar *)szPROP_EQTEST_T3, 
        (const xmlChar *)m_sT3.c_str());

    //saving as file
    xmlKeepBlanksDefault(0);
    int iRet = xmlSaveFormatFile(pszXMLFileName, doc, 1); 

    if (iRet == -1)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: %s write error", pszXMLFileName);
        throw FAHErr(sErrDesc);
    }
    
    xmlFreeDoc(doc);
}

void TestCfgItem::loadXML(const char* pszConfigFile) 
throw (FAHErr)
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
        throw FAHErr(sErrDesc);
    }
 
    cur = xmlDocGetRootElement(doc);
    
    if (cur == NULL) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is empty", pszConfigFile);
        throw FAHErr(sErrDesc);
    }
    
    if (xmlStrcmp(cur->name, (const xmlChar*)szITEM_TEST_ROOT)) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is wrong", pszConfigFile);
        throw FAHErr(sErrDesc);
    }

    cur = cur->xmlChildrenNode;
    
    try
    {
        do 
        {
            if (xmlStrcmp(cur->name, (const xmlChar*)szITEM_EQTEST_DATA) == 0)
            {
                parseContent(cur);  
                break;
            }
            cur = cur->next;

        }while (cur != NULL);

    }
    catch(FAHErr&)
    {
        xmlFreeDoc(doc);
        throw;
    }

    xmlFreeDoc(doc);
}

void TestCfgItem::parseContent(const xmlNodePtr& XMLNode)
throw (FAHErr)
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
        //get WaitSF value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_EQTEST_WAITSF);
        m_ulWaitSF = strToWaitSF(pszData);
        m_sWaitSF = pszData;

        xmlFree(pszData);

        //get EstabCommDelay value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_EQTEST_ESTABCOMMDELAY);
        m_ulEstabCommDelay = strToEstabCommDelay(pszData);
        m_sEstabCommDelay = pszData;

        xmlFree(pszData);

        //get T3 value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_EQTEST_T3);
        m_ulT3 = strToT3(pszData);
        m_sT3 = pszData;
   
        xmlFree(pszData);
    }
    catch(FAHErr&)
    {
        xmlFree(pszData);
        throw;
    }
}

unsigned long TestCfgItem::strToWaitSF(const char* pszData) 
throw (FAHErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    unsigned long ulVal = strtoul(pszData, &pszStop, 10);
    
    //validate WaitSF value
    if (*pszStop != '\0' || ulVal < 1|| ulVal > 240)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s, %s", 
            szPROP_EQTEST_WAITSF, pszData, 
            "Expecting a number in [1,240] range.");

        throw FAHErr(sErrDesc);
    } 
    
    return ulVal;
}

unsigned long TestCfgItem::strToEstabCommDelay(const char* pszData) 
throw (FAHErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    unsigned long ulVal = strtoul(pszData, &pszStop, 10);
    
    //validate EstabCommDelay value
    if (*pszStop != '\0' || ulVal < 1|| ulVal > 120)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s, %s", 
            szPROP_EQTEST_ESTABCOMMDELAY, pszData, 
            "Expecting a number in [1,120] range.");

        throw FAHErr(sErrDesc);
    } 
    
    return ulVal;
}

unsigned long TestCfgItem::strToT3(const char* pszData) 
throw (FAHErr)
{
    assert(pszData);

    char* pszStop = NULL; 
    unsigned long ulVal = strtoul(pszData, &pszStop, 10);

    //validate T3 value
    if (*pszStop != '\0' || ulVal < 1 || ulVal > 120)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_EQTEST_T3, pszData, 
            "Expecting a number in [1,120] range.");

        throw FAHErr(sErrDesc);
    }
    return ulVal;
}

