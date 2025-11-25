//-----------------------------------------------------------------------------
//
//  Workfile:       DrvCfgItem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file  
//                  DEVICE section parser (HSMS driver configuration)
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "DrvCfgItem.h"

DrvCfgItem::DrvCfgItem(xmlNodePtr& XMLNode) 
throw (CGEMErr)
{
    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)"prm"))) 
        {
            char* pszData = NULL; 
	        char* pszStop = NULL; 

            try
            {

                pszData = (char*)xmlGetProp(cur, (const xmlChar *)"DeviceID");
                m_uiId = strtoul(pszData, &pszStop, 10);
                
                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar *)"NetPort");
                m_uiNetPort = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar *)"MsgBufferSize");
                m_uiBufSize = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar *)"MaxSpooledCount");
                m_uiMaxSpooledCount = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar *)"MsgBuffersCount");
                m_uiBufVectorSize = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar *)"T3");
                m_uiT3 = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar *)"T7");
                m_uiT7 = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar *)"DevCFG");
                m_sDeviceCfg = pszData;

                xmlFree(pszData);
            }
            catch(...)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error in %s line %d: DrvCfg param(s) error",
                    cur->doc->URL, xmlGetLineNo(cur));

                throw CGEMErr(sErrDesc);
            }

            if (!validate())
            {
                std::string sErrDesc;
                format(sErrDesc, "Error in %s line %d: DrvCfg param(s) validation error", 
                    cur->doc->URL, xmlGetLineNo(cur));

                throw CGEMErr(sErrDesc);
            }
        }
        cur = cur->next;
    }

}

DrvCfgItem::~DrvCfgItem()
{

}

bool DrvCfgItem::validate()
{
    //currently no validation performed
    return true;
}
