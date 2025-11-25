/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.
#include "dev/UTLPatternSupport.h"
#include <vector>

/// @file 
/// @brief Defines digital pattern translation support object and related model support objects and associated @ref ModelSupport APIs.
/// @ingroup ModelSupport
///
/// This file contains the UTLPatternTranslate model support object used in translation of generic patterns.

#if ((defined(STAND_ALONE)) || (!defined(PHASE_EV_LIB)))
// ***************************************************************************** 
// UTLPatternTranslate wrapper class
// ***************************************************************************** 

/// @brief %UTLPatternTranslate class - Digital Model Support
/// The UTLPatternTranslate class is used to as pattern of translation of generic
/// patterns to instrument specific pattern. 
class PatternLV;
class UTLPatternTranslate: public UTLBaseWrapper {
    public:
        /// Default constructor.
	///  For normal usage get translationId from the SetupForInstrumentTranslation method of 
	///  the UTLPatternSupport object.
	UTLPatternTranslate();

	/// Create a PatternTranslate object using the specified translationID. The translationId
	/// comes from the SetupForInstrumentTranslation method of  the UTLPatternSupport object.
	UTLPatternTranslate(const unsigned int translationID);

	/// Copy constructor
        UTLPatternTranslate(const UTLPatternTranslate &);

	// Destructor
	~UTLPatternTranslate();

	// Assignment operator
	UTLPatternTranslate& operator = (const UTLPatternTranslate &);

	/// Returns the number of Destination Pattern load variations that are created by the
	/// pattern translations.  This information is setup by the SetupForInstrumentTranslation
        /// method of the @ref UTLPatternSupport object.
	int GetNumDestPatternLVs() const;
	
	// Returns the Source Pattern object to use in the pattern translation.
        UTLSrcPatVarSupport GetSourcePatternLV() const ;

	/// Returns the Instrument Pattern objects for the specified index. Valid index value is:
        /// 0 <= index < GetNumDestPatternLVs(). If the index is not a valid value the returned
        /// UTLInstrPatVarSupport object will not be Valid().
        UTLInstrPatVarSupport GetDestPatternLV(int index) const ;
     
        /// Prepares the generic and intrustrument specific objects for pattern translation. This
        /// needs to be called by the InitTranslation method of the instrument specifc pattern
        /// object. The return status will be 0 upon success or -1 if there was an error initializing
        /// the translation.
	int InitTranslation();

	/// Completes the pattern translation. This method updates the generic and instrument specific
        /// pattern obejct to finish the tranlation. This method needs to be called by the TranslationComplete
        /// method of the instrument specific pattern object.
	void TranslationComplete(bool trans_error);

    private:
};
#endif










