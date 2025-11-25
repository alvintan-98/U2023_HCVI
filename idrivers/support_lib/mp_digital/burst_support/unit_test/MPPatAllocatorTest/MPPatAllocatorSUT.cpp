// MPPatAllocatorTest.cpp
//
// Unit test code for MP Pattern Memory Manager

#include <Unison.h>
#include "unit_test/LtxSutMacros.h"
#include "support_lib/mp_digital/burst_support/MP_BurstLoader.h"
#include "stgcore/licensing/client/Licensing.h"


namespace {

    class LicenseRestriction {
    public:
	LicenseRestriction(int num_512m_keys)
	{
	IMPORT_UT_CONTEXT();
	
	FILE *fp = fopen("license_restrictions.xml", "w");
        if (fp != NULL) {
            fprintf(fp, "<?xml version=\"1.0\"?>\n");      
            fprintf(fp, "<root>\n");
            fprintf(fp, "	<feature name=\"MP-M512M\" count=\"%d\"/>\n", num_512m_keys);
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
	
}


//
// The patternSetup thread will allocate 7M of pattern memory
// This is done by modifying the pattern size using an environment variable
// with the pattern name set to the pattern size.
TEST(MPLicenceCheckPass)
{
    MP_MTDPatternAllocator *mpPatAllocator = MP_MTDPatternAllocator::Instance();
    CHECK(mpPatAllocator != NULL);
    TMResultM resultM;

    UnsignedS numLicenseKeys = 0;
    StringS memLicense("MP-M512M");
    int allocatorKeysRequired = 0;

    LicenseRestriction SetMaxLicenseKeys(1); 

    {
	// inital load  4M of pattern data and validate the 512M license still passes (now using 4M, 0 513M Keys)
        UnitTestSetupObjects utso ("DigSetup4M");
        utso.UsePWTResolveFlow();
        DIGITAL.StartPattern ("Th4M");

	// verify number of 512M denominations is 0 (0 512M license per Segment, < 8M is 0 keys)
	allocatorKeysRequired = MP_MTDPatternAllocator::Instance()->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 0);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 0);

    }

    {
	// load  3M of pattern data and validate the 512M license still passes (now using 7M, 0 512M Keys)
        UnitTestSetupObjects utso ("DigSetup3M");
        utso.UsePWTResolveFlow();
        DIGITAL.StartPattern ("Th3M");

	// verify number of 512M denominations is 0 (0 512M license per Segment, < 8M is 0 keys)
	allocatorKeysRequired = MP_MTDPatternAllocator::Instance()->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 0);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 0);

    }
}

//
// Load patterns first to cause a license error, only 1 M512 key initially. Then fill up the 
// pattern memory 388M vectors and verify 2 license keys still pass.
TEST(MPLicenceCheckFail)
{
    MP_MTDPatternAllocator *mpPatAllocator = MP_MTDPatternAllocator::Instance();
    CHECK(mpPatAllocator != NULL);
    TMResultM resultM;

    UnsignedS numLicenseKeys = 0;
    StringS memLicense("MP-M512M");
    int allocatorKeysRequired = 0;

    {
        LicenseRestriction SetMaxLicenseKeys(1); 

	// load  25M of pattern data and validate the 512M license fails (allocating 32M on 2 segments, 2 512M Keys required)
        UnitTestSetupObjects utso ("DigSetup25M");
        utso.UsePWTResolveFlow();
        DIGITAL.StartPattern ("Th25M");

	// verify number of 512M denominations is 0 (1 512M license per Segment, < 8M is 2 keys required fail)
	allocatorKeysRequired = MP_MTDPatternAllocator::Instance()->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 0);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 0);
    }

    {
        LicenseRestriction SetMaxLicenseKeys(2); 

	// load  25M of pattern data and validate the 512M license fails (allocating 32M on 2 segments, 2 512M Keys required)
        UnitTestSetupObjects utso ("DigSetup25M");
        utso.UsePWTResolveFlow();
        DIGITAL.StartPattern ("Th25M");

	// verify number of 512M denominations is 0 (1 512M license per Segment, 32M allocated)
	allocatorKeysRequired = MP_MTDPatternAllocator::Instance()->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 2);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 2);

    }

    {
        LicenseRestriction SetMaxLicenseKeys(2); 

	// load  350M of pattern data (total 382M) and validate the 512M license passes (2 512M Keys required)
        UnitTestSetupObjects utso ("DigSetup350M");
        utso.UsePWTResolveFlow();
        DIGITAL.StartPattern ("Th350M");

	// verify number of 512M denominations is 2 (1 512M license per Segment)
	allocatorKeysRequired = MP_MTDPatternAllocator::Instance()->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 2);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 2);
    }

}

//
// With 383M allocated try to allocate one pattern which is 6M to increase the pattern memory allocated
// to 388M  and verify license keys. Finally allocate a 5M pattern this puts the total to 393M which should
// give a pattern allocation error ( maximum of 390M vectors on the MP)
TEST(MPPatternAllocateFail)
{
    LicenseRestriction SetMaxLicenseKeys(2); 

    UnsignedS numLicenseKeys = 0;
    StringS memLicense("MP-M512M");
    int allocatorKeysRequired = 0;

    MP_MTDPatternAllocator *mpPatAllocator = MP_MTDPatternAllocator::Instance();
    CHECK(mpPatAllocator != NULL);

    {
        LicenseRestriction SetMaxLicenseKeys(2); 

	// load  6M of pattern data (total 388M) and validate the 512M license (allocating 388M on 2 segments, 2 512M Keys required)
        UnitTestSetupObjects utso ("DigSetup6M");
        utso.UsePWTResolveFlow();
        DIGITAL.StartPattern ("Th6M");

	// verify number of 512M denominations is 2 (2 512M license per Segment, 388M allocated)
	allocatorKeysRequired = MP_MTDPatternAllocator::Instance()->GetMemKeysRequired();
	CHECK_EQUAL(allocatorKeysRequired, 2);

	numLicenseKeys = RunTime.GetCheckedOutLicenses(memLicense);
	CHECK_EQUAL(numLicenseKeys, 2);

    }

    {
        LicenseRestriction SetMaxLicenseKeys(2); 

	// load  5M of pattern data (total 393M, allocation fails, only 2M space left)
        UnitTestSetupObjects utso ("DigSetup5M");
        utso.UsePWTResolveFlow();
        DIGITAL.StartPattern ("Th5M");

    }
}

bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("MPPatAllocatorSUT.una", "MP");

    // Cause the pattern sizes to be updated to the specified sizes.
    setenv("Pat3M",  "3145728", true);
    setenv("Pat4M",  "4194304", true);
    setenv("Pat5M",  "5242880", true);
    setenv("Pat6M",  "6291456", true);
    setenv("Pat10M", "10485760", true);
    setenv("Pat25M", "26214400", true);
    setenv("Pat40M", "41943040", true);
    setenv("Pat100M","104857600", true);
    setenv("Pat200M","209715200", true);
    return true;
}


// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("MPPatAllocatorSUT.una", PresetupPattern, SetupForTests);

