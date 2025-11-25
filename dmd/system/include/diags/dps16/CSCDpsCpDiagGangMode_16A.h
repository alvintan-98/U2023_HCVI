#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagGangMode_16A.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Tom Chang
//
//    Description:      The header file of class  CSCDpsDiagGangMode4A.cpp. This file
//                              connects 2 elements to force a current across the internal resistor. 
//                              This test out the current ganging  circuitry. Because the internal 
//                              load resistor can have a maximum of 30Watts, only a maximum of
//                              2A is forced in the ganged mode. 
//--------------------------------------------------------------------------------------------------------------

#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCpDiagGangMode16A_H_HEADER_INCLUDED_BFE8DBD2
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCpDiagGangMode_16A_H_HEADER_INCLUDED_BFE8DBD2


#include "CSCDpsCpDiagGangMode.h"

namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    //##ModelId=404908C80284
	    class CSCDpsCpDiagGangMode_16A  : public CSC::Diag::Dps16::CSCDpsCpDiagGangMode
		{
		public:
		    //##ModelId=404908CB007B
		    CSCDpsCpDiagGangMode_16A( const std::string &configuration, 
					   int                slot,
					   CTaskBase         *dcInterface = 0 );
   
		    //##ModelId=404908CB008C
		    ~CSCDpsCpDiagGangMode_16A();

		protected:

		private:
		    void setGangModeVars ( );

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCpDiagGangMode_16A_H_HEADER_INCLUDED_BFE8DBD2 */
