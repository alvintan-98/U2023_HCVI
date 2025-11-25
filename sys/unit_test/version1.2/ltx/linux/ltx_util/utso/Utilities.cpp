
#include <unit_test/UnitTest++.h>
#include <unit_test/LtxUnitTestReporter.h>

//
// Diana, 5/2012
// I added this directory/file as part of SPR142425, Third Party work in UnitTest
// Framework so that I could  move the mody for this function out of LtxUtso.h so I
// don't have to expose the LtxUnitTestReporter.
// The utso don't link with any of the other LtxUnitTest libraries, and I really
// didn't want to add linking with them. So I made this new library for the utso's to
// link with.
//
extern "C" 
{
   int RunHardwareUT( void )
   {
      LtxUnitTestReporter reporter;
      return UnitTest::RunAllTests(reporter, UnitTest::Test::GetTestList(), NULL);
   }
}



#include <UTLErrorHandlerSA.hxx>
void SetUnitTestCheckAdvisory(bool check)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(check);
}


void UTErrorLog_SetUnitTestDetails(const char *TestName, const char *SuiteName, 
                                   const char *SourceName, int LineNumber)
{
  UTL_ErrorLog::instance()->SetUnitTestDetails(TestName, SuiteName, 
                                               SourceName, LineNumber);
}

void UTErrorLog_PushLog(const char *filename)
{
  UTL_ErrorLog *errLog = UTL_ErrorLog::instance()->PushLog();
  errLog->SetFileName(filename);
}

void UTErrorLog_PopLog()
{
  UTL_ErrorLog::instance()->PopLog();
}

