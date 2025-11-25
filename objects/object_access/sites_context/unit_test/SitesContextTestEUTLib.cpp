////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxUtso.h"
#include "TestProg.hxx"
#include "BaseObjSupport.h"
#include "Unison.h"
#include "UTL_ModelInterface.h"

namespace {
    Sites           loaded, selected, enabled, active, suspended;
  ev_SiteInfo     evLoaded, evSelected, evEnabled, evActive;
  PinM            pin;
  DigitalDrvModeM newMode, newMode2;
};


//-----------------------------------------------------------------------------
TEST(Initialize)
{
  // for unison sites
  loaded   = SITE_1 + SITE_2 + SITE_3 + SITE_4 + SITE_5;
  selected = SITE_2 + SITE_3 + SITE_4 + SITE_5;
  enabled  = SITE_3 + SITE_4 + SITE_5;
  active   = SITE_4;

  // for envision sites
  evActive.AddSite(4);
  evEnabled.AddSite(3);
  evEnabled.AddSite(4);
  evEnabled.AddSite(5);
  evSelected = evEnabled;
  evSelected.AddSite(2);
  evLoaded = evSelected;
  evLoaded.AddSite(1);

  // set pin
  pin = "P00";

  // check initial sites
  CHECK_EQUAL(loaded, LoadedSites);
  CHECK_EQUAL(loaded, SelectedSites);
  CHECK_EQUAL(loaded, EnabledSites);
  CHECK_EQUAL(loaded, ActiveSites);

  // check initial drive mode
  CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pin));
}

//-----------------------------------------------------------------------------
TEST(ChangeSites)
{
  // change envision sites
  EV_CURTP->GetSelectedSites().SiteChanging(evSelected);
  EV_CURTP->GetEnabledSites().SiteChanging(evEnabled);

  // change unison sites
  SITE arr[4] = { SITE_2, SITE_3, SITE_4, SITE_5 };
  utl_Sites::SetSelectedSites(arr, 4);
  utl_Sites::SetEnabledSites(arr + 1, 3);

  // set active sites
  RunTime.SetActiveSites(SITE_4);

  // verify sites are changed
  CHECK_EQUAL(selected, SelectedSites);
  CHECK_EQUAL(enabled,  EnabledSites);
  CHECK_EQUAL(active,   ActiveSites);
  CHECK      (evSelected == EV_CURTP->GetSelectedSites());
  CHECK      (evEnabled  == EV_CURTP->GetEnabledSites());
  CHECK      (evActive   == EV_CURTP->GetActiveSites());

  // change drive mode which changes only active sites
  DIGITAL.SetDriveMode(pin, DIGITAL_DRV_MODE_OFF);

  // verify only the active site value is changed
  const DigitalDrvModeM &mode = DIGITAL.GetDriveMode(pin);
  for (SiteIter itr = LoadedSites.Begin(); !itr.End(); ++itr) {
    if (*itr == SITE_4) // active site
      CHECK_EQUAL(DIGITAL_DRV_MODE_OFF,     mode[*itr]);
    else
      CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, mode[*itr]);
  }
}

//-----------------------------------------------------------------------------
TEST(SitesContext)
{
  // set active sites to selected sites
  DIGITAL_DRV_MODE newMode = DIGITAL_DRV_MODE_LOW;
  {
    SitesContext sitesCxt(SELECTED_SITES_TYPE);

    CHECK_EQUAL(selected, ActiveSites); // verify active sites are set
    CHECK_EQUAL(selected, SelectedSites);
    CHECK_EQUAL(enabled,  EnabledSites);
    CHECK      (evSelected == EV_CURTP->GetActiveSites());

    DIGITAL.SetDriveMode(pin, newMode); // change drive mode

    // verify all selected site values are set
    const DigitalDrvModeM &mode = DIGITAL.GetDriveMode(pin);
    for (SiteIter itr = LoadedSites.Begin(); !itr.End(); ++itr) {
      if (*itr == SITE_1) // not in selected sites
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, mode[*itr]);
      else
        CHECK_EQUAL(newMode, mode[*itr]);
    }
  }
  CHECK_EQUAL(active,   ActiveSites);   // verify active sites are restored
  CHECK_EQUAL(selected, SelectedSites);
  CHECK_EQUAL(enabled,  EnabledSites);
  CHECK      (evActive == EV_CURTP->GetActiveSites());
  CHECK_EQUAL(newMode,  DIGITAL.GetDriveMode(pin));

  // set active sites to loaded sites
  newMode = DIGITAL_DRV_MODE_HIGH;
  {
    SitesContext sitesCxt(LOADED_SITES_TYPE);

    CHECK_EQUAL(loaded,   ActiveSites); // verify active sites are set
    CHECK_EQUAL(selected, SelectedSites);
    CHECK_EQUAL(enabled,  EnabledSites);
    CHECK      (evLoaded == EV_CURTP->GetActiveSites());

    DIGITAL.SetDriveMode(pin, newMode); // change drive mode

    // verify all loaded site values are set
    const DigitalDrvModeM &mode = DIGITAL.GetDriveMode(pin);
    for (SiteIter itr = LoadedSites.Begin(); !itr.End(); ++itr)
      CHECK_EQUAL(newMode, mode[*itr]);
  }
  CHECK_EQUAL(active,   ActiveSites);   // verify active sites are restored
  CHECK_EQUAL(selected, SelectedSites);
  CHECK_EQUAL(enabled,  EnabledSites);
  CHECK      (evActive == EV_CURTP->GetActiveSites());
  CHECK_EQUAL(newMode,  DIGITAL.GetDriveMode(pin));

  // test active sites
  {
      SitesContext sitesCxt(ACTIVE_SITES_TYPE);

      // change active sites
      CHECK(RunTime.SetActiveSites(SITE_3));
      CHECK_EQUAL(SITE_3, ActiveSites);
      CHECK      (ev_SiteInfo(3) == EV_CURTP->GetActiveSites());
      CHECK_EQUAL(newMode, DIGITAL.GetDriveMode(pin));

      // change drive mode of SITE_3
      DIGITAL.SetDriveMode(pin, DIGITAL_DRV_MODE_LOW);
      CHECK_EQUAL(DIGITAL_DRV_MODE_LOW,  DIGITAL.GetDriveMode(pin));
  }
  CHECK_EQUAL(active,   ActiveSites);   // verify active sites are restored
  CHECK_EQUAL(selected, SelectedSites);
  CHECK_EQUAL(enabled,  EnabledSites);
  CHECK_EQUAL(newMode,  DIGITAL.GetDriveMode(pin));
  CHECK      (evActive == EV_CURTP->GetActiveSites());
}

TEST(SuspendedSites)
{
  // check initial sites
  CHECK_EQUAL(loaded, LoadedSites);
  CHECK_EQUAL(selected, SelectedSites);
  CHECK_EQUAL(enabled, EnabledSites);
  CHECK_EQUAL(active, ActiveSites);
  CHECK_EQUAL(loaded, SuspendedSites);

  // selected sites should be 2, 3, 4, 5
  ev_SiteInfo selectedSiteInfo = EV_CURTP->GetSelectedSites();
  ev_SiteInfo suspendSites;

  // suspend sites 2, 3
  suspendSites.AddSite ((ev_SiteNumber)SITE_2);
  suspendSites.AddSite ((ev_SiteNumber)SITE_3);
  int nwords = 0;
  const unsigned int *bits = suspendSites.GetAllSiteBits(nwords);
  UTL_UpdateUnisonSites(UTL_SUSPEND_SITE_CHANGE, bits, nwords);

  Sites mySuspended = SITE_2 + SITE_3;
  CHECK_EQUAL(loaded, LoadedSites);
  CHECK_EQUAL(selected, SelectedSites);
  CHECK_EQUAL(enabled, EnabledSites);
  CHECK_EQUAL(active, ActiveSites);
  CHECK_EQUAL(mySuspended, SuspendedSites);
  
  suspendSites.RemoveSite ((ev_SiteNumber)SITE_2);
  suspendSites.RemoveSite ((ev_SiteNumber)SITE_3);

  bits = suspendSites.GetAllSiteBits(nwords);
  UTL_UpdateUnisonSites(UTL_SUSPEND_SITE_CHANGE, bits, nwords);
  
  CHECK_EQUAL(loaded, LoadedSites);
  CHECK_EQUAL(selected, SelectedSites);
  CHECK_EQUAL(enabled, EnabledSites);
  CHECK_EQUAL(active, ActiveSites);
  CHECK_EQUAL(suspended, SuspendedSites);
}
