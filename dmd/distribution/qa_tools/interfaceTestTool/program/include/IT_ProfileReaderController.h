#ifndef IT_PROFILEREADERCONTROLLER_H_HEADER_INCLUDED_BFB1808D
#define IT_PROFILEREADERCONTROLLER_H_HEADER_INCLUDED_BFB1808D

#include <iostream>
#include <fstream>
#include <string>
#include "IT_CommonDefs.h"

//##ModelId=405881DA03E5
enum	IT_PRCStatus
{
	PR_FAIL,
	PR_PASS
};

//##ModelId=1E7972734617
class IT_ProfileReaderController
{
 public:
    	//##ModelId=404E415B016A
    	IT_ProfileReaderController();
    	//##ModelId=404E415B019E
    	~IT_ProfileReaderController();

    	//##ModelId=720C872B4617
    	bool	SetProfileName( const std::string& );
    	//##ModelId=7727737C4617
    	bool	GetVerboseMode();
    	//##ModelId=757071774617
    	const char	*GetTestName( int );
    	//##ModelId=7C7776704617
    	const char	*GetLogfileName();
    	//##ModelId=40587D620271
	int	GetNumTests();

 private:
    	//##ModelId=405881DB00A7
	IT_PRCStatus	GetData( const char *, char * );
    	//##ModelId=405881DB01AB
	IT_PRCStatus	GetData( const char *, int * );
    	//##ModelId=405881DB02A5
	IT_PRCStatus	GetData( const char *, bool * );
    	//##ModelId=4058B53C0356
	char	m_returnChar[ 100 ];
    	//##ModelId=407C6EB80191
	std::string	m_profileName;
};

#endif /* IT_PROFILEREADERCONTROLLER_H_HEADER_INCLUDED_BFB1808D */
