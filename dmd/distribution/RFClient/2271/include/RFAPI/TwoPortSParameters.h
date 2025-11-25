
#ifndef TwoPortSParameters_H
#define TwoPortSParameters_H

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
 | Purpose: This is basically a superclass (base class) for KnownStandard and
 |          MeasuredValue. Both of these subclasses have S-Parameter terms
 |          (Isolation, Load, Open, Short, Thru), a center frequency, and a
 |          PortPair. So, all the commonality is stored in this superclass.
 |
 | Description: TwoPortSParameters have three primary types of functions.
 |              First is the comparison operators (==, !=, <, >=, etc.).
 |              TwoPortSParameters will be organized into ordered lists. The
 |              comparison operators are used to order the list. The ordering
 |              is done first by PortPair and second by center frequency.
 |
 |              The second type of function is to store and retrieve all the
 |              S-Parameter terms.
 |
 |              The third type of function is to interpolate between two
 |              different TwoPortSParameters. This is a straight-line
 |              interpolation of complex numbers (the reals are interpolated,
 |              and the imaginaries are interpolated).
 |
 *============================================================================*/

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "PortPair.h"
#include "RFTools/CSComplex.h"
#include "RFTools/CSFrequency.h"
#include "RFTools/CSStatus.h"
#include "RFTools/CSTokenizer.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

class RFAPI_LINKSPEC TwoPortSParameters
{

public:


/*============================================================================*
    Constructor. Given a port pair and a frequency, this will leave all the
    S-Parameter values as zero.
 *============================================================================*/
    TwoPortSParameters
    (
        const PortPair& ports,    // [in]
              CSFloat64 frequency // [in]
    ) ;


/*============================================================================*
    Constructor. Given a port pair and a frequency, this will leave all the
    S-Parameter values as zero.
 *============================================================================*/
    TwoPortSParameters
    (
        const PortPair&    ports,    // [in]
        const CSFrequency& frequency // [in]
    ) ;


/*============================================================================*
    Constructor. Given a file name, this function will open the file, load
    the values, and close the file.
 *============================================================================*/
    TwoPortSParameters
    (
        CSChar*   fileName, // [in]
        CSStatus& status    // [out]
    ) ;


/*============================================================================*
    Constructor. Given a tokenizer, this function will load the values from
    the tokenizer. The tokenizer will not be closed.
 *============================================================================*/
    TwoPortSParameters
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;


/*============================================================================*
    Constructor. Specify all the values for ports, frequency, and
    S-Parameters.
 *============================================================================*/
    TwoPortSParameters
    (
        const PortPair&    ports,       // [in]
              CSFloat64    frequency,   // [in]
        const CSComplex32& isolation12, // [in]
        const CSComplex32& isolation21, // [in]
        const CSComplex32& load11,      // [in]
        const CSComplex32& load22,      // [in]
        const CSComplex32& open11,      // [in]
        const CSComplex32& open22,      // [in]
        const CSComplex32& short11,     // [in]
        const CSComplex32& short22,     // [in]
        const CSComplex32& thru11,      // [in]
        const CSComplex32& thru12,      // [in]
        const CSComplex32& thru21,      // [in]
        const CSComplex32& thru22       // [in]
    ) ;


/*============================================================================*
    Constructor. Specify all the values for ports, frequency, and
    S-Parameters.
 *============================================================================*/
    TwoPortSParameters
    (
        const PortPair&    ports,       // [in]
        const CSFrequency& frequency,   // [in]
        const CSComplex32& isolation12, // [in]
        const CSComplex32& isolation21, // [in]
        const CSComplex32& load11,      // [in]
        const CSComplex32& load22,      // [in]
        const CSComplex32& open11,      // [in]
        const CSComplex32& open22,      // [in]
        const CSComplex32& short11,     // [in]
        const CSComplex32& short22,     // [in]
        const CSComplex32& thru11,      // [in]
        const CSComplex32& thru12,      // [in]
        const CSComplex32& thru21,      // [in]
        const CSComplex32& thru22       // [in]
    ) ;


/*============================================================================*
    Constructor. Copy constructor.
 *============================================================================*/
    TwoPortSParameters
    (
        const TwoPortSParameters& tpsp // [in]
    ) ;


/*============================================================================*
    Constructor. Copy constructor.
 *============================================================================*/
    TwoPortSParameters
    (
        const TwoPortSParameters* tpsp // [in]
    ) ;


protected:

/*============================================================================*
    Constructor. Only subclasses are allowed to construct a TwoPortSParameter
    with no values. This is done when the subclass intends to call Load in
    order to fill in the values.
 *============================================================================*/
    TwoPortSParameters
    (
    ) ;


public:

//   D e s t r u c t o r

/*============================================================================*
   Destructor.
 *============================================================================*/
    virtual ~TwoPortSParameters
    (
    ) ;


//   O p e r a t o r s

/*============================================================================*
    Assignment operator.
 *============================================================================*/
    virtual void operator=
    (
        const TwoPortSParameters& rhs // [in]
    ) ;


/*============================================================================*
    Assignment operator.
 *============================================================================*/
    virtual void operator=
    (
        const TwoPortSParameters* rhs // [in]
    ) ;


/*============================================================================*
    Equality operator.
 *============================================================================*/
    virtual CSBoolean operator==
    (
        const TwoPortSParameters& rhs // [in]
    ) const ;


/*============================================================================*
    Equality operator.
 *============================================================================*/
    virtual CSBoolean operator==
    (
        const TwoPortSParameters* const rhs // [in]
    ) const ;


/*============================================================================*
    Inequality operator.
 *============================================================================*/
    virtual CSBoolean operator!=
    (
        const TwoPortSParameters& rhs // [in]
    ) const ;


/*============================================================================*
    Inequality operator.
 *============================================================================*/
    virtual CSBoolean operator!=
    (
        const TwoPortSParameters* const rhs // [in]
    ) const ;


/*============================================================================*
    Less than operator.
 *============================================================================*/
    virtual CSBoolean operator<
    (
        const TwoPortSParameters& rhs // [in]
    ) const ;


/*============================================================================*
    Less than operator.
 *============================================================================*/
    virtual CSBoolean operator<
    (
        const TwoPortSParameters* const rhs // [in]
    ) const ;


/*============================================================================*
    Less than or equal to operator.
 *============================================================================*/
    virtual CSBoolean operator<=
    (
        const TwoPortSParameters& rhs // [in]
    ) const ;


/*============================================================================*
    Less than or equal to operator.
 *============================================================================*/
    virtual CSBoolean operator<=
    (
        const TwoPortSParameters* const rhs // [in]
    ) const ;


/*============================================================================*
    Greater than operator.
 *============================================================================*/
    virtual CSBoolean operator>
    (
        const TwoPortSParameters& rhs // [in]
    ) const ;


/*============================================================================*
    Greater than operator.
 *============================================================================*/
    virtual CSBoolean operator>
    (
        const TwoPortSParameters* const rhs // [in]
    ) const ;


/*============================================================================*
    Greater than or equal to operator.
 *============================================================================*/
    virtual CSBoolean operator>=
    (
        const TwoPortSParameters& rhs // [in]
    ) const ;


/*============================================================================*
    Greater than or equal to operator.
 *============================================================================*/
    virtual CSBoolean operator>=
    (
        const TwoPortSParameters* const rhs // [in]
    ) const ;


//   P u b l i c   F u n c t i o n s

/*============================================================================*
    Returns the [center] frequency of the TwoPortSParameters.
 *============================================================================*/
    const CSFrequency& GetFrequency
    (
    ) const ;


/*============================================================================*
    Returns the Isolation12 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetIsolation12
    (
    ) const ;


/*============================================================================*
    Returns the Isolation21 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetIsolation21
    (
    ) const ;


/*============================================================================*
    Returns the Load11 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetLoad11
    (
    ) const ;


/*============================================================================*
    Returns the Load22 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetLoad22
    (
    ) const ;


/*============================================================================*
    Returns the Open11 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetOpen11
    (
    ) const ;


/*============================================================================*
    Returns the Open22 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetOpen22
    (
    ) const ;


/*============================================================================*
    Returns the PortPairs of the TwoPortSParameters.
 *============================================================================*/
    const PortPair& GetPorts
    (
    ) const ;


/*============================================================================*
    Returns the Short11 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetShort11
    (
    ) const ;


/*============================================================================*
    Returns the Short22 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetShort22
    (
    ) const ;


/*============================================================================*
    Returns the Thru11 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetThru11
    (
    ) const ;


/*============================================================================*
    Returns the Thru12 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetThru12
    (
    ) const ;


/*============================================================================*
    Returns the Thru21 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetThru21
    (
    ) const ;


/*============================================================================*
    Returns the Thru22 term of the TwoPortSParameters.
 *============================================================================*/
    const CSComplex32& GetThru22
    (
    ) const ;


/*============================================================================*
    This sets the current TwoPortSParameters to be interpolated between the
    firstPoint and the secondPoint. First, all three must be of the same
    PortPair. That is, we cannot interpolate between different PortPairs.
    Also, the [center] frequency of the current TwoPortSParameters must be
    between the [center] frequencies of the firstPoint and the secondPoint.
    If errors occur, (like violating the preceeding rules) status will be
    set.
 *============================================================================*/
    void Interpolate
    (
        const TwoPortSParameters& firstPoint,  // [in]
        const TwoPortSParameters& secondPoint, // [in]
              CSStatus&           status       // [out]
    ) ;


/*============================================================================*
    Returns true or false telling if the S-Parameters for this object are
    valid. They are valid if they were either specified in the constructor or
    if they were loaded from a file. Otherwise they are not valid and are in
    fact all zero.
 *============================================================================*/
    CSBoolean IsValid
    (
    ) const ;


/*============================================================================*
    Saves the TwoPortSParameters to the specified file name.
 *============================================================================*/
    virtual void Save
    (
        CSChar* fileName // [in]
    ) const ;


/*============================================================================*
    Saves the TwoPortSParameters to the specified file. The file must be open
    for "w"rite. It also indents every line by the specified amount.
 *============================================================================*/
    virtual void Save
    (
        FILE*    fp,        // [in]
        CSUInt32 indent = 0 // [in]
    ) const ;

/*============================================================================*
    Sets the [center] frequency of the TwoPortSParameters.
 *============================================================================*/
    void SetFrequency
    (
        const CSFrequency& frequency_Hz       // [in]
    );


/*============================================================================*
    Sets the Isolation12 term of the TwoPortSParameters.
 *============================================================================*/
    void SetIsolation12
    (
        const CSComplex32& insolation12       // [in]
    );


/*============================================================================*
    Sets the Isolation21 term of the TwoPortSParameters.
 *============================================================================*/
    void SetIsolation21
    (
        const CSComplex32& insolation21       // [in]
    );


/*============================================================================*
    Sets the Load11 term of the TwoPortSParameters.
 *============================================================================*/
    void SetLoad11
    (
        const CSComplex32& load11             // [in]
    );


/*============================================================================*
    Sets the Load22 term of the TwoPortSParameters.
 *============================================================================*/
    void SetLoad22
    (
        const CSComplex32& load22             // [in]
    );


/*============================================================================*
    Sets the Open11 term of the TwoPortSParameters.
 *============================================================================*/
    void SetOpen11
    (
        const CSComplex32& open11             // [in]
    );


/*============================================================================*
    Sets the Open22 term of the TwoPortSParameters.
 *============================================================================*/
    void SetOpen22
    (
        const CSComplex32& open22             // [in]
    );


/*============================================================================*
    Sets the PortPairs of the TwoPortSParameters.
 *============================================================================*/
    void SetPorts
    (
        const PortPair& ports                 // [in]
    );


/*============================================================================*
    Sets the Short11 term of the TwoPortSParameters.
 *============================================================================*/
    void SetShort11
    (
        const CSComplex32& short11            // [in]
    );


/*============================================================================*
    Sets the Short22 term of the TwoPortSParameters.
 *============================================================================*/
    void SetShort22
    (
        const CSComplex32& short22            // [in]
    );


/*============================================================================*
    Sets the Thru11 term of the TwoPortSParameters.
 *============================================================================*/
    void SetThru11
    (
        const CSComplex32& thru11             // [in]
    );


/*============================================================================*
    Sets the Thru12 term of the TwoPortSParameters.
 *============================================================================*/
    void SetThru12
    (
        const CSComplex32& thru12             // [in]
    );


/*============================================================================*
    Sets the Thru21 term of the TwoPortSParameters.
 *============================================================================*/
    void SetThru21
    (
        const CSComplex32& thru21             // [in]
    );


/*============================================================================*
    Sets the Thru22 term of the TwoPortSParameters.
 *============================================================================*/
    void SetThru22
    (
        const CSComplex32& thru22             // [in]
    );



protected:

//   P r o t e c t e d   F u n c t i o n s

/*============================================================================*
    Used by Load to get tokens.
 *============================================================================*/
    static void GetToken
    (
        CSChar*      token,    // [out]
        CSTokenizer& tokenizer // [in]
    ) ;


/*============================================================================*
    Loads values from the specified tokenizer. If errors occur, status is
    set.
 *============================================================================*/
    virtual void Load
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status
    ) ;


/*============================================================================*
    Sets the valid flag
 *============================================================================*/
    virtual void SetValid
    (
        CSBoolean valid = true // [in]
    ) ;


protected:

//   I n s t a n c e   V a r i a b l e s

    CSFrequency m_centerFrequency ;
    CSComplex32 m_isolation12     ;
    CSComplex32 m_isolation21     ;
    CSComplex32 m_load11          ;
    CSComplex32 m_load22          ;
    CSComplex32 m_open11          ;
    CSComplex32 m_open22          ;
    PortPair    m_portPair        ;
    CSComplex32 m_short11         ;
    CSComplex32 m_short22         ;
    CSComplex32 m_thru11          ;
    CSComplex32 m_thru12          ;
    CSComplex32 m_thru21          ;
    CSComplex32 m_thru22          ;
    CSBoolean   m_validFlag       ;
} ;

#endif // TwoPortSParameters_H

