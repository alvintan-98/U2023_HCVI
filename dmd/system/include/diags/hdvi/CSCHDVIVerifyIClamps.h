//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYICLAMPS__H__
#define __HDVI_CSCHDVIVERIFYICLAMPS__H__
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyIClamps.h
 **	DESCRIPTION:	Declaration of HDVI I Clamps Verification.
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 *******************************************************************************************/

// Revision: $Rev: 855 $

#include "CSCHDVIVerifyTaskBase.h"

class CSCHDVIVerifyIClamps:
	public CSCHDVIVerifyTaskBase
{
 public:
// Construction/destruction
	CSCHDVIVerifyIClamps(); // construtor defined in cpp file
	~CSCHDVIVerifyIClamps() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams();

	// functions to enable and disable the quickcheck mode
	void enableQuickCheck() { m_isQuickCheckEnabled = true; };
	void disableQuickCheck() { m_isQuickCheckEnabled = false; };
	bool isQuickCheckEnabled() { return m_isQuickCheckEnabled; };

private:
	bool VerifyIClamps(int iChannel, double FvRange, double MiRange, signed int lIclampsHiTestNumber,signed int lIclampsLoTestNumber);

	bool m_isQuickCheckEnabled;
	bool m_UseAgilent;
	bool m_Use20TP;
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

class CSCHDVIVerifyIClamps_QuickCheck:
	public CSCHDVIVerifyIClamps
{
public:
	CSCHDVIVerifyIClamps_QuickCheck():CSCHDVIVerifyIClamps(){ }
	~CSCHDVIVerifyIClamps_QuickCheck() { }

	virtual void UpdateCharParams(){}
	// Overrided:
	virtual void registerTask()
	{
	};

	virtual bool test()
	{
		enableQuickCheck();
		CSCHDVIVerifyIClamps::test();
		return result();
	}

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_CSCHDVIVERIFYICLAMPS__H__
