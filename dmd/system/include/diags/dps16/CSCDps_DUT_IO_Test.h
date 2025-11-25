#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagMemTest.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2011
//
//    Version:    1.0
//
//    Author:
//
//    Description:
//
//--------------------------------------------------------------------------------------------------------------

#ifndef  __CSCDPS_DUT_IO_TEST_H__
#define  __CSCDPS_DUT_IO_TEST_H__


#include "CSCDpsDiagBaseClass.h"

namespace CSC {
   namespace Diag {
      namespace Dps16 {

         class CSCDpsDutIoTest;

         class CSCDpsDutIoTest : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
         {
           public:
            CSCDpsDutIoTest( const std::string &configuration,
                             int slot,
                             CTaskBase *dcInterface = 0 );

            ~CSCDpsDutIoTest();

            teDiagResult  runTest();

           protected:
            double measureCurrent ( int dpsNum,
                                    DpsMeasureParameter& msrParam,
                                    double currentRange,
                                    double vForce,
                                    double resistor );

           private:

            void cleanup ( );

            void initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
                                   DisplayStruct& display,
                                   CSCDiagControl& control);

            void setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam);

            void initDisplayParam ( DisplayStruct& display,
                                    CSCDiagControl& control );


         }; // class
      } // name space Dps
   } // name space Diag
} // namespace CSC

#endif // __CSCDPS_DIAG_SITE_MASK_H__
