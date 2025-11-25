#ifndef HSIO_ITERATOR_H
#define HSIO_ITERATOR_H

// ---------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2011.  All rights reserved.
//
// File: HsioIterator.h
//
// Created:  Niraj Rangwala,  April, 2010
//
// Purpose: Support for HSIO resource iteration.
//
// History:
//
//
// ---------------------------------------------------------------------------

#include <vector>
#include <dev/PinSupport.h>    // for utl_IPinML, utl_PinSRec


// ---------------------------------------------------------------------------

// returned by HsioIterator's Start(), Next() method when its the end
#define NO_MORE_RESOURCES -1

// ---------------------------------------------------------------------------

// HSIO iterator
// This iterator allows one to skip through the resource list by
// arbitrary increments, set by the increment argument of course.
class HsioIterator {
public:
    enum hsio_iterator_filter {
        hsio_resource_grp_1,     // for iterating All FMT001 hsio resources
        hsio_resource_grp_2,     // for iterating All FMT002 hsio resources
        hsio_resource_grp_4,     // for iterating All FMT004 hsio resources
        hsio_resource_grp_8,     // for iterating All FMT008 hsio resources
        hsio_resource_grp_16,    // for iterating All FMT016 hsio resources
        hsio_resource_grp_32,    // for iterating All FMT032 hsio resources
        hsio_resource_grp_2_tx,  // for iterating TX  FMT002 hsio resources
        hsio_resource_grp_2_rx,  // for iterating RX  FMT002 hsio resources
        hsio_resource_grp_4_tx,  // for iterating TX  FMT004 hsio resources
        hsio_resource_grp_4_rx,  // for iterating RX  FMT004 hsio resources
        hsio_resource_grp_8_tx,  // for iterating TX  FMT008 hsio resources
        hsio_resource_grp_8_rx,  // for iterating RX  FMT008 hsio resources
        hsio_resource_grp_16_tx, // for iterating TX  FMT016 hsio resources
        hsio_resource_grp_16_rx, // for iterating RX  FMT016 hsio resources
        hsio_resource_grp_32_tx, // for iterating TX  FMT032 hsio resources
        hsio_resource_grp_32_rx  // for iterating RX  FMT032 hsio resources
    }; // enum hsio_iterator_filter

    // ---------------------------------------------------------------------------
    // constructor to iterate over HSIO resource for current active sites
    // ---------------------------------------------------------------------------
    HsioIterator (const utl_IPinML &ipins, const hsio_iterator_filter filter, const int pin_index = -1);
    // ---------------------------------------------------------------------------
    // constructor to iterate over HSIO resource for given site
    // Note: site = SITE_1, SITE_2, ..., ACTIVE_SITES, LOADED_SITES
    // ---------------------------------------------------------------------------
    HsioIterator (const utl_IPinML &ipins, const hsio_iterator_filter filter, UTL::SITE site, const int pin_index = -1);
    ~HsioIterator ();
    int Next ();                   // returns the next resource (-1 in case there are no more resources)

    // Other access methods. Note: Only valid after either Start () or Next () call.
    int NumResources () const;     // returns the total number of resource for given pins and filter setting
    int GetResource () const;      // returns the current resource (-1 in case we are at the end)
    int GetInstance () const;      // returns the normalized instance number (0 = HSIOTX1P, 1 = HSIOTX1N, 2 = HSIORX1P, 3 = HSIORX1N, 4 = HSIOTX1P, ...)
    UTL::SITE GetSite () const;    // returns the site value for the resource
    int GetBoardSlot () const;     // returns the physical slot number for the instrument resource
    int GetBoardChannel () const;  // returns the resource/channel number for the given HSIO board
    const utl_PinSRec *GetPinSRec () const; // returns the utl_PinSRec pointer for the resource (NULL in case we are at the end)

private:
    utl_IPinML iPins;  // Pins which are being iterated upon. Saved so as iPins does not change, while iterator is active (due to incresed usage count)
    std::vector<const utl_PinSRec *> ResourcePinSRecList;
    std::vector<const utl_PinSRec *>::iterator ResourcePinSRecIter;
    const utl_PinSRec *last_utl_PinSRec_ptr;
}; // class HsioIterator

// ---------------------------------------------------------------------------

#endif // #ifndef HSIO_ITERATOR_H
