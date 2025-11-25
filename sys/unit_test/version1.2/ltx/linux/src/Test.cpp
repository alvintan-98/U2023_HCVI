#include "Test.h"
#include "TestList.h"
#include "TestContext.h"
#include "AssertException.h"
#include "MemoryOutStream.h"

namespace UnitTest {

RunScopeBase * CreateNullInstance(const TestDetails &)
{
    return NULL;
}

runscope_func_type create_instance_func = CreateNullInstance;

void SetRunScopeCreateInstance(runscope_func_type ptr)
{
    if (!ptr)
        create_instance_func = CreateNullInstance;
    else
        create_instance_func = ptr;
}

TestList& Test::GetTestList()
{
    static TestList s_list;
    return s_list;
}

Test::Test(char const* testName, char const* suiteName, char const* filename, int const lineNumber)
    : m_details(testName, suiteName, filename, lineNumber)
    , next(0)
    , m_timeConstraintExempt(false)
{
}

Test::~Test()
{
}

class InstanceCreator
{
public:
    InstanceCreator(const TestDetails & details) : instance((*create_instance_func)(details))
    {
    }
    ~InstanceCreator()
    {
        delete instance;
    }
    RunScopeBase * instance;
};

void Test::Run(TestResults& testResults) const
{
    InstanceCreator instance(m_details);
    try
    {
        TestContext tcxt( *const_cast<Test*>( this ), testResults );
        SetDetails();
        RunImpl(testResults);
    }
    catch (AssertException const& e)
    {
        testResults.OnTestFailure( TestDetails(m_details.testName, m_details.suiteName, e.Filename(), e.LineNumber()), e.what());
    }
    catch (std::exception const& e)
    {
        MemoryOutStream stream;
        stream << "Unhandled exception: " << e.what();
        testResults.OnTestFailure(m_details, stream.GetText());
    }
    catch (...)
    {
        testResults.OnTestFailure(m_details, "Unhandled exception: Crash!");
    }
}


void Test::RunImpl(TestResults&) const
{
}


}
