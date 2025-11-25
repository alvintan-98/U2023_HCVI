//-----------------------------------------------------------------------------
//
//  Workfile:       ALCfgItem.cpp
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
//  Description:    GEM equipment configuration XML file  
//                  AL(Alarm) section parser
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

#include "ALCfgItem.h"

ALCfgItem::ALCfgItem(xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    char* pszData = NULL;
    
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"Name");
    m_sName = pszData;

    xmlFree(pszData);
    
    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)"ALParam"))) 
        {
            char* pszStop = NULL;
            

            try
            {
                //reading and converting Alarm ID filed
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"Id");
                m_ID = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);

                //reading and converting Alarm Built type field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"BuiltType");
                m_BuiltType = VarHelper::getBuiltTypeByName(pszData);

                xmlFree(pszData);

                //reading and converting Alarm code byte field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"ALCD");
                m_ALCD = atoi(pszData);

                xmlFree(pszData);

                //reading Alarm text field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"ALTX");

                m_ALTX = pszData;
                xmlFree(pszData);

                //reading Alarm Collection event ON field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"CEON");
                m_CEON = pszData;
                
                xmlFree(pszData);

                //reading Alarm Collection event OFF field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"CEOFF");
                
                m_CEOFF = pszData;
                xmlFree(pszData);

                //by default all alarms are enabled
                m_bIsEnabled = true;
            }
            catch(...)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error in %s line %d: ALARM %s " \
                    "param(s) error", cur->doc->URL, xmlGetLineNo(cur), 
                    m_sName.c_str());

                throw CGEMErr(sErrDesc);
            }
        }
        cur = cur->next;
    }
}

ALCfgItem::~ALCfgItem()
{

}
