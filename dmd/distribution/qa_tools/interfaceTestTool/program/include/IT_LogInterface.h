#ifndef IT_LOGINTERFACE_H_HEADER_INCLUDED_BFB1C6B3
#define IT_LOGINTERFACE_H_HEADER_INCLUDED_BFB1C6B3

#include "IT_LogController.h"
#include "IT_CommonDefs.h"
class IT_LogController;
class IT_StateTableInterface;

//##ModelId=3F0770724617
class IT_LogInterface
{
 public:
    	//##ModelId=404E3F1E00AD
	 IT_LogInterface( IT_StateTableInterface * );
    	//##ModelId=404E3F1E0111
    	~IT_LogInterface();

    	//##ModelId=377747374617
    	void	SetVerboseMode( bool flag );
    	//##ModelId=40637E3500E3
	bool	GetVerboseMode();
    	//##ModelId=737250374617
    	void	WriteLog( const char * );

 private:
    	//##ModelId=276737374617
#ifndef UT_P_STUBS_EN
    	IT_LogController  *m_control;
#endif
    	//##ModelId=40804BF403C7
    	IT_LogInterface();
};



#endif /* IT_LOGINTERFACE_H_HEADER_INCLUDED_BFB1C6B3 */
