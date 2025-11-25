
#ifndef CSTimeDomain_H
#define CSTimeDomain_H


/*============================================================================*
 | Copyright (C) 2006, Credence Systems Corporation                           |
 | 7899 Lexington Drive, Suite 104                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 *============================================================================*/


/*============================================================================*
 | Description: This class is intended to hold time domain samples. It can    |
 |              hold either baseband time domain (I and Q) or rf time domain. |
 |              It does not compute anything.                                 |
 *============================================================================*/


/*============================================================================*
 | Revision History:
 |
 | $Log: CSTimeDomain.h $
 | Revision 1.3  2006/10/05 20:57:56Z  pbanta
 | Fixed constructor bug.
 | Revision 1.2  2006/10/04 19:05:26Z  pbanta
 | Attempted to get formatting closer to standards.
 *============================================================================*/


#include "RFToolsLibrary.h" // Place before all other Credence header files!


class RFTOOLS_LINKSPEC CSTimeDomain
{

    //   C o n s t r u c t o r s

public:

/*============================================================================*
   Default constructor. This constructor initializes the CSTimeDomain object
   with no baseband time domain, no rf time domain, sample count of zero and
   sample rate of zero Hz.
 *============================================================================*/

    CSTimeDomain();



/*============================================================================*
   Constructor. This constructor initializes the CSTimeDomain object as a
   baseband I and Q time domain. It requires the user to specify the I and Q
   time domain arrays, the size of these arrays (both I and Q arrays must be
   "sampleCount" size), and the sample rate.
 *============================================================================*/

    CSTimeDomain
    (
        const CSFloat32* bbTimeDomainI,
        const CSFloat32* bbTimeDomainQ,
              CSUInt32   sampleCount,
              CSFloat64  sampleRate
    );



/*============================================================================*
   Constructor. This constructor initializes the CSTimeDomain object as an RF
   time domain. It requires the user to specify the RF time domain array, the
   size of this array, and the sample rate.
 *============================================================================*/

    CSTimeDomain
    (
        const CSFloat32* rfTimeDomain,
              CSUInt32   sampleCount,
              CSFloat64  sampleRate
    );



/*============================================================================*
   Copy constructor. This constructor initializes the CSTimeDomain object as
   an identical copy of the CSTimeDomain object that is passed in. A deep
   copy of all time domain data is made. In addition, the sample count and
   sample rate are copied.

      CSTimeDomain td1( <parameters> );
      CSTimeDomain td2( td1 ); // Calls the copy constructor
 *============================================================================*/

    CSTimeDomain
    (
        const CSTimeDomain& rhs
    );



    //   D e s t r u c t o r

public:

/*============================================================================*
   Destructor.
 *============================================================================*/

    ~CSTimeDomain();



    //   P u b l i c   O p e r a t o r s

/*============================================================================*
   Equal operator. This allows the caller to deep-copy one CSTimeDomain
   CSTimeDomain object into another:

      CSTimeDomain td1( <parameters> );
      CSTimeDomain td2( <parameters> );

      td1 = td2; // Calls the "=" operator
 *============================================================================*/

    CSTimeDomain& operator=
    (
        const CSTimeDomain& rhs
    );



    //   P u b l i c   M e t h o d s

public:

/*============================================================================*
   This method returns a pointer to the "I" baseband time domain data. It
   returns a pointer to an array of floats. Because the return type is
   "const", the caller cannot change or delete the array.

   If there is no "I" baseband data, this method will return NULL.
 *============================================================================*/

    const CSFloat32* GetBBTimeDomainI() const;



/*============================================================================*
   This method returns a pointer to the "Q" baseband time domain data. It
   returns a pointer to an array of floats. Because the return type is
   "const", the caller cannot change or delete the array.

   If there is no "Q" baseband data, this method will return NULL.
 *============================================================================*/

    const CSFloat32* GetBBTimeDomainQ() const;



/*============================================================================*
   This method returns whether the currently stored data is in "I-Q" baseband
   format or not. If CS_TRUE is returned, then the object is storing "I" and
   "Q" data. If CS_FALSE is returned, the the object is not storing "I" and
   "Q" data.
 *============================================================================*/

    CSBoolean GetIsBBTimeDomain() const;



/*============================================================================*
   This method returns whether the currently stored data is in "RF" format or
   not. If CS_TRUE is returned, then the object is storing "RF" data. If
   CS_FALSE is returned, the the object is not storing "RF" data.
 *============================================================================*/

    CSBoolean GetIsRFTimeDomain() const;



/*============================================================================*
   This method returns a pointer to the "RF" time domain data. It returns a
   pointer to an array of floats. Because the return type is "const", the
   caller cannot change or delete the array.

   If there is no "RF" time domain data, this method will return NULL.
 *============================================================================*/

    const CSFloat32* GetRFTimeDomain() const;



/*============================================================================*
   This method returns the number of samples currently being stored. That is,
   it returns the size of the arrays returned by GetBBTimeDomainI(),
   GetBBTimeDomainQ(), and GetRFTimeDomain().
 *============================================================================*/

    CSUInt32 GetSampleCount() const;



/*============================================================================*
   This method returns the sample rate of the time domain data being stored
   by this object.
 *============================================================================*/

    CSFloat64 GetSampleRate() const;



/*============================================================================*
   This method allows the user to "set" the baseband "I-Q" time domain data
   that the object is storing. Any previous data that was stored will be
   erased and lost. This method requires the user to specify the arrays of
   both the "I" and the "Q" data, the size of these arrays (sampleCount), and
   the sample rate at which the "I-Q" data was taken.
 *============================================================================*/

    void SetTimeDomain
    (
        const CSFloat32* bbTimeDomainI,
        const CSFloat32* bbTimeDomainQ,
              CSUInt32   sampleCount,
              CSFloat64  sampleRate
    );



/*============================================================================*
   This method allows the user to "set" the "RF" time domain data that the
   object is storing. Any previous data that was stored will be erased and
   lost. This method requires the user to specify the array of "RF" data, the
   size of this arrays (sampleCount), and the sample rate at which the "RF"
   data was taken.
 *============================================================================*/

    void SetTimeDomain
    (
        const CSFloat32* rfTimeDomain,
              CSUInt32   sampleCount,
              CSFloat64  sampleRate
    );



/*============================================================================*
   This method allows the user to "set" the time domain data that the object
   is storing. Any previous data that was stored will be erased and lost.
   This method requires the user to specify another CSTimeDomain object. A
   deep copy of the passed in object is made.
 *============================================================================*/

    void SetTimeDomain
    (
        const CSTimeDomain& rhs
    );



    //   P r i v a t e   M e t h o d s

private:

/*============================================================================*
   This method clears (deletes) any existing arrays (pointers) and resets the
   object back to a known "zero" state.
 *============================================================================*/

    void Cleanup();



/*============================================================================*
   This method initializes all arrays (pointers) and sets the object to a
   known "zero" state. This is different than Cleanup(). Clenup deletes the
   arrays if needed. This does not - it just sets them to NULL.
 *============================================================================*/

    void Init();



    //   I n s t a n c e   V a r i a b l e s

private:

    CSFloat32* m_bbTimeDomainI;
    CSFloat32* m_bbTimeDomainQ;
    CSFloat32* m_rfTimeDomain;
    CSUInt32   m_sampleCount;
    CSUInt32   m_sampleCountMax;
    CSFloat64  m_sampleRate;

};


#endif

