//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemDV.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file  
//                  DV(Data Variables) section parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           13/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "CfgItemDV.h"

const char szPROP_DV_NAME[]         = "Name";
const char szITEM_DV_PARAM[]        = "DVParam";

using namespace cgem;

CfgItemDV::CfgItemDV(const xmlNodePtr& XMLNode) 
throw (CGEMErr)
{
    char* pszData = NULL;
    
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_DV_NAME);
    m_sName = pszData;
    
    xmlFree(pszData);
    pszData = NULL;

    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)szITEM_DV_PARAM))) 
        {
            try
            {
                parseVARGeneric(cur);
                m_VarType = cgDV;
            }
            catch(CGEMErr& Err)
            {
                xmlFree(pszData);
                pszData = NULL;

                std::string sErrDesc;
                format(sErrDesc, "Error: DV variable %s param(s) error: %s!", 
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

CfgItemDV::~CfgItemDV(void)
{

}

void CfgItemDV::validate() 
throw (CGEMErr)
{
    if(m_DataType != SEMI_L)
    {
        if(m_Min == m_Max)
        {
            //Check default and value counts to be equal to m_Min
            if(m_diValue.GetCount() != m_Min)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error: DV variable %s"
                    " 'value' count is wrong!", 
                    m_sName.c_str());

                throw CGEMErr(sErrDesc);
            }
        }
        else
        {
            if(m_diValue.GetCount() < m_Min || m_diValue.GetCount() > m_Max)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error: DV variable %s"
                    " 'value' count is wrong!", 
                    m_sName.c_str());

                throw CGEMErr(sErrDesc);
            }
        }
    }
}

