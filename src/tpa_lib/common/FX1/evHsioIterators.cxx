
//------------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2010.  All rights reserved.
//
// File: evHsioIterators.cxx
//
// Created:  Ted Johns,  March, 2010
//
// Purpose: support for HSIO pin iteration.
//
// History:
//
//
//------------------------------------------------------------------------------

#include <evIterator.hxx>
#include <evHsioIterators.hxx>

#if !TPA

#ifndef TESTPROG_HXX
#include <TestProg.hxx>
#endif

#endif


// ---------------------------------------------------------------------------

static bool lInitHsioResourceCache = false;
static int firstHsioResourceCache = -1;
static int lastHsioResourceCache = -2;

// ---------------------------------------------------------------------------

static bool
InitHsioResourceCache ()
{
    if (lInitHsioResourceCache == false) {
	UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
	if (UtlResourceManager == NULL) return false;
	int hsio_res_type = UtlResourceManager -> GetResourceType ("HSIO");
	if (hsio_res_type == UTL_NULL_RESOURCE) return false;
	UTL_RESOURCE_DESCRIPTOR* hsio_desc = UtlResourceManager -> GetDescriptorByResourceType (hsio_res_type);
	if (hsio_desc == NULL) return false;
	lInitHsioResourceCache = true;
	firstHsioResourceCache = hsio_desc -> GetFirstResource ();
	lastHsioResourceCache = firstHsioResourceCache + hsio_desc -> GetResourceNum () - 1;
    } // if (lInitHsioResourceCache == false)
    return true;
} // InitHsioResourceCache ()

// ---------------------------------------------------------------------------

int
UTL_GetFirstHsioResource ()
{
    InitHsioResourceCache ();
    return (firstHsioResourceCache);
} // UTL_GetFirstHsioResource ()

// ---------------------------------------------------------------------------

int
UTL_GetLastHsioResource ()
{
    InitHsioResourceCache ();
    return (lastHsioResourceCache);
} // UTL_GetLastHsioResource ()

// ---------------------------------------------------------------------------

bool
UTL_IsHsioResource (int resource)
{
    InitHsioResourceCache ();
    bool is_hsio_resource = (((resource >= firstHsioResourceCache) && (resource <= lastHsioResourceCache)) ? true : false);
    return (is_hsio_resource);
} // UTL_IsHsioResource ()

// ---------------------------------------------------------------------------

int
UTL_GetNormalizedHsioInstance (int resource)
{
    InitHsioResourceCache ();
    int normalized_hsio_resource = resource; // defaults to return same value
    if (UTL_IsHsioResource (resource) == true) {
	normalized_hsio_resource -= firstHsioResourceCache;
    } // if (UTL_IsHsioResource (resource) == true)
    return (normalized_hsio_resource);
} // UTL_GetNormalizedHsioInstance ()

// ---------------------------------------------------------------------------

int evHsioIterator::
getLapisNum (int chnl)
{
    return ((chnl - UTL_GetFirstHsioResource ()) / PINS_PER_LAPIS);
} // evHsioIterator::getLapisNum ()

// ---------------------------------------------------------------------------

bool evHsioIterator::
isFirstLapis (int chnl)
{
    return ((getLapisNum (chnl) % 2) == 0);
} // evHsioIterator::isFirstLapis ()

// ---------------------------------------------------------------------------

#if TPA
evHsioIterator::
evHsioIterator (const int pgid, const ev_hsio_filter filter) :
    _filter (filter)
{
    TPAChannelIterator Loop (pgid, TRUE);

    int tx_rx_or_both = 0x3; // 0x1 for TX, 0x2 for RX, (0x1 | 0x2) = 0x3 for Both (default)
    int increment = 1;       // ev_hsio_chan_grp_1 (default)
    switch (filter) {
	case ev_hsio_chan_grp_2:     increment = 2;  break;
	case ev_hsio_chan_grp_4:     increment = 4;  break;
	case ev_hsio_chan_grp_8:     increment = 8;  break;
	case ev_hsio_chan_grp_16:    increment = 16; break;
	case ev_hsio_chan_grp_32:    increment = 32; break;
	case ev_hsio_chan_grp_2_tx:  increment = 2;  tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_2_rx:  increment = 2;  tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_4_tx:  increment = 4;  tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_4_rx:  increment = 4;  tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_8_tx:  increment = 8;  tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_8_rx:  increment = 8;  tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_16_tx: increment = 16; tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_16_rx: increment = 16; tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_32_tx: increment = 32; tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_32_rx: increment = 32; tx_rx_or_both = 0x2; break;
	default:                     increment = 1;  break;
    } // switch (filter)
    int chnl;
    // Add beginning of list entry to the list
    siteList.push_back (ev_NoSite);
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
	if (IS_HSIO_CH (chnl) == true) {
	    int normal_mapped_chan = HSIO_MAP_TO_NORMAL_CH (chnl);
	    if (hsioList[normal_mapped_chan / increment]) {
		continue; // been here already.
	    } // if (hsioList[normal_mapped_chan / increment])
	    else {
		bool valid_channel_to_add = true;
		if (tx_rx_or_both != 0x3) {
		    bool normal_mapped_chan_is_rx_channel = (normal_mapped_chan & 0x2) ? true : false;
		    if (((tx_rx_or_both == 0x1) && (normal_mapped_chan_is_rx_channel == true )) ||
			((tx_rx_or_both == 0x2) && (normal_mapped_chan_is_rx_channel == false))) {
			valid_channel_to_add = false;
		    } // if (((tx_rx_or_both == 0x1) && ...))
		} // if (tx_rx_or_both != 0x3)
		if (valid_channel_to_add == true) {
		    hsioList[normal_mapped_chan / increment] = 1; // keep track of this increment value.
		    chnlList.push_back (chnl); // save the first channel of this increment value.
		    siteList.push_back (Loop.Site());
		} // if (valid_channel_to_add == true)
	    } // else part of if (hsioList[normal_mapped_chan / increment])
	} // if (IS_HSIO_CH (chnl) == true)
    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
    // Add end of list entry to the list
    chnlList.push_back (TR_NULL_PIN);
    chnlIter = chnlList.begin (); // set the iterator.
    siteIter = siteList.begin (); // set the iterator.
} // evHsioIterator::evHsioIterator ()

#else

evHsioIterator::
evHsioIterator (const int pgid, const ev_hsio_filter filter, const ev_SiteInfo *SiteInfoPtr) :
    _filter (filter)
{
    const ev_SiteInfo *IterSiteInfoPtr = (SiteInfoPtr != NULL) ? SiteInfoPtr : &(EV_CURTP -> GetActiveSites ());
    evChannelIterator Loop (pgid, TRUE, IterSiteInfoPtr);

    int tx_rx_or_both = 0x3; // 0x1 for TX, 0x2 for RX, (0x1 | 0x2) = 0x3 for Both (default)
    int increment = 1;       // ev_hsio_chan_grp_1 (default)
    switch (filter) {
	case ev_hsio_chan_grp_2:     increment = 2;  break;
	case ev_hsio_chan_grp_4:     increment = 4;  break;
	case ev_hsio_chan_grp_8:     increment = 8;  break;
	case ev_hsio_chan_grp_16:    increment = 16; break;
	case ev_hsio_chan_grp_32:    increment = 32; break;
	case ev_hsio_chan_grp_2_tx:  increment = 2;  tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_2_rx:  increment = 2;  tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_4_tx:  increment = 4;  tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_4_rx:  increment = 4;  tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_8_tx:  increment = 8;  tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_8_rx:  increment = 8;  tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_16_tx: increment = 16; tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_16_rx: increment = 16; tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_32_tx: increment = 32; tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_32_rx: increment = 32; tx_rx_or_both = 0x2; break;
	default:                     increment = 1;  break;
    } // switch (filter)
    int chnl;
    // Add beginning of list entry to the list
    siteList.push_back (ev_NoSite);
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
	  if (IS_HSIO_CH (chnl) == true) {							// 	chnl is already a resource - leave it be
	    int normal_mapped_chan = HSIO_MAP_TO_NORMAL_CH (chnl);
	    if (hsioList[normal_mapped_chan / increment]) {
		continue; // been here already.
	    } // if (hsioList[normal_mapped_chan / increment])
	    else {
		bool valid_channel_to_add = true;
		if (tx_rx_or_both != 0x3) {
		    bool normal_mapped_chan_is_rx_channel = (normal_mapped_chan & 0x2) ? true : false;
		    if (((tx_rx_or_both == 0x1) && (normal_mapped_chan_is_rx_channel == true )) ||
			((tx_rx_or_both == 0x2) && (normal_mapped_chan_is_rx_channel == false))) {
			valid_channel_to_add = false;
		    } // if (((tx_rx_or_both == 0x1) && ...))
		} // if (tx_rx_or_both != 0x3)
		if (valid_channel_to_add == true) {
		    hsioList[normal_mapped_chan / increment] = 1; // keep track of this increment value.
		    chnlList.push_back (chnl); // save the first channel of this increment value.
		    siteList.push_back (Loop.Site());
		} // if (valid_channel_to_add == true)
	    } // else part of if (hsioList[normal_mapped_chan / increment])
	} // if (IS_HSIO_CH (chnl) == true)
    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
    // Add end of list entry to the list
    chnlList.push_back (TR_NULL_PIN);
    chnlIter = chnlList.begin (); // set the iterator.
    siteIter = siteList.begin (); // set the iterator.
} // evHsioIterator::evHsioIterator ()

// ---------------------------------------------------------------------------

evHsioIterator::
evHsioIterator (const UTL::PinML &pins, const ev_hsio_filter filter, const ev_SiteInfo *SiteInfoPtr) :
    _filter (filter)
{
    int tx_rx_or_both = 0x3; // 0x1 for TX, 0x2 for RX, (0x1 | 0x2) = 0x3 for Both (default)
    int increment = 1;       // ev_hsio_chan_grp_1 (default)
    switch (filter) {
	case ev_hsio_chan_grp_2:     increment = 2;  break;
	case ev_hsio_chan_grp_4:     increment = 4;  break;
	case ev_hsio_chan_grp_8:     increment = 8;  break;
	case ev_hsio_chan_grp_16:    increment = 16; break;
	case ev_hsio_chan_grp_32:    increment = 32; break;
	case ev_hsio_chan_grp_2_tx:  increment = 2;  tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_2_rx:  increment = 2;  tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_4_tx:  increment = 4;  tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_4_rx:  increment = 4;  tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_8_tx:  increment = 8;  tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_8_rx:  increment = 8;  tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_16_tx: increment = 16; tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_16_rx: increment = 16; tx_rx_or_both = 0x2; break;
	case ev_hsio_chan_grp_32_tx: increment = 32; tx_rx_or_both = 0x1; break;
	case ev_hsio_chan_grp_32_rx: increment = 32; tx_rx_or_both = 0x2; break;
	default:                     increment = 1;  break;
    } // switch (filter)
    int chnl;
    // Add beginning of list entry to the list
    siteList.push_back (ev_NoSite);

    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    int npins = iPins.GetNumPins();
    for (UTL::SiteIter si = UTL::LoadedSites.Begin(); !si.End(); ++si ) {
	for (int pi = 0; pi < npins; pi++) {
	    utl_PinSRec pinRec = iPins.GetPinRec(*si, pi); // Must use this API, since we need to iterate over LoadedSites
	    chnl = pinRec.GetResource();
	    if (IS_HSIO_CH (chnl) == true) {							// 	chnl is already a resource - leave it be
		int normal_mapped_chan = HSIO_MAP_TO_NORMAL_CH (chnl);
		if (hsioList[normal_mapped_chan / increment]) {
		    continue; // been here already.
		} // if (hsioList[normal_mapped_chan / increment])
		else {
		    bool valid_channel_to_add = true;
		    if (tx_rx_or_both != 0x3) {
			bool normal_mapped_chan_is_rx_channel = (normal_mapped_chan & 0x2) ? true : false;
			if (((tx_rx_or_both == 0x1) && (normal_mapped_chan_is_rx_channel == true )) ||
			    ((tx_rx_or_both == 0x2) && (normal_mapped_chan_is_rx_channel == false))) {
			    valid_channel_to_add = false;
			} // if (((tx_rx_or_both == 0x1) && ...))
		    } // if (tx_rx_or_both != 0x3)
		    if (valid_channel_to_add == true) {
			hsioList[normal_mapped_chan / increment] = 1; // keep track of this increment value.
			chnlList.push_back (chnl); // save the first channel of this increment value.
			siteList.push_back (*si);
		    } // if (valid_channel_to_add == true)
		} // else part of if (hsioList[normal_mapped_chan / increment])
	    } // if (IS_HSIO_CH (chnl) == true)
	} // for (int pi = 0; ...)
    } // for (UTL::SiteIter si = UTL::LoadedSites.Begin(); ...)
    // Add end of list entry to the list
    chnlList.push_back (TR_NULL_PIN);
    chnlIter = chnlList.begin (); // set the iterator.
    siteIter = siteList.begin (); // set the iterator.
} // evHsioIterator::evHsioIterator ()
#endif

// ---------------------------------------------------------------------------

evHsioIterator::
~evHsioIterator ()
{
    // Intentionally kept blank
} // evHsioIterator::~evHsioIterator ()

// ---------------------------------------------------------------------------

int evHsioIterator::
Start ()
{
    chnlIter = chnlList.begin (); // start the iterator
    siteIter = siteList.begin (); // start the iterator
    return (Next ());
} // evHsioIterator::Start ()

// ---------------------------------------------------------------------------

int evHsioIterator::
Next ()
{
    int chnl = *chnlIter;
    if (chnl !=  TR_NULL_PIN) {
	++chnlIter;
	++siteIter;
    } // if (chnl !=  TR_NULL_PIN)
    return (chnl);
} // evHsioIterator::Next ()

// ---------------------------------------------------------------------------


bool evHsioIterator::
operator== (const evHsioIterator &other) const
{
    return ((_filter == other._filter) && (hsioList == other.hsioList));
} // evHsioIterator::operator== ()

// ---------------------------------------------------------------------------
