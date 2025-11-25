////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "UnisonVars.h"

namespace UTL
{


            
  // ENUM DECLARATIONS *******************************************************
  enum SiteContextType {
    LOADED_SITES_TYPE,      // #LoadedSites
    SELECTED_SITES_TYPE,    // #SelectedSites
    ACTIVE_SITES_TYPE       // #ActiveSites
  };
  typedef EnumS<SiteContextType> SiteContextTypeS;

  // CLASS DECLARATION *******************************************************
  class SitesContext
  {
  public:

    SitesContext(SiteContextType type = LOADED_SITES_TYPE);

    ~SitesContext();

  private:
    SitesContext(const SitesContext &);
    SitesContext &operator=(const SitesContext &);

    SiteContextType Type;
    Sites           RestoreSites;
  };
}
//------------------------------------------------------------------------------

