#ifndef SAPPHIRE_UNITTEST_HH
#define SAPPHIRE_UNITTEST_HH

//-----------------------------------------------------------------------------
/*
Copyright Schlumberger Technologies Corp. unpublished work, created
2001. This computer program includes Confidential, Proprietary
Information and is a Trade Secret of Schlumberger Technology Corp. All
use, disclosure, and/or reproduction is prohibited unless authorized
in writing. All Rights Reserved.
*/
/*! @file
The unit-test include file. In order to simplify unit-testing, there is
no .cpp file associated with this .h file. All the class methods are inlined.
This simplifies linker dependencies when building unit-test executables.
*/
//-----------------------------------------------------------------------------

#include <iostream>
#include <string>

#include "OverrideWindowsReportMode.h"

namespace Sapphire
{
	//! Everything in the SapLib component lives in the SapLib namespace.

	namespace SapLib
	{
		//-----------------------------------------------------------------------------
		/*! @def UT_CONFIRM
		Macro wrapper around the Sapphire::SapLib::UnitTest::DoConfirm() method to simplify
		calling.
		@par
		<B>Example usage:</B>
		@verbatim
		UT_CONFIRM(2 == 2);
		@endverbatim
		@sa UT_PASS
		@sa UT_FAIL
		*/
		//-----------------------------------------------------------------------------

#define UT_CONFIRM(condition) DoConfirm(condition, #condition, __FILE__, __LINE__)

		//-----------------------------------------------------------------------------
		/*! @def UT_PASS
		Macro wrapper around the Sapphire::SapLib::UnitTest::DoPass() method to simplify
		calling. This macro is not strictly required because there is no interface
		difference between the macro and the method, but it is useful to have for
		consistency with the UT_FAIL() macro.  Refer to UT_FAIL() for an example.
		@sa UT_CONFIRM
		@sa UT_FAIL
		*/
		//-----------------------------------------------------------------------------

#define UT_PASS(string) DoPass(string)

		//-----------------------------------------------------------------------------
		/*! @def UT_FAIL
		Macro wrapper around the Sapphire::SapLib::UnitTest::DoFail() method to simplify
		calling. Most unit tests would just call UT_CONFIRM(), but sometimes they
		may need to call the underlying pass and fail methods.
		@par
		<B>Example usage:</B>
		@verbatim
		std::stack<int> stack;
		try
		{
		stack.pop();	// Supposed to give an exception for an empty stack.
		UT_FAIL("stack.pop()");	// If we get here then there was no exception.
		}
		catch (...)
		{
		UT_PASS("stack.pop()";
		}
		@endverbatim
		@sa UT_CONFIRM
		@sa UT_PASS
		*/
		//-----------------------------------------------------------------------------

#define UT_FAIL(string) DoFail(string, __FILE__, __LINE__)


		//-----------------------------------------------------------------------------
		/*! @def UT_CATCH_OR_FAIL 
		A convenience macro to run a piece of code, then verify that the result of
		running that code is throwing of a particular exception. 

		This macro is especially useful if you need to verify that a class function
		properly handles invalid arguments and other error conditions.  For
		example, to verify that a call to stack's pop() method throws a 
		StackUnderflow exception, the following test code could be written:

		@verbatim
		UT_CATCH_OR_FAIL(StackUnderflow, stack.pop())
		@endverbatim

		A pass result is generated if the exception is caught, a
		fail result otherwise.

		*/
		//-----------------------------------------------------------------------------
#define UT_CATCH_OR_FAIL(exceptionWhichShouldBeThrown,codeWhichShouldThrow)\
	try\
		{\
		std::string errorMsg;\
		errorMsg += ("Expecting exception (");\
		errorMsg += #exceptionWhichShouldBeThrown;\
		errorMsg += ") for: ";\
		errorMsg += #codeWhichShouldThrow;\
		codeWhichShouldThrow;\
		UT_FAIL(errorMsg.c_str());\
		}\
		catch(exceptionWhichShouldBeThrown &)\
		{\
		std::string passMsg;\
		passMsg += ("Caught expected exception (");\
		passMsg += #exceptionWhichShouldBeThrown;\
		passMsg += ") for: ";\
		passMsg += #codeWhichShouldThrow;\
		UT_PASS(passMsg.c_str());\
		}

		class UnitTest
		{
		public:
			//! Default constructor, doesn't do much.
			/*! A derived class can perform its own initialization if required. */

			UnitTest()
			{
#ifdef _WINDOWS
				// Don't scan the heap too often.
				_CrtSetDbgFlag((65535 << 16) | _CRTDBG_ALLOC_MEM_DF);
#endif // _WINDOWS
			};


			//! Destructor, does nothing here.
			/*! A derived class can perform its own clean-up if required. */

			virtual ~UnitTest() {};


			//! Executes the test case.
			/*! This is the only method which is publically callable. It executes
			the derived class's Run() method inside a wrapper to catch any
			unexpected exceptions.
			@par
			<B>Example usage:</B>
			@verbatim
			// class TestIt : public Sapphire::SapLib::UnitTest;

			main()
			{
			TestIt test;
			test.DoRun();
			}
			@endverbatim
			\sa Run() */

			void DoRun()
			{
				try
				{
					Run();
				}
				catch (std::exception &err)
				{
					// catch std::exception first as most runtime
					// errors are std::execption in MS-C++
					std::string msg
						= "Uncaught std::exception in UnitTest::DoRun method:\n";
					msg += err.what();
					UT_FAIL(msg.c_str());
				}
				catch (...)
				{
					UT_FAIL("uncaught exception in UnitTest::DoRun method");
				}
			}

		protected:
			//! Pure virtual method which must be implemented in a derived class.
			/*! This method is the only method which the derived class has to
			implement. It is up to this method to perform all the relevant
			unit testing. */

			virtual void Run() = 0;

			//! Reports if the specified condition is true or not.
			/*! The boolean condition is expected to be true. This method will
			confirm its value and output "Pass" if the condition is true and
			"FAIL if it isn't. This method would not normally be called
			directly but would be invoked via the UT_CONFIRM() macro which has
			a simplier call interface.
			@param condition the condition to confirm.
			@param condition_test the text of the condition statement.
			@param filename the name of the file from which this method is
			being invoked.
			@param line_number the line number from where this method is
			being invoked.
			@sa DoPass()
			\sa DoFail() */

			void DoConfirm(bool condition, const char *condition_text,
				const char *filename, int line_number)
			{
				if (condition)
					DoPass(condition_text);
				else
					DoFail(condition_text, filename, line_number);
			}

			//! Reports a "Pass" result.
			/*! This method will output "Pass" along with the text of the statement
			which passed. This method would not normally be called directly but
			would be invoked via the UT_PASS() macro.
			@param string the text of the passing statement.
			@sa DoConfirm()
			\sa DoFail() */

			void DoPass(const char *string)
			{
				std::cout << "Pass: " << string << std::endl;
			};

			//! Reports a "FAIL" result.
			/*! This method will output "FAIL" along with the text of the statement
			which passed and the filename and line number of the where the
			method was invoked from. This method would not normally be called
			directly but would be invoked via the UT_FAIL() macro which has a
			simplier call interface. The first failing test will abort the
			execution of further tests and exit with 1 as the exit code.
			@param string the text of the passing statement.
			@param filename the name of the file from which this method is
			being invoked.
			@param line_number the line number from where this method is
			being invoked.
			@sa DoConfirm()
			\sa DoPass() */

			void DoFail(const char *string, const char *filename, int line_number)
			{
				std::cout << "FAIL: " << string << ", file " << filename
					<< ", line " << line_number << std::endl;
				exit (1);
			};

		private:
			// Disallow implicitly generated methods.

			UnitTest(const UnitTest &);	//!< Disallowed, not implemented.
			UnitTest &operator=(const UnitTest &);	//!< Disallowed, not implemented.

			//! Redirect Window's message to avoid dialog boxes during builds.

			lib::error::OverrideWindowsReportMode override;
		};
	}
}
#endif //SAPPHIRE_UNITTEST_HH