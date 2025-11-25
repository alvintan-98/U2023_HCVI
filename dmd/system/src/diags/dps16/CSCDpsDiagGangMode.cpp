#include "CSCDpsDiagGangMode.h"
#include "system/include/diags/common/CSCAbortTestException.h"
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
CSCDpsDiagGangMode::CSCDpsDiagGangMode( const string                 &configuration,
					int                           slot,
					CSC::Diag::Dps16::DpsGangMode dpsGangMode,
					CTaskBase                    *dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{

    m_gangMode = dpsGangMode;

    init(slot, configuration, m_gangMode);
}


//##ModelId=404908CB008C
CSCDpsDiagGangMode::~CSCDpsDiagGangMode()
{


}

/**************************************************************
 *
 *
 */
void CSCDpsDiagGangMode::setGangModeVars (std::string     strGangMode,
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
double CSCDpsDiagGangMode::measureCurrent ( csc::UINT32 signalID,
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
void CSCDpsDiagGangMode::setCalBus ( CSC::Diag::Dps16::CurrentRange currentRange,
					int startingDpsNum )
{
    unsigned int clabusCtrl = m_calBusCtrl << startingDpsNum;

    if ( CSC::Diag::Dps16::CurRange2A == currentRange || CSC::Diag::Dps16::CurRange200mA == currentRange ) {
	m_DPS16Type->setHCCalBus( m_currentSlot, clabusCtrl );
	m_DPS16Type->setLCCalBus( m_currentSlot, 0 );
    } else {
	m_DPS16Type->setHCCalBus( m_currentSlot, 0 );
	m_DPS16Type->setLCCalBus( m_currentSlot, clabusCtrl );
    }
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagGangMode::displayLoadSharing ( int startingDpsNum, int lastDpsNum,
					 std::vector<double>& iMeasured,
					 double expectedCurrent,
					 DisplayStruct& display )
{
    CSC::Diag::teDiagResult aMeasurementStatus = CSC::Diag::keCalDiagPass;

    double curerentExpectPerDps = expectedCurrent / m_numOfDpsPerGangedDps;

    for ( int dpsNum = startingDpsNum ; dpsNum <= lastDpsNum; ++dpsNum ) {

	if ( CSC::Diag::keCalDiagFail == displayOneMeasurmentResultOSI ( getDlogComment(),
								      iMeasured[ dpsNum ] ,
								      curerentExpectPerDps, dpsNum,
								      U_A,
								      display) ) {
	    aMeasurementStatus = CSC::Diag::keCalDiagFail;

	}
    }

    return aMeasurementStatus;
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsDiagGangMode::testAcurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange,
					     DpsMeasureParameter& iMsrParam,
					     DpsMeasureParameter& vMsrParam,
					     DisplayStruct&       gangDisplay,
					     DisplayStruct&       display )
{
    bool verbose = m_testParams->isParamSet ( CSC::Diag::Dps16::strVerbose );
	bool status;

    CSC::Diag::teDiagResult testStatus = CSC::Diag::keCalDiagPass;

    DCV::GenericDlog     *m_dlog = new DCV::GenericDlog();

    bool endTest = false; // flag to stop test

    bool displayFullLoad  = m_testParams->isParamSet("DPS_FULL_LOAD_DISPLAY_OFF") == false;
    bool displayLoadShare = m_testParams->isParamSet("DPS_LOAD_SHARE_DISPLAY") == true;

    double max[3][17] = {
							{1.014, 1.084, 1.144, 1.214, 1.274, 1.344, 1.404, 1.474, 1.544,
							 1.604, 1.674, 1.734, 1.804, 1.874, 1.934, 2.004, 2.024}, // 4A
							{1.038, 1.098, 1.168, 1.238, 1.298, 1.368, 1.428, 1.498, 1.568,
							 1.628, 1.698, 1.758, 1.828, 1.898, 1.958, 2.028, 2.048}, // 8A
							{1.086, 1.146, 1.216, 1.286, 1.346, 1.416, 1.476, 1.546, 1.616,
							 1.676, 1.746, 1.806, 1.876, 1.946, 2.006, 2.076, 2.096}, // 16A
	};
	double min[3][17] = {
							{0.965, 1.031, 1.096, 1.162, 1.228, 1.294, 1.360, 1.426, 1.492,
							 1.558, 1.624, 1.690, 1.756, 1.821, 1.887, 1.953, 1.986},	// 4A
							{0.941, 1.007, 1.072, 1.138, 1.204, 1.270, 1.336, 1.402, 1.468,
							 1.534, 1.600, 1.666, 1.732, 1.797, 1.863, 1.929, 1.962},	// 8A
							{0.893, 0.959, 1.024, 1.090, 1.156, 1.222, 1.288, 1.354, 1.420,
							 1.486, 1.552, 1.618, 1.684, 1.749, 1.815, 1.881, 1.914},	// 16A
	};
	double del_max[3][17] = {
							{0.007, 0.0075, 0.0075, 0.008, 0.008, 0.0085, 0.009, 0.0095, 0.0095, 0.010,
							 0.0105, 0.011, 0.011, 0.0115, 0.0115, 0.012, 0.012},
							{0.007, 0.0075, 0.0075, 0.008, 0.008, 0.0085, 0.009, 0.0095, 0.0095, 0.010,
							 0.0105, 0.011, 0.011, 0.0115, 0.0115, 0.012, 0.012},
							{0.007, 0.0075, 0.0075, 0.008, 0.008, 0.0085, 0.009, 0.0095, 0.0095, 0.010,
							 0.0105, 0.011, 0.011, 0.0115, 0.0115, 0.012, 0.012},
	};
	double del_min[3][17] = {
							{-0.007, -0.0075, -0.0075, -0.008, -0.008, -0.0085, -0.009, -0.0095, -0.0095,
							 -0.010, -0.0105, -0.011, -0.011, -0.0115, -0.0115, -0.012, -0.012},
							{-0.007, -0.0075, -0.0075, -0.008, -0.008, -0.0085, -0.009, -0.0095, -0.0095,
							 -0.010, -0.0105, -0.011, -0.011, -0.0115, -0.0115, -0.012, -0.012},
							{-0.007, -0.0075, -0.0075, -0.008, -0.008, -0.0085, -0.009, -0.0095, -0.0095,
							 -0.010, -0.0105, -0.011, -0.011, -0.0115, -0.0115, -0.012, -0.012},
	};

	int	row_idx, col_idx;

    m_hdrDisplayedFlag = 0;

    double endVoltage = 2 * m_refResistorForCurRange[ currentRange ];
    if ( endVoltage  > 6.1 ) endVoltage = 6.1;

	if (m_strGangMode == "4A")
	{
		row_idx = 0;
	}
	else
	if (m_strGangMode ==  "8A")
	{
		row_idx = 1;
	}
	else
	{
		row_idx = 2;
	}

	bool reach_top    = false;
    for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ) {

        m_curTestID.set( 0 );// Reset to start for each channel

	int gangedDpsNum =  dpsToTest( i );
	if ( gangedDpsNum  >= m_numOfGangedDps ) continue;

	int startingDpsNum = m_numOfDpsPerGangedDps * gangedDpsNum;
	int lastDpsNum     = startingDpsNum + m_numOfDpsPerGangedDps - 1;

	csc::UINT32 signalID = signalIdFor ( gangedDpsNum + m_startingChannelNumber);

	if ( m_testParams->isParamSet ( "NO_CAL_RESISTOR" ) == false ) {
	    m_DPS16Type->setCalCtrl( m_currentSlot,
				     m_resistorCalCtrlForCurRange[ currentRange ] );

	    setCalBus ( currentRange, startingDpsNum );
	}

	double voltageInc = 0.2;
	col_idx = 0;
	for ( double vForce = 3; vForce <= endVoltage && false == endTest; vForce += voltageInc ) {

	    vMsrParam.m_measSource = vForce <= 4 ? V_MEAS_RCAL_4V : V_MEAS_RCAL_8V;
	    m_DPS16Type->setMeasSource( signalID, vMsrParam.m_measSource );

	    m_DPS16CardImp->setVForce( signalID, vForce );

	    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20 * 1000);

	    std::vector<double>  vMeasuredVec;
	    getMeasurementFromAdc ( m_dpsVmeasureFlag << startingDpsNum,
				    vMeasuredVec, vMsrParam );

	    double vMeasured = vMeasuredVec [ startingDpsNum ];
	    double expectedCurrent = vMeasured / m_refResistorForCurRange[ currentRange ];

	    if ( verbose ) {
		m_strStrm << "Forced a voltage of " << vForce
			  << " measured " << vMeasured  << endl;
		m_diagDisplayUtil->logOutPut ( m_strStrm );
		pause ( );
	    }

        std::ostringstream ostrStream;
        ostrStream << "Delta of " << vForce << "V force ";
        setDlogComment( ostrStream.str ( ) );

	    // get the current for each dps
	    std::vector<double>  iMeasured;
	    double measuredCurrent = measureCurrent ( signalID,
						      iMeasured, iMsrParam,
						      startingDpsNum, lastDpsNum,
						      vMeasured,
						      m_refResistorForCurRange[ currentRange ]);

	    CSC::Diag::teDiagResult  measurementStatus = CSC::Diag::keCalDiagPass;

	    if ( displayFullLoad ) {
         char meas_str[256];

         sprintf(meas_str, "Reading of %4.3f V force", vForce);
         m_dlog->DLog( m_curTestID.get() + 10, meas_str, measuredCurrent,
                                min[row_idx][col_idx], max[row_idx][col_idx],
                       U_A, "", DiagSupportLib::GetSlotNumber(), lastDpsNum);
		 if (reach_top)
		 {
			reach_top = false;
		 }
         sprintf(meas_str, "Delta of %4.3f V force", vForce);
         status = m_dlog->DLog( m_curTestID.get(), meas_str, measuredCurrent - expectedCurrent,
                                del_min[row_idx][col_idx], del_max[row_idx][col_idx],
								U_mA, "", DiagSupportLib::GetSlotNumber(), lastDpsNum);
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

	    if( false == status ) {
		testStatus = CSC::Diag::keCalDiagFail;
	    }

	    if ( CSCDpsDiagBaseClass::checkLoop() )
		{
			vForce -= voltageInc;
		}
		else
		{
        	m_curTestID.incr();
			col_idx++;
		}

	    // make sure we can go to the end of the voltage.
	    if ( (vForce < endVoltage ) && ((vForce + voltageInc) > endVoltage )) {
			reach_top	 = true;
			vForce = endVoltage - voltageInc;
	    }

	} // end of voltage loop

	m_DPS16Type->setVForce( signalID, 6.0, 0.0 );

    } // end of gangedDpsNum

    return testStatus;
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagGangMode::cleanup ( )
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
void CSCDpsDiagGangMode::setUpMeasureParams ( DpsMeasureParameter& msrParam )
{
    initMeasureParameter( msrParam, dps16::I_MEAS );
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagGangMode::initDisplayParams ( DisplayStruct& perDpsDisplay,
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
void CSCDpsDiagGangMode::initForAtestRun ( DpsMeasureParameter&  msrParam )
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
CSC::Diag::teDiagResult  CSCDpsDiagGangMode::runTest( )
{
#if 0
    m_strStrm << endl << endl
	      << "\t -----------------------------------------------------------------" << endl
	      << "\t DPS " << m_strGangMode << " Ganged  mode test"<< endl
	      << "\t Testing Slot " << m_currentSlot << endl
	      << "\t -----------------------------------------------------------------"
	      << endl << endl ;
#endif
    CSC::Diag::teDiagResult testStatus = CSC::Diag::keCalDiagPass;

    try {

	//m_diagDisplayUtil->logOutPut ( m_strStrm );

	CSCDiagControl Control;
	Control.m_DisplayLevel = DISPLAY_ALL;

	Voltage.m_slewRate = 0.01;                // 10mV/us

	DisplayStruct  display;
	DisplayStruct  gangDisplay;

	initDisplayParams ( display, gangDisplay, Control );

	DpsMeasureParameter  iMsrParam;
	DpsMeasureParameter  vMsrParam;

	initForAtestRun ( iMsrParam );
	vMsrParam = iMsrParam;
	vMsrParam.m_measSource = V_MEAS_RCAL_4V;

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

    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } catch ( ... ) {
	cleanup ( );
	return keCalDiagAborted;
    }

    cleanup ( );

    return testStatus;

}
