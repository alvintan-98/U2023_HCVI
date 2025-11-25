
# ifndef MeasuredValueList_H
# define MeasuredValueList_H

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
 | Purpose: This is a singleton class that contains a list of MeasuredValues.
 |          The list is always kept in order (order according to
 |          MeasuredValue - first by PortPair, next by center frequency, next
 |          by frequency offset). The list can (in theory) grow as large as
 |          needed and does so automatically.
 |
 | Description: The ordered list allows for quick searching (binary search).
 |
 | Usage: This class is a singleton, so the constructor is private and the
 |        user gets the single instance by calling Instance. The user is
 |        allowed to add MeasuredValues to the list by calling Add or Load.
 |        Duplicates are ignored (duplicates being two MeasuredValues that
 |        are equal (==) - that have equal PortPairs and equal center
 |        frequencies and equal frequency offsets). The user is allowed to
 |        retrieve MeasuredValues from the list by calling one of several Get
 |        functions. Finally, the user can either Load or Save the list
 |        from/to a file. Loading does not erase the current list, but adds
 |        to it.
 |
 |        Note: It might be a good idea to store all MeasuredValues in
 |              several files. The ones that are needed can be loaded. The
 |              ones that aren't needed don't have to be loaded. This will
 |              keep the size of the list smaller.
 |
 | Revision History:
 |
 | $Log: MeasuredValueList.h $
 | Revision 1.3  2004/04/22 20:35:30Z  mrichard
 | Added internal use token for DocGen.  Reviewed by DFH.
 | Revision 1.2  2004/02/18 22:38:13Z  dhewett
 | Revision 1.1  2003/10/07 15:40:30Z  dhewett
 | Initial revision
 | Revision 1.9  2003/09/09 17:26:25Z  dhewett
 | Fixed linux warnings
 | Revision 1.8  2003/07/04 21:49:16Z  gwalschl
 | Update to allow per module linking specifications.
 | Revision 1.3  2003/01/28 12:13:38  mrichard
 | Removed revision logs from files distributed to customers
 | Revision 1.2  2003/01/27 22:27:07Z  pbanta
 | Fixing dependancies
 | Revision 1.1  2003/01/02 16:51:08  dhewett
 | Initial revision
 | Revision 1.9  2002/11/22 21:15:14Z  dhewett
 | Fixed include file paths
 | Revision 1.8  2002/11/13 20:18:35Z  pbanta
 | Revision 1.7  2002/05/08 09:21:42  pbanta
 | Changed from Attenuation to MaxExpectedPower
 | Initial revision
 *============================================================================*/

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "MeasuredValue.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

class RFAPI_LINKSPEC MeasuredValueList
{

private:

/*============================================================================*
    Constructor. Private. Singleton.
 *============================================================================*/
    MeasuredValueList
    (
    ) ;


//   D e s t r u c t o r

/*============================================================================*
    Destructor. Private. Singleton.
 *============================================================================*/
    ~MeasuredValueList
    (
    ) ;


public:

//   P u b l i c   F u n c t i o n s

/*============================================================================*
    This adds a MeasuredValue to the list. If the list needs to grow in order
    to accomodate the new entry, this will be done automatically - the user
    does not need to worry about size or space. If there already is a
    MeasuredValue in the list that is equal to (==) the one being added,
    nothing is done - the duplicate MeasuredValue is not added to the list.
 *============================================================================*/
    void Add
    (
        const MeasuredValue& MeasuredValue // [in] The MeasuredValue to add to the list.
    ) ;


/*============================================================================*
    This deletes all entries from the Measured Value List. When this has
    completed, the list will be empty; it will have no measured values in it
    and the size will be zero (0).
 *============================================================================*/
    void Clear();


/*============================================================================*
    This returns the ith MeasuredValue in the list (where i = index). If
    index is greater than or equal to the size, NULL is returned - you've
    asked for an index greater than the highest index in the list.
 *============================================================================*/
    MeasuredValue* Get
    (
        CSUInt32 index // [in] The index of the MeasuredValue being asked for.
    ) const ;


/*============================================================================*
    This returns the MeasuredValue with given PortPair, center frequency, and
    frequency offset. If the requested MeasuredValue does not exist,
    interpolation is used (if possible) to create a new MeasuredValue which
    is both added to the list (unbeknownst to the user) and returned to the
    caller.
 *============================================================================*/
    MeasuredValue* Get
    (
        const PortPair& ports                    , // [in] The port pair of the MeasuredValue being asked for.
              CSFloat64 centerFrequency          , // [in] The center frequency of the MeasuredValue being asked for.
              CSFloat64 frequencyOffset          , // [in] The frequency offset of the MeasuredValue being asked for.
              CSFloat32 maxExpectedFwdB1Power_dBm, // [in] The maximum expected forward b1 power
              CSFloat32 maxExpectedFwdB2Power_dBm, // [in] The maximum expected forward b2 power
              CSFloat32 maxExpectedRevB1Power_dBm, // [in] The maximum expected reverse b1 power
              CSFloat32 maxExpectedRevB2Power_dBm  // [in] The maximum expected reverse b2 power
    ) ;


/*============================================================================*
    This returns the MeasuredValue with given PortPair, center frequency, and
    frequency offset. If the requested MeasuredValue does not exist,
    interpolation is used (if possible) to create a new MeasuredValue which
    is both added to the list (unbeknownst to the user) and returned to the
    caller.
 *============================================================================*/
    MeasuredValue* Get
    (
        const PortPair&    ports                    , // [in] The port pair of the MeasuredValue being asked for.
        const CSFrequency& centerFrequency          , // [in] The center frequency of the MeasuredValue being asked for.
        const CSFrequency& frequencyOffset          , // [in] The frequency offset of the MeasuredValue being asked for.
              CSFloat32    maxExpectedFwdB1Power_dBm, // [in] The maximum expected forward b1 power
              CSFloat32    maxExpectedFwdB2Power_dBm, // [in] The maximum expected forward b2 power
              CSFloat32    maxExpectedRevB1Power_dBm, // [in] The maximum expected reverse b1 power
              CSFloat32    maxExpectedRevB2Power_dBm  // [in] The maximum expected reverse b2 power
    ) ;


/*============================================================================*
    This returns an array of pointers to MeasuredValues. All have the
    specified PortPair and ceter frequency. They differ in their frequency
    offset. The first has the initial frequency offset. The second has the
    initial frequency offset plus 1 delta frequency offset. The third has the
    initial frequency offset plus 2 delta frequency offset. And so on.
 *============================================================================*/
    MeasuredValue** Get
    (
        const PortPair& ports                    , // [in] The port pair of the MeasuredValue being asked for.
              CSFloat64 centerFrequency          , // [in] The center frequency of the MeasuredValue being asked for.
              CSFloat64 initialFrequencyOffset   , // [in] The frequency offset of the MeasuredValue being asked for.
              CSFloat64 deltaFrequencyOffset     , // [in]
              CSFloat32 maxExpectedFwdB1Power_dBm, // [in] The maximum expected forward b1 power
              CSFloat32 maxExpectedFwdB2Power_dBm, // [in] The maximum expected forward b2 power
              CSFloat32 maxExpectedRevB1Power_dBm, // [in] The maximum expected reverse b1 power
              CSFloat32 maxExpectedRevB2Power_dBm, // [in] The maximum expected reverse b2 power
              CSUInt32  count                      // [in]
    ) ;


/*============================================================================*
    This returns an array of pointers to MeasuredValues. All have the
    specified PortPair and ceter frequency. They differ in their frequency
    offset. The first has the initial frequency offset. The second has the
    initial frequency offset plus 1 delta frequency offset. The third has the
    initial frequency offset plus 2 delta frequency offset. And so on.
 *============================================================================*/
    MeasuredValue** Get
    (
        const PortPair&    ports                    , // [in] The port pair of the MeasuredValue being asked for.
        const CSFrequency& centerFrequency          , // [in] The center frequency of the MeasuredValue being asked for.
        const CSFrequency& initialFrequencyOffset   , // [in] The frequency offset of the MeasuredValue being asked for.
        const CSFrequency& deltaFrequencyOffset     , // [in]
              CSFloat32    maxExpectedFwdB1Power_dBm, // [in] The maximum expected forward b1 power
              CSFloat32    maxExpectedFwdB2Power_dBm, // [in] The maximum expected forward b2 power
              CSFloat32    maxExpectedRevB1Power_dBm, // [in] The maximum expected reverse b1 power
              CSFloat32    maxExpectedRevB2Power_dBm, // [in] The maximum expected reverse b2 power
              CSUInt32     count                      // [in]
    ) ;


/*============================================================================*
    This returns the number of MeasuredValues that are currently in the list.
 *============================================================================*/
    CSUInt32 GetSize
    (
    ) const ;


/*============================================================================*
    Since MeasuredValueList is a singleton, this function must be called to
    get the single instance. There are no public constructors.
 *============================================================================*/
    static MeasuredValueList* Instance
    (
    ) ;


/*============================================================================*
    This loads MeasuredValues from a MeasuredValueList file. The file is
    opened, read, and closed. If the file contains some MeasuredValues that
    are already in the list, they are not added - no duplicates.

    More than one MeasuredValueList can be loaded (one after another). It is
    advised to keep multiple MeasuredValueList files. Only the ones that are
    needed can be loaded in order to keep the size of the list (and search
    time) down.

    Note: This will not work with a file of MeasuredValue. It will only work
          with a file of MeasuredValueList. that is, trying to Load a file
          that was created with MeasuredValue::Load will result in an error.
          Trying to Load a file that was created with MeasuredValueList::Save
          will work.
 *============================================================================*/
    void Load
    (
        const CSChar*   fileName, // [in]
              CSStatus& status    // [out]
    ) ;


/*============================================================================*
    This loads MeasuredValues from a MeasuredValueList file. The tokenizer is
    read but not closed. If the tokenizer finds some MeasuredValues that are
    already in the list, they are not added - no duplicates.

    More than one MeasuredValueList can be loaded (one after another). It is
    advised to keep multiple MeasuredValueList files. Only the ones that are
    needed can be loaded in order to keep the size of the list (and search
    time) down.

    Note: This will not work with a file of MeasuredValue. It will only work
          with a file of MeasuredValueList. that is, trying to Load a file
          that was created with MeasuredValue::Load will result in an error.
          Trying to Load a file that was created with MeasuredValueList::Save
          will work.
 *============================================================================*/
    void Load
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;


/*============================================================================*
    This saves the entire MeasuredValueList to the specified file. When a
    MeasuredValueList is saved this way, it can be reloaded using
    MeasuredValueList::Load.
 *============================================================================*/
    void Save
    (
        const CSChar* fileName,             // [in] Fully qualified file name
        CSBoolean     appendToFile = false  // [in] Set to true to append to passed file name
    ) const ;


/*============================================================================*
    This saves the entire MeasuredValueList to the specified file. Each line
    is indented the specified amount. When a MeasuredValueList is saved this
    way, it can be reloaded using MeasuredValueList::Load.
 *============================================================================*/
    void Save
    (
        FILE*    fp,        // [in]
        CSUInt32 indent = 0 // [in]
    ) const ;


private:

//   P r i v a t e   F u n c t i o n s

/*============================================================================*
    This is used by Load to get the next token.
 *============================================================================*/
    static void GetToken
    (
        CSChar*      token,    // [out]
        CSTokenizer& tokenizer // [in]
    ) ;


/*============================================================================*
    This function sets the maximum size of the list of MeasuredValues. It is
    used to increase the size when needed. It creates a new array of pointers
    and copies all the existing MeasuredValues to the new array.
 *============================================================================*/
    void SetMaxSize
    (
        CSUInt32 maxSize // [in] The new maximum size of the list.
    ) ;


//   S t a t i c   V a r i a b l e s

    static MeasuredValueList* m_pInstance ;


//   I n s t a n c e   V a r i a b l e s

    CSUInt32        m_count            ;
    MeasuredValue** m_ppMeasuredValues ;
    CSUInt32        m_max;
    
    friend class MakeLinuxCompilerHappy;
} ;

# endif // MeasuredValueList_H

