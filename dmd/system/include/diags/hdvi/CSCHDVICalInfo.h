//Linux Style EOL
#ifndef __CSHDVICalInfo__H__
#define __CSHDVICalInfo__H__
/***************************************************************************************
 **	 _    _ _______      _______    _____      _ _ _               _   _
 **	| |  | |  __ \ \    / /_   _|  / ____|    | (_) |             | | (_)
 **	| |__| | |  | \ \  / /  | |   | |     __ _| |_| |__  _ __ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |   | |    / _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_  | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|  \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|
 **
 **
 **	FILE:		CSHDVICalInfo.h
 **	DESCRIPTION:	Declaration of HDVI Calibration
 **	COPYRIGHTS:	(c)2008 www.salland.com
 **
 ***************************************************************************************/

/* Revision History
 *
 * Aug 25th 2008, NAC: Created
 *
 * Revision: $Rev: 844 $
 * End revision history */

#include "CSCHDVICalibrationTaskBase.h"

class CSHDVICalInfo:
	public CSCHDVICalibrationTaskBase
{
 public:
// Construction/destruction
	CSHDVICalInfo()
	{
		CSCHDVITaskBase::disableBoardsParallel();
	}

	~CSHDVICalInfo() {}
	virtual void registerTask() = 0;
	virtual bool test() = 0;

protected:
	std::string getBuildDate();
	std::string getBuildTime();
	csc::UINT32 getVersion();
	bool saveCalDataToFile(const std::string & calFile, const std::string & serialNum);
	bool loadCalDataFromFile(const std::string & calFile, const std::string & serialNum);
 };


class CSHDVIDumpCalibrationSet:
	public CSHDVICalInfo
{
public:
// Construction/destruction
	CSHDVIDumpCalibrationSet()
	{
		CSCHDVITaskBase::disableBoardsParallel();
	}
	~CSHDVIDumpCalibrationSet() {}
// Overrided:
	virtual void registerTask() {}
	virtual bool test();
	virtual void UpdateCharParams();
};

class CSHDVILoadCalibrationSet:
	public CSHDVICalInfo
{
public:
// Construction/destruction
	CSHDVILoadCalibrationSet()
	{
		CSCHDVITaskBase::disableBoardsParallel();
	}
	~CSHDVILoadCalibrationSet() {}
// Overrided:
	virtual void registerTask() {}
	virtual bool test();
	virtual void UpdateCharParams();
};

class CSHDVICalibrationStatus:
	public CSHDVICalInfo
{
public:
// Construction/destruction
	CSHDVICalibrationStatus() {}
	~CSHDVICalibrationStatus() {}
// Overrided:
	virtual void registerTask() {}
	virtual bool test();
	virtual void UpdateCharParams();
};

// These methods are for storing and restoring the calibration data
// from a file

class CSHDVIStoreCalibrationData:
	public CSHDVICalInfo
{
 public:
// Construction/destruction
    CSHDVIStoreCalibrationData() {
    }
    ~CSHDVIStoreCalibrationData() {
    }
// Overrided:
	virtual void registerTask()
	{
  }
	virtual bool test();
	//virtual void UpdateCharParams(); 
};

class CSHDVIRestoreCalibrationData:
	public CSHDVICalInfo
{
 public:
// Construction/destruction
    CSHDVIRestoreCalibrationData() {
    }
    ~CSHDVIRestoreCalibrationData() {
    }
// Overrided:
	virtual void registerTask()
	{
  }
	virtual bool test();
//	virtual void UpdateCharParams(); 
};

#endif //__CSHDVICalInfo__H__
