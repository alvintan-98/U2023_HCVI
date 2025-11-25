
# ifndef KnownStandard_H
# define KnownStandard_H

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
 | Purpose: A KnownStandard is a set of measured values (measured at the
 |          factory) over a PortPair at a particular frequency. Each
 |          KnownStandard is associated with a particular calibration board.
 |          Each calibration board will be shipped with a set of
 |          KnownStandards. These will be over all valid PortPairs and will
 |          be at enough frequencies in order to interpolate between
 |          frequencies when the customer calibrates.
 |
 | Description: This class inherits from TwoPortSParameters. It does not
 |              provide any additional functionality. It merely wrappers the
 |              functionality of its superclass.
 |
 *============================================================================*/

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "CalibrationKit.h"
#include "CharacterizedStandards.h"
#include "TwoPortSParameters.h"
#include "RFTools/CSStatus.h"
#include "RFTools/CSTokenizer.h"

#include <stdio.h>

INTERNAL_USE_FILE

class RFAPI_LINKSPEC KnownStandard : public TwoPortSParameters
{

public:


/*============================================================================*
    Constructor. Given a PortPair and a [center] frequency, create a
    KnownStandard with all the S-Parameter terms zero. This should be used
    when you intend to either Interpolate or Load.
 *============================================================================*/
    KnownStandard
    (
        const PortPair& ports,    // [in]
              CSFloat64 frequency // [in]
    ) ;


/*============================================================================*
    Constructor. Given a PortPair and a [center] frequency, create a
    KnownStandard with all the S-Parameter terms zero. This should be used
    when you intend to either Interpolate or Load.
 *============================================================================*/
    KnownStandard
    (
        const PortPair&    ports,    // [in]
        const CSFrequency& frequency // [in]
    ) ;


/*============================================================================*
    Constructor. Given a pair of ports, a frequency, and a calibration kit,
    this will compute all known standards.
 *============================================================================*/
    KnownStandard
    (
        const PortPair&       ports,     // [in]
              CSFloat64       frequency, // [in]
        const CalibrationKit& calKit     // [in]
    ) ;


/*============================================================================*
    Constructor. Given a pair of ports, a frequency, and a calibration kit,
    this will compute all known standards.
 *============================================================================*/
    KnownStandard
    (
        const PortPair&       ports,     // [in]
              CSFloat64       frequency, // [in]
        const CalibrationKit& calKit,    // [in]
        const CSComplex32&    thruS11,   // [in]
        const CSComplex32&    thruS12,   // [in]
        const CSComplex32&    thruS21,   // [in]
        const CSComplex32&    thruS22    // [in]
    ) ;


/*============================================================================*
    Constructor. Given a pair of ports, a frequency, and a characterized
    calibration standards, this will compute all known standards.
 *============================================================================*/
    KnownStandard
    (
        const PortPair&               ports,     // [in]
              CSFloat64               frequency, // [in]
        const CharacterizedStandards* standards  // [in]
    );


/*============================================================================*
    Constructor. Given a file name, this will open the file, load the values
    from the file, and close the file. In the event of an error, status will
    be set.
 *============================================================================*/
    KnownStandard
    (
        const CSChar*   fileName, // [in]
              CSStatus& status    // [out]
    ) ;


/*============================================================================*
    Constructor. Given a tokenizer, this will load the values from the
    tokenizer. In the event of an error, status will be set.
 *============================================================================*/
    KnownStandard
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;


/*============================================================================*
    Constructor. This allows you to specify all the values of the
    KnownStandard.
 *============================================================================*/
    KnownStandard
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
    Constructor. This allows you to specify all the values of the
    KnownStandard.
 *============================================================================*/
    KnownStandard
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
    KnownStandard
    (
        const KnownStandard& knownStandard // [in]
    ) ;


/*============================================================================*
    Constructor. Copy constructor.
 *============================================================================*/
    KnownStandard
    (
        const KnownStandard* knownStandard // [in]
    ) ;


//   D e s t r u c t o r

/*============================================================================*
    Destructor.
 *============================================================================*/
    ~KnownStandard
    (
    ) ;


//   P u b l i c   F u n c t i o n s

/*============================================================================*
    Saves the KnownStandard to the specified file name. The file will be
    opened, written, and closed.
 *============================================================================*/
    void Save
    (
        CSChar* fileName // [in]
    ) const ;


/*============================================================================*
    Save the KnownStandard to the specified file. The file must be open for
    "w"rite. All lines will be indented the specified amount. The file will
    be left open.
 *============================================================================*/
    void Save
    (
        FILE*    fp,        // [in]
        CSUInt32 indent = 0 // [in]
    ) const ;


protected:

/*============================================================================*
    Load the KnownStandard data from the specified tokenizer. If an error
    occurs, status will be set.
 *============================================================================*/
    void Load
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;
} ;

# endif // KnownStandard_H

