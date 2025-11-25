//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_ActiveSites.cxx
// Created: Jan 03, 1995
// Description:
//
//     1-10-95  vas  EVe_BaseEtic "param_check" deleted
//     5-25-95  JFA  Added support for Callbacks, and fixed trace problems.

#include <etic/EVe_Sites.hxx>

#if !TPA  
#include <UTL_ModelInterface.h>
#endif



#if !TPA
#include <RunTimeData.hxx>

namespace {
    ev_PackedSiteInfo allSuspendedSites;

    struct EnabledSiteContext {
        EnabledSiteContext(ev_PackedSiteInfo &enabled_sites, const ev_PackedSiteInfo &suspend_sites)
            : enabled(enabled_sites), saveSites(enabled_sites)
              { enabled_sites = suspend_sites; }

        ~EnabledSiteContext() { enabled = saveSites; }

        ev_PackedSiteInfo &enabled;
        ev_PackedSiteInfo saveSites;
    };
}

static void utlSetUnisonActiveSites(bool force_active = false, bool force_all = false)
{
    static ev_SiteInfo LastSelectedSites;
    ev_SiteInfo &sel_sites = EV_CURTP -> GetSelectedSites();
    if (force_all || (sel_sites != LastSelectedSites)) {
        int nwords = 0;
        const unsigned int *bits = sel_sites.GetAllSiteBits(nwords);
        UTL_UpdateUnisonSites(UTL_SELECTED_SITE_CHANGE, bits, nwords);
        LastSelectedSites = sel_sites;
    }
    static ev_SiteInfo LastEnabledSites;
    ev_SiteInfo &ena_sites = EV_CURTP -> GetEnabledSites();
    if (force_all || (ena_sites != LastEnabledSites)) {
        int nwords = 0;
        const unsigned int *bits = ena_sites.GetAllSiteBits(nwords);
        UTL_UpdateUnisonSites(UTL_ENABLED_SITE_CHANGE, bits, nwords);
        LastEnabledSites = ena_sites;
    }
    static ev_SiteInfo LastActiveSites;
    ev_SiteInfo &act_sites = EV_CURTP -> GetActiveSites();
    if (force_active || force_all || (act_sites != LastActiveSites)) {
        int nwords = 0;
        const unsigned int *bits = act_sites.GetAllSiteBits(nwords);
        UTL_UpdateUnisonSites(UTL_ACTIVE_SITE_CHANGE, bits, nwords, force_active);
        LastActiveSites = act_sites;
    }
    static ev_SiteInfo LastSuspendedSites;
    ev_PackedSiteInfo &sus_sites = ev_RunTime.GetAllSuspendedSites();
    if (force_all || (sus_sites != LastSuspendedSites)) {
        int nwords = 0;
        const unsigned int *bits = sus_sites.GetAllSiteBits(nwords);
        UTL_UpdateUnisonSites(UTL_SUSPEND_SITE_CHANGE, bits, nwords);
        LastSuspendedSites = sus_sites;
    }
}

void set_active_sites(ev_SiteNumber site_num, const char *source_file, unsigned32 line_num, const ev_MinorId& minor_id)
{
    EV_CURTP -> GetActiveSites().SiteChanging (site_num);
    utlSetUnisonActiveSites();
}

void set_active_sites(const ev_PackedSiteInfo& sites, const char *source_file, unsigned32 line_num, const ev_MinorId& minor_id)
{
    EV_CURTP->GetActiveSites().SiteChanging (sites);
    utlSetUnisonActiveSites();
}

void force_active_sites(const ev_PackedSiteInfo& sites, const char *source_file, unsigned32 line_num, const ev_MinorId& minor_id)
{
    EV_CURTP->GetActiveSites().SiteChanging(sites, true);
    utlSetUnisonActiveSites(true);
}


void set_loaded_sites(const char *source_file, unsigned32 line_num, const ev_MinorId& minor_id)
{
    utlSetUnisonActiveSites(true, true);
}

extern boolean SetSuspendSites (const ev_PackedSiteInfo& sites);

void set_suspended_sites(const ev_PackedSiteInfo& sites, const char *source_file, unsigned32 line_num, const ev_MinorId& minor_id)
{
    SetSuspendSites (sites);
}

void EVe_Sites::
CheckLoadedSiteChange()
{
    if (EV_CURTP->TestChangeFlags(EVG_LOADED_SITE_CHANGE))
    {
	EV_CURTP -> Stage2 () -> ReloadAllTesterData ();

	BaseSymbol *lb = EV_CURTP -> GetActiveLoadboard ();

	if (lb != NULL)
	    lb -> Execute ();

	set_loaded_sites();
	EV_CURTP->ResetChangeFlags(EVG_LOADED_SITE_CHANGE);
    }
}

void UpdateSuspendedSites(const ev_PackedSiteInfo& sites)
{
    ev_PackedSiteInfo &allSuspendedSites = ev_RunTime.GetAllSuspendedSites();
    ev_PackedSiteInfo temp = allSuspendedSites & sites;
    ev_PackedSiteInfo suspend_sites = sites & ~temp;
    if (suspend_sites.NumberOfSites() > 0)
        allSuspendedSites |= suspend_sites;
}

boolean SetSuspendSites (const ev_PackedSiteInfo& sites)
{
    EVO_SuspendState *suspend = ev_RunTime.GetSuspendState ();
    if (suspend == NULL) {
        UpdateSuspendedSites(sites); // for Unison SuspendedSites
	TR_DEBUG0 (FLOW_SUPPORT, BIT_14, 0, "No suspend state object registered, no suspend action taken");
	return FALSE;
    }

    ev_PackedSiteInfo save_active_sites (EV_CURTP -> GetActiveSites ());
    ev_PackedSiteInfo suspend_sites = ev_RunTime.GetSuspendedSites ();
    if (TR_DEBUG (FLOW_SUPPORT, BIT_14, 0)) {
	TR_DEBUG0 (FLOW_SUPPORT, BIT_14, 0, "Already suspended sites");
	suspend_sites.DebugDump ();
    }
    ev_PackedSiteInfo temp = suspend_sites & sites;
    suspend_sites = sites & ~temp;
    if (TR_DEBUG (FLOW_SUPPORT, BIT_14, 0)) {
	TR_DEBUG0 (FLOW_SUPPORT, BIT_14, 0, "New suspended sites");
	suspend_sites.DebugDump ();
    }

    ev_PackedSiteIterator iter (suspend_sites);
    if (iter.Start () != ev_NoSite) {
	set_active_sites (suspend_sites, __FILE__, __LINE__);
	suspend -> Execute ();
	set_active_sites (save_active_sites, __FILE__, __LINE__);
	ev_RunTime.GetSuspendedSites () |= suspend_sites;
	ev_RunTime.GetAllSuspendedSites() |= suspend_sites;
	return TRUE;
    }

    return FALSE;
}


void manage_suspended_sites(ev_PackedSiteInfo& enabled_sites, 
                 std::vector<SuspendedNode> &suspendedNodes,
                 int flownodeState,
                 const char *source_file, unsigned32 line_num, const ev_MinorId& minor_id)
{
    ev_PackedSiteInfo selected_sites = EV_CURTP -> GetSelectedSites();
    ev_PackedSiteInfo need_to_suspend = selected_sites & ~enabled_sites;
    ev_PackedSiteInfo &suspended_sites = ev_RunTime.GetSuspendedSites();
    suspended_sites = suspended_sites & ~enabled_sites;
    ev_PackedSiteInfo &allSuspendedSites = ev_RunTime.GetAllSuspendedSites();
    allSuspendedSites &= ~enabled_sites;

    // ev_RunTime.GetSuspendedSites() only has sites suspended by running suspend objects.
    // ev_RunTime.GetAllSuspendedSites() also includes sites suspended without running suspend objects.

    need_to_suspend &= ~suspended_sites; // clear already suspended sites
    if (need_to_suspend.NumberOfSites() <= 0)
        return;

    bool suspended = false;

    // execute suspend obj if the current flow node is in the suspendedNodes
    for (auto &data : suspendedNodes) {
        if (data.nodeState != flownodeState || !data.sites.HasIntersection(need_to_suspend))
            continue;

        // remove sites not in the enabled sites when the node was suspended
        ev_PackedSiteInfo toSuspend = (need_to_suspend & data.sites);
        if (toSuspend.NumberOfSites() <= 0)
            continue;

        // remove sites about to suspend
        allSuspendedSites &= ~toSuspend;

        // change enabled sites so the suspended sites can be the active sites
        EnabledSiteContext siteContext(enabled_sites, toSuspend);

        // execute suspend object
    	ev_RunTime.RegisterSuspendState(data.suspend);
    	set_suspended_sites(toSuspend, source_file, line_num, minor_id);

        suspended = true;
        need_to_suspend &= ~toSuspend;
        if (need_to_suspend.NumberOfSites() <= 0)
            break;
    }

    if (!suspended)
        UpdateSuspendedSites(need_to_suspend); // for Unison SuspendedSites
}


#endif

#if TPA


#endif


