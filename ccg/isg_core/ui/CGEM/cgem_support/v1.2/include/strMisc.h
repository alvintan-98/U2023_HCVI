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
//  Modification history:
//
//  Date:           15/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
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

#ifdef _WIN32
    #include <windows.h>
#else
    #include <stdarg.h>
#endif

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
* @param    sInString refererence to std::string, that should be tokenized.
*
* @param    sDelimiter refererence to std::string, that contains the 
*           delimiter substring.
*
* @param    vecTokens reference to std::vector of std::string's, which
*           contains tokens of the given string.
*
* @return   the number of tokens in the string.
*/
unsigned int CGEM_STR_API tokenize(const std::string& sInString,
                                  const std::string& sDelimiter,
                                  std::vector<std::string>& vecTokens);

/**
* pritnf like formatting of std::string.
*
* @param    sResult refererence to std::string object, that should be formatted.
*
* @param    pszFmt zero terminated string represents the format control string.
*
* @param    ... optional arguments.
*/
void CGEM_STR_API format(std::string& sResult,const char* pszFmt, ...);

void vformat(std::string& sResult, const char* pszFmt, va_list argList);

#endif //#ifndef strMisc_h_included

