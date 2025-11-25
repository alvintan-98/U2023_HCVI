/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "UTLProperty.h"
#include "dev/UnisonGDTSupport.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Definitions shared between generic and physical CLOCK drivers. 
    @ingroup Drivers */


/// @cond DoNotDocument
static const char * const CLOCK_NAME = "clock";
/// @endcond

namespace UTL {

/// CLOCK driver property IDs.
/** For backwards compatability add new enums to the end of the list. */
enum UTL_CLOCK_PR
    {
        UTL_CLOCK_PR_INVALID = -1,
        UTL_CLOCK_PR_CONNECT,
        UTL_CLOCK_PR_SET,
        UTL_CLOCK_PR_MODE,
        UTL_CLOCK_PR_FREQUENCY,
        UTL_CLOCK_PR_LEVEL,
        UTL_CLOCK_PR_DCV_DISPATCH
    };

enum UTL_CLOCK_CONNECT_TASK_ENUM
    {
        /// Task for the Connect statement
        UTL_CLOCK_CONNECT_TASK,

        /// Task for the Disconnect statement
        UTL_CLOCK_DISCONNECT_TASK
    };


///  Clock set tasks
    enum UTL_CLOCK_SET_TASK_ENUM
        {
            /// Task for the Pins, Freq and Mode
            UTL_CLOCK_FREQ_MODE_TASK,
            
            /// Task for the Pins, Freq, Mode and Level
            UTL_CLOCK_FREQ_MODE_LVL_TASK
        };

    
/// A structure for passing to the UTL_CLOCK_PR_OUTPUT_CLOCK property.
    struct UTL_CLOCK_SET_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_CLOCK_SET_TASK_ENUM	Task;
        
        /// Clock mode (sine, square, off)
        const ClockModeM1D& 		Mode;
        
        /// Clock frequency
        const FloatM1D&			Frequency;
        
        /// Clock level
        const FloatM1D&			Level;
        
        /// Constructor - saves the values
        UTL_CLOCK_SET_STRUCT
        (
            UTL_CLOCK_SET_TASK_ENUM     	task,
            const ClockModeM1D& 		mode,
            const FloatM1D&			frequency,
            const FloatM1D&			level
        ) 
            : Task(task), Mode(mode), Frequency(frequency), Level(level)
        {}

    };
    
    /// CLOCK GDT property IDs.
/** For backwards compatability add new enums to the end of the list. */
enum CLOCK_GDT_PR
{
        CLOCK_GDT_PR_FREQ,				
        CLOCK_GDT_PR_MODE,				
        CLOCK_GDT_PR_LEVEL,				
        CLOCK_GDT_PR_CONNECT,				
        // Indicates total number of GDT properties
        CLOCK_GDT_PR_NUMBER	
};


/// GDT class for use in CLOCK drivers 
class CLOCK_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
	public:

        /// Constructor
		CLOCK_GDT_Instrument(int hw_type) : UTL_GDT_INSTRUMENT("CLOCK", hw_type)
		{ }

		~CLOCK_GDT_Instrument()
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

/// CLOCK GDT pannels.
enum CLOCK_GDT_PANEL
{
    /// Main CLOCK GDT panel
	CLOCK_GDT_PANEL_MAIN
};

}
