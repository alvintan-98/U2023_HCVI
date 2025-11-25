#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagPrintCal.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     
//
//    Description:
//
//--------------------------------------------------------------------------------------------------------------

#ifndef  __CSCDPS_DIAG_PRINT_CAL_H__ 
#define  __CSCDPS_DIAG_PRINT_CAL_H__ 

#include <string>
#include "DiagCommonValues.h"

class CTaskBase;
class DiagDisplayUtil;

namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    class CSCDpsDiagPrintCal
		{
		public:

		    CSCDpsDiagPrintCal (  const std::string &configuration, 
					  int                slot,
					  CTaskBase         *dcInterface = 0 );
		    
		    ~CSCDpsDiagPrintCal(  );

		    teDiagResult  runTest();

		private:
		    int                 m_slotNum;

		    DiagDisplayUtil*    m_diagDisplayUtil;

		}; // class


	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif // __CSCDPS_DIAG_SITE_MASK_H__ 
