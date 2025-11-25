#ifndef cgemSIMCfg_h_included
#define cgemSIMCfg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemSIMCfg.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CGEMErr.h"

const int g_iMIN_REFRESH_INTERVAL   = 10; 
const int g_iMAX_REFRESH_INTERVAL   = 10000; 
const int g_iMIN_TIMEOUT            = 0; 
const int g_iMAX_TIMEOUT            = 600000; 
const int g_iMIN_SITES              = 1; 
const int g_iMAX_SITES              = 2048; 
const int g_iMIN_DUTS_PER_WAFER     = 1; 
const int g_iMAX_DUTS_PER_WAFER     = 65536;
const int g_iMIN_WAFERS_PER_LOT     = 1; 
const int g_iMAX_WAFERS_PER_LOT     = 1024; 
const int g_iMIN_DUT_TEST_TIME      = 0;        
const int g_iMAX_DUT_TEST_TIME      = 1200000;

class cgemSIMCfg
{
public:

    enum {SINGLE, AUTO_HANDLER, AUTO_PROBER};
    enum {ALL_PASS, ALL_FAIL, RANDOM};

    cgemSIMCfg(const wxChar* pszRTPath) throw (cgem::CGEMErr);
    bool write(); 

    int m_iSTART_EXEC_TIMEOUT;
    int m_iSTOP_EXEC_TIMEOUT;
    int m_iPP_SELECT_TIMEOUT;
    int m_iSTART_TIMEOUT;
    int m_iABORT_TIMEOUT;
    int m_iSTOP_TIMEOUT;
    int m_iPAUSE_TIMEOUT;
    int m_iRESUME_TIMEOUT;

    bool m_bSTART_EXEC_SUCCESS;
    bool m_bSTOP_EXEC_SUCCESS;
    bool m_bPP_SELECT_SUCCESS;
    bool m_bSTART_SUCCESS;
    bool m_bABORT_SUCCESS;
    bool m_bSTOP_SUCCESS;
    bool m_bPAUSE_SUCCESS;
    bool m_bRESUME_SUCCESS;
    
    int m_iTEST_MODE;
    int m_iTEST_RESULT;
    int m_iSITES_NUMBER;
    int m_iDUTS_PER_WAFER;
    int m_iWAFERS_PER_LOT;
    int m_iDUT_TEST_TIME;
    int m_iREFRESH_INTERVAL;

private:
    wxString m_sCfgFileName;
};

#endif // #ifndef cgemSIMCfg_h_included
