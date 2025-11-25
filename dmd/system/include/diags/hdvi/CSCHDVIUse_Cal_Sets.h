//Linux Style EOL
#ifndef __HDVI_CALUSAGE_DIAGNOSTIC_TASKS__H__
#define __HDVI_CALUSAGE_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class Cal_Usage_Diagnostics:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	Cal_Usage_Diagnostics() {}
	~Cal_Usage_Diagnostics() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams(); 

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};


#endif //      __HDVI_CALUSAGE_DIAGNOSTIC_TASKS__H__
