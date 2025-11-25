#include <cmath>

#include "CSCDpsCalIMeasure.h"
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <vector>
#include <map>
#include <string>
#include <sys/time.h>
#include <algorithm>
#include "CSCFormatNumber.h"
#include <sstream>

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;


dps16::MeasSource m_4VRange;
dps16::MeasSource m_8VRange;


//##ModelId=4123AAF601BB
CSCDpsCalIMeasure::CSCDpsCalIMeasure( const string &configuration,
				      int           slot,
				      CTaskBase    *dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
    init(slot, configuration);

    checkIfExternalResistorIsToBeUsed ( );

    for ( int dpsNum = 0 ; dpsNum < dps16::numPhysicalDPS; ++dpsNum ) {
	m_calStatus[ dpsNum ][ CurRange2A ]    = keCalDiagPass;
	m_calStatus[ dpsNum ][ CurRange200mA ] = keCalDiagPass;
	m_calStatus[ dpsNum ][ CurRange2mA ]   = keCalDiagPass;
	m_calStatus[ dpsNum ][ CurRange200uA ] = keCalDiagPass;
    }

}// end of CSCDpsCalIMeasure::CSCDpsCalIMeasure


//##ModelId=4123AAF601CD
CSCDpsCalIMeasure::~CSCDpsCalIMeasure()
{

}


/**************************************************************
 *
 *
 */
void  CSCDpsCalIMeasure::checkIfExternalResistorIsToBeUsed ( )
{
    if ( m_testParams->isParamSet ( strNoCalResistor ) ) {
	m_4VRange = dps16::V_MEAS_4V;
	m_8VRange = dps16::V_MEAS_8V;

	double resistor = 3.003;
	char* p;
	if ( ( p = getenv ("R")) != 0 ) resistor = atof ( p );
	m_refResistorForCurRange[ CurRange2A ] = resistor;
	cout << " m_refResistorForCurRange[ CurRange2A ] "<< m_refResistorForCurRange[ CurRange2A ]  << endl;

    } else {
	m_4VRange = dps16::V_MEAS_RCAL_4V;
	m_8VRange = dps16::V_MEAS_RCAL_8V;
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::forceCurrent( int dpsNum,
				      double currentValue, CSC::Diag::Dps16::CurrentRange currentRange,
				      double& currentExpect, double& currentMeasured,
				      DpsMeasureParameter dpsVoltMsrParam,
				      DpsMeasureParameter dpsCurrentMsrParam )
{
        
    csc::UINT32 signalID = signalIdFor ( dpsNum );

    double voltForce = currentValue * m_refResistorForCurRange[ currentRange ];

    double voltMeasured;

    getMeasurements ( signalID, dpsNum,
		      dpsVoltMsrParam,
		      dpsCurrentMsrParam,
		      voltForce,
		      voltMeasured,
		      currentMeasured,
		      currentExpect,
		      m_refResistorForCurRange[ currentRange ] );

    if( m_testParams->isParamSet(  strVerbose ) ) {
	m_strStrm << endl << "\t\t Force Voltage is " << scientific << voltForce 
	     << " into " << dec << m_refResistorForCurRange[currentRange] << "ohms" << endl
	     << "\t\t\t Measured voltage at load = " << CSCFormatNumber (voltMeasured, "V" ) << endl
	     << "\t\t\t IMeasured = " <<  CSCFormatNumber ( currentMeasured, "A" ) << endl
	     << "\t\t\t IExpectedLo = " <<  CSCFormatNumber (currentExpect, "A" )  << endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );

	pause ( );
    }

}

/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::lookUpTable(int dpsNum, int numSegment, 
				    CSC::Diag::Dps16::CurrentRange currentRange, 
				    double iVal[ ], double gain[ ][16], 
				    double offset[ ][16], double boundary[ ][16],
				    DpsMeasureParameter& dpsVoltMsrParam,
				    DpsMeasureParameter& dpsCurrentMsrParam )
{
    double iExpect1, iExpect2, iMeasure1, iMeasure2;
    int segment = 0;
        
    forceCurrent( dpsNum, iVal[0], currentRange, iExpect1, iMeasure1,
		  dpsVoltMsrParam, dpsCurrentMsrParam );

    boundary[ segment ][dpsNum] = 0; // always assume to be 0. User defined.

    for (int k = 1; k <= numSegment ; ++k, ++segment) {
	m_strStrm << "Segment " << k ;
	m_diagDisplayUtil->logOutPut ( m_strStrm );

	forceCurrent( dpsNum, iVal[ k ] , currentRange, iExpect2, iMeasure2,
		      dpsVoltMsrParam, dpsCurrentMsrParam );

	double g = calcGain ( iExpect2, iExpect1, iMeasure2, iMeasure1 );;
	gain[segment][dpsNum] = g;

	offset[segment][dpsNum] = calcOffset ( g, iExpect2, iMeasure2 );

	boundary[segment + 1][dpsNum] = iMeasure2;

	m_strStrm << " expected i " << iExpect2 << " measured i " << iMeasure2 ;
	m_strStrm << " gain " << gain[segment][dpsNum ]
		  << " offset " << offset[segment][dpsNum] << endl;

	m_diagDisplayUtil->logOutPut ( m_strStrm );

	iMeasure1 = iMeasure2;
	iExpect1 = iExpect2;
    }

    boundary[numSegment][dpsNum] = m_maxCurrentRangeValue [ currentRange ];
}

/**************************************************************
 *
 *
 */
double CSCDpsCalIMeasure::measureCurrent ( int dpsNum, 
					   DpsMeasureParameter& msrParam,
					   double currentRange,
					   double vForce,
					   double resistor )
{
    csc::UINT32 signalID = signalIdFor ( dpsNum );

    std::vector<double> iMeasured;

    m_DPS16Type->setMeasSource( signalID, msrParam.m_measSource);
    m_DPS16Type->setIRange( signalID, currentRange );
              
    bool calibrated = false;
    getPulsedMeasurement ( dpsNum, vForce, resistor,
			   iMeasured, msrParam, calibrated );

    return ( iMeasured[ dpsNum ] );
}
						  

/**************************************************************
 *
 *
 */
double CSCDpsCalIMeasure::measureVoltage ( int dpsNum, DpsMeasureParameter& msrParam,
					   double vForce, double resistor )
{               
    //    csc::UINT32 signalID = signalIdFor ( dpsNum );
    csc::UINT32 signalID = signalIdFor ( CSC::Diag::SigAllChannel );

    std::vector<double> vMeasured;

    msrParam.m_measSource = m_4VRange;
    if ( vForce >= 4.0) msrParam.m_measSource = m_8VRange;
	    
    m_DPS16Type->setMeasSource( signalID, msrParam.m_measSource );
    
    bool calibrated = true;
    getPulsedMeasurement ( dpsNum, vForce, resistor,
			   vMeasured, msrParam, calibrated );

    double voltMeasured = vMeasured [ dpsNum ];

    if( m_testParams->isParamSet( strVerbose ) )  {
	m_strStrm << endl << "\t\t Forced Voltage " << scientific << vForce
	     << "\t Measured voltage at load = " << scientific << voltMeasured << endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );

	pause ( );
    }

    return ( voltMeasured );
}					


/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::getMeasurements ( csc::UINT32 signalID, int dpsNum,
					  DpsMeasureParameter& dpsVoltMsrParam,
					  DpsMeasureParameter& dpsCurrentMsrParam,
					  double vForce,
					  double& voltMeasured,
					  double& currentMeasured, 
					  double& currentExpected, 
					  double resistor )
{
    m_DPS16Type->setIRange( signalID, Current.m_iRange );

    voltMeasured = measureVoltage ( dpsNum, dpsVoltMsrParam, vForce, resistor );

    currentMeasured = measureCurrent (dpsNum, dpsCurrentMsrParam, Current.m_iRange, 
				      vForce, resistor );
		
    // To improve the accuracy of Iexpect, we let it equal to Vmeasured/R.
    // Vmeasure is the voltage at the load resistor
    currentExpected = ( voltMeasured / resistor );
}

/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::doSegmentedCal ( int dpsNum, CSC::Diag::Dps16::CurrentRange currentRange,
					 DpsMeasureParameter& dpsVoltMsrParam,
					 DpsMeasureParameter& dpsCurrentMsrParam )
{
    double gainMax[ ]   = { dps16::gainMax_2A,   dps16::gainMax_200mA,
			    dps16::gainMax_2mA, dps16::gainMax_200uA};

    int arraySize = 40;
    double iValue[arraySize+1];
    double gain[arraySize] [16];
    double offset[arraySize][16];
    double boundary[arraySize+1][16];
    double range;

    iValue[0] = 0;

    if ( CurRange200uA == currentRange ) {
	range = 200e-6;
	arraySize = 21;
    } else if ( CurRange2mA == currentRange ) {
	range = 2e-3;
	arraySize = 21;
    } else if ( CurRange200mA == currentRange ) {
	arraySize = 21; //dps16::numSegment_200mA;
	iValue[0] = 0; iValue[1] = 0.001; iValue[2] = 0.002; iValue[3] = 0.004; iValue[4] = 0.006;
	iValue[5] = 0.08; iValue[6] = 0.01; iValue[7] = 0.012; iValue[8] = 0.015; iValue[9] = 0.050; 
	iValue[10]=0.10; iValue[11]=0.15; iValue[12]=0.180; iValue[13]=0.2;
	range = 0.200;
    } else if (  CurRange2A == currentRange ) {
	arraySize = 21; //dps16::numSegment_2A;
	iValue[0] = 0; iValue[1] = 0.035; iValue[2] = 0.8; iValue[3] = 0.9; iValue[4] = 0.95; iValue[5] = 1.0;
	iValue[6] = 1.05; iValue[7] = 1.10; iValue[8] = 1.15;iValue[9] = 1.20; iValue[10] = 1.25; iValue[11] = 1.30;
	iValue[12]=1.35; iValue[13]=1.40;  iValue[14]=1.45; iValue[15]=1.50; iValue[16]=1.55; iValue[17]=1.60; 
	iValue[18]=1.65; iValue[19]=1.70; iValue[20]=1.75; iValue[21]=1.8;
	range = 2;
    }

    char* segs = getenv("SEGMENTS");
    if ( segs != 0 ) arraySize = atoi ( segs );

    cout << "Array size = " << arraySize << endl;

    for ( int i = 1 ; i < arraySize; i ++ ) {
	iValue[i] = iValue [ i - 1] + (range / arraySize);
	cout << iValue[ i ] << endl;
    }
    iValue[ arraySize ] = range;

    lookUpTable( dpsNum, arraySize, currentRange, iValue, gain, offset, boundary,
		 dpsVoltMsrParam, dpsCurrentMsrParam );
         
    // Store to member variables
    for (int segment = 0; segment < arraySize; segment++ ) {

	if ( (gain[segment][dpsNum] > gainMax[ currentRange ] ) 
	     || (gain[segment][dpsNum] < 0)  ) gain[segment][dpsNum] = 1;

	m_Imeasure_gain[currentRange][dpsNum][segment]  = gain[segment][dpsNum];
	
                   
	if ( abs(offset[segment][dpsNum]) > dps16::offsetMax_2A) offset[segment][dpsNum] = 0;

	m_Imeasure_offset[currentRange][dpsNum][segment] = offset[segment][dpsNum];

	m_current_boundary[currentRange][dpsNum][segment] = boundary[segment+1][dpsNum];
    }

    //return checkCalibration ( dpsNum, currentRange );
    checkCalibration ( dpsNum, currentRange );
}


/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::checkCalibration ( int dpsNum, 
					   CSC::Diag::Dps16::CurrentRange currentRange )
{
    double boundary;
    double gainMax;
    double offsetMax;
    double offsetMin;

	gainMax   = 1.2; 

    switch (currentRange) {
    case CSC::Diag::Dps16::CurRange200uA: 
	boundary = dps16::boundaryMax200uA; 
	// gainMax   = dps16::gainMax_200uA; 
	// offsetMax = dps16::offsetMax_200uA; 
    offsetMax =  20.0e-6;
    offsetMin = -20.0e-6;
    m_curTestID.set( 0 );
	break;
    case CSC::Diag::Dps16::CurRange2mA:   
	boundary = dps16::boundaryMax2mA;  
	// gainMax   = dps16::gainMax_2mA; 
	// offsetMax = dps16::offsetMax_2mA; 
    offsetMax =  0.20e-3;
    offsetMin = -0.20e-3;
    m_curTestID.set( 1000000 );
	break;
    case CSC::Diag::Dps16::CurRange200mA:
	boundary = dps16::boundaryMax200mA; 
	// gainMax   = dps16::gainMax_200mA; 
	// offsetMax = dps16::offsetMax_200mA; 
    offsetMax =  20.0e-3;
    offsetMin = -20.0e-3;
    m_curTestID.set( 2000000 );
	break;
    default:
    case CSC::Diag::Dps16::CurRange2A:    
	boundary  = dps16::boundaryMax2A; 
	// gainMax   = dps16::gainMax_2A; 
	// offsetMax = dps16::offsetMax_2A; 
    offsetMax =  200.0e-3;
    offsetMin = -200.0e-3;
    m_curTestID.set( 3000000 );
	break;
    }

#	if (0)
	// This loop will cause 2A rnage gain and offset report 3 times, do not know why we have the code here.
    for ( int seg = 0 ; seg <= boundary ; ++ seg ) {
#	else
	int seg = 0;
#	endif
	bool oneSegStatus = keCalDiagPass;

	double gain = abs(m_Imeasure_gain[ currentRange ][dpsNum][seg]);

    //string regName;
    //slotDpsName(regName, m_currentSlot, dpsNum);
        bool result = m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), DiagSupportLib::GetSlotNumber(), dpsNum, 
                                                            getDlogComment(), U_NULL, 0.8, gainMax, gain, " gain" );

    m_curTestID.incr();

	if ( !result ) {
	    oneSegStatus = keCalDiagFail;

	    reportAtestResult ( false );
	} else {
	    reportAtestResult ( true );
	}

	double offset =  m_Imeasure_offset[ currentRange ][dpsNum][seg];

    //slotDpsName(regName, m_currentSlot, dpsNum);
    result = m_diagDisplayUtil->printMeasuredValueOSI( m_curTestID.get(), DiagSupportLib::GetSlotNumber(), dpsNum, 
                                                       getDlogComment(), U_A, offsetMin, offsetMax, offset, " offset" );

    m_curTestID.incr();

	if ( !result  ) {
	    oneSegStatus = keCalDiagFail;

	    reportAtestResult ( false );
	} else {
	    reportAtestResult ( true );
	}

	if ( keCalDiagFail == oneSegStatus ) {
	    m_calStatus[ dpsNum ][ currentRange ]          = keCalDiagFail;
	    m_Imeasure_gain[ currentRange ][dpsNum][seg]   = 1.0;
	    m_Imeasure_offset[ currentRange ][dpsNum][seg] = 0;
	}
#	if (0)
    }	// for (int seg ...)
#	endif

}

/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::doTwoPointCal ( int dpsNum, CSC::Diag::Dps16::CurrentRange currentRange,
					double rangeValue,
					DpsMeasureParameter& dpsVoltMsrParam,
					DpsMeasureParameter& dpsCurrentMsrParam )
{

    double vLow = 0.1 * (  rangeValue * m_refResistorForCurRange[ currentRange ] ); // corresponds to 10% of Irange
    double vHi = 0.9 * (   rangeValue * m_refResistorForCurRange[ currentRange ] ); // corresponds to 90% of Irange

    double currentExpectedLo = 100;
    double currentMeasuredLo = 300;
    double currentExpectedHi = 100;
    double currentMeasuredHi = 300;

    csc::UINT32 signalID = signalIdFor ( dpsNum );


    for ( int m = 0; m < 2; m++) {

	double voltMeasured;
	double voltForce = (m == 0) ? vLow : vHi;

	getMeasurements ( signalID, dpsNum,
			  dpsVoltMsrParam,
			  dpsCurrentMsrParam,
			  voltForce,
			  voltMeasured,
			  m == 0 ? currentMeasuredLo : currentMeasuredHi, 
			  m == 0 ? currentExpectedLo : currentExpectedHi, 
			  m_refResistorForCurRange[ currentRange ] );
	
	//**********************************************************************************

	static const std::string unit("A");
	if( m_testParams->isParamSet( strVerbose ) ) {
	    if ( m == 0 ) {
		m_strStrm << "\t\t IMeasuredLo = " << CSCFormatNumber (currentMeasuredLo, unit )
		     << "\t IExpectedLo = " << CSCFormatNumber (currentExpectedLo, unit ) << endl;
		m_diagDisplayUtil->logOutPut ( m_strStrm );

	    } else {
		m_strStrm << "\t\t IMeasuredHi = " << CSCFormatNumber (currentMeasuredHi, unit )
		     << "\t IExpectedHi = " << CSCFormatNumber (currentExpectedHi, unit ) << endl;
		m_diagDisplayUtil->logOutPut ( m_strStrm );

	    }
	    pause();

	    reportAtestResult ( true );
	}

    } // end of for m do loop


    double delta = (currentMeasuredHi - currentMeasuredLo);
    double gain =  delta != 0 ? ( currentExpectedHi - currentExpectedLo) / delta : 0;
    double offset  = currentExpectedHi - gain * currentMeasuredHi ;

    if( m_testParams->isParamSet( strVerbose ) ) {
	m_strStrm << endl << "\t\t Based upon the 2 previous force voltage values, calculate " << endl;
	m_strStrm << "\t\t\t Gain[" << dpsNum << "] = \t " << dec << gain << endl;
	m_strStrm << "\t\t\t Offset[" << dpsNum << "] = \t " << dec << offset << endl;
	m_strStrm << "\t\t";
	m_diagDisplayUtil->logOutPut ( m_strStrm );

	pause();
    }
    
    m_Imeasure_gain[ currentRange ][dpsNum][0]     = gain;
    m_Imeasure_offset[ currentRange ][dpsNum][0]   = offset;
    m_current_boundary[ currentRange ][dpsNum][0]  = m_maxCurrentRangeValue [ currentRange ];


    checkCalibration ( dpsNum, currentRange );
} 

/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::calibrateACurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange,
						 DpsMeasureParameter&    dpsVoltMsrParam,
						 DpsMeasureParameter&    dpsCurrentMsrParam ) 

{
    string currentRangeStr[ dps16::numOfCurrentRanges ]  = { "2A", "200mA", "2mA", "200uA" };


    std::ostringstream ostrStream;
    ostrStream << currentRangeStr[ currentRange ] << " range";
    setDlogComment( ostrStream.str ( ) );


    Current.m_iRange = m_currentRangeCtrl[ currentRange ];

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );

    for (int j = 0; j < numOfDpsToTest ( ) ; ++j ){
	int dpsNum = dpsToTest ( j );
	
	//m_strStrm << "\t Calibrating Dps  " << dec << dpsNum << endl;
	//m_diagDisplayUtil->logOutPut ( m_strStrm );

	csc::UINT32 signalID = signalIdFor ( dpsNum );

	initializeDiag( signalID, m_currentSlot );

	m_DPS16Type->setCalCtrl( m_currentSlot, 
				 m_resistorCalCtrlForCurRange[ currentRange ] );
           
	if( m_testParams->isParamSet( strVerbose ) )  {
	    m_strStrm << "\t\t Select Load Resistor to " << dec 
		 << m_refResistorForCurRange[ currentRange ] << endl;
	    m_diagDisplayUtil->logOutPut ( m_strStrm );

	}

	if ( m_testParams->isParamSet ( strNoCalResistor ) == false ) {
	    connectDpsToCalBus ( dpsNum, m_maxCurrentRangeValue [ currentRange ] );
	}

	if ( getenv("SEG") ) 
	    doSegmentedCal ( dpsNum, currentRange,
			     dpsVoltMsrParam, dpsCurrentMsrParam );
	else 
	   doTwoPointCal ( dpsNum, currentRange, 
			   m_maxCurrentRangeValue[ currentRange ],
			   dpsVoltMsrParam, dpsCurrentMsrParam );


	initializeDiag( signalID, m_currentSlot );

	if( m_testParams->isParamSet( strVerbose ) ) {
	    m_strStrm << endl << "\t\t Resetting board to default state " << endl
		 << "\t\t Force voltage = 0 " << endl
		 << "\t\t Cal Bus = Normal " << endl
		 << endl;
	    m_diagDisplayUtil->logOutPut ( m_strStrm );

	}

	clearCalRelays ( );
    } // end of j < numOfDpsToTest

}

/**************************************************************
 *
 *
 */
bool CSCDpsCalIMeasure::displayCalResult ( )
{
    bool calPassed = true;

    bool dlogDebug = false;
    DiagSupportLib::GetCharParameter( "DEBUG_INFO_ENABLE", dlogDebug );
 
    string rangeStr[4] = { "2 A", "200 mA", "2 mA", "200 uA"};

    if( dlogDebug ) 
    {
        m_strStrm << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl
    	    <<"\t FINAL CURRENT MEASURE CALIBRATION RESULT  " ;
        m_diagDisplayUtil->logOutPut ( m_strStrm );
    }

    for ( int curRangeTestIndex = 0; curRangeTestIndex < numOfCurrentRangeToTest ( ); ++curRangeTestIndex ) {
	CSC::Diag::Dps16::CurrentRange currentRange = currentRangeToTest ( curRangeTestIndex );

        if( dlogDebug ) 
        {
	    m_strStrm << endl << "\t " << rangeStr[currentRange] << " Current Range" << endl;
	    m_diagDisplayUtil->logOutPut ( m_strStrm );

	    m_strStrm << "\t Chan_Seg "<< "\t\tGAIN  \t\t\tOFFSET[A]  \t\tHiBoundary[A]" <<endl;
	    m_diagDisplayUtil->logOutPut ( m_strStrm );
        }

	for (int dpsToTestIndex = 0; dpsToTestIndex < numOfDpsToTest ( ) ; ++dpsToTestIndex ){
	    int dpsNum = dpsToTest ( dpsToTestIndex );

	    bool done = false;
	    for (int seg = 0; false == done; ++seg) {
		bool oneSegcalFailed = keCalDiagFail == m_calStatus[ dpsNum ][ currentRange ];
		if ( oneSegcalFailed ) calPassed = false;
		reportAtestResult ( !oneSegcalFailed );
                if( dlogDebug ) 
                {
			m_strStrm << dec << "\t " << dpsNum << "_" << seg 
				<< "\t\t\t" << setprecision(4) 
				<< m_Imeasure_gain[ currentRange ][dpsNum][seg] 
				<< "\t\t" << setprecision(5) 
				<< m_Imeasure_offset[ currentRange ][dpsNum][seg] 
				<< "\t\t" << setprecision(5) 
				<< m_current_boundary[ currentRange ][dpsNum][seg] 
				<< ( oneSegcalFailed ? FAIL : " " ) 
				<< endl;
			m_diagDisplayUtil->logOutPut ( m_strStrm );
		}
		if ( m_current_boundary[ currentRange ][dpsNum][seg] >= 
		     m_maxCurrentRangeValue [ currentRange ] ) done = true;
	    }

	}
    }

    return calPassed;
}

/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::initCalData ( )
{
    for ( int dpsNum = 0; dpsNum < dps16::numPhysicalDPS; ++dpsNum ) {
	for ( int currentRange = 0; currentRange < dps16::numOfCurrentRanges; ++currentRange ) {
	    for (int segment = 0; segment < dps16::maxSegment; segment++ ) {
		m_Imeasure_gain[currentRange][ dpsNum ][ segment ]     = 1.0;
		m_Imeasure_offset[ currentRange ][ dpsNum ][ segment ] = 0.0;
		m_current_boundary[currentRange ][ dpsNum ][ segment ] = 0.0;
	    }
	}
    }
}


/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::setupMeasurementParmameters ( DpsMeasureParameter& msrParam )
{
    initMeasureParameter ( msrParam, dps16::I_MEAS );

    m_filterTime = dps16::SlowFilterTime;
}

/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::initDisplayParam ( DisplayStruct&  display,
					   CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initDisplayParam ( display, control, 
					    dps16::DPS16_I_LIMIT_ACC,
					    dps16::DPS16_I_LIMIT_OFFSET_Rng1 );

    // for now, hardCode the testDetail
    switch ( display.m_TestDetail ) {
    case EXHAUSTIVE : m_incrementSize = 0.1; m_curTestID.setIncr( 10 ); break;
    case STANDARD   : m_incrementSize = 1.0; m_curTestID.setIncr( 100 ); break;
    case QUICK      : m_incrementSize = 3.0; m_curTestID.setIncr( 300 ); break;
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::initForAtestRun ( DpsMeasureParameter& msrParam,
					  DisplayStruct&       display,
					  CSCDiagControl&      control )
{
    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

    initDisplayParam ( display, control );
}


/**************************************************************
 *
 *
 */
void CSCDpsCalIMeasure::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
//##ModelId=4123AAF601D7
CSC::Diag::teDiagResult  CSCDpsCalIMeasure::runTest( )
{
#if 0
    m_strStrm << endl << endl <<"DPS CURRENT MEASURE CALIBRATION"<< endl
	      << "\t -----------------------------------------------------------------" << endl
	      << "\t CSCpsCalIMeasure::runTest(): " << endl
	      << "\t Slot " << m_currentSlot << endl
	      <<"\t Calibrates the current measurement. " << endl
	      <<"\t Assumes the Force Voltage and Measure ADC is working " << endl
	      <<"\t Stores the gain and offset correction in FPGA.  " << endl;
#endif
    bool calPassed;

    try {

//	m_diagDisplayUtil->logOutPut ( m_strStrm );

	DpsMeasureParameter dpsCurrentMsrParam;

	DpsMeasureParameter dpsVoltMsrParam;

	DisplayStruct displayStruct;

	CSCDiagControl control;

	setupMeasurementParmameters ( dpsCurrentMsrParam ) ;

	initForAtestRun ( dpsCurrentMsrParam, displayStruct, control );

	dpsVoltMsrParam = dpsCurrentMsrParam;

	dpsVoltMsrParam.m_measSource = dps16::V_MEAS_4V;

	doPreMeasurementSetup ( dpsCurrentMsrParam );

	m_incrementSize = 0.1;

	Voltage.m_slewRate = 0.01;                // 10mV/us

	Current.m_iClamp = 2.0;

	initCalData ( );

	for ( int i = 0; i < numOfCurrentRangeToTest ( ); ++i ) {

	    CSC::Diag::Dps16::CurrentRange currentRange = currentRangeToTest ( i );

	    calibrateACurrentRange ( currentRange, 
				     dpsVoltMsrParam, dpsCurrentMsrParam );

	}     // end of current range selection

                
	calPassed = displayCalResult ( );
         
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

    return calPassed ? keCalDiagPass : keCalDiagFail;
}



//##ModelId=4123AAF601FF
void CSCDpsCalIMeasure::loadCalValToEEPROM(csc::UINT32 slot)
{

    CSCDps16CalContainer calContainer(m_currentSlot);
#if 0
    m_strStrm  << endl << endl
	       << "\t " << setfill ('-') << setw ( 80 ) << ('-') << setfill (' ') << endl
	       << "Loading CAL Data to EEPROM on slot " << slot << endl
	       << "\t " << setfill ('-') << setw ( 80 ) << ('-') << setfill (' ') << endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );
#endif

    dps16::MeasSourceCal measCalRange[ ] = { dps16::I_MEAS_2A_CAL, dps16::I_MEAS_200mA_CAL,
					     dps16::I_MEAS_2mA_CAL, dps16::I_MEAS_200uA_CAL };

    std::vector<double> gain ( dps16::maxSegment, 0.0 );
    std::vector<double> offset( dps16::maxSegment, 0.0 );
    std::vector<double> boundary( dps16::maxSegment, 0.0 );


    for (int dpsToTestIndex = 0; dpsToTestIndex < numOfDpsToTest ( ) ; ++dpsToTestIndex ){
	int dpsNum = dpsToTest ( dpsToTestIndex );
	for ( int curRangeTestIndex = 0; curRangeTestIndex < numOfCurrentRangeToTest ( ); ++curRangeTestIndex ) {
	    int currentRange = currentRangeToTest ( curRangeTestIndex );
	    for (int segment = 0; segment < dps16::maxSegment; segment++ ) {
		gain[ segment ]   = m_Imeasure_gain[currentRange][ dpsNum ][ segment ];
		offset[ segment ] = m_Imeasure_offset[ currentRange ][ dpsNum ][ segment ];
		boundary[ segment ] = m_current_boundary[currentRange ][ dpsNum ][ segment ];
	    }
	    calContainer.setAdpsImeasureSgmentCal ( dpsNum, measCalRange [ currentRange ], gain, offset, boundary );
	}
    }

    calContainer.setImeasureCalDate ( dpsToTestFlag ( ) );

    calContainer.writeImeasureCal (  );
}
