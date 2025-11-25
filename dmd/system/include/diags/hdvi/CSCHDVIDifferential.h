//Linux Style EOL
#ifndef __HDVI_CSCHDVIDIFF__H__
#define __HDVI_CSCHDVIDIFF__H__
#include "CSCHDVITaskBase.h"


// Revision: $Rev: 855 $



class CSCHDVIDifferential:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	CSCHDVIDifferential() {}
	~CSCHDVIDifferential() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams(); 
private:
	bool Measure_Diff(int iChannel);

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};


#endif 
