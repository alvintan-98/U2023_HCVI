//-----------------------------------------------------------------------------
//
//  Workfile:       SysCfgItem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           7/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    SysCfgItem class represents host application configuration
//					data
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           7/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "SysCfgItem.h"

SysCfgItem::SysCfgItem(xmlNodePtr& XMLNode)
{
	char* pszData = NULL; 
	char* pszStop = NULL; 

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"MaxThreadsCount");
    m_uiMaxThreadCount = strtoul(pszData, &pszStop, 10);

	pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"UseGarbageCollector");

	if (xmlStrcmp((const xmlChar *)pszData, (const xmlChar *)"yes") == 0)
	{
	    m_bUseGarbageCollector = true;
	}
	else
	{
		m_bUseGarbageCollector = false;
	}

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"UseSyncMessageHandlers");
        
	if (xmlStrcmp((const xmlChar *)pszData, (const xmlChar *)"yes") == 0)
	{
	    m_bUseSyncMessageHandlers = true;
	}
	else
	{
		m_bUseSyncMessageHandlers = false;
	}

}

SysCfgItem::~SysCfgItem()
{

}
