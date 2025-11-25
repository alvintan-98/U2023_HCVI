#include <unit_test/UTL_UnitTestEutMacros.h>
//#include <UTL_UnitTestUtilities.h>
#include <UTL_ModelInterface.h>

#include<stdio.h>
#include<stdlib.h>
#include<sys/signal.h>
#include <thread>
using namespace std;

#define UNA_FILE "resolverTest.una"


///////////////////////////////////////////////////////////////////////////////
bool PreSetup(void)
{
    return true;
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    UTL_ProcessEvent(UTL_START_TEST_EVENT);
    return true;
}

int main( int argc, char** argv )
{
    int result = UTExternalMainBody( argc, argv, "resolverTestLIB.utso", UNA_FILE, PreSetup, PostSetup);
    return result;
}

