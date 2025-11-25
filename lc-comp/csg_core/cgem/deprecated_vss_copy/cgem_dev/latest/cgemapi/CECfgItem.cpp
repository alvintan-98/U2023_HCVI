//-----------------------------------------------------------------------------
//
//  Workfile:       CECfgItem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           21/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file CE(Collection Event) 
//					section parser
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           21/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "CECfgItem.h"

CECfgItem::CECfgItem(xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    char* pszData = NULL; 
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"Name");
    m_sName = pszData;

    xmlFree(pszData);

    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)"CEParam"))) 
        {
            char* pszStop = NULL;

            try
            {
                //reading and converting CE ID field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"Id");
                m_ID = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);

                //reading and converting CE Built type field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"BuiltType");
                m_BuiltType = VarHelper::getBuiltTypeByName(pszData);

                xmlFree(pszData);

                //by default all CE are enabled
                m_bIsEnabled = true;
            }
            catch(...)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error in %s line %d: Collection event %s " \
                    "param(s) error", cur->doc->URL, xmlGetLineNo(cur), 
                    m_sName.c_str());

                throw CGEMErr(sErrDesc);
            }
        }
        cur = cur->next;
    }
}

CECfgItem::~CECfgItem()
{

}

