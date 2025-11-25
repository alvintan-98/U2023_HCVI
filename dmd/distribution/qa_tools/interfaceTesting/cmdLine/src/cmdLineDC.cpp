#include "CscDmd.h"

using namespace std;

int
user_main( void )
{
 CSCDCLevelsInterface* myDCs = cscTester->createDCLevels( "myDCs" );

 cout << "CMDLINE_SETUP_COMPLETE\n";

 return( 0 );
}
