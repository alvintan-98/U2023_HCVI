//-----------------------------------------------------------------------------
//
//  Workfile:       HostCfg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HostCfg represents host configuration file parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/12/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include <iostream>
#include "HostCfg.h"

const char szITEM_ROOT[]            = "FAHCONF";
const char szITEM_HOST_DATA[]       = "HostData";

using namespace cgem;

HostCfg::HostCfg()
{
}

HostCfg::HostCfg(const char* pszConfigFile)
throw (CGEMErr)
{
    loadXML(pszConfigFile);
}

HostCfg::~HostCfg()
{
    cleanup();
}

void HostCfg::loadXML(const char* pszConfigFile) 
throw (CGEMErr)
{
    cleanup();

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

    /*
    //Validate XML
    xmlValidCtxt cvp;
    
    cvp.userData = (void*) NULL;
    cvp.error    = (xmlValidityErrorFunc) NULL;
    cvp.warning  = (xmlValidityWarningFunc) NULL;
    if (!xmlValidateDocument(&cvp, doc))
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is an invalid XML file", pszConfigFile);
        throw CGEMErr(sErrDesc);
    }
    */
 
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
                //expecting attributes of Equipment
                HostCfgItem* pItem = new HostCfgItem(cur);  
                m_vecHostItems.push_back(pItem);
            }
            else
            {
                //other elements processing goes here if any
            }
        
            cur = cur->next;
        
        }while (cur != NULL);
    }
    catch(CGEMErr&)
    {
        xmlFreeDoc(doc);
        cleanup();
        
        throw;
    }

    xmlFreeDoc(doc);
}

const HostCfgItem& HostCfg::getHostCfgAt(unsigned long ulID) const
throw (CGEMErr)
{
    if (ulID < getHostCfgCount())
    {
        return *m_vecHostItems[ulID];
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: configuration item id='%u' does not exist", 
            ulID);
        throw CGEMErr(sErrDesc);
    }
}

void HostCfg::outputHostCfg() const
{
    
    for (unsigned long i = 0; i < m_vecHostItems.size(); ++i)
    {
        HostCfgItem* pItem = m_vecHostItems[i];

        std::cout << "ID:               " << pItem->getId() << std::endl;
        std::cout << "EqNetAddress:     " << pItem->getNetAddress() << std::endl;
        std::cout << "EqNetPort:        " << pItem->getNetPort() << std::endl;
        std::cout << "BufSize:          " << pItem->getSECSMsgBufferSize() << std::endl;
        std::cout << "BufVectorSize:    " << pItem->getSECSMsgBufferCount() << std::endl;
        std::cout << "T3:               " << pItem->getT3Value() << std::endl;
        std::cout << "T5:               " << pItem->getT5Value() << std::endl;
        std::cout << "T6:               " << pItem->getT6Value() << std::endl;
        std::cout << "CA:               " << pItem->getCAValue() << std::endl;
        std::cout << std::endl;
    }
}

void HostCfg::cleanup()
{
    if (!m_vecHostItems.empty())
    {
        VecHostItems::iterator iter;
        for (iter = m_vecHostItems.begin(); iter != m_vecHostItems.end(); ++iter)   
        {
            HostCfgItem* pItem = (*iter);
			delete pItem;
        }        

        m_vecHostItems.clear();
    }
}
