////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen (dnguyen)
// Module:      SerMapTest.cpp
// Created:     Tuesday Jul 20, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/20/10       Initial implementation, dnguyen_RF32_130315
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>
#include <object_load.hxx>
#include "UTL_SerMapIter.h"

using namespace std;

static FILE *the_file = stdout;
const char *sermapType[] = {
       "SerMapPinsAndSites",
       "SerMapSitesOnly",
       "SerMapRef"
};
UTL_SerMap::SerMapType type[3] = {
       UTL_SerMap::PINS_AND_SITES,
       UTL_SerMap::SITES_ONLY,
       UTL_SerMap::REFERENCE
};
const char *ueExpr[] = 
{
       "TRUE",
       "FALSE",
};

const char *pgName[] = {
       "even",
       "odd",
       "P00"
};


TEST(UTL_SerMapTesting)
{
    char sermapName[20];
    Loadboard *lb = (Loadboard *) TR_FindSymbol("Site4");
    CHECK(lb != NULL);
    if (!lb)
        return;
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    for (int i = 0; i < 3; i++)
    {
        
        sprintf(sermapName, "SerMap_%d", i);
        UTL_SerMap* serMap = new(BASE_SHMINFO) UTL_SerMap(sermapName, *lb);
    	if (!serMap) return;
        const char *name = serMap->GetName();
    	CHECK_EQUAL(name, sermapName);
        serMap->SetTypeStr(sermapType[i]);
        UTL_SerMap::SerMapType Type = serMap->GetType();
        CHECK_EQUAL(Type, type[i]);
        if ((i == 0) || (i == 1)) {
            for (int j = 0; j < 2; j++)
            {
                char uexprName[20];
                sprintf(uexprName, "MyExpression_%d%d", i, j);
                CHECK(serMap->InsertUserExpression(j, uexprName, ueExpr[j]) != false);
                name = serMap->GetUserExpression(j)->GetName();
                CHECK_EQUAL(name, uexprName);
            }
            if (i == 1) {
                int val[4] = {1, 3, 5, 7};
                int val1[4] = {2, 4, 6, 8};
                for (int k = 1; k <= 4; k++)
                {
                    if (k == 1 || k == 3)
                     	CHECK(serMap->AddMapRowSite(k-1, val, 4) != false);
                    else
                        CHECK(serMap->AddMapRowSite(k-1, val1, 4) != false);
                    for (int valIndex = 0; valIndex < 4; valIndex++) {
                        int newVal = serMap->GetMapRowSite(k-1)->GetValueAt(valIndex);
                        CHECK_EQUAL(newVal, (k == 1 || k == 3) ? val[valIndex] : val1[valIndex]);
                    }
                }
            } else {
                for (int k = 0; k < 3; k++)  // 3 pingroup, 
                {
                    Expr *pg = new (BASE_SHMINFO) Expr(pgName[k]);
                    if (pg == NULL) break;
                    CHECK(serMap->InsertPinGroupMap(k, pg, false) != false);
                    CHECK_EQUAL(serMap->GetPinGroupName(k), pgName[k]);
                    if (k == 0 || k == 1) {
                     	for (int p = 0; p < 2; p++)
                     	{
                            char pn[20];
                            sprintf(pn, "P0%d", 2*p + k );
                            CHECK(serMap->InsertPinMapRow(k, p, pn) != false);
                            name = serMap->GetPinMapRow(k, p)->GetPinName();
                            CHECK_EQUAL(name, pn);
                            // force error 
                            if (k == 0 && p == 1) {
                                serMap->InsertPinMapRow(k, p+1, "P03");
                                serMap->SetReferenceExpr("'# < 4 ? 0 : 1'");
                            }
                            int val[1];
                            for (int s = 1; s <= 4; s++)
                            {
                                if (p == 0)    
                                    val[0] = 2*s - 1;
                                else
                                    val[0] = 2*s;
                                CHECK(serMap->InsertPinMapRowSite(k, p, s-1, val, 1) != false);
                                const IntArray *newVal = serMap->GetPinMapRowSiteValues(k, p, s-1);
                                CHECK_EQUAL(newVal->GetData(0), val[0]);
                            }
                        }
                     } else {
                        CHECK(serMap->InsertPinMapRow(k, 0, "P00") != false);
                        CHECK_EQUAL(serMap->GetPinMapRow(k, 0)->GetPinName(), "P00");
                        for (int s = 1; s <= 4; s++)
                        {
                            int val[4];	
                            for (int v = 0; v < 4; v++) 
                                val[v] = s;

                            CHECK(serMap->InsertPinMapRowSite(k, 0, s-1, val, 4) != false);
                            const IntArray *yourVal = serMap->GetPinMapRowSiteValues(k, 0, s-1);
                            for (int v = 0; v < 4; v++) {
                                CHECK_EQUAL(val[v], (*yourVal)[v]);
                            }
                        }
                     }
                }
            }
        } else {
            serMap->SetReferenceExpr("'SerMap_0'");
            CHECK_EQUAL(serMap->GetReferenceStr(), "'SerMap_0'");
            // Force Error
            serMap->InsertUserExpression(0, "FailExpr", "TRUE");
        }
        lb->InsertSerMap(i, serMap);
    }
    FILE *lbOutput = fopen("LoadboardOutput.uno", "w");
    CHECK(lbOutput != NULL);
    if (lbOutput != NULL)
        ObjectProcess::StandAloneSaving("LoadboardOutput.uno", lb, true);

    // compare with the saved file
    CHECK(system("diff -I Unison: MyLoadboard.uno LoadboardOutput.uno") == 0);
    // Rename to reload again
    lb->Rename("Site4Rename");
    bool loadStatus = UTLoadEvoFile("LoadboardOutput.uno");
    lb = (Loadboard *)TR_FindSymbol("Site4");
    CHECK(lb != NULL);
    int numSerMaps = lb->NumOfSerMaps();
    CHECK_EQUAL(numSerMaps, 3);

}

TEST(96Sites)
{
    Loadboard *lb = (Loadboard *)TR_FindSymbol("Site96"); CHECK(lb);
    if (!lb)
        return;

    EV_CURTP->SetActiveLoadboard((BaseSymbol *)lb);
    ev_SiteInfo &sites = EV_CURTP->GetActiveSites();
    utl_SerMapIter iter("SerMap_96");
    int site = 0;
    for (iter.Begin(); !iter.End(); ++iter) {
        CHECK_EQUAL(1,      sites.NumberOfSites());
        CHECK_EQUAL(++site, sites.GetFirstValidSite());
    }
    CHECK_EQUAL(96, site);
}


bool MyPreSetup()
{
#if 0
  // Got this code from Sean who got it from Mark
  // This only loads one driver so the test starts up faster

  UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

  pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
  //      these are the only physical drivers we need
  pDM->LoadDriver( "global_xs_digital" );
  if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
    printf( "\n    Driver global_xs_digital failed to load\n" );
  }
  pDM->Initialize();
#endif

  return true;
}

#include "expr/unit_test/getUNSOFile.h"
bool LoadMyUtso()
{
  // get the same utso I use for my MidTest
  // eventually I want to put this into a central location
  const char* sourceFile = getUnso();

  bool dlstat = true;

  if (access(sourceFile, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
           << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
    dlstat = false;
  }

  return dlstat;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("SimpleAdapterBoard.uno", MyPreSetup, LoadMyUtso)

// SIMPLE_RUN_ALL()
