
#ifndef MeasuredValue_H
#define MeasuredValue_H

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
 | Purpose: This represents a calibration measurement made by the customer.
 |          It is done over a particular PortPair, at a particular [center]
 |          frequency, and at a particular frequency offset. This class
 |          inherits from TwoPortSParameters, so it has all the S-Parameter
 |          measurements of its superclass.
 |
 | Description: This is the second half of calibration. The first half are
 |              the KnownStandards that are measured at the factory and
 |              shipped with the cal board. The second half are these
 |              MeasuredValues. The customer periodically cslibrates by
 |              measuring these MeasuredValues on the cal board.
 |
 |              Given a MeasuredValue and its corresponding KnownStandard,
 |              we can compute ErrorTerms which are used to correct
 |              S-Parameters.
 |
 |              This class adds ErrorTerms and a frequency offset from its
 |              its superclass (TwoPortSParameters).
 |
 | Usage: The biggest use of this is to create ErrorTerms. That's what we're
 |        really interested in. That's what the final goal is. ErrorTerms are
 |        created in one of two ways.
 |
 |        First, you can specify all the S-Parameter terms from the super-
 |        class. You can do this in the constructor by either specifying the
 |        values directly or by giving a file name or tokenizer to load the
 |        values from. When the S-Parameter values are specified this way,
 |        the ErrorTerms are automatically calculated.
 |
 |        The second way to create ErrorTerms is by interpolation. Given two
 |        MeasuredValues, we can create a third MeasuredValue between the
 |        first two (between = same PortPair, same center frequency,
 |        frequency offset between the first two frequency offsets) and
 |        interpolate. Interpolation does not generate new S-Parameter terms
 |        (from the superclass), but interpolates between the first two error
 |        terms.
 |
 *============================================================================*/

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "ErrorTerms.h"
#include "TwoPortSParameters.h"
#include "RFTools/CSStatus.h"
#include "RFTools/CSTokenizer.h"

#include <stdio.h>

INTERNAL_USE_FILE

class RFAPI_LINKSPEC MeasuredValue : public TwoPortSParameters
{

public:


/*============================================================================*
    Constructor. Create a MeasuredValue given its PortPair, center frequency,
    and frequency offset. None of the TwoPortSParameter values are set. This
    is a way to create a place-holder that will be filled in with values
    later; either by Load or by Interpolate.
 *============================================================================*/
    MeasuredValue
    (
        const PortPair& ports                    , // [in]
              CSFloat64 centerFrequency          , // [in]
              CSFloat64 frequencyOffset          , // [in]
              CSFloat32 maxExpectedFwdB1Power_dBm, // [in]
              CSFloat32 maxExpectedFwdB2Power_dBm, // [in]
              CSFloat32 maxExpectedRevB1Power_dBm, // [in]
              CSFloat32 maxExpectedRevB2Power_dBm  // [in]
    ) ;


/*============================================================================*
    Constructor. Create a MeasuredValue given its PortPair, center frequency,
    and frequency offset. None of the TwoPortSParameter values are set. This
    is a way to create a place-holder that will be filled in with values
    later; either by Load or by Interpolate.
 *============================================================================*/
    MeasuredValue
    (
        const PortPair&    ports                    , // [in]
        const CSFrequency& centerFrequency          , // [in]
        const CSFrequency& frequencyOffset          , // [in]
              CSFloat32    maxExpectedFwdB1Power_dBm, // [in]
              CSFloat32    maxExpectedFwdB2Power_dBm, // [in]
              CSFloat32    maxExpectedRevB1Power_dBm, // [in]
              CSFloat32    maxExpectedRevB2Power_dBm  // [in]
    ) ;


/*============================================================================*
    Constructor. Opens the specified file, reads the S-Parameter terms, and
    closes the file. If any errors occur status will be set. This will also
    generate error terms automatically.

    Note: ErrorTerms will NOT be generated if no corresponding KnownStandard
          exists. This will automatically find the KnownStandard if it exists
          in the KnownStandardList.
 *============================================================================*/
    MeasuredValue
    (
        CSChar*   fileName, // [in]
        CSStatus& status    // [out]
    ) ;


/*============================================================================*
    Constructor. Reads S-Parameter terms from the specified tokenizer. If any
    errors occur status will be set. This will also generate error terms
    automatically.

    Note: ErrorTerms will NOT be generated if no corresponding KnownStandard
          exists. This will automatically find the KnownStandard if it exists
          in the KnownStandardList.
 *============================================================================*/
    MeasuredValue
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;


/*============================================================================*
    Constructor. Specify the PortPair, center frequency, frequency offset,
    and all the S-Parameter values for the Measured values. This will
    generate error terms.

    Note: ErrorTerms will NOT be generated if no corresponding KnownStandard
          exists. This will automatically find the KnownStandard if it exists
          in the KnownStandardList.
 *============================================================================*/
    MeasuredValue
    (
        const PortPair&    ports                    , // [in]
              CSFloat64    centerFrequency          , // [in]
              CSFloat64    frequencyOffset          , // [in]
              CSFloat32    maxExpectedFwdB1Power_dBm, // [in]
              CSFloat32    maxExpectedFwdB2Power_dBm, // [in]
              CSFloat32    maxExpectedRevB1Power_dBm, // [in]
              CSFloat32    maxExpectedRevB2Power_dBm, // [in]
        const CSComplex32& isolation12              , // [in]
        const CSComplex32& isolation21              , // [in]
        const CSComplex32& load11                   , // [in]
        const CSComplex32& load22                   , // [in]
        const CSComplex32& open11                   , // [in]
        const CSComplex32& open22                   , // [in]
        const CSComplex32& short11                  , // [in]
        const CSComplex32& short22                  , // [in]
        const CSComplex32& thru11                   , // [in]
        const CSComplex32& thru12                   , // [in]
        const CSComplex32& thru21                   , // [in]
        const CSComplex32& thru22                   , // [in]
              CSStatus&    status                     // [out]
    ) ;


/*============================================================================*
    Constructor. Specify the PortPair, center frequency, frequency offset,
    and all the S-Parameter values for the Measured values. This will
    generate error terms.

    Note: ErrorTerms will NOT be generated if no corresponding KnownStandard
          exists. This will automatically find the KnownStandard if it exists
          in the KnownStandardList.
 *============================================================================*/
    MeasuredValue
    (
        const PortPair&    ports                    , // [in]
        const CSFrequency& centerFrequency          , // [in]
        const CSFrequency& frequencyOffset          , // [in]
              CSFloat32    maxExpectedFwdB1Power_dBm, // [in]
              CSFloat32    maxExpectedFwdB2Power_dBm, // [in]
              CSFloat32    maxExpectedRevB1Power_dBm, // [in]
              CSFloat32    maxExpectedRevB2Power_dBm, // [in]
        const CSComplex32& isolation12              , // [in]
        const CSComplex32& isolation21              , // [in]
        const CSComplex32& load11                   , // [in]
        const CSComplex32& load22                   , // [in]
        const CSComplex32& open11                   , // [in]
        const CSComplex32& open22                   , // [in]
        const CSComplex32& short11                  , // [in]
        const CSComplex32& short22                  , // [in]
        const CSComplex32& thru11                   , // [in]
        const CSComplex32& thru12                   , // [in]
        const CSComplex32& thru21                   , // [in]
        const CSComplex32& thru22                   , // [in]
              CSStatus&    status                     // [out]
    ) ;


/*============================================================================*
    Constructor. Copy constructor.
 *============================================================================*/
    MeasuredValue
    (
        const MeasuredValue& mv // [in]
    ) ;


/*============================================================================*
    Constructor. Copy constructor.
 *============================================================================*/
    MeasuredValue
    (
        const MeasuredValue* mv // [in]
    ) ;


//   D e s t r u c t o r

/*============================================================================*
    Destructor.
 *============================================================================*/
    ~MeasuredValue
    (
    ) ;


//   O p e r a t o r s

/*============================================================================*
    Assignment operator.
 *============================================================================*/
    void operator=
    (
        const MeasuredValue& rhs // [in]
    ) ;


/*============================================================================*
    Assignment operator.
 *============================================================================*/
    void operator=
    (
        const MeasuredValue* rhs // [in]
    ) ;


/*============================================================================*
    Equality operator.
 *============================================================================*/
    CSBoolean operator==
    (
        const MeasuredValue& rhs // [in]
    ) const ;


/*============================================================================*
    Equality operator.
 *============================================================================*/
    CSBoolean operator==
    (
        const MeasuredValue* const rhs // [in]
    ) const ;


/*============================================================================*
    Not equal to operator.
 *============================================================================*/
    CSBoolean operator!=
    (
        const MeasuredValue& rhs // [in]
    ) const ;


/*============================================================================*
    Not equal to operator.
 *============================================================================*/
    CSBoolean operator!=
    (
        const MeasuredValue* const rhs // [in]
    ) const ;


/*============================================================================*
    Less than operator.
 *============================================================================*/
    CSBoolean operator<
    (
        const MeasuredValue& rhs // [in]
    ) const ;


/*============================================================================*
    Less than operator.
 *============================================================================*/
    CSBoolean operator<
    (
        const MeasuredValue* const rhs // [in]
    ) const ;


/*============================================================================*
    Less than or equal to operator.
 *============================================================================*/
    CSBoolean operator<=
    (
        const MeasuredValue& rhs // [in]
    ) const ;


/*============================================================================*
    Less than or equal to operator.
 *============================================================================*/
    CSBoolean operator<=
    (
        const MeasuredValue* const rhs // [in]
    ) const ;


/*============================================================================*
    Greater than operator.
 *============================================================================*/
    CSBoolean operator>
    (
        const MeasuredValue& rhs // [in]
    ) const ;


/*============================================================================*
    Greater than operator.
 *============================================================================*/
    CSBoolean operator>
    (
        const MeasuredValue* const rhs // [in]
    ) const ;


/*============================================================================*
    Greater than or equal to operator.
 *============================================================================*/
    CSBoolean operator>=
    (
        const MeasuredValue& rhs // [in]
    ) const ;


/*============================================================================*
    Greater than or equal to operator.
 *============================================================================*/
    CSBoolean operator>=
    (
        const MeasuredValue* const rhs // [in]
    ) const ;


//   P u b l i c   F u n c t i o n s

/*============================================================================*
    Returns the error terms associated with this MeasuredValue.

    Note: You should call IsValid( ) on the ErrorTerms to make sure they are
          valid.
 *============================================================================*/
    const ErrorTerms& GetErrorTerms
    (
    ) const ;


/*============================================================================*
    Returns the frequency offset of this MeasuredValue.
 *============================================================================*/
    const CSFrequency& GetFrequencyOffset
    (
    ) const ;


/*============================================================================*
    Returns the attenuation on the B1 port in the forward direction.
 *============================================================================*/
    CSUInt32 GetFwdB1Attenuation_dB
    (
    ) const ;


/*============================================================================*
    Returns the attenuation on the B2 port in the forward direction.
 *============================================================================*/
    CSUInt32 GetFwdB2Attenuation_dB
    (
    ) const ;


/*============================================================================*
    Returns the maximum expected reflected power in the forward direction.
 *============================================================================*/
    CSFloat32 GetMaxExpectedFwdB1Power_dBm
    (
    ) const ;


/*============================================================================*
    Returns the maximum expected transmitted power in the forward direction.
 *============================================================================*/
    CSFloat32 GetMaxExpectedFwdB2Power_dBm
    (
    ) const ;


/*============================================================================*
    Returns the maximum expected reflected power in the reverse direction.
 *============================================================================*/
    CSFloat32 GetMaxExpectedRevB1Power_dBm
    (
    ) const ;


/*============================================================================*
    Returns the maximum expected transmitted power in the reverse direction.
 *============================================================================*/
    CSFloat32 GetMaxExpectedRevB2Power_dBm
    (
    ) const ;


/*============================================================================*
    Returns the attenuation on the B1 port in the reverse direction.
 *============================================================================*/
    CSUInt32 GetRevB1Attenuation_dB
    (
    ) const ;


/*============================================================================*
    Returns the attenuation on the B2 port in the reverse direction.
 *============================================================================*/
    CSUInt32 GetRevB2Attenuation_dB
    (
    ) const ;


/*============================================================================*
    Given two MeasuredValues, this will interpolate between them and assign
    the interpolated error terms to this ErrorTerms. The current
    MeasuredValue must be between the two MeasuredValues. "Between" is
    defined as the same PortPair, the same center frequency, and the
    frequency offset is between the to frequency offsets passed in. If an
    error occurs, status will be set.
 *============================================================================*/
    void Interpolate
    (
        const MeasuredValue& mv1,   // [in]
        const MeasuredValue& mv2,   // [in]
              CSStatus&      status // [out]
    ) ;


/*============================================================================*
    Save this object to the specified file. The file is opened, written, and
    then closed.
 *============================================================================*/
    void Save
    (
        CSChar* fileName // [in]
    ) const ;


/*============================================================================*
    Save this object to the specified file. The file must have been opened
    for "w"rite. The file is written, but not closed.
 *============================================================================*/
    void Save
    (
        FILE*    fp,        // [in]
        CSUInt32 indent = 0 // [in]
    ) const ;


/*============================================================================*
    A function to compute the error terms. This takes the S-Parameter
    values of the current object, finds a matching KnownStandard object, and
    calls Set on the ErrorTerms with these two. The ErrorTerms object does
    all the math. This object just needs to find the proper KnownStandard
    object.
 *============================================================================*/
    void SetErrorTerms
    (
        CSStatus& status // [out]
    ) ;


protected:

/*============================================================================*
    Loads this object from the specified tokenizer. If an error occurs,
    status will be set.
 *============================================================================*/
    void Load
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;


private:

//   I n s t a n c e   V a r i a b l e s

    ErrorTerms  m_errorTerms                ;
    CSFrequency m_frequencyOffset           ;
    CSUInt32    m_fwdB1Attenuation_dB       ;
    CSUInt32    m_fwdB2Attenuation_dB       ;
    CSFloat32   m_maxExpectedFwdB1Power_dBm ;
    CSFloat32   m_maxExpectedFwdB2Power_dBm ;
    CSFloat32   m_maxExpectedRevB1Power_dBm ;
    CSFloat32   m_maxExpectedRevB2Power_dBm ;
    CSUInt32    m_revB1Attenuation_dB       ;
    CSUInt32    m_revB2Attenuation_dB       ;
} ;

#endif // MeasuredValue_H

