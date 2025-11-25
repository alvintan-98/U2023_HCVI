
#ifndef ErrorTerms_H
#define ErrorTerms_H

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
 | Purpose: This is what error correction is all about. An ErrorTerm is
 |          computed from a KnownStandard and a MeasuredValue (the math is in
 |          the Set function). Once the ErrorTerm is computed, it can be used
 |          to correct S-Parameters (the math is in Correct).
 |
 | Description: There are two ways to create ErrorTerms.
 |
 |              First, you can provide a KnownStandard and a MeasuredValue.
 |
 |              If you don't have a KnownStandard and/or MeasuredValue, you
 |              can interpolate. In order to do this, you create an ErrorTerm
 |              object without passing any parameters. Next you Interpolate
 |              passing in two known ErrorTerms and the percentage to use
 |              (percentage is described in more detail in the Interpolate
 |              comment).
 |
 |              It might be important to check if the error terms are valid
 |              (IsValid) and/or interpolated (IsInterpolated). If the error
 |              terms are not valid, calling Correct will have no effect on
 |              the S-Parameters passed in - no correction will be performed.
 |              Also, ErrorTerms that are Interpolated will not be saved to
 |              files.
 |
 *============================================================================*/

#include "RFAPI/RFAPILibrary.h"     // Place before all other Credence header files!
#include "KnownStandard.h"
#include "RFTools/CSComplex.h"

INTERNAL_USE_FILE

class MeasuredValue;

#include <stdio.h>


class RFAPI_LINKSPEC ErrorTerms
{

public:

//   C o n s t r u c t o r s

/*============================================================================*
    Constructor. Error terms are left zero using this constructor. They are
    therefore, not valid. This constructor would typically be used if you are
    going to use interpolation to calculate error terms. Once interpolated,
    the ErrorTerm object is valid and can be used to Correct S-Parameters.
 *============================================================================*/
    ErrorTerms
    (
    ) ;


/*============================================================================*
    Constructor. Specify a KnownStandard and a MeasuredValue. Error terms
    will be calculated. The object will be Valid but not Interpolated.
 *============================================================================*/
    ErrorTerms
    (
        const KnownStandard& knownStandard, // [in]
        const MeasuredValue& measuredValue  // [in]
    ) ;


/*============================================================================*
    Constructor. Copy constructor.
 *============================================================================*/
    ErrorTerms
    (
        const ErrorTerms& et // [in]
    ) ;


/*============================================================================*
    Constructor. Copy constructor.
 *============================================================================*/
    ErrorTerms
    (
        const ErrorTerms* et // [in]
    ) ;


//   D e s t r u c t o r

/*============================================================================*
    Destructor.
 *============================================================================*/
    ~ErrorTerms
    (
    ) ;


//   O p e r a t o r s

/*============================================================================*
    Assignment operator.
 *============================================================================*/
    void operator=
    (
        const ErrorTerms& rhs // [in]
    ) ;


/*============================================================================*
    Assignment operator.
 *============================================================================*/
    void operator=
    (
        const ErrorTerms* rhs // [in]
    ) ;


//   P u b l i c   F u n c t i o n s

/*============================================================================*
    This corrects S-Parameters. The ErrorTerm object must be valid (IsValid).
    Otherwise, the S-Parameters will be unchanged. This does only one-port
    error correcion - S11 only.
 *============================================================================*/
    void Correct
    (
        CSComplex32& s11 // [in/out]
    ) const ;


/*============================================================================*
    This corrects S-Parameters. The ErrorTerm object must be valid (IsValid).
    Otherwise, the S-Parameters will be unchanged.
 *============================================================================*/
    void Correct
    (
        CSComplex32& s11, // [in/out]
        CSComplex32& s12, // [in/out]
        CSComplex32& s21, // [in/out]
        CSComplex32& s22  // [in/out]
    ) const ;


/*============================================================================*
    This sets the error terms (Edf, Edr, Elf, ...) to be interpolated between
    the two ErrorTerms passed in. The percentage tells the function how much
    to use of each of the two error terms.

    Note: percentage tells how much of the SECOND ErrorTerm parameter to use
          (et2). The amount of the first ErrorTerm parameter to use is
          calcualted as 1.0 - percentage. For example, if percentage is 0.40,
          the interpolation is performed using 40% of the second ErrorTerm
          parameter and 60% of the first ErrorTerm parameter.
 *============================================================================*/
    void Interpolate
    (
        const ErrorTerms& et1,       // [in]
        const ErrorTerms& et2,       // [in]
              CSFloat32   percentage // [in]
    ) ;


/*============================================================================*
    If this ErrorTerm object is valid return true. Otherwise return false.
    Objects that are not Valid have all their error terms set to zero.
 *============================================================================*/
    CSBoolean IsValid
    (
    ) const ;


/*============================================================================*
    Given a file name, load the error terms. If an error occurs the status
    will be set. This opens the file, reads the error term data, and closes
    the file.
 *============================================================================*/
    void Load
    (
        const CSChar*   fileName, // [in]
              CSStatus& status    // [in]
    ) ;


/*============================================================================*
    Given a tokenizer, load the error terms. If an error occurs the status
    will be set. This reads the error term data from the tokenizer and leaves
    the tokenizer open (doesn't close).
 *============================================================================*/
    void Load
    (
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [in]
    ) ;


/*============================================================================*
    This function is used only for debugging and testing.
 *============================================================================*/
    void Print
    (
    ) const ;


/*============================================================================*
    Save the current error terms to the specified file. This will open the
    file, write to it, and close the file.
 *============================================================================*/
    void Save
    (
        const CSChar* fileName // [in]
    ) const ;


/*============================================================================*
    Save the current error terms to the specified file. All lines will be
    indented by the specified amount. This will write to the file and leave
    it open.
 *============================================================================*/
    void Save
    (
        FILE*    fp,        // [in]
        CSUInt32 indent = 0 // [in]
    ) const ;


/*============================================================================*
    This function also sets the error terms. It computes them from the
    KnownStandard and the MeasuredValue.
 *============================================================================*/
    void Set
    (
        const KnownStandard& knownStandard, // [in]
        const MeasuredValue& measuredValue  // [in]
    ) ;


protected:

//   P r o t e c t e d   F u n c t i o n s

    static void GetToken
    (
        CSChar*      token,    // [out]
        CSTokenizer& tokenizer // [in]
    ) ;


private:

//   P r i v a t e   F u n c t i o n s

    static void GetComplex
    (
        CSComplex32& complex,   // [out]
        CSTokenizer& tokenizer, // [in]
        CSStatus&    status     // [out]
    ) ;


//   I n s t a n c e   V a r i a b l e s

// Setting the attributes to public makes the test work . . . it's a really
// thorough test . . . really . . . no, it really is.

public:

    CSComplex32 m_Edf       ; // d = Directivity          , f = Forward
    CSComplex32 m_Edr       ; // d = Directivity          , r = Reverse
    CSComplex32 m_Elf       ; // l = Load match           , f = Forward
    CSComplex32 m_Elr       ; // l = Load match           , r = Reverse
    CSComplex32 m_Erf       ; // r = Reflection tracking  , f = Forward
    CSComplex32 m_Err       ; // r = Reflection tracking  , r = Reverse
    CSComplex32 m_Esf       ; // s = Source match         , f = Forward
    CSComplex32 m_Esr       ; // s = Source match         , r = Reverse
    CSComplex32 m_Etf       ; // t = Transmission tracking, f = Forward
    CSComplex32 m_Etr       ; // t = Transmission tracking, r = Reverse
    CSComplex32 m_Exf       ; // x = cross talk           , f = Forward
    CSComplex32 m_Exr       ; // x = cross talk           , r = Reverse
    CSBoolean   m_validFlag ; // Is this object valid?
} ;

#endif // ErrorTerms_H

