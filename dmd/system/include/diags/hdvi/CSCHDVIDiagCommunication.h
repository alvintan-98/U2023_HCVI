//Linux Style EOL
#ifndef __HDVI_COMMUNICATION_DIAGNOSTIC_TASKS__H__
#define __HDVI_COMMUNICATION_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class HDVIDiagRecordTemperature:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagRecordTemperature() {}
	~HDVIDiagRecordTemperature() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams();
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

class HDVIDiagCharacterizeTemperature:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagCharacterizeTemperature() {}
	~HDVIDiagCharacterizeTemperature() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams();
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

class HDVIDiagCheckLocalBus:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagCheckLocalBus() {}
	~HDVIDiagCheckLocalBus() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams();
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

class HDVIDiagCheckHighspeedBus:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	HDVIDiagCheckHighspeedBus() {}
	~HDVIDiagCheckHighspeedBus() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams();
	bool checkBurst();
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

class HDVIDiagCheckJupiter:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	HDVIDiagCheckJupiter() {}
	~HDVIDiagCheckJupiter() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams();
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

class HDVIDiagCheckPAS:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	HDVIDiagCheckPAS() {}
	~HDVIDiagCheckPAS() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_COMMUNICATION_DIAGNOSTIC_TASKS__H__
