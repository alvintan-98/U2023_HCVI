#ifndef DefFAH_h_included
#define DefFAH_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       DefFAH.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Types, consts, enums, structs, used in fahapi.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/12/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef FAHAPI_EXPORTS
        #define FAHAPI_API __declspec(dllexport)
    #else
        #define FAHAPI_API __declspec(dllimport)
    #endif
#else
    #define FAHAPI_API
#endif    

#ifdef WIN32
    #pragma warning (disable : 4251)
    #pragma warning (disable : 4786)
    #pragma warning (disable : 4290)
#endif

#include <string>
#include <list>
#include <vector>
#include <map>

#include "strMisc.h"

namespace fah
{

typedef unsigned long VID;      /**<Variable ID.*/
typedef unsigned long CEID;     /**<Collection Event ID.*/
typedef unsigned long ALID;     /**<Alarm ID.*/
typedef unsigned char LIMID;    /**<Limits ID.*/
typedef unsigned long RPTID;    /**<Report ID.*/

/**
* Equipment's Model Type maximum text length.
*/
#define  MAX_MDLN 6

/**
* Equipment's Software Revision maximum text length.
*/
#define  MAX_SOFTREV 6

/**
* Maximum process program id text length.
*/
#define  MAX_PPID 80

/**
* Maximum alarm text length.
*/
#define  MAX_ALTX 40

/**
* Maximum terminal message text length.
*/
#define  MAX_TERMINAL_TEXT 160

/**
* Maximum processing state text length.
*/
#define  MAX_PSTATE_STR 256

/**
* Maximum processing state text length.
*/
#define  MAX_DSNAME_STR 200

/**
* SECS error type(Stream 9)
*/
enum S9ErrType
{
    
    /**
    * Unrecognized device type S9F1
    */
    eUDN, 
    
    /**
    * Unrecognized stream type S9F3
    */
    eUSN, 

    /**
    * Unrecognized function type S9F5
    */
    eUFN, 

    /**
    * Illegal data S9F7
    */
    eIDN, 

    /**
    * Transaction timer timeout S9F9
    */
    eTTN, 

    /**
    * Data too long S9F11
    */
    eDLN, 

    /**
    * Conversation timeout S9F13
    */
    eCTN, 
};


/**
* Used for exception generation by FAHApi.
*/
class FAHErr
{
public:
    
    /**
    * Constructor.
    */
    FAHErr() : m_sErrDesc("Unknown FAHApi error")
    {

    }
    
    /**
    * Constructor.
    *
    * @param    sErrDesc reference to std::string, which represents the
    *           error description string.
    */
    FAHErr(const std::string& sErrDesc) : m_sErrDesc(sErrDesc)
    {
       
    }
    
    /**
    * Destructor.
    */
    virtual ~FAHErr()
    {
        
    }
    
    /**
    * Gets the error description string.
    *
    * @return   pointer to zero terminated string, which represents the 
    *           error description string.
    */
    virtual const char* what() const
    {
        return m_sErrDesc.c_str();
    }

protected:

    std::string m_sErrDesc;
};

class File
{
public:
    inline File(const char* pszFileName, 
        const char* pszAttr) throw (FAHErr) : m_sFileName(pszFileName)
    {
        m_pFile = fopen(pszFileName, pszAttr);    
        if(m_pFile == NULL)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error: file %s open error", 
                pszFileName);
            throw FAHErr(sErrDesc);
        }
    }

    inline ~File()
    {
        fflush(m_pFile);
        fclose(m_pFile);
    }

    static inline bool isExist(const char* pszFileName)
    {
        FILE* pFile = fopen(pszFileName, "rb");
        if(pFile)
        {
            fclose(pFile);
            return true;
        }
        return false;
    }

    inline size_t read(void* buffer, size_t size, 
        size_t count) throw (FAHErr)
    {
        size_t ret = fread(buffer, size, count, m_pFile);
        if(ret == 0)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error: file %s read error", 
                m_sFileName.c_str());
            throw FAHErr(sErrDesc);
        }
        return ret;
    }

    inline size_t write(const void* buffer, size_t size, 
        size_t count) throw (FAHErr)
    {
        size_t ret = fwrite(buffer, size, count, m_pFile);
        if(ret != count)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error: file %s write error", 
                m_sFileName.c_str());
            throw FAHErr(sErrDesc);
        }
        return ret;
    }

    inline long getCurPos() throw (FAHErr)
    {
        long lPos = ftell(m_pFile);
        if (lPos == -1L)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error: file %s positioning error", 
                m_sFileName.c_str());
            throw FAHErr(sErrDesc);
        }
        return lPos;
    }

    inline void seekTo(long offset, int origin) throw (FAHErr)
    {
        if(fseek(m_pFile, offset, origin) != 0)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error: file %s positioning error", 
                m_sFileName.c_str());
            throw FAHErr(sErrDesc);
        }
    }

    inline int isEOF()
    {
        return feof(m_pFile);
    }

private:
    std::string m_sFileName;
    FILE* m_pFile;
};

};

#endif // #ifndef DefFAH_h_included
