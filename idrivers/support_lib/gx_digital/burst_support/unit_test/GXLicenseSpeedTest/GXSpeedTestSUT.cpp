////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Pete Reiter
// Module:  PWTResolveEUT.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>
#include <UTL_MidData.h>
#include <UTL_ModelInterface.h>
#include <unit_test/LtxSutMacros.h>
#include "PWTResolver.h"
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


// ***************************************************************************** 
TEST(GXSpeedTest)
{
    extern bool LtxUnitTestProgram;                     \
    void doExecuteProgramLoad(); // in Ghost.cxx

    {
    LicenseRestriction SetMaxLicenseKeys(24, 2); 


    // execute the onload flow. This will do a PWTResolve only on the onload flow
    doExecuteProgramLoad(); // will execute the OnLoad flow
    }

    {
    LicenseRestriction SetMaxLicenseKeys(24, 3); 


    // execute the onload flow. This will do a PWTResolve only on the onload flow
    doExecuteProgramLoad(); // will execute the OnLoad flow
    }

}



bool SetupForTests()
{
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("GXSpeedTest.una", "");
    return true;
}


// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("GXSpeedTest.una", PresetupPattern, SetupForTests);

