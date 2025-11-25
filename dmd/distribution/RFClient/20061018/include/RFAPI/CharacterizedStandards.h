
#ifndef CharacterizedStandards_H
#define CharacterizedStandards_H



/*============================================================================*
 |                                                                            |
 | Copyright (C) 2004, Credence Systems Corporation                           |
 | 7899 Lexington Drive, Suite 201                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 |                                                                            |
 *============================================================================*/



#include "RFAPI/RFAPILibrary.h" // Place before all other Credence header files!
#include "RFTools/CSComplex.h"
#include "RFTools/CSS1P.h"
#include "RFTools/CSS2P.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>



INTERNAL_USE_FILE

class RFAPI_LINKSPEC CharacterizedStandards
{

//   C o n s t r u c t o r s

public:

/*============================================================================*
   Default constructor
 *============================================================================*/
    CharacterizedStandards();



/*============================================================================*
   Constructor. Given a filename, this opens the file, reads the cal kit
   information, and closes the file.
 *============================================================================*/
    CharacterizedStandards
    (
        const CSChar* fileName // [in]
    );



//   D e s t r u c t o r

public:

/*============================================================================*
   Destructor
 *============================================================================*/
    ~CharacterizedStandards();



//   P u b l i c   F u n c t i o n s

public:

/*============================================================================*
   Returns the characterized (s1p) load s11 for the given port and frequency.
 *============================================================================*/
    CSComplex32 GetLoadS11
    (
        CSUInt32  port,     // [in]
        CSFloat64 frequency // [in]
    ) const;



/*============================================================================*
   Returns the characterized (s1p) open s11 for the given port and frequency.
 *============================================================================*/
    CSComplex32 GetOpenS11
    (
        CSUInt32  port,     // [in]
        CSFloat64 frequency // [in]
    ) const;



/*============================================================================*
   Returns the characterized (s1p) short s11 for the given port and
   frequency.
 *============================================================================*/
    CSComplex32 GetShortS11
    (
        CSUInt32  port,     // [in]
        CSFloat64 frequency // [in]
    ) const;



/*============================================================================*
   Returns the characterized (s2p) thru s11 for the given port and frequency.
 *============================================================================*/
    CSComplex32 GetThruS11
    (
        CSUInt32  fromPort, // [in]
        CSUInt32  toPort,   // [in]
        CSFloat64 frequency // [in]
    ) const;



/*============================================================================*
   Returns the characterized (s2p) thru s12 for the given port and frequency.
 *============================================================================*/
    CSComplex32 GetThruS12
    (
        CSUInt32  fromPort, // [in]
        CSUInt32  toPort,   // [in]
        CSFloat64 frequency // [in]
    ) const;



/*============================================================================*
   Returns the characterized (s2p) thru s21 for the given port and frequency.
 *============================================================================*/
    CSComplex32 GetThruS21
    (
        CSUInt32  fromPort, // [in]
        CSUInt32  toPort,   // [in]
        CSFloat64 frequency // [in]
    ) const;



/*============================================================================*
   Returns the characterized (s2p) thru s22 for the given port and frequency.
 *============================================================================*/
    CSComplex32 GetThruS22
    (
        CSUInt32  fromPort, // [in]
        CSUInt32  toPort,   // [in]
        CSFloat64 frequency // [in]
    ) const;



/*============================================================================*
   Loads characterized calibration standards data from file.
 *============================================================================*/
    void Load
    (
        const CSChar* fileName // [in]
    );



//   P r i v a t e   F u n c t i o n s

private:

/*============================================================================*
   Clears the pointers to all the s1p and s2p files.
 *============================================================================*/
    void Clear();



/*============================================================================*
   Used by the Load function to get the next token.
 *============================================================================*/
    static void GetToken
    (
        CSChar*      token,               // [out]
        CSTokenizer& tokenizer,           // [in]
        CSBoolean    preserveCase = false // [in]
    );



//   I n s t a n c e   V a r i a b l e s

    // I would suspect that we need 
    CSS1P* m_pLoad[8];
    CSS1P* m_pOpen[8];
    CSS1P* m_pShort[8];
    CSS2P* m_pThru[8][8];

}; // end class CharacterizedStandards

#endif // ifndef CharacterizedStandards_H

