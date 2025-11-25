#ifndef IT_PROFILEREADERINTERFACE_H_HEADER_INCLUDED_BFB1AB49
#define IT_PROFILEREADERINTERFACE_H_HEADER_INCLUDED_BFB1AB49

#include "IT_ProfileReaderController.h"
#include "IT_CommonDefs.h"
class IT_ProfileReaderController;

//##ModelId=711761734617
class IT_ProfileReaderInterface
{
 public:
    	//##ModelId=404E416C00D5
    	IT_ProfileReaderInterface();
    	//##ModelId=404E416C0116
    	~IT_ProfileReaderInterface();

    	//##ModelId=3776C7274617
    	bool	SetProfileName( const std::string& );
    	//##ModelId=1720E8734617
    	bool	GetVerboseMode();
    	//##ModelId=274737244617
    	const char	*GetTestName( int );
    	//##ModelId=700C87074617
    	const char	*GetLogfileName();
    	//##ModelId=40587D6202AD
	int	GetNumTests();

 private:
    	//##ModelId=7DEC72734617
#ifndef UT_P_STUBS_EN
    	IT_ProfileReaderController  m_control;
#endif
};

#endif /* IT_PROFILEREADERINTERFACE_H_HEADER_INCLUDED_BFB1AB49 */
