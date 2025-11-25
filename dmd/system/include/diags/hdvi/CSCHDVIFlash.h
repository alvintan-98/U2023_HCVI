//Linux Style EOL
#ifndef __HDVI_FLASH_DIAGNOSTIC_TASKS__H__
#define __HDVI_FLASH_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class Flash_Diagnostics:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	Flash_Diagnostics() {}
	~Flash_Diagnostics() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams(); 

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_FLASH_DIAGNOSTIC_TASKS__H__
