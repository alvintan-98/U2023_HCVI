//-----------------------------------------------------------------------------
//
//  Workfile:       strMisc.cpp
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
//  Description:    String miscellaneous operations.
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

#ifdef _WIN32
    #include <windows.h>
#else
    #include <stdarg.h>
#endif

#include "strMisc.h"
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

/**
* Default value of buffer size, used to keep the formatted string.
*/
#define FORMAT_START_SIZE 256

void format(std::string& sResult, const char* pszFmt, ...) 
{
    va_list argList;
    va_start(argList, pszFmt);
    
    vformat(sResult, pszFmt, argList);

    va_end(argList);
}

void vformat(std::string& sResult,  const char* pszFmt, va_list argList) 
{
    char* pszBuf = NULL;
    int iCount = 0;
    int iTrySize = FORMAT_START_SIZE;
            
    //it is possible to perform more precise calculation of buffer
    //size needed to keep the formatted string, however we will just
    //increase the buffer twice on each iteration until we succeed 
    //with vsnprintf

    if((pszBuf = (char*)malloc(iTrySize)) != NULL)
    {
        #ifdef WIN32
           
            while (1) 
            {
                iCount = _vsnprintf(pszBuf, iTrySize, pszFmt, argList);
            
                if (iCount > -1)
                {
                    break;
                }
                
                // we are going to try a bigger buffer 
                iTrySize *= 2;
               
                if((pszBuf = (char*)realloc(pszBuf, iTrySize + 1)) == NULL)
                {
                    iCount = 0;
                    break;
                }
            }

        #else

            while (1) 
            {
                iCount = vsnprintf(pszBuf, iTrySize, pszFmt, argList);
                
                if(iCount > -1 && iCount < iTrySize)
                {
                    break;
                }
                if (iCount > -1)
                {
                    //for glibc 2.1 and higher
                    iTrySize = iCount + 1;
                }
                else
                {
                    //for glibc until 2.0.6
                    iTrySize *= 2;
                }

                if((pszBuf = (char*)realloc(pszBuf, iTrySize + 1)) == NULL)
                {
                   iCount = 0;
                   break;
                }
            }

        #endif
    }

    if (pszBuf)
    {
        sResult = std::string(pszBuf, iCount);
        free(pszBuf);
    }
}


size_t tokenize(const std::string& sInString,
                      const std::string& sDelimiter,
                      std::vector<std::string>& vecTokens)
{
    vecTokens.clear();
    
    std::string  sTemp;
    std::string  sCopyInString = sInString;

    while (sCopyInString.find(sDelimiter, 0) != std::string::npos)
    { 
        size_t pos = sCopyInString.find(sDelimiter, 0); 

        //get the token
        sTemp = sCopyInString.substr(0, pos);     

        //erase it
        sCopyInString.erase(0, pos + 1);          

        //store it in array
        vecTokens.push_back(sTemp);                
    }

    //last token remains, store it also
    vecTokens.push_back(sCopyInString);
    
    return vecTokens.size();
}


void toLowerStr(const std::string& sStringIn,
				std::string& sStringOut)
{
	size_t iSize = sStringIn.size();
	sStringOut.erase();
	sStringOut.reserve(iSize);
	
	for (size_t i = 0 ; i < iSize; i++)
	{
		sStringOut += tolower(sStringIn[i]);
	}
}
void toUpperStr(const std::string& sStringIn,
				std::string& sStringOut)
{
	size_t iSize = sStringIn.size();
	sStringOut.erase();
	sStringOut.reserve(iSize);

    for (size_t i = 0 ; i < iSize; i++)
	{
		sStringOut  += toupper(sStringIn[i]);
	}
}

std::string str2hex(const std::string& sStr)
{
    std::string sRet;

    //the output string size is 2 times more than input
    //because each char will be transformed to 2 hexadecimal chars
    sRet.reserve(sStr.size() * 2);

    unsigned char ch = 0;
    char chHex[3] = {0};

    for(size_t i = 0; i < sStr.size(); ++i)
    {
        ch = sStr[i];
        sprintf(chHex, "%.02X", ch);
        sRet += chHex;
    }
    return sRet;
}

std::string hex2str(const std::string& sHex)
{
    std::string sRet;

    std::string::size_type iPos = 
        sHex.find_first_not_of("0123456789ABCDEFabcdef");

    if(iPos != std::string::npos)
    {
        //if string contains some non-hexadecimal chars 
        return sRet;
    }

    //the output string size is 2 times less than input
    //because each 2 hex chars will be transformed to 1 chars
    sRet.reserve(sHex.size() / 2 + 1);

    unsigned char ch = 0;
    char chHex[3] = {0};
    char* pszStop = NULL;

    for(size_t i = 0; i < sHex.size(); i = i + 2)
    {
        chHex[0] = sHex[i];
        chHex[1] = sHex[i + 1];
        ch = (unsigned char)strtol(chHex, &pszStop, 16);
        sRet += ch;
    }
    return sRet;
}

bool str2int(const std::string& sVal, int& iVal)
{
    if(!(isdigit(sVal[0]) || 
        sVal[0] == '+' || sVal[0] == '-'))
    {
        return false;
    }

    for (size_t i = 1; i < sVal.size(); ++i)
    {
        if(!isdigit(sVal[i]))
        {
            return false;
        }
    }

    char* pszZero = NULL;
    int iValTemp = (int)strtol(sVal.c_str(), &pszZero, 10);
    if(iValTemp == 0 && sVal != "0")
    {
        return false;
    }

    iVal = iValTemp;
    return true;
}

bool str2uint(const std::string& sVal, unsigned int& uiVal)
{
    for (size_t i = 0; i < sVal.size(); ++i)
    {
        if(!isdigit(sVal[i]))
        {
            return false;
        }
    }

    char* pszZero = NULL;
    unsigned int uiValTemp = (unsigned int)strtoul(sVal.c_str(), &pszZero, 10);
    if(uiValTemp == 0 && sVal != "0")
    {
        return false;
    }

    uiVal = uiValTemp;
    return true;
}

bool str2long(const std::string& sVal, signed int& lVal)
{
    if(!(isdigit(sVal[0]) || 
        sVal[0] == '+' || sVal[0] == '-'))
    {
        return false;
    }

    for (size_t i = 1; i < sVal.size(); ++i)
    {
        if(!isdigit(sVal[i]))
        {
            return false;
        }
    }

    char* pszZero = NULL;
    signed int lValTemp = strtol(sVal.c_str(), &pszZero, 10);
    if(lValTemp == 0 && sVal != "0")
    {
        return false;
    }

    lVal = lValTemp;
    return true;
}

bool str2ulong(const std::string& sVal, unsigned int& ulVal)
{
    for (size_t i = 0; i < sVal.size(); ++i)
    {
        if(!isdigit(sVal[i]))
        {
            return false;
        }
    }

    char* pszZero = NULL;
    unsigned int ulValTemp = strtoul(sVal.c_str(), &pszZero, 10);
    if(ulValTemp == 0 && sVal != "0")
    {
        return false;
    }

    ulVal = ulValTemp;
    return true;
}
