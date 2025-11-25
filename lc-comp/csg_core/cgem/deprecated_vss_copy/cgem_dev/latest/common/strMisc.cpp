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

#include "strMisc.h"

/**
* Default value of buffer size, used to keeep the formatted string.
*/
#define FORMAT_START_SIZE 128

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


unsigned int tokenize(const std::string& sInString,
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
