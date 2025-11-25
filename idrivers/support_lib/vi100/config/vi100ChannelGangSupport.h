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

#include <map>
#include <mutex>
#include "config/phx_vi100/VI100Globals.h"
#include "vi100ConfigSupport.h"

namespace LTXC {
    namespace Core {
        //forward declaration
        class Resource;
        class ResourceItem;
    }

    namespace VI100_SUP_LIB {

        class ChannelGangMgr {

        public:
            //----------------------------------------------------
            // Forward declaration & type aliases
            class ChannelKey;
            class ChannelInfo;
            using PORT            = UTL::MATRIX_PATH;
            using ChannelMap      = std::map<ChannelKey, ChannelInfo *>; 
            using ResourceItem    = Core::ResourceItem;
            using Resource        = Core::Resource;
            using GANG_MULTIPLIER = int;

            //----------------------------------------------------
            // Constants
            enum: int {NUM_RESOURCES_PER_CHANNEL = PHX_VI100::NUM_RESOURCES_PER_CHANNEL};

            //----------------------------------------------------
            // After SetActiveAdapterboard() called, each ResourceItem shall 
            //   be classified to one of the following. 
            enum class StaticCategory: int {
                STATIC_MASTER,                 // 1. must show in adapterboard
                    STATIC_SLAVE,                  // 2. must not show in adapterboard and usded by (1)
                    STATIC_NOGANG,                 // 3. must show in adapterboard 
                    ALLOW_DYNAMIC_MASTER_OR_SLAVE, // 4. must show in adapterboard and not one of the above
                    //      could be independent, gang-dynamic-master, or gang-dynamic-slave
                    ALLOW_DYNAMIC_SLAVE,           // 5. must not show in adapterboard and not one of the above
                    //      could be ungang-dynamic, or gang-dynamic-slave
                    //    All ResourceItems not classified to one of above are here. Even they do NOT appear in adapterboard.
                    };

            //----------------------------------------------------
            // This makes sense only for ALLOW_DYNAMIC_MASTER_OR_SLAVE or ALLOW_DYNAMIC_SLAVE.
            enum class DynamicCategory: int {
                UNGANG,
                    DYN_MASTER,
                    DYN_SLAVE,
                    };

            //----------------------------------------------------
            // Use slot and channel as the key of ChannelMap
            struct ChannelKey { 
                bool operator < (const ChannelKey& ot) const { return (slot << 12 | channel) < (ot.slot << 12 | ot.channel); }
                int slot    : 10; 
                int channel : 12; 
            };

            //----------------------------------------------------
            // ChannelInfo defines the ganging information of a channel.
            //   static category
            //   dynamic category
            //   slot
            //   channel
            //   gang multiplier: 1-4 is valid and 0 indicates invalid.
            //   resource id info: a channel includes multiple resource items and this records them and the usage thereof.
            //   pin type constraints: {i,v}x{max,min} and where each comes from (user defined or not)
            struct ChannelInfo {
                bool   IsInit     () const { return init; }
                bool   IsSlave    () const { return IsStaSlave()  || IsDynSlave(); } 
                bool   IsMaster   () const { return IsStaMaster() || IsDynMaster(); }
                bool   IsStaMaster() const { return staCategory == StaticCategory::STATIC_MASTER; }
                bool   IsStaSlave () const { return staCategory == StaticCategory::STATIC_SLAVE; }
                bool   IsStaNoGang() const { return staCategory == StaticCategory::STATIC_NOGANG; }
                bool   IsStatic   () const { return IsStaMaster() || IsStaSlave() || IsStaNoGang(); }
                bool   IsDynamic  () const { return !IsStatic(); }
                bool   IsDynMaster() const { return staCategory == StaticCategory::ALLOW_DYNAMIC_MASTER_OR_SLAVE && dynCategory == DynamicCategory::DYN_MASTER; }
                bool   IsDynSlave () const { return IsDynamic() && dynCategory == DynamicCategory::DYN_SLAVE; }
                bool   IsDynNoGang() const { return IsDynamic() && dynCategory == DynamicCategory::UNGANG; }
                bool AvailDynaGang() const { return IsDynamic() && dynCategory == DynamicCategory::UNGANG; }

                StaticCategory  staCategory;
                DynamicCategory dynCategory;
                int gangMultiplier : 4; //0 for invalid;
                int slot    : 10;
                int channel : 12;
            private:
                int init    :  1; //0 for uninitialized
            public:

                struct { bool used[NUM_RESOURCES_PER_CHANNEL]; int rsrcIds[NUM_RESOURCES_PER_CHANNEL]; } rsrcIdInfo;   
                struct ConstraintInfo {
                    struct { double  vMin, vMax,iMin, iMax; } value   ;
                    struct { bool    vMin, vMax,iMin, iMax; } userDef ; 
                } pinTypeConstraint;  

            ChannelInfo(): init(0) { }

            ChannelInfo(StaticCategory ista, DynamicCategory idyn, int igangX, int islot, int ichannel)
            : staCategory(ista), dynCategory(idyn), gangMultiplier(igangX), slot(islot), channel(ichannel), init(1)
                    //                    , pinTypeConstraint() //FIXME: default pin type constraint
                    , pinTypeConstraint({
                            {defaultConstraintValues.vMin, defaultConstraintValues.vMax, defaultConstraintValues.iMin, defaultConstraintValues.iMax},
                            {false,                        false,                        false,                        false                       }
                        }) 
                {   }

                bool UseRsrcNum(int rsrcNum) {
                    for (int i = 0; i < NUM_RESOURCES_PER_CHANNEL; ++i) {
                        if (rsrcNum == rsrcIdInfo.rsrcIds[i]) {
                            rsrcIdInfo.used[i] = true;
                            return true;
                        }
                    }
                    return false;
                }

                void UseAllRsrcNum  () { for (auto &v : rsrcIdInfo.used) v = true ; }
                void UnuseAllRsrcNum() { for (auto &v : rsrcIdInfo.used) v = false; }
                bool IsSameConfig   (StaticCategory ista, int igangX) const { return ista == staCategory && igangX == gangMultiplier; } //FIXME: rename it
            };
    
        private:
            //singleton
            static ChannelGangMgr& _GetReference() { 
                static ChannelGangMgr instance;
                return instance;
            }
        public:
            static ChannelGangMgr& GetReferenceNC() {
                return _GetReference();
            }

            static const ChannelGangMgr& GetReference() {
                return _GetReference();
            }

            static void SetDefaultConstraints(double vMin, double vMax, double iMin, double iMax)
                        {
                            defaultConstraintValues.vMin = vMin;
                            defaultConstraintValues.vMax = vMax;
                            defaultConstraintValues.iMin = iMin;
                            defaultConstraintValues.iMax = iMax;
                        }

        public:
            //----------------------------------------------------
            // All functions in this section are wrappers or trivial 
            //----------------------------------------------------
            static std::vector<int> GetGangOffsetList(int gangFactor) {
                if (gangFactor == 1) return {0};
                else if (gangFactor == 2) return {0, 1};
                else if (gangFactor == 3) return {0, 1, 3};
                else if (gangFactor == 4) return {0, 1, 2, 3};
                else return {};
            }
 
            //----------------------------------------------------
            // Just warp Core::ResourceManager::Reference().getResourceItem(rsrcNum)
            //----------------------------------------------------
            static const ResourceItem& GetResourceItem(int rsrcNum);

            //----------------------------------------------------
            // Just warp VI100ConfigSupport::getRelChannelId(rsrcItem)
            //----------------------------------------------------
            static int GetRelChannelId(const ResourceItem& rsrcItem);

            //----------------------------------------------------
            // Return the ChannelKey of a ResourceItem
            //----------------------------------------------------
            static ChannelKey GenChannelKey(const ResourceItem& rsrcItem) { return {rsrcItem.getSlotId(), GetRelChannelId(rsrcItem)}; }

            //---------------------------------------------------------------------------
            // Get the resource item of a pin
            //---------------------------------------------------------------------------
            //  (VI_1_B, A) => VI_1_A
            //  (VI_4_A, B) => VI_4_B
            //---------------------------------------------------------------------------
            static const ResourceItem& GetResourceItem(int rsrcNum, PORT outPort);

            //---------------------------------------------------------------------------
            // Get the port of a resource item
            //---------------------------------------------------------------------------
            //  (VI_1_B) => B
            //  (VI_4_A) => A
            //---------------------------------------------------------------------------
            static PORT GetPort(const ResourceItem& rsrcItem);

            //---------------------------------------------------------------------------
            // Get all the resources of channels contaning the input.
            //---------------------------------------------------------------------------
            //  {VI_1_B}         => {VI_1_A, VI_1_B}
            //  {VI_1_A, VI_3_B} => {VI_1_A, VI_1_B, VI_3_A, VI_3_B}
            //---------------------------------------------------------------------------
            static void ExpandChannelResource(Resource& rsrc);


        public:
            //---------------------------------------------------------------------------------------
            // This section is designed for APIs to use instead of PIN_TYP_INTERPRETER::Write().
            // These query functions are non-trivial. They might insert a new ChannelInfo into the map.
            //
            // If the desired resource item is valid but there's no corresponding ChannelInfo in the map,
            //    each function will induce the process of creating a "implicit ChannelInfo" into the map 
            //    as if the ChannelInfo were already existing. 
            //---------------------------------------------------------------------------------------

            //------------------------------------------------------------------
            // 1_A  (X2)                      => 1_A, 2_A
            // {1_A (X2), 5_B (ganged by 4) } => {1_A, 2_A, 5_B, 6_B, 7_B, 8_B}
            //------------------------------------------------------------------
            void ExpandGangResource(Resource& rsrc) const;

            //------------------------------------------------------------------
            // Return the gang multiplier of a channel containing the input. 
            //------------------------------------------------------------------
            // 1_A (X2)  => 2
            // 5_B (X4)  => 4
            //------------------------------------------------------------------
            int GetGangMultiplier(const ResourceItem& rsrcItem) const;

            //------------------------------------------------------------------
            // Return true if there's nothing gangged at all.
            //------------------------------------------------------------------
            bool IsNoGangAtAll() const { return ganggedAbsChannels.empty(); }

            //------------------------------------------------------------------
            // True: if the channel containing the input is dynamic slave or static slave
            //------------------------------------------------------------------
            bool IsSlave(const ResourceItem& rsrcItem) const;

            //------------------------------------------------------------------
            // Return the master pin if the input is a slave of a ganged group.
            // Otherwise, return the input.
            //------------------------------------------------------------------
            // 2_A (X2)  => 1_A
            // 7_B (X3)  => 5_B
            // 8_B (43)  => 5_B
            //------------------------------------------------------------------
            const ResourceItem& GetMasterResourceItem(const ResourceItem& rsrcItem) const;

            //------------------------------------------------------------------
            // Lookup the ChannelInfo in the map
            // Valid pointer: if the desired resource item is valid.
            //------------------------------------------------------------------    
            const ChannelInfo* GetChannelInfo(const ResourceItem& inRsrcItem, int chnOffset = 0) const;
            const ChannelInfo* GetChannelInfo(const ResourceItem& inRsrcItem, int chnOffset = 0);

            //------------------------------------------------------------------
            // Get all the static ganged resources constructed in PinTypeInterpreter
            //------------------------------------------------------------------
            const Core::Resource GetAllStaticGangedRsrcs() const { return staticGangedRsrcs; }


        public:
            //---------------------------------------------------------------------------------------
            // This section is designed for PIN_TYP_INTERPRETER::Write() insteadof APIs.
            // If it looks up in the table and then find nothing, it just return nullptr. Just a plain lookup.
            //---------------------------------------------------------------------------------------
            const ChannelInfo* GetChannelInfo_INTERPRETER(const ResourceItem& inRsrcItem, int chnOffset = 0) const;
            const ChannelInfo* GetChannelInfo_INTERPRETER(const ResourceItem& inRsrcItem, int chnOffset = 0);

        public:
            //---------------------------------------------------------------------------------------
            // This is desinged for PIN_TYPE_INTEPRETER::Write() to insert static information of ganging.
            //---------------------------------------------------------------------------------------
            bool InsertByINTERPRETER(const ResourceItem& inRsrcItem, StaticCategory cate, GANG_MULTIPLIER factor, int chnOffset, const ChannelInfo::ConstraintInfo& constraintInfo);    

            //---------------------------------------------------------------------------------------
            // This is desinged for APIs to update ganging information of the desired channel.
            //---------------------------------------------------------------------------------------
            bool UpdateByAPI(const ResourceItem& inRsrcItem, DynamicCategory cate, GANG_MULTIPLIER factor, int chnOffset = 0);
    
            //---------------------------------------------------------------------------------------
            // Reset the map
            //---------------------------------------------------------------------------------------
            void Reset();

        private:
            ChannelInfo* FindChannelInfo             (const ResourceItem& rsrcItem)                       const;
            ChannelInfo* GetChannelInfo_INTERPRETER_X(const ResourceItem& inRsrcItem, int chnOffset = 0);
            ChannelInfo* GetChannelInfo_X            (const ResourceItem& inRsrcItem, int chnOffset = 0);
            bool         SanityCheck                 (const ResourceItem& rsrcItem  , int chnOffset = 0)  const;
            void         TrackGanggedChannel         (const ChannelInfo*info);

    
    
            static ChannelInfo CreateImplicitChannelInfo(const ResourceItem& rsrcItem);
  
            // ATTENTION:
            //   This member function would CHANGE the members (mutable), though it's const.
            //   It's because the ganging state of a channel, StaticCategory::ALLOW_DYNAMIC_SLAVE, is implicitly allowed.
            //   That is, if looking up a channel of StaticCategory::ALLOW_DYNAMIC_SLAVE and finding nohting, we have to create it
            //     into the storage and return it as if it were there.
            ChannelInfo* TryInsertImplicitChannelInfo(const ResourceItem& rsrcItem) const;

        private:
            class TableChannelInfo: public N_BasicTableDerivative::AbsChnIdTable<ChannelInfo> {
            public:
                TableChannelInfo(): AbsChnIdTable(ChannelInfo()) { }
            } mutable tableChannelInfo;

            Core::Resource staticGangedRsrcs;

            std::set<int> ganggedAbsChannels; //
            
            static struct DefaultConstraintValues {double vMin, vMax, iMin, iMax;} defaultConstraintValues;

        private:
            ~ChannelGangMgr() = default;
            ChannelGangMgr() = default;
            ChannelGangMgr(const ChannelGangMgr&) = delete;
            ChannelGangMgr& operator = (const ChannelGangMgr&) = delete; 
        };

    } //end of  namespace VI100_SUP_LIB {
} //end of namespace LTXC 


