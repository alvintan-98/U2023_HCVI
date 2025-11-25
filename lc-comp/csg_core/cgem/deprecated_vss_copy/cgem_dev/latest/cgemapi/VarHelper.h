#ifndef VarHelper_h_included
#define VarHelper_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       VarHelper.h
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
//  Description:    GEM variables related data types, definitions and
//                  helper functions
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "secsapi.h"
#include "CGEMErr.h"
#include <string>

#ifdef WIN32
    #ifdef CGEMAPI_EXPORTS
        #define CGEMAPI_API __declspec(dllexport)
    #else
        #define CGEMAPI_API __declspec(dllimport)
    #endif
#else
    #define CGEMAPI_API
#endif

/**
* GEM Variable type
*/
enum eGemVarType 
{
	/**
	* EC - Equipment Constant
	*/
    cgEC, 
	
	/**
	* SV - Status Variable
	*/
    cgSV, 

	/**
	* DV - Data Variable
	*/
    cgDV,

	/**
	* Unknown GEM variable type
	*/
    cgUNKNOWN_VAR,
};

/**
* GEM Variable access type, cgPUBLIC variables are 'visible'
* for the host system
*/
enum eVarAccess  
{
	/**
	* Public object that can be accessed by Host
	*/
    cgPUBLIC, 

	/**
	* Private object that can be accessed by Equipment
	*/
    cgPRIVATE,

	/**
	* Unknown object access type
	*/
    cgUNKNOWN_ACCESS,
};

/**
* GEM Variable built type, cgBUILTIN variables are required by
* GEM standard
*/
enum eVarBuilt   
{
	/**
	* Built-in to CGEM object (strictly required)
	*/
    cgBUILTIN, 

	/**
	* User-defined object
	*/
    cgUSERDEF,

	/**
	* Unknown built type of object
	*/
    cgUNKNOWN_BUILT,
};

/**
* GEM variables helper class
*/
class CGEMAPI_API VarHelper  
{
public:

    /**
    * Gets GEM Variable type code by its string representation.
    *
    * @param    sVarType std::string, which represents the type 
	*			of GEM variable.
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
	*			type of GEM variable.
    */
    static const char* getVarTypeDesc(eGemVarType VarType);

	/**
    * Gets GEM Variable data type code by its string representation.
    *
    * @param    sVarType std::string, which represents the data type 
	*			of GEM variable.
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
	*			data type of GEM variable.
    */
    static const char* getDataTypeDesc(eSEMISecsType DataType);
    
	/**
    * Gets GEM Variable built type code by its string representation.
    *
    * @param    sVarType std::string, which represents the built type 
	*			of GEM variable.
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
	*			built type of GEM variable.
    */
    static const char* getBuiltTypeDesc(eVarBuilt BuiltType);
    
	/**
    * Gets GEM Variable access type code by its string representation.
    *
    * @param    sAccessType std::string, which represents the access type 
	*			of GEM variable.
    *
    * @return   eVarAccess GEM variable access type code.
    */
    static eVarAccess getAccessTypeByName(const std::string& sAccessType);

	/**
    * Gets GEM Variable acess type string representation by its code.
    *
    * @param    AccessType GEM variable access type code.
    *	
    * @return   pointer to zero terminated string, which represents the 
	*			access type of GEM variable.
    */
    static const char* getAccessTypeDesc(eVarAccess AccessType);
    
	/**
    * Converts string value to SECS Data item.
    *
    * @param    sValue string value to be converted to the CDataItem 
	*			SECS Data item format.
	*
	* @param    type value data type code.
	*
	* @param    di reference to CDateItem object, which contains 
	*			converted value 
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

private:
    static SECS_A strToSECS_A(const char* pszValue);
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
};

#endif // #ifndef VarHelper_h_included

