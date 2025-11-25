//Linux Style EOL
#ifndef __HDVI_CSCHDVIDIAGDUTIO__H__
#define __HDVI_CSCHDVIDIAGDUTIO__H__
#include "CSCHDVITaskBase.h"


class CSCHDVIDiagDutIO:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	CSCHDVIDiagDutIO() {}
	~CSCHDVIDiagDutIO() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams(); 

private:
	CSCDMMInterface * m_meter;

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};
#endif //      __HDVI_CSCHDVIDIAGDUTIO__H__
