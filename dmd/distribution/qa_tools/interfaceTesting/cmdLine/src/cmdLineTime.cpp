#include "CscDmd.h"

using namespace std;

int
user_main( void )
{
 cscTester->Timing( "def" );
 cscTester->Timing( "def" )->Wft( "one" );

 cout << "CMDLINE_SETUP_COMPLETE\n";

 return( 0 );
}
