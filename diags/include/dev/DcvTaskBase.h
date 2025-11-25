#pragma once

/*************************************************************************\
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include "dev/TaskFactory.h"
#include "dev/DiagStatus.h"

#include <iostream>

// Forward declaration.  Derived classes of DcvTaskBase.h must include
// "dev/PinSupport.h"
class utl_IPinML;

namespace LTXC {
namespace DCVAPI {


	// A base class for all 3rd party instrument DVC tasks
	// DcvTaskBase is a pure virtual base class for 3rd party instrument DCV tasks
	// This implementation requires that the derived class (the diag task) implements
	// the Execute(iPin), TaskSetup(iPins) and TaskCleanup(iPins) methods.
	// All other methods are optional.
	class DcvTaskBase
	{
	public:
		virtual ~DcvTaskBase() {}

	public:
		virtual void InitParams(const utl_IPinML& pins) {}
		virtual void TaskSetup(const utl_IPinML&) = 0;
		virtual DiagStatus Execute(const utl_IPinML& pins) = 0;
		virtual void TaskCleanup(const utl_IPinML& iPins) = 0;
		virtual void UpdateCharParams(const utl_IPinML& iPins) {}

		// The following methods with no parameters are obsolete:
		// Setup(void), Cleanup(void), InitParams(void), and UpdateCharParams(void)
		// The replacements are shown above.
		//
		// The declarations below are intended to detect usage of obsolete methods
		// being merged in from other branches.
		// If you see the "obsolete_interface" error:
		// - Change Setup()   in the derived class to TaskSetup(const utl_IPinML &iPins)
		// - Change Cleanup() in the derived class to TaskCleanup(const utl_IPinML &iPins)
		// - Add the new parameter to InitParams() and UpdateCharParams()
		typedef int obsolete_interface_see_diags_include_DcvTaskBase_h;
		virtual obsolete_interface_see_diags_include_DcvTaskBase_h Setup() {
			std::cout << "DcvTaskBase::Setup: Error:  using obsolete interface; see diags/include/dev/DcvTaskBase.h.";
			return 0;}
		virtual obsolete_interface_see_diags_include_DcvTaskBase_h Cleanup() {
			std::cout << "DcvTaskBase::Cleanup: Error:  using obsolete interface; see diags/include/dev/DcvTaskBase.h.";
			return 0;}
		virtual obsolete_interface_see_diags_include_DcvTaskBase_h InitParams() {
			std::cout << "DcvTaskBase::InitParams: Error:  using obsolete interface; see diags/include/dev/DcvTaskBase.h.";
			return 0;}
		virtual obsolete_interface_see_diags_include_DcvTaskBase_h UpdateCharParams() {
			std::cout << "DcvTaskBase::UpdateCharParams: Error:  using obsolete interface; see diags/include/dev/DcvTaskBase.h.";
			return 0;}

		// These are here to detect mistakes in capitalization of the above.
		// If you see the "misspelled_function_name" error:
		// - Change setup()   in the derived class to TaskSetup(const utl_IPinML &iPins)
		// - Change cleanup() in the derived class to TaskCleanup(const utl_IPinML &iPins)
		typedef int misspelled_function_name_see_diags_include_DcvTaskBase_h;
		virtual misspelled_function_name_see_diags_include_DcvTaskBase_h setup() {
			std::cout << "DcvTaskBase::setup: Error:  misspelled function name; see diags/include/dev/DcvTaskBase.h.";
			return 0;}
		virtual misspelled_function_name_see_diags_include_DcvTaskBase_h cleanup() {
			std::cout << "DcvTaskBase::setup: Error:  misspelled function name; see diags/include/dev/DcvTaskBase.h.";
			return 0;}
	};

}; // end namespace DCVAPI
}; // end namespace LTXC

extern "C" {
	// All task libraries must contain OnLibraryLoad() to register with the dispatcher
	bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory);

	// OnLibraryUnload() is optional for task cleanup
	bool OnLibraryUnload();

}; // end extern "C"

