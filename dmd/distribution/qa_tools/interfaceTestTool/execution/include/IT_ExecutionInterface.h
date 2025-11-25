#ifndef IT_EXECUTIONINTERFACE_H_HEADER_INCLUDED_BFB1A7B9
#define IT_EXECUTIONINTERFACE_H_HEADER_INCLUDED_BFB1A7B9

#include "IT_ExecutionController.h"
class IT_ExecutionController;

//##ModelId=347775774617
class IT_ExecutionInterface
{
 public:
    	//##ModelId=404E3E6E00EC
    	IT_ExecutionInterface( const char * );
    	//##ModelId=404E3E6E011E
    	~IT_ExecutionInterface();

    	//##ModelId=760747374617
    	void	RunTest();
    //##ModelId=409AB2A50127
	const char	*GetFailMessage( int );

 private:
    	//##ModelId=17CB72734617
    	IT_ExecutionController  *m_exec;

    //##ModelId=409AB2A50145
    	IT_ExecutionInterface();
};



#endif /* IT_EXECUTIONINTERFACE_H_HEADER_INCLUDED_BFB1A7B9 */
