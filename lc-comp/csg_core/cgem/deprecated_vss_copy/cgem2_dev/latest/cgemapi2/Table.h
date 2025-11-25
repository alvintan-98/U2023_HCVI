#ifndef Table_h_included
#define Table_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       Table.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/10/2005 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    interface for the Table class.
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

namespace cgem
{

enum eTableParam
{
    TableType = 0, 
    TableID, 
    TableAttrs,
    TableColHdr,
    TableAccess
};

//#pragma pack(show)
//////////////////////////////////////////////////////////////////////////
class CGEMAPI2_API Table  
{
public:
    /**
    * Constructor.
    *
    * @param pszTableType pointer to zero terminated string represents
    * the table type of the created table instance.
    *
    * @param pszTableIdentifier pointer to zero terminated string represents
    * the table type of the created table instance.
    *
    * @param lstTableAttrs reference to list of table attributes, which are
    * given as CDataItem object.
    * 
    * @param lstColHeaders reference to list of the zero terminated strings, 
    * which are represented the table column headers.
    * 
    * @param lstRows reference to list of the table row elements which are
    * packed in the CDataItem object.
    */
    Table(const char* pszTableType, const char* pszTableIdentifier,
          const std::list<CDataItem>& lstTableAttrs,
          const std::list<std::string>& lstColHeaders,
          const std::list<CDataItem>& lstRows, bool bReadOnly) 
          throw (CGEMErr);

    /**
    * Destructor.
    */
    virtual ~Table();

    /**
    * get TableType table parameter.
    *
    * @return pointer to zero-terminated string which contents TableType 
    * table type parameter
    */
    const char* getTableType() const;

    /**
    * get TableID table parameter.
    *
    * @return pointer to zero-terminated string which contents TableID 
    * table identifier parameter.
    */
    const char* getTableId() const;

    /**
    * Get list of CDataItem objects of Table attributes.
    *
    * @param    lstAttrs reference to the list of CDataItem objects of Table
    * attributes.
    */
    void getAttrList(std::list<CDataItem>& lstAttrs) const;

    void getColHdr(std::list<std::string>& lstColHeaders) const;

    void setAttrList(const std::list<CDataItem>& lstAttrs) throw (CGEMErr);

    /**
    * New rows (add)
    */
    void addNewRows(const std::list<CDataItem>& lstRows) throw (CGEMErr);
    
    /**
    * New columns (append)
    */
    void appendNewColumns(const std::list<std::string>& lstNewColHeaders,
        const std::list<CDataItem>& lstNewRows) throw (CGEMErr);
    
    /** 
    * Replace existing rows
    */
    void replaceRows(const std::list<CDataItem>& lstNewRows) throw (CGEMErr);

    /** 
    * Replace existing columns
    */
    void replaceColumns(const std::list<std::string>& lstColHeaders,
        const std::list<CDataItem>& lstNewRowVals) throw (CGEMErr);;

    void getReqRows(const std::list<CDataItem>& lstReqRowsRef,
        std::list<CDataItem>& lstReqRows) throw (CGEMErr);
    
    void getReqColumns(const std::list<std::string>& lstReqColsRef,
        std::list<CDataItem>& lstReqRowVals) throw (CGEMErr);;


    const std::list<CDataItem>& getRows() const;

    const std::list<std::string>& getColHdrs() const;

    unsigned int getNumRows() const;

    unsigned int getNumCols() const;

    bool isReadOnly() const;

    const char* getObjSpec() const;

    void addRow(const CDataItem& diTableRow) throw (CGEMErr);

    void editRow(const CDataItem& pdiOldRow, const CDataItem& pdiNewRow) 
        throw (CGEMErr);

    void deleteRow(const CDataItem& pdiRow) throw (CGEMErr);
   
    static void makeObjSpec(const char* pTableType,const char* pTableID,
        std::string& sObjSpec) throw (CGEMErr);

    /**
    * retrieve Table Type by its Object specifier
    */
    static void retrieveTableType(const char* pObjSpec, 
        std::string& sTableType) throw (CGEMErr);
    /**
    * retrieve Table identifier by its Object specifier
    */
    static void retrieveTableID(const char* pObjSpec, std::string& sTableID)
        throw (CGEMErr);

private:
    bool                    m_bReadOnly;
    std::string             m_sTableType;
    std::string             m_sTableID;
    std::string             m_sObjSpec;
    std::list<CDataItem>    m_lstAttrs;
    std::list<std::string>  m_lstColHeaders;
    std::list<CDataItem>    m_lstRows;
};
}; //namespace cgem

#endif  // #define Table_h_included
