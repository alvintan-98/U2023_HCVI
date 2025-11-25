//-----------------------------------------------------------------------------
// DMDAdapterResolveEUTLIB.cpp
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
#include <GX_Opcode.h>
#include "GX_PatternLV.h"
#include <MP_Opcode.h>
#include "MP_PatternLV.h"
#include <DMD_PatternLV.h>
#include "CSCDPIN96PVB.h"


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



// #defne ExecuteScanPat

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

void DoPatternTests()
{

    IMPORT_UT_CONTEXT();

    {
        UnitTestSetupObjects setupObjects1 ("DPTestGroup__0", "DPPatSetup1","Mask1", "pwt_levels1");
        CHECK (setupObjects1.Valid());
        if (!setupObjects1.Valid()) return;
        DIGITAL.ExecutePattern(StringS("DPPatBurst1"));

#if defined(ExecuteScanPat)
        DIGITAL.ExecutePattern(StringS("DPScanPatBurst1"));
#endif
    }
}

TEST(DMDAdapterResolveNULL)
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


TEST(DMDAdapterResolve8Sites)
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

TEST(DMDAdapterResolve4Sites)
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


TEST(DMDAdapterResolve1Site)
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


TEST(DMDAdapterResolve4SitesAvailable)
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


TEST(DMDAdapterResolve8SitesAgain)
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

TEST(DMDAdapterResolve4SitesS1)
{

    BoolM flags;
    BoolM status;

    cout << "--------------------------------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 4 Sites Slot 1 " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_4Sites_S1", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    DoPatternTests();
}


TEST(DMDAdapterResolve4SitesS0)
{

    BoolM flags;
    BoolM status;

    cout << "--------------------------------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 4 Sites Slot 0 " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_4Sites_S0", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    DoPatternTests();
}



TEST(DMDAdapterResolve1SiteAgain)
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






