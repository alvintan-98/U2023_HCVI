//Linux Style EOL
#ifndef __HDVI_CSCHDVICLEANUP__H__
#define __HDVI_CSCHDVICLEANUP__H__
#include "CSCHDVITaskBase.h"


class CSCHDVICleanUp:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	CSCHDVICleanUp();
	~CSCHDVICleanUp() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams(); 

private:
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_CSCHDVICLEANUP__H__
