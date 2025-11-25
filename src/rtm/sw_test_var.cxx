/* Created: Don Organ January 19, 1990 */
__attribute__((weak)) int tr_sw_test_program = 0;	/* See comments in sur_main.cxx */

// This variable is set to true by the new test framework when a unit test is running
// see /vobs/sys/unit_test/<latest-version>/<platform>/ltx/ltx_util/LtxUtilities.cpp
bool LtxUnitTestProgram = false;

// This variable is set to true by the new test framework when a SUT or EUT unit test is running
// see /vobs/sys/unit_test/<latest-version>/<platform>/ltx/ltx_util/LtxUtilities.cpp
bool LtxSoftwareUnitTest = false;

// This variable is set to true by the new test framework when a SUT or EUT unit test is running
// and the SUT or EUT has its own inventory - user_config
bool LtxSoftwareUnitTestUserConfig = false;

// By default, unit tests don't output exceptions for critical errors... while this is a very strange thing,
// fixing that would be a project at this point. But there are cases where we need unit tests to throw
// exceptions instead, such as for UIPC.
bool LtxUseExceptionsInUnitTest = false;

// not to log_event in unit test
bool LtxNoLogEventInUnitTest = false;
