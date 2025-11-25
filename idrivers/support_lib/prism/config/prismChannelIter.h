#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "testerbus/resource/ResourceItem.h"
#include "testerbus/resource/GroupMapRsrcIter.h"

namespace LTXC {
    namespace PHX_PRISM {

        // ---------------------------------------------------------------------------
        // Class: AwgChannelGroupIter
        // Notes: Channel group iterator for iterating over single AWG channel (AWG_#_AP+AN+BP+BN) at a time
        // ---------------------------------------------------------------------------
        class AwgChannelGroupIter : public Core::GroupMapRsrcIter
        {
        public:
            AwgChannelGroupIter(Core::Resource const &rsrc);
            ~AwgChannelGroupIter();

            // Return current composite AWG channel group (AWG_#_AP+AN+BP+BN)
            void getGroupRsrc(Core::Resource &rsrc) const;
            // Return current composite AWG A-channel group (AWG_#_AP+AN)
            void getGroupARsrc(Core::Resource &rsrc) const;
            // Return current composite AWG B-channel group (AWG_#_BP+BN)
            void getGroupBRsrc(Core::Resource &rsrc) const;

        protected:
            virtual const Core::Resource &_getResource();
        };

        // ---------------------------------------------------------------------------
        // Class: DigChannelGroupIter
        // Notes: Channel group iterator for iterating over single DIG channel (DIG_#_AP+AN+BP+BN) at a time
        // ---------------------------------------------------------------------------
        class DigChannelGroupIter : public Core::GroupMapRsrcIter
        {
        public:
            DigChannelGroupIter(Core::Resource const &rsrc);
            ~DigChannelGroupIter();

            // Return current composite DIG channel group (DIG_#_AP+AN+BP+BN)
            void getGroupRsrc(Core::Resource &rsrc) const;
            // Return current composite DIG A-channel group (DIG_#_AP+AN)
            void getGroupARsrc(Core::Resource &rsrc) const;
            // Return current composite DIG B-channel group (DIG_#_BP+BN)
            void getGroupBRsrc(Core::Resource &rsrc) const;

        protected:
            virtual const Core::Resource &_getResource();
        };

        // ---------------------------------------------------------------------------
        // Class: AwgAltChannelGroupIter
        // Notes: Channel group iterator for iterating over single AWG+AWG_ALT channel (AWG_#_AP+AN+BP+BN+ALTP+ALTN) at a time
        // ---------------------------------------------------------------------------
        class AwgAltChannelGroupIter : public Core::GroupMapRsrcIter
        {
        public:
            AwgAltChannelGroupIter(Core::Resource const &rsrc);
            ~AwgAltChannelGroupIter();

            // Return current composite AWG channel group (AWG_#_AP+AN+BP+BN)
            void getGroupRsrc(Core::Resource &rsrc) const;
            // Return current composite AWG P-channel group (AWG_#_AP+BP)
            void getGroupPRsrc(Core::Resource &rsrc) const;
            // Return current composite AWG N-channel group (AWG_#_AN+BN)
            void getGroupNRsrc(Core::Resource &rsrc) const;

        protected:
            virtual const Core::Resource &_getResource();
        };

        // ---------------------------------------------------------------------------
        // Class: DigAltChannelGroupIter
        // Notes: Channel group iterator for iterating over single DIG+DIG_ALT channel (DIG_#_AP+AN+BP+BN+ALTP+ALTN) at a time
        // ---------------------------------------------------------------------------
        class DigAltChannelGroupIter : public Core::GroupMapRsrcIter
        {
        public:
            DigAltChannelGroupIter(Core::Resource const &rsrc);
            ~DigAltChannelGroupIter();

            // Return current composite DIG channel group (DIG_#_AP+AN+BP+BN)
            void getGroupRsrc(Core::Resource &rsrc) const;
            // Return current composite DIG P-channel group (DIG_#_AP+BP)
            void getGroupPRsrc(Core::Resource &rsrc) const;
            // Return current composite DIG N-channel group (DIG_#_AN+BN)
            void getGroupNRsrc(Core::Resource &rsrc) const;

        protected:
            virtual const Core::Resource &_getResource();
        };

        // ---------------------------------------------------------------------------
        // Class: DspChannelGroupIter
        // Notes: Channel group iterator for iterating over DSP channels (AWG1, DIG1, AWG2, DIG2, ..., AWG8, DIG8) at a time
        // ---------------------------------------------------------------------------
        class DspChannelGroupIter : public Core::GroupMapRsrcIter
        {
        public:
            DspChannelGroupIter(Core::Resource const &rsrc);
            ~DspChannelGroupIter();

            // Return current composite DSP channel group (AWG1, DIG1, AWG2, DIG2, ..., AWG8, DIG8)
            void getGroupRsrc(Core::Resource &rsrc) const;

            // Return current composite DSP (AWG or DIG) channel group's AP resource item
            const Core::ResourceItem &getAPResourceItem() const;

        protected:
            virtual const Core::Resource &_getResource();
        };

        // ---------------------------------------------------------------------------
        // Class: PrismResourceGroupManager
        // Notes: Singleton PRISM Resource Manager class use for maintaining AWG, DIG channel resource
        //        groups used by the various *ChannelGroupIter iterators.
        //        Channel groups are registered by the PRISMInstrument.cpp, Method: createSpecialGroups()
        // ---------------------------------------------------------------------------
        class PrismResourceGroupManager {
        public:
            // Returns instance to access to Core::ResourceManager::RsrcGroupMap
            static PrismResourceGroupManager *instance();

            // To register unique AWG channel resource group
            void addAwgChanRsrcGroup(int idx, Core::ResourceId const &rsrcGroup);
            // To register unique DIG channel resource group
            void addDigChanRsrcGroup(int idx, Core::ResourceId const &rsrcGroup);

            void DebugDump() const;

        private:
            // Static instance of the PortRsrcGroup manager
            static PrismResourceGroupManager * _instance;

            PrismResourceGroupManager();
            ~PrismResourceGroupManager();

            // Disallow copies of any kind.
            PrismResourceGroupManager(PrismResourceGroupManager const &) = delete;
            PrismResourceGroupManager &operator=(PrismResourceGroupManager const &) = delete;
        };
    } // namespace PHX_PRISM
} // namespace LTXC
