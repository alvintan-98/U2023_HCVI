#include "CmiServerMonitor.h"
#include "StatePublisherImpl.h"
#include "comm_utils/TraceLog.h"
#include <chrono>
#include <iostream>
#include <fstream>
#include <pthread.h>

namespace LTXC
{
    std::atomic<bool> CmiServerMonitor::fpgaReady (false);
    
    CmiServerMonitor::CmiServerMonitor() : /*BusyMonitor("CmiServerMonitor"),*/ _snotify(NULL)
    {
        // program load progress messages for cmiserver are in the range 5-25
        LTXC::Uxi::StatePublisherImpl::programLoadProgress(5, "Configuring FPGAs");
        checkingThread = std::thread([this]() {
            pthread_setname_np(pthread_self(), "CmiServerMonitor");
            while(!ready() && !stop)
                std::this_thread::sleep_for(std::chrono::seconds(1));

            if (stop)
                return;

            if (_snotify != nullptr) 
            {
                STS sts;
                _snotify->testerMessage(EVX_MSG_STATUS, "FPGA configuration process is complete", sts);
                GenerateStateNotification *lclnotify(_snotify);
                _snotify = nullptr;
                delete lclnotify;
            }
            fpgaReady = true;
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "CmiServerMonitor completed. 1 of 4 conditions for isTesterReady()" << std::endl;
            LTXC::Uxi::StatePublisherImpl::programLoadProgress(20, "FPGA configuration process is complete");
        });
    }

    CmiServerMonitor::~CmiServerMonitor() 
    {
        if (checkingThread.joinable())
        {
            stop = true;
            checkingThread.join();
        }
    }

    bool CmiServerMonitor::finshedFpgaLoad(Cosmos::CapArea::Pointer cap)
    {
        if (cap == nullptr)
            return false;

        auto busyTracker = cap->getArea("Core.BusyTracker");
        std::string summary;
        static std::string oldSummary;
        busyTracker->getS("Summary", summary);
        if (summary.empty())
            summary = std::string("Waiting on cmiServer...");
            
        stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "summary:" << summary << std::endl;
        int progressIndex = 5;
        size_t loadfpasPos = summary.find("LoadFpgas");
        
        LTXC::Uxi::StatePublisherImpl::programLoadProgress(progressIndex, (loadfpasPos == std::string::npos) ? summary : summary.substr(loadfpasPos));
        oldSummary = summary;

        if (_snotify != nullptr && !summary.empty()) 
        {
            STS sts;
            _snotify->testerMessage(EVX_MSG_STATUS, summary.c_str(), sts);
        }
        
        std::string configState;
        cap->getS("TesterBus.ConfigState", configState);
        return configState == "BusDetect,BusInit,RsrcInit,CapSysInit,BootTpComplete";
    }

    bool CmiServerMonitor::ready()
    {
        Cosmos::CapArea::Pointer cap = Cosmos::CapConnect::RootNavigator::accessSessionLeader();
        if (!cap.valid())
        {
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " before detectSessionLeader" << std::endl;
            if (Cosmos::CapConnect::RootNavigator::detectSessionLeader())
                cap = Cosmos::CapConnect::RootNavigator::accessSessionLeader();
            else
            {
                stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "detectSessionLeader failed" << std::endl;
                return false;
            }
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " after detectSessionLeader" << std::endl;
        }

        if (_snotify == nullptr)
        {
            STS sts;
            std::string tester = getenv("LTX_TESTER")?:"";
            if (!tester.empty())
                _snotify = new  GenerateStateNotification (tester.c_str(), 1, sts); //hard coded head 1
            if ((!sts.ok()) && (_snotify != nullptr)) 
            {
                delete _snotify;
                _snotify = nullptr;
            }
        }

        return finshedFpgaLoad(cap);
    }
    
    void CmiServerMonitor::reportStatus(const std::string &summary, bool changed, Cosmos::CapArea::Pointer cap) 
    {
        // TODO cmiServer seems to disconnect and reconnect messing up the reportStatus as it dosn't reconnect
    }
}
