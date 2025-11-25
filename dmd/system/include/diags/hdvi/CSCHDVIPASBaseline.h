//Linux Style EOL
#ifndef __HDVI_PASBASELINE_DIAGNOSTIC_TASKS__H__
#define __HDVI_PASBASELINE_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class CheckPASBaseline:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	CheckPASBaseline() {}
	~CheckPASBaseline() {}
// Overrided:
	virtual void registerTask()	{}

	virtual bool test();
	virtual void UpdateCharParams();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_PASBASELINE_DIAGNOSTIC_TASKS__H__
