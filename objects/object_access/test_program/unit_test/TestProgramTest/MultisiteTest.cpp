// ****************************** Unison ***************************************
// UODXrefTest.cpp
// Unit test code for GenericUODPatXref objects for backward tracaebility from 
// segment lookup tester address to source address.
// ****************************** Unison ***************************************

#include <TestProg.hxx>

#include <unit_test/LtxSutMacros.h>
#include <BaseObjSupport.h>


//============================================================================
//.
//============================================================================
TEST(MultisiteCreation)
{
    int max_site = 8;
    ev_SiteInfo loaded_site_info(EV_CURTP->GetOverallLoadedSites());
    for (int jj=1; jj<=max_site; jj++) {
	if( jj == 1)
	    loaded_site_info.SetSite(jj);
	else
	    loaded_site_info.AddSite(jj);
    }
    EV_CURTP->GetOverallLoadedSites().SetSite(loaded_site_info);

    // check that all Sites have 1-8 set
    for (int ii=1; ii<=max_site; ii++) {
	CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
    }

    // Set LoadedSites for 2, 4, 6, 8
    EV_CURTP->GetLoadedSites().RemoveSite(1);
    EV_CURTP->GetLoadedSites().RemoveSite(3);
    EV_CURTP->GetLoadedSites().RemoveSite(5);
    EV_CURTP->GetLoadedSites().RemoveSite(7);

    // Check for correct sites
    for (int ii=1; ii<=max_site; ii++) {
	if ((ii % 2) == 0) { // even sites
	    CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	}
	else { // odd sites
	    CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
	    CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	}
    }
 
    for (int cnt=0; cnt<4; cnt++) {
	// Remove site 4 from OverallSelectedSites
	EV_CURTP->GetOverallSelectedSites().RemoveSite(4);
	// Check for correct sites
	for (int ii=1; ii<=max_site; ii++) {
	    if ((ii % 2) == 0) { // even sites
		if (ii == 4) {
		    CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		    CHECK_EQUAL (0, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));		
		    CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		    CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
		}
		else {
		    CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		    CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));		
		    CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		    CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
		}
		CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	    }
	    else { // odd sites
		CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	}
	// Remove site 6 from OverallSelectedSites
	EV_CURTP->GetOverallSelectedSites().RemoveSite(6);
	// Check for correct sites
	for (int ii=1; ii<=max_site; ii++) {
	    if ((ii % 2) == 0) { // even sites
		if ((ii == 4) || (ii == 6)) {
		    CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		    CHECK_EQUAL (0, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));		
		    CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		    CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
		}
		else {
		    CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		    CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));		
		    CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		    CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
		}
		CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	    }
	    else { // odd sites
		CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	}	
    
	// Put back sites 4 and 6
	EV_CURTP->GetOverallSelectedSites().AddSite(4);
	EV_CURTP->GetOverallSelectedSites().AddSite(6);
	// Check for correct sites
	for (int ii=1; ii<=max_site; ii++) {
	    if ((ii % 2) == 0) { // even sites
		CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	    else { // odd sites
		CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	}

	// add site 3 and 7
	EV_CURTP->GetOverallSelectedSites().AddSite(3);
	EV_CURTP->GetOverallSelectedSites().AddSite(7);
	for (int ii=1; ii<=max_site; ii++) {
	    if ((ii % 2) == 0) { // even sites
		CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	    else { // odd sites
		CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	}
   
	// remove sites 3 and 7
	EV_CURTP->GetOverallSelectedSites().RemoveSite(3);
	EV_CURTP->GetOverallSelectedSites().RemoveSite(7);
	for (int ii=1; ii<=max_site; ii++) {
	    if ((ii % 2) == 0) { // even sites
		CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	    else { // odd sites
		if ((ii == 3) || (ii == 7)) {
		    CHECK_EQUAL (0, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		}
		else {
		    CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		}
		CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	}
   
	// add site 3 and 7
	EV_CURTP->GetOverallSelectedSites().AddSite(3);
	EV_CURTP->GetOverallSelectedSites().AddSite(7);
	for (int ii=1; ii<=max_site; ii++) {
	    if ((ii % 2) == 0) { // even sites
		CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	    else { // odd sites
		CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	}
    }
}

TEST(MultisiteLogic)
{
    // OverallLoadedSites have sites 1-8
    // LoadedSites have sites 2, 4, 6, 8
    // OverallSelectedSites will have 1-8
    // SelectedSites will have 2, 4, 6, 8

    int max_site = 8;
    ev_SiteInfo loaded_site_info(EV_CURTP->GetOverallLoadedSites());
    for (int jj=1; jj<=max_site; jj++) {
	if( jj == 1)
	    loaded_site_info.SetSite(jj);
	else
	    loaded_site_info.AddSite(jj);
    }
    EV_CURTP->GetOverallLoadedSites().SetSite(loaded_site_info);

    // check that all Sites have 1-8 set
    for (int ii=1; ii<=max_site; ii++) {
	CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
	CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
    }

    // Set LoadedSites for 2, 4, 6, 8
    EV_CURTP->GetLoadedSites().RemoveSite(1);
    EV_CURTP->GetLoadedSites().RemoveSite(3);
    EV_CURTP->GetLoadedSites().RemoveSite(5);
    EV_CURTP->GetLoadedSites().RemoveSite(7);

    // Check for correct sites
    for (int ii=1; ii<=max_site; ii++) {
	if ((ii % 2) == 0) { // even sites
	    CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	}
	else { // odd sites
	    CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
	    CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	}
    }

    //AND sites with site 1 2, 3, 4
    int num_sites = 4;
    ev_SiteInfo new_sites;
    for (int jj=1; jj<=num_sites; jj++) {
	if( jj == 1)
	    new_sites.SetSite(jj);
	else
	    new_sites.AddSite(jj);
    }
    EV_CURTP->GetOverallSelectedSites() &= new_sites;

    // CHECK for correct sites
    for (int ii=1; ii<=max_site; ii++) {
	if (ii<=num_sites) {
	    if ((ii % 2) == 0) { // even sites
		CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	    else { // odd sites
		CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	    	CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	}
	else {
	    if ((ii % 2) == 0) { // even sites
		CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	    else { // odd sites
		CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
		CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
		CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	    }
	}
    }

    // OR back the sites
    for (int jj=1; jj<=max_site; jj++) {
	if( jj == 1)
	    new_sites.SetSite(jj);
	else
	    new_sites.AddSite(jj);
    }
    EV_CURTP->GetOverallSelectedSites() |= new_sites;
    // Check for correct sites
    for (int ii=1; ii<=max_site; ii++) {
	if ((ii % 2) == 0) { // even sites
	    CHECK_EQUAL (1, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	}
	else { // odd sites
	    CHECK_EQUAL (0, EV_CURTP->GetSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (0, EV_CURTP->GetLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallSelectedSites().IsSiteSet(ii));
	    CHECK_EQUAL (1, EV_CURTP->GetOverallLoadedSites().IsSiteSet(ii));
	    CHECK_EQUAL (0, EV_CURTP->GetEnabledSites().IsSiteSet(ii));
	    CHECK_EQUAL (0, EV_CURTP->GetActiveSites().IsSiteSet(ii));
	}
    }

    // check equality
    int is_equal = (EV_CURTP->GetOverallSelectedSites() == EV_CURTP->GetOverallLoadedSites());
    CHECK_EQUAL (1, is_equal);
    is_equal = (EV_CURTP->GetSelectedSites() == EV_CURTP->GetLoadedSites());
    CHECK_EQUAL (1, is_equal);
    is_equal = (EV_CURTP->GetOverallSelectedSites() == EV_CURTP->GetSelectedSites());
    CHECK_EQUAL (0, is_equal);
}

extern void EnsureAllSitesHaveBin(EVO_Flow *flow);

TEST(SerialNum)
{
    int max_site = 8;
    ev_SiteInfo loaded_site_info(EV_CURTP->GetOverallLoadedSites());
    for (int jj=1; jj<=max_site; jj++) {
	if( jj == 1)
	    loaded_site_info.SetSite(jj);
	else
	    loaded_site_info.AddSite(jj);
    }
    EV_CURTP->GetOverallLoadedSites().SetSite(loaded_site_info);
    EV_CURTP->GetLoadedSites().RemoveSite(3);
    EV_CURTP->GetLoadedSites().RemoveSite(4);

    // create a flow and binmap
    const char *bin_name = "evDefaultBin";
    EVO_Flow *flow = new(BASE_SHMINFO) EVO_Flow("MyMainflow");
    EVO_Bin *bin = new( BASE_SHMINFO )EVO_Bin( bin_name );
    bin->PutHWBin(0);  
    bin->SetBinType( EVB_FAIL );


    // Increment Serial numbers
    int num_execs = 3;
    int ser_num = 1;
    for (int ii=0; ii<num_execs; ii++) {
	EV_CURTP -> UpdateSerial ();
	EnsureAllSitesHaveBin(flow);  // instead of executing.
	EV_CURTP -> IncrementNextSerial (); 
	for (int jj=1; jj<=max_site; jj++) {
	    if ((jj != 3) && (jj != 4)) {
		//fprintf(stdout, "site %d: %d\n", jj, EV_CURTP->GetCurSerial(jj));
		CHECK_EQUAL(ser_num, EV_CURTP->GetCurSerial(jj));
	    }
	    ser_num++;
	}
    }

    for (int ii=0; ii<num_execs; ii++) {
	// remove sites 1, 3, 5 7
	EV_CURTP->GetOverallSelectedSites().RemoveSite(1);
	EV_CURTP->GetOverallSelectedSites().RemoveSite(3);
	EV_CURTP->GetOverallSelectedSites().RemoveSite(5);
	EV_CURTP->GetOverallSelectedSites().RemoveSite(7);

	EV_CURTP -> UpdateSerial ();
	EnsureAllSitesHaveBin(flow);  // instead of executing.
	EV_CURTP -> IncrementNextSerial (); 
	for (int jj=1; jj<=max_site; jj++) {
	    if ((jj % 2) == 0) { // even sites
		if (jj != 4) {
		    //fprintf(stdout, "site %d: %d\n", jj, EV_CURTP->GetCurSerial(jj));
		    CHECK_EQUAL(ser_num, EV_CURTP->GetCurSerial(jj));
		}
		ser_num++;
	    }
	}

	// Put the sites back
	EV_CURTP->GetOverallSelectedSites().AddSite(1);
	EV_CURTP->GetOverallSelectedSites().AddSite(3);
	EV_CURTP->GetOverallSelectedSites().AddSite(5);
	EV_CURTP->GetOverallSelectedSites().AddSite(7);

	EV_CURTP -> UpdateSerial ();
	EnsureAllSitesHaveBin(flow);  // instead of executing.
	EV_CURTP -> IncrementNextSerial (); 
	for (int jj=1; jj<=max_site; jj++) {
	    if ((jj != 3) && (jj != 4)) {
		//fprintf(stdout, "site %d: %d\n", jj, EV_CURTP->GetCurSerial(jj));
		CHECK_EQUAL(ser_num, EV_CURTP->GetCurSerial(jj));
	    }
	    ser_num++;
	}
    }    

    
   
}

// ***************************************************************************** 

SIMPLE_RUN_ALL();
