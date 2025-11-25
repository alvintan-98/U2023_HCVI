
#ifndef MultisiteSite_H
#define MultisiteSite_H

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
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

static const CSUInt32 CS_MAX_MULTISITE_RESOURCES = 256;


class RFAPI_LINKSPEC MultisiteSite
{

public:


/*============================================================================*
    Default Constructor
 *============================================================================*/
    MultisiteSite();

/*============================================================================*
    Destructor
 *============================================================================*/
    ~MultisiteSite();

/*============================================================================*
    AddResource
 *============================================================================*/
    void AddResource
    (
        const CSChar*  name,  // [in] Name of the resource to add to this site
              CSUInt32 number // [in] Number of the resource to add to this site
    );

/*============================================================================*
   Retrieves the name of the first resource in list of resources for site.
   The return value is a token that should be passed to GetNextResourceName().
   If this token is zero, then the list is empty.
 *============================================================================*/
    CSUInt32 GetFirstResourceName
    (
        CSString&       resourceName,   // [out] Resource name (or empty if none)
        const CSChar*   resourceType=0  // [in] Resource type or category (def=ALL)
    ) const;

/*============================================================================*
   Returns the next of the resource (after token) in list of resources for site.
   The return value is a token that should be passed to GetNextResourceName().
   If this token is zero, then the list has been traversed.
 *============================================================================*/
    CSUInt32 GetNextResourceName
    (
        CSUInt32        token,          // [in] Position token
        CSString&       resourceName,   // [out] Resource name (or empty if none)
        const CSChar*   resourceType=0  // [in] Resource type or category (def=ALL)
    ) const;

/*============================================================================*
    GetResourceNumber
 *============================================================================*/
    CSUInt32 GetResourceNumber
    (
        const CSChar* name // [in] Name of the resource to retrieve the number of
    ) const;

/*============================================================================*
    GetSiteNumber
 *============================================================================*/
    CSUInt32 GetSiteNumber() const;

/*============================================================================*
    IsActive
 *============================================================================*/
    bool IsActive() const;

/*============================================================================*
    IsValid
 *============================================================================*/
    bool IsValid() const;

/*============================================================================*
    Reset
 *============================================================================*/
    void Reset();

/*============================================================================*
    SetActive
 *============================================================================*/
    void SetActive
    (
        bool activeFlag // [in] Set the site to active if true
    );

/*============================================================================*
    SetSiteNumber
 *============================================================================*/
    void SetSiteNumber
    (
        CSUInt32 siteNumber // [in] The number to set this site to.
    );

/*============================================================================*
    SetValid
 *============================================================================*/
    void SetValid
    (
        bool validFlag // [in] Set the site to valid if true
    );


private:


/*============================================================================*
    FindResource
 *============================================================================*/
    MultisiteResource* FindResource 
    (
        const CSChar* name // [in] The name of the resource to find
    ) const;


    bool           m_active;
    CSUInt32       m_number;
    CSUInt32       m_resourceCount;
    MultisiteResource* m_pResources[CS_MAX_MULTISITE_RESOURCES];
    bool           m_valid;
};

#endif // MultisiteSite_H

