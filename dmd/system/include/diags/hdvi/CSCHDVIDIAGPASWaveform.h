//Linux Style EOL
#ifndef __HDVI_PASWAVEFORM_DIAGNOSTIC_TASKS__H__
#define __HDVI_PASWAVEFORM_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class HDVIDiagPASWaveform:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	HDVIDiagPASWaveform() {}
	~HDVIDiagPASWaveform() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams(); //SMC+ support

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_PASWAVEFORM_DIAGNOSTIC_TASKS__H__
