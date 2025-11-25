#ifndef IT_EXECUTIONTABLEINTERFACE_H_HEADER_INCLUDED_BFB1E2A9
#define IT_EXECUTIONTABLEINTERFACE_H_HEADER_INCLUDED_BFB1E2A9

#include "IT_ExecutionTableController.h"
#include "IT_CommonDefs.h"
class IT_ExecutionTableController;

//##ModelId=276647474617
class IT_ExecutionTableInterface
{
 public:
    	//##ModelId=404E4182023D
    	IT_ExecutionTableInterface();
    	//##ModelId=404E4182027E
    	~IT_ExecutionTableInterface();

    	//##ModelId=473254734617
    	void	GetPrecursor();
    	//##ModelId=4703297A4617
    	void	SetVerboseMode( bool flag );
    	//##ModelId=404FC26303E2
	const char	*GetPrecursor( int );
    	//##ModelId=404FC264007C
	const char	*GetPrecursor( const char * );
    	//##ModelId=404FC26400FE
	IT_TEST_RESULTS	ExecuteTest( int );
    	//##ModelId=404FC2640181
	IT_TEST_RESULTS	ExecuteTest( const char * );
    	//##ModelId=404FC2640203
	const char 	*GetTestName( int );
    	//##ModelId=404FC264028F
	int	FindTest( const char * );
    	//##ModelId=404FC2640311
	const char	*GetAPIList( int );
    	//##ModelId=404FC2640393
	const char	*GetAPIList( const char * );
    	//##ModelId=404FC5F7000A
	int	GetTableSize();

 private:
    	//##ModelId=307677214617
#ifndef UT_P_STUBS_EN
    	IT_ExecutionTableController  m_control;
#endif
};



#endif /* IT_EXECUTIONTABLEINTERFACE_H_HEADER_INCLUDED_BFB1E2A9 */
