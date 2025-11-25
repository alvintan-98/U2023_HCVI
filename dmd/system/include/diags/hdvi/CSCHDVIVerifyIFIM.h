//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYIFIM__H__
#define __HDVI_CSCHDVIVERIFYIFIM__H__
/*******************************************************************************************  
 **	 _    _ _______      _______  __      __       _  __ _           _   _                 
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)                
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __      
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \     
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |    
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|    
 **                                                                                         
 **	FILE:		CSHDVIVerifyIFIM.h
 **	DESCRIPTION:	Declaration of HDVI Force Vurrent Measure Current Verification.
 **	COPYRIGHTS:	(c)2007 www.salland.com                                               
 **
 *******************************************************************************************/


// Revision: $Rev: 855 $


#include "CSCHDVIVerifyTaskBase.h"

class CSCHDVIVerifyIFIM:
	public CSCHDVIVerifyTaskBase
{
 public:
// Construction/destruction
	CSCHDVIVerifyIFIM(); // construtor defined in cpp file
	~CSCHDVIVerifyIFIM() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams(); 
private:
	bool VerifyIFIM(int iChannel,
					double FiRange,
					signed int FiTestNumber,
					double MvRange,
					signed int MiTestNumber,
					int iSelectedResistorOffset,
					double dblFILimit,
					double dblMILimit);

	bool m_UseAgilent;
	bool m_Use20TP;

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
	
	//get limits
	double m_arrLimitTable[6][2];
	/*
	 *         | IF | IM
	 *     IR0 | -  | x
	 *     IR1 | -  | x
	 *     IR2 | -  | x
	 * IR3 IR3 | x  | x
	 * IR4 IR4 | x  | x
	 * IR5 IR5 | x  | x
	 */
};


#endif //      __HDVI_CSCHDVIVERIFYIFIM__H__
