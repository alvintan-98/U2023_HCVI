//-----------------------------------------------------------------------------
//
//  Workfile:       DVCfgItem.cpp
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
//                  DV(Data Variables) section parser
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

#include "DVCfgItem.h"

DVCfgItem::DVCfgItem(xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    char* pszData = NULL;
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"Name");
    m_sName = pszData;
    xmlFree(pszData);

    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)"DVParam"))) 
        {
            init(cur);

            m_VarType = cgDV;
            
            validate(cur);
        }
        cur = cur->next;
    }
}

DVCfgItem::~DVCfgItem()
{

}

void DVCfgItem::validate(xmlNodePtr cur) 
throw (CGEMErr)
{
	std::string sErrDesc;

    if(m_DataType != SEMI_L)
	{
		if(m_Min == m_Max)
		{
			//Check default and value counts to be equal to m_Min
			
			if(m_diValue.GetCount() != m_Min)
			{
				format(sErrDesc, "Error in %s line %d: DV variable %s " \
					"'value' count is wrong", 
					cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

				throw CGEMErr(sErrDesc);
			}
		}
		else
		{
			if(m_diValue.GetCount() < m_Min || m_diValue.GetCount() > m_Max)
			{
				format(sErrDesc, "Error in %s line %d: DC variable %s " \
					"'value' count is wrong", 
					cur->doc->URL, xmlGetLineNo(cur), m_sName.c_str());

				throw CGEMErr(sErrDesc);
			}
		}
	}
}
