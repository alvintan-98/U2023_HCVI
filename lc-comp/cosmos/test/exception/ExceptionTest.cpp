#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/debug_build/DebugBuild.h"
#include <string>
#include <memory>

using namespace LTXC;

namespace {
	COSMOS_DEFINE_EXCEPTION(CompileError,Cosmos::BaseException)
	COSMOS_DEFINE_EXCEPTION(InvalidPinMode,CompileError)
	COSMOS_DEFINE_EXCEPTION(DerivedException, CompileError)
	COSMOS_DEFINE_EXCEPTION(ValidationError,Cosmos::BaseException)

	void CreatePinMode(const std::string &theMode) {
		if (theMode!="IN" && theMode!="OUT")
			COSMOS_USER_THROW(InvalidPinMode, "Invalid pin mode specified",
							  ("Expecting IN or OUT: got "+theMode).c_str());

		// ... if this were non-test code, other code would go here.
		std::cout << "Test: Create pin mode: " << theMode << std::endl;
	}

	void FunctionWhichAssertsNonNULLArgsOnlyInDebugBuilds(char *foo) {
		if (foo == NULL) {// The code below gets stripped out in production builds.
			COSMOS_DEBUG_EXEC(COSMOS_THROW(Cosmos::NULLPtrArg, "NullPointArg",""));
		}
		// ... if this were non-test code, other code would go here
	}

	void APIFunctionWhichAlwaysAssertsNonNULLArgs(char *foo) {
		// This assertion is left in the code, assuming it is an API function
		// used by our customers, and the assertion needs to happen,
		// even in production.
		if (foo == NULL) 
			COSMOS_THROW(Cosmos::NULLPtrArg, "NullPointArg","");

		// ... if this were non-test code, other code would go here
	}

	/////////////////////////////////////////////////////////////////////
	// ExceptionTest is the actual unit test class
	/////////////////////////////////////////////////////////////////////
	class ExceptionTest : public Cosmos::UnitTest {
	public:
		void Run();

	private:
		void testExceptionFormat();
		void testSubErrors();
		void testThrowIfNot();
		void testAssert();
		void testDebugAssert();
		void testProductionAssert();
		void testCatchThenPrintMsg();
		void throwMeBelow();
		void throwMe();
		void testCatchAndThrowAndAddInfo();
		void doRethrow();
		void testDuplicateAndRethrow();
	};
}

void ExceptionTest::Run()
{
  // Run all the tests
	testExceptionFormat();
	testSubErrors();
	testThrowIfNot();
	testDebugAssert();
	testProductionAssert();
	testCatchThenPrintMsg();
	testCatchAndThrowAndAddInfo();
	testDuplicateAndRethrow();
	std::cout << "All tests finished." << std::endl;
}

void ExceptionTest::testExceptionFormat()
{
	std::cout << "*** Starting testExceptionFormat" << std::endl;
	try
		{
		COSMOS_USER_THROW(CompileError, "Unknown symbol \"foobar\"",
			"\"Foobar\" is not a defined variable or expression");
	}
	catch (CompileError &be) {
		// Test the various methods of BaseException
		std::cout << "Caught expected exception:" << std::endl;
		std::cout << "Name: " << be.name() << std::endl;
		std::cout << "Where: " << be.where() << std::endl;
		std::cout << "What: " << be.what() << std::endl;
	}

	try
	{
		COSMOS_THROW(CompileError, "Symbol table overflow",
			"It's all too much, I just can't cope any more");
	}
	catch (CompileError &be) {
		// Test the various methods of BaseException
		std::cout << "Caught expected exception:" << std::endl;
		std::cout << "Name: " << be.name() << std::endl;
		std::cout << "Where: " << be.where() << std::endl;
		std::cout << "What: " << be.what() << std::endl;
	}
}

void ExceptionTest::testSubErrors()
{
	std::cout << "*** Starting testSubErrors" << std::endl;
	try
	{
		ValidationError ve(false, "Validation failed",
			"The errors listed below occurred when validating XYZ",
			"ValidationError", __FILE__, __LINE__);
		Cosmos::BaseException se1(false, "Mode not specified",
								  "The \"Mode\" parameter is missing", "MissingParameter", __FILE__, __LINE__);
		ve.appendSubError(se1.getErrorData());
		Cosmos::ErrorDataList seList;
		Cosmos::BaseException se2(true, "context mismatch",
			"the cached context is not understood properly", "RuntimeError", __FILE__, __LINE__);
		seList.push_back(se2.getErrorData());
		Cosmos::BaseException se3(false, "Invalid signal",
								  "Signal \"BadName\" is not a defined signal or signal group", "BadSigRef", __FILE__, __LINE__);
		seList.push_back(se3.getErrorData());
		ve.appendSubErrors(seList);
		throw ve;
	}
	catch (ValidationError &be) {
		// Test the various methods of BaseException
		std::cout << "Caught expected exception with sub-errors:" << std::endl;
		std::cout << be.what() << std::endl;
	}
}

void ExceptionTest::testThrowIfNot()
{
	std::cout << "*** Starting testThrowIfNot" << std::endl;

	// Catch the exception using the specific exception class.
	UT_CATCH_OR_FAIL(InvalidPinMode,CreatePinMode("BOGUS_PIN_MODE"));

	// Catch the exception using a slightly more generic base class.
	UT_CATCH_OR_FAIL(CompileError,CreatePinMode("BOGUS_PIN_MODE"));

	// Catch the exception using the generic generic base class.
	UT_CATCH_OR_FAIL(LTXC::Cosmos::BaseException,CreatePinMode("BOGUS_PIN_MODE"));
}

void ExceptionTest::testDebugAssert()
{
	std::cout << "*** Starting testDebugAssert" << std::endl;
	// This section of the test must run SILENTLY if it succeeds, so that the same
	// gold file can be used for Debug and Release builds.

	// Oh!  If this is a production build, then this will fail!  oops!
#ifdef DEBUG
	try {
		FunctionWhichAssertsNonNULLArgsOnlyInDebugBuilds(NULL);
		UT_FAIL("FunctionWhichAssertsNonNULLArgsOnlyInDebugBuilds(NULL) did NOT throw an exception");
	}
	catch(Cosmos::NULLPtrArg const&) {} // pass silently
	try {
		FunctionWhichAssertsNonNULLArgsOnlyInDebugBuilds(0);
		UT_FAIL("FunctionWhichAssertsNonNULLArgsOnlyInDebugBuilds(0) did NOT throw an exception");
	}
	catch(Cosmos::NULLPtrArg const&) {} // pass silently

	// Catch the more generic AssertionFailure exception
	try {
		FunctionWhichAssertsNonNULLArgsOnlyInDebugBuilds(0);
		UT_FAIL("FunctionWhichAssertsNonNULLArgsOnlyInDebugBuilds(0) did NOT throw an exception");
	}
	catch(Cosmos::AssertionFailure const&) {} // pass silently
#else
	FunctionWhichAssertsNonNULLArgsOnlyInDebugBuilds(0);
#endif
}

void ExceptionTest::testProductionAssert()
{
	std::cout << "*** Starting testProductionAssert" << std::endl;
	UT_CATCH_OR_FAIL(LTXC::Cosmos::NULLPtrArg,APIFunctionWhichAlwaysAssertsNonNULLArgs(NULL));
	UT_CATCH_OR_FAIL(LTXC::Cosmos::NULLPtrArg,APIFunctionWhichAlwaysAssertsNonNULLArgs(0));

	// Catch the more generic AssertionFailure exception
	UT_CATCH_OR_FAIL(LTXC::Cosmos::AssertionFailure,APIFunctionWhichAlwaysAssertsNonNULLArgs(0));
}

void ExceptionTest::testCatchThenPrintMsg()
{
	std::cout << "*** Starting testCatchThenPrintMsg" << std::endl;
	try {
		CreatePinMode("IN"); // Shouldn't throw an exception
		CreatePinMode("OUT"); // Shouldn't throw an exception
		CreatePinMode("BOGUS_PIN_MODE"); // Should throw an exception
	}
	catch(InvalidPinMode &e) {
		// A verbose message of why the exception happend
		std::cout << "Caught " << e.what() << std::endl;
	}
}

void ExceptionTest::throwMeBelow()
{
	COSMOS_USER_THROW(DerivedException,
					  "This is the derived exception we are throwing",
					  "This is the detail of the derived exception");
}

void ExceptionTest::throwMe()
{
	try {
		throwMeBelow();
    }
	catch(Cosmos::BaseException & be) {
		be.appendDetail("  with added stuff as we go back...", false);
		be.appendDetail("and another line of extra detail", true);
		be.prependDetail("even more detail: ", false);
		be.prependDetail("This is a line of extra detail", true);
		be.setSummary("This is a new summary");
		throw ;
    }
}

void ExceptionTest::testCatchAndThrowAndAddInfo()
{
	std::cout << "*** Starting testCatchAndThrowAndAddInfo" << std::endl;
	try {
		throwMe();std::cout << "oops" << std::endl;
    }
	catch(Cosmos::BaseException & be) {
      std::cout << "caught " <<  be.what() << std::endl;
    }
}


void ExceptionTest::doRethrow()
{
	// It's important to use a derived exception for this test, to
	// make sure it is rethrown as the correct class
	try {
		CreatePinMode("BOGUS_PIN_MODE"); // Should throw an exception
	}
	catch(Cosmos::BaseException &be)
	{
		std::unique_ptr<Cosmos::BaseException> dupErr(be.duplicate());
		be.reThrow(); // Should be rethrown as the derived class (InvalidPinMode)
	}
}

void ExceptionTest::testDuplicateAndRethrow()
{
	std::cout << "*** Starting testDuplicateAndRethrow" << std::endl;
	UT_CATCH_OR_FAIL(InvalidPinMode,doRethrow());
}

/////////////////////////////////////////////////////////////////////
// Unit test driver
/////////////////////////////////////////////////////////////////////
int main(int argc, char **argv)
{
	ExceptionTest theTest;
	theTest.DoRun();
	return 0;
}
