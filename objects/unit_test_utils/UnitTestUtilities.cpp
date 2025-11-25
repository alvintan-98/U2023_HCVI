// ExecuteSetupObject requires being called from an EUT or HUT
// This requires this function to be defined in utlrt.

#include <TestProg.hxx>
#include <PatSetup.hxx>
#include <RunTimeData.hxx>
#include <EVO_SyncReference.hxx>
#include "PWTResolver.h"
#include "UTL_ModelInterface.h"
#include "dev/UTLProgramSection.h"
#include "testerbus/manager/TesterBusIf.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include <stdlib.h>
#include "dev/UTLProgramSectionSupport.h"
#include <pwd.h>
#include <boost/bimap.hpp>
#include <boost/algorithm/string.hpp>
#include <boost/algorithm/string/trim_all.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/xpressive/xpressive.hpp>
#include <boost/xpressive/regex_actions.hpp>

namespace bx = boost::xpressive;

bool UnitTestSetupObjects::UnitTestSetupObjectsActive = false;
//
// This class is intended for use by the unit tests to load/execute PWT objects for use. 
// All of the setup objects for a test are submitted at once. This function will PWTResolve them
// all and execute them in the correct order.
//
// How to use this function:
// This function is intended to register/PWTResolve/Execute all of the Unison objects for a test in a single call.
//
// Example usage:
// {
//   UnitTestSetupObjects setupObjects("myPatSetup", "myFlowNode", "mySpec", "mySyncTable", "myLevels");
//   CHECK (setupObjects.Valid());
//   if (!setupObjects.Valid())
//      return;
//
//  // Perform tests here
// }
//
// Do NOT make multiple instantiations for individual objects. You can only have one of each object type other than mask and levels.
//
// This class will do PWT resolve on the input objects, execute them and register them with the runTime in the proper order.
// The class will also setup the concurrent test context.
// 
// The following actions will be taken specific to various types:
//
// EV_PAT_SETUP - PWTResolve the pat setup, register with the runtime, load timing and pin modes.
// EV_SYNC_REFERENCE - PWTResolve the sync table, execute the sync table
// EV_MASK - Mask gets executed before the PWTResolve. This is the only type that you can have more than one of.
// EV_LEVELS - Execute the levels object
// EV_FLOWNODE, EV_TESTGROUP, EV_CTESTGROUP - These objects are only used for the Spec. If you have additional entry objects
//    as part of a flow node, you need to list them separately. Spec gets executed before the PWTResolve.
//
// Note: limiting this API to 10 inputs was arbitrary. Feel free to expand it.
UnitTestSetupObjects::UnitTestSetupObjects(const char *arg1, const char *arg2, const char *arg3, const char *arg4, const char *arg5, const char *arg6, const char *arg7, const char *arg8, const char *arg9, const char *arg10) :
    dig_prog_sec(NULL), test_group_sec(NULL)
{
    status = true;
    bool vecLicenseErr = false;

    if (UnitTestSetupObjectsActive)
    {
        std::cerr <<  "Only one UnitTestSetupObjects object can be in scope at one time." << std::endl;
        status = false;
        return;
    }
    else
        UnitTestSetupObjectsActive = true;

    // Put the inputs into a vector to make them easy to loop over
    if (arg1)        objects.push_back(arg1);
    if (arg2)        objects.push_back(arg2);
    if (arg3)        objects.push_back(arg3);
    if (arg4)        objects.push_back(arg4);
    if (arg5)        objects.push_back(arg5);
    if (arg6)        objects.push_back(arg6);
    if (arg7)        objects.push_back(arg7);
    if (arg8)        objects.push_back(arg8);
    if (arg9)        objects.push_back(arg9);
    if (arg10)        objects.push_back(arg10);

    // ---------------------------------------------------------------------------------------------------------------------------------------
    // Identify our objects, make sure no more than one of each type has been specified.
    // Also generate the list of inputs for the PWTResolver.
    // ---------------------------------------------------------------------------------------------------------------------------------------
    vector<const char*> pwtResolveObjects; // this is the array of objects on which to run PWTResolve
    BaseSymbol *patSetup = NULL;
    BaseSymbol *flowNode = NULL;
    BaseSymbol *syncTable = NULL;
    vector<BaseSymbol *> levels;  // we can have multiple levels, so store them in a vector
    vector<BaseSymbol *> masks;   // we can have multiple masks, so store them in a vector
    // Loop over input objects
    for (int argIdx = 0; argIdx < objects.size(); argIdx++)
    {
        BaseSymbol *symb = TR_FindSymbol(objects[argIdx]);
        if (!symb)
        {
            std::cerr << "UnitTestSetupObjects error: Unable to find object : " << objects[argIdx] << std::endl; 
            status = false;
            continue;
        }
        switch (symb->GetType())
        {
        case EV_PAT_SETUP: 
            if (patSetup)
            {
                std::cerr << "UnitTestSetupObjects error: objects: " << patSetup->GetName() << " and " 
                    << symb->GetName() << " are the same type." << endl;
                status = false;
            }
            patSetup = symb; 
            pwtResolveObjects.push_back(patSetup->GetName()); 
            break; 
        case EV_SYNC_REFERENCE: 
            if (syncTable)
            {
                std::cerr << "UnitTestSetupObjects error: objects: " << syncTable->GetName() << " and " << 
                    symb->GetName() << " are the same type." << endl;
                status = false;
            }
            syncTable = symb; 
            pwtResolveObjects.push_back(syncTable->GetName());
            break; 
        case EV_MASK: 
            masks.push_back(symb); 
            pwtResolveObjects.push_back(symb->GetName());
            break; 
        case EV_LEVELS: 
            levels.push_back(symb); 
            break;
        case EV_FLOWNODE: 
        case EV_TESTGROUP:
        case EV_CTESTGROUP:
            if (flowNode)
            {
                std::cerr << "UnitTestSetupObjects error: objects: " << flowNode->GetName() << " and " 
                    << symb->GetName() << " are the same type." << endl;
                status = false;
            }
            if (symb->GetType() == EV_TESTGROUP || symb->GetType() == EV_CTESTGROUP)
                flowNode = (static_cast<EVO_SharedFlowNode *>(symb))->GetFirstFlowNode();
            else
                flowNode = symb; 
            if (flowNode)
                pwtResolveObjects.push_back(flowNode->GetName());
            break;
        default: std::cerr << "Error - Not executing object (unknown type) : " << symb->GetName() << std::endl;
                 status = false;
        }
    }

    // ---------------------------------------------------------------------------------------------------------------------------------------
    // Execute the PWTResolver.
    // ---------------------------------------------------------------------------------------------------------------------------------------
    // I only put 6 possible inputs on the ExecuteSingle API. That's a flowNode, patSetup, syncTable and 3 masks.
    // We should not need more than that.
    if (pwtResolveObjects.size() > 6)
    {
        std::cerr << "UnitTestSetupObjects error: only 6 objects can be submitted at once to the PWTResolver" << std::endl;
        status = false;
    }
    pwtResolveObjects.resize(6, NULL); // Make the input vector exactly 6 entries
    //
    // no point doing a PWTResolve without a PatSetup
    if (patSetup)
    {
        PWTResolver::Instance()->ExecuteSingle(pwtResolveObjects[0], pwtResolveObjects[1], pwtResolveObjects[2], pwtResolveObjects[3], pwtResolveObjects[4], pwtResolveObjects[5]); 
        PWTResolver::Instance()->SetUnitTestContext(); // lock in this PWTResolve
	if (PWTResolver::GetVecLicenseError() == true) {
	    vecLicenseErr = true;
	    status  = false;
	}
    }
    
    if (vecLicenseErr == false)
	EV_CURTP->ResetChangeFlags(EVG_PWT_CHANGE);

    // ---------------------------------------------------------------------------------------------------------------------------------------
    // Now execute the objects themselves
    // ---------------------------------------------------------------------------------------------------------------------------------------

    //
    // Step 1: Just exec the spec from a flow node. This is the only way to execute a spec object.
    // If the other entry objects from a flow node are required, they need to be specified
    // as additional input parameters.
    if (flowNode)
    {
          ev_RunTime.RegisterFlowNode(static_cast<EVO_FlowNode *>(flowNode));
          static_cast<EVO_FlowNode *>(flowNode) -> ExecSpec();
    }
    //
    // Step 2: The user could specify just one or more mask objects.
    for (vector<BaseSymbol*>::iterator maskIter = masks.begin(); maskIter != masks.end(); maskIter++)
        static_cast<EVO_Mask *>(*maskIter)->Setup();
    //
    // Step 3: Execute pattern setup low-speed (pin modes).
    if (patSetup) 
    {
        SetupProgramSection (patSetup);
        if (patSetup->Execute() == FALSE)                    // Load pin modes, also does RegisterPatSetup
        {
            cerr << "UnitTestSetupObjects error: PatSetup object \"" << EV_NS(patSetup->GetName()) << "\" execution failed." << endl;
            status = false;
        }
    }
    //
    // Step 4: Levels might not be stand-alone (e.g., levels setup needed before timing update which could retrain using new levels)
    for (vector<BaseSymbol*>::iterator levelsIter = levels.begin(); levelsIter != levels.end(); levelsIter++)
        if ((*levelsIter)->Execute() == FALSE)
        {
            cerr << "UnitTestSetupObjects error: Levels object \"" << EV_NS((*levelsIter)->GetName()) << "\" execution failed." << endl;
            status = false;   
        }
    //
    // Step 5: Execute pattern setup high-speed (timing).
    if (patSetup) 
    {
        static_cast<EVO_PatSetup *>(patSetup)->LoadTiming(); // Load pattern setup timing
    }
    // 
    // Step 6: Execute the sync reference.
    if (syncTable && syncTable->Execute() == FALSE)          // also does RegisterSyncRef
    {
        cerr << "UnitTestSetupObjects error: SyncReference object \"" << EV_NS(syncTable->GetName()) << "\" execution failed." << endl;
        status = false;
    }
}

UnitTestSetupObjects::~UnitTestSetupObjects()
{
    ev_RunTime.Zap(true); // clear out previous ev_RunTime entries. 
                      // Warning: If you have a previously registered flowNode, patSetup, syncTable they will no
                      // longer be registered after this call.
    ReleaseProgramSection();
    UnitTestSetupObjectsActive = false;
    PWTResolver::Instance()->ClearUnitTestContext(); // signal the PWTResolver that we are no longer in a UnitTestSetupObjects context

}

//
// Setup the concurrent test section for the pattern setup object
void UnitTestSetupObjects::SetupProgramSection (BaseSymbol* patSetup)
{
    bool gated_on = UTL_GetGateModelDriverCalls();
    UTL_GateModelDriverCalls(false);
    
    // Initialize dig_prog_sec if necessary
    if (dig_prog_sec == NULL) {
        dig_prog_sec = new UTLProgramSection;
        dig_prog_sec->AllocId();
        dig_prog_sec->AddAdditionalUsage();
        dig_prog_sec->SetType(UTLProgramSection::PST_DigitalSetup);
    }
    
    // configure dig_prog_sec for pattern setup object
    dig_prog_sec->SetIParam ("DigitalDomainId", static_cast<EV_DigitalBase*>(patSetup)->GetDigitalId());
    
    // Initialize test_group_sec if necessary
    if (test_group_sec == NULL) {
        test_group_sec = new UTLProgramSection;
        test_group_sec->AllocId();
        test_group_sec->AddAdditionalUsage();
        test_group_sec->SetType(UTLProgramSection::PST_TestGroup);
        if (dig_prog_sec)
            test_group_sec->AddSubSection(*dig_prog_sec);
    }
    
    // send events
    UTL_ProgramSectionPropertyEvent(UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, dig_prog_sec->GetId());
    UTL_ProgramSectionPropertyEvent(UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, test_group_sec->GetId());
    UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT, test_group_sec->GetId(), true);
    if (gated_on) UTL_GateModelDriverCalls(true);
}

void UnitTestSetupObjects::ReleaseProgramSection ()
{
    bool gated_on = UTL_GetGateModelDriverCalls();
    UTL_GateModelDriverCalls(false);
    //
    // Clear previously configured test group program section
    if (test_group_sec && test_group_sec->Valid())
        UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_RELEASE_CONTEXT_EVENT, test_group_sec->GetId(), true);

    delete test_group_sec;
    test_group_sec = NULL;
    delete dig_prog_sec;
    dig_prog_sec = NULL;

    if (gated_on) UTL_GateModelDriverCalls(true);
}

// by default any internal PWTResolve will be done using the same objects passed in
// using the constructor. Set this flag to walk the flow for PWTResolve instead.
void UnitTestSetupObjects::UsePWTResolveFlow(bool flag)
{
    if (flag)
        PWTResolver::Instance()->ClearUnitTestContext();
    else
        PWTResolver::Instance()->SetUnitTestContext();
}

bool SetActiveAdapterboard(const char *Name)
{
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    BaseSymbol *symb = TR_FindSymbol (Name);
    bool ret = false;
    if ( symb != NULL ) {
                EV_CURTP -> SetActiveLoadboard(symb);
        ret = static_cast<Loadboard*>(symb)->ValidateLoadboard();
    }
    return ret;
}

std::string UnitTestGetSystemTypeName()
{
    return LTXC::Core::TesterBusIf().getSystemConfiguratorName();
}

//------------------------------------------------------------------------------
// Helper values for SUT to test UT_ValidateLoadboard
//------------------------------------------------------------------------------
bool g_running_sut(false);
int g_prefix(0);
int g_partnum(0);
int g_var(0);

//------------------------------------------------------------------------------
// Helper method for SUT to test UT_ValidateLoadboard
//------------------------------------------------------------------------------
void UT_SetSimLoadBoardInfo(unsigned int prefix, unsigned int partnum, unsigned int var)
{
    g_running_sut = true;
    g_prefix  = prefix;
    g_partnum = partnum;
    g_var     = var;
}

//------------------------------------------------------------------------------
bool ByPassTest()
{
    if(g_running_sut)
        return false;
    if(LTXC::Core::TesterBusIf().isSimMode())
        return true;
    return false;
}

//------------------------------------------------------------------------------
UTL_LoadBoardStruct GetLoadBoardInfo()
{
    if(!LTXC::Core::TesterBusIf().isSimMode())
        return UTL_ReadLoadBoardInfo();

    // Use global simulation values
    UTL_LoadBoardStruct loadBoardStruct;
    loadBoardStruct.Prefix     = g_prefix;
    loadBoardStruct.PartNumber = g_partnum;
    loadBoardStruct.Variation  = g_var;
    return loadBoardStruct;
}

//------------------------------------------------------------------------------
UT_LoadBoard::UT_LoadBoard(unsigned int prefix, unsigned int partnum, unsigned int minvar, unsigned int maxvar)
{
    LoadBoards.push_back(LoadBoard(prefix, partnum, minvar, maxvar));
}

//------------------------------------------------------------------------------
UT_LoadBoard operator+(UT_LoadBoard lhs, const UT_LoadBoard& rhs)
{
    lhs.LoadBoards.insert(lhs.LoadBoards.end(), rhs.LoadBoards.begin(), rhs.LoadBoards.end());
    return lhs;
}

//------------------------------------------------------------------------------
// Print installed load board prefix, part number, and variation
void UT_LoadBoardInfo ()
{
    UTL_LoadBoardStruct installedLoadBoard(GetLoadBoardInfo());
    std::cout << "Load Board " 
              << std::setfill('0')
              << std::setw(3) << installedLoadBoard.Prefix << "-"
              << std::setw(4) << installedLoadBoard.PartNumber << "-"
              << std::setw(2) << installedLoadBoard.Variation
              << " is installed."
              << std::endl;
}

//------------------------------------------------------------------------------
// Verify that allowed load board is installed
bool UT_ValidateLoadBoard(UT_LoadBoard allowedLoadBoards)
{
    // Get the installed load board
    UTL_LoadBoardStruct installedLoadBoard(GetLoadBoardInfo());
    std::cout << "Load Board " 
              << std::setfill('0')
              << std::setw(3) << installedLoadBoard.Prefix << "-"
              << std::setw(4) << installedLoadBoard.PartNumber << "-"
              << std::setw(2) << installedLoadBoard.Variation
              << " is installed."
              << std::endl;

    // Return true if an allowed load board is installed
    for(auto itr(allowedLoadBoards.LoadBoards.begin()), etr(allowedLoadBoards.LoadBoards.end()); itr != etr; ++itr) {
        UT_LoadBoard::LoadBoard allowedLoadBoard(*itr);
        if((installedLoadBoard.Prefix     == allowedLoadBoard.Prefix) &&
           (installedLoadBoard.PartNumber == allowedLoadBoard.PartNumber) &&
           (installedLoadBoard.Variation  >= allowedLoadBoard.MinVariation) &&
           (installedLoadBoard.Variation  <= allowedLoadBoard.MaxVariation)) 
        {
            std::cout << "Allowed Load Board "
                      << std::setfill('0')
                      << std::setw(3) << allowedLoadBoard.Prefix << "-"
                      << std::setw(4) << allowedLoadBoard.PartNumber << "-"
                      << std::setw(2) << allowedLoadBoard.MinVariation << ".."
                      << std::setw(2) << allowedLoadBoard.MaxVariation
                      << " matches." << std::endl << std::endl;
            return true;
        }
    }

    // Match not found. Print the allowed load boards.
    int numAllowedLoadBoards(allowedLoadBoards.LoadBoards.size());
    int loadBoardCount(1);
    std::cout << "Allowed Load Board(s) ";
    for(auto itr(allowedLoadBoards.LoadBoards.begin()), etr(allowedLoadBoards.LoadBoards.end()); itr != etr; ++itr, ++loadBoardCount) {
        UT_LoadBoard::LoadBoard allowedLoadBoard(*itr);
        std::cout << std::setfill('0')
                  << std::setw(3) << allowedLoadBoard.Prefix << "-"
                  << std::setw(4) << allowedLoadBoard.PartNumber << "-"
                  << std::setw(2) << allowedLoadBoard.MinVariation << ".."
                  << std::setw(2) << allowedLoadBoard.MaxVariation;

        if(loadBoardCount < numAllowedLoadBoards)
            std::cout << " or ";
        else
            std::cout << " does not match." << std::endl << std::endl;
    }

    // We still want to parse the request even if we bypass the test.
    // This allows a verification in simulation mode prior to running on a tester.
    if(ByPassTest())
        return true;

    // Default is to return true on mis-match.
    // Check the conditions that enable false
    if(getenv("FAIL_ON_LOADBOARD_MISMATCH") != NULL) {
        std::cout << "Returning false because environment variable \"FAIL_ON_LOADBOARD_MISMATCH\" is set." << std::endl << std::endl;
        return false;
    }

    // Always fail for user "sqa"
    uid_t uid = getuid();
    struct passwd *passwd_info = getpwuid(uid);
    if (NULL != passwd_info) {
        std::string str = passwd_info->pw_name;
        if(boost::iequals(str, "sqa")) {
            std::cout << "Returning false because user is \"" << str << "\"." << std::endl << std::endl;
            return false;
        }
    }

    return true;
}
