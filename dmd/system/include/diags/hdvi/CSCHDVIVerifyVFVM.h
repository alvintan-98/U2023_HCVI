//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYVFVM__H__
#define __HDVI_CSCHDVIVERIFYVFVM__H__
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyVFVM.h
 **	DESCRIPTION:	Declatation of HDVI Force Voltage Measure Voltage Verification.
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 *******************************************************************************************/

#include "CSCHDVIVerifyTaskBase.h"

// Revision: $Rev: 855 $

class CSCHDVIVerifyVFVM:
	public CSCHDVIVerifyTaskBase
{
 public:
// Construction/destruction
	CSCHDVIVerifyVFVM(); // construtor defined in cpp file
	~CSCHDVIVerifyVFVM() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams();
private:
	bool VerifyVFMV(int iChannel, double FvRange, double dblVFLimit, double dblVFLimitACC, double dblVMLimit);
	bool m_UseAgilent;
	bool m_Use20TP;

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();

	//get limits
	double m_arrLimitTable[3][3];
	/*
	 *     | VF | VF ACC | VM
	 * VR0 | x  | x      | x
	 * VR1 | x  | x      | x
	 * VR2 | x  | x      | x
	 */
};


#endif //      __HDVI_CSCHDVIVERIFYVFVM__H__
