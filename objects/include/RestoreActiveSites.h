////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef RESTORE_ACTIVE_SITES
#define RESTORE_ACTIVE_SITES

#include "Multisite.hxx"

// RestoreActiveSites saves passed in sites in constructor and restores it to
// active sites in destructor. The passed in sites can be current active sites or
// enabled sites. It reloads paramters in destructor if requested.
// Parameter reloading is mainly for margin & search which may load parameters
// with different sites for CallbackFunction.

class RestoreActiveSites
{
public:
  RestoreActiveSites(const ev_SiteInfo &sites, bool reloadParams = false);
  ~RestoreActiveSites();

  const ev_SiteInfo &getSites() const { return _sites; }
  void updateSites (const ev_SiteInfo &sites);

private:
  // disallow implicit methods
  RestoreActiveSites(const RestoreActiveSites &);
  RestoreActiveSites &operator=(const RestoreActiveSites &);

  ev_SiteInfo _sites;
  bool        _reloadParams;
};

#endif
