#ifndef CfgItemTB_h_included
#define CfgItemTB_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemTB.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CfgItemVAR.h"

namespace cgem
{

class CGEMAPI2_API CfgItemTB  
{
public:
    
    /**
    * Constructor.
    *
    * @param    XMLNode reference to xmlNodePtr object, which represents the 
    *           current node in configuration file.
    *
    * @throws   CGEMErr exception.
    */
	CfgItemTB(const xmlNodePtr& XMLNode) throw (CGEMErr);

    /**
    * Destructor
    */
	virtual ~CfgItemTB();

    /**
    * Gets the table type.
    *
    * @return   string, which represents the table type.
    */
    inline const std::string& getType() const
    {
        return m_sType;
    }

    /**
    * Gets the table identifier.
    *
    * @return   string, which represents the table identificator.
    */
    inline const std::string& getId() const
    {
        return m_sId;
    }

    /**
    * Gets the list of table attributes.
    *
    * @return   list of table attributes, where each attribute 
    *           represented as a CDataItem object. Each CDataItem object
    *           contains a list of two elements: attribute id (name) and
    *           attribute value.
    */
    inline const std::list<CDataItem>& getAttrs() const
    {
        return m_lstAttrs;
    }

    /**
    * Gets the list of table column definitions.
    *
    * @return   list of strings, which represents the table column names.
    */
    inline const std::list<std::string>& getCols() const
    {
        return m_lstCols;
    }

    /**
    * Gets the list of table rows.
    *
    * @return   list of table rows, where each row
    *           represented as a CDataItem object. Each CDataItem object
    *           contains a list of table elements and the list size is equal
    *           to number of table columns.
    */
    inline const std::list<CDataItem>& getRows() const
    {
        return m_lstRows;
    }

    /**
    * Validates the OBJTYPE to conform SEMI E39 requirements.
    *
    * @param    string, which represents the OBJTYPE text
    */
    static void validateOBJTYPE(const std::string& sObjType) throw (CGEMErrCode);

    /**
    * Validates the table's OBJID to conform SEMI E39 requirements.
    *
    * @param    string, which represents the OBJID text
    */
    static void validateOBJID(const std::string& sObjID) throw (CGEMErrCode);

    /**
    * Validates the ATTRID to conform SEMI E39 requirements.
    *
    * @param    string, which represents the ATTRID text
    */
    static void validateATTRID(const std::string& sAttrID) throw (CGEMErrCode);

    /**
    * Validates the table's COLHDR to conform SEMI E5 requirements.
    *
    * @param    string, which represents the COLHDR text
    */
    static void validateCOLHDR(const std::string& sColHdrID) throw (CGEMErrCode);

private:

    struct ColHdr 
    {
        std::string     m_sColName;   
        eSEMISecsType   m_type;
        int             m_iMin;
        int             m_iMax;
    };

    void parseAttrs(const xmlNodePtr& XMLNode) throw (CGEMErr);
    void parseCols(const xmlNodePtr& XMLNode) throw (CGEMErr);
    void parseRows(const xmlNodePtr& XMLNode) throw (CGEMErr);
    void parseRow(const xmlNodePtr& XMLNode) throw (CGEMErr);

    void validateValue(const std::string& sValueName,
        const CDataItem& di, int iMin, int iMax) throw (CGEMErr);
   
    static void validateOBJIDTYPE(const std::string& sObjIDType) throw (CGEMErrCode);

    std::string             m_sType;
    std::string             m_sId;
    std::list<CDataItem>    m_lstAttrs;
    std::list<std::string>  m_lstCols;
    std::list<CDataItem>    m_lstRows;
    std::vector<ColHdr>     m_vecColHdr;
};

};

#endif // #ifndef CfgItemTB_h_included
