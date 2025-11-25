#ifndef __HDVI_SR_OUT_CHECK_DIAGNOSTIC_TASKS__H__
#define __HDVI_SR_OUT_CHECK_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class CSCHDVISROutCheck:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	CSCHDVISROutCheck() {}
	~CSCHDVISROutCheck() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams();

private:
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};


#endif //      __HDVI_SR_OUT_CHECK_DIAGNOSTIC_TASKS__H__
