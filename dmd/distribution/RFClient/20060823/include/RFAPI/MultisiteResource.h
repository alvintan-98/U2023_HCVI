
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

static const CSUInt32 CS_RESOURCE_NAME_LENGTH = 32;

class RFAPI_LINKSPEC MultisiteResource
{
    friend class MultisiteSite;

public:

/*============================================================================*
    Constructor
 *============================================================================*/
    MultisiteResource
    (
        const CSChar*  name,  // [in] String name of the resource
              CSUInt32 number // [in] Resource number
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
    GetNumber
 *============================================================================*/
    CSUInt32 GetNumber() const;

private:

    CSChar m_name[CS_RESOURCE_NAME_LENGTH];
    CSUInt32 m_number;
};

#endif // MultisiteResource_H

