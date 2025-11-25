//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYRESOURCE__H__
#define __HDVI_CSCHDVIVERIFYRESOURCE__H__
/*******************************************************************************************  
 **	 _    _ _______      _______  __      __       _  __ _           _   _                 
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)                
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __      
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \     
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |    
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|    
 **                                                                                         
 **	FILE:		CSHDVIVerifyResource.h
 **	DESCRIPTION:	Declatation of HDVI Resource Verification.
 **	COPYRIGHTS:	(c)2012 www.salland.com                                               
 **
 *******************************************************************************************/

#include "CSCHDVIVerifyTaskBase.h"

// Revision: $Rev: 855 $

class CSCHDVIVerifyResource:
	public CSCHDVIVerifyTaskBase
{
public:
// Construction/destruction
	CSCHDVIVerifyResource() {}
	~CSCHDVIVerifyResource() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams(); 
private:
	bool VerifyADC(int iChannel, double FvRange, double dblVMLimit);

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
	
	//get limits
	double m_arrLimitTable[4];
	/*
	 *     | VM
	 * VR0 | x
	 * VR1 | x
	 * VR2 | x
	 * VIR | x
	 */
};

#endif //      __HDVI_CSCHDVIVERIFYRESOURCE__H__
