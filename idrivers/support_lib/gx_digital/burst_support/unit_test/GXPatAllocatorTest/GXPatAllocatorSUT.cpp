// GXPatAllocatorTest.cpp
//
// Unit test code for GX Pattern Memory Manager

#include "unit_test/LtxSutMacros.h"
#include "support_lib/gx_digital/burst_support/GX_BurstLoader.h"
#include <PatSetup.hxx>
#include "stgcore/licensing/client/Licensing.h"

bool checkNewLicense = false;
bool checkOnlySpeed = false;

namespace {

    class LicenseRestriction {
    public:
	LicenseRestriction(int num_16m_keys, int num_100M_keys)
	{
	IMPORT_UT_CONTEXT();
	
	FILE *fp = fopen("license_restrictions.xml", "w");
        if (fp != NULL) {
            fprintf(fp, "<?xml version=\"1.0\"?>\n");      
            fprintf(fp, "<root>\n");
            fprintf(fp, "	<feature name=\"GX-M16M\" count=\"%d\"/>\n", num_16m_keys);
            fprintf(fp, "	<feature name=\"GX-F100M\" count=\"%d\"/>\n", num_100M_keys);
            fprintf(fp, "</root>\n");
            fclose(fp);
	    
	    // Load the new FNE license restriction file:
	    try
                {
                    stgcore::Licensing::LoadLicenseRestrictions("./");
                }
	    catch(std::exception &e)
                {
                    std::cout << "Exception for LTXC::Licensing::LoadLicenseRestrictions() " << e.what() << std::endl;
                    CHECK(false);
                }
	    }
	}
	
	~LicenseRestriction()
	{
	    system("/bin/rm -f license_restrictions.xml");
	}
    };
	
};


static void DownGradeMemory()
{
    bool isSim = false; // turn off simulation mode so that the license check will be active.
    std::vector<unsigned int> segmentIds, physSizePerSegment;
    GX_MTDPatternAllocator::Instance()->LoadGXSegmentIds(segmentIds, physSizePerSegment);
    // If this is enabled the pattern allocate will fault on the physical memory not large enough
    for (std::vector<unsigned int>::iterator physSizeIter = physSizePerSegment.begin(); physSizeIter != physSizePerSegment.end(); physSizeIter++)
	*physSizeIter = 1;
    GX_MTDPatternAllocator::Instance()->ConfigureLicensing(isSim, segmentIds, segmentIds, physSizePerSegment);
}




// 
TEST(GXLicenceCheckPass)
{

    bool isSim = false; // turn off simulation mode so that the license check will be active.
    std::vector<unsigned int> segmentIds, physSizePerSegment;
    GX_MTDPatternAllocator::Instance()->LoadGXSegmentIds(segmentIds, physSizePerSegment);
    GX_MTDPatternAllocator::Instance()->ConfigureLicensing(isSim, segmentIds, segmentIds, physSizePerSegment);

    LicenseRestriction SetMaxLicenseKeys(24, 9); 
    if (checkOnlySpeed) return;
    // set category to 10Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);

    UnsignedS numLicenseKeys = 0;
    StringS memLicense("GX-M16M");
    int allocatorKeysRequired = 0;

    GX_MTDPatternAllocator *gxPatAllocator = GX_MTDPatternAllocator::Instance();
    CHECK(gxPatAllocator != NULL);
    TMResultM resultM;

    {
	// inital load  3M of pattern data  and validate the 32M license still passes (now using 3M, 0 16M Keys)
	UnitTestSetupObjects utso ("MSDSetup3M");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th3M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 0 (0 16M license per Segment)
	allocatorKeysRequired = GX_MTDPatternAllocator::Instance()->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 0);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 0);
    }

    {
	// add additional load 12M of pattern data  (15M total)  (9 16M Keys)
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 9);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 9);
    }

    {
	// add 4M of pattern data (19M total) and validate the 32M license still passes (now using 19M, 18 16M keys)
	UnitTestSetupObjects utso ("MSDSetup4M");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th4M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 18 (2 16M license per Segment)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 18);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 18);
        
	EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*> (TR_FindSymbol ( "MSDSetup4M", EV_PAT_SETUP));
	CHECK(patSetup != NULL);

	// remove 3M of the pattern burst rows, get the amount of memory < 16M (should require 9 keys but
	// the number of keys does not decrease, verify that 18 keys are still used after shrinking the 
	// total memory usage (total usage = 16M).
	bool status = true;
	for (int index = 3; index >=1; index--) {
	    status = patSetup->RemovePatternBurstRow(0, index, true);
	    CHECK(status == true);
        }

	for (int index = 3; index >=1; index--) {
	    status = patSetup->DeletePatternListRow(index);
	    CHECK(status == true);
        }
	
	int numBurstRows = patSetup->GetPatternBurstNumRows(0);
	CHECK(numBurstRows == 1);

	resultM =  DIGITAL.TestPattern(StringS("Th4M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	// verify number of 16M denominations is still 18 even though the actual memory usage is now < 16M
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 18);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 18);

    }

    {
	// add 3M of pattern data to get back to 19M, 18 16M Keys)
	UnitTestSetupObjects utso ("MSDSetup3M_2");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th3M_2"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 18 (two 16M license per Segment)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 18);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 18);
        
    }

}

//
// Load 16M  more vectors (total 35M) to cause the licence check to fail  (36 keys required,  4 16M keys per segment)
TEST(GXLicenceCheckFail)
{
    if (checkOnlySpeed) return;
    // set category to 10Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);

    UnsignedS numLicenseKeys = 0;
    StringS memLicense("GX-M16M");
    int allocatorKeysRequired = 0;

    GX_MTDPatternAllocator *gxPatAllocator = GX_MTDPatternAllocator::Instance();
    CHECK(gxPatAllocator != NULL);
    TMResultM resultM;

    {
	LicenseRestriction SetMaxLicenseKeys(30, 9); 

	// Add 16M (total 35M) fails at 36 keys (pattern now needs 4 keys per segment)
	UnitTestSetupObjects utso ("MSDSetup16M");
	CHECK(utso.Valid() == false);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th16M"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);

	resultM =  DIGITAL.TestPattern(StringS("Th16M"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);


	EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*> (TR_FindSymbol ( "MSDSetup16M", EV_PAT_SETUP));
	CHECK(patSetup != NULL);

	// 18 keys will be used still after the failed load
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired,18);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 18);
	
	// remove 12M of the pattern burst rows (23M total after removing)
       bool status = true;
	for (int index = 3; index >=1; index--) {
	    status = patSetup->RemovePatternBurstRow(0, index, true);
	    CHECK(status == true);
        }

	for (int index = 3; index >=1; index--) {
	    status = patSetup->DeletePatternListRow(index);
	    CHECK(status == true);
        }
	
	int numBurstRows = patSetup->GetPatternBurstNumRows(0);
	CHECK(numBurstRows == 1);


	// now try and execute the burst again, it should now pass the license check.
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th16M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 18 (2 16M license per Segment, 23M per segment)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 18);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 18);

    }

    {
	// add 10 MTD patterns (6.1M seg1, 9.8M seg4, and 12.3M seg9)  and validate the license still passes ( 18 keys)
	// total memory used now ~ 29.1M seg1, 32.8M seg5, 35.5M seg9, other 6 segs 23M, total keys requied = 10 + 6 +6)
	UnitTestSetupObjects utso ("MSDSetupMtd_10");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();

	resultM =  DIGITAL.TestPattern(StringS("ThMtd10"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);


	// verify number of 16M denominations is 18 (2 16M license per Segment)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 22);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 22);
        
    }

    {
	// add 4 MTD patterns (2.4M seg1, 3.9M seg4, and 4.9M seg9)  and validate the license still passes ( 20 keys)
	// total memory used now ~ 31.5M seg1, 35.9M seg5, 40.3M seg9, other 6 segs 23M, total keys requied = 10 + 6 +6)) 
	UnitTestSetupObjects utso ("MSDSetupMtd_4");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("ThMtd4"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 22 (seg9, other 6 segs 23M, total keys requied = 10 + 6 +6)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 22);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 22);

	EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*> (TR_FindSymbol ( "MSDSetupMtd_4", EV_PAT_SETUP));
	CHECK(patSetup != NULL);
	

    }


    {
	// add 16M vectors for Seg2, this should add 2 extra key  for a total of 24 keys
	// total memory used now ~ 31.5M seg1, 39M seg2,  35.9M seg5, 40.3M seg9)
	UnitTestSetupObjects utso ("MSDSetup16M_Seg2");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th16M_Seg2"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is now 24 (2 keys seg1, 4 keys seg2, 4 keys seg5, 4 keys seg9, 5 other segs 2 key)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 24);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 24);
	
    }

    {
	// add 64M patterns for Seg4, this should add 6 extra keys  for a total of 30 keys
	// total memory used now ~ 31.5M seg1, 36 seg2,  87M seg4, 35.9M seg5, 40.3M seg9)
	UnitTestSetupObjects utso ("MSDSetup64M_Seg4");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th64M_Seg4"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);


	// verify number of 16M denominations is now 30 (2 keys seg1, 4 keys seg2, 8 keys seg4, 4 keys seg5, 4 keys seg9, 4 other segs 2 key)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 30);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 30);
	
    }

    {
	// add 16M patterns for Seg6, this should error because we now need 32 keys
	// total memory used now ~ 31.5M seg1, 36 seg2,  87M seg4, 35.9M seg5, 39M seg6, 40.3M seg9)
	UnitTestSetupObjects utso ("MSDSetup16M_Seg6");
	CHECK(utso.Valid() == false);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th16M_Seg6"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);

	resultM =  DIGITAL.TestPattern(StringS("Th16M_Seg6"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);


	// verify number of 16M denominations is now 32 (2 keys seg1, 4 keys seg2, 8 keys seg4, 4 keys seg5, 4 keys seg6, 4 keys seg9, 3 other segs 2 key)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 30);

	// set the maximum number of keys to 32 so pattern will pass
	LicenseRestriction SetMaxLicenseKeys(32, 9); 

	resultM =  DIGITAL.TestPattern(StringS("Th16M_Seg6"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is now 32 (2 keys seg1, 4 keys seg2, 8 keys seg4, 2 keys seg5, 4 keys seg6, 4 keys seg9, 3 other segs 2 key)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 32);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 32);
	
    }

    {

	// set the maximum number of keys to 32 which will fail, needs 119M on 9 segments
	LicenseRestriction SetMaxLicenseKeys(32, 9); 

	// add 32M of pattern data to all segments 
	// total memory used now ~ 119M all 9 segments

	UnitTestSetupObjects utso ("MSDSetup32M");
	CHECK(utso.Valid() == false);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th32M"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);

	// verify number of 16M denominations is 32 (error)
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 32);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 32);
    }

    {
	LicenseRestriction SetMaxLicenseKeys(72, 9); 

	UnitTestSetupObjects utso ("MSDSetup32M");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();

        // this should pass now we have 72 16M keys
	resultM =  DIGITAL.TestPattern(StringS("Th32M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 72
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 72);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 72);
        
    }

    {
	// add additional load 6M of pattern data  (125M total)  (72 16M Keys)
	UnitTestSetupObjects utso ("MSDSetup6M");
	CHECK(utso.Valid() == true);
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 72);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th6M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 72);
    }

    {
	// add additional load 5M Allocation fail (allocating 130M, on 128M board)
	UnitTestSetupObjects utso ("MSDSetup5M");
	allocatorKeysRequired = gxPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 72);

    }
}



TEST(GXSpeedLicenseCheck)
{

    UnsignedS numLicenseKeys = 0;
    StringS speedLicense("GX-F100M");
    TMResultM resultM;

    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(1);

    {
	LicenseRestriction SetMaxLicenseKeys(72, 0); 

	// set category to 10Mhz
	spec->SetActiveCategory(0);
	
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);
	// total memory used now ~ 27M seg1, 35 seg2,  81M seg4, 32M seg5, 34M seg6, 37M seg9)

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	CHECK_EQUAL(0, numLicenseKeys);
    }

    {
	LicenseRestriction SetMaxLicenseKeys(72, 0); 

	// set category to 50Mhz
	spec->SetActiveCategory(1);
	
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);
	// total memory used now ~ 27M seg1, 35 seg2,  81M seg4, 32M seg5, 34M seg6, 37M seg9)

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	CHECK_EQUAL(0, numLicenseKeys);
    }



    {

	// set category to 50Mhz  (100MHz for DR2)
	spec->SetActiveCategory(1);
	
	UnitTestSetupObjects utso ("PatSetupDR2");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("DR2Pat"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
        // fail licence 0 100M available
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	CHECK_EQUAL(0, numLicenseKeys);
    }


    {

	// set category to 60Mhz
	spec->SetActiveCategory(2);
	
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
        // fail licence 0 100M available
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	CHECK_EQUAL(0, numLicenseKeys);
    }


    {
	// set category to 60Mhz
	spec->SetActiveCategory(2);

	UnitTestSetupObjects utso ("SecAPats");
	//	CHECK(utso.Valid() == false);  
	
	resultM =  DIGITAL.TestPattern(StringS("SecAPat"), true, TM_PASS);
	//	CHECK_EQUAL (TM_FAIL,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// failed checkout of 1 keys, 0 keys are available
	CHECK_EQUAL(0, numLicenseKeys);
    }

    {
	// set category to 60Mhz
	spec->SetActiveCategory(2);

	UnitTestSetupObjects utso ("SecBPats");
	//	CHECK(utso.Valid() == false);  
	
	resultM =  DIGITAL.TestPattern(StringS("SecBPat"), true, TM_PASS);
	//	CHECK_EQUAL (TM_FAIL,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// failed checkout of 1 keys, 0 keys are available
	CHECK_EQUAL(0, numLicenseKeys);
    }

    {
	// set category to 60Mhz
	spec->SetActiveCategory(2);

	UnitTestSetupObjects utso ("SecCPats");
	//	CHECK(utso.Valid() == false);  
	
	resultM =  DIGITAL.TestPattern(StringS("SecCPat"), true, TM_PASS);
	//	CHECK_EQUAL (TM_FAIL,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// failed checkout of 1 keys, 0 keys are available
	CHECK_EQUAL(0, numLicenseKeys);
    }



    {

	// set category to 60Mhz (120 MHz for DR2)
	spec->SetActiveCategory(2);
	
	UnitTestSetupObjects utso ("PatSetupDR2");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("DR2Pat"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
        // fail licence 0 100M available
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	CHECK_EQUAL(0, numLicenseKeys);
    }



    {
	// set category to 100Mhz
	spec->SetActiveCategory(3);
	UnitTestSetupObjects utso ("MSDSetup12M");
	//	CHECK(utso.Valid() == false);
	
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	//	CHECK_EQUAL (TM_FAIL,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
        // fail licence 0 100M available
	CHECK_EQUAL(0, numLicenseKeys);
    }

    {
	// set category to 100Mhz
	spec->SetActiveCategory(3);

	UnitTestSetupObjects utso ("SecAPats");
	//	CHECK(utso.Valid() == false);  
	
	resultM =  DIGITAL.TestPattern(StringS("SecAPat"), true, TM_PASS);
	//	CHECK_EQUAL (TM_FAIL,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// failed checkout of 1 keys, 0 keys are available
	CHECK_EQUAL(0, numLicenseKeys);
    }


    {

	// set category to 100Mhz
	spec->SetActiveCategory(3);
	
	UnitTestSetupObjects utso ("PatSetupDR2");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("DR2Pat"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
        // fail licence 0 100M available
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	CHECK_EQUAL(0, numLicenseKeys);
    }


    {

	// set category to 10Mhz
	spec->SetActiveCategory(0);
	
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// requires 0,
	CHECK_EQUAL(0, numLicenseKeys);
    }


    // test MTD patterns speed license 

    {
        // O keys available
	// set category to 10Mhz
	spec->SetActiveCategory(0);
	
	UnitTestSetupObjects utso ("MSDSetupMtd_4");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("PatMtdB0"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
        // pass licence checkout, 0 keys required
	CHECK_EQUAL(0, numLicenseKeys);
    }

    {

        // O keys available
	// set category to 100Mhz   (62.5Mhz, 100Mhz, 125Mhz)
	spec->SetActiveCategory(3);
	
	UnitTestSetupObjects utso ("MSDSetupMtd_4");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("PatMtdB0"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
        // fail license checkout requires  8 keys (seg1 1, seg 2 1, seg3 2) 4 keys
	CHECK_EQUAL(0, numLicenseKeys);
    }


    {

        // allow 4 keys to be checked out
	LicenseRestriction SetMaxLicenseKeys(72, 4); 

	// set category to 100Mhz   (62.5Mhz, 100Mhz, 125Mhz)
	spec->SetActiveCategory(3);
	
	UnitTestSetupObjects utso ("MSDSetupMtd_4");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("PatMtdB0"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
        // pass license checkout,  4 keys required (seg1 1, seg2, 1, seg3 2)
	CHECK_EQUAL(4, numLicenseKeys);
    }


    {

	// set category to 160hz   (100Mhz, 160Mhz, 200Mhz)
	spec->SetActiveCategory(4);
	
	UnitTestSetupObjects utso ("MSDSetupMtd_4");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("PatMtdB0"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
        // fail license checkout requires  (seg1 1 F100, seg 2 2 F100, seg3 2 F100) 5 keys 
	CHECK_EQUAL(4, numLicenseKeys);
    }

    {

        // The CCTeset segments are all running at 160MHz and therefore require a total of 6 100Mhz keys
        // Currently there are only 4 F100M keys available.
        BaseSymbol *ctestBS = TR_FindDisplaySymbol("CCTest", EV_CTEST);
        EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
        CHECK(ctestFN != NULL);   
        ctestFN->Execute();
        // fail license checkout requires  6 keys
	CHECK_EQUAL(4, numLicenseKeys);

    }


    {
        // allow 6 keys to be checked out
	LicenseRestriction SetMaxLicenseKeys(72, 6); 

	// set category to 160hz   (100Mhz, 160Mhz, 200Mhz)
	spec->SetActiveCategory(4);
	
	UnitTestSetupObjects utso ("MSDSetupMtd_4");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("PatMtdB0"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense); 
        // pass license checkout (5 keys required (seg1 1, seg2, 2, seg3, 2)  5 keys
	CHECK_EQUAL(5, numLicenseKeys);
    }


    {

	LicenseRestriction SetMaxLicenseKeys(72, 9); 

	// set category to 60Mhz
	spec->SetActiveCategory(2);
	
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
        // pass licence 9 100M available
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	CHECK_EQUAL(9, numLicenseKeys);
    }

    {
	// set category to 100Mhz
	spec->SetActiveCategory(3);
	UnitTestSetupObjects utso ("MSDSetup12M");
	//	CHECK(utso.Valid() == false);
	
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	//	CHECK_EQUAL (TM_FAIL,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// checkout good, 9 keys still checkedout
	CHECK_EQUAL(9, numLicenseKeys);
    }

    {
	// allow upto 15 speed license keys
	LicenseRestriction SetMaxLicenseKeys(72, 15); 

	// set category to 100Mhz
	spec->SetActiveCategory(3);
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);
	
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// 9 key checked out
	CHECK_EQUAL(9, numLicenseKeys);
    }



    {
	// set category to 200Mhz
	spec->SetActiveCategory(5);
	UnitTestSetupObjects utso ("MSDSetup12M");
	//	CHECK(utso.Valid() == false);  
	
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	//	CHECK_EQUAL (TM_FAIL,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// failed checkout of 18 keys, 9 keys still checkedout
	CHECK_EQUAL(9, numLicenseKeys);
    }


    {

	// set category to 10Mhz
	spec->SetActiveCategory(0);
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);
	
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// should be 0 licenses required but already checkedout 9
	CHECK_EQUAL(9, numLicenseKeys);
    }


    {
	// allow upto 30 speed license keys
	LicenseRestriction SetMaxLicenseKeys(72, 30); 

	// set category to 200Mhz
	spec->SetActiveCategory(5);
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);  
	
	resultM =  DIGITAL.TestPattern(StringS("Pat12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	// 18 keys checkedout
	CHECK_EQUAL(18, numLicenseKeys);
    }

    {

	// set category to 100Mhz  (200Mz in DR2)
	spec->SetActiveCategory(3);
	
	UnitTestSetupObjects utso ("PatSetupDR2");
	CHECK(utso.Valid() == true);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("DR2Pat"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	// 18 keys checkedout
	numLicenseKeys = RunTime.GetCheckedOutLicenses(speedLicense);
	CHECK_EQUAL(18, numLicenseKeys);
    }


}



//
// Downgrade the configured pattern memory so that we can test the error check
// the memory check comes before the license check.
TEST(GXPatternAllocateFail)
{
    if (checkOnlySpeed) return;
    TMResultM resultM;
    DownGradeMemory();
    UnitTestSetupObjects utso ("MSDSetupFail2");
    utso.UsePWTResolveFlow();
    resultM =  DIGITAL.TestPattern(StringS("Th2"), true, TM_PASS);
    CHECK_EQUAL (TM_FAIL,resultM);
}



bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("GXPatAllocatorSUT.una", "GX");

    // Cause the pattern sizes to be updated to the specified sizes.
    setenv("Pat1M_0",  "1048576", true);
    setenv("Pat1M_1",  "1048576", true);
    setenv("Pat1M_2",  "1048576", true);
    setenv("Pat1M_3",  "1048576", true);
    setenv("Pat3M",  "3145728", true);
    setenv("Pat3M_0",  "3145728", true);
    setenv("Pat4M_0",  "4194304", true);
    setenv("Pat4M_1",  "4194304", true);
    setenv("Pat4M_2",  "4194304", true);
    setenv("Pat4M_3",  "4194304", true);
    setenv("Pat5M",  "5242880", true);
    setenv("Pat6M",  "6291456", true);
    setenv("Pat12M", "12582912", true);
    setenv("Pat18M", "18874368", true);
    setenv("Pat32M", "33554432", true);
    setenv("PatSeg2_16M", "16777216", true);
    setenv("PatSeg4_64M", "67108864", true);
    setenv("PatSeg6_16M", "16777216", true);

    return true;
}


// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("GXPatAllocatorSUT.una", PresetupPattern, SetupForTests);



