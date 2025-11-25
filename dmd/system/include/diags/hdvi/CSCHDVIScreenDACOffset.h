#ifndef __HDVI_CSCHDVISCREENDACOFFSET__H__
#define __HDVI_CSCHDVISCREENDACOFFSET__H__

#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class CSCHDVIScreenDACOffset:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	CSCHDVIScreenDACOffset() {}
	~CSCHDVIScreenDACOffset() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams();
private:
	CSCDMMInterface * m_meter;

	bool test_ramp(const unsigned int rampstart);

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_CSCHDVISCREENDACOFFSET__H__
