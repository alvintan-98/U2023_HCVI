//-----------------------------------------------------------------------------
//
//  Workfile:       SMLCfgItem.cpp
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
//  Description:    SML messages XML configuration file 'SML message 
//                  section' parser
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

#include "SMLCfgItem.h"

SMLCfgItem::SMLCfgItem(xmlNodePtr& XMLNode)
{
    char* pszData = NULL; 

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"Header");
    m_sSMLMsgHeader= pszData;

    xmlNodePtr cur = XMLNode->xmlChildrenNode;

    while (cur != NULL)
    {
        if (cur->type == XML_CDATA_SECTION_NODE)
        {
            pszData = (char*)cur->content;
            m_sSMLMsgContent = pszData;   
        }
        if (cur)
        {
            cur = cur->next;
        }
    }
}

SMLCfgItem::~SMLCfgItem()
{

}
