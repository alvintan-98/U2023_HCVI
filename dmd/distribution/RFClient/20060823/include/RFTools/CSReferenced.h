
/*======================================================================*
 |                                                                      |
 | Copyright (C) 2000-2004, Credence Systems Corp.                      |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

/*======================================================================*
 | Purpose: base class to manage reference counting
 |  Whenever you get a pointer or ref to an object,
 |  you should Reference() it. When the object is no longer
 |  needed, Dereference() it
 |  you can make smart pointer that auto Ref/Deref
 |  by also including CSRefPtr, and making a typedef like:
 |      typedef CSRefPtr<XXX> XXXPtr;
 |
 |
 | Note: this class is note MT safe. If the lock is put back in, it will be. (dfh)
 *======================================================================*/

#ifndef CSReferenced_H
#define CSReferenced_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
//#include "CSLock.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSReferenced
{

public:

/*======================================================================*
    constructor
 *======================================================================*/
    CSReferenced();

/*======================================================================*
    copy constructor
    This actually sets the reference count to zero on the new object
    See note on assignment operator
 *======================================================================*/
    CSReferenced
    (
        const CSReferenced& source  // [in] object to copy from
    );

/*======================================================================*
    destructor
 *======================================================================*/
    virtual ~CSReferenced();

/*======================================================================*
    Assignment operator (this does NOT copy the count)
    It is NOT appropriate for referenced counted objects to copy the
    reference count.  This function is here to keep the auto-generated
    function from copying it.
 *======================================================================*/
    virtual CSReferenced& operator = 
    (
        const CSReferenced& refCount
    );

/*======================================================================*
    add a reference
    Note that this is LOGICALLY const, not physically
 *======================================================================*/
    void Reference() const;

/*======================================================================*
    remove a reference
    Note that this is LOGICALLY const, not physically
 *======================================================================*/
    void Dereference() const;

/*======================================================================*
    remove a reference
    Do not delete
    This is typically used by object factories, or things that are
    returning a referenced object from a function
    (Perhaps those functions should return a CSRefPtr rather than
    a pointer)
 *======================================================================*/
    void DereferenceNoDelete() const;

private:

    mutable long        m_referenceCount;
    mutable CSUInt32    m_internalUse;

// commented out to save space on 7/28/03 by GJW (not used)
//  mutable CSLock  m_lock;

// when we quit sending binary objects over the wire, this should get put back in (dfh).

};

#endif
