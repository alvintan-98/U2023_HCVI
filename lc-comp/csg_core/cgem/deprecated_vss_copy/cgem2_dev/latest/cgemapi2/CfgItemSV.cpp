//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemSV.cpp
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
//                  SV(Status Variables) section parser.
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

#include "CfgItemSV.h"

const char szPROP_SV_NAME[]         = "Name";
const char szITEM_SV_PARAM[]        = "SVParam";
const char szPROP_SV_LIMITS_MIN[]   = "LimitsMin"; 
const char szPROP_SV_LIMITS_MAX[]   = "LimitsMax";
const char szPROP_SV_CE_LIMITS[]    = "CELimits";

using namespace cgem;

CfgItemSV::CfgItemSV(const xmlNodePtr& XMLNode) 
throw (CGEMErr)
{
    char* pszData = NULL;

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_SV_NAME);
    m_sName = pszData;

    xmlFree(pszData);
    pszData = NULL;

    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)szITEM_SV_PARAM))) 
        {
            try
            {
                parseVARGeneric(cur);
                m_VarType = cgSV;

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_SV_LIMITS_MIN);
                strToSECSDataItem(pszData, m_DataType, m_diLimitsMin);

                xmlFree(pszData);
                pszData = NULL;

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_SV_LIMITS_MAX);
                strToSECSDataItem(pszData, m_DataType, m_diLimitsMax);

                xmlFree(pszData);
                pszData = NULL;

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_SV_CE_LIMITS);
                m_sCELimits = pszData;

                xmlFree(pszData);
                pszData = NULL;
            }
            catch(CGEMErr& Err)
            {
                xmlFree(pszData);
                pszData = NULL;

                std::string sErrDesc;
                format(sErrDesc, "Error: SV variable %s param(s) error: %s!", 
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

CfgItemSV::~CfgItemSV(void)
{

}

bool CfgItemSV::isVarHasLimitCapability()
{
    bool bRet = false;

    if (m_DataType == SEMI_BOOL ||
        CDataItem::IsDataTypeInGroup(m_DataType, SEMI_GI) ||
        CDataItem::IsDataTypeInGroup(m_DataType, SEMI_GF) ||
        CDataItem::IsDataTypeInGroup(m_DataType, SEMI_GU))
    {
        if (m_diLimitsMin.GetCount() != 0  && 
            m_diLimitsMax.GetCount() != 0  &&
            !m_sCELimits.empty())
        {
            bRet = true;    
        }

    }

    return bRet;
}

void CfgItemSV::validate() 
throw (CGEMErr)
{
    //validation for limits
    if (m_diLimitsMin.GetCount() != 0  || 
        m_diLimitsMax.GetCount() != 0  ||
        !m_sCELimits.empty())
    {
        if(!isVarHasLimitCapability())
        {
            std::string sErrDesc;
            format(sErrDesc, "Error: SV variable %s"
                " check limits parameters to be all"
                " defined or all omitted and data type of SV!", 
                m_sName.c_str());
            throw CGEMErr(sErrDesc);   
        }
    }

    if(m_DataType != SEMI_L)
    {
        if(m_Min == m_Max)
        {
            //Check default and value counts to be equal to m_Min
            if(m_diValue.GetCount() != m_Min)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error: SV variable %s"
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
                format(sErrDesc, "Error: SV variable %s"
                    " 'value' count is wrong!", 
                    m_sName.c_str());
                throw CGEMErr(sErrDesc);
            }
        }
    }
}

