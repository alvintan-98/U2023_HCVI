#ifndef TableMgr_h_included
#define TableMgr_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       TableNgr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/10/2005 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    interface for the TableMgr class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemapi2.h"
#include "Table.h"
#include "CfgItemNVM.h"
#include "FileCatalog.h"

namespace cgem
{

class CGEMAPI2_API TableMgr
{
public:
    /**
    * Constructor.
    *
    * @param    pszRTPath pointer to zero terminated string represents
    *           the Runtime path.
    */
    TableMgr(const char* pszRTPath);

    /**
    * Destructor.
    */
    virtual ~TableMgr();

    /**
    * Constructor.
    *
    * @param    pszTableType pointer to zero terminated string represents
    *           the table type of the created table instance.
    *
    * @param    pszTableIdentifier pointer to zero terminated string represents
    *           the table type of the created table instance.
    *
    * @param    lstTableAttrs reference to list of table attributes, which are
    *           given as CDataItem object.
    * 
    * @param    lstColHeaders reference to list of the zero terminated strings, 
    *           which are represented the table column headers.
    * 
    * @param    lstTableRows reference to list of the table row elements which 
    *           are packed in the CDataItem object.
    * 
    * @param    bReadOnly access type of the table: true for read-only, false 
    *           for full access.
    */
    Table* createTable(const char* pszTableType,
        const char* pszTableIdentifier, 
        const std::list<CDataItem> lstTableAttrs, 
        const std::list<std::string>& lstColHeaders,
        const std::list<CDataItem>& lstTableRows, bool bReadOnly);

    /**
    * remove RW table
    * 
    * @param pszTableType pointer to zero terminated string represents
    * the table type of the erasable table instance.
    *
    * @param pszTableID pointer to the zero terminated string represents
    * the table identifier.
    */
    void remove(const char* pszTableType, const char* pszTableID);

    /**
    * Get tables amount
    */
    size_t  getTablesCount() const;

    bool isExist(const char* pszTableType, const char* pszTableID) const;

    /**
    * Get table by its type and ID.
    */   
    Table* getTable(const char* pszTableType, const char* pszTableID) const;

    /**
    * Get list of pointers to all tables.
    */   
    void getAllTables(std::list<Table*>& lstTable) const;

    /**
    * Update table.
    */
    void updateTable(const Table* pTable);

private:

    typedef std::map<std::string, Table*> MapObjSpec_Table;
    typedef std::pair<std::string, Table*> PairObjSpec_Table;

    typedef std::map<std::string, std::string> MapTable_NVM;
    typedef std::pair<std::string, std::string> PairTable_NVM;

    int createAllTables();

    Table* createTable(const char* pszNVMFileName);
    
    void cleanup();
    
    void getTableDataNVM(const char* pszObjSpec, std::string& sTableNVM) const;
    
    void makeTableNVMFileName(const char* pszTableType,
        const char* pszTableID, std::string& sTableDataNVMFileName) const;

    void updateTbl(const Table* pTable);

    void removeTbl(const std::string& sObjSpec);
    
    void addNVMFileNameToCatalog(const char* pszFileName);
    
//    void addNVMFileNameToCatalog(const std::string& sFileName)
//        throw (CGEMErr);

    void removeNVMFileNameFromCatalog(const char* pszFileName); //const std::string& sFileName);
   
    int setTableParams(const Table* pTable, CfgItemNVM* pnvmTable);
    
    void packTableParamDI(CDataItem& diValue, const char* pszParam) const;
    void packTableParamDI(CDataItem& diValue, bool& bParam) const;
    
    void unpackTableParamDI(const CDataItem& diValue, std::string& sTableParam) 
        const;
    void unpackTableParamDI(const CDataItem& diValue, bool& bTableParam) const;

    void packTableAttributes(CDataItem& diAttributes, 
        const std::list<CDataItem>& lstTableAttrs) const;
    void unpackTableAttributes(const CDataItem& diValue,
        std::list<CDataItem>& lstTableAttrs) const;

    void packTableColHdrDI(CDataItem& diColHdr,
        const std::list<std::string>& lstColHeaders) const;
    
    void unpackTableColHdrDI(const CDataItem& diColHdr,
        std::list<std::string>& lstColHeaders) const;

    std::string         m_sARAMS_RTPath;
    MapObjSpec_Table    m_mapTables;
    MapTable_NVM        m_mapTableNVM;
    FileCatalog*        m_pFCtlg;
};

};//namespace cgem

#endif  // #define TableMgr_h_included
