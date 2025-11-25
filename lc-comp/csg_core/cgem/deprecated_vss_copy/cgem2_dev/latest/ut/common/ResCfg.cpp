//-----------------------------------------------------------------------------
//
//  Workfile:       ResCfg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/11/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    ResCfg class implementation.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/11/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "ResCfg.h"
#include "strMisc.h"
#include <iostream>

using namespace cgem;

ResCfg::ResCfg()
{
}

ResCfg::ResCfg(const char* pszConfigFile)
throw (CGEMErr)
{
    //loadXML(pszConfigFile);
	ResCfgItem* pItem = new ResCfgItem;  
	m_vecItems.push_back(pItem);
}

ResCfg::~ResCfg()
{
    cleanup();
}



void ResCfg::loadXML(const char* pszConfigFile) 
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
     
    cur = xmlDocGetRootElement(doc);
    
    if (cur == NULL) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is empty", pszConfigFile);
        throw CGEMErr(sErrDesc);
    }
    
    if (xmlStrcmp(cur->name, (const xmlChar*)szITEM_RES_ROOT)) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is wrong", pszConfigFile);
        throw CGEMErr(sErrDesc);
    }
	ResCfgItem* pItem = new ResCfgItem;  
	m_vecItems.push_back(pItem);
  
    xmlFreeDoc(doc);
}

ResCfgItem* ResCfg::getResCfgAt(unsigned long ulID) const
{
    ResCfgItem* pHostItem = NULL;

    if (ulID < getResCfgCount())
        pHostItem = m_vecItems[ulID];
    
    return pHostItem;
}

void ResCfg::outputResCfg() const
{
    
    for (unsigned long i = 0; i < m_vecItems.size(); ++i)
    {
        ResCfgItem* pItem = m_vecItems[i];

        std::cout << "Script Name:           " << pItem->getScriptName() << std::endl;
        std::cout << "ExecCount:             " << pItem->getExecCount() << std::endl;
        std::cout << "PassCount:             " << pItem->getPassCount() << std::endl;
		std::cout << "FailCount:             " << pItem->getFailCount() << std::endl;
        std::cout << std::endl;
    }
}

void ResCfg::cleanup()
{
    if (!m_vecItems.empty())
    {
        VecResItems::iterator iter;
        for (iter = m_vecItems.begin(); iter != m_vecItems.end(); ++iter)   
        {
            ResCfgItem* pItem = (*iter);
            delete pItem;
        }        

        m_vecItems.clear();
    }
}
