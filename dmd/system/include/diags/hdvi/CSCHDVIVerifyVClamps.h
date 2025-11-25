//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYVCLAMPS__H__
#define __HDVI_CSCHDVIVERIFYVCLAMPS__H__
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyVClamps.h
 **	DESCRIPTION:	Declaration of HDVI V Clamps Verification.
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 *******************************************************************************************/

// Revision: $Rev: 855 $

#include "CSCHDVIVerifyTaskBase.h"

class CSCHDVIVerifyVClamps:
	public CSCHDVIVerifyTaskBase
{
public:
// Construction/destruction
	CSCHDVIVerifyVClamps(); // construtor defined in cpp file
	~CSCHDVIVerifyVClamps() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams();

	// functions to enable and disable the quickcheck mode
	void enableQuickCheck() { m_isQuickCheckEnabled = true; };
	void disableQuickCheck() { m_isQuickCheckEnabled = false; };
	bool isQuickCheckEnabled() { return m_isQuickCheckEnabled; };

private:
	double Resistor_values[10];

	int Resistor_Connection[9];
	CSCDMMInterface * m_meter;

	bool VerifyVClamps(int iChannel, double FiRange, double dblVClampRange, signed int lVcHiTestNumber, signed int lVcLoTestNumber);

	bool m_isQuickCheckEnabled;
	bool m_UseAgilent;

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

class CSCHDVIVerifyVClamps_QuickCheck:
	public CSCHDVIVerifyVClamps
{
public:
	CSCHDVIVerifyVClamps_QuickCheck():CSCHDVIVerifyVClamps(){ }
	~CSCHDVIVerifyVClamps_QuickCheck() { }

	// Overrided:
	virtual void registerTask() {}

	virtual bool test()
	{
		enableQuickCheck();
		CSCHDVIVerifyVClamps::test();
		return result();
	}

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_CSCHDVIVERIFYVCLAMPS__H__
