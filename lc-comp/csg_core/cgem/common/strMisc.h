#ifndef strMisc_h_included
#define strMisc_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       strMisc.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           15/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    String miscellaneous operations
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
// 
//	Date:           22/03/2006
//  Author:         Astghik Barseghyan
//  Comment:        Adding functions toLowerStr, toUpperStr.
//
//	Date:           12/06/2006
//  Author:         Armen Margaryan
//  Comment:        Functions str2hex, hex2str, str2int, str2uint
//                  have been added.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #pragma warning (disable : 4786)
#endif

#include <string>
#include <vector>
#include <stdio.h>

#ifdef WIN32
    #ifdef CGEM_STR_EXPORTS
        #define CGEM_STR_API __declspec(dllexport)
    #else
        #define CGEM_STR_API
    #endif
#else
    #define CGEM_STR_API
#endif

/**
* Finds all tokens in the string delimited by fixed substring.
*
* @param    sInString reference to std::string, that should be tokenized.
*
* @param    sDelimiter reference to std::string, that contains the 
*           delimiter substring.
*
* @param    vecTokens reference to std::vector of std::string's, which
*           contains tokens of the given string.
*
* @return   the number of tokens in the string.
*/
size_t CGEM_STR_API tokenize(const std::string& sInString,
                                   const std::string& sDelimiter,
                                   std::vector<std::string>& vecTokens);

/**
* pritnf like formatting of std::string.
*
* @param    sResult reference to std::string object, that should be formatted.
*
* @param    pszFmt zero terminated string represents the format control string.
*
* @param    ... optional arguments.
*/
void CGEM_STR_API format(std::string& sResult,const char* pszFmt, ...);

void vformat(std::string& sResult, const char* pszFmt, va_list argList);


/**
* Converts the given string to lowercase.
*
* @param    sStringIn the source string to convert to lowercase.
*
* @param    sStringOut the reference to std::string object that contains the result
*
*/
void toLowerStr(const std::string& sStringIn,
				std::string& sStringOut);

/**
* Converts the given string to uppercase.
*
* @param    sStringIn the source string to convert to upper.
*
* @param    sStringOut the reference to std::string object that contains the result
*
*/
void toUpperStr(const std::string& sStringIn,
				std::string& sStringOut);

/**
* Converts the given hexadecimal string to ASCII string.
*
* @param    sHex the source string to convert to ASCII.
*
* @return   the std::string object that contains the result.
*
*/
std::string hex2str(const std::string& sHex);

/**
* Converts the given ASCII string to hexadecimal string.
*
* @param    sStr the source string to convert to HEX.
*
* @return   the std::string object that contains the result.
*
*/
std::string str2hex(const std::string& sStr);

/**
* Converts the given std::string to int.
*
* @param    sVal the source string to convert to int.
*
* @param    iVal the converted value if function returns true, 
*           otherwise not changed.
*
* @return   true if the given string is converted to integer, 
*           false otherwise.
*/
bool str2int(const std::string& sVal, int& iVal);

/**
* Converts the given std::string to unsigned int.
*
* @param    sVal the source string to convert to unsigned int.
*
* @param    iVal the converted value if function returns true, 
*           otherwise not changed.
*
* @return   true if the given string is converted to integer, 
*           false otherwise.
*/
bool str2uint(const std::string& sVal, unsigned int& uiVal);

/**
* Converts the given std::string to long.
*
* @param    sVal the source string to convert to long.
*
* @param    lVal the converted value if function returns true, 
*           otherwise not changed.
*
* @return   true if the given string is converted to longeger, 
*           false otherwise.
*/
bool str2long(const std::string& sVal, long& lVal);

/**
* Converts the given std::string to unsigned int.
*
* @param    sVal the source string to convert to unsigned int.
*
* @param    ulVal the converted value if function returns true, 
*           otherwise not changed.
*
* @return   true if the given string is converted to longeger, 
*           false otherwise.
*/
bool str2ulong(const std::string& sVal, unsigned long& ulVal);

#endif //#ifndef strMisc_h_included

