//-----------------------------------------------------------------------------
//
//  Workfile:       cgemD10Cfg.cpp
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
#include "wxprec.h"
#include "cgemD10Cfg.h"
#include "strMisc.h"

#include <wx/config.h>
#include <wx/confbase.h>
#include <wx/fileconf.h>

namespace
{
    const char g_szFROM[]                       = "cgemD10Cfg";
    
    const char g_szCFG_FileName[]               = "cgemD10.ini";
    
    const char g_szCFG_REFRESH_INTERVAL[]       = "REFRESH_INTERVAL";
    const char g_szCFG_LOG_LINES[]              = "LOG_LINES";
       
    const int  g_iREFRESH_INTERVAL              = 10;    
    const int  g_iLOG_LINES                     = 256;    
    
}

using namespace cgem;


static void validate(int iVal, int iMin, int iMax,
                     const wxString& sFileName,
                     const char* pszValueName)
{
    if(!(iVal>= iMin && iVal <= iMax))
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: %s file contains wrong value %s\n"
            "should be in [%d:%d] range!", 
            sFileName.c_str(), pszValueName, iMin, iMax);
        throw CGEMErr(sErrDesc);
    }
}


cgemD10Cfg::cgemD10Cfg(const char* pszRTPath)
throw (CGEMErr)
{
    //create the config file full name
    m_sCfgFileName = wxString::Format("%s%s", pszRTPath, g_szCFG_FileName);

    //initialize the INI file
    wxFileConfig config(wxEmptyString, wxEmptyString, m_sCfgFileName);

    config.Read(g_szCFG_REFRESH_INTERVAL, &m_iREFRESH_INTERVAL, 
        g_iREFRESH_INTERVAL);
    validate(m_iREFRESH_INTERVAL, g_iMIN_REFRESH_INTERVAL, 
        g_iMAX_REFRESH_INTERVAL, m_sCfgFileName, g_szCFG_REFRESH_INTERVAL);
    
    config.Read(g_szCFG_LOG_LINES, &m_iLOG_LINES, 
        g_iLOG_LINES);
    validate(m_iLOG_LINES, g_iMIN_LOG_LINES, 
        g_iMAX_LOG_LINES, m_sCfgFileName, g_szCFG_LOG_LINES);
}

bool cgemD10Cfg::write()
{
    //initialize the INI file
    wxFileConfig config(wxEmptyString, wxEmptyString, m_sCfgFileName);
    
    if (!config.Write(g_szCFG_REFRESH_INTERVAL, m_iREFRESH_INTERVAL)) 
    {
        return false;
    }

    if (!config.Write(g_szCFG_LOG_LINES, m_iLOG_LINES)) 
    {
        return false;
    }

    return true;
}

