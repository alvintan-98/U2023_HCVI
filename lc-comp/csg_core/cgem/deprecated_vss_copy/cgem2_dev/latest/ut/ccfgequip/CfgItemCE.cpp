//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemCE.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file   
//                  CE(Collection Event) section parser.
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

#include "CfgItemCE.h"

const char szPROP_CE_NAME[]         = "Name";
const char szITEM_CE_PARAM[]        = "CEParam";
const char szPROP_CE_ID[]           = "Id";
const char szPROP_CE_BUILT_TYPE[]   = "BuiltType";

using namespace cgem;

CfgItemCE::CfgItemCE(xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    char* pszData = NULL; 
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_CE_NAME);
    m_sName = pszData;

    xmlFree(pszData);
    pszData = NULL; 

    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)szITEM_CE_PARAM))) 
        {
            char* pszStop = NULL;

            try
            {
                //reading and converting CE ID field
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_CE_ID);
                m_ID = strtoul(pszData, &pszStop, 10);

                xmlFree(pszData);
                pszData = NULL; 

                //reading and converting CE Built type field
            /*    pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_CE_BUILT_TYPE);
                m_BuiltType = CfgItemVAR::getBuiltTypeByName(pszData);

                xmlFree(pszData);
                pszData = NULL; 
				*/
                //by default all CE are enabled
                m_bIsEnabled = true;
            }
            catch(CGEMErr& Err)
            {
                xmlFree(pszData);
                pszData = NULL;

                std::string sErrDesc;
                format(sErrDesc, "Error: CE variable %s param(s) error: %s", 
                    m_sName.c_str(), Err.what());
                throw CGEMErr(sErrDesc);   
            }
            catch(...)
            {
                xmlFree(pszData);
                pszData = NULL;
                throw;
            }
        }
        cur = cur->next;
    }
}

CfgItemCE::~CfgItemCE(void)
{
}
