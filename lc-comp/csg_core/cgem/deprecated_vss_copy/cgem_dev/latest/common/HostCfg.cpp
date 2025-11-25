//-----------------------------------------------------------------------------
//
//  Workfile:       HostCfg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    HostCfg represents host configuration file parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "HostCfg.h"
#include <iostream>


HostCfg::HostCfg()
{
    m_vecHostItems.clear();
	m_pSysCfg = NULL;
}

HostCfg::HostCfg(const char* pszConfigFile)
throw (HostCfgException)
{
    m_vecHostItems.clear();
	m_pSysCfg = NULL;
    LoadXML(pszConfigFile);
}

HostCfg::~HostCfg()
{
    if (m_vecHostItems.size())
    {
        CleanUp();
    }
	if (m_pSysCfg)
	{
		delete m_pSysCfg;
	}
}

void HostCfg::LoadXML(const char* pszConfigFile) 
throw (HostCfgException)
{
    if (m_vecHostItems.size())
    {
        CleanUp();
    }
	if (m_pSysCfg)
	{
		delete m_pSysCfg;
	}
    
    LIBXML_TEST_VERSION
        
    xmlDocPtr doc;
    xmlNodePtr cur;
    
    xmlLineNumbersDefault(1);
    doc = xmlParseFile(pszConfigFile);
    if (doc == NULL ) 
    {
        throw ParseError();
    }
 
    cur = xmlDocGetRootElement(doc);
    
    if (cur == NULL) 
    {
        xmlFreeDoc(doc);
        throw EmptyDocument();
    }
    
    if (xmlStrcmp(cur->name, (const xmlChar *) "document")) 
    {
        xmlFreeDoc(doc);
        throw WrongDocument();
    }

    cur = cur->xmlChildrenNode;
    while (cur != NULL)
    {
        if (xmlStrcmp(cur->name, (const xmlChar *) "body") == 0)
        {
            cur = cur->xmlChildrenNode;
            while (cur != NULL)
            {
                if (xmlStrcmp(cur->name, (const xmlChar *) "HostData") == 0)
                {
                    //expecting attributes of Equipment
                    try
                    {
                        HostCfgItem* pItem = new HostCfgItem(cur);  
                        m_vecHostItems.push_back(pItem);
                    }
                    catch (...) 
                    {
                        std::cerr << pszConfigFile <<
                            " contains wrong host configuration data" << 
                            std::endl;
						throw WrongDocument();
                    }
                }
				else if (xmlStrcmp(cur->name, (const xmlChar *) "SystemParam") == 0)
                {
					//expecting attributes of System parameters
                    try
                    {
                        m_pSysCfg = new SysCfgItem(cur);  
                    }
                    catch (...) 
                    {
                        std::cerr << pszConfigFile <<
                            " contains wrong system configuration data" << 
                            std::endl;
						throw WrongDocument();
                    }
				}
                if (cur)
                {
                    cur = cur->next;
                }
            }
        }
        if (cur)
        {
            cur = cur->next;
        }
    }   
}

uint32 HostCfg::GetItemsCount() const
{
    return m_vecHostItems.size();
}

HostCfgItem* HostCfg::GetCfgAt(uint32 uiID) const
{
    HostCfgItem* pHostItem = NULL;

    if (uiID < GetItemsCount())
        pHostItem = m_vecHostItems[uiID];
    
    return pHostItem;
}

SysCfgItem* HostCfg::GetSysCfg() const
{
	return m_pSysCfg;
}

void HostCfg::OutputItemData(uint32 uiID) const
{
    HostCfgItem* pItem = GetCfgAt(uiID);
    if (pItem)
    {
        std::cout << "ID:               " << pItem->getId() << std::endl;
        std::cout << "EqNetAddress:     " << pItem->getNetAddress() << std::endl;
        std::cout << "EqNetPort:        " << pItem->getNetPort() << std::endl;
        std::cout << "BufSize:          " << pItem->getSECSMsgBufferSize() << std::endl;
        std::cout << "BufVectorSize:    " << pItem->getSECSMsgBufferCount() << std::endl;
        std::cout << "T3:               " << pItem->getT3Value() << std::endl;
        std::cout << "T5:               " << pItem->getT5Value() << std::endl;
        std::cout << "T6:               " << pItem->getT6Value() << std::endl;
        std::cout << "CA:               " << pItem->getCAValue() << std::endl;
        std::cout << "PrStVID:          " << pItem->getProcessState() << std::endl;
        std::cout << "PrStChangeCEID:   " << pItem->getProcessStateChange() << std::endl;
        std::cout << "CntlStVID:        " << pItem->getControlState() << std::endl;
        std::cout << "CntlStLocalCEID:  " << pItem->getControlStateLocal() << std::endl;
        std::cout << "CntlStRemoteCEID: " << pItem->getControlStateRemote() << std::endl;
        std::cout << "ECChangedCEID:    " << pItem->getECChange() << std::endl;
        std::cout << "PPExecNameVID:    " << pItem->getPPExec() << std::endl;
        std::cout << "PPChangeCEID:     " << pItem->getPPChange() << std::endl;
        std::cout << "UplPPFolder:      " << pItem->getUploadPPDir() << std::endl;
        
        std::cout << std::endl;
    }
    else
    {
        std::cout << "Wrong item id" << std::endl;
    }
}

void HostCfg::CleanUp()
{
    VecHostItems::iterator iter;
    for (iter = m_vecHostItems.begin(); iter != m_vecHostItems.end(); ++iter)   
    {
        HostCfgItem* pItem = (*iter);
        delete pItem;
    }    
}

