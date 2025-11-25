

#ifndef		CPMU_DIAG_DRVR_H
#define		CPMU_DIAG_DRVR_H

namespace UTL
{

	enum CPMU_PROP
	{
		CPMU_PR_CONFIG,
		CPMU_PR_CONNECT_PATH,
		CPMU_PR_CONNECT_MODE,
		CPMU_PR_VFORCE,
		CPMU_PR_VRANGE,
		CPMU_PR_IFORCE,
		CPMU_PR_IRANGE,
		NUM_CPMU_PROPS			//	total number of CPMU properties
	};

	class UTL_CPMU
	{
	  public:


	};

	extern	UTL_CPMU	CPMU;

}


#endif

