#include "CscDmd.h"

using namespace std;

//******************************************
//
// User Main Program
// 
//*******************************************
int user_main( void )
{
#if 0
 cscTester->createTiming( "myTiming" );

 // 
 // test timing size and names
 //
 vector<string> timingNames;
 cscTester->getTimingNames( timingNames );
 if( timingNames.size() != 1 )
 {
	return( 1 );
 }

 if( strcmp(( timingNames[ 0 ]).data(), "myTiming" ) != 0 )
 {
	return( 1 );
 }

 cscTester->Timing( "myTiming" )->createWft( "myWft" );
 
 vector<string> wftNames;
 cscTester->Timing( "myTiming" )->getWftNames( wftNames );
 if( wftNames.size() != 1 )
 {
	return( 1 );
 }
 if( strcmp(( wftNames[ 0 ]).data(), "myWft" ) != 0 )
 {
	return( 1 );
 }	
 //
 // remove waveform tables
 // 
 cscTester->Timing( "myTiming" )->removeWft( "myWft" );

 cscTester->removeTiming( "myTiming" );
#endif
 return( 0 );
}
