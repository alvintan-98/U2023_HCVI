
# ifndef PortPair_H
# define PortPair_H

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
 | Purpose: This contains a pair of ports. When calibrating and correcting,
 |          we do so on a pair of ports. This stores the port pairs.
 |
 |          The main purpose of this class is to be able to distinguish
 |          between different port pairs. That is, given two PortPair
 |          instances, are they equal or unequal or which one is greater.
 |
 | Description: It is expected that the two ports (CSUInt32) that make up
 |              the PortPair will be different values. Furthermore, one will
 |              be even and one will be odd. This has to do with hardware
 |              constraints.
 |
 *============================================================================*/

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "Port.h"
#include "RFTools/CSStatus.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

class RFAPI_LINKSPEC PortPair
{

public:


/*============================================================================*
    Default constructor.
 *============================================================================*/
    PortPair
    (
    ) ;


/*============================================================================*
    Constructor.
 *============================================================================*/
    PortPair
    (
        Port      forwardPort, // [in]
        Port      reversePort, // [in]
        CSStatus& status       // [out]
    ) ;


/*============================================================================*
    Constructor.
 *============================================================================*/
    PortPair
    (
        CSChar*   fileName, // [in]
        CSStatus& status    // [out]
    ) ;


/*============================================================================*
    Constructor.
 *============================================================================*/
    PortPair
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;
    

/*============================================================================*
    Copy constructor.
 *============================================================================*/
    PortPair
    (
        const PortPair& ports // [in]
    ) ;


/*============================================================================*
    Copy constructor.
 *============================================================================*/
    PortPair
    (
        const PortPair* ports // [in]
    ) ;


//   D e s t r u c t o r

/*============================================================================*
    Destructor.
 *============================================================================*/
    ~PortPair
    (
    ) ;


//   O p e r a t o r s

/*============================================================================*
    Assignment operator. Given a PortPair, copy all attributes into *this.
 *============================================================================*/
    void operator=
    (
        const PortPair& rhs // [in]
    ) ;


/*============================================================================*
    Assignment operator. Given a pointer to a PortPair, copy all attributes
    into *this.
 *============================================================================*/
    void operator=
    (
        const PortPair* rhs // [in]
    ) ;


/*============================================================================*
    Equality operator.
 *============================================================================*/
    CSBoolean operator==
    (
        const PortPair& rhs // [in]
    ) const ;


/*============================================================================*
    Equality operator.
 *============================================================================*/
    CSBoolean operator==
    (
        const PortPair* rhs // [in]
    ) const ;


/*============================================================================*
    Inequality operator.
 *============================================================================*/
    CSBoolean operator!=
    (
        const PortPair& rhs // [in]
    ) const ;


/*============================================================================*
    Inequality operator.
 *============================================================================*/
    CSBoolean operator!=
    (
        const PortPair* rhs // [in]
    ) const ;


/*============================================================================*
    Less than operator.
 *============================================================================*/
    CSBoolean operator<
    (
        const PortPair& rhs // [in]
    ) const ;


/*============================================================================*
    Less than operator.
 *============================================================================*/
    CSBoolean operator<
    (
        const PortPair* rhs // [in]
    ) const ;


/*============================================================================*
    Less than or equal to operator.
 *============================================================================*/
    CSBoolean operator<=
    (
        const PortPair& rhs // [in]
    ) const ;


/*============================================================================*
    Less than or equal to operator.
 *============================================================================*/
    CSBoolean operator<=
    (
        const PortPair* rhs // [in]
    ) const ;


/*============================================================================*
    Greater than operator.
 *============================================================================*/
    CSBoolean operator>
    (
        const PortPair& rhs // [in]
    ) const ;


/*============================================================================*
    Greater than operator.
 *============================================================================*/
    CSBoolean operator>
    (
        const PortPair* rhs // [in]
    ) const ;


/*============================================================================*
    Greater than or equal to operator.
 *============================================================================*/
    CSBoolean operator>=
    (
        const PortPair& rhs // [in]
    ) const ;


/*============================================================================*
    Greater than or equal to operator.
 *============================================================================*/
    CSBoolean operator>=
    (
        const PortPair* rhs // [in]
    ) const ;


//   P u b l i c   F u n c t i o n s

/*============================================================================*
    Returns port 1 (the smaller of the two ports).
 *============================================================================*/
    const Port& GetForwardPort
    (
    ) const ;


/*============================================================================*
    Returns port 2 (the larger of the two ports).
 *============================================================================*/
    const Port& GetReversePort
    (
    ) const ;


/*============================================================================*
    Returns whether or not this port pair is valid.
 *============================================================================*/
    CSBoolean IsValid
    (
    ) const ;


/*============================================================================*
    Given a file name, open the file, validate and load the values for port1
    and port2, and close the file. If an error occurs, such as the two ports
    are both even, the status will be set.
 *============================================================================*/
    void Load
    (
        const CSChar*   fileName, // [in]
              CSStatus& status    // [out]
    ) ;


/*============================================================================*
    Given a tokenizer, validate and load the values for port1 and port2. If
    an error occurs, such as the two ports are both even, the status will be
    set.
 *============================================================================*/
    void Load
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;


/*============================================================================*
   Save the current PortPair to the specified file. This will open the file,
   write to it, and close the file.
 *============================================================================*/
    void Save
    (
        const CSChar* fileName // [in]
    ) const ;


/*============================================================================*
    Save the current PortPair to the specified file. All lines are to be
    indented by the specified amount. This will write to the file and leave
    it open.
 *============================================================================*/
    void Save
    (
        FILE*    fp,        // [in] File to save to - must be open for "w"rite.
        CSUInt32 indent = 0 // [in] The amount to inden the file.
    ) const ;


/*============================================================================*
    Specify the ports 1 and 2. These should be different and one should be
    even while the other should be odd. The two ports will be ordered
    ( smaller, larger ). If there is an error, such as both ports are even,
    the status will be set.
 *============================================================================*/
    void Set
    (
        Port      ForwardPort, // [in]
        Port      ReversePort, // [in]
        CSStatus& status       // [out]
    ) ;


private:

//   P r i v a t e   F u n c t i o n s

/*============================================================================*
    If one port is even and the other is odd, status will be clear. Otherwise
    status will be set.
 *============================================================================*/
    void CheckPorts
    (
        CSStatus& status // [out]
    ) ;


/*============================================================================*
    Used by the Load function to get the next token.
 *============================================================================*/
    static void GetToken
    (
        CSChar*      token,    // [out]
        CSTokenizer& tokenizer // [in]
    ) ;


//   I n s t a n c e   V a r i a b l e s

    Port      m_forwardPort ;
    Port      m_reversePort ;
    CSBoolean m_validFlag   ;
} ;

# endif // PortPair_H

