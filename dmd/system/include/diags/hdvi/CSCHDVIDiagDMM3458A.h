//Linux Style EOL
#ifndef __HDVI_DMM3458A_DIAGNOSTIC_TASKS__H__
#define __HDVI_DMM3458A_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class HDVIDiagDMM3458A:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagDMM3458A() {m_Meter = NULL;}
	~HDVIDiagDMM3458A() {}
// Overrided:
	virtual void registerTask() {}
	virtual bool test();
	virtual void UpdateCharParams(); 

private:
	CSCDMMInterface* m_Meter;
	bool checkErrors();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_DMM3458A_DIAGNOSTIC_TASKS__H__
