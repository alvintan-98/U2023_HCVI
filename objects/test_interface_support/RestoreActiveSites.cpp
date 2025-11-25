////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "RestoreActiveSites.h"
#include "RunTimeData.hxx"
#include "etic/EVe_Sites.hxx"
#include "UTL_UTest.h"

//--------------------------------------------------------------------------
RestoreActiveSites::RestoreActiveSites(const ev_SiteInfo &sites, bool reloadParams)
        : _sites(sites), _reloadParams(reloadParams)
{
}

//--------------------------------------------------------------------------
RestoreActiveSites::~RestoreActiveSites()
{
  // restore the active sites
  set_active_sites(_sites);

  // load parameters with restored sites
  if (_reloadParams) {
     UUT_Block *block = ev_RunTime.GetActiveTestBlock();
     if (block)
       block->LoadParamsIntoExecObj();
  }
}

void RestoreActiveSites::updateSites (const ev_SiteInfo &sites)
{
    _sites = sites;
}

