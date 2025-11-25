#ifndef K3PP_h_included
#define K3PP_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       K3PP.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/9/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Kalos 3 Process Program parser/creator.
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

#include "cgemapi2.h"
#include "libxml/parser.h"

namespace cgem
{

const char szITEM_PP_ROOT[]     = "document";
const char szITEM_PP_HEAD[]     = "header";
const char szITEM_PP_BODY[]     = "body";
const char szPROP_PP_TYPE[]     = "Type";
const char szPROP_PP_VER[]      = "Ver";
const char szPROP_PP_PROJECT[]  = "Project";
const char szPROP_PP_PROGRAM[]  = "Program";

class K3PP
{
public:
    K3PP(const char* pszXMLContent) throw (CGEMErr);
    K3PP(const char* pszType, const char* pszVer,
         const char* pszProject, const char* pszProgram) throw (CGEMErr);
    ~K3PP(void);

    const char* getType()
    {
        return m_sType.c_str();
    }

    const char* getVersion()
    {
        return m_sVer.c_str();
    }

    const char* getProjectFile()
    {
        return m_sProject.c_str();
    }

    const char* getProgram()
    {
        return m_sProgram.c_str();
    }

    void getXML(std::string& sXMLContent) throw (CGEMErr);

private:
    std::string m_sType;
    std::string m_sVer;
    std::string m_sProject;
    std::string m_sProgram;
};

};//namespace cgem

#endif // #ifndef K3PP_h_included
