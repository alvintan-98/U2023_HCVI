//-----------------------------------------------------------------------------
//
//  Workfile:       SMLCfg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           3/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    SML messages XML configuration file parser
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           3/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include <iostream>
#include "SMLCfg.h"

SMLCfg::SMLCfg()
{
    m_vecSMLCfgItems.clear();
}

SMLCfg::SMLCfg(const char* pszConfigFile)
throw (SMLCfgException)
{
    m_vecSMLCfgItems.clear();
	LoadXML(pszConfigFile);
}

SMLCfg::~SMLCfg()
{
    if (m_vecSMLCfgItems.size())
    {
        CleanUp();
    }
}

void SMLCfg::LoadXML(const char* pszConfigFile) 
throw (SMLCfgException)
{
    if (m_vecSMLCfgItems.size())
    {
        CleanUp();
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
                if (xmlStrcmp(cur->name, (const xmlChar *) "SML") == 0)
                {
                    try
                    {
                        SMLCfgItem* pItem = new SMLCfgItem(cur);  
                        m_vecSMLCfgItems.push_back(pItem);
                    }
                    catch (...) 
                    {
                        std::cerr << pszConfigFile <<
                            " contains wrong SML message configuration" << 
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

uint32 SMLCfg::GetItemsCount() const
{
    return m_vecSMLCfgItems.size();
}

SMLCfgItem* SMLCfg::GetCfgAt(uint32 uiID) const
{
    SMLCfgItem* pSMLCfgItem = NULL;

    if (uiID < GetItemsCount())
        pSMLCfgItem = m_vecSMLCfgItems[uiID];
    
    return pSMLCfgItem;
}

void SMLCfg::OutputItemData(uint32 uiID) const
{
    SMLCfgItem* pItem = GetCfgAt(uiID);
    if (pItem)
    {
        std::cout << "HEADER:  " << pItem->getSMLHeader() << std::endl;
        std::cout << "CONTENT: " << pItem->getSMLContent() << std::endl;
    }
    else
    {
        std::cout << "Wrong item id" << std::endl;
    }
}

void SMLCfg::CleanUp()
{
    VecSMLCfgItem::iterator iter;
    for (iter = m_vecSMLCfgItems.begin(); iter != m_vecSMLCfgItems.end(); ++iter)   
    {
        SMLCfgItem* pItem = (*iter);
        delete pItem;
    }    
}
