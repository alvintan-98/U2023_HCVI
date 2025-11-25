//-----------------------------------------------------------------------------
//
//  Workfile:       TestCfg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TestCfg represents test configuration file parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//-----------------------------------------------------------------------------

#include <iostream>
#include "TestCfg.h"
#include "strMisc.h"

using namespace fah;

TestCfg::TestCfg()
{
}

TestCfg::TestCfg(const char* pszConfigFile)
throw (FAHErr)
{
    loadXML(pszConfigFile);
}

TestCfg::~TestCfg()
{
    cleanup();
}

void TestCfg::loadXML(const char* pszConfigFile) 
throw (FAHErr)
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
        throw FAHErr(sErrDesc);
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
        throw FAHErr(sErrDesc);
    }
    */
 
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
                //expecting attributes of Equipment
                TestCfgItem* pItem = new TestCfgItem(cur);  
                m_vecItems.push_back(pItem);
            }
            else
            {
                //other elements processing goes here if any
            }
        
            cur = cur->next;
        
        }while (cur != NULL);
    }
    catch(FAHErr&)
    {
        xmlFreeDoc(doc);
        cleanup();
        
        throw;
    }

    xmlFreeDoc(doc);
}

TestCfgItem* TestCfg::getTestCfgAt(unsigned long ulID) const
{
    TestCfgItem* pHostItem = NULL;

    if (ulID < getTestCfgCount())
        pHostItem = m_vecItems[ulID];
    
    return pHostItem;
}

void TestCfg::outputTestCfg() const
{
    
    for (unsigned long i = 0; i < m_vecItems.size(); ++i)
    {
        TestCfgItem* pItem = m_vecItems[i];

        std::cout << "WaitSF:           " << pItem->getWaitSF() << std::endl;
        std::cout << "EstabCommDelay:   " << pItem->getEstabCommDelay() << std::endl;
        std::cout << "T3:               " << pItem->getT3Value() << std::endl;
        std::cout << std::endl;
    }
}

void TestCfg::cleanup()
{
    if (!m_vecItems.empty())
    {
        VecTestItems::iterator iter;
        for (iter = m_vecItems.begin(); iter != m_vecItems.end(); ++iter)   
        {
            TestCfgItem* pItem = (*iter);
            delete pItem;
        }        

        m_vecItems.clear();
    }
}
