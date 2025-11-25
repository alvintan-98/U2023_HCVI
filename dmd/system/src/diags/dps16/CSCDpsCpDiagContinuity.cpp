#include <iterator>
#include <cmath>

#include "CSCDpsCpDiagContinuity.h"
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

string CSCDpsCpContinuityDiags::m_currentRangeStr[ dps16::numOfCurrentRanges ]  = {
    "2A", "200mA", "2mA", "200uA"
};


double CSCDpsCpContinuityDiags::m_rngError[dps16::numOfCurrentRanges] = {
    dps16::DPS16_I_LIMIT_ACC_Rng1,
    dps16::DPS16_I_LIMIT_ACC_Rng2,
    dps16::DPS16_I_LIMIT_ACC_Rng3,
    dps16::DPS16_I_LIMIT_ACC_Rng4
};

double CSCDpsCpContinuityDiags::m_offsetAdj[dps16::numOfCurrentRanges]  = {
    dps16::DPS16_I_LIMIT_OFFSET_Rng1,
    dps16::DPS16_I_LIMIT_OFFSET_Rng2,
    dps16::DPS16_I_LIMIT_OFFSET_Rng3,
    dps16::DPS16_I_LIMIT_OFFSET_Rng4
};


CSCDpsCpContinuityDiags::CSCDpsCpContinuityDiags( const string &configuration,
						    int           slot,
						    CTaskBase*    dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);
}



CSCDpsCpContinuityDiags::~CSCDpsCpContinuityDiags()
{


}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsCpContinuityDiags::displayResult ( int dpsNum,
					 double measuredValue,
					 double expectValue,
					 DisplayStruct& display,
					 CSCDiagControl control,
					 int hdrflag )
{

    return displayOneMeasurmentResultOSI ( getDlogComment(), measuredValue, expectValue,
                                           dpsNum, U_A, display  );
}
/**************************************************************
 *
 *
 */
void CSCDpsCpContinuityDiags::setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam )
{
    initMeasureParameter ( dpsMsrParam, dps16::I_MEAS );

    m_filterTime = dps16::SlowFilterTime;
}

/**************************************************************
 *
 *
 */
void CSCDpsCpContinuityDiags::initDisplayParam ( DisplayStruct& display,
						  CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initDisplayParam ( display, control, 0.001, 3.0e-3 );
}

/**************************************************************
 *
 *
 */
void CSCDpsCpContinuityDiags::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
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
void CSCDpsCpContinuityDiags::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}


/**************************************************************
 *
 *
 */
bool CSCDpsCpContinuityDiags::dps16CpMeasSetup( double vForce,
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
      pause ( );

   }// end of result



/*   if ( m_testParams->isParamSet ( CSC::Diag::Dps16::strVerbose ) ) {
   m_strStrm << "Forced a voltage of " << vForce << endl;
   m_diagDisplayUtil->logOutPut ( m_strStrm );
   pause ( );
   }
*/
   if ( ! continue_flag ) break;

	m_DPS16Type->setVForce( signalID, 6.0, 0); // dps
    }

    return testPassed;
}

/**************************************************************
 *
 *   created from runOpenTest()
 */
CSC::Diag::teDiagResult  CSCDpsCpContinuityDiags::runTest( )
{
#if 0
   m_strStrm << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl
        << "\t CSCDpsCpContinuityDiags::runTest " << endl
        << "\t Slot " << m_currentSlot << endl
        << "\t This test verifies the continuity of each DPS channel output from  " << endl
        << "\t the DPS16 DUT connector, through the D10DIBM, to the DPS16CP board." << endl
        << "\t DPS forces 3V to a 2.94k load resistor on the DPSCP board " << endl
        <<"\t The DPS measures the current to confirm channel continuity to the DPSCP" << endl
        << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl;

    m_diagDisplayUtil->logOutPut ( m_strStrm, keDCTRACE_VERBOSE );
#endif
    bool testPassed = true;
	//teDiagResult testStatus = keCalDiagPass;
    DpsMeasureParameter msrParam;
    DisplayStruct display;
    CSCDiagControl control;
    int   hdrflag = 1;
    msrParam.m_numSample = 4000;
    double cpLoadLo = 2940.0;
    double vForceHi = 3.0; // only force 3V for this test

    setupMeasurementParmameters ( msrParam ) ;

    initForAtestRun ( msrParam, display, control );


    doPreMeasurementSetup ( msrParam );

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    m_DPS16CardImp->connectOutPut(signalID_AllElements);


    ADC.m_measSource = dps16::I_MEAS;
    m_DPS16Type->setMeasSource( signalID_AllElements, ADC.m_measSource );

    int j = 1;  //1=2ma range
   CSC::Diag::Dps16::CurrentRange curRange = currentRangeToTest ( j );

   std::ostringstream ostrStream;
   ostrStream << m_currentRangeStr[ curRange ] << " range ";
   setDlogComment( ostrStream.str ( ) );

   display.m_offsetAdj = m_offsetAdj[ curRange ];
   display.m_rngError  = m_rngError[ curRange ];
   display.m_fail_cntr = 0;
   display.m_highGB    = 100;
   display.m_lowGB     = 100;


   control.m_DisplayLevel = DISPLAY_ALL;


   //   m_diagDisplayUtil->printIMeasureHdr3();

   Current.m_iRange     = m_currentRangeCtrl[ curRange ];
   m_DPS16CardImp->disConnectIddqFet ( signalID_AllElements, false );
   m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );  //need to add after iddq??
   m_DPS16Type->setIClamp(signalID_AllElements,2.0, .200);

   m_curTestID.set( 0 );
   if ( keCalDiagFail != dps16CpMeasSetup( vForceHi,
                                         cpLoadLo,
                                         msrParam,
                                         display,
                                         control,
                                         hdrflag ) ) {
       testPassed = false;
    }


    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,1000);

    cleanup ( );
    display.m_highGB    = 100;
    display.m_lowGB     = 100;

    m_DPS16CardImp->disConnectIddqFet ( signalID_AllElements, false );
    m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
    m_DPS16CardImp->disConnectOutPut(signalID_AllElements );

    if( false == testPassed ) {
       m_diagStatus =  keCalDiagFail;
    }

    return testPassed ? keCalDiagPass : keCalDiagFail;
}
