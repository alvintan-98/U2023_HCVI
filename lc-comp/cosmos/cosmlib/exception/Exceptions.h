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

/*! 
 * @defgroup CosmLib LTXC C++ toolbox
 * @file
 * @brief Exception base-class definition for system, including convenience interfaces
 * 
 * Contains definitions of some common, reusable exception classes and 
 *  the general usage convenience macros for exception handling. 
 * 
 *  The macros capture the file and line number as the exception is thrown,
 *  with User and general internal usage versions.
 *   Internal are for runtime conditions that are un-expected and not 
 *   directly applicable to a user test program data / setup error. 
 *   IE. Driver level outside of HW range, 
 *     Setup of Block/Property X is incompatible with Block/Property Y.
 *
 * @verbatim
 *  Example usage:
 *    if (idx < 0 || idx >= size) {
 *       std::stringstream detail;
 *       detail<<"value "<<idx<<" out of range 0.."<<size-1;
 *       COSMOS_THROW(OutOfBounds, "MyClass::Method::ArrayXYZ index out of bounds", detail.str());
 *    }
 * @endverbatim
 * @sa LTXC::Cosmos::BaseException
 * @{
 * @ingroup CosmLib 
*/
/*
Acknowledgments: Merge of ExceptionMacros.h and SharedExceptions.h, copied from XTOS system SW.
*/

#include "BaseException.h"
#include <sstream>

//-----------------------------------------------------------------------------
// Internal usage.
#define COSMOS_THROW(exceptionName,summary,detail)\
    { throw exceptionName(true,summary,detail,#exceptionName,__FILE__,__LINE__); }

//-----------------------------------------------------------------------------
// User condition specific usage.
#define COSMOS_USER_THROW(exceptionName,summary,detail)\
    { throw exceptionName(false,summary,detail,#exceptionName,__FILE__,__LINE__); }

//-----------------------------------------------------------------------------
// Various exception types.
// ****
//  DO NOT add specific types here.   Create these locally as needed via the 
//   COSMOS_DEFINE_EXCEPTION macro as done here.
//   Example:  LTXC::Cosmos::COSMOS_DEFINE_EXCEPTION(VectorMemory, Cosmos::HwError);
//
//   The class hierarchy of the exception object transitions thru the exception call
//    and is available for usage in the error desiphering process for 
//    intelligent (expert) error analysis support, when and ever this is added to cosmos.
//
namespace LTXC
{
	namespace Cosmos {
		// Common runtime exceptions all supported with CAP interprocess transport.
		COSMOS_DEFINE_EXCEPTION(OutOfMemory,              BaseException)
		COSMOS_DEFINE_EXCEPTION(HwError,                  BaseException)
		COSMOS_DEFINE_EXCEPTION(RuntimeError,             BaseException)
		COSMOS_DEFINE_EXCEPTION(ValidationError,          BaseException)
		COSMOS_DEFINE_EXCEPTION(AbortException,           BaseException)

		// Some different reasons for an assertion failure
		// (i.e., bad parameters into a method / the code is broken).
		COSMOS_DEFINE_EXCEPTION(AssertionFailure, BaseException)
		COSMOS_DEFINE_EXCEPTION(NULLPtrArg,       AssertionFailure)
		COSMOS_DEFINE_EXCEPTION(OutOfBounds,      AssertionFailure)
		COSMOS_DEFINE_EXCEPTION(ValueSyntax,      AssertionFailure)
		COSMOS_DEFINE_EXCEPTION(IllegalState,     AssertionFailure)

        // Various classes of Runtime errors.
        // DPS/SysMonitor are RuntimeErrors
		COSMOS_DEFINE_EXCEPTION(DpsAlarmException,        RuntimeError)
		COSMOS_DEFINE_EXCEPTION(SysMonitorAlarmException, RuntimeError)

        // 2 levels of Runtime-AllocationErrors
        COSMOS_DEFINE_EXCEPTION(AllocationError,          RuntimeError) 
        COSMOS_DEFINE_EXCEPTION(AllocationL2Error,        AllocationError) 

        // DmaInterrupt NOT handled by CAP.  Should always be handled locally, If not it is a true RuntimeError
		COSMOS_DEFINE_EXCEPTION(DmaInterrupt,             RuntimeError)
    }
}
/** @} */
