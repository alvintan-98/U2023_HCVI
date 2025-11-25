//-----------------------------------------------------------------------------
//
//  Workfile:       cgemSIMCfg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemSIM configuration.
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
#include "cgemSIMCfg.h"
#include "strMisc.h"

#include <wx/config.h>
#include <wx/confbase.h>
#include <wx/fileconf.h>

namespace
{
    const wxChar g_szFROM[]                       = wxT("cgemSIMCfg");
    
    const wxChar g_szCFG_FileName[]               = wxT("cgemSIM.ini");
    
    const wxChar g_szCFG_REFRESH_INTERVAL[]       = wxT("REFRESH_INTERVAL");

    const wxChar g_szCFG_START_EXEC_TIMEOUT[]   = wxT("START_EXEC_TIMEOUT");
    const wxChar g_szCFG_STOP_EXEC_TIMEOUT[]    = wxT("STOP_EXEC_TIMEOUT");
    const wxChar g_szCFG_PP_SELECT_TIMEOUT[]    = wxT("PP_SELECT_TIMEOUT");
    const wxChar g_szCFG_START_TIMEOUT[]        = wxT("START_TIMEOUT");
    const wxChar g_szCFG_ABORT_TIMEOUT[]        = wxT("ABORT_TIMEOUT");
    const wxChar g_szCFG_STOP_TIMEOUT[]         = wxT("STOP_TIMEOUT");
    const wxChar g_szCFG_PAUSE_TIMEOUT[]        = wxT("PAUSE_TIMEOUT");
    const wxChar g_szCFG_RESUME_TIMEOUT[]       = wxT("RESUME_TIMEOUT");

    const wxChar g_szCFG_START_EXEC_SUCCESS[]   = wxT("START_EXEC_SUCCESS");
    const wxChar g_szCFG_STOP_EXEC_SUCCESS[]    = wxT("STOP_EXEC_SUCCESS");
    const wxChar g_szCFG_PP_SELECT_SUCCESS[]    = wxT("PP_SELECT_SUCCESS");
    const wxChar g_szCFG_START_SUCCESS[]        = wxT("START_SUCCESS");
    const wxChar g_szCFG_ABORT_SUCCESS[]        = wxT("ABORT_SUCCESS");
    const wxChar g_szCFG_STOP_SUCCESS[]         = wxT("STOP_SUCCESS");
    const wxChar g_szCFG_PAUSE_SUCCESS[]        = wxT("PAUSE_SUCCESS");
    const wxChar g_szCFG_RESUME_SUCCESS[]       = wxT("RESUME_SUCCESS");

    const wxChar g_szCFG_TEST_MODE[]            = wxT("TEST_MODE");
    const wxChar g_szCFG_TEST_RESULT[]          = wxT("TEST_RESULT");
    const wxChar g_szCFG_SITES_NUMBER[]         = wxT("SITES_NUMBER");
    const wxChar g_szCFG_DUTS_PER_WAFER[]       = wxT("DUTS_PER_WAFER");
    const wxChar g_szCFG_WAFERS_PER_LOT[]       = wxT("WAFERS_PER_LOT");
    const wxChar g_szCFG_DUT_TEST_TIME[]        = wxT("DUT_TEST_TIME");

    const bool g_bRunMinimized                  = false;    
    const int g_iREFRESH_INTERVAL               = 10;    

    const int g_iSTART_EXEC_TIMEOUT_DEF         = 2000;
    const int g_iSTOP_EXEC_TIMEOUT_DEF          = 2000;
    const int g_iPP_SELECT_TIMEOUT_DEF          = 4000;
    const int g_iSTART_TIMEOUT_DEF              = 500;
    const int g_iABORT_TIMEOUT_DEF              = 300;
    const int g_iSTOP_TIMEOUT_DEF               = 500;
    const int g_iPAUSE_TIMEOUT_DEF              = 1000;
    const int g_iRESUME_TIMEOUT_DEF             = 500;

    const bool g_bSTART_EXEC_SUCCESS_DEF        = true;
    const bool g_bSTOP_EXEC_SUCCESS_DEF         = true;
    const bool g_bPP_SELECT_SUCCESS_DEF         = true;
    const bool g_bSTART_SUCCESS_DEF             = true;
    const bool g_bABORT_SUCCESS_DEF             = true;
    const bool g_bSTOP_SUCCESS_DEF              = true;
    const bool g_bPAUSE_SUCCESS_DEF             = true;
    const bool g_bRESUME_SUCCESS_DEF            = true;

    const int g_iTEST_MODE                      = 2;
    const int g_iTEST_RESULT                    = 2;
    const int g_iSITES_NUMBER                   = 256;
    const int g_iDUTS_PER_WAFER                 = 850;
    const int g_iWAFERS_PER_LOT                 = 25;
    const int g_iDUT_TEST_TIME                  = 200;
}

using namespace cgem;


static void validate(int iVal, int iMin, int iMax,
                     const wxString& sFileName,
                     const wxChar* pszValueName)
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


cgemSIMCfg::cgemSIMCfg(const wxChar* pszRTPath)
throw (CGEMErr)
{
    //create the config file full name
    m_sCfgFileName = wxString::Format(_("%s%s"), pszRTPath, g_szCFG_FileName);

    //initialize the INI file
    wxFileConfig config(wxEmptyString, wxEmptyString, m_sCfgFileName);
    
    config.Read(g_szCFG_REFRESH_INTERVAL, &m_iREFRESH_INTERVAL, 
        g_iREFRESH_INTERVAL);
    validate(m_iREFRESH_INTERVAL, g_iMIN_REFRESH_INTERVAL, 
        g_iMAX_REFRESH_INTERVAL, m_sCfgFileName, g_szCFG_REFRESH_INTERVAL);

    //Operations duration
    config.Read(g_szCFG_START_EXEC_TIMEOUT, &m_iSTART_EXEC_TIMEOUT, 
        g_iSTART_EXEC_TIMEOUT_DEF);
    validate(m_iSTART_EXEC_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_START_EXEC_TIMEOUT);

    config.Read(g_szCFG_STOP_EXEC_TIMEOUT, &m_iSTOP_EXEC_TIMEOUT, 
        g_iSTOP_EXEC_TIMEOUT_DEF);
    validate(m_iSTOP_EXEC_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_STOP_EXEC_TIMEOUT);

    config.Read(g_szCFG_PP_SELECT_TIMEOUT, &m_iPP_SELECT_TIMEOUT, 
        g_iPP_SELECT_TIMEOUT_DEF);
    validate(m_iPP_SELECT_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_PP_SELECT_TIMEOUT);

    config.Read(g_szCFG_START_TIMEOUT, &m_iSTART_TIMEOUT, 
        g_iSTART_TIMEOUT_DEF);
    validate(m_iSTART_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_START_TIMEOUT);

    config.Read(g_szCFG_ABORT_TIMEOUT, &m_iABORT_TIMEOUT, 
        g_iABORT_TIMEOUT_DEF);
    validate(m_iABORT_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_ABORT_TIMEOUT);

    config.Read(g_szCFG_STOP_TIMEOUT, &m_iSTOP_TIMEOUT, 
        g_iSTOP_TIMEOUT_DEF);
    validate(m_iSTOP_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_STOP_TIMEOUT);

    config.Read(g_szCFG_PAUSE_TIMEOUT, &m_iPAUSE_TIMEOUT, 
        g_iPAUSE_TIMEOUT_DEF);
    validate(m_iPAUSE_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_PAUSE_TIMEOUT);

    config.Read(g_szCFG_RESUME_TIMEOUT, &m_iRESUME_TIMEOUT, 
        g_iRESUME_TIMEOUT_DEF);
    validate(m_iRESUME_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_RESUME_TIMEOUT);

    //Operations successfulness
    config.Read(g_szCFG_START_EXEC_SUCCESS, &m_bSTART_EXEC_SUCCESS, 
        g_bSTART_EXEC_SUCCESS_DEF);
    config.Read(g_szCFG_STOP_EXEC_SUCCESS, &m_bSTOP_EXEC_SUCCESS, 
        g_bSTOP_EXEC_SUCCESS_DEF);
    config.Read(g_szCFG_PP_SELECT_SUCCESS, &m_bPP_SELECT_SUCCESS, 
        g_bPP_SELECT_SUCCESS_DEF);
    config.Read(g_szCFG_START_SUCCESS, &m_bSTART_SUCCESS, 
        g_bSTART_SUCCESS_DEF);
    config.Read(g_szCFG_ABORT_SUCCESS, &m_bABORT_SUCCESS, 
        g_bABORT_SUCCESS_DEF);
    config.Read(g_szCFG_STOP_SUCCESS, &m_bSTOP_SUCCESS, 
        g_bSTOP_SUCCESS_DEF);
    config.Read(g_szCFG_PAUSE_SUCCESS, &m_bPAUSE_SUCCESS, 
        g_bPAUSE_SUCCESS_DEF);
    config.Read(g_szCFG_RESUME_SUCCESS, &m_bRESUME_SUCCESS, 
        g_bRESUME_SUCCESS_DEF);

    //Testing options
    config.Read(g_szCFG_TEST_MODE, &m_iTEST_MODE, 
        g_iTEST_MODE);
    validate(m_iTEST_MODE, 0, 2, 
        m_sCfgFileName, g_szCFG_TEST_MODE);

    config.Read(g_szCFG_TEST_RESULT, &m_iTEST_RESULT, 
        g_iTEST_RESULT);
    validate(m_iTEST_RESULT, 0, 2, 
        m_sCfgFileName, g_szCFG_TEST_RESULT);

    config.Read(g_szCFG_SITES_NUMBER, &m_iSITES_NUMBER, 
        g_iSITES_NUMBER);
    validate(m_iSITES_NUMBER, g_iMIN_SITES, g_iMAX_SITES, 
        m_sCfgFileName, g_szCFG_SITES_NUMBER);

    config.Read(g_szCFG_DUTS_PER_WAFER, &m_iDUTS_PER_WAFER, 
        g_iDUTS_PER_WAFER);
    validate(m_iDUTS_PER_WAFER, g_iMIN_DUTS_PER_WAFER, g_iMAX_DUTS_PER_WAFER, 
        m_sCfgFileName, g_szCFG_DUTS_PER_WAFER);

    config.Read(g_szCFG_WAFERS_PER_LOT, &m_iWAFERS_PER_LOT, 
        g_iWAFERS_PER_LOT);
    validate(m_iWAFERS_PER_LOT, g_iMIN_WAFERS_PER_LOT, g_iMAX_WAFERS_PER_LOT, 
        m_sCfgFileName, g_szCFG_WAFERS_PER_LOT);

    config.Read(g_szCFG_DUT_TEST_TIME, &m_iDUT_TEST_TIME, 
        g_iDUT_TEST_TIME);
    validate(m_iDUT_TEST_TIME, g_iMIN_DUT_TEST_TIME, g_iMAX_DUT_TEST_TIME, 
        m_sCfgFileName, g_szCFG_DUT_TEST_TIME);
}

bool cgemSIMCfg::write()
{
    //initialize the INI file
    wxFileConfig config(wxEmptyString, wxEmptyString, m_sCfgFileName);
    
    if (!config.Write(g_szCFG_REFRESH_INTERVAL, m_iREFRESH_INTERVAL)) 
    {
        return false;
    }

    if (!config.Write(g_szCFG_START_EXEC_TIMEOUT, m_iSTART_EXEC_TIMEOUT))
    {
        return false;
    }

    if (!config.Write(g_szCFG_STOP_EXEC_TIMEOUT, m_iSTOP_EXEC_TIMEOUT))
    {
        return false;
    }

    if (!config.Write(g_szCFG_PP_SELECT_TIMEOUT, m_iPP_SELECT_TIMEOUT))
    {
        return false;
    }
    
    if (!config.Write(g_szCFG_START_TIMEOUT, m_iSTART_TIMEOUT))
    {
        return false;
    }

    if (!config.Write(g_szCFG_ABORT_TIMEOUT, m_iABORT_TIMEOUT))
    {
        return false;
    }

    if (!config.Write(g_szCFG_STOP_TIMEOUT, m_iSTOP_TIMEOUT))
    {
        return false;
    }

    if (!config.Write(g_szCFG_PAUSE_TIMEOUT, m_iPAUSE_TIMEOUT))
    {
        return false;
    }

    if (!config.Write(g_szCFG_RESUME_TIMEOUT, m_iRESUME_TIMEOUT))
    {
        return false;
    }

    if (!config.Write(g_szCFG_START_EXEC_SUCCESS, m_bSTART_EXEC_SUCCESS))
    {
        return false;
    }

    if (!config.Write(g_szCFG_STOP_EXEC_SUCCESS, m_bSTOP_EXEC_SUCCESS))
    {
        return false;
    }

    if (!config.Write(g_szCFG_PP_SELECT_SUCCESS, m_bPP_SELECT_SUCCESS))
    {
        return false;
    }

    if (!config.Write(g_szCFG_START_SUCCESS, m_bSTART_SUCCESS))
    {
        return false;
    }

    if (!config.Write(g_szCFG_ABORT_SUCCESS, m_bABORT_SUCCESS))
    {
        return false;
    }

    if (!config.Write(g_szCFG_STOP_SUCCESS, m_bSTOP_SUCCESS))
    {
        return false;
    }

    if (!config.Write(g_szCFG_PAUSE_SUCCESS, m_bPAUSE_SUCCESS))
    {
        return false;
    }

    if (!config.Write(g_szCFG_RESUME_SUCCESS, m_bRESUME_SUCCESS))
    {
        return false;
    }

    if (!config.Write(g_szCFG_TEST_MODE, m_iTEST_MODE))
    {
        return false;
    }

    if (!config.Write(g_szCFG_TEST_RESULT, m_iTEST_RESULT))
    {
        return false;
    }

    if (!config.Write(g_szCFG_SITES_NUMBER, m_iSITES_NUMBER))
    {
        return false;
    }

    if (!config.Write(g_szCFG_DUTS_PER_WAFER, m_iDUTS_PER_WAFER))
    {
        return false;
    }

    if (!config.Write(g_szCFG_WAFERS_PER_LOT, m_iWAFERS_PER_LOT))
    {
        return false;
    }

    if (!config.Write(g_szCFG_DUT_TEST_TIME, m_iDUT_TEST_TIME))
    {
        return false;
    }

    return true;
}

