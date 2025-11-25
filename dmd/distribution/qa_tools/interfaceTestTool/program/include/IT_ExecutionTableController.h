#ifndef IT_EXECUTIONTABLECONTROLLER_H_HEADER_INCLUDED_BFB1C009
#define IT_EXECUTIONTABLECONTROLLER_H_HEADER_INCLUDED_BFB1C009

#include "IT_ExecutionTable.h"
#include "IT_APITests.h"
#include "IT_CommonDefs.h"

//##ModelId=270647574617
class IT_ExecutionTableController
{
 public:
	//##ModelId=404E41AA00A1
	IT_ExecutionTableController();
	//##ModelId=404E41AA00D5
	~IT_ExecutionTableController();

	//##ModelId=727046734617
	void SetVerboseMode( bool );
	//##ModelId=275D75474617
	const char 	*GetPrecursor( int );
    	//##ModelId=404E7BD903DC
	const char 	*GetPrecursor( const char * );
    	//##ModelId=404E7BDA017B
	IT_TEST_RESULTS ExecuteTest( int );
    	//##ModelId=404E7BDA02F7
	IT_TEST_RESULTS ExecuteTest( const char * );
    	//##ModelId=404E7BDB00A0
	const char *GetTestName( int );
    	//##ModelId=404E7BDB0230
	int FindTest( const char * );
    	//##ModelId=404FC26301F7
	const char	*GetAPIList( int );
    	//##ModelId=404FC2630298
	const char	*GetAPIList( const char * );
    	//##ModelId=404FC5F60352
	int	GetTableSize();

 private:
	//##ModelId=700788724617
	bool m_verboseMode;
	//##ModelId=730675734617
	IT_ExecutionTableElement m_table[ 1000 ];
    	//##ModelId=40804BFF0232
	IT_APITests m_tests;
    	//##ModelId=4050E13802BC
	int	m_tableSize;

	//##ModelId=7777772D4617
	void 	Initialize();
    	//##ModelId=4050DF4C0396
	void	SetTableElement( const char*, 
				 const char *, 
				 const char *, 
				 ptr_mem );
};



#endif /* IT_EXECUTIONTABLECONTROLLER_H_HEADER_INCLUDED_BFB1C009 */
