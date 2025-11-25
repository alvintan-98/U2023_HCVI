////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Gary Tellgren
// Module:  XSPatternWorkSpaceTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <vector>
#include <PatternGroup.hxx>
#include "PatSetup.hxx"

using namespace std;
const int16  nn = -1;
bool running_gcov = false;

TEST(SliceIteratorTest1)
{
    EV_Cpgid cpgid;
    cpgid.Allocate ("test_pg", BASE_SHMINFO);
    EV_CURTP -> SetAdapterboardValid(1);		// This is needed by EVP_DataRatioResolvedData::ReSync
    
    int data_ratios[] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
    int num_exp_data_ratios = 1;
    int exp_data_ratio[] = {1};
    int num_pins = EV_DIM(data_ratios);

    EVP_PatternGroup* pg = cpgid.GetPatternGroup();
    if(running_gcov)
        pg->DebugDump__vtl(stdout);

    pg->ValidateDataRatios(NULL, 0, num_pins, data_ratios);
    int cpgidv = (int)cpgid;

    UTLPatternNamespaceSupport namespace_support(cpgidv);
    int num_digital_slices = namespace_support.GetNumDigitalSlices();
    CHECK_EQUAL(1, num_digital_slices);

    int num_domains = namespace_support.GetNumDomains();
    CHECK(num_domains == 1);

    int num_data_ratios = namespace_support.GetNumDataRatio(0);
    CHECK(num_data_ratios == 1);

    int data_ratio = namespace_support.GetDataRatio(0, 0);
    CHECK(data_ratio == 1);
    
    int num_iterations = 0;
    UTLDigitalSliceIter slice_it =  namespace_support.GetDigitalSliceIter();
    for (slice_it.Begin(); !slice_it.End(); slice_it++) {
	UTLDigitalSlice slice = *slice_it;
	CHECK(slice.GetDataRatio() == exp_data_ratio[num_iterations]);
	num_iterations++;
    }
    
    int expected_num_iterations = EV_DIM(exp_data_ratio);
    CHECK (num_iterations == expected_num_iterations);
}

TEST(SliceIteratorTest2)
{
    EV_Cpgid cpgid;
    cpgid.Allocate ("test_pg2", BASE_SHMINFO);
    
    int data_ratios[] = {1,1,2,2,1,1,1,1,4,4,4,1,1,1,1,1};
    int exp_data_ratio[] = {1, 2, 4};
    int num_pins = EV_DIM(data_ratios);

    EVP_PatternGroup* pg = cpgid.GetPatternGroup();
    pg->ValidateDataRatios(NULL, 0, num_pins, data_ratios);
    int cpgidv = (int)cpgid;

    UTLPatternNamespaceSupport namespace_support(cpgidv);
    int num_digital_slices = namespace_support.GetNumDigitalSlices();
    CHECK_EQUAL(3, num_digital_slices);

    int num_domains = namespace_support.GetNumDomains();
    CHECK(num_domains == 1);

    int expected_num_iterations = EV_DIM(exp_data_ratio);
    int num_data_ratios = namespace_support.GetNumDataRatio(0);
    CHECK(num_data_ratios == expected_num_iterations);

    int data_ratio = namespace_support.GetDataRatio(0, 0);
    CHECK(data_ratio == 1);
    
    int num_iterations = 0;
    UTLDigitalSliceIter slice_it =  namespace_support.GetDigitalSliceIter();
    for (slice_it.Begin(); !slice_it.End(); slice_it++) {
	UTLDigitalSlice slice = *slice_it;
	CHECK(slice.GetDataRatio() == exp_data_ratio[num_iterations]);
	num_iterations++;
    }
    
    CHECK (num_iterations == expected_num_iterations);
}
 
TEST(SliceIteratorTest3)
{
    EV_Cpgid cpgid;
    cpgid.Allocate ("test_pg3", BASE_SHMINFO);
    
    int data_ratios[] = {8,4,2,2,6,6,2,2,4,4,4,6,6,8,2,2};
    int exp_data_ratio[] = {2, 4, 6, 8};
    int num_pins = EV_DIM(data_ratios);

    EVP_PatternGroup* pg = cpgid.GetPatternGroup();
    pg->ValidateDataRatios(NULL, 0, num_pins, data_ratios);
    int cpgidv = (int)cpgid;

    UTLPatternNamespaceSupport namespace_support(cpgidv);
    int num_digital_slices = namespace_support.GetNumDigitalSlices();
    CHECK_EQUAL(4, num_digital_slices);

    int num_domains = namespace_support.GetNumDomains();
    CHECK(num_domains == 1);

    int expected_num_iterations = EV_DIM(exp_data_ratio);
    int num_data_ratios = namespace_support.GetNumDataRatio(0);
    CHECK(num_data_ratios == expected_num_iterations);

    int data_ratio = namespace_support.GetDataRatio(0, 0);
    CHECK(data_ratio == 2);
    
    int num_iterations = 0;
    UTLDigitalSliceIter slice_it =  namespace_support.GetDigitalSliceIter();
    for (slice_it.Begin(); !slice_it.End(); slice_it++) {
	UTLDigitalSlice slice = *slice_it;
	CHECK(slice.GetDataRatio() == exp_data_ratio[num_iterations]);
	num_iterations++;
    }
    
    CHECK (num_iterations == expected_num_iterations);
}
    
//
TEST(SliceIteratorTest4)
{
    EVO_PatSetup *patsetup = (EVO_PatSetup*)TR_FindSymbol("MPSA", EV_PAT_SETUP);
    CHECK_ABORT_FAIL(patsetup);
    UTL::PinML allPins("AllPins");
    EV_Cpgid cpgid = patsetup->GetCpgid();
    UTLPatternNamespaceSupport namespace_support((int)cpgid);
    
    //
    // default adapterboard has all pin assigned to D96 channels
    // Iterate over D96 HWAttr and make sure we get 1 slice.
    utl_HWAttr expectHWAttrD96 = UTL_GetInternalPinML(allPins).GetAllTypes();
    UTLDigitalSliceIter slice_it =  namespace_support.GetDigitalSliceIter();
    int numSlice = 0;
    for (slice_it.Begin(expectHWAttrD96); !slice_it.End(); slice_it++)
        numSlice++;

    CHECK_EQUAL (1, numSlice);

    //
    // This adapterboard has all pins assigned to GX channels
    SetActiveAdapterboard("GXSite2");
    // Iterate over GX HWAttr and make sure we get 1 slice.
    utl_HWAttr expectHWAttrGX = UTL_GetInternalPinML(allPins).GetAllTypes();
    slice_it =  namespace_support.GetDigitalSliceIter();
        
    numSlice = 0;
    for (slice_it.Begin(expectHWAttrGX); !slice_it.End(); slice_it++)
        numSlice++;
    CHECK_EQUAL (1, numSlice);
}

bool PresetupPattern()
{
    const char *do_gcov(getenv("DO_GCOV"));
    if(do_gcov != NULL)
        running_gcov = true;

    CompilePatterns("UTLSliceIteratorTest.una");
    return TRUE;
}

bool SetupForTests()
{
    return TRUE;
}
// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("UTLSliceIteratorTest.una", PresetupPattern, SetupForTests);

//SIMPLE_RUN_ALL();
