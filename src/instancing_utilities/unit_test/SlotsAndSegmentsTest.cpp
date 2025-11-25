#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>
#include <iostream>
#include <filesystem>

#include "instancing_utilities/SlotsAndSegments.h"
using namespace stgcore::InstancingUtilities;

namespace fs = std::filesystem;

BOOST_AUTO_TEST_SUITE(SlotsAndSegments)

BOOST_AUTO_TEST_CASE(Basic)
{
    auto testFileDir = fs::read_symlink("/proc/self/exe").parent_path().parent_path();
    auto programPath = testFileDir / "DMDxFourInstancesThirtySixSitesAdapter.uno";
    auto slotsAndSegments = GetSlotsAndSegmentsForAdapterBoard(programPath.string(), "DMDxFourInstancesThirtySixSites");
    {
        std::vector<InstanceSlotsAndSegments> expected {
            InstanceSlotsAndSegments {.instanceIndex = 0, .slotsAndSegments = {{0, -1}, {1, -1}, {3, 1}, {3, 2}, {3, 3}}},
            InstanceSlotsAndSegments {.instanceIndex = 1, .slotsAndSegments = {{0, -1}, {5, 1}, {5, 2}, {5, 3}, {7, -1}}},
            InstanceSlotsAndSegments {.instanceIndex = 2, .slotsAndSegments = {{0, -1}, {2, -1}, {4, 1}, {4, 2}, {4, 3}}},
            InstanceSlotsAndSegments {.instanceIndex = 3, .slotsAndSegments = {{0, -1}, {6, 1}, {6, 2}, {6, 3}, {8, -1}}},
        };

        BOOST_TEST(slotsAndSegments == expected);
    }

    auto instancesAndUniqueSlots = GetInstanceAndSlotCounts(slotsAndSegments);
    BOOST_TEST(instancesAndUniqueSlots.instances == 4);
    BOOST_TEST(instancesAndUniqueSlots.uniqueSlots == 9); // 0 through 8

    auto activeSharedSegmentData0 = GetInstanceActiveSharedSegmentData(slotsAndSegments, 0);
    auto activeSharedSegmentData1 = GetInstanceActiveSharedSegmentData(slotsAndSegments, 1);
    auto activeSharedSegmentData2 = GetInstanceActiveSharedSegmentData(slotsAndSegments, 2);
    auto activeSharedSegmentData3 = GetInstanceActiveSharedSegmentData(slotsAndSegments, 3);

    BOOST_TEST((activeSharedSegmentData0 != activeSharedSegmentData1));
    BOOST_TEST((activeSharedSegmentData1 != activeSharedSegmentData2));
    BOOST_TEST((activeSharedSegmentData2 != activeSharedSegmentData3));

    BOOST_TEST((activeSharedSegmentData0 == PerInstanceActiveSharedSegmentData {.activeSlots {1}, .sharedSlots {0}, .slotSegments {{3, 1}, {3, 2}, {3, 3}}}),
               "instance 0 data does not match expected");

    BOOST_TEST((activeSharedSegmentData1 == PerInstanceActiveSharedSegmentData {.activeSlots {7}, .sharedSlots {0}, .slotSegments {{5, 1}, {5, 2}, {5, 3}}}),
               "instance 1 data does not match expected");

    BOOST_TEST((activeSharedSegmentData2 == PerInstanceActiveSharedSegmentData {.activeSlots {2}, .sharedSlots {0}, .slotSegments {{4, 1}, {4, 2}, {4, 3}}}),
               "instance 2 data does not match expected");

    BOOST_TEST((activeSharedSegmentData3 == PerInstanceActiveSharedSegmentData {.activeSlots {8}, .sharedSlots {0}, .slotSegments {{6, 1}, {6, 2}, {6, 3}}}),
               "instance 3 data does not match expected");

    auto instance0Copy = activeSharedSegmentData0;
    auto instance1Copy = activeSharedSegmentData1;
    auto instance2Copy = activeSharedSegmentData2;
    auto instance3Copy = activeSharedSegmentData3;

    SetGlobalInstanceActiveSharedSegmentData(std::move(activeSharedSegmentData0));
    BOOST_TEST((GetGlobalInstanceActiveSharedSegmentData() == instance0Copy));

    SetGlobalInstanceActiveSharedSegmentData(std::move(activeSharedSegmentData1));
    BOOST_TEST((GetGlobalInstanceActiveSharedSegmentData() == instance1Copy));

    SetGlobalInstanceActiveSharedSegmentData(std::move(activeSharedSegmentData2));
    BOOST_TEST((GetGlobalInstanceActiveSharedSegmentData() == instance2Copy));

    SetGlobalInstanceActiveSharedSegmentData(std::move(activeSharedSegmentData3));
    BOOST_TEST((GetGlobalInstanceActiveSharedSegmentData() == instance3Copy));
}

BOOST_AUTO_TEST_SUITE_END()
