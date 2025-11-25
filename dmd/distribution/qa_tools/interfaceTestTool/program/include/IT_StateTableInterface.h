#ifndef IT_STATETABLEINTERFACE_H_HEADER_INCLUDED_BFB18F48
#define IT_STATETABLEINTERFACE_H_HEADER_INCLUDED_BFB18F48

#include "IT_StateTableController.h"
#include "IT_CommonDefs.h"
class IT_StateTableController;

//##ModelId=732670734617
class IT_StateTableInterface
{
 public:
    	//##ModelId=4059E831036E
    	IT_StateTableInterface();
    	//##ModelId=404E3F3A01D0
    	~IT_StateTableInterface();

    	//##ModelId=73A974754617
    	void	SetVerboseMode( bool flag );
    	//##ModelId=4058FA4A039C
	bool 	GetVerboseMode();
    	//##ModelId=4058FA4B002C
    	void	SetCurrentTestName( const char * );
    	//##ModelId=4058FA4B0195
	bool	GetCurrentTestName( char * );
	//##ModelId=275077734617
    	void	SetTestResult( const char *, IT_TEST_RESULTS );
    	//##ModelId=4058FE0F03B8
	void	SetTestResult( IT_TEST_RESULTS );
    	//##ModelId=4058FA4C0023
	IT_TEST_RESULTS	GetTestResult( const char * );
    	//##ModelId=4058FA4C018C
	IT_TEST_RESULTS	GetTestResult( int );
    	//##ModelId=4058FA4C02F4
	IT_TEST_RESULTS	GetLastTestResult();
    	//##ModelId=4058FA4C0377
	bool	GetLastTestName( char * );
    	//##ModelId=4058FA4D0007
	int	GetNumberTests();
    	//##ModelId=4059D2BD031B
	void	SetRecoveryFlag( bool );
    	//##ModelId=4084521502D4
	bool	GetRecoveryFlag();
    	//##ModelId=4059D2BD0343
	bool	GetRecoveryState();
    	//##ModelId=40609E290108
	bool	HasTestRun( const char * );
    	//##ModelId=4068BE7B027E
	bool	GetTestName( int, char * );

 private:
    	//##ModelId=754544974617
#ifndef UT_ST_STUBS_EN
#ifndef UT_P_STUBS_EN
    	class IT_StateTableController  m_control;
#endif
#endif
};



#endif /* IT_STATETABLEINTERFACE_H_HEADER_INCLUDED_BFB18F48 */
