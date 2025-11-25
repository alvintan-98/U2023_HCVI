#ifndef TSEMResults_h_included
#define TSEMResults_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       TSEMResults.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TSEM-required test results structs.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

const int TSEM_STR = 80;

struct TSEMTestList
{
    unsigned int    m_uiTestID;
    unsigned int    m_uiTestType;
    float           m_fLowLimit;
    float           m_fHighLimit;
    char            m_szTestName[TSEM_STR + 1];
    char            m_szTestSetup[TSEM_STR + 1];
};

struct TSEMHardBinList
{
    unsigned int    m_uiHardBinID;
    unsigned int    m_uiClassID;
    char            m_szHardBinName[TSEM_STR + 1];
};

struct TSEMSoftBinList
{
    unsigned int    m_uiSoftBinID;
    unsigned int    m_uiHardBinID;
    unsigned int    m_uiClassID;
    char            m_szSoftBinName[TSEM_STR + 1];
};

struct TSEMBinData
{
    unsigned int    m_uiSiteID;
    unsigned int    m_uiUnitID;
    unsigned int    m_uiHardBinID;
    unsigned int    m_uiSoftBinID;
    unsigned int    m_uiClassID;
    bool            m_bPass;
};

struct TSEMParamTestResult
{
    unsigned int    m_uiSiteID;
    unsigned int    m_uiTestID;
    unsigned int    m_uiTestInstance;
    bool            m_bPass;
    float           m_fTestTime;
    unsigned int    m_uiPinID;
    float           m_fRealResult;
    float           m_fRange;
};


#endif // #ifndef TSEMResults_h_included
