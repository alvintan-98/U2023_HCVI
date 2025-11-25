//Linux Style EOL
#ifndef __HDVI_RELAYMATRIX_DIAGNOSTIC_TASKS__H__
#define __HDVI_RELAYMATRIX_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class HDVIDiagVISRelayMatrix:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagVISRelayMatrix() {}
	~HDVIDiagVISRelayMatrix() {}
// Overrided:
	virtual void registerTask() {}
	virtual bool test();
	virtual void UpdateCharParams();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};


#endif //      __HDVI_RELAYMATRIX_DIAGNOSTIC_TASKS__H__
