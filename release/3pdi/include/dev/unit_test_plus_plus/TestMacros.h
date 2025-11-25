#pragma once

/*************************************************************************\
* Copyright (c) 2006 Noel Llopis and Charles Nicholson                    *
*                                                                         *
* Permission is hereby granted, free of charge, to any person obtaining   *
* a copy of this software and associated documentation files (the         *
* "Software"), to deal in the Software without restriction, including     *
* without limitation the rights to use, copy, modify, merge, publish,     *
* distribute, sublicense, and/or sell copies of the Software, and to      *
* permit persons to whom the Software is furnished to do so, subject to   *
* the following conditions:                                               *
*                                                                         *
* The above copyright notice and this permission notice shall be included *
* in all copies or substantial portions of the Software.                  *
*                                                                         *
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,         *
* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF      *
* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  *
* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY    *
* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,    *
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE       *
* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                  *
\*************************************************************************/



// diana, 4/25/2012, externs for ErrorLog functions contained in EnvSetup.cpp
extern void UTErrorLog_SetUnitTestDetails(const char *TestName, const char *SuiteName, 
                                          const char *SourceName, int LineNumber);
extern void UTErrorLog_PushLog(const char *filename);
extern void UTErrorLog_PopLog();

extern void Fred3();

#ifdef LTXEUTUTILS_H
extern void Fred2();
#endif

#ifdef LTXUTSO_H
extern void LtxUtsoIsDefined();
#endif

#ifdef TEST
    #error UnitTest++ redefines TEST
#endif

#define SUITE(Name)                                                         \
    namespace Name {                                                        \
        namespace UnitTestSuite {                                           \
            inline char const* GetSuiteName () {                            \
                return #Name ;                                              \
            }                                                               \
        }                                                                   \
    }                                                                       \
    namespace Name

#if defined (LTXUTSO_H) || defined (LTX_SUT_MACROS_H) || defined (LTXEUTUTILS_H) || defined (ENV_SETUP)
//#ifdef LTXEUTUTILS_H
extern void Fred();

#define TEST_EX(Name, List)                                                \
    class Test##Name : public UnitTest::Test                               \
    {                                                                      \
    public:                                                                \
		Test##Name() : Test(#Name, UnitTestSuite::GetSuiteName(), __FILE__, __LINE__) { \
              }  \
    private:                                                               \
        virtual void SetDetails(void) const;   \
        virtual void RunImpl(UnitTest::TestResults& testResults_) const;   \
    } test##Name##Instance;                                                \
																		   \
    UnitTest::ListAdder adder##Name (List, &test##Name##Instance);         \
									   \
    void Test##Name::SetDetails(void) const { UTErrorLog_SetUnitTestDetails(m_details.testName, m_details.suiteName, m_details.filename, m_details.lineNumber); } \
                                                                           \
    void Test##Name::RunImpl([[gnu::unused]] UnitTest::TestResults& testResults_) const


// This defines a new error handling context by saving the existing one and 
// creating a new one
#define START_ERROR_SEGMENT(filename) \
{ \
    UTErrorLog_PushLog(filename); \
}

// This restore a previously saved error handling context. 
// It generates a unit test failure if there is a mismatch.
#define END_ERROR_SEGMENT \
    CHECK (!UnitTestProgramUnexpectedErrors()); \
    UTErrorLog_PopLog();

// This checks the final result
#define CHECK_ERRORS \
    CHECK (!UnitTestProgramUnexpectedErrors())


#else

extern void Foo();

#define TEST_EX(Name, List)                                                \
    class Test##Name : public UnitTest::Test                               \
    {                                                                      \
    public:                                                                \
		Test##Name() : Test(#Name, UnitTestSuite::GetSuiteName(), __FILE__, __LINE__) { \
              }  \
    private:                                                               \
        virtual void SetDetails(void) const;   \
        virtual void RunImpl(UnitTest::TestResults& testResults_) const;   \
    } test##Name##Instance;                                                \
																		   \
    UnitTest::ListAdder adder##Name (List, &test##Name##Instance);         \
									   \
    void Test##Name::SetDetails(void) const { } \
                                                                           \
    void Test##Name::RunImpl(UnitTest::TestResults& testResults_) const
#endif

#define TEST(Name) TEST_EX(Name, UnitTest::Test::GetTestList())


#define TEST_FIXTURE_EX(Fixture, Name, List)                                         \
    class Fixture##Name##Helper : public Fixture									 \
	{																				 \
	public:																			 \
        Fixture##Name##Helper(UnitTest::TestDetails const& details) : m_details(details) {} \
        void RunTest(UnitTest::TestResults& testResults_);                           \
        UnitTest::TestDetails const& m_details;                                      \
    private:                                                                         \
        Fixture##Name##Helper(Fixture##Name##Helper const&);                         \
        Fixture##Name##Helper& operator =(Fixture##Name##Helper const&);             \
    };                                                                               \
																					 \
    class Test##Fixture##Name : public UnitTest::Test                                \
    {                                                                                \
    public:                                                                          \
	    Test##Fixture##Name() : Test(#Name, UnitTestSuite::GetSuiteName(), __FILE__, __LINE__) {} \
    private:                                                                         \
        virtual void RunImpl(UnitTest::TestResults& testResults_) const;             \
    } test##Fixture##Name##Instance;                                                 \
																					 \
    UnitTest::ListAdder adder##Fixture##Name (List, &test##Fixture##Name##Instance); \
																					 \
    void Test##Fixture##Name::RunImpl(UnitTest::TestResults& testResults_) const	 \
	{																				 \
		char* fixtureMem = new char[sizeof(Fixture##Name##Helper)];					 \
		Fixture##Name##Helper* fixtureHelper;										 \
		try {																		 \
			fixtureHelper = new(fixtureMem) Fixture##Name##Helper(m_details);		 \
		}																			 \
		catch (...) {																 \
			testResults_.OnTestFailure(UnitTest::TestDetails(m_details, __LINE__),   \
				"Unhandled exception while constructing fixture " #Fixture);         \
			delete[] fixtureMem;													 \
			return;																	 \
		}																			 \
        fixtureHelper->RunTest(testResults_);										 \
		try {																		 \
			fixtureHelper->~Fixture##Name##Helper();								 \
		}																			 \
		catch (...) {                                                                \
            testResults_.OnTestFailure(UnitTest::TestDetails(m_details, __LINE__),	 \
                    "Unhandled exception while destroying fixture " #Fixture);		 \
        }                                                                            \
		delete[] fixtureMem;														 \
    }                                                                                \
    void Fixture##Name##Helper::RunTest(UnitTest::TestResults& testResults_)

#define TEST_FIXTURE(Fixture,Name) TEST_FIXTURE_EX(Fixture, Name, UnitTest::Test::GetTestList())



