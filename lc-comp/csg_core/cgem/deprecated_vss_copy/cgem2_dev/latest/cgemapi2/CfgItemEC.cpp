//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemEC.cpp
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
//                  EC(Equipment Constant) section parser.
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

#include "CfgItemEC.h"

const char szPROP_EC_NAME[]         = "Name";
const char szITEM_EC_PARAM[]        = "ECParam";
const char szITEM_EC_DEF_VALUE[]    = "DefValue";
const char szITEM_EC_MIN_VALUE[]    = "MinValue";
const char szITEM_EC_MAX_VALUE[]    = "MaxValue";
const char szITEM_EC_NOTIFY[]       = "EquipNotify";

using namespace cgem;

CfgItemEC::CfgItemEC(const xmlNodePtr& XMLNode) 
throw (CGEMErr)
{
    char* pszData = NULL;

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)szPROP_EC_NAME);
    m_sName = pszData;

    xmlFree(pszData);
    pszData = NULL;

    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)szITEM_EC_PARAM))) 
        {
            try
            {
                parseVARGeneric(cur);
                m_VarType = cgEC;

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szITEM_EC_DEF_VALUE);
                strToSECSDataItem(pszData, m_DataType, m_diDefValue);

                xmlFree(pszData);
                pszData = NULL;

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szITEM_EC_MIN_VALUE);
                strToSECSDataItem(pszData, m_DataType, m_diMinValue);

                xmlFree(pszData);
                pszData = NULL;

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szITEM_EC_MAX_VALUE);
                strToSECSDataItem(pszData, m_DataType, m_diMaxValue);

                xmlFree(pszData);
                pszData = NULL;

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szITEM_EC_NOTIFY);
                if (xmlStrcmp((const xmlChar*)pszData, (const xmlChar*)"yes") == 0)
                {
                    m_bNotify = true;
                }
                else
                {
                    m_bNotify = false;
                }

                xmlFree(pszData);
                pszData = NULL;
            }
            catch(CGEMErr& Err)
            {
                xmlFree(pszData);
                pszData = NULL;

                std::string sErrDesc;
                format(sErrDesc, "Error: EC variable %s param(s) error: %s!", 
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

CfgItemEC::~CfgItemEC(void)
{

}

void CfgItemEC::validate()
throw (CGEMErr)
{
    //Check default and value to be in [MIN,MAX] (if min and max are defined)
    if (m_diMinValue.GetCount() != 0 && m_diMaxValue.GetCount() !=0)
    {
        if(m_DataType == SEMI_A || m_Min > 1 || m_Max > 1)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error: EC variable %s"
                " min and max has meaning only for scalar values!", 
                m_sName.c_str());
            throw CGEMErr(sErrDesc);
        }
        else if(m_diDefValue >= m_diMinValue && 
            m_diDefValue <= m_diMaxValue)
        {
            if(m_diValue < m_diMinValue ||
                m_diValue > m_diMaxValue)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error: EC variable %s"
                    " 'value' is out of range!", 
                    m_sName.c_str());
                throw CGEMErr(sErrDesc);
            }
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Error: EC variable %s"
                " 'default' value is out of range!", 
                m_sName.c_str());

            throw CGEMErr(sErrDesc);
        }
    }   
    else if((m_diMinValue.GetCount() == 0 && 
             m_diMaxValue.GetCount() !=0) ||
            (m_diMinValue.GetCount() != 0 && 
             m_diMaxValue.GetCount() ==0))
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: EC variable %s"
            " both min and max values should be defined or both omitted!", 
            m_sName.c_str());

        throw CGEMErr(sErrDesc);
    }

    if(m_DataType != SEMI_L)
    {
        if(m_Min == m_Max)
        {
            //Check default and value counts to be equal to m_Min
            if(m_diDefValue.GetCount() == m_Min)
            {
                if(m_diValue.GetCount() != m_Min)
                {
                    std::string sErrDesc;
                    format(sErrDesc, "Error: EC variable %s"
                        " 'value' count is wrong!", 
                        m_sName.c_str());

                    throw CGEMErr(sErrDesc);
                }
            }
            else
            {
                std::string sErrDesc;
                format(sErrDesc, "Error: EC variable %s"
                    " 'default value' count is wrong!", 
                    m_sName.c_str());
                throw CGEMErr(sErrDesc);
            }
        }
        else
        {
            if(m_diDefValue.GetCount() >= m_Min && m_diDefValue.GetCount() <= m_Max)
            {
                if(m_diValue.GetCount() < m_Min || m_diValue.GetCount() > m_Max)
                {
                    std::string sErrDesc;
                    format(sErrDesc, "Error: EC variable %s"
                        " 'value' count is wrong!", 
                        m_sName.c_str());
                    throw CGEMErr(sErrDesc);
                }
            }
            else
            {
                std::string sErrDesc;
                format(sErrDesc, "Error: EC variable %s"
                    " 'default value' count is wrong!", 
                    m_sName.c_str());
                throw CGEMErr(sErrDesc);
            }
        }
    }
}
