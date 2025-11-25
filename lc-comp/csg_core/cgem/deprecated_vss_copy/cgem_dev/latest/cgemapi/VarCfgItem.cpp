//-----------------------------------------------------------------------------
//
//  Workfile:       VarCfgItem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           23/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for GEM equipment configuration XML file  
//                  variable section parsers.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           23/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------


#include "VarCfgItem.h"


VarCfgItem::VarCfgItem()
{
    m_VarType = cgUNKNOWN_VAR;            
}

VarCfgItem::~VarCfgItem()
{

}

void VarCfgItem::init(const xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    try
    {
        char* pszStop = NULL;
        char* pszData = NULL;

        //reading and converting Variable ID filed
        pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)"Id");
        m_ID = strtoul(pszData, &pszStop, 10);

        xmlFree(pszData);

        //reading and converting Variable RefName field
        pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)"RefName");
        m_sRefName = pszData;

        xmlFree(pszData);

        //reading and converting Variable Access type field
        pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)"AccessType");
        m_AccessType = VarHelper::getAccessTypeByName(pszData);

        xmlFree(pszData);

        //reading and converting Variable Built type field
        pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)"BuiltType");
        m_BuiltType = VarHelper::getBuiltTypeByName(pszData);

        xmlFree(pszData);
    
        //reading and converting Variable DataType type field
        pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)"DataType");
        m_DataType = VarHelper::getDataTypeByName(pszData);

        xmlFree(pszData);

        //reading and converting Variable units field
        pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)"Units");
        m_sUnits = pszData;

        xmlFree(pszData);
        
        //reading and converting Variable value field
        pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)"Value");
        VarHelper::strToSECSDataItem(pszData, m_DataType, m_diValue);

        xmlFree(pszData);
        
        
        //reading and converting Variable min max fields
        pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)"Count");
        VarHelper::strToMinMax(pszData, m_Min, m_Max);   

        xmlFree(pszData);
    }
    catch(...)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error in %s line %d: variable " \
            "param(s) error", XMLNode->doc->URL, xmlGetLineNo(XMLNode));

        throw CGEMErr(sErrDesc);   
    }

    if (!validate())
    {
        std::string sErrDesc;
        format(sErrDesc, "Error in %s line %d: variable " \
            "param(s) validation error", XMLNode->doc->URL, 
            xmlGetLineNo(XMLNode));

        throw CGEMErr(sErrDesc);
    }
}

bool VarCfgItem::validate()
{
    //currently no validation performed
    return true;
}
