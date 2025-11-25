#include <iterator> 

#include "CSCDpsCpDiag_2A_Loop.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include <vector>
#include <algorithm>
#include <string>
#include <map>

#include "stdlib.h"
#include "PhxUtils.h"

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;


string CSCDpsCp2ADiagsLoop::m_currentRangeStr[ dps16::numOfCurrentRanges ]  = {
    "2A", "200mA", "2mA", "200uA" 
};


double CSCDpsCp2ADiagsLoop::m_rngError[dps16::numOfCurrentRanges] = { 
    dps16::DPS16_I_LIMIT_ACC_Rng1,
    dps16::DPS16_I_LIMIT_ACC_Rng2,
    dps16::DPS16_I_LIMIT_ACC_Rng3,
    dps16::DPS16_I_LIMIT_ACC_Rng4
};   

double CSCDpsCp2ADiagsLoop::m_offsetAdj[dps16::numOfCurrentRanges]  = { 
    dps16::DPS16_I_LIMIT_OFFSET_Rng1,
    dps16::DPS16_I_LIMIT_OFFSET_Rng2,
    dps16::DPS16_I_LIMIT_OFFSET_Rng3,
    dps16::DPS16_I_LIMIT_OFFSET_Rng4
};
CSCDpsCp2ADiagsLoop::CSCDpsCp2ADiagsLoop( const string &configuration,
						    int           slot,
						    CTaskBase*    dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);
}



CSCDpsCp2ADiagsLoop::~CSCDpsCp2ADiagsLoop()
{


}

						  
/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult
CSCDpsCp2ADiagsLoop::displayResult ( int dpsNum,
				     double measuredValue,
				     double expectValue,
				     DisplayStruct& display,
				     CSCDiagControl control,
				     int hdrflag )
{

    string regName;

    slotDpsName(regName, m_currentSlot, dpsNum);

    return displayOneMeasurmentResult ( regName, measuredValue, expectValue,
					"A", display, DISP_LIMIT_FLAG, false );

}
/**************************************************************
 *
 *
 */
void CSCDpsCp2ADiagsLoop::setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam )
{
    initMeasureParameter ( dpsMsrParam, dps16::I_MEAS );

    m_filterTime = dps16::SlowFilterTime;
}


/**************************************************************
 *
 *
 */
void CSCDpsCp2ADiagsLoop::initDisplayParam ( DisplayStruct& display,
						  CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initDisplayParam ( display, control, 0.001, 3.0e-3 );
}
/**************************************************************
 *
 *
 */
void CSCDpsCp2ADiagsLoop::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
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
void CSCDpsCp2ADiagsLoop::cleanup ( )
{
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff(signalID_AllElements);
}

/**************************************************************
 *
 *
 */
bool CSCDpsCp2ADiagsLoop::dps16CpMeasSetup( double vForce, 
						       double                   rLoad,
						       DpsMeasureParameter&     msrParam,
						       DisplayStruct&           display,
						       CSCDiagControl&          control,
						       int&                     hdrflag )
{
    bool testPassed     = true;
    bool  continue_flag = true; // flag to stop test
    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

   for ( int i = 0; i < numOfDpsToTest ( ) ; ++i ){

   	int dpsNum = dpsToTest ( i );
   
   	csc::UINT32 signalID = signalIdFor ( dpsNum );
   
      m_DPS16CardImp->connectIddqFet( signalID );

      m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
      PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,1000);

      vFdacOffset( 0 );//modify offset to increase voltage dac output - (garentee 2A)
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
      
      if ( m_testParams->isParamSet ( CSC::Diag::Dps16::strVerbose ) ) {
         m_strStrm << "Forced a voltage of " << vForce << endl;
         m_diagDisplayUtil->logOutPut ( m_strStrm );
         pause ( );
      }
         
      if ( ! continue_flag ) break;
               
   	m_DPS16Type->setVForce( signalID, 6.0, 0); // dps
    }

    return testPassed;
}


/**************************************************************
 *
 *   
 */
CSC::Diag::teDiagResult  CSCDpsCp2ADiagsLoop::runTest( )
{
    
   m_strStrm << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl
        << "\t CSCDpsCp2ADiagsLoop::runTest " << endl
        << "\t Slot " << m_currentSlot << endl
        << "\t This test executes a continuous 2 A loop on the lower 8 channels.  " << endl
        << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl;

   m_diagDisplayUtil->logOutPut ( m_strStrm );
   bool testPassed = true;
   DpsMeasureParameter msrParam;
   DisplayStruct display;
   CSCDiagControl control;
   int   hdrflag = 1;
   msrParam.m_numSample = 4000;
   double cpLoadLo = 3.0;
   double vForceHi = 6.0; // only force 6V for this test
                        // 
   double fudgeFactor = 25; //created fudge to get loopTime equivelent to seconds
   double delay = 1000e-6;  //DUTY CYCLE

   int loopTime = 600; //LOOP TIME in seconds
   std::string loopTimeParam ( "DPS16_LOOP_TIME" );
   m_testParams->getTestParam ( loopTimeParam, loopTime, loopTime );
   if ( loopTime < 0 || loopTime > 600 ) {
       loopTime = 600;
   }
   
   double sCount = ( ( (delay * fudgeFactor) * 10e+3) * (loopTime/10) );
//   bool mode=false;
   bool done = false;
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
   control.m_DisplayLevel = DISPLAY_ALL;
   display.m_highGB    = 500;
   display.m_lowGB     = 500;

   m_strStrm << endl <<endl 
        << "\t " << setfill ('*') << setw ( 102 ) << ('*') << setfill (' ') << endl;
   m_diagDisplayUtil->logOutPut ( m_strStrm );

   m_strStrm << endl <<endl 
        << "\t " << setfill ('*') << setw ( 102 ) << '*' << setfill ( ' ' ) << endl
        <<"\t CURRENT RANGE :    " << m_currentRangeStr[ curRange ];
   m_diagDisplayUtil->logOutPut ( m_strStrm ); 

   Current.m_iRange     = m_currentRangeCtrl[ curRange ];

   m_DPS16Type->setIRange( signalID_AllElements, Current.m_iRange );
   PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,1000);

   
   for ( int i = 0; i <8 ; ++i ){
   
      int dpsNum = dpsToTest ( i );
      
      csc::UINT32 signalID = signalIdFor ( dpsNum );
      
      
      m_DPS16CardImp->connectIddqFet( signalID, false );  
      m_DPS16Type->setIRange( signalID, Current.m_iRange );  
      m_DPS16Type->setVForce(signalID, 6.0, vForceHi); // range, value
      vFdacOffset( 0 );//modify offset to increase voltage dac output - (gaurentee 2A)
      PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20 * 1000);
   }
   
   m_strStrm << "\t Forced a voltage of " << vForceHi << endl;
   m_strStrm << "\t Apply external cooling fan to DpsCp heat sink if possible " << endl;
   m_strStrm << "\t LOOPING.......... " << endl<<endl;
   m_diagDisplayUtil->logOutPut ( m_strStrm );
   //    pause ( "PAUSE", 1 );
  
   std::string str;
//   getline(cin, str);
   cout << "\t Apply external cooling fan to DpsCp heat sink if possible " << endl<<endl;
   cout << "\t Countdown to....."<<(loopTime/60)<<" minuites. Press enter to EXIT sooner."<<endl<<endl;
   while ( (!done ) && (sCount != 0) ) { //seconds

     PhxUtils::DmdBus_waitMicroSecDly(m_currentSlot,20000 );
     if ( isKeyBoardHit ( delay ) || m_diagDisplayUtil->shouldTestBeHalted ( ) ) done = true;

     sCount--;
  }


   m_diagDisplayUtil->printIMeasureHdr3();
   
   testPassed = dps16CpMeasSetup( vForceHi,
				  cpLoadLo,
				  msrParam,
				  display, 
				  control,
				  hdrflag );

   cleanup ( );
   
   m_DPS16CardImp->disConnectIddqFet ( signalID_AllElements, false );  
   m_DPS16CardImp->disConnectOutPut(signalID_AllElements);
   m_DPS16CardImp->loadHardwareCalDAC( );

   unsetenv( "PAUSE" );
   if( false == testPassed ) {
      m_strStrm << "\t DPS16CP 2A LOOP LO CHAN DIAG  = \t FAIL " << endl << endl;
   } else {
      m_strStrm << "\t DPS16CP 2A LOOP LO CHAN DIAG  = \t PASS " << endl << endl;
   }
   
   m_diagDisplayUtil->logOutPut ( m_strStrm );
   return testPassed ? keCalDiagPass : keCalDiagFail;

}
