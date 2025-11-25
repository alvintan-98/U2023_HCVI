//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYIFVM__H__
#define __HDVI_CSCHDVIVERIFYIFVM__H__
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyIFVM.h
 **	DESCRIPTION:	Declaration of HDVI Force Current Measure Voltage Verification.
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 *******************************************************************************************/
#include "CSCHDVIVerifyTaskBase.h"

class CSCHDVIVerifyIFVM:
	public CSCHDVIVerifyTaskBase
{
 public:
// Construction/destruction
	CSCHDVIVerifyIFVM(); // construtor defined in cpp file
	~CSCHDVIVerifyIFVM() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams();

	// functions to enable and disable the quickcheck mode
	void enableQuickCheck() { m_isQuickCheckEnabled = true; };
	void disableQuickCheck() { m_isQuickCheckEnabled = false; };
	bool isQuickCheckEnabled() { return m_isQuickCheckEnabled; };

private:
	bool VerifyIFVM(int iChannel,
					double FiRange,
					signed int FiTestNumber,
					double MvRange,
					signed int MvTestNumber,
					bool ForceIsMaster,
					double dblFILimit,
					double dblMVLimit);
	bool m_isQuickCheckEnabled;
	bool m_UseAgilent;
	bool m_Use20TP;

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();

	//get limits
	double m_arrLimitTable[6][2];
	/*
	 *         | IF | VM
	 * VR0 IR0 | -  | x
	 * VR1 IR1 | -  | x
	 * VR2 IR2 | -  | x
	 *     IR3 | x  | -
	 *     IR4 | x  | -
	 *     IR5 | x  | -
	 */

};


class CSCHDVIVerifyIFVM_QuickCheck:
	public CSCHDVIVerifyIFVM
{
public:
	CSCHDVIVerifyIFVM_QuickCheck():CSCHDVIVerifyIFVM(){ }
	~CSCHDVIVerifyIFVM_QuickCheck() { }

	// Overrided:
	virtual void registerTask()
	{
	};

	virtual bool test()
	{
		enableQuickCheck();
		CSCHDVIVerifyIFVM::test();
		return result();
	}

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

#endif //      __HDVI_CSCHDVIVERIFYVFIM__H__
