#ifndef IT_PROGRAMINTERFACE_H_HEADER_INCLUDED_BFB1B69D
#define IT_PROGRAMINTERFACE_H_HEADER_INCLUDED_BFB1B69D

#include "IT_ProgramController.h"
#include "IT_ProfileReaderInterface.h"
#include "IT_ExecutionTableInterface.h"
#include "IT_LogInterface.h"
#include "IT_StateTableInterface.h"
#include "IT_CommonDefs.h"

class IT_ProgramController;
class IT_ProfileReaderInterface;
class IT_ExecutionTableInterface;
class IT_LogInterface;
class IT_StateTableInterface;

//##ModelId=175060704617
class IT_ProgramInterface
{
 public:
    	//##ModelId=404E3EF50189
    	IT_ProgramInterface( IT_ProfileReaderInterface *,
		      		IT_ExecutionTableInterface *,
				IT_LogInterface *,
				IT_StateTableInterface * );
    	//##ModelId=404E3EF50201
    	~IT_ProgramInterface();

    	//##ModelId=037774774617
    	bool	Start( const std::string& profileName );

 private:
    	//##ModelId=720788564617
    	IT_ProgramController  *m_control;
	
    	//##ModelId=40804BF500E3
    	IT_ProgramInterface();
};



#endif /* IT_PROGRAMINTERFACE_H_HEADER_INCLUDED_BFB1B69D */
