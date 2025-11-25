#pragma once
#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagGangMode_16A_H_HEADER_INCLUDED_BFE8DBD2
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagGangMode_16A_H_HEADER_INCLUDED_BFE8DBD2


#include "CSCDpsDiagGangMode.h"
#include <unistd.h>                          //    for usleep()

namespace CSC {
    namespace Diag { 
	namespace Dps16 {


	    class CSCDpsDiagGangMode_16A : public CSC::Diag::Dps16::CSCDpsDiagGangMode
		{
		public:
		    //##ModelId=404908CB001D
		    CSCDpsDiagGangMode_16A(  const std::string &configuration, 
					     int                slot,
					     CTaskBase         *dcInterface = 0 );
   
		    //##ModelId=404908CB002E
		    ~CSCDpsDiagGangMode_16A();


		private:
		    void setGangModeVars ( );

		};
	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagGangMode_16A_H_HEADER_INCLUDED_BFE8DBD2 */
