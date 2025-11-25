#ifndef cgemD10PP_h_included
#define cgemD10PP_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       cgemD10PP.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/9/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemD10 Process Program parser/creator.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/9/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CGEMErr.h"
#include "libxml/parser.h"

namespace cgem
{

const char szITEM_PP_ROOT[]     = "document";
const char szITEM_PP_HEAD[]     = "header";
const char szITEM_PP_BODY[]     = "body";
const char szPROP_PP_TYPE[]     = "Type";
const char szPROP_PP_VER[]      = "Ver";
const char szPROP_PP_JOB[]      = "Job";

class cgemD10PP
{
public:
    cgemD10PP(const char* pszXMLContent) throw (CGEMErr);
    cgemD10PP(const char* pszType, const char* pszVer,
         const char* pszJobFile) throw (CGEMErr);
    ~cgemD10PP(void);

    const std::string& getType()
    {
        return m_sType;
    }

    const std::string& getVersion()
    {
        return m_sVer;
    }

    const std::string& getJobFile()
    {
        return m_sJobFile;
    }

    void getXML(std::string& sXMLContent) throw (CGEMErr);

private:
    std::string m_sType;
    std::string m_sVer;
    std::string m_sJobFile;
};

};//namespace cgem

#endif // #ifndef cgemD10PP_h_included
