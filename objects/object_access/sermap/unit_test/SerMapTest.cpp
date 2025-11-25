////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "UTL_SerMap.h"
#include "TestProg.hxx"
#include "dlfcn.h"
#include "BaseObjSupport.h"
#include "Unison.h"
#include "dev/UTLSerMapIterSupport.h"
#include "Device.hxx"

namespace {
  Object Object200("SerMap_200");
}


bool CheckIterSupport(int currentLoop)
{
    const char *name = UTLSerMapIterSupport::GetSerMapIterName();
    bool status = true;
    if ((name)) {
        SerMapIter *itPtr = UTLSerMapIterSupport::GetSerMapIterPtr();
        if (itPtr) {
            int index = itPtr->operator*();
            if ((currentLoop == index) &&
		(currentLoop == UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex()))
                status = true;
            else
                status = false;
        }
    }
    return status;
}

bool CheckIter(int currentLoop)
{
    const char *name = UTL_SerMap::GetSerMapIterName();
    bool status = true;
    if ((name)) {
        SerMapIter *itPtr = UTL_SerMap::GetSerMapIterPtr();
        if (itPtr) {
            int index = itPtr->operator*();
            if ((currentLoop == index) &&
                (currentLoop == UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex()))
                status = true;
            else
                status = false;
        }
    }
    return status;
}
//-----------------------------------------------------------------------------
TEST(Get)
{
  SerMap sermap("SerMap_0");
  CHECK(sermap.Valid());
  CHECK_EQUAL(UTL::SER_MAP_PINS_AND_SITES, sermap.GetType());
  ArrayOfPinML MyPinGrp = sermap.GetPinGroups();
  CHECK_EQUAL(3, MyPinGrp.GetSize());
  PinML even("even");
  PinML odd("odd");
  PinML first("first");
  CHECK_EQUAL(even, MyPinGrp[0]);
  CHECK_EQUAL(odd, MyPinGrp[1]);
  CHECK_EQUAL(first, MyPinGrp[2]);
  CHECK_EQUAL(2, even.GetNumPins());
  CHECK_EQUAL(2, odd.GetNumPins());
  CHECK_EQUAL(1, first.GetNumPins());
  StringSL MyExpr = sermap.GetExpressionNames();
  CHECK_EQUAL("MyExpression_00", MyExpr[0]);
  CHECK_EQUAL("MyExpression_01", MyExpr[1]);
  SerMap mySerMap = SerMap::Find("SerMap_1");
  CHECK(mySerMap.Valid());                                               
  CHECK_EQUAL(UTL::SER_MAP_SITES_ONLY, mySerMap.GetType());
  StringSL myExpr = mySerMap.GetExpressionNames();
  CHECK_EQUAL("MyExpression_10", myExpr[0]);
  CHECK_EQUAL("MyExpression_11", myExpr[1]);
  sermap = "SerMap_2";
  CHECK(sermap.Valid());
  CHECK_EQUAL(UTL::SER_MAP_REFERENCE, sermap.GetType());
  CHECK_EQUAL("SerMap_2", sermap.GetName());
  SerMap ref = sermap.GetReference();
  CHECK(ref.Valid());
  CHECK_EQUAL(UTL::SER_MAP_PINS_AND_SITES, ref.GetType());
  CHECK_EQUAL("SerMap_0", ref.GetName());
}


//-----------------------------------------------------------------------------
TEST(Copy)
{
  SerMap sm1 = "SerMap_1";
  CHECK(sm1.Valid());

  SerMap sm2(sm1);
  CHECK(sm2.Valid());
  CHECK_EQUAL("SerMap_1", sm2.GetName());

  sm1 = "SerMap_3";
  CHECK(sm1.Valid());
  CHECK_EQUAL("SerMap_3", sm1.GetName());

  sm2 = sm1;
  CHECK(sm2.Valid());
  CHECK_EQUAL("SerMap_3", sm2.GetName());
}

//-----------------------------------------------------------------------------
TEST(CallConstructors)
{
  const char    *name = "SerMap_1";
  const StringS  s1(name);

  SerMap o1;
  SerMap o2(name);
  SerMap o3(s1);
  Object obj(name);

  o1 = o2;

  CHECK(o1.Valid());
  CHECK(o2.Valid());
  CHECK(o3.Valid());

  CHECK_EQUAL(o1, o2);
  o1 = obj;
  CHECK_EQUAL(o1, obj);

  SerMap o6(UTL_VOID);
  CHECK(!o6.Valid());
}

//-----------------------------------------------------------------------------
TEST(Object)
{
  Object obj(OBJ_SERMAP);
  obj = "SerMap_1";
  CHECK_EQUAL(OBJ_SERMAP, obj.GetType());
  CHECK_EQUAL("SerMap_1",   obj.GetName());

  // global variable
  CHECK(Object200.Valid());
  CHECK_EQUAL(OBJ_SERMAP, Object200.GetType());
  CHECK_EQUAL("SerMap_200", Object200.GetName());

  Object obj2(Object200);
  CHECK(obj2.Valid());
  CHECK_EQUAL(OBJ_SERMAP, obj2.GetType());
  CHECK_EQUAL("SerMap_200", obj2.GetName());

  SerMap sm200 = Object200;
  CHECK(sm200.Valid());
  CHECK_EQUAL(UTL::SER_MAP_REFERENCE, sm200.GetType());
  CHECK_EQUAL("SerMap_200", sm200.GetName());

  obj2 = obj;
  CHECK(obj2.Valid());
  CHECK_EQUAL(OBJ_SERMAP, obj2.GetType());
  CHECK_EQUAL("SerMap_1",   obj2.GetName());
}

TEST(iterartor_pin_site_sermap)
{
    SerMapIter it("SerMap_0");
    SerMapIter it_1("SerMap_1");
    int expectVal = 1;
    char expectExprVal[2];
    for (it.Begin(); !it.End(); it++) {
        int loopVal = *it;
        CHECK_EQUAL(expectVal, loopVal);
        CHECK(ActiveSites.Valid());
        CHECK_EQUAL(1, ActiveSites.GetNumSites());
        CHECK_EQUAL(true, CheckIter(loopVal));
        CHECK_EQUAL(true, CheckIterSupport(loopVal));
        SiteIter site_iter;
        for (site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
            SITE curSite = site_iter.GetValue();
            if (loopVal <= 2)
                CHECK_EQUAL(curSite, (SITE) 1);
            else if (loopVal <= 4)
                CHECK_EQUAL(curSite, (SITE) 2);
            else if (loopVal <= 6)
                CHECK_EQUAL(curSite, (SITE) 3);
            else if (loopVal <= 8)
                CHECK_EQUAL(curSite, (SITE) 4);
        }
        expectVal++;
        IntM val = it.GetExpressionIntMValue("MyExpression_01");
        CHECK(val.Valid());
        sprintf(expectExprVal, "%d", (loopVal > 4) ? 2 : 1);
        CHECK_EQUAL(expectExprVal, val.GetText());
    }
}


TEST(iterator_site_sermap)
{
    SerMap sm("SerMap_1");
    SerMapIter it(sm);
    int expectVal = 1;
    char expectExprVal[2];
    for (it.Begin(); !it.End(); it++) {
         int loopVal = *it;
         CHECK_EQUAL(expectVal, loopVal);
         CHECK(ActiveSites.Valid());
         CHECK_EQUAL(1, ActiveSites.GetNumSites());
         SiteIter site_iter;
         CHECK_EQUAL(true, CheckIter(loopVal));
         for (site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
             SITE curSite = site_iter.GetValue();
             if (loopVal == 1)
                 CHECK_EQUAL(curSite, (SITE) 1);
             else if (loopVal == 2)
                 CHECK_EQUAL(curSite, (SITE) 2);
             else if (loopVal == 3)
                 CHECK_EQUAL(curSite, (SITE) 3);
             else if (loopVal == 4)
                 CHECK_EQUAL(curSite, (SITE) 4);
         }
         expectVal++;
         IntM val = it.GetExpressionIntMValue("MyExpression_10");
         CHECK(val.Valid());
         sprintf(expectExprVal, "%d", (loopVal < 5) ? 1 : 2);
         CHECK_EQUAL(expectExprVal, val.GetText());
     }
}


TEST(reverse_iterartor_for_reference_sermap)
{
    SerMapIter it("SerMap_200");
    int expectVal = 8;
    char expectExprVal[2];
    for (it.RBegin(); !it.End(); it--) {
        int loopVal = *it;
        CHECK_EQUAL(expectVal, loopVal);
        CHECK(ActiveSites.Valid());
        CHECK_EQUAL(1, ActiveSites.GetNumSites());
        SiteIter site_iter;
        for (site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
            SITE curSite = site_iter.GetValue();
            if (loopVal <= 2)
                CHECK_EQUAL(curSite, (SITE) 1);
            else if (loopVal <= 4)
                CHECK_EQUAL(curSite, (SITE) 2);
            else if (loopVal <= 6)
                CHECK_EQUAL(curSite, (SITE) 3);
            else if (loopVal <= 8)
                CHECK_EQUAL(curSite, (SITE) 4);
        }
        expectVal--;
        IntM val = it.GetExpressionIntMValue("MyExpression_01");
        CHECK(val.Valid());
    	sprintf(expectExprVal, "%d", (loopVal > 4) ? 2 : 1);
        CHECK_EQUAL(expectExprVal, val.GetText());
    }
}

//-----------------------------------------------------------------------------
TEST(EmptySiteIteration)
{
    UTL::Sites sites = ActiveSites;
    sites -= SITE_1;
    sites -= SITE_4;

    RunTime.SetActiveSites(sites); // set active sites to site 2 & 3

    SerMapIter itr("SerMap_1");

    itr.Begin(); CHECK(!itr.End());
    CHECK_EQUAL(SITE_2, ActiveSites);

    ++itr; CHECK(!itr.End());
    CHECK_EQUAL(SITE_3, ActiveSites);

    ++itr; CHECK(itr.End());
    Loadboard *lb =  static_cast<Loadboard *>(TR_FindSymbol("Site4Loadboard", EV_LOADBOARD));
    if (!lb) {
        std::cout << "Cannot find 'Site4Loadboard'" << std::endl;
    } else 
        lb->Destruct();
}


//-----------------------------------------------------------------------------
bool init()
{

    Loadboard *lb = (Loadboard *) TR_FindSymbol("Site4Loadboard", EV_LOADBOARD);
    if (!lb) {
        std::cout << "Cannot find 'Site4Loadboard'" << std::endl;
        return false;
    }
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
    return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("MyLoadboard.uno", init);
