//
// Copyright (C) LTXC Corporation 2011
//               ALL RIGHTS RESERVED
//
// Module: GlobalVarTestLib.cpp

#include <stdio.h>
#include <vector>
#include <TestProg.hxx>

#include <Unison.h>
#include <unit_test/LtxUtso.h>

GlobalPinM Pin1("Pin1", PinM("Pin1"));
GlobalPinM Pin2("Pin2", PinM("Pin2"));
GlobalPinM Pin3("Pin3", PinM("Pin3"));
GlobalPinM Pin4("Pin4", PinM("Pin4"));

GlobalPinML PG1("PG1", PinML("PG1"));
GlobalPinML PGx("PGx", PinML("PG1+PG2+Pin10"));

static int CountChannels(const PinML &Pins)
{
    if (Pins.Valid()) {
        int nchans = 0;
	for (PinMLIter it1 = Pins.Begin(); !it1.End(); ++it1) {
		IntM Chans = (*it1).GetResourceInstance();
		for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
		    if (Chans[*s1] >= 0)
			nchans++;
	}
        return nchans;
    }
    return 0;
}

TEST(GlobalPinTest_1Site)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_Site_1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
        CHECK(LoadedSites.GetLargestSite() == SITE_1);

	CHECK(CountChannels(Pin1) == 1);
	CHECK(CountChannels(Pin2) == 1);
	CHECK(CountChannels(Pin3) == 1);
	CHECK(CountChannels(Pin4) == 1);

	CHECK(CountChannels(PG1) == 4);
	CHECK(CountChannels(PGx) == 9);

	PinML g1 = Pin1 + Pin3;
	CHECK(CountChannels(g1) == 2);
    }
}

TEST(GlobalPinTest_5Site)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_5_Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
        CHECK(LoadedSites.GetLargestSite() == SITE_5);

	CHECK(CountChannels(Pin1) == 5);
	CHECK(CountChannels(Pin2) == 5);
	CHECK(CountChannels(Pin3) == 5);
	CHECK(CountChannels(Pin4) == 5);

	CHECK(CountChannels(PG1) == 20);
	CHECK(CountChannels(PGx) == 45);

	PinML g1 = Pin1 + Pin3;
	CHECK(CountChannels(g1) == 10);
    }
}

