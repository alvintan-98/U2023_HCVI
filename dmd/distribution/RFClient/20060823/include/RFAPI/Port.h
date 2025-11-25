
#ifndef Port_H
#define Port_H

/*============================================================================*
 |                                                                            |
 | Copyright (C) 2001, Credence Systems Corporation                           |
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
 | Purpose: Describes a port that is to be MVNA cal'd. Basically contains the
 |          gender ('M'ale or 'F'emale) and the port number.
 |
 *============================================================================*/

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSStatus.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>


#define FEMALE_PORT 'F'
#define MALE_PORT   'M'

INTERNAL_USE_FILE

class RFAPI_LINKSPEC Port
{

public:

//   C o n s t r u c t o r s

/*============================================================================*
    Default constructor.
 *============================================================================*/
    Port
    (
    ) ;


/*============================================================================*
    Constructor. Specify the port number (0-based internally. 1-based in
    file.) and gender ('F' = female, 'M' = male, 'X' = don't care).
 *============================================================================*/
    Port
    (
        CSUInt32 number,      // [in] Port number. 0-based internally. 1-based in file.
        CSChar   gender = 'X' // [in] 'F' = female, 'M' = male, 'X' = don't care
    ) ;


/*============================================================================*
    Constructor. Specify the name of a file that contains a Port
    specification. The file will be opened, read, and closed. If there is an
    error the status will be set.
 *============================================================================*/
    Port
    (
        const CSChar*   fileName, // [in]
              CSStatus& status    // [out]
    ) ;


/*============================================================================*
    Constructor. Specify a tokenizer that contains a Port specification. The
    tokenizer will be read, but not closed. If there is an error the status
    will be set.
 *============================================================================*/
    Port
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;
    

/*============================================================================*
    Copy constructor.
 *============================================================================*/
    Port
    (
        const Port& port // [in]
    ) ;


/*============================================================================*
    Copy constructor.
 *============================================================================*/
    Port
    (
        const Port* port // [in]
    ) ;


//   D e s t r u c t o r

/*============================================================================*
    Destructor.
 *============================================================================*/
    ~Port
    (
    ) ;


//   O p e r a t o r s

/*============================================================================*
    Assignment operator. Given a Port, copy all attributes into *this.
 *============================================================================*/
    void operator=
    (
        const Port& rhs // [in]
    ) ;


/*============================================================================*
    Assignment operator. Given a pointer to a Port, copy all attributes
    into *this.
 *============================================================================*/
    void operator=
    (
        const Port* rhs // [in]
    ) ;


/*============================================================================*
    Equality operator.
 *============================================================================*/
    CSBoolean operator==
    (
        const Port& rhs // [in]
    ) const ;


/*============================================================================*
    Equality operator.
 *============================================================================*/
    CSBoolean operator==
    (
        const Port* rhs // [in]
    ) const ;


/*============================================================================*
    Inequality operator.
 *============================================================================*/
    CSBoolean operator!=
    (
        const Port& rhs // [in]
    ) const ;


/*============================================================================*
    Inequality operator.
 *============================================================================*/
    CSBoolean operator!=
    (
        const Port* rhs // [in]
    ) const ;


/*============================================================================*
    Less than operator.
 *============================================================================*/
    CSBoolean operator<
    (
        const Port& rhs // [in]
    ) const ;


/*============================================================================*
    Less than operator.
 *============================================================================*/
    CSBoolean operator<
    (
        const Port* rhs // [in]
    ) const ;


/*============================================================================*
    Less than or equal to operator.
 *============================================================================*/
    CSBoolean operator<=
    (
        const Port& rhs // [in]
    ) const ;


/*============================================================================*
    Less than or equal to operator.
 *============================================================================*/
    CSBoolean operator<=
    (
        const Port* rhs // [in]
    ) const ;


/*============================================================================*
    Greater than operator.
 *============================================================================*/
    CSBoolean operator>
    (
        const Port& rhs // [in]
    ) const ;


/*============================================================================*
    Greater than operator.
 *============================================================================*/
    CSBoolean operator>
    (
        const Port* rhs // [in]
    ) const ;


/*============================================================================*
    Greater than or equal to operator.
 *============================================================================*/
    CSBoolean operator>=
    (
        const Port& rhs // [in]
    ) const ;


/*============================================================================*
    Greater than or equal to operator.
 *============================================================================*/
    CSBoolean operator>=
    (
        const Port* rhs // [in]
    ) const ;


//   P u b l i c   F u n c t i o n s

/*============================================================================*
    Returns the gender of the port. 'F' is female. 'M' is male. 'X' is don't
    care.
 *============================================================================*/
    CSChar GetGender
    (
    ) const ;


/*============================================================================*
    Returns the number of the port. 0-based internally. 1-based in file.
 *============================================================================*/
    CSUInt32 GetNumber
    (
    ) const ;


/*============================================================================*
    Given a file name, load the port. If an error occurs the status will be
    set.
 *============================================================================*/
    void Load
    (
        const CSChar*   fileName, // [in]
              CSStatus& status    // [out]
    ) ;


/*============================================================================*
    Given a tokenizer, load the port. If an error occurs the status will be
    set.
 *============================================================================*/
    void Load
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;


/*============================================================================*
   Save the current Port to the specified file. This will open the file,
   write to it, and close the file.
 *============================================================================*/
    void Save
    (
        const CSChar* fileName // [in]
    ) const ;


/*============================================================================*
    Save the current Port to the specified file. All lines are to be indented
    by the specified amount. This will write to the file and leave it open.
 *============================================================================*/
    void Save
    (
        FILE*    fp,        // [in] File to save to - must be open for "w"rite.
        CSUInt32 indent = 0 // [in] The amount to inden the file.
    ) const ;


/*============================================================================*
    Specify port number (0-based internally. 1-based in file.) and the gender
    ('F' = female, 'M' = male, 'X' = don't care).
 *============================================================================*/
    void Set
    (
        CSUInt32 number,
        CSChar   gender = 'X'
    ) ;


private:

//   P r i v a t e   F u n c t i o n s

/*============================================================================*
    Used by the Load function to get the next token.
 *============================================================================*/
    static void GetToken
    (
        CSChar*      token,    // [out]
        CSTokenizer& tokenizer // [in]
    ) ;


/*============================================================================*
    Changes 'f' to 'F', 'm' to 'M', and anything else to 'X' (don't care).
 *============================================================================*/
    void NormalizeGender
    (
    ) ;


//   I n s t a n c e   V a r i a b l e s

    CSChar    m_gender ; // 'F' = female. 'M' = male. 'X' = don't care.
    CSUInt32  m_number ; // 0-based internally. 1-based in file.
} ;

# endif // Port_H

