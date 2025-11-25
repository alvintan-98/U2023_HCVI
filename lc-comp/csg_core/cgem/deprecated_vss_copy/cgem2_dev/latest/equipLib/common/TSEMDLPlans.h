#ifndef TSEMDLPlans_h_included
#define TSEMDLPlans_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       TSEMDLPlans.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/07/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TSEM datalogging.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/07/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>
#include <list>
#include <map>

struct TSEMDLDataSet
{
    std::string m_sDataSet;
    std::list<unsigned int> m_lstSites;
};

struct TSEMDLBytesType
{
    unsigned int m_uiTestType;
    unsigned int m_uiTestStatus;
    unsigned int m_uiReportID;
};

struct TSEMDLBytesID
{
    unsigned int m_uiTestID;
    unsigned int m_uiTestStatus;
    unsigned int m_uiReportID;
};

enum eTSEMDLOption
{
    DL_NO_LOG,
    DL_LOG_PASS,
    DL_LOG_FAILURES,
    DL_LOG_ALL,
    DL_UNDEF
};

enum eTSEMTestType
{
    TT_PARA = 1,
    TT_FUNC = 2,
    TT_TEXT = 3
};

enum eTSEMTestStatus
{
    TS_PASS = 1,
    TS_FAIL = 2,
    TS_BOTH = 3
};


struct TSEMDLPlan
{
    std::string                 m_sDLPlanName;
    std::list<TSEMDLDataSet>    m_lstDLDataSet;
    std::list<TSEMDLBytesType>  m_lstDLBytesType;
    std::list<TSEMDLBytesID>    m_lstDLBytesID;
    eTSEMDLOption               m_DLOption;
    bool                        m_bSupplied;
    TSEMDLPlan::TSEMDLPlan()
        : m_DLOption(DL_UNDEF)
        , m_bSupplied(false)
    {
    }
};

typedef std::map<std::string, TSEMDLPlan> MapDLPlan;
typedef std::pair<std::string, TSEMDLPlan> PairDLPlan;

typedef std::map<unsigned int, std::list<std::string> > MapSiteDS;
typedef std::pair<unsigned int, std::list<std::string> > PairSiteDS;

struct cgemCB;

class TSEMDLPlans
{
public:
    explicit TSEMDLPlans(const cgemCB* pCB);
	virtual ~TSEMDLPlans();

    void add(const TSEMDLPlan& dlPlan);
    void remove(const TSEMDLPlan& dlPlan);
    void removeAll();
    bool activate(const std::string& sDLPlanName);

    void performLog(unsigned int uiSiteID, unsigned int uiTestID,
        eTSEMTestType tt, eTSEMTestStatus ts);

    void getDSNames(unsigned int uiSiteID, 
        std::list<std::string>& lstDSNames);

    const TSEMDLPlan& getCurrent();

private:
    void updateMaps();
    bool isDLSiteEnabled(unsigned int uiSiteID);
    void writeLogData(const char* pszFileName, unsigned int uiReportID);

    TSEMDLPlan m_DLPlan;
    MapDLPlan  m_mapDLPlan;
    MapSiteDS  m_mapSiteDS;
    std::list<std::string> m_lstAnySiteDS;
    const cgemCB* m_pCB;
};

#endif // #ifndef TSEMDLPlans_h_included
