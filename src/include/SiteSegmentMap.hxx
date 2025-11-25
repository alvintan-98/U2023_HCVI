//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: SiteSegmentMap.hxx
// Created: Mar 27, 1995
// Description:
//

#ifndef SITESEGMENTMAP_HXX
#define SITESEGMENTMAP_HXX

#include <tr_typedefs.h>
#include <Multisite.hxx>

class EV_SiteSegmentMap
{
  public:
    enum SegmentMapFlags
                        // Various bits of status for this site segment
                        // map. These flags are stored in SegmentMap[0];
    {
        NoFlags       = 0x0,
        OutOfDate     = 0x1,
        SegmentMapped = 0x2
    };
    EV_SiteSegmentMap();
    EV_SiteSegmentMap(const EV_SiteSegmentMap&);
    ~EV_SiteSegmentMap();
    const EV_SiteSegmentMap& operator=(const EV_SiteSegmentMap&);
    boolean operator==(const EV_SiteSegmentMap&) const;
    
    void AddSiteSegment(ev_SiteNumber site, unsigned32 segment);
    void DelSiteSegment(ev_SiteNumber site, unsigned32 segment);
    boolean IsSiteInSegment(ev_SiteNumber site, unsigned32 segment) const;
    void ResetAllSiteSegmentMaps();
    
    boolean IsSegmentMapped();
	
  private:
    unsigned32 SegmentMap[ev_MaxSite+1];
    void SetFlags(unsigned32);
};

#endif
