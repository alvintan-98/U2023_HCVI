//Linux Style EOL
#ifndef __HDVI_SRAM_DIAGNOSTIC_TASKS__H__
#define __HDVI_SRAM_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class HDVIDiagSRAM:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagSRAM() {}
	~HDVIDiagSRAM() {}
// Overrided:
	virtual void registerTask() {}
	virtual bool test();
	virtual void UpdateCharParams();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

class HDVIDiagFLASH:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	HDVIDiagFLASH() {}
	~HDVIDiagFLASH() {}
// Overrided:
	virtual void registerTask() {}
	virtual bool test();
	virtual void UpdateCharParams();
private:
	bool eraseFlash(int membank);

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_SRAM_DIAGNOSTIC_TASKS__H__
