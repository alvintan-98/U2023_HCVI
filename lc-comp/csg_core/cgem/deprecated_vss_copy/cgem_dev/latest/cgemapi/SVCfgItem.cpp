//-----------------------------------------------------------------------------
//
//  Workfile:       SVCfgItem.cpp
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
//                  SV(Status Variables) section parser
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

#include "SVCfgItem.h"

#include "string"

SVCfgItem::SVCfgItem(xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    char* pszData = NULL;
    
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"Name");
    m_sName = pszData;

    xmlFree(pszData);

    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)"SVParam"))) 
        {
            
            init(cur);
            m_VarType = cgSV;

            try
            {
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"LimitsMin");
                VarHelper::strToSECSDataItem(pszData, m_DataType, m_diLimitsMin);

                xmlFree(pszData);
                
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"LimitsMax");
                VarHelper::strToSECSDataItem(pszData, m_DataType, m_diLimitsMax);

                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"CELimits");

                m_CELimits = pszData;
                xmlFree(pszData);
            }
            catch(...)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error in %s line %d: SV variable %s " \
                    "param(s) error", cur->doc->URL, xmlGetLineNo(cur), 
                    m_sName.c_str());

                throw CGEMErr(sErrDesc);   
            }
           
            validate(cur);
        }
        cur = cur->next;
    }
}

SVCfgItem::~SVCfgItem()
{

}

bool SVCfgItem::isVarHasLimitCapability()
{
    bool bRet = false;

    if (m_DataType == SEMI_BOOL ||
        CDataItem::IsDataTypeInGroup(m_DataType, SEMI_GI) ||
        CDataItem::IsDataTypeInGroup(m_DataType, SEMI_GF) ||
        CDataItem::IsDataTypeInGroup(m_DataType, SEMI_GU))
    {
        if (m_diLimitsMin.GetCount() != 0  && 
            m_diLimitsMax.GetCount() != 0  &&
            !m_CELimits.empty())
        {
            bRet = true;    
        }

    }

    return bRet;
}

void SVCfgItem::validate(xmlNodePtr cur) 
throw (CGEMErr)
{
	std::string sErrDesc;

    //validation for limits
    if (m_diLimitsMin.GetCount() == 0  && 
        m_diLimitsMax.GetCount() == 0  &&
        m_CELimits.empty())
    {
        //OK
    }
    else
    {
        if(!isVarHasLimitCapability())
		{
			format(sErrDesc, "Error in %s line %d: SV variable %s " \
				"check limits parameters to be all defined or all ommited and data type of SV", 
				cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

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
				format(sErrDesc, "Error in %s line %d: SV variable %s " \
					"'value' count is wrong", 
					cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

				throw CGEMErr(sErrDesc);
			}
		}
		else
		{
			if(m_diValue.GetCount() < m_Min || m_diValue.GetCount() > m_Max)
			{
				format(sErrDesc, "Error in %s line %d: SV variable %s " \
					"'value' count is wrong", 
					cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

				throw CGEMErr(sErrDesc);
			}
		}
	}
}
