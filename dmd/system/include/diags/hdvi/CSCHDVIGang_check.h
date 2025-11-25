//Linux Style EOL
#ifndef __HDVI_GANGCHECK_DIAGNOSTIC_TASKS__H__
#define __HDVI_GANGCHECK_DIAGNOSTIC_TASKS__H__
#include "CSCHDVIVerifyTaskBase.h"

// Revision: $Rev: 879 $

class Gang_Check_Diagnostics:
	public CSCHDVIVerifyTaskBase
{
 public:
// Construction/destruction
	Gang_Check_Diagnostics();
	~Gang_Check_Diagnostics() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams();

	bool testGanging(int SigNo,int GangCnt);

	vector<double> NullMiIr0(int iChannel);

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_GANGCHECK_DIAGNOSTIC_TASKS__H__
