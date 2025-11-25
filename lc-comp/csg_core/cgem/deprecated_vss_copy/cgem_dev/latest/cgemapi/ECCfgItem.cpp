//-----------------------------------------------------------------------------
//
//  Workfile:       ECCfgItem.cpp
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
//                  EC(Equipment Constant) section parser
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

#include "ECCfgItem.h"

ECCfgItem::ECCfgItem(xmlNodePtr& XMLNode) 
throw (CGEMErr) 
{
    char* pszData = NULL;
    
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"Name");
    m_sName = pszData;

    xmlFree(pszData);

    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)"ECParam"))) 
        {
            init(cur);
            
            m_VarType = cgEC;

            try
            {
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"DefValue");
                VarHelper::strToSECSDataItem(pszData, m_DataType, m_diDefValue);

                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"MinValue");
                VarHelper::strToSECSDataItem(pszData, m_DataType, m_diMinValue);

                xmlFree(pszData);

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"MaxValue");
                VarHelper::strToSECSDataItem(pszData, m_DataType, m_diMaxValue);

                xmlFree(pszData);
            
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)"EquipNotify");
                if (xmlStrcmp((const xmlChar*)pszData, (const xmlChar*)"yes") == 0)
                {
                    m_bNotify = true;
                }
                else
                {
                    m_bNotify = false;
                }

                xmlFree(pszData);
            }
            catch(...)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error in %s line %d: EC variable %s " \
                    "param(s) error", cur->doc->URL, xmlGetLineNo(cur), 
                    m_sName.c_str());

                throw CGEMErr(sErrDesc);   
            }
        
            validate(cur);
        }
        cur = cur->next;
    }
}

ECCfgItem::~ECCfgItem()
{

}

void ECCfgItem::validate(xmlNodePtr cur)
throw (CGEMErr)
{
	std::string sErrDesc;
	
	//Check default and value to be in [MIN,MAX] (if min and max are defined)
	if (m_diMinValue.GetCount() != 0 && m_diMaxValue.GetCount() !=0)
	{
		if(m_DataType == SEMI_A || m_Min > 1 || m_Max > 1)
		{
			format(sErrDesc, "Error in %s line %d: EC variable %s " \
				"min and max has meaning only for scalar values", 
				cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

			throw CGEMErr(sErrDesc);
		}
		else if(m_diDefValue >= m_diMinValue && 
		   m_diDefValue <= m_diMaxValue)
		{
			if(m_diValue >= m_diMinValue &&
			   m_diValue <= m_diMaxValue)
			{
				
			}
			else
			{
				format(sErrDesc, "Error in %s line %d: EC variable %s " \
					"'value' is out of range", 
					cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

				throw CGEMErr(sErrDesc);
			}
		}
		else
		{
			format(sErrDesc, "Error in %s line %d: EC variable %s " \
				"'default' value is out of range", 
				cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

			throw CGEMErr(sErrDesc);
		}
	}   
	else if((m_diMinValue.GetCount() == 0 && 
			m_diMaxValue.GetCount() !=0) ||
			(m_diMinValue.GetCount() != 0 && 
			m_diMaxValue.GetCount() ==0))
	{
		format(sErrDesc, "Error in %s line %d: EC variable %s " \
			"both min and max values should be defined or both omitted", 
			cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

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
					format(sErrDesc, "Error in %s line %d: EC variable %s " \
						"'value' count is wrong", 
						cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

					throw CGEMErr(sErrDesc);
				}
			}
			else
			{
				format(sErrDesc, "Error in %s line %d: EC variable %s " \
					"'default value' count is wrong", 
					cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

				throw CGEMErr(sErrDesc);
			}
		}
		else
		{
			if(m_diDefValue.GetCount() >= m_Min && m_diDefValue.GetCount() <= m_Max)
			{
				if(m_diValue.GetCount() < m_Min || m_diValue.GetCount() > m_Max)
				{
					format(sErrDesc, "Error in %s line %d: EC variable %s " \
						"'value' count is wrong", 
						cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

					throw CGEMErr(sErrDesc);
				}
			}
			else
			{
				format(sErrDesc, "Error in %s line %d: EC variable %s " \
					"'default value' count is wrong", 
					cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

				throw CGEMErr(sErrDesc);
			}
		}
	}
}
