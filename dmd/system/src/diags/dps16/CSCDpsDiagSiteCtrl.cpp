//
//**************************************************************
//
//  $Workfile:   CSCDpsDiagSiteCtrl.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//  Version:    1.0
//
//  Author:     Belayneh Zawde
//
//  Description:
//
//
//--------------------------------------------------------------

#include "CSCDpsDiagSiteCtrl.h"
#include "PhxUtils.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;


CSCDpsDiagSiteCtrl::CSCDpsDiagSiteCtrl( const string &configuration,
					int           slot,
					CTaskBase    *dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);
}


//##ModelId=40BCE5D602A0
CSCDpsDiagSiteCtrl::~CSCDpsDiagSiteCtrl()
{


}

/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::checkSetIClampCommon ( DpsMeasureParameter imsrParam,
						DisplayStruct&      display,
						CSCDiagControl&     control,
						int&                hdrflag,
						bool&               testPassed,
						double*             iClampArray,
                        const int*          testID,
						unsigned int*       dpsToCheck )

{

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    m_DPS16Type->setVForce( signalID_AllElements, 6.0, 6 ); // range, value

    m_DPS16Type->setMeasSource( signalID_AllElements, I_MEAS );

    m_DPS16Type->setIRange( signalID_AllElements, dps16::IRange_200mA );

    connectCalResistorForCurrentRange ( CSC::Diag::Dps16::CurRange200mA );

    double lastForcedClamp = 0.0;
    int lastTestID = 0;
    for ( int site = 0 ; site < 3; ++site ) {

	setQualifiedSite ( site );
	csc::UINT32 twoSiteSignalID = signalIdFor ( site == 0 ? CSC::Diag::SigAllChannel
						    : CSC::Diag::TwoSiteSigId );

	UINT32 siteReg;
	m_DPS16Type->readReg(m_currentSlot, 0xA0, siteReg, -1);

	double iClamp = iClampArray[ site ];
    m_curTestID.set( testID[site] );

	m_DPS16Type->setIClamp( twoSiteSignalID, 2.0, iClamp );

    std::ostringstream ostrStream;
    ostrStream << iClamp << "A clamp ";
    setDlogComment( ostrStream.str ( ) );

	std::vector<double> iMeasured;
	CSC::Diag::initVec ( iMeasured, dps16::numPhysicalDPS, 0.0 );

	for ( int dpsNum = 0 ; dpsNum < 16; ++dpsNum ) {
	    if ( ( (1 << dpsNum ) & dpsToCheck[ 0 ])  == 0 ) continue;

	    connectDpsToCalBus ( dpsNum, m_maxCurrentRangeValue[ CSC::Diag::Dps16::CurRange200mA ] );

	    PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot, 100 * 1000 );

	    std::vector<double> tmpIMeasured;

	    getMeasurementFromAdc (  1 << dpsNum, tmpIMeasured, imsrParam );

	    iMeasured[ dpsNum ] = tmpIMeasured[ dpsNum ];

	    std::string regName;
	    slotDpsName(regName, m_currentSlot, dpsNum);

	}

	//m_strStrm << endl;
	//m_diagDisplayUtil->logOutPut ( m_strStrm );
	if ( keCalDiagFail == displayMeasurementResultOSI( iMeasured, iClamp, U_A,
							display, DISP_LIMIT_FLAG,
							dpsToCheck[ site ] ) ) {
	    testPassed = false;
	}

    if ( site > 0 )
    {
        m_curTestID.set( lastTestID );

        std::ostringstream ostrStream;
        ostrStream << lastForcedClamp << "A clamp ";
        setDlogComment( ostrStream.str ( ) );

        if( keCalDiagFail == displayMeasurementResultOSI( iMeasured, lastForcedClamp, U_A,
                                                          display, DISP_LIMIT_FLAG,
                                                          dpsToCheck[ site == 1 ? 2 : 1 ] ) )
        {
            testPassed = false;
        }
    }

	lastForcedClamp = iClamp;
    lastTestID = testID[site];
    }

    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( TwoAmpMode ) );

    setQualifiedSite ( 0 );
    m_DPS16Type->setVForce( signalID_AllElements, 6.0, 0 ); // range, value
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::check2AmpSetIClamp ( DpsMeasureParameter imsrParam,
					      DisplayStruct&      display,
					      CSCDiagControl&     control,
					      int&                hdrflag,
					      bool&               testPassed )
{

    double iClamp[ 3 ]      = { 0.2, 0.1, 0.05 };
    unsigned int dpsToCheck[ 3 ] = { 0xC, 0x8, 0x4 };
    const int rangeTestID[3] = { 900000, 1000000, 1100000 };

    double savedRngError = display.m_rngError;

    display.m_rngError = 0.25;
    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( TwoAmpMode ) );

    checkSetIClampCommon ( imsrParam, display, control, hdrflag,
			   testPassed, iClamp, rangeTestID, dpsToCheck );

    display.m_rngError = savedRngError;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::checkSetIClamp ( DpsMeasureParameter vmsrParam,
					  DisplayStruct&      display,
					  CSCDiagControl&     control,
					  int&                hdrflag,
					  bool&               testPassed )
{
    m_hdrDisplayedFlag = 0;

    check2AmpSetIClamp ( vmsrParam, display, control, hdrflag, testPassed );

    //    checkGangMode4AmpSetIClamp ( vmsrParam, display, control, hdrflag, testPassed );

    //    checkGangMode8AmpSetIClamp ( vmsrParam, display, control, hdrflag, testPassed );

}

/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::checkSetVforceCommon ( DpsMeasureParameter vmsrParam,
						DisplayStruct&      display,
						CSCDiagControl&     control,
						int&                hdrflag,
						bool&               testPassed,
						double*             forceVoltage,
                        const int*          testID,
						unsigned int*       dpsToCheck )

{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );
    m_DPS16Type->setMeasSource( signalID_AllElements, V_MEAS_8V );


    double lastForcedVoltage = 0.0;
    int lastTestID = 0;
    for ( int site = 0 ; site < 3; ++site ) {

	setQualifiedSite ( site );
	csc::UINT32 twoSiteSignalID = signalIdFor ( site == 0 ? CSC::Diag::SigAllChannel
						    : CSC::Diag::TwoSiteSigId );

	UINT32 siteReg;
	m_DPS16Type->readReg(m_currentSlot, 0xA0, siteReg, -1);

	double vForce = forceVoltage[ site ];
    m_curTestID.set( testID[site] );

	//	m_DPS16Type->setMeasSource( twoSiteSignalID, vForce < 4 ? V_MEAS_4V : V_MEAS_8V );

	m_DPS16Type->setVForce( twoSiteSignalID, 6.0, vForce ); // range, value

    std::ostringstream ostrStream;
    ostrStream << vForce << "V force ";
    setDlogComment( ostrStream.str ( ) );


	PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot, 100 * 1000 );

	std::vector<double> vMeasured;
	getMeasurementFromAdc (  dpsToCheck[ 0 ] , vMeasured, vmsrParam );

	//m_strStrm << endl;
	//m_diagDisplayUtil->logOutPut ( m_strStrm );
	if ( keCalDiagFail == displayMeasurementResultOSI( vMeasured, vForce, U_V,
							display, DISP_LIMIT_FLAG,
							dpsToCheck[ site ] ) ) {
	    testPassed = false;
	}

    if ( site > 0 )
    {
        m_curTestID.set( lastTestID );

        std::ostringstream ostrStream;
        ostrStream << lastForcedVoltage << "V force ";
        setDlogComment( ostrStream.str ( ) );

        if( keCalDiagFail == displayMeasurementResultOSI( vMeasured, lastForcedVoltage, U_V,
                                                          display, DISP_LIMIT_FLAG,
                                                          dpsToCheck[ site == 1 ? 2 : 1 ] ) )
        {
            testPassed = false;
        }
    }

	lastForcedVoltage = vForce;
    lastTestID = testID[site];
    }

    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( TwoAmpMode ) );

    setQualifiedSite ( 0 );
    m_DPS16Type->setVForce( signalID_AllElements, 6.0, 0 ); // range, value
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::checkGangMode8AmpSetVforce ( DpsMeasureParameter vmsrParam,
						      DisplayStruct&      display,
						      CSCDiagControl&     control,
						      int&                hdrflag,
						      bool&               testPassed )
{
    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( EightAmpMode ) );

    double forceVoltage[ 3 ]           = { 1.5, 3.5, 5.5 };
    unsigned int dpsToCheck[ 3 ]       = { 0x1111, 0x1010, 0x0101 };
    const int rangeTestID[3] = { 600000, 700000, 800000 };

    checkSetVforceCommon ( vmsrParam, display, control, hdrflag,
			   testPassed, forceVoltage, rangeTestID, dpsToCheck );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::checkGangMode4AmpSetVforce ( DpsMeasureParameter vmsrParam,
						      DisplayStruct&      display,
						      CSCDiagControl&     control,
						      int&                hdrflag,
						      bool&               testPassed )
{
    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( FourAmpMode ) );

    double forceVoltage[ 3 ]           = { 2, 4, 6 };
    unsigned int dpsToCheck[ 3 ]       = { 0x5555, 0x4444, 0x1111 };
    const int rangeTestID[3] = { 300000, 400000, 500000 };

    checkSetVforceCommon ( vmsrParam, display, control, hdrflag,
			   testPassed, forceVoltage, rangeTestID, dpsToCheck );

}

/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::check2AmpSetVforce ( DpsMeasureParameter vmsrParam,
					      DisplayStruct&      display,
					      CSCDiagControl&     control,
					      int&                hdrflag,
					      bool&               testPassed )
{
    double forceVoltage[ 3 ]           = { 6, 3, 5 };
    unsigned int dpsToCheck[ 3 ]       = { 0xFFFF, 0xAAAA, 0x5555 };
    const int rangeTestID[3] = { 0, 100000, 200000 };

    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( TwoAmpMode ) );

    checkSetVforceCommon ( vmsrParam, display, control, hdrflag,
			   testPassed, forceVoltage, rangeTestID, dpsToCheck );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::checkSetVforce ( DpsMeasureParameter vmsrParam,
					  DisplayStruct&      display,
					  CSCDiagControl&     control,
					  int&                hdrflag,
					  bool&               testPassed )
{

    m_hdrDisplayedFlag = 0;

    check2AmpSetVforce ( vmsrParam, display, control, hdrflag, testPassed );

    checkGangMode4AmpSetVforce ( vmsrParam, display, control, hdrflag, testPassed );

    checkGangMode8AmpSetVforce ( vmsrParam, display, control, hdrflag, testPassed );

}


/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::setupMeasurementParmameters ( DpsMeasureParameter& vmsrParam,
						       DpsMeasureParameter& imsrParam )
{
    initMeasureParameter ( imsrParam, dps16::I_MEAS );

    // set up the parameter to be used to measure voltage
    // accross the cal resistors
    vmsrParam = imsrParam;
    vmsrParam.m_measSource = dps16::V_MEAS_4V;

    m_filterTime = dps16::SlowFilterTime;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::initDisplayParam ( DisplayStruct& display,
					CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initDisplayParam ( display, control, 0.001, 3.0e-3 );

    // for now, hardCode the testDetail
    display.m_TestDetail = STANDARD;
    switch ( display.m_TestDetail ) {
    case EXHAUSTIVE : m_incrementSize = 0.05; m_curTestID.setIncr( 10 ); break;
    case STANDARD   : m_incrementSize = 0.25; m_curTestID.setIncr( 50 ); break;
    case QUICK      : m_incrementSize = 1.0; m_curTestID.setIncr( 200 ); break;
    default         : m_incrementSize = 0.05; m_curTestID.setIncr( 10 ); break;
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagSiteCtrl::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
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
void CSCDpsDiagSiteCtrl::cleanup ( )
{
    // make sure we are in two amp mode
    m_DPS16Type->setConfiguration( m_currentSlot,
				   dpsConfigurationFor ( TwoAmpMode ) );

    // make sure we are in site zero
    setQualifiedSite (  0 );

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    initAllDps16 ( );
}

/**************************************************************
 *
 *
 */
//##ModelId=4017059C00DC
CSC::Diag::teDiagResult  CSCDpsDiagSiteCtrl::runTest()
{
#if 0
    m_strStrm << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl
	      << "\t CSCDpsDiagSiteCtrl::runTest " << endl
	      << "\t Slot " << m_currentSlot << endl
	      << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl;

    m_diagDisplayUtil->logOutPut ( m_strStrm );
#endif
    bool testPassed = true;

    try {

	DpsMeasureParameter vmsrParam;
	DpsMeasureParameter imsrParam;

	DisplayStruct display;

	CSCDiagControl control;
	int   hdrflag = 1;

	setupMeasurementParmameters ( vmsrParam, imsrParam ) ;

	initForAtestRun ( imsrParam, display, control );

	CSC::Diag::Dps16::CurrentRange cRange     = CSC::Diag::Dps16::CurRange2mA;

	Current.m_iRange  = m_currentRangeCtrl[ cRange ];

	csc::UINT32 signalID_AllElements = signalIdFor (  CSC::Diag::SigAllChannel );

	m_DPS16Type->setIRange( signalID_AllElements, 2.0 );
	m_DPS16Type->setIClamp( signalID_AllElements, 2.0, 2 );

	doPreMeasurementSetup ( imsrParam );

	checkSetVforce ( vmsrParam, display, control, hdrflag, testPassed );

	display.m_rngError = 0.015;
	checkSetIClamp ( imsrParam, display, control, hdrflag, testPassed );

	//	checkSetIRange ( imsrParam, display, control, hdrflag, testPassed );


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

    return testPassed ? keCalDiagPass : keCalDiagFail;
}

