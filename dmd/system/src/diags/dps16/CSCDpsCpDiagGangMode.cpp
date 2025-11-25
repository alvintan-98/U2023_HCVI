
#include "CSCDpsCpDiagGangMode.h"
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <vector>
#include "PhxUtils.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;

//##ModelId=404908CB007B
CSCDpsCpDiagGangMode::CSCDpsCpDiagGangMode( const string                 &configuration,
					int                           slot,
					CSC::Diag::Dps16::DpsGangMode dpsGangMode,
					CTaskBase                    *dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{

    m_gangMode = dpsGangMode;

    init(slot, configuration, m_gangMode);
}


//##ModelId=404908CB008C
CSCDpsCpDiagGangMode::~CSCDpsCpDiagGangMode()
{


}

/**************************************************************
 *
 *
 */
void CSCDpsCpDiagGangMode::setGangModeVars (std::string     strGangMode,
					  unsigned int    dpsImeasureFlag,
					  unsigned int    dpsVmeasureFlag,
					  unsigned int    calBusCtrl,
					  int 	          startingChannelNumber,
					  int 	          numOfGangedDps,
					  int 	          numOfDpsPerGangedDps,
					  double 	  iclamp,
					  DpsGangMode      gangMode,
					  SignalChannelIDs gangedAllChannelsSigId)
{
    m_strGangMode             = strGangMode;
    m_dpsImeasureFlag         = dpsImeasureFlag;
    m_dpsVmeasureFlag         = dpsVmeasureFlag;
    m_calBusCtrl              = calBusCtrl;
    m_startingChannelNumber   = startingChannelNumber;
    m_numOfGangedDps          = numOfGangedDps;
    m_numOfDpsPerGangedDps    = numOfDpsPerGangedDps;
    m_iclamp                  = iclamp;
    m_gangMode                = gangMode;
    m_gangedAllChannels       = gangedAllChannelsSigId;
}


/**************************************************************
 *
 *
 */
double CSCDpsCpDiagGangMode::measureCurrent ( csc::UINT32 signalID,
					    std::vector<double>& iMeasured,
					    DpsMeasureParameter& iMsrParam,
					    int startDpsNum, int endDpsNum,
					    double vForce,
					    double resistor )
{
    m_DPS16Type->setMeasSource( signalID, iMsrParam.m_measSource );

    markTime ( );

    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot, 10 * 1000 );

    getMeasurementFromAdc ( m_dpsImeasureFlag << startDpsNum, iMeasured, iMsrParam );

    // allow the resistor to cool down.
    dutyCyclePowerOff ( signalID, vForce, resistor );

    double gangedCurrent = 0;
    for ( int dpsNum = startDpsNum; dpsNum <= endDpsNum; dpsNum++ ) {
	gangedCurrent += iMeasured[ dpsNum ];
    }

    return gangedCurrent;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsCpDiagGangMode::displayFullGangLoad ( int startingDpsNum, int lastDpsNum,
					    double measuredCurrent,
					    double expectedCurrent,
					    DisplayStruct& display )
{

    return displayOneMeasurmentResultOSI ( getDlogComment(),
                                           measuredCurrent , expectedCurrent,
                                           lastDpsNum, U_A, display ) ;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsCpDiagGangMode::displayLoadSharing ( int startingDpsNum, int lastDpsNum,
					   std::vector<double>& iMeasured,
					   double expectedCurrent,
					   DisplayStruct& display )
{
    CSC::Diag::teDiagResult aMeasurementStatus = CSC::Diag::keCalDiagPass;

    double curerentExpectPerDps = expectedCurrent / m_numOfDpsPerGangedDps;

    for ( int dpsNum = startingDpsNum ; dpsNum <= lastDpsNum; ++dpsNum ) {

	if ( keCalDiagFail == displayOneMeasurmentResultOSI ( getDlogComment(),
							   iMeasured[ dpsNum ] ,
							   curerentExpectPerDps,
                               dpsNum,
							   U_A,
							   display ) ) {
	    aMeasurementStatus = keCalDiagFail;
	}
    }

    return aMeasurementStatus;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsCpDiagGangMode::testAcurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange,
					     DpsMeasureParameter& iMsrParam,
					     DpsMeasureParameter& vMsrParam,
					     DisplayStruct&       gangDisplay,
					     DisplayStruct&       display )
{
    //bool verbose = m_testParams->isParamSet ( CSC::Diag::Dps16::strVerbose );

    teDiagResult testStatus = keCalDiagPass;

    bool displayFullLoad  = m_testParams->isParamSet("DPS_FULL_LOAD_DISPLAY_OFF") == false;
    bool displayLoadShare = m_testParams->isParamSet("DPS_LOAD_SHARE_DISPLAY") == true;

    double gangModeArray[3] = {1.5, .75, .375};

    double endVoltage = 2 * m_refResistorForCurRange[ currentRange ];
    m_hdrDisplayedFlag = 0;

    if ( endVoltage  > 6.1 ) endVoltage = 6.1;

    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {    //DPS chan loop
      int gangedDpsNum =  dpsToTest( i );
      if ( gangedDpsNum  >= m_numOfGangedDps ) continue;

      int startingDpsNum = m_numOfDpsPerGangedDps * gangedDpsNum;
      int lastDpsNum     = startingDpsNum + m_numOfDpsPerGangedDps - 1;

      csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

      csc::UINT32 signalID = signalIdFor ( gangedDpsNum + m_startingChannelNumber);
      gangDisplay.m_highGB    = 300;
      gangDisplay.m_lowGB     = 300;

      double vForce = 6.0;
      m_DPS16CardImp->connectOutPut(signalID_AllElements);
      m_DPS16CardImp->connectIddqFet( signalID_AllElements, false );
      m_DPS16Type->setIClamp(signalID_AllElements,2.0, 2.0);

      vMsrParam.m_measSource = vForce <= 4 ? V_MEAS_4V : V_MEAS_8V;
      m_DPS16Type->setMeasSource( signalID_AllElements, vMsrParam.m_measSource );
//      m_DPS16Type->setMeasSource( signalID, vMsrParam.m_measSource );

      CSC::Diag::Dps16::CurrentRange curRange = currentRangeToTest ( 3 );

      Current.m_iRange     = m_currentRangeCtrl[ curRange ];

      m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
      m_DPS16CardImp->setVForce( signalID_AllElements, vForce );
//      m_DPS16CardImp->setVForce( signalID, vForce );

      vFdacOffset( 0 );//modify offset to increase voltage dac output - (gaurentee 2A)

      PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20 * 1000);

      std::vector<double>  vMeasuredVec;
      getMeasurementFromAdc ( m_dpsVmeasureFlag << startingDpsNum,
             vMeasuredVec, vMsrParam );

      double vMeasured = 6.0;

      double expectedCurrent = vMeasured / gangModeArray[m_gangMode - 1];

 /*     if ( verbose ) {
      m_strStrm << "Forced a voltage of " << vForce
           << " measured " << vMeasured  << endl;
      m_diagDisplayUtil->logOutPut ( m_strStrm );
      pause ( );
      }
*/

      std::ostringstream ostrStream;
      ostrStream << vForce << "V force";
      setDlogComment( ostrStream.str ( ) );

      // get the current for each dps
      std::vector<double>  iMeasured;
      double measuredCurrent = measureCurrent ( signalID,
                     iMeasured, iMsrParam,
                     startingDpsNum, lastDpsNum,
                     vMeasured,
                     m_refResistorForCurRange[ currentRange ]);



      CSC::Diag::teDiagResult  measurementStatus = keCalDiagPass;

      m_curTestID.set( 0 );// Reset to start for each channel
      if ( displayFullLoad ) {
	  measurementStatus = displayFullGangLoad (  startingDpsNum, lastDpsNum,
						     measuredCurrent,
						     expectedCurrent,
						     gangDisplay);
      }

      m_curTestID.incr();
      if ( displayLoadShare ) {
          measurementStatus = displayLoadSharing ( startingDpsNum, lastDpsNum,
						   iMeasured, expectedCurrent,
						   display );
	  m_strStrm << endl;
	  m_diagDisplayUtil->logOutPut ( m_strStrm );
      }

      pause();

      if( keCalDiagFail == measurementStatus ) {
         testStatus = keCalDiagFail;
      }

      m_DPS16Type->setVForce( signalID, 6.0, 0.0 );
      m_DPS16CardImp->disConnectIddqFet ( signalID_AllElements, false );
      m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
      m_DPS16CardImp->disConnectOutPut(signalID_AllElements);

    } // end of gangedDpsNum

    return testStatus;
}


/**************************************************************
 *
 *
 */
void CSCDpsCpDiagGangMode::cleanup ( )
{
    // switch to 2amp mode
    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( CSC::Diag::Dps16::TwoAmpMode ) );

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff( signalID_AllElements );
}

/**************************************************************
 *
 *
 */
void CSCDpsCpDiagGangMode::setUpMeasureParams ( DpsMeasureParameter& msrParam )
{
    initMeasureParameter( msrParam, dps16::I_MEAS );
}


/**************************************************************
 *
 *
 */
void CSCDpsCpDiagGangMode::initDisplayParams ( DisplayStruct& perDpsDisplay,
					     DisplayStruct& gangDisplay,
					     CSCDiagControl Control )
{
    double gangAcur;
    m_testParams->getTestParam ("GANG_MODE_ACC", gangAcur,
				dps16::DPS16_GANGED_MODE_I_ACC);

    CSCDpsDiagBaseClass::initDisplayParam ( gangDisplay, Control, gangAcur,
					    dps16::DPS16_I_LIMIT_OFFSET_Rng1 );

    double perDpsAcur;
    m_testParams->getTestParam ("PER_DPS_GANG_MODE_ACC", perDpsAcur,
				DPS16_PER_DPS_GANGE_MODE_I_ACC);

    CSCDpsDiagBaseClass::initDisplayParam ( perDpsDisplay, Control, perDpsAcur,
					    dps16::DPS16_I_LIMIT_OFFSET_Rng1);
}

/**************************************************************
 *
 *
 */
void CSCDpsCpDiagGangMode::initForAtestRun ( DpsMeasureParameter&  msrParam )
{
    Voltage.m_slewRate = 0.01; // 10mV/us

    CSCDpsDiagBaseClass::initForAtestRun ( m_gangMode, dps16::SlowFilterTime );

    setUpMeasureParams ( msrParam );

    doPreMeasurementSetup ( msrParam );

    csc::UINT32 signalID_AllElements = signalIdFor ( m_gangedAllChannels );

    initializeDiag(signalID_AllElements, m_currentSlot);
}

/**************************************************************
 *
 *
 */
//##ModelId=404908CB008E
CSC::Diag::teDiagResult
CSCDpsCpDiagGangMode::runTest( )
{
#if 0
    m_strStrm << endl << endl
	      << "\t -----------------------------------------------------------------" << endl
	      << "\t DPS " << m_strGangMode << " Ganged  mode test"<< endl
	      << "\t Testing Slot " << m_currentSlot << endl
	      << "\t -----------------------------------------------------------------"
	      << endl << endl ;
#endif
    teDiagResult testStatus = keCalDiagPass;
    try {

	//m_diagDisplayUtil->logOutPut ( m_strStrm );

	CSCDiagControl Control;
	Control.m_DisplayLevel = DISPLAY_ALL;
	Control.m_GuardBand = ONEHUNDRED_PERCENT;

	Voltage.m_slewRate = 0.01;                // 10mV/us

	DisplayStruct  display;
	DisplayStruct  gangDisplay;

	initDisplayParams ( display, gangDisplay, Control );

	DpsMeasureParameter  iMsrParam;
	DpsMeasureParameter  vMsrParam;

	display.m_highGB    = 200;
	display.m_lowGB     = 200;
	initForAtestRun ( iMsrParam );
	vMsrParam = iMsrParam;
	vMsrParam.m_measSource = V_MEAS_4V;

	csc::UINT32 signalID_AllElements = signalIdFor ( m_gangedAllChannels );

	m_DPS16Type->turnOn( signalID_AllElements );

	CSC::Diag::Dps16::CurrentRange currentRange = CSC::Diag::Dps16::CurRange2A;

	initializeDiag( signalID_AllElements, m_currentSlot );

	m_DPS16Type->setMeasFilter(signalID_AllElements, m_filterTime);

	Current.m_iRange = 2;
	m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );

	Current.m_iClamp = m_iclamp;
	m_DPS16Type->setIClamp(signalID_AllElements, 2.0, Current.m_iClamp );

	testStatus = testAcurrentRange ( currentRange, iMsrParam,
					 vMsrParam, gangDisplay,
					 display);

	m_DPS16Type->setConfiguration(m_currentSlot, 0xffff);
	m_DPS16CardImp->loadHardwareCalDAC( ); //reload cal vals

    } catch ( ... ) {
	cleanup ( );

	return CSC::Diag::keCalDiagAborted;
    }

    cleanup ( );

    return testStatus;

}
