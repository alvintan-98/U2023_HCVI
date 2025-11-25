//-----------------------------------------------------------------------------
//
//  Workfile:       TableMgr.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/10/2005 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    implementation for the TableMgr class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/5/2007
//  Author:         Armen Margaryan
//  Comment:        Table NVM file names are now using "hex" form, 
//                  which allows using of non forbidden symbols such as 
//                  "/\" within a file name.
//
//  Date:           3/5/2007
//  Author:         Armen Margaryan
//  Comment:        Correction of problem caused by wrong operations in case if 
//                  table update passes unsuccessfully in createTable() 
//                  Table NVM file name is now removed from FileCatalog if 
//                  update fails.
//
//  Date:           3/5/2007
//  Author:         Armen Margaryan
//  Comment:        Correction of memory leak(s) in TableMgr ctor caused by 
//                  exception that may be thrown after FileCatalog object 
//                  creation.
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


#include "TableMgr.h"


#define _MAX_FLD            256
#define EQUIP_TBL_DIR       "equipTBL"
#define TBL_CTLG            "!table.nvm"

using namespace cgem;

TableMgr::TableMgr(const char* pszRTPath)
throw (CGEMErr)
{
    format(m_sARAMS_RTPath, "%s/%s", pszRTPath, EQUIP_TBL_DIR);
    
    std::string sNVMCatalogue;
    format(sNVMCatalogue, "%s/%s", m_sARAMS_RTPath.c_str(), TBL_CTLG);
    
    m_pFCtlg = new FileCatalog(sNVMCatalogue);
    try
    {
        m_pFCtlg->compact();
        createAllTables();
    }
    catch(...)
    {
        delete m_pFCtlg;
        m_pFCtlg = NULL;

        throw;
    }
}

TableMgr::~TableMgr(void)
{
    cleanup();
    delete m_pFCtlg;
}

int TableMgr::createAllTables()
throw (CGEMErr)
{
    std::list<std::string> lstFNames;
    try
    {
        m_pFCtlg->getAll(lstFNames);
    }
    catch(CGEMErr& GErr)
    {
        throw CGEMErrCode(GErr.what(), ERC_ACTION_FAILED_ERRORS);
    }
    std::list<std::string>::iterator it;
    for (it = lstFNames.begin(); it != lstFNames.end(); it++)
    {
        createTable((*it).c_str());
    }
    return lstFNames.size();
}

Table* TableMgr::createTable(const char* pszNVMFileName)
throw (CGEMErr)
{
    Table* pTable = NULL;
    
    CfgItemNVM tableDataNVM(pszNVMFileName);
    VID ulItemsCount = tableDataNVM.getItemsCount();
    if (ulItemsCount < 3)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to create table from file %s!", 
            pszNVMFileName);
        throw CGEMErrCode(sErrDesc, ERC_ACTION_FAILED_ERRORS);
    }

    try
    {
        CDataItem diValue;
        // get table type
        tableDataNVM.getItem(TableType, diValue);
        std::string sTableType;
        unpackTableParamDI(diValue, sTableType);
        const char* pszTableType = sTableType.c_str();

        // get table id
        diValue.SetBeginforSetValue();
        tableDataNVM.getItem(TableID, diValue);
        std::string sTableID;
        unpackTableParamDI(diValue, sTableID);
        const char* pszTableID = sTableID.c_str();

        // get attributes
        diValue.SetBeginforSetValue();
        tableDataNVM.getItem(TableAttrs, diValue);
        std::list<CDataItem> lstTableAttrs;
        unpackTableAttributes(diValue, lstTableAttrs);

        // get column definition
        diValue.SetBeginforSetValue();
        tableDataNVM.getItem(TableColHdr, diValue);
        std::list<std::string>  lstColHeaders;
        unpackTableColHdrDI(diValue, lstColHeaders);

        // get access type
        diValue.SetBeginforSetValue();
        tableDataNVM.getItem(TableAccess, diValue);
        bool bAccessType = false;
        unpackTableParamDI(diValue, bAccessType);
        //diValue.GetFirstValue(SEMI_BOOL, &bAccessType);

        std::list<CDataItem> lstTableRows;
        for (VID vid = TableAccess + 1; vid < ulItemsCount; vid++)
        {
            diValue.SetBeginforSetValue();
            tableDataNVM.getItem(vid, diValue);
            lstTableRows.push_back(diValue);
        }
    
        pTable = new Table(pszTableType, pszTableID, lstTableAttrs,
                           lstColHeaders, lstTableRows, bAccessType);

        std::string sObjSpec = pTable->getObjSpec();
        
        m_mapTables.insert(MapObjSpec_Table::value_type(sObjSpec, pTable));
                
        m_mapTableNVM.insert(MapTable_NVM::value_type(sObjSpec, pszNVMFileName));
    }
    catch (CGEMErr& excErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to create table from '%s' file, %s!", 
            pszNVMFileName, excErr.what());
        throw CGEMErrCode(sErrDesc, ERC_ACTION_FAILED_ERRORS);
    }

    return pTable;
}

Table* TableMgr::createTable(const char* pszTableType,
                             const char* pszTableID,
                             const std::list<CDataItem> lstTableAttrs,
                             const std::list<std::string>& lstColHeaders,
                             const std::list<CDataItem>& lstTableRows,
                             bool bReadOnly)
throw (CGEMErr)
{
    std::string sObjSpec;
    Table::makeObjSpec(pszTableType, pszTableID, sObjSpec);

    bool bExist = isExist(pszTableType, pszTableID);
    if (bExist)
    {
        if (bReadOnly)
        {
            //remove read-only table to create again.
            removeTbl(sObjSpec);
        }
        else
        {
            //do not create existing "not read-only" table
            throw CGEMErrCode("The table already exists!", 
                ERC_OBJ_IDENTIFIER_IN_USE);
        }
    }

    Table* pTable = new Table(pszTableType, pszTableID, lstTableAttrs,
        lstColHeaders, lstTableRows, bReadOnly);    //throw (CGEMErr)

    // insert Table 
    if (pTable)
    {
        // generate NVM file name and insert it in catalog
        std::string sTableNVMFile;
        makeTableNVMFileName(pszTableType, pszTableID, sTableNVMFile);

        if (!bReadOnly)
        {
            //add NVM File Name to Catalog
            addNVMFileNameToCatalog(sTableNVMFile.c_str());

            m_mapTableNVM.insert(MapTable_NVM::value_type(sObjSpec, 
                sTableNVMFile));
        }

        m_mapTables.insert(MapObjSpec_Table::value_type(sObjSpec, pTable));
        
        if (!bReadOnly)
        {
            try
            {
                updateTbl(pTable);
            }
            catch (CGEMErrCode) 
            {
                //add NVM File Name to Catalog
                removeNVMFileNameFromCatalog(sTableNVMFile.c_str());

                m_mapTableNVM.erase(sObjSpec);
                m_mapTables.erase(sObjSpec);
                delete pTable;
                throw;
            }
        }
    }
    return pTable;
}


void TableMgr::makeTableNVMFileName(const char* pszTableType, 
                                    const char* pszTableID,
                                    std::string& sTableDataNVMFileName) const
{
    std::string sTableTypeHex = str2hex(pszTableType);
    std::string sTableIDHex = str2hex(pszTableID);

    format(sTableDataNVMFileName, "%s/%s_%s.nvm",
        m_sARAMS_RTPath.c_str(), sTableTypeHex.c_str(), sTableIDHex.c_str());
}

void TableMgr::addNVMFileNameToCatalog(const char* pszFileName)
throw (CGEMErr)
{
    try
    {
        //add NVM File Name to Catalog
        m_pFCtlg->add(pszFileName);
    }
    catch(CGEMErr& GErr)
    {
        throw CGEMErrCode(GErr.what(), ERC_ACTION_FAILED_ERRORS);
    }
}

void TableMgr::removeNVMFileNameFromCatalog(const char* pszFileName)
throw (CGEMErr)
{
    try
    {
        // remove table NVM File Name from Catalog and directory
        m_pFCtlg->remove(pszFileName);

        FileCatalog fcTemp(pszFileName);
        std::list<std::string> lstFNames;
        fcTemp.getAll(lstFNames);
        std::list<std::string>::iterator itF;
        for (itF = lstFNames.begin(); itF != lstFNames.end(); itF++)
        {
            File::remove((*itF).c_str());
        }
        File::remove(pszFileName);
    }
    catch(CGEMErr& GErr)
    {
        throw CGEMErrCode(GErr.what(), ERC_ACTION_FAILED_ERRORS);
    }
}

void TableMgr::remove(const char* pszTableType,
                      const char* pszTableID)
throw (CGEMErr)
{
    Table* pTable = getTable(pszTableType, pszTableID);
    
    if (pTable->isReadOnly())
    {
        throw CGEMErrCode("Unable to remove read-only table!", 
            ERC_RO_ATTR_ACCESS_DENIED);
    }

    std::string sObjSpec;
    Table::makeObjSpec(pszTableType, pszTableID, sObjSpec);

    removeTbl(sObjSpec);
}

void TableMgr::removeTbl(const std::string& sObjSpec)
throw (CGEMErr)
{
    MapObjSpec_Table::iterator itTbl = m_mapTables.find(sObjSpec);
    MapTable_NVM::iterator itNVM =  m_mapTableNVM.find(sObjSpec);

    Table* pTable = (*itTbl).second;

    m_mapTables.erase(sObjSpec);

    std::string sNVMFileName = (itNVM->second);
    m_mapTableNVM.erase(sObjSpec);

    delete pTable;

    // remove table NVM File Name from Catalog and directory
    removeNVMFileNameFromCatalog(sNVMFileName.c_str());
}


void TableMgr::cleanup()
{
    MapObjSpec_Table::iterator itObj;
    for (itObj = m_mapTables.begin(); itObj != m_mapTables.end(); itObj++)
    {
        Table* pTable = itObj->second;
        delete pTable;
    }

    m_mapTables.clear();
    m_mapTableNVM.clear();
}

size_t TableMgr::getTablesCount() const
{
    return m_mapTables.size();
}

void TableMgr::getTableDataNVM(const char* pszObjSpec,
                               std::string& sTableNVM) const
throw (CGEMErr)
{
    MapTable_NVM::const_iterator it = m_mapTableNVM.find(pszObjSpec);
    if (it != m_mapTableNVM.end())
    {
        sTableNVM = it->second;
    }
    else
    {
        throw CGEMErr("Table NVM does not exist!");
    }
}


bool TableMgr::isExist(const char* pszTableType,
                       const char* pszTableID) const
throw (CGEMErr)
{
    std::string sObjSpec;
    Table::makeObjSpec(pszTableType, pszTableID, sObjSpec);
    MapObjSpec_Table::const_iterator it = m_mapTables.find(sObjSpec);
    if (it == m_mapTables.end())
        return false;
    return true;
}

Table*  TableMgr::getTable(const char* pszTableType,
                           const char* pszTableID) const
throw (CGEMErr)
{
    std::string sObjSpec;
    Table::makeObjSpec(pszTableType, pszTableID, sObjSpec);

    MapObjSpec_Table::const_iterator it = m_mapTables.find(sObjSpec);
    if (it == m_mapTables.end())
    {
        throw CGEMErrCode("The table does not exist!", ERC_UNKNOWN_OBJ_INSTANCE);
    }

    return it->second;
}

void TableMgr::getAllTables(std::list<Table*>& lstTable) const
{
    MapObjSpec_Table::const_iterator it;
    for (it = m_mapTables.begin(); it != m_mapTables.end(); it++)
    {
        lstTable.push_back(it->second);
    }
}

int TableMgr::setTableParams(const Table* pTable, CfgItemNVM* pnvmTable)
throw (CGEMErr)
{
    try
    {
        CDataItem diValue;
        const char* pszTableType = pTable->getTableType();
        packTableParamDI(diValue, pszTableType);
        pnvmTable->addItem(TableType, diValue);

        const char* pszTableID = pTable->getTableId();
        packTableParamDI(diValue, pszTableID);
        pnvmTable->addItem(TableID, diValue);

        //std::string sAttrName;
        std::list<CDataItem> lstTableAttrs;
        pTable->getAttrList(lstTableAttrs);
        CDataItem diAttributes;
        packTableAttributes(diAttributes, lstTableAttrs);
        pnvmTable->addItem(TableAttrs, diAttributes);

        std::list<std::string> lstTColHeaders;
        pTable->getColHdr(lstTColHeaders);
        packTableColHdrDI(diValue, lstTColHeaders);
        pnvmTable->addItem(TableColHdr, diValue);

        bool bReadOnly = pTable->isReadOnly();
        packTableParamDI(diValue, bReadOnly);
        pnvmTable->addItem(TableAccess, diValue);
    }
    catch (CGEMErr& ) 
    {
        throw CGEMErr("Unable to set table parameters!");
    }

    return 5;
}

void TableMgr::updateTable(const Table* pTable) 
throw (CGEMErr)
{
    if (pTable->isReadOnly())
    {
        throw CGEMErrCode("Unable to remove read-only table!", 
            ERC_RO_ATTR_ACCESS_DENIED);
    }

    updateTbl(pTable);
}


void TableMgr::updateTbl(const Table* pTable)
throw (CGEMErr)
{
    try
    {
        const char* pszObjSpec = pTable->getObjSpec();
        std::string sTableNVM;
        getTableDataNVM(pszObjSpec, sTableNVM);

        CfgItemNVM* pnvmTable = new CfgItemNVM(sTableNVM);

        pnvmTable->removeAllItems();

        VID vID = setTableParams(pTable, pnvmTable);
        
        std::list<CDataItem> lstTblRows = pTable->getRows();
        std::list<CDataItem>::const_iterator it;
        for (it = lstTblRows.begin(); it != lstTblRows.end(); it++)
        {
            pnvmTable->addItem(vID++, *it);
        }
        delete pnvmTable;
    }
    catch(CGEMErr& GErr)
    {
        throw CGEMErrCode(GErr.what(), ERC_ACTION_FAILED_ERRORS);
    }
}

void TableMgr::packTableParamDI(CDataItem& diValue,
                                const char* pszParam) const
throw (CGEMErr)
{
    try
    {
        diValue.SetFirstValue(SEMI_A, pszParam, strlen(pszParam));
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to pack table parameter."
            " SECS_error: %s!", SErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}

void TableMgr::packTableParamDI(CDataItem& diValue,
                                bool& bParam) const
throw (CGEMErr)
{
    try
    {
        diValue.SetFirstValue(SEMI_BOOL, &bParam, 1);
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to pack table parameter."
            " SECS_error: %s!", SErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}

void TableMgr::unpackTableParamDI(const CDataItem& diValue,
                                  std::string& sTableParam) const
throw (CGEMErr)
{
    try
    {
        SECS_COUNT nCount = diValue.GetCount();
        char* pszValue = new char[nCount + 1];
        nCount = diValue.GetFirstValue(SEMI_A, pszValue);
        
        //amargary 10 Apr, 2006
        //pszValue[nCount] = NULL;
        pszValue[nCount] = '\0';

        sTableParam = pszValue;
        delete[] pszValue;
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to unpack table parameter."
            " SECS_error: %s!", SErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}

void TableMgr::unpackTableParamDI(const CDataItem& diValue,
                                  bool& bTableParam) const
throw (CGEMErr)
{
    try
    {
        diValue.GetFirstValue(SEMI_BOOL, &bTableParam);
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to unpack table parameter."
            " SECS_error: %s!", SErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}

void TableMgr::packTableAttributes(CDataItem& diAttributes,
                                   const std::list<CDataItem>& lstTableAttrs) const
throw (CGEMErr)
{
    try
    {
        unsigned int uiNumAttrs = lstTableAttrs.size();
        diAttributes.SetFirstValue(SEMI_L, NULL, uiNumAttrs);

        std::list<CDataItem>::const_iterator it;
        for (it = lstTableAttrs.begin(); it != lstTableAttrs.end(); it++)
        {
            const CDataItem& diValue = *it;
            diAttributes.CatDataItem(&diValue);
        }
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to pack table attributes."
            " SECS_error: %s!", SErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}

void TableMgr::unpackTableAttributes(const CDataItem& diValue,
                                     std::list<CDataItem>& lstTableAttrs) const
throw (CGEMErr)
{
    try
    {
        unsigned int uiNumAttrs = diValue.GetFirstValue(SEMI_L);
        for (unsigned int ui = 0; ui < uiNumAttrs; ui++)
        {
            CDataItem diAttrValue;
            diValue.GetNextDataItem(diAttrValue);

            lstTableAttrs.push_back(diAttrValue);
        }
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to unpack table attributes."
            " SECS_error: %s!", SErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}

void TableMgr::packTableColHdrDI(CDataItem& diColHdr,
                                 const std::list<std::string>& lstColHeaders) const
throw (CGEMErr)
{
    // <L c			/* # of column definitions  */
    //   <L 2			L 3
    //	   <A "Code">	  <A "ID">		/* <COLHDR1> */
    //	   <A "Text">	  <A "Indicator">	/* <COLHDR2> */
    //	 >				  <A "Text">		/* <COLHDR3> */
    // >
    // column definitions
    try
    {
        size_t uiNumCols = lstColHeaders.size();
        diColHdr.SetFirstValue(SEMI_L, NULL, uiNumCols);
        std::list<std::string>::const_iterator it;
        for (it = lstColHeaders.begin(); it != lstColHeaders.end(); it++)
        {
            std::string sColHdr = *it;
            diColHdr.SetNextValue(SEMI_A, sColHdr.c_str(), sColHdr.size());
        }
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to pack table ColHdr parameter."
            " SECS_error: %s!", SErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}

void TableMgr::unpackTableColHdrDI(const CDataItem& diColHdr,
                                   std::list<std::string>& lstColHeaders) const
throw (CGEMErr)
{
    try
    {
        char pszValue[_MAX_FLD + 1];
        SECS_COUNT nColumns = diColHdr.GetFirstValue(SEMI_L);
        std::string sColHdr;
        lstColHeaders.clear();
        for (int i = 0; i < nColumns; i ++)
        {
            SECS_COUNT nCount = diColHdr.GetNextValue(SEMI_A, pszValue);
            //amargary 10 Apr, 2006
            //pszValue[nCount] = NULL;
            pszValue[nCount] = '\0';
            
            sColHdr = pszValue;
            lstColHeaders.push_back(sColHdr);
        }
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to unpack table ColHdr parameter."
            "SECS_error: %s!", SErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}




//////////////////////////////////////////////////////////////////////////
//Table* TableMgr::createTable(const char* pszTableType,
//                             const char* pszTableID,
//                             const std::list<CDataItem> lstTableAttrs,
//                             const std::list<std::string>& lstColHeaders,
//                             const std::list<CDataItem>& lstTableRows,
//                             bool bReadOnly)
//                             throw (CGEMErr)
//{
//    std::string sObjSpec;
//    Table::makeObjSpec(pszTableType, pszTableID, sObjSpec);
//
//    bool bExist = isExist(pszTableType, pszTableID);
//    if (bExist)
//    {
//        if (bReadOnly)
//        {
//            //remove read-only table to create again.
//            removeTbl(sObjSpec);
//        }
//        else
//        {
//            //do not create existing "not read-only" table
//            throw CGEMErrCode("The table already exists!", 
//                ERC_OBJ_IDENTIFIER_IN_USE);
//        }
//    }
//
//    Table* pTable = new Table(pszTableType, pszTableID, lstTableAttrs,
//        lstColHeaders, lstTableRows, bReadOnly);
//
//    // insert Table 
//    if (pTable)
//    {
//        // generate NVM file name and insert it in catalog
//        std::string sTableNVMFile;
//        makeTableNVMFileName(pszTableType, pszTableID, sTableNVMFile);
//
//        //add NVM File Name to Catalog
//        addNVMFileNameToCatalog(sTableNVMFile.c_str());
//
//        m_mapTables.insert(MapObjSpec_Table::value_type(sObjSpec, pTable));
//
//        m_mapTableNVM.insert(MapTable_NVM::value_type(sObjSpec, sTableNVMFile));
//
//        try
//        {
//            updateTbl(pTable);
//        }
//        catch (CGEMErrCode) 
//        {
//            m_mapTableNVM.erase(sObjSpec);
//            m_mapTables.erase(sObjSpec);
//            delete pTable;
//            throw;
//        }
//    }
//    return pTable;
//}
