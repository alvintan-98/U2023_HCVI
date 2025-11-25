/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "prismChannelIter.h"
#include "config/phx_prism/PRISMGlobals.h"
#include "testerbus/resource/SitelessHwResource.h"

using namespace LTXC;
using namespace PHX_PRISM;

namespace {
    // Local singleton members used by PrismResourceGroupManager
    Core::ResourceManager::RsrcGroupMap awgChanRsrcGroups; // to store AWG1+AWG2+...+AWG8 channel groups
    Core::ResourceManager::RsrcGroupMap digChanRsrcGroups; // to store DIG1+DIG2+...+DIG8 channel groups
    Core::ResourceManager::RsrcGroupMap dspChanRsrcGroups; // to store AWG1+DIG1+AWG2+DIG2+...+AWG8+DIG8 channel groups
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class: PrismResourceGroupManager
// ---------------------------------------------------------------------------

PrismResourceGroupManager *PrismResourceGroupManager::_instance = NULL;

// ---------------------------------------------------------------------------

PrismResourceGroupManager::PrismResourceGroupManager()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

PrismResourceGroupManager::~PrismResourceGroupManager()
{
    awgChanRsrcGroups.clear();
    digChanRsrcGroups.clear();
    dspChanRsrcGroups.clear();
}

// ---------------------------------------------------------------------------

PrismResourceGroupManager *PrismResourceGroupManager::instance()
{
    if (_instance == NULL) {
        _instance = new PrismResourceGroupManager();
    }
    return _instance;
}

// ---------------------------------------------------------------------------

void PrismResourceGroupManager::addAwgChanRsrcGroup(int idx, Core::ResourceId const &rsrcGroup)
{
    awgChanRsrcGroups.insert(Core::ResourceManager::RsrcGroupMap::value_type(idx, static_cast<Core::ResourceGroup const *>(&rsrcGroup)));
    dspChanRsrcGroups.insert(Core::ResourceManager::RsrcGroupMap::value_type(idx, static_cast<Core::ResourceGroup const *>(&rsrcGroup)));
}

// ---------------------------------------------------------------------------

void PrismResourceGroupManager::addDigChanRsrcGroup(int idx, Core::ResourceId const &rsrcGroup)
{
    digChanRsrcGroups.insert(Core::ResourceManager::RsrcGroupMap::value_type(idx, static_cast<Core::ResourceGroup const *>(&rsrcGroup)));
    dspChanRsrcGroups.insert(Core::ResourceManager::RsrcGroupMap::value_type(idx, static_cast<Core::ResourceGroup const *>(&rsrcGroup)));
}

// ---------------------------------------------------------------------------

void PrismResourceGroupManager::DebugDump() const
{
    std::cout << "Start of PrismResourceGroupManager::DebugDump()" << std::endl;

    std::cout << "    awgChanRsrcGroups.size() : " << awgChanRsrcGroups.size() << std::endl;
    int index = 0;
    for (Core::ResourceManager::RsrcGroupMap::const_iterator iter = awgChanRsrcGroups.begin(); iter != awgChanRsrcGroups.end(); ++iter, ++index) {
        std::cout << "        [" << index << "] : "  << iter->first << " => " << iter->second << " = " << *(iter->second) << std::endl;
    }
    std::cout << std::endl;

    std::cout << "    digChanRsrcGroups.size() : " << digChanRsrcGroups.size() << std::endl;
    index = 0;
    for (Core::ResourceManager::RsrcGroupMap::const_iterator iter = digChanRsrcGroups.begin(); iter != digChanRsrcGroups.end(); ++iter, ++index) {
        std::cout << "        [" << index << "] : "  << iter->first << " => " << iter->second << " = " << *(iter->second) << std::endl;
    }
    std::cout << std::endl;

    std::cout << "    dspChanRsrcGroups.size() : " << dspChanRsrcGroups.size() << std::endl;
    index = 0;
    for (Core::ResourceManager::RsrcGroupMap::const_iterator iter = dspChanRsrcGroups.begin(); iter != dspChanRsrcGroups.end(); ++iter, ++index) {
        std::cout << "        [" << index << "] : "  << iter->first << " => " << iter->second << " = " << *(iter->second) << std::endl;
    }
    std::cout << "End   of PrismResourceGroupManager::DebugDump()" << std::endl;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class: AwgChannelGroupIter
// Notes: Channel group iterator for iterating over single AWG channel (AWG_#_AP+AN+BP+BN) at a time
// ---------------------------------------------------------------------------

AwgChannelGroupIter::AwgChannelGroupIter(Core::Resource const &rsrc) :
    Core::GroupMapRsrcIter(rsrc, awgChanRsrcGroups)
{
    // Update the _siteAdjMask with AWG channel resource mask (AP, AN, BP, BN)
    static Cosmos::BitMask prismAwgRsrcBitMask(Core::SitelessHwResource(Core::Resource("AWGPRISM")).constructMask(false));
    _siteAdjMask &= prismAwgRsrcBitMask;
    _setBegin(); // Perform _setBegin again with updated _siteAdjMask
}

// ---------------------------------------------------------------------------

AwgChannelGroupIter::~AwgChannelGroupIter()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

const Core::Resource &AwgChannelGroupIter::_getResource()
{
    Core::GroupMapRsrcIter::_getResource();

    // Update the _myRsrc with AWG channel resource mask (AP, AN, BP, BN)
    static Core::Resource prismAwgRsrc("AWGPRISM");
    _myRsrc &= prismAwgRsrc;
    return _myRsrc;
}

// ---------------------------------------------------------------------------

// Return current composite AWG channel group (AWG_#_AP+AN+BP+BN)
void AwgChannelGroupIter::getGroupRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with AWG channel resource mask (AP, AN, BP, BN)
        static Core::Resource prismAwgRsrc("AWGPRISM");
        rsrc &= prismAwgRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------

// Return current composite AWG A-channel group (AWG_#_AP+AN)
void AwgChannelGroupIter::getGroupARsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with AWG A-channel resource mask (AP, AN)
        static Core::Resource prismAwgARsrc("PRISM_AWG_A");
        rsrc &= prismAwgARsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------

// Return current composite AWG B-channel group (AWG_#_BP+BN)
void AwgChannelGroupIter::getGroupBRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with AWG B-channel resource mask (BP, BN)
        static Core::Resource prismAwgBRsrc("PRISM_AWG_B");
        rsrc &= prismAwgBRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class: DigChannelGroupIter
// Notes: Channel group iterator for iterating over single DIG channel (DIG_#_AP+AN+BP+BN) at a time
// ---------------------------------------------------------------------------

DigChannelGroupIter::DigChannelGroupIter(Core::Resource const &rsrc) :
    Core::GroupMapRsrcIter(rsrc, digChanRsrcGroups)
{
    // Update the _siteAdjMask with DIG channel resource mask (AP, AN, BP, BN)
    static Cosmos::BitMask prismDigRsrcBitMask(Core::SitelessHwResource(Core::Resource("DIGPRISM")).constructMask(false));
    _siteAdjMask &= prismDigRsrcBitMask;
    _setBegin(); // Perform _setBegin again with updated _siteAdjMask
}

// ---------------------------------------------------------------------------

DigChannelGroupIter::~DigChannelGroupIter()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

const Core::Resource &DigChannelGroupIter::_getResource()
{
    Core::GroupMapRsrcIter::_getResource();

    // Update the _myRsrc with DIG channel resource mask (AP, AN, BP, BN)
    static Core::Resource prismDigRsrc("DIGPRISM");
    _myRsrc &= prismDigRsrc;
    return _myRsrc;
}

// ---------------------------------------------------------------------------

// Return current composite DIG channel group (DIG_#_AP+AN+BP+BN)
void DigChannelGroupIter::getGroupRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with DIG channel resource mask (AP, AN, BP, BN)
        static Core::Resource prismDigRsrc("DIGPRISM");
        rsrc &= prismDigRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------

// Return current composite DIG A-channel group (DIG_#_AP+AN)
void DigChannelGroupIter::getGroupARsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with DIG A-channel resource mask (AP, AN)
        static Core::Resource prismDigARsrc("PRISM_DIG_A");
        rsrc &= prismDigARsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------

// Return current composite DIG B-channel group (DIG_#_BP+BN)
void DigChannelGroupIter::getGroupBRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with DIG B-channel resource mask (BP, BN)
        static Core::Resource prismDigBRsrc("PRISM_DIG_B");
        rsrc &= prismDigBRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class: AwgAltChannelGroupIter
// Notes: Channel group iterator for iterating over single AWG channel (AWG_#_AP+AN+BP+BN) at a time
// ---------------------------------------------------------------------------

AwgAltChannelGroupIter::AwgAltChannelGroupIter(Core::Resource const &rsrc) :
    Core::GroupMapRsrcIter(rsrc, awgChanRsrcGroups)
{
    // Update the _siteAdjMask with AWG+AWG_ALT channel resource mask (AP, AN, BP, BN, ALTP, ALTN)
    static Cosmos::BitMask prismAwgPlusAltRsrcBitMask(Core::SitelessHwResource(Core::Resource("PRISM_AWG_WITH_ALT")).constructMask(false));
    _siteAdjMask &= prismAwgPlusAltRsrcBitMask;
    _setBegin(); // Perform _setBegin again with updated _siteAdjMask
}

// ---------------------------------------------------------------------------

AwgAltChannelGroupIter::~AwgAltChannelGroupIter()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

const Core::Resource &AwgAltChannelGroupIter::_getResource()
{
    Core::GroupMapRsrcIter::_getResource();

    // Update the _myRsrc with AWG+AWG_ALT channel resource mask (AP, AN, BP, BN, ALTP, ALTN)
    static Core::Resource prismAwgPlusAltRsrc("PRISM_AWG_WITH_ALT");
    _myRsrc &= prismAwgPlusAltRsrc;
    return _myRsrc;
}

// ---------------------------------------------------------------------------

// Return current composite AWG channel group (AWG_#_AP+AN+BP+BN)
void AwgAltChannelGroupIter::getGroupRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with AWG channel resource mask (AP, AN, BP, BN)
        static Core::Resource prismAwgRsrc("AWGPRISM");
        rsrc &= prismAwgRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------

// Return current composite AWG P-channel group (AWG_#_AP+BP)
void AwgAltChannelGroupIter::getGroupPRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with AWG P-channel resource mask (AP, BP)
        static Core::Resource prismAwgPRsrc("PRISM_AWG_P");
        rsrc &= prismAwgPRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------

// Return current composite AWG N-channel group (AWG_#_AN+BN)
void AwgAltChannelGroupIter::getGroupNRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with AWG N-channel resource mask (AN, BN)
        static Core::Resource prismAwgNRsrc("PRISM_AWG_N");
        rsrc &= prismAwgNRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class: DigAltChannelGroupIter
// Notes: Channel group iterator for iterating over single DIG channel (DIG_#_AP+AN+BP+BN) at a time
// ---------------------------------------------------------------------------

DigAltChannelGroupIter::DigAltChannelGroupIter(Core::Resource const &rsrc) :
    Core::GroupMapRsrcIter(rsrc, digChanRsrcGroups)
{
    // Update the _siteAdjMask with DIG+DIG_ALT channel resource mask (AP, AN, BP, BN, ALTP, ALTN)
    static Cosmos::BitMask prismDigPlusAltRsrcBitMask(Core::SitelessHwResource(Core::Resource("PRISM_DIG_WITH_ALT")).constructMask(false));
    _siteAdjMask &= prismDigPlusAltRsrcBitMask;
    _setBegin(); // Perform _setBegin again with updated _siteAdjMask
}

// ---------------------------------------------------------------------------

DigAltChannelGroupIter::~DigAltChannelGroupIter()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

const Core::Resource &DigAltChannelGroupIter::_getResource()
{
    Core::GroupMapRsrcIter::_getResource();

    // Update the _myRsrc with DIG+DIG_ALT channel resource mask (AP, AN, BP, BN, ALTP, ALTN)
    static Core::Resource prismDigPlusAltRsrc("PRISM_DIG_WITH_ALT");
    _myRsrc &= prismDigPlusAltRsrc;
    return _myRsrc;
}

// ---------------------------------------------------------------------------

// Return current composite DIG channel group (DIG_#_AP+AN+BP+BN)
void DigAltChannelGroupIter::getGroupRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with DIG channel resource mask (AP, AN, BP, BN)
        static Core::Resource prismDigRsrc("DIGPRISM");
        rsrc &= prismDigRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------

// Return current composite DIG P-channel group (DIG_#_AP+BP)
void DigAltChannelGroupIter::getGroupPRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with DIG P-channel resource mask (AP, BP)
        static Core::Resource prismDigPRsrc("PRISM_DIG_P");
        rsrc &= prismDigPRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------

// Return current composite DIG N-channel group (DIG_#_AN+BN)
void DigAltChannelGroupIter::getGroupNRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with DIG N-channel resource mask (AN, BN)
        static Core::Resource prismDigNRsrc("PRISM_DIG_N");
        rsrc &= prismDigNRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class: DspChannelGroupIter
// Notes: Channel group iterator for iterating over DSP channels (AWG1, DIG1, AWG2, DIG2, ..., AWG8, DIG8) at a time
// ---------------------------------------------------------------------------

DspChannelGroupIter::DspChannelGroupIter(Core::Resource const &rsrc) :
    Core::GroupMapRsrcIter(rsrc, dspChanRsrcGroups)
{
    // Update the _siteAdjMask with DSP channel resource mask (AWG1, DIG1, AWG2, DIG2, ..., AWG8, DIG8)
    static Cosmos::BitMask prismDspRsrcBitMask(Core::SitelessHwResource(Core::Resource("PRISM_DSP")).constructMask(false));
    _siteAdjMask &= prismDspRsrcBitMask;
    _setBegin(); // Perform _setBegin again with updated _siteAdjMask
}

// ---------------------------------------------------------------------------

DspChannelGroupIter::~DspChannelGroupIter()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

const Core::Resource &DspChannelGroupIter::_getResource()
{
    Core::GroupMapRsrcIter::_getResource();

    // Update the _myRsrc with DSP channel resource mask (AWG1, DIG1, AWG2, DIG2, ..., AWG8, DIG8)
    static Core::Resource prismAwgRsrc("PRISM_DSP");
    _myRsrc &= prismAwgRsrc;
    return _myRsrc;
}

// ---------------------------------------------------------------------------

// Return current composite DSP (AWG or DIG) channel group
void DspChannelGroupIter::getGroupRsrc(Core::Resource &rsrc) const
{
    if (_currIndex >= 0) {
        rsrc = *_current->second;
        // Update the rsrc with DSP channel resource mask (AWG1, DIG1, AWG2, DIG2, ..., AWG8, DIG8)
        static Core::Resource prismDigRsrc("PRISM_DSP");
        rsrc &= prismDigRsrc;
    }
    else {  // Return NullRsrc group.
        rsrc = Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------

// Return current composite DSP (AWG or DIG) channel group's AP resource item
const Core::ResourceItem &DspChannelGroupIter::getAPResourceItem() const
{
    if (_currIndex >= 0) {
        static Core::ResourceManager &tbRsrcMgr(Core::ResourceManager::Reference());
        return tbRsrcMgr.getResourceItem(_current->second->getMask().first());
        // return Core::Resource(*_current->second).getFirstResourceItem();
    }
    else {  // Return NullRsrc group.
        return Core::ResourceManager::Reference().getNullResourceItem();
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
