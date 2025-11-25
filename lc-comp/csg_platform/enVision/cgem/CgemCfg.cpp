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
#include "CgemCfg.h"
#include "strMisc.h"

namespace
{
    const char g_szFROM[]                     = "cgemEvxaCfg";
    
    const char g_szCFG_FileName[]             = "cgemEvxa.ini";
    
    const char g_szCFG_REFRESH_INTERVAL[]     = "REFRESH_INTERVAL";

    const char g_szCFG_START_EXEC_TIMEOUT[]   = "START_EXEC_TIMEOUT";
    const char g_szCFG_STOP_EXEC_TIMEOUT[]    = "STOP_EXEC_TIMEOUT";
    const char g_szCFG_PP_SELECT_TIMEOUT[]    = "PP_SELECT_TIMEOUT";
    const char g_szCFG_START_TIMEOUT[]        = "START_TIMEOUT";
    const char g_szCFG_ABORT_TIMEOUT[]        = "ABORT_TIMEOUT";
    const char g_szCFG_STOP_TIMEOUT[]         = "STOP_TIMEOUT";
    const char g_szCFG_PAUSE_TIMEOUT[]        = "PAUSE_TIMEOUT";
    const char g_szCFG_RESUME_TIMEOUT[]       = "RESUME_TIMEOUT";

    const char g_szCFG_START_EXEC_SUCCESS[]   = "START_EXEC_SUCCESS";
    const char g_szCFG_STOP_EXEC_SUCCESS[]    = "STOP_EXEC_SUCCESS";
    const char g_szCFG_PP_SELECT_SUCCESS[]    = "PP_SELECT_SUCCESS";
    const char g_szCFG_START_SUCCESS[]        = "START_SUCCESS";
    const char g_szCFG_ABORT_SUCCESS[]        = "ABORT_SUCCESS";
    const char g_szCFG_STOP_SUCCESS[]         = "STOP_SUCCESS";
    const char g_szCFG_PAUSE_SUCCESS[]        = "PAUSE_SUCCESS";
    const char g_szCFG_RESUME_SUCCESS[]       = "RESUME_SUCCESS";

    const char g_szCFG_TEST_MODE[]            = "TEST_MODE";
    const char g_szCFG_TEST_RESULT[]          = "TEST_RESULT";
    const char g_szCFG_SITES_NUMBER[]         = "SITES_NUMBER";
    const char g_szCFG_DUTS_PER_WAFER[]       = "DUTS_PER_WAFER";
    const char g_szCFG_WAFERS_PER_LOT[]       = "WAFERS_PER_LOT";
    const char g_szCFG_DUT_TEST_TIME[]        = "DUT_TEST_TIME";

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
    const bool g_bSTART_LOT_SUCCESS_DEF         = true;
    const bool g_bABORT_SUCCESS_DEF             = true;
    const bool g_bSTOP_SUCCESS_DEF              = true;
    const bool g_bPAUSE_SUCCESS_DEF             = true;
    const bool g_bRESUME_SUCCESS_DEF            = true;
    const bool g_bRESET_SUCCESS_DEF             = true;
    const bool g_bRESTART_SUCCESS_DEF           = true;
    const bool g_bSINGLE_START_SUCCESS_DEF      = true;

    const int g_iTEST_MODE                      = 2;
    const int g_iTEST_RESULT                    = 2;
    const int g_iSITES_NUMBER                   = 256;
    const int g_iDUTS_PER_WAFER                 = 850;
    const int g_iWAFERS_PER_LOT                 = 25;
    const int g_iDUT_TEST_TIME                  = 200;
}

using namespace cgem;


static void validate(int iVal, int iMin, int iMax,
                     const std::string& sFileName,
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


cgemCfg::cgemCfg(const char* pszRTPath)
{
    //create the config file full name
    m_sCfgFileName = pszRTPath;
    m_sCfgFileName += g_szCFG_FileName;

    //initialize default values
    m_iREFRESH_INTERVAL = g_iREFRESH_INTERVAL;
    validate(m_iREFRESH_INTERVAL, g_iMIN_REFRESH_INTERVAL, 
        g_iMAX_REFRESH_INTERVAL, m_sCfgFileName, g_szCFG_REFRESH_INTERVAL);

    //Operations duration
    m_iSTART_EXEC_TIMEOUT = g_iSTART_EXEC_TIMEOUT_DEF;
    validate(m_iSTART_EXEC_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_START_EXEC_TIMEOUT);

    m_iSTOP_EXEC_TIMEOUT = g_iSTOP_EXEC_TIMEOUT_DEF;
    validate(m_iSTOP_EXEC_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_STOP_EXEC_TIMEOUT);

    m_iPP_SELECT_TIMEOUT = g_iPP_SELECT_TIMEOUT_DEF;
    validate(m_iPP_SELECT_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_PP_SELECT_TIMEOUT);

    m_iSTART_TIMEOUT = g_iSTART_TIMEOUT_DEF;
    validate(m_iSTART_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_START_TIMEOUT);

    m_iABORT_TIMEOUT = g_iABORT_TIMEOUT_DEF;
    validate(m_iABORT_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_ABORT_TIMEOUT);

    m_iSTOP_TIMEOUT = g_iSTOP_TIMEOUT_DEF;
    validate(m_iSTOP_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_STOP_TIMEOUT);

    m_iPAUSE_TIMEOUT = g_iPAUSE_TIMEOUT_DEF;
    validate(m_iPAUSE_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_PAUSE_TIMEOUT);

    m_iRESUME_TIMEOUT = g_iRESUME_TIMEOUT_DEF;
    validate(m_iRESUME_TIMEOUT, 0, g_iMAX_TIMEOUT, 
        m_sCfgFileName, g_szCFG_RESUME_TIMEOUT);

    //Operations successfulness
    m_bSTART_EXEC_SUCCESS = g_bSTART_EXEC_SUCCESS_DEF;
    m_bSTOP_EXEC_SUCCESS = g_bSTOP_EXEC_SUCCESS_DEF;
    m_bPP_SELECT_SUCCESS = g_bPP_SELECT_SUCCESS_DEF;
    m_bSTART_SUCCESS = g_bSTART_SUCCESS_DEF;
    m_bSTART_LOT_SUCCESS = g_bSTART_LOT_SUCCESS_DEF;
    m_bABORT_SUCCESS = g_bABORT_SUCCESS_DEF;
    m_bSTOP_SUCCESS = g_bSTOP_SUCCESS_DEF;
    m_bPAUSE_SUCCESS = g_bPAUSE_SUCCESS_DEF;
    m_bRESUME_SUCCESS = g_bRESUME_SUCCESS_DEF;
    m_bRESET_SUCCESS = g_bRESET_SUCCESS_DEF;
    m_bRESTART_SUCCESS = g_bRESTART_SUCCESS_DEF;
    m_bSINGLE_START_SUCCESS = g_bSINGLE_START_SUCCESS_DEF;

    //Testing options
    m_iTEST_MODE = g_iTEST_MODE;
    validate(m_iTEST_MODE, 0, 2, 
        m_sCfgFileName, g_szCFG_TEST_MODE);

    m_iTEST_RESULT = g_iTEST_RESULT;
    validate(m_iTEST_RESULT, 0, 2, 
        m_sCfgFileName, g_szCFG_TEST_RESULT);

    m_iSITES_NUMBER = g_iSITES_NUMBER;
    validate(m_iSITES_NUMBER, g_iMIN_SITES, g_iMAX_SITES, 
        m_sCfgFileName, g_szCFG_SITES_NUMBER);

    m_iDUTS_PER_WAFER = g_iDUTS_PER_WAFER;
    validate(m_iDUTS_PER_WAFER, g_iMIN_DUTS_PER_WAFER, g_iMAX_DUTS_PER_WAFER, 
        m_sCfgFileName, g_szCFG_DUTS_PER_WAFER);

    m_iWAFERS_PER_LOT = g_iWAFERS_PER_LOT;
    validate(m_iWAFERS_PER_LOT, g_iMIN_WAFERS_PER_LOT, g_iMAX_WAFERS_PER_LOT, 
        m_sCfgFileName, g_szCFG_WAFERS_PER_LOT);

    m_iDUT_TEST_TIME = g_iDUT_TEST_TIME;
    validate(m_iDUT_TEST_TIME, g_iMIN_DUT_TEST_TIME, g_iMAX_DUT_TEST_TIME, 
        m_sCfgFileName, g_szCFG_DUT_TEST_TIME);
/*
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
*/
}

bool cgemCfg::write()
{
/*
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
*/
    return true;
}

