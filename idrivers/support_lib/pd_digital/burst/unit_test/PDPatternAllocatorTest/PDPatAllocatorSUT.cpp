// PDPatAllocatorTest.cpp
//
// Unit test code for PD Pattern Memory Manager

#include "unit_test/LtxSutMacros.h"
#include "support_lib/pd_digital/burst/PD_BurstLoader.h"
#include <PatSetup.hxx>


static void DownGradeMemory()
{
    bool isSim = false; // turn off simulation mode so that the license check will be active.
    std::vector<unsigned int> segmentIds, physSizePerSegment;
    PD_MTDPatternAllocator::Instance()->LoadPDSegmentIds(segmentIds, physSizePerSegment);
    // If this is enabled the pattern allocate will fault on the physical memory not large enough
    for (std::vector<unsigned int>::iterator physSizeIter = physSizePerSegment.begin(); physSizeIter != physSizePerSegment.end(); physSizeIter++)
	*physSizeIter = 1;
}



// 
TEST(PDFillPatternMemoryTest)
{

    bool isSim = false; // turn off simulation mode so that the license check will be active.
    std::vector<unsigned int> segmentIds, physSizePerSegment;
    PD_MTDPatternAllocator::Instance()->LoadPDSegmentIds(segmentIds, physSizePerSegment);

    // set category to 10Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);


    PD_MTDPatternAllocator *pdPatAllocator = PD_MTDPatternAllocator::Instance();
    CHECK(pdPatAllocator != NULL);
    TMResultM resultM;

    {
	// inital load  96K of pattern data  
	UnitTestSetupObjects utso ("MSDSetup96K");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th96K"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

    }


    {
	// add additional load 384K of pattern data  (480K total)
	UnitTestSetupObjects utso ("MSDSetup384K");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th384K"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

    }

    {
	// add 128K of pattern data (608K total) 
	UnitTestSetupObjects utso ("MSDSetup128K");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th128K"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

        

    }


    {

	// Add 512K (total 1120K) 
	UnitTestSetupObjects utso ("MSDSetup512K");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th512K"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

    }

    {
	// add 10 MTD patterns ( 170K Seg1, 308K Seg5, 343K Seg9)
	// total memory used now ~  1290K seg1, 1428K seg5, 1463K seg9, other 6 segs 1120K
	UnitTestSetupObjects utso ("MSDSetupMtd_10");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();

	resultM =  DIGITAL.TestPattern(StringS("ThMtd10"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
        
    }

    {
	// add 4 MTD patterns (69K Seg1, 123K Seg5, 137K Seg9
	// total memory used now ~ 1359K Seg1, 1736K Seg5, 1600K Seg 9
	UnitTestSetupObjects utso ("MSDSetupMtd_4");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("ThMtd4"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);


    }


    {
	// add 512K vectors for Seg2
	// total memory used now ~ 1359K Seg1, 1632K Seg2, 1736K Seg5, 1600K Seg 9, other segs 1120K
	UnitTestSetupObjects utso ("MSDSetup512K_Seg2");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th512K_Seg2"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	
    }

    {
	// add 2M patterns for Seg4
	// total memory used now ~ 1359K Seg1, 1632K Seg2, 3120K Seg4, 1736K Seg5, 1600K Seg 9, other segs 1120K
	UnitTestSetupObjects utso ("MSDSetup2M_Seg4");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th2M_Seg4"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	
    }

    {
	// add 512K patterns for Seg6
	// total memory used now ~ 1359K Seg1, 1632K Seg2, 3120K Seg4, 1736K Seg5, 1632K Seg 6, 1600K Seg 9, other segs 1120K
	UnitTestSetupObjects utso ("MSDSetup512K_Seg6");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th512K_Seg6"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	
    }

    {

	// add 192M    pattern data to all segments, largest segment usage was 3120K adding 192K makes it use 3312K, but
        // the pattern uses all segments, and it must be allocated at the same location on all segments, thus all
        // segments now use 3312K of memory.

	UnitTestSetupObjects utso ("MSDSetup192K");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th192K"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

    }


    {
	// add additional load 512K pattern data  (3824K total)
	UnitTestSetupObjects utso ("MSDSetup512K_2");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th512K_2"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

    }

    {
	// add additional load 256K   Allocation fail (allocating 4080K, on 4000K board)
	UnitTestSetupObjects utso ("MSDSetup256K");

    }
}




//
// Downgrade the configured pattern memory so that we can test the error check
// the memory check comes before the license check.
TEST(PDPatternAllocateFail)
{
    TMResultM resultM;
    DownGradeMemory();
    UnitTestSetupObjects utso ("MSDSetupFail2");
    utso.UsePWTResolveFlow();
    resultM =  DIGITAL.TestPattern(StringS("Th2"), true, TM_PASS);
}


bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("PDPatAllocatorSUT.una", "PD");

    // Cause the pattern sizes to be updated to the specified sizes.
    setenv("Pat32K_0",  "32768", true);
    setenv("Pat32K_1",  "32768", true);
    setenv("Pat32K_2",  "32768", true);
    setenv("Pat32K_3",  "32768", true);
    setenv("Pat96K",  "98304", true);
    setenv("Pat96K_0",  "98304", true);
    setenv("Pat128K_0",  "131072", true);
    setenv("Pat128K_1",  "131072", true);
    setenv("Pat128K_2",  "131072", true);
    setenv("Pat128K_3",  "131072", true);
    setenv("Pat128K_4",  "131072", true);
    setenv("Pat128K_5",  "131072", true);
    setenv("Pat128K_6",  "131072", true);
    setenv("Pat128K_7",  "131072", true);
    setenv("Pat128K_8",  "131072", true);
    setenv("Pat128K_9",  "131072", true);
    setenv("Pat160K",  "163840", true);
    setenv("Pat192K",  "196608", true);
    setenv("Pat384K", "393216", true);
    setenv("Pat1M", "1048576", true);
    setenv("PatSeg2_512K", "524288", true);
    setenv("PatSeg4_2M", "2097152", true);
    setenv("PatSeg6_512K", "524288", true);

    return true;
}


// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PDPatAllocatorSUT.una", PresetupPattern, SetupForTests);






