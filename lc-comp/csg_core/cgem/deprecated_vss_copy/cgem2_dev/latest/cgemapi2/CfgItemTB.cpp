//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemTB.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/1/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file  
//                  TB(Tables) section parser.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/1/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "CfgItemTB.h"

const char szPROP_TB_TYPE[]         = "Type";
const char szPROP_TB_ID[]           = "Id";
const char szITEM_ATTRS[]           = "ATTRS";
const char szITEM_ATTR[]            = "ATTR";
const char szPROP_ATTR_NAME[]       = "Name";
const char szPROP_ATTR_VALUE[]      = "Value";
const char szPROP_ATTR_TYPE[]       = "DataType";
const char szPROP_ATTR_COUNT[]      = "Count";
const char szITEM_COLS[]            = "COLS";
const char szITEM_COL[]             = "COL";
const char szPROP_COL_NAME[]        = "Name";
const char szPROP_COL_TYPE[]        = "DataType";
const char szPROP_COL_COUNT[]       = "Count";
const char szITEM_ROWS[]            = "ROWS";
const char szITEM_ROW[]             = "ROW";
const char szITEM_TBELT[]           = "TBELT";
const char szPROP_TBELT_VALUE[]     = "Value";

using namespace cgem;

CfgItemTB::CfgItemTB(const xmlNodePtr& XMLNode) 
throw (CGEMErr)
{
    char* pszData = NULL;

    //get type
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)szPROP_TB_TYPE);
    m_sType = pszData;
    xmlFree(pszData);
    pszData = NULL;

    //get id
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar*)szPROP_TB_ID);
    m_sId = pszData;
    xmlFree(pszData);
    pszData = NULL;

    try
    {
        xmlNodePtr cur = XMLNode->xmlChildrenNode;
        while (cur != NULL)
        {
            if ((!xmlStrcmp(cur->name, (const xmlChar*)szITEM_ATTRS))) 
            {
                parseAttrs(cur);
            }
            else if ((!xmlStrcmp(cur->name, (const xmlChar*)szITEM_COLS))) 
            {
                parseCols(cur);
            }
            else if ((!xmlStrcmp(cur->name, (const xmlChar*)szITEM_ROWS))) 
            {
                parseRows(cur);
            }
            cur = cur->next;
        }
    }
    catch(CGEMErr& GErr)
    {
        xmlFree(pszData);
        pszData = NULL;

        std::string sErrDesc;
        format(sErrDesc, "Error: TB '%s' '%s' param(s) error: %s!", 
            m_sType.c_str(), m_sId.c_str() , GErr.what());
        throw CGEMErr(sErrDesc);   
    }
}

CfgItemTB::~CfgItemTB()
{

}


void CfgItemTB::parseAttrs(const xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar*)szITEM_ATTR))) 
        {
            char* pszData = NULL;
             
            try
            {
                //read and validate ATTRID
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_ATTR_NAME);
                std::string sAttrID(pszData);
                validateOBJTYPE(sAttrID);
                xmlFree(pszData);
                pszData = NULL;

                //read data type
                eSEMISecsType type;
            
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_ATTR_TYPE);
                type = CfgItemVAR::getDataTypeByName(pszData);
                xmlFree(pszData);
                pszData = NULL;
           
                //read and convert attribute's min max fields
                SECS_COUNT iMin = 0;
                SECS_COUNT iMax = 0;

                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_ATTR_COUNT);
                CfgItemVAR::strToMinMax(pszData, iMin, iMax);
                xmlFree(pszData);
                pszData = NULL;
        
                //read and convert attribute's value    
                CDataItem diValue;
            
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_ATTR_VALUE);
                CfgItemVAR::strToSECSDataItem(pszData, type, diValue);
                xmlFree(pszData);
                pszData = NULL;

                //validate attribute value
                validateValue(sAttrID, diValue, iMin, iMax);

                CDataItem diAttr;

                diAttr.SetFirstValue(SEMI_L, NULL, 2);
                diAttr.SetNextValue(SEMI_A, sAttrID.c_str(), sAttrID.length());
                diAttr.SetNextDataItem(diValue);

                m_lstAttrs.push_back(diAttr);
            }
            catch (CGEMErr)
            {
                xmlFree(pszData);
                pszData = NULL;
                throw;
            }

        }
        cur = cur->next;
    }
}

void CfgItemTB::parseCols(const xmlNodePtr& XMLNode) 
throw (CGEMErr)
{
    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar*)szITEM_COL))) 
        {
            char* pszData = NULL;
            ColHdr colHdr;

            try
            {
                //read and validate name
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_COL_NAME);
                colHdr.m_sColName = pszData;
                validateCOLHDR(colHdr.m_sColName);
                xmlFree(pszData);
                pszData = NULL;

                //read data type
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_COL_TYPE);
                colHdr.m_type = CfgItemVAR::getDataTypeByName(pszData);
                xmlFree(pszData);
                pszData = NULL;
           
                //read and convert cols' min max fields
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_COL_COUNT);
                CfgItemVAR::strToMinMax(pszData, colHdr.m_iMin, colHdr.m_iMax);
                xmlFree(pszData);
                pszData = NULL;
        
                m_vecColHdr.push_back(colHdr);
                m_lstCols.push_back(colHdr.m_sColName);
            }
            catch (CGEMErr)
            {
                xmlFree(pszData);
                pszData = NULL;
                throw;
            }
        }
        cur = cur->next;
    }
}

void CfgItemTB::parseRows(const xmlNodePtr& XMLNode) 
throw (CGEMErr)
{
    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar*)szITEM_ROW))) 
        {
            parseRow(cur);            
        }
        cur = cur->next;
    }
}

void CfgItemTB::parseRow(const xmlNodePtr& XMLNode) 
throw (CGEMErr)
{
    xmlNodePtr cur = XMLNode->xmlChildrenNode;
    size_t iCol = 0;
    
    std::list<CDataItem> lstRow;
    
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar*)szITEM_TBELT))) 
        {
            char* pszData = NULL;
            if(iCol < m_lstCols.size())
            {
                //read and convert row element value    
                CDataItem diValue;
                
                ColHdr& colHdr = m_vecColHdr[iCol++];
            
                pszData = (char*)xmlGetProp(cur, (const xmlChar*)szPROP_TBELT_VALUE);
                CfgItemVAR::strToSECSDataItem(pszData, colHdr.m_type, diValue);
                xmlFree(pszData);
                pszData = NULL;   

                //validate attribute value
                validateValue("TBELT", diValue, colHdr.m_iMin, colHdr.m_iMax);

                lstRow.push_back(diValue);
            }
            else
            {
                throw CGEMErr("Row elements count exceeds columns count limit!");
            }
        }
        cur = cur->next;
    }

    //row element count should be exactly equal to columns count.
    if(iCol != m_lstCols.size())
    {
        throw CGEMErr("Row elements count is less than columns count!");
    }

    CDataItem diRow;
    diRow.SetFirstValue(SEMI_L, NULL, iCol);

    std::list<CDataItem>::iterator iter;
    for(iter = lstRow.begin(); iter != lstRow.end(); ++iter)
    {
        diRow.SetNextDataItem((*iter));
    }

    m_lstRows.push_back(diRow);
}

void CfgItemTB::validateOBJIDTYPE(const std::string& sObjIDType) 
throw (CGEMErrCode)
{
    const size_t nLen = sObjIDType.length();

    //2. the first or last position can not be space char
    if(sObjIDType[0] == 0x20 || sObjIDType[nLen - 1] == 0x20)
    {
        std::string sErrDesc;
        format(sErrDesc, "The value is incorrect,"
            " space char found at the begin or end: '%s'!", 
            sObjIDType.c_str());
        throw CGEMErrCode(sErrDesc, ERC_PARAMS_IMPROPERLY_SPECIFIED);
    }

    //3. restricted to the characters from 0x20 through 0x7E, 
    //   excluding the following characters: 
    //   the "greater than" symbol ">", 
    //   the colon ":", 
    //   the question mark "?", 
    //   the asterisk "*", and the tilde "~".
    for(size_t i = 0; i < nLen; ++i)
    {
        if(sObjIDType[i] < 0x20 ||
            sObjIDType[i] > 0x7E ||
            sObjIDType[i] == '>' ||
            sObjIDType[i] == ':' ||
            sObjIDType[i] == '?' ||
            sObjIDType[i] == '*' ||
            sObjIDType[i] == '~')
        {
            std::string sErrDesc;
            format(sErrDesc, "Value is incorrect, one or more forbidden"
                " symbols found: '%s'!", 
                sObjIDType.c_str());
            throw CGEMErrCode(sErrDesc, ERC_PARAMS_IMPROPERLY_SPECIFIED);
        }
    }
}

void CfgItemTB::validateOBJTYPE(const std::string& sObjType)
throw (CGEMErrCode)
{
    const size_t nLen = sObjType.length();

    //validate according to SEMI E39 OBJTYPE format
    //1. length should not exceed 40 symbols
    if(nLen == 0 || nLen > 40 )
    {
        std::string sErrDesc;
        format(sErrDesc, "OBJTYPE length is incorrect: '%s'!", 
            sObjType.c_str());
        throw CGEMErrCode(sErrDesc, ERC_PARAMS_IMPROPERLY_SPECIFIED);
    }

    validateOBJIDTYPE(sObjType);
    
}

void CfgItemTB::validateOBJID(const std::string& sObjID)
throw (CGEMErrCode)
{
    const size_t nLen = sObjID.length();

    //validate according to SEMI E39 OBJTYPE format
    //1. length should not exceed 80 symbols
    if(nLen == 0 || nLen > 80 )
    {
        std::string sErrDesc;
        format(sErrDesc, "OBJID length is incorrect: '%s'!", 
            sObjID.c_str());
        throw CGEMErrCode(sErrDesc, ERC_PARAMS_IMPROPERLY_SPECIFIED);
    }

    validateOBJIDTYPE(sObjID);

}

void CfgItemTB::validateATTRID(const std::string& sAttrID) 
throw (CGEMErrCode)
{
    const size_t nLen = sAttrID.length();

    //validate according to SEMI E39 ATTRID format
    //1. length should not exceed 40 symbols
    if(nLen == 0 || nLen > 40 )
    {
        std::string sErrDesc;
        format(sErrDesc, "ATTRID length is incorrect: '%s'!", 
            sAttrID.c_str());
        throw CGEMErrCode(sErrDesc, ERC_PARAMS_IMPROPERLY_SPECIFIED);
    }

    validateOBJIDTYPE(sAttrID);
}

void CfgItemTB::validateCOLHDR(const std::string& sColHdrID) 
throw (CGEMErrCode)
{
    const size_t nLen = sColHdrID.length();

    //validate according to SEMI E5 COLHDR format
    if(nLen < 1 || nLen > 20 )
    {
        std::string sErrDesc;
        format(sErrDesc, "COLHDR length is incorrect: '%s'!", 
            sColHdrID.c_str());
        throw CGEMErrCode(sErrDesc, ERC_PARAMS_IMPROPERLY_SPECIFIED);
    }
}

void CfgItemTB::validateValue(const std::string& sValueName,
                              const CDataItem& di, 
                              int iMin, 
                              int iMax) 
throw (CGEMErr)
{
    if(di.GetDataType() != SEMI_L)
    {
        if(iMin == iMax)
        {
            //Check default and value counts to be equal to m_Min
            if(di.GetCount() != iMax)
            {
                std::string sErrDesc;
                format(sErrDesc, "value '%s' count is wrong!", 
                    sValueName.c_str());

                throw CGEMErr(sErrDesc);
            }
        }
        else
        {
            if(di.GetCount() < iMin || di.GetCount() > iMax)
            {
                std::string sErrDesc;
                format(sErrDesc, "value '%s' count is wrong!", 
                    sValueName.c_str());
                throw CGEMErr(sErrDesc);
            }
        }
    }  
}
