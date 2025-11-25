#ifndef __HDVI_SHADOW_DIAGNOSTIC_TASKS__H__
#define __HDVI_SHADOW_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class HDVIDiagShadows:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagShadows() {}
	~HDVIDiagShadows() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	void MeasureAndLog(double expected);
	void DumpRegs();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_SHADOW_DIAGNOSTIC_TASKS__H__
