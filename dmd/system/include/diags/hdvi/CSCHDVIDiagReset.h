//Linux Style EOL
#ifndef __HDVI_RESET_DIAGNOSTIC_TASKS__H__
#define __HDVI_RESET_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class HDVIDiagPowerupReset:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagPowerupReset() {}
	~HDVIDiagPowerupReset() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

class HDVIDiagSoftwareReset:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagSoftwareReset() {}
	~HDVIDiagSoftwareReset() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //__HDVI_RESET_DIAGNOSTIC_TASKS__H__
