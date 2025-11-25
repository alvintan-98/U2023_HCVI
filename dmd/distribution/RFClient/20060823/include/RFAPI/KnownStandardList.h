
#ifndef KnownStandardList_H
#define KnownStandardList_H

/*============================================================================*
 |                                                                            |
 | Copyright (C) 2001-2003, Credence Systems Corporation                      |
 | 7899 Lexington Drive, Suite 201                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 |                                                                            |
 *============================================================================*/


/*============================================================================*
 | Purpose: This is a list that holds KnownStandards. The list is always kept
 |          in order (order according to KnownStandards - first by PortPair,
 |          then by frequency). The list can (in theory) grow as large as
 |          needed and does so automatically.
 |
 | Description: The ordered list allows for quick searching (binary search).
 |
 | Usage: This class is a singleton, so the constructor is private and the
 |        user gets the single instance by calling Instance. The user is
 |        allowed to add KnownStandards to the list by calling Add or Load.
 |        Duplicates are ignored (duplicates being two KnownStandards that
 |        are equal (==) - that have equal PortPairs and equal [center]
 |        frequencies). The user is allowed to retrieve KnownStandards from
 |        the list by calling one of several Get functions. Finally, the user
 |        can either Load or Save the list from/to a file. Loadin does not
 |        erase the current list, but adds to it.
 |
 |        Note: It might be a good idea to store all known standards in
 |              several files. The ones that are needed can be loaded. The
 |              ones that aren't needed don't have to be loaded. This will
 |              Keep the size of the list smaller.
 |
 *============================================================================*/

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "KnownStandard.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

class RFAPI_LINKSPEC KnownStandardList
{

private:


/*============================================================================*
    Constructor. Private. Singleton.
 *============================================================================*/
    KnownStandardList();



/*============================================================================*
    Destructor. Private. Singleton.
 *============================================================================*/
    ~KnownStandardList();


public:

//   P u b l i c   F u n c t i o n s

/*============================================================================*
    This adds a KnownStandard to the list. If the list needs to grow in order
    to accomodate the new entry, this will be done automatically - the user
    does not need to worry about size or space. If there already is a
    KnownStandard in the list that is equal to (==) the one being added, the
    old entry is overwritten with the new value.
 *============================================================================*/
    void Add
    (
        const KnownStandard& knownStandard // [in] The KnownStandard to add to the list.
    );


/*============================================================================*
    This will remove all entries from the Known Standard List object (this).
 *============================================================================*/
    void Clear();


/*============================================================================*
    This returns the ith KnownStandard in the list (where i = index). If
    index is greater than or equal to the size, NULL is returned - you've
    asked for an index greater than the highest index in the list.
 *============================================================================*/
    const KnownStandard* Get
    (
        CSUInt32 index // [in] The index of the KnownStandard being asked for.
    ) const;


/*============================================================================*
    This returns the KnownStandard with given PortPair and [center]
    frequency. If the requested KnownStandard does not exist, interpolation
    is used (if possible) to create a new KnownStandard which is both added
    to the list (unbeknownst to the user) and returned to the caller.
 *============================================================================*/
    const KnownStandard* Get
    (
        const PortPair& ports,    // [in] The port pair of the KnownStandard being asked for.
              CSFloat64 frequency // [in] The frequency of the KnownStandard being asked for.
    );


/*============================================================================*
    This returns the KnownStandard with given PortPair and [center]
    frequency. If the requested KnownStandard does not exist, interpolation
    is used (if possible) to create a new KnownStandard which is both added
    to the list (unbeknownst to the user) and returned to the caller.
 *============================================================================*/
    const KnownStandard* Get
    (
        const PortPair&    ports,    // [in] The port pair of the KnownStandard being asked for.
        const CSFrequency& frequency // [in] The frequency of the KnownStandard being asked for.
    );


/*============================================================================*
    This returns the number of KnownStandards that are currently in the list.
 *============================================================================*/
    CSUInt32 GetSize() const;


/*============================================================================*
    Since KnownStandardList is a singleton, this function must be called to
    get the single instance. There are no public constructors.
 *============================================================================*/
    static KnownStandardList* Instance();


/*============================================================================*
    This loads KnownStandards from a KnownStandardList file. The file is
    opened, read, and closed. If the file contains some KnownStandards that
    are already in the list, they are not added - no duplicates.

    More than one KnownStandardList can be loaded (one after another). It is
    advised to keep multiple KnownStandardList files. Only the ones that are
    needed can be loaded in order to keep the size of the list (and search
    time) down.

    Note: This will not work with a file of KnownStandard. It will only work
          with a file of KnownStandardList. that is, trying to Load a file
          that was created with KnownStandard::Load will result in an error.
          Trying to Load a file that was created with KnownStandardList::Save
          will work.
 *============================================================================*/
    void Load
    (
        const CSChar*   fileName, // [in]
              CSStatus& status    // [out]
    );


/*============================================================================*
    This loads KnownStandards from a KnownStandardList file. The tokenizer is
    read but not closed. If the tokenizer contains some KnownStandards that
    are already in the list, they are not added - no duplicates.

    More than one KnownStandardList can be loaded (one after another). It is
    advised to keep multiple KnownStandardList files. Only the ones that are
    needed can be loaded in order to keep the size of the list (and search
    time) down.

    Note: This will not work with a file of KnownStandard. It will only work
          with a file of KnownStandardList. that is, trying to Load a file
          that was created with KnownStandard::Load will result in an error.
          Trying to Load a file that was created with KnownStandardList::Save
          will work.
 *============================================================================*/
    void Load
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    );


/*============================================================================*
    This saves the entire KnownStandardList to the specified file. When a
    KnownStandardList is saved this way, it can be reloaded using
    KnownStandardList::Load.
 *============================================================================*/
    void Save
    (
        const CSChar* fileName // [in]
    ) const;


/*============================================================================*
    This saves the entire KnownStandardList to the specified file. Each line
    is indented the specified amount. When a KnownStandardList is saved this
    way, it can be reloaded using KnownStandardList::Load.
 *============================================================================*/
    void Save
    (
        FILE*    fp,        // [in]
        CSUInt32 indent = 0 // [in]
    ) const;


private:

//   P r i v a t e   F u n c t i o n s

/*============================================================================*
    This is used by Load to get the next token.
 *============================================================================*/
    static void GetToken
    (
        CSChar*      token,    // [out]
        CSTokenizer& tokenizer // [in]
    );


/*============================================================================*
    This function sets the maximum size of the list of KnownStandards. It is
    used to increase the size when needed. It creates a new array of pointers
    and copies all the existing KnownStandards to the new array.
 *============================================================================*/
    void SetMaxSize
    (
        CSUInt32 maxSize // [in] The new maximum size of the list.
    );


//   S t a t i c   V a r i a b l e s

    static KnownStandardList* m_pInstance ;


//   I n s t a n c e   V a r i a b l e s

    CSUInt32        m_count;
    KnownStandard** m_ppKnownStandards;
    CSUInt32        m_max;
    
    friend class MakeLinuxCompilerHappy;
    
};

#endif // KnownStandardList_H

