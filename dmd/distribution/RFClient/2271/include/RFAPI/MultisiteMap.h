
#ifndef MultisiteMap_H
#define MultisiteMap_H

/*============================================================================*
 |                                                                            |
 | Copyright (C) 2003, Credence Systems Corporation                           |
 | 7899 Lexington Drive, Suite 201                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 |                                                                            |
 *============================================================================*/


#include "RFAPILibrary.h" // Place before all other Credence header files!
#include "MultisiteResource.h"
#include "MultisiteSite.h"
#include "RFAPI/MeasDefs.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"
#include "RFTools/CSVector.h"

#include <stdio.h>

INTERNAL_USE_FILE


class RFAPI_LINKSPEC MultisiteMap
{

private:


/*============================================================================*
    Default Constructor
 *============================================================================*/
    MultisiteMap();

/*============================================================================*
    Destructor
 *============================================================================*/
    ~MultisiteMap();

public:

/*============================================================================*
   Does multisite exist? Return true if-and-only-if at least one valid site
   exists. In order to define (and use) multisite, use the Load() function.
 *============================================================================*/
    static bool Exists();

/*============================================================================*
   Is multisite active? Return true if-and-only-if at least one active site
   exists. In order to define (and use) multisite, use the Load() function.
 *============================================================================*/
    static bool Active();

/*============================================================================*
    Static instance function. MultisiteMap is a singleton. In order to get
    a pointer to the MultisiteMap instance, call this function. If an
    instance does not yet exist one will be created and returned.
 *============================================================================*/
    static MultisiteMap* Instance();

/*============================================================================*
    In essence this will turn multisite off. If a multisite instance exists,
    this will "Reset" each of the sites (delete mappings, set site to
    inactive, and set site to invalid). This is intended to be called when
    all connections are terminated to reset multisite to a known state.
 *============================================================================*/
    static void Reset();

/*============================================================================*
    Returns the name of map file loaded
 *============================================================================*/
    const CSChar* GetFilename() const;

/*============================================================================*
    Returns the MultisiteSite object for requested site number
 *============================================================================*/
    const MultisiteSite* GetMultisiteSite
    (
        CSUInt32        site
    ) const;

/*============================================================================*
    Returns a string vector of all the resource names for a single category of
    resources that are defined for all active sites.
 *============================================================================*/
    const CSStringVector& GetResourceNames
    (
        MultisiteResource::Category     category
    ) const;

/*============================================================================*
    Given a site number (zero-based) and a resource name, this will return a resource
    number (zero-based). If the site number / resource name does not exist a
    CSStatus will be thrown.
 *============================================================================*/
    CSUInt32 GetResourceNumber
    (
              CSUInt32 siteNumber, // [in] Site number to get resource number from
        const CSChar*  resName    // [in] Resource name to get resource number from
    );

/*============================================================================*
    Check to see if a given site (zero-based) is active. In order to make
    measurements on a site, it must be both valid and active. Changing the
    active sites can be done with the SetActiveSites() command.
 *============================================================================*/
    bool IsSiteActive
    (
        CSUInt32 siteNumber // [in] Site number to check if it is active
    );

/*============================================================================*
    Check to see if a given site (zero-based) is valid. Being valid is a
    stronger concept than being active. If a site is valid, it can be made
    active or not. If a site is not valid it can't be used at all.

    Sites are set to valid when the multisite map is loaded with the Load()
    function. This should happen only once. Then among the valid sites,
    different sites can be made active or not.
 *============================================================================*/
    bool IsSiteValid
    (
        CSUInt32 siteNumber // [in] Site number to check if it is valid
    );

/*============================================================================*
    Given a tokenizer that defines the multisite map, this will read the
    tokenizer and and define multisite accordingly. Sites and resources in the
    tokenizer are assumed to be 1-based. Any error will result in a CSStatus
    being thrown.
 *============================================================================*/
    void Load
    (
        const CSChar*   filename,   // [in] filename of map
        CSTokenizer*    map         // [in] Tokenizer to load the multisite map from
    );

/*============================================================================*
    This function loads site map data from a two-dimensional array of strings.
    This was added to support Diamond.
 *============================================================================*/
    void Load
    (
        char** map, 
        int nSites, 
        int nEntries
    );

/*============================================================================*
    Given a tokenizer that defines which sites are to be active, this will
    read the tokenizer and set those sites active (1-based). Any error will
    result in a CSStatus being thrown.
 *============================================================================*/
    void SetActiveSites
    (
        CSTokenizer* activeSites // [in] Tokenizer to load the active sites from
    );

/*============================================================================*
    This was added for Diamond integration.  Caller passes the number of sites
    and an array of bit masks indicating the active sites.
 *============================================================================*/
    void SetActiveSites
    (
        int siteCount,  // pass in the site count which is the job site count.
        unsigned long* qualifiedSiteBits
            // pass in the qualified site information which is 256 (system maximum site count) bit information
            // in other words, this array is 8 words.
            // If job site count is 10, we only need to examine the first 10 bits. The rest of bits are un-used. 
    );

/*============================================================================*
    This function saves the map data as a string suitable for sending over
    the wire from the client to the server.
 *============================================================================*/
    void Save
    (
        CSString& mapString // [out] string to place the map data in
    );

    static const CSChar*    m_cMismatchErrorString;

private:

/*============================================================================*
    ValidateSiteNumber
 *============================================================================*/
    static void ValidateSiteNumber
    (
        CSUInt32 siteNumber // [in] Site number to check for validity
    );
    
/*============================================================================*
    LoadResourceMapping
 *============================================================================*/
    void LoadResourceMapping
    (
        CSTokenizer* resMap // [in] Tokenizer to load the resource mapping from
    );

/*============================================================================*
    SetValidSites
 *============================================================================*/
    void SetValidSites
    (
        CSTokenizer* validSites // [in] Tokenizer to load the valid sites from
    );

/*============================================================================*
    Enumerates resource names for all types of resources in the system and 
    saves these names in a vector per category.
 *============================================================================*/
    void EnumerateResourceNames();

    CSString                m_filename;
    MultisiteSite           m_sites[MAX_MULTISITE_SITES];
    CSStringVector          m_resourceNames[MultisiteResource::MAX_CATEGORIES];
};

#endif // MultisiteMap_H

