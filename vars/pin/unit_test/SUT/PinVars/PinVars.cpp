// ****************************** Unison ***************************************
// PinVars.cpp
// Unit test code for Pin structured variables
// ****************************** Unison ***************************************

#include <TestProg.hxx>

#include <dev/UTLDriverManager.h>

#include "unit_test_plus_plus/UnitTest++.h"
#include "unit_test/UTL_UnitTestSutMacros.h"
#include <Unison.h>		// global definitions 
#include <utl_PinML.h>
#include <string>
#include "cosmlib/silo/Silo.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace std;

// ***************************************************************************** 
#include <boost/assign/list_of.hpp>

double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

const char *HWName1 = "HW1";
const char *HWName2 = "HW2";
const char *HWName3 = "HW3";
const char *HWName4 = "HW4";
const char *HWName5 = "HW5";
const char *HWName6 = "HW6";
const char *HWName7 = "HW7";
const char *HWName8 = "HW8";
const char *HWName9 = "HW9";
const char *HWName10 = "HW10";
const char *HWName11 = "HW11";
const char *HWName12 = "HW12";

const char *AltHWName1 = "AHW1";
const char *AltHWName2 = "AHW2";

// ***************************************************************************** 

static void StuffDriverLU(UTL_DRIVER_LOOKUP &LU, const char *hw1, UTL_DRIVER *drv1, 
						const char *hw2 = NULL, UTL_DRIVER *drv2 = NULL,
						const char *hw3 = NULL, UTL_DRIVER *drv3 = NULL)
{
    LU.clear();
    int max = -1;
    int hwt1 = (hw1 != NULL) ? UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(hw1) : -1;
    if (hwt1 > max) max = hwt1;
    int hwt2 = (hw2 != NULL) ? UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(hw2) : -1;
    if (hwt2 > max) max = hwt2;
    int hwt3 = (hw3 != NULL) ? UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(hw3) : -1;
    if (hwt3 > max) max = hwt3;

    if (max >= 0) {
	LU.resize(max + 1);
	if (hwt1 >= 0)
	    LU[hwt1].push_back(drv1);
	if (hwt2 >= 0)
	    LU[hwt2].push_back(drv2);
	if (hwt3 >= 0)
	    LU[hwt3].push_back(drv3);
    }
}

// ***************************************************************************** 

static void PinMLFromResourceStressTest(int *res, int nres)
{
    int cnt1 = 0;
    for (int lp = 0; lp < 100; lp++) {
	PinML p1 = UTL_GetPinMLFromResources(res, nres);
	for (PinMLIter pi1 = p1.Begin(); !pi1.End(); ++pi1) {
	    if ((*pi1).ValidPin())
		cnt1++;
	}
    	const utl_IPinML ip1 = UTL_GetInternalPinML(p1);
    	utl_IPinMLIter ipi1 = ip1.Begin();
    	for (; !ipi1.End(); ipi1++) {
	   int re = (*ipi1).GetResource();
	}
    }
}

TEST(ResourceBasedPinMLTests)
{
    UTL_DRIVER_LOOKUP DRV_LU;
    StuffDriverLU(DRV_LU, HWName1, (UTL_DRIVER *)2, HWName3, (UTL_DRIVER *)3, HWName4, (UTL_DRIVER *)4);

    int Arr1[32];
    int NRes = 0;
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("XRes1_14");
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("XRes1_11");
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("XRes3_6");
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("XRes4_2");
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("XRes1_33");
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("XRes1_22");
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("XRes3_13");
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("XRes4_11");
    PinML p1 = UTL_GetPinMLFromResources(Arr1, NRes);
    CHECK(p1.ValidGroup());
    CHECK(p1.GetNumPins() == NRes);
    PinMLIter pi1;
    int cnt = 0;
    for (pi1 = p1.Begin(); !pi1.End(); ++pi1) {
	CHECK((*pi1).ValidPin());
	CHECK(p1.Find(*pi1) == cnt++);
    }
    pi1 = p1.Begin();
    CHECK((*pi1).GetName() == "XRes1_14");
    CHECK((*pi1).GetName() == UTL_GetPinName(*pi1));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPgidFromPinM(*pi1)));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPinRecFromPinM(*pi1, SITE_1)));
    CHECK((*pi1) == UTL_GetPinMFromPgid(UTL_GetPgidFromPinM(*pi1)));
    ++pi1;
    CHECK((*pi1).GetName() == "XRes1_11");
    CHECK((*pi1).GetName() == UTL_GetPinName(*pi1));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPgidFromPinM(*pi1)));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPinRecFromPinM(*pi1, SITE_1)));
    CHECK((*pi1) == UTL_GetPinMFromPgid(UTL_GetPgidFromPinM(*pi1)));
    ++pi1;
    CHECK((*pi1).GetName() == "XRes3_6");
    CHECK((*pi1).GetName() == UTL_GetPinName(*pi1));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPgidFromPinM(*pi1)));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPinRecFromPinM(*pi1, SITE_1)));
    CHECK((*pi1) == UTL_GetPinMFromPgid(UTL_GetPgidFromPinM(*pi1)));
    ++pi1;
    CHECK((*pi1).GetName() == "XRes4_2");
    CHECK((*pi1).GetName() == UTL_GetPinName(*pi1));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPgidFromPinM(*pi1)));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPinRecFromPinM(*pi1, SITE_1)));
    CHECK((*pi1) == UTL_GetPinMFromPgid(UTL_GetPgidFromPinM(*pi1)));
    ++pi1;
    CHECK((*pi1).GetName() == "XRes1_33");
    CHECK((*pi1).GetName() == UTL_GetPinName(*pi1));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPgidFromPinM(*pi1)));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPinRecFromPinM(*pi1, SITE_1)));
    CHECK((*pi1) == UTL_GetPinMFromPgid(UTL_GetPgidFromPinM(*pi1)));
    ++pi1;
    CHECK((*pi1).GetName() == "XRes1_22");
    CHECK((*pi1).GetName() == UTL_GetPinName(*pi1));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPgidFromPinM(*pi1)));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPinRecFromPinM(*pi1, SITE_1)));
    CHECK((*pi1) == UTL_GetPinMFromPgid(UTL_GetPgidFromPinM(*pi1)));
    ++pi1;
    CHECK((*pi1).GetName() == "XRes3_13");
    CHECK((*pi1).GetName() == UTL_GetPinName(*pi1));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPgidFromPinM(*pi1)));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPinRecFromPinM(*pi1, SITE_1)));
    CHECK((*pi1) == UTL_GetPinMFromPgid(UTL_GetPgidFromPinM(*pi1)));
    ++pi1;
    CHECK((*pi1).GetName() == "XRes4_11");
    CHECK((*pi1).GetName() == UTL_GetPinName(*pi1));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPgidFromPinM(*pi1)));
    CHECK((*pi1).GetName() == UTL_GetPinName(UTL_GetPinRecFromPinM(*pi1, SITE_1)));
    CHECK((*pi1) == UTL_GetPinMFromPgid(UTL_GetPgidFromPinM(*pi1)));

    utl_IPinML ip2 = UTL_GetIPinMLFromResources(Arr1, NRes);
    CHECK(ip2.GetNumPins() == NRes);
    const utl_IPinML ip1 = UTL_GetInternalPinML(p1);
    utl_IPinMLIter ipi1 = ip1.Begin();
    utl_IPinMLIter ipi2 = ip2.Begin();
    for (; !ipi1.End(); ipi1++, ipi2++)
	CHECK((*ipi1) == (*ipi2));
    Sites save = ActiveSites;
    for (SiteIter si1 = save.Begin(); !si1.End(); ++si1) {
	RunTime.SetActiveSites(*si1);
	for (ipi2 = ip2.Begin(); !ipi2.End(); ipi2++)
	    CHECK((*ipi2).GetSite() == *si1);
    }
    RunTime.SetActiveSites(save);

    int ndrivers1 = UTL_CheckDriverPinCache(p1, 0, DRV_LU, "drv");		// verify resource based group works with driver interface
    CHECK(ndrivers1 == 3);
    const UTL_PIN2DRIVER_LIST &dlist1 = UTL_GetDriverList(p1, 0);
    CHECK(dlist1.size() == 3);

    UTL_PinResDef Arr2[32];
    cnt = 0;
    for (ipi2 = ip2.RBegin(); !ipi2.End(); ipi2--) {
	Arr2[cnt] = *ipi2;
	int offs = NRes - cnt - 1;
	Arr2[cnt].Site = SITE(SITE_1 + (offs & 3));
	Arr2[cnt++].PinIndex = offs >> 2;
    }
    utl_IPinML ip3 = UTL_GetIPinMLFromResources(Arr2, NRes);
    CHECK(ip3.GetNumPins() == (NRes / 4));
    ipi2 = ip2.Begin();
    ipi1 = ip3.Begin();
    cnt = 0;
    for (; !ipi1.End(); ipi1++, ipi2++) {
	CHECK((*ipi1).GetResource() == (*ipi2).GetResource());
	CHECK((*ipi1).GetSite() == (SITE_1 + (cnt & 3)));
	CHECK((*ipi1).GetPinIndex() == (cnt >> 2));
	/*cout << (*ipi1).GetResource() << ","
	     << (*ipi1).GetSite() << ","
	     << (*ipi1).GetPinIndex() << endl;*/
	cnt++;
    }
    int ngroups = EV_Pgid::NumGroups();
    PinMLFromResourceStressTest(Arr1, NRes);
    int pgid_delta = EV_Pgid::NumGroups() - ngroups;
    CHECK(pgid_delta == 0);
}

TEST(PhxRsrc)
{
    UTL_DRIVER_LOOKUP DRV_LU;
    StuffDriverLU(DRV_LU, HWName11, (UTL_DRIVER *)1);
    StuffDriverLU(DRV_LU, HWName12, (UTL_DRIVER *)1);

    int Arr1[4];
    int NRes = 0;
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("DD1096_32_576");
    Arr1[NRes++] = UTL_RESOURCE_MANAGER::instance() -> GetResource("DD1096_32_578");
    PinML p1 = UTL_GetPinMLFromResources(Arr1, NRes);
    CHECK(p1.ValidGroup());
    CHECK(p1.GetNumPins() == NRes);
    /* The following section checks that we can obtain the testerbus resource from the PinML */
    PinML p2("DDBUS");
    utl_IPinML ip2 = UTL_GetInternalPinML(p2); // Get the IPinML for the full bus (4 pins * 4 sites)
    CHECK(ip2.GetNumPins() == 4);
    LTXC::Core::Resource ip2rsrc(ip2.GetFilteredTesterBusResource());
    LTXC::Cosmos::BitMask bm1("256-271"); // Bit mask for full bus
    LTXC::Cosmos::BitMask bm2("256-267"); // Bit mask for lower 3 pins
    LTXC::Cosmos::BitMask bm3("260-271"); // Bit mask for upper 3 pins
    LTXC::Cosmos::BitMask bm4("260-267"); // Bit mask for middle 2 pins
    CHECK(bm1==ip2rsrc.constructMask());															//	(??)
    PinML p3("DDBUS_1"); // Get PinML for lower 3 pins
    PinML p4("DDBUS_2"); // Get PinML from upper 3 pins
    utl_IPinML ip3 = UTL_GetInternalPinML(p3);
    utl_IPinML ip4 = UTL_GetInternalPinML(p4);
    CHECK(ip3.GetNumPins() == 3);
    CHECK(ip4.GetNumPins() == 3);
    LTXC::Core::Resource ip3rsrc(ip3.GetFilteredTesterBusResource());
    CHECK(bm2==ip3rsrc.constructMask()); // Check resources for lower 3 pins
    LTXC::Core::Resource ip4rsrc(ip4.GetFilteredTesterBusResource());
    CHECK(bm3==ip4rsrc.constructMask()); // Check resources for upper 3 pins
    utl_IPinML::SetPinFilter(ip4); //Check that the PinFilter works on testerbus resources
    ip3rsrc = ip3.GetFilteredTesterBusResource();
    CHECK(bm4==ip3rsrc.constructMask()); // Should be just the middle 2 pins
    utl_IPinML::UnsetFilter(); // Unset filter
    CHECK(bm4==ip3rsrc.constructMask()); // Already obtained resource is NOT modified
    ip3rsrc = ip3.GetFilteredTesterBusResource();
    CHECK(bm2==ip3rsrc.constructMask()); // Must re-obtain the resource to get filter changes
}

extern "C" const char * UTL_SvGuiToolTip(const hdr_handle * ihd);

TEST(ToolTip)
{
    PinML g1("Fakes");
    PinMLIter it;

    std::vector<std::string> strings = boost::assign::list_of 
        ("Fake11\n       1: XRes5_0\n       2: XRes5_1\n       3: XRes5_2\n       4: XRes5_3")
        ("Fake12\n       1: XRes5_4\n       2: XRes5_5\n       3: XRes5_6\n       4: XRes5_7")
        ("Fake21\n       1: XRes6_0\n       2: XRes6_1\n       3: XRes6_2\n       4: XRes6_3")
        ("Fake22\n       1: XRes6_4\n       2: XRes6_5\n       3: XRes6_6\n       4: XRes6_7")
        ("Fake31\n       1: XRes7_0\n       2: XRes7_1\n       3: XRes7_2\n       4: XRes7_3")
        ("Fake32\n       1: XRes7_4\n       2: XRes7_5\n       3: XRes7_6\n       4: XRes7_7")
        ("Fake41\n       1: XRes8_0\n       2: XRes8_1\n       3: XRes8_2\n       4: XRes8_3")
        ("Fake42\n       1: XRes8_4\n       2: XRes8_5\n       3: XRes8_6\n       4: XRes8_7")
        ("Fake51\n       1: XRes9_0\n       2: XRes9_1\n       3: XRes9_2\n       4: XRes9_3")
        ("Fake52\n       1: XRes9_4\n       2: XRes9_5\n       3: XRes9_6\n       4: XRes9_7");

    int count = 0;
    for (it = g1.Begin(); !it.End(); ++it,++count)
    {
        PinM pin = *it;
	CHECK(pin.ValidPin());
        std::string tip = UTL_SvGuiToolTip(reinterpret_cast<const hdr_handle *>(&pin));
        CHECK_EQUAL(strings[count],tip);
    }
}

TEST(SPR151929)
{
    PinML g1;
    g1 += "Fake11";
    PinMLIter it = g1.Begin();
    g1 += "Fake12";
    CHECK(it.End());

    it = g1.Begin();
    size_t count = 0;
    for (; !it.End(); ++it)
         ++count;
        
    CHECK_EQUAL(2,count);

    it = g1.Begin();
    g1 -= "Fake11";
    CHECK(it.End());

    it = g1.RBegin();
    count = 0;
    for (; !it.REnd(); --it)
         ++count;
        
    CHECK_EQUAL(1,count);

    g1 += "Fake21";
    g1 += "Fake22";

    
    const utl_StdHdr & hdr = reinterpret_cast<const utl_StdHdr&>(g1);
    CHECK(hdr.IsValid());
    const utl_PinML * ptr = static_cast<const utl_PinML*>(hdr.RD.GetPtr());
    CHECK(ptr);
    CHECK_EQUAL("Fake12 + Fake21 + Fake22",ptr->GetExprText());
}

TEST(SPR182160)
{
    UTL::PinML pinML(UTL_VOID);
    CHECK(!pinML.Valid());
    pinML = "Fake11";
    CHECK(pinML.Valid());

    UTL::PinM pinM(UTL_VOID);
    CHECK(!pinM.Valid());
    pinM = "Fake11";
    CHECK(pinM.Valid());
}

// ***************************************************************************** 

TEST(PinMLDriverTests)
{
    CHECK(UTL_GetPinMLPgidOffset() == EV_GROUP_START);
    UTL_DRIVER_LOOKUP DRV1_LU;
    StuffDriverLU(DRV1_LU, HWName2, (UTL_DRIVER *)1);			// test single
    UTL_DRIVER_LOOKUP DRV2_LU;
    StuffDriverLU(DRV2_LU, HWName1, (UTL_DRIVER *)2, HWName3, (UTL_DRIVER *)3, HWName4, (UTL_DRIVER *)4);	// test triple
    UTL_DRIVER_LOOKUP DRV3_LU;
    StuffDriverLU(DRV3_LU, HWName2, (UTL_DRIVER *)5, HWName1, (UTL_DRIVER *)6, HWName4, (UTL_DRIVER *)5);	// test redundant

    int NSites = 0;
    const SITE *Sites = utl_Sites::GetLoadedSites(NSites);

    PinML hw1g = "Addr";
    int hwt1 = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName1);
    PinML hw2g; hw2g += "Data";
    int hwt2 = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName2);
    PinML hw3g = "Clk";
    int hwt3 = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName3);
    PinML hw4g = "Ena";
    int hwt4 = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName4);
    int hwt5 = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName5);
    int hwt6 = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName6);

    PinML hw134g = hw1g + hw3g + hw4g;
    PinML hw124g = hw1g + hw2g + hw4g;

    utl_IPinML ihw1g = UTL_GetInternalPinML(hw1g);
    CHECK(ihw1g.GetNumPins() == hw1g.GetNumPins());		// GetNumPins method
    utl_HWAttr attr1 = ihw1g.GetAllTypes();			// GetAllTypes method
    CHECK(attr1.GetNumHWTypes() == 1);
    CHECK(attr1.Contains(hwt1));				// Contains hw_type method
    CHECK(attr1 == ihw1g.GetHWTypes());				// GetHWTypes method (filter)
    int npins = ihw1g.GetNumPins();
    int ii = 0;
    for (ii = 0; ii < npins; ii++)
	CHECK(ihw1g.GetHWTypes(ii) == attr1);			// GetHWTypes pin_index method
    for (ii = 0; ii < NSites; ii++)
	CHECK(ihw1g.GetHWTypes(Sites[ii]) == attr1);		// GetHWTypes site method

						// iterators
						// ihw1g has a single hardware type so iterator should return every location possible for algorithm
    int res1 = ihw1g.GetPinRec(SITE_1, 0).GetResource();
    utl_IPinMLIter it1;
    int cnt = 0;
    for (it1 = ihw1g.Begin(); !it1.End(); it1++) {			// Normal iterator
	CHECK(*it1 == ihw1g.GetPinRec(SITE(SITE_1 + (cnt % NSites)), cnt / NSites));
	CHECK((*it1).GetHardwareType() == hwt1);
	CHECK((*it1).GetResource() == (res1 + cnt));
	CHECK((*it1).GetPinIndex() == (cnt / NSites));
	CHECK((*it1).GetSite() == SITE(SITE_1 + (cnt % NSites)));
	cnt++;
    }
    CHECK(cnt == (npins * NSites));
    cnt = 0;
    for (it1 = ihw1g.Begin(SITE_2); !it1.End(); it1++) {		// BySite iterator
	CHECK((*it1).GetSite() == SITE_2);
	CHECK((*it1).GetPinIndex() == cnt);
	cnt++;
	if (cnt > npins)
	    break;
    }
    CHECK(cnt == npins);
    cnt = 0;
    for (it1 = ihw1g.Begin(1); !it1.End(); it1++) {			// ByIndex iterator
	CHECK((*it1).GetPinIndex() == 1);
	CHECK((*it1).GetSite() == (SITE_1 + cnt));
	cnt++;
	if (cnt > NSites)
	    break;
    }
    CHECK(cnt == NSites);
    cnt = 0;
    for (it1 = ihw1g.Begin(NO_SITES); !it1.End(); it1++) {		// ByPin iterator
	CHECK((*it1).GetSite() == SITE_1);
	CHECK((*it1).GetPinIndex() == cnt);
	cnt++;
	if (cnt > npins)
	    break;
    }
    CHECK(cnt == npins);

    cnt = npins * NSites - 1;
    for (it1 = ihw1g.RBegin(); !it1.End(); it1--) {			// Normal iterator
	CHECK(*it1 == ihw1g.GetPinRec(SITE(SITE_1 + (cnt % NSites)), cnt / NSites));
	cnt--;
	if (cnt < -1)
	    break;
    }
    CHECK(cnt == -1);
    cnt = npins - 1;
    for (it1 = ihw1g.RBegin(SITE_2); !it1.End(); it1--) {		// BySite iterator
	CHECK((*it1).GetSite() == SITE_2);
	CHECK((*it1).GetPinIndex() == cnt);
	cnt--;
	if (cnt < -1)
	    break;
    }
    CHECK(cnt == -1);
    cnt = NSites - 1;
    for (it1 = ihw1g.RBegin(npins - 2); !it1.End(); it1--) {			// ByIndex iterator
	CHECK((*it1).GetPinIndex() == (npins - 2));
	CHECK((*it1).GetSite() == (SITE_1 + cnt));
	cnt--;
	if (cnt < -1)
	    break;
    }
    CHECK(cnt == -1);
    cnt = npins - 1;
    for (it1 = ihw1g.RBegin(NO_SITES); !it1.End(); it1--) {		// ByPin iterator
	CHECK((*it1).GetSite() == SITE(SITE_1 + NSites - 1));
	CHECK((*it1).GetPinIndex() == cnt);
	cnt--;
	if (cnt < -1)
	    break;
    }
    CHECK(cnt == -1);

						// driver stuff
    int ndrivers1 = UTL_CheckDriverPinCache(hw2g, 0, DRV1_LU, "drv1");
    CHECK(ndrivers1 == 1);
    const UTL_PIN2DRIVER_LIST &dlist1 = UTL_GetDriverList(hw2g, 0);
    CHECK(dlist1.size() == 1);
    for (ii = 0; ii < dlist1.size(); ii++) {
	CHECK(dlist1[ii].Driver == (UTL_DRIVER *)1);
	CHECK(dlist1[ii].Pins.GetNumPins() == hw2g.GetNumPins());
	CHECK(dlist1[ii].Pins.GetHWTypes().GetNumHWTypes() == 1);
    }
    int ndrivers2 = UTL_CheckDriverPinCache(hw134g, 1, DRV2_LU, "drv2");
    CHECK(ndrivers2 == 3);
    const UTL_PIN2DRIVER_LIST &dlist2 = UTL_GetDriverList(hw134g, 1);
    CHECK(dlist2.size() == 3);
    for (ii = 0; ii < dlist2.size(); ii++) {
	CHECK(dlist2[ii].Driver == reinterpret_cast<UTL_DRIVER *>(ii + 2));	// depends on order of pins in group
	CHECK(dlist2[ii].Pins.GetNumPins() == hw134g.GetNumPins());
	CHECK(dlist2[ii].Pins.GetHWTypes().GetNumHWTypes() == 1);
    }
    int ndrivers3 = UTL_CheckDriverPinCache(hw124g, 2, DRV3_LU, "drv3");
    CHECK(ndrivers3 == 2);
    const UTL_PIN2DRIVER_LIST &dlist3 = UTL_GetDriverList(hw124g, 2);
    CHECK(dlist3.size() == 2);
    for (ii = 0; ii < dlist3.size(); ii++) {
	CHECK(dlist3[ii].Driver == reinterpret_cast<UTL_DRIVER *>(6 - ii));	// depends on order of pins in group
	CHECK(dlist3[ii].Pins.GetNumPins() == hw124g.GetNumPins());
	CHECK(dlist3[ii].Pins.GetHWTypes().GetNumHWTypes() == (1 + ii));
    }

						// check driver stuff with incremental
    int npins_data = hw2g.GetNumPins();
    hw2g -= "Data2";
    CHECK(hw2g.GetNumPins() == (npins_data - 1));
    ndrivers1 = UTL_CheckDriverPinCache(hw2g, 0, DRV1_LU, "drv1");
    CHECK(ndrivers1 == 1);
    const UTL_PIN2DRIVER_LIST &dlist1b = UTL_GetDriverList(hw2g, 0);
    CHECK(dlist1b.size() == 1);
    for (ii = 0; ii < dlist1b.size(); ii++) {
        CHECK(dlist1b[ii].Driver == (UTL_DRIVER *)1);
        CHECK(dlist1b[ii].Pins.GetNumPins() == hw2g.GetNumPins());
        CHECK(dlist1b[ii].Pins.GetHWTypes().GetNumHWTypes() == 1);
    }

    utl_IPinML ihw2g = UTL_GetInternalPinML(hw2g);
    CHECK(ihw2g.GetNumPins() == hw2g.GetNumPins());		// GetNumPins method
    utl_HWAttr attr2 = ihw2g.GetAllTypes();			// GetAllTypes method
    CHECK(attr2.GetNumHWTypes() == 1);
    CHECK(attr2.Contains(hwt2));				// Contains hw_type method
    CHECK(attr2 == ihw2g.GetHWTypes());				// GetHWTypes method (filter)
    npins = ihw2g.GetNumPins();
    for (ii = 0; ii < npins; ii++)
	CHECK(ihw2g.GetHWTypes(ii) == attr2);			// GetHWTypes pin_index method
    for (ii = 0; ii < NSites; ii++)
	CHECK(ihw2g.GetHWTypes(Sites[ii]) == attr2);		// GetHWTypes site method
    cnt = 0;
    int off = 0;
    int res2 = ihw2g.GetPinRec(SITE_1, 0).GetResource();
    utl_IPinMLIter it2;
    for (it2 = ihw2g.Begin(); !it2.End(); it2++) {
	CHECK(*it2 == ihw2g.GetPinRec(SITE(SITE_1 + (cnt % NSites)), cnt / NSites));
	CHECK((*it2).GetHardwareType() == hwt2);
	CHECK((*it2).GetResource() == (res2 + cnt + off));
	CHECK((*it2).GetPinIndex() == (cnt / NSites));
	CHECK((*it2).GetSite() == SITE(SITE_1 + (cnt % NSites)));
	cnt++;
	if (((cnt / NSites) == 1) && ((cnt % NSites) == 0))	// the second pin was removed as part of this test
	    off += NSites;
   	utl_PinSRec trec = UTL_GetPinRecFromPgid((*it2).GetPgid(), (*it2).GetSite());
	CHECK(trec.GetResource() >= 0);
	CHECK((*it2).GetPgid() == trec.GetPgid());
	CHECK(trec.GetResourceName().Length() > 0);
    }
								// test utl_IPinML filter
    npins_data = hw2g.GetNumPins();
    cnt = 0;
    off = 0;
    for (int zz = 0; zz < npins_data; zz++) {
	utl_IPinML::SetPinFilter(UTL_GetInternalPinML(hw2g[zz]));
	cnt = 0;
	for (it2 = ihw2g.Begin(); !it2.End(); it2++) {
	    CHECK(*it2 == ihw2g.GetPinRec(SITE(SITE_1 + (cnt % NSites)), zz));
	    CHECK((*it2).GetHardwareType() == hwt2);
	    CHECK((*it2).GetPinIndex() == zz);
	    CHECK((*it2).GetSite() == SITE(SITE_1 + (cnt % NSites)));
	    cnt++;
	}
	utl_IPinML::UnsetFilter();
    }
    
    cnt = 0;
    off = 0;
    for (it2 = ihw2g.Begin(); !it2.End(); it2++) {		// recheck after filtering is shut off
	CHECK(*it2 == ihw2g.GetPinRec(SITE(SITE_1 + (cnt % NSites)), cnt / NSites));
	CHECK((*it2).GetHardwareType() == hwt2);
	CHECK((*it2).GetResource() == (res2 + cnt + off));
	CHECK((*it2).GetPinIndex() == (cnt / NSites));
	CHECK((*it2).GetSite() == SITE(SITE_1 + (cnt % NSites)));
	cnt++;
	if (((cnt / NSites) == 1) && ((cnt % NSites) == 0))	// the second pin was removed as part of this test
	    off += NSites;
    }

    utl_IPinML ihw4g = UTL_GetInternalPinML(hw4g);
    utl_HWAttr attr4 = ihw4g.GetValidationTypes(0);
    CHECK(attr4.GetNumHWTypes() == 2);
    CHECK(attr4.Contains(hwt1) == false);
    CHECK(attr4.Contains(hwt2) == false);
    CHECK(attr4.Contains(hwt3) == false);
    CHECK(attr4.Contains(hwt4) == false);
    CHECK(attr4.Contains(hwt5) == true);
    CHECK(attr4.Contains(hwt6) == true);
}

// ***************************************************************************** 

TEST(NullPinTests)
{
    int all_hwt[6];
    all_hwt[0] = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName1);
    all_hwt[1] = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName2);
    all_hwt[2] = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName3);
    all_hwt[3] = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName4);
    all_hwt[4] = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName5);
    all_hwt[5] = UTL_RESOURCE_MANAGER::instance() -> GetHardwareType(HWName6);
    int NSites = 0;
    const SITE *Sites = utl_Sites::GetLoadedSites(NSites);

    PinML g1 = "Null";
    CHECK(g1.Valid());

    utl_IPinML ig1 = UTL_GetInternalPinML(g1);
    CHECK(ig1.GetNumPins() == g1.GetNumPins());			// GetNumPins method
    utl_HWAttr attr1 = ig1.GetAllTypes();			// GetAllTypes method
    CHECK(attr1.GetNumHWTypes() == 1);
    int ii = 0;
    for (ii = 0; ii < sizeof(all_hwt)/sizeof(int); ii++) {
    	CHECK(attr1.Contains(all_hwt[ii]) == false);			// Contains hw_type method, should not match any valid hw_type
    }
    int npins = ig1.GetNumPins();
    for (ii = 0; ii < npins; ii++)
	CHECK(ig1.GetHWTypes(ii) == attr1);			// GetHWTypes pin_index method
    for (ii = 0; ii < NSites; ii++)
	CHECK(ig1.GetHWTypes(Sites[ii]) == attr1);		// GetHWTypes site method

    utl_IPinMLIter it1;
    int cnt = 0;
    for (it1 = ig1.Begin(); !it1.End(); it1++) 			// Normal iterator
	cnt++;
    CHECK(cnt == 64);
    ig1.DisableInvalidPins();
    cnt = 0;
    for (it1 = ig1.Begin(); !it1.End(); it1++) 			// Normal iterator
	cnt++;
    CHECK(cnt == 0);
    ig1.EnableInvalidPins();
    cnt = 0;
    for (it1 = ig1.Begin(); !it1.End(); it1++) 			// Normal iterator
	cnt++;
    CHECK(cnt == 64);
    for (ii = 0; ii < sizeof(all_hwt)/sizeof(int); ii++) {
	cnt = 0;
	ig1.SetFilter(utl_HWAttr(all_hwt[ii]));
    	for (it1 = ig1.Begin(); !it1.End(); it1++) 		// Normal iterator
	    cnt++;
	CHECK(cnt == 0);
    }

						// try a combination of NullPins and regular pins
    PinML g2 = g1 + PinML("Addr");
    CHECK(g2.Valid());

    utl_IPinML ig2 = UTL_GetInternalPinML(g2);
    CHECK(ig2.GetNumPins() == g2.GetNumPins());			// GetNumPins method
    utl_HWAttr attr2 = ig2.GetAllTypes();			// GetAllTypes method
    CHECK(attr2.GetNumHWTypes() == 2);

    utl_IPinMLIter it2;
    cnt = 0;
    for (it2 = ig2.Begin(); !it2.End(); it2++) 			// Normal iterator
	cnt++;
    CHECK(cnt == 128);
    ig2.DisableInvalidPins();
    cnt = 0;
    for (it2 = ig2.Begin(); !it2.End(); it2++) 			// Normal iterator
	cnt++;
    CHECK(cnt == 64);
    ig2.EnableInvalidPins();
    cnt = 0;
    for (it2 = ig2.Begin(); !it2.End(); it2++) 			// Normal iterator
	cnt++;
    CHECK(cnt == 128);
}

TEST(IntersectionCrash)
{
    // This test will cause the program to hang on exit if the code is not working properly
    {
        PinML g1,g2;
        g1 += "Clk";
        g2 += "HighPgid";
        g2 += "Clk";
        g1 *= g2;
    }

}

struct DynInfoStruct {
    const char *Name;
    const char *Res[4];
    int NValidRes;
};
struct DynInfoStruct DynInfo[] = {
   { "Dyn1",	{ "XARes1_1", "XARes1_3", "XARes1_5", "XARes1_7" }, 4 },
   { "Dyn2",	{ "XARes2_1", "XARes2_3", "XARes2_5", "XARes2_7" }, 4 },
   { "Dyn3",	{ "XARes1_2", "XARes2_4", "XARes1_6", "XARes2_8" }, 4 },
   { "Dyn4",	{ "XARes2_2", "XARes1_4", "XARes2_6", "XARes1_8" }, 4 },
   { "Dyn5",	{ "", "XARes1_9", "XARes1_10", "XARes1_11" }, 3 },
   { "Dyn6",	{ "XARes2_12", "XARes2_13", "", "" }, 2 }
};

void GenDynGroup(PinM &Pin, const DynInfoStruct &Info, int &Len)
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    std::vector<int> res(5, -1);
    for (int ii = 0; ii < 4; ii++) {
	if (strlen(Info.Res[ii]) > 0) {
	    res[ii + 1] = RM -> GetResource(Info.Res[ii]);
	    Len++;
	}
    }
   Pin = UTL_AllocateDynamicPin(Info.Name, res);
}

bool UpdateDynGroup(PinM &Pin, const DynInfoStruct &Info)
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    std::vector<int> res(5, -1);
    for (int ii = 0; ii < 4; ii++) {
	if (strlen(Info.Res[ii]) > 0) {
	    res[ii + 1] = RM -> GetResource(Info.Res[ii]);
	}
    }
   return UTL_UpdateDynamicPin(Pin, res);
}

int CountValidRes(const PinM &Pin)
{
    PinML temp = Pin;
    utl_IPinML ip = UTL_GetInternalPinML(temp);
    int cnt = 0;
    for (utl_IPinMLIter it1 = ip.Begin(); !it1.End(); ++it1) {
	int res = (*it1).GetResource();
	if (res >= 0)
	    cnt++;
    }
    return cnt;
}

TEST(DynamicPinTest)
{
    int dyn_start = utl_GetFirstResourcePgid();
    int res_start = utl_GetFirstSingleSitePgid();
    int ii = 0;
    for (ii = dyn_start; ii < res_start; ii++) {
	utl_PinMCast pin(ii);
	CHECK(pin.ValidPin() == false);
	CHECK(UTL_IsDynamicPin(pin) == false);
    }

    int NumRecs = sizeof(DynInfo)/sizeof(DynInfo[0]);
    PinML PG1;
    int NRes = 0;
    for (ii = 0; ii < NumRecs; ii++) {
	PinM Pin;
	GenDynGroup(Pin, DynInfo[ii], NRes);
	CHECK(Pin.ValidPin() == true);
	CHECK(UTL_IsDynamicPin(Pin) == true);
    	PG1 += Pin;
    }
    utl_IPinML ip = UTL_GetInternalPinML(PG1);
    int res_cnt = 0;
    int hw_cnt = 0;
    for (utl_IPinMLIter it1 = ip.Begin(); !it1.End(); ++it1) {
	int res = (*it1).GetResource();
	if (res >= 0)
	    res_cnt++;
	int hwtype = (*it1).GetHardwareType();
	if ((hwtype >= 0) && (hwtype < utl_PinSRec::MaxHWType))
	    hw_cnt++;
	if (res >= 0)
	    CHECK((*it1).GetInstance() >= 0);
	int pgid = (*it1).GetPgid();
	CHECK(pgid >= utl_GetFirstResourcePgid());
	CHECK(pgid < utl_GetFirstSingleSitePgid());
	CHECK((*it1).GetPinIndex() >= 0);
	CHECK((*it1).GetPinTypeID() == utl_PinSRec::MaxPinTypeID);
 	SITE site = (*it1).GetSite();
	CHECK(site >= SITE_1);
	CHECK(site <= SITE_4);
    }
    CHECK(res_cnt == NRes);
    CHECK(hw_cnt == NRes);

    for (ii = 0; ii < NumRecs; ii++)
	CHECK(CountValidRes(PG1[ii]) == DynInfo[ii].NValidRes);
    for (ii = 0; ii < NumRecs; ii++)
	CHECK(UpdateDynGroup(PG1[ii], DynInfo[(NumRecs - ii) - 1]) == true);
    for (ii = 0; ii < NumRecs; ii++)
	CHECK(CountValidRes(PG1[ii]) == DynInfo[(NumRecs - ii) - 1].NValidRes);

    for (ii = 0; ii < NumRecs; ii++) {
	CHECK(UTL_IsDynamicPin(PG1[ii]) == true);
        CHECK(UTL_DeallocDynamicPin(PG1[ii]) == true);
	CHECK(UTL_IsDynamicPin(PG1[ii]) == false);
        CHECK(UTL_DeallocDynamicPin(PG1[ii]) == false);
    }

    PG1.Erase();
    NRes = 0;
    for (ii = 0; ii < NumRecs; ii++) {
	PinM Pin;
	GenDynGroup(Pin, DynInfo[ii], NRes);
	CHECK(Pin.ValidPin() == true);
	CHECK(UTL_IsDynamicPin(Pin) == true);
    	PG1 += Pin;
    }
    std::vector<Cosmos::BitMask> threadSite;
    Cosmos::BitMask siteRsrcs("0-3");
    threadSite.push_back(siteRsrcs);
    UTL_CreateChannelBasedPins();			// verify resync works
    for (ii = 0; ii < NumRecs; ii++) {
	CHECK(PG1[ii].ValidPin() == true);
	CHECK(UTL_IsDynamicPin(PG1[ii]) == true);
        CHECK(UTL_DeallocDynamicPin(PG1[ii]) == true);
	CHECK(UTL_IsDynamicPin(PG1[ii]) == false);
        CHECK(UTL_DeallocDynamicPin(PG1[ii]) == false);
    }

							// verify auto renaming works
    vector<PinM> pcache(10);
    vector<int> pgids(10);
    for (ii = 0; ii < pcache.size(); ii++) {
	GenDynGroup(pcache[ii], DynInfo[0], NRes);
	pgids[ii] = utl_PinMCast(pcache[ii]).GetPgid();
    }
    for (ii = 0; ii < pcache.size(); ii++) {
	for (int zz = ii + 1; zz < pcache.size(); zz++) {
	    if (ii != zz) {
		CHECK(pcache[ii].GetName() != pcache[zz].GetName());
	    }
	}
	char buff[128];
	if (ii > 0)
	    sprintf(buff, "%s_%d", DynInfo[0].Name, ii - 1);
	else
	    sprintf(buff, "%s", DynInfo[0].Name);
// cout << "pin name : " << pcache[ii].GetName() << ", S/B " << buff << endl;
	CHECK(pcache[ii].GetName() == buff);
    }
    CHECK(UTL_DeallocDynamicPin(pcache[5]) == true);
    CHECK(UTL_DeallocDynamicPin(pcache[3]) == true);
    CHECK(UTL_DeallocDynamicPin(pcache[1]) == true);		// it uses a stack so we need to go backwards
    GenDynGroup(pcache[1], DynInfo[0], NRes);
    GenDynGroup(pcache[3], DynInfo[0], NRes);
    GenDynGroup(pcache[5], DynInfo[0], NRes);
    for (ii = 0; ii < pcache.size(); ii++) {
	char buff[128];
	if (ii > 0)
	    sprintf(buff, "%s_%d", DynInfo[0].Name, ii - 1);
	else
	    sprintf(buff, "%s", DynInfo[0].Name);
// cout << "pin name : " << pcache[ii].GetName() << ", S/B " << buff << endl;
	CHECK(pcache[ii].GetName() == buff);
	CHECK(utl_PinMCast(pcache[ii]).GetPgid() == pgids[ii]);
    }
}

TEST(DynamicPinValidatatorTest)
{
    utl_DynamicPinValidator& DynamicPinValidator = utl_DynamicPinValidator::getInstance();
    CHECK(DynamicPinValidator.GetValidationContext() == false);

    // Try to set Active Section before setting Validation Context
    //cout << "-- 1 error expected --" << endl;
    DynamicPinValidator.SetActiveSection(5);

    // Just double checking the Validation Status after deliberately setting to false
    DynamicPinValidator.SetValidationContext(false);
    CHECK(DynamicPinValidator.GetValidationContext() == false);

    // Try to set Validation Context with insufficient data
    //cout << "-- 6 errors expected --" << endl;
    DynamicPinValidator.SetValidationContext(true);
    DynamicPinValidator.SetValidationContext(true, -1);
    DynamicPinValidator.SetValidationContext(true, 5);
    DynamicPinValidator.SetValidationContext(true, 5, "CTest");
    DynamicPinValidator.SetValidationContext(true, 5, "CTest", 3);
    std::vector<const char*> sectionNames;   
    DynamicPinValidator.SetValidationContext(true, 5, "CTest", 3, sectionNames);

    // OK now there is enough data to set Validation Context.  Should succeed now...
    const char *section1("SectionA");
    const char *section2("SectionB");
    const char *section3("SectionC");
    sectionNames.push_back(section1);
    sectionNames.push_back(section2);
    sectionNames.push_back(section3);
    DynamicPinValidator.SetValidationContext(true, 5, "CTest", 3, sectionNames);
    CHECK(DynamicPinValidator.GetValidationContext() == true);

    // Set ActiveSection to SectionA
    DynamicPinValidator.SetActiveSection(0);

    // Start TestGroup TG3 in SectionA and submit Digital Setup pins
    PinML addrPins = "Addr";
    PinML clkPins = "Clk";
    DynamicPinValidator.StartTestGroup("TG3", addrPins);
    CHECK(DynamicPinValidator.IsPinInContext(addrPins) == true);
    CHECK(DynamicPinValidator.IsPinInContext(clkPins) == false);

    // Switch to SectionB.  This section does not have any Digital Setup Object
    DynamicPinValidator.SetActiveSection(1);
    PinML emptyPinML;
    DynamicPinValidator.StartTestGroup("TG1", emptyPinML);   

    // Validate with non-overlapping pins        
    DynamicPinValidator.ValidatePins(clkPins, "", false);
    CHECK(DynamicPinValidator.IsPinInContext(clkPins) == true);

    // Validate with overlapping pins.  Try to use pins currently in-use by SectionA
    //cout << "-- 1 error expected --" << endl;
    DynamicPinValidator.ValidatePins(addrPins, "", false);
    CHECK(DynamicPinValidator.IsPinInContext(addrPins) == false);

    // Switch to SectionC.
    DynamicPinValidator.SetActiveSection(2);
    PinML enaPins = "Ena";
    DynamicPinValidator.StartTestGroup("TG2", enaPins);   
    
    // End TG3 in SectionA (which also release the pins)
    DynamicPinValidator.SetActiveSection(0);
    DynamicPinValidator.EndTestGroup();

    // Try again..  This time SectionB should be able to reuse pins released by SectionA
    //cout << "-- 1 error expected --" << endl;
    DynamicPinValidator.SetActiveSection(1);
    DynamicPinValidator.ValidatePins(addrPins, "", false);
    CHECK(DynamicPinValidator.IsPinInContext(addrPins) == true);

    // Validate 2nd set of pins for API.
    PinML dataPins = "Data";
    DynamicPinValidator.ValidatePins(dataPins, "", false);   

    // Try to start another Test Group in SectionA with Digital Setup pins currently in use by SectionB APIs
    //cout << "-- 1 error expected --" << endl;
    DynamicPinValidator.SetActiveSection(0);
    PinML mixedPins = "Addr";
    mixedPins += "Ena";
    DynamicPinValidator.StartTestGroup("TG2", mixedPins);
    CHECK(DynamicPinValidator.IsPinInContext(addrPins) == false);

    // Reset Validation Context
    // EndTestGroup() was not called for SectionB, still all bitsets are cleared
    DynamicPinValidator.SetValidationContext(false);

    // Try to EndTestGroup for SectionB now... 
    //cout << "-- 1 error expected --" << endl;
    DynamicPinValidator.EndTestGroup();
}

// ***************************************************************************** 

int GenerateResources(const char *res_name, int num_res, const char *hw_name, int resOffset)
{
    if ((res_name != NULL) && (hw_name != NULL) && (num_res > 0)) {
	char buff[128];
   	UTL_RESOURCE_DESCRIPTOR *desc = new UTL_RESOURCE_DESCRIPTOR(res_name, num_res, 1, resOffset );
	int hw_type = UTL_RESOURCE_MANAGER::instance() -> RegisterHardwareType(hw_name);

	desc->SetPrefix ( "DP" );

	UTL_RESOURCE_BOARD_INFO	boardInfo;
	boardInfo.HardwareType 	= hw_type;
	boardInfo.BoardName 	= hw_name;
	boardInfo.PartNumber 	= "999-1234";
	boardInfo.Revision   	= "AB";
	boardInfo.MinVariation  = 0;
	boardInfo.MaxVariation  = 999;
	desc->AddHardwareType( hw_type, boardInfo );

    	UTL_RESOURCE_MANAGER::instance() -> RegisterDescriptor(desc);
    	int res_type = UTL_RESOURCE_MANAGER::instance() -> GetResourceType(res_name);
	int first_res = UTL_RESOURCE_MANAGER::instance() -> GetFirstResource(res_type);
	return first_res;
    }
    return -1;
}

void ShowRes(const char *name)
{
    int len = strlen(name);
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    int ndesc = mgr -> GetDescriptorNum();
    utl_PgidByResource.resize(mgr -> GetMaxResource() + 1, -1);
    for (int di = 0; di < ndesc; di++) {
        UTL_RESOURCE_DESCRIPTOR *desc = mgr -> GetDescriptorByIndex(di);
        if (desc != NULL) { 
	  if (strncmp(desc -> GetResourceTypeName(), name, len) == 0) {
            int numr = desc -> GetResourceNum();
            for (int ii = 0; ii < numr; ii++) {
                int res = desc -> GetResource(ii);
                if (res != UTL_NULL_RESOURCE) {
                    const char *rname = desc -> GetResourceNameFromInstance(ii); 
		    fprintf(stdout, "Res %s\n", rname);
		}
	   }
  	  }
	}
    }
}

bool SetupSitesAndPins()
{
    EV_CURTP->GetOverallLoadedSites().SetSite(ev_SiteNumber(1));
    EV_CURTP->GetOverallLoadedSites().AddSite(ev_SiteNumber(2));
    EV_CURTP->GetOverallLoadedSites().AddSite(ev_SiteNumber(3));
    EV_CURTP->GetOverallLoadedSites().AddSite(ev_SiteNumber(4));
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);
    std::vector<Cosmos::BitMask> threadSite;
    Cosmos::BitMask siteRsrcs("0-3");
    threadSite.push_back(siteRsrcs);
						// create some fake resources and HW types
    int localPgid = EV_GROUP_END+1;
    UTL_ResetDUTPins();
    UTL_UnitTestAddBus("Addr", localPgid++, 16, 0, GenerateResources("XRes1", 64, HWName1, 0), 4);
    UTL_UnitTestAddBus("Data", localPgid++, 16, 16, GenerateResources("XRes2", 64, HWName2, 0), 4);
    UTL_UnitTestAddBus("Clk", localPgid++, 2, 32, GenerateResources("XRes3", 16, HWName3, 0), 4);
    int base_chan = GenerateResources("XRes4", 96, HWName4, 0);
    UTL_UnitTestAddBus("Ena", localPgid++, 2, 34, base_chan, 4);
    UTL_UnitTestAddBus("Null", localPgid++, 16, 36, base_chan + 34, ~4);
    UTL_UnitTestAddGroup("AllPins", localPgid++, 0, 35);
    UTL_UnitTestAddBus("Fake1", localPgid++, 2, 52, GenerateResources("XRes5", 16, HWName7, 0), 4);
    UTL_UnitTestAddBus("Fake2", localPgid++, 2, 54, GenerateResources("XRes6", 16, HWName8, 0), 4);
    UTL_UnitTestAddBus("Fake3", localPgid++, 2, 56, GenerateResources("XRes7", 16, HWName9, 0), 4);
    UTL_UnitTestAddBus("Fake4", localPgid++, 2, 58, GenerateResources("XRes8", 16, HWName10, 0), 4);
    UTL_UnitTestAddGroup("Fakes", localPgid++, 52, 59);
    int arr2[2];
    arr2[0] = UTL_RESOURCE_MANAGER::instance() -> RegisterHardwareType(HWName5);
    arr2[1] = UTL_RESOURCE_MANAGER::instance() -> RegisterHardwareType(HWName6);
    UTL_AddValidationTypes("Ena", arr2, 2);

    UTL_UnitTestAddBus("HighPgid", localPgid++, 1, 120, base_chan+52, 4);
    GenerateResources("XARes1", 32, AltHWName1, 0);
    GenerateResources("XARes2", 32, AltHWName2, 0);

    //    int chans = GenerateResources("DD1096_32", 2, HWName11, 576);
    UTL_UnitTestAddBus("DDBUS", localPgid++, 4, 60, GenerateResources("Slot6.DP", 16, HWName11, 0), 4);
    UTL_UnitTestAddGroup("DDBUS_1", localPgid++, 60, 62);
    UTL_UnitTestAddGroup("DDBUS_2", localPgid++, 61, 63);
    UTL_UnitTestAddBus("DDRESBUS", localPgid++, 4, 64, GenerateResources("DD1096_32", 16, HWName12, 576), 4);
    //    UTL_AddDUTPin("BoardHW0", 128, &chans, 1);

    UTL_CreateChannelBasedPins();
    return true;
}

	void parseConfigFile(std::string configFilename, Core::TesterBusIf::InstrumentIDMap &instrIDs) {
		// parse option -t <string>
		if (configFilename.empty()) {
			configFilename = "./unison_config";
			if (!Cosmos::FileUtil::canAccessFile(configFilename, false)) {
				std::cout << "No unison_config file parsed." << std::endl;
				return;
			}
		}
		else if (!Cosmos::FileUtil::canAccessFile(configFilename, false)) {
			// not a filename: try to read from simulator
			std::string const homeDir(getpwuid(getuid())->pw_dir);
			configFilename = homeDir + "/synchro_sim/" + configFilename + "/pwrup/unison_config";
		}
		if (!Cosmos::FileUtil::canAccessFile(configFilename, false)) {
			std::cout << "Error: cannot access file " << configFilename << std::endl;
			exit(-1);
		}

		std::ifstream configFile(configFilename.c_str());
		if (!configFile) {
			std::cout << "Error opening file: " << configFilename << std::endl;
			exit(-1);
		}
		//std::cout << "opened file: " << configFilename << std::endl;

		char buff[4096];
		int slotOffset(-2); // -2 is skip mode.
		enum { ANY, UNISON, USER } state(ANY); 
		std::string rackStr("RackInventory");
		std::string tsthStr("TestHeadInventory");
		std::string crateStr("CRATE");
		while (configFile.getline(buff, sizeof(buff))) {
			char c, *linePtr(buff);
			while (((c = *linePtr++) != 0) && isspace(c));
			if (c == 0) continue;
			char nc = *linePtr;
			if (nc == 0) continue;
			if ((c == ';') || ((c == '-') && (nc == '-')))
				continue; // Skip complete comment lines, either format.

			if (c == '[') {
				if (state == USER) {
					std::cout << "ERROR - in userConfigFile: "<< configFilename << std::endl;
					std::cout << "   Mixed unison / user config syntax detected." << std::endl;
					exit(-1);
				}	
				state = UNISON;
				std::string line(linePtr);
				if      (line.find(rackStr) != std::string::npos) slotOffset = 191;
				else if (line.find(tsthStr) != std::string::npos) slotOffset = 0;
				else slotOffset = -2; // Restore back to skipMode.
				continue;
			}
			else if ((c == 'C') && (nc == 'R')) {
				if (state == UNISON) {
					std::cout << "ERROR - in unisonConfigFile: "<< configFilename << std::endl;
					std::cout << "   Mixed unison / user config syntax detected." << std::endl;
					exit(-1);
				}	
				state = USER;
				std::string line(linePtr-1);
				if (line.find(crateStr) != 0) continue;
				// found a crate declaration line
				// format: CRATE <crate> : <crateName>
				linePtr += crateStr.size()-1;
				int crate(atoi(linePtr));
				switch( crate ) {
				case 68 :
					slotOffset = 238; 			//	UTL Crate68 Slot17 => last tb slot 255, offset = (32 * 8 - 1) - 17								(NON_EE_PSEUDO_CRATE)
					break;
				case 100 : 						//	UTL Crate100 => tb slot 192+, offset = (32 * 6 - 1)		- usable for both X series and DiamondX (CX CRATE)
				case 104 : 						//	UTL Crate104 => tb slot 192+, offset = (32 * 6 - 1)		- usable for DiamondX only				(GENERIC CRATE)
					slotOffset = 191;
					break;
				default :
					slotOffset = -1;   // P slots need -1 adjustment.
					break;
				}
				//	std::cout << "crate" << crate << " -> slotOffset=" << slotOffset << std::endl;
				continue;
			}

			if ((slotOffset >= -1) && ((c == 'P') || (c == 'S'))) {
				// found a slot declaration line
				// userconfig   format: P<slot> : xxxxx
				// unisonconfig format: S<slot> = xxxxx

				// Board syntax xxxxx supports 2 formats:
				// LTXC style: <boardName> <partNumber>-<revision>-<serialNumber> <options>
				//        with <partNumber> = ppp-nnnn-vv
				//
				// 3rd party vendor / customer partnumbers
				//  Generic style: <boardName> <partNumber> <variation>.<revision> <serialNumber>

				// get slot
				int slot(atoi(linePtr) + slotOffset);

				// get board name
				nc = (c == 'P') ? ':' : '=';
				while (((c = *linePtr++) != 0) && (c != nc));
				if (c == nc) c = *linePtr++;
				while ((c != 0) && isspace(c)) c = *linePtr++;
				if (c == 0) continue;

				char *startPtr(linePtr-1);
				while (((c = *linePtr++) != 0) && !isspace(c));
				std::string boardName(startPtr, linePtr - startPtr -1);

				while((c != 0) && (isspace(c)!=0)) c = *linePtr++;
				startPtr = linePtr-1;
				int dcnt(0); // get part number / variation / revision / serialNumber
				char *varPtr(0);
				char *revPtr(0); 
				char *snPtr(0);

				if (c != 0) 
					while ((c = *linePtr++) != 0)
						if (isspace(c)) break;
						else if (c == '-') {
							++dcnt;
							if      (dcnt == 2) varPtr = linePtr;
							else if (dcnt == 3) revPtr = linePtr;
							else if (dcnt == 4) snPtr  = linePtr;
						}
				std::string vendor("LTXC");
				std::string partNumber(startPtr, linePtr - startPtr -1);
				std::string variation;
				std::string serialNumber;
				std::string revId;
				if (dcnt >= 2) { // LTX style:  xxx-yyyy-vv-rr[-sernumzzzz]
					// vv = variation.
					// rr = revId.
					if (!varPtr) varPtr = linePtr;
					if (!revPtr) revPtr = linePtr;
					if (varPtr != linePtr) 
						variation = std::string(varPtr, revPtr - varPtr -1);
					if (!snPtr)  snPtr = linePtr;
					if (revPtr != linePtr) 
						revId     = std::string(revPtr, snPtr - revPtr -1);
					if (revId == "?") revId.clear();
					if (revId == "*") revId.clear();
					if (snPtr != linePtr) 
						serialNumber = std::string(snPtr, linePtr - snPtr -1);
					if (serialNumber == "?") serialNumber.clear();
					if (serialNumber == "*") serialNumber.clear();
					partNumber.resize(varPtr-startPtr-1);
				}
				else { // Free-form style: Vendor_BoardName partnum&aBcD var123.revABC sernumzzzz
					size_t venP(boardName.find('_'));
					if ((venP != std::string::npos) && (venP < boardName.size())) {
						vendor = boardName.substr(0,venP);
						boardName.erase(0,venP+1);
					}
					
					if (c != 0) // Get variation.
						while (((c = *linePtr++) != 0) && isspace(c));
					if (c != 0) { // Get variation.
						varPtr = linePtr-1;
						int dcnt(0);
						while (((c = *linePtr++) != 0) && !isspace(c))
							if (c == '.') {
								dcnt++;
								revPtr = linePtr;
							}
						if (dcnt != 1) 
							variation = std::string(varPtr, linePtr - varPtr -1);
						else {
							variation = std::string(varPtr, revPtr  - varPtr -1);
							revId     = std::string(revPtr, linePtr - revPtr -1);
						}
					}
					if (c != 0) 
						while (((c = *linePtr++) != 0) && isspace(c));
					if (c != 0) { // Get serialnumber.
						snPtr = linePtr-1;
						while (((c = *linePtr++) != 0) && !isspace(c));
						serialNumber = std::string(snPtr, linePtr - snPtr -1);
					}
				}
				//std::cout << line << " -> s'" << slot << "' b'" << boardName << "' p'" << partNumber 
				//          << "' v'" << variation << "' s'" << serialNumber << "'" << std::endl;
				instrIDs[slot] = Core::InstrumentId(vendor, boardName, variation, partNumber, serialNumber, revId);
			}
		}
		configFile.close();
	}

bool PreSetup(void)
{
    // unison managers
    Cosmos::Silo::Manager::loadAllPlugins("config/required", false, true);

    std::cout<<" Step1: BusDetect"<<std::endl;
    Core::TesterBusIf testerBusIf;
    testerBusIf.busDetect();
	
    // If restarting clear out prior info.
    Core::ResourceManager::Reference().clear();
    Core::TesterBus::InstrumentTable::getInstrumentTable().clear();

    Core::InstrumentConfig::ConfigMode cfgMode = 
      Core::InstrumentConfig::Update; // Full mode will do bootstrap / fpga loading

    Core::TesterBusIf::InstrumentIDMap simInstrIDs;
    if (testerBusIf.isSimMode()) // fill in simulated instruments from config
		parseConfigFile("unison_config", simInstrIDs);

	std::cout<<" Step2: Instantiate instruments"<<std::endl;
	testerBusIf.probeBus(simInstrIDs); // infrastucture loading in sim mode.

	std::cout<<" Step3: InstrumentTable config"<<std::endl;
	testerBusIf.configBus(cfgMode, simInstrIDs);
	testerBusIf.initBus();

	Core::HWContext hwc; 
	std::cout<<" Step4: Probe instruments"<<std::endl;
	Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
	const Cosmos::BitMask &allSlots(iTbl.getAllSlots());
	for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
		Core::Instrument *instr(iTbl.getInstrument(*slot));
		std::cout<<"   Probing: "<<*instr<<std::endl;
		instr->probeConfig(hwc);
	}
	std::cout<<" Step5: Configure ResourceManager"<<std::endl;
	Core::ResourceManager::Reference().initialize();

	std::cout<<" Step6: Configure instruments"<<std::endl;
	Core::Resource allRsrcs("AllSystemResources");
	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
			std::cout<<"   Config:  "<<itemIter.getInstrument()<<std::endl;
		}
		instr.hwConfig(hwc, cfgMode);
	}

    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();

	std::cout<<"\n PinArea Size info: "
			 <<" Cosmos::BitMask="<<sizeof(Cosmos::BitMask)
			 <<", Core::Resource="<<sizeof(Core::Resource)
			 <<", utl_IPinML="<<sizeof(utl_IPinML)
			 <<", utl_IPinMLIter="<<sizeof(utl_IPinMLIter)
			 <<", utl_PinDriverCache="<<sizeof(utl_PinDriverCache)
			 <<", utl_PinSRec="<<sizeof(utl_PinSRec)
			 <<"\n"<<std::endl;

    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, SetupSitesAndPins);
