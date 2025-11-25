// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <TestProg.hxx>

#include <Unison.h>		// global definitions 
#include <BaseObjSupport.h>
#include <unit_test/LtxSutMacros.h>

// ***************************************************************************** 
#include <sys/time.h>

using namespace std;

double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

// ***************************************************************************** 

TEST (NoSitesTest)
{
    EV_CURTP->AddOverallLoadedSite(1);
    EV_CURTP->AddOverallLoadedSite(2);

    utl_Sites * activeSites = utl_Sites::GetActiveSites();
    
    RunTime.SetActiveSites(SITE_1 + SITE_2);
    CHECK( activeSites && activeSites->IsEqualToLoadedSites() );

    RunTime.SetActiveSites(NO_SITES + NO_SITES);
    RunTime.SetActiveSites(NO_SITES);

}

TEST(ExternalSiteTests)
{
							// GetLargestSite method
    CHECK(LoadedSites.GetLargestSite() == SITE_1);
    CHECK(ActiveSites.GetLargestSite() == SITE_1);

    EV_CURTP->GetOverallLoadedSites().SetSite(ev_SiteNumber(1));
    for (int si1 = 2; si1 <= 8; si1++)
    	EV_CURTP -> GetOverallLoadedSites().AddSite(ev_SiteNumber(si1));

    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    arr1[2] = SITE_3;
    arr1[3] = SITE_4;
    arr1[4] = SITE_7;
    arr1[5] = SITE_8;
    arr1[6] = SITE_5;
    arr1[7] = SITE_6;
    utl_Sites::SetLoadedSites(arr1, 8);

    CHECK(LoadedSites.GetLargestSite() == SITE_8);
							// should propagate to Active sites
    CHECK(ActiveSites.GetLargestSite() == SITE_8);
							// internal GetLoadedSites method
    int nsites = 0;
    const SITE *arr2 = utl_Sites::GetLoadedSites(nsites);
    CHECK(nsites == 8);
    CHECK(arr2[0] == SITE_1);
    CHECK(arr2[1] == SITE_2);
    CHECK(arr2[2] == SITE_3);
    CHECK(arr2[3] == SITE_4);
    CHECK(arr2[4] == SITE_5);
    CHECK(arr2[5] == SITE_6);
    CHECK(arr2[6] == SITE_7);
    CHECK(arr2[7] == SITE_8);

							// IsSiteEnabled method
    int ii = 0;
    for (ii = SITE_1; ii <= SITE_8; ii++)
    	CHECK(LoadedSites.IsSiteEnabled((SITE)ii));
    for (ii = SITE_9; ii < MAX_SUPPORTED_SITES; ii++)
    	CHECK(LoadedSites.IsSiteEnabled((SITE)ii) == false);
							// operator = SITE
    RunTime.SetActiveSites(SITE_5);
    CHECK(ActiveSites.GetLargestSite() == SITE_5);
    for (ii = SITE_1; ii < MAX_SUPPORTED_SITES; ii++)
	if (ii == SITE_5)
    	    CHECK(ActiveSites.IsSiteEnabled((SITE)ii));
	else
    	    CHECK(ActiveSites.IsSiteEnabled((SITE)ii) == false);
    arr2 = utl_Sites::GetActiveSites(nsites);
    CHECK(nsites == 1);
    CHECK(arr2[0] == SITE_5);
							// operator == SITE
    CHECK(ActiveSites == SITE_5);
							// operator != SITE
    CHECK(ActiveSites != SITE_4);
    CHECK(ActiveSites != SITE_6);
							// operator < SITE, remember set operators
    CHECK((ActiveSites < SITE_6) == false);
							// operator <= SITE
    CHECK(ActiveSites <= SITE_5);
							// operator > SITE
    CHECK((ActiveSites > SITE_6) == false);
							// operator >= SITE
    CHECK(ActiveSites >= SITE_5);
							// operator += SITE
    RunTime.SetActiveSites(ActiveSites + SITE_7);
    CHECK(ActiveSites.GetLargestSite() == SITE_7);
    arr2 = utl_Sites::GetActiveSites(nsites);
    CHECK(nsites == 2);
    CHECK(arr2[0] == SITE_5);
    CHECK(arr2[1] == SITE_7);
							// operator = Sites    
    Sites S1 = ActiveSites;
    CHECK(S1.GetLargestSite() == SITE_7);
    CHECK(S1.IsSiteEnabled(SITE_5));
    CHECK(S1.IsSiteEnabled(SITE_6) == false);
    CHECK(S1.IsSiteEnabled(SITE_7));
							// operator + SITE
    RunTime.SetActiveSites(S1 + SITE_3);
    CHECK(ActiveSites.GetLargestSite() == SITE_7);
    arr2 = utl_Sites::GetActiveSites(nsites);
    CHECK(nsites == 3);
    CHECK(arr2[0] == SITE_3);
    CHECK(arr2[1] == SITE_5);
    CHECK(arr2[2] == SITE_7);
							// operator -= SITE
    RunTime.SetActiveSites(ActiveSites - SITE_7);
    CHECK(ActiveSites.GetLargestSite() == SITE_5);
    arr2 = utl_Sites::GetActiveSites(nsites);
    CHECK(nsites == 2);
    CHECK(arr2[0] == SITE_3);
    CHECK(arr2[1] == SITE_5);

    RunTime.SetActiveSites(ActiveSites - SITE_5);
    RunTime.SetActiveSites(ActiveSites + SITE_2);
    CHECK(ActiveSites.GetLargestSite() == SITE_3);
    arr2 = utl_Sites::GetActiveSites(nsites);
    CHECK(nsites == 2);
    CHECK(arr2[0] == SITE_2);
    CHECK(arr2[1] == SITE_3);

    Sites S2 = ActiveSites;
							// operator == Sites
    CHECK(ActiveSites == S2);
							// operator <= Sites
    CHECK(ActiveSites <= S2);
							// operator >= Sites
    CHECK(ActiveSites >= S2);
							// operator != Sites
    CHECK(ActiveSites != S1);
    CHECK(ActiveSites > SITE_2);
    CHECK(ActiveSites >= SITE_2);
							// operator += Sites
    RunTime.SetActiveSites(ActiveSites + S1);
    CHECK(ActiveSites.GetLargestSite() == SITE_7);
    arr2 = utl_Sites::GetActiveSites(nsites);
    CHECK(nsites == 4);
    CHECK(arr2[0] == SITE_2);
    CHECK(arr2[1] == SITE_3);
    CHECK(arr2[2] == SITE_5);
    CHECK(arr2[3] == SITE_7);
							// operator < Sites
    CHECK(S1 < ActiveSites);
    CHECK(S2 < ActiveSites);
							// operator > Sites
    CHECK(ActiveSites > S1);
    CHECK(ActiveSites > S2);
							// operator -= Sites
    RunTime.SetActiveSites(ActiveSites - S2);
    CHECK(ActiveSites.GetLargestSite() == SITE_7);
    arr2 = utl_Sites::GetActiveSites(nsites);
    CHECK(nsites == 2);
    CHECK(arr2[0] == SITE_5);
    CHECK(arr2[1] == SITE_7);

    RunTime.SetActiveSites(ActiveSites + S2);
    SITE arr3[MAX_SUPPORTED_SITES];
    nsites = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	arr3[nsites++] = *si1;
    CHECK(nsites = 4);
    CHECK(arr3[0] == SITE_2);
    CHECK(arr3[1] == SITE_3);
    CHECK(arr3[2] == SITE_5);
    CHECK(arr3[3] == SITE_7);
    nsites = 0;
    SiteIter si2;
    for (si2 = LoadedSites.Begin(); !si2.End(); ++si2)
	arr3[nsites++] = *si2;
    CHECK(nsites = 8);
    CHECK(arr3[0] == SITE_1);
    CHECK(arr3[1] == SITE_2);
    CHECK(arr3[2] == SITE_3);
    CHECK(arr3[3] == SITE_4);
    CHECK(arr3[4] == SITE_5);
    CHECK(arr3[5] == SITE_6);
    CHECK(arr3[6] == SITE_7);
    CHECK(arr3[7] == SITE_8);
    nsites = 0;
    for (si2 = S2.RBegin(); !si2.REnd(); --si2)
	arr3[nsites++] = *si2;
    CHECK(nsites = 2);
    CHECK(arr3[0] == SITE_3);
    CHECK(arr3[1] == SITE_2);
    nsites = 0;
    for (si2 = LoadedSites.RBegin(); !si2.REnd(); --si2)
	arr3[nsites++] = *si2;
    CHECK(nsites = 8);
    CHECK(arr3[0] == SITE_8);
    CHECK(arr3[1] == SITE_7);
    CHECK(arr3[2] == SITE_6);
    CHECK(arr3[3] == SITE_5);
    CHECK(arr3[4] == SITE_4);
    CHECK(arr3[5] == SITE_3);
    CHECK(arr3[6] == SITE_2);
    CHECK(arr3[7] == SITE_1);
}

TEST(ActiveLoadedSites)
{
    Sites backup = ActiveSites;
    RunTime.SetActiveSites(SITE_1 + SITE_2);

    {
        Sites sites = ACTIVE_SITES;
        CHECK_EQUAL(sites, ActiveSites);
    }
    {
        Sites sites = LOADED_SITES;
        CHECK_EQUAL(sites, LoadedSites);
    }
    {
        Sites sites;
        sites = ACTIVE_SITES;
        CHECK_EQUAL(sites, ActiveSites);
    }
    {
        Sites sites;
        sites = LOADED_SITES;
        CHECK_EQUAL(sites, LoadedSites);
    }
    {
        Sites sites;
        sites += SITE_1;
        sites -= ACTIVE_SITES;

        CHECK_EQUAL(0, sites.GetNumSites());

        sites += LOADED_SITES;
        sites -= ACTIVE_SITES;

        CHECK_EQUAL(6, sites.GetNumSites());

        CHECK_EQUAL(sites == LOADED_SITES, sites == LoadedSites);
        CHECK_EQUAL(sites == ACTIVE_SITES, sites == ActiveSites);
        
        CHECK_EQUAL(sites < LOADED_SITES, sites < LoadedSites);
        CHECK_EQUAL(sites < ACTIVE_SITES, sites < ActiveSites);

        CHECK_EQUAL(sites <= LOADED_SITES, sites <= LoadedSites);
        CHECK_EQUAL(sites <= ACTIVE_SITES, sites <= ActiveSites);
        
        CHECK_EQUAL(sites > LOADED_SITES, sites > LoadedSites);
        CHECK_EQUAL(sites > ACTIVE_SITES, sites > ActiveSites);
        
        CHECK_EQUAL(sites >= LOADED_SITES, sites >= LoadedSites);
        CHECK_EQUAL(sites >= ACTIVE_SITES, sites >= ActiveSites);
    }
    RunTime.SetActiveSites(backup);
}

TEST(SiteIterTest)
{
    cout << "-- 6 expected errors --" << endl;
    SiteIter si1;

    for (si1.Begin(); !si1.End(); ++si1) // .Begin causes invalid SiteIter error
	CHECK(false);

    si1.RBegin();   // Invalid SiteIter error
    ++si1;          // Invalid SiteIter error
    --si1;          // Invalid SiteIter error
    (*si1);         // Invalid SiteIter error
    si1.GetValue(); // Invalid SiteIter error

    cout << "-----------------------" << endl;
}

TEST(SiteOperatorTest)
{
    Sites st1;
    st1 += SITE_1;
    st1 += SITE_2;
    st1 += SITE_3;

    Sites st2 = SITE_1 + SITE_2 + SITE_3;
    CHECK_EQUAL(st1, st2);
    CHECK_EQUAL(3, st2.GetNumSites());
    CHECK_EQUAL(st1.GetNumSites(), st2.GetNumSites());

    st1 += SITE_4;

    Sites st3 = SITE_4 + st2;
    CHECK_EQUAL(st1, st3);
    CHECK_EQUAL(4, st3.GetNumSites());
    CHECK_EQUAL(st1.GetNumSites(), st3.GetNumSites());
    st3 = st2 + SITE_4;
    CHECK_EQUAL(st1, st3);
    CHECK_EQUAL(4, st3.GetNumSites());
    CHECK_EQUAL(st1.GetNumSites(), st3.GetNumSites());

    Sites backup = ActiveSites;

    Sites current = ActiveSites;
    CHECK(current != NO_SITES);
    current = NO_SITES;
    CHECK(current == NO_SITES);

    current = ActiveSites;

    Sites noSites = SITE_1;
    noSites -= SITE_1;
    RunTime.SetActiveSites(noSites);

    CHECK(current != NO_SITES);
    CHECK(noSites == NO_SITES);
    CHECK(ActiveSites == ACTIVE_SITES);
    CHECK(ActiveSites != LOADED_SITES);
    CHECK(LoadedSites == LOADED_SITES);
    CHECK(LoadedSites != ACTIVE_SITES);

    current = NO_SITES;

    CHECK(current == NO_SITES);

    RunTime.SetActiveSites(backup);
}

TEST(OStreamTest)
{
    SiteIter it1 = ActiveSites.Begin();
    std::stringstream strm;
    strm << it1;
    CHECK_EQUAL(strm.str().c_str(),StringS("SITE_2"));

    ++it1;
    strm.str("");
    strm << it1;
    CHECK_EQUAL(strm.str().c_str(),StringS("SITE_3"));

    Sites st1 = ActiveSites;
    CHECK_EQUAL(4,st1.GetNumSites());
    CHECK_EQUAL(ActiveSites.GetNumSites(),st1.GetNumSites());
    CHECK_EQUAL(ActiveSites,st1);

    strm.str("");
    strm << ActiveSites;
    string as = strm.str();
    strm.str("");
    strm << st1;
    string ss = strm.str();
    CHECK(ss.compare(as) == 0);

    Sites st2;
    st2 += SITE_1;
    CHECK_EQUAL(SITE_1, st2);
    CHECK_EQUAL(1,st2.GetNumSites());
    st2 += st1;
    CHECK_EQUAL(5,st2.GetNumSites());
    st2 -= st1;
    CHECK_EQUAL(1,st2.GetNumSites());
    st2 = NO_SITES;
    CHECK_EQUAL(0,st2.GetNumSites());
}

// ***************************************************************************** 

TEST(TestCascade)
{
    RunTime.SetActiveSites(LoadedSites);
    int nsites = 0;
    CHECK(ActiveSites.GetNumSites() == 8);
    CHECK(ActiveSites.GetLargestSite() == SITE_8);
    /*const SITE *arr1 =*/ utl_Sites::GetActiveSites(nsites);
    CHECK(nsites == 8);

    SITE SArr[8];
    int ii;
    for (ii = 0; ii < 8; ii++)
	SArr[ii] = SITE(ii + 1);

    SiteIter s1;
    int cnt = 0;

    for (ii = 7; ii >= 0; ii--) {
    	utl_Sites::SetSelectedSites(SArr, ii);
    	utl_Sites::SetEnabledSites(SArr, 8);			// Enabled is filtered by Selected
    	utl_Sites::SetActiveSites(SArr, 8);			// Active is filtered by Enabled
    	CHECK(EnabledSites.GetNumSites() == ii);
    	CHECK(EnabledSites.GetLargestSite() == SITE(ii));
    	/*arr1 =*/ utl_Sites::GetEnabledSites(nsites);
    	CHECK(nsites == ii);
	cnt = 0;
	for (s1 = EnabledSites.Begin(); !s1.End(); ++s1)
	    cnt++;
	CHECK(cnt == ii);
//    cout << "Enabled: nsites = " << nsites << ", " << ActiveSites.GetNumSites() << " - MaxSite = " << ActiveSites.GetLargestSite() << endl;
    	CHECK(ActiveSites.GetNumSites() == ii);
    	CHECK(ActiveSites.GetLargestSite() == SITE(ii));
    	/*arr1 =*/ utl_Sites::GetActiveSites(nsites);
    	CHECK(nsites == ii);
	cnt = 0;
	for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
	    cnt++;
	CHECK(cnt == ii);
//    cout << "Active: nsites = " << nsites << ", " << ActiveSites.GetNumSites() << " - MaxSite = " << ActiveSites.GetLargestSite() << endl;
    }
}

#include <etic/EVe_Sites.hxx>

static void remove_sites(ev_SiteInfo &sinfo, int *sites, int nsites)
{
    if (sites != NULL)
        for (int ii = 0; ii < nsites; ii++)
            sinfo.RemoveSite(sites[ii]);
}

TEST(TestEVeSites)
{
    int sn;
    for (sn = 1; sn <= 8; sn++)
        EV_CURTP -> AddOverallLoadedSite(sn);			// open up loaded sites to 8 sites
    set_loaded_sites();						// should propagate the loaded sites to everything
    for (sn = 1; sn <= 8; sn++)
        CHECK_EQUAL(LoadedSites.IsSiteEnabled(SITE(sn)), true);		// check all the way down in Unison

    ev_SiteInfo allsites = EV_CURTP -> GetLoadedSites();
    ev_SiteInfo sites1(allsites);
    int subset1[] = { 2, 5, 7 };
    remove_sites(sites1, subset1, sizeof(subset1) / sizeof(subset1[0]));
    ev_SiteInfo sites2(allsites);
    int subset2[] = { 2, 3, 5, 6, 7 };
    remove_sites(sites2, subset2, sizeof(subset2) / sizeof(subset2[0]));

    set_active_sites(sites1);
    for (sn = 1; sn <= 8; sn++)
        CHECK_EQUAL(ActiveSites.IsSiteEnabled(SITE(sn)), sites1.IsSiteSet(sn) ? true : false);
			// Restore
    set_active_sites(allsites);
    for (sn = 1; sn <= 8; sn++)
        CHECK_EQUAL(ActiveSites.IsSiteEnabled(SITE(sn)), true);	
    
    EV_CURTP -> GetEnabledSites() = sites1;
    set_active_sites(allsites);
    for (sn = 1; sn <= 8; sn++)
        CHECK_EQUAL(ActiveSites.IsSiteEnabled(SITE(sn)), sites1.IsSiteSet(sn) ? true : false);

    force_active_sites(allsites);
    for (sn = 1; sn <= 8; sn++)
        CHECK_EQUAL(ActiveSites.IsSiteEnabled(SITE(sn)), allsites.IsSiteSet(sn) ? true : false);

    force_active_sites(sites2);
    for (sn = 1; sn <= 8; sn++)
        CHECK_EQUAL(ActiveSites.IsSiteEnabled(SITE(sn)), sites2.IsSiteSet(sn) ? true : false);
    set_active_sites(sites1);
    for (sn = 1; sn <= 8; sn++)
        CHECK_EQUAL(ActiveSites.IsSiteEnabled(SITE(sn)), sites1.IsSiteSet(sn) ? true : false);

}

TEST(ReadOnlySites)
{
    // There was a bug where Selected, Enabled, and Suspended sites would be
    // smart copied instead of fully copied. See SPR 171518

    UTL::Sites act { ActiveSites };
    UTL::Sites ena { EnabledSites };
    UTL::Sites sel { SelectedSites };
    UTL::Sites loa { LoadedSites };
    UTL::Sites sus { SuspendedSites };

    CHECK_EQUAL(act, SITE_1+SITE_3+SITE_4+SITE_6+SITE_8);
    CHECK_EQUAL(ena, SITE_1+SITE_3+SITE_4+SITE_6+SITE_8);
    CHECK_EQUAL(sel, SITE_1+SITE_2+SITE_3+SITE_4+SITE_5+SITE_6+SITE_7+SITE_8);
    CHECK_EQUAL(loa, SITE_1+SITE_2+SITE_3+SITE_4+SITE_5+SITE_6+SITE_7+SITE_8);
    CHECK_EQUAL(sus.GetNumSites(), 0); // SuspendedSites is NO_SITES by set_loaded_sites() above

    SITE arr[]      { SITE_1, SITE_4, SITE_8 };
    SITE origAct[]  { SITE_1, SITE_3, SITE_4, SITE_6, SITE_8 };
    SITE origLoad[] { SITE_1, SITE_2, SITE_3, SITE_4, SITE_5, SITE_6, SITE_7, SITE_8 };

    utl_Sites::SetActiveSites(arr, 3);
    utl_Sites::SetEnabledSites(arr, 3);
    utl_Sites::SetSelectedSites(arr, 3);
    utl_Sites::SetLoadedSites(arr, 3);
    utl_Sites::SetSuspendedSites(arr, 3);

    CHECK_EQUAL(act, SITE_1+SITE_3+SITE_4+SITE_6+SITE_8);
    CHECK_EQUAL(ena, SITE_1+SITE_3+SITE_4+SITE_6+SITE_8);
    CHECK_EQUAL(sel, SITE_1+SITE_2+SITE_3+SITE_4+SITE_5+SITE_6+SITE_7+SITE_8);
    CHECK_EQUAL(loa, SITE_1+SITE_2+SITE_3+SITE_4+SITE_5+SITE_6+SITE_7+SITE_8);
    CHECK_EQUAL(sus.GetNumSites(), 0);

    CHECK_EQUAL(ActiveSites,    SITE_1+SITE_4+SITE_8);
    CHECK_EQUAL(EnabledSites,   SITE_1+SITE_4+SITE_8);
    CHECK_EQUAL(SelectedSites,  SITE_1+SITE_4+SITE_8);
    CHECK_EQUAL(LoadedSites,    SITE_1+SITE_4+SITE_8);
    CHECK_EQUAL(SuspendedSites, SITE_1+SITE_4+SITE_8);
    
    utl_Sites::SetLoadedSites(origLoad, 8);
    utl_Sites::SetSuspendedSites(origLoad, 8);
    utl_Sites::SetSelectedSites(origLoad, 8);
    utl_Sites::SetEnabledSites(origAct, 5);
    utl_Sites::SetActiveSites(origAct, 5);
}

// ***************************************************************************** 

SIMPLE_RUN_ALL()
