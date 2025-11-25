//-----------------------------------------------------------------------------
//
//  Workfile:       TSEMDLPlans.cpp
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

#include "TSEMDLPlans.h"
#include "libcgemIF.h"
#include "secsapi.h"
#include "File.h"

using namespace cgem;

TSEMDLPlans::TSEMDLPlans(const cgemCB* pCB)
    : m_pCB(pCB)
{
}

TSEMDLPlans::~TSEMDLPlans()
{
}

const TSEMDLPlan& TSEMDLPlans::getCurrent()
{
    return m_DLPlan;
}

void TSEMDLPlans::add(const TSEMDLPlan& dlPlan)
{
    remove(dlPlan);

    PairDLPlan val(dlPlan.m_sDLPlanName, dlPlan);
    m_mapDLPlan.insert(val);
}

void TSEMDLPlans::remove(const TSEMDLPlan& dlPlan)
{
    MapDLPlan::iterator iter = m_mapDLPlan.find(dlPlan.m_sDLPlanName);
    if (iter != m_mapDLPlan.end())
    {
        m_mapDLPlan.erase(iter);
    }
}

void TSEMDLPlans::removeAll()
{
    m_mapDLPlan.erase(m_mapDLPlan.begin(), m_mapDLPlan.end());
}

bool TSEMDLPlans::activate(const std::string& sDLPlanName)
{
    MapDLPlan::iterator iter = m_mapDLPlan.find(sDLPlanName);
    if (iter != m_mapDLPlan.end())
    {
        m_DLPlan = (*iter).second;
        updateMaps();
        return true;
    }
    return false;
}

void TSEMDLPlans::updateMaps()
{
    m_lstAnySiteDS.clear();
    m_mapSiteDS.clear();

    //Step 1: find datasets, which should be updated 
    //        for any Site ID. 
    std::list<TSEMDLDataSet>::iterator iterDS;
    for (iterDS =  m_DLPlan.m_lstDLDataSet.begin();
         iterDS != m_DLPlan.m_lstDLDataSet.end();
         ++iterDS)
    {
        if ((*iterDS).m_lstSites.empty())
        {
            m_lstAnySiteDS.push_back((*iterDS).m_sDataSet);
        }
    }

    //Step 2: for each site in the defined list of TSEMDLDataSet
    //        create a list of datasets, which should be updated
    for (iterDS =  m_DLPlan.m_lstDLDataSet.begin();
         iterDS != m_DLPlan.m_lstDLDataSet.end();
         ++iterDS)
    {
        TSEMDLDataSet& ds = (*iterDS);
        
        std::list<unsigned int>::iterator iter;
        for (iter = ds.m_lstSites.begin();
             iter != ds.m_lstSites.end();
             ++iter)
        {
            unsigned int uiSiteID = *iter;

            MapSiteDS::iterator iterSite = m_mapSiteDS.find(uiSiteID);
            if(iterSite != m_mapSiteDS.end())
            {
                //append the current Data Set name to the 
                //existing list 
                (*iterSite).second.push_back(ds.m_sDataSet);
            }
            else
            {
                //create the new list
                std::list<std::string> lstDSNames;

                //insert the list of Data Sets for each site
                lstDSNames.assign(m_lstAnySiteDS.begin(), 
                    m_lstAnySiteDS.end());

                //insert the current Data Set name
                lstDSNames.push_back(ds.m_sDataSet);
                
                m_mapSiteDS[uiSiteID] = lstDSNames;
            }
        }
    }
}

void TSEMDLPlans::getDSNames(unsigned int uiSiteID, 
                             std::list<std::string>& lstDSNames)
{
    lstDSNames.clear();

    MapSiteDS::iterator iterSite = m_mapSiteDS.find(uiSiteID);
    if(iterSite != m_mapSiteDS.end())
    {
        std::list<std::string>& lstSiteDS = (*iterSite).second;
        if(!lstSiteDS.empty())
        {
            lstDSNames.assign(lstSiteDS.begin(), lstSiteDS.end());
        }
    }
    else
    {
        if(!m_lstAnySiteDS.empty())
        {
            lstDSNames.assign(m_lstAnySiteDS.begin(), m_lstAnySiteDS.end());
        }
    }
}

bool TSEMDLPlans::isDLSiteEnabled(unsigned int uiSiteID)
{
    return (m_mapSiteDS.find(uiSiteID) != m_mapSiteDS.end()) ||
        (!m_lstAnySiteDS.empty());
}

void TSEMDLPlans::performLog(unsigned int uiSiteID, 
                             unsigned int uiTestID,
                             eTSEMTestType tt, 
                             eTSEMTestStatus ts)
{
    if(m_DLPlan.m_sDLPlanName == "NONE")
    {
        return;
    }

    //determine if the SiteID is acceptable for data logging
    if(!isDLSiteEnabled(uiSiteID))    
    {
        return;
    }

    std::list<std::string> lstDSNames;
    getDSNames(uiSiteID, lstDSNames);

    std::list<std::string>::iterator iterDSName;
    for (iterDSName = lstDSNames.begin(); 
        iterDSName != lstDSNames.end(); 
        ++iterDSName)   
    {
        //append log data to the each DataSet defined
        //in the default datalog plan
        
        std::list<TSEMDLBytesType>::iterator iterBT;
        for (iterBT =  m_DLPlan.m_lstDLBytesType.begin();
                iterBT != m_DLPlan.m_lstDLBytesType.end();
                ++iterBT)
        {
            TSEMDLBytesType& bt = *iterBT;
            if ((bt.m_uiTestType == (unsigned int)tt) &&
                (bt.m_uiTestStatus == (unsigned int)TS_BOTH || 
                    bt.m_uiTestStatus == (unsigned int)ts))
            {
                //write report data to the log
                //warning, if the ReportID is not defined
                //then no information will be written to the log
                //file
                writeLogData((*iterDSName).c_str(), 
                    bt.m_uiReportID);
            }
        }

        std::list<TSEMDLBytesID>::iterator iterBI;
        for (iterBI =  m_DLPlan.m_lstDLBytesID.begin();
                iterBI != m_DLPlan.m_lstDLBytesID.end();
                ++iterBI)
        {
            TSEMDLBytesID& bi = *iterBI;
            if ((bi.m_uiTestID == uiTestID) &&
                (bi.m_uiTestStatus == (unsigned int)TS_BOTH || 
                    bi.m_uiTestStatus == (unsigned int)ts))
            {
                //write report data to the log
                //warning, if the ReportID is not defined
                //then no information will be written to the log
                //file
                writeLogData((*iterDSName).c_str(), 
                    bi.m_uiReportID);
            }
        }
    }
}

void TSEMDLPlans::writeLogData(const char* pszFileName, 
                               unsigned int uiReportID)
{
    CDataItem di;
    if(m_pCB->m_pfnPrepReport(m_pCB->m_pvCtx, uiReportID, &di))
    {
        File file(pszFileName, "ab");

        //writing the data item buffer length
        unsigned long uiBufferLen = di.GetActualLength();
        file.write(&uiBufferLen, sizeof(uiBufferLen), 1);

        //writing the data item buffer
        file.write(di.GetBuffer(), sizeof(SECS_BYTE), uiBufferLen);
    }
}
