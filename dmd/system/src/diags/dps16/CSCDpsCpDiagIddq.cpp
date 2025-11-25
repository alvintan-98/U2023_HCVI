#include <iterator>
#include <cmath>

#include "CSCDpsCpDiagIddq.h"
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

string CSCDpsCpIddqDiags::m_currentRangeStr[ dps16::numOfCurrentRanges ]  = {
    "2A", "200mA", "2mA", "200uA"
};
const int rangeTestID[] = { 0, 1000000, 2000000, 3000000 };

double CSCDpsCpIddqDiags::m_rngError[dps16::numOfCurrentRanges] = {
    dps16::DPS16_I_LIMIT_ACC_Rng1,
    dps16::DPS16_I_LIMIT_ACC_Rng2,
    dps16::DPS16_I_LIMIT_ACC_Rng3,
    dps16::DPS16_I_LIMIT_ACC_Rng4
};

double CSCDpsCpIddqDiags::m_offsetAdj[dps16::numOfCurrentRanges]  = {
    dps16::DPS16_I_LIMIT_OFFSET_Rng1,
    dps16::DPS16_I_LIMIT_OFFSET_Rng2,
    dps16::DPS16_I_LIMIT_OFFSET_Rng3,
    dps16::DPS16_I_LIMIT_OFFSET_Rng4
};


CSCDpsCpIddqDiags::CSCDpsCpIddqDiags( const string &configuration,
						    int           slot,
						    CTaskBase*    dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);
}



CSCDpsCpIddqDiags::~CSCDpsCpIddqDiags()
{


}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsCpIddqDiags::displayResult ( int dpsNum,
				   double measuredValue,
				   double expectValue,
				   DisplayStruct& display)
{

    return displayOneMeasurmentResultOSI ( getDlogComment(), measuredValue, expectValue,
                                           dpsNum, U_A, display );
}
/**************************************************************
 *
 *
 */
void CSCDpsCpIddqDiags::setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam )
{
    initMeasureParameter ( dpsMsrParam, dps16::I_MEAS );

    m_filterTime = dps16::SlowFilterTime;
}

/**************************************************************
 *
 *
 */
void CSCDpsCpIddqDiags::initDisplayParam ( DisplayStruct& display,
						  CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initDisplayParam ( display, control, 0.001, 3.0e-3 );
}

/**************************************************************
 *
 *
 */
void CSCDpsCpIddqDiags::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
						 DisplayStruct& display)
{
    CSCDiagControl control;

    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

    initDisplayParam ( display, control );

}


/**************************************************************
 *
 *
 */
void CSCDpsCpIddqDiags::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsCpIddqDiags::dps16CpMeasSetup( double vForce,
				     double                   rLoad,
				     DpsMeasureParameter&     msrParam,
				     DisplayStruct&           display )
{
    teDiagResult testStatus = keCalDiagPass;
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
            display ) ) {
       testStatus = keCalDiagFail;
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

    return testStatus;
}

/**************************************************************
 *
 *   created from runOpenTest()
 */
CSC::Diag::teDiagResult
CSCDpsCpIddqDiags::runTest( )
{
#if 0
   m_strStrm << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl
        << "\t CSCDpsCpIddqDiags::runTest " << endl
        << "\t Slot " << m_currentSlot << endl
        << "\t This test verifies the continuity of each DPS IDDQ FET SWITCH channel from  " << endl
        << "\t the DPS16 DUT connector, through the D10DIBM, to the DPS16CP board." << endl
        << "\t DPS forces .3V to a 3 Ohm load when the IDDQ FET SW is ON " << endl
        <<"\t The DPS measures the current to confirm the DPS16 fet has connected 3 ohm to ground. " << endl
        << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl;

    m_diagDisplayUtil->logOutPut ( m_strStrm );
#endif
  //  teDiagResult testStatus = keCalDiagPass;

    DpsMeasureParameter msrParam;
    DisplayStruct display;
    bool testPassed = true;
    msrParam.m_numSample = 4000;
    double cpLoadLo = 3.027; // 3 ohm load  (non-cal)
    double vForceHi = 0.300; // only force .3V for this test
    setupMeasurementParmameters ( msrParam ) ;

    initForAtestRun ( msrParam, display );

    doPreMeasurementSetup ( msrParam );

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    m_DPS16CardImp->connectOutPut(signalID_AllElements);


    ADC.m_measSource = dps16::I_MEAS;
    m_DPS16Type->setMeasSource( signalID_AllElements, ADC.m_measSource );


   CSC::Diag::Dps16::CurrentRange curRange = currentRangeToTest ( 2 );//0=200ua, 1=2ma, 2=200ma, 3=2a range

   display.m_offsetAdj = m_offsetAdj[ curRange ];
   display.m_rngError  = m_rngError[ curRange ];
   display.m_fail_cntr = 0;

   display.m_highGB    = 300;
   display.m_lowGB     = 300;

   std::ostringstream ostrStream;
   ostrStream << m_currentRangeStr[ curRange ] << " range ";
   setDlogComment( ostrStream.str ( ) );

   Current.m_iRange     = m_currentRangeCtrl[ curRange ];
   m_curTestID.set( rangeTestID[curRange] );

   m_DPS16CardImp->connectIddqFet( signalID_AllElements, false );

   m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
   if ( keCalDiagFail == dps16CpMeasSetup( vForceHi,
                                         cpLoadLo,
                                         msrParam,
                                         display  ) ) {
       testPassed = false;
    }

/*

   if ( keCalDiagFail != dps16CpMeasSetup( vForceHi, cpLoadLo,
                                           msrParam, display ) ) {
             testPassed = false;
    }
*/
    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,1000);

    cleanup ( );

    m_DPS16CardImp->disConnectIddqFet ( signalID_AllElements, false );
    m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
    m_DPS16CardImp->disConnectOutPut(signalID_AllElements);

    if( false == testPassed ) {
       m_diagStatus =  keCalDiagFail;
    }

    return testPassed ? keCalDiagPass : keCalDiagFail;

}
