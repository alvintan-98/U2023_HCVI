
#if !defined(_cbit_diag_h_)
#define _cbit_diag_h_

///////////////////////////////////////////////////////
//
//		EXAMPLE CBIT DIAG DRIVER
//
//	replace CBIT below with the name of the driver
//
//	properties below are as samples only and should 
//	modified and added to for the driver being created
//
///////////////////////////////////////////////////////

//#include "UnisonDiag.h"
//#include "cbit.h"             // apps cbit driver

#include "../../cbit/apps/CBIT.h"

namespace UTL
{
	//	methods only; no data

//#if 0
	class UTL_CBITDIAG : public UTL_CBIT 
	{
	  public:

       UTL_CBITDIAG()  {};   // xtor

	};

   // Global pointer; export to clients
	extern	UTL_CBITDIAG	CBITDIAG;
//#endif

}
#endif
