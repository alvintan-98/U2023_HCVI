#ifndef cgemD10Cfg_h_included
#define cgemD10Cfg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemD10Cfg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemD10 configuration.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           16/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CGEMErr.h"

const int g_iMIN_REFRESH_INTERVAL   = 10; 
const int g_iMAX_REFRESH_INTERVAL   = 10000; 

const int g_iMIN_LOG_LINES          = 10; 
const int g_iMAX_LOG_LINES          = 1048576; 


class cgemD10Cfg
{
public:

    cgemD10Cfg(const char* pszRTPath) throw (cgem::CGEMErr);
    bool write(); 

    int m_iLOG_LINES;
    int m_iREFRESH_INTERVAL;

private:
    wxString m_sCfgFileName;
};

#endif // #ifndef cgemD10Cfg_h_included
