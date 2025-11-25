#include "TestRunner.h"
#include "Test.h"
#include "include/dev/unit_test_plus_plus/MemoryOutStream.h"
#include "include/dev/unit_test_plus_plus/TestContext.h"
#include "TestList.h"
#include "TestReporterStdout.h"
#include "TimeHelpers.h"
#include <cstring>


namespace UnitTest {

bool abortTests = false;
int numAbortFails = 0;

int RunAllTests(TestReporter& reporter, TestList const& list, char const* suiteName, int const maxTestTimeInMs )
{
    TestResults result(&reporter);

    Timer overallTimer;
    overallTimer.Start();

    Test const* curTest = list.GetHead();
    abortTests = false; // Must run at least the first one
    numAbortFails = 0;
    while ((curTest != 0) && (!abortTests))
    {
        if (suiteName == 0 || !std::strcmp(curTest->m_details.suiteName, suiteName))
        {
            Timer testTimer;
            testTimer.Start();
            result.OnTestStart(curTest->m_details);

            curTest->Run(result);
            if((result.GetFailureCount() == 0) && (abortTests == true))
                numAbortFails = 1;

            int const testTimeInMs = testTimer.GetTimeInMs();
            if (maxTestTimeInMs > 0 && testTimeInMs > maxTestTimeInMs && !curTest->m_timeConstraintExempt)
            {
                MemoryOutStream stream;
                stream << "Global time constraint failed. Expected under " << maxTestTimeInMs <<
                        "ms but took " << testTimeInMs << "ms.";
                result.OnTestFailure(curTest->m_details, stream.GetText());
            }
            result.OnTestFinish(curTest->m_details, testTimeInMs/1000.0f);
        }

        curTest = curTest->next;
    }

    float const secondsElapsed = overallTimer.GetTimeInMs() / 1000.0f;
    reporter.ReportSummary(result.GetTotalTestCount(), result.GetFailedTestCount()+numAbortFails, result.GetFailureCount()+numAbortFails, secondsElapsed);

    return result.GetFailureCount();
}


int RunAllTests()
{
    TestReporterStdout reporter;
    return RunAllTests(reporter, Test::GetTestList(), 0);
}

void AbortTests()
{
    std::cout << std::endl << "Aborting unit tests." << std::endl << std::endl;
    abortTests = true;
}

}
