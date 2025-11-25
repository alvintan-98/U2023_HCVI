// ****************************** Unison ***************************************
// PinItegration.cpp
// Unit test code for PinM, PinML and Sites integration to enVision
// ****************************** Unison ***************************************

#include <TestProg.hxx>
#include <Device.hxx>
// enVision include files must be first
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <utl_PinML.h>

using namespace LTXC;

static bool RedundantResRemoved(const std::vector<int> &with, const std::vector<int> &without)
{
	Cosmos::BitMask redMask;
    int ii = 0;
    for (ii = 0; ii < without.size(); ii++)
		if (redMask[without[ii]])
			return false;
		else redMask += without[ii];

    int nred = 0;
	redMask.clear();
    for (ii = 0; ii < with.size(); ii++)
		if (redMask[with[ii]])
			nred++;
		else redMask += with[ii];

    return (with.size() - nred) == without.size();
}

class CheckPgidAllocCount
{
public:
    CheckPgidAllocCount(bool inHasContext = true) : hasContext(inHasContext),startCount(utl_PinML::GetAllocatedCount()) {}
    ~CheckPgidAllocCount()
    {
        if (hasContext)
        {
            IMPORT_UT_CONTEXT();
            CHECK_EQUAL(startCount,utl_PinML::GetAllocatedCount());
        }
        else if (startCount != utl_PinML::GetAllocatedCount())
        {
            cerr << "ERROR: Pgid leak. Expected " << startCount << " utl_PinML pgid allocations, got " << utl_PinML::GetAllocatedCount() << endl;
        }
    }
private:
    bool hasContext;
    int startCount;
};

TEST(SPR146602)
{
    CheckPgidAllocCount checkAllocCount;

    {
        PinML void_pl = UTL_VOID;
        PinML group = "PG1";

        PinML r1 = void_pl + group;
        PinML r2 = group + void_pl;

        CHECK_EQUAL(r1,group);
        CHECK_EQUAL(r2,group);
    }

    {
        PinM void_pl = UTL_VOID;
        PinM pin = "Pin1";
        PinML group = "Pin1";

        PinML r1 = void_pl + pin;
        PinML r2 = pin + void_pl;

        CHECK_EQUAL(r1,group);
        CHECK_EQUAL(r2,group);
    }

    {
        GlobalPinML void_pl("VoidGroup1", PinML(UTL_VOID));
        GlobalPinML group("GoodGroup1", PinML("PG1"));
        PinML pgroup("PG1");

        PinML r1 = void_pl + group;
        PinML r2 = group + void_pl;

        CHECK_EQUAL(r1,pgroup);
        CHECK_EQUAL(r2,pgroup);
    }

    {
        GlobalPinM void_pl("VoidPin1", PinM(UTL_VOID));
        GlobalPinM pin("GoodPin1", PinM("Pin1"));
        PinML group = "Pin1";

        PinML r1 = void_pl + pin;
        PinML r2 = pin + void_pl;

        CHECK_EQUAL(r1,group);
        CHECK_EQUAL(r2,group);
    }
}

TEST(Mem)
{
    CheckPgidAllocCount checkAllocCount;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_Site_1", EV_LOADBOARD);

    {
        cout << "1" << endl;
        PinML g1("PG1");
        cout << "2" << endl;
        {
            cout << "3" << endl;
            utl_IPinML ipin = UTL_GetInternalPinML(g1);
            cout << "4" << endl;
        }
        cout << "5" << endl;
    }
    cout << "6" << endl;

}

TEST(SPR158504)
{
    PinML g1("Pin1+Pin2");
    utl_IPinML ig1 = UTL_GetInternalPinML(g1);
    PinML g2(g1);
    g2[0]; // force copy construct
    utl_IPinML ig2 = UTL_GetInternalPinML(g2);

    auto pgid1 = ig1.GetPgid();
    auto pgid2 = ig2.GetPgid();

    CHECK(pgid1 > 0);
    CHECK(pgid2 > 0);
    CHECK(pgid1 != pgid2);

    CHECK(EV_Pgid(pgid1).NumPins() == g1.GetNumPins());
    CHECK(EV_Pgid(pgid2).NumPins() == g2.GetNumPins());


}

TEST(TestOneSite)
{
    CheckPgidAllocCount checkAllocCount;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_Site_1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        CheckPgidAllocCount checkAllocCount;

    	EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
	CHECK(LoadedSites.GetLargestSite() == SITE_1);
	int num_pins = lb -> NumOfPins();
	VIntArray ChanUsed(false);
        for (int ii = 0; ii < num_pins; ii++) {
            PackagePin *pp = lb -> GetPin(ii);
            if ((pp != NULL) && (pp -> GetPinName()[0] != 'S')) {
                int num_connections = pp -> GetNumConnections ();
                for (int cnum = 0; cnum < num_connections; cnum++) {
                    Connection *Conn = pp -> GetConnection (cnum);
                    if (Conn != NULL) {
                        int pgid = Conn -> GetPgid();
                        const char *cname = pp -> GetPinName(pgid);
                        if ((cname != NULL) && (strlen(cname) > 0)) {
			    PinM p1 = cname;
			    CHECK(p1.ValidPin());
                            CHECK(p1.Valid());
			    for (int s1 = SITE_1; s1 <= SITE_1; s1++) {
			    	StringS tmpChn = p1.GetChannelName((SITE)s1);
			    	const char *chn = tmpChn;
			    	if ((chn != NULL) && (strlen(chn) > 0) && (isdigit(chn[0]))) {
				    int t_pin = atoi(chn);
				    if ((t_pin >= 0) && (t_pin < 1024)) {
					CHECK(ChanUsed[t_pin] == false);
					ChanUsed[t_pin] = true;
				    }
				}
			    }
			    PinML g1 = cname;
			    CHECK(g1.ValidGroup());
			    CHECK(g1[0] == p1);
                            p1.Clear();
			    CHECK(!p1.ValidPin());
                            CHECK(!p1.Valid());
			}
		    }
		}
	    }
	}
							// test EVO_PinGroup access
	PinML g2 = "PG1";
	CHECK(g2.ValidGroup());
	CHECK(g2.GetNumPins() == 4);
	EVO_PinGroup *pg2 = (EVO_PinGroup *)TR_FindSymbol("PG1", EV_PIN_GROUP);
	int pgid1 = (pg2 != NULL) ? pg2 -> GetGroupID() : -1;
	int pgid2 = UTL_GetPgidFromPinML(g2);
	CHECK(pgid2 == pgid1);
	PinML g3 = UTL_GetPinMLFromPgid(pgid2);
	CHECK(g3 == g2);
	const utl_IPinML ipg2 = UTL_GetInternalPinML(g2);
	CHECK(ipg2.GetPgid() == pgid1);
	const utl_IPinML ipg3 = UTL_GetInternalPinML(g3);
	CHECK(ipg2.GetPgid() == pgid1);
							// test Expr interface
	PinML g4 = "PG1+PG2";
	CHECK(g4.ValidGroup());
	CHECK(g4.GetNumPins() == 8);
	g4 += "PG3";
	CHECK(g4.ValidGroup());
	CHECK(g4.GetNumPins() == 12);
	pgid2 = UTL_GetPgidFromPinML(g4);
	CHECK(EV_Pgid(pgid2).NumPins() == g4.GetNumPins());
	PinML g5 = UTL_GetPinMLFromPgid(pgid2);
	CHECK(g5 == g4);

	PinML g6 = "PG1";
	CHECK(UTL_ComparePgid(g2, g6));
	CHECK(!UTL_ComparePgid(g2, g4));
							// test HasSameOrderAndPins
	CHECK(g6.HasSameOrderAndPins(g2) == true);
	CHECK(g6.HasSameOrderAndPins(g4) == false);
	PinML g7 = "PG2+PG3";
	PinML g8 = "PG3+PG2";
	CHECK(g7.HasSameOrderAndPins(g8) == false);
	CHECK(g8.HasSameOrderAndPins(g7) == false);

							// test Read Only pin interface
	CHECK(UTL_GetPgidFromPinML(g6) == UTL_GetPgidFromPinML(g2));
	g6 += g4;
	CHECK(g6 == g4);
	CHECK(UTL_GetPgidFromPinML(g6) != UTL_GetPgidFromPinML(g2));
	CHECK(UTL_GetPgidFromPinML(g6) != UTL_GetPgidFromPinML(g4));
	g6 = "PG1";
	CHECK(g6 == g2);
	PinM qs1 = "Pin4";
	CHECK(qs1.Valid());
	g6 += qs1;
	CHECK(g6.GetNumPins() == (g2.GetNumPins() + 1));
    }
}
PinML MakePinList1(PinM pin1, PinM pin2, PinM pin3) {
    PinML AllPins(pin1);
    AllPins += pin2;
    AllPins += pin3;
    return AllPins;
}

PinML MakePinList2(PinM pin1, PinM pin2, PinM pin3) {
    PinML AllPins;
    AllPins += pin1;
    AllPins += pin2;
    AllPins += pin3;
    return AllPins;
}

PinML MakePinList3(PinM pin1, PinM pin2, PinM pin3) {
    PinML AllPins(UTL_VOID);
    AllPins += pin1;
    AllPins += pin2;
    AllPins += pin3;
    return AllPins;
}

TEST(MakePins)
{
    PinML pg = PinML("Pin1") + PinML("Pin2") + PinML("Pin3");
    CHECK_EQUAL(pg,MakePinList1("Pin1","Pin2","Pin3"));
    CHECK_EQUAL(pg,MakePinList2("Pin1","Pin2","Pin3"));
    CHECK_EQUAL(pg,MakePinList3("Pin1","Pin2","Pin3"));
}

struct DynInfoStruct {
    const char *Name;
    const char *Res[5];
    int NValidRes5;
    int NValidRes2;
};
struct DynInfoStruct DynInfo[] = {
   { "Dyn1",    { "Slot14.DP_0", "Slot14.DP_2", "Slot14.DP_4", "Slot14.DP_6", "Slot14.DP_8" }, 5, 2 },
   { "Dyn2",    { "Slot14.DP_1", "Slot14.DP_3", "Slot14.DP_5", "Slot14.DP_7", "Slot14.DP_9" }, 5, 2 },
   { "Dyn3",    { "", "Slot14.DP_10", "", "Slot14.DP_11", "" }, 2, 1 },
   { "Dyn4",    { "Slot14.DP_12", "", "Slot14.DP_13", "", "Slot14.DP_15" }, 3, 1 }
};

void GenDynGroup(PinM &Pin, const DynInfoStruct &Info, int &Len)
{   
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    std::vector<int> res(6, -1);
    for (int ii = 0; ii < 5; ii++) {
        if (strlen(Info.Res[ii]) > 0) {
            res[ii + 1] = RM -> GetResource(Info.Res[ii]);
            Len++;
        }
    }
   Pin = UTL_AllocateDynamicPin(Info.Name, res);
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

TEST(TestFiveSite)
{
    CheckPgidAllocCount checkAllocCount;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_5_Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        CheckPgidAllocCount checkAllocCount;

    	EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
	CHECK(LoadedSites.GetLargestSite() == SITE_5);
	int num_pins = lb -> NumOfPins();
	VIntArray ChanUsed(false);
	int ii = 0;
        for (ii = 0; ii < num_pins; ii++) {
            PackagePin *pp = lb -> GetPin(ii);
            if ((pp != NULL) && (pp -> GetPinName()[0] != 'S')) {
                int num_connections = pp -> GetNumConnections ();
                for (int cnum = 0; cnum < num_connections; cnum++) {
                    Connection *Conn = pp -> GetConnection (cnum);
                    if (Conn != NULL) {
                        int pgid = Conn -> GetPgid();
                        const char *cname = pp -> GetPinName(pgid);
                        if ((cname != NULL) && (strlen(cname) > 0)) {
			    PinM p1 = cname;
			    CHECK(p1.ValidPin());
                            CHECK(p1.Valid());
                            if (p1.GetPinType() == "NullP")
                                continue;
			    IntM ResI = p1.GetResourceInstance();
			    IntM Slot = p1.GetSlotNumber();
			    IntM Chan = p1.GetSlotChannel(); 
			    for (int s1 = SITE_1; s1 <= SITE_5; s1++) {
				StringS tmpChn = p1.GetChannelName((SITE)s1);
				const char *chn = tmpChn;
			    	if ((chn != NULL) && (strlen(chn) > 0) && (isdigit(chn[0]))) {
				    int t_pin = atoi(chn);
				    if ((t_pin >= 0) && (t_pin < 1024)) {
					CHECK(ChanUsed[t_pin] == false);
					ChanUsed[t_pin] = true;
				    }
				}
			    	CHECK(ResI[SITE(s1)] >= 0);
			    	CHECK(Slot[SITE(s1)] >= 0);
			    	CHECK(Chan[SITE(s1)] >= 0);
			    }
			    PinML g1 = cname;
			    CHECK(g1.ValidGroup());
			    CHECK(g1[0] == p1);
                            p1.Clear();
			    CHECK(!p1.ValidPin());
                            CHECK(!p1.Valid());
			}
		    }
		}
	    }
	}
							// test EVO_PinGroup access
	PinML g2 = "PG1";
	CHECK(g2.ValidGroup());
	CHECK(g2.GetNumPins() == 4);
	EVO_PinGroup *pg2 = (EVO_PinGroup *)TR_FindSymbol("PG1", EV_PIN_GROUP);
	int pgid1 = (pg2 != NULL) ? pg2 -> GetGroupID() : -1;
	int pgid2 = UTL_GetPgidFromPinML(g2);
	CHECK(pgid2 == pgid1);
	PinML g3 = UTL_GetPinMLFromPgid(pgid2);
	CHECK(g3 == g2);
							// test Expr interface
	PinML g4 = "PG1+PG2";
	CHECK(g4.ValidGroup());
	CHECK(g4.GetNumPins() == 8);
	g4 += "PG3";
	CHECK(g4.ValidGroup());
	CHECK(g4.GetNumPins() == 12);
	pgid2 = UTL_GetPgidFromPinML(g4);
	CHECK(EV_Pgid(pgid2).NumPins() == g4.GetNumPins());
	PinML g5 = UTL_GetPinMLFromPgid(pgid2);
	CHECK(g5 == g4);

	PinML g6 = "PG1";
	CHECK(UTL_ComparePgid(g2, g6));
	CHECK(!UTL_ComparePgid(g2, g4));

	CHECK(g2.GetName().Length() > 0);
	int npins = g2.GetNumPins();
	for (ii = 0; ii < npins; ii++) {
	    CHECK(g2[ii].GetName().Length() > 0);
	    CHECK(g3[ii].GetName().Length() > 0);
	    CHECK(g2[ii].GetName() == g3[ii].GetName());
	}

	int NumRecs = sizeof(DynInfo)/sizeof(DynInfo[0]);
	PinML g20;
	int NRes = 0;
	for (ii = 0; ii < NumRecs; ii++) {
	    PinM Pin;
            GenDynGroup(Pin, DynInfo[ii], NRes);
            CHECK(Pin.ValidPin() == true);
            CHECK(UTL_IsDynamicPin(Pin) == true);
            g20 += Pin;
	}
        utl_IPinML ip = UTL_GetInternalPinML(g20);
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
            CHECK(site <= SITE_5);
        }
        CHECK_EQUAL(NRes, res_cnt);
        CHECK_EQUAL(NRes, hw_cnt );
	FloatM Min, Max;
        for (ii = 0; ii < NumRecs; ii++) {
            CHECK_EQUAL( DynInfo[ii].NValidRes5, CountValidRes(g20[ii]) );
	    CHECK(g20[ii].GetName() == DynInfo[ii].Name);
	    CHECK(g20[ii].GetPinType() == UTL_VOID);
	    for (int s1 = SITE_1; s1 <= SITE_5; s1++)
		CHECK_EQUAL( DynInfo[ii].Res[s1 - SITE_1], g20[ii].GetChannelName(SITE(s1)) );
	    PinML temp = g20[ii];
	    CHECK(temp.GetConstraints(PINTYPE_VOLTAGE, Min, Max) == false);
	}
	CHECK(g20.GetConstraints(PINTYPE_VOLTAGE, Min, Max) == false);

	utl_IPinMLIter siter;
	std::vector<int> with_red;
	std::vector<int> without_red;
	PinML spins("SharedPins");
	CHECK(spins.ValidGroup() == true);
	utl_IPinML sipins = UTL_GetInternalPinML(spins);
	with_red.clear();
	for (siter = sipins.Begin(); !siter.End(); ++siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.Begin(utl_IPinML::Remove); !siter.End(); ++siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.Begin(SITE_1); !siter.End(); ++siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.Begin(SITE_1, utl_IPinML::Remove); !siter.End(); ++siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.Begin(3); !siter.End(); ++siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.Begin(3, utl_IPinML::Remove); !siter.End(); ++siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.RBegin(); !siter.End(); --siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.RBegin(utl_IPinML::Remove); !siter.End(); --siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.RBegin(SITE_1); !siter.End(); --siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.RBegin(SITE_1, utl_IPinML::Remove); !siter.End(); --siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.RBegin(3); !siter.End(); --siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.RBegin(3, utl_IPinML::Remove); !siter.End(); --siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));

	// Test GetFilteredPinRec() API with explicit site being passed
	PinML pg1("PG1");
	CHECK(pg1.ValidGroup() == true);
	utl_IPinML pg1IPins = UTL_GetInternalPinML(pg1);
	int HVHWType = UTL_RESOURCE_MANAGER::instance()->RegisterHardwareType("FXHV");
	utl_HWAttr HVHWAttr(HVHWType);
	int num_pg1_pins = pg1IPins.GetNumPins();
	CHECK_EQUAL(4, num_pg1_pins);
	CHECK_EQUAL(5, pg1IPins.GetNumSites());
	CHECK_EQUAL(4*5, pg1IPins.GetNumSRecs());
	int nsites = 0;
	const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
	CHECK_EQUAL(5, nsites);
	Sites SaveSites = ActiveSites;
	CHECK_EQUAL(5, ActiveSites.GetNumSites());
	{
	    // Even though scoped down single site, GetPinRec(), GetFilteredPinRec() works on input site
	    RunTime.SetActiveSites(sites[0]); // Scope ActiveSites to only one site
	    CHECK_EQUAL(1, ActiveSites.GetNumSites());
	    int num_active_site_valid_pins = 0;
	    for (utl_IPinMLIter iter = pg1IPins.Begin(); !iter.End(); ++iter) {
		const utl_PinSRec& pinSrec = (*iter);
		if (pinSrec.Valid()) {
		    ++num_active_site_valid_pins;
		}
	    }
	    CHECK_EQUAL(4, num_active_site_valid_pins); // Only single site contributing
	    // Set the filter, so we should only get the pins which are matching the filter
	    pg1IPins.SetFilter(HVHWAttr);
	    int num_filtered_active_site_valid_pins = 0;
	    for (utl_IPinMLIter iter = pg1IPins.Begin(); !iter.End(); ++iter) {
		const utl_PinSRec& pinSrec = (*iter);
		if (pinSrec.Valid()) {
		    ++num_filtered_active_site_valid_pins;
		}
	    }
	    CHECK_EQUAL(0, num_filtered_active_site_valid_pins); // No pins matching filter for first site
	    int num_loaded_site_valid_pins = 0, num_filtered_valid_pins = 0;
	    for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
		UTL::SITE site = siteIter.GetValue();
		for (int pin_index = 0; pin_index < num_pg1_pins; ++pin_index) {
		    const utl_PinSRec& pinSrec = pg1IPins.GetPinRec(site, pin_index);
		    if (pinSrec.Valid()) {
			++num_loaded_site_valid_pins;
		    }
		    const utl_PinSRec& filtPinSrec = pg1IPins.GetFilteredPinRec(site, pin_index);
		    if (filtPinSrec.Valid()) {
			++num_filtered_valid_pins;
		    }
		}
	    }
	    CHECK_EQUAL(4*5, num_loaded_site_valid_pins);
	    CHECK_EQUAL(4*2, num_filtered_valid_pins); // Two sites have HV pins
	}
	RunTime.SetActiveSites(SaveSites); // Restore ActiveSites
    }
}

TEST(TestTwoSites)
{
    CheckPgidAllocCount checkAllocCount;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_2_Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        CheckPgidAllocCount checkAllocCount;

    	EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
	CHECK(LoadedSites.GetLargestSite() == SITE_2);
	int num_pins = lb -> NumOfPins();
	VIntArray ChanUsed(false);
	int ii = 0;
        for (ii = 0; ii < num_pins; ii++) {

            PackagePin *pp = lb -> GetPin(ii);
            if ((pp != NULL) && (pp -> GetPinName()[0] != 'S')) {
                int num_connections = pp -> GetNumConnections ();
                for (int cnum = 0; cnum < num_connections; cnum++) {
                    Connection *Conn = pp -> GetConnection (cnum);
                    if (Conn != NULL) {
                        int pgid = Conn -> GetPgid();
                        const char *cname = pp -> GetPinName(pgid);
                        if ((cname != NULL) && (strlen(cname) > 0)) {
			    PinM p1 = cname;
			    CHECK(p1.ValidPin());
			    for (int s1 = SITE_1; s1 <= SITE_2; s1++) {
				StringS tmpChn = p1.GetChannelName((SITE)s1);
			    	const char *chn = tmpChn;
			    	if ((chn != NULL) && (strlen(chn) > 0) && (isdigit(chn[0]))) {
				    int t_pin = atoi(chn);
				    if ((t_pin >= 0) && (t_pin < 1024)) {
					CHECK(ChanUsed[t_pin] == false);
                                        if (ChanUsed[t_pin] != false)
                                                cout << t_pin << endl;
					ChanUsed[t_pin] = true;
				    }
				}
			    }
			    PinML g1 = cname;
			    CHECK(g1.ValidGroup());
			    CHECK(g1[0] == p1);
			}
		    }
		}
	    }
	}
							// test EVO_PinGroup access
	PinML g2 = "PG1";
	CHECK(g2.ValidGroup());
	CHECK(g2.GetNumPins() == 4);
	EVO_PinGroup *pg2 = (EVO_PinGroup *)TR_FindSymbol("PG1", EV_PIN_GROUP);
	int pgid1 = (pg2 != NULL) ? pg2 -> GetGroupID() : -1;
	int pgid2 = UTL_GetPgidFromPinML(g2);
	CHECK(pgid2 == pgid1);
	PinML g3 = UTL_GetPinMLFromPgid(pgid2);
	CHECK(g3 == g2);
							// test Expr interface
	PinML g4 = "PG1+PG2";
	CHECK(g4.ValidGroup());
	CHECK(g4.GetNumPins() == 8);
	g4 += "PG3";
	CHECK(g4.ValidGroup());
	CHECK(g4.GetNumPins() == 12);
	pgid2 = UTL_GetPgidFromPinML(g4);
	CHECK(EV_Pgid(pgid2).NumPins() == g4.GetNumPins());
	PinML g5 = UTL_GetPinMLFromPgid(pgid2);
	CHECK(g5 == g4);

	PinML g6 = "PG1";
	CHECK(UTL_ComparePgid(g2, g6));
	CHECK(!UTL_ComparePgid(g2, g4));
    
	int NumRecs = sizeof(DynInfo)/sizeof(DynInfo[0]);
	PinML g20;
	int NRes = 0;
	for (ii = 0; ii < NumRecs; ii++) {
	    PinM Pin = DynInfo[ii].Name;
            CHECK(Pin.ValidPin() == true);
            CHECK(UTL_IsDynamicPin(Pin) == true);
            g20 += Pin;
	}

	utl_IPinMLIter siter;
	std::vector<int> with_red;
	std::vector<int> without_red;
	PinML spins("SharedPins");
	CHECK(spins.ValidGroup() == true);
	utl_IPinML sipins = UTL_GetInternalPinML(spins);
	with_red.clear();
	for (siter = sipins.Begin(); !siter.End(); ++siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.Begin(utl_IPinML::Remove); !siter.End(); ++siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.Begin(SITE_1); !siter.End(); ++siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.Begin(SITE_1, utl_IPinML::Remove); !siter.End(); ++siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.Begin(3); !siter.End(); ++siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.Begin(3, utl_IPinML::Remove); !siter.End(); ++siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.RBegin(); !siter.End(); --siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.RBegin(utl_IPinML::Remove); !siter.End(); --siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.RBegin(SITE_1); !siter.End(); --siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.RBegin(SITE_1, utl_IPinML::Remove); !siter.End(); --siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
	with_red.clear();
	for (siter = sipins.RBegin(3); !siter.End(); --siter)
	    with_red.push_back((*siter).GetResource());
	without_red.clear();
	for (siter = sipins.RBegin(3, utl_IPinML::Remove); !siter.End(); --siter)
	    without_red.push_back((*siter).GetResource());
	CHECK(RedundantResRemoved(with_red, without_red));
    }
}

inline bool BoolV(int val)	{   return (val & 1) ? false : true; }

template<class BT, class T>
void StuffM(T &v1, const BT &start)
{
    int cnt = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, ++cnt)
	v1[*si1] = start + (BT)cnt;
}

void StuffM(BoolM &v1, int start)
{
    int cnt = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, ++cnt)
	v1[*si1] = BoolV(start + cnt);
}

template<class BT, class T, class It>
void StuffS1D(T &v1, const BT &start, It &di1)
{
    int cnt = 0;
    for (di1 = v1.Begin(); !di1.End(); ++di1) {
	*di1 = start + (BT)cnt;
	cnt++;
    }
}

void StuffS1D(BoolS1D &v1, int start, RWBoolS1DIter &di1)
{
    int cnt = 0;
    for (di1 = v1.Begin(); !di1.End(); ++di1) {
	*di1 = BoolV(start + cnt);
	cnt++;
    }
}


template<class BT, class T, class It>
void StuffM1D(T &v1, const BT &start, It &di1)
{
    int cnt = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	for (di1 = v1[*si1].Begin(); !di1.End(); ++di1) {
	    *di1 = start + (BT)cnt;
	    cnt++;
	}
    }
}

void StuffM1D(BoolM1D &v1, int start, RWBoolS1DIter &di1)
{
    int cnt = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	for (di1 = v1[*si1].Begin(); !di1.End(); ++di1) {
	    *di1 = BoolV(start + cnt);
	    cnt++;
	}
    }
}

TEST(TestDataIter)
{
    CheckPgidAllocCount checkAllocCount;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_3_Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        CheckPgidAllocCount checkAllocCount;

    	EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

	PinML pg1 = "PG1";
	const utl_IPinML ipg1 = UTL_GetInternalPinML(pg1);
	int npins = ipg1.GetNumPins();
	CHECK(npins > 0);
	if (npins > 0) {
            CheckPgidAllocCount checkAllocCount;

							// test int variations
	    RWIntS1DIter idi1;
	    IntS is1 = 1;
	    IntM im1(0);
	    StuffM(im1, 10);
	    IntS1D is1d(npins, 0);
	    StuffS1D(is1d, 100, idi1);
	    IntM1D im1d(npins, 0);
	    StuffM1D(im1d, 200, idi1);

            IntS is1copy = is1;
            IntM im1copy = im1;
            IntS1D is1dcopy = is1d;
            IntM1D im1dcopy = im1d;

	    utl_IPinMLIter pi1;
	    utl_IRWIntSIter irws1(is1, pi1);
	    utl_IRIntSIter irs1(is1, pi1);
	    utl_IRIntMIter irm1(im1, pi1);
	    utl_IRWIntMIter irwm1(im1, pi1);
	    utl_IRWIntS1DIter irws1d(is1d, pi1);
	    utl_IRIntS1DIter irs1d(is1d, pi1);
	    utl_IRWIntM1DIter irwm1d(im1d, pi1);
	    utl_IRIntM1DIter irm1d(im1d, pi1);
	    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++) {
		CHECK(*irws1 == 1);
		CHECK(*irs1 == 1);
		CHECK(*irwm1 == (10 + ((*pi1).GetSite() - SITE_1)));
		CHECK(*irm1 == (10 + ((*pi1).GetSite() - SITE_1)));
		CHECK(*irws1d == (100 + (*pi1).GetPinIndex()));
		CHECK(*irs1d == (100 + (*pi1).GetPinIndex()));
		CHECK(*irwm1d == (200 + (((*pi1).GetSite() - SITE_1) * npins) + (*pi1).GetPinIndex()));
		CHECK(*irm1d == (200 + (((*pi1).GetSite() - SITE_1) * npins) + (*pi1).GetPinIndex()));
	    }
	    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++) {
		*irws1 = 47;
		*irwm1 = 53;
		*irws1d = 57;
		*irwm1d = 61;
		CHECK_EQUAL(47, *irws1);
		CHECK_EQUAL(53, *irwm1);
		CHECK_EQUAL(57, *irws1d);
		CHECK_EQUAL(61, *irwm1d);
	    }
	    CHECK_EQUAL(47, is1);
	    CHECK_EQUAL(53, im1);
	    CHECK_EQUAL(57, is1d);
	    CHECK_EQUAL(61, im1d);

            CHECK(is1 != is1copy);
            CHECK(im1 != im1copy);
            CHECK(is1d != is1dcopy);
            CHECK(im1d != im1dcopy);
							// test unsigned variations
	    RWUnsignedS1DIter udi1;
	    UnsignedS us1 = 1;
	    UnsignedM um1(0);
	    StuffM(um1, (unsigned)10);
	    UnsignedS1D us1d(npins, 0);
	    StuffS1D(us1d, (unsigned)100, udi1);
	    UnsignedM1D um1d(npins, 0);
	    StuffM1D(um1d, (unsigned)200, udi1);

	    utl_IRWUnsignedSIter urws1(us1, pi1);
	    utl_IRUnsignedSIter urs1(us1, pi1);
	    utl_IRUnsignedMIter urm1(um1, pi1);
	    utl_IRWUnsignedMIter urwm1(um1, pi1);
	    utl_IRWUnsignedS1DIter urws1d(us1d, pi1);
	    utl_IRUnsignedS1DIter urs1d(us1d, pi1);
	    utl_IRWUnsignedM1DIter urwm1d(um1d, pi1);
	    utl_IRUnsignedM1DIter urm1d(um1d, pi1);
	    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++) {
		CHECK(*urs1 == 1);
		CHECK(*urws1 == 1);
		CHECK(*urm1 == (10 + ((*pi1).GetSite() - SITE_1)));
		CHECK(*urwm1 == (10 + ((*pi1).GetSite() - SITE_1)));
		CHECK(*urs1d == (100 + (*pi1).GetPinIndex()));
		CHECK(*urws1d == (100 + (*pi1).GetPinIndex()));
		CHECK(*urm1d == (200 + (((*pi1).GetSite() - SITE_1) * npins) + (*pi1).GetPinIndex()));
		CHECK(*urwm1d == (200 + (((*pi1).GetSite() - SITE_1) * npins) + (*pi1).GetPinIndex()));
	    }
	    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++) {
		*urws1 = 47;
		*urwm1 = 53;
		*urws1d = 57;
		*urwm1d = 61;
	    }
	    CHECK_EQUAL(47, us1);
	    CHECK_EQUAL(53, um1);
	    CHECK_EQUAL(57, us1d);
	    CHECK_EQUAL(61, um1d);
							// test double variations
	    RWFloatS1DIter fdi1;
	    FloatS fs1 = 1;
	    FloatM fm1(0);
	    StuffM(fm1, 10.0);
	    FloatS1D fs1d(npins, 0);
	    StuffS1D(fs1d, 100.0, fdi1);
	    FloatM1D fm1d(npins, 0);
	    StuffM1D(fm1d, 200.0, fdi1);

	    utl_IRWFloatSIter frws1(fs1, pi1);
	    utl_IRFloatSIter frs1(fs1, pi1);
	    utl_IRFloatMIter frm1(fm1, pi1);
	    utl_IRWFloatMIter frwm1(fm1, pi1);
	    utl_IRWFloatS1DIter frws1d(fs1d, pi1);
	    utl_IRFloatS1DIter frs1d(fs1d, pi1);
	    utl_IRWFloatM1DIter frwm1d(fm1d, pi1);
	    utl_IRFloatM1DIter frm1d(fm1d, pi1);
	    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++) {
		CHECK_CLOSE(*frs1, 1, 0.001);
		CHECK_CLOSE(*frws1, 1, 0.001);
		CHECK_CLOSE(*frm1, (10 + ((*pi1).GetSite() - SITE_1)), 0.001);
		CHECK_CLOSE(*frwm1, (10 + ((*pi1).GetSite() - SITE_1)), 0.001);
		CHECK_CLOSE(*frs1d, (100 + (*pi1).GetPinIndex()), 0.001);
		CHECK_CLOSE(*frws1d, (100 + (*pi1).GetPinIndex()), 0.001);
		CHECK_CLOSE(*frm1d, (200 + (((*pi1).GetSite() - SITE_1) * npins) + (*pi1).GetPinIndex()), 0.001);
		CHECK_CLOSE(*frwm1d, (200 + (((*pi1).GetSite() - SITE_1) * npins) + (*pi1).GetPinIndex()), 0.001);
	    }
	    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++) {
		*frws1 = 47;
		*frwm1 = 53;
		*frws1d = 57;
		*frwm1d = 61;
	    }
	    CHECK_EQUAL(47, fs1);
	    CHECK_EQUAL(53, fm1);
	    CHECK_EQUAL(57, fs1d);
	    CHECK_EQUAL(61, fm1d);
							// test bool variations
	    RWBoolS1DIter bdi1;
	    BoolS bs1 = BoolV(1);
	    BoolM bm1(BoolV(0));
	    StuffM(bm1, 10);
	    BoolS1D bs1d(npins, 0);
	    StuffS1D(bs1d, 100, bdi1);
	    BoolM1D bm1d(npins, 0);
	    StuffM1D(bm1d, 200, bdi1);

	    utl_IRWBoolSIter brws1(bs1, pi1);
	    utl_IRBoolSIter brs1(bs1, pi1);
	    utl_IRWBoolMIter brwm1(bm1, pi1);
	    utl_IRBoolMIter brm1(bm1, pi1);
	    utl_IRWBoolS1DIter brws1d(bs1d, pi1);
	    utl_IRBoolS1DIter brs1d(bs1d, pi1);
	    utl_IRWBoolM1DIter brwm1d(bm1d, pi1);
	    utl_IRBoolM1DIter brm1d(bm1d, pi1);
	    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++) {
		CHECK(*brs1 == BoolV(1));
		CHECK(*brws1 == BoolV(1));
		CHECK(*brm1 == BoolV(10 + ((*pi1).GetSite() - SITE_1)));
		CHECK(*brwm1 == BoolV(10 + ((*pi1).GetSite() - SITE_1)));
		CHECK(*brws1d == BoolV(100 + (*pi1).GetPinIndex()));
		CHECK(*brs1d == BoolV(100 + (*pi1).GetPinIndex()));
		CHECK(*brm1d == BoolV(200 + (((*pi1).GetSite() - SITE_1) * npins) + (*pi1).GetPinIndex()));
		CHECK(*brwm1d == BoolV(200 + (((*pi1).GetSite() - SITE_1) * npins) + (*pi1).GetPinIndex()));
	    }
	    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++) {
		*brws1 = BoolV(47);
		*brwm1 = BoolV(53);
		*brws1d = BoolV(57);
		*brwm1d = BoolV(61);
	    }
	    CHECK_EQUAL(BoolV(47), bs1);
	    CHECK_EQUAL(BoolV(53), bm1);
	    CHECK_EQUAL(BoolV(57), bs1d);
	    CHECK_EQUAL(BoolV(61), bm1d);
	}
    }
}

// Tests taken from PinVars that needed a uno loaded:

TEST(SetLoadboard)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_Site_1", EV_LOADBOARD);
    if (lb)
    	EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
}

// ***************************************************************************** 

TEST(PinMTests)
{
    CheckPgidAllocCount checkAllocCount;

    PinM p1;						// Default constructor
    CHECK(p1.ValidPin() == false);			// ValidPin method
    PinM p2 ("Pin2");					// String initialize constructor
    CHECK(p2.ValidPin());				// ValidPin method
    CHECK(p2.GetName() == "Pin2");			// GetName method
    CHECK((p2 == p1) == false);				// operator ==
    CHECK(p2 != p1);					// operator !=
    p1 = p2;						// operator =
    CHECK(p1.ValidPin());
    CHECK(p2 == p1);					// operator !=
    CHECK((p2 != p1) == false);				// operator ==
    p2 = "Pin3";					// operator = string
    CHECK(p2.ValidPin());
    CHECK(p2.GetName() == "Pin3");			// GetName method
    CHECK((p2 == p1) == false);				// operator ==
    CHECK(p2 != p1);					// operator !=

    CHECK_EQUAL(StringS("Pin3"),p2.GetText());

    p1 = UTL_VOID;
    CHECK(p1.ValidPin() == false);
    CHECK(p1 == UTL_VOID);
    CHECK((p1 != UTL_VOID) == false);
    CHECK(p2 != UTL_VOID);
    PinM pp = UTL_VOID;
    CHECK(pp == UTL_VOID);
    CHECK(pp == p1);

    {
        PinM m1("Pin4");
        CHECK(m1.Valid());
        BasicVar bv1 = m1;
        CHECK(m1.Valid());
        CHECK(bv1.Valid());
        BasicVar bv2 = bv1;
        CHECK(m1.Valid());
        CHECK(bv1.Valid());
        CHECK(bv2.Valid());
        CHECK_EQUAL(m1,bv1);
        CHECK_EQUAL(m1,bv2);
    }

}

// ***************************************************************************** 

TEST(PinMLTests)
{
    CheckPgidAllocCount checkAllocCount;

    PinML g1;						// Default constructor
    CHECK(g1.ValidGroup() == false);			// ValidGroup method 
    PinML g2;
    g2 += "PG1";					// string initialization
    CHECK(g2.ValidGroup());				// ValidGroup method 
    CHECK(g2.GetNumPins() == 4);			// GetNumPins method
    PinML g3 = "Pin2";				// string initialization
    CHECK(g3.ValidGroup());				// ValidGroup method 
    CHECK(g3.GetNumPins() == 1);			// GetNumPins method
    PinM p1 = "Pin1";					// string initialization

    utl_IPinML ig1 = UTL_GetInternalPinML(g1);
    utl_IPinML ig2 = UTL_GetInternalPinML(g2);
    utl_IPinML ig3 = UTL_GetInternalPinML(g3);

    CHECK((g1 == g2) == false);				// operator == PinML
    CHECK((g1 != g2) == true);				// operator != PinML
    CHECK((g1 < g2) == true);				// operator < PinML
    CHECK((g1 <= g2) == true);				// operator <= PinML
    CHECK((g1 > g2) == false);				// operator > PinML
    CHECK((g1 >= g2) == false);				// operator >= PinML

    CHECK((ig1 < ig2) == true);				// operator < utl_IPinML
    CHECK((ig1 <= ig2) == true);			// operator <= utl_IPinML
    CHECK((ig1 > ig2) == false);			// operator > utl_IPinML
    CHECK((ig1 >= ig2) == false);			// operator >= utl_IPinML

    CHECK((g3 == g2) == false);				// operator == PinML
    CHECK((g3 != g2) == true);				// operator != PinML
    CHECK((g3 < g2) == true);				// operator < PinML
    CHECK((g3 <= g2) == true);				// operator <= PinML
    CHECK((g3 > g2) == false);				// operator > PinML
    CHECK((g3 >= g2) == false);				// operator >= PinML
    CHECK((g2 < g3) == false);				// operator < PinML
    CHECK((g2 <= g3) == false);				// operator <= PinML
    CHECK((g2 > g3) == true);				// operator > PinML
    CHECK((g2 >= g3) == true);				// operator >= PinML

    CHECK((ig3 < ig2) == true);				// operator < utl_IPinML
    CHECK((ig3 <= ig2) == true);			// operator <= utl_IPinML
    CHECK((ig3 > ig2) == false);			// operator > utl_IPinML
    CHECK((ig3 >= ig2) == false);			// operator >= utl_IPinML
    CHECK((ig2 < ig3) == false);			// operator < utl_IPinML
    CHECK((ig2 <= ig3) == false);			// operator <= utl_IPinML
    CHECK((ig2 > ig3) == true);				// operator > utl_IPinML
    CHECK((ig2 >= ig3) == true);			// operator >= utl_IPinML

    CHECK(g2.HasIntersection(g3) == true);	// Intersection
    CHECK(g3.HasIntersection(g2) == true);	// Intersection
    CHECK(g2.HasIntersection(g1) == false);	// Intersection

    CHECK((g2 == p1) == false);				// operator == PinM
    CHECK((g2 != p1) == true);				// operator != PinM
    CHECK((g2 < p1) == false);				// operator < PinM
    CHECK((g2 <= p1) == false);				// operator <= PinM
    CHECK((g2 > p1) == true);				// operator > PinM
    CHECK((g2 >= p1) == true);				// operator >= PinM
    
    PinML g4 = p1;					// PinM constructor
    CHECK(g4 == p1);					// operator == PinM
    CHECK((g4 > p1) == false);				// operator < PinM
    CHECK((g4 >= p1) == true);				// operator >= PinM
    CHECK((g4 < p1) == false);				// operator < PinM
    CHECK((g4 <= p1) == true);				// operator >= PinM

    g4 = g2;						// operator = PinML
    CHECK((g4 == g2) == true);				// operator == PinML
    CHECK((g4 != g2) == false);				// operator != PinML
    CHECK((g4 < g2) == false);				// operator < PinML
    CHECK((g4 <= g2) == true);				// operator <= PinML
    CHECK((g4 > g2) == false);				// operator > PinML
    CHECK((g4 >= g2) == true);				// operator >= PinML

    g2 += "Pin4";					// operator += string
    CHECK(g2.ValidGroup());
    CHECK(g2.GetNumPins() == 5);			// GetNumPins method
    CHECK(g4.GetNumPins() == 4);			// verify smart copy
    CHECK(g4 < g2);
    CHECK(g2 > g4);

    PinML g12;
    g12 += "PG1";
    g12 += "PG2";
    g12 += "PG3";
    g12 += "Pin12";
    CHECK_EQUAL(StringS("PinML[13] = Pin0..Pin12"),g12.GetText());

    PinM p2 = "Pin4";
    g1 = p1;						// operator = PinM
    CHECK(g1 == p1);					// operator == PinM
    CHECK((g1 < p1) == false);				// operator < PinM
    CHECK((g1 <= p1) == true);				// operator <= PinM
    CHECK((g1 > p1) == false);				// operator > PinM
    CHECK((g1 >= p1) == true);				// operator >= PinM

    PinML g5 = g2;					// PinML constructor
    CHECK(g5.GetNumPins() == 5);			// GetNumPins method
    CHECK((g5 == g2) == true);				// operator == PinML
    g3 += g2;						// operator += PinML
    CHECK(g3.GetNumPins() == 5);			// verify set operation, g3 was subset
    g3 -= p2;						// operator -= PinM
    CHECK(g3 == g4);
    g2 *= g4;						// operator *= PinML
    CHECK(g2 == g4);
    g2 *= p1;						// operator *= PinM
    CHECK(g2 == p1);
    g2 = g4 + p2;					// operator + PinM
    CHECK(g2 == g5);
    PinML g6;
    g6 += "PG2";
    g2 = g5 + g6;					// operator = PinML
    CHECK(g2 == (g5 + g6));
    CHECK_EQUAL(8, g2.GetNumPins());
    g2 = g5 - p2;					// operator - PinM
    CHECK(g2 == g4);
    g2 = g5 - g4;					// operator - PinML
    CHECK(g2 == p2);
    g2 = g5 * p2;					// operator * PinM
    CHECK(g2 == p2);
    g2 = g5 * g4;					// operator * PinML
    CHECK(g2 == g4);
    {
        PinML ad1("Pin4"),ad2("Pin5"),ad3("Pin6");
        PinML tmp(ad1+ad2);
        PinML tmp2(ad3);
        PinML intersect(tmp * tmp2);
        CHECK_EQUAL(0,intersect.GetNumPins());
    }
    
    PinML g7 = PinM("Pin4");
    g7 += PinM("Pin5");
    g7 += PinM("Pin6");
    g7 += PinM("Pin7");

    CHECK_EQUAL(StringS("PinML[4] = Pin4,Pin5,Pin6,Pin7"),g7.GetText()); 

    PinMLIter it1;
    int cnt = 0;
    for (it1 = g6.Begin(); !it1.End(); ++it1)
	CHECK(*it1 == g6[cnt++]);
    cnt = g6.GetNumPins() - 1;
    for (it1 = g6.RBegin(); !it1.REnd(); --it1)
	CHECK(*it1 == g6[cnt--]);
    cnt = 0;
    for (it1 = g6.Begin(); !it1.End(); it1 += 2) {
	CHECK(*it1 == g6[cnt]);
	cnt += 2;
    }
    cnt = g6.GetNumPins() - 1;
    for (it1 = g6.RBegin(); !it1.End(); it1 -= 3) {
	CHECK(*it1 == g6[cnt]);
	cnt -= 3;
    }
    PinML g8 = *it1;
    CHECK(*(g6.Begin() + 1) == g6[1]);
    CHECK(*(g6.RBegin() - 1) == g6[2]);

    PinM p3 = "Pin5";
    int loc = g6.Find(p3);				// Find method
    CHECK(loc >= 0);
    CHECK(g6[loc] == p3);				// operator index
    g6.Erase(loc);					// Erase method
    CHECK_EQUAL(3,g6.GetNumPins());
    loc = g6.Find(p3);					// Find method
    CHECK(loc == -1);
    g6.Erase();						// Erase method
    CHECK(g6.GetNumPins() == 0);
    CHECK(g6.ValidGroup() == false);

    g1 = UTL_VOID;
    CHECK(g1.ValidGroup() == false);
    CHECK(g1 == UTL_VOID);
    CHECK((g1 != UTL_VOID) == false);
    CHECK(g2 != UTL_VOID);
    PinML gg = UTL_VOID;
    CHECK(gg == UTL_VOID);
    CHECK(gg == g1);

						// Driver support
    utl_PinML *ig5 = utl_PinML::GetInternal(g5);	// utl_PinML GetInternal 
    CHECK(ig5 != NULL);
    CHECK(g5.GetNumPins() == ig5 -> GetNumPins());
    int ii = 0;
    for (ii = 0; ii < ig5 -> GetNumPins(); ii++)
	CHECK(g5[ii] == (*ig5)[ii]);
    utl_PinM ip2 = utl_PinM::GetInternal(p2);		// utl_PinM GetInternal
    CHECK(ip2.GetName() == p2.GetName());

    PinML g9 = PinM("Pin12");
    g9 += PinM("Pin13");
    g9 += PinM("Pin14");
    g9 += PinM("Pin15");

    PinML g10 = PinM("Pin12");
    g10 += PinM("Pin1");
    g10 += PinM("Pin14");
    g10 += PinM("Pin15");

    utl_PinML & ig7 = *(utl_PinML::GetInternal(g7));
    utl_PinML & ig9 = *(utl_PinML::GetInternal(g9));
    utl_PinML & ig10 = *(utl_PinML::GetInternal(g10));

    CHECK(ig5->GetPgid() > EV_GROUP_START);
    CHECK(ig7.GetPgid() > EV_GROUP_START);
    CHECK(ig9.GetPgid() > EV_GROUP_START);
    CHECK(ig10.GetPgid() > EV_GROUP_START);

    g10[1] = PinM("Pin13");
    CHECK(g9 == g10);
    CHECK_EQUAL(PinM("Pin4"),g7[0]);
    g7[0] = p1;
    CHECK_EQUAL(p1,ig7[0]);
    for(int it = 0; it < 4; ++it)
        g7[it] = g9[it];
    CHECK(g9 == g7);
    CHECK_EQUAL(g9,g7);
    for(int it = 0; it < 4; ++it)
    {
        CHECK_EQUAL(g9[it],ig7[it]);
        CHECK_EQUAL(g9[it],g7[it]);
    }

    PinM pm1 = g9[0];
    pm1 = "Pin6";
    CHECK_EQUAL(pm1,PinM("Pin6"));
}

// ***************************************************************************** 

TEST(PinMLArrayOfPinML)
{
    CheckPgidAllocCount checkAllocCount;

    PinML m1("PG1");
    PinML m2("PG2");
    PinML m3("PG3");
    PinML m4("PG4");
    PinML mAll("All_Pins");
    ArrayOfPinML am1(m1);
    CHECK_EQUAL(1,am1.GetSize());
    CHECK_EQUAL(m1,am1[0]);
    PinML ml1(am1);
    CHECK_EQUAL(m1,am1);
    ArrayOfPinML am2(4);
    am2[0] = m1;
    am2[1] = m2;
    am2[2] = m1 + m2;
    am2[3] = mAll;
    PinML ml2(am2);
    CHECK_EQUAL(mAll,ml2);
    am2[3] = m3;
    ml2 = am2;
    CHECK_EQUAL(m1 + m2 + m3,ml2);
    am1 = mAll;
    CHECK_EQUAL(1,am1.GetSize());
    CHECK_EQUAL(mAll,am1[0]);
    am2[3] = m1 + m2 + m3 + m4;
    CHECK_EQUAL(mAll,am2[3]);
    ml2 = am2;
    CHECK_EQUAL(mAll,ml2);
    am2[3] = m3 + m4;
    ml2 = am2;
    CHECK_EQUAL(mAll,ml2);
    am2[3] = m4;
    ml2 = am2;
    CHECK_EQUAL(m1 + m2 + m4,ml2);
}



TEST(SitesWithHole)
{
    // Without the fixes from SPR136463, the below code will print a number of errors
    CheckPgidAllocCount checkAllocCount;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_5_Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        CheckPgidAllocCount checkAllocCount;

    	EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

        UTL::SITE arr[4] = { SITE_1, SITE_3, SITE_4, SITE_5 };

        utl_Sites::SetLoadedSites(arr,4);
        utl_Sites::SetEnabledSites(arr,4);
        utl_Sites::SetSelectedSites(arr,4);
        utl_Sites::SetActiveSites(arr,4);

	int num_pins = lb -> NumOfPins();
	VIntArray ChanUsed(false);
	int ii = 0;
        for (ii = 0; ii < num_pins; ii++) {
            PackagePin *pp = lb -> GetPin(ii);
            if ((pp != NULL) && (pp -> GetPinName()[0] != 'S')) {
                int num_connections = pp -> GetNumConnections ();
                for (int cnum = 0; cnum < num_connections; cnum++) {
                    Connection *Conn = pp -> GetConnection (cnum);
                    if (Conn != NULL) {
                        int pgid = Conn -> GetPgid();
                        const char *cname = pp -> GetPinName(pgid);
                        if ((cname != NULL) && (strlen(cname) > 0)) {
			    PinM p1 = cname;
			    CHECK(p1.ValidPin());
                            CHECK(p1.Valid());
                            if (p1.GetPinType() == "NullP")
                                continue;
			    IntM ResI = p1.GetResourceInstance();
			    IntM Slot = p1.GetSlotNumber();
			    IntM Chan = p1.GetSlotChannel(); 
			    for (int s1 = SITE_1; s1 <= SITE_5; s1++) {
                                if (s1 == SITE_2) continue;
				StringS tmpChn = p1.GetChannelName((SITE)s1);
			    	const char *chn = tmpChn;
			    	if ((chn != NULL) && (strlen(chn) > 0) && (isdigit(chn[0]))) {
				    int t_pin = atoi(chn);
				    if ((t_pin >= 0) && (t_pin < 1024)) {
					CHECK(ChanUsed[t_pin] == false);
					ChanUsed[t_pin] = true;
				    }
				}
			    	CHECK(ResI[SITE(s1)] >= 0);
			    	CHECK(Slot[SITE(s1)] >= 0);
			    	CHECK(Chan[SITE(s1)] >= 0);
			    }
			    PinML g1 = cname;
			    CHECK(g1.ValidGroup());
			    CHECK(g1[0] == p1);
                            p1.Clear();
			    CHECK(!p1.ValidPin());
                            CHECK(!p1.Valid());
			}
		    }
		}
	    }
	}
    }
}


//#define DO_LOG

#ifdef DO_LOG
    #define PrintMsg(x) PrintMessage(x)
#else
    #define PrintMsg(x)
#endif

void PrintMessage(string msg)
{
    cout << msg << endl;
}

TEST(DynamicPinValidatatorTest)
{
    PrintMsg("----------------------------------");
    PrintMsg("   DynamiPinValidatorTest Starts  ");
    PrintMsg("----------------------------------");

    CheckPgidAllocCount checkAllocCount;

    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_2_Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        CheckPgidAllocCount checkAllocCount;

        EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
    }
    utl_DynamicPinValidator& DynamicPinValidator = utl_DynamicPinValidator::getInstance();
    CHECK(DynamicPinValidator.GetValidationContext() == false);

    PrintMsg( "   Try to set Active Section before setting Validation Context..." );
    DynamicPinValidator.SetActiveSection(5);

    PrintMsg( "   Set Validation Context to false..." );
    DynamicPinValidator.SetValidationContext(false);
    CHECK(DynamicPinValidator.GetValidationContext() == false);

    PrintMsg( "   Try to set Validation Context with insufficient data...6 errors expected" );
    DynamicPinValidator.SetValidationContext(true);
    DynamicPinValidator.SetValidationContext(true, -1);
    DynamicPinValidator.SetValidationContext(true, 5);
    DynamicPinValidator.SetValidationContext(true, 5, "CTest");
    DynamicPinValidator.SetValidationContext(true, 5, "CTest", 3);
    std::vector<const char*> sectionNames;   
    DynamicPinValidator.SetValidationContext(true, 5, "CTest", 3, sectionNames);

    PrintMsg( "   Set Validation Context with sufficient data..." );
    const char *section1("SectionA");
    const char *section2("SectionB");
    const char *section3("SectionC");
    sectionNames.push_back(section1);
    sectionNames.push_back(section2);
    sectionNames.push_back(section3);
    DynamicPinValidator.SetValidationContext(true, 5, "CTest", 3, sectionNames);
    CHECK(DynamicPinValidator.GetValidationContext() == true);

    PrintMsg( "   Set ActiveSection to SectionA..." );
    DynamicPinValidator.SetActiveSection(0);

    PrintMsg( "   Start TestGroup TG3 in SectionA and submit Digital Setup pins..." );
    PinML pinsPG1 = "PG1";
    PinML pinsPG2 = "PG2";
    DynamicPinValidator.StartTestGroup("TG3", pinsPG1);
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG1) == true);
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG2) == false);

    PrintMsg( "   Switch to SectionB.  This section does not have any Digital Setup Object..." );
    DynamicPinValidator.SetActiveSection(1);
    PinML emptyPinML;
    DynamicPinValidator.StartTestGroup("TG1", emptyPinML);   
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG1) == false);
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG2) == false);

    PrintMsg( "   Validate with non-overlapping pins..." );
    DynamicPinValidator.ValidatePins(pinsPG2, "", false);
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG1) == false);
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG2) == true);

    PrintMsg( "   Validate with overlapping pins.  Try to use pins currently in-use by SectionA...2 errors expected" );
    DynamicPinValidator.ValidatePins(pinsPG1, "", false);
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG1) == false);

    PinML pin3 = "Pin3";
    DynamicPinValidator.ValidatePins(pin3, "", false);

    PrintMsg( "   Switch to SectionC..." );
    DynamicPinValidator.SetActiveSection(2);
    PinML pinsPG3 = "PG3";
    DynamicPinValidator.StartTestGroup("TG2", pinsPG3);   
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG1) == false);
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG3) == true);
    
    PrintMsg( "   Switch to SectionA and End TG3 (which also release the pins)..." );
    DynamicPinValidator.SetActiveSection(0);
    DynamicPinValidator.EndTestGroup();
    CHECK(DynamicPinValidator.IsPinInContext(pinsPG1) == false);

    PrintMsg( "   Switch to SectionB and reuse pins released by SectionA..." );
    DynamicPinValidator.SetActiveSection(1);
    DynamicPinValidator.ValidatePins(pinsPG1, "", false);

    PrintMsg( "   Validate 2nd set of pins for API..." );
    PinML dataPins = "PG4";
    PinML sharedPins_duplicate = "S300";
    DynamicPinValidator.ValidatePins(dataPins, "", false);   
    CHECK(DynamicPinValidator.IsPinInContext(dataPins) == true);
    CHECK(DynamicPinValidator.IsPinInContext(sharedPins_duplicate) == true);

    PrintMsg( "   Switch to SectionA and try to start Test Group with Digital Setup pins currently in use by" );
    PrintMsg( "   SectionB APIs and SectionC...1 error expected..." );
    DynamicPinValidator.SetActiveSection(0);
    PinML mixedPins = "PG1";
    mixedPins += "PG3";
    DynamicPinValidator.StartTestGroup("TG2", mixedPins);
    CHECK(DynamicPinValidator.IsPinInContext(mixedPins) == false);

    PrintMsg( "   Try to start another Test Group in SectionA with Digital Setup pins that share resources with" ); 
    PrintMsg( "   Pins currently in use by SectionB APIs..." );
    PinML sharedPins = "S300";
    DynamicPinValidator.StartTestGroup("TG3", sharedPins);

    PrintMsg( "   Try to start another Test Group in SectionA with Digital Setup pins that share resources with" ); 
    PrintMsg( "   Pins currently in use by SectionC APIs..." );
    PinML sharedPins2 = "S302";
    DynamicPinValidator.StartTestGroup("TG3", sharedPins2);

    PrintMsg( "   Reset Validation Context");
    PrintMsg( "   EndTestGroup() was not called for SectionB, still all bitsets are cleared");
    DynamicPinValidator.SetValidationContext(false);

    PrintMsg( "   Try to EndTestGroup for SectionB now..."); 
    PrintMsg( "   -- 1 error expected --" );
    DynamicPinValidator.EndTestGroup();

    PrintMsg( "----------------------------------" );
    PrintMsg( "   DynamiPinValidatorTest Ends    " );
    PrintMsg( "----------------------------------" );

}

TEST(VOID)
{
    PinML pins(UTL_VOID);
    PinM pin("Pin1");
    CHECK(pin.Valid());
    pins = pin;
    CHECK(pins.Valid());
    CHECK(pins == pin);
}

TEST(GetInstrumentNames)
{
    const utl_PinM pin0 = utl_PinM::GetInternal(PinM("Pin0"));
    CHECK_EQUAL("FX1,FXHV,FX2", pin0.GetInstrumentNames());

    const utl_PinM pin15 = utl_PinM::GetInternal(PinM("Pin15"));
    CHECK_EQUAL("FX1,FXHV,FX2", pin15.GetInstrumentNames());
}

TEST(PathResistance)
{
    PinM pin("Pin1");
    CHECK_EQUAL(0.0, pin.GetPathResistance());
    FloatM pinRes(1.5);
    pinRes[SITE_2] = 2.5;
    pin.SetPathResistance(pinRes);
    CHECK_EQUAL(pinRes, pin.GetPathResistance());
    pin.SetPathResistance(pinRes); // add resistance

    PinML pins("PG1");
    FloatS1D arr(4, 0.0), arr2(4, 0.0);
    arr[1]  = 3.0; // Pin1: 1.5 + 1.5
    arr2[1] = 5.0; // Pin1: 2.5 + 2.5
    FloatM1D res(arr);
    res[SITE_2] = arr2;
    CHECK_EQUAL(res, pins.GetPathResistance());

    // check path resistance is cleared
    Loadboard *lb = (Loadboard *)TR_FindSymbol("Adapterboard_5_Sites", EV_LOADBOARD);
    CHECK(lb);
    EV_CURTP->SetActiveLoadboard(lb);
    CHECK_EQUAL(0.0, pins.GetPathResistance());
}

TEST(SPR168599)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_Site_1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        PinM p1 = "Pin1";
        CHECK(p1.Valid());
        PinM p2 = "NotValidPin1";
        CHECK(p2.Valid() == false);
        p2 = "NotValidPin2";
        CHECK(p2.Valid() == false);
        PinM p3 = "PinN";
        CHECK(p3.Valid());
        PinM p4 = "PinN2";
        CHECK(p4.Valid() == false);
        StringS not_valid_name = "NotValidPin3";
        PinM p5 = not_valid_name;
        CHECK(p5.Valid() == false);
        not_valid_name = "NotValidPin4";
        p5 = not_valid_name;
        CHECK(p5.Valid() == false);
        PinML pg1 = "Pin1";
        PinML pg2 = "NotValidPinInPG";
        PinML pg3 = "PinN";
    }
}

TEST(SPR177542)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_Site_1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        PinML test1 = "PG1";
        CHECK(test1.GetNumPins() == 4);
        PinML test2 = "PG1-Pin1";
        CHECK(test2.GetNumPins() == 3);
        PinML test3 = "PG1-Pin1-Pin2";
        CHECK(test3.GetNumPins() == 2);
        PinML test4 = "PG1-Pin1-Pin2-Pin3";
        CHECK(test4.GetNumPins() == 1);
    }
}

bool LocalSetup()
{
    return true;
}

CheckPgidAllocCount checkAllocCount(false);

// ***************************************************************************** 

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("PinIntegration.uno", LocalSetup);
