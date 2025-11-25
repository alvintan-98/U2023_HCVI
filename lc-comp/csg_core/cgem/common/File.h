#ifndef File_h_included
#define File_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       File.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        8/6/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    File manipulation.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           8/6/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #pragma warning (disable : 4290)

    #include <stdlib.h>
   
    #define _POSIX_
    #include <limits>

    #ifdef PATH_MAX
    #undef PATH_MAX
    #endif
    #define PATH_MAX 4096
#endif

#include <cassert>
#include <string>
#include <stdio.h>
#include <string.h>
#include "CGEMErr.h"

#ifndef WIN32
    #include <libgen.h>
    #include <limits.h>
#endif

namespace cgem
{

class File
{
public:
    inline File(const char* pszFileName, 
        const char* pszAttr)
        : m_sFileName(pszFileName)
    {
        assert(pszFileName != NULL);

        m_pFile = fopen(pszFileName, pszAttr);    
        if(m_pFile == NULL)
        {
            char szErrDesc[PATH_MAX + 1] = {0};
            sprintf(szErrDesc, "Error: file %s open error!", 
                m_sFileName.c_str());
            throw CGEMErr(szErrDesc);
        }
    }

    inline ~File()
    {
        fflush(m_pFile);
        fclose(m_pFile);
    }

    static inline bool isExist(const char* pszFileName)
    {
        assert(pszFileName != NULL);
        FILE* pFile = fopen(pszFileName, "rb");
        if(pFile)
        {
            fclose(pFile);
            return true;
        }
        return false;
    }

    inline size_t read(void* buffer, size_t size, 
        size_t count)
    {
        size_t ret = fread(buffer, size, count, m_pFile);
        if(ret == 0)
        {
            char szErrDesc[PATH_MAX + 1] = {0};
            sprintf(szErrDesc, "Error: file %s read error!", 
                m_sFileName.c_str());
            throw CGEMErr(szErrDesc);
        }
        return ret;
    }

    inline size_t write(const void* buffer, size_t size, 
        size_t count)
    {
        size_t ret = fwrite(buffer, size, count, m_pFile);
        if(ret != count)
        {
            char szErrDesc[PATH_MAX + 1] = {0};
            sprintf(szErrDesc, "Error: file %s write error!", 
                m_sFileName.c_str());
            throw CGEMErr(szErrDesc);
        }
        return ret;
    }

    inline signed int getCurPos()
    {
        signed int lPos = ftell(m_pFile);
        if (lPos == -1L)
        {
            char szErrDesc[PATH_MAX + 1] = {0};
            sprintf(szErrDesc, "Error: file %s positioning error!", 
                m_sFileName.c_str());
            throw CGEMErr(szErrDesc);
        }
        return lPos;
    }

    inline void seekTo(signed int offset, int origin)
    {
        if(fseek(m_pFile, offset, origin) != 0)
        {
            char szErrDesc[PATH_MAX + 1] = {0};
            sprintf(szErrDesc, "Error: file %s positioning error!", 
                m_sFileName.c_str());
            throw CGEMErr(szErrDesc);
        }
    }
    
    inline int isEOF()
    {
        return feof(m_pFile);
    }

    static inline signed int getSize(const char* pszFileName)
    {
        assert(pszFileName != NULL);
        if(isExist(pszFileName))
        {
            File file(pszFileName, "rb");
            file.seekTo(0L, SEEK_SET);
            file.seekTo(0L, SEEK_END);
            return file.getCurPos();
        }
        else
        {
            return 0;
        }
    }

    static void rename(const char* pszFileNameFrom, 
        const char* pszFileNameTo)
    {
        assert(pszFileNameFrom != NULL);
        assert(pszFileNameTo != NULL);

        int iRet = ::rename(pszFileNameFrom, pszFileNameTo);
        if(iRet != 0)
        {
            char szErrDesc[PATH_MAX + 1] = {0};
            sprintf(szErrDesc, "Error: file %s positioning error!", 
                pszFileNameFrom);
            throw CGEMErr(szErrDesc);
        }
    }

    static void remove(const char* pszFileName)
    {
        assert(pszFileName != NULL);
        if(::remove(pszFileName) == -1)
        {
            char szErrDesc[PATH_MAX + 1] = {0};
            sprintf(szErrDesc, "Error: file %s positioning error!", 
                pszFileName);
            throw CGEMErr(szErrDesc);
        }
    }

    static std::string getPath(const char* pszFileName)
    {
        assert(pszFileName != NULL);
#ifdef WIN32

        char szDrive[_MAX_DRIVE];
        char szDir[_MAX_DIR];

        _splitpath(pszFileName, szDrive, szDir, NULL, NULL);
        std::string sRet(szDrive);
        sRet += szDir;

        return sRet;
#else
        static char szStatBuf[PATH_MAX + 1];
        strncpy(szStatBuf, pszFileName, PATH_MAX);

        std::string sRet = dirname(szStatBuf);
        sRet += "/";
        return sRet;
#endif

    }

    static std::string getName(const char* pszFileName)
    {
        assert(pszFileName != NULL);
#ifdef WIN32

        char szFName[_MAX_FNAME];
        _splitpath(pszFileName, NULL, NULL, szFName, NULL);

        return szFName;
#else
        static char szStatBuf[PATH_MAX + 1];
        strncpy(szStatBuf, pszFileName, PATH_MAX);
        
        std::string sRet = basename(szStatBuf);
        return sRet;
#endif
    }

private:
    std::string m_sFileName;
    FILE* m_pFile;
};

}; //namespace cgem

#endif // #ifndef File_h_included
