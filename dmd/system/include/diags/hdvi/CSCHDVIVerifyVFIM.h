//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYVFIM__H__
#define __HDVI_CSCHDVIVERIFYVFIM__H__
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyVFIM.h
 **	DESCRIPTION:	Declaration of HDVI Force Voltage Measure Current Verification.
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 *******************************************************************************************/


// Revision: $Rev: 877 $

#include "CSCHDVIVerifyTaskBase.h"


class CSCHDVIVerifyVFIM:
	public CSCHDVIVerifyTaskBase
{
public:
// Construction/destruction
	CSCHDVIVerifyVFIM();  // construtor defined in cpp file
	~CSCHDVIVerifyVFIM() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams();

	// functions to enable and disable the quickcheck mode
	void enableQuickCheck() { m_isQuickCheckEnabled = true; };
	void disableQuickCheck() { m_isQuickCheckEnabled = false; };
	bool isQuickCheckEnabled() { return m_isQuickCheckEnabled; };

private:
	vector<double> NullMiIr0(int iChannel);    // reduces offset of the MI.
	bool VerifyVFMI(int iChannel,
					double FvRange,
					int FvTestNumber,
					double MiRange,
					int MiTestNumber,
					bool ForceIsMaster,
					double dblFVLimit,
					double dblMILimit);

	bool m_isQuickCheckEnabled;

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();

	//get limits
	double m_arrLimitTable[6][2];
	/*
	 *         | VF | IM
	 * VR0 IR0 | x  | x
	 * VR1 IR1 | x  | x
	 * VR2 IR2 | x  | x
	 *     IR3 | -  | x
	 *     IR4 | -  | x
	 *     IR5 | -  | x
	 */

};

class CSCHDVIVerifyVFIM_QuickCheck:
	public CSCHDVIVerifyVFIM
{
public:
	CSCHDVIVerifyVFIM_QuickCheck():CSCHDVIVerifyVFIM() { }
	~CSCHDVIVerifyVFIM_QuickCheck() { }

	// Overrided:
	virtual void registerTask()
	{
	};

	virtual bool test()
	{
		enableQuickCheck();
		CSCHDVIVerifyVFIM::test();
		return result();
	}

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_CSCHDVIVERIFYVFIM__H__
