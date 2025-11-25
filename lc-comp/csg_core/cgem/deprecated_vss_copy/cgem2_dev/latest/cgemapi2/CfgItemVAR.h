#ifndef CfgItemVAR_h_included
#define CfgItemVAR_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CfgItemVAR.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for GEM equipment configuration XML file  
//                  variable section parsers.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           13/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemapi2.h"
#include "libxml/parser.h"

namespace cgem
{

const char szPROP_VAR_ID[]          = "Id";
const char szPROP_VAR_REF_NAME[]    = "RefName";
const char szPROP_VAR_ACCESS_TYPE[] = "AccessType";
const char szPROP_VAR_BUILT_TYPE[]  = "BuiltType";
const char szPROP_VAR_DATA_TYPE[]   = "DataType";
const char szPROP_VAR_UNITS[]       = "Units";
const char szPROP_VAR_VALUE[]       = "Value";
const char szPROP_VAR_COUNT[]       = "Count";

class CGEMAPI2_API CfgItemVAR
{
public:

    /**
    * Constructor.
    */
    CfgItemVAR(void);

    /**
    * Destructor.
    */
    virtual ~CfgItemVAR(void);

    /**
    * Gets the ID of a variable.
    *
    * @return   a unsigned integer, which represents ID of a variable.
    */
    inline VID getID() const 
    {
        return m_ID;
    }

    /**
    * Gets the type of a variable.
    *
    * @return   one of the following values: 
    *           cgEC, cgSV, cgDV, cgUNKNOWN_VAR
    */
    inline eGemVarType getVarType() const 
    {
        return m_VarType;
    }

    /**
    * Gets the name of a variable.
    *
    * @return   zero terminated string, which represents the name 
    *           of a variable.
    */
    inline const char* getName() const 
    {
        return m_sName.c_str();
    }

    /**
    * Gets the reference name of a variable.
    *
    * @return   zero terminated string, which represents the reference 
    *           name of a variable.
    */
    inline const char* getRefName() const 
    {
        return m_sRefName.c_str();
    }

    /**
    * Gets the access type of a variable.
    *
    * @return   eVarAccess access type.
    */
    inline eVarAccess getAccessType() const 
    {
        return m_AccessType;
    }

    /**
    * Gets the built type of a variable.
    *
    * @return   eVarBuilt access type.
    */
    inline eVarBuilt getBuiltType() const 
    {
        return m_BuiltType;
    }

    /**
    * Gets the data type of a variable.
    *
    * @return   eSEMISecsType data type.
    */
    inline eSEMISecsType getDataType() const 
    {
        return m_DataType;
    }

    /**
    * Gets the units of a variable.
    *
    * @return   zero terminated string, which represents the measurement 
    *           units of a variable.
    */
    inline const char* getUnits() const 
    {
        return m_sUnits.c_str();
    }

    /**
    * Gets the value of a variable.
    *
    * @return   zero terminated string, which represents the 
    *           value of a variable.
    */
    inline const CDataItem& getValue() const 
    {
        return m_diValue;
    }

    /**
    * Gets the minimum count of a variable.
    *
    * @return   the minimum count of a variable
    */
    inline SECS_COUNT getMinCount() const 
    {
        return m_Min;
    }

    /**
    * Gets the maximum count of a variable.
    *
    * @return   the maximum count of a variable
    */
    inline SECS_COUNT getMaxCount() const 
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
    inline SECS_COUNT setValue(const void* pValue, SECS_COUNT nCount)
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
    inline void setValue(const CDataItem& diValue)
    {
        m_diValue = diValue;
    }

    /**
    * Gets GEM Variable type code by its string representation.
    *
    * @param    sVarType std::string, which represents the type 
    *           of GEM variable.
    *
    * @return   eGemVarType GEM variable type code.
    */
    static eGemVarType getVarTypeByName(const std::string& sVarType);

    /**
    * Gets GEM Variable type string representation by its code.
    *
    * @param    eGemVarType GEM variable type code.
    *   
    * @return   pointer to zero terminated string, which represents the 
    *           type of GEM variable.
    */
    static const char* getVarTypeDesc(eGemVarType VarType);

    /**
    * Gets GEM Variable data type code by its string representation.
    *
    * @param    sVarType std::string, which represents the data type 
    *           of GEM variable.
    *
    * @return   eSEMISecsType GEM variable data type code.
    */
    static eSEMISecsType getDataTypeByName(const std::string& sDataType);

    /**
    * Gets GEM Variable data type string representation by its code.
    *
    * @param    DataType GEM variable data type code.
    *   
    * @return   pointer to zero terminated string, which represents the 
    *           data type of GEM variable.
    */
    static const char* getDataTypeDesc(eSEMISecsType DataType);

    /**
    * Gets GEM Variable built type code by its string representation.
    *
    * @param    sVarType std::string, which represents the built type 
    *           of GEM variable.
    *
    * @return   eVarBuilt GEM variable built type code.
    */
    static eVarBuilt getBuiltTypeByName(const std::string& sBuiltType);

    /**
    * Gets GEM Variable built type string representation by its code.
    *
    * @param    BuiltType GEM variable built type code.
    *   
    * @return   pointer to zero terminated string, which represents the 
    *           built type of GEM variable.
    */
    static const char* getBuiltTypeDesc(eVarBuilt BuiltType);

    /**
    * Gets GEM Variable access type code by its string representation.
    *
    * @param    sAccessType std::string, which represents the access type 
    *           of GEM variable.
    *
    * @return   eVarAccess GEM variable access type code.
    */
    static eVarAccess getAccessTypeByName(const std::string& sAccessType);

    /**
    * Gets GEM Variable access type string representation by its code.
    *
    * @param    AccessType GEM variable access type code.
    *   
    * @return   pointer to zero terminated string, which represents the 
    *           access type of GEM variable.
    */
    static const char* getAccessTypeDesc(eVarAccess AccessType);

    /**
    * Converts string value to SECS Data item.
    *
    * @param    sValue string value to be converted to the CDataItem 
    *           SECS Data item format.
    *
    * @param    type value data type code.
    *
    * @param    di reference to CDateItem object, which contains 
    *           converted value 
    *   
    * @return   Number of items, successfully converted
    */
    static SECS_COUNT strToSECSDataItem(const std::string& sValue, 
        eSEMISecsType type, CDataItem& di) throw (CGEMErr);

    /**
    * Parses the '..' delimited string and convert the first value
    * to the Min numerical value and the second value to the 
    * Max numerical value. If the string length is 0, then Min = Max = 1.
    * If there is only one numerical value is determined, then 
    * Min = Max = [determined_numerical_value].
    *
    * @param    sValue string value to be parsed.
    *
    * @param    Min a SECS_COUNT value, which represents the Min 
    *           numerical value of sValue.
    *
    * @param    Max a SECS_COUNT value, which represents the Max 
    *           numerical value of sValue.
    */
    static void strToMinMax(const std::string& sValue, 
        SECS_COUNT& Min, SECS_COUNT& Max);

protected:

    void parseVARGeneric(const xmlNodePtr& XMLNode) throw (CGEMErr);

    //static SECS_A strToSECS_A(const char* pszValue);
    static SECS_B strToSECS_B(const char* pszValue);
    static SECS_I1 strToSECS_I1(const char* pszValue);
    static SECS_I2 strToSECS_I2(const char* pszValue);
    static SECS_I4 strToSECS_I4(const char* pszValue);
    static SECS_I8 strToSECS_I8(const char* pszValue);
    static SECS_U1 strToSECS_U1(const char* pszValue);
    static SECS_U2 strToSECS_U2(const char* pszValue);
    static SECS_U4 strToSECS_U4(const char* pszValue);
    static SECS_U8 strToSECS_U8(const char* pszValue);
    static SECS_F4 strToSECS_F4(const char* pszValue);
    static SECS_F8 strToSECS_F8(const char* pszValue);
    static SECS_BOOL strToSECS_BOOL(const char* pszValue);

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

}; //namespace cgem

#endif // #ifndef CfgItemVAR_h_included
