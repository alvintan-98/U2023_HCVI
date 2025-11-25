#ifndef EVHSIOITERATOR_HXX
#define EVHSIOITERATOR_HXX

//------------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2010.  All rights reserved.
//
// File: evHsioIterators.hxx
//
// Created:  Ted Johns,  March, 2010
//
// Purpose: support for HSIO pin iteration.
//
// History:
//
//
//------------------------------------------------------------------------------

#include <tr_hsio_typedefs.h>
#include "stdio.h"
#include "primitives.h"
#include "Pgid.hxx"
#include <bitset>
#include <vector>
#include <utl_PinML.h>

// ---------------------------------------------------------------------------

// HSIO iterator
// This iterator allows one to skip through the channel list by
// arbitrary increments, set by the increment argument of course.
class evHsioIterator {
public:
    enum ev_hsio_filter {
	ev_hsio_chan_grp_1,     // for iterating All FMT001 hsio pins
	ev_hsio_chan_grp_2,     // for iterating All FMT002 hsio pins
	ev_hsio_chan_grp_4,     // for iterating All FMT004 hsio pins
	ev_hsio_chan_grp_8,     // for iterating All FMT008 hsio pins
	ev_hsio_chan_grp_16,    // for iterating All FMT016 hsio pins
	ev_hsio_chan_grp_32,    // for iterating All FMT032 hsio pins
	ev_hsio_chan_grp_2_tx,  // for iterating TX  FMT002 hsio pins
	ev_hsio_chan_grp_2_rx,  // for iterating RX  FMT002 hsio pins
	ev_hsio_chan_grp_4_tx,  // for iterating TX  FMT004 hsio pins
	ev_hsio_chan_grp_4_rx,  // for iterating RX  FMT004 hsio pins
	ev_hsio_chan_grp_8_tx,  // for iterating TX  FMT008 hsio pins
	ev_hsio_chan_grp_8_rx,  // for iterating RX  FMT008 hsio pins
	ev_hsio_chan_grp_16_tx, // for iterating TX  FMT016 hsio pins
	ev_hsio_chan_grp_16_rx, // for iterating RX  FMT016 hsio pins
 	ev_hsio_chan_grp_32_tx, // for iterating TX  FMT032 hsio pins
	ev_hsio_chan_grp_32_rx  // for iterating RX  FMT032 hsio pins
   };

#if TPA
    evHsioIterator (const int pgid, const ev_hsio_filter filter);
#else
    evHsioIterator (const int pgid, const ev_hsio_filter filter, const ev_SiteInfo *SiteInfoPtr = NULL);
    evHsioIterator (const UTL::PinML &pins, const ev_hsio_filter filter, const ev_SiteInfo *SiteInfoPtr = NULL);
#endif
    ~evHsioIterator ();
    int Start ();
    int Next ();
    ev_SiteNumber Site() const { return *siteIter; }
    int NumberOfChannels() const { return (chnlList.size() -1); }
    // compare if two evHsioIterators that use the same filter are equal.
    // The pin granularity of the comparison equals to that of the filter.
    bool operator== (const evHsioIterator &other) const;

    static int  getLapisNum (int chnl);
    static bool isFirstLapis (int chnl);

private:
    ev_hsio_filter _filter;
    std::bitset<EV_HSIO_MAX_CHANNEL> hsioList;
    std::vector<int> chnlList;
    std::vector<ev_SiteNumber> siteList;
    std::vector<int>::iterator chnlIter;
    std::vector<ev_SiteNumber>::iterator siteIter;
}; // class evHsioIterator

// ---------------------------------------------------------------------------

#endif // #ifndef EVHSIOITERATOR_HXX
