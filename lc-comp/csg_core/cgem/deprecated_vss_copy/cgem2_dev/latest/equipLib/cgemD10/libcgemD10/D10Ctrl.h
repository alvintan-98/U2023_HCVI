#ifndef D10Ctrl_h_included
#define D10Ctrl_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       D10Ctrl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/8/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    D10 system controller.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/8/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "amcl_threads.h"
#include "CSCRemoteInterface.h"

class D10Ctrl : public CSC::Remote::Interface
{
public:
    static D10Ctrl* getInstance() 
    {
        if (m_instance == NULL) 
        {
            m_instance = new D10Ctrl();
        }
        return m_instance;
    }

    static void unload() 
    {
        delete m_instance;
        m_instance = NULL;
    }

    bool isBusy()
    {
        return m_bBusy;
    }

    virtual void onInitStatus(CSC::Remote::InitStatus status, 
        const std::string& error);
    virtual void onDisconnect();
    virtual void onTesterBusy(bool busy);
    virtual void onText(CSC::Remote::TextType type, const std::string& text);
    virtual void onLoadStatus(CSC::Remote::LoadStatus status,
      const std::string& error);
    virtual void onRunStatus(CSC::Remote::RunStatus status,
      const std::string& error);
    virtual void onLotStart(
      const CSC::Datalog::LotInformationRecord& lotInfo,
      const CSC::Datalog::SiteInformationRecord& siteInfo);
    virtual void onLotStart(
      const CSC::Datalog::LotInformationRecord& lotInfo,
      const CSC::Datalog::SiteInformationRecord& siteInfo,
      const CSC::Datalog::MapConfigurationRecord& mapConfig);
    virtual void onLotEnd(
      const std::vector<CSC::Datalog::TestSummaryRecord>& testSummaries,
      const std::vector<CSC::Datalog::HardBinSummaryRecord>& hardBinSummaries,
      const std::vector<CSC::Datalog::SoftBinSummaryRecord>& softBinSummaries,
      const std::vector<CSC::Datalog::DeviceSummaryRecord>& deviceSummaries,
      const CSC::Datalog::LotResultRecord& lotResult);
    virtual void onMapStart(
      const CSC::Datalog::MapInformationRecord& mapInfo);
    virtual void onMapEnd(const CSC::Datalog::MapResultRecord& mapResult);
    virtual void onSitesReady(const std::vector<unsigned int>&
      siteNumbers);
    virtual void onEot();
    virtual void onDeviceStart(
      const CSC::Datalog::DeviceInformationRecord& deviceInfo);
    virtual void onDeviceEnd(
      const CSC::Datalog::DeviceResultRecord& deviceResult);
    virtual void onSublotStart(
      const CSC::Datalog::SublotInformationRecord& sublotInfo);
    virtual void onSublotEnd(
      const CSC::Datalog::SublotResultRecord& sublotResult);

    virtual void onTSEMControlMode(CSC::Remote::TSEMControlMode  newMode);

    virtual void onTestExecState(CSC::Remote::TestExecState state);

    static amcl::mt::Mutex m_mutControlMode;
    static amcl::mt::Event m_evtControlMode;
    static bool m_bControlModeChanged;

private:
    D10Ctrl();
    virtual ~D10Ctrl();
    D10Ctrl(const D10Ctrl& source);
    D10Ctrl& operator=(const D10Ctrl& source);

    static D10Ctrl *m_instance;

    bool m_bPauseStopped;
    bool m_bBusy;

    std::list<CSC::Datalog::DeviceResultRecord> m_lstResults;
};


#endif // #ifndef D10Ctrl_h_included
