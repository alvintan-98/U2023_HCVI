#ifndef VarCfgItem_h_included
#define VarCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       VarCfgItem.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>

#include "libxml/parser.h"

#include "CGEMErr.h"
#include "strMisc.h"
#include "TypeDef.h"
#include "VarHelper.h"


/**
* Base class for GEM equipment configuration XML file variable section parsers.
*/
class VarCfgItem  
{
public:
	/**
    * Constructor.
    */
	VarCfgItem();

    /**
    * Destructor
    */    
	virtual ~VarCfgItem();

    /**
    * Gets the ID of a variable.
    *
    * @return   a unsigned integer, which represents ID of a variable.
    */
    VID getID() const 
    {
        return m_ID;
    }

    /**
    * Gets the type of a variable.
    *
    * @return   one of the following values: 
    *           cgEC, cgSV, cgDV, cgUNKNOWN_VAR
    */
    eGemVarType getVarType() const 
    {
        return m_VarType;
    }

    /**
    * Gets the name of a variable.
    *
    * @return   zero terminated string, which represents the name 
    *           of a variable.
    */
    const char* getName() const 
    {
        return m_sName.c_str();
    }

    /**
    * Gets the reference name of a variable.
    *
    * @return   zero terminated string, which represents the reference 
    *           name of a variable.
    */
    const char* getRefName() const 
    {
        return m_sRefName.c_str();
    }

    /**
    * Gets the access type of a variable.
    *
    * @return   eVarAccess access type.
    */
    eVarAccess getAccessType() const 
    {
        return m_AccessType;
    }

    /**
    * Gets the built type of a variable.
    *
    * @return   eVarBuilt access type.
    */
    eVarBuilt getBuiltType() const 
    {
        return m_BuiltType;
    }

    /**
    * Gets the data type of a variable.
    *
    * @return   eSEMISecsType data type.
    */
    eSEMISecsType getDataType() const 
    {
        return m_DataType;
    }

    /**
    * Gets the units of a variable.
    *
    * @return   zero terminated string, which represents the measurement 
    *           units of a variable.
    */
    const char* getUnits() const 
    {
        return m_sUnits.c_str();
    }

    /**
    * Gets the value of a variable.
    *
    * @return   zero terminated string, which represents the 
    *           value of a variable.
    */
    const CDataItem& getValue() const 
    {
        return m_diValue;
    }

    /**
    * Gets the minimum count of a variable.
    *
    * @return   the minimum count of a variable
    */
    SECS_COUNT getMinCount() const 
    {
        return m_Min;
    }

    /**
    * Gets the maximum count of a variable.
    *
    * @return   the maximum count of a variable
    */
    SECS_COUNT getMaxCount() const 
    {
        return m_Max;
    }

    /**
    * Sets the value of a variable.
    *
    * @param    pValue pointer to the memory buffer, contains the 
    *           variable value.
    *
    * @param    nCount number of elements in the memory buffer, contains the 
    *           variable value.
    *
    * @return   actual number of elements, stored as variable value.
    */
    SECS_COUNT setValue(const void* pValue, SECS_COUNT nCount)
    {
        return m_diValue.SetValue(m_DataType, pValue, nCount);
    }

    /**
    * Sets the value of a variable.
    *
    * @param    pValue pointer to the memory buffer, contains the 
    *           variable value.
    *
    * @param    nCount number of elements in the memory buffer, contains the 
    *           variable value.
    *
    * @return   actual number of elements, stored as variable value.
    */
    void setValue(const CDataItem& diValue)
    {
        m_diValue = diValue;
    }
    
protected:

    void init(const xmlNodePtr& XMLNode) throw (CGEMErr);

    bool validate();

    VID             m_ID;
    eGemVarType     m_VarType;
    std::string     m_sName;
    std::string     m_sRefName;
    eVarAccess      m_AccessType;
    eVarBuilt       m_BuiltType;
    eSEMISecsType   m_DataType; 
    std::string     m_sUnits;
    CDataItem       m_diValue;
    SECS_COUNT      m_Min;
    SECS_COUNT      m_Max;
};

#endif // #ifndef VarCfgItem_h_included
