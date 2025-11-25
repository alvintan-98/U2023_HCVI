//Linux Style EOL
#ifndef __HDVI_ALARMCHECK_DIAGNOSTIC_TASKS__H__
#define __HDVI_ALARMCHECK_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

//#define BI_TRG_ADD  0x400
//#define BI_TRG_DAT  0x800
//#define BI_TRG_BKPL 0x148
//#define BI_TRG_ARM  0x148

class Alarm_Check_Diagnostics:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	Alarm_Check_Diagnostics() {}
	~Alarm_Check_Diagnostics() {}
// Overrided:
	virtual void registerTask() {}
	virtual bool test();
	virtual void UpdateCharParams();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_ALARMCHECK_DIAGNOSTIC_TASKS__H__
