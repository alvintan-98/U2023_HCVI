#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include "stgcore/licensing/client/Licensing.h"

//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    try
        {
            stgcore::Licensing::LoadLicenseRestrictions("../");
        }
    catch(std::exception &e)
        {
            std::cout << "Exception for LTXC::Licensing::LoadLicenseRestrictions() " << e.what() << std::endl;
        }
    bool status = CompilePatterns("EvsEventHUT.una");
    return status;
}

bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("EvsEventLIB.utso", "EvsEventHUT.una", PreSetup, PostSetup);
