#pragma once
/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// tmuVi100UT.h
// - the contents of various items in this file are also in /vobs/idrivers/vi/vi100/unit_test/viVi100UT.h
// - endeavor to keep the common items in sync. 
//-----------------------------------------------------------------------------
#include "UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "config/phx_vi100/VI100Globals.h"
#include "support_lib/vi100/vi100UnitTestDebug.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "support_lib/vi100/config/vi100ChannelGangSupport.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "utl_PinML.h"   // for utl_IPinML and utl_PinMCast

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::VI100_SUP_LIB;

//
using LTXC::VI100_SUP_LIB::isDxV;
using LTXC::VI100_SUP_LIB::isDMDx;

#define ENABLE_HOT_SWITCH_CHK // This can only be enabled with VIC 3.1.9 or newer version
//#define ENABLE_HOT_SWITCH_DEBUG
//#define DEBUG_SET_CHANNEL_SWITCHES

namespace VI100_TMU_UT
{
    //----------------------------------------------------------------------------
    // Global pointers
    // Initialization of these pointers can occur here since this is a utso
    //----------------------------------------------------------------------------
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_DRIVER *drvVi100 = dvrMgr->GetDriver(LTXC::VI100_TMU::DRIVER_NAME);

    //----------------------------------------------------------------------------
    // Global constants
    //----------------------------------------------------------------------------
    double constexpr PRECISION(0.0);
    double constexpr VI100_VOH_MAX(100.0);
    double constexpr VI100_VOH_MIN(-45.0);
    double constexpr VI100_VOH_DFLT(0.0);
    double constexpr VI100_VOL_MAX(100.0);
    double constexpr VI100_VOL_MIN(-45.0);
    double constexpr VI100_VOL_DFLT(0.0);
    double constexpr VI100_VOH_HYST_DFLT(0.05);
    double constexpr VI100_VOL_HYST_DFLT(0.05);
    double constexpr VI100_IOH_MAX(500.0e-3);
    double constexpr VI100_IOH_MIN(-500.0e-3);
    double constexpr VI100_IOH_DFLT(0.0);
    double constexpr VI100_IOL_MAX(500.0e-3);
    double constexpr VI100_IOL_MIN(-500.0e-3);
    double constexpr VI100_IOL_DFLT(0.0);
    double constexpr VI100_TIMEOUT_MAX(120.0);
    double constexpr VI100_TIMEOUT_MIN(0.0);
    double constexpr VI100_TIMEOUT_DFLT(1.0);
    double constexpr VI100_TRIGGER_TIME_DELAY_MIN(0.0);
    double constexpr VI100_TRIGGER_TIME_DELAY_MAX(1.275e-4); // 255*500ns
    double constexpr VI100_TRIGGER_TIME_DELAY_DFLT(VI100_TRIGGER_TIME_DELAY_MIN);
    unsigned constexpr VI100_TRIGGER_EVENT_DELAY_MIN(0);
    unsigned constexpr VI100_TRIGGER_EVENT_DELAY_MAX(511);
    unsigned constexpr VI100_TRIGGER_EVENT_DELAY_DFLT(VI100_TRIGGER_EVENT_DELAY_MIN);
    double constexpr VI100_RANGE_VMAX_MIN(0.0);
    double constexpr VI100_RANGE_VMAX_MAX(100.0);
    double constexpr VI100_RANGE_VMIN_MIN(-45.0);
    double constexpr VI100_RANGE_VMIN_MAX(0.0);
    double constexpr VI100_RANGE_IMAX_MIN(0.0);
    double constexpr VI100_RANGE_IMAX_MAX(500.0e-3);
    double constexpr VI100_RANGE_IMIN_MIN(-500.0e-3);
    double constexpr VI100_RANGE_IMIN_MAX(0.0);
    double constexpr VI100_VOH_HYST_MIN(0.05);
    double constexpr VI100_VOH_HYST_MAX(0.05);
    double constexpr VI100_VOL_HYST_MIN(0.05);
    double constexpr VI100_VOL_HYST_MAX(0.05);
    double constexpr VI100_IOH_HYST_MIN(0.0);
    double constexpr VI100_IOH_HYST_MAX(0.0);
    double constexpr VI100_IOL_HYST_MIN(0.0);
    double constexpr VI100_IOL_HYST_MAX(0.0);

    double constexpr VI100_DEF_FCM_IRNG(5.0e-3);
    double constexpr VI100_DEF_ICLAMP_MAX(VI100_DEF_FCM_IRNG);
    double constexpr VI100_DEF_ICLAMP_MIN(-VI100_DEF_FCM_IRNG);
    double constexpr VI100_DEF_VCLAMP_MAX(2.5);
    double constexpr VI100_DEF_VCLAMP_MIN(-2.5);
    double constexpr VI100_DEF_FORCEV(0.0);
    double constexpr VI100_DEF_FORCEI(0.0);
    double constexpr VI100_DEF_FORCE_VRANGE(2.5);
    double constexpr VI100_DEF_FORCE_IRANGE(VI100_DEF_FCM_IRNG);
    double constexpr VI100_DEF_MEASURE_VRANGE(100.0);
    double constexpr VI100_DEF_MEASURE_IRANGE(VI100_DEF_FCM_IRNG);
    double constexpr VI100_DEF_BANDWIDTH(5.0e3);
    double constexpr VI100_DEF_RAIL_VMAX(1.5);
    double constexpr VI100_DEF_RAIL_VMIN(-1.5);

    unsigned constexpr VI100_FORCE_CHANGE_TIME_US(15000);               // 15ms
    unsigned constexpr VI100_CAL_SWITCH_CONNECT_SETTLE_TIME_US(300);    // 0.3ms
    unsigned constexpr VI100_CAL_SWITCH_DISCONNECT_SETTLE_TIME_US(50);  // 0.05ms
    unsigned constexpr VI100_MEASURE_SAMPLES_MAX(512);
    unsigned constexpr VI100_MEASURE_SAMPLES_MIN(1);
    unsigned constexpr VI100_MEASURE_SAMPLES_DFLT(1);
    unsigned constexpr VI100_FREQUENCY_HIGH_DFLT(1e9);

    TMU_TRIGGER_TYPE  constexpr VI100_TRIGGER_TYPE_DFLT(TMU_TRIGGER_IMMEDIATE);
    TMU_EDGE_TYPE     constexpr VI100_EDGE_TYPE_DFLT(TMU_RISING_EDGE);
    TMU_MUX_MODE      constexpr VI100_MUX_MODE_DFLT(TMU_NON_MUXED);
    TMU_DIGITIZE_MODE constexpr VI100_DIGITIZE_MODE_DFLT(TMU_DIGITIZE_ABSOLUTE);
    TMU_MEASURE_MODE  constexpr VI100_MEASURE_MODE_DFLT(TMU_MEASURE_VOLTAGE);
    TMU_MEASURE_TYPE  constexpr VI100_MEASURE_TYPE_DFLT(TMU_MEASURE_RISE_TIME);
    TMU_COMPARATOR    constexpr VI100_START_COMPARATOR_DFLT(TMU_CMP_LOW);
    TMU_COMPARATOR    constexpr VI100_STOP_COMPARATOR_DFLT(TMU_CMP_HIGH);
    TMU_EDGE_TYPE     constexpr VI100_START_EDGE_DFLT(TMU_RISING_EDGE);
    TMU_EDGE_TYPE     constexpr VI100_STOP_EDGE_DFLT(TMU_RISING_EDGE);

    unsigned  constexpr VI100_DIGITAL_FREQ_COUNT_MAX(0xFFFF);
    double    constexpr VI100_READ_GATE_TIME_MAX(static_cast<unsigned>(SEG1::VIC::TM_FREQ_GATE_GATE) * SEG1::VIC::TM_FREQ_GATE_GATE_LSB);

    //----------------------------------------------------------------------------
    // FW values and limits

    //----------------------------------------------------------------------------
    // Default values

    //----------------------------------------------------------------------------
    // General purpose values
    bool isSimMode = isSim();
    bool isCalRelayHotSwitchDebugging = false;

    //----------------------------------------------------------------------------
    // Helper functions and classes
    //----------------------------------------------------------------------------

    uint32_t isDebug()
    {
        // FIXME: Waiting for the implementation of NGVIDebugManager in support_lib/ngvi/NGVISupport.h
        // uint32_t debug(WDSPDebugManager::reference().getVerboseLevel());
        // return((0 == debug) ? verboseLevel() : debug);
        return 0x01;
    }

    void EnableCalRelayHotSwitchDebug(bool enable = true)
    {
        isCalRelayHotSwitchDebugging = enable;
    }

    bool GetCalRelayHotSwitchDebuggingStatus()
    {
        return isCalRelayHotSwitchDebugging;
    }

    Core::Resource getAllVI100Resources()
    {
        Core::Resource rsrc(LTXC::PHX_VI100::UTL_PHX_BOARD_NAME_VI100_16);
        rsrc |= Core::Resource(LTXC::PHX_VI100::UTL_PHX_BOARD_NAME_VI100_32);
        return rsrc;
    }

    // Check the actual against the minimum FPGA revisions
    class FpgaRev
    {
    public:
        const std::string Name;
        const unsigned Major, Minor, Rev;

    public:
        FpgaRev(const std::string& Name, unsigned Major, unsigned Minor, unsigned Rev)
            : Name(Name), Major(Major), Minor(Minor), Rev(Rev)
        {}

        bool operator >=(const FpgaRev &rhs) const
        {
            static constexpr unsigned eachNumberBits  (8);
            // If it is a debug revision, the Major number counts down from 255 to 128.
            static constexpr unsigned debugVersionMask(0x80);
// std::cout << "@Major: " << Major << ", debugVersionMask: " << debugVersionMask << std::endl;
            if (isSimMode) {
                return true;
            }

            // Debug revision have the same Minor and Rev. The Major number should be less than rhs.
            if (Major & debugVersionMask) {
                return Minor == rhs.Minor && Rev == rhs.Rev && Major <= rhs.Major;
            }

            const unsigned revision   ((Major     << eachNumberBits | Minor    ) << eachNumberBits | Rev    );
            const unsigned rhsRevision((rhs.Major << eachNumberBits | rhs.Minor) << eachNumberBits | rhs.Rev);
            return revision >= rhsRevision;
        }

        void Display() const
        {
            std::cout << "        " << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
        }

        void Display(int slot) const
        {
            std::cout << "       Slot " << std::setw(2) << std::setfill(' ') << slot << ", ";
            BoolS slotValid(false);
            StringS1D Info = SYS.GetHardwareType(slot, slotValid);
            //CHECK_EQUAL(true, slotValid);
            if ( slotValid ) {
                //CHECK_EQUAL(1, Info.GetSize());
                RStringS1DIter instr = Info.Begin();
                std::cout << "HWType " << *instr << ", ";
            }
            std::cout << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
        }
    };

    //----------------------------------------------------------------------------
    void processEvent(UTL_DRIVER_EVENT event)
    {
        drvVi100->ProcessEvent(event);
        dvrMgr  ->ProcessEvent(event);
    }

    //----------------------------------------------------------------------------
    // void InitInstanceMap()
    // {
    //     drvVi100->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PINMAP);
    // }

    //----------------------------------------------------------------------------
    void DumpCapture(const FloatM1D &fresult1D, const char* fileName)
    {
        ofstream myFile;
        myFile.open(fileName);

        // Create csv header
        myFile << "indx";
        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            myFile << ",S" << site << "_meas";
        }
        myFile << std::endl;

        // Add values
        FloatM1D val(fresult1D);  // need to do this since SetPrecision fails to compile when used on const fresult1D
        val.SetPrecision(20);
        for (int idx(0); idx < fresult1D.GetSize(1); ++idx) {
            myFile << idx << ", " << val[idx] << std::endl;
        }
        myFile.close();
    }

    //----------------------------------------------------------------------------
    void DumpCapture(const FloatM1D &fresult1D, const FloatM1D &fresult1Dexp)
    {
        for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
            std::cout<<" "<<idx<<":"<<fresult1D[idx]<<" vs exp "<<fresult1Dexp[idx]<<std::endl;
    }

    //----------------------------------------------------------------------------
    void DumpCapture(const FloatM1D &fresult1D, const FloatM1D &fresult1Dexp, const char* fileName)
    {
        ofstream myFile;
        myFile.open(fileName);

        // Create csv header
        myFile << "indx";
        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            myFile << ",S" << site << "_meas";
        }
        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            myFile << ",S" << site << "_exp";
        }
        myFile << std::endl;

        // Add measured and expected values
        for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
            myFile<<idx<<", "<<fresult1D[idx]<<", "<<fresult1Dexp[idx]<<std::endl;
        myFile.close();
    }

    //----------------------------------------------------------------------------
    void DumpCapture(FloatM2D &fresult2D)
    {
        fresult2D.SetPrecision(10);
        for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
            std::cout<<"P"<<pdx<<std::endl;
            for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
                std::cout<<" "<<std::setw(4)<<std::setfill('0')<<idx<<": "<<fresult2D[pdx][idx]<<std::endl;
        }
    }

    //----------------------------------------------------------------------------
    void DumpCapture(FloatM2D &fresult2D, const char* fileName)
    {
        int numPins(fresult2D.GetSize(2));
        int numData(fresult2D.GetSize(1));

        ofstream myFile;
        myFile.open(fileName);
        fresult2D.SetPrecision(20);

        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());

            FloatS2DRef dataS2D(fresult2D[site]);
            double *dataPtr, *dataPtrEnd;
            dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]

            for (int pdx(0); pdx < numPins; ++pdx) {
                myFile <<"S"<< site << "P"<<pdx << std::endl;
                for (int idx(0); idx < numData; ++idx) {
                    myFile << std::fixed << std::setprecision(20) << *dataPtr++ << std::endl;
                }
                myFile << std::endl;
            }
            myFile << std::endl;
        }
        myFile.close();
    }

    //----------------------------------------------------------------------------
    void DumpCapture(FloatM2D &fresult2D, FloatM2D &fresult2Dexp)
    {
        fresult2D.SetPrecision(10); fresult2Dexp.SetPrecision(10);
        for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
            std::cout<<"P"<<pdx<<std::endl;
            for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
                std::cout<<" "<<std::setw(4)<<std::setfill('0')<<idx<<": "<<fresult2D[pdx][idx]<<" vs exp "<<fresult2Dexp[pdx][idx]<<std::endl;
        }
    }

    //----------------------------------------------------------------------------
    void DumpCapture(FloatM2D &fresult2D, FloatM2D &fresult2Dexp, const char* fileName)
    {
        ofstream myFile;
        myFile.open(fileName);
        fresult2D.SetPrecision(10); fresult2Dexp.SetPrecision(10);
        for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
            myFile <<"P"<<pdx<<std::endl;

            // Create csv header
            myFile << "indx";
            for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
                SITE site(sItr.GetValue());
                myFile << ",S" << site << "_meas";
            }
            for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
                SITE site(sItr.GetValue());
                myFile << ",S" << site << "_exp";
            }
            myFile << std::endl;

            // Add measured and expected values
            for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
                myFile <<std::setw(4)<<std::setfill('0')<<idx<<", "<<fresult2D[pdx][idx]<<","<<fresult2Dexp[pdx][idx]<<std::endl;
        }
        myFile.close();
    }

    //----------------------------------------------------------------------------
    class ExecutionTime
    {
    private:
        std::string msg;
        LTXC::Cosmos::CpuTickTime StartTime;
    public:
    ExecutionTime(std::string msg)  : msg(msg)
        {
            std::cout << "-- Entering " << msg << std::endl;
        }
        ~ExecutionTime()
        {
            std::cout << "-- Exiting  " << msg << " elapsed time (sec) = " << LTXC::Cosmos::CpuTickTime().time(StartTime) << std::endl;
        }
    };

    //----------------------------------------------------------------------------
    class SiteSetRestore
    {
    public:
        SiteSetRestore(Sites site)
        {
        SavedSites = ActiveSites;
        RunTime.SetActiveSites(site);
        VERBOSE_TEXT(std::cout << "SiteSetRestore " << site << std::endl);
        }

        ~SiteSetRestore()
        {
        RunTime.SetActiveSites(SavedSites);
        VERBOSE_TEXT(std::cout << "~SiteSetRestore " << SavedSites << std::endl);
        }

    private:
        Sites SavedSites;
    };

    //----------------------------------------------------------------------------
    int constexpr Higher(int const value)
    {
        // Make it determined in compile time
        return value + 1;
    }

    int constexpr Lower(int const value)
    {
        // Make it determined in compile time
        return value - 1;
    }

    unsigned constexpr Higher(unsigned const value)
    {
        // Make it determined in compile time
        return value + 1;
    }

    unsigned constexpr Lower(unsigned const value)
    {
        // Make it determined in compile time
        return value > 0 ? (value - 1) : (throw std::logic_error("An unsigned value passed in Lower() must be > 0"));
    }

    double constexpr OUT_OF_RANGE_AMOUNT   (1.0e-12);
    double constexpr Higher(double const value)
    {
        // Make it determined in compile time
        return value + OUT_OF_RANGE_AMOUNT;
    }

    double constexpr Lower(double const value)
    {
        // Make it determined in compile time
        return value - OUT_OF_RANGE_AMOUNT;
    }

    //----------------------------------------------------------------------------
    // Provide and cache some of the segment information
    class SegmentInfo
    {
    public:
        static constexpr int CPIN_SEG_INDEX = 0;
        static constexpr int VIC_SEG1_INDEX  = 1;
        static constexpr int VIC_SEG2_INDEX  = 2;
        static char const *const CPIN_SEG_NAME;
        static char const *const VIC_SEG1_NAME;
        static char const *const VIC_SEG2_NAME;

    private:
        static std::map<int, Core::RegisterBus&> cpinSegRegisterBusMap;
        static std::map<int, Core::RegisterBus&> vicSeg1RegisterBusMap;
        static std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>> cpinSegRegisterBuses;
        static std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>> vicSeg1RegisterBuses;

    public:
        static void CacheCpinSegRegisterBus(int slotId, Core::RegisterBus& regBus)
        {
            if (cpinSegRegisterBusMap.find(slotId) == cpinSegRegisterBusMap.end()) {
                cpinSegRegisterBusMap.emplace(slotId, regBus);
            }
        }

        static void CacheVicSeg1RegisterBus(int slotId, Core::RegisterBus& regBus)
        {
            if (vicSeg1RegisterBusMap.find(slotId) == vicSeg1RegisterBusMap.end()) {
                vicSeg1RegisterBusMap.emplace(slotId, regBus);
            }
        }

        static std::reference_wrapper<Core::RegisterBus> GetCpinSegRegisterBus(int slotId)
        {
            auto found = cpinSegRegisterBusMap.find(slotId);
            if (found != cpinSegRegisterBusMap.end()) {
                return found->second;
            }
            std::stringstream ss;
            ss << "Can't find CPIN register bus of slot " << slotId << ".";
            COSMOS_THROW(Cosmos::RuntimeError, "VI100 registerBus access error", ss.str().c_str());
        }

        static std::reference_wrapper<Core::RegisterBus> GetVicSeg1RegisterBus(int slotId)
        {
            auto found = vicSeg1RegisterBusMap.find(slotId);
            if (found != vicSeg1RegisterBusMap.end()) {
                return found->second;
            }
            std::stringstream ss;
            ss << "Can't find VIC SEG1 register bus of slot " << slotId << ".";
            COSMOS_THROW(Cosmos::RuntimeError, "VI100 registerBus access error", ss.str().c_str());
        }

        static const std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>>& GetAllCpinSegRegisterBuses()
        {
            if (cpinSegRegisterBusMap.empty()) {
                COSMOS_THROW(Cosmos::RuntimeError, "VI100 registerBus access error", "Need to cache the CPIN register buses first.");
            }

            const auto size(cpinSegRegisterBusMap.size());
            if (cpinSegRegisterBuses.size() != size) {
                std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>>().swap(cpinSegRegisterBuses);
                cpinSegRegisterBuses.reserve(size);
                for (auto it = cpinSegRegisterBusMap.begin(); it != cpinSegRegisterBusMap.end(); ++it) {
                    cpinSegRegisterBuses.emplace_back(it->first, it->second);
                }
            }
            return cpinSegRegisterBuses;
        }

        static const std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>>& GetAllVicSeg1RegisterBuses()
        {
            if (vicSeg1RegisterBusMap.empty()) {
                COSMOS_THROW(Cosmos::RuntimeError, "VI100 registerBus access error", "Need to cache the VIC SEG1 register buses first.");
            }

            const auto size(vicSeg1RegisterBusMap.size());
            if (vicSeg1RegisterBuses.size() != size) {
                std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>>().swap(vicSeg1RegisterBuses);
                vicSeg1RegisterBuses.reserve(size);
                for (auto it = vicSeg1RegisterBusMap.begin(); it != vicSeg1RegisterBusMap.end(); ++it) {
                    vicSeg1RegisterBuses.emplace_back(it->first, it->second);
                }
            }
            return vicSeg1RegisterBuses;
        }
    };
    char const *const SegmentInfo::CPIN_SEG_NAME = "Seg0";
    char const *const SegmentInfo::VIC_SEG1_NAME = "Seg1";
    char const *const SegmentInfo::VIC_SEG2_NAME = "Seg2";
    std::map<int, Core::RegisterBus&> SegmentInfo::cpinSegRegisterBusMap;
    std::map<int, Core::RegisterBus&> SegmentInfo::vicSeg1RegisterBusMap;
    std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>> SegmentInfo::cpinSegRegisterBuses;
    std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>> SegmentInfo::vicSeg1RegisterBuses;

    //----------------------------------------------------------------------------
    // This class is taken from /vobs/diags/libdiags/phx_DcvUtil/PinGroupFilter.cpp
    // and /vobs/diags/include/dev/PinGroupFilter.h
    //----------------------------------------------------------------------------
    class PinGroupFilter
    {
        UTL::PinML testPins_PinMl;
        utl_IPinML m_pg;

        // Stores slots and corresponding utl_IPinMl
        typedef std::map<int, utl_IPinML> SlotIPinMLMap; // slot, IpinMl
        // Stores crate or IMA and corresponding utl_IPinMl
        typedef std::map<int, utl_IPinML> CageIPinMLMap; // cage, IpinMl
        // Stores the partition number index (as provided by the constructor parameter "grpBy") and corresponding utl_IPinMl
        typedef std::map<int, utl_IPinML> PartitionIPinMLMap; // partition, IpinMl

        typedef std::map<int, UTL::PinML> SlotTestPinsMap_PinML ; // slot, pinML
        SlotTestPinsMap_PinML slotTestPinsMap_PinMl;
        SlotIPinMLMap m_slotIPinMLMap;

        typedef std::map<unsigned int, UTL::PinML> CageTestPinsMap_PinML ; // maps cage number index to a pin list
        CageTestPinsMap_PinML cageTestPinsMap_PinMl;
        CageIPinMLMap m_cageIPinMLMap;

        typedef std::map<unsigned int, UTL::PinML> PartitionTestPinsMap_PinML ; // maps the partition number index to the partition pin list
        PartitionTestPinsMap_PinML partitionTestPinsMap_PinMl;
        PartitionIPinMLMap m_partitionIPinMLMap;

    public:
        // by default the filter will choose the first available pin.
        PinGroupFilter(utl_IPinML source, std::vector <int> pinsToInclude); // takes in a vector of integers of pins to include
        ~PinGroupFilter(void) { };
        utl_IPinML PinMLGroup (void) { return m_pg; };

    private:
        unsigned int getCageNumFromSlot(int  slot); // given a slot, return a cage number 0,1,..
    };

    //----------------------------------------------------------------------------
    // given a slot, return a cage number 0,1
    unsigned int PinGroupFilter::getCageNumFromSlot(int slot)
    {
        const int NumslotsPerCages = UTL_RESOURCE_MANAGER::instance () -> GetSlotsPerCage ();
        unsigned int cage=0;
        cage = slot/NumslotsPerCages;
        return cage;
    }

    //----------------------------------------------------------------------------
    // This is the same method as in /vobs/diags/libdiags/phx_DcvUtil/PinGroupFilter.cpp
    // generate a utl_IPinML list from the channels in the vector given.
    PinGroupFilter::PinGroupFilter(utl_IPinML source, std::vector <int> pinsToInclude)
    {
        bool verbose(true);
        int chNum, slot, cageNum=0, thisPartitionNum=-1;
        std::set<int> chSlotSet;
        int numOfPinsToInclude = pinsToInclude.size() ;

        if (verbose) {
            VERBOSE_TEXT(std::cout << " numOfPinsToInclude: " <<  numOfPinsToInclude<< std::endl);
            for (auto it = pinsToInclude.begin(); it != pinsToInclude.end(); it++)
                VERBOSE_TEXT(std::cout << "pinsToInclude : " << *it << std::endl);
        }

        //  We need to iterate over the IPinML to build a PinML
        for (utl_IPinMLIter tempIter (source.Begin()); !tempIter.End(); ++tempIter) {
            const Core::ResourceItem &rItem(tempIter->GetTesterBusResourceItem());
            slot  =rItem.getSlotId();
            chNum =rItem.getInstrRelativeId();

            bool pinFound(false);
            for (auto it = pinsToInclude.begin(); it != pinsToInclude.end(); it++) {
                if (chNum==*it){
                    pinFound=true;
                    break; // when a pin is found, stop searching
                }
            }

            if (!pinFound)
                continue;

            int slotGrpNum= (slot<<16) | ( chNum); // grp by is the first 16 bits and should be < 64k which is a lot
            if (chSlotSet.find(slotGrpNum) == chSlotSet.end()) { // we don't want to add the channel if it has been added before
                thisPartitionNum++; // save the partition number index. 0,1,2,3.., Only increment for the next group.
                PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
                if (tempPinM.ValidPin()) {
                    testPins_PinMl+= tempPinM; //  Add this pin to the list
                    slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
                    cageNum = getCageNumFromSlot( slot); //get cage number for this slot. ie: for Phx we have 2 Ima's (0, 1)
                    cageTestPinsMap_PinMl[cageNum]+=tempPinM; //Add this to the cage map
                }

                if (verbose) {
                    VERBOSE_TEXT(std::cout << "rsrcItem   : " << rItem
                                           << ", chNum  : " << chNum << std::endl);
                }
            }

            PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
            if (tempPinM.ValidPin()) {
                partitionTestPinsMap_PinMl[thisPartitionNum]+=tempPinM; //Add this to the partition map
            }

            chSlotSet.insert(slotGrpNum);
        }

        m_pg= UTL_GetInternalPinML(testPins_PinMl);

        //iterate on all the slots and get the internal IPinML per slot
        SlotTestPinsMap_PinML::iterator slotItr;
        for (slotItr =slotTestPinsMap_PinMl.begin(); slotItr!= slotTestPinsMap_PinMl.end(); slotItr++ )
        {
            int thisSlot = (*slotItr).first;
            m_slotIPinMLMap[thisSlot]= UTL_GetInternalPinML((*slotItr).second);
        }

        //iterate on all cages and get the internal IPinML per cage
        CageTestPinsMap_PinML::iterator cageItr;
        for (cageItr =cageTestPinsMap_PinMl.begin(); cageItr!= cageTestPinsMap_PinMl.end(); cageItr++ )
        {
            int thisCage = (*cageItr).first;
            m_cageIPinMLMap[thisCage]= UTL_GetInternalPinML((*cageItr).second);
        }

        //iterate on all partitions and get the internal IPinML per partition
        PartitionTestPinsMap_PinML::iterator partitionItr;
        for (partitionItr =partitionTestPinsMap_PinMl.begin(); partitionItr!= partitionTestPinsMap_PinMl.end(); partitionItr++ )
        {
            int thisPartition = (*partitionItr).first;
            m_partitionIPinMLMap[thisPartition]= UTL_GetInternalPinML((*partitionItr).second);
        }

    }

    //----------------------------------------------------------------------------
    // This is the same method as in /vobs/diags/instruments/vi100/common/VI100_DiagUtil.cpp
    void GetOneSpecificPinPerSegment(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins, int viChan, int offset)
    {
        int relativeResource((viChan * 2) + offset); // should give 0 thru 63, resource on a board.
        std::vector<int> pinVector;
        int pinArray[2] = {relativeResource, relativeResource + PHX_VI100::MAX_RESOURCES_PER_SEGMENT}; // find segment1 and segment2 resource.
        int size = sizeof(pinArray)/sizeof(pinArray[0]);
        for(int i = 0; i <= size-1; i++)
        {
            pinVector.push_back(pinArray[i]);
        }
        PinGroupFilter filtGrpVi(iPins, pinVector);

        viAiPins = filtGrpVi.PinMLGroup();

        viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
        VERBOSE_TEXT(std::cout << "GetOneSpecificPinPerSegment Pins: " << viAPins << std::endl);
    }

    // Wait for VIC_STAT.CON_BSY being inactive, up to 500ms.
    // Returns true if it was active after timeout_us (then may not be safe to do IO to the FW connect block)
    BoolM1D WaitForConBsy(const UTL::PinML& pinML, const unsigned timeout_us = 500000, bool verbose = false)
    {
        using namespace LTXC::PHX_VI100::SEG1::VIC;
        static const unsigned POLL_INTERVAL_US(10);

        // This line should be the very first. It's very time sensitive used for checking timeout.
        const std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
        //===================================================================================
        // lambda: calculate elapsed time since stepping into this function (borrowed from vi100 driver)
        auto calculateElapsedTime = [&begin]() -> int {
            const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
            return std::chrono::duration_cast<std::chrono::microseconds>(now - begin).count();
        };

        BoolM1D resultM1D(pinML.GetNumPins(), false);

        if ( !isSimMode ) {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            const utl_IPinML ipins(UTL_GetInternalPinML(pinML));
            Core::Resource const &pinRsrcs(ipins.GetFilteredTesterBusResource());
            Core::Resource timeoutRsrcs;
            utl_IPinMLIter pinIter;
            do {
                bool anyBusy(false);
                for ( Core::SegmentRsrcIter segIter(pinRsrcs); !segIter.atEnd(); ++segIter ) {
                    reg.setResource(segIter.getFirstResourceItem());
                    const unsigned int status(reg.read(VIC_STAT)); // Read the raw status
                    // Only wait for con_bsy not all busy. const bool busy(status & VIC_STAT_BUSY);
                    const bool busy(status & VIC_STAT_CON_BSY);
                    const bool timeout(status & VIC_STAT_TIMEOUT);
                    if (verbose && (busy || timeout)) {
                        std::stringstream strs;
                        if (timeout) strs << " TIMEOUT";
                        if (busy) strs << " CON_BSY";
                        VERBOSE_TEXT(std::cout << segIter.getRegisterBus().getName() << " VIC_STAT,0x" << std::hex << status << std::dec << strs.str() << std::endl);
                    }
                    anyBusy |= busy;
                    if ( timeout )
                        timeoutRsrcs += *segIter;

                    utl_IPinML segPins(ipins);
                    segPins.FilterToTesterBusRsrc(*segIter);
                    for (pinIter = segPins.Begin(); !pinIter.End(); ++pinIter) {
                        const utl_PinSRec& pinSRec = *pinIter;
                        resultM1D[pinSRec.GetSite()][pinSRec.GetPinIndex()] = busy;
                    }
                }
                if (!anyBusy) {
                    if (verbose) VERBOSE_TEXT(std::cout << "WaitForConBsy elapsed time " << calculateElapsedTime() << "us" << std::endl);
                    break;
                }
                if (((int)timeout_us - calculateElapsedTime()) < 1) {
                    if (verbose) VERBOSE_TEXT(std::cout << "WaitForConBsy Time Out! Elapsed time " << calculateElapsedTime() << "us" << std::endl);
                    break;
                }
                hwc.usDelay().wait(reg.getTag(POLL_INTERVAL_US).get());
            } while (true);

            if ( timeoutRsrcs.any() ) {
                if (verbose) VERBOSE_TEXT(std::cout << "WaitForConBsy is Clearing Active Settle Timeout on: " << timeoutRsrcs << std::endl);
                VI100_CommonUtil::ClearActSettleTimeout(timeoutRsrcs);
            }
        }
        return resultM1D;
    }

    //----------------------------------------------------------------------------
#ifdef ENABLE_HOT_SWITCH_CHK
    // Helper for hot switch check
    class ChkHotSwitch
    {
        std::string headInfo;
    public:
        ChkHotSwitch(std::string const& cxt, const char* file, const int line)
        {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            std::ostringstream ss;
            ss << ", TEST(" << cxt << "), File: " << file << ", Line: " << line;
            headInfo = ss.str();

            using namespace LTXC::PHX_VI100::SEG1::VIC;
            Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            const Core::Resource& rsrc(getAllVI100Resources());
            for ( Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter ) {
                reg.setResource(segIter.getFirstResourceItem());
                const unsigned hotSwitchChk(reg.read(HOTSWITCH_CHK));
                if (hotSwitchChk != 0) {
                    CHECK(hotSwitchChk == 0);
                    const unsigned hotSwitchChkOpenErr ((hotSwitchChk & HOTSWITCH_CHK_OPEN_ERR)  >> HOTSWITCH_CHK_OPEN_ERR_OFFSET );
                    const unsigned hotSwitchChkCloseErr((hotSwitchChk & HOTSWITCH_CHK_CLOSE_ERR) >> HOTSWITCH_CHK_CLOSE_ERR_OFFSET);
                    std::cout << headInfo << ": Before this line, hot Switching already happened in segment " << segIter.getFirstResourceItem() << ".";
                    if (hotSwitchChkOpenErr) {
                        std::cout << " Open error bits for channels in the segment: 0x" << std::hex << hotSwitchChkOpenErr << std::dec;
                    }
                    if (hotSwitchChkCloseErr) {
                        std::cout << " Close error bits for channels in the segment: 0x" << std::hex << hotSwitchChkCloseErr << std::dec;
                    }
                    std::cout << std::endl;

                    // Clear HOTSWITCH_CHK
                    // reg.write(HOTSWITCH_CHK, ((hotSwitchChkOpenErr << HOTSWITCH_CHK_OPEN_ERR_OFFSET) | (hotSwitchChkCloseErr << HOTSWITCH_CHK_CLOSE_ERR_OFFSET)));
                    reg.write(HOTSWITCH_CHK, hotSwitchChk);
                    const unsigned hotSwitchErr(reg.read(VIC_STAT) & VIC_STAT_HOTSWITCH_ERR);
                    if (hotSwitchErr != 0) {
                        CHECK(hotSwitchErr == 0);
                        std::cout << headInfo << " Failed to clear HOTSWITCH_CHK" << std::endl;
                    }
                }
            }
        }

        ~ChkHotSwitch()
        {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            using namespace LTXC::PHX_VI100::SEG1::VIC;
            Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            const Core::Resource& rsrc(getAllVI100Resources());
            for ( Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter ) {
                // Check each segment and print out the hot switchings
                reg.setResource(segIter.getFirstResourceItem());
                const unsigned hotSwitchChk(reg.read(HOTSWITCH_CHK));
                if (hotSwitchChk != 0) {
                    CHECK(hotSwitchChk == 0);
                    const unsigned hotSwitchChkOpenErr ((hotSwitchChk & HOTSWITCH_CHK_OPEN_ERR)  >> HOTSWITCH_CHK_OPEN_ERR_OFFSET );
                    const unsigned hotSwitchChkCloseErr((hotSwitchChk & HOTSWITCH_CHK_CLOSE_ERR) >> HOTSWITCH_CHK_CLOSE_ERR_OFFSET);
                    std::cout << headInfo << ": Hot Switching detected in segment " << segIter.getFirstResourceItem() << ".";
                    if (hotSwitchChkOpenErr) {
                        std::cout << " Open error bits for channels in the segment: 0x" << std::hex << hotSwitchChkOpenErr << std::dec;
                    }
                    if (hotSwitchChkCloseErr) {
                        std::cout << " Close error bits for channels in the segment: 0x" << std::hex << hotSwitchChkCloseErr << std::dec;
                    }
                    std::cout << std::endl;
                }
            }
        }
    };
#endif

    bool EnsureGateOffBeforeCalRelaySwitch(
        const UTL::PinML& pinML,
        const bool debug,
        const std::string& cxt = "",
        const std::string& file = "",
        const int line = 0)
    {
        static const int      gateOffTimeout_us  (500000);
        static const int      dischargeTimeout_us(5500); // The slew rate is 0.02V/us at bandwidth 5kHz. It will take at most 110V/(0.02V/us)=5500us to discharge from 110V to 0V.
        static const double   measureIRange      (500e-9);
        // static const double   measureITolerance  (0.8 * measureIRange);
        static const double   measureVTolerance  (0.5); // 500mV
        static const double   invalidMeasureValue(888777);
        static const unsigned measureSamples     (1);
        static const unsigned measureAvgCount    (128);
        const int numPins(pinML.GetNumPins());

        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);
            PinML fvPins;
            PinML fiPins;
            for (int i = 0; i < numPins; ++i) {
                if (VI.GetGateState(pinML[i]) == VI_GATE_ON) {
                    if (VI.GetForceType(pinML[i]) == VI_FORCE_V) {
                        fvPins += pinML[i];
                    }
                    else {
                        fiPins += pinML[i];
                    }
                }
            }
            if (fvPins.GetNumPins() > 0) {
                VERBOSE(VI.Gate(fvPins, VI_GATE_OFF_LOZ));
            }
            if (fiPins.GetNumPins() > 0) {
                VERBOSE(VI.Gate(fiPins, VI_GATE_OFF_HIZ));
                VERBOSE(VI.SetClampsV(fiPins, 1.0, -1.0)); // Get Vclamps to 1.0V to prevent hot switching
            }
        }

        const BoolM1D gateOffTimeout(WaitForConBsy(pinML, gateOffTimeout_us, debug));
        if (gateOffTimeout.AnyEqual(true)) {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            VERBOSE_CHECK(checkEqual(pinML, false, gateOffTimeout));
            std::cerr << cxt << ", File: " << file << ", Line: " << line << ": " << "failed waiting for CON_BSY completion after Gate Off" << std::endl;
            return false;
        }

        if (debug) {
            using namespace LTXC::PHX_VI100::SEG1::VIC;
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            // This line should be the very first. It's very time sensitive used for checking timeout.
            const std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
            //===================================================================================
            // lambda: calculate elapsed time since stepping into this function (borrowed from vi100 driver)
            auto calculateElapsedTime = [&begin]() -> int {
                const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
                return std::chrono::duration_cast<std::chrono::microseconds>(now - begin).count();
            };

            const FloatM1D    expResultsM1D   (numPins, 0);
            const FloatM1D    toleranceM1D    (numPins, measureVTolerance);
            // const FloatM1D    toleranceM1D    (numPins, measureITolerance);
            const UnsignedM1D priorMeasSamples(VI.GetMeasureSamples(pinML));
            const UnsignedM1D priorAvgCount   (VI.GetSamplesAverageCount(pinML));
            const FloatM1D    priorInvalidMeas(VI.GetInvalidMeasureValue(pinML));
            const FloatM1D    simResultsM1D   (numPins, 0);
            FloatM1D resultsM1D(numPins, 0);
            bool passing(false);
            int  elapsedTime_us(0);
            VI.SetMeasureSamples     (pinML, measureSamples);
            VI.SetSamplesAverageCount(pinML, measureAvgCount);
            VI.SetInvalidMeasureValue(pinML, invalidMeasureValue);
            do {
                elapsedTime_us = calculateElapsedTime();
                VI.MeasureVAverage(pinML, resultsM1D, simResultsM1D);
                passing = (MATH.Abs(expResultsM1D - resultsM1D) < toleranceM1D);
                // VI.MeasureIAverage(pinML, resultsM1D, simResultsM1D);
                // passing = (MATH.Abs(expResultsM1D - resultsM1D) < toleranceM1D);
                BREAKPOINT("CalRelayHotSwitchDebug", "Cal relay hot switch debug", 1);
                if (passing) {
                    break;
                }
                if (elapsedTime_us > dischargeTimeout_us) {
                    VERBOSE_CHECK(checkClose(pinML, expResultsM1D, resultsM1D, toleranceM1D));
                    BREAKPOINT("CalRelayHotSwitchHappened", "Cal relay hot switch debug", 1);
                    std::cerr << cxt << ", File: " << file << ", Line: " << line << ": " << "There is a risk of hot switch. The Cal Relay states will not change" << std::endl;
                    break;
                }
                VERBOSE_TEXT(std::cout << "Hot Switch Check (MV < 500mV) is not passing. " << elapsedTime_us << "us elapsed. Voltage: " << resultsM1D << " (" << invalidMeasureValue << " is an invalid measure value), will try again." << std::endl);
                // VERBOSE_TEXT(std::cout << "Hot Switch Check (MI < " << measureITolerance << ") is not passing. " << elapsedTime_us << "us elapsed. Current: " << resultsM1D << " (" << invalidMeasureValue << " is an invalid measure value), will try again." << std::endl);
            } while (true);
            VERBOSE_TEXT(std::cout << "Total Hot Switch Check (MV < 500mV) elapsed time: " << elapsedTime_us << "us" << std::endl);
            // VERBOSE_TEXT(std::cout << "Total Hot Switch Check (" << resultsM1D <<  " < " << measureITolerance << ") elapsed time: " << elapsedTime_us << "us" << std::endl);
            VI.ClearMeasurements     (pinML);
            VI.SetMeasureSamples     (pinML, priorMeasSamples);
            VI.SetSamplesAverageCount(pinML, priorAvgCount);
            VI.SetInvalidMeasureValue(pinML, priorInvalidMeas);

            return passing;
        }

        return true;
    }

    // SetChannelSwitches() and ResetChannelSwitches() retrieves the SW-cached values, all of which are from a GOOD state.
    // However, float-point error may be stored in the SW. For example, below is a valid call. 
    //    VI.ForceI(pins, IforceVal = 0.05, IforceRange = 0.05);
    // The passed IforceVal is cached as                          0.05000000000000001.
    // The passed IforceRange is promted to HW spec and cached as 0.050000000000000003.
    //
    // Trying to call the API again with the cached value will cause VI100 idriver report an error for IforceValue is not within IforceRange.
    // To fix this type of issue, PatchForceRangeIfNeed() is designed to recognize the error propagation and patch the range value with force value.
    //
    // For cached forceVal and forceRange, if abs(forceVal) > abs(forceRange) and abs(forceVal) / abs(forceRange) is less than 1.0001, the function
    //   consider the case is caught, and then set the magnitude of forceRange by the magnitude of forceVal.
    void PatchForceRangeIfNeed(const FloatM1D& forceVal, FloatM1D& forceRange)
    {
        if (forceVal.GetSize() != forceRange.GetSize())
            return;

        const int size = forceVal.GetSize();
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);
            for (int i = 0; i < size; ++i) {
                const double force = forceVal[site][i];
                double& range = forceRange[site][i];
                const double ratio = fabs(force) / fabs(range);
                if ( (1 < ratio) && (ratio < 1.0001) ) {
                    range = fabs(force) * (range > 0.0 ? 1.0: -1.0);
                }
            }
        }
    }

    // Put VI100 board switches in state to connect cal resistors to channels.
    // For each property of concern, upon return each pin in the pinML will be restored to the same state it was in upon entry.
    // This will change channels' state to be gated off first and wait for active settling completion to avoid hot switch.
    // Return true if the channel switched successfully.
    bool SetChannelSwitches(const UTL::PinML& pinML, const double resistor, const std::string& cxt = "", const std::string& file = "", const int line = 0)
    {
        Core::Resource pinRsrc(UTL_GetInternalPinML(pinML).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        const int      numPins           (pinML.GetNumPins());
        const VIGateStateM1D priorGateState    (VI.GetGateState(pinML));
        const VIForceTypeM1D priorForceType    (VI.GetForceType(pinML));
        const FloatM1D priorForceVval    (VI.GetForceV(pinML));
              FloatM1D priorForceVrng    (VI.GetForceVRange(pinML));
        const FloatM1D priorForceIval    (VI.GetForceI(pinML));
              FloatM1D priorForceIrng    (VI.GetForceIRange(pinML));
        const FloatM1D priorClampImax    (VI.GetClampImax(pinML));
        const FloatM1D priorClampImin    (VI.GetClampImin(pinML));
        const FloatM1D priorMeasureIRange(VI.GetMeasureIRange(pinML));
        const FloatM1D priorClampVmax    (VI.GetClampVmax(pinML));
        const FloatM1D priorClampVmin    (VI.GetClampVmin(pinML));
        const FloatM1D priorMeasureVRange(VI.GetMeasureVRange(pinML));

        PatchForceRangeIfNeed(priorForceVval, priorForceVrng);
        PatchForceRangeIfNeed(priorForceIval, priorForceIrng);

#if defined(DEBUG_SET_CHANNEL_SWITCHES)
        std::cerr << "SetChanelSwitches [On Entry] : numPins = " << numPins << ", resistor = " << resistor << std::endl;
        std::cerr << "  priorGateState     = " << priorGateState << std::endl;
        std::cerr << "  priorForceType     = " << priorForceType << std::endl;
        std::cerr << "  priorForceVval     = " << priorForceVval << std::endl;
        std::cerr << "  priorForceVrng     = " << priorForceVrng << std::endl;
        std::cerr << "  priorMeasureVRange = " << priorMeasureVRange << std::endl;
        std::cerr << "  priorClampVmax     = " << priorClampVmax << std::endl;
        std::cerr << "  priorClampVmin     = " << priorClampVmin << std::endl;
        std::cerr << "  priorForceIval     = " << priorForceIval << std::endl;
        std::cerr << "  priorForceIrng     = " << priorForceIrng << std::endl;
        std::cerr << "  priorMeasureIRange = " << priorMeasureIRange << std::endl;
        std::cerr << "  priorClampImax     = " << priorClampImax << std::endl;
        std::cerr << "  priorClampImin     = " << priorClampImin << std::endl;
#endif

        hwc.usDelay().wait(reg.getTag(VI100_FORCE_CHANGE_TIME_US).get());
        if (!EnsureGateOffBeforeCalRelaySwitch(pinML, isCalRelayHotSwitchDebugging, cxt, file, line)) {
            // risk of hot switch
            return false;
        }

        using namespace LTXC::PHX_VI100::SEG1::VIC;
        std::map<const int, uint32_t> numHotSwitchBySegMap;
        uint32_t dbgConValue(0);
        uint32_t hotSwitchChk(0);
#ifdef ENABLE_HOT_SWITCH_DEBUG
        bool hotSwitchDetected(false);
#endif

        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            const int segId(segItr.getRegisterBus().getUid());
            reg.setResource(segItr.getFirstResourceItem());
            dbgConValue = reg.read(DBG_CON);
            numHotSwitchBySegMap.insert(std::make_pair(segId, dbgConValue));
        }

        // Go to 400nA clamps and 500nA Irange to avoid hot switch
        VERBOSE(VI.Force(pinML, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, 500e-9, 400e-9, -400e-9, UTL_VOID));

        // Change the Cal connections
        ChannelGangMgr::GetReference().ExpandGangResource(pinRsrc);
        VI100_CommonUtil::ConnectChannelSwitches(pinRsrc, VI100_CommonUtil::HF_CAL | VI100_CommonUtil::HS_CAL | VI100_CommonUtil::LS_CAL, VI100_CommonUtil::CONNECT);
        VI100_CommonUtil::ConnectVI100CalResistor(pinRsrc, resistor, VI100_CommonUtil::CONNECT);
        VI100_CommonUtil::ConnectKelvinSwitches (pinRsrc, VI100_CommonUtil::KELVIN_RLY_ALL, VI100_CommonUtil::DISCONNECT);
        hwc.usDelay().wait(reg.getTag(VI100_CAL_SWITCH_CONNECT_SETTLE_TIME_US).get());

        // Restore the prior setting
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);
            for (int i = 0; i < numPins; ++i) {
                if ( VI_FORCE_I == priorForceType[site][i] ) {
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_V, priorForceVval[site][i], priorForceVrng[site][i], std::max(priorClampImax[site][i], -priorClampImin[site][i]), priorClampImax[site][i], priorClampImin[site][i], UTL_VOID));
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_I, priorForceIval[site][i], priorForceIrng[site][i], priorMeasureVRange[site][i], priorClampVmax[site][i], priorClampVmin[site][i], UTL_VOID));
                } else {
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_I, priorForceIval[site][i], priorForceIrng[site][i], VI100_DEF_MEASURE_VRANGE,    priorClampVmax[site][i], priorClampVmin[site][i], UTL_VOID));
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_V, priorForceVval[site][i], priorForceVrng[site][i], priorMeasureIRange[site][i], priorClampImax[site][i], priorClampImin[site][i], UTL_VOID));
                    VERBOSE(VI.SetMeasureVRange(pinML[i], priorMeasureVRange[site][i]));
                }
            }
        }
        VERBOSE(VI.Gate(pinML, priorGateState));

        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            const int segId(segItr.getRegisterBus().getUid());
            reg.setResource(segItr.getFirstResourceItem());
            dbgConValue = reg.read(DBG_CON);
            hotSwitchChk = reg.read(HOTSWITCH_CHK);

            auto it(numHotSwitchBySegMap.find(segId));
            if ( it != numHotSwitchBySegMap.end() ) {
                if ( ((it->second >> DBG_CON_CNT_OFFSET) & DBG_CON_CNT) != ((dbgConValue >> DBG_CON_CNT_OFFSET) & DBG_CON_CNT) ) {
#ifdef ENABLE_HOT_SWITCH_DEBUG
                    hotSwitchDetected = true;
#endif
                    const int channel = VI100ConfigSupport::getRelChannelId(segItr.getFirstResourceItem());
                    const unsigned hotSwitchChkOpenErr ((hotSwitchChk & HOTSWITCH_CHK_OPEN_ERR)  >> HOTSWITCH_CHK_OPEN_ERR_OFFSET );
                    const unsigned hotSwitchChkCloseErr((hotSwitchChk & HOTSWITCH_CHK_CLOSE_ERR) >> HOTSWITCH_CHK_CLOSE_ERR_OFFSET);
                    std::cerr << cxt << ", File: " << file << ", Line: " << line << ", Hot Switch Detected! " << segItr.getRegisterBus().getName() << ", Chan: " << channel
                              << "; before switching DBG_CON=0x" << std::setw(8) << std::setfill('0') << std::hex << it->second << std::dec
                              << ", after switching DBG_CON=0x" << std::setw(8) << std::setfill('0') << std::hex << dbgConValue << std::dec
                              << "; HOTSWITCH_CHK[OPEN_ERR=0x" << std::setw(4) << std::setfill('0') << std::hex << hotSwitchChkOpenErr << std::dec
                              << ", CLOSE_ERR=0x" << std::setw(4) << std::setfill('0') << std::hex << hotSwitchChkCloseErr << std::dec << "]" << std::endl;
                    BREAKPOINT("CalRelayHotSwitchHappened", "SetChannelSwitches", 1);
                }
            } else {
                std::cerr << "SW Error! Can't find numHotSwitchBySegMap entry for SegId: " << segId << std::endl;
            }
        }

#ifdef DEBUG_SET_CHANNEL_SWITCHES
        const VIGateStateM1D restoredGateState    (VI.GetGateState(pinML));
        const VIForceTypeM1D restoredForceType    (VI.GetForceType(pinML));
        const FloatM1D restoredForceVval    (VI.GetForceV(pinML));
        const FloatM1D restoredForceVrng    (VI.GetForceVRange(pinML));
        const FloatM1D restoredForceIval    (VI.GetForceI(pinML));
        const FloatM1D restoredForceIrng    (VI.GetForceIRange(pinML));
        const FloatM1D restoredClampImax    (VI.GetClampImax(pinML));
        const FloatM1D restoredClampImin    (VI.GetClampImin(pinML));
        const FloatM1D restoredMeasureIRange(VI.GetMeasureIRange(pinML));
        const FloatM1D restoredClampVmax    (VI.GetClampVmax(pinML));
        const FloatM1D restoredClampVmin    (VI.GetClampVmin(pinML));
        const FloatM1D restoredMeasureVRange(VI.GetMeasureVRange(pinML));

        std::cerr << "SetChanelSwitches [After restore] : " << std::endl;
        if (restoredGateState != priorGateState)
            std::cerr << " [Restore Mismatch!]""  restoredGateState     = " << restoredGateState
                << "; priorGateState     = " << priorGateState << std::endl;
        if (restoredForceType != priorForceType)
            std::cerr << " [Restore Mismatch!]""  restoredForceType     = " << restoredForceType
                << "; priorForceType     = " << priorForceType << std::endl;
        if (restoredForceVval != priorForceVval)
            std::cerr << " [Restore Mismatch!]""  restoredForceVval     = " << restoredForceVval
                << "; priorForceVval     = " << priorForceVval << std::endl;
        if (restoredForceVrng != priorForceVrng)
            std::cerr << " [Restore Mismatch!]""  restoredForceVrng     = " << restoredForceVrng
                << "; priorForceVrng     = " << priorForceVrng << std::endl;
        if (restoredMeasureVRange != priorMeasureVRange)
            std::cerr << " [Restore Mismatch!]""  restoredMeasureVRange = " << restoredMeasureVRange
                << "; priorMeasureVRange = " << priorMeasureVRange << std::endl;
        if (restoredClampVmax != priorClampVmax)
            std::cerr << " [Restore Mismatch!]""  restoredClampVmax     = " << restoredClampVmax
                << "; priorClampVmax     = " << priorClampVmax << std::endl;
        if (restoredClampVmin != priorClampVmin)
            std::cerr << " [Restore Mismatch!]""  restoredClampVmin     = " << restoredClampVmin
                << "; priorClampVmin     = " << priorClampVmin << std::endl;
        if (restoredForceIval != priorForceIval)
            std::cerr << " [Restore Mismatch!]""  restoredForceIval     = " << restoredForceIval
                << "; priorForceIval     = " << priorForceIval << std::endl;
        if (restoredForceIrng != priorForceIrng)
            std::cerr << " [Restore Mismatch!]""  restoredForceIrng     = " << restoredForceIrng
                << "; priorForceIrng     = " << priorForceIrng << std::endl;
        if (restoredMeasureIRange != priorMeasureIRange )
            std::cerr << " [Restore Mismatch!]""  restoredMeasureIRange = " << restoredMeasureIRange
                << "; priorMeasureIRange = " << priorMeasureIRange << std::endl;
        if (restoredClampImax != priorClampImax)
            std::cerr << " [Restore Mismatch!]""  restoredClampImax     = " << restoredClampImax
                << "; priorClampImax     = " << priorClampImax << std::endl;
        if (restoredClampImin != priorClampImin)
            std::cerr << " [Restore Mismatch!]""  restoredClampImin     = " << restoredClampImin
                << "; priorClampImin     = " << priorClampImin << std::endl;
#endif
#ifdef ENABLE_HOT_SWITCH_DEBUG
        return(hotSwitchDetected == false);
#else
        return(true);
#endif
    }

    // Put VI100 board switches back to default state after being used to connect cal resistor.
    // For each property of concern, upon return each pin in the pinML will be restored to the same state it was in upon entry.
    // This will change channels' state to be gated off first and wait for active settling completion to avoid hot switch.
    // Return true if the channel switched successfully.
    bool ResetChannelSwitches(const UTL::PinML& pinML, const double resistor, const std::string& cxt = "", const std::string& file = "", const int line = 0)
    {
        Core::Resource pinRsrc(UTL_GetInternalPinML(pinML).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        const int      numPins           (pinML.GetNumPins());
        const VIGateStateM1D priorGateState    (VI.GetGateState(pinML));
        const VIForceTypeM1D priorForceType    (VI.GetForceType(pinML));
        const FloatM1D priorForceVval    (VI.GetForceV(pinML));
              FloatM1D priorForceVrng    (VI.GetForceVRange(pinML));
        const FloatM1D priorForceIval    (VI.GetForceI(pinML));
              FloatM1D priorForceIrng    (VI.GetForceIRange(pinML));
        const FloatM1D priorClampImax    (VI.GetClampImax(pinML));
        const FloatM1D priorClampImin    (VI.GetClampImin(pinML));
        const FloatM1D priorMeasureIRange(VI.GetMeasureIRange(pinML));
        const FloatM1D priorClampVmax    (VI.GetClampVmax(pinML));
        const FloatM1D priorClampVmin    (VI.GetClampVmin(pinML));
        const FloatM1D priorMeasureVRange(VI.GetMeasureVRange(pinML));

        PatchForceRangeIfNeed(priorForceVval, priorForceVrng);
        PatchForceRangeIfNeed(priorForceIval, priorForceIrng);

#if defined(DEBUG_SET_CHANNEL_SWITCHES)
        std::cerr << "ResetChanelSwitches [On Entry] : numPins = " << numPins << ", resistor = " << resistor << std::endl;
        std::cerr << "  priorGateState     = " << priorGateState << std::endl;
        std::cerr << "  priorForceType     = " << priorForceType << std::endl;
        std::cerr << "  priorForceVval     = " << priorForceVval << std::endl;
        std::cerr << "  priorForceVrng     = " << priorForceVrng << std::endl;
        std::cerr << "  priorMeasureVRange = " << priorMeasureVRange << std::endl;
        std::cerr << "  priorClampVmax     = " << priorClampVmax << std::endl;
        std::cerr << "  priorClampVmin     = " << priorClampVmin << std::endl;
        std::cerr << "  priorForceIval     = " << priorForceIval << std::endl;
        std::cerr << "  priorForceIrng     = " << priorForceIrng << std::endl;
        std::cerr << "  priorMeasureIRange = " << priorMeasureIRange << std::endl;
        std::cerr << "  priorClampImax     = " << priorClampImax << std::endl;
        std::cerr << "  priorClampImin     = " << priorClampImin << std::endl;
#endif

        hwc.usDelay().wait(reg.getTag(VI100_FORCE_CHANGE_TIME_US).get());
        if (!EnsureGateOffBeforeCalRelaySwitch(pinML, isCalRelayHotSwitchDebugging, cxt, file, line)) {
            // risk of hot switch
            return false;
        }

        using namespace LTXC::PHX_VI100::SEG1::VIC;
        std::map<const int, uint32_t> numHotSwitchBySegMap;
        uint32_t dbgConValue(0);
        uint32_t hotSwitchChk(0);
#ifdef ENABLE_HOT_SWITCH_DEBUG
        bool hotSwitchDetected(false);
#endif

        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            const int segId(segItr.getRegisterBus().getUid());
            reg.setResource(segItr.getFirstResourceItem());
            dbgConValue = reg.read(DBG_CON);
            numHotSwitchBySegMap.insert(std::make_pair(segId, dbgConValue));
        }

        // Go to 400nA clamps and 500nA Irange to avoid hot switch
        VERBOSE(VI.Force(pinML, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, 500e-9, 400e-9, -400e-9, UTL_VOID));

        // Change the Cal connections
        ChannelGangMgr::GetReference().ExpandGangResource(pinRsrc);
        VI100_CommonUtil::ConnectKelvinSwitches (pinRsrc, VI100_CommonUtil::HS_LCL | VI100_CommonUtil::LS_GND, VI100_CommonUtil::CONNECT);
        VI100_CommonUtil::ConnectVI100CalResistor(pinRsrc, resistor, VI100_CommonUtil::DISCONNECT);;
        VI100_CommonUtil::ConnectChannelSwitches(pinRsrc, VI100_CommonUtil::HF_CAL | VI100_CommonUtil::HS_CAL | VI100_CommonUtil::LS_CAL, VI100_CommonUtil::DISCONNECT);

        using namespace LTXC::PHX_VI100::SEG1::VIC;
        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(DUT_CONNECT, DUT_CONNECT_UPD_INV);
        }
        hwc.usDelay().wait(reg.getTag(VI100_CAL_SWITCH_DISCONNECT_SETTLE_TIME_US).get());

        // Restore the prior setting
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);
            for (int i = 0; i < numPins; ++i) {
                if ( VI_FORCE_I == priorForceType[site][i] ) {
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_V, priorForceVval[site][i], priorForceVrng[site][i], std::max(priorClampImax[site][i], -priorClampImin[site][i]), priorClampImax[site][i], priorClampImin[site][i], UTL_VOID));
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_I, priorForceIval[site][i], priorForceIrng[site][i], priorMeasureVRange[site][i], priorClampVmax[site][i], priorClampVmin[site][i], UTL_VOID));
                } else {
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_I, priorForceIval[site][i], priorForceIrng[site][i], VI100_DEF_MEASURE_VRANGE,    priorClampVmax[site][i], priorClampVmin[site][i], UTL_VOID));
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_V, priorForceVval[site][i], priorForceVrng[site][i], priorMeasureIRange[site][i], priorClampImax[site][i], priorClampImin[site][i], UTL_VOID));
                    VERBOSE(VI.SetMeasureVRange(pinML[i], priorMeasureVRange[site][i]));
                }
            }
        }
        VERBOSE(VI.Gate(pinML, priorGateState));

        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            const int segId(segItr.getRegisterBus().getUid());
            reg.setResource(segItr.getFirstResourceItem());
            dbgConValue = reg.read(DBG_CON);
            hotSwitchChk = reg.read(HOTSWITCH_CHK);

            auto it(numHotSwitchBySegMap.find(segId));
            if ( it != numHotSwitchBySegMap.end() ) {
                if ( ((it->second >> DBG_CON_CNT_OFFSET) & DBG_CON_CNT) != ((dbgConValue >> DBG_CON_CNT_OFFSET) & DBG_CON_CNT) ) {
#ifdef ENABLE_HOT_SWITCH_DEBUG
                    hotSwitchDetected = true;
#endif
                    const int channel = VI100ConfigSupport::getRelChannelId(segItr.getFirstResourceItem());
                    const unsigned hotSwitchChkOpenErr ((hotSwitchChk & HOTSWITCH_CHK_OPEN_ERR)  >> HOTSWITCH_CHK_OPEN_ERR_OFFSET );
                    const unsigned hotSwitchChkCloseErr((hotSwitchChk & HOTSWITCH_CHK_CLOSE_ERR) >> HOTSWITCH_CHK_CLOSE_ERR_OFFSET);
                    std::cerr << cxt << ", File: " << file << ", Line: " << line << ", Hot Switch Detected! " << segItr.getRegisterBus().getName() << ", Chan: " << channel
                              << "; before switching DBG_CON=0x" << std::setw(8) << std::setfill('0') << std::hex << it->second << std::dec
                              << ", after switching DBG_CON=0x" << std::setw(8) << std::setfill('0') << std::hex << dbgConValue << std::dec
                              << "; HOTSWITCH_CHK[OPEN_ERR=0x" << std::setw(4) << std::setfill('0') << std::hex << hotSwitchChkOpenErr << std::dec
                              << ", CLOSE_ERR=0x" << std::setw(4) << std::setfill('0') << std::hex << hotSwitchChkCloseErr << std::dec << "]" << std::endl;
                    BREAKPOINT("CalRelayHotSwitchHappened", "ResetChannelSwitches", 1);
                }
            } else {
                std::cerr << "SW Error! Can't find numHotSwitchBySegMap entry for SegId: " << segId << std::endl;
            }
        }

#ifdef DEBUG_SET_CHANNEL_SWITCHES
        const VIGateStateM1D restoredGateState    (VI.GetGateState(pinML));
        const VIForceTypeM1D restoredForceType    (VI.GetForceType(pinML));
        const FloatM1D restoredForceVval    (VI.GetForceV(pinML));
        const FloatM1D restoredForceVrng    (VI.GetForceVRange(pinML));
        const FloatM1D restoredForceIval    (VI.GetForceI(pinML));
        const FloatM1D restoredForceIrng    (VI.GetForceIRange(pinML));
        const FloatM1D restoredClampImax    (VI.GetClampImax(pinML));
        const FloatM1D restoredClampImin    (VI.GetClampImin(pinML));
        const FloatM1D restoredMeasureIRange(VI.GetMeasureIRange(pinML));
        const FloatM1D restoredClampVmax    (VI.GetClampVmax(pinML));
        const FloatM1D restoredClampVmin    (VI.GetClampVmin(pinML));
        const FloatM1D restoredMeasureVRange(VI.GetMeasureVRange(pinML));

        std::cerr << "ResetChanelSwitches [After restore] : " << std::endl;
        if (restoredGateState != priorGateState)
            std::cerr << " [Restore Mismatch!]""  restoredGateState     = " << restoredGateState
                << "; priorGateState     = " << priorGateState << std::endl;
        if (restoredForceType != priorForceType)
            std::cerr << " [Restore Mismatch!]""  restoredForceType     = " << restoredForceType
                << "; priorForceType     = " << priorForceType << std::endl;
        if (restoredForceVval != priorForceVval)
            std::cerr << " [Restore Mismatch!]""  restoredForceVval     = " << restoredForceVval
                << "; priorForceVval     = " << priorForceVval << std::endl;
        if (restoredForceVrng != priorForceVrng)
            std::cerr << " [Restore Mismatch!]""  restoredForceVrng     = " << restoredForceVrng
                << "; priorForceVrng     = " << priorForceVrng << std::endl;
        if (restoredMeasureVRange != priorMeasureVRange)
            std::cerr << " [Restore Mismatch!]""  restoredMeasureVRange = " << restoredMeasureVRange
                << "; priorMeasureVRange = " << priorMeasureVRange << std::endl;
        if (restoredClampVmax != priorClampVmax)
            std::cerr << " [Restore Mismatch!]""  restoredClampVmax     = " << restoredClampVmax
                << "; priorClampVmax     = " << priorClampVmax << std::endl;
        if (restoredClampVmin != priorClampVmin)
            std::cerr << " [Restore Mismatch!]""  restoredClampVmin     = " << restoredClampVmin
                << "; priorClampVmin     = " << priorClampVmin << std::endl;
        if (restoredForceIval != priorForceIval)
            std::cerr << " [Restore Mismatch!]""  restoredForceIval     = " << restoredForceIval
                << "; priorForceIval     = " << priorForceIval << std::endl;
        if (restoredForceIrng != priorForceIrng)
            std::cerr << " [Restore Mismatch!]""  restoredForceIrng     = " << restoredForceIrng
                << "; priorForceIrng     = " << priorForceIrng << std::endl;
        if (restoredMeasureIRange != priorMeasureIRange )
            std::cerr << " [Restore Mismatch!]""  restoredMeasureIRange = " << restoredMeasureIRange
                << "; priorMeasureIRange = " << priorMeasureIRange << std::endl;
        if (restoredClampImax != priorClampImax)
            std::cerr << " [Restore Mismatch!]""  restoredClampImax     = " << restoredClampImax
                << "; priorClampImax     = " << priorClampImax << std::endl;
        if (restoredClampImin != priorClampImin)
            std::cerr << " [Restore Mismatch!]""  restoredClampImin     = " << restoredClampImin
                << "; priorClampImin     = " << priorClampImin << std::endl;
#endif
#ifdef ENABLE_HOT_SWITCH_DEBUG
        return(hotSwitchDetected == false);
#else
        return(true);
#endif
    }

    //----------------------------------------------------------------------------
    // check multiple fields in the same register of each pin that their acutal values are not equal to the given values. This overload is to avoid reading the same register multiple times when more than one fields are going to be tested.
    bool checkRegisterNotEqual(const PinML& pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expectedValues)
    {
        bool           pass(true);
        const uint32_t numPins(pinML.GetNumPins());
        if (numPins < 1) {
            return pass;
        }
        const uint32_t maxRecords(verboseCount());
        const uint32_t verboseLvl(verboseLevel());
        uint32_t       displayRecords(0);

        // tuple <pin name, siteNo, rsrcName, actual value, expected value>
        std::vector<std::tuple<std::string, SITE, std::string, uint32_t, uint32_t>> rsrcNameAndRegValues;
        size_t   pinColumnWidth(10);
        size_t   resourceColumnWidth(10);
        size_t   registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));

        Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        utl_IPinML pins = UTL_GetInternalPinML(pinML);

        // for each resource item, get the name and register value, and then test the value against the expected one.
        // the results are collected and the appropriate column width for resource name is determined.
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE siteNo = siteIter.GetValue();

            for (uint32_t pinNo = 0; (pinNo < numPins); pinNo++) {
                const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);
                if (!pinSrec.Valid()) {
                    continue;
                }

                reg.setResource(pinSrec.GetTesterBusResourceItem());
                uint32_t const actualRegValue = reg.read(regNo);
                rsrcNameAndRegValues.push_back(std::make_tuple(std::string(pinSrec.GetPinName()), siteNo, std::string(pinSrec.GetResourceName()), actualRegValue, expectedValues));
                pinColumnWidth = std::max(pinColumnWidth, std::get<0>(rsrcNameAndRegValues.back()).length());
                resourceColumnWidth = std::max(resourceColumnWidth, std::get<2>(rsrcNameAndRegValues.back()).length());
                pass &= (expectedValues != ((actualRegValue & mask) >> offset));
            }
        }

        // only print the results when either any of them didn't pass the test or the verbose level is greater than 4
        if (pass && verboseLvl < 5)
            return pass;

        // print the test result of each tested field for each resource item
        const char* passFail[] = { "*F*", " P " };
        dprintf("Check register:\n");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "not be  ", "P/F");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");

        for (auto rsrcNameAndRegValue : rsrcNameAndRegValues) {
            std::string const& pinName         (std::get<0>(rsrcNameAndRegValue));
            uint32_t    const& siteNo          (std::get<1>(rsrcNameAndRegValue));
            std::string const& rsrcName        (std::get<2>(rsrcNameAndRegValue));
            uint32_t    const& regValue        (std::get<3>(rsrcNameAndRegValue));
            uint32_t    const& expectedRegValue(std::get<4>(rsrcNameAndRegValue));
            uint32_t    const actualValue  ((regValue         & mask) >> offset);
            uint32_t    const expectedValue((expectedRegValue & mask) >> offset);
            bool        const result       (expectedValue != actualValue                );
            dprintf("    %-*s%5d %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                pinColumnWidth     , pinName.c_str(),
                siteNo,
                resourceColumnWidth, rsrcName.c_str(),
                registerColumnWidth, regName,
                mask,
                offset, actualValue, expectedValue, passFail[result]);
            ++displayRecords;
            if (displayRecords >= maxRecords) {
                break;
            }
            if (displayRecords >= maxRecords) {
                break;
            }
        }
        dprintf("\n");

        return pass;
    }

    void CheckDefaultsByAPIs(const PinML& pins)
    {
        IMPORT_UT_CONTEXT();
        // Levels
        VERBOSE_CHECK(checkClose(pins, VI100_VOH_DFLT, TMU.GetVoh(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_VOL_DFLT, TMU.GetVol(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_IOH_DFLT, TMU.GetIoh(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_IOL_DFLT, TMU.GetIol(pins), PRECISION));
        // Triggers
        VERBOSE_CHECK(checkEqual(pins, VI100_EDGE_TYPE_DFLT, TMU.GetTriggerEdge(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_TRIGGER_EVENT_DELAY_DFLT, TMU.GetTriggerEventDelay(pins)));
        VERBOSE_CHECK(checkEqual(pins, "", TMU.GetTriggerSyncRef(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_TRIGGER_TIME_DELAY_DFLT, TMU.GetTriggerTimeDelay(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_TRIGGER_TYPE_DFLT, TMU.GetTriggerType(pins)));
        // Measure Setups
        VERBOSE_CHECK(checkEqual(pins, VI100_DIGITIZE_MODE_DFLT, TMU.GetDigitizeMode(pins)));
        VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_MEASURE_MODE_DFLT, TMU.GetMeasureMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_MEASURE_SAMPLES_DFLT, TMU.GetMeasureSamples(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_START_COMPARATOR_DFLT, TMU.GetStartComparator(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_START_EDGE_DFLT, TMU.GetStartEdge(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_STOP_COMPARATOR_DFLT, TMU.GetStopComparator(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_STOP_EDGE_DFLT, TMU.GetStopEdge(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_MEASURE_TYPE_DFLT, TMU.GetMeasurementType(pins)));
        // MeasureFrequencyByCount
        if (!isSimMode) {
            FloatM1D const floatM1Dvoid(UTL_VOID);
            FloatM1D result_GateTime;
            FloatM1D result_Resolution;

            // TM_FREQ_CTR_CTR is reset to 0 only when TM_FREQ_CTR.EN = 1, so ReadPulseCount won't be 0 after calling Initialize
            VERBOSE(TMU.ReadGateTime(pins, result_GateTime, floatM1Dvoid));
            VERBOSE_CHECK(checkClose(pins, 0, result_GateTime, PRECISION));
            VERBOSE(TMU.ReadResolution(pins, result_Resolution, floatM1Dvoid));
            VERBOSE_CHECK(checkClose(pins, NAN, result_Resolution, PRECISION));
        }
    }

    void CheckDefaultsByVIAPIs(const PinML& pins)
    {
        // IMPORTANT: A new VI API check should be added below if a new VI API is used or introduced in the TEST()
        IMPORT_UT_CONTEXT();

        //Connection
        VERBOSE_CHECK(checkEqual(pins, VI_GATE_OFF_LOZ,             VI.GetGateState(pins)));
        VERBOSE_CHECK(checkClose(      VI100_TIMEOUT_DFLT,          VI.GetTimeout(),            PRECISION));

        //Clamp
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_ICLAMP_MAX,        VI.GetClampImax(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_ICLAMP_MIN,        VI.GetClampImin(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_VCLAMP_MAX,        VI.GetClampVmax(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_VCLAMP_MIN,        VI.GetClampVmin(pins),      PRECISION));

        //Force
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEI,            VI.GetForceI(pins),         PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_IRANGE,      VI.GetForceIRange(pins),    PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,                  VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEV,            VI.GetForceV(pins),         PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE,      VI.GetForceVRange(pins),    PRECISION));

        //Measurement
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE,    VI.GetMeasureVRange(pins),  PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_IRANGE,    VI.GetMeasureIRange(pins),  PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE,    VI.GetMeasureVRange(pins),  PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_BANDWIDTH,         VI.GetBandwidth(pins),      PRECISION));
    }

    void CheckNonDefaultsByAPIs(const PinML& pins)
    {
        IMPORT_UT_CONTEXT();
        // Levels
        VERBOSE_CHECK(checkNotClose(pins, VI100_VOH_DFLT, TMU.GetVoh(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_VOL_DFLT, TMU.GetVol(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_IOH_DFLT, TMU.GetIoh(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_IOL_DFLT, TMU.GetIol(pins), PRECISION));
        // Triggers
        VERBOSE_CHECK(checkNotEqual(pins, VI100_EDGE_TYPE_DFLT, TMU.GetTriggerEdge(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_TRIGGER_EVENT_DELAY_DFLT, TMU.GetTriggerEventDelay(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, "", TMU.GetTriggerSyncRef(pins)));
        VERBOSE_CHECK(checkNotClose(pins, VI100_TRIGGER_TIME_DELAY_DFLT, TMU.GetTriggerTimeDelay(pins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_TRIGGER_TYPE_DFLT, TMU.GetTriggerType(pins)));
        // Measure Setups
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DIGITIZE_MODE_DFLT, TMU.GetDigitizeMode(pins)));
        VERBOSE_CHECK(checkNotClose(pins, UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue(pins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_MEASURE_MODE_DFLT, TMU.GetMeasureMode(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_MEASURE_SAMPLES_DFLT, TMU.GetMeasureSamples(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_START_COMPARATOR_DFLT, TMU.GetStartComparator(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_START_EDGE_DFLT, TMU.GetStartEdge(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_STOP_COMPARATOR_DFLT, TMU.GetStopComparator(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_STOP_EDGE_DFLT, TMU.GetStopEdge(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_MEASURE_TYPE_DFLT, TMU.GetMeasurementType(pins)));
        // MeasureFrequencyByCount
        if (!isSimMode) {
            FloatM1D const floatM1Dvoid(UTL_VOID);
            UnsignedM1D result_pulseCount;
            FloatM1D result_GateTime;
            FloatM1D result_Resolution;

            VERBOSE(TMU.ReadPulseCount(pins, result_pulseCount, 0));
            VERBOSE_CHECK(checkNotEqual(pins, 0, result_pulseCount));

            VERBOSE(TMU.ReadGateTime(pins, result_GateTime, floatM1Dvoid));
            VERBOSE_CHECK(checkNotClose(pins, 0, result_GateTime, PRECISION));

            VERBOSE(TMU.ReadResolution(pins, result_Resolution, floatM1Dvoid));
            VERBOSE_CHECK(checkNotClose(pins, NAN, result_Resolution, PRECISION));
        }
    }

    void CheckNonDefaultRegisters(const PinML& pins)
    {
        IMPORT_UT_CONTEXT();
        using namespace SEG1::VIC;

        // FIXME: enable after importing fw spec 0.67
        // VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_CMPH_MVMI", TM_CMPH, TM_CMPH_MVMI, TM_CMPH_MVMI_OFFSET, 0));
        // VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_CMPH_VAL", TM_CMPH, TM_CMPH_VAL, TM_CMPH_VAL_OFFSET, 0));
        // VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_CMPL_MVMI", TM_CMPL, TM_CMPL_MVMI, TM_CMPL_MVMI_OFFSET, 0));
        // VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_CMPL_VAL", TM_CMPL, TM_CMPL_VAL, TM_CMPL_VAL_OFFSET, 0));

        VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_FREQ_CSR_EN", TM_FREQ_CSR, TM_FREQ_CSR_EN, TM_FREQ_CSR_EN_OFFSET, 0));
        VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_FREQ_GATE_GATE", TM_FREQ_GATE, TM_FREQ_GATE_GATE, TM_FREQ_GATE_GATE_OFFSET, 0));
        VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_FREQ_CTR_EN", TM_FREQ_CTR, TM_FREQ_CTR_EN, TM_FREQ_CTR_EN_OFFSET, 0));
        VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_FREQ_CTR_CMP", TM_FREQ_CTR, TM_FREQ_CTR_CMP, TM_FREQ_CTR_CMP_OFFSET, 1));
        VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_GATE_DLY_DLY", TM_GATE_DLY, TM_GATE_DLY_DLY, TM_GATE_DLY_DLY_OFFSET, 0));
        VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_TSU_CSR_TRG", TM_TSU_CSR, TM_TSU_CSR_TRG, TM_TSU_CSR_TRG_OFFSET, 0));
        VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_TSU_CSR_EN", TM_TSU_CSR, TM_TSU_CSR_EN, TM_TSU_CSR_EN_OFFSET, 0));
        VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_TSU_MODE_REC", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, 0));
        VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_TSU_MODE_REQS", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 0));

        if (!isSimMode) {
            VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_TSU_CSR_BSY", TM_TSU_CSR, TM_TSU_CSR_BSY, TM_TSU_CSR_BSY_OFFSET, 0));
            VERBOSE_CHECK(checkRegisterNotEqual(pins, "TM_TSU_MODE_BUSY", TM_TSU_MODE, TM_TSU_MODE_BUSY, TM_TSU_MODE_BUSY_OFFSET, 0));
        }
    }

    void CheckDefaultRegisters(const PinML& pins)
    {
        IMPORT_UT_CONTEXT();
        using namespace SEG1::VIC;
        // FIXME: remove local definitions after importing fw spec 0.67
        constexpr XDB::REG_ADDR_TYPE TM_CMPH = 0x258;
        constexpr XDB::REG_MASK_TYPE TM_CMPH_MVMI = 0x20000;
        constexpr int TM_CMPH_MVMI_OFFSET = 17;
        constexpr XDB::REG_MASK_TYPE TM_CMPH_VAL = 0xffff;
        constexpr int TM_CMPH_VAL_OFFSET = 0;
        constexpr XDB::REG_ADDR_TYPE TM_CMPL = 0x25C;
        constexpr XDB::REG_MASK_TYPE TM_CMPL_MVMI = 0x20000;
        constexpr int TM_CMPL_MVMI_OFFSET = 17;
        constexpr XDB::REG_MASK_TYPE TM_CMPL_VAL = 0xffff;
        constexpr int TM_CMPL_VAL_OFFSET = 0;
        //overwrite
        constexpr XDB::REG_MASK_TYPE TM_TSU_MODE_REQS = 0x1ff80;
        constexpr int TM_TSU_MODE_REQS_OFFSET = 7;

        VERBOSE_CHECK(checkRegister(pins, "TM_CMPH_MVMI", TM_CMPH, TM_CMPH_MVMI, TM_CMPH_MVMI_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_CMPH_VAL", TM_CMPH, TM_CMPH_VAL, TM_CMPH_VAL_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_CMPL_MVMI", TM_CMPL, TM_CMPL_MVMI, TM_CMPL_MVMI_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_CMPL_VAL", TM_CMPL, TM_CMPL_VAL, TM_CMPL_VAL_OFFSET, 0));

        VERBOSE_CHECK(checkRegister(pins, "TM_FREQ_CSR_EN", TM_FREQ_CSR, TM_FREQ_CSR_EN, TM_FREQ_CSR_EN_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_FREQ_CSR_BSY", TM_FREQ_CSR, TM_FREQ_CSR_BSY, TM_FREQ_CSR_BSY_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_FREQ_GATE_GATE", TM_FREQ_GATE, TM_FREQ_GATE_GATE, TM_FREQ_GATE_GATE_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_FREQ_CTR_EN", TM_FREQ_CTR, TM_FREQ_CTR_EN, TM_FREQ_CTR_EN_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_FREQ_CTR_CMP", TM_FREQ_CTR, TM_FREQ_CTR_CMP, TM_FREQ_CTR_CMP_OFFSET, 1)); //default is CHR
        VERBOSE_CHECK(checkRegister(pins, "TM_FREQ_CTR_OVF", TM_FREQ_CTR, TM_FREQ_CTR_OVF, TM_FREQ_CTR_OVF_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_GATE_DLY_DLY", TM_GATE_DLY, TM_GATE_DLY_DLY, TM_GATE_DLY_DLY_OFFSET, 0));

        VERBOSE_CHECK(checkRegister(pins, "TM_TSU_CSR_TRG", TM_TSU_CSR, TM_TSU_CSR_TRG, TM_TSU_CSR_TRG_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_TSU_CSR_EN", TM_TSU_CSR, TM_TSU_CSR_EN, TM_TSU_CSR_EN_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_TSU_CSR_BSY", TM_TSU_CSR, TM_TSU_CSR_BSY, TM_TSU_CSR_BSY_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE_CHR", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE_CHF", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE_CLR", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE_CLF", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE_REC", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, 0));
        // FIXME: enable after importing fw spec 0.67
        // VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE_REQS", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 0));
        VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE_BUSY", TM_TSU_MODE, TM_TSU_MODE_BUSY, TM_TSU_MODE_BUSY_OFFSET, 0));
    }
} // namespace VI100_TMU_UT
