#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

////////////////////////////////////////////////////////////////////////////
//
// This is an Ltx-Credence extension to the UnitTest++ framework.
// It is in this directory with the other UnitTest++ files because 
// UnitTest++.h includes it and it is actually used in the source code
// of UnitTest++.
//
////////////////////////////////////////////////////////////////////////////


#include <stddef.h>
#include <iostream>
#include "TestResults.h"

#define IMPORT_UT_CONTEXT() \
    UnitTest::TestResults &testResults_ = UnitTest::TestContext::CurrentContext().Results(); \
    const UnitTest::TestDetails &m_details = UnitTest::TestContext::CurrentContext().Details()

namespace UnitTest {
  class Test;
class TestContext
{
    private:
        static TestContext  *cur;

        TestContext         *prev;
        Test                *test;
        TestResults         *results;

    private:

        // Throw a bad context error (this is seperate to allow for better inlining)
        static TestContext *internal_BadContext() {
            std::cout << "Error: No context for unit test." << std::endl;
            return NULL;
        }

    public:
        TestContext( Test &test_cxt, TestResults &results_cxt );

        ~TestContext() { cur = prev; }

        static TestContext &CurrentContext() {
            return cur != NULL ? *cur : *internal_BadContext();
        }

        TestDetails const &Details() const;

        TestResults &Results() const {
            return *results;
        }
};


}



