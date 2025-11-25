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


/*
Acknowledgments: Copied from XTOS system SW.
*/
//-----------------------------------------------------------------------------

#include "cosmlib/exception/Exceptions.h"
#include <iostream>
#include <string>
#include <cstdlib>

namespace LTXC
{	//! Everything in the Cosmos component lives in the Cosmos namespace.
	namespace Cosmos {
		//-----------------------------------------------------------------------------

		//-----------------------------------------------------------------------------
#define UT_LOG(condition) DoLog(condition, #condition)

		//-----------------------------------------------------------------------------

		//-----------------------------------------------------------------------------
#define UT_CONFIRM(condition) DoConfirm(condition, #condition, __FILE__, __LINE__)

		//-----------------------------------------------------------------------------

		//-----------------------------------------------------------------------------
#define UT_PASS(string) DoPass(string)

		//-----------------------------------------------------------------------------

		//-----------------------------------------------------------------------------
#define UT_FAIL(string) DoFail(string, __FILE__, __LINE__)

		//-----------------------------------------------------------------------------

		//-----------------------------------------------------------------------------
#define UT_CATCH_OR_FAIL(exceptionWhichShouldBeThrown,codeWhichShouldThrow)\
	try {\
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

		//-----------------------------------------------------------------------------
		//! A unit-test framework.

		//-----------------------------------------------------------------------------

		class UnitTest {
		public:
			//! Default constructor, doesn't do much.

			UnitTest() {
			};

			//! Destructor, does nothing here.
			virtual ~UnitTest() {};


			//! Executes the test case.


			void DoRun() {
				try {
					Run();
				}
				// catch exceptions in precedence order.
				catch (LTXC::Cosmos::BaseException &err) { // LTXC::Cosmos errors first.
					std::string msg("Uncaught LTXC::Cosmos::exception in UnitTest::DoRun method:\n");
					msg += err.what();
					UT_FAIL(msg.c_str());
				}
				catch (std::exception &err) { // std::exceptions next.
					std::string msg("Uncaught std::exception in UnitTest::DoRun method:\n");
					msg += err.what();
					UT_FAIL(msg.c_str());
				}
				catch (...) { // Lastly, catch anything else.
					UT_FAIL("uncaught exception in UnitTest::DoRun method");
				}
			}

		protected:
			//! Pure virtual method which must be implemented in a derived class.


			virtual void Run() = 0;

			//! Logs the specified condition as a pass / fail. 


			bool DoLog(bool condition, const char *text) {
				if (condition)
					std::cout << "Pass: " << text << std::endl;
				else
					std::cout << "FAIL: " << text << std::endl;
				return !condition; // Return fail condition for easy fail accumulation.
			}

			//! Reports if the specified condition is true or not.


			void DoConfirm(bool condition, const char *condition_text,
				const char *filename, int line_number) {
				if (condition)
					DoPass(condition_text);
				else
					DoFail(condition_text, filename, line_number);
			}

			//! Reports a "Pass" result.


			void DoPass(const char *string) {
				std::cout << "Pass: " << string << std::endl;
			};

			//! Reports a "FAIL" result.


			void DoFail(const char *string, const char *filename, int line_number) {
				std::cout << "FAIL: " << string << ", file " << filename
					<< ", line " << line_number << std::endl;
				exit (1);
			};

		private: // Disallow copies of any kind.
			UnitTest(const UnitTest&);
			UnitTest &operator=(const UnitTest&);
		};
	}
}

