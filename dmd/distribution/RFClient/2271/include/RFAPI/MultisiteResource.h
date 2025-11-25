
#ifndef MultisiteResource_H
#define MultisiteResource_H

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
#include "RFTools/CSString.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

class RFAPI_LINKSPEC MultisiteResource
{
    friend class MultisiteSite;

public:

// must use an enum to define length so that old compilers will not complain
// for explanation, see "Effective C++" by Meyers "the enum hack"

    enum {CS_RESOURCE_NAME_LENGTH = 32};

    typedef enum
    {
        RF_PORT = 0,
        RF_SOURCE,
        BB_SOURCE,
        NOISE_SOURCE,
        BB_CHANNEL,
		MAX_CATEGORIES,
		INVALID_CATEGORY
    } Category;
    static const CSUInt32 NUM_CATEGORIES;

/*============================================================================*
    Constructor
 *============================================================================*/
    MultisiteResource
    (
        const CSChar* name,     // [in] String name of the resource
        CSUInt32 number,        // [in] Resource number
        Category category       // [in] Category of resource
    );

/*============================================================================*
    Destructor
 *============================================================================*/
    ~MultisiteResource();

/*============================================================================*
    Equals. Return value of false means the resource name passed in
    matches the resource name of the Multisite Resource. Return value of true
    means that the resource name passed in does not match the resource name of the
    Multisite Resource. If either the resource name passed in or the resource name of the
    Multisite Resource are NULL, true will be returned.
 *============================================================================*/
    bool Equals
    (
        const CSChar* resName // [in] Resource name to compare with
    ) const;

/*============================================================================*
    Return the category value associated with the given category string.
 *============================================================================*/
    static Category GetCategory(
        const CSChar* categoryString
    );

/*============================================================================*
    GetCategoryString
 *============================================================================*/
    static const CSChar* MultisiteResource::GetCategoryString
    (
        Category category
    );

/*============================================================================*
    GetCategoryDisplayString
 *============================================================================*/
    static const CSChar* MultisiteResource::GetCategoryDisplayString
    (
        Category category
    );

/*============================================================================*
    Returns name of resource
 *============================================================================*/
    const CSChar* GetName() const;

/*============================================================================*
    GetNumber
 *============================================================================*/
    CSUInt32 GetNumber() const;

/*============================================================================*
    GetCategory
 *============================================================================*/
    Category GetCategory() const;

/*============================================================================*
    GetCategory string
 *============================================================================*/
    const CSChar* GetCategoryString() const;

private:

    CSChar m_name[CS_RESOURCE_NAME_LENGTH];
    CSUInt32 m_number;
    Category m_category;
};

#endif // MultisiteResource_H

