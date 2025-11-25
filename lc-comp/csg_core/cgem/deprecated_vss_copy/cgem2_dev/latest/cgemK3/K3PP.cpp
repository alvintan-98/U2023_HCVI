//-----------------------------------------------------------------------------
//
//  Workfile:       K3PP.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/9/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Kalos 3 Process Program parser/creator.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/9/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "K3PP.h"

using namespace cgem;

K3PP::K3PP(const char* pszContent) throw (CGEMErr)
{
    if(!pszContent)
    {
        throw CGEMErr("No content is given to construct object!");
    }

    LIBXML_TEST_VERSION

    xmlDocPtr doc = xmlParseMemory(pszContent, strlen(pszContent));
    if (doc == NULL) 
    {
        throw CGEMErr("Error parsing Kalos3 PP!");
    }

    xmlNodePtr cur = xmlDocGetRootElement(doc); 
    if (cur == NULL) 
    {
        xmlFreeDoc(doc);
        throw CGEMErr("Error parsing Kalos3 PP, empty document!");
    }

    if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_PP_ROOT)) 
    {
        xmlFreeDoc(doc);
        throw CGEMErr("Error parsing Kalos3 PP, wrong document!");
    }
    
    /**
    * ATTENTION:    the code below assumes, that the configuration
    *               data, stored in the XML file uses lower 128 
    *               characters of ASCII, therefore it is compatible
    *               with UTF-8 and it is safe to to convert from 
    *               xmlChar* (unsigned char*) to char*. Conversion from
    *               char* to unsigned char* seems to be always safe.
    */
    char* pszData = NULL; 
    
    cur = cur->xmlChildrenNode;
    while (cur != NULL)
    {
        if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_PP_HEAD) == 0)
        {
            pszData = (char*)xmlGetProp(cur, 
                (const xmlChar *)szPROP_PP_TYPE);
            m_sType = pszData;
            xmlFree(pszData);

            pszData = (char*)xmlGetProp(cur, 
                (const xmlChar *)szPROP_PP_VER);
            m_sVer = pszData;
            xmlFree(pszData);
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_PP_BODY) == 0)
        {
            pszData = (char*)xmlGetProp(cur,
                (const xmlChar *)szPROP_PP_PROJECT);
            m_sProject = pszData;
            xmlFree(pszData);

            pszData = (char*)xmlGetProp(cur,
                (const xmlChar *)szPROP_PP_PROGRAM);
            m_sProgram = pszData;
            xmlFree(pszData);
        }
        else
        {
            //do nothing, cur->name can contain valid XML element,
            //which is a part of XML tree, but should be skipped.
        }
        if (cur)
        {
            cur = cur->next;
        }
    } 

    //we have finished to parse XML configuration file
    xmlFreeDoc(doc);

    /*
    *Free the global variables that may
    *have been allocated by the parser.
    */
    xmlCleanupParser();

}

K3PP::K3PP(const char* pszType, const char* pszVer,
           const char* pszProject, const char* pszProgram) 
throw (CGEMErr)
{
    if(!pszType)
    {
        throw CGEMErr("No type information is given"
            " to construct K3PP object!");
    }
    if(!pszVer)
    {
        throw CGEMErr("No version information is given"
            " to construct K3PP object!");
    }
    if(!pszProject)
    {
        throw CGEMErr("No project file name is given"
            " to construct K3PP object!");
    }
    if(!pszProgram)
    {
        throw CGEMErr("No program name is given"
            " to construct K3PP object!");
    }

    m_sType = pszType;
    m_sVer = pszVer;
    m_sProject = pszProject;
    m_sProgram = pszProgram;
}

K3PP::~K3PP(void)
{

}

void K3PP::getXML(std::string& sXMLContent) 
throw (CGEMErr)
{
    xmlDocPtr doc = NULL;       
    xmlNodePtr root_node = NULL;
    xmlNodePtr node = NULL;

    LIBXML_TEST_VERSION

    //create document
    doc = xmlNewDoc(BAD_CAST "1.0");
    root_node = xmlNewNode(NULL, BAD_CAST szITEM_PP_ROOT);
    xmlDocSetRootElement(doc, root_node);

    //Create header
    node = xmlNewChild(root_node, NULL, 
        (const xmlChar *)szITEM_PP_HEAD, NULL);
    
    xmlSetProp(node, (const xmlChar *)szPROP_PP_TYPE, 
        (const xmlChar *)m_sType.c_str());

    xmlSetProp(node, (const xmlChar *)szPROP_PP_VER, 
        (const xmlChar *)m_sVer.c_str());

    //Create body
    node = xmlNewChild(root_node, NULL, 
        (const xmlChar *)szITEM_PP_BODY, NULL);
    
    xmlSetProp(node, (const xmlChar *)szPROP_PP_PROJECT, 
        (const xmlChar *)m_sProject.c_str());

    xmlSetProp(node, (const xmlChar *)szPROP_PP_PROGRAM, 
        (const xmlChar *)m_sProgram.c_str());
    
    xmlKeepBlanksDefault(0);

    //output to the memory buffer in XML format
    xmlChar* pBuf = NULL;
    int iSize = 0;

    xmlDocDumpFormatMemory(doc, &pBuf, &iSize, 1);
    
    sXMLContent = (char*)pBuf;
    xmlFree(pBuf);

    xmlFreeDoc(doc);

    /*
    *Free the global variables that may
    *have been allocated by the parser.
    */
    xmlCleanupParser();
}