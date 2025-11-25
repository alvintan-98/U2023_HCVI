//-----------------------------------------------------------------------------
// PHXAdapterResolveEUTLIB.cpp
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>

// Unison includes

#define  UNIT_TEST
#include <DMD_PatternLV.h>


#include "XDB/Phoenix/derived/registers/PHX_MP1.h"


class MP_PatternLV;
class GX_PatternLV;
using namespace std;

#include <unit_test/LtxUtso.h>

#define DMDExecuteScan 1
// #define DecresingSitesError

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

#if defined(DMDExecuteScan)
        cout << "Executing DPScanPatBurst1" << endl;
        DIGITAL.ExecutePattern(StringS("DPScanPatBurst1"));
#endif

    }
    {
        UnitTestSetupObjects setupObjects2 ("MPTestGroup__0", "MPPatSetup1","Mask1", "pwt_levels1");
        CHECK (setupObjects2.Valid());
        if (!setupObjects2.Valid()) return;
        DIGITAL.ExecutePattern(StringS("MPPatBurst1"));
    }
    {
        UnitTestSetupObjects setupObjects3 ("GXTestGroup__0", "GXPatSetup1","Mask1", "pwt_levels1");
        CHECK (setupObjects3.Valid());
        if (!setupObjects3.Valid()) return;
        DIGITAL.ExecutePattern(StringS("GXPatBurst1"));

        cout << "Executing GXScanPatBurst1" << endl;
        DIGITAL.ExecutePattern(StringS("GXScanPatBurst1"));
    }

    {
        UnitTestSetupObjects setupObjects7 ("DPIN_GX_MPTestGroup__0", "MixPatSetup_DPIN_GX_MP", "Mask1", "pwt_levels1");
        CHECK (setupObjects7.Valid());
        if (!setupObjects7.Valid()) return;
        // Execute the pattern
        DIGITAL.ExecutePattern(StringS("Mix_Pat_DPIN_GX_MP"));
    }
    {
        UnitTestSetupObjects setupObjects13 ("DPIN_GX_MP_MTDTestGroup__0", "MixPatSetup_DPIN_GX_MP_MTD");
        CHECK (setupObjects13.Valid());
        if (!setupObjects13.Valid()) return;
        DIGITAL.ExecutePattern(StringS("Mix_Pat_DPIN_GX_MP_MTD"));
    }
}


void Do16PinPatternTests()
{

    IMPORT_UT_CONTEXT();

    {
        UnitTestSetupObjects setupObjects1 ("GenericPinsTestGroup__0", "GenericPinsPatSetup","Mask1", "generic_levels1");
        CHECK (setupObjects1.Valid());
        if (!setupObjects1.Valid()) return;
        DIGITAL.ExecutePattern(StringS("PatBurstGenericPins"));
    }
}

TEST(PHXAdapterResolveNULL)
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


TEST(PHXAdapterResolve8Sites16GX)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 8 Sites 16pins GX Adapterboard   " << endl;
    cout << "---------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_8Sites_16GX", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    Do16PinPatternTests();
}

TEST(PHXAdapterResolve8Sites16DPin)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 8 Sites 16pins DPIns Adapterboard   " << endl;
    cout << "---------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_8Sites_16DP", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    Do16PinPatternTests();
}



TEST(PHXAdapterResolve8Sites)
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


#if defined(DecresingSitesError)
TEST(PHXAdapterResolve4Sites)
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

#endif

TEST(PHXAdapterResolve1Site)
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


TEST(PHXAdapterResolve4SitesAvailable)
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


TEST(PHXAdapterResolve8SitesAgain)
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

#if defined(DecresingSitesError)
TEST(PHXAdapterResolve4SitesAvailableAgain)
{

    BoolM flags;
    BoolM status;

    cout << "--------------------------------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 4 Sites Available out of 8 site Adapterboard 2  " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_8Sites_4Available", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    DoPatternTests();
}
#endif

TEST(PHXAdapterResolve1SiteAgain)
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


TEST(PHXAdapterResolve8SitesGenD96)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 8 Sites Adapterboard Gen D96   " << endl;
    cout << "---------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_8Sites_GenD96", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
    DoPatternTests();
}

#if defined(DecresingSitesError)

TEST(PHXAdapterResolve4SitesS1)
{

    BoolM flags;
    BoolM status;

    cout << "--------------------------------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 4 Sites Slot1 " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_4Sites_S1", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    DoPatternTests();
}

TEST(PHXAdapterResolve4SitesS0)
{

    BoolM flags;
    BoolM status;

    cout << "--------------------------------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 4 Sites Slot0 " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_4Sites_S0", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    DoPatternTests();
}

#endif

TEST(PHXAdapterResolve8SitesAgain2)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of ResolveAdpater 8 Sites Adapterboard Gen GX  " << endl;
    cout << "---------------------------------------------" << endl;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("AdapterBoard_8Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
    DoPatternTests();
}



