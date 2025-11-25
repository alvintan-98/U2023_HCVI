////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "RunTimeData.hxx"
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include "UTL_ModelInterface.h"
#include <etic/EVe_Sites.hxx>

// UTL namespace
namespace UTL
{
  //--------------------------------------------------------------------------
  SitesContext::SitesContext(SiteContextType type) : Type(type)
  { UTL_TRACE_OBJECTS_NONCONST();
    switch (type) {
      case LOADED_SITES_TYPE:
      case SELECTED_SITES_TYPE:
      case ACTIVE_SITES_TYPE:
        break;

      default:
        return;
    }

    RestoreSites = ActiveSites;

    if (type == ACTIVE_SITES_TYPE)
      return;

    const Sites &sites = (type == LOADED_SITES_TYPE ? LoadedSites : SelectedSites);

    // forceActive is true when calling SiteChanging() & UTL_UpdateUnisonSites()
    // to set active sites regardless of loaded/selected/enabled sites
    force_active_sites(sites);
  }

  //--------------------------------------------------------------------------
  SitesContext::~SitesContext()
  { UTL_TRACE_OBJECTS_NONCONST();
    if (RestoreSites.GetNumSites())
        RunTime.SetActiveSites(RestoreSites);
  }
}
