#include <iterator>
#include <cmath>

#include "CSCDpsCpDiag_2A.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include <vector>

#include "PhxUtils.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;

string CSCDpsCp2ADiags::m_currentRangeStr[ dps16::numOfCurrentRanges ]  = {
    "2A", "200mA", "2mA", "200uA"
};
const int rangeTestID[] = { 0, 1000000, 2000000, 3000000 };

double CSCDpsCp2ADiags::m_rngError[dps16::numOfCurrentRanges] = {
    dps16::DPS16_I_LIMIT_ACC_Rng1,
    dps16::DPS16_I_LIMIT_ACC_Rng2,
    dps16::DPS16_I_LIMIT_ACC_Rng3,
    dps16::DPS16_I_LIMIT_ACC_Rng4
};

double CSCDpsCp2ADiags::m_offsetAdj[dps16::numOfCurrentRanges]  = {
    dps16::DPS16_I_LIMIT_OFFSET_Rng1,
    dps16::DPS16_I_LIMIT_OFFSET_Rng2,
    dps16::DPS16_I_LIMIT_OFFSET_Rng3,
    dps16::DPS16_I_LIMIT_OFFSET_Rng4
};


CSCDpsCp2ADiags::CSCDpsCp2ADiags( const string &configuration,
						    int           slot,
						    CTaskBase*    dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);
}



CSCDpsCp2ADiags::~CSCDpsCp2ADiags()
{


}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsCp2ADiags::displayResult ( int dpsNum,
				 double measuredValue,
				 double expectValue,
				 DisplayStruct& display,
				 CSCDiagControl control,
				 int hdrflag )
{

    return displayOneMeasurmentResultOSI ( getDlogComment(), measuredValue, expectValue,
                                           dpsNum, U_A, display );

}
/**************************************************************
 *
 *
 */
void CSCDpsCp2ADiags::setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam )
{
    initMeasureParameter ( dpsMsrParam, dps16::I_MEAS );

    m_filterTime = dps16::SlowFilterTime;
}

/**************************************************************
 *
 *
 */
void CSCDpsCp2ADiags::initDisplayParam ( DisplayStruct& display,
						  CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initDisplayParam ( display, control, 0.001, 3.0e-3 );
}

/**************************************************************
 *
 *
 */
void CSCDpsCp2ADiags::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
						 DisplayStruct& display,
						 CSCDiagControl& control )
{

    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

    initDisplayParam ( display, control );

}


/**************************************************************
 *
 *
 */
void CSCDpsCp2ADiags::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}


/**************************************************************
 *
 *
 */
bool CSCDpsCp2ADiags::dps16CpMeasSetup( double vForce,
						       double                   rLoad,
						       DpsMeasureParameter&     msrParam,
						       DisplayStruct&           display,
						       CSCDiagControl&          control,
						       int&                     hdrflag )
{
    bool testPassed     = true;
    bool  continue_flag = true; // flag to stop test

   for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ){

   	int dpsNum = dpsToTest ( i );

   	csc::UINT32 signalID = signalIdFor ( dpsNum );

      vFdacOffset( 0 );//modify offset to increase voltage dac output - (gaurentee 2A)
      PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,1000);
      m_DPS16Type->setVForce(signalID, 6.0, vForce); // range, value
      PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20 * 1000);

      std::vector<double> iMeasured;
      getMeasurementFromAdc ( 1 << dpsNum, iMeasured, msrParam );

      double currentMeasured = iMeasured[ dpsNum ];

      double currentExpected = vForce/rLoad;

      string regName;
      slotDpsName(regName, m_currentSlot, dpsNum);

      if ( keCalDiagFail == displayResult ( dpsNum, currentMeasured, currentExpected,
               display, control, hdrflag ) ) {
         testPassed = false;

      }// end of result


      if ( ! continue_flag ) break;

   	m_DPS16Type->setVForce( signalID, 6.0, 0); // dps
    }

    return testPassed;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult  CSCDpsCp2ADiags::runTest( )
{
#if 0
   m_strStrm << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl
     << "\t CSCDpsCp2ADiag::runTest " << endl
     << "\t Slot " << m_currentSlot << endl
     << "\t This test verifies the continuity of each DPS channel from  " << endl
     << "\t the DPS16 DUT connector, through the D10DIBM, to the DPS16CP board." << endl
     << "\t DPS forces 6V to a 3 ohm load resistor on the DPSCP board " << endl
     <<"\t The DPS measures the current to confirm 2A can be sourced." << endl
     << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl;

   m_diagDisplayUtil->logOutPut ( m_strStrm );
#endif
   bool testPassed = true;
   DpsMeasureParameter msrParam;
   DisplayStruct display;
   CSCDiagControl control;
   int   hdrflag = 1;
   msrParam.m_numSample = 4000;
   double cpLoadLo = 3.0;
   double vForceHi = 6.0; // only force 6V for this test
                        //
   setupMeasurementParmameters ( msrParam ) ;

   initForAtestRun ( msrParam, display, control );


   doPreMeasurementSetup ( msrParam );

   csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

   m_DPS16Type->setIClamp(signalID_AllElements,2.0, 2.0);

   m_DPS16CardImp->connectOutPut(signalID_AllElements);


   ADC.m_measSource = dps16::I_MEAS;
   m_DPS16Type->setMeasSource( signalID_AllElements, ADC.m_measSource );

   int j = 3;  //0=200ua, 1=2ma, 2=200ma, 3=2a range

   CSC::Diag::Dps16::CurrentRange curRange = currentRangeToTest ( j );

   display.m_offsetAdj = m_offsetAdj[ curRange ];
   display.m_rngError  = m_rngError[ curRange ];
   display.m_fail_cntr = 0;
   display.m_highGB    = 300;
   display.m_lowGB     = 300;
   control.m_DisplayLevel = DISPLAY_ALL;

   std::ostringstream ostrStream;
   ostrStream << m_currentRangeStr[ curRange ] << " range ";
   setDlogComment( ostrStream.str ( ) );

   Current.m_iRange     = m_currentRangeCtrl[ curRange ];
   m_curTestID.set( rangeTestID[curRange] );

   m_DPS16CardImp->connectIddqFet( signalID_AllElements, false );

   m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
   PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,1000);

   if ( keCalDiagFail != dps16CpMeasSetup( vForceHi,
                                         cpLoadLo,
                                         msrParam,
                                         display,
                                         control,
                                         hdrflag ) ) {
       testPassed = false;
    }



    cleanup ( );

    display.m_highGB    = 100;
    display.m_lowGB     = 100;
    m_DPS16CardImp->disConnectIddqFet ( signalID_AllElements, false );
    m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
    m_DPS16CardImp->disConnectOutPut(signalID_AllElements);
    m_DPS16CardImp->loadHardwareCalDAC( );

    if( false == testPassed ) {
       m_diagStatus =  keCalDiagFail;
    }

    return testPassed ? keCalDiagPass : keCalDiagFail;

}
