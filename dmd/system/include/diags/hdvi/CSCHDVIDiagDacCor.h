//Linux Style EOL
#ifndef __HDVI_DACCORCHECK_DIAGNOSTIC_TASKS__H__
#define __HDVI_DACCORCHECK_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class HDVIDiagDacCor:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagDacCor() {}
	~HDVIDiagDacCor() {}
// Overrided:
	virtual void registerTask()	{}
	virtual bool test();
	virtual void UpdateCharParams();

private:
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_ADCCHECK_DIAGNOSTIC_TASKS__H__
