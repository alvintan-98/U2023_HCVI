#ifndef IT_LOGCONTROLLER_H_HEADER_INCLUDED_BFB1F3AB
#define IT_LOGCONTROLLER_H_HEADER_INCLUDED_BFB1F3AB

#include <iostream>
#include <fstream>
#include "IT_CommonDefs.h"
#include "IT_StateTableInterface.h"
class IT_StateTableInterface;

//##ModelId=376720274617
class IT_LogController
{
 public:
    	//##ModelId=404E3F290293
	 IT_LogController( IT_StateTableInterface * );
    	//##ModelId=404E3F290316
    	~IT_LogController();

    	//##ModelId=177757374617
    	void 	SetVerboseMode( bool flag );
    	//##ModelId=40637E35006B
	bool	GetVerboseMode();
    	//##ModelId=774467274617
    	void 	WriteLog( const char * );
    	
 private:
    	//##ModelId=F54437074617
    	char 	m_logName[ 100 ];
    	//##ModelId=F7339E744617
    	bool 	m_verboseMode;
    	//##ModelId=760747374617
    	IT_StateTableInterface  *m_states;

	//##ModelId=40804BF4038A
    	IT_LogController();

    	//##ModelId=720977A74617
    	void	WriteHeader( std::ofstream *log );
    	//##ModelId=472329734617
    	void	WriteData( std::ofstream *log );
};



#endif /* IT_LOGCONTROLLER_H_HEADER_INCLUDED_BFB1F3AB */
