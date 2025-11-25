//-----------------------------------------------------------------------------
//
// This is for some utilities that don't need to cross Uxi IPC
//
//-----------------------------------------------------------------------------

#pragma once

#include <vector>
#include <string>

#pragma GCC visibility push(default)
namespace stgcore::InstancingUtilities {
    struct SlotAndSegment
    {
        int slot;
        int segment;

        auto operator<=>(SlotAndSegment const&) const = default;
    };

    struct InstanceSlotsAndSegments
    {
        size_t                      instanceIndex;
        std::vector<SlotAndSegment> slotsAndSegments;

        auto operator<=>(InstanceSlotsAndSegments const&) const = default;
    };

    // This will throw if there is an issue parsing ProgramFile
    std::vector<InstanceSlotsAndSegments> GetSlotsAndSegmentsForAdapterBoard(std::string const& ProgramFile, std::string const& AdapterBoardName);

    struct InstanceAndSlotCounts
    {
        size_t instances;
        size_t uniqueSlots;

        auto operator<=>(InstanceAndSlotCounts const&) const = default;
    };
    InstanceAndSlotCounts GetInstanceAndSlotCounts(std::vector<InstanceSlotsAndSegments> const& instancesSlotsAndSegments);

    struct PerInstanceActiveSharedSegmentData
    {
        std::vector<int>            activeSlots;
        std::vector<int>            sharedSlots;
        std::vector<SlotAndSegment> slotSegments;

        auto operator<=>(PerInstanceActiveSharedSegmentData const&) const = default;
    };

    PerInstanceActiveSharedSegmentData GetInstanceActiveSharedSegmentData(std::vector<InstanceSlotsAndSegments> const& instancesSlotsAndSegments, size_t instanceIndex);

    // Set by utlrt, used by UTLDriverManager
    // This is not mutex locked. The set is called from tr_main, the get is called from setupInstanceConfig in UTLDriverManager
    // These can not currently happen at the same time
    void SetGlobalInstanceActiveSharedSegmentData(PerInstanceActiveSharedSegmentData &&);
    PerInstanceActiveSharedSegmentData const& GetGlobalInstanceActiveSharedSegmentData();
}
#pragma GCC visibility pop
