/*************************************************************************\
* (c) Copyright 2021-, Cohu Inc.                                          *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include <vector>
#include "support_lib/vi100/vi100UnitTestDebug.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "support_lib/vi100/config/vi100ChannelGangSupport.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "unit_test/LtxUtso.h"

// This UT doesn't consider VI100ConfigSupport but treats its correctness as a premise.
// VI100ConfigSupport is tested in another EUT (vi100ConfigSupportLIB.cpp).
// Most parts of the golden samples of this UT are calculated with VI100ConfigSupport.


#define VI100_CHANNEL_GANG_SUPPORT_TEST_PART1 1
#define VI100_CHANNEL_GANG_SUPPORT_TEST_PART2 1

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::VI100_SUP_LIB;
using Core::Resource;
using Core::ResourceItem;

namespace 
{
    //=============================Helpler functions=====================================

    std::ostream& operator << (std::ostream& os, ChannelGangMgr::StaticCategory v) {
        struct name { ChannelGangMgr::StaticCategory e; const char *str; };
        static name strTable[] = {
            {ChannelGangMgr::StaticCategory::STATIC_MASTER,                 "STATIC_MASTER"                 },                
            {ChannelGangMgr::StaticCategory::STATIC_SLAVE,                  "STATIC_SLAVE"                  },                 
            {ChannelGangMgr::StaticCategory::STATIC_NOGANG,                 "STATIC_NOGANG"                 },                
            {ChannelGangMgr::StaticCategory::ALLOW_DYNAMIC_MASTER_OR_SLAVE, "ALLOW_DYNAMIC_MASTER_OR_SLAVE" },
        };
        bool bFound = false;
        for (auto& item: strTable) {
            if (v == item.e) {
                os << item.str;
                bFound = true;
                break;
            }
        }

        if (!bFound) 
            os << (int) v;
        
        return os;
    }

    utl_IPinML GetIPins(const PinML& pins) {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.DisableInvalidPins();
        return ipins;
    }

    const utl_PinSRec& GetPinSRec(const ResourceItem& item) {
        static bool bInit = false;
        static std::map<int, const utl_PinSRec*> mapRsrcNum2PinSRec;
        if (!bInit) {
            bInit = true;
            Core::Resource vi100Rsrc(PHX_VI100::UTL_PHX_HWTYPE_VI100_16);
            vi100Rsrc += Core::Resource(PHX_VI100::UTL_PHX_HWTYPE_VI100_32);

            for(Core::RsrcItemIter rItr(vi100Rsrc); !rItr.atEnd(); ++rItr) {
                const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(rItr->getFirstResourceItem()));
                mapRsrcNum2PinSRec[rItr->getFirstResourceItem().getRsrcNum()] = &pinSRec;
            }                                                                                       
        }

        auto iteF = mapRsrcNum2PinSRec.find(item.getRsrcNum());
        return iteF != mapRsrcNum2PinSRec.end() ? *iteF->second : utl_PinSRec::NullPinSRec();
    }

    // This is essential because those pins not defined in loadboard prints "unNamedRsrc".
    std::string GetRsrcName(const Resource& rsrc) {
        std::stringstream ss;
        int count(0);

        ss << "Rsrc(";
        for (Core::RsrcItemIter ite(rsrc); !ite.atEnd(); ++ite) {                                              
            if (count++) 
                ss << "|";
            ss << GetPinSRec(ite.getResourceItem()).GetResourceName();
        }
        ss << ")";
        return ss.str();
    }
    //=====================Helper classes================================

    struct GoldenSample {
        // gang relation of a resource item
        struct GangRelation {
            ResourceItem const * prsrcItem;
            Resource             rsrcMaster; // Identical to rsrcItem
            Resource             rsrcSlave;
            Resource             rsrcExpand; // Master + Slave
        };

        const char *const                    pszPin;           // predefined in loadboard explicitly
        int const                            chnNum;           // predefined in loadboard explicitly
        int const                            gangFactor;       // predefined in loadboard implicitly
        ChannelGangMgr::StaticCategory const scateMajorPin;    // predefined in loadboard implicitly
        PinML                                pinML;            // updated later
        utl_IPinML                           ipinML;           // updated later
        std::vector<GangRelation>            vectGangRelation; // updated later, the order is as same as ipinML
    };


    class GoldenSampleMgr {
    public:
        static const std::vector<GoldenSample>& GetSamples() { 
            static bool bUpdate = false;
            if (!bUpdate) {
                bUpdate = true;
                UpdateSamples();
            }
            return samples; 
        }

    private:
        static void UpdateSamples() {
            for (auto &sample: samples) {
                sample.pinML = PinML(sample.pszPin);
                sample.ipinML = GetIPins(sample.pinML);
                sample.vectGangRelation.reserve(sample.ipinML.GetNumPins());

                for (auto pItr = sample.ipinML.Begin(); !pItr.End(); ++pItr) {
                    const auto& rsrcItem = pItr->GetTesterBusResourceItem();
                    sample.vectGangRelation.push_back({&rsrcItem, Resource(rsrcItem), Resource(), Resource(rsrcItem)});

                    //if ganging 
                    if (sample.gangFactor > 0) {
                        for (int offset = 1; offset < sample.gangFactor; ++offset) 
                            sample.vectGangRelation.back().rsrcSlave += VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, offset);
                        sample.vectGangRelation.back().rsrcExpand += sample.vectGangRelation.back().rsrcSlave;
                    }
                }
            }
        }
        
    private:
        GoldenSampleMgr() = default;
        GoldenSampleMgr(const GoldenSampleMgr&) = delete;
        GoldenSampleMgr& operator = (const GoldenSampleMgr&) = delete;
        static std::vector<GoldenSample> samples;
    };


    //=====================Variable initialization================================

    std::vector<GoldenSample> GoldenSampleMgr::samples = {
        //  69:    __Pin { __Name = pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VINoGangPinType; 
        //  72:    __Pin { __Name = pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        //  75:    __Pin { __Name = pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        //  78:    __Pin { __Name = pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        //  90:    __Pin { __Name = pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VINoGangPinType; 
        //  93:    __Pin { __Name = pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        //  96:    __Pin { __Name = pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        //  99:    __Pin { __Name = pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        {"pin1_A", 1, 1, ChannelGangMgr::StaticCategory::STATIC_NOGANG                 },
        {"pin2_A", 2, 1, ChannelGangMgr::StaticCategory::ALLOW_DYNAMIC_MASTER_OR_SLAVE },
        {"pin3_A", 3, 2, ChannelGangMgr::StaticCategory::STATIC_MASTER                 },        
        {"pin5_A", 5, 4, ChannelGangMgr::StaticCategory::STATIC_MASTER                 },
        {"pin1_B", 1, 1, ChannelGangMgr::StaticCategory::STATIC_NOGANG                 },
        {"pin2_B", 2, 1, ChannelGangMgr::StaticCategory::ALLOW_DYNAMIC_MASTER_OR_SLAVE },
        {"pin3_B", 3, 2, ChannelGangMgr::StaticCategory::STATIC_MASTER                 },
        {"pin5_B", 5, 4, ChannelGangMgr::StaticCategory::STATIC_MASTER                 },
    };

    //=========================Variable============================================
    auto const& MgrInstance = ChannelGangMgr::GetReference;

} // end of anonymous namespace

#ifdef VI100_CHANNEL_GANG_SUPPORT_TEST_PART1
TEST(ChannelGangMgr_Part1) {


    PrintTestName();
    
    std::cout << "Testing the following non-static member functions: " << std::endl;
    std::cout << "  ChannelGangMgr::ExpandGangResource()"              << std::endl;
    std::cout << "  ChannelGangMgr::GetGangMultiplier()"               << std::endl;
    std::cout << "  ChannelGangMgr::IsSlave()"                         << std::endl;
    std::cout << "  ChannelGangMgr::GetMasterResourceItem()"           << std::endl;
    std::cout << std::endl;

    auto const& samples = GoldenSampleMgr::GetSamples();


    //iterate each sample (PinML)
    for (auto& sample: samples) {
        std::cout << sample.pinML << std::endl;

        //iterate each ipin
        unsigned uNdx = 0;
        for ( auto pinItr = sample.ipinML.Begin(); !pinItr.End(); ++pinItr, ++uNdx ) {
            const auto& rsrcItem = pinItr->GetTesterBusResourceItem();

            //calculate 
            Resource rsrcExpand(rsrcItem);
            int      gangFactor = MgrInstance().GetGangMultiplier(rsrcItem);
            bool     isSlave    = MgrInstance().IsSlave(rsrcItem);
                                  MgrInstance().ExpandGangResource(rsrcExpand);
                  
           std::cout << "  master("          << uNdx << ")"
                     << ", gangFactor: "     << gangFactor
                     << ", masterRsrcItem: " << rsrcItem 
                     << ", expandRsrc: "     << GetRsrcName(rsrcExpand)
                     << std::endl;

            //check master
            CHECK_EQUAL(sample.vectGangRelation[uNdx].rsrcExpand, rsrcExpand );
            CHECK_EQUAL(sample.gangFactor                       , gangFactor );
            CHECK_EQUAL(false                                   , isSlave    );

            //check each item of expanded resource
            unsigned expandNdx = 0;
            for (RsrcItemIter rItr(rsrcExpand); !rItr.atEnd(); ++rItr, ++expandNdx) {
                auto & itemSource      = rItr.getResourceItem();
                auto & masterCalculate = MgrInstance().GetMasterResourceItem(itemSource);
                auto & masterExpected  = *sample.vectGangRelation[uNdx].prsrcItem; 
                int    gangFactor      = MgrInstance().GetGangMultiplier(itemSource);

                std::cout << "    each of expandRsrc(" << expandNdx << ")"
                          << ", gangFactor: "          << gangFactor
                          << ", sourceRsrcItem: "      << GetRsrcName(itemSource)
                          << ", masterRrcItem: "       << GetRsrcName(masterCalculate)
                          << std::endl;
                CHECK_EQUAL(masterExpected.getRsrcNum(), masterCalculate.getRsrcNum());
                CHECK_EQUAL(sample.gangFactor                           , gangFactor );
            }
        }
    }
}
#endif


#ifdef VI100_CHANNEL_GANG_SUPPORT_TEST_PART2
TEST(ChannelGangMgr_Part2) {

    PrintTestName();
    
    std::cout << "Testing the following non-static member functions and internal structure: " << std::endl;
    std::cout << "  ChannelGangMgr::GetChannelInfo()"                                         << std::endl;
    std::cout << "  struct ChannelGangMgr::ChannelInfo"                                       << std::endl;
    std::cout << std::endl;

    auto const& samples = GoldenSampleMgr::GetSamples();
    auto GetSlaveRsrc = [](const ResourceItem& majorItem) -> Resource {
        Resource rsrcExpand(majorItem);
        MgrInstance().ExpandGangResource(rsrcExpand);            
        rsrcExpand -= majorItem;
        return rsrcExpand;
    };

    //iterate each sample (PinML)
    for (auto& sample: samples) {
        std::cout << sample.pinML << std::endl;

        //iterate each ipin
        unsigned uNdx = 0;
        for (auto pinItr = sample.ipinML.Begin(); !pinItr.End(); ++pinItr, ++uNdx) {
            const auto&     majorItem = pinItr->GetTesterBusResourceItem();
            const Resource& rsrcSlave = GetSlaveRsrc(majorItem);

            using ChnInfo = const ChannelGangMgr::ChannelInfo *;
            using GangChannelInfo = std::pair<ChnInfo, std::vector<std::pair<const ResourceItem *, ChnInfo> > >; //first: major, second: slaves
            GangChannelInfo info;

            //calculate
            info.first = MgrInstance().GetChannelInfo(majorItem);
            for (RsrcItemIter rItr(rsrcSlave); !rItr.atEnd(); ++rItr) {
                auto& item = rItr.getResourceItem();
                info.second.push_back( {&item, MgrInstance().GetChannelInfo(item)} );
            }

            std::cout << "  master("          << uNdx << ")"
                      << ", gangFactor: "     << info.first->gangMultiplier
                      << ", rsrcItem: "       << GetRsrcName(majorItem)
                      << ", staCategory: "    << info.first->staCategory
                      << ", channel: "        << info.first->channel
                      << std::endl;
            
            //checking major
            CHECK_EQUAL((int)sample.scateMajorPin, (int)info.first->staCategory);
            CHECK_EQUAL(sample.gangFactor        , info.first->gangMultiplier  );
            CHECK_EQUAL(sample.chnNum            , info.first->channel         );

            //checking each slave if any
            unsigned chnOffset = 1;
            unsigned slaveNdx  = 0;
            for (auto &slave: info.second) {
                std::cout << "    slave("         << slaveNdx << ")"
                          << ", gangFactor: "     << slave.second->gangMultiplier
                          << ", rsrcItem: "       << GetRsrcName(*slave.first)
                          << ", staCategory: "    << slave.second->staCategory
                          << ", channel: "        << slave.second->channel
                          << std::endl;

                CHECK_EQUAL((int)ChannelGangMgr::StaticCategory::STATIC_SLAVE, (int)slave.second->staCategory);
                CHECK_EQUAL(sample.gangFactor                                , slave.second->gangMultiplier  );
                CHECK_EQUAL(sample.chnNum + chnOffset                        , slave.second->channel         );
                ++chnOffset;
                ++slaveNdx;
            }
        }
    }   
}
#endif
