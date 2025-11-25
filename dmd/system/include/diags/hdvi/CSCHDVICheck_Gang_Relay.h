//Linux Style EOL
#ifndef __HDVI_GANGINGRELAYS_DIAGNOSTIC_TASKS__H__
#define __HDVI_GANGINGRELAYS_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class Check_Gang_Relay:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	Check_Gang_Relay(){}
	~Check_Gang_Relay() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams(); 

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_GANGINGRELAYS_DIAGNOSTIC_TASKS__H__
