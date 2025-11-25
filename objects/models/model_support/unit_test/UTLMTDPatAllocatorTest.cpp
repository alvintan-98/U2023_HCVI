// UTLMTDPatAllocatorTest.cpp
//
// Unit test code for UTL MTD Pattern Memory Manager

#include <unit_test/LtxSutMacros.h>
#include "UTLBurstSupport.h"

bool debugPrint = false;

static double getTime()
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return ((double) ts.tv_sec) + (((double) ts.tv_nsec) / 1e9);
}

TEST(UTLMTDPatAllocatorWithHardwareLimitsFromBottom)
{
    std::vector<unsigned int> pids;
    pids.push_back(10);
    pids.push_back(11);
    pids.push_back(12);

    std::vector<unsigned int> wrdsPerPid;
    wrdsPerPid.push_back(50);
    wrdsPerPid.push_back(60);
    wrdsPerPid.push_back(70);

    std::vector<unsigned int> segmentIds1;
    segmentIds1.push_back(0);
    segmentIds1.push_back(1);
    segmentIds1.push_back(1000);
    segmentIds1.push_back(1001);

    std::vector<unsigned int> segmentIds2;
    segmentIds2.push_back(0);
    segmentIds2.push_back(1000);

    std::vector<unsigned int> segmentIds3;
    segmentIds3.push_back(1);
    segmentIds3.push_back(1000);

    std::vector<unsigned int> allSegmentIds;
    allSegmentIds.push_back(0);
    allSegmentIds.push_back(1);
    allSegmentIds.push_back(1000);
    allSegmentIds.push_back(1001);

    std::vector<unsigned int> allBoardIds;
    allBoardIds.push_back(0);
    allBoardIds.push_back(1);
    allBoardIds.push_back(1000);
    allBoardIds.push_back(1001);

    std::vector<unsigned int> allSegmentSizes;
    allSegmentSizes.push_back(1000);            // set hardware mem size to 1000
    allSegmentSizes.push_back(1000);
    allSegmentSizes.push_back(1000);
    allSegmentSizes.push_back(1000);

    std::vector<std::vector<unsigned int> > segmentIdsPerPid;
    segmentIdsPerPid.push_back(segmentIds1);
    segmentIdsPerPid.push_back(segmentIds2);
    segmentIdsPerPid.push_back(segmentIds3);

    std::vector<unsigned int> retSegmentIds;

    // no licensing check is done, just checking pattern allocation, thus key feature name is "" and size is 0
    UTLMTDPatAllocator allocator("", 0);
    allocator.ConfigureLicensing(false, allSegmentIds, allBoardIds, allSegmentSizes);

    unsigned int startAddr = 0xffffffff;
    unsigned int numWords = 0xffffffff;
    unsigned int offset = 0xffffffff;

    // allocate for this patterns, using different sizes and different segments for each pattern
    unsigned int expectedStartAddr = 0;
    for (int i = 0; i < pids.size(); i++) {
        CHECK(allocator.AllocPattern(segmentIdsPerPid[i], wrdsPerPid[i], pids[i]) == true);
        CHECK(allocator.GetPatternInfo(pids[i], startAddr, numWords, retSegmentIds) == true);
        CHECK_EQUAL(expectedStartAddr, startAddr);
        CHECK_EQUAL(wrdsPerPid[i], numWords);
        CHECK(segmentIdsPerPid[i] == retSegmentIds);
        CHECK_EQUAL(pids[i], allocator.FindPid(retSegmentIds[0], expectedStartAddr + 10, offset));
        CHECK_EQUAL(10, offset);
        expectedStartAddr += wrdsPerPid[i];
        if (debugPrint) allocator.DebugDump(stdout, 0);
    }
    // Expect at this point:
    //  SegmentId 0:    50, 60, ~890
    //  SegmentId 1:    50 ~60, 70, ~820
    //  SegmentId 1000: 50, 60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK_EQUAL(890, allocator.GetFreeSize(0));
    CHECK_EQUAL(880, allocator.GetFreeSize(1));
    CHECK_EQUAL(820, allocator.GetFreeSize(1000));
    CHECK_EQUAL(950, allocator.GetFreeSize(1001));
    CHECK_EQUAL(110, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));

    CHECK(allocator.DeallocPattern(11) == true);                        // frees 60 words on segmentIds 0 and 1000
    // Expect at this point:
    //  SegmentId 0:    50, ~950
    //  SegmentId 1:    50, ~60, 70, ~820
    //  SegmentId 1000: 50, ~60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK(allocator.GetPatternInfo(11, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 60, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(10, allocator.FindPid(segmentIds1[0], 20, offset));
    CHECK_EQUAL(20, offset);
    CHECK_EQUAL(10, allocator.FindPid(segmentIds1[0], 0, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(950, allocator.GetFreeSize(0));
    CHECK_EQUAL(880, allocator.GetFreeSize(1));
    CHECK_EQUAL(880, allocator.GetFreeSize(1000));
    CHECK_EQUAL(950, allocator.GetFreeSize(1001));
    CHECK_EQUAL(50, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 30, 13, 5) == true);      // modulo 5; allocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, ~920
    //  SegmentId 1:    50, 30, ~30, 70, ~820
    //  SegmentId 1000: 50, 30, ~30, 70, ~820
    //  SegmentId 1001: 50, 30, ~920
    CHECK(allocator.GetPatternInfo(13, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(50, startAddr);
    CHECK_EQUAL(30, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(13, allocator.FindPid(retSegmentIds[0], 50, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 4) == true);      // modulo 4; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, 20, ~900
    //  SegmentId 1:    50, 30, 20, ~10, 70, ~820
    //  SegmentId 1000: 50, 30, 20, ~10, 70, ~820
    //  SegmentId 1001: 50, 30, 20, ~900
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(80, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], 80 + 19, offset));
    CHECK_EQUAL(19, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 5, 15, 25) == true);      // modulo 25; allocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, 20, 5, ~895
    //  SegmentId 1:    50, 30, 20, 5, ~5, 70, ~820
    //  SegmentId 1000: 50, 30, 20, 5, ~5, 70, ~820
    //  SegmentId 1001: 50, 30, 20, 5, ~895
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(100, startAddr);
    CHECK_EQUAL(5, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(15, allocator.FindPid(retSegmentIds[0], 100 + 3, offset));
    CHECK_EQUAL(3, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(13) == true);                        // deallocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~30, 20, 5, ~895
    //  SegmentId 1:    50, ~30, 20, 5, ~5, 70, ~820
    //  SegmentId 1000: 50, ~30, 20, 5, ~5, 70, ~820
    //  SegmentId 1001: 50, ~30, 20, 5, ~895
    CHECK(allocator.GetPatternInfo(10, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(50, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 400, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(15) == true);                        // deallocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~30, 20, ~900
    //  SegmentId 1:    50, ~30, 20, ~10, 70, ~820
    //  SegmentId 1000: 50, ~30, 20, ~10, 70, ~820
    //  SegmentId 1001: 50, ~30, 20, ~900
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 100 + 3, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(14) == true);                        // deallocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~950
    //  SegmentId 1:    50, ~60, 70, ~820
    //  SegmentId 1000: 50, ~60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK(allocator.GetPatternInfo(12, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(110, startAddr);
    CHECK_EQUAL(70, numWords);
    CHECK(segmentIds3 == retSegmentIds);
    CHECK_EQUAL(12, allocator.FindPid(retSegmentIds[0], 110, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(50, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 100) == true);    // modulo 100; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, ~780
    //  SegmentId 1:    50, ~60, 70, ~20, 20, ~780
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~780
    //  SegmentId 1001: 50, ~150, 20, ~780
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(200, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], 200 + 19, offset));
    CHECK_EQUAL(19, offset);
    CHECK_EQUAL(930, allocator.GetFreeSize(0));
    CHECK_EQUAL(860, allocator.GetFreeSize(1));
    CHECK_EQUAL(220, allocator.GetUsedSize(0));
    CHECK_EQUAL(220, allocator.GetUsedSize(1));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 900, 13) == false);       // not enough memory on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~950
    //  SegmentId 1:    50, ~60, 70, ~820
    //  SegmentId 1000: 50, ~60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK(allocator.GetPatternInfo(12, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(110, startAddr);
    CHECK_EQUAL(70, numWords);
    CHECK(segmentIds3 == retSegmentIds);
    CHECK_EQUAL(12, allocator.FindPid(retSegmentIds[0], 110, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);
}

TEST(UTLMTDPatAllocatorWithHardwareLimitsFromTop)
{
    std::vector<unsigned int> pids;
    pids.push_back(10);
    pids.push_back(11);
    pids.push_back(12);

    std::vector<unsigned int> wrdsPerPid;
    wrdsPerPid.push_back(50);
    wrdsPerPid.push_back(60);
    wrdsPerPid.push_back(70);

    std::vector<unsigned int> segmentIds1;
    segmentIds1.push_back(0);
    segmentIds1.push_back(1);
    segmentIds1.push_back(1000);
    segmentIds1.push_back(1001);

    std::vector<unsigned int> segmentIds2;
    segmentIds2.push_back(0);
    segmentIds2.push_back(1000);

    std::vector<unsigned int> segmentIds3;
    segmentIds3.push_back(1);
    segmentIds3.push_back(1000);

    std::vector<unsigned int> allSegmentIds;
    allSegmentIds.push_back(0);
    allSegmentIds.push_back(1);
    allSegmentIds.push_back(1000);
    allSegmentIds.push_back(1001);

    std::vector<unsigned int> allBoardIds;
    allBoardIds.push_back(0);
    allBoardIds.push_back(1);
    allBoardIds.push_back(1000);
    allBoardIds.push_back(1001);

    const unsigned int memSize = 1000;
    const unsigned int maxAddr = memSize - 1;

    std::vector<unsigned int> allSegmentSizes;
    allSegmentSizes.push_back(memSize);            // set hardware mem size to 1000
    allSegmentSizes.push_back(memSize);
    allSegmentSizes.push_back(memSize);
    allSegmentSizes.push_back(memSize);

    std::vector<std::vector<unsigned int> > segmentIdsPerPid;
    segmentIdsPerPid.push_back(segmentIds1);
    segmentIdsPerPid.push_back(segmentIds2);
    segmentIdsPerPid.push_back(segmentIds3);

    std::vector<unsigned int> retSegmentIds;

    // no licensing check is done, just checking pattern allocation, thus key feature name is "" and size is 0
    UTLMTDPatAllocator allocator("", 0);
    allocator.ConfigureLicensing(false, allSegmentIds, allBoardIds, allSegmentSizes);

    unsigned int startAddr = 0xffffffff;
    unsigned int numWords = 0xffffffff;
    unsigned int offset = 0xffffffff;

    const bool fromTop = true;

    // allocate for this patterns, using different sizes and different segments for each pattern
    unsigned int expectedStartAddr = memSize;
    for (int i = 0; i < pids.size(); i++) {
        CHECK(allocator.AllocPattern(segmentIdsPerPid[i], wrdsPerPid[i], pids[i], 1, fromTop) == true);
        CHECK(allocator.GetPatternInfo(pids[i], startAddr, numWords, retSegmentIds) == true);
        expectedStartAddr -= wrdsPerPid[i];
        CHECK_EQUAL(expectedStartAddr, startAddr);
        CHECK_EQUAL(wrdsPerPid[i], numWords);
        CHECK(segmentIdsPerPid[i] == retSegmentIds);
        CHECK_EQUAL(pids[i], allocator.FindPid(retSegmentIds[0], expectedStartAddr + 10, offset));
        CHECK_EQUAL(10, offset);
        if (debugPrint) allocator.DebugDump(stdout, 0);
    }
    // Expect at this point:
    //  SegmentId 0:         ~890, 60, 50
    //  SegmentId 1:    ~820, 70, ~60, 50
    //  SegmentId 1000:  ~820, 70, 60, 50
    //  SegmentId 1001:          ~950, 50
    CHECK_EQUAL(890, allocator.GetFreeSize(0));
    CHECK_EQUAL(880, allocator.GetFreeSize(1));
    CHECK_EQUAL(820, allocator.GetFreeSize(1000));
    CHECK_EQUAL(950, allocator.GetFreeSize(1001));
    CHECK_EQUAL(110, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));

    CHECK(allocator.DeallocPattern(11) == true);                        // frees 60 words on segmentIds 0 and 1000
    // Expect at this point:
    //  SegmentId 0:             ~950, 50
    //  SegmentId 1:    ~820, 70, ~60, 50
    //  SegmentId 1000: ~820, 70, ~60, 50
    //  SegmentId 1001:          ~950, 50
    CHECK(allocator.GetPatternInfo(11, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], maxAddr-60, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(10, allocator.FindPid(segmentIds1[0], maxAddr-20, offset));
    CHECK_EQUAL(29, offset);
    CHECK_EQUAL(10, allocator.FindPid(segmentIds1[0], maxAddr-0, offset));
    CHECK_EQUAL(49, offset);
    CHECK_EQUAL(950, allocator.GetFreeSize(0));
    CHECK_EQUAL(880, allocator.GetFreeSize(1));
    CHECK_EQUAL(880, allocator.GetFreeSize(1000));
    CHECK_EQUAL(950, allocator.GetFreeSize(1001));
    CHECK_EQUAL(50, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 30, 13, 5, fromTop) == true);      // modulo 5; allocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:             ~920, 30, 50
    //  SegmentId 1:    ~820, 70, ~30, 30, 50
    //  SegmentId 1000: ~820, 70, ~30, 30, 50
    //  SegmentId 1001:          ~920, 30, 50
    expectedStartAddr = memSize - 80;
    CHECK(allocator.GetPatternInfo(13, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(expectedStartAddr, startAddr);
    CHECK_EQUAL(30, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(13, allocator.FindPid(retSegmentIds[0], expectedStartAddr, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 4, fromTop) == true);      // modulo 4; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:             ~900, 20, 30, 50
    //  SegmentId 1:    ~820, 70, ~10, 20, 30, 50
    //  SegmentId 1000: ~820, 70, ~10, 20, 30, 50
    //  SegmentId 1001:          ~900, 20, 30, 50
    expectedStartAddr = memSize - 100;
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(expectedStartAddr, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], expectedStartAddr + 19, offset));
    CHECK_EQUAL(19, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 5, 15, 5, fromTop) == true);      // modulo 25; allocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:            ~895, 5, 20, 30, 50
    //  SegmentId 1:    ~820, 70, ~5, 5, 20, 30, 50
    //  SegmentId 1000: ~820, 70, ~5, 5, 20, 30, 50
    //  SegmentId 1001:         ~895, 5, 20, 30, 50
    expectedStartAddr = memSize - 105;
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(expectedStartAddr, startAddr);
    CHECK_EQUAL(5, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(15, allocator.FindPid(retSegmentIds[0], expectedStartAddr + 3, offset));
    CHECK_EQUAL(3, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(13) == true);                        // deallocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:            ~895, 5, 20, ~30, 50
    //  SegmentId 1:    ~820, 70, ~5, 5, 20, ~30, 50
    //  SegmentId 1000: ~820, 70, ~5, 5, 20, ~30, 50
    //  SegmentId 1001:         ~895, 5, 20, ~30, 50
    CHECK(allocator.GetPatternInfo(10, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(memSize - 50, startAddr);
    CHECK_EQUAL(50, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 400, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(15) == true);                        // deallocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:             ~900, 20, ~30, 50
    //  SegmentId 1:    ~820, 70, ~10, 20, ~30, 50
    //  SegmentId 1000: ~820, 70, ~10, 20, ~30, 50
    //  SegmentId 1001:          ~900, 20, ~30, 50
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], memSize-100 - 3, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(14) == true);                        // deallocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:             ~950, 50
    //  SegmentId 1:    ~820, 70, ~60, 50
    //  SegmentId 1000: ~820, 70, ~60, 50
    //  SegmentId 1001:          ~950, 50
    expectedStartAddr = memSize - 180;
    CHECK(allocator.GetPatternInfo(12, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(expectedStartAddr, startAddr);
    CHECK_EQUAL(70, numWords);
    CHECK(segmentIds3 == retSegmentIds);
    CHECK_EQUAL(12, allocator.FindPid(retSegmentIds[0], expectedStartAddr, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(50, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 100, fromTop) == true);    // modulo 100; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:             ~900, 20, ~30, 50
    //  SegmentId 1:    ~820, 70, ~10, 20, ~30, 50
    //  SegmentId 1000: ~820, 70, ~10, 20, ~30, 50
    //  SegmentId 1001:          ~900, 20, ~30, 50
    expectedStartAddr = memSize - 100;
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(expectedStartAddr, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], expectedStartAddr + 19, offset));
    CHECK_EQUAL(19, offset);
    CHECK_EQUAL(930, allocator.GetFreeSize(0));
    CHECK_EQUAL(860, allocator.GetFreeSize(1));
    CHECK_EQUAL(860, allocator.GetFreeSize(1000));
    CHECK_EQUAL(930, allocator.GetFreeSize(1001));
    CHECK_EQUAL(100, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(100, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 900, 13, 1, fromTop) == false);       // not enough memory on all segments
    // Expect at this point:
    //  SegmentId 0:             ~900, 20, ~30, 50
    //  SegmentId 1:    ~820, 70, ~10, 20, ~30, 50
    //  SegmentId 1000: ~820, 70, ~10, 20, ~30, 50
    //  SegmentId 1001:          ~900, 20, ~30, 50
    expectedStartAddr = memSize - 180;
    CHECK(allocator.GetPatternInfo(12, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(expectedStartAddr, startAddr);
    CHECK_EQUAL(70, numWords);
    CHECK(segmentIds3 == retSegmentIds);
    CHECK_EQUAL(12, allocator.FindPid(retSegmentIds[0], expectedStartAddr, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);
}

TEST(UTLMTDPatAllocatorWithHardwareLimitsFromBottomTop)
{
    std::vector<unsigned int> pids;
    pids.push_back(10);
    pids.push_back(11);
    pids.push_back(12);

    std::vector<unsigned int> wrdsPerPid;
    wrdsPerPid.push_back(50);
    wrdsPerPid.push_back(60);
    wrdsPerPid.push_back(70);

    std::vector<unsigned int> segmentIds1;
    segmentIds1.push_back(0);
    segmentIds1.push_back(1);
    segmentIds1.push_back(1000);
    segmentIds1.push_back(1001);

    std::vector<unsigned int> segmentIds2;
    segmentIds2.push_back(0);
    segmentIds2.push_back(1000);

    std::vector<unsigned int> segmentIds3;
    segmentIds3.push_back(1);
    segmentIds3.push_back(1000);

    std::vector<unsigned int> allSegmentIds;
    allSegmentIds.push_back(0);
    allSegmentIds.push_back(1);
    allSegmentIds.push_back(1000);
    allSegmentIds.push_back(1001);

    std::vector<unsigned int> allBoardIds;
    allBoardIds.push_back(0);
    allBoardIds.push_back(1);
    allBoardIds.push_back(1000);
    allBoardIds.push_back(1001);

    const unsigned int memSize = 1000;
    const unsigned int maxAddr = memSize - 1;

    std::vector<unsigned int> allSegmentSizes;
    allSegmentSizes.push_back(memSize);            // set hardware mem size to 1000
    allSegmentSizes.push_back(memSize);
    allSegmentSizes.push_back(memSize);
    allSegmentSizes.push_back(memSize);

    std::vector<std::vector<unsigned int> > segmentIdsPerPid;
    segmentIdsPerPid.push_back(segmentIds1);
    segmentIdsPerPid.push_back(segmentIds2);
    segmentIdsPerPid.push_back(segmentIds3);

    std::vector<unsigned int> retSegmentIds;

    // no licensing check is done, just checking pattern allocation, thus key feature name is "" and size is 0
    UTLMTDPatAllocator allocator("", 0);
    allocator.ConfigureLicensing(false, allSegmentIds, allBoardIds, allSegmentSizes);

    unsigned int startAddr = 0xffffffff;
    unsigned int numWords = 0xffffffff;
    unsigned int offset = 0xffffffff;

    //
    // allocate from bottom
    //
 
    bool fromTop = false;

    // allocate for this patterns, using different sizes and different segments for each pattern
    unsigned int expectedStartAddr = 0;
    for (int i = 0; i < pids.size(); i++) {
        CHECK(allocator.AllocPattern(segmentIdsPerPid[i], wrdsPerPid[i], pids[i], 1, fromTop) == true);
        CHECK(allocator.GetPatternInfo(pids[i], startAddr, numWords, retSegmentIds) == true);
        CHECK_EQUAL(expectedStartAddr, startAddr);
        CHECK_EQUAL(wrdsPerPid[i], numWords);
        CHECK(segmentIdsPerPid[i] == retSegmentIds);
        CHECK_EQUAL(pids[i], allocator.FindPid(retSegmentIds[0], expectedStartAddr + 10, offset));
        CHECK_EQUAL(10, offset);
        expectedStartAddr += wrdsPerPid[i];
        if (debugPrint) allocator.DebugDump(stdout, 0);
    }
    // Expect at this point:
    //  SegmentId 0:    50, 60, ~890
    //  SegmentId 1:    50 ~60, 70, ~820
    //  SegmentId 1000: 50, 60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK_EQUAL(890, allocator.GetFreeSize(0));
    CHECK_EQUAL(880, allocator.GetFreeSize(1));
    CHECK_EQUAL(820, allocator.GetFreeSize(1000));
    CHECK_EQUAL(950, allocator.GetFreeSize(1001));
    CHECK_EQUAL(110, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));

    CHECK(allocator.DeallocPattern(11) == true);                        // frees 60 words on segmentIds 0 and 1000
    // Expect at this point:
    //  SegmentId 0:    50, ~950
    //  SegmentId 1:    50, ~60, 70, ~820
    //  SegmentId 1000: 50, ~60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK(allocator.GetPatternInfo(11, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 60, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(10, allocator.FindPid(segmentIds1[0], 20, offset));
    CHECK_EQUAL(20, offset);
    CHECK_EQUAL(10, allocator.FindPid(segmentIds1[0], 0, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(950, allocator.GetFreeSize(0));
    CHECK_EQUAL(880, allocator.GetFreeSize(1));
    CHECK_EQUAL(880, allocator.GetFreeSize(1000));
    CHECK_EQUAL(950, allocator.GetFreeSize(1001));
    CHECK_EQUAL(50, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 30, 13, 5, fromTop) == true);      // modulo 5; allocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, ~920
    //  SegmentId 1:    50, 30, ~30, 70, ~820
    //  SegmentId 1000: 50, 30, ~30, 70, ~820
    //  SegmentId 1001: 50, 30, ~920
    CHECK(allocator.GetPatternInfo(13, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(50, startAddr);
    CHECK_EQUAL(30, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(13, allocator.FindPid(retSegmentIds[0], 50, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 4, fromTop) == true);      // modulo 4; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, 20, ~900
    //  SegmentId 1:    50, 30, 20, ~10, 70, ~820
    //  SegmentId 1000: 50, 30, 20, ~10, 70, ~820
    //  SegmentId 1001: 50, 30, 20, ~900
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(80, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], 80 + 19, offset));
    CHECK_EQUAL(19, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 5, 15, 25, fromTop) == true);      // modulo 25; allocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, 20, 5, ~895
    //  SegmentId 1:    50, 30, 20, 5, ~5, 70, ~820
    //  SegmentId 1000: 50, 30, 20, 5, ~5, 70, ~820
    //  SegmentId 1001: 50, 30, 20, 5, ~895
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(100, startAddr);
    CHECK_EQUAL(5, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(15, allocator.FindPid(retSegmentIds[0], 100 + 3, offset));
    CHECK_EQUAL(3, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(13) == true);                        // deallocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~30, 20, 5, ~895
    //  SegmentId 1:    50, ~30, 20, 5, ~5, 70, ~820
    //  SegmentId 1000: 50, ~30, 20, 5, ~5, 70, ~820
    //  SegmentId 1001: 50, ~30, 20, 5, ~895
    CHECK(allocator.GetPatternInfo(10, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(50, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 400, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(15) == true);                        // deallocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~30, 20, ~900
    //  SegmentId 1:    50, ~30, 20, ~10, 70, ~820
    //  SegmentId 1000: 50, ~30, 20, ~10, 70, ~820
    //  SegmentId 1001: 50, ~30, 20, ~900
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 100 + 3, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(14) == true);                        // deallocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~950
    //  SegmentId 1:    50, ~60, 70, ~820
    //  SegmentId 1000: 50, ~60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK(allocator.GetPatternInfo(12, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(110, startAddr);
    CHECK_EQUAL(70, numWords);
    CHECK(segmentIds3 == retSegmentIds);
    CHECK_EQUAL(12, allocator.FindPid(retSegmentIds[0], 110, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(50, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 100, fromTop) == true);    // modulo 100; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, ~780
    //  SegmentId 1:    50, ~60, 70, ~20, 20, ~780
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~780
    //  SegmentId 1001: 50, ~150, 20, ~780
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(200, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], 200 + 19, offset));
    CHECK_EQUAL(19, offset);
    CHECK_EQUAL(930, allocator.GetFreeSize(0));
    CHECK_EQUAL(860, allocator.GetFreeSize(1));
    CHECK_EQUAL(220, allocator.GetUsedSize(0));
    CHECK_EQUAL(220, allocator.GetUsedSize(1));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    //
    // allocate from top for this point forward
    //

    fromTop = true;

    // allocate for this patterns, using different sizes and different segments for each pattern
    expectedStartAddr = memSize;
    for (int i = 0; i < pids.size(); i++) {
        CHECK(allocator.AllocPattern(segmentIdsPerPid[i], wrdsPerPid[i], pids[i]+50, 1, fromTop) == true);
        CHECK(allocator.GetPatternInfo(pids[i]+50, startAddr, numWords, retSegmentIds) == true);
        expectedStartAddr -= wrdsPerPid[i];
        CHECK_EQUAL(expectedStartAddr, startAddr);
        CHECK_EQUAL(wrdsPerPid[i], numWords);
        CHECK(segmentIdsPerPid[i] == retSegmentIds);
        CHECK_EQUAL(pids[i]+50, allocator.FindPid(retSegmentIds[0], expectedStartAddr + 10, offset));
        CHECK_EQUAL(10, offset);
        if (debugPrint) allocator.DebugDump(stdout, 0);
    }
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, ~670, 60, 50
    //  SegmentId 1:    50, ~60, 70, ~20, 20, ~600, 70 ~60, 50
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~600, 70, 60, 50
    //  SegmentId 1001: 50, ~150, 20, ~730, 50
    CHECK_EQUAL(820, allocator.GetFreeSize(0));
    CHECK_EQUAL(740, allocator.GetFreeSize(1));
    CHECK_EQUAL(680, allocator.GetFreeSize(1000));
    CHECK_EQUAL(880, allocator.GetFreeSize(1001));
    CHECK_EQUAL(330, allocator.GetUsedSize(0));
    CHECK_EQUAL(400, allocator.GetUsedSize(1));
    CHECK_EQUAL(400, allocator.GetUsedSize(1000));
    CHECK_EQUAL(270, allocator.GetUsedSize(1001));

    CHECK(allocator.DeallocPattern(11+50) == true);                        // frees 60 words on segmentIds 0 and 1000
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, ~730, 50
    //  SegmentId 1:    50, ~60, 70, ~20, 20, ~600, 70, ~60, 50
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~600, 70, ~60, 50
    //  SegmentId 1001: 50, ~150, 20, ~730, 50
    CHECK(allocator.GetPatternInfo(11+50, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], maxAddr-60, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(10+50, allocator.FindPid(segmentIds1[0], maxAddr-20, offset));
    CHECK_EQUAL(29, offset);
    CHECK_EQUAL(10+50, allocator.FindPid(segmentIds1[0], maxAddr-0, offset));
    CHECK_EQUAL(49, offset);
    CHECK_EQUAL(880, allocator.GetFreeSize(0));
    CHECK_EQUAL(740, allocator.GetFreeSize(1));
    CHECK_EQUAL(740, allocator.GetFreeSize(1000));
    CHECK_EQUAL(880, allocator.GetFreeSize(1001));
    CHECK_EQUAL(270, allocator.GetUsedSize(0));
    CHECK_EQUAL(400, allocator.GetUsedSize(1));
    CHECK_EQUAL(400, allocator.GetUsedSize(1000));
    CHECK_EQUAL(270, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);
}

TEST(UTLMTDPatAllocatorLicenseLimitsFromBottom)
{
    std::vector<unsigned int> pids;
    pids.push_back(10);
    pids.push_back(11);
    pids.push_back(12);

    std::vector<unsigned int> wrdsPerPid;
    wrdsPerPid.push_back(50);
    wrdsPerPid.push_back(60);
    wrdsPerPid.push_back(70);

    std::vector<unsigned int> segmentIds1;
    segmentIds1.push_back(0);
    segmentIds1.push_back(1);
    segmentIds1.push_back(1000);
    segmentIds1.push_back(1001);

    std::vector<unsigned int> segmentIds2;
    segmentIds2.push_back(0);
    segmentIds2.push_back(1000);

    std::vector<unsigned int> segmentIds3;
    segmentIds3.push_back(1);
    segmentIds3.push_back(1000);

    std::vector<unsigned int> allSegmentIds;
    allSegmentIds.push_back(0);
    allSegmentIds.push_back(1);
    allSegmentIds.push_back(1000);
    allSegmentIds.push_back(1001);

    std::vector<unsigned int> allBoardIds;
    allBoardIds.push_back(0);
    allBoardIds.push_back(1);
    allBoardIds.push_back(1000);
    allBoardIds.push_back(1001);

    const unsigned int memSize = 16777216;      // 16M
    const unsigned int licSize = 8388608;       // 8M
    std::vector<unsigned int> allSegmentSizes;
    allSegmentSizes.push_back(memSize);         // set hardware mem size to 16M, license defaults to 8M in sim
    allSegmentSizes.push_back(memSize);
    allSegmentSizes.push_back(memSize);
    allSegmentSizes.push_back(memSize);

    std::vector<std::vector<unsigned int> > segmentIdsPerPid;
    segmentIdsPerPid.push_back(segmentIds1);
    segmentIdsPerPid.push_back(segmentIds2);
    segmentIdsPerPid.push_back(segmentIds3);

    std::vector<unsigned int> retSegmentIds;

    // no licensing check is done, just checking pattern allocation, thus key feature name is "" and size is 0
    UTLMTDPatAllocator allocator("", 0);
    allocator.ConfigureLicensing(false, allSegmentIds, allBoardIds, allSegmentSizes);

    unsigned int startAddr = 0xffffffff;
    unsigned int numWords = 0xffffffff;
    unsigned int offset = 0xffffffff;

    // allocate for this patterns, using different sizes and different segments for each pattern
    unsigned int expectedStartAddr = 0;
    for (int i = 0; i < pids.size(); i++) {
        CHECK(allocator.AllocPattern(segmentIdsPerPid[i], wrdsPerPid[i], pids[i]) == true);
        CHECK(allocator.GetPatternInfo(pids[i], startAddr, numWords, retSegmentIds) == true);
        CHECK_EQUAL(expectedStartAddr, startAddr);
        CHECK_EQUAL(wrdsPerPid[i], numWords);
        CHECK(segmentIdsPerPid[i] == retSegmentIds);
        CHECK_EQUAL(pids[i], allocator.FindPid(retSegmentIds[0], expectedStartAddr + 10, offset));
        CHECK_EQUAL(10, offset);
        expectedStartAddr += wrdsPerPid[i];
        if (debugPrint) allocator.DebugDump(stdout, 0);
    }

    // Expect at this point:
    //  SegmentId 0:    50, 60, ~890
    //  SegmentId 1:    50 ~60, 70, ~820
    //  SegmentId 1000: 50, 60, 70, ~820
    //  SegmentId 1001: 50, ~950

    CHECK(allocator.DeallocPattern(11) == true);                        // frees 60 words on segmentIds 0 and 1000
    // Expect at this point:
    //  SegmentId 0:    50, ~950
    //  SegmentId 1:    50, ~60, 70, ~820
    //  SegmentId 1000: 50, ~60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK(allocator.GetPatternInfo(11, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 60, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 30, 13, 5) == true);      // modulo 5; allocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, ~920
    //  SegmentId 1:    50, 30, ~30, 70, ~820
    //  SegmentId 1000: 50, 30, ~30, 70, ~820
    //  SegmentId 1001: 50, 30, ~920
    CHECK(allocator.GetPatternInfo(13, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(50, startAddr);
    CHECK_EQUAL(30, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(13, allocator.FindPid(retSegmentIds[0], 50, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 4) == true);      // modulo 4; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, 20, ~900
    //  SegmentId 1:    50, 30, 20, ~10, 70, ~820
    //  SegmentId 1000: 50, 30, 20, ~10, 70, ~820
    //  SegmentId 1001: 50, 30, 20, ~900
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(80, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], 80 + 19, offset));
    CHECK_EQUAL(19, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 5, 15, 25) == true);      // modulo 25; allocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, 20, 5, ~895
    //  SegmentId 1:    50, 30, 20, 5, ~5, 70, ~820
    //  SegmentId 1000: 50, 30, 20, 5, ~5, 70, ~820
    //  SegmentId 1001: 50, 30, 20, 5, ~895
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(100, startAddr);
    CHECK_EQUAL(5, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(15, allocator.FindPid(retSegmentIds[0], 100 + 3, offset));
    CHECK_EQUAL(3, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(13) == true);                        // deallocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~30, 20, 5, ~895
    //  SegmentId 1:    50, ~30, 20, 5, ~5, 70, ~820
    //  SegmentId 1000: 50, ~30, 20, 5, ~5, 70, ~820
    //  SegmentId 1001: 50, ~30, 20, 5, ~895
    CHECK(allocator.GetPatternInfo(10, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(50, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 400, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(15) == true);                        // deallocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~30, 20, ~900
    //  SegmentId 1:    50, ~30, 20, ~10, 70, ~820
    //  SegmentId 1000: 50, ~30, 20, ~10, 70, ~820
    //  SegmentId 1001: 50, ~30, 20, ~900
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 100 + 3, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(14) == true);                        // deallocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~950
    //  SegmentId 1:    50, ~60, 70, ~820
    //  SegmentId 1000: 50, ~60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK(allocator.GetPatternInfo(12, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(110, startAddr);
    CHECK_EQUAL(70, numWords);
    CHECK(segmentIds3 == retSegmentIds);
    CHECK_EQUAL(12, allocator.FindPid(retSegmentIds[0], 110, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 100) == true);    // modulo 100; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, ~780
    //  SegmentId 1:    50, ~60, 70, ~20, 20, ~780
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~780
    //  SegmentId 1001: 50, ~150, 20, ~780
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(200, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], 200 + 19, offset));
    CHECK_EQUAL(19, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

//     CHECK(allocator.AllocPattern(segmentIds1, licSize-220+1, 13) == false);   // not enough licensed memory
//     // Expect at this point:
//     //  SegmentId 0:    50, ~150, 20, ~780
//     //  SegmentId 1:    50, ~60, 70, ~20, 20, ~780
//     //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~780
//     //  SegmentId 1001: 50, ~150, 20, ~780
//     CHECK(allocator.GetPatternInfo(12, startAddr, numWords, retSegmentIds) == true);
//     CHECK_EQUAL(110, startAddr);
//     CHECK_EQUAL(70, numWords);
//     CHECK(segmentIds3 == retSegmentIds);
//     CHECK_EQUAL(12, allocator.FindPid(retSegmentIds[0], 110, offset));
//     CHECK_EQUAL(0, offset);
//     if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, licSize-220, 13) == true);   // should use rest of available licensed memory
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, 8288388
    //  SegmentId 1:    50, ~60, 70, ~20, 20, 8288388
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, 8288388
    //  SegmentId 1001: 50, ~150, 20, 8288388
    CHECK(allocator.GetPatternInfo(13, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(220, startAddr);
    CHECK_EQUAL(licSize-220, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(13, allocator.FindPid(retSegmentIds[0], 220+10, offset));
    CHECK_EQUAL(10, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);
}

TEST(UTLMTDPatAllocatorWithLicenseLimitsFromBottomTop)
{
    std::vector<unsigned int> pids;
    pids.push_back(10);
    pids.push_back(11);
    pids.push_back(12);

    std::vector<unsigned int> wrdsPerPid;
    wrdsPerPid.push_back(50);
    wrdsPerPid.push_back(60);
    wrdsPerPid.push_back(70);

    std::vector<unsigned int> segmentIds1;
    segmentIds1.push_back(0);
    segmentIds1.push_back(1);
    segmentIds1.push_back(1000);
    segmentIds1.push_back(1001);

    std::vector<unsigned int> segmentIds2;
    segmentIds2.push_back(0);
    segmentIds2.push_back(1000);

    std::vector<unsigned int> segmentIds3;
    segmentIds3.push_back(1);
    segmentIds3.push_back(1000);

    std::vector<unsigned int> allSegmentIds;
    allSegmentIds.push_back(0);
    allSegmentIds.push_back(1);
    allSegmentIds.push_back(1000);
    allSegmentIds.push_back(1001);

    std::vector<unsigned int> allBoardIds;
    allBoardIds.push_back(0);
    allBoardIds.push_back(1);
    allBoardIds.push_back(1000);
    allBoardIds.push_back(1001);

    const unsigned int memSize = 16777216;      // 16M
    const unsigned int licSize = 8388608;       // 8M
    const unsigned int maxAddr = memSize - 1;
    std::vector<unsigned int> allSegmentSizes;
    allSegmentSizes.push_back(memSize);         // set hardware mem size to 16M, license defaults to 8M in sim
    allSegmentSizes.push_back(memSize);
    allSegmentSizes.push_back(memSize);
    allSegmentSizes.push_back(memSize);

    std::vector<std::vector<unsigned int> > segmentIdsPerPid;
    segmentIdsPerPid.push_back(segmentIds1);
    segmentIdsPerPid.push_back(segmentIds2);
    segmentIdsPerPid.push_back(segmentIds3);

    std::vector<unsigned int> retSegmentIds;

    // no licensing check is done, just checking pattern allocation, thus key feature name is "" and size is 0
    UTLMTDPatAllocator allocator("", 0);
    allocator.ConfigureLicensing(false, allSegmentIds, allBoardIds, allSegmentSizes);

    unsigned int startAddr = 0xffffffff;
    unsigned int numWords = 0xffffffff;
    unsigned int offset = 0xffffffff;

    //
    // allocate from bottom
    //
 
    bool fromTop = false;

    // allocate for this patterns, using different sizes and different segments for each pattern
    unsigned int expectedStartAddr = 0;
    for (int i = 0; i < pids.size(); i++) {
        CHECK(allocator.AllocPattern(segmentIdsPerPid[i], wrdsPerPid[i], pids[i], 1, fromTop) == true);
        CHECK(allocator.GetPatternInfo(pids[i], startAddr, numWords, retSegmentIds) == true);
        CHECK_EQUAL(expectedStartAddr, startAddr);
        CHECK_EQUAL(wrdsPerPid[i], numWords);
        CHECK(segmentIdsPerPid[i] == retSegmentIds);
        CHECK_EQUAL(pids[i], allocator.FindPid(retSegmentIds[0], expectedStartAddr + 10, offset));
        CHECK_EQUAL(10, offset);
        expectedStartAddr += wrdsPerPid[i];
        if (debugPrint) allocator.DebugDump(stdout, 0);
    }
    // Expect at this point:
    //  SegmentId 0:    50, 60, ~890
    //  SegmentId 1:    50 ~60, 70, ~820
    //  SegmentId 1000: 50, 60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK_EQUAL(memSize-110, allocator.GetFreeSize(0));
    CHECK_EQUAL(memSize-120, allocator.GetFreeSize(1));
    CHECK_EQUAL(memSize-180, allocator.GetFreeSize(1000));
    CHECK_EQUAL(memSize-50, allocator.GetFreeSize(1001));
    CHECK_EQUAL(110, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));

    CHECK(allocator.DeallocPattern(11) == true);                        // frees 60 words on segmentIds 0 and 1000
    // Expect at this point:
    //  SegmentId 0:    50, ~950
    //  SegmentId 1:    50, ~60, 70, ~820
    //  SegmentId 1000: 50, ~60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK(allocator.GetPatternInfo(11, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 60, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(10, allocator.FindPid(segmentIds1[0], 20, offset));
    CHECK_EQUAL(20, offset);
    CHECK_EQUAL(10, allocator.FindPid(segmentIds1[0], 0, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(memSize-50, allocator.GetFreeSize(0));
    CHECK_EQUAL(memSize-120, allocator.GetFreeSize(1));
    CHECK_EQUAL(memSize-120, allocator.GetFreeSize(1000));
    CHECK_EQUAL(memSize-50, allocator.GetFreeSize(1001));
    CHECK_EQUAL(50, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 30, 13, 5, fromTop) == true);      // modulo 5; allocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, ~920
    //  SegmentId 1:    50, 30, ~30, 70, ~820
    //  SegmentId 1000: 50, 30, ~30, 70, ~820
    //  SegmentId 1001: 50, 30, ~920
    CHECK(allocator.GetPatternInfo(13, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(50, startAddr);
    CHECK_EQUAL(30, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(13, allocator.FindPid(retSegmentIds[0], 50, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 4, fromTop) == true);      // modulo 4; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, 20, ~900
    //  SegmentId 1:    50, 30, 20, ~10, 70, ~820
    //  SegmentId 1000: 50, 30, 20, ~10, 70, ~820
    //  SegmentId 1001: 50, 30, 20, ~900
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(80, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], 80 + 19, offset));
    CHECK_EQUAL(19, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 5, 15, 25, fromTop) == true);      // modulo 25; allocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, 30, 20, 5, ~895
    //  SegmentId 1:    50, 30, 20, 5, ~5, 70, ~820
    //  SegmentId 1000: 50, 30, 20, 5, ~5, 70, ~820
    //  SegmentId 1001: 50, 30, 20, 5, ~895
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(100, startAddr);
    CHECK_EQUAL(5, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(15, allocator.FindPid(retSegmentIds[0], 100 + 3, offset));
    CHECK_EQUAL(3, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(13) == true);                        // deallocates 30 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~30, 20, 5, ~895
    //  SegmentId 1:    50, ~30, 20, 5, ~5, 70, ~820
    //  SegmentId 1000: 50, ~30, 20, 5, ~5, 70, ~820
    //  SegmentId 1001: 50, ~30, 20, 5, ~895
    CHECK(allocator.GetPatternInfo(10, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(50, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 400, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(15) == true);                        // deallocates 5 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~30, 20, ~900
    //  SegmentId 1:    50, ~30, 20, ~10, 70, ~820
    //  SegmentId 1000: 50, ~30, 20, ~10, 70, ~820
    //  SegmentId 1001: 50, ~30, 20, ~900
    CHECK(allocator.GetPatternInfo(15, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], 100 + 3, offset));
    CHECK_EQUAL(0, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.DeallocPattern(14) == true);                        // deallocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~950
    //  SegmentId 1:    50, ~60, 70, ~820
    //  SegmentId 1000: 50, ~60, 70, ~820
    //  SegmentId 1001: 50, ~950
    CHECK(allocator.GetPatternInfo(12, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(110, startAddr);
    CHECK_EQUAL(70, numWords);
    CHECK(segmentIds3 == retSegmentIds);
    CHECK_EQUAL(12, allocator.FindPid(retSegmentIds[0], 110, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(50, allocator.GetUsedSize(0));
    CHECK_EQUAL(180, allocator.GetUsedSize(1));
    CHECK_EQUAL(180, allocator.GetUsedSize(1000));
    CHECK_EQUAL(50, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, 20, 14, 100, fromTop) == true);    // modulo 100; allocates 20 words on all segments
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, ~780
    //  SegmentId 1:    50, ~60, 70, ~20, 20, ~780
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~780
    //  SegmentId 1001: 50, ~150, 20, ~780
    CHECK(allocator.GetPatternInfo(14, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(200, startAddr);
    CHECK_EQUAL(20, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(14, allocator.FindPid(retSegmentIds[0], 200 + 19, offset));
    CHECK_EQUAL(19, offset);
    CHECK_EQUAL(memSize-70, allocator.GetFreeSize(0));
    CHECK_EQUAL(memSize-140, allocator.GetFreeSize(1));
    CHECK_EQUAL(220, allocator.GetUsedSize(0));
    CHECK_EQUAL(220, allocator.GetUsedSize(1));
    if (debugPrint) allocator.DebugDump(stdout, 0);

    //
    // allocate from top for this point forward
    //

    fromTop = true;

    // allocate for this patterns, using different sizes and different segments for each pattern
    expectedStartAddr = memSize;
    for (int i = 0; i < pids.size(); i++) {
        CHECK(allocator.AllocPattern(segmentIdsPerPid[i], wrdsPerPid[i], pids[i]+50, 1, fromTop) == true);
        CHECK(allocator.GetPatternInfo(pids[i]+50, startAddr, numWords, retSegmentIds) == true);
        expectedStartAddr -= wrdsPerPid[i];
        CHECK_EQUAL(expectedStartAddr, startAddr);
        CHECK_EQUAL(wrdsPerPid[i], numWords);
        CHECK(segmentIdsPerPid[i] == retSegmentIds);
        CHECK_EQUAL(pids[i]+50, allocator.FindPid(retSegmentIds[0], expectedStartAddr + 10, offset));
        CHECK_EQUAL(10, offset);
        if (debugPrint) allocator.DebugDump(stdout, 0);
    }
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, ~16M-670, 60, 50
    //  SegmentId 1:    50, ~60, 70, ~20, 20, ~16M-600, 70 ~60, 50
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~16M-600, 70, 60, 50
    //  SegmentId 1001: 50, ~150, 20, ~16M-730M, 50
    CHECK_EQUAL(memSize-180, allocator.GetFreeSize(0));
    CHECK_EQUAL(memSize-260, allocator.GetFreeSize(1));
    CHECK_EQUAL(memSize-320, allocator.GetFreeSize(1000));
    CHECK_EQUAL(memSize-120, allocator.GetFreeSize(1001));
    CHECK_EQUAL(330, allocator.GetUsedSize(0));
    CHECK_EQUAL(400, allocator.GetUsedSize(1));
    CHECK_EQUAL(400, allocator.GetUsedSize(1000));
    CHECK_EQUAL(270, allocator.GetUsedSize(1001));

    CHECK(allocator.DeallocPattern(11+50) == true);                        // frees 60 words on segmentIds 0 and 1000
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, ~16M-730, 50
    //  SegmentId 1:    50, ~60, 70, ~20, 20, ~16M-600, 70, ~60, 50
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~16M-600, 70, ~60, 50
    //  SegmentId 1001: 50, ~150, 20, ~16M-730, 50
    CHECK(allocator.GetPatternInfo(11+50, startAddr, numWords, retSegmentIds) == false);
    CHECK_EQUAL(0, startAddr);
    CHECK_EQUAL(0, numWords);
    CHECK(retSegmentIds.empty());
    CHECK_EQUAL(-1, allocator.FindPid(retSegmentIds[0], maxAddr-60, offset));
    CHECK_EQUAL(0, offset);
    CHECK_EQUAL(10+50, allocator.FindPid(segmentIds1[0], maxAddr-20, offset));
    CHECK_EQUAL(29, offset);
    CHECK_EQUAL(10+50, allocator.FindPid(segmentIds1[0], maxAddr-0, offset));
    CHECK_EQUAL(49, offset);
    CHECK_EQUAL(memSize-120, allocator.GetFreeSize(0));
    CHECK_EQUAL(memSize-260, allocator.GetFreeSize(1));
    CHECK_EQUAL(memSize-260, allocator.GetFreeSize(1000));
    CHECK_EQUAL(memSize-120, allocator.GetFreeSize(1001));
    CHECK_EQUAL(270, allocator.GetUsedSize(0));
    CHECK_EQUAL(400, allocator.GetUsedSize(1));
    CHECK_EQUAL(400, allocator.GetUsedSize(1000));
    CHECK_EQUAL(270, allocator.GetUsedSize(1001));
    if (debugPrint) allocator.DebugDump(stdout, 0);

//     CHECK(allocator.AllocPattern(segmentIds1, licSize-400+1, 13+50, 1, fromTop) == false);   // not enough licensed memory
//     // Expect at this point:
//     //  SegmentId 0:    50, ~150, 20, ~16M-730, 50
//     //  SegmentId 1:    50, ~60, 70, ~20, 20, ~16M-600, 70, ~60, 50
//     //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~16M-600, 70, ~60, 50
//     //  SegmentId 1001: 50, ~150, 20, ~16M-730, 50
//     CHECK(allocator.GetPatternInfo(12, startAddr, numWords, retSegmentIds) == true);
//     CHECK_EQUAL(110, startAddr);
//     CHECK_EQUAL(70, numWords);
//     CHECK(segmentIds3 == retSegmentIds);
//     CHECK_EQUAL(12, allocator.FindPid(retSegmentIds[0], 110, offset));
//     CHECK_EQUAL(0, offset);
//     if (debugPrint) allocator.DebugDump(stdout, 0);

    CHECK(allocator.AllocPattern(segmentIds1, licSize-400, 13+50, 1, fromTop) == true);   // should use rest of available licensed memory
    // Expect at this point:
    //  SegmentId 0:    50, ~150, 20, ~8M, 8388208, ~130, 50
    //  SegmentId 1:    50, ~60, 70, ~20, 20, ~8M, 8388208, 70, ~60, 50
    //  SegmentId 1000: 50, ~60, 70, ~20, 20, ~8M, 8388208, 70, ~60, 50
    //  SegmentId 1001: 50, ~150, 20, ~8M, 8388208, ~130, 50
    expectedStartAddr = memSize-(licSize-400)-180;
    CHECK(allocator.GetPatternInfo(13+50, startAddr, numWords, retSegmentIds) == true);
    CHECK_EQUAL(expectedStartAddr, startAddr);
    CHECK_EQUAL(8388208, numWords);
    CHECK(segmentIds1 == retSegmentIds);
    CHECK_EQUAL(13+50, allocator.FindPid(retSegmentIds[0], expectedStartAddr+10, offset));
    CHECK_EQUAL(10, offset);
    if (debugPrint) allocator.DebugDump(stdout, 0);
}

TEST(UTLMTDPatAllocatorWithHardwareLimitsFromBottomPerformance)
{
    // define 1000 pids, with different length requirements
    const int numPids = 1000;
    unsigned int pids[numPids + 1];
    unsigned int wrdsPerPid[numPids + 1];
    for (int i = 1; i <= numPids; i++) {
        pids[i] = i;
        wrdsPerPid[i] = 2 * i;
    }

    // define 100 segments, all of size 4M
    const int numSegs = 100;
    std::vector<unsigned int> allSegmentIds(numSegs);
    std::vector<unsigned int> allBoardIds(numSegs);
    std::vector<unsigned int> allSegmentSizes(numSegs, 8000000);
    for (int i = 0; i < numSegs; i++) {
        allSegmentIds[i] = i;
        allBoardIds[i] = i / 3;         // three segments per board
    }

    // no licensing check is done, just checking pattern allocation, thus key feature name is "" and size is 0
    UTLMTDPatAllocator allocator("", 0);
    allocator.ConfigureLicensing(false, allSegmentIds, allBoardIds, allSegmentSizes);

    unsigned int expectedStartAddr = 0;
    std::vector<unsigned int> retSegmentIds;

    // allocate for this patterns, using different sizes and different segments for each pattern
    printf("Starting \"FromBottom\" performance test\n");
    double startTime = getTime();
    for (int i = 1; i <= numPids; i++) {
        unsigned int startAddr = 0xffffffff;
        unsigned int numWords = 0xffffffff;
        unsigned int offset = 0xffffffff;

        CHECK(allocator.AllocPattern(allSegmentIds, wrdsPerPid[i], pids[i]) == true);
        CHECK(allocator.GetPatternInfo(pids[i], startAddr, numWords, retSegmentIds) == true);
        CHECK_EQUAL(expectedStartAddr, startAddr);
        CHECK_EQUAL(wrdsPerPid[i], numWords);
        CHECK(allSegmentIds == retSegmentIds);
        CHECK_EQUAL(pids[i], allocator.FindPid(retSegmentIds[0], expectedStartAddr + wrdsPerPid[i] - 1, offset));
        CHECK_EQUAL(wrdsPerPid[i] - 1, offset);
        expectedStartAddr += wrdsPerPid[i];
    }
    double runTime = getTime() - startTime;
    printf("\"FromBottom\" Performance test done; elapsed time = %g seconds\n", runTime);
}

TEST(UTLMTDPatAllocatorWithHardwareLimitsFromTopPerformance)
{
    // define 1000 pids, with different length requirements
    const int numPids = 1000;
    unsigned int pids[numPids + 1];
    unsigned int wrdsPerPid[numPids + 1];
    for (int i = 1; i <= numPids; i++) {
        pids[i] = i;
        wrdsPerPid[i] = 2 * i;
    }

    // define 100 segments, all of size 4M
    const int numSegs = 100;
    std::vector<unsigned int> allSegmentIds(numSegs);
    std::vector<unsigned int> allBoardIds(numSegs);
    std::vector<unsigned int> allSegmentSizes(numSegs, 8000000);
    for (int i = 0; i < numSegs; i++) {
        allSegmentIds[i] = i;
        allBoardIds[i] = i / 3;         // three segments per board
    }

    // no licensing check is done, just checking pattern allocation, thus key feature name is "" and size is 0
    UTLMTDPatAllocator allocator("", 0);
    allocator.ConfigureLicensing(false, allSegmentIds, allBoardIds, allSegmentSizes);

    unsigned int expectedStartAddr = 8000000;
    std::vector<unsigned int> retSegmentIds;

    // allocate for this patterns, using different sizes and different segments for each pattern
    printf("Starting \"FromTop\" performance test\n");
    double startTime = getTime();
    for (int i = 1; i <= numPids; i++) {
        unsigned int startAddr = 0xffffffff;
        unsigned int numWords = 0xffffffff;
        unsigned int offset = 0xffffffff;

        CHECK(allocator.AllocPattern(allSegmentIds, wrdsPerPid[i], pids[i], 1, true) == true);
        CHECK(allocator.GetPatternInfo(pids[i], startAddr, numWords, retSegmentIds) == true);
        expectedStartAddr -= wrdsPerPid[i];
        CHECK_EQUAL(expectedStartAddr, startAddr);
        CHECK_EQUAL(wrdsPerPid[i], numWords);
        CHECK(allSegmentIds == retSegmentIds);
        CHECK_EQUAL(pids[i], allocator.FindPid(retSegmentIds[0], expectedStartAddr + wrdsPerPid[i] - 1, offset));
        CHECK_EQUAL(wrdsPerPid[i] - 1, offset);
    }
    double runTime = getTime() - startTime;
    printf("\"FromTop\" performance test done; elapsed time = %g seconds\n", runTime);
}

TEST(SPR153997)
{
    // MP1: Functional fails on the first domain are not reported by the datalogger
    std::vector<unsigned int> pids;
    pids.push_back(0);
    pids.push_back(1);
    pids.push_back(2);
    pids.push_back(3);
    pids.push_back(4);
    pids.push_back(5);
    pids.push_back(6);
    pids.push_back(7);
    pids.push_back(8);

    std::vector<unsigned int> wrdsPerPid;
    wrdsPerPid.push_back(12432);
    wrdsPerPid.push_back(12432);
    wrdsPerPid.push_back(12432);
    wrdsPerPid.push_back(4536);
    wrdsPerPid.push_back(4536);
    wrdsPerPid.push_back(420);
    wrdsPerPid.push_back(420);
    wrdsPerPid.push_back(588);
    wrdsPerPid.push_back(588);

    std::vector<unsigned int> segmentIds0;
    segmentIds0.push_back(111);
    segmentIds0.push_back(222);

    std::vector<unsigned int> segmentIds1;
    segmentIds1.push_back(111);

    std::vector<unsigned int> segmentIds2;
    segmentIds2.push_back(222);

    std::vector<unsigned int> segmentIds3;
    segmentIds3.push_back(111);

    std::vector<unsigned int> segmentIds4;
    segmentIds4.push_back(222);

    std::vector<unsigned int> segmentIds5;
    segmentIds5.push_back(111);

    std::vector<unsigned int> segmentIds6;
    segmentIds6.push_back(222);

    std::vector<unsigned int> segmentIds7;
    segmentIds7.push_back(111);

    std::vector<unsigned int> segmentIds8;
    segmentIds8.push_back(222);

    std::vector<unsigned int> allSegmentIds;
    allSegmentIds.push_back(111);
    allSegmentIds.push_back(222);

    std::vector<unsigned int> allBoardIds;
    allBoardIds.push_back(111);
    allBoardIds.push_back(222);

    std::vector<unsigned int> allSegmentSizes;
    allSegmentSizes.push_back(0x40000000);
    allSegmentSizes.push_back(0x40000000);

    std::vector<std::vector<unsigned int> > segmentIdsPerPid;
    segmentIdsPerPid.push_back(segmentIds0);
    segmentIdsPerPid.push_back(segmentIds1);
    segmentIdsPerPid.push_back(segmentIds2);
    segmentIdsPerPid.push_back(segmentIds3);
    segmentIdsPerPid.push_back(segmentIds4);
    segmentIdsPerPid.push_back(segmentIds5);
    segmentIdsPerPid.push_back(segmentIds6);
    segmentIdsPerPid.push_back(segmentIds7);
    segmentIdsPerPid.push_back(segmentIds8);

    std::vector<unsigned int> expectedStartAddrs;
    expectedStartAddrs.push_back(0);
    expectedStartAddrs.push_back(12432);
    expectedStartAddrs.push_back(12432);
    expectedStartAddrs.push_back(24864);
    expectedStartAddrs.push_back(24864);
    expectedStartAddrs.push_back(29400);
    expectedStartAddrs.push_back(29400);
    expectedStartAddrs.push_back(29820);
    expectedStartAddrs.push_back(29820);

    std::vector<unsigned int> retSegmentIds;

    // no licensing check is done, just checking pattern allocation, thus key feature name is "" and size is 0
    UTLMTDPatAllocator allocator("", 0);
    allocator.ConfigureLicensing(false, allSegmentIds, allBoardIds, allSegmentSizes);

    // allocate for this patterns, using different sizes and different segments for each pattern
    for (int i = 0; i < pids.size(); i++) {
        CHECK(allocator.AllocPattern(segmentIdsPerPid[i], wrdsPerPid[i], pids[i]) == true);
        if (debugPrint) allocator.DebugDump(stdout, 0);
    }

    unsigned int startAddr = 0xffffffff;
    unsigned int numWords = 0xffffffff;
    unsigned int offset = 0xffffffff;

    // the problem occured because allocations for the first domain of a MTD pattern are
    // overwritten so we cannot check as we go. We need to check after they have all been allocated.
    for (int i = 0; i < pids.size(); i++) {
        CHECK(allocator.GetPatternInfo(pids[i], startAddr, numWords, retSegmentIds) == true);
        CHECK_EQUAL(expectedStartAddrs[i], startAddr);
        CHECK(segmentIdsPerPid[i] == retSegmentIds);
        int foundPid(allocator.FindPid(retSegmentIds[0], expectedStartAddrs[i], offset));
        CHECK_EQUAL(pids[i], foundPid);
    }
}

#include <dev/UTLDriverManager.h>
bool PreSetup(void)
{
    const char *gcov(getenv("DO_GCOV"));
    if(gcov != NULL)
        debugPrint = true;

    UTL_DRIVER_MANAGER* pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);
    pDM->LoadDriver("global_xs_digital");
    if (pDM->GetDriver("global_xs_digital") == NULL) {
        printf("\n     Driver global_xs_digital failed to load\n");
    }
    pDM->Initialize();
    return true;
}

bool PostSetup(void)
{
    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, PostSetup);
