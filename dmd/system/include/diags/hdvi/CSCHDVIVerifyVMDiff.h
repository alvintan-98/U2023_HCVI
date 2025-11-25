//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYVMDIFF__H__
#define __HDVI_CSCHDVIVERIFYVMDIFF__H__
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

class CSCHDVIVerifyVMDiff:
	public CSCHDVIVerifyTaskBase
{
 public:
// Construction/destruction
	CSCHDVIVerifyVMDiff();
	~CSCHDVIVerifyVMDiff() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams(); 

	private:
	bool VerifyMVdiff(int iChannel, double FvRange, signed int FvTestNumber, signed int MvTestNumber);
	void SelectChannels(int iChannel, bool ref);

	bool m_UseAgilent;

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion(); 
};


#endif //      __HDVI_CSCHDVIVERIFYVMDIFF__H__
