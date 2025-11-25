//////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      XSTranslateTestSUT.cpp
//
////////////////////////////////////////////////////////////////////////////////

#include <sstream>
#include <sys/utsname.h>

// Unison includes
#include "UTL_ModelInterface.h"
#include "TIPattern.hxx"
#include "PatSetup.hxx"
#include "PWTResolver.h"

// xseries includes
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"

// unit test infrastructure includes
#include <unit_test/LtxSutMacros.h>

#include <xs_pattern_translator/XS_MicroInstDef.h>

#include <Unison.h>
using namespace std;

// #define TRANSLATE_TEST_DEBUG true

struct data_per_src {
    int src_loc;
    int data;
};

static int GetNumDataPerSrc(int src_vec, const struct data_per_src *info, int dest_size)
{
    for (int ii = 0; ii < dest_size; ii++)
        if (info[ii].src_loc == src_vec)
            return info[ii].data;
    return 1;
}

static bool IsScanVec(int src_vec, const std::vector<pair<int,int> > &scan_vecs)
{
    for (auto it1 = scan_vecs.begin(); it1 != scan_vecs.end(); ++it1)
        if (it1 -> first == src_vec)
            return true;
    return false;
}

// #if 0
TEST(TranslateScanData)
{
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternType scan_pat_type(XS_DPM_PAT, digital_typeid, 1);		// Scan patterns can only be DataRatio 1
    UnitTestSetupObjects utso("ScanPatternSetup");

    static const char *ScanPat1 = "ScanPattern0";
			// Check basic information
    EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol(ScanPat1, EV_TI_PATTERN);
    CHECK_ABORT_FAIL(tipat);
    UTL::Pattern upat(ScanPat1);
    CHECK(upat.Valid());
    CHECK_EQUAL(upat.GetPatternType(), PATTERN_SCAN);
    UTLPatternSupport patlv(tipat -> GetTIPatternID());
    CHECK(patlv.Valid());
    CHECK_EQUAL(patlv.GetNumDigitalSlices(), 1);
    UTLDigitalSliceIter dsIter = patlv.GetDigitalSliceIter();
    dsIter.Begin();
    UTLDigitalSlice slice(*dsIter);
    UTLSrcPatVarSupport src_patlv = patlv.GetSourcePatternVar(slice);
    CHECK(src_patlv.Valid());
			// Check Scan vec offset information
    int cnt = 0, ii;
    static int vec_offs1[] = { 0, 9, 10, 8511, 8515 };
    static int vec_lens1[] = { 100, 100, 1000, 100, 100 };
    std::vector<pair<int,int> > scan_vecs = src_patlv.GetScanVectorList();
    std::set<int> vecs_to_test;
    for (ii = 8160; ii < 8210; ii++)
        vecs_to_test.insert(ii);
    CHECK_EQUAL(scan_vecs.size(), (sizeof(vec_offs1)/sizeof(vec_offs1[0])));
    for (vector<pair<int,int> >::const_iterator svecit = scan_vecs.begin(); svecit != scan_vecs.end(); svecit++) {
        CHECK_EQUAL(svecit -> first, vec_offs1[cnt]);
        CHECK_EQUAL(svecit -> second, vec_lens1[cnt]);
        if ((svecit -> first != vec_offs1[cnt]) || (svecit -> second != vec_lens1[cnt]))
            fprintf(stdout, "ScanVectorList vec %d, length %d - expect vec %d, length %d\n", svecit -> first, svecit -> second, vec_offs1[cnt], vec_lens1[cnt]);
        int start = (vec_offs1[cnt] > 7) ? vec_offs1[cnt] - 8 : 0;
        for (ii = start; ii < vec_offs1[cnt] + 8; ii++)
            vecs_to_test.insert(ii);
        cnt++;
    }

    UTLInstrPatVarSupport scanpat_translv = patlv.GetTranslatedPatternVar(slice, scan_pat_type);
    XS_PatternLV *scanpatlv = XS_PatternLVManager::Instance()->GetPatternLV(scanpat_translv.GetID());

    scanpatlv->OpenSession(XSPatWS::XS_WS_RND);
        // only one block so far
    int numVec = src_patlv.GetPatternSize();
    CHECK_EQUAL(numVec, 8516);
    if (numVec != 8516)
        fprintf(stdout, "Num Vectors %d, expect %d\n", numVec, 8516);
    PinML patternPins = patlv.GetPins(slice);
    int numBG = src_patlv.GetNumBackgroundVectors();
    CHECK_EQUAL(numBG, 3);
//    std::vector<std::vector<short int> > bgs(numBG);
    for (ii = 0; ii < numBG; ii++) {
//        bgs[ii] = src_patlv.GetBackgroundVectorData(ii);
//        CHECK_EQUAL(bgs[ii].size(), patternPins.GetNumPins());
        CHECK_EQUAL (patternPins.GetNumPins(), src_patlv.GetBackgroundVectorData(ii).size());
    }

    static struct data_per_src multi_vecs1[] = { { 2, 2 }, { 3, 2 }, { 4, 2 }, { 5, 5 } };
    std::vector<int> microIds = src_patlv.GetMicroInstrIds(0, true);
    unsigned int vector_block_size = UTLPatternSupport::GetVectorBlockSize();
    int running_dest_vec = 0, nerrors, src_vec;
    int current_block = -1, block_offset = 0;
    for (src_vec = 0; src_vec < numVec; src_vec++) {
        int block_num = src_vec / vector_block_size;
        if (block_num != current_block) {
            microIds = src_patlv.GetMicroInstrIds(block_num, true);
            block_offset = src_patlv.GetBlockStartOffset(block_num);
            current_block = block_num;
        }
        bool is_scan_vec = IsScanVec(src_vec, scan_vecs);
        int dest_vec_start = -1, dest_vec_end = -1;
        int destLV = scanpatlv -> GetGenericDestAddress(src_vec, dest_vec_start, dest_vec_end);
        int ndest_vecs = dest_vec_end - dest_vec_start + 1;
        CHECK_EQUAL(ndest_vecs, GetNumDataPerSrc(src_vec, multi_vecs1, sizeof(multi_vecs1) / sizeof(multi_vecs1[0])));
        CHECK_EQUAL(dest_vec_start, running_dest_vec);
        running_dest_vec += ndest_vecs;
        if (vecs_to_test.find(src_vec) == vecs_to_test.end())
            continue;			// We don't want to test all vectors, takes too much time
        int nrepeat = 0;
        for (int dest_vec = dest_vec_start; dest_vec <= dest_vec_end; dest_vec++) {
            UTLPatternMicroInstrData srcMicroData = src_patlv.GetMicroInstrData(microIds[src_vec - block_offset]);

            // vector data
            XSPatWS::XS_PatternWorkSpace *workspace = scanpatlv->GetWSPtr();
            CHECK_ABORT_FAIL(workspace != NULL);

            int offset = -1;
            XSPatWS::XSBlockData *blockData = workspace->GetBlockData(dest_vec, offset);
            CHECK_ABORT_FAIL(blockData != NULL);

            for (PinMLIter patternPinsIter = patternPins.Begin(); !patternPinsIter.End(); ++patternPinsIter) {
                int pin_pgid = UTL_GetPgidFromPinM(*patternPinsIter);
                std::vector<unsigned int> LtoGCellids = src_patlv.GetLCellIdToGCellIdLookup(pin_pgid);
                std::vector<int> LtoCellids = src_patlv.GetLCellIdToCellIdLookup(pin_pgid);
                int block_start_vec = 0, src_block_size = 0;
                vector<short> src_cellids = scanpatlv -> GetGenericPinBlock(src_vec, pin_pgid, block_start_vec, src_block_size);
                CHECK_ABORT_FAIL(src_cellids.size() != 0);
                int16_t src_cellid = src_cellids[src_vec - block_start_vec];
                // get cellids from the workspace
                int dest_cellid = LtoCellids[blockData -> GetCellId(offset, pin_pgid)];
                CHECK_EQUAL(src_cellid, dest_cellid);
                if (src_cellid != dest_cellid) {
                    if (nerrors < 100)
                        fprintf(stdout, "Source vec %d, Dest vec %d, pin %2d, cellid %d, expect %d\n", src_vec, dest_vec, pin_pgid, dest_cellid, src_cellid);
                    nerrors++;
                }
            }
            // uinstruction
            const XSPatternMicroInstrData* microInst = scanpatlv -> GetMicroInst(dest_vec);
            std::string ustr(microInst -> GetInstStr());
            if (strstr(ustr.c_str(), "RPT") != NULL) {
                int rpt_val;
                sscanf(ustr.c_str(), "RPT %d", &rpt_val);
                nrepeat += rpt_val;
            }
            else
                nrepeat++;
        }
        static struct data_per_src vec_repeats1[] = { { 0, 2048 }, { 1, 2046 }, { 2, 2047 }, { 3, 2048 }, { 4, 2049 }, { 5, 10000 }, { 9, 2048 }, { 10, 2048 }, { 8511, 2048 }, { 8515, 2048 } };
        int expect = GetNumDataPerSrc(src_vec, vec_repeats1, sizeof(vec_repeats1) / sizeof(vec_repeats1[0]));
        CHECK_EQUAL(nrepeat, expect);
        if (nrepeat != expect)
            fprintf(stdout, "source vec %4d, num repeats %d, expect %d\n", src_vec, nrepeat, expect);
    }

    static const char *ScanPat2 = "ScanPattern1";
			// Check basic information
    tipat = (EVO_TIPattern *)TR_FindSymbol(ScanPat2, EV_TI_PATTERN);
    CHECK_ABORT_FAIL(tipat);
    upat = ScanPat2;
    CHECK(upat.Valid());
    CHECK_EQUAL(upat.GetPatternType(), PATTERN_SCAN);
    patlv.SetID(tipat -> GetTIPatternID());
    CHECK(patlv.Valid());
    CHECK_EQUAL(patlv.GetNumDigitalSlices(), 1);
    dsIter = patlv.GetDigitalSliceIter();
    dsIter.Begin();
    slice = *dsIter;
    src_patlv = patlv.GetSourcePatternVar(slice);
    CHECK(src_patlv.Valid());
			// Check Scan vec offset information
    cnt = 0;
    static int vec_offs2[] = { 8, 42, 110 };
    static int vec_lens2[] = { 100, 100, 100 };
    scan_vecs = src_patlv.GetScanVectorList();
    vecs_to_test.clear();
    CHECK_EQUAL(scan_vecs.size(), (sizeof(vec_offs2)/sizeof(vec_offs2[0])));
    for (vector<pair<int,int> >::const_iterator svecit2 = scan_vecs.begin(); svecit2 != scan_vecs.end(); svecit2++) {
        CHECK_EQUAL(svecit2 -> first, vec_offs2[cnt]);
        CHECK_EQUAL(svecit2 -> second, vec_lens2[cnt]);
        if ((svecit2 -> first != vec_offs2[cnt]) || (svecit2 -> second != vec_lens2[cnt]))
            fprintf(stdout, "ScanVectorList vec %d, length %d - expect vec %d, length %d\n", svecit2 -> first, svecit2 -> second, vec_offs2[cnt], vec_lens2[cnt]);
        int start = (vec_offs2[cnt] > 7) ? vec_offs2[cnt] - 8 : 0;
        for (ii = start; ii < vec_offs2[cnt] + 8; ii++)
            vecs_to_test.insert(ii);
        cnt++;
    }

    scanpat_translv = patlv.GetTranslatedPatternVar(slice, scan_pat_type);
    scanpatlv = XS_PatternLVManager::Instance()->GetPatternLV(scanpat_translv.GetID());

    scanpatlv->OpenSession(XSPatWS::XS_WS_RND);
        // only one block so far
    numVec = src_patlv.GetPatternSize();
    CHECK_EQUAL(numVec, 114);
    if (numVec != 114)
        fprintf(stdout, "Num Vectors %d, expect %d\n", numVec, 114);
    patternPins = patlv.GetPins(slice);
    numBG = src_patlv.GetNumBackgroundVectors();
    CHECK_EQUAL(numBG, 3);
    for (ii = 0; ii < numBG; ii++) {
//        bgs[ii] = src_patlv.GetBackgroundVectorData(ii);
//        CHECK_EQUAL(bgs[ii].size(), patternPins.GetNumPins());
        CHECK_EQUAL (patternPins.GetNumPins(), src_patlv.GetBackgroundVectorData(ii).size());
    }

    static struct data_per_src multi_vecs2[] = { { 1, 2 }, { 2, 2 }, { 3, 3 }, { 4, 3 } };
    microIds = src_patlv.GetMicroInstrIds(0, true);
    running_dest_vec = 0;
    for (src_vec = 0; src_vec < numVec; src_vec++) {
        bool is_scan_vec = IsScanVec(src_vec, scan_vecs);
        int dest_vec_start = -1, dest_vec_end = -1;
        int destLV = scanpatlv -> GetGenericDestAddress(src_vec, dest_vec_start, dest_vec_end);
        int ndest_vecs = dest_vec_end - dest_vec_start + 1;
        CHECK_EQUAL(ndest_vecs, GetNumDataPerSrc(src_vec, multi_vecs2, sizeof(multi_vecs2) / sizeof(multi_vecs2[0])));
        CHECK_EQUAL(dest_vec_start, running_dest_vec);
        running_dest_vec += ndest_vecs;
        if (vecs_to_test.find(src_vec) == vecs_to_test.end())
            continue;			// We don't want to test all vectors, takes too much time
        int nrepeat = 0;
        for (int dest_vec = dest_vec_start; dest_vec <= dest_vec_end; dest_vec++) {
            UTLPatternMicroInstrData srcMicroData = src_patlv.GetMicroInstrData(microIds[src_vec]);

            // vector data
            XSPatWS::XS_PatternWorkSpace *workspace = scanpatlv->GetWSPtr();
            CHECK_ABORT_FAIL(workspace != NULL);

            int offset = -1;
            XSPatWS::XSBlockData *blockData = workspace->GetBlockData(dest_vec, offset);
            CHECK_ABORT_FAIL(blockData != NULL);

            for (PinMLIter patternPinsIter = patternPins.Begin(); !patternPinsIter.End(); ++patternPinsIter) {
                int pin_pgid = UTL_GetPgidFromPinM(*patternPinsIter);
                std::vector<unsigned int> LtoGCellids = src_patlv.GetLCellIdToGCellIdLookup(pin_pgid);
                std::vector<int> LtoCellids = src_patlv.GetLCellIdToCellIdLookup(pin_pgid);
                int block_start_vec = 0, src_block_size = 0;
                vector<short> src_cellids = scanpatlv -> GetGenericPinBlock(src_vec, pin_pgid, block_start_vec, src_block_size);
                CHECK_ABORT_FAIL(src_cellids.size() != 0);
                int16_t src_cellid = src_cellids[src_vec - block_start_vec];
                // get cellids from the workspace
                int dest_cellid = LtoCellids[blockData -> GetCellId(offset, pin_pgid)];
                CHECK_EQUAL(src_cellid, dest_cellid);
                if (src_cellid != dest_cellid) {
                    if (nerrors < 100)
                        fprintf(stdout, "Source vec %d, Dest vec %d, pin %2d, cellid %d, expect %d\n", src_vec, dest_vec, pin_pgid, dest_cellid, src_cellid);
                    nerrors++;
                }
            }
            // uinstruction
            const XSPatternMicroInstrData* microInst = scanpatlv -> GetMicroInst(dest_vec);
            std::string ustr(microInst -> GetInstStr());
            if (strstr(ustr.c_str(), "RPT") != NULL) {
                int rpt_val;
                sscanf(ustr.c_str(), "RPT %d", &rpt_val);
                nrepeat += rpt_val;
            }
            else
                nrepeat++;
        }
        static struct data_per_src vec_repeats2[] = { { 0, 2 }, { 1, 3000 }, { 2, 4000 }, { 3, 5000 }, { 4, 6000 }, { 8, 2048 }, { 42, 2048 }, { 110, 2048 } };
        int expect = GetNumDataPerSrc(src_vec, vec_repeats2, sizeof(vec_repeats2) / sizeof(vec_repeats2[0]));
        CHECK_EQUAL(nrepeat, expect);
        if (nrepeat != expect)
            fprintf(stdout, "source vec %4d, num repeats %d, expect %d\n", src_vec, nrepeat, expect);
    }
}

//
// Test for translating vector data at different data ratios.
// This test makes sure that the vector data was propagated from the source pattern LV
// into the tester specific pattern LVs.
// *****************************************************************************
TEST(TranslateVectorData)
{
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    unsigned int vector_block_size = UTLPatternSupport::GetVectorBlockSize();

    // typedefs to make my STL mess prettier
    typedef vector<string> PatternList;
    typedef pair<string, PatternList> SetupPatternListPair;
    vector<SetupPatternListPair> setups;

    PatternList dr1patternsCpm, dr1patternsDpm, dr1patternsCpmDpm;
    dr1patternsCpm.push_back("PatternDataRatio1CPM");
    setups.push_back(make_pair(string("SetupDataRatio1CPM"), dr1patternsCpm));

    dr1patternsDpm.push_back("PatternDataRatio1DPM");
    setups.push_back(make_pair(string("SetupDataRatio1DPM"), dr1patternsDpm));

    dr1patternsCpmDpm.push_back("PatternDataRatio1CPMDPM");
    setups.push_back(make_pair(string("SetupDataRatio1CPMDPM"), dr1patternsCpmDpm));

    PatternList dr2patternsCpm, dr2patternsDpm, dr2patternsCpmDpm;
    dr2patternsCpm.push_back("PatternDataRatio2CPM");
    setups.push_back(make_pair(string("SetupDataRatio2CPM"), dr2patternsCpm));

    dr2patternsDpm.push_back("PatternDataRatio2DPM");
    setups.push_back(make_pair(string("SetupDataRatio2DPM"), dr2patternsDpm));

    dr2patternsCpmDpm.push_back("PatternDataRatio2CPMDPM");
    setups.push_back(make_pair(string("SetupDataRatio2CPMDPM"), dr2patternsCpmDpm));

    for (vector<SetupPatternListPair>::iterator setupIter = setups.begin(); setupIter != setups.end(); setupIter++)
    {
        string& patternSetupName = setupIter->first;
        PatternList& patterns = setupIter->second;

        UnitTestSetupObjects ut(patternSetupName.c_str());
        for (vector<string>::iterator patternIter = patterns.begin(); patternIter != patterns.end(); patternIter++)
        {
            EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol((*patternIter).c_str(), EV_TI_PATTERN);
            CHECK_ABORT_FAIL(tipat_ptr != NULL);
            UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());

            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            // Iterate digital slices
            for (dsIter.Begin(); !dsIter.End(); ++dsIter)
            {
                int dataRatio = (*dsIter).GetDataRatio();
                // get the XS version of the pattern, if any
                UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, dataRatio);
                UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, dataRatio);
                UTLInstrPatVarSupport cpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, cpatType);
                XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV(cpat_translv.GetID());
                UTLInstrPatVarSupport dpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, dpatType);
                XS_PatternLV *dpatlv = XS_PatternLVManager::Instance()->GetPatternLV(dpat_translv.GetID());
                XS_PatternLV *dest_patlv = (cpatlv != NULL) ? cpatlv : dpatlv;
                CHECK_ABORT_FAIL(dest_patlv != NULL);

                UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);

                // vector_data_index is in terms of the vector data cellids in the patLV (source vectors * data ratio)
                int numVec =  dest_patlv->GetPatternSize();

                vector<int> buff(vector_block_size, 0);
                int blockNum = -1;

                for (int vector_data_index = 0; vector_data_index < numVec; vector_data_index++)
                {
                    int delta = 3;
                    if(((vector_data_index + delta) % vector_block_size) > delta*2 && ((numVec - vector_data_index) > delta))
                        continue; // only test at the block boundaries and at beginning/end of the pattern

                    int source_vector = vector_data_index / dataRatio; // vector index in terms of user vectors
                    int data_ratio_index = vector_data_index % dataRatio; // the offset of this vector data within the source vector
                    // convert the source vector to its destination in the dest patlv
                    // this is identical in cpm and dpm, so it doesn't matter which one we use
                    int dest_vector = -1, dest_vector_end = -1;
                    int destLV = dest_patlv->GetGenericDestAddress(source_vector, dest_vector, dest_vector_end);

                    // GetGenericDestAddress returns the address in terms of user vectors (does not take DataRatio into account).
                    // the dest_vector_data_index can points to cpm or dpm, depending on which memory this vector is in
                    int dest_vector_data_index = dest_vector * dataRatio + data_ratio_index;

                    // destLV tells us whether the vector lives in CPM or DPM
                    dest_patlv = (destLV == XS_CPM_PAT) ? cpatlv : dpatlv;
                    CHECK_ABORT_FAIL(dest_patlv != NULL);

                    XSPatWS::XS_PatternWorkSpace *workspace = dest_patlv->GetWSPtr();
                    CHECK_ABORT_FAIL(workspace != NULL);

                    int offset = -1;
                    XSPatWS::XSBlockData *blockData = workspace->GetBlockData(dest_vector_data_index, offset);
                    CHECK_ABORT_FAIL(blockData != NULL);

                    // check vector data
                    PinML patternPins = patSupport.GetPins(*dsIter);
                    for (PinMLIter patternPinsIter = patternPins.Begin(); !patternPinsIter.End(); ++patternPinsIter)
                    {
                        int pin_pgid = UTL_GetPgidFromPinM(*patternPinsIter);
          
                        std::vector<int> LtoGCellids = src_patlv.GetLCellIdToCellIdLookup(pin_pgid);
                        // get cellids from the source pattern, GetGenericPinBlock works off of user vectors
                        int block_start_vec = 0, src_block_size = 0;
                        vector<int16> src_cellids = dest_patlv->GetGenericPinBlock(vector_data_index, pin_pgid, block_start_vec, src_block_size);
                        CHECK_ABORT_FAIL(src_cellids.size() != 0);
                        int vector_data_block_offset = vector_data_index - block_start_vec; 
                        int16_t src_cellid = src_cellids[vector_data_block_offset];

                        // get cellids from the workspace
                        int16 dest_cellId = blockData->GetCellId(offset, pin_pgid);

                        CHECK_EQUAL(src_cellid, LtoGCellids[dest_cellId]);
                        if (src_cellid != LtoGCellids[dest_cellId])
                        {
                            cout << " Pattern " << *patternIter << " vector=" << dest_vector_data_index << " pin=" << pin_pgid 
                                 << " dataRatio = " << dataRatio << " cpm=" << ((destLV == XS_CPM_PAT) ? "true" : "false") 
                                 << endl; 
                        }
                    }

                    // check vector WFRef
                    if(vector_data_index/vector_block_size != blockNum) {
                        blockNum = vector_data_index/vector_block_size;
                        dest_patlv->GetWFRefBlockData(blockNum, &(buff.front()), vector_block_size);
                    }
                    int src_vector_id = buff[vector_data_index - blockNum*vector_block_size];
                    int dest_vector_id = blockData->GetVectorId(offset);
                    CHECK_EQUAL(src_vector_id, dest_vector_id);
                    if(src_vector_id != dest_vector_id) {
                        std::cout << " Pattern " << *patternIter
                                  << " vector_data_index = " << vector_data_index
                                  << " src_vector_id = " << src_vector_id
                                  << " dest_vector_id = " << dest_vector_id
                                  << std::endl;
                    }
                }
            
                //DPM only pattern shouldn't have cpatlv
                std::size_t found = patternIter->find("CPM");
                if(found == std::string::npos) 
                    CHECK_ABORT_FAIL(cpatlv == NULL);

                //CPM only pattern shouldn't have dpatlv
                found = patternIter->find("DPM");
                if(found == std::string::npos) 
                    CHECK_ABORT_FAIL(dpatlv == NULL);

                // for DPM patterns
                if(dpatlv && ((patternIter->compare("PatternDataRatio1DPM") == 0) 
                              || (patternIter->compare("PatternDataRatio2DPM") == 0))) {
                    // check the number of vector blocks
                    CHECK_ABORT_FAIL(src_patlv.GetNumBlocks() == 2);

                    // check source, destination address xref
                    int numDpmVec = dpatlv->GetPatternSize();
                    int source_vector = -1, source_vector_end = -1;
                    dpatlv->GetGenericOrigAddress(numDpmVec - 1, source_vector, source_vector_end);
                    int dest_vector = -1, dest_vector_end = -1;
                    dest_patlv->GetGenericDestAddress(source_vector, dest_vector, dest_vector_end);
                    CHECK_ABORT_FAIL(source_vector == dest_vector);
                    CHECK_ABORT_FAIL(source_vector_end == dest_vector_end);
                }
            }
        }
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------
//evX2 example:   The following example is an evX2 pattern which uses VectorsPerMicro of 2 and it
//                contains 2 pins of data.  The micro-instr split source vectors are the relative
//                numbers for micro-instr vectors (they are 1/2 the original source vectors). This
//                halving will be taken care of by the xref GetSrcAddr and GetDestAddr methods.
//
//
//
//                                    /-------------------------------------------------------------------
//                                   /                                                                     v
//                                  /                                                                        v
//
//Source   ------------->    ExpSource   --------------->  CPM    ----------------------> CPM EXP               DPM
//
//0      00  rpt 30          0    0		         0  0  LDA dpm0              0  0  LDA dpm0        L0 0   2
//1      11                  1    0   rpt 29	         1  0  rpt 29                1  0  rpt 29             1   3
//2      11  rpt 44          2    1   rpt 44 	         2  1  rpt 44                2  1  rpt 44             2   4
//3      01                  3    2		         3  D  rpt 3, SDP            3  D  rpt 3, SDP         3   6 rpt 100
//4      11                  4    3		         4  5  rpt 100000            4  5  rpt 65535          4   7 rpt 400
//5      11                  5    4 		         5  D  rpt 1504, SDP         5  5  rpt 34465          5   8
//6      11                  6    5   rpt 100000	         6 13  LC1 100               6  D  rpt 1504, SDP      6   9
//7      00                  7    6   rpt 100	                                     7  13 LC1 100            7  10
//8      01                  8    7   rpt 400	     L0  7 14                        8  14                    8  11 rpt 1000
//9      11                  9    8 		         8 15  LDA dpm1              9  15 LDA dpm1           9  12
//10     11  rpt 100000     10    9		         9 15  rpt 99               10  16 rpt 99         L1 10  16
//11     11                 11   10  		        10 D  rpt 75, SDP           11  D  rpt 75, SDP       11  17 rpt 20
//12     00  rpt 100        12   11   rpt 1000 	        11 23  rpt 100000           12  23 rpt 655535        12  18
//13     01                 13   12		        12 D   rpt 2502, SDP        13  23 rpt 34465         13  20 rpt 50
//14     00  rpt 400        14   13		        13 28  COND LC1             14  D  rpt 2502, SDP     14  21
//15     11                 15   14   LoopA 100	        14 29  CJMP loop            15  28 COND LC1          15  22
//16     01                 16   15    		        15 30  LDA dpm2             16  29 CJMP loop         16  24
//17     00                 17   15   rpt 99	        16 31  rpt 500              17  30 LDA dpm2          17  25 rpt 2000
//18     01                 18   16   		        17 D   rpt 501, SDP         18  31 rpt 500           18  26
//19     01                 19   17   rpt 20	        18 34                       19  D  rpt 501, SDP      19  27 rpt 500
//20     01                 20   19   		                                    20 34                    20  32
//21     10                 21   19   rpt 50 	                                                             21  33 rpt 500
//22     01  rpt 1000       22   20
//23     11                 23   21
//24     10                 24   22
//25     01                 25   23   rpt 100000
//26     10                 26   24
//27     11                 27   25   rpt 2000
//28     11  LoopA 100      28   26
//29     00                 29   27   rpt 500
//30     11  rpt 100        30   28
//31     01                 31   29   EndLoopA
//32     11                 32   30
//33     10                 33   31   rpt 500
//34     11  rpt 20         34   32
//35     11                 35   33   rpt 500
//36     00                 36   34
//37     00
//38     01  rpt 50
//39     00
//40     11
//41     00
//42     00
//43     10
//44     10
//45     10
//46     11  rpt 100000
//47     10
//48     00
//49     01
//50     10  rpt 2000
//51     01
//52     11
//53     01
//54     00  rpt 500
//55     11
//56     10
//57     11
//58     01  EndLoopA
//59     11
//60     11
//61     11
//62     00  rpt 500
//63     00
//64     00
//65     01
//66     00  rpt 500
//67     10
//68     00
//69     11
//


namespace {
    //
    // This is a table of the micro instructions found within the patterns
    // This is derived by just dumping the pattern's micro instructions and checking
    // them over.
    const VBitArray zero(0, 1);
    const int trig_val(5);
    const int ref0_val(1);
    const int ref1_val(2);
    const int ref2_val(4);
    const int hold0_val(1);
    const int hold1_val(2);
    const int hold2_val(4);
    const VBitArray trig_VBA(&trig_val, 1, 1);
    const VBitArray ref0_VBA(&ref0_val, 1, 1);
    const VBitArray ref1_VBA(&ref1_val, 1, 1);
    const VBitArray ref2_VBA(&ref2_val, 1, 1);
    const VBitArray hold0_VBA(&hold0_val, 1, 1);
    const VBitArray hold1_VBA(&hold1_val, 1, 1);
    const VBitArray hold2_VBA(&hold2_val, 1, 1);

    struct expectMicroStruct {
        unsigned int instr;
        unsigned int type3Instrs;
        unsigned int type4Instrs;
        unsigned int value;
        VBitArray trigused;
        VBitArray initused;
        VBitArray startused;
        VBitArray nextused;
        VBitArray holdused;
        std::string labelName;
    };
    typedef struct expectMicroStruct ExpectMicroStruct;

    ExpectMicroStruct expectMicro1[] =
        {
            { 0, EVi_VX6_LDA, 0, 0 , zero, zero, zero, zero, zero, "_dpm0"},                       // source 0 -> CPM 0 LDA PatternDataRatio1Micro_dpm0,  : 0, 10000000, 0, 0
            { EVi_VX6_RPT, 0, 0, 29 , zero, zero, zero, zero, zero, ""},                           // source 0 -> CPM 1 RPT 29,  : 1, 0, 0, 1d
            { EVi_VX6_RPT, 0, 0, 44 , zero, zero, zero, zero, zero, ""},                           // source 1 -> CPM 2 RPT 44,  : 1, 0, 0, 2c
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 65535 , zero, zero, zero, zero, zero, ""}, // source 2 -> CPM 3 RPT 65535, SWCDPM, : 1, 20000000, 40, 3
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 35972 , zero, zero, zero, zero, zero, ""}, // source 2 -> CPM 4 RPT 35972, SWCDPM, : 1, 20000000, 40, 3
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 2 -> DPM 0  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 3 -> DPM 1  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 4 -> DPM 2  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 3  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 4  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 5  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 6  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 7  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 8  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 9  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 10 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 11 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 12 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 13 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 14 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 15 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 16 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 17 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 18 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 19 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 20 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 21 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 22 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 23 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 24 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 25 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 26 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 27 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 28 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 29 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 30 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 31 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 32 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 33 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 34 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 35 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 36 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 37 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 38 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 39 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 40 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 41 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 42 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 43 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 44 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 45 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 46 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 47 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 48 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 49 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 50 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 1744 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 51 RPT 1744 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 100 , zero, zero, zero, zero, zero, ""},                          // source 6 -> DPM 52 RPT 100 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 400 , zero, zero, zero, zero, zero, ""},                          // source 7 -> DPM 53 RPT 400 : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 8 -> DPM 54  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 9 -> DPM 55  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 10 -> DPM 56  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 1000 , zero, zero, zero, zero, zero, ""},                         // source 11 -> DPM 57 RPT 1000 : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 12 -> DPM 58  : 0, 0, 0, 0, 0
            { EVi_VX6_CPM_LC1, 0, EVi_VX6_SWCCPM, 99 , zero, zero, zero, zero, zero, ""},          // source 13 -> CPM 5 LC1 99,  : 12, 0, 0, 63
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 14 -> CPM 6  : 0, 0, 0, 0
            { 0, EVi_VX6_LDA, 0, 0 , zero, zero, zero, zero, zero, "_dpm1"},                       // source 15 -> CPM 7 LDA PatternDataRatio1Micro_dpm1,  : 0, 10000000, 0, 0
            { EVi_VX6_RPT, 0, 0, 99 , zero, zero, zero, zero, zero, ""},                           // source 15 -> CPM 8 RPT 99,  : 1, 0, 0, 63
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 65535 , zero, zero, zero, zero, zero, ""}, // source 16-27 -> CPM 9 RPT 65535, SWCDPM, : 1, 20000000, 40, 3
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 37042 , zero, zero, zero, zero, zero, ""}, // source 16-27 -> CPM 10 RPT 37042, SWCDPM, : 1, 20000000, 40, 3
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 16 -> DPM 59  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 20 , zero, zero, zero, zero, zero, ""},                           // source 17 -> DPM 60 RPT 20 : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 18 -> DPM 61  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 50 , zero, zero, zero, zero, zero, ""},                           // source 19 -> DPM 62 RPT 50 : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 20 -> DPM 63  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 21 -> DPM 64  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 22 -> DPM 65  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 66  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 67  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 68  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 69  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 70  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 71  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 72  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 73 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 74 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 75 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 76 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 77 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 78 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 79 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 80 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 81 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 82 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 83 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 84 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 85 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 86 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 87 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 88 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 89 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 90 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 91 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 92 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 93 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 94 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 95 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 96 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 97 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 98 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 99 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 100 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 101 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 102 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 103 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 104 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 105 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 106 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 107 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 108 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 109 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 110 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 111 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 112 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 113 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 1744 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 114 RPT 1744 : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 24 -> DPM 115  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2000 , zero, zero, zero, zero, zero, ""},                         // source 25 -> DPM 116 RPT 2000 : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 26 -> DPM 117  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 500 , zero, zero, zero, zero, zero, ""},                          // source 27 -> DPM 118 RPT 500 : 0, 0, 0, 0, 0
            { EVi_VX6_CPM_COND, 0, 0x80, EVi_VX6_COND_NZC1, zero, zero, zero, zero, zero, ""},     // source 28 -> CPM 21 COND NZC1 SWCCPM, : 2, 0, 80, 40000004
            { EVi_VX6_DC1 | EVi_VX6_CPM_CJMP, 0, 0, 0 , zero, zero, zero, zero, zero, "_LoopC1_1"},   // source 29 -> CPM 12 CJMP PatternDataRatio1Micro_Loop0(0) DC1,  : 106, 0, 0, 0
            { EVi_VX6_RPT, 0x20000000, EVi_VX6_SWCDPM, 1008, zero, zero, zero, zero, zero, ""},    // source 30 -> CPM 13 RPT 1008, SWCDPM, : 1, 20000000, 40, 3f0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 30 -> DPM 119  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 500 , zero, zero, zero, zero, zero, ""},                          // source 31 -> DPM 120 RPT 500,  : 1, 1, 0, 0, 1f4

            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 32 -> DPM 121  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 500 , zero, zero, zero, zero, zero, ""},                          // source 33 -> DPM 122 RPT 500,  : 1, 1, 0, 0, 1f4
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 34 -> DPM 123  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 35 -> DPM 124  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 36 -> DPM 125  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 37 -> DPM 126  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 38 -> DPM 127  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 39 -> DPM 128  : 0, 0, 0, 0, 0

            { 0x0, EVi_VX6_LDA, 0x80, 0x0, zero, zero, zero, zero, zero, "_dpm2"},                  // source 40 -> CPM 14 LDA PatternDataRatio1Micro_dpm2,  : 0x0, 0x10000000, 0x0, 0x0
            { 0x40000, 0x0, 0x0, 0x20, zero, zero, zero, zero, zero, ""},                          // source 41 -> CPM 15 NOPTC_ON,  : 0x40000, 0x0, 0x0, 0x20
            { 0x80000, 0x0, 0x0, 0x30, zero, zero, zero, zero, zero, ""},                          // source 42 -> CPM 16 NOPTC_OFF,  : 0x80000, 0x0, 0x0, 0x30
            { 0x20000, 0x0, 0x0, 0x300, zero, zero, zero, zero, zero, ""},                         // source 43 -> CPM 17 NOPFAIL_OFF,  : 0x20000, 0x0, 0x0, 0x300
            { 0x1, 0x0, 0x0, 0x3d, zero, zero, zero, zero, zero, ""},                              // source 44 -> CPM 18 RPT 61,  : 0x1, 0x0, 0x0, 0x3d
            { 0x1, 0x20000000, 0x40, 0x2bd, zero, zero, zero, zero, zero, ""},                     // source 45 -> CPM 19 RPT 701, SWCDPM, : 0x1, 0x20000000, 0x40, 0x2bd
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 45 -> DPM 129  : 0x0, 0x0, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x2bc, zero, zero, zero, zero, zero, ""},                             // source 46 -> DPM 130 RPT 700,  : 0x1, 0x0, 0x0, 0x2bc
            { 0x13, 0x0, 0x80, 0x63, zero, zero, zero, zero, zero, ""},                            // source 47 -> CPM 20 LC2 99, SWCCPM, : 0x13, 0x0, 0x80, 0x63

            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 48 -> CPM 21  : 0x0, 0x0, 0x0, 0x0
            { 0x0, EVi_VX6_LDA, 0x0, 0x0, zero, zero, zero, zero, zero, "_dpm3"},                   // source 49 -> CPM 22 LDA PatternDataRatio1Micro_dpm3,  : 0x0, 0x10000000, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x18f, zero, zero, zero, zero, zero, ""},                             // source 49 -> CPM 23 RPT 399,  : 0x1, 0x0, 0x0, 0x18f
            { 0x1, 0x20000000, 0x40, 0x1f6, zero, zero, zero, zero, zero, ""},                     // source 50 -> CPM 24 RPT 502, SWCDPM, : 0x1, 0x20000000, 0x40, 0x1f6
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 50 -> DPM 131  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 51 -> DPM 132  : 0x0, 0x0, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x1f4, zero, zero, zero, zero, zero, ""},                             // source 52 -> DPM 133 RPT 500,  : 0x1, 0x0, 0x0, 0x1f4
            { 0x100000, 0x0, 0x80, 0x28, zero, zero, zero, zero, zero, ""},                        // source 53 -> CPM 25 NOPSWCCPM, : 0x100000, 0x0, 0x80, 0x28
            { 0x1, 0x20000000, 0x40, 0x2, zero, zero, zero, zero, zero, ""},                       // source 54 -> CPM 26 RPT 2, SWCDPM, : 0x1, 0x20000000, 0x40, 0x2
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 54 -> DPM 134  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 55 -> DPM 135  : 0x0, 0x0, 0x0, 0x0

            { 0x10000, 0x0, 0x80, 0x200, zero, zero, zero, zero, zero, ""},                        // source 56 -> CPM 26 NOPFAIL_ON, SWCCPM, : 0x10000, 0x0, 0x80, 0x200
            { 0x100000, 0x0, 0x0, 0x8000003f, zero, zero, zero, zero, zero, ""},                   // source 57 -> CPM 27 NOP, RESETFLAG(F1, F2, F3, CONT, SEQF, GF, )  : 0x100000, 0x0, 0x0, 0x8000003f
            { 0x2, 0x0, 0x0, 0x40000005, zero, zero, zero, zero, zero, ""},                        // source 58 -> CPM 28 COND NZC2  : 0x2, 0x0, 0x0, 0x40000005
            { 0x206, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopC2_1"},                       // source 59 -> CPM 29 CJMP PatternDataRatio1Micro_Loop1(0) DC2,  : 0x206, 0x0, 0x0, 0x0
            { 0x1, 0x20000000, 0x40, 0x1, zero, zero, zero, zero, zero, ""},                       // source 60 -> CPM 30 RPT 1, SWCDPM, : 0x1, 0x20000000, 0x40, 0x1
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 60 -> DPM 136  : 0x0, 0x0, 0x0, 0x0
            { 0x5, 0x0, 0x80, 0x0, zero, zero, zero, zero, zero, "FAIL"},                          // source 61 -> CPM 31 JMP (0) SWCCPM, : 0x5, 0x0, 0x80, 0x0
            { 0x0, EVi_VX6_LDA, 0x0, 0x0, zero, zero, zero, zero, zero, "_dpm4"},                   // source 62 -> CPM 32 LDA PatternDataRatio1Micro_dpm4,  : 0x0, 0x10000000, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x3d, zero, zero, zero, zero, zero, ""},                              // source 62 -> CPM 33 RPT 61,  : 0x1, 0x0, 0x0, 0x3d
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 63 -> CPM 34  : 0x0, 0x0, 0x0, 0x0

            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 64 -> CPM 35  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 65 -> CPM 36  : 0x0, 0x0, 0x0, 0x0
            { 0x1, 0x20000000, 0x40, 0x2, zero, zero, zero, zero, zero, ""},                       // source 66 -> CPM 37 RPT 2, SWCDPM, : 0x1, 0x20000000, 0x40, 0x2
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 66 -> DPM 137  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 67 -> DPM 138  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x90, 0x0, trig_VBA, zero, zero, zero, zero, ""},                          // source 68 -> CPM 38 EVTRIG,SWCCPM, : 0x0, 0x0, 0x90, 0x0
            { 0x1, 0x20000000, 0x40, 0x1, zero, zero, zero, zero, zero, ""},                       // source 60 -> CPM 39 RPT 1, SWCDPM, : 0x1, 0x20000000, 0x40, 0x1
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 55 -> DPM 139  : 0x0, 0x0, 0x0, 0x0

            { 0x10, 0x0, 0x80, 0x80000300, zero, zero, zero, zero, zero, ""},                       // source 70 -> CPM 40  : 0x10, 0x0, 0x0, 0x80000300
            { 0x2, 0x0, 0x0, 0x40000008, zero, zero, zero, zero, zero, ""},                        // source 70 -> CPM 41 COND  : 0x2, 0x0, 0x0, 0x40000008
            { 0x6, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "."},                              // source 70 -> CPM 42 CJMP .(0)  : 0x6, 0x0, 0x0, 0x0
            { 0x10, 0x0, 0x0, 0x80000300, zero, zero, zero, zero, zero, ""},                       // source 71 -> CPM 43  : 0x10, 0x0, 0x0, 0x80000300

            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 72 -> CPM 44  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 73 -> CPM 45  : 0x0, 0x0, 0x0, 0x0
            { 0x5, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "FAIL"},                           // source 74 -> CPM 46 JMP (0)  : 0x5, 0x0, 0x0, 0x0
            { 0x0, EVi_VX6_LDA, 0x0, 0x0, zero, zero, zero, zero, zero, "_dpm5"},                   // source 75 -> CPM 47 LDA PatternDataRatio1Micro_dpm5,  : 0x0, 0x10000000, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x3e6, zero, zero, zero, zero, zero, ""},                             // source 75 -> CPM 48 RPT 998,  : 0x1, 0x0, 0x0, 0x3e6
            { 0x1, 0x20000000, 0x40, 0x6c, zero, zero, zero, zero, zero, ""},                      // source 76 -> CPM 49 RPT 108, SWCDPM, : 0x1, 0x20000000, 0x40, 0x6c
            { 0x1, 0x0, 0x0, 0x63, zero, zero, zero, zero, zero, ""},                              // source 76 -> DPM 140 RPT 99,  : 0x1, 0x0, 0x0, 0x63
            { 0x1, 0x0, 0x0, 0x9, zero, zero, zero, zero, zero, ""},                               // source 77 -> DPM 141 RPT 9,  : 0x1, 0x0, 0x0, 0x9
            { 0x2, 0x0, 0x80, 0x40000008, zero, zero, zero, zero, zero, ""},                       // source 78 -> CPM 50 COND SWCCPM, : 0x2, 0x0, 0x80, 0x40000008
            { 0x6, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopC5_1"},                         // source 79 -> CPM 51 CJMP PatternDataRatio1Micro_Loop2(0)  : 0x6, 0x0, 0x0, 0x0

            { 0x1, 0x20000000, 0x40, 0x1, zero, zero, zero, zero, zero, ""},                       // source 80 -> CPM 52 RPT 1, SWCDPM, : 0x1, 0x20000000, 0x40, 0x1
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 80 -> DPM 143  : 0x0, 0x0, 0x0, 0x0
            { 0x3, 0x0, 0x80, 0x0, zero, zero, zero, zero, zero, "PASS"},                          // source 81 -> CPM 53 JSR (0) SWCCPM, : 0x3, 0x0, 0x80, 0x0
            { 0x0, EVi_VX6_LDA, 0x0, 0x0, zero, zero, zero, zero, zero, "_dpm6"},                   // source 82 -> CPM 54 LDA PatternDataRatio1Micro_dpm6,  : 0x0, 0x10000000, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x378, zero, zero, zero, zero, zero, ""},                             // source 83 -> CPM 55 RPT 888,  : 0x1, 0x0, 0x0, 0x378
            { 0x1, 0x20000000, 0x40, 0x62, zero, zero, zero, zero, zero, ""},                      // source 84 -> CPM 56 RPT 98, SWCDPM, : 0x1, 0x20000000, 0x40, 0x62
            { 0x1, 0x0, 0x0, 0x58, zero, zero, zero, zero, zero, ""},                              // source 84 -> DPM 144 RPT 88,  : 0x1, 0x0, 0x0, 0x58
            { 0x1, 0x0, 0x0, 0x8, zero, zero, zero, zero, zero, ""},                               // source 85 -> DPM 145 RPT 8,  : 0x1, 0x0, 0x0, 0x8
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 86 -> DPM 146  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 87 -> DPM 147  : 0x0, 0x0, 0x0, 0x0

            { 0xd, 0x0, 0x80, 0x0, zero, zero, zero, zero, zero, ""},                              // source 88 -> CPM 57 JSRISWCCPM, : 0xd, 0x0, 0x80, 0x0
            { 0x0, EVi_VX6_LDA, 0x0, 0x0, zero, zero, zero, zero, zero, "_dpm7"},                   // source 89 -> CPM 58 LDA PatternDataRatio1Micro_dpm7,  : 0x0, 0x10000000, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x308, zero, zero, zero, zero, zero, ""},                             // source 89 -> CPM 59 RPT 776,  : 0x1, 0x0, 0x0, 0x308
            { 0x1, 0x20000000, 0x40, 0x55, zero, zero, zero, zero, zero, ""},                      // source 90 -> CPM 60 RPT 85, SWCDPM, : 0x1, 0x20000000, 0x40, 0x55
            { 0x1, 0x0, 0x0, 0x4d, zero, zero, zero, zero, zero, ""},                              // source 90 -> DPM 148 RPT 77,  : 0x1, 0x0, 0x0, 0x4d
            { 0x1, 0x0, 0x0, 0x7, zero, zero, zero, zero, zero, ""},                               // source 91 -> DPM 149 RPT 7,  : 0x1, 0x0, 0x0, 0x7
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 92 -> DPM 150  : 0x0, 0x0, 0x0, 0x0
            { 0x4, 0x0, 0x80, 0x0, zero, zero, zero, zero, zero, "subr1"},                         // source 93 -> CPM 61 CJSR (0) SWCCPM, : 0x4, 0x0, 0x80, 0x0
            { 0x1, 0x20000000, 0x40, 0x2e4, zero, zero, zero, zero, zero, ""},                     // source 94 -> CPM 62 RPT 740, SWCDPM, : 0x1, 0x20000000, 0x40, 0x2e4
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 94 -> DPM 151  : 0x0, 0x0, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x6, zero, zero, zero, zero, zero, ""},                               // source 95 -> DPM 152 RPT 6,  : 0x1, 0x0, 0x0, 0x6

            { 0x1, 0x0, 0x0, 0x42, zero, zero, zero, zero, zero, ""},                              // source 96 -> DPM 153 RPT 66,  : 0x1, 0x0, 0x0, 0x42
            { 0x1, 0x0, 0x0, 0x29a, zero, zero, zero, zero, zero, ""},                             // source 97 -> DPM 154 RPT 666,  : 0x1, 0x0, 0x0, 0x29a
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 98 -> DPM 155  : 0x0, 0x0, 0x0, 0x0
            { 0xe, 0x0, 0x80, 0x0, zero, zero, zero, zero, zero, ""},                              // source 99 -> CPM 63 CJSRISWCCPM, : 0xe, 0x0, 0x80, 0x0
            { 0x1, 0x20000000, 0x40, 616, zero, zero, zero, zero, zero, ""},                       // source 100 -> CPM 64 RPT 616, SWCDPM, : 0x1, 0x20000000, 0x40, 0x267
            { 0x1, 0x0, 0x0, 0x37, zero, zero, zero, zero, zero, ""},                              // source 100 -> DPM 156 RPT 55,  : 0x1, 0x0, 0x0, 0x37
            { 0x1, 0x0, 0x0, 0x22b, zero, zero, zero, zero, zero, ""},                             // source 101 -> DPM 157 RPT 555,  : 0x1, 0x0, 0x0, 0x22b
            { 0x1, 0x0, 0x0, 0x5, zero, zero, zero, zero, zero, ""},                               // source 102 -> DPM 158 RPT 5,  : 0x1, 0x0, 0x0, 0x5
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 103 -> DPM 159 : 0x0, 0x0, 0x80, 0x0


	    // test Virtual Rpt value of 589815 ( max value to flatten rpts)
            { EVi_VX6_RPT, 0x0, EVi_VX6_SWCCPM, 5, zero, zero, zero, zero, zero, ""},              // source 104 -> CPM 66: RPT 5, SWCCPM 
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                         // source 105 -> CPM 67: NOP
            { EVi_VX6_RPT, 0x0, 0x0, 65535, zero, zero, zero, zero, zero, ""},                     // source 106 -> CPM 68: RPT 65535
            { EVi_VX6_RPT, 0x0, 0x0, 65535, zero, zero, zero, zero, zero, ""},                     // source 106 -> CPM 69: RPT 65535
            { EVi_VX6_RPT, 0x0, 0x0, 65535, zero, zero, zero, zero, zero, ""},                     // source 106 -> CPM 70: RPT 65535
            { EVi_VX6_RPT, 0x0, 0x0, 65535, zero, zero, zero, zero, zero, ""},                     // source 106 -> CPM 71: RPT 65535
            { EVi_VX6_RPT, 0x0, 0x0, 65535, zero, zero, zero, zero, zero, ""},                     // source 106 -> CPM 72: RPT 65535
            { EVi_VX6_RPT, 0x0, 0x0, 65535, zero, zero, zero, zero, zero, ""},                     // source 106 -> CPM 73: RPT 65535
            { EVi_VX6_RPT, 0x0, 0x0, 65535, zero, zero, zero, zero, zero, ""},                     // source 106 -> CPM 74: RPT 65535
            { EVi_VX6_RPT, 0x0, 0x0, 65535, zero, zero, zero, zero, zero, ""},                     // source 106 -> CPM 75: RPT 65535
            { EVi_VX6_RPT, 0x0, 0x0, 65535, zero, zero, zero, zero, zero, ""},                     // source 106 -> CPM 76: RPT 65535
            { EVi_VX6_CPM_LC1, 0x0, 0x0, 10, zero, zero, zero, zero, zero, ""},                    // source 107 -> CPM 77: LC1 10   
            { EVi_VX6_CPM_LC2, 0x0, 0x0, 20, zero, zero, zero, zero, zero, ""},                    // source 108 -> CPM 78: LC2 20   
            { EVi_VX6_CPM_LC3, 0x0, 0x0, 30, zero, zero, zero, zero, zero, ""},                    // source 109 -> CPM 79: LC3 30   
            { EVi_VX6_CPM_LC4, 0x0, 0x0, 40, zero, zero, zero, zero, zero, ""},                    // source 110 -> CPM 80: LC4 40   
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                         // source 111 -> CPM 81: NOP


	    // test Virtual Rpt value of 589816 (one larger than max to flatten
            { EVi_VX6_RPT, 0x0, 0x0, 5, zero, zero, zero, zero, zero, ""},                                       // source 104 -> CPM 66: RPT 5
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 114 -> CPM 84: NOP
	    { EVi_VX6_CPM_JSR, 0x0, 0x0, 0, zero, zero, zero, zero, zero, "_CpmRptSubName0"},                    // source 115 -> CPM 85: JSR _CpmRptSubName0
	    { EVi_VX6_CPM_JMP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, "_CpmRptJmpOverSub0"},                 // source 115 -> CPM 86: JMP _CpmRptJmpOverSub0
	    { EVi_VX6_CPM_LC1, 0x0, 0x0, 7, zero, zero, zero, zero, zero, ""},                                   // source 115 -> CPM 87: LC1 7 (loop 8 times)
	    { EVi_VX6_CPM_COND, 0x0, 0x0, EVi_VX6_COND_NZC1, zero, zero, zero, zero, zero, ""},                  // source 115 -> CPM 88: COND NZCI
            { EVi_VX6_RPT, 0x0, 0x0, 65534, zero, zero, zero, zero, zero, ""},                                   // source 115 -> CPM 89: RPT 65534
            { EVi_VX6_CPM_CJMP | EVi_VX6_DC1, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_CpmRptLoopStart0"}, // source 115 -> CPM 90: CJMP _CpmRptLoopStart0, DC1
            { EVi_VX6_RPT, 0x0, 0x0, 65530, zero, zero, zero, zero, zero, ""},                                   // source 115 -> CPM 91: RPT 65530
            { EVi_VX6_CPM_RET, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                                 // source 115 -> CPM 92: RET 
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 115 -> CPM 93: NOP
            { EVi_VX6_CPM_LC1, 0x0, 0x0, 10, zero, zero, zero, zero, zero, ""},                                  // source 116 -> CPM 94: LC1 10   
            { EVi_VX6_CPM_LC2, 0x0, 0x0, 20, zero, zero, zero, zero, zero, ""},                                  // source 117 -> CPM 95: LC2 20   
            { EVi_VX6_CPM_LC3, 0x0, 0x0, 30, zero, zero, zero, zero, zero, ""},                                  // source 118 -> CPM 96: LC3 30   
            { EVi_VX6_CPM_LC4, 0x0, 0x0, 40, zero, zero, zero, zero, zero, ""},                                  // source 119 -> CPM 97: LC4 40   
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 120 -> CPM 98: NOP
 

	    // test Virtual Rpt value of 655356 (10 loops, not remaining rpt)
            { EVi_VX6_RPT, 0x0, 0x0, 5, zero, zero, zero, zero, zero, ""},                                       // source 104 -> CPM 66: RPT 5
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 114 -> CPM 84: NOP
	    { EVi_VX6_CPM_JSR, 0x0, 0x0, 0, zero, zero, zero, zero, zero, "_CpmRptSubName1"},                    // source 115 -> CPM 85: JSR _CpmRptSubName1
	    { EVi_VX6_CPM_JMP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, "_CpmRptJmpOverSub1"},                 // source 115 -> CPM 86: JMP _CpmRptJmpOverSub1
	    { EVi_VX6_CPM_LC1, 0x0, 0x0, 9, zero, zero, zero, zero, zero, ""},                                   // source 115 -> CPM 87: LC1 9 (loop 8 times)
	    { EVi_VX6_CPM_COND, 0x0, 0x0, EVi_VX6_COND_NZC1, zero, zero, zero, zero, zero, ""},                  // source 115 -> CPM 88: COND NZCI
            { EVi_VX6_RPT, 0x0, 0x0, 65534, zero, zero, zero, zero, zero, ""},                                   // source 115 -> CPM 89: RPT 65534
            { EVi_VX6_CPM_CJMP | EVi_VX6_DC1, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_CpmRptLoopStart1"}, // source 115 -> CPM 90: CJMP _CpmRptLoopStart1, DC1
            { EVi_VX6_CPM_RET, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                                 // source 115 -> CPM 92: RET 
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 115 -> CPM 93: NOP
            { EVi_VX6_CPM_LC1, 0x0, 0x0, 10, zero, zero, zero, zero, zero, ""},                                  // source 116 -> CPM 94: LC1 10   
            { EVi_VX6_CPM_LC2, 0x0, 0x0, 20, zero, zero, zero, zero, zero, ""},                                  // source 117 -> CPM 95: LC2 20   
            { EVi_VX6_CPM_LC3, 0x0, 0x0, 30, zero, zero, zero, zero, zero, ""},                                  // source 118 -> CPM 96: LC3 30   
            { EVi_VX6_CPM_LC4, 0x0, 0x0, 40, zero, zero, zero, zero, zero, ""},                                  // source 119 -> CPM 97: LC4 40   
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 120 -> CPM 98: NOP
 

	    // test Virtual Rpt value of 2147483647  (max rpt)
            { EVi_VX6_RPT, 0x0, 0x0, 5, zero, zero, zero, zero, zero, ""},                                       // source 122 -> CPM 100:  RPT 4 
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 123 -> CPM 101:  NOP
	    { EVi_VX6_CPM_JSR, 0x0, 0x0, 0, zero, zero, zero, zero, zero, "_CpmRptSubName2"},                    // source 124 -> CPM 102:  JSR _CpmRptSubName1
	    { EVi_VX6_CPM_JMP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, "_CpmRptJmpOverSub2"},                 // source 124 -> CPM 103:  JMP _CpmRptJmpOverSub1
	    { EVi_VX6_CPM_LC1, 0x0, 0x0, 32767, zero, zero, zero, zero, zero, ""},                               // source 124 -> CPM 104:  LC1 32767  (loop 32768 times)
	    { EVi_VX6_CPM_COND, 0x0, 0x0, EVi_VX6_COND_NZC1, zero, zero, zero, zero, zero, ""},                  // source 124 -> CPM 105: COND NZCI
            { EVi_VX6_RPT, 0x0, 0x0, 65534, zero, zero, zero, zero, zero, ""},                                   // source 124 -> CPM 106: RPT 65534
            { EVi_VX6_CPM_CJMP | EVi_VX6_DC1, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_CpmRptLoopStart2"}, // source 124 -> CPM 107: CJMP _CpmRptLoopStart1, DC1
            { EVi_VX6_RPT, 0x0, 0x0, 32761, zero, zero, zero, zero, zero, ""},                                   // source 124 -> CPM 108: RPT 32761
            { EVi_VX6_CPM_RET, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                                 // source 124 -> CPM 109: RET 
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 124 -> CPM 110: NOP
            { EVi_VX6_DC1, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 125 -> CPM 111: DC1
            { EVi_VX6_DC2, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 126 -> CPM 112: DC2
            { EVi_VX6_DC3, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 127 -> CPM 113: DC3
            { EVi_VX6_DC4, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 128 -> CPM 114: DC4
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                       // source 129 -> CPM 115: NOP
 


	    // test Rpt 661225, SDP, SWCDPM (virtual rpt in in DPM)
            { 0, EVi_VX6_LDA, 0x0, 0, zero, zero, zero, zero, zero, "_dpm8"},                                                     // source 130 -> CPM 116: LDA _dpm8
            { EVi_VX6_RPT, 0x0, 0x0, 64, zero, zero, zero, zero, zero, ""},                                                         // source 131 -> CPM 117: RPT 64 
	    { EVi_VX6_CPM_JSR, EVi_VX6_SDP, EVi_VX6_SWCDPM, 0, zero, zero, zero, zero, zero, "_CpmRptSubName3"},                    // source 132 -> CPM 118: JSR _CpmRptSubName0, SDP, SWCDPM
	    { EVi_VX6_CPM_JMP, EVi_VX6_SDP, EVi_VX6_SWCDPM, 0, zero, zero, zero, zero, zero, "_CpmRptJmpOverSub3"},                 // source 132 -> CPM 119 JMP _CpmRptJmpOverSub0 , SDP, SWCDPM
	    { EVi_VX6_CPM_LC1, EVi_VX6_SDP, EVi_VX6_SWCDPM, 9, zero, zero, zero, zero, zero, ""},                                  // source 132 -> CPM 120 LC1 9 , SDP, SWCDPM  (loop 10 times)
	    { EVi_VX6_CPM_COND, EVi_VX6_SDP, EVi_VX6_SWCDPM, EVi_VX6_COND_NZC1, zero, zero, zero, zero, zero, ""},                  // source 132 -> CPM 121 COND NZCI, SDP, SWCDPM
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 65534, zero, zero, zero, zero, zero, ""},                              // source 132 -> CPM 122 RPT 65534, SDP, SWCDPM
            { EVi_VX6_CPM_CJMP | EVi_VX6_DC1, EVi_VX6_SDP, EVi_VX6_SWCDPM, 0x0, zero, zero, zero, zero, zero, "_CpmRptLoopStart3"}, // source 132 -> CPM 123 CJMP _CpmRptLoopStart0, DC1, SDP, SWCDPM
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 5869, zero, zero, zero, zero, zero, ""},                                    // source 132 -> CPM 124 RPT 5869, SDP, SWCDPM
            { EVi_VX6_CPM_RET, EVi_VX6_SDP, EVi_VX6_SWCDPM,0x0, zero, zero, zero, zero, zero, ""},                                  // source 132 -> CPM 125 RET, SDP, SWCDPM 
            { EVi_VX6_NOP, EVi_VX6_SDP, EVi_VX6_SWCDPM, 0, zero, zero, zero, zero, zero, ""},                                       // source 132 -> CPM 126 NOP, SDP, SWCDPM

            { EVi_VX6_RPT, 0x0, 0x0, 6, zero, zero, zero, zero, zero, ""},                                        // source 131 -> DPM 117: RPT 6 
            { EVi_VX6_RPT, 0x0, 0x0, 60, zero, zero, zero, zero, zero, ""},                                       // source 131 -> DPM 117: RPT 60 
            { EVi_VX6_RPT, 0x0, 0x0, 600, zero, zero, zero, zero, zero, ""},                                      // source 131 -> DPM 117: RPT 600 
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                        // source 129 -> DPM 115: NOP


	    // dpm rpt 10000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047
            { EVi_VX6_RPT, 0x0, 0x0, 1812, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 1812 

	    // dpm rpt 20000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 1577, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 1577 

	    // dpm rpt 30000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 1342, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 1342 

	    // dpm rpt 40000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 1107, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 1107 

	    // dpm rpt 50000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 872, zero, zero, zero, zero, zero, ""},                                      // source 131 -> DPM 117: RPT 872

	    // dpm rpt 60000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 637, zero, zero, zero, zero, zero, ""},                                      // source 131 -> DPM 117: RPT 637 

	    // dpm rpt 70000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 402, zero, zero, zero, zero, zero, ""},                                      // source 131 -> DPM 117: RPT 402 

	    // dpm rpt 80000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 167, zero, zero, zero, zero, zero, ""},                                      // source 131 -> DPM 117: RPT 167 



	    // dpm rpt 90000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 1979, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 1979 


	    // dpm rpt 100000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 1744, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 1744 

	    // dpm rpt 110000
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 2047, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 2047 
            { EVi_VX6_RPT, 0x0, 0x0, 1509, zero, zero, zero, zero, zero, ""},                                     // source 131 -> DPM 117: RPT 1509 

            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                        // source 129 -> DPM 115: NOP
            { EVi_VX6_RPT, 0x0, 0x0, 5, zero, zero, zero, zero, zero, ""},                                        // source 131 -> DPM 117: RPT 5 
            { EVi_VX6_RPT, 0x0, 0x0, 50, zero, zero, zero, zero, zero, ""},                                       // source 131 -> DPM 117: RPT 50 
            { EVi_VX6_RPT, 0x0, 0x0, 500, zero, zero, zero, zero, zero, ""},                                      // source 131 -> DPM 117: RPT 500 
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                        // source 129 -> DPM 115: NOP
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                        // source 129 -> DPM 115: NOP

            { EVi_VX6_CPM_LC1, 0x0, EVi_VX6_SWCCPM, 10, zero, zero, zero, zero, zero, ""},                        // source 116 -> CPM 94: LC1 10, SWCCPM
            { EVi_VX6_CPM_LC2, 0x0, 0x0, 20, zero, zero, zero, zero, zero, ""},                                   // source 117 -> CPM 95: LC2 20  
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 551, zero, zero, zero, zero, zero, ""},                   // source 132 -> CPM 122 RPT 151, SDP, SWCDPM
            { EVi_VX6_RPT, 0x0, 0x0, 50, zero, zero, zero, zero, zero, ""},                                       // source 131 -> DPM 117: RPT 50 
            { EVi_VX6_RPT, 0x0, 0x0, 500, zero, zero, zero, zero, zero, ""},                                      // source 131 -> DPM 117: RPT 500 
            { EVi_VX6_NOP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, ""},                                        // source 120 -> DPM 98: NOP


            { 0x0, 0x0, EVi_VX6_SWCCPM, 0, zero, zero, zero, zero, zero, ""},                    // source 104 -> CPM 66 SWCCPM
            { 0xc, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 105 -> CPM 67 CRET : 0xc, 0x0, 0x0, 0x0
            { 0x0, 0x10000000, 0x0, 0x0, zero, zero, zero, zero, zero, "_dpm9"},                   // source 106 -> CPM 68 LDA PatternDataRatio1Micro_dpm9,  : 0x0, 0x10000000, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x6, zero, zero, zero, zero, zero, ""},                               // source 107 -> CPM 69 RPT 6,  : 0x1, 0x0, 0x0, 0x6
            { 0x1, 0x0, 0x0, 0x3c, zero, zero, zero, zero, zero, ""},                              // source 108 -> CPM 70 RPT 60,  : 0x1, 0x0, 0x0, 0x3c
            { 0x1, 0x20000000, 0x40, 0x259, zero, zero, zero, zero, zero, ""},                     // source 109 -> CPM 71 RPT 601, SWCDPM, : 0x1, 0x20000000, 0x40, 0x259
            { 0x1, 0x0, 0x0, 0x258, zero, zero, zero, zero, zero, ""},                             // source 109 -> DPM 159 RPT 600,  : 0x1, 0x0, 0x0, 0x258
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 110 -> DPM 160  : 0x0, 0x0, 0x0, 0x0
            { 0x1b, 0x0, 0x80, 0x0, zero, zero, zero, zero, zero, ""},                             // source 111 -> CPM 72 STOP_FAILSWCCPM, : 0x1b, 0x0, 0x80, 0x0

            { 0x6, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "PASS"},                           // source 112 -> CPM 73 CJMP (0)  : 0x6, 0x0, 0x0, 0x0
            { 0x0, 0x10000000, 0x0, 0x0, zero, zero, zero, zero, zero, "_dpm10"},                  // source 113 -> CPM 74 LDA PatternDataRatio1Micro_dpm10,  : 0x0, 0x10000000, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x1bb, zero, zero, zero, zero, zero, ""},                             // source 113 -> CPM 75 RPT 443,  : 0x1, 0x0, 0x0, 0x1bb
            { 0x1, 0x20000000, 0x40, 0x31, zero, zero, zero, zero, zero, ""},                      // source 114 -> CPM 76 RPT 49, SWCDPM, : 0x1, 0x20000000, 0x40, 0x31
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 114 -> DPM 161  : 0x0, 0x0, 0x0, 0x0
            { 0x1, 0x0, 0x0, 0x2c, zero, zero, zero, zero, zero, ""},                              // source 115 -> DPM 162 RPT 44,  : 0x1, 0x0, 0x0, 0x2c
            { 0x1, 0x0, 0x0, 0x4, zero, zero, zero, zero, zero, ""},                               // source 116 -> DPM 163 RPT 4,  : 0x1, 0x0, 0x0, 0x4
            { 0x1a, 0x0, 0x80, 0x0, zero, zero, zero, zero, zero, ""},                             // source 117 -> CPM 77 STOP SWCCPM, : 0x1a, 0x0, 0x80, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 118 -> CPM 78  : 0x0, 0x0, 0x0, 0x0
            { 0x1a, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                              // source 119 -> CPM 79 STOP : 0x1a, 0x0, 0x0, 0x0

            { 0x2, 0x0, 0x0, 0x4000000d, zero, zero, zero, zero, zero, ""},                        // source 120 -> CPM 80 COND F2  : 0x2, 0x0, 0x0, 0x4000000d
            { 0x13, 0x0, 0x0, 25, zero, zero, zero, zero, zero, ""},                               // source 121 -> CPM 81 LC2 25,  : 0x13, 0x0, 0x0, 25
            { 0x2, 0x0, 0x0, 0x40000105, zero, zero, zero, zero, zero, ""},                        // source 122 -> CPM 82 COND NZC2  : 0x2, 0x0, 0x0, 0x40000004
            { 0x206, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopTimeoutC2_2" },            // source 123 -> CPM 83 CJMP PatternDataRatio1Micro_LoopTimeout3(0) DC2,  : 0x106, 0x0, 0x0, 0x0
            { 0x2, 0x0, 0x0, 0x4000000e, zero, zero, zero, zero, zero, ""},                        // source 124 -> CPM 84 COND F3 : 0x0, 0x0, 0x0, 0x0
            { 0x6, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopC2_2"},                         // source 125 -> CPM 84 CJMP PatternDataRatio1Micro. : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 126 -> CPM 81 NOP  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 127 -> CPM 82 NOP  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 128 -> CPM 83 NOP  : 0x0, 0x0, 0x0, 0x0
            { 0x2, 0x0, 0x0, 0x4000000c, zero, zero, zero, zero, zero, ""},                        // source 129 -> CPM 84 COND F1 : 0x0, 0x0, 0x0, 0x0
            { 0x6, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopC1_2"},                      // source 130 -> CPM 84 CJMP PatternDataRatio1Micro. : 0x0, 0x0, 0x0, 0x0
            { 0x1a, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                              // source 131 -> CPM 86 STOP_KA  : 0x1d, 0x0, 0x0, 0x0 // Note StopKA is translated to StopIdle, jmp is added at runtime.

            { 0x13, 0x0, 0x0, 50, zero, zero, zero, zero, zero, ""},                               // source 132 -> CPM 81 LC2 5,  : 0x12, 0x0, 0x0, 0x5
            { 0x2, 0x0, 0x0, 0x40000105, zero, zero, zero, zero, zero, ""},                        // source 133 -> CPM 82 COND NZC2  : 0x2, 0x0, 0x0, 0x40000004
            { 0x206, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopTimeoutC2_3" },            // source 134 -> CPM 83 CJMP PatternDataRatio1Micro_LoopTimeout3(0) DC2,  : 0x106, 0x0, 0x0, 0x0
            { 0x2, 0x0, 0x0, 0x4000000d, zero, zero, zero, zero, zero, ""},                        // source 135 -> CPM 84 COND F3 : 0x0, 0x0, 0x0, 0x0
            { 0x6, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopC2_3"},                      // source 136 -> CPM 84 CJMP PatternDataRatio1Micro. : 0x0, 0x0, 0x0, 0x0
            { 0x14, 0x0, 0x0, 39, zero, zero, zero, zero, zero, ""},                               // source 137 -> CPM 81 LC1 5,  : 0x12, 0x0, 0x0, 0x5
            { 0x2, 0x0, 0x0, 0x40000006, zero, zero, zero, zero, zero, ""},                        // source 138 -> CPM 82 COND NZC1  : 0x2, 0x0, 0x0, 0x40000004
            { 0x406, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopC3_1" },                   // source 139 -> CPM 83 CJMP PatternDataRatio1Micro_LoopTimeout4(0) DC1,  : 0x106, 0x0, 0x0, 0x0

            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 140 -> NOP : 0xb, 0x0, 0x0, 0x0
            { 0xb, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 141 -> CPM 87 RET : 0xb, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""}                                // extra vector for KA to jmp to


	    //	    { EVi_VX6_CPM_JSR, EVi_VX6_SDP, EVi_VX6_SWCDPM, 0, zero, zero, zero, zero, zero, "_CpmRptSubName0"},     // source 2 -> CPM 3 JSR _CpmRptSubName0
	    //	    { EVi_VX6_CPM_JMP, EVi_VX6_SDP, EVi_VX6_SWCDPM, 0, zero, zero, zero, zero, zero, "_CpmRptJmpOverSub0"},  // source 2 -> CPM 4 JMP _CpmRptJmpOverSub
	    //	    { EVi_VX6_CPM_LC1, EVi_VX6_SDP, EVi_VX6_SWCDPM, 0, zero, zero, zero, zero, zero, ""},                    // source 2 -> CPM 5 LC1 


        };

    ExpectMicroStruct expectMicroSmallCPM[] =
        {
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 0 -> CPM 0  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 1 -> CPM 1  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 2 -> CPM 2  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 3 -> CPM 3  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 4 -> CPM 4  : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 18240, zero, zero, zero, zero, zero, ""},                         // source 5 -> CPM 5 RPT 18240,  : 1, 0, 0, 18240
            { EVi_VX6_RPT, 0, 0, 17759, zero, zero, zero, zero, zero, ""},                         // source 6 -> CPM 6 RPT 17759,  : 1, 0, 0, 17759
	    { EVi_VX6_CPM_JMP, 0x0, 0x0, 0, zero, zero, zero, zero, zero, "Loop"},                 // source 7 -> CPM 7 JMP Loop
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 8 -> CPM 8  : 0, 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 9 -> CPM 9  : 0, 0, 0, 0, 0
            { 0x100000, 0x0, 0x0, 0x80000003, zero, zero, zero, zero, zero, ""},                       // source 10 -> CPM 10  SetFlag F1: 0x10, 0x0, 0x0, 0x80000300

            { 0x14, 0x0, 0x0, 10, zero, zero, zero, zero, zero, ""},                               // source 121 -> CPM 11 LC3 10,  : 0x13, 0x0, 0x0, 10
            { 0x2, 0x0, 0x0, 0x40000106, zero, zero, zero, zero, zero, ""},                        // source 122 -> CPM 12 COND NZC3  : 0x2, 0x0, 0x0, 0x400000106
            { 0x406, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopTimeoutC3_1" },           // source 123 -> CPM 13 CJMP PatternDataRatio1Micro_LoopTimeout_C3_1(0) DC3,  : 0x106, 0x0, 0x0, 0x0
            { 0x12, 0x0, 0x0, 19, zero, zero, zero, zero, zero, ""},                               // source 121 -> CPM 15 LC1 19,  : 0x12, 0x0, 0x0, 20
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 11 ->  CPM 16  : 0, 0, 0, 0, 0
            { 0x2, 0x0, 0x0, 0x40000004, zero, zero, zero, zero, zero, ""},                        // source 122 -> CPM 17 COND NZC1  : 0x2, 0x0, 0x0, 0x400000104
            { 0x106, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopC1_1" },                  // source 123 -> CPM 18 CJMP PatternDataRatio1Micro_Loop_C1_1(0) DC1,  : 0x106, 0x0, 0x0, 0x0
            { 0x12, 0x0, 0x0, 29, zero, zero, zero, zero, zero, ""},                               // source 121 -> CPM 19 LC1 29,  : 0x12, 0x0, 0x0, 30
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 11 ->  CPM 20  : 0, 0, 0, 0, 0
            { 0x2, 0x0, 0x0, 0x40000004, zero, zero, zero, zero, zero, ""},                        // source 122 -> CPM 21 COND NZC1  : 0x2, 0x0, 0x0, 0x400000104
            { 0x106, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopC1_2" },                  // source 123 -> CPM 22 CJMP PatternDataRatio1Micro_Loop_C1_2(0) DC1,  : 0x106, 0x0, 0x0, 0x0

            { 0x2, 0x0, 0x0, 0x4000000c, zero, zero, zero, zero, zero, ""},                        // source 124 -> CPM 23 COND F3 : 0x0, 0x0, 0x0, 0x0
            { 0x6, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, "_LoopC3_1"},                         // source 125 -> CPM 24 CJMP PatternDataRatio1Micro. : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 126 -> CPM 25 NOP  : 0x0, 0x0, 0x0, 0x0

            { EVi_VX6_CPM_STOP, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                  // source 119 -> CPM 26 STOP_IDLE : 0x1a, 0x0, 0x0, 0x0

        };

    ExpectMicroStruct expectMicro2[] =
        {
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 0 -> DPM 0  : 0x0, 0x0, 0x0, 0x0
            { EVi_VX6_RPT, 0x0, 0x0, 0x3, zero, zero, zero, zero, zero, ""},                       // source 0 -> DPM 1 RPT 3,  : 0x1, 0x0, 0x0, 0x4
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 1 -> DPM 2  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 2 -> DPM 3  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 3 -> DPM 4  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 4 -> DPM 5  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 5 -> DPM 6  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                               // source 6 -> DPM 7  : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""}                                // source 7 -> DPM 8  : 0x0, 0x0, 0x0, 0x0
        };

    ExpectMicroStruct expectMicro3[] =
        {
            { 0x0, 0x4000000, 0x0, 0xf, zero, zero, zero, zero, zero, ""},                         // source 0 -> CPM 0 SELECT 15,  : 0x0, 0x4000000, 0x0, 0xf
            { 0x0, 0x4000000, 0x0, 0x1, zero, zero, zero, zero, zero, ""},                         // source 1 -> CPM 1 SELECT 1,  : 0x0, 0x4000000, 0x0, 0x1
            { 0x1, 0x0, 0x0, 64, zero, zero, zero, zero, zero, ""},                                // source 2 -> CPM 2 RPT SendPipeline  : 0x1, 0x0, 64, 0x0
            { 0x0, 0x0, 0x400, 0x0, zero, zero, zero, ref2_VBA, zero, ""},                         // source 3 -> CPM 3 NEXT, : 0x0, 0x0, 0x400, 0x0
            { 0x0, 0x0, 0x200, 0x0, zero, zero, ref2_VBA, zero, zero, ""},                         // source 4 -> CPM 4 START, : 0x0, 0x0, 0x200, 0x0
            { 0x0, 0x0, 0x200, 0x0, zero, zero, ref0_VBA, zero, zero, ""},                         // source 5 -> CPM 5 START, : 0x0, 0x0, 0x200, 0x0
            { 0x1, 0x0, 0x400, 0x3e7, zero, zero, zero, ref1_VBA, zero, ""},                       // source 6 -> CPM 6 RPT 999, NEXT, : 0x1, 0x0, 0x400, 0x3e7
            { 0x0, 0x0, 0x400, 0x0, zero, zero, zero, ref0_VBA, zero, ""},                         // source 7 -> CPM 7 NEXT, : 0x0, 0x0, 0x400, 0x0
            { 0x0, 0x4000000, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                         // source 8 -> CPM 8 SELECT 0,  : 0x0, 0x4000000, 0x0, 0x0
            { 0x0, 0x0, 0x800, 0x0, zero, zero, zero, zero, hold0_VBA, ""},                        // source 9 -> CPM 9 HOLD, : 0x0, 0x0, 0x800, 0x0
            { 0x1, 0x0, 0x800, 0x7, zero, zero,  zero, zero, hold1_VBA,""},                        // source 10 -> CPM 10 RPT 7, HOLD, : 0x1, 0x0, 0x800, 0x7
            { 0x0, 0x0, 0x800, 0x0, zero, zero, zero, zero, hold2_VBA, ""},                        // source 11 -> CPM 11 HOLD, : 0x0, 0x0, 0x800, 0x0
            { 0x12, 0x0, 0x0, 99, zero, zero, zero, zero, zero, ""},                               // source 12 -> CPM 12 LC1 100 : 0x0, 0x0, 0x0, 0x0
            { 0x2, 0x0, 0x400, 0x40000004, zero, zero, zero, ref0_VBA, zero, ""},                  // source 13 -> CPM 13 COND, NEXT  : 0x0, 0x0, 0x0, 0x0
            { 0x106, 0x0, 0x400, 0x0, zero, zero, zero, ref2_VBA, zero, "_LoopC1_1"},              // source 14 -> CPM 14 CJMP, NEXT : 0x0, 0x0, 0x0, 0x0
            { 0x12, 0x0, 0x0, 199, zero, zero, zero, zero, zero, ""},                              // source 15 -> CPM 15 LC1 200 : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x400, 0x0, zero, zero, zero, ref0_VBA, zero, ""},                         // source 16 -> CPM 16 NEXT : 0x0, 0x0, 0x0, 0x0
            { 0x2, 0x0, 0x400, 0x40000004, zero, zero, zero, ref1_VBA, zero, ""},                  // source 17 -> CPM 13 COND, NEXT  : 0x0, 0x0, 0x0, 0x0
            { 0x106, 0x0, 0x400, 0x0, zero, zero, zero, ref2_VBA, zero, "_LoopC1_2"},              // source 18 -> CPM 14 CJMP, NEXT : 0x0, 0x0, 0x0, 0x0

            { 0x12, 0x0, 0x0, 299, zero, zero, zero, zero, zero, ""},                              // source 19 -> CPM 15 LC1 300 : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x400, 0x0, zero, zero, zero, ref0_VBA, zero, ""},                           // source 20 -> CPM 16 NEXT : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x400, 0x0, zero, zero, zero, ref1_VBA, zero, ""},                           // source 21 -> CPM 16 NEXT : 0x0, 0x0, 0x0, 0x0
            { 0x2, 0x0, 0x400, 0x40000004, zero, zero, zero, ref1_VBA, zero, ""},                    // source 22 -> CPM 17 COND, NEXT  : 0x0, 0x0, 0x0, 0x0
            { 0x106, 0x0, 0x400, 0x0, zero, zero, zero, ref2_VBA, zero, "_LoopC1_3"},                // source 23 -> CPM 18 CJMP, NEXT : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                                 // source 24 -> CPM 19  : 0x0, 0x0, 0x0, 0x0


            { 0x10, 0x0, 0x0, 0x80000300, zero, zero, zero, zero, zero, ""},                         // source 25 -> CPM  SetFlag Cont: 0x10, 0x0, 0x0, 0x80000300
            { 0x2, 0x0, 0x400, 0x40000008, zero, zero, zero, ref0_VBA, zero, ""},                    // source 26 -> CPM  COND, NEXT  : 0x0, 0x0, 0x0, 0x0
            { 0x6, 0x0, 0x400, 0x0, zero, zero, zero, ref2_VBA, zero, "_LoopC5_1"},                  // source 27 -> CPM  CJMP, NEXT : 0x0, 0x0, 0x0, 0x0

            { 0x10, 0x0, 0x0, 0x80000300, zero, zero, zero, zero, zero, ""},                         // source 28 -> CPM  SetFlag Cont  : 0x10, 0x0, 0x0, 0x80000300
            { 0x0, 0x0, 0x400, 0x0, zero, zero, zero, ref0_VBA, zero, ""},                           // source 29 -> CPM  NEXT : 0x0, 0x0, 0x0, 0x0
            { 0x2, 0x0, 0x400, 0x40000008, zero, zero, zero, ref1_VBA, zero, ""},                    // source 30 -> CPM  COND, NEXT  : 0x0, 0x0, 0x0, 0x0
            { 0x6, 0x0, 0x400, 0x0, zero, zero, zero, ref2_VBA, zero, "_LoopC5_2"},                  // source 31 -> CPM  CJMP, NEXT : 0x0, 0x0, 0x0, 0x0

            { 0x10, 0x0, 0x0, 0x80000300, zero, zero, zero, zero, zero, ""},                         // source 32 -> CPM  SetFlag Cont  : 0x10, 0x0, 0x0, 0x80000300
            { 0x0, 0x0, 0x400, 0x0, zero, zero, zero, ref0_VBA, zero, ""},                           // source 33 -> CPM  NEXT : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x400, 0x0, zero, zero, zero, ref1_VBA, zero, ""},                           // source 34 -> CPM  NEXT : 0x0, 0x0, 0x0, 0x0
            { 0x2, 0x0, 0x400, 0x40000008, zero, zero, zero, ref1_VBA, zero, ""},                    // source 35 -> CPM  COND, NEXT  : 0x0, 0x0, 0x0, 0x0
            { 0x6, 0x0, 0x400, 0x0, zero, zero, zero, ref2_VBA, zero, "_LoopC5_3"},                  // source 36 -> CPM  CJMP, NEXT : 0x0, 0x0, 0x0, 0x0
            { 0x0, 0x0, 0x0, 0x0, zero, zero, zero, zero, zero, ""},                                 // source 37 -> CPM   : 0x0, 0x0, 0x0, 0x0

            };

    ExpectMicroStruct expectMicro4[] =
        {
            { 0, EVi_VX6_LDA, 0, 0 , zero, zero, zero, zero, zero, "_dpm0"},                       // source 0 -> CPM 0 LDA PatternRPTSendPipeline_dpm0,  : 0, 10000000, 0, 0
            { EVi_VX6_RPT, 0, 0, 63 , zero, zero, zero, zero, zero, ""},                           // source 0 -> CPM 1 RPT 63,  : 1, 0, 0, 3f
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 1 -> CPM 2  : 0, 0, 0, 0
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 65535 , zero, zero, zero, zero, zero, ""}, // source 2 -> CPM 6 RPT 65535, SWCDPM, : 1, 20000000, 40, ffff
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 35972 , zero, zero, zero, zero, zero, ""}, // source 2 -> CPM 7 RPT 35972, SWCDPM, : 1, 20000000, 40, 8c84
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 3 -> DPM 0  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 4 -> DPM 1  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 5 -> DPM 2  : 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 3  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 4  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 5  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 6  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 7  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 8  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 9  RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 10 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 11 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 12 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 13 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 14 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 15 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 16 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 17 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 18 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 19 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 20 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 21 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 22 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 23 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 24 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 25 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 26 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 27 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 28 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 29 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 30 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 31 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 32 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 33 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 34 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 35 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 36 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 37 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 38 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 39 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 40 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 41 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 42 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 43 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 44 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 45 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 46 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 47 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 48 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 49 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 50 RPT 2047 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 1744 , zero, zero, zero, zero, zero, ""},                         // source 5 -> DPM 51 RPT 1744 : 0, 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 100 , zero, zero, zero, zero, zero, ""},                          // source 6 -> DPM 52 RPT 100 : 1, 0, 0, 64
            { EVi_VX6_RPT, 0, 0, 400 , zero, zero, zero, zero, zero, ""},                          // source 7 -> DPM 53 RPT 400 : 1, 0, 0, 190
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 8 -> DPM 54  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 9 -> DPM 55  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 10 -> DPM 56  : 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 1000 , zero, zero, zero, zero, zero, ""},                         // source 11 -> DPM 57 RPT 1000 : 1, 0, 0, 3e8
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 12 -> DPM 58  : 0, 0, 0, 0
            { EVi_VX6_CPM_LC1, 0, EVi_VX6_SWCCPM, 99 , zero, zero, zero, zero, zero, ""},          // source 13 -> CPM 5 LC1 99, SWCCPM, : 12, 0, 80, 63
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 14 -> CPM 6 : 0, 0, 0, 0
            { 0, EVi_VX6_LDA, 0, 0 , zero, zero, zero, zero, zero, "_dpm1"},                       // source 15 -> CPM 7 LDA PatternRPTSendPipeline_dpm1,  : 0, 10000000, 0, 0
            { EVi_VX6_RPT, 0, 0, 99 , zero, zero, zero, zero, zero, ""},                           // source 15 -> CPM 8 RPT 99,  : 1, 0, 0, 63
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 65535 , zero, zero, zero, zero, zero, ""}, // source 16-27 -> CPM 9 RPT 65535, SWCDPM, : 1, 20000000, 40, ffff
            { EVi_VX6_RPT, EVi_VX6_SDP, EVi_VX6_SWCDPM, 37042 , zero, zero, zero, zero, zero, ""}, // source 16-27 -> CPM 10 RPT 37042, SWCDPM, : 1, 20000000, 40, 90b2
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 16 -> DPM 59  : 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 20 , zero, zero, zero, zero, zero, ""},                           // source 17 -> DPM 60 RPT 20 : 1, 0, 0, 14
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 18 -> DPM 61  : 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 50 , zero, zero, zero, zero, zero, ""},                           // source 19 -> DPM 62 RPT 50 : 1, 0, 0, 32
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 20 -> DPM 63  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 21 -> DPM 64  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 22 -> DPM 65  : 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 66 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 67 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 68 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 69 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 70 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 71 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 72 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 73 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 74 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 75 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 76 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 77 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 78 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 79 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 80 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 81 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 82 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 83 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 84 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 85 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 86 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 87 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 88 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 89 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 90 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 91 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 92 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 93 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 94 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 95 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 96 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 97 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 98 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 99 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 100 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 101 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 102 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 103 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 104 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 105 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 106 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 107 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 108 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 109 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 110 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 111 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 112 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 2047 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 113 RPT 2047 : 1, 0, 0, 7ff
            { EVi_VX6_RPT, 0, 0, 1744 , zero, zero, zero, zero, zero, ""},                         // source 23 -> DPM 114 RPT 1744 : 1, 0, 0, 6d0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 24 -> DPM 115  : 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 2000 , zero, zero, zero, zero, zero, ""},                         // source 25 -> DPM 116 RPT 2000 : 1, 0, 0, 7d0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 26 -> DPM 117  : 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 500 , zero, zero, zero, zero, zero, ""},                          // source 27 -> DPM 118 RPT 500 : 1, 0, 0, 1f4
            { EVi_VX6_CPM_COND, 0, 0x80, EVi_VX6_COND_NZC1, zero, zero, zero, zero, zero, ""},     // source 28 -> CPM 11 COND NZC1 SWCCPM, : 2, 0, 80, 40000004
            { EVi_VX6_DC1 | EVi_VX6_CPM_CJMP, 0, 0, 0 , zero, zero, zero, zero, zero, "_LoopC1_1"},   // source 29 -> CPM 12 CJMP PatternRPTSendPipeline_Loop0(0) DC1,  : 106, 0, 0, 0
            { EVi_VX6_RPT, 0x20000000, EVi_VX6_SWCDPM, 1007, zero, zero, zero, zero, zero, ""},    // source 30 -> CPM 13 RPT 1007, SWCDPM, : 1, 20000000, 40, 3ef
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 30 -> DPM 119  : 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 500 , zero, zero, zero, zero, zero, ""},                          // source 31 -> DPM 120 RPT 500,  : 1, 0, 0, 1f4

            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 32 -> DPM 121  : 0, 0, 0, 0
            { EVi_VX6_RPT, 0, 0, 500 , zero, zero, zero, zero, zero, ""},                          // source 33 -> DPM 122 RPT 500,  : 1, 0, 0, 1f4
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 34 -> DPM 123  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 35 -> DPM 124  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 36 -> DPM 125  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 37 -> DPM 126  : 0, 0, 0, 0
            { 0, 0, 0, 0 , zero, zero, zero, zero, zero, ""},                                      // source 38 -> DPM 127  : 0, 0, 0, 0
            { 0, 0, EVi_VX6_SWCCPM, 0 , zero, zero, zero, zero, zero, ""},                         // source 39 -> CPM 14 SWCCPM, : 0, 0, 80, 0 
        };

};

//
// Test for translating vector data at different data ratios.
// This test makes sure that the vector data was propagated from the source pattern LV
// into the tester specific pattern LVs.
// *****************************************************************************
TEST(TranslateMicroInstructions)
{


    std::cout << "===================================================================" << std::endl;
    std::cout << " Validating compile translation for patterns " << std::endl;
    std::cout << "===================================================================" << std::endl;


    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");

    // typedefs to make my STL mess prettier
    typedef pair<string, ExpectMicroStruct*> PatternAndExpectMicros;
    typedef vector<PatternAndExpectMicros> PatternList;
    typedef pair<string, PatternList> SetupPatternListPair;
    vector<SetupPatternListPair> setups;

    PatternList dr1patterns;
    dr1patterns.push_back(make_pair(string("PatternDataRatio1Micro"), expectMicro1));
    dr1patterns.push_back(make_pair(string("PatSmallCPM"), expectMicroSmallCPM));
    dr1patterns.push_back(make_pair(string("KapPatA"), expectMicro2));
    dr1patterns.push_back(make_pair(string("DSPPat1"), expectMicro3));
    dr1patterns.push_back(make_pair(string("PatternRPTSendPipeline"), expectMicro4));
    setups.push_back(make_pair(string("DataRatio1Micro"), dr1patterns));

    PatternList dr2patterns;
    dr2patterns.push_back(make_pair(string("PatternDataRatio2Micro"), expectMicro1));
    setups.push_back(make_pair(string("DataRatio2Micro"), dr2patterns));

    for (vector<SetupPatternListPair>::iterator setupIter = setups.begin(); setupIter != setups.end(); setupIter++)
    {
        string& patternSetupName = setupIter->first;
        PatternList& patterns = setupIter->second;
        
        UnitTestSetupObjects ut(patternSetupName.c_str());
        for (vector<PatternAndExpectMicros>::iterator patternIter = patterns.begin(); patternIter != patterns.end(); patternIter++)
        {
            string& patternName = patternIter->first;
            ExpectMicroStruct *expectMicro = patternIter->second;

            EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol((patternName).c_str(), EV_TI_PATTERN);
            CHECK_ABORT_FAIL(tipat_ptr != NULL);
            UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());

	    std::cout << "------------------------------------------------" << std::endl;
	    std::cout << "Checking Pattern " << patternName << std::endl;
	    std::cout << "------------------------------------------------" << std::endl;

            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            // Iterate digital slices
            for (dsIter.Begin(); !dsIter.End(); ++dsIter)
            {
                UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(*dsIter);

                int dataRatio = (*dsIter).GetDataRatio();
                // get the XS version of the pattern, if any
                UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, dataRatio);
                UTLInstrPatVarSupport cpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, cpatType);
                XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV(cpat_translv.GetID());

                UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, dataRatio);
                UTLInstrPatVarSupport dpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, dpatType);
                XS_PatternLV *dpatlv = XS_PatternLVManager::Instance()->GetPatternLV(dpat_translv.GetID());

                UTLPatternType kpatType(UTL_KAP_PAT, digital_typeid, dataRatio);
                UTLInstrPatVarSupport kpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, kpatType);
                XS_PatternLV *kpatlv = XS_PatternLVManager::Instance()->GetPatternLV(kpat_translv.GetID());
                
                if(!dpatlv) {
                    dpatlv = kpatlv;
                }

                int numSourceVec = srcPatSupport.GetPatternSize();

                int numCpmVec = cpatlv ? cpatlv->GetPatternSize() : -1;
                numCpmVec /= dataRatio;

                int numDpmVec = dpatlv ? dpatlv->GetPatternSize() : -1;
                numDpmVec /= dataRatio;

                if(cpatlv && expectMicro == expectMicro1) {
                    // Keep Alive Label location should be on the CPM vector right after the last CPM vector of the calling pattern
                    CHECK(cpatlv->GetTSLabelLocation(patternName + "__KAP") == (numCpmVec - 1));
                }

                for (int sourceIndex = 0, cpmIndex = 0, dpmIndex = 0, expectedInstIndex = 0;
                     sourceIndex < numSourceVec && (cpmIndex < numCpmVec || dpmIndex < numDpmVec);
                     )
                {
                    int source_vector = -1, source_end_vector = -1;
                    if (cpmIndex < numCpmVec)
                        cpatlv->GetGenericOrigAddress(cpmIndex, source_vector, source_end_vector);
                    if (source_vector == sourceIndex)
                    {
                        XSPatternMicroInstrData* microInst = (XSPatternMicroInstrData*)(cpatlv ? cpatlv->GetMicroInst(cpmIndex*dataRatio) : NULL);
#if TRANSLATE_TEST_DEBUG
                        if (microInst)
                        {
                            cout << " source " << source_vector << " -> CPM " << cpmIndex;
                            cout  << hex << " " << microInst->GetInstStr() << " : 0x" << microInst->GetInstr() << ", 0x" << microInst->GetType3Instrs() 
                                  << ", 0x" << microInst->GetType4Instrs() << ", 0x" << microInst->GetValue() << dec;
                        }
                        cout << endl;
#else
                        //check if microInst is the same as expected
                        XSPatternMicroInstrData expectInst;
                        expectInst.SetInstr(expectMicro[expectedInstIndex].instr);
                        expectInst.SetType3Instrs(expectMicro[expectedInstIndex].type3Instrs);
                        expectInst.SetType4Instrs(expectMicro[expectedInstIndex].type4Instrs);
                        expectInst.SetTrigUsed(expectMicro[expectedInstIndex].trigused);
                        expectInst.SetInitUsed(expectMicro[expectedInstIndex].initused);
                        expectInst.SetStartUsed(expectMicro[expectedInstIndex].startused);
                        expectInst.SetNextUsed(expectMicro[expectedInstIndex].nextused);
                        expectInst.SetHoldUsed(expectMicro[expectedInstIndex].holdused);
                        expectInst.SetValue(expectMicro[expectedInstIndex].value);
                        string label = expectMicro[expectedInstIndex].labelName;
                        if (!label.empty() && label[0] == '_') {
                            label = patternName + label;
                        }
                        expectInst.SetLabelName(label.c_str());
                        CHECK (expectInst == *microInst);
                        if (!(expectInst == *microInst))
                        {
                            cout << "CPM Vector " << cpmIndex << ", expectIndex = " << expectedInstIndex << hex
                                 << "\n, expected = \"" 
                                 << expectInst.GetInstStr() << " : " 
                                 << expectInst.GetInstr() << ", " 
                                 << expectInst.GetType3Instrs() << ", " 
                                 << expectInst.GetType4Instrs() << ", " 
                                 << expectInst.GetValue() << "\"" << ", "
                                 << expectInst.GetTrigUsed()[0] << ", "
                                 << expectInst.GetInitUsed()[0] << ", "
                                 << expectInst.GetStartUsed()[0] << ", "
                                 << expectInst.GetNextUsed()[0] << ", "
                                 << expectInst.GetHoldUsed()[0]
                                 << "\n,   actual = \""
                                 << microInst->GetInstStr()  << " : " 
                                 << microInst->GetInstr() << ", " 
                                 << microInst->GetType3Instrs() << ", " 
                                 << microInst->GetType4Instrs() << ", " 
                                 << microInst->GetValue() << "\"" << ", " 
                                 << microInst->GetTrigUsed()[0] << ", " 
                                 << microInst->GetInitUsed()[0] << ", " 
                                 << microInst->GetStartUsed()[0] << ", " 
                                 << microInst->GetNextUsed()[0] << ", " 
                                 << microInst->GetHoldUsed()[0] << dec << endl;
                        }
#endif
                        // advance to next one
                        cpmIndex++;;
                        expectedInstIndex++;
                        continue;
                    }
                    if (dpmIndex < numDpmVec)
                        dpatlv->GetGenericOrigAddress(dpmIndex, source_vector, source_end_vector);
                    if (source_vector == sourceIndex)
                    {
                        XSPatternMicroInstrData* microInst = (XSPatternMicroInstrData*)(dpatlv ? dpatlv->GetMicroInst(dpmIndex*dataRatio) : NULL);
#if TRANSLATE_TEST_DEBUG
                        if (microInst)
                        {                       
                            cout << " source " << source_vector << " -> DPM " << dpmIndex;
                            cout  << hex << " " << microInst->GetInstStr() << " : 0x" << microInst->GetInstr() << ", 0x" << microInst->GetType3Instrs() 
                                  << ", 0x" << microInst->GetType4Instrs() << ", 0x" << microInst->GetValue() << dec;
                        }
                        cout << endl;
#else
                        //check if microInst is the same as expected
                        XSPatternMicroInstrData expectInst;
                        expectInst.SetInstr(expectMicro[expectedInstIndex].instr);
                        expectInst.SetType3Instrs(expectMicro[expectedInstIndex].type3Instrs);
                        expectInst.SetType4Instrs(expectMicro[expectedInstIndex].type4Instrs);
                        expectInst.SetValue(expectMicro[expectedInstIndex].value);
                        string label = expectMicro[expectedInstIndex].labelName;
                        if (!label.empty() && label != ".")
                            label = patternName + label;
                        expectInst.SetLabelName(label.c_str());
                        CHECK (expectInst == *microInst);
                        if (!(expectInst == *microInst))
                        {
                            cout << "DPM Vector " << dpmIndex << ", expectIndex = " << expectedInstIndex << hex
                                 << "\n, expected = \"" 
                                 << expectInst.GetInstStr() << " : " 
                                 << expectInst.GetInstr() << ", " 
                                 << expectInst.GetType3Instrs() << ", " 
                                 << expectInst.GetType4Instrs() << ", " 
                                 << expectInst.GetValue() << "\"" << ", "
                                 << expectInst.GetTrigUsed()[0] << ", "
                                 << expectInst.GetInitUsed()[0] << ", "
                                 << expectInst.GetStartUsed()[0] << ", "
                                 << expectInst.GetNextUsed()[0] << ", "
                                 << expectInst.GetHoldUsed()[0]
                                 << "\n,   actual = \""
                                 << microInst->GetInstStr()  << " : " 
                                 << microInst->GetInstr() << ", " 
                                 << microInst->GetType3Instrs() << ", " 
                                 << microInst->GetType4Instrs() << ", " 
                                 << microInst->GetValue() << "\"" << ", " 
                                 << microInst->GetTrigUsed()[0] << ", " 
                                 << microInst->GetInitUsed()[0] << ", " 
                                 << microInst->GetStartUsed()[0] << ", " 
                                 << microInst->GetNextUsed()[0] << ", " 
                                 << microInst->GetHoldUsed()[0] << dec << endl;
                        }
#endif
                        // advance to next one
                        dpmIndex++;
                        expectedInstIndex++;
                        continue;
                    }
                    sourceIndex++;
                }
            }
        }
    }
}
// #endif

struct lvsizes {
    const char *PatName;
    int CPMSize;
    int DPMSize;
};

static const struct lvsizes &FindLVSizes(const std::string &name, const struct lvsizes *sizes, int nrecs)
{
    for (int ii = 0; ii < nrecs; ii++)
        if (name == sizes[ii].PatName)
            return sizes[ii];
    static struct lvsizes lvNIL = { "", 0, 0 };
    return lvNIL;
}

static void SubString(UTL::StringS &vec, char from, char to)
{
    int len = (int)vec.Length();
    for (int ii = 0; ii < len; ii++)
        if (vec[ii] == from)
            vec[ii] = to;
}

static void ChangeVec(UTL::StringS &vec, const char *from, const char *to)
{
    if ((from != NULL) && (to != NULL)) {
        int lf = strlen(from);
        int lt = strlen(to);
        if (lf != lt)
            fprintf(stdout, "ChangeVec(%s, %s) - not equal lengths (%d, %d)\n", from, to, lf, lt);
        else {
            for (int ii = 0; ii < lf; ii++)
                SubString(vec, from[ii], to[ii]);
        }
    }
}

struct lvlabels {
    const char *PatName;
    int Locs[4];
    const char *Labs[4];
};

static const struct lvlabels &FindLVLabels(const std::string &name, const struct lvlabels *labels, int nrecs)
{
    for (int ii = 0; ii < nrecs; ii++)
        if (name == labels[ii].PatName)
            return labels[ii];
    static struct lvlabels lvNILLab = { "", { -1, -1 }, { NULL, NULL } };
    return lvNILLab;
}

struct lvmicros {
    const char *PatName;
    int Locs[8];
    const char *Micros[8];
};

static const struct lvmicros &FindLVMicros(const std::string &name, const struct lvmicros *micros, int nrecs)
{
    for (int ii = 0; ii < nrecs; ii++)
        if (name == micros[ii].PatName)
            return micros[ii];
    static struct lvmicros lvNILMicro = { "", { -1, -1 }, { NULL, NULL } };
    return lvNILMicro;
}

struct lvvectors {
    const char *PatName;
    int Locs[8];
    const char *Vecs[8];
};

static const struct lvvectors &FindLVVectors(const std::string &name, const struct lvvectors *vectors, int nrecs)
{
    for (int ii = 0; ii < nrecs; ii++)
        if (name == vectors[ii].PatName)
            return vectors[ii];
    static struct lvvectors lvNILVector = { "", { -1, -1 }, { NULL, NULL } };
    return lvNILVector;
}

TEST(TestIncremental)
{
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    unsigned int vector_block_size = UTLPatternSupport::GetVectorBlockSize();
    static struct lvsizes OrigSizes[] = {
        { "PatternDataRatio1CPM", 	160,	0 },
        { "PatternDataRatio1DPM", 	0,	11000 },
        { "PatternDataRatio1CPMDPM", 	67,	94 },
        { "PatternDataRatio2CPM", 	160,	0 },
        { "PatternDataRatio2DPM", 	0,	22400 },
        { "PatternDataRatio2CPMDPM", 	134,	28 }
    };
    const int OrigSizesSize = sizeof(OrigSizes)/sizeof(OrigSizes[0]);
    static struct lvsizes LabelSizes[] = {
        { "PatternDataRatio1CPM", 	131,	30 },
        { "PatternDataRatio1DPM", 	4,	10998 },
        { "PatternDataRatio1CPMDPM", 	0,	160 },
        { "PatternDataRatio2CPM", 	160,	0 },
        { "PatternDataRatio2DPM", 	8,	22396 },
        { "PatternDataRatio2CPMDPM", 	0,	160 }
    };
    const int LabelSizesSize = sizeof(LabelSizes)/sizeof(LabelSizes[0]);
    static struct lvsizes MicroSizes[] = {
        { "PatternDataRatio1CPM", 	160,	0 },
        { "PatternDataRatio1DPM", 	79,	10924 },
        { "PatternDataRatio1CPMDPM", 	160,	0 },
        { "PatternDataRatio2CPM", 	160,	0 },
        { "PatternDataRatio2DPM", 	150,	22256 },
        { "PatternDataRatio2CPMDPM", 	160,	0 }
    };
    const int MicroSizesSize = sizeof(MicroSizes)/sizeof(MicroSizes[0]);
    static struct lvsizes VectorSizes[] = {
        { "PatternDataRatio1CPM", 	162,	0 },
        { "PatternDataRatio1DPM", 	0,	11002 },
        { "PatternDataRatio1CPMDPM", 	68,	95 },
        { "PatternDataRatio2CPM", 	164,	0 },
        { "PatternDataRatio2DPM", 	0,	22404 },
        { "PatternDataRatio2CPMDPM", 	136,	30 }
    };
    const int VectorSizesSize = sizeof(VectorSizes)/sizeof(VectorSizes[0]);
    struct {
        struct lvsizes *LVSize;
        int Size;
    } Sizes[] = { 
        { OrigSizes, OrigSizesSize }, 
        { OrigSizes, OrigSizesSize }, 
        { LabelSizes, LabelSizesSize }, 
        { OrigSizes, OrigSizesSize }, 
        { MicroSizes, MicroSizesSize }, 
        { OrigSizes, OrigSizesSize },
        { VectorSizes, VectorSizesSize }, 
        { OrigSizes, OrigSizesSize } 
    };
    static struct lvlabels OrigLabels[] = {
        { "PatternDataRatio1CPM", 	{ 96, 128, -1 },	{ "Label4", "Label5" } },
        { "PatternDataRatio1DPM", 	{ 0, -1 },		{ "", NULL } },
        { "PatternDataRatio1CPMDPM", 	{ 0, -1 },		{ "Label1", NULL } },
        { "PatternDataRatio2CPM", 	{ 48, 64, -1 }, 	{ "Label4", "Label5" } },
        { "PatternDataRatio2DPM", 	{ 0, -1 },		{ "", NULL } },
        { "PatternDataRatio2CPMDPM", 	{ 0, -1 },		{ "Label1", NULL } }
    };
    static struct lvlabels IncLabels[] = {
        { "PatternDataRatio1CPM", 	{ 96, 128, -1 },	{ "", "" } },
        { "PatternDataRatio1DPM", 	{ 0, -1 },		{ "Label1", NULL } },
        { "PatternDataRatio1CPMDPM", 	{ 0, -1 },		{ "", NULL } },
        { "PatternDataRatio2CPM", 	{ 48, 64, -1 },		{ "", "" } },
        { "PatternDataRatio2DPM", 	{ 0, -1 },		{ "Label1", NULL } },
        { "PatternDataRatio2CPMDPM", 	{ 0, -1 },		{ "", NULL } }
    };
    static struct lvmicros OrigMicros[] = {
        { "PatternDataRatio1CPM",	{ 87, 80, -1 },		{ "", "" } },
        { "PatternDataRatio1DPM",	{ 167, 160, -1 },	{ "", "" } },
        { "PatternDataRatio1CPMDPM",	{ 111, 56, -1 },	{ "", "" } },
        { "PatternDataRatio2CPM",	{ 43, 40, -1 },		{ "", "" } },
        { "PatternDataRatio2DPM",	{ 83, 80, -1 },		{ "", "" } },
        { "PatternDataRatio2CPMDPM",	{ 55, 28, -1 },		{ "", "" } },
    };
    static struct lvmicros IncMicros[] = {
        { "PatternDataRatio1CPM",	{ 80, 87, -1 },		{ "LOOPA 10", "ENDLOOPA" } },
        { "PatternDataRatio1DPM",	{ 160, 167, -1 },	{ "LOOPA 10", "ENDLOOPA" } },
        { "PatternDataRatio1CPMDPM",	{ 56, 111, -1 },	{ "LOOPA 10", "ENDLOOPA" } },
        { "PatternDataRatio2CPM",	{ 40, 43, -1 },		{ "LOOPA 10", "ENDLOOPA" } },
        { "PatternDataRatio2DPM",	{ 80, 83, -1 },		{ "LOOPA 10", "ENDLOOPA" } },
        { "PatternDataRatio2CPMDPM",	{ 28, 55, -1 },		{ "LOOPA 10", "ENDLOOPA" } },
    };
    static struct lvvectors OrigVectors[] = {
        { "PatternDataRatio1CPM",	{ 160, 100, -1 },	{ NULL, NULL } },
        { "PatternDataRatio1DPM",	{ 11000, 1000, -1 },	{ NULL, NULL } },
        { "PatternDataRatio1CPMDPM",	{ 160, 0, -1 },		{ NULL, NULL } },
        { "PatternDataRatio2CPM",	{ 80, 50, -1 },		{ NULL, NULL } },
        { "PatternDataRatio2DPM",	{ 5500, 1000, -1 },	{ NULL, NULL } },
        { "PatternDataRatio2CPMDPM",	{ 80, 0, -1 },		{ NULL, NULL } },
    };
    static struct lvvectors IncVectors[] = {
        { "PatternDataRatio1CPM",	{ 100, 160, -1 },	{ "000000000000 LLLLLLLLLLLL 000000000000 LLLLLLLLLLLL 000000LLLLLL CCCC", 
                                                                  "000000000000 LLLLLLLLLLLL 000000000000 LLLLLLLLLLLL 000000LLLLLL CCCC" } },
        { "PatternDataRatio1DPM",	{ 1000, 11000, -1 },	{ "000000000000 LLLLLLLLLLLL 000000000000 LLLLLLLLLLLL 000000LLLLLL CCCC", 
                                                                  "000000000000 LLLLLLLLLLLL 000000000000 LLLLLLLLLLLL 000000LLLLLL CCCC" } },
        { "PatternDataRatio1CPMDPM",	{ 0, 160, -1 },		{ "000000000000 LLLLLLLLLLLL 000000000000 LLLLLLLLLLLL 000000LLLLLL CCCC", 
                                                                  "000000000000 LLLLLLLLLLLL 000000000000 LLLLLLLLLLLL 000000LLLLLL CCCC" } },
        { "PatternDataRatio2CPM",	{ 50, 80, -1 },		{ "000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000LLLLLLLLLLLL CCCCCCCC", 
                                                                  "000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000LLLLLLLLLLLL CCCCCCCC" } },
        { "PatternDataRatio2DPM",	{ 1000, 5500, -1 },	{ "000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000LLLLLLLLLLLL CCCCCCCC", 
                                                                  "000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000LLLLLLLLLLLL CCCCCCCC" } },
        { "PatternDataRatio2CPMDPM",	{ 0, 80, -1 },		{ "000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000LLLLLLLLLLLL CCCCCCCC", 
                                                                  "000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000000000000000 LLLLLLLLLLLLLLLLLLLLLLLL 000000000000LLLLLLLLLLLL CCCCCCCC" } },
    };

    // typedefs to make my STL mess prettier
    typedef vector<string> PatternList;
    typedef pair<string, PatternList> SetupPatternListPair;
    vector<SetupPatternListPair> setups;

    PatternList dr1patternsCpm, dr1patternsDpm, dr1patternsCpmDpm;
    dr1patternsCpm.push_back("PatternDataRatio1CPM");
    setups.push_back(make_pair(string("SetupDataRatio1CPM"), dr1patternsCpm));

    dr1patternsDpm.push_back("PatternDataRatio1DPM");
    setups.push_back(make_pair(string("SetupDataRatio1DPM"), dr1patternsDpm));

    dr1patternsCpmDpm.push_back("PatternDataRatio1CPMDPM");
    setups.push_back(make_pair(string("SetupDataRatio1CPMDPM"), dr1patternsCpmDpm));

    PatternList dr2patternsCpm, dr2patternsDpm, dr2patternsCpmDpm;
    dr2patternsCpm.push_back("PatternDataRatio2CPM");
    setups.push_back(make_pair(string("SetupDataRatio2CPM"), dr2patternsCpm));

    dr2patternsDpm.push_back("PatternDataRatio2DPM");
    setups.push_back(make_pair(string("SetupDataRatio2DPM"), dr2patternsDpm));

    dr2patternsCpmDpm.push_back("PatternDataRatio2CPMDPM");
    setups.push_back(make_pair(string("SetupDataRatio2CPMDPM"), dr2patternsCpmDpm));

    for (vector<SetupPatternListPair>::iterator setupIter = setups.begin(); setupIter != setups.end(); setupIter++)
    {
        string& patternSetupName = setupIter->first;
        PatternList& patterns = setupIter->second;

        UnitTestSetupObjects ut(patternSetupName.c_str());
        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(patternSetupName.c_str());
        for (vector<string>::iterator patternIter = patterns.begin(); patternIter != patterns.end(); patternIter++)
        {
            EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol((*patternIter).c_str(), EV_TI_PATTERN);
            CHECK_ABORT_FAIL(tipat_ptr != NULL);
            UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
            CHECK(patSupport.Valid());
            UTLPatternNamespaceSupport ns = patSupport.GetPatternNameSpace();
            int cpgid = ns.GetID();
            UTL::Pattern utl_pat((*patternIter).c_str());
            CHECK(utl_pat.Valid());

            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            // Iterate digital slices
            for (dsIter.Begin(); !dsIter.End(); ++dsIter)
            {
                int dataRatio = (*dsIter).GetDataRatio();
                // get the XS version of the pattern, if any
                UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, dataRatio);
                UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, dataRatio);

                UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);
                int nsrc_vecs = src_patlv.GetPatternSize();
                UTL::StringS1D orig_vecs(nsrc_vecs);
                static int step2pass[] = { 0, 1, 2, 3, 4, 5, 6, 7, 4, 5, 2, 3, 0, 1, 6, 7 };
                for (int step = 0; step < sizeof(step2pass)/sizeof(step2pass[0]); step++) {
                    int pass = step2pass[step];
                    CHECK((pass >= 0) && (pass < 8));
                    if (pass < 2) {			// vector incremental, partial translation
                        int vec;
                        for (vec = 0; vec < nsrc_vecs; vec++) {
                            int delta = 3;
                            if(((vec + delta) % vector_block_size) > delta*2 && ((nsrc_vecs - vec) > delta))
                                continue; // only test at the block boundaries and at beginning/end of the pattern
                            UTL::StringS vec_str;
                            if (pass == 0) {
        			// Do incremental update to the pattern
                                vec_str = utl_pat.GetAliasData(vec);
                                orig_vecs[vec] = vec_str;
                                ChangeVec(vec_str, "LH01D", "XXD01");
                            }
                            else
                                vec_str = orig_vecs[vec];
                            CHECK(utl_pat.SetAliasData(vec, vec_str) == true);
                        }
                    }
                    else if (pass < 4) {		// Label incremental, full translation
                        PatternLV *patlv = tipat_ptr -> GetGenericPatternLV((*dsIter).GetDomainId());
                        CHECK(patlv != NULL);
                        if (patlv != NULL) {
                            const struct lvlabels &labels = FindLVLabels(*patternIter, (pass == 2) ? IncLabels : OrigLabels, (pass == 2) ? sizeof(IncLabels)/sizeof(IncLabels[0]) : sizeof(OrigLabels)/sizeof(OrigLabels[0]));
                            for (int lb = 0; lb < sizeof(labels.Locs)/sizeof(labels.Locs[0]); lb++) {
                                if (labels.Locs[lb] >= 0) {
                                    std::string lab, lab2;
                                    patlv -> GetLabel(labels.Locs[lb], lab);
                                    CHECK(patlv -> SetLabel(labels.Locs[lb], labels.Labs[lb]));
                                    patlv -> GetLabel(labels.Locs[lb], lab2);
// fprintf(stdout, "    %s:%d, Changing label at vec %3d from %s to %s (%s)\n", labels.PatName, lb, labels.Locs[lb], lab.c_str(), labels.Labs[lb], lab2.c_str());
                                }
                                else
                                    break;		// terminate of first -1 location
                            }
                        }
                    }
                    else if (pass < 6) {		// Microinstruction incremental, full translation
                        PatternLV *patlv = tipat_ptr -> GetGenericPatternLV((*dsIter).GetDomainId());
                        CHECK(patlv != NULL);
                        if (patlv != NULL) {
                            const struct lvmicros &micros = FindLVMicros(*patternIter, (pass == 4) ? IncMicros : OrigMicros, (pass == 4) ? sizeof(IncMicros)/sizeof(IncMicros[0]) : sizeof(OrigMicros)/sizeof(OrigMicros[0]));
                            for (int mc = 0; mc < sizeof(micros.Locs)/sizeof(micros.Locs[0]); mc++) {
                                if (micros.Locs[mc] >= 0) {
                                    std::string micro, micro2;
                                    patlv -> GetMicroInstruction(micros.Locs[mc], micro);
                                    CHECK(patlv -> SetMicroInstruction(micros.Locs[mc], micros.Micros[mc]));
                                    patlv -> GetMicroInstruction(micros.Locs[mc], micro2);
// fprintf(stdout, "    %s:%d, Changing micro instruction at vec %3d from %s to %s (%s)\n", micros.PatName, mc, micros.Locs[mc], micro.c_str(), micros.Micros[mc], micro2.c_str());
                                }
                                else
                                    break;		// terminate of first -1 location
                            }
                        }
                    }
                    else if (pass < 8) {		// Add / Delete vector, full translation
                        PatternLV *patlv = tipat_ptr -> GetGenericPatternLV((*dsIter).GetDomainId());
                        CHECK(patlv != NULL);
                        if (patlv != NULL) {
                            const struct lvvectors &vectors = FindLVVectors(*patternIter, (pass == 6) ? IncVectors : OrigVectors, (pass == 6) ? sizeof(IncVectors)/sizeof(IncVectors[0]) : sizeof(OrigVectors)/sizeof(OrigVectors[0]));
                            for (int vec = 0; vec < sizeof(vectors.Locs)/sizeof(vectors.Locs[0]); vec++) {
                                if (vectors.Locs[vec] >= 0) {
                                    if (vectors.Vecs[vec] != NULL) {
                                        CHECK(patlv -> InsertVector(vectors.Locs[vec]) == 0);
                                        CHECK(patlv -> SetVectorAliases(vectors.Locs[vec], vectors.Vecs[vec]));
// fprintf(stdout, "    %s:%d, Inserting vector at vec %3d: %s\n", vectors.PatName, vec, vectors.Locs[vec], vectors.Vecs[vec]);
                                    }
                                    else {
                                        CHECK(patlv -> DeleteVector(vectors.Locs[vec]) == 0);
// fprintf(stdout, "    %s:%d, Deleting vector at vec %3d\n", vectors.PatName, vec, vectors.Locs[vec]);
                                    }
                                }
                                else
                                    break;		// terminate of first -1 location
                            }
                        }
                    }
                    PWTResolver::Instance() -> Execute();

                    UTLInstrPatVarSupport cpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, cpatType);
                    XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV(cpat_translv.GetID());
                    UTLInstrPatVarSupport dpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, dpatType);
                    XS_PatternLV *dpatlv = XS_PatternLVManager::Instance()->GetPatternLV(dpat_translv.GetID());
                    XS_PatternLV *dest_patlv = (cpatlv != NULL) ? cpatlv : dpatlv;
                    CHECK_ABORT_FAIL(dest_patlv != NULL);
// fprintf(stdout, "%24s: pass %d, captlv 0x%08X (%d), dpatlv 0x%08X (%d), dest_patlv 0x%08X (%s)\n", (*patternIter).c_str(), pass, cpatlv, (cpatlv != NULL) ? cpatlv -> GetPatternSize() : 0, dpatlv, (dpatlv != NULL) ? dpatlv -> GetPatternSize() : 0, dest_patlv, (dest_patlv == dpatlv) ? "DPM" : "CPM");
			// Verify that incremental edit did not change pattern split framework
                    const struct lvsizes &patlv_size = FindLVSizes(*patternIter, Sizes[pass].LVSize, Sizes[pass].Size);
                    if (patlv_size.CPMSize > 0) {
                        CHECK(cpatlv != NULL);
                        if (cpatlv != NULL)
                            CHECK_EQUAL(patlv_size.CPMSize, cpatlv -> GetPatternSize());
                    }
                    else
                        CHECK(cpatlv == NULL);
                    if (patlv_size.DPMSize > 0) {
                        CHECK(dpatlv != NULL);
                        if (dpatlv != NULL)
                            CHECK_EQUAL(patlv_size.DPMSize, dpatlv -> GetPatternSize());
                    }
                    else
                        CHECK(dpatlv == NULL);
    
                    // vector_data_index is in terms of the vector data cellids in the patLV (source vectors * data ratio)
                    int numVec =  dest_patlv->GetPatternSize();
    
                    vector<int> buff(vector_block_size, 0);
                    int blockNum = -1;
    
			// validate that source and destination are in sync
                    for (int vector_data_index = 0; vector_data_index < numVec; vector_data_index++)
                    {
                        int delta = 3;
                        if(((vector_data_index + delta) % vector_block_size) > delta*2 && ((numVec - vector_data_index) > delta))
                            continue; // only test at the block boundaries and at beginning/end of the pattern

                        int real_src_vec = vector_data_index / dataRatio, dummy;
                        if (cpatlv != NULL)  {
                            cpatlv->GetGenericOrigAddress(vector_data_index / dataRatio, real_src_vec, dummy);
// fprintf(stdout, "vector_data_index %d, real_src_vec %d\n", vector_data_index, real_src_vec);
                        }
                        int source_vector = real_src_vec; // vector index in terms of user vectors
                        int data_ratio_index = vector_data_index % dataRatio; // the offset of this vector data within the source vector
                        int data_ratio_src_vec = (source_vector * dataRatio) + data_ratio_index;
                        // convert the source vector to its destination in the dest patlv
                        // this is identical in cpm and dpm, so it doesn't matter which one we use
                        int dest_vector = -1, dest_vector_end = -1;
                        int destLV = dest_patlv->GetGenericDestAddress(source_vector, dest_vector, dest_vector_end);
    
                        // GetGenericDestAddress returns the address in terms of user vectors (does not take DataRatio into account).
                        // the dest_vector_data_index can points to cpm or dpm, depending on which memory this vector is in
                        int dest_vector_data_index = dest_vector * dataRatio + data_ratio_index;
    
                        // destLV tells us whether the vector lives in CPM or DPM
                        dest_patlv = (destLV == XS_CPM_PAT) ? cpatlv : dpatlv;
                        CHECK_ABORT_FAIL(dest_patlv != NULL);
    
                        XSPatWS::XS_PatternWorkSpace *workspace = dest_patlv->GetWSPtr();
                        CHECK_ABORT_FAIL(workspace != NULL);
    
                        int offset = -1;
                        XSPatWS::XSBlockData *blockData = workspace->GetBlockData(dest_vector_data_index, offset);
                        CHECK_ABORT_FAIL(blockData != NULL);
    
                        // check vector data
                        PinML patternPins = patSupport.GetPins(*dsIter);
                        for (PinMLIter patternPinsIter = patternPins.Begin(); !patternPinsIter.End(); ++patternPinsIter)
                        {
                            int pin_pgid = UTL_GetPgidFromPinM(*patternPinsIter);
              
                            std::vector<int> LtoGCellids = src_patlv.GetLCellIdToCellIdLookup(pin_pgid);
                            // get cellids from the source pattern, GetGenericPinBlock works off of user vectors
                            int block_start_vec = 0, src_block_size = 0;
                            vector<int16> src_cellids = dest_patlv->GetGenericPinBlock(data_ratio_src_vec, pin_pgid, block_start_vec, src_block_size);
                            CHECK_ABORT_FAIL(src_cellids.size() != 0);
                            int vector_data_block_offset = data_ratio_src_vec - block_start_vec; 
                            int16_t src_cellid = src_cellids[vector_data_block_offset];
    
                            // get cellids from the workspace
                            int16 dest_cellId = blockData->GetCellId(offset, pin_pgid);
    
// if (pin_pgid == 0) fprintf(stdout, "pgid %3d, vec %5d, user_vec %5d, src cellid %d (%c), dest cellid %d (%c), %d\n", pin_pgid, vector_data_index, source_vector, src_cellid, EVP_GCellID(src_cellid, cpgid).GetAlias(pin_pgid), LtoGCellids[dest_cellId], EVP_GCellID(LtoGCellids[dest_cellId], cpgid).GetAlias(pin_pgid), dest_cellId);
                            CHECK_EQUAL(src_cellid, LtoGCellids[dest_cellId]);
                            if (src_cellid != LtoGCellids[dest_cellId])
                            {
                                cout << " Pattern " << *patternIter << " vector=" << dest_vector_data_index << " pin=" << pin_pgid 
                                     << " dataRatio = " << dataRatio << " cpm=" << ((destLV == XS_CPM_PAT) ? "true" : "false") 
                                     << endl; 
                            }
                        }
    
                        // check vector WFRef
                    if(vector_data_index/vector_block_size != blockNum) {
                            blockNum = vector_data_index/vector_block_size;
                            dest_patlv->GetWFRefBlockData(blockNum, &(buff.front()), vector_block_size);
                        }
                        int src_vector_id = buff[vector_data_index - blockNum*vector_block_size];
                        int dest_vector_id = blockData->GetVectorId(offset);
                        CHECK_EQUAL(src_vector_id, dest_vector_id);
                        if(src_vector_id != dest_vector_id) {
                            std::cout << " Pattern " << *patternIter
                                      << " vector_data_index = " << vector_data_index
                                      << " src_vector_id = " << src_vector_id
                                      << " dest_vector_id = " << dest_vector_id
                                      << std::endl;
                        }
                    }
                
                    // for DPM patterns
                    if(dpatlv && ((patternIter->compare("PatternDataRatio1DPM") == 0) 
                                  || (patternIter->compare("PatternDataRatio2DPM") == 0))) {
                        // check the number of vector blocks
                        CHECK_ABORT_FAIL(src_patlv.GetNumBlocks() >= 2);		// incremental add vector can change this
    
                        // check source, destination address xref
                        int numDpmVec = dpatlv->GetPatternSize() / dataRatio;
                        int source_vector = -1, source_vector_end = -1;
                        dpatlv->GetGenericOrigAddress(numDpmVec - 1, source_vector, source_vector_end);
                        int dest_vector = -1, dest_vector_end = -1;
                        dest_patlv->GetGenericDestAddress(source_vector, dest_vector, dest_vector_end);
// fprintf(stdout, "    source_vector %d, dest_vector %d, source_vector_end %d, dest_vector_end %d\n", source_vector, dest_vector, source_vector_end, dest_vector_end);
                        CHECK_ABORT_FAIL(dest_vector == (numDpmVec - 1));
                        CHECK_ABORT_FAIL(dest_vector_end == (numDpmVec - 1));
                    }
                }
            }
        }
    }

    // verify that there is only 1 wftid dependent for the PatternDataRatio1CPM pattern after all the translations are done.
    // There used to be a memory leak that caused the number of wftid dependents increase after each translation. This test
    // verifies that the memory leak is fixed.
    EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol("PatternDataRatio1CPM", EV_TI_PATTERN);
    CHECK_ABORT_FAIL(tipat != NULL);
    PatternLV *genlv = tipat-> GetGenericPatternLVI(0);
    CHECK_ABORT_FAIL(genlv != NULL);
    const EV_WFTidArray& wftids = genlv->GetWFTidArray();
    int num_dependents = wftids.GetNumDependents();
    CHECK_ABORT_FAIL(num_dependents <= 1);

}

//
// This test is mainly here to improve our gcov numbers and to make sure that the debug dump
// isn't crashing.
TEST(DebugDump)
{
    // typedefs to make my STL mess prettier
    typedef vector<string> PatternList;
    typedef pair<string, PatternList> SetupPatternListPair;
    vector<SetupPatternListPair> setups;

    PatternList dr1patterns;
    dr1patterns.push_back(string("PatternDataRatio1Micro"));
    dr1patterns.push_back(string("KapPatA"));
    dr1patterns.push_back(string("DSPPat1"));
    setups.push_back(make_pair(string("DataRatio1Micro"), dr1patterns));

    PatternList dr2patterns;
    dr2patterns.push_back(string("PatternDataRatio2Micro"));
    setups.push_back(make_pair(string("DataRatio2Micro"), dr2patterns));

    for (vector<SetupPatternListPair>::iterator setupIter = setups.begin(); setupIter != setups.end(); setupIter++)
    {
        string& patternSetupName = setupIter->first;
        PatternList& patterns = setupIter->second;

        UnitTestSetupObjects ut(patternSetupName.c_str());
        CHECK_ABORT_FAIL (ut.Valid());
        for (vector<string>::iterator patternIter = patterns.begin(); patternIter != patterns.end(); patternIter++)
        {
            string& patternName = *patternIter;

            ostringstream dumpFileName;
            dumpFileName << patternName << "DebugDump.dump";
            FILE *fp = fopen(dumpFileName.str().c_str(), "w");
            CHECK_ABORT_FAIL (fp);
            
            XS_Pattern* pat = XS_PatternManager::Instance()->GetPattern(patternName);
            if (pat)
                pat->DebugDump (fp, 0);

            // Actually verifying the output of the debug dump probably requires more effort to maintain than is useful
            //    ostringstream compareCommand;
            //    compareCommand << "diff -q " << dumpFileName << " " << dumpFileName << ".gold";
            //    CHECK_EQUAL (0, system(compareCommand.str().c_str()));
        }
    }
}



bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    UTL_GateModelDriverCalls(false);
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    return true;
}

bool CheckPatternCksum ()
{
    std::cout << "---------------------------------------------" << std::endl;
    std::cout << " Start of Pattern CKSUM test " << std::endl;
    std::cout << "---------------------------------------------" << std::endl;
    char buff[256];

    system( "rm -rf Patterns.cksum.txt");
    system( "rm -rf Patterns.cksum.sorted.gold");
    sprintf(buff, "cksum UPF/*.upf | sort > Patterns.cksum.txt");
    if (system(buff) != 0 ) {
        std::cout << "Error generating cksum file: Patterns.cksum.txt" << std::endl;
        return false;
    }

    struct utsname buf;
    uname(&buf);
    double rel = atof(buf.release);

    std::ostringstream strm;
    strm << "cat Patterns.cksum_" << (rel > 2.6 ? "c7.gold" : "c6.gold")
         <<  " | sort >Patterns.cksum.sorted.gold";

    // sort the gold file so the contents are the same order as the Patterns.cksum.txt file
    if (system(strm.str().c_str()) != 0) {
        std::cout << "Error generating sorted cksum file: Patterns.cksum.sorted.gold" << std::endl;
        return false;
    }
    
    sprintf(buff, "diff -q Patterns.cksum.sorted.gold Patterns.cksum.txt");
    if (system(buff) != 0 ) {
        std::cout << "Error comparing cksum file: Patterns.cksum.txt with Patterns.cksum.sorted.gold" << std::endl;
        return false;
    }

    return true;
}


bool PresetupPattern()
{
    // force pattern compile for .uno pattern files
    system("rm -f UPF/PatSmallCPMTransErr.upf");
    system("rm -f UPF/PatSmallCPMNestedLoopErr.upf");

    system ("touch DSPPat1.uno");
    system ("touch DSPPatError.uno");
    system ("touch GenericPatErrors.uno");
    system ("touch KapPatA.uno");
    system ("touch MissingPatTypeError.uno");
    system ("touch MSDFormats.uno");
    system ("touch PatHeaderOrderError.uno");
    system ("touch PatInvalidDataRatioError.uno");
    system ("touch PatKapInvalidAliasError.uno");
    system ("touch PatKapLabelError.uno");
    system ("touch PatKapMicroInstError.uno");
    system ("touch PatKapNumVectorError.uno");
    system ("touch PatSmallCPM.uno");
    system ("touch PatternAllInst.uno");
    system ("touch PatternDataRatio12CPMDPM.uno");
    system ("touch PatternDataRatio12CPM.uno");
    system ("touch PatternDataRatio12DPM.uno");
    system ("touch PatternDataRatio1CPMDPM.uno");
    system ("touch PatternDataRatio1CPM.uno");
    system ("touch PatternDataRatio1DPM.uno");
    system ("touch PatternDataRatio1Micro.uno");
    system ("touch PatternDataRatio2CPMDPM.uno");
    system ("touch PatternDataRatio2CPM.uno");
    system ("touch PatternDataRatio2DPM.uno");
    system ("touch PatternDataRatio2Micro.uno");
    system ("touch PatternXSErrors2.uno");
    system ("touch PatternXSErrors.uno");
    system ("touch ScanPattern0.uno");
    system ("touch ScanPattern1.uno");
    system ("touch ScanPatternErr1.uno");
    system ("touch ScanPatternErr2.uno");
    system ("touch ScanPatternErr3.uno");

    // do not attempt to compile this, this is a binary with an invalid translations
    // that creates a CPM pattern, with a DPM patternLV with 0 vectors. This pattern
    // is here to test the error message for this condition.
    system("cp PatSmallCPMTransErr.upf.orig UPF/PatSmallCPMTransErr.upf");
    system("cp PatSmallCPMNestedLoopErr.upf.orig  UPF/PatSmallCPMNestedLoopErr.upf");

    //false -> force pattern compile.
    bool status = CompilePatterns("XSTranslateTestSUT.una", NULL, NULL, false);

    if (status == true)
	status = CheckPatternCksum();
    return status;
}


// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("XSTranslateTestSUT.una", PresetupPattern, SetupForTests);
