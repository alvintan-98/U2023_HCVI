////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      MPBurstLoaderLib.cpp
//
// Description:
//      EUT for testing MPT Burst Loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "include/dev/UTLDigitalSupport.h"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "config/phx_mp1/MP1Globals.h"
#include "unit_test/LtxUtso.h"
#include <map>
#include <vector>
#include "UTL_ModelInterface.h"

#define UNIT_TEST
#include "support_lib/mp_digital/burst_support/MP_BurstLoader.h"
#include "support_lib/mp_digital/pattern_support/MP_PatternLV.h"

using namespace std;
using namespace LTXC;
namespace {
    struct patInfo {
        patInfo() : ratioMsk(-1), start(-1), len(-1), scan_start(-1), scan_len(-1) {};
        patInfo(int a, int b, int c, int d, int e) :
                ratioMsk(a), start(b), len(c), scan_start(d), scan_len(e) {};

        int ratioMsk;
        int start;
        int len;
        int scan_start;
        int scan_len;
    };

    map<string, patInfo>   expected;

    MP_MTDPatternAllocator *patAlloc;
}
// *****************************************************************************

//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("BURST_LOADER_DEBUG");
    return debug;
}

static MP_PatternLV *GetPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport &patSupport)
{
    MP_PatternLV* mxPatLV = NULL;
    unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType mxPatType(MP_PAT, digitalTypeId, 8);

    UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(digSlice, mxPatType);
    if ( translv.Valid() )
        mxPatLV = MP_PatternLVManager::Instance()->GetPatternLV(translv.GetID());

    return mxPatLV;
}

// ***************************************************************************** *************************

TEST(INIT_TEST)
{
    // PatInfo:
    //                           Ratio,Parallel            Scan        Scan
    //                           Mask  StartAddr   Len     StartAddr   Len
    expected["Pat1"]     = patInfo(1,  0x2970,     52,     -1,         -1);
    expected["Pat2"]     = patInfo(1,  0x1c70,   3328,     -1,         -1);
    expected["Pat3"]     = patInfo(1,  0x1ba0,     52,     -1,         -1);
    expected["Pat4"]     = patInfo(1,   0xdd0,   3536,     -1,         -1);
    expected["Pat5"]     = patInfo(1,       0,   3380,     -1,         -1);
    expected["Pat6"]     = patInfo(3,      -1,     -1,     -1,         -1);
    expected["Pat7"]     = patInfo(3,      -1,     -1,     -1,         -1);
    expected["Pat8"]     = patInfo(1,      -1,     -1,     -1,         -1);
    expected["Pat9"]     = patInfo(1,      -1,     -1,     -1,         -1);
    expected["PatErr"]   = patInfo(1,  0x2a40,     52,     -1,         -1);
    expected["ScanPat1"] = patInfo(1,  0x2b10,   3432, 0x38e0,         80);
    expected["ScanPat2"] = patInfo(1,  0x39b0,    520, 0x3c20,         70);

    patAlloc = MP_MTDPatternAllocator::Instance();
}

TEST(SingleTimeDomain)
{
    if (IsDebug()) {
        for (map<string, patInfo>::iterator itr=expected.begin(); itr != expected.end(); ++itr) {
            printf(  " Expected Pattern=%s, start=0x%x (%u), length=0x%x(%u) ", 
                     itr->first.c_str(), itr->second.start, itr->second.start, itr->second.len, itr->second.len);
            if (itr->second.scan_start != -1) {
                printf (" scan_start=0X%x(%u) scan_len=0x%x(%u)", 
                        itr->second.scan_start, itr->second.scan_start, itr->second.scan_len, itr->second.scan_len);
            }
            printf ("\n");
        }
    }
    int expectedStart  = 0;
    int expectedLength = 0;
    unsigned int parallelPIDDealloc = 0;
    unsigned int burstIdDealloc = 0;

    cout << endl << endl << "Start of SingleTimeDomain tests" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0","MaskTiming","MaskLevels","Levels0","PatternSetup1");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        DIGITAL.ExecutePattern("Burst1"); // activate burst loader

        for (int burstId = 0; burstId < 9; burstId++) {
            UTLBurstLoaderSupport burstLoaderSupport(burstId);
            CHECK(burstLoaderSupport.Valid());
            if (burstLoaderSupport.Valid()) {
                int numPats = burstLoaderSupport.GetNumPatterns();
                CHECK(numPats > 0);
                if (numPats > 0) {
                    const char* burstName = (const char *) burstLoaderSupport.GetName();
                    for (int patIdx = 0; patIdx < numPats; patIdx++) {

                        UTLPatternSupport patSupport = burstLoaderSupport.GetPattern(patIdx);
                        CHECK(patSupport.Valid());
                        if (patSupport.Valid()) {
                            StringS tempPatName = patSupport.GetName();
                            const char *patName = (const char*) tempPatName;
                            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
                            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                                int domainId = (*dsIter).GetDomainId();
                                int dataRatio = (*dsIter).GetDataRatio();
                                MP_PatternLV* patLV = GetPatternLV(*dsIter, patSupport);
                                CHECK(patLV != NULL);
                                if (patLV != NULL) {
                                    unsigned int start = 0;
                                    unsigned int length = 0;
                                    //
                                    // Check Parallel Patterns
                                    //
                                    int parPid = patLV->GetParallelPID();
                                    CHECK(parPid >=0);
                                    patAlloc->GetPatternInfo(parPid, start, length);
                                    CHECK_EQUAL(expected[patName].start, start);
                                    CHECK_EQUAL(expected[patName].len, length);
                                    CHECK( !(parPid < 0 || start != expected[patName].start || length != expected[patName].len));
                                    if (parPid < 0 || start != expected[patName].start || length != expected[patName].len) {
                                        printf(  " Pattern \"%s\", Domain %d, DataRatio %d: parPid=%d, start=0x%x (%u), length=0x%x(%u)\n",
                                                patName, domainId, dataRatio, parPid, start, start, length, length);
                                    }
                                    //
                                    // Check more internal algorithm of find and reallocation
                                    //
                                    PinML pins("AllPins");
                                    utl_IPinML iPins = UTL_GetInternalPinML(pins);
                                    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
                                        unsigned int offset = 9999;
                                        int parPid2 = patAlloc->FindPid(*pinItr, start+length-1, offset);
                                        CHECK_EQUAL(parPid, parPid2);
                                        CHECK_EQUAL(length - 1, offset);
                                        parPid2 = patAlloc->FindPid(*pinItr, start+length, offset); // address is one over which should fail(pid not equal)
                                        CHECK(parPid != parPid2);
                                    }
                                    vector<unsigned int> segIds;
                                    Core::Resource allMP(UTL_PHX_BOARD_NAME_MP1);
                                    for (Core::SegmentRsrcIter segItr(allMP); !segItr.atEnd(); ++segItr) {
                                        unsigned int id = segItr.getRegisterBus().getUid();
                                        segIds.push_back(id);
                                    }
                                    int freeSize = patAlloc->convertMemoryLocationsToVectors(patAlloc->GetFreeSize(segIds[0]));
                                    patAlloc->DeallocPattern(parPid);
                                    patAlloc->FreePid(parPid);
                                    int freeSize2 = patAlloc->convertMemoryLocationsToVectors(patAlloc->GetFreeSize(segIds[0]));
                                    unsigned int lengthVectors = patAlloc->convertMemoryLocationsToVectors(length);
                                    CHECK((freeSize2 - freeSize) == lengthVectors);
                                    if ((freeSize2 - freeSize) != lengthVectors) {
                                        printf(  " FreePid and GetFreeSize Check failed: Pattern \"%s\", Domain %d, DataRatio %d: parPid=%d, start=0x%x (%u), length=0x%x(%u) freeSize=%d(was %d)\n",
                                                patName, domainId, dataRatio, parPid, start, start, lengthVectors, lengthVectors, freeSize2, freeSize);
                                    }
                                    int parPid2 = patAlloc->AllocPid();
                                    CHECK_EQUAL(parPid, parPid2);
                                    patAlloc->AllocPattern(segIds, length, parPid, 208, false);
                                    int freeSize3 = patAlloc->convertMemoryLocationsToVectors(patAlloc->GetFreeSize(segIds[0]));
                                    CHECK_EQUAL(freeSize, freeSize3);
                                    unsigned int totalSize = patAlloc->convertMemoryLocationsToVectors(patAlloc->GetSize(segIds[0]));
                                    unsigned int usedSize  = patAlloc->GetUsedSize(segIds[0]); // already converted to vectors
                                    CHECK(totalSize < (freeSize + usedSize)); // Both usedSize and freeSize including free regions
                                    //
                                    // Check Scan Patterns
                                    //
                                    int scanPid = patLV->GetScanPID();
                                    if (scanPid >=0) {
                                        if (parallelPIDDealloc == 0) { // remember the first pattern with parallel and scan to check DEALLOC later
                                            parallelPIDDealloc = patLV->GetParallelPID();
                                            burstIdDealloc = burstId;
                                        }
                                        patAlloc->GetPatternInfo(scanPid, start, length);
                                        CHECK_EQUAL(expected[patName].scan_start, start);
                                        CHECK_EQUAL(expected[patName].scan_len, length);
                                        if (scanPid < 0 || start != expected[patName].scan_start || length != expected[patName].scan_len) {
                                            printf( " Pattern \"%s\", Domain %d, DataRatio %d: scanPid=%d, scan_start=0x%x(%u), scan_length=0x%x(%u)\n",
                                                    patName, domainId, dataRatio, scanPid, start, start, length, length);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    UTL_BurstLoaderEvent(UTL_BL_DEALLOC_PID, parallelPIDDealloc, burstIdDealloc);
    cout << "End of SingleTimeDomainBursts tests" << endl << endl;
}
