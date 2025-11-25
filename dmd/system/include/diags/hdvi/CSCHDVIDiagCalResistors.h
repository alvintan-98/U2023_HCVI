//Linux Style EOL
#ifndef __HDVI_CALRESISTOR_DIAGNOSTIC_TASKS__H__
#define __HDVI_CALRESISTOR_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class HDVIDiagCalResistor:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagCalResistor() {}
	~HDVIDiagCalResistor() {}
// Overrided:
	virtual void registerTask() {}
	virtual bool test();
	virtual void UpdateCharParams();
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();

private:
	double m_resTrace, m_resRelay, m_resAccuracy;
};

#endif //      __HDVI_CALRESISTOR_DIAGNOSTIC_TASKS__H__
