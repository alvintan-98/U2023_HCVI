#ifndef cgemCfg_h_included
#define cgemCfg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:                   CgemCfg.h 
//
//  Adapted from CGEM file:     cgemSIMCfg.h
//-----------------------------------------------------------------------------
//
//  Copyright(c)    LTX-Credence
//
//  Created:        Sep 14, 2012
//
//  Author:         Adapted by Andtanik Araratyan forom Armen Margaryan
//
//  Description:    Cgem parameters configuration.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           16/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission of cgemSIMCfg.h in CGEM.
//
//  Date:           Sep 14, 2012
//  Author:         Andranik Araratyan
//  Comment:        The first goal was to strip it from wxWidgets dependency (wxConfig object).
//                  First adapted version just takes default values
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

class cgemCfg
{
public:

    enum {SINGLE, AUTO_HANDLER, AUTO_PROBER};
    enum {ALL_PASS, ALL_FAIL, RANDOM};

    cgemCfg(const char* pszRTPath);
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
    bool m_bSTART_LOT_SUCCESS;
    bool m_bABORT_SUCCESS;
    bool m_bSTOP_SUCCESS;
    bool m_bPAUSE_SUCCESS;
    bool m_bRESUME_SUCCESS;
    bool m_bRESET_SUCCESS;
    bool m_bRESTART_SUCCESS;
    bool m_bSINGLE_START_SUCCESS;
    
    int m_iTEST_MODE;
    int m_iTEST_RESULT;
    int m_iSITES_NUMBER;
    int m_iDUTS_PER_WAFER;
    int m_iWAFERS_PER_LOT;
    int m_iDUT_TEST_TIME;
    int m_iREFRESH_INTERVAL;

private:
    std::string m_sCfgFileName;
};

#endif // #ifndef cgemCfg_h_included
