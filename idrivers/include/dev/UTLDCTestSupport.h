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

#include "UTLProperty.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Definitions shared between generic and physical DCTEST drivers.
    @ingroup Drivers */

/// Generic DC driver name
////////////////////////////////////////////////////////////////////////////////
const char *const DCTEST_NAME = "dc_test";

/// DCTEST driver property IDs.
/** For backward compatability add new enums to the end of the list. */
enum UTL_DCTEST_PR
{
	UTL_DCTEST_PR_EXECUTE,		// only measure for now
	UTL_DCTEST_PR_READ_MEASURE	// read the results
};

/// Task list for the UTL_DCTEST_EXECUTE_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_DCTEST_EXECUTE_TASK
{
	/// Task for the DCTEST.Measure statement
    UTL_DCTEST_EXECUTE_TASK_MEASURE
};

/// A structure for passing to the UTL_DCTEST_PR_EXECUTE property.
struct UTL_DCTEST_EXECUTE_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_DCTEST_EXECUTE_TASK 	Task; 

    /// Measure method (parallel or serial by pin)
    const UTL::MeasureMethodS& 		MeasureMethod;		
    
    /// Optimization method (speed or accuracy)
    const UTL::OptimizationMethodS& 	OptimizationMethod;	

    /// Connect sequence (make before break, etc.)
    const UTL::VIConnectSequenceS&   Sequence;			
    
    /// Settling delay after setup
    const UTL::FloatS& 				SettlingDelay;		
    
    /// Inter-sample delay
    const UTL::FloatM1D& 			MeasureDelay;		
    
    /// Number of samples to average
    const UTL::UnsignedM1D& 			Average;			

    /// Constructor for UTL_DCTEST_EXECUTE_TASK_MEASURE 
	UTL_DCTEST_EXECUTE_STRUCT (UTL_DCTEST_EXECUTE_TASK task,
    	const UTL::MeasureMethodS& 		measure_method,
    	const UTL::OptimizationMethodS& optimization_method,
    	const UTL::VIConnectSequenceS&  sequence,
    	const UTL::FloatS& 				settling_delay,
    	const UTL::FloatM1D& 			measure_delay,
    	const UTL::UnsignedM1D& 		average):
        Task (task),
        MeasureMethod (measure_method), OptimizationMethod (optimization_method),
        Sequence (sequence), SettlingDelay (settling_delay), 
        MeasureDelay (measure_delay), Average (average) {}
};

