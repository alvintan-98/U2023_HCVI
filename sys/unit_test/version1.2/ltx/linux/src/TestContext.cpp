#include "TestContext.h"
#include "Test.h"

namespace UnitTest {
TestContext  *TestContext::cur = NULL;

TestContext::TestContext( Test &test_cxt, TestResults &results_cxt )
  : prev( cur ),
    test( &test_cxt ),
    results( &results_cxt )
{
  cur = this;
}

TestDetails const &TestContext::Details() const {
  return test->m_details;
}

}
