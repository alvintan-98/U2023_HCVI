//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_ActiveSites.hxx
// Created: Jan 03, 1995
// Description:
//
// History:
//     5-25-95  JFA  Added Callback function declaration.

#ifndef EVE_ACTIVESITES_HXX
#define EVE_ACTIVESITES_HXX

// @(#) 1/3/95 8.1 EVe_ActiveSites.hxx LTX
#include <etic/BaseEtic.hxx>
#include <Multisite.hxx>

class EVe_Sites
  : public EVe_BaseEtic
{
  public:
    enum Action_E
    {
	SET_LOADED_SITES,
	SET_ACTIVE_SITES,
	SET_SUSPENDED_SITES
    };
    EVe_Sites(Action_E action,
	      const ev_PackedSiteInfo& active_sites,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line);

#if !TPA
    void ExecuteSuspendState ();
    static void CheckLoadedSiteChange();
			// Sets up the system to respond to loaded site changes.
#endif
    virtual void FormatBreakBefore(char *buf, int buflen) const;
    virtual void TriggerAfterHook() const;
  private:
    Action_E Action;
    ev_PackedSiteInfo Sites;
    int FLMYRes;	// User assignment of Per Pin FLMY;

    ETIC_DECLARATIONS(EVe_Sites);
};


#if !TPA

void set_active_sites(ev_SiteNumber site_num,
		 const char *source_file	    = __FILE__,
		 unsigned32 line_num	    = __LINE__,
		 const ev_MinorId& minor_id = ev_MinorId::NIL);

void set_active_sites(const ev_SiteInfo& sites,
		 const char *source_file	    = __FILE__,
		 unsigned32 line_num	    = __LINE__,
		 const ev_MinorId& minor_id = ev_MinorId::NIL);

void force_active_sites(const ev_SiteInfo& sites,
		 const char *source_file	    = __FILE__,
		 unsigned32 line_num	    = __LINE__,
		 const ev_MinorId& minor_id = ev_MinorId::NIL);

void set_loaded_sites(const char *source_file	    = __FILE__,
		 unsigned32 line_num	    = __LINE__,
		 const ev_MinorId& minor_id = ev_MinorId::NIL);

void set_suspended_sites(const ev_PackedSiteInfo& sites,
		 const char *source_file	    = __FILE__,
		 unsigned32 line_num	    = __LINE__,
		 const ev_MinorId& minor_id = ev_MinorId::NIL);

class SuspendedNode;
void manage_suspended_sites(ev_PackedSiteInfo& enabled_sites,
                 std::vector<SuspendedNode> &suspendedNodes,
                 int flownodeState,
		 const char *source_file	    = __FILE__,
		 unsigned32 line_num	    = __LINE__,
		 const ev_MinorId& minor_id = ev_MinorId::NIL);

#endif//#if !TPA
#endif
