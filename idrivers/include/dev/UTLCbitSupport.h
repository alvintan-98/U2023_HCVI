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

#include "dev/UnisonGDTSupport.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Definitions shared between generic and physical CBIT drivers. 
    @ingroup Drivers */

/// @cond DoNotDocument
const char *const CBIT_NAME = "cbit";
/// @endcond

namespace UTL {

/// CBIT driver property IDs.
/** For backwards compatability add new enums to the end of the list. */
enum CBIT_PR {
    CBIT_PR_INVALID = -1,
    CBIT_PR_OPEN_CLOSE,
    CBIT_PR_READ_STATUS,
    CBIT_PR_DCV_DISPATCH,
    CBIT_PR_DEVICE_SETUP
};

/// CBIT GDT property IDs.
/** For backwards compatability add new enums to the end of the list. */
enum CBIT_GDT_PR
{
	CBIT_GDT_PR_OUTPUT_STATUS,
	CBIT_GDT_PR_INPUT_STATUS
};

/// GDT class for use in CBIT drivers 
class CBIT_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
	public:

        /// Constructor
		CBIT_GDT_Instrument(int hw_type) : UTL_GDT_INSTRUMENT("CBIT", hw_type)
		{ }

		~CBIT_GDT_Instrument()
		{ }

        /// Initializes the GDT properties;
		int	 Initialize();	

        /// Loads the enumerations and the panel XMLs. 
        /** Must be implemented in derived classes. */
		virtual void InitializeSpecific();	

        /// Updates the GDT properties from the hardware.
		void GetProperties(const PinML& pins);
        
        /// Checks for interrelated GDT properties upon user interaction.
		void CheckProperties(const PinM&  pin);
        
        /// Updates the hardware from the GDT properties.
		void ApplyProperties(const PinM&  pin);
        
        /// Executes a GDT operation.
		void DoOperation(const PinML& pins, int operation);
};

/// CBIT GDT pannels.
enum CBIT_GDT_PANEL
{
    /// Main CBIT GDT panel
	CBIT_GDT_PANEL_MAIN
};

}
