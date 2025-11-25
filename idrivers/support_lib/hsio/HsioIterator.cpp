// ---------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2010.  All rights reserved.
//
// File: HsioIterator.cpp
//
// Created:  Niraj Rangwala,  April, 2010
//
// Purpose: Support for HSIO resource iteration.
//
// History:
//
//
// ---------------------------------------------------------------------------

#include <UnisonDriver.h>
#include "HsioSupport.h"
#include "HsioIterator.h"
#include "primitives.h"
#include "stdlib.h"
#include "EV_StrBase.hxx"

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Variable to store hsio support library hardware type
// Updated by the physical drivers who registers the HSIO hardware type (e.g., hsio_driver.cpp)
// This is created to avoid linkage dependency from HsioSupportLib to main Hsio physical driver
static std::vector<int> HsioSupportLibHwTypes (2, -1);

// ---------------------------------------------------------------------------

void UpdateHsioSupportLibHwType (int NewHsioHwTypeTx, int NewHsioHwTypeRx)
{
    if ((HsioSupportLibHwTypes[0] != NewHsioHwTypeTx) || (HsioSupportLibHwTypes[1] != NewHsioHwTypeRx)) {
        // Called by first physical driver, update the cache
        if ((HsioSupportLibHwTypes[0] == -1) && ((HsioSupportLibHwTypes[1] == -1))) {
            HsioSupportLibHwTypes[0] = NewHsioHwTypeTx;
            HsioSupportLibHwTypes[1] = NewHsioHwTypeRx;
        } // if ((HsioSupportLibHwTypes[0] == -1) && ...)
        else {
	    if (HsioSupportLibHwTypes[0] != NewHsioHwTypeTx) {
		// Error: Different TX hardware type submitted for HsioSupportLib
		EV_String errorStr;
		errorStr.sprintf ("Internal error: Failed to register HSIO hardware type for support library. Only single hardware type is supported by HSIO support library. It has already been registered with hardware type '%d'. Failed to re-register with hardware type '%d'.", HsioSupportLibHwTypes[0], NewHsioHwTypeTx);
		UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    } // if (HsioSupportLibHwTypes[0] != NewHsioHwTypeTx)
	    if (HsioSupportLibHwTypes[1] != NewHsioHwTypeRx) {
		// Error: Different TX hardware type submitted for HsioSupportLib
		EV_String errorStr;
		errorStr.sprintf ("Internal error: Failed to register HSIO hardware type for support library. Only single hardware type is supported by HSIO support library. It has already been registered with hardware type '%d'. Failed to re-register with hardware type '%d'.", HsioSupportLibHwTypes[1], NewHsioHwTypeRx);
		UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    } // if (HsioSupportLibHwTypes[1] != NewHsioHwTypeRx)
        } // else part of if ((HsioSupportLibHwTypes[1] == -1) && ...)
    } // if ((HsioSupportLibHwTypes[0] != NewHsioHwTypeTx) || ...)
} // UpdateHsioSupportLibHwType ()

// ---------------------------------------------------------------------------

std::vector<int> GetHsioSupportLibHwTypes ()
{
    return (HsioSupportLibHwTypes);
} // GetHsioSupportLibHwTypes ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// constructor to iterate over HSIO resource for current active sites
// ---------------------------------------------------------------------------
HsioIterator::
HsioIterator (const utl_IPinML &ipins, const hsio_iterator_filter filter, const int pin_index) :
    iPins (ipins),
    ResourcePinSRecList (),
    last_utl_PinSRec_ptr (NULL)
{
    // Create local utl_IPinML and set HSIO filter to ensure we only work on HSIO resources
    iPins.SetFilter (utl_HWAttr (GetHsioSupportLibHwTypes ()));
    
    int tx_rx_or_both = 0x3; // 0x1 for TX, 0x2 for RX, (0x1 | 0x2) = 0x3 for Both (default)
    int increment = 1;       // hsio_resource_grp_1 (default)
    switch (filter) {
        case hsio_resource_grp_2:     increment = 2;  break;
        case hsio_resource_grp_4:     increment = 4;  break;
        case hsio_resource_grp_8:     increment = 8;  break;
        case hsio_resource_grp_16:    increment = 16; break;
        case hsio_resource_grp_32:    increment = 32; break;
        case hsio_resource_grp_2_tx:  increment = 2;  tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_2_rx:  increment = 2;  tx_rx_or_both = 0x2; break;
        case hsio_resource_grp_4_tx:  increment = 4;  tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_4_rx:  increment = 4;  tx_rx_or_both = 0x2; break;
        case hsio_resource_grp_8_tx:  increment = 8;  tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_8_rx:  increment = 8;  tx_rx_or_both = 0x2; break;
        case hsio_resource_grp_16_tx: increment = 16; tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_16_rx: increment = 16; tx_rx_or_both = 0x2; break;
        case hsio_resource_grp_32_tx: increment = 32; tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_32_rx: increment = 32; tx_rx_or_both = 0x2; break;
        default:                      increment = 1;  break;
    } // switch (filter)

    LTXC::Cosmos::BitMask hsioList;
    hsioList.reserve( HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM") );
    hsioList = 0;

    for (utl_IPinMLIter iPins_iter = iPins.Begin (); !iPins_iter.End (); ++iPins_iter) {
        if ((pin_index != -1) && ((*iPins_iter).GetPinIndex () != pin_index)) {
            continue; // skip non interesting pins
        } // if ((pin_index != -1) && ...)
        int normal_mapped_resource = (*iPins_iter).GetInstance ();
        if (hsioList[normal_mapped_resource / increment]) {
            continue; // been here already.
        } // if (hsioList[normal_mapped_resource / increment])
        else {
            bool valid_resource_to_add = true;
            if (tx_rx_or_both != 0x3) {
                bool normal_mapped_resource_is_rx_resource = (normal_mapped_resource & 0x2) ? true : false;
                if (((tx_rx_or_both == 0x1) && (normal_mapped_resource_is_rx_resource == true )) ||
                    ((tx_rx_or_both == 0x2) && (normal_mapped_resource_is_rx_resource == false))) {
                    valid_resource_to_add = false;
                } // if (((tx_rx_or_both == 0x1) && ...))
            } // if (tx_rx_or_both != 0x3)
            if (valid_resource_to_add == true) {
                hsioList += (normal_mapped_resource / increment); // keep track of this increment value.
                ResourcePinSRecList.push_back ((const utl_PinSRec *)iPins_iter);
            } // if (valid_resource_to_add == true)
        } // else part of if (hsioList[normal_mapped_resource / increment])
    } // for (utl_IPinMLIter iPins_iter = iPins.Begin (); ...)
    // Add end of list entry to the list
    ResourcePinSRecList.push_back (NULL);
    ResourcePinSRecIter = ResourcePinSRecList.begin (); // set the iterator.
} // HsioIterator::HsioIterator ()

// ---------------------------------------------------------------------------
// constructor to iterate over HSIO resource for given site
// Note: site = SITE_1, SITE_2, ..., ACTIVE_SITES, LOADED_SITES
// ---------------------------------------------------------------------------
HsioIterator::
HsioIterator (const utl_IPinML &ipins, const hsio_iterator_filter filter, UTL::SITE site, const int pin_index) :
    iPins (ipins),
    ResourcePinSRecList (),
    last_utl_PinSRec_ptr (NULL)
{
    iPins.SetFilter (utl_HWAttr (GetHsioSupportLibHwTypes ()));
    
    int tx_rx_or_both = 0x3; // 0x1 for TX, 0x2 for RX, (0x1 | 0x2) = 0x3 for Both (default)
    int increment = 1;       // hsio_resource_grp_1 (default)
    switch (filter) {
        case hsio_resource_grp_2:     increment = 2;  break;
        case hsio_resource_grp_4:     increment = 4;  break;
        case hsio_resource_grp_8:     increment = 8;  break;
        case hsio_resource_grp_16:    increment = 16; break;
        case hsio_resource_grp_32:    increment = 32; break;
        case hsio_resource_grp_2_tx:  increment = 2;  tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_2_rx:  increment = 2;  tx_rx_or_both = 0x2; break;
        case hsio_resource_grp_4_tx:  increment = 4;  tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_4_rx:  increment = 4;  tx_rx_or_both = 0x2; break;
        case hsio_resource_grp_8_tx:  increment = 8;  tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_8_rx:  increment = 8;  tx_rx_or_both = 0x2; break;
        case hsio_resource_grp_16_tx: increment = 16; tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_16_rx: increment = 16; tx_rx_or_both = 0x2; break;
        case hsio_resource_grp_32_tx: increment = 32; tx_rx_or_both = 0x1; break;
        case hsio_resource_grp_32_rx: increment = 32; tx_rx_or_both = 0x2; break;
        default:                      increment = 1;  break;
    } // switch (filter)

    LTXC::Cosmos::BitMask hsioList;
    hsioList.reserve( HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM") );
    hsioList = 0;

    int nsites = 0;
    const UTL::SITE *Sites = NULL;
    if (site == UTL::LOADED_SITES) {
        Sites = UTL_SiteInfo::GetLoadedSites (nsites);
    } // if (site == UTL::LOADED_SITES)
    else if (site == UTL::ACTIVE_SITES) {
        Sites = UTL_SiteInfo::GetActiveSites (nsites);
    } // else if (site == UTL::ACTIVE_SITES)
    else {
        nsites = 1;
        Sites = &site;
    } // else regular site
    for (int sIdx = 0; sIdx < nsites; sIdx++) {
        UTL::SITE iterator_site = Sites[sIdx];
        for (utl_IPinMLIter iPins_iter = iPins.Begin (iterator_site); !iPins_iter.End (); ++iPins_iter) {
            if ((pin_index != -1) && ((*iPins_iter).GetPinIndex () != pin_index)) {
                continue; // skip non interesting pins
            } // if ((pin_index != -1) && ...)
            int normal_mapped_resource = (*iPins_iter).GetInstance ();
            if (hsioList[normal_mapped_resource / increment]) {
                continue; // been here already.
            } // if (hsioList[normal_mapped_resource / increment])
            else {
                bool valid_resource_to_add = true;
                if (tx_rx_or_both != 0x3) {
                    bool normal_mapped_resource_is_rx_resource = (normal_mapped_resource & 0x2) ? true : false;
                    if (((tx_rx_or_both == 0x1) && (normal_mapped_resource_is_rx_resource == true )) ||
                        ((tx_rx_or_both == 0x2) && (normal_mapped_resource_is_rx_resource == false))) {
                        valid_resource_to_add = false;
                    } // if (((tx_rx_or_both == 0x1) && ...))
                } // if (tx_rx_or_both != 0x3)
                if (valid_resource_to_add == true) {
                    hsioList += (normal_mapped_resource / increment); // keep track of this increment value.
                    ResourcePinSRecList.push_back ((const utl_PinSRec *)iPins_iter);
                } // if (valid_resource_to_add == true)
            } // else part of if (hsioList[normal_mapped_resource / increment])
        } // for (utl_IPinMLIter iPins_iter = iPins.Begin (); ...)
    } // for (int sIdx = 0; ...)
    // Add end of list entry to the list
    ResourcePinSRecList.push_back (NULL);
    ResourcePinSRecIter = ResourcePinSRecList.begin (); // set the iterator.
} // HsioIterator::HsioIterator ()

// ---------------------------------------------------------------------------
// destructor
// ---------------------------------------------------------------------------
HsioIterator::
~HsioIterator ()
{
    // Intentionally kept blank
} // HsioIterator::~HsioIterator ()


// ---------------------------------------------------------------------------
// returns the next resource (-1 in case there are no more resources)
// ---------------------------------------------------------------------------
int HsioIterator::
Next ()
{
    last_utl_PinSRec_ptr = (*ResourcePinSRecIter);
    if (last_utl_PinSRec_ptr != NULL) {
        ++ResourcePinSRecIter;
    } // if (last_utl_PinSRec_ptr != NULL)
    return (GetResource ());
} // HsioIterator::Next ()


// ---------------------------------------------------------------------------
// returns the total number of resource for given pins and filter setting
// ---------------------------------------------------------------------------
int HsioIterator::
NumResources () const
{
    // return size is one less, since one dummy record is added at the end
    return (ResourcePinSRecList.size () - 1);
} // HsioIterator::NumResources ()

// ---------------------------------------------------------------------------
// returns the current resource (-1 in case we are at the end)
// Note: Only valid after either Start () or Next () call.
// ---------------------------------------------------------------------------
int HsioIterator::
GetResource () const
{
    return ((last_utl_PinSRec_ptr != NULL) ? last_utl_PinSRec_ptr -> GetResource () : -1);
} // HsioIterator::GetResource ()

// ---------------------------------------------------------------------------
// returns the normalized instance number (0 = HSIOTX1P, 1 = HSIOTX1N, 2 = HSIORX1P, 3 = HSIORX1N, 4 = HSIOTX1P, ...)
// (-1 in case we are at the end)
// Note: Only valid after either Start () or Next () call.
// ---------------------------------------------------------------------------
int HsioIterator::
GetInstance () const
{
    return ((last_utl_PinSRec_ptr != NULL) ? last_utl_PinSRec_ptr -> GetInstance () : -1);
} // HsioIterator::GetInstance ()

// ---------------------------------------------------------------------------
// returns the site value for the resource (UTL::NO_SITES in case we are at the end)
// Note: Only valid after either Start () or Next () call.
// ---------------------------------------------------------------------------
UTL::SITE HsioIterator::
GetSite () const
{
    return ((last_utl_PinSRec_ptr != NULL) ? last_utl_PinSRec_ptr -> GetSite () : UTL::NO_SITES);
} // HsioIterator::GetSite ()

// ---------------------------------------------------------------------------
// returns the physical slot number for the instrument resource
// (-1 in case we are at the end)
// Note: Only valid after either Start () or Next () call.
// ---------------------------------------------------------------------------
int HsioIterator::
GetBoardSlot () const
{
    return ((last_utl_PinSRec_ptr != NULL) ? last_utl_PinSRec_ptr -> GetBoardSlot () : -1);
} // HsioIterator::GetBoardSlot ()

// ---------------------------------------------------------------------------
// returns the resource/channel number for the given HSIO board
// (-1 in case we are at the end)
// Note: Only valid after either Start () or Next () call.
// ---------------------------------------------------------------------------
int HsioIterator::
GetBoardChannel () const
{
    return ((last_utl_PinSRec_ptr != NULL) ? last_utl_PinSRec_ptr -> GetBoardChannel () : -1);
} // HsioIterator::GetBoardChannel ()

// ---------------------------------------------------------------------------
// returns the utl_PinSRec pointer for the resource
// (NULL in case we are at the end)
// Note: Only valid after either Start () or Next () call.
// ---------------------------------------------------------------------------
const utl_PinSRec *HsioIterator::
GetPinSRec () const
{
    return (last_utl_PinSRec_ptr);
} // HsioIterator::GetPinSRec ()

// ---------------------------------------------------------------------------
