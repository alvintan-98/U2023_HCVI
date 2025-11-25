//-----------------------------------------------------------------------------
// XSAdapterResolveEUTLIB.cpp
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>
#include <Pgid.hxx>
#include <shmem_struct.h>
#include <evc_Pgid.hxx>
#include <rtts_stubs.h>
#include <TIPattern.hxx>

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>
#include <dev/UTL_ModelSupport.h>

#define  UNIT_TEST


#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterItf.h"

#include "UTL_ModelInterface.h"

class MP_PatternLV;
class GX_PatternLV;
using namespace std;

#include <unit_test/LtxUtso.h>
#include <unit_test/LtxSutMacros.h>



#define ExecuteScanPat

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

void DoPatternTests()
{

    IMPORT_UT_CONTEXT();

    {
        UnitTestSetupObjects setupObjects1 ("XSTestGroup__0", "XSPatSetup1","Mask1", "pwt_levels1");
        CHECK (setupObjects1.Valid());
        if (!setupObjects1.Valid()) return;
	cout << "executing XSPatBurst1 " << endl;
        DIGITAL.ExecutePattern(StringS("XSPatBurst1"));

#if defined(ExecuteScanPat)
	cout << "executing XSScanPatBurst1 " << endl;
        DIGITAL.ExecutePattern(StringS("XSScanPatBurst1"));
#endif
    }
}

TEST(XSAdapterResolveNULL)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater NULL Adapterboard   " << endl;
    cout << "---------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_NullPins", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);


    DoPatternTests();
}


TEST(XSAdapterResolve8Sites)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 8 Sites Adapterboard   " << endl;
    cout << "---------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_8Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    DoPatternTests();
}

TEST(XSAdapterResolve4Sites)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 4 Sites Adapterboard   " << endl;
    cout << "---------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_4Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    DoPatternTests();
}


TEST(XSAdapterResolve1Site)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 1 Site Adapterboard   " << endl;
    cout << "---------------------------------------------" << endl;


    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_1Site", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    DoPatternTests();
}


TEST(XSAdapterResolve4SitesAvailable)
{

    BoolM flags;
    BoolM status;

    cout << "--------------------------------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 4 Sites Available out of 8 site Adapterboard   " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_8Sites_4Available", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    DoPatternTests();
}


TEST(XSAdapterResolve8SitesAgain)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 8 Sites Adapterboard   " << endl;
    cout << "---------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_8Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
    DoPatternTests();
}



TEST(XSAdapterResolve1SiteAgain)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 1 Sites Adapterboard   " << endl;
    cout << "---------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_1Site", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
    DoPatternTests();
}






