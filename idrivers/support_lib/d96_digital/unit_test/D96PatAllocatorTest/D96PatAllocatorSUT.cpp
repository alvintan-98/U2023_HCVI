// D96PatAllocatorTest.cpp
//
// Unit test code for D96 Pattern Memory Manager

#include "unit_test/LtxSutMacros.h"
#include "UTL_ModelInterface.h"
#include "DMD_BurstLoader.h"
#include <RunTimeData.hxx>
#include "stgcore/licensing/client/Licensing.h"

bool checkNewLicense = false;

//
// Tell the generic pattern allocator that the GX boards have only 1 vector worth of memory
static void DownGradeMemory()
{
    DMD_PatternAllocator::Instance()->Config(1);
}


namespace {

    class LicenseRestriction {
    public:
	LicenseRestriction(int num_16m_keys)
	{
	IMPORT_UT_CONTEXT();
	
	FILE *fp = fopen("license_restrictions.xml", "w");
        if (fp != NULL) {
            fprintf(fp, "<?xml version=\"1.0\"?>\n");      
            fprintf(fp, "<root>\n");
            fprintf(fp, "	<feature name=\"D96-M16M\" count=\"%d\"/>\n", num_16m_keys);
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


// 
TEST(DMDLicenceCheckPass)
{
    LicenseRestriction SetMaxLicenseKeys(5); 
    // set category to 10Mhz

    UnsignedS numLicenseKeys = 0;
    StringS memLicense("D96-M16M");
    int allocatorKeysRequired = 0;

    DMD_PatternAllocator *dmdPatAllocator = DMD_PatternAllocator::Instance();
    CHECK(dmdPatAllocator != NULL);
    TMResultM resultM;

    {
	// inital load  3M of pattern data  and validate the 16M license still passes (now using 3M, 0 16M Keys)
	UnitTestSetupObjects utso ("MSDSetup3M");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th3M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 0 (0 16M license per Segment)
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 0);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 0);
    }

    {
	// add additional load 12M of pattern data (total 15M) (2 16M Keys)
	UnitTestSetupObjects utso ("MSDSetup12M");
	CHECK(utso.Valid() == true);
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 2);

	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th12M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 2);
    }

    {
	// add 4M of pattern data  and validate the license still passes (now using 19M, 4 16M keys)
	UnitTestSetupObjects utso ("MSDSetup4M");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th4M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 4 (2 16M license per Segment)
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 4);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 4);

	unsigned int vecsUsed = dmdPatAllocator->GetPatternVecsUsed();
	CHECK(vecsUsed > (0x1 << 24));
        
	EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*> (TR_FindSymbol ( "MSDSetup4M", EV_PAT_SETUP));
	CHECK(patSetup != NULL);

	// remove 3M of the pattern burst rows, get the amount of memory = 16M (should require 2 keys but
	// the number of keys does not decrease, verify that 4 keys are still used after shrinking the 
	// total memory usage.
	bool status = true;
	for (int index = 3; index >=1; index--) {
	    status = patSetup->RemovePatternBurstRow(0, index, true);
	    CHECK(status == true);
        }

        status = patSetup->DeletePatternListRow(1);
        CHECK(status == true);

	resultM =  DIGITAL.TestPattern(StringS("Th4M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	// verify number of 16M denominations is still 4 
 	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 4);

	// remove in the middle of the block should not change the number vectors used.
	unsigned int vecsUsedAfterRemove = dmdPatAllocator->GetPatternVecsUsed();
	CHECK(vecsUsed == vecsUsedAfterRemove);
	

	for (int index = 2; index >=1; index--) {
	    status = patSetup->DeletePatternListRow(index);
	    CHECK(status == true);
        }
	

	// remove from the end of the block should changes number vectors used, but not change the number
	// of license keys required, num keys increases only if required, it does not go down.
	unsigned int vecsUsedAfterRemove2 = dmdPatAllocator->GetPatternVecsUsed();
	CHECK(vecsUsed > vecsUsedAfterRemove2);

	int numBurstRows = patSetup->GetPatternBurstNumRows(0);
	CHECK(numBurstRows == 1);

	resultM =  DIGITAL.TestPattern(StringS("Th4M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	// verify number of 16M denominations is still 4 even though the actual memory usage is now = 16M
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 4);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 4);

	unsigned int vecsAfterExec = dmdPatAllocator->GetPatternVecsUsed();
	CHECK(vecsAfterExec == vecsUsedAfterRemove2);

    }

    {
	// add 3M of pattern data to get 22M (4, 4 16M Keys)
	UnitTestSetupObjects utso ("MSDSetup3M_2");
	CHECK(utso.Valid() == true);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th3M_2"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 4 (2 16M license per Segment)
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 4);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 4);

	unsigned int vecsAfterAdd = dmdPatAllocator->GetPatternVecsUsed();
	CHECK(vecsAfterAdd > 0);
        
    }

}

//
// Load 16M  more vectors (total 38M) to cause the licence check to fail  (6 keys required)
TEST(DMDLicenceCheckFail)
{

    UnsignedS numLicenseKeys = 0;
    StringS memLicense("D96-M16M");
    int allocatorKeysRequired = 0;

    DMD_PatternAllocator *dmdPatAllocator = DMD_PatternAllocator::Instance();
    CHECK(dmdPatAllocator != NULL);
    TMResultM resultM;

    {

	// fails at 6 keys (pattern now needs 3 keys per segment)
	UnitTestSetupObjects utso ("MSDSetup16M");
	CHECK(utso.Valid() == false);
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th16M"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);

	resultM =  DIGITAL.TestPattern(StringS("Th16M"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);

	// verify number of 16M denominations is still 4 (2 16M license per Segment)
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 4);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 4);

	// verify vec used > 32M
	unsigned int vecsUsed = dmdPatAllocator->GetPatternVecsUsed();
	CHECK(vecsUsed > (0x1 << 25));

	EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*> (TR_FindSymbol ( "MSDSetup16M", EV_PAT_SETUP));
	CHECK(patSetup != NULL);

	bool status = true;
	// remove 12M of the pattern burst rows (total 26M)
	for (int index = 3; index >=1; index--) {
	    status = patSetup->RemovePatternBurstRow(0, index, true);
	    CHECK(status == true);
        }

	status = patSetup->DeletePatternListRow(1);
	CHECK(status == true);

	resultM =  DIGITAL.TestPattern(StringS("Th16M"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);

	// removed in middle of block, no change in memory required.
	unsigned int vecsAfterRemove = dmdPatAllocator->GetPatternVecsUsed();
	CHECK(vecsUsed == vecsAfterRemove);

        // remove 12M (total 26M)
	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense); 
	CHECK_EQUAL(numLicenseKeys, 4);
	
	for (int index = 2; index >=1; index--) {
	    status = patSetup->DeletePatternListRow(index);
	    CHECK(status == true);
        }
	
	int numBurstRows = patSetup->GetPatternBurstNumRows(0);
	CHECK(numBurstRows == 1);

	unsigned int vecsAfterRemove2 = dmdPatAllocator->GetPatternVecsUsed();
	CHECK(vecsAfterRemove2 < (1<<25));

	// now try and execute the burst again, it should now pass the license check.
	utso.UsePWTResolveFlow();
	resultM =  DIGITAL.TestPattern(StringS("Th16M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 4 (2 16M license per Segment)
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 4);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 4);


    }
    {
        // Add 5M pattern, increase total mem used to 43M, requires 6 16M keys
	UnitTestSetupObjects utso ("MSDSetup5M");
	resultM =  DIGITAL.TestPattern(StringS("Pat5M"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);

	// verify number of 16M denominations is 4 after fail
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 4);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 4);

	// modify max keys, to make the load pass
	LicenseRestriction SetMaxLicenseKeys(8); 

	resultM =  DIGITAL.TestPattern(StringS("Pat5M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 6 (bumped up to 8)
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 8);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 8);


    }

    {
        // Add 18M pattern, increase total mem used to 61M, requires 8 16M keys
	UnitTestSetupObjects utso ("MSDSetup18M");
	resultM =  DIGITAL.TestPattern(StringS("Pat18M"), true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);

	// verify number of 16M denominations is 8 after pass
	allocatorKeysRequired = dmdPatAllocator->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 8);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 8);

    }

    {
        // Add 6M pattern, increase total mem used to 67M, fail allocation max 64M
	UnitTestSetupObjects utso ("MSDSetup6M");
	resultM =  DIGITAL.TestPattern(StringS("Pat6M"), true, TM_PASS);
	CHECK_EQUAL (TM_FAIL,resultM);
    }

}


//
// Downgrade the configured pattern memory so that we can test the error check
// the memory check comes before the license check.
TEST(D96PatternAllocateFail)
{
    DownGradeMemory();
    UnitTestSetupObjects utso ("DigSetup");
    DIGITAL.StartPattern ("VPat1");
}

bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    UTL_ProcessEvent(UTL_START_TEST_EVENT);
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("D96PatAllocatorSUT.una", "D96");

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
    
    return true;
}

// *****************************************************************************

#define PASIZE1		65536
#define NBLOCKS		16
#define NSBLOCK		8

TEST(PatAllocator)
{
    UTLPatAllocator PA;
    PA.Config(PASIZE1);						// verify Config
    CHECK(PA.GetSize() == PASIZE1);
    CHECK(PA.GetFreeSize() == PASIZE1);
    CHECK(PA.GetLargestContigBlock() == PASIZE1);

    unsigned int sub1 = PASIZE1 / NBLOCKS;
    unsigned int rem1 = PASIZE1;
    int ii = 0;
    unsigned int len1, loc1;
    unsigned int loc2, len2;
    unsigned int offset;
    // verify forward allocation
    for (ii = 0; ii < NBLOCKS; ii++) {
	rem1 -= sub1;
	CHECK(PA.AllocPid(sub1, ii+1, ii));
	CHECK(PA.GetFreeSize() == rem1);
	CHECK(PA.GetLargestContigBlock() == rem1);
	CHECK(PA.GetPidInfo(ii+1, loc1, len1));
	CHECK(len1 == sub1);
	CHECK(loc1 == (ii * sub1));
	CHECK(PA.FindPid(loc1 + (ii * 3), offset) == ii+1);
	CHECK(offset == (ii * 3));
    }
    CHECK(PA.AllocPid(10, 232, 0) == false);			// verify memory full
    for (ii = 0; ii < NBLOCKS; ii++) {				// verify deallocation of memory
	rem1 += sub1;
	CHECK(PA.DeallocPid(ii+1));
	CHECK(PA.GetFreeSize() == rem1);
	CHECK(PA.GetLargestContigBlock() == rem1);
    }

    PA.Reset();							// verify Reset
    CHECK(PA.GetSize() == PASIZE1);
    CHECK(PA.GetFreeSize() == PASIZE1);
    CHECK(PA.GetLargestContigBlock() == PASIZE1);
						// verify backward allocation
    rem1 = PASIZE1;
    for (ii = 0; ii < NBLOCKS; ii++) {
	rem1 -= sub1;
	CHECK(PA.AllocPid(sub1, ii+1, ii, 1, true));
	CHECK(PA.GetFreeSize() == rem1);
	CHECK(PA.GetLargestContigBlock() == rem1);
	unsigned int len1, loc1;
	CHECK(PA.GetPidInfo(ii+1, loc1, len1));
	CHECK(len1 == sub1);
	CHECK(loc1 == ((PASIZE1 - sub1) - (ii * sub1)));
    }
    CHECK(PA.AllocPid(10, 232, 0) == false);			// verify memory full
    for (ii = 0; ii < NBLOCKS; ii++) {				// verify deallocation of memory
	rem1 += sub1;
	CHECK(PA.DeallocPid(ii+1));
	CHECK(PA.GetFreeSize() == rem1);
	CHECK(PA.GetLargestContigBlock() == rem1);
    }
						// verify pmid interface
    PA.Reset();
    unsigned int sub2 = sub1 / NSBLOCK;
    for (ii = 0; ii < NBLOCKS / 2; ii++) {
	CHECK(PA.AllocPid(sub1, ii+1, ii));
	CHECK(PA.AllocPmid(sub1, ii+32));
	CHECK(PA.GetPidInfo(ii+32, loc1, len1) == false);
	CHECK(PA.GetPmidInfo(ii+32, loc1, len1));
	CHECK(loc1 == ((ii * sub1 * 2) + sub1));
	CHECK(len1 == sub1);
	unsigned int nfree = PA.GetFreeSize();
	for (int zz = 0; zz < NSBLOCK; zz++) {
	    CHECK(PA.AllocPid(sub2, ((ii+1)*64)+zz, 0, 1,  false, ii+32));
	    CHECK(PA.GetFreeSize() == nfree);
	    CHECK(PA.GetPidInfo(((ii+1)*64)+zz, loc2, len2));
	    CHECK(loc2 == (loc1 + (zz * sub2)));
	    CHECK(len2 == sub2);
	}
    }
    CHECK(PA.AllocPid(10, 8232, 0) == false);			// verify memory full
    for (ii = 0; ii < NBLOCKS / 2; ii++) {			// verify deallocation of memory
	CHECK(PA.DeallocPmid(ii+32));
	CHECK(PA.GetFreeSize() == ((ii * 2 * sub1) + sub1));
	CHECK(PA.DeallocPid(ii+1));
	CHECK(PA.GetFreeSize() == ((ii + 1) * 2 * sub1));
    }
    CHECK(PA.GetSize() == PASIZE1);
    CHECK(PA.GetFreeSize() == PASIZE1);
    CHECK(PA.GetLargestContigBlock() == PASIZE1);
						// verify modulo forward
    PA.Reset();
    unsigned int last_loc = 0;
    unsigned int last_size = 0;
    for (ii = 0; ii < NBLOCKS; ii++) {
	int modulo = ii+1;
	unsigned int size = (sub1 / 2) + (ii * 3);
	CHECK(PA.AllocPid(size, ii+1, 0, modulo));
	CHECK(PA.GetPidInfo(ii+1, loc1, len1));
	CHECK((loc1 % modulo) == 0);
	CHECK(len1 == size);
	if (ii > 0)
	    CHECK((loc1 - last_loc) >= last_size);
	last_loc = loc1;
	last_size = size;
    }
    for (ii = 0; ii < NBLOCKS; ii++)
	CHECK(PA.DeallocPid(ii+1));
    CHECK(PA.GetSize() == PASIZE1);
    CHECK(PA.GetFreeSize() == PASIZE1);
    CHECK(PA.GetLargestContigBlock() == PASIZE1);
						// verify modulo backward
    PA.Reset();
    for (ii = 0; ii < NBLOCKS; ii++) {
	int modulo = ii+1;
	unsigned int size = (sub1 / 2) + (ii * 3);
	CHECK(PA.AllocPid(size, ii+1, 0, modulo, true));
	CHECK(PA.GetPidInfo(ii+1, loc1, len1));
	CHECK((loc1 % modulo) == 0);
	CHECK(len1 >= size);
	if (ii > 0)
	    CHECK((last_loc - loc1) >= size);
	last_loc = loc1;
    }
    for (ii = 0; ii < NBLOCKS; ii++)
	CHECK(PA.DeallocPid(ii+1));
    CHECK(PA.GetSize() == PASIZE1);
    CHECK(PA.GetFreeSize() == PASIZE1);
    CHECK(PA.GetLargestContigBlock() == PASIZE1);
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("D96PatAllocatorSUT.una", PresetupPattern, SetupForTests);

