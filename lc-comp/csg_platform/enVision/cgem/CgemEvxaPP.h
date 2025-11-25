#ifndef cgemEvxaPP_h_included
#define cgemEvxaPP_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:                   CgemEvxaPP.h 
//
//  Adapted from CGEM file:     cgemSIMPP.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    LTX-Credence
//
//  Created:        Sep 14, 2012
//
//  Author:         Adapted by Andtanik Araratyan forom Armen Margaryan
//
//  Description:    Process Program parser/creator.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/9/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission of cgemSIMPP.h in CGEM project.
//
//  Date:           Sep 14, 2012
//  Author:         Andranik Araratyan
//  Comment:        Adapted to cgemEvxa project by taking out wxWidgets dependency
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
const char szPROP_PP_PROJECT[]  = "Project";
const char szPROP_PP_PROGRAM[]  = "Program";

class cgemEvxaPP
{
public:
    cgemEvxaPP(const char* pszXMLContent);
    cgemEvxaPP(const char* pszType, const char* pszVer,
         const char* pszProject, const char* pszProgram);
    ~cgemEvxaPP(void);

    const std::string& getType()
    {
        return m_sType;
    }

    const std::string& getVersion()
    {
        return m_sVer;
    }

    const std::string& getProjectFile()
    {
        return m_sProject;
    }

    const std::string& getProgram()
    {
        return m_sProgram;
    }

    void getXML(std::string& sXMLContent);

private:
    std::string m_sType;
    std::string m_sVer;
    std::string m_sProject;
    std::string m_sProgram;
};

};//namespace cgem

#endif // #ifndef cgemEvxaPP_h_included
