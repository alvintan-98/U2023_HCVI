#ifndef IT_PROGRAMCONTROLLER_H_HEADER_INCLUDED_BFB1F5D9
#define IT_PROGRAMCONTROLLER_H_HEADER_INCLUDED_BFB1F5D9

#include "IT_StateTableInterface.h"
#include "IT_ExecutionTableInterface.h"
#include "IT_ProfileReaderInterface.h"
#include "IT_LogInterface.h"
#include "IT_CommonDefs.h"
class IT_StateTableInterface;
class IT_ProfileReaderInterface;
class IT_LogInterface;
class IT_ExecutionTableInterface;

//##ModelId=574757374617
class IT_ProgramController
{
 public:
    	//##ModelId=404E3F0D012A
    	IT_ProgramController( IT_ProfileReaderInterface *,
		       		IT_ExecutionTableInterface *,
				IT_LogInterface *,
				IT_StateTableInterface * );
    	//##ModelId=404E3F0D01C0
    	~IT_ProgramController();

    	//##ModelId=373750174617
    	bool	Start( const std::string& profileName );

 private:
    	//##ModelId=746575754617
    	class IT_StateTableInterface  		*m_states;
    	//##ModelId=26777A724617
    	class IT_ProfileReaderInterface 	*m_profile;
    	//##ModelId=172574744617
    	class IT_LogInterface 			*m_log;
    	//##ModelId=B73747724617
    	class IT_ExecutionTableInterface 	*m_execTable;
    	//##ModelId=737561734617
    	bool 	m_verboseMode;

    	//##ModelId=40804BF5007F
    	IT_ProgramController();

    	//##ModelId=074747474617
    	void	SetVerboseMode( bool flag );
    	//##ModelId=472757564617
    	void	CheckStateRecovery();
    	//##ModelId=676377204617
    	void	RunTests();
    	//##ModelId=3724A7274617
    	void	RunOneTest();
    	//##ModelId=276257774617
    	void	CheckPrecursor();
    	//##ModelId=757113704617
    	void	ExecuteTest();
    	//##ModelId=737364714617
    	void	RunPrecursors();
    	//##ModelId=372447374617
    	void	CleanUp();
};



#endif /* IT_PROGRAMCONTROLLER_H_HEADER_INCLUDED_BFB1F5D9 */
