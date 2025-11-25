#ifndef IT_STATETABLECONTROLLER_H_HEADER_INCLUDED_BFB18389
#define IT_STATETABLECONTROLLER_H_HEADER_INCLUDED_BFB18389
//
// Because of problems with i/o files in linux, two files are
// written here, one for test results and one for control parameters
// 

#include <iostream>
#include <fstream>
#include "IT_CommonDefs.h"

#define CTRL_FILE 	"ITT_Ctrl"
#define TEST_RESULTS 	"ITT_TestResults"
#define	CURRENT_TEST	"CURRENT_TEST:"
#define	RECOVERY_FLAG	"RECOVERY_FLAG:"
#define VERBOSE_MODE	"VERBOSE_MODE:"
#define NO_TEST		"no_test"

//##ModelId=272107574617
class IT_StateTableController
{
 public:
    	//##ModelId=4059E83102CE
    	IT_StateTableController();
    	//##ModelId=404E3F45030C
    	~IT_StateTableController();

    	//##ModelId=047237974617
    	void	SetVerboseMode( bool );
    	//##ModelId=4058FA4701E9
	bool 	GetVerboseMode();
    	//##ModelId=4058FA47029E
	void	SetCurrentTestName( const char * );
    	//##ModelId=4058FA48005A
	bool	GetCurrentTestName( char * );
    	//##ModelId=237374764617
    	void	SetTestResult( const char *, IT_TEST_RESULTS );
    	//##ModelId=4058FE0F020A
	void	SetTestResult( IT_TEST_RESULTS );
    	//##ModelId=4058FA4802DB
	IT_TEST_RESULTS	GetTestResult( const char * );
    	//##ModelId=4058FA490065
	IT_TEST_RESULTS GetTestResult( int );
    	//##ModelId=4058FA490200
	IT_TEST_RESULTS GetLastTestResult();
    	//##ModelId=4058FA490296
	bool	GetLastTestName( char * );
    	//##ModelId=4058FA490318
	int	GetNumberTests();
    	//##ModelId=4059D2BD02B6
	void    SetRecoveryFlag( bool );
    	//##ModelId=4059D2BD02E8
	bool    GetRecoveryState();
    	//##ModelId=4061D14802BE
	bool	GetRecoveryFlag();
    	//##ModelId=40609E28028D
	bool	HasTestRun( const char * );
    	//##ModelId=4068BE7B01CA
	bool	GetTestName( int i, char * );

 private:
    	//##ModelId=4060AC63013D
	void	writeCtrl( const char *, bool, bool );
    	//##ModelId=40609E290004
	void	init();
    	//##ModelId=40609E280388
	int	findTest( const char * );
    	//##ModelId=4072F5960399
	bool	segFault( const char * );
};



#endif /* IT_STATETABLECONTROLLER_H_HEADER_INCLUDED_BFB18389 */
