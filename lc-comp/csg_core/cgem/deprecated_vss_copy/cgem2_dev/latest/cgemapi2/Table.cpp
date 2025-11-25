//-----------------------------------------------------------------------------
//
//  Workfile:       Table.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/1/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    implementation of the Table class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/2/2007
//  Author:         Armen Margaryan
//  Comment:        Modifications, concerning with strchr() function
//                  in retrieveTableType and retrieveTableID functions.
//
//  Date:           19/6/2006
//  Author:         Armen Margaryan
//  Comment:        Exception specifications of all member functions are 
//                  changed from throw (CGEMErrCode) to throw (CGEMErr).
//
//  Date:           14/10/2005
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "Table.h"

using namespace cgem;

Table::Table(const char* pszTableType,
             const char* pszTableIdentifier,
             const std::list<CDataItem>& lstTableAttrs,
             const std::list<std::string>& lstColHeaders,
             const std::list<CDataItem>& lstRows,
             bool bReadOnly)
throw (CGEMErr)

{
    // init Table Type. Table Identifier, Object Specifier  
    m_sTableType = pszTableType;
    m_sTableID = pszTableIdentifier;
    makeObjSpec(pszTableType, pszTableIdentifier, m_sObjSpec);

    m_lstAttrs.assign(lstTableAttrs.begin(), lstTableAttrs.end());
    m_lstColHeaders.assign(lstColHeaders.begin(), lstColHeaders.end());
    m_lstRows.assign(lstRows.begin(), lstRows.end());
    
    m_bReadOnly = bReadOnly;
}

Table::~Table()
{
}

const char* Table::getTableType() const
{
    return m_sTableType.c_str();
}


const char* Table::getTableId() const
{
    return m_sTableID.c_str();
}


void Table::getAttrList(std::list<CDataItem>& lstAttrs) const
{
    lstAttrs.assign(m_lstAttrs.begin(), m_lstAttrs.end());
}


void Table::getColHdr(std::list<std::string>& lstColHeaders) const
{   
    lstColHeaders.assign(m_lstColHeaders.begin(), m_lstColHeaders.end());
}

void Table::setAttrList(const std::list<CDataItem>& lstAttrs)
throw (CGEMErr)
{
    if (m_bReadOnly)
    {
        throw CGEMErrCode("Unable to set attribute to the read-only table!",
        ERC_RO_ATTR_ACCESS_DENIED);
    }

    m_lstAttrs.assign(lstAttrs.begin(), lstAttrs.end());
}

const std::list<CDataItem>& Table::getRows() const
{
    return m_lstRows;
}

const std::list<std::string>& Table::getColHdrs() const
{
    return m_lstColHeaders;
}

bool Table::isReadOnly() const
{
    return m_bReadOnly;
}


unsigned int Table::getNumRows() const
{
    return m_lstRows.size();
}

unsigned int Table::getNumCols() const
{
    return m_lstColHeaders.size();
}

const char* Table::getObjSpec() const
{
    return m_sObjSpec.c_str();
}

void Table::addNewRows(const std::list<CDataItem>& lstNewRows)
throw (CGEMErr)
{
    if (m_bReadOnly)
    {
        throw CGEMErrCode("Add new rows to the read-only Table!", 
            ERC_RO_ATTR_ACCESS_DENIED);
    }
    m_lstRows.insert(m_lstRows.end(),
        lstNewRows.begin(), lstNewRows.end());
}

void Table::appendNewColumns(const std::list<std::string>& lstNewColHeaders,
                             const std::list<CDataItem>& lstNewRows)
throw (CGEMErr)
{
    if (m_bReadOnly)
    {
        throw CGEMErrCode("Append new column to the read-only table error!",
        ERC_RO_ATTR_ACCESS_DENIED);
    }

    m_lstColHeaders.insert(m_lstColHeaders.end(),
        lstNewColHeaders.begin(), lstNewColHeaders.end());

    unsigned int uiNumCols = m_lstColHeaders.size();

    std::list<CDataItem>::iterator itRow;
    std::list<CDataItem>::const_iterator itNewRow;

    try
    {
        for (itRow = m_lstRows.begin(), itNewRow = lstNewRows.begin();
             itRow != m_lstRows.end(); itRow++, itNewRow++)
        {
            CDataItem& diRow = *itRow;
            std::list<CDataItem> lstRowElements;
            CDataItem diRowElt;
            diRow.retrieveFirstDataItem(diRowElt,false);
            SECS_COUNT nLCount = diRowElt.GetFirstValue(SEMI_L);
            int i;
            for (i = 0; i < nLCount; i++)
            {
                diRow.retrieveNextDataItem(diRowElt,false);
                lstRowElements.push_back(diRowElt);
            }
        
            const CDataItem& diNewRow = *itNewRow;            
            CDataItem diNewRowElt;
            SECS_COUNT nLNewCount = diNewRow.GetFirstValue(SEMI_L);
            for (i = 0; i < nLNewCount; i++)
            {
                diNewRow.GetNextDataItem(diNewRowElt);
                lstRowElements.push_back(diNewRowElt);
            }
        
            CDataItem diNewTblRow;
            diNewTblRow.SetFirstValue(SEMI_L, NULL, uiNumCols);
            std::list<CDataItem>::iterator itTblRow;
            for (itTblRow = lstRowElements.begin(); 
                 itTblRow != lstRowElements.end(); 
                 itTblRow++)
            {
                diNewTblRow.SetNextDataItem(*itTblRow);
            }
            *itRow = diNewTblRow;
        }
    }
    catch (SECSError::SECS_error& errSECS) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Append table column error"
            " SECS_error: %s!", errSECS.ExDescription());
        throw CGEMErrCode(sErrDesc, ERC_ACTION_FAILED_ERRORS);
    }
}

void Table::replaceRows(const std::list<CDataItem>& lstNewRows)
throw (CGEMErr)
{
    if (m_bReadOnly)
    {
        throw CGEMErrCode("Replace read-only table rows error!",
            ERC_RO_ATTR_ACCESS_DENIED);
    }

    std::list<CDataItem>::const_iterator itNewRow;
    bool bUnknown_table_element = true;
    try
    {
        for (itNewRow = lstNewRows.begin(); itNewRow != lstNewRows.end(); 
             itNewRow++)
        {
            const CDataItem& diNewRow = *itNewRow;
            //amargary 10 Apr, 2006, commented out the line below
            //unused variable
            
            //SECS_COUNT nlNewCount = diNewRow.GetFirstValue(SEMI_L);
            diNewRow.GetFirstValue(SEMI_L);

            CDataItem diNewRowFirstElt;
            diNewRow.GetNextDataItem(diNewRowFirstElt);

            bUnknown_table_element = true;
            std::list<CDataItem>::iterator itRow;
            for (itRow = m_lstRows.begin(); itRow != m_lstRows.end(); itRow++)
            {
                CDataItem& diRow = *itRow;
                
                //amargary 10 Apr, 2006, commented out the line below
                //unused variable
                
                //SECS_COUNT nlCount = diRow.GetFirstValue(SEMI_L);
                
                diRow.GetFirstValue(SEMI_L);
                CDataItem diRowFirstElt;
                diRow.GetNextDataItem(diRowFirstElt);

                if (diNewRowFirstElt == diRowFirstElt)
                {
                    // replace row
                    *itRow = diNewRow;
                    bUnknown_table_element = false;
                    break;
                }
            }
            if (bUnknown_table_element)
            {
                throw CGEMErrCode("Unknown table element!", 
                    ERC_UNKNOWN_TABLE_ELEMENT);
            }
        }
    }
    catch (SECSError::SECS_error& errSECS) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Replace table rows error."
            " SECS_error: %s!", errSECS.ExDescription());
        throw CGEMErrCode(sErrDesc, ERC_ACTION_FAILED_ERRORS);
    }
}

void Table::replaceColumns(const std::list<std::string>& lstColHeaders,
                           const std::list<CDataItem>& lstNewRowVals)
throw (CGEMErr)
{
    if (m_bReadOnly)
    {
        throw CGEMErrCode("Replace read-only table columns error!",
        ERC_RO_ATTR_ACCESS_DENIED);
    }

    std::list<CDataItem>::iterator itRow;
    try
    {
        for (itRow = m_lstRows.begin(); itRow != m_lstRows.end(); itRow++)
        {
            CDataItem& diRow = *itRow;
            SECS_COUNT nlCount = diRow.GetFirstValue(SEMI_L);
       
            CDataItem diNewTblRow;
            diNewTblRow.SetFirstValue(SEMI_L, NULL, nlCount);

            std::list<std::string>::iterator itmColHeader;
            for (itmColHeader = m_lstColHeaders.begin(); 
                 itmColHeader != m_lstColHeaders.end();
                 itmColHeader++)
            {
                std::string smColHeader = *itmColHeader;
                CDataItem diRowElt;
                diRow.GetNextDataItem(diRowElt);

                bool bIsFound = false;
                std::list<CDataItem>::const_iterator itNewRow = 
                    lstNewRowVals.begin();
                const CDataItem& diNewRow = *itNewRow;
                //amargary 10 Apr, 2006, commented out the line below
                //unused variable
                
                //SECS_COUNT nlNewCount = diNewRow.GetFirstValue(SEMI_L);
                diNewRow.GetFirstValue(SEMI_L);

                std::list<std::string>::const_iterator itColHeader;
                for (itColHeader = lstColHeaders.begin(); 
                     itColHeader != lstColHeaders.end();
                     itColHeader++)
                {
                    const std::string& sColHeader = *itColHeader;
                    CDataItem diNewRowElt;
                    diNewRow.GetNextDataItem(diNewRowElt);
                    if (sColHeader.compare(smColHeader) == 0)
                    {
                        diNewTblRow.SetNextDataItem(diNewRowElt);
                        bIsFound = true;
                        break;
                    }
                }
                if (!bIsFound)
                    diNewTblRow.SetNextDataItem(diRowElt);
            }
            *itRow = diNewTblRow;
        }
    }
    catch (SECSError::SECS_error& errSECS) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Replace table columns error."
            " SECS_error: %s!", errSECS.ExDescription());
        throw CGEMErrCode(sErrDesc, ERC_ACTION_FAILED_ERRORS);
    }
}

void Table::getReqRows(const std::list<CDataItem>& lstReqRowsRef,
                       std::list<CDataItem>& lstReqRows)
throw (CGEMErr)
{
    lstReqRows.erase(lstReqRows.begin(), lstReqRows.end());
   
    std::list<CDataItem>::const_iterator itReqRowRef;
    bool bUnknown_table_element = true;
    try
    {
        for (itReqRowRef = lstReqRowsRef.begin();
             itReqRowRef != lstReqRowsRef.end();
             itReqRowRef++)
        {
            const CDataItem& diReqRow = *itReqRowRef;
            diReqRow.SetBeginforGetValue();
            CDataItem diReqRowFirstElt;
            diReqRow.GetNextDataItem(diReqRowFirstElt);

            bUnknown_table_element = true;
            std::list<CDataItem>::iterator itRow;
            for (itRow = m_lstRows.begin(); itRow != m_lstRows.end(); itRow++)
            {
                CDataItem& diRow = *itRow;
                //amargary 10 Apr, 2006, commented out the line below
                //unused variable
                
                //SECS_COUNT nlCount = diRow.GetFirstValue(SEMI_L);
                diRow.GetFirstValue(SEMI_L);

                CDataItem diRowFirstElt;
                diRow.GetNextDataItem(diRowFirstElt);
                if (diReqRowFirstElt == diRowFirstElt)
                {
                    lstReqRows.push_back(diRow);
                    bUnknown_table_element = false;
                    break;
                }
            }
            if (bUnknown_table_element)
            {
                throw CGEMErrCode("Unknown table element!", 
                    ERC_UNKNOWN_TABLE_ELEMENT);
            }
        }
    }
    catch (SECSError::SECS_error& errSECS) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Requested table row read error."
            " SECS_error: %s!", errSECS.ExDescription());
        throw CGEMErrCode(sErrDesc, ERC_ACTION_FAILED_ERRORS);
    }
}

void Table::getReqColumns(const std::list<std::string>& lstReqColsRef,
                          std::list<CDataItem>& lstReqRowVals)
throw (CGEMErr)
{
    SECS_COUNT nReqColumnCount = lstReqColsRef.size();
    std::list<CDataItem>::const_iterator itRow;
    bool bUnknown_table_element = true;
    try
    {
        for (itRow = m_lstRows.begin(); itRow != m_lstRows.end(); itRow++)
        {
            const CDataItem& diRow = *itRow;
            
            //amargary 10 Apr, 2006, commented out the line below
            //unused variable
            
            //SECS_COUNT nlCount = diRow.GetFirstValue(SEMI_L);
            diRow.GetFirstValue(SEMI_L);

            CDataItem diReqRow;
            diReqRow.SetFirstValue(SEMI_L, NULL, nReqColumnCount);

            bUnknown_table_element = true;
            SECS_COUNT nKnownColumnCount = 0;

            std::list<std::string>::const_iterator itmColHeader;
            for (itmColHeader = m_lstColHeaders.begin(); 
                itmColHeader != m_lstColHeaders.end();
                itmColHeader++)
            {
                const std::string smColHeader = *itmColHeader;
                CDataItem diNewRowElt;
                diRow.GetNextDataItem(diNewRowElt);

                std::list<std::string>::const_iterator itColHeader;
                for (itColHeader = lstReqColsRef.begin(); 
                    itColHeader != lstReqColsRef.end();
                    itColHeader++)
                {
                    const std::string sColHeader = *itColHeader;
                    if (sColHeader.compare(smColHeader) == 0)
                    {
                        diReqRow.SetNextDataItem(diNewRowElt);
                        nKnownColumnCount ++;
                        bUnknown_table_element = false;
                        break;
                    }
                }
            }
            if (nKnownColumnCount != nReqColumnCount)
            {
                throw CGEMErrCode("Unknown table element!", 
                ERC_UNKNOWN_TABLE_ELEMENT);
            }

            lstReqRowVals.push_back(diReqRow);
        }
    }
    catch (SECSError::SECS_error& errSECS) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Requested table column get error."
            " SECS_error: %s!", errSECS.ExDescription());
        throw CGEMErrCode(sErrDesc, ERC_ACTION_FAILED_ERRORS);
    }
}

void Table::addRow(const CDataItem& diTableRow)
throw (CGEMErr)
{
    if (m_bReadOnly)
    {
        throw CGEMErrCode("Unable to add row to the read-only table!", 
            ERC_RO_ATTR_ACCESS_DENIED); 
    }

    m_lstRows.push_back(diTableRow);
}

void Table::editRow(const CDataItem& diOldRow,
                    const CDataItem& diNewRow)
throw (CGEMErr)
{
    if (m_bReadOnly)
    {
        throw CGEMErrCode("Unable to edit row of the read-only table!",
            ERC_RO_ATTR_ACCESS_DENIED);
    }

    m_lstRows.remove(diOldRow);
    m_lstRows.push_back(diNewRow);
}

void Table::deleteRow(const CDataItem& diOldRow)
throw (CGEMErr)
{
    if (m_bReadOnly)
    {
        throw CGEMErrCode("Unable to delete row from the read-only table!", 
            ERC_RO_ATTR_ACCESS_DENIED);
    }
    m_lstRows.remove(diOldRow);
}


void Table::makeObjSpec(const char* pszTableType,
                        const char* pszTableID,
                        std::string& sObjSpec)
throw (CGEMErr)
{
    size_t uiIDLen = strlen(pszTableID);
    if (uiIDLen < 1 || uiIDLen > 80)
    {
        throw CGEMErrCode("Wrong object specifier!", 
            ERC_UNKNOWN_OBJ_IN_SPECIFIER);
    }
    
    sObjSpec.erase(sObjSpec.begin(), sObjSpec.end());
    
    //amargary 10 Apr, 2006
    //sObjSpec.swap(std::string());
    std::string(sObjSpec).swap(sObjSpec);

    format(sObjSpec, "%s:%s>", pszTableType, pszTableID);
}

void Table::retrieveTableType(const char* pszObjSpec,
                              std::string& sTableType)
throw (CGEMErr)
{
    const char* pszBegin = pszObjSpec;
    const char* pszEnd = strchr(pszObjSpec, ':');
    if (pszEnd)
        sTableType.assign(pszBegin, pszEnd - pszBegin);
    else
    {
        throw CGEMErrCode("Wrong table type!", ERC_UNKNOWN_OBJ_TYPE);
    }
}

void Table::retrieveTableID(const char* pszObjSpec,
                            std::string& sTableID)
throw (CGEMErr)
{
    bool bIsAssign = false;
    const char* pszBegin = strchr(pszObjSpec, ':');
    const char* pszEnd = strchr(pszObjSpec, '>');
    if (pszBegin && pszEnd)
    {
        pszBegin += 1;
        size_t nSize = pszEnd - pszBegin;
        if (nSize >= 1 && nSize <= 80)
        {
            sTableID.assign(pszBegin, pszEnd - pszBegin);
            bIsAssign = true;
        }
    }
    if (!bIsAssign)
    {
        throw CGEMErrCode("Wrong table identifier!", 
            ERC_UNKNOWN_OBJ_IN_SPECIFIER);
    }
}
