#include <unistd.h>
#include <time.h>
#include "CscDmd.h"

using namespace std;

#define NUM_SIGNALS 19
#define NUM_ELEMS 16
#define MAX_SIGNALS 4096
#define NUM_RES 2
#define MAX_RES 40
#define NUM_SITES 4
#define MAX_SITES 256

//
// signal names
//
char *expectNames[ NUM_SIGNALS ] = { "Sig00",
				     "Sig01",
				     "Sig02",
				     "Sig03",
				     "Sig04",
				     "Sig05",
				     "Sig06",
				     "Sig07",
				     "Sig08",
				     "Sig09",
				     "Sig10",
				     "Sig11",
				     "Sig12",
				     "Sig13",
				     "Sig14",
				     "Sig15",
				     "ALL_INs",
				     "ALL_OUTs",
				     "ALL_PINs" };

char *expectRes[ NUM_RES ] = { "DIG01", "DIG02" };

struct sigAttr
{
	char 		*name;
	unsigned long 	member_count;
	char		**member_names;
	unsigned long	parent_count;
	char		*parent_name;
};

char *in_members[ 8 ] = { "Sig00","Sig02","Sig04","Sig06","Sig08","Sig10","Sig12","Sig14" };
char *out_members[ 8 ] = { "Sig01","Sig03","Sig05","Sig07","Sig09","Sig11","Sig13","Sig15" };
char *pin_members[ 2 ] = { "ALL_INs", "ALL_OUTs" };

struct sigAttr sig00 = { "Sig00",0,NULL,1,"ALL_INs" };
struct sigAttr sig01 = { "Sig01",0,NULL,1,"ALL_OUTs" };
struct sigAttr sig02 = { "Sig02",0,NULL,1,"ALL_INs" };
struct sigAttr sig03 = { "Sig03",0,NULL,1,"ALL_OUTs" };
struct sigAttr sig04 = { "Sig04",0,NULL,1,"ALL_INs" };
struct sigAttr sig05 = { "Sig05",0,NULL,1,"ALL_OUTs" };
struct sigAttr sig06 = { "Sig06",0,NULL,1,"ALL_INs" };
struct sigAttr sig07 = { "Sig07",0,NULL,1,"ALL_OUTs" };
struct sigAttr sig08 = { "Sig08",0,NULL,1,"ALL_INs" };
struct sigAttr sig09 = { "Sig09",0,NULL,1,"ALL_OUTs" };
struct sigAttr sig10 = { "Sig10",0,NULL,1,"ALL_INs" };
struct sigAttr sig11 = { "Sig11",0,NULL,1,"ALL_OUTs" };
struct sigAttr sig12 = { "Sig12",0,NULL,1,"ALL_INs" };
struct sigAttr sig13 = { "Sig13",0,NULL,1,"ALL_OUTs" };
struct sigAttr sig14 = { "Sig14",0,NULL,1,"ALL_INs" };
struct sigAttr sig15 = { "Sig15",0,NULL,1,"ALL_OUTs" };
struct sigAttr all_ins = { "ALL_INs",8,in_members,1,"ALL_PINs" };
struct sigAttr all_outs = { "ALL_OUTs",8,out_members,1,"ALL_PINs" };
struct sigAttr all_pins = { "ALL_PINs",2,pin_members,0,NULL };

struct sigAttr *allAttr[ NUM_SIGNALS ] = { &sig00,
					   &sig01,
					   &sig02,
					   &sig03,
					   &sig04,
					   &sig05,
					   &sig06,
					   &sig07,
					   &sig08,
					   &sig09,
					   &sig10,
					   &sig11,
					   &sig12,
					   &sig13,
					   &sig14,
					   &sig15,
					   &all_ins,
					   &all_outs,
					   &all_pins };
	
//******************************************
//
// Adapted from Kaz's ReadMap
//
//*******************************************
int user_main( void )
{
 int i;
 int j;
 time_t systime;
 systime = time( 0 );
 bool offline = false;

 cout << "SIGMAP_START_TEST\n";

 //
 // open the test log
 //
 ofstream testLog( "sigMap.log" );
 testLog << "SigMap Test Log\n";
 testLog << "===============\n";
 testLog << "Date and Time: " << ctime( &systime ) << "\n";

 //
 // check tester mode
 //
 if( strcmp( getenv( "DMD_TESTER_MODE" ), "offline" ) == 0 )
 {
	 offline = true;
	 testLog << "Offline Mode\n";
 }
 else
 {
	 offline = false;
	 cout << "Online Mode\n";
 }

 //
 // test basic information
 //
 testLog << "\nTesting Basic Information\n";
 testLog << "=========================\n\n";
 testLog << "Testing getSignalCount()\n";
 unsigned long sigCount = cscTester->SignalMap()->getSignalCount();
 if( sigCount != NUM_SIGNALS )
 {
	 testLog << "Read back " << sigCount << " should be " << NUM_SIGNALS << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n\n";

 testLog << "Testing getElementalSignalCount()\n";
 unsigned long elmSigCount  = cscTester->SignalMap()->getElementalSignalCount();
 if( elmSigCount != NUM_ELEMS ) 
 {
	 testLog << "Read back " << elmSigCount << " should be " << NUM_ELEMS << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n\n";

 testLog << "Testing getConfigMaxSignalCount()\n";
 unsigned long cfgSigCount  = cscTester->SignalMap()->getConfigMaxSignalCount();
 if( cfgSigCount != MAX_SIGNALS ) 
 {
	 testLog << "Read back " << cfgSigCount << " should be " << MAX_SIGNALS << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n\n";

 testLog << "Testing getSignalNames()\n";
 vector<string> sigNameList;  
 cscTester->SignalMap()->getSignalNames( sigNameList );
 testLog << "Checking vector size\n";
 if( sigNameList.size() != NUM_SIGNALS )
 {
	 testLog << "Vector size = " << sigNameList.size();
	 testLog << " should be " << NUM_SIGNALS << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Checking signal names\n";
 for( i=0 ; i<NUM_SIGNALS ; i++ )
 {
	 if( strcmp(( sigNameList[ i ]).data(), expectNames[ i ]) != 0 )
	 {
		 testLog << "Read back " << sigNameList[ i ];
		 testLog << " should be " << expectNames[ i ] << "\n";
		 cout << "SIGMAP_FAIL_TEST\n";
		 testLog.close();
		 return( 1 );
	 }
 }
 testLog << "Correct\n\n";

 //
 // for getID() check that all numbers are unique
 //
 testLog << "Checking getID()\n";
 unsigned long id[ NUM_SIGNALS ];
 for( i=0 ; i<NUM_SIGNALS ; i++ )
 {
	 id[ i ] = cscTester->SignalMap()->Signal( expectNames[ i ])->getID();
 }
 for( i=0 ; i<NUM_SIGNALS ; i++ )
 {
	 for( j=i+1 ; j<NUM_SIGNALS ; j++ )
	 {
		if( id[ i ] == id[ j ] )
		{
			testLog << expectNames[ i ] << " and " << expectNames[ j ];
			testLog << " both have an id of " << id[ i ] << "\n";
			testLog << "Test failed\n";
			cout << "SIGMAP_FAIL_TEST\n";
			testLog.close();
			return( 1 );
		}
	 }
 }
 testLog << "Correct\n\n";

 testLog << "Testing getResourceCount()\n";
 unsigned long resCount = cscTester->SignalMap()->getResourceCount();
 if( resCount != NUM_RES )
 {
	 testLog << "Read back " << resCount << " should be " << NUM_RES << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n\n";

 testLog << "Testing getSystemMaxResourceCount()\n";
 unsigned long sysResCount  = cscTester->SignalMap()->getSystemMaxResourceCount();
 if( sysResCount != MAX_RES )
 {
	 testLog << "Read back " << sysResCount << " should be " << MAX_RES << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n\n";

 testLog << "Testing getResourceNames()\n";
 vector<string> resNameList;  
 cscTester->SignalMap()->getResourceNames( resNameList );
 testLog << "Checking vector size\n";
 if( resNameList.size() != NUM_RES )
 {
	 testLog << "Vector size = " << resNameList.size();
	 testLog << " should be " << NUM_RES << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Checking resource names\n";
 for( i=0 ; i<NUM_RES ; i++ )
 {
	 if( strcmp(( resNameList[ i ]).data(), expectRes[ i ]) != 0 )
	 {
		 testLog << "Read back " << resNameList[ i ];
		 testLog << " should be " << expectRes[ i ] << "\n";
		 testLog << "Test failed\n";
		 cout << "SIGMAP_FAIL_TEST\n";
		 testLog.close();
		 return( 1 );
	 }
 }
 testLog << "Correct\n\n";
 
 testLog << "Testing getSiteCount()\n";
 unsigned long siteCount    = cscTester->SignalMap()->getSiteCount();
 if( siteCount != NUM_SITES )
 {
	 testLog << "Readback number sites " << siteCount;
	 testLog << " should be " << NUM_SITES << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n\n";

 testLog << "Testing getConfigMaxSiteCount()\n";
 unsigned long cfgSiteCount = cscTester->SignalMap()->getConfigMaxSiteCount();
 if( cfgSiteCount != MAX_SITES )
 {
	 testLog << "Readback number sites " << cfgSiteCount;
	 testLog << " should be " << MAX_SITES << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n\n";

 testLog << "Testing getSystemMaxSiteCount()\n";
 unsigned long sysSiteCount = cscTester->SignalMap()->getSystemMaxSiteCount();
 if( sysSiteCount != MAX_SITES )
 {
	 testLog << "Readback number sites " << sysSiteCount;
	 testLog << " should be " << MAX_SITES << "\n";
	 testLog << "Test failed\n";
	 cout << "SIGMAP_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n\n";


 testLog << "Testing Signal Attributes\n";
 for( i=0 ; i<sigNameList.size() ; i++ )
 {
	 //
	 // check signal name
	 //
	 if( strcmp(( sigNameList[ i ]).data(), ( allAttr[ i ])->name ) != 0 )
	 {
		 testLog << "Readback signal name " << sigNameList[ i ];
		 testLog << " should be " << ( allAttr[ i ])->name << "\n";
		 testLog << "Test failed\n";
		 cout << "SIGMAP_FAIL_TEST\n";
		 testLog.close();
		 return( 1 );
	 }
	 //
	 // check number of members
	 //
	 unsigned long memberCount = cscTester->SignalMap()->Signal( sigNameList[ i ])->getMemberCount();
	 if( memberCount != ( allAttr[ i ])->member_count )
	 {
		 testLog << "For " << sigNameList[ i ] << " readback member count " << memberCount;
		 testLog << " should be " << ( allAttr[ i ])->member_count << "\n";
		 testLog << "Test failed\n";
		 cout << "SIGMAP_FAIL_TEST\n";
		 testLog.close();
		 return( 1 );
	 }
	 //
	 // check member names
	 //
	 if( memberCount > 0 )
	 {
      		 vector<string> memberNames;  
		 cscTester->SignalMap()->Signal( sigNameList[ i ])->getMemberNames( memberNames );
		 for( j=0 ; j<memberCount ; j++ )
		 {
			 if( strcmp(( memberNames[ j ]).data(), ( allAttr[ i ])->member_names[ j ]) != 0 )
			 {
				 testLog << "For " << sigNameList[ i ] << " readback member ";
				 testLog << memberNames[ j ] << " should be ";
				 testLog << ( allAttr[ i ])->member_names[ j ] << "\n";
				 testLog << "Test failed\n";
		 		 cout << "SIGMAP_FAIL_TEST\n";
		 		 testLog.close();
		 		 return( 1 );
			 }
		 }
	 }
	 //
	 // check parent count
	 //
	 unsigned long groupCount = cscTester->SignalMap()->Signal( sigNameList[ i ])->getContainingGroupCount();
	 if( groupCount != ( allAttr[ i ])->parent_count )
	 {
		 testLog << "For " << sigNameList[ i ] << " readback parent count " << groupCount;
		 testLog << " should be " << ( allAttr[ i ])->parent_count << "\n";
		 testLog << "Test failed\n";
		 cout << "SIGMAP_FAIL_TEST\n";
		 testLog.close();
		 return( 1 );
	 }
         vector<string> groupNames;   
	 cscTester->SignalMap()->Signal( sigNameList[ i ])->getContainingGroupNames( groupNames );
	 //if(
	 //
	 // check parent name
	 //
 }
 testLog << "Correct\n\n";

 //***************************************************************
    // getSignalNames
    for (i=0; i<sigNameList.size(); ++i) {
      string theSig = sigNameList[i];
int m;
      // Obtain per signal information
      vector<string> groupNames;   cscTester->SignalMap()->Signal( theSig )->getContainingGroupNames( groupNames );
      unsigned long groupCount   = cscTester->SignalMap()->Signal( theSig )->getContainingGroupCount();
      if (groupCount==0) {
        testLog << "\t\tHas no containing groups" << endl;
      } else {
        testLog << "\t\tHas " << groupCount << " parent(s)" << endl;
        for (m=0; m<groupCount; ++m) {
          testLog << "\t\tParent " << m << ":" << groupNames[m] << endl;
        }
      }
        

      int s;
      for (s=0; s<siteCount; s++) {
        vector<string> resNames;     cscTester->SignalMap()->Signal( theSig )->getResourceNames( s, resNames );
        int r;
        for (r=0; r<resNames.size(); r++) {
          vector<unsigned long> chanNums;     cscTester->SignalMap()->Signal( theSig )->getChannelNumbers( s, resNames[r], chanNums );
          int c;
          for (c=0; c<chanNums.size(); c++) {
            testLog << "Site: " << s << " Res: " << resNames[r] << " Chan: " << chanNums[c] << endl;
          }
        }
      }
    }

    testLog << endl;

    ////// Resources //////////////////////////////////////////////
    // getSystemMaxResourceCount
    testLog << "Number of resources this system can handle .... : " << sysResCount << endl;

    // getResourceCount
    testLog << "Number of resources defined ................... : " << resCount << endl;

    // getResourceNames
    for (i=0; i<resNameList.size(); ++i) {
      testLog << "\t" << i << ": \t\"" << resNameList[i] << "\""
           << " Type=\"" << cscTester->SignalMap()->Resource( resNameList[i] )->getInstrumentType() << "\""
	   << " Module=" << cscTester->SignalMap()->Resource( resNameList[i] )->getChassisNumber()
	   << " Slot="   << cscTester->SignalMap()->Resource( resNameList[i] )->getSlotNumber() << endl;
    }

    testLog << endl;

    ////// Site //////////////////////////////////////////////
    // getSystemMaxSiteCount
    testLog << "Number of sites this system can handle ......... : " << sysSiteCount << endl;

    // getConfigMaxSiteCount
    testLog << "Number of sites this configuration can handle .. : " << cfgSiteCount << endl;

    // getSiteCount
    testLog << "Number of sites defined ........................ : " << resCount << endl;

    testLog << endl;

    /////////// All Done ///////////////////////////////////
    testLog << "ReadMapping test ... Finished" << endl;
    
    //*******************************************************************
 testLog << "\nTest Passed\n";
 testLog.close();
    
 cout << "SIGMAP_PASS_TEST\n";

 return( 0 );
}
