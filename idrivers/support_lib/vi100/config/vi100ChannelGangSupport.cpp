/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "vi100ChannelGangSupport.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/ResourceManager.h"
#include "UTL_OA_Profiler.h"

namespace LTXC {
    namespace VI100_SUP_LIB {

        ChannelGangMgr::DefaultConstraintValues ChannelGangMgr::defaultConstraintValues = {-45.0, 100.0, -0.5, 0.5 };


        //-----------------------------------------------------------------------------
        const ChannelGangMgr::ResourceItem& ChannelGangMgr::GetResourceItem(int rsrcNum) 
        {
            return Core::ResourceManager::Reference().getResourceItem(rsrcNum);
        }

        //-----------------------------------------------------------------------------
        const ChannelGangMgr::ResourceItem& ChannelGangMgr::GetResourceItem(int rsrcNum, PORT outPort) 
        {
            const ResourceItem& rsrcItem = GetResourceItem(rsrcNum);
            return VI100ConfigSupport::getChannelPortRsrcItem(rsrcItem, outPort);   
        }

        // ---------------------------------------------------------------------------
        //  (VI_1_B) => B
        //  (VI_4_A) => A
        // ---------------------------------------------------------------------------
        ChannelGangMgr::PORT ChannelGangMgr::GetPort(const ResourceItem& rsrcItem) 
        {
            return VI100ConfigSupport::getPort(rsrcItem);
        }

        // ---------------------------------------------------------------------------
        //  {VI_1_B}         => {VI_1_A, VI_1_B}
        //  {VI_1_A, VI_3_B} => {VI_1_A, VI_1_B, VI_3_A, VI_3_B}
        // ---------------------------------------------------------------------------
        void ChannelGangMgr::ExpandChannelResource(Resource& rsrc)
        {
            DO_PROFILE(UTL::Profiler p ("ChannelGangMgr::ExpandChannelResource"));

            Resource rsrcFound;
            for (Core::RsrcItemIter ite(rsrc); !ite.atEnd(); ++ite) {
                int arRsrcNum[NUM_RESOURCES_PER_CHANNEL];
                if (!VI100ConfigSupport::getAllRsrcNumsOfSameChannel(ite.getResourceItem(), arRsrcNum)) continue;
                for (auto rsrcNum: arRsrcNum)
                    rsrcFound += GetResourceItem(rsrcNum);
            }
            rsrc += rsrcFound;        
        }

        //------------------------------------------------------------------
        // 1_A  (X2)                      => 1_A, 2_A
        // {1_A (X2), 5_B (ganged by 4) } => {1_A, 2_A, 5_B, 6_B, 7_B, 8_B}
        // 1_A  (X3)                      => 1_A, 2_A, 4_A  // gang X3 using ch1, 2, 4 of a bank
        //------------------------------------------------------------------
        void ChannelGangMgr::ExpandGangResource(Resource& rsrc) const
        {
            DO_PROFILE(UTL::Profiler p ("ChannelGangMgr::ExpandGangResource"));            

            if (IsNoGangAtAll())
                return;
            
            if (rsrc.isSingle() && GetGangMultiplier(rsrc.getFirstResourceItem()) == 1) {
                return;
            }

            //FIXME: adopts array to replace map to improve the performance
            Resource rsrcFound;
            for (Core::RsrcItemIter ite(rsrc); !ite.atEnd(); ++ite) {
                const ResourceItem& rsrcItem = ite.getResourceItem();

                if (rsrcFound.contains(rsrcItem)) continue;
                const ResourceItem& masterRsrcItem = IsSlave(rsrcItem) ? GetMasterResourceItem(rsrcItem) : rsrcItem;

                int gangMultiplier = GetGangMultiplier(masterRsrcItem);
                for (int offset = 1; offset < gangMultiplier; ++offset) {
                    if (3 == gangMultiplier && 2 == offset) // gang by 3, use ch 1, 2, 4 of a bank
                        offset++;
                    rsrcFound += VI100ConfigSupport::getChannelOffsetRsrcItem(masterRsrcItem, offset);
                }
            }
            rsrc += rsrcFound;
        } 

        //-----------------------------------------------------------------------------
        int ChannelGangMgr::GetGangMultiplier(const ResourceItem& rsrcItem) const 
        {
            if (IsNoGangAtAll()) return 1;

            const ChannelInfo* chnInfo = GetChannelInfo(rsrcItem);
            return chnInfo ? chnInfo->gangMultiplier : 0;
        }

        //-----------------------------------------------------------------------------
        bool ChannelGangMgr::IsSlave(const ResourceItem& rsrcItem) const 
        {
            if (IsNoGangAtAll()) return false;

            const ChannelInfo* chnInfo = GetChannelInfo(rsrcItem);
            return chnInfo ? chnInfo->IsSlave() : false;
        }

        //------------------------------------------------------------------                                     
        // 2_A (X2)  => 1_A                                                                                      
        // 7_B (X3)  => 5_B                                                                                      
        // 8_B (x4)  => 5_B                                                                                      
        //------------------------------------------------------------------                                     
        const Core::ResourceItem &ChannelGangMgr::GetMasterResourceItem(const ResourceItem& rsrcItem) const                            
        {                              
            if (IsNoGangAtAll()) return rsrcItem;
                                                                          
            const ChannelInfo* chnInfo = GetChannelInfo(rsrcItem);                                               
            if (chnInfo && chnInfo->IsSlave()) {                                                                 
                const int divider = (chnInfo->gangMultiplier == 2) ? 2 : 4;                                      
                const int chnTarget = ((chnInfo->channel - 1) / divider) * divider + 1; //floor                  
                const int offset = chnTarget - chnInfo->channel;                                                 
                return VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, offset);                                                                                              
            }
            else
                return rsrcItem;                                                                                                                                                                                      
        }       


        //-----------------------------------------------------------------------------
        const ChannelGangMgr::ChannelInfo* ChannelGangMgr::GetChannelInfo(const ResourceItem& inRsrcItem, int chnOffset) const 
        {
            if (!SanityCheck(inRsrcItem, chnOffset)) return nullptr;
            const ResourceItem& rsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(inRsrcItem, chnOffset);
            auto * ret =  FindChannelInfo(rsrcItem);
            return ret ? ret : TryInsertImplicitChannelInfo(rsrcItem);
        }

        //-----------------------------------------------------------------------------
        const ChannelGangMgr::ChannelInfo* ChannelGangMgr::GetChannelInfo(const ResourceItem& inRsrcItem, int chnOffset) 
        {
            if (!SanityCheck(inRsrcItem, chnOffset)) return nullptr;
            const ResourceItem& rsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(inRsrcItem, chnOffset);
            auto * ret =  FindChannelInfo(rsrcItem);
            return ret ? ret : TryInsertImplicitChannelInfo(rsrcItem);
        }


        //---------------------------------------------------------------------------------------
        const ChannelGangMgr::ChannelInfo* ChannelGangMgr::GetChannelInfo_INTERPRETER(const ResourceItem& inRsrcItem, int chnOffset) const 
        {
            if (!SanityCheck(inRsrcItem, chnOffset)) return nullptr;
            const ResourceItem& rsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(inRsrcItem, chnOffset);
            return FindChannelInfo(rsrcItem);
        }

        //-----------------------------------------------------------------------------
        const ChannelGangMgr::ChannelInfo* ChannelGangMgr::GetChannelInfo_INTERPRETER(const ResourceItem& inRsrcItem, int chnOffset) 
        {
            if (!SanityCheck(inRsrcItem, chnOffset)) return nullptr;
            const ResourceItem& rsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(inRsrcItem, chnOffset);
            return FindChannelInfo(rsrcItem);
        }


        //-----------------------------------------------------------------------------
        bool ChannelGangMgr::InsertByINTERPRETER(const ResourceItem& inRsrcItem, StaticCategory cate, GANG_MULTIPLIER factor, int chnOffset, const ChannelInfo::ConstraintInfo& constraintInfo)
        {
            if (!SanityCheck(inRsrcItem, chnOffset)) return false;
            const bool isStaticGanging = (factor > 1) && (cate == StaticCategory::STATIC_MASTER || cate == StaticCategory::STATIC_SLAVE);
            const ResourceItem& rsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(inRsrcItem, chnOffset);

            ChannelInfo *pChannelInfo = GetChannelInfo_INTERPRETER_X(rsrcItem);

            //insert a new one
            if (!pChannelInfo) {
                ChannelInfo&& chnInfo = CreateImplicitChannelInfo(rsrcItem);
                chnInfo.staCategory = cate;
                chnInfo.gangMultiplier = factor;
                TrackGanggedChannel(&chnInfo);
                chnInfo.pinTypeConstraint = constraintInfo;
                if (chnInfo.IsStaNoGang()) chnInfo.UseAllRsrcNum();

                tableChannelInfo[rsrcItem] = chnInfo;
                if (isStaticGanging) 
                    staticGangedRsrcs += rsrcItem;
            
                return true;
            }
        
            //update the rsrc item of the existing channel info.
            else {
                //the configureation of input should be identical to the existing channel info.
                if (!pChannelInfo->IsSameConfig(cate, factor)) return false;

                pChannelInfo->UseRsrcNum(rsrcItem.getRsrcNum());
                
                if (isStaticGanging) 
                    staticGangedRsrcs += rsrcItem;

                return true;
            }
        }

        //-----------------------------------------------------------------------------
        bool ChannelGangMgr::UpdateByAPI(const ResourceItem& inRsrcItem, DynamicCategory cate, GANG_MULTIPLIER factor, int chnOffset) 
        {
            if (factor < 1 || factor > 4) return false;
            if (!SanityCheck(inRsrcItem, chnOffset)) return false;
            const ResourceItem& rsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(inRsrcItem, chnOffset);

            ChannelInfo *pChannelInfo = GetChannelInfo_X(rsrcItem);
            if (!pChannelInfo) return false;

            if (pChannelInfo->staCategory == StaticCategory::ALLOW_DYNAMIC_SLAVE && cate == DynamicCategory::DYN_MASTER) 
                return false;

            // rules for channel state trsansitions:
            // 1. {master, slave} => ungang          (OK) to update all rsrcItems of the channel containing the inptut rsrcItem.
            // 2. ungang => {master, slave}          (OK) to update the input rsrcItem.
            // 3. self-transition && identical gangX (OK) to update the input rsrcItem.
            // 4. Otherwise, fail
        
            // (1)
            if ((pChannelInfo->dynCategory == DynamicCategory::DYN_MASTER || pChannelInfo->dynCategory == DynamicCategory::DYN_SLAVE) && cate == DynamicCategory::UNGANG) {
                pChannelInfo->dynCategory = cate;
                pChannelInfo->gangMultiplier = 1;
                TrackGanggedChannel(pChannelInfo);
                pChannelInfo->UseAllRsrcNum();
                return true;
            }

            // (2)
            else if (pChannelInfo->dynCategory == DynamicCategory::UNGANG && (cate == DynamicCategory::DYN_MASTER || cate == DynamicCategory::DYN_SLAVE)) {
                pChannelInfo->dynCategory = cate;
                pChannelInfo->gangMultiplier = factor;
                TrackGanggedChannel(pChannelInfo);
                pChannelInfo->UnuseAllRsrcNum();
                pChannelInfo->UseRsrcNum(rsrcItem.getRsrcNum());
                return true;
            }

            // (3)
            else if (pChannelInfo->dynCategory == cate && pChannelInfo->gangMultiplier == factor) {
                pChannelInfo->UseRsrcNum(rsrcItem.getRsrcNum());
                return true;
            }

            // (4)
            else
                return false;
        }


        //-----------------------------------------------------------------------------
        void ChannelGangMgr::Reset() 
        {
            tableChannelInfo.reset();
            staticGangedRsrcs.clear();
        }

        //-----------------------------------------------------------------------------
        ChannelGangMgr::ChannelInfo* ChannelGangMgr::GetChannelInfo_INTERPRETER_X(const ResourceItem& inRsrcItem, int chnOffset) 
        {
            if (!SanityCheck(inRsrcItem, chnOffset)) return nullptr;
            const ResourceItem& rsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(inRsrcItem, chnOffset);
            return FindChannelInfo(rsrcItem);
        }

        //-----------------------------------------------------------------------------
        ChannelGangMgr::ChannelInfo* ChannelGangMgr::GetChannelInfo_X(const ResourceItem& inRsrcItem, int chnOffset) 
        {
            if (!SanityCheck(inRsrcItem, chnOffset)) return nullptr;
            const ResourceItem& rsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(inRsrcItem, chnOffset);
            auto * ret =  FindChannelInfo(rsrcItem);
            return ret ? ret : TryInsertImplicitChannelInfo(rsrcItem);
        }

        //-----------------------------------------------------------------------------
        int ChannelGangMgr::GetRelChannelId(const ResourceItem& rsrcItem) 
        {
            return VI100ConfigSupport::getRelChannelId(rsrcItem);
        }

        //-----------------------------------------------------------------------------    
        ChannelGangMgr::ChannelInfo* ChannelGangMgr::FindChannelInfo(const ResourceItem& rsrcItem) const 
        {
            if (!SanityCheck(rsrcItem)) return nullptr;
            auto& info = tableChannelInfo[rsrcItem];
            return info.IsInit() ? &tableChannelInfo[rsrcItem] : nullptr;
        }

        //-----------------------------------------------------------------------------
        // ATTENTION:
        //   This member function would CHANGE the members (mutable), though it's const.
        //   It's because the ganging state of a channel, StaticCategory::ALLOW_DYNAMIC_SLAVE, is implicitly allowed.
        //   That is, if looking up a channel of StaticCategory::ALLOW_DYNAMIC_SLAVE and finding nohting, we have to create it
        //     into the storage and return it as if it were there.
        //-----------------------------------------------------------------------------
        ChannelGangMgr::ChannelInfo* ChannelGangMgr::TryInsertImplicitChannelInfo(const ResourceItem& rsrcItem) const 
        {
            if (!SanityCheck(rsrcItem)) return nullptr;
            const ChannelInfo& chnInfo = CreateImplicitChannelInfo(rsrcItem);

            tableChannelInfo[rsrcItem] = chnInfo;
            return &tableChannelInfo[rsrcItem];
        }

        //-----------------------------------------------------------------------------
        ChannelGangMgr::ChannelInfo ChannelGangMgr::CreateImplicitChannelInfo(const ResourceItem& rsrcItem)
        {
            ChannelInfo chnInfo(StaticCategory::ALLOW_DYNAMIC_SLAVE,
                                DynamicCategory::UNGANG,
                                1, 
                                rsrcItem.getSlotId(),
                                GetRelChannelId(rsrcItem));

            VI100ConfigSupport::getAllRsrcNumsOfSameChannel(rsrcItem, chnInfo.rsrcIdInfo.rsrcIds);
            chnInfo.UseAllRsrcNum();

            return chnInfo;
        }

        //-----------------------------------------------------------------------------
        bool ChannelGangMgr::SanityCheck(const ResourceItem& rsrcItem, int chnOffset) const 
        {
            return (VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, chnOffset).getRsrcNum() != -1);
        }
        //-----------------------------------------------------------------------------
        void ChannelGangMgr::TrackGanggedChannel(const ChannelInfo*info)
        {
            if (!info) return;
            const int absChnId = info->slot * PHX_VI100::MAX_CHANNELS_PER_BOARD_32 + info->channel;
            if (info->gangMultiplier != 1)
                ganggedAbsChannels.insert(absChnId);
            else
                ganggedAbsChannels.erase(absChnId);
        }

    } //end of  namespace VI100_SUP_LIB {
} //end of namespace LTXC 


