//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemAL.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Equipment configuration XML file  
//                  AL(Alarm) section parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "CfgItemAL.h"

const char szPROP_AL_NAME[]         = "Name";
const char szITEM_AL_PARAM[]        = "ALParam";
const char szPROP_AL_ID[]           = "Id";
const char szPROP_AL_BUILT_TYPE[]   = "BuiltType";
const char szPROP_AL_ALCD[]         = "ALCD";
const char szPROP_AL_ALTX[]         = "ALTX";
const char szPROP_AL_CEON[]         = "CEON";
const char szPROP_AL_CEOFF[]        = "CEOFF";

using namespace cgem;

CfgItemAL::CfgItemAL(xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    char* pszData = NULL;

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_AL_NAME);
    m_sName = pszData;

    xmlFree(pszData);
    pszData = NULL;

    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)szITEM_AL_PARAM))) 
        {
            char* pszStop = NULL;

            try
            {
                //reading and converting Alarm ID filed
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_AL_ID);
                m_ID = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);
                pszData = NULL;

                //reading and converting Alarm Built type field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_AL_BUILT_TYPE);
                m_BuiltType = CfgItemVAR::getBuiltTypeByName(pszData);

                xmlFree(pszData);
                pszData = NULL;

                //reading and converting Alarm code byte field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_AL_ALCD);
                m_ALCD = atoi(pszData);

                xmlFree(pszData);
                pszData = NULL;

                //reading Alarm text field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_AL_ALTX);
                m_ALTX = pszData;

                xmlFree(pszData);
                pszData = NULL;

                //reading Alarm Collection event ON field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_AL_CEON);
                m_CEON = pszData;

                xmlFree(pszData);
                pszData = NULL;

                //reading Alarm Collection event OFF field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_AL_CEOFF);
                m_CEOFF = pszData;

                xmlFree(pszData);
                pszData = NULL;

                //by default all alarms are enabled
                m_bIsEnabled = true;
            }
            catch(CGEMErr& Err)
            {
                xmlFree(pszData);
                pszData = NULL;

                std::string sErrDesc;
                format(sErrDesc, "Error: AL variable %s param(s) error: %s!", 
                    m_sName.c_str(), Err.what());
                throw CGEMErr(sErrDesc);   
            }
            catch(...)
            {
                xmlFree(pszData);
                pszData = NULL;
                throw;
            }

            validate();
        }
        cur = cur->next;
    }
}

CfgItemAL::~CfgItemAL(void)
{
}


void CfgItemAL::validate() 
throw (CGEMErr)
{
    if(m_ALTX.length() > MAX_ALTX)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: AL variable %s"
            " ALTX can not exceed %d symbols!", 
            m_sName.c_str(), MAX_ALTX);
        throw CGEMErr(sErrDesc);
    }
}
