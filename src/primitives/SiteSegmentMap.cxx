//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: SiteSegmentMap.cxx
// Created: Mar 29, 1995
// Description:
//

#include <SiteSegmentMap.hxx>

EV_SiteSegmentMap::
EV_SiteSegmentMap()
{
    for (int ii = 0; ii <= ev_MaxSite; ii++)
        SegmentMap[ii] = 0; 
}

EV_SiteSegmentMap::
EV_SiteSegmentMap(const EV_SiteSegmentMap& map)
{
    for (int ii = 0; ii <= ev_MaxSite; ii++)
        SegmentMap[ii] = map.SegmentMap[ii]; 
}

EV_SiteSegmentMap::
~EV_SiteSegmentMap()
{
}

const EV_SiteSegmentMap& EV_SiteSegmentMap::
operator=(const EV_SiteSegmentMap& map)
{
    for (int ii = 0; ii <= ev_MaxSite; ii++)
        SegmentMap[ii] = map.SegmentMap[ii];
    return *this;
}

boolean EV_SiteSegmentMap::
operator==(const EV_SiteSegmentMap& map) const
{
    boolean rval = TRUE; 
    for (int ii = 0; ii <= ev_MaxSite; ii++)
    {
        if (SegmentMap[ii] != map.SegmentMap[ii])
        {
            rval = FALSE;
            break;
        }
    }
    return rval;
}

void EV_SiteSegmentMap::
AddSiteSegment(ev_SiteNumber site, unsigned32 segment)
{
    SegmentMap[site] |= (1 << segment); 
    SetFlags(OutOfDate);
}


void EV_SiteSegmentMap::
ResetAllSiteSegmentMaps()
{
    for (int ii = 0; ii <= ev_MaxSite; ii++)
        SegmentMap[ii] = 0;
}


void EV_SiteSegmentMap::
SetFlags(unsigned32 flags)
{
    SegmentMap[0] |= flags; 
}



