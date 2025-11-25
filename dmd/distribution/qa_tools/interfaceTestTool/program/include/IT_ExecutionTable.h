#ifndef IT_EXECUTIONTABLE_H_HEADER_INCLUDED_BFB1ACCF
#define IT_EXECUTIONTABLE_H_HEADER_INCLUDED_BFB1ACCF

#include "IT_APITests.h"
#include "IT_CommonDefs.h"

//##ModelId=4050F1330009
typedef IT_TEST_RESULTS ( IT_APITests::* ptr_mem )( bool, bool );

//##ModelId=573727274617
class IT_ExecutionTableElement
{
 public:
 	//##ModelId=404E41C902EB
 	IT_ExecutionTableElement();
 	//##ModelId=404E41C9031D
 	~IT_ExecutionTableElement();

 	//##ModelId=730737474617
 	const char *GetTestName();
	//##ModelId=404E61C702B2
	IT_TEST_RESULTS ExecuteTest( bool );
	//##ModelId=404E61CE01C2
	const char *GetPrecursorName();
    	//##ModelId=404E75020204
	void SetTest( const char *, const char *, const char *, IT_APITests *, ptr_mem );
    	//##ModelId=404F88DD0241
    	const char	*GetAPIList();


 private:
	//##ModelId=404E616F02C9
	char 	*m_testName;
    	//##ModelId=4051D2040054
	IT_APITests	*m_tests;
	//##ModelId=404E61770285
	ptr_mem	m_func;
	//##ModelId=404E6182024E
	char 	*m_precursorName;
    	//##ModelId=404F88C80021
    	char 	*m_apiList;

};



#endif /* IT_EXECUTIONTABLE_H_HEADER_INCLUDED_BFB1ACCF */
