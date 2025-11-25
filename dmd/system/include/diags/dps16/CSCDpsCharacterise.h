#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsManufactureSuppt.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Belayneh Zawde
//
//    Description:
//--------------------------------------------------------------------------------------------------------------

#ifndef _CSCDPS_CHARACTERISE_H_
#define _CSCDPS_CHARACTERISE_H_


#include "CSCDpsDiagBaseClass.h"

namespace CSC {
    namespace Diag {
	namespace Dps16 {

	    class CSCDpsCharacterise : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    typedef std::vector<double>* ptrDoubleVec;

		    CSCDpsCharacterise(  const std::string &configuration,
					 int                slot,
					 CTaskBase         *dcInterface = 0 );

		    ~CSCDpsCharacterise();

		    teDiagResult runTest();

		protected:

		    void initForAtestRun ( );
		    void getDpssToTest ( std::vector<bool>& testDpsFlag );

		    void measure3VRef ( );


		private:
		    int m_samplesPerMeasurement;
		    double m_voltageInc;
		};

	} // name space Dps
    } // name space Diag
} // namespace CSC

#endif //  _CSCDPS_CHARACTERISE_H
