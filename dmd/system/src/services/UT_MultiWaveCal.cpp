#include <cmath>
#include <iostream>
#include <string>
#include "UT_MultiWaveDiagUtil.h"
#include "MW_units.h"
#include "UtilImpl.h"

#define     regWait     0.001
                             
using namespace multiwave;
using namespace multiwave::alarm;
using namespace std;
using namespace csc;
using namespace CSC::DMD;

//     zur Info :
//  Aufruf ohne   --channel=x -> AWG1
//  Aufruf mit    --channel=0 -> AWG1
//  Aufruf mit    --channel=1 -> AWG2
//  Aufruf mit    --channel=2 -> AWG3
//  Aufruf mit    --channel=3 -> AWG4
//  Aufruf mit    --channel=4 -> DIG1
//  Aufruf mit    --channel=5 -> DIG2
//  Aufruf mit    --channel=6 -> DIG3
//  Aufruf mit    --channel=7 -> DIG4
//                

#define  T1     gettimeofday(&tv1, &tz); 
#define  T2     gettimeofday(&tv2, &tz); 
#define  T3     gettimeofday(&tv3, &tz); 
#define  T4     gettimeofday(&tv4, &tz); 

#define  T1T2  cout << "     dt T1-> T2 : "<<     getTdiff( tv1,tv2) /1000.0 << "ms" <<endl;
#define  T1T3  cout << "     dt T1-> T3 : "<<     getTdiff( tv1,tv3) /1000.0 << "ms" <<endl; 



#define C_BLUE    "\033[39;34;1m"
#define C_YELLOW  "\033[39;33;1m"
#define C_GREEN   "\033[39;32;1m"
#define C_RED     "\033[39;31;1m"
#define C_OFF     "\033[0m"




long mw_chIdx;
csc::UINT32 loopSignal;
int mgtMultiplier=10;

#ifndef CH_LOOP
#define CH_LOOP     for( mw_chIdx=0;mw_chIdx<8;mw_chIdx++) { if( sig() & ( 1<<mw_chIdx)) { loopSignal = (sig()&0xFF000000) | (1<<mw_chIdx);
#endif

#ifndef AWG_LOOP
#define AWG_LOOP    for( mw_chIdx=0;mw_chIdx<4;mw_chIdx++) { if( sig() & ( 1<<(mw_chIdx*2))) { loopSignal = (sig()&0xFF000000) | (1<<(mw_chIdx*2));
#endif

#undef  ACP_LOOP	// remove because there is a version with a parameter

#ifndef ACP_LOOP
#define ACP_LOOP    for( mw_chIdx=0;mw_chIdx<4;mw_chIdx++) { if( sig() & ( 1<<(mw_chIdx*2+1))) { loopSignal = (sig()&0xFF000000) | (1<<(mw_chIdx*2+1));
#endif
 
#ifndef LOOP_END         
#define LOOP_END    }}
#endif



bool doCal=true;








bool isAwgSignal(csc::UINT32 sig)
{
   csc::UINT32 msk = sig & 0xffUL;
   
   return (msk & 0xaa)?false:true;
}

bool isAcpSignal(csc::UINT32 sig)
{
   csc::UINT32 msk = sig & 0xffUL;
   
   return (msk & 0x55)?false:true;
}

void enableMWLog(bool enable)
{
   extended::CSCMWDLogManager *m = extended::CSCMWDLogManager::getInstance();
	
   if(enable == true)
   {
      m->permit();
   }
   else
   {
      m->forbid();
   }
}




/**
******************************************************************************

\brief unitTestMW

\param 


*****************************************************************************/
CSCMultiWaveType	*multiWave = 0;
csc::UINT32             module;
csc::UINT32             slot;





void unitTestMW(int argc, char **argv)
{
	
   cout << "@ Get Services" << endl;
	
   CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
	
   CSCInstrumentType	*pInstrumentType = 0;
		    
   cout << "@ Get Instrument" << endl;
	
   // get multiwave instrument (pInstrumentType are equal objects multiWave)
   pInstrumentType = pResMap->getInstrumentTypePtr(keInstrumentType_MULTI_WAVE);
   multiWave      = (CSCMultiWaveType *)pInstrumentType;

   if (!multiWave) 
   {
      cout << "No MultiWave board available" << endl;
      return;
   }

   if(multiWave->getCardCount() == 0)
   {
      cout << "No Cards found" << endl;
      return;
   } 
	

   if(multiWave->getModuleSlot(0,module,slot) == false)
   {
      cout << "Cant read Module Slot of Board 0" << endl;
      return;
   }
	
   cout << "Use Module=" << module << " Slot=" << slot << endl;
	
	
}

/**
******************************************************************************

\brief loadDiagonalResMap

\param 

\return

*****************************************************************************/


///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

class mwInfo: public MultiWaveTest
{
public:
   mwInfo() : MultiWaveTest(6000, "Boardinformation") {};

   virtual bool test();
};

static mwInfo mwInfo;

bool mwInfo::test()
{
   cout << "****************************************************************************" << endl;
   cout << "***************        Boardinformation                         ************" << endl;
   cout << "****************************************************************************" << endl;

   csc::UINT32	version = inst()->getBoardVersion(sig());
   std::string serial  = inst()->getSerialNumber(sig());

   const char *serialCStr = serial.c_str();
	
   printf("Boardversion is %ld\n",version);
   printf("Serialnumber is '%s'\n",(serialCStr)?serialCStr:"UNKNOWN");
	
   fflush(stdout);
	
   return true;
	
}




/***************************************************************************************************************************
****************************************************************************************************************************
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****   
*****   /////////////////////////////////////////////                                ////////////////////////////////////////////////////////////   *****    
*****   ////////////////////////////////////////////   PMU CALIBRATION  ////////////////////////////////////////////////////////////   *****
*****   ///////////////////////////////////////////                                  ////////////////////////////////////////////////////////////   *****
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
****************************************************************************************************************************
***************************************************************************************************************************/



class calPmuTest : public MultiWaveTest
{
public:
   calPmuTest() : MultiWaveTest(2001, "Cal PMU") {};


/////////////////////////////////////////////////////////////////////////////////////////////
double adjustPmuFIoffset(long loopSignal, double iRange, double resValue  )
      {

	 long forceLsb=0,measLsb=0;
	 long loopCnt=0;
	 double voltage,realCurrent=1E6;
	 double resolution = iRange / 0x8000; // 1 << 15
	 double pmuRes=1E12;

	 while (loopCnt < 2 &&  ( fabs(realCurrent)>resolution || fabs(realCurrent-pmuRes )>resolution) )
	 {
	    // write default's to register
	    inst()->pmu()->setIForce(loopSignal,0.0 uA ,iRange);
	    CSCUtilImpl::DMD_wait( 10 ms );

	    inst()->pmu()->trigger(loopSignal);
	    voltage= MWmeasDMM( 0);
	    inst()->pmu()->getMeasValueI(loopSignal,pmuRes);

	    // vmeas offset - internal measurement - value after initialization
	    realCurrent= voltage / resValue;
	    forceLsb += (long)round( -realCurrent/resolution );
	    measLsb += (long)round( -(realCurrent-pmuRes)/resolution );
	    inst()->pmu()->setForceOffset(loopSignal , forceLsb );
	    inst()->pmu()->setMeasOffset(loopSignal ,  measLsb ); 				    // write cal_vmeas_offset to register

	    loopCnt++;
	 }
	 return(realCurrent );
      }

/////////////////////////////////////////////////////////////////////////////////////////////
double adjustPmuFIgain(long loopSignal, double iRange, double resValue  )
      {

	 long forceLsb=0,measLsb=0;
	 long loopCnt=0;
	 double voltage,realCurrent=1E6;
	 double resolution = iRange / 0x8000; // 1 << 15
	 double pmuRes=1E12;
  
	 while (loopCnt < 2 &&  ( fabs(realCurrent-iRange )>resolution || fabs(realCurrent-pmuRes )>resolution) )
	 {
	    inst()->pmu()->setForceGain(loopSignal , forceLsb ); 		                     // write default's to register
	    inst()->pmu()->setMeasGain(loopSignal , measLsb ); 		                     // write default's to register
	    inst()->pmu()->setIForce(loopSignal, iRange ,iRange);
	    CSCUtilImpl::DMD_wait( 10 ms );

	    inst()->pmu()->trigger(loopSignal);
	    voltage= MWmeasDMM( 0);
	    inst()->pmu()->getMeasValueI(loopSignal,pmuRes);

	    realCurrent= voltage / resValue;
	    forceLsb += (long)round( -(realCurrent-iRange)/resolution );
	    measLsb += (long)round( (realCurrent-pmuRes)/resolution );
	    inst()->pmu()->setForceGain(loopSignal , forceLsb ); 		                     // write default's to register
	    inst()->pmu()->setMeasGain(loopSignal , measLsb ); 		                     // write default's to register
 
	    loopCnt++;
	 }
	 return(realCurrent );
      }





////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


   virtual bool test();
};

static calPmuTest calPmuTest;



bool calPmuTest::test()
{
 


   double    realCurrent,  voltage;
   double   currRanges[]={25.0 mA , 2.0 mA , 200.0 uA,20 uA,2 uA};
   double   iRange;
   long  n,mult;
   double   fset,pClamp,nClamp;
   int  gainInit;
   long  signal;
   double  waitDMMReady = 0;
   double results[8], offset, measOffset, gain, measGain, pmuRes;
   double resolution          = 20.0        / 65535.0;

   long lsbs;
   double    resistor,
      trueResValue10M, 
      trueResValue1M,
      trueResValue500k, 
      trueResValue50k, 
      trueResValue5k, 
      trueResValue500R, 
      trueResValue200R;
  
   bool passDetect=false;
   char testName[100];
   int hdr=0,hdr2=0;

 
   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux; 
 
   cal::sense_t calSense[]={cal::CAL_PMU_DAC1_SENSE, cal::CAL_PMU_ADC1_SENSE,
			    cal::CAL_PMU_DAC2_SENSE, cal::CAL_PMU_ADC2_SENSE,
			    cal::CAL_PMU_DAC3_SENSE,cal::CAL_PMU_ADC3_SENSE,
			    cal::CAL_PMU_DAC4_SENSE, cal::CAL_PMU_ADC4_SENSE,
			    cal::CAL_OPEN};

   signal =sig()&0xFF;

   pmu = inst()->pmu();
   mux = inst()->mux();

	pmu->readCalDataFromEeprom(sig()); // just work arrount FX

   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
   ////////////////////////////////////////////   CAL_RESISTOR CALIBRATION /////////////////////////////////////////
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
    
  
   vm()->resetMeter();
   vm()->clrError();
  
   vm()->dmdFResConfig();						// auf R configuration
   vm()->setNPLC(FRes, 10);
   
   
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);
  
   inst()->connectDMM( module(),slot() , dmm::RMEAS_KELVIN);


 if( dispPassRes )
 {
   cout << "" << endl<< endl;
   cout << "****************************************************************************" << endl;
   cout << "*****************          RESISTOR CALIBRATION            *****************" << endl;
   cout << "****************************************************************************" << endl << endl;
}
  
   sprintf(testName,"CAL Resistor");
	

   inst()->connectCALRes(module(),slot(),cal::R10M);
   vm()->setResRng(10e6);
   CSCUtilImpl::DMD_wait( 10 ms );
   resistor = MWmeasDMM(waitDMMReady);
   trueResValue10M=resistor;
   displayDcData(0,testName,hdr," 10MOhm","Oh",1,10000000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());


   inst()->connectCALRes(module(),slot(),cal::R1M);
   vm()->setResRng(1e6);
   CSCUtilImpl::DMD_wait( 10 ms );
   resistor = vm()->measRes();
   resistor = MWmeasDMM(waitDMMReady);
   trueResValue1M=resistor;
   displayDcData(0,testName,hdr," 1MOhm","Oh",2,1000000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());

   inst()->connectCALRes(module(),slot(),cal::R500k);
   vm()->setResRng(600e3);
   CSCUtilImpl::DMD_wait( 10 ms );
   resistor = MWmeasDMM(waitDMMReady);
   trueResValue500k=resistor;
   displayDcData(0,testName,hdr," 500kOhm","Oh",3,500000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());
	
   inst()->connectCALRes(module(),slot(),cal::R50k);
   vm()->setResRng(60e3);
   CSCUtilImpl::DMD_wait( 10 ms );
   resistor = MWmeasDMM(waitDMMReady);
   trueResValue50k=resistor;
   displayDcData(0,testName,hdr," 50kOhm","Oh",3,50000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());
	
   inst()->connectCALRes(module(),slot(),cal::R5k);
   vm()->setResRng(6000);
   CSCUtilImpl::DMD_wait( 10 ms );
   resistor = MWmeasDMM(waitDMMReady);
   trueResValue5k=resistor;
   displayDcData(0,testName,hdr," 5kOhm","Oh",3,5000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());
	
   inst()->connectCALRes(module(),slot(),cal::R500R);
   vm()->setResRng(600);
   CSCUtilImpl::DMD_wait( 10 ms );
   resistor = MWmeasDMM(waitDMMReady);
   trueResValue500R=resistor;
   displayDcData(0,testName,hdr," 500Ohm","Oh",3,500,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());
	
   inst()->connectCALRes(module(),slot(),cal::R200R);
   vm()->setResRng(300);
   CSCUtilImpl::DMD_wait( 10 ms );
   resistor = MWmeasDMM(waitDMMReady);
   trueResValue200R=resistor;
   displayDcData(0,testName,hdr," 200Ohm","Oh",3,200,resistor,100,100,10 mOhm,1.0,0,0,0,hdr2,0,module(),slot());
	

   if( doCal)
   {

   if(  result())   // check if resisors passed
   {

    inst()->writeCALResDataToEeprom(sig(), cal::R10M ,   trueResValue10M );
    inst()->writeCALResDataToEeprom(sig(), cal::R1M ,  trueResValue1M );
    inst()->writeCALResDataToEeprom(sig(), cal::R500k ,   trueResValue500k );
    inst()->writeCALResDataToEeprom(sig(), cal::R50k ,   trueResValue50k );
    inst()->writeCALResDataToEeprom(sig(), cal::R5k ,   trueResValue5k );
    inst()->writeCALResDataToEeprom(sig(), cal::R500R ,   trueResValue500R );
    inst()->writeCALResDataToEeprom(sig(), cal::R200R ,   trueResValue200R );
    if(dispPassRes )
    {
      cout << "******************       resistor measurement PASSED !!!!   ******************" << endl;
      cout << "******************     resistor values are stored in EEPROM     **************" << endl << endl;
    }

  }
  else
  {
    cout << "******************       resistor measurement FAILED !!!!   ******************" << endl;
    cout << "************************    aborting PMU calibration ************************" << endl << endl;
   }
  }


  if( ! result())
  {
    cout << "******************       resistor measurement FAILED !!!!   ******************" << endl;
    cout << "************************    aborting PMU verification ************************" << endl << endl;
  }














	  
   inst()->connectDMM( module(),slot() , dmm::OPEN);
   inst()->connectCALRes(module(),slot(),cal::ROPEN );
	
   waitms(1);
   vm()->dmdVoltConfig();						// auf Vmeas configuration

  
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
   ////////////////////////////////////////////  END of RESISTOR CALIBRATION ////////////////////////////////////////
   ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
   ////////////////////////////////////////////  PMU CALIBRATION ////////////////////////////////////////////////////////////// 
   //////////////////////////////    FORCE VOLTAGE & MEAS VOLTAGE    /////////////////////////////////////////////
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
   
       
   if( doCal && dispPassRes)
   {
   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************          PMU  CALIBRATION                ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;
  }
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

   inst()->connectDMM( module(),slot() , dmm::VMEAS_CALP);

   mult = 100;
   pClamp=15.0 V;
   nClamp = -5.0 V;   	
	
   n=0; 
   pmu->setVForce(sig(),0 V,15 V);
   pmu->setIForce(sig(),0 mA,currRanges[n] );  		   // dummy to setup current ranges
   pmu->setForceMode(sig(),VFVM );
   pmu->setMultiple(sig(),  2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
  pmu->setVClampPositive(sig(),15 V) ;
   pmu->setVClampNegative(sig(),- 5 V) ;
   pmu->setVMeasRange(sig(),14);


   vm()->resetMeter();					            //necessary for 1st run - otherwise 'ERROR' on DMM-Display !!!
 
   pmu->linkFS(sig(),  true );   
   pmu->turnOn(sig());  

   sprintf(testName,"Cal PMU FV/MV");


   
   CH_LOOP;       	
   hdr=0;

   mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);


   ////////////////////////////////  PMU_Calibration;  VOffset  & VMeasOffset @15V      /////////////////////////////////////////////////////////

   fset = 5;
   pmu->setVForce(loopSignal,fset,15 V);
   wait (10 ms );
   setDMMVoltMode(fset , 0, 1, waitDMMReady);
   mux->connect(loopSignal , CAL_BUS , MUX_SINGLE_P);

   if( doCal )
   {

      pmu->setMeasGain(loopSignal, 0 );   				// init  register; only for actual setup
      pmu->setMeasOffset(loopSignal, 0 ); 				// but for all in cmask enabled CH's

      pmu->setForceGain(loopSignal, 0 );
      pmu->setForceOffset(loopSignal, 0 );

      pmu->setVForce(loopSignal,fset,15 V);
      wait (10 ms );


      pmu->trigger(loopSignal);
      results[mw_chIdx]= MWmeasDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization
      pmu->getMeasValueV(loopSignal,pmuRes);					// vmeas offset - internal measurement - value after initialization

      offset = fset - results[mw_chIdx];
      displayDcData(mw_chIdx,testName,hdr,"FV R=15V V=5V init","V",5,5,results[mw_chIdx],100,100,100.0 mV,0.0,0,0,0,hdr2,1,module(),slot());
      lsbs = (long)round( offset / resolution );
      pmu->setForceOffset(loopSignal , lsbs ); 		                     // write cal_offset to register

      ////////////    cal vmeas offset  ////////////
      measOffset = results[mw_chIdx]-pmuRes  ;
      displayDcData(mw_chIdx,testName,hdr,"MV R=15V V=5V init ","V",5,5,pmuRes,100,100,100.0 mV,0.0,0,0,0,hdr2,1,module(),slot());
      lsbs = (long)round( measOffset / resolution );
      pmu->setMeasOffset(loopSignal , lsbs ); 				    // write cal_vmeas_offset to register
   }
	
	
   //////////    calibrated measurement  /////////////
   pmu->setVForce(loopSignal,fset,15 V);
   wait (10 ms );
   pmu->trigger(loopSignal);
   results[mw_chIdx]= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueV(loopSignal,pmuRes);

   displayDcData(mw_chIdx,testName,hdr,"FV R=15V V=5V cal check","V",5,5,results[mw_chIdx],100,100,10.0 mV,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MV R=15V V=5V cal check","V",5,5,pmuRes,             100,100,10.0 mV,0.0,0,0,0,hdr2,1,module(),slot());

   mux->connect(loopSignal , CAL_BUS , MUX_DISCONNECT);
      

////////////////////////////////  End of PMU_Calibration;  VOffset  & VMeasOffset      ////////////////////////////////////////////////////////
           
  
         
   //////////////////////////////// PMU_Calibration; VGain &VMeasGain @ +14V       ///////////////////////////////////////////////////////
       
   fset = 14; 
   pmu->setVForce(loopSignal,fset,15 V);
   wait (10 ms );
   setDMMVoltMode(fset , 0, 1, waitDMMReady);  			
       
   mux->connect(loopSignal , CAL_BUS , MUX_SINGLE_P);

   if( doCal )
   {
      pmu->trigger(loopSignal);
     results[mw_chIdx]= MWmeasDMM(waitDMMReady);	   				  // force voltage gain - measurement via DMM - value after initialization
       pmu->getMeasValueV(loopSignal,pmuRes);			  				 // vmeas gain - internal measurement - value after initialization
      gain = fset - results[mw_chIdx]; 
      displayDcData(mw_chIdx,testName,hdr,"FV R=15V V=14V init","V",5,14,results[mw_chIdx],100,100,100.0 mV,0.0,0,0,0,hdr2,1,module(),slot());
      lsbs = (long)round( gain / resolution );
      pmu->setForceGain(loopSignal , lsbs ); 		      				      // write cal_gain to register


      //////////   cal vmeas gain  ////////////

      measGain = results[mw_chIdx]-pmuRes  ; 
      displayDcData(mw_chIdx,testName,hdr,"MV R=15V V=14V init","V",5,14,pmuRes,100,100,100.0 mV,0.0,0,0,0,hdr2,1,module(),slot());
      lsbs = (long)round( measGain / resolution );
      pmu->setMeasGain(loopSignal , lsbs ); 		    					// write cal_vmeas_gain to register

      pmu->getMeasGain(loopSignal , gainInit ); 		                    
   }
       
   //////////// calibrated measurement ///////////

   pmu->setVForce(loopSignal,fset,15 V);			// +14V
   wait (10 ms );
   pmu->trigger(loopSignal);
   results[mw_chIdx]= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueV(loopSignal,pmuRes);
   displayDcData(mw_chIdx,testName,hdr,"FV R=15V V=14V cal check","V",5,14,results[mw_chIdx],100,100,20.0 mV,0.0,0,0,1,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MV R=15V V=14V cal check","V",5,14,pmuRes,              100,100,20.0 mV,0.0,0,0,1,hdr2,1,module(),slot());


   fset = 0 V;
   pmu->setVForce(loopSignal,fset,15 V);			// +14V
   wait (10 ms );
   pmu->trigger(loopSignal);
  results[mw_chIdx]= MWmeasDMM(waitDMMReady);
    pmu->getMeasValueV(loopSignal,pmuRes);
   displayDcData(mw_chIdx,testName,hdr,"FV R=15V V=0V cal check","V",5,0,results[mw_chIdx],100,100,20.0 mV,0.0,0,0,1,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MV R=15V V=0V cal check","V",5,0,pmuRes,              100,100,20.0 mV,0.0,0,0,1,hdr2,1,module(),slot());


   fset = -4 V;
   pmu->setVForce(loopSignal,fset,15 V);			// +14V
   wait (10 ms );
   pmu->trigger(loopSignal);
   results[mw_chIdx]= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueV(loopSignal,pmuRes);
   displayDcData(mw_chIdx,testName,hdr,"FV R=15V V=-4V cal check","V",5,-4,results[mw_chIdx],100,100,20.0 mV,0.0,0,0,1,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MV R=15V V==4V cal check","V",5,-4,pmuRes,              100,100,20.0 mV,0.0,0,0,1,hdr2,1,module(),slot());


   mux->connect(loopSignal , CAL_BUS ,  MUX_DISCONNECT);
   mux->connect(loopSignal , PMU_PATH , MUX_DISCONNECT); 
       
   //////////////////////////////////   End PMU_Calibration; VGain &VMeasGain @ +14V  -  one Channel //////////////////////////////////// 

   LOOP_END;
   ////////////////////////////////////  END of LOOP Force & Meas Voltage Calibration   ////////////////////////////////////////////////

   fset = 0;
   pmu->setVForce(sig(),fset,15 V);
   wait (10 ms );

   pmu->linkFS(sig(),  true );
   pmu->turnOff(sig());  
    
   mux->connect(sig()  , GND_SENSE , MUX_INTERN);


   //////////////////////////////////////////////////////////////////////////////////////////////////////////////    
   ////////////////////////////////////   End of  PMU CALIBRATION   /////////////////////////////////////////////
   ////////////////////////////  FORCE VOLTAGE   &   MEAS VOLTAGE   /////////////////////////////////////////////
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////    


   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   
   //////////////////////////////////////         PMU CALIBRATION      ///////////////////////////////////////////////////////// 
   ////////////////////////////      FORCE CURRENT & MEAS CURRENT      ///////////////////////////////////////////
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    


   //////////////////////////  PMU_Calibration; Force_I_Offset & I_Meas_Offset @ +14V  -  one Channel  /////////////////////////
   pmu = inst()->pmu();
   mux = inst()->mux();

   mux->connect(sig()  , GND_SENSE , MUX_INTERN);
   
   mult = 100;
   pClamp=15.0 V;
   nClamp = -5.0 V;

   pmu->setVForce(sig(),0 V,15 V);
   pmu->setIForce(sig(),0 mA,1 mA );  // dummy to setup current ranges
   pmu->setMultiple(sig(),  2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
  pmu->setVClampPositive(sig(),pClamp) ;
   pmu->setVClampNegative(sig(),nClamp) ;
   pmu->linkFS(sig(),  true );   
   /* pmu->turnOn(sig());  */

  
  


   ////////////////////////////////////////////////////////////////////////////////////////////////////////////////        
   ////////////////////////////////////////////  IFIM  mode tests - Cal IF    ///////////////////////////        
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////        

   inst()->connectCALRes(module(),slot(),cal::ROPEN );
   inst()->connectCALSense(module(),slot(), cal::CAL_OPEN); 
   
   vm()->resetMeter();					            					//necessary for 1st run - otherwise 'ERROR' on DMM-Display !!!
   inst()->connectDMM( module(),slot() , dmm::VMEAS_RSENSE);

   pmu->setVForce(sig(),0 V ,15 V);
   pmu->setIForce(sig(),0.0 mA ,25 mA);
   pmu->setForceMode(sig(),IFIM); 

   hdr=0;
   sprintf(testName,"Cal PMU FI/MI");

   //////////////////////////////////////////////////////////////////////////////////////////////////////////
   CH_LOOP;
   hdr=0;



   mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
   mux->connect(loopSignal  , CAL_BUS , MUX_SINGLE_P);
   inst()->connectCALSense(module(),slot(), calSense[mw_chIdx]); 
      
   pmu->turnOn(loopSignal);  


   ////////////////////////   2uA - Range ////////////////////////
   fset=10.2;
   iRange = 2 uA;
   inst()->connectCALRes(module(),slot(),cal::R1M );
   setDMMVoltMode(fset , 0, 1, waitDMMReady);
   pmu->setForceMode(loopSignal,IFIM);
   pmu->linkFS(loopSignal,  false );   

   pmu->setIForce(loopSignal,0.0 uA ,iRange);

   if( doCal)
   {
      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
      pmu->trigger(loopSignal);
      voltage= MWmeasDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue1M;
      displayDcData(mw_chIdx,testName,hdr,"FI R=  2uA I= 0uA @1M init","uA",4,0 uA,realCurrent,100,100,0.1 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R=  2uA I= 0uA @1M init","uA",4,0 uA,pmuRes,100,100,0.1 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue1M  );

      pmu->setIForce(loopSignal,2.0 uA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
      pmu->trigger(loopSignal);
      voltage= MWmeasDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue1M;
      displayDcData(mw_chIdx,testName,hdr,"FI R=  2uA I= 2uA @1M init",      "uA",4,2 uA,realCurrent,100,100,0.1 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R=  2uA I= 2uA @1M init",      "uA",4,2 uA,pmuRes,100,100,0.1 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue1M  );
   }

   ////////////// verifie calibration

   pmu->setIForce(loopSignal,0.0 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
  voltage= MWmeasDMM(waitDMMReady);
    pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue1M;
   displayDcData(mw_chIdx,testName,hdr,"FI R=  2uA cal check  0","uA",4,0 uA,realCurrent,100,100,0.01 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R=  2uA cal check  0","uA",4,0 uA,pmuRes,100,100,0.01 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,2.0 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
   voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue1M;
   displayDcData(mw_chIdx,testName,hdr,"FI R=  2uA cal check +FS","uA",4,2 uA,realCurrent,100,100,0.012 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R=  2uA cal check +FS","uA",4,2 uA,pmuRes,100,100,0.012 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,-0.8 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
   voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue1M;
   displayDcData(mw_chIdx,testName,hdr,"FI R=  2uA cal check -FS","uA",4,-0.8 uA,realCurrent,100,100,0.0108 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R=  2uA cal check -FS","uA",4,-0.8 uA,pmuRes,100,100,0.0108 uA,0.0,0,0,0,hdr2,1,module(),slot());


   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);










   //////////////////////// 20uA - Range ////////////////////////
   iRange = 20 uA;
   inst()->connectCALRes(module(),slot(),cal::R500k);
   setDMMVoltMode(fset , 0, 1, waitDMMReady);
   pmu->linkFS(loopSignal,  false );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);


   if( doCal)
   {

      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
      pmu->trigger(loopSignal);
      voltage= MWmeasDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue500k;
      displayDcData(mw_chIdx,testName,hdr,"FI R= 20uA I= 0uA @500k init","uA",4,0 uA,realCurrent,100,100,0.5 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R= 20uA I= 0uA @500k init","uA",4,0 uA,pmuRes,100,100,0.5 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue500k  );

      pmu->setIForce(loopSignal,20.0 uA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
      pmu->trigger(loopSignal);
      voltage= MWmeasDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue500k;
      displayDcData(mw_chIdx,testName,hdr,"FI R= 20uA I=20uA @500k init","uA",4,20 uA,realCurrent,100,100,0.5 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R= 20uA I=20uA @500k init","uA",4,20 uA,pmuRes,100,100,0.5 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue500k  );
   }

   ////////////// verifie calibration


   pmu->setIForce(loopSignal,0.0 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
  voltage= MWmeasDMM(waitDMMReady);
    pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500k;
   displayDcData(mw_chIdx,testName,hdr,"FI R= 20uA cal check  0","uA",4,0 uA,realCurrent,100,100,0.10 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R= 20uA cal check  0","uA",4,0 uA,pmuRes,100,100,0.10 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,20.0 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
  voltage= MWmeasDMM(waitDMMReady);
    pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500k;
   displayDcData(mw_chIdx,testName,hdr,"FI R= 20uA cal check +FS","uA",4,20 uA,realCurrent,100,100,0.12 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R= 20uA cal check +FS","uA",4,20 uA,pmuRes,100,100,0.12 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,-8.0 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
  voltage= MWmeasDMM(waitDMMReady);
    pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500k;
   displayDcData(mw_chIdx,testName,hdr,"FI R= 20uA cal check -FS","uA",4,-8 uA,realCurrent,100,100,0.108 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R= 20uA cal check -FS","uA",4,-8 uA,pmuRes,100,100,0.108 uA,0.0,0,0,0,hdr2,1,module(),slot());


   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);




   //////////////////////// 200uA - Range ////////////////////////
   iRange = 200 uA;
   inst()->connectCALRes(module(),slot(),cal::R50k);
   setDMMVoltMode(fset , 0, 1, waitDMMReady);  			
   pmu->linkFS(loopSignal,  false );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);


   if( doCal)
   {
      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
      pmu->trigger(loopSignal);
      voltage= MWmeasDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue50k;
      displayDcData(mw_chIdx,testName,hdr,"FI R=200uA I=  0uA @50k init","uA",4,0 uA,realCurrent,100,100,5 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R=200uA I=  0uA @50k init","uA",4,0 uA,pmuRes,100,100,5 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue50k  );

      pmu->setIForce(loopSignal,200.0 uA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
      pmu->trigger(loopSignal);
      voltage= MWmeasDMM(waitDMMReady);
       pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue50k;
      displayDcData(mw_chIdx,testName,hdr,"FI R=200uA I=200uA @50k init","uA",4,200 uA,realCurrent,100,100,5 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R=200uA I=200uA @50k init","uA",4,200 uA,pmuRes,100,100,5 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue50k  );  pmu->setIForce(loopSignal,0.0 uA ,iRange);

   }

   ////////////// verifie calibration


   pmu->setIForce(loopSignal,0.0 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
   voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue50k;
   displayDcData(mw_chIdx,testName,hdr,"FI R=200uA cal check  0","uA",4,0 uA,realCurrent,100,100,1 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R=200uA cal check  0","uA",4,0 uA,pmuRes,100,100,1 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,200.0 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
  pmu->trigger(loopSignal);
   voltage= MWmeasDMM(waitDMMReady);
    pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue50k;
   displayDcData(mw_chIdx,testName,hdr,"FI R=200uA cal check +FS","uA",4,200 uA,realCurrent,100,100,1.2 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R=200uA cal check +FS","uA",4,200 uA,pmuRes,100,100,1.2 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,-80 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
   voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue50k;
   displayDcData(mw_chIdx,testName,hdr,"FI R=200uA cal check -FS","uA",4,-80 uA,realCurrent,100,100,1.08 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R=200uA cal check -FS","uA",4,-80 uA,pmuRes,100,100,1.08 uA,0.0,0,0,0,hdr2,1,module(),slot());


   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);





   //////////////////////// 2mA - Range ////////////////////////
   iRange = 2 mA;
   inst()->connectCALRes(module(),slot(),cal::R5k);
   pmu->linkFS(loopSignal,  false );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);


   if( doCal)
   {

      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
      pmu->trigger(loopSignal);
      voltage= MWmeasDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue5k;
      displayDcData(mw_chIdx,testName,hdr,"FI R=  2mA I= 0mA @5k init","mA",4,0 mA,realCurrent,100,100,50 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R=  2mA I= 0mA @5k init","mA",4,0 mA,pmuRes,100,100,50 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue5k  );

      pmu->setIForce(loopSignal,2 mA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
      pmu->trigger(loopSignal);
      voltage= MWmeasDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue5k;
      displayDcData(mw_chIdx,testName,hdr,"FI R=  2mA I= 2mA @5k init","mA",4,2 mA,realCurrent,100,100,50 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R=  2mA I= 2mA @5k init","mA",4,2 mA,pmuRes,100,100,50 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue5k  );
   }


   //////////////  verifie calibration

   pmu->setIForce(loopSignal,0.0 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
    pmu->trigger(loopSignal);
  voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue5k;
   displayDcData(mw_chIdx,testName,hdr,"FI R=  2mA cal check  0","mA",4,0 uA,realCurrent,100,100,10 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R=  2mA cal check  0","mA",4,0 uA,pmuRes,100,100,10 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,2.0 mA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
   voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue5k;
   displayDcData(mw_chIdx,testName,hdr,"FI R=  2mA cal check +FS","mA",4,2 mA,realCurrent,100,100,12 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R=  2mA cal check +FS","mA",4,2 mA,pmuRes,100,100,12 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,-800 uA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
  voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue5k;
   displayDcData(mw_chIdx,testName,hdr,"FI R=  2mA cal check -FS","mA",4,-800 uA,realCurrent,100,100,10.8 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R=  2mA cal check -FS","mA",4,-800 uA,pmuRes,100,100,10.8 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 mA ,iRange);

   //////////////////////// 25mA - Range ////////////////////////
   fset=13;
   iRange = 25 mA;
   inst()->connectCALRes(module(),slot(),cal::R500R);
   setDMMVoltMode(fset , 0, 1, waitDMMReady);
   pmu->linkFS(loopSignal,  false );


   if( doCal)
   {

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
      pmu->trigger(loopSignal);
      voltage= MWmeasDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue500R;
      displayDcData(mw_chIdx,testName,hdr,"FI R= 25mA I= 0mA @500R init","mA",4,0 mA,realCurrent,100,100,500 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R= 25mA I= 0mA @500R init","mA",4,0 mA,pmuRes,100,100,500 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue500R  );


      pmu->setIForce(loopSignal,25 mA ,iRange);
      CSCUtilImpl::DMD_wait( 10 ms );
     pmu->trigger(loopSignal);
       voltage= MWmeasDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue500R;
      displayDcData(mw_chIdx,testName,hdr,"FI R= 25mA I=25mA @500R init","mA",4,25 mA,realCurrent,100,100,500 uA,0.0,0,0,0,hdr2,1,module(),slot());
      displayDcData(mw_chIdx,testName,hdr,"MI R= 25mA I=25mA @500R init","mA",4,25 mA,pmuRes,100,100,500 uA,0.0,0,0,0,hdr2,1,module(),slot());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue500R  );

   }

   ////////////// verifie calibration


   pmu->setIForce(loopSignal,0.0 mA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
   voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);  pmu->setIForce(loopSignal,0.0 uA ,iRange);
   realCurrent= voltage / trueResValue500R;
   displayDcData(mw_chIdx,testName,hdr,"FI R= 25mA cal check  0","mA",4,0 mA,realCurrent,100,100,100 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R= 25mA cal check  0","mA",4,0 mA,pmuRes,100,100,100 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,25.0 mA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
   voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500R;
   displayDcData(mw_chIdx,testName,hdr,"FI R= 25mA cal check +FS","mA",4,25 mA,realCurrent,100,100,125 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R= 25mA cal check +FS","mA",4,25 mA,pmuRes,100,100,125 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->setIForce(loopSignal,-8 mA ,iRange);
   CSCUtilImpl::DMD_wait( 10 ms );
   pmu->trigger(loopSignal);
   voltage= MWmeasDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500R;
   displayDcData(mw_chIdx,testName,hdr,"FI R= 25mA cal check -FS","mA",4,-8 mA,realCurrent,100,100, 108 uA,0.0,0,0,0,hdr2,1,module(),slot());
   displayDcData(mw_chIdx,testName,hdr,"MI R= 25mA cal check -FS","mA",4,-8 mA,pmuRes,100,100, 108 uA,0.0,0,0,0,hdr2,1,module(),slot());

   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 mA ,iRange);

   //////////////////////// End ////////////////////////

   pmu->turnOff(loopSignal);  

   mux->connect(loopSignal  , PMU_PATH , MUX_DISCONNECT);
   mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);
                                 
   LOOP_END; 			////////////////////////////////////////////////////////////////////////////////////////////////////////// 

   pmu->turnOff(sig());

   inst()->connectCALRes(module(),slot(),cal::ROPEN );
   inst()->connectCALSense(module(),slot(), cal::CAL_OPEN); // ????
   inst()->connectDMM( module(),slot() , dmm::OPEN);

   if( doCal)
   {


      passDetect = result();		// fail = false, pass = true

      if(passDetect)							/******** write cal datas from register to eeprom *************/
      {
	 pmu->writeCalDataToEeprom(sig());
	 if( dispPassRes )
	     printf("\n\n*** P A S S !!!  =>  pmu cal datas are written to eeprom ***\n\n");
      }
      else
      {
	if( dispPassRes )
	    printf("\n\n*** F A I L !!!  =>  pmu cal datas are  n o t  written to eeprom ***\n\n");
      }

   }
   return result();




}		//end of cal pmu


/***************************************************************************************************************************
****************************************************************************************************************************
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****   
*****   ///////////////////////////////////                                               ///////////////////////////////////////////////////////   *****    
*****   ///////////////////////////////////   End of    PMU CALIBRATION  ////////////////////////////////////////////////////////   ***** 
*****   //////////////////////////////////                                               ////////////////////////////////////////////////////////   *****
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
****************************************************************************************************************************
***************************************************************************************************************************/









/***************************************************************************************************************************
****************************************************************************************************************************
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****   
*****   ///////////////////////////////////                                               ///////////////////////////////////////////////////////   *****    
*****   ///////////////////////////////////        DAC CALIBRATION          ////////////////////////////////////////////////////////   ***** 
*****   //////////////////////////////////                                               ////////////////////////////////////////////////////////   *****
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
****************************************************************************************************************************
***************************************************************************************************************************/




class calLfAwgTest : public MultiWaveTest
{
public:
   calLfAwgTest() : MultiWaveTest(2002, "Cal LF AWG") {};


   /////////////////////////////////////////////////////////////////////////////////////////////
   double adjustLfAwgBasePoffset(long loopSignal )
      {

	 long lsbs=0;
	 long loopCnt=0;
	 double resolution = 10.24 / 0x8000; // 1 << 15
	 double pmuRes=1E12;

	 while (loopCnt <= 3 && fabs( pmuRes) > (0.6*resolution))
	 {
	    inst()->awg()->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, (int)lsbs);
	    inst()->awg()->setAwgLfBaseline(loopSignal, 0 V,  0 V );

	    wait (10 ms);
	    inst()->pmu()->trigger(loopSignal);
	    inst()->pmu()->getMeasValueV(loopSignal,pmuRes);

	    lsbs += (long)round( pmuRes/resolution );
	    loopCnt++;
	 }
	 return( pmuRes );
      }

   /////////////////////////////////////////////////////////////////////////////////////////////
   double adjustLfAwgBaseNoffset(long loopSignal )
      {

	 long lsbs=0;
	 long loopCnt=0;
	 double resolution = 10.24 / 0x8000; // 1 << 15
	 double pmuRes=1E12;

	 while (loopCnt <= 3 && fabs( pmuRes) > (0.6*resolution))
	 {
	    inst()->awg()->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, (int)lsbs);
	    inst()->awg()->setAwgLfBaseline(loopSignal, 0 V,  0 V );

	    wait (10 ms);
	    inst()->pmu()->trigger(loopSignal);
	    inst()->pmu()->getMeasValueV(loopSignal,pmuRes);

	    lsbs += (long)round( pmuRes/resolution );
	    loopCnt++;
	 }
	 return( pmuRes );
      }




   /////////////////////////////////////////////////////////////////////////////////////////////
   double adjustLfAwgGain(long loopSignal, double range , CSCMultiWaveArbitraryWave  *sinAwgWave  )
      {

	 long lsbs=0;
	 long loopCnt=0;
	 double resolution;
	 double pmuRes=1E12;

	 resolution = range / 0x800000; // 1 << 23

	 while (loopCnt <= 3 && fabs( pmuRes) > (0.6*resolution))
	 {

	    inst()->awg()->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY,lsbs);
	    inst()->awg()->armAwg(loopSignal,sinAwgWave);
	    inst()->awg()->stopAwg(loopSignal);      				 // force 10V DC
	    wait (10 ms);
	    inst()->pmu()->trigger(loopSignal);
	    inst()->pmu()->getMeasValueV(loopSignal,pmuRes);

	    lsbs += (long)round( (range-pmuRes)/resolution );
	    loopCnt++;
	 }
	 return( pmuRes );
      }





   virtual bool test();
};

static calLfAwgTest calLfAwgTest;


bool calLfAwgTest::test()
{



   double    gain;
   long awgCh,acpCh;
   double amplitude;
   long  lsbs;
   string wname;
   int hdr=0,hdr2=0;
   long signal;
   char testName[100];
   bool passDetect=false;
   double results[8];

   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;
   CSCMultiWaveTypeGenerator *awg;
   CSCMultiWaveTypeDigitizer *acp;


  if( !(sig() & 0x55))
   {
      cout << "" << endl;
      cout << "*************************    no AWG channel selected   *************************************************" << endl;
      cout << "*************************    LF AWG cal/check aborted  *************************************************" << endl;
      cout << "" << endl;

     return(result());
   }


if( doCal  && 	 dispPassRes )
 {
   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "**************************              LF AWG CALIBRATION               ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;
}
//   cout << "" << endl << endl;
//   cout << "****************************************************************************" << endl;
//   cout << "*****************      LF AWG CALIBRATION - BASELINE's     *****************" << endl;
//   cout << "****************************************************************************" << endl << endl;
   

   csc::UINT32 signals = sig();
   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

   awgCh =  awgSignal | (( acpSignal & 0xAA )>>1); // add  AWG if the depending ACP is selected
   acpCh =  acpSignal | (( awgSignal & 0x55 )<<1); // add  ACP if the depending AWG is selected 
   
   signal =sig()&0xFF;
   pmu = inst()->pmu();
   mux = inst()->mux();
   awg = inst()->awg();
   acp = inst()->acp();


//////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  generate arb waves for p/n FS        /////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////

   long N=128,n;

   DspWaveform *wf_pFS, *wf_nFS;
   wf_pFS  = new DspWaveform(N, DspWaveform::wftCRect, "pFS", true);	    //create polar wf
   wf_nFS  = new DspWaveform(N, DspWaveform::wftCRect, "nFS", true);	    //create polar wf

   for( n=0;n<N;n++)
   {
      wf_pFS->setData(n, DspWaveform::wfcValue, 1.0 );
      wf_nFS->setData(n, DspWaveform::wfcValue, -1.0 );
   }

   CSCMultiWaveArbitraryWave  lf_pFS_Wave("LF_pFS");
   lf_pFS_Wave.setDspWaveform(wf_pFS);
   lf_pFS_Wave.setPath( LOW_FREQUENCY);  	 // set Path
   lf_pFS_Wave.setIncrement(1);	// 0 is 1 word
   lf_pFS_Wave.setLoop( LOOP_FOREVER);	// loop forever
   inst()->awg()->memory()->loadWaveform(awgCh,&lf_pFS_Wave);

   CSCMultiWaveArbitraryWave  lf_nFS_Wave("LF_nFS");
   lf_nFS_Wave.setDspWaveform(wf_nFS);
   lf_nFS_Wave.setPath( LOW_FREQUENCY);  	 // set Path
   lf_nFS_Wave.setIncrement(1);	// 0 is 1 word
   lf_nFS_Wave.setLoop( LOOP_FOREVER);	// loop forever
   inst()->awg()->memory()->loadWaveform(awgCh,&lf_nFS_Wave);

//   delete wf_nFS;
//   delete wf_pFS;





   // **************************************************************************************************************
   // ************************************************   Cal BASE_LINE LF    ***************************************
   // **************************************************************************************************************

   

   //------------------------------------------------------------------------------------
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   pmu->linkFS(awgCh,  true );   
   pmu->turnOff(awgCh);
   pmu->setForceMode(awgCh,IFVM );
   pmu->setMultiple(awgCh, 2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
   pmu->setVClampPositive(awgCh,15 V) ;
   pmu->setVClampNegative(awgCh,- 5 V) ;
   pmu->setVMeasRange(awgCh,11,-4);
   mux->connect(awgCh  , GND_SENSE , MUX_INTERN);
   mux->connect(awgCh  , PMU_PATH , MUX_SINGLE_P);

   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------

   setClk( awgCh ,LOW_FREQUENCY ,  16.384E6, CLOCK_1 ,true);

   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
   awg->setAwgLfFilter(awgCh, F_1P4_KHZ); // F_1P4_KHZ F_5_KHZ F_10_KHZ F_25_KHZ F_110_KHZ BYPASS
   awg->setAwgLfRange(awgCh,10 V );  							// 10 V for optimum THD,
   awg->setAwgLfBaseline(awgCh, 0 V,  0 V );

   amplitude = 0 V;
   lf_pFS_Wave.setAmplitude(amplitude);			// set Amplitude
   inst()->armAwg(awgCh,&lf_pFS_Wave);
   awg->stopAwg( awgCh );      				 // force 0V DC



//*******************************************************************************************
//************************************************  AWG_LF - Cal BASE_P  ********************
//*******************************************************************************************
   
     AWG_LOOP;

   hdr=0;
   if( doCal ) sprintf(testName,"Cal LF AWG BasP");
      else sprintf(testName,"Chk LF AWG BasP");


//*************************************************************
//*********** AWG_LF - Cal BASE_P Offset @ R=10V **
//************************************************************  


     awg->setAwgLfRange(loopSignal, 10 V );



   awg->setAwgLfFilter(loopSignal, BYPASS);     			   
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);

   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off bypass @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off bypass @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*2.0,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1.4kHz @ R=10V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 1.4kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 1.4kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*2.0,0,0,0,0,hdr2,1,module(),slot());


  
   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 5kHz @ R=10V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   5kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   5kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*2.0,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 10kHz @ R=10V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  10kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  10kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*2.0,0,0,0,0,hdr2,1,module(),slot());
   


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 25kHz @ R=10V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  25kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  25kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*2.0,0,0,0,0,hdr2,1,module(),slot());


   
   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 110kHz @ R=10V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 110kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 110kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*2.0,0,0,0,0,hdr2,1,module(),slot());




// **********************************************************************
// *************    AWG_LF -    Cal BASE_P Offset @ R=5V       *
// *********************************************************************     

   awg->setAwgLfRange(loopSignal, 5 V );
   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Offset; BYPASS @ R=5V //////////////////
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off bypass @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off bypass @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.8,0,0,0,0,hdr2,1,module(),slot());
 
     
   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1.4kHz @ R=5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 1.4kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 1.4kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.8,0,0,0,0,hdr2,1,module(),slot());
   
  
   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 5kHz @ R=5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   5kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   5kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.8,0,0,0,0,hdr2,1,module(),slot());
   
   
   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 10kHz @ R=5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  10kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  10kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.8,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 25kHz @ R=5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  25kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  25kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.8,0,0,0,0,hdr2,1,module(),slot());

   
   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 110kHz @ R=5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 110kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 110kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.8,0,0,0,0,hdr2,1,module(),slot());



 
// **********************************************************************   
// ************     AWG_LF -   Cal BASE_P Offset @ R=2.5V      
// *********************************************************************      
 
   awg->setAwgLfRange(loopSignal, 2.5 V );
   
   
   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Offset; BYPASS @ R=2.5V //////////////////
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off bypass @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off bypass @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.5,0,0,0,0,hdr2,1,module(),slot());
 
     
   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1.4kHz @ R=2..5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 1.4kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 1.4kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.5,0,0,0,0,hdr2,1,module(),slot());
   
   
  
   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 5kHz @ R=2.5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   5kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   5kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.5,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 10kHz @ R=2.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  10kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  10kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.5,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 25kHz @ R=2.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  25kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  25kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.5,0,0,0,0,hdr2,1,module(),slot());

   
   
   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 110kHz @ R=2.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 110kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 110kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV*1.5,0,0,0,0,hdr2,1,module(),slot());


 
// **********************************************************************   
// ************   AWG_LF -    Cal BASE_P Offset @ R=1.25V      
// *********************************************************************     

   awg->setAwgLfRange(loopSignal, 1.25 V );  				        
   
   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Offset; BYPASS @ R=2.5V //////////////////	
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off bypass @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off bypass @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
 
     
   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1.4kHz @ R=2..5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 1.4kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 1.4kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
  
   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 5kHz @ R=2.5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   5kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   5kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 10kHz @ R=2.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  10kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  10kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());

   
   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 25kHz @ R=2.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  25kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  25kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 110kHz @ R=2.5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 110kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 110kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());


 
// *************************************************************  
// *********      Cal BASE_P Gain @ R=10V       *********   
// ************************************************************  

   awg->setAwgLfRange(loopSignal, 10 V );
   
   awg->setAwgLfFilter(loopSignal, BYPASS);
   if( doCal )
       awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, LOW_FREQUENCY, 0);
      //awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, HIGH_FREQUENCY, 0);		    // workaround - command incorrect for writing cal-gain to address of LF/HF
   awg->setAwgLfBaseline(loopSignal, 10 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"Gain   bypass @ R10V init","V",4,10,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      gain = (10.0 - results[mw_chIdx]) / (20.0 / 0x10000/*(1 << 16)*/);
      lsbs = static_cast<long>(gain + ((gain >= 0.0) ? 0.5 : -0.5));
      awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, LOW_FREQUENCY, (int)lsbs);
      // awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, HIGH_FREQUENCY, (int)lsbs);  	 // workaround - command incorrect for writing cal-gain to address of LF/HF
      awg->setAwgLfBaseline(loopSignal, 10 V,  0 V );
      wait (10 ms);
      pmu->trigger(loopSignal);
      pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   }
   displayDcData((mw_chIdx*2), testName,hdr,"Gain   bypass @ R10V cal check","V",4,10,results[mw_chIdx],100,100,10.8 mV,0,0,0,0,hdr2,1,module(),slot());


   LOOP_END;

// ***********************************************************************************************************************
// *********************************************************** AWG_LF - End of  Cal BASE_P  **********************
// ***********************************************************************************************************************


// ***********************************************************************************************************************
// ***********************************************************  AWG_LF -  Cal BASE_N  ****************************
// ***********************************************************************************************************************
   
   inst()->mux()->connect(awgCh  , PMU_PATH , MUX_SINGLE_N);

   AWG_LOOP;
   hdr=0;
   if( doCal) sprintf(testName,"Cal LF AWG BasN");
   else sprintf(testName,"Chk LF AWG BasN");


// *************************************************************
// **************** AWG_LF - Cal BASE_N @ R=10V ****
// ************************************************************  


   awg->setAwgLfRange(loopSignal, 10 V );
     				        
   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Offset; BYPASS @ R=10V //////////////////	
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off bypass @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off bypass @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
      
      
    
   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1.4kHz @ R=10V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 1.4kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 1.4kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
  
   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 5kHz @ R=10V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   5kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   5kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 10kHz @ R=10V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  10kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  10kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );						  	////////////////// AWG_LF_Offset; 25kHz @ R=10V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  25kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  25kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());

   
   
   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 110kHz @ R=10V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 110kHz @ R10V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 110kHz @ R10V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   

// **********************************************************************   
// *************     AWG_LF -   Cal BASE_N Offset @ R=5V       * 
// *********************************************************************     

   awg->setAwgLfRange(loopSignal, 5 V ); 

   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Offset; BYPASS @ R=5V //////////////////
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off bypass @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off bypass @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());

    
   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1.4kHz @ R=5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 1.4kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 1.4kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
  
   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 5kHz @ R=5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   5kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   5kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 10kHz @ R=5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  10kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  10kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );						  	////////////////// AWG_LF_Offset; 25kHz @ R=5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  25kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  25kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());

   
   
   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 110kHz @ R=5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 110kHz @ R5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 110kHz @ R5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   

// **********************************************************************   
// ************     AWG_LF -   Cal BASE_N Offset @ R=2.5V       
// *********************************************************************      
 
   awg->setAwgLfRange(loopSignal, 2.5 V );
     				        
   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Offset; BYPASS @ R=2.5V //////////////////
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off bypass @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off bypass @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());

    
   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1.4kHz @ R=2.5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 1.4kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 1.4kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
  
   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 5kHz @ R=2.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   5kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   5kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 10kHz @ R=2.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  10kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  10kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );						  	////////////////// AWG_LF_Offset; 25kHz @ R=2.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  25kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  25kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());

   
   
   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 110kHz @ R=2.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 110kHz @ R2.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 110kHz @ R2.5V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   

// **********************************************************************   
// ************    AWG_LF -   Cal BASE_N Offset @ R=1.25V     
// *********************************************************************     
 
   awg->setAwgLfRange(loopSignal, 1.25 V ); 

   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Offset; BYPASS @ R=1.25V //////////////////	
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off bypass @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off bypass @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1.4kHz @ R=1.25V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 1.4kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 1.4kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());

   
  
   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 5kHz @ R=1.25V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   5kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   5kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 10kHz @ R=1.25V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  10kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  10kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );						  	////////////////// AWG_LF_Offset; 25kHz @ R=1.25V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  25kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  25kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());

   
   
   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     					
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 110kHz @ R=1.25V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off 110kHz @ R1.25V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off 110kHz @ R1.25V cal check","V",4,0,results[mw_chIdx],100,100,800 uV,0,0,0,0,hdr2,1,module(),slot());


// *************************************************************  
// *********      Cal BASE_N Gain @ R=10V       *********   
// ************************************************************  

   awg->setAwgLfRange(loopSignal, 10 V );
     				        
   awg->setAwgLfFilter(loopSignal, BYPASS);     				
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeGain(loopSignal, LOW_FREQUENCY, 0);		  // workaround - command incorrect for writing cal-gain to address of LF/HF
   awg->setAwgLfBaseline(loopSignal, 0 V,  10 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"Gain   bypass @ R10V init","V",4,10,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      gain = (10.0 - results[mw_chIdx]) / (20.0 / 0x10000/*(1 << 16)*/);
      lsbs = static_cast<long>(gain + ((gain >= 0.0) ? 0.5 : -0.5));
      awg->setAwgCalibrationBaseLineNegativeGain(loopSignal, LOW_FREQUENCY, (int)lsbs);   	// workaround - command incorrect for writing cal-gain to address of LF/HF
      awg->setAwgLfBaseline(loopSignal, 0 V,  10 V );
      wait (10 ms);
      pmu->trigger(loopSignal);
      pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   }
   displayDcData((mw_chIdx*2), testName,hdr,"Gain   bypass @ R10V cal check","V",4,10,results[mw_chIdx],100,100,10.8 mV,0,0,0,0,hdr2,1,module(),slot());

   LOOP_END;




   
// ***************************************************************************************************************************************************************************************************************************
// **************************************************************************************************************************************************   Cal GAIN - AWG          ******************************  
// ****************************************************************************************************************************************************************************************************************************  
   

//   cout << "" << endl << endl;
//   cout << "****************************************************************************" << endl;
//   cout << "*****************        LF AWG CALIBRATION - GAIN         *****************" << endl;
//   cout << "****************************************************************************" << endl << endl;

   
   
   
   
//------------------------------------------------------------------------------------      
//--------------------------------- LF AWG setup ----------------------------------------
//------------------------------------------------------------------------------------  



   awg->setAwgLfFilter(awgCh, BYPASS);
   awg->setAwgLfRange(awgCh,10 V );  							// 10 V for optimum THD, 
   awg->setAwgLfBaseline(awgCh, 0 V,  0 V );

   
   lf_pFS_Wave.setAmplitude(0 V);			// set Amplitude
   inst()->armAwg(awgCh,&lf_pFS_Wave);
   awg->stopAwg( awgCh );      				 // force 9V DC





   
//------------------------------------------------------------------------------------      
//--------------------------------- PMU setup ----------------------------------------
//------------------------------------------------------------------------------------  
   
   mux->connect(awgCh  , PMU_PATH , MUX_SINGLE_P);


//***********************************************************************************************************************
     //********************************************************************  AWG_LF - GAIN  ********************
	  //***********************************************************************************************************************  

	  AWG_LOOP;

   hdr=0;

   if( doCal) sprintf(testName,"Cal LF AWG Gain");
   else sprintf(testName,"Chk LF AWG Gain");

   
   
//*************************************************************
     //***********   AWG_LF - Cal Gain @ R=10V   *********** 
//************************************************************


	  awg->setAwgLfRange(loopSignal, 10 V );
   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Gain; BYPASS @ R=10V //////////////////
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   amplitude = 10 V;
   lf_pFS_Wave.setAmplitude(amplitude);			// set Amplitude
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      				 // force 10V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"bypass @ R10V init","V",4,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"bypass @ R10V cal check","V",4,10,results[mw_chIdx],100,100,10.8 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);     				////////////////// AWG_LF_Gain; 1.4kHz @ R=10V //////////////////
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      				 // force 10V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"1.4kHz @ R10V init","V",4,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"1.4kHz @ R10V cal check","V",4,10,results[mw_chIdx],100,100,10.8 mV,0,0,0,0,hdr2,1,module(),slot());
  
    
   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     				////////////////// AWG_LF_Gain; 5kHz @ R=10V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      				 // force 10V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"  5kHz @ R10V init","V",4,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"  5kHz @ R10V cal check","V",4,10,results[mw_chIdx],100,100,10.8 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     				////////////////// AWG_LF_Gain; 10kHz @ R=10V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      				 // force 10V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr," 10kHz @ R10V init","V",4,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr," 10kHz @ R10V cal check","V",4,10,results[mw_chIdx],100,100,10.8 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     				////////////////// AWG_LF_Gain; 25kHz @ R=10V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      				 // force 10V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr," 25kHz @ R10V init","V",4,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr," 25kHz @ R10V cal check","V",4,10,results[mw_chIdx],100,100,10.8 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     				////////////////// AWG_LF_Gain; 110kHz @ R=10V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      				 // force 10V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"110kHz @ R10V init","V",4,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"110kHz @ R10V cal check","V",4,10,results[mw_chIdx],100,100,10.8 mV,0,0,0,0,hdr2,1,module(),slot());


//*************************awg->setAwgCalibrationGain************************************
     //***********   AWG_LF - Cal Gain @ R=5V        ********
//************************************************************

     awg->setAwgLfRange(loopSignal, 5  );
   awg->setAwgLfFilter(loopSignal, BYPASS);     							////////////////// AWG_LF_Gain; BYPASS @ R=5V //////////////////
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   amplitude = 5.00 V;
   lf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 5.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"bypass @ R5V init","V",4,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"bypass @ R5V cal check","V",4,5.0,results[mw_chIdx],100,100,5.8 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);     				////////////////// AWG_LF_Gain; 1.4kHz @ R=5V //////////////////
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 4.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"1.4kHz @ R5V init","V",4,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"1.4kHz @ R5V cal check","V",4,5.0,results[mw_chIdx],100,100,5.8 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     				////////////////// AWG_LF_Gain; 5kHz @ R=5V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 5.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"  5kHz @ R5V init","V",4,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"  5kHz @ R5V cal check","V",4,5.0,results[mw_chIdx],100,100,5.8 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     				////////////////// AWG_LF_Gain; 10kHz @ R=5V //////////////////
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 5.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr," 10kHz @ R5V init","V",4,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr," 10kHz @ R5V cal check","V",4,5.0,results[mw_chIdx],100,100,5.8 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     				////////////////// AWG_LF_Gain; 25kHz @ R=5V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 5.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr," 25kHz @ R5V init","V",4,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr," 25kHz @ R5V cal check","V",4,5.0,results[mw_chIdx],100,100,5.8 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     				////////////////// AWG_LF_Gain; 110kHz @ R=5V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 5.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"110kHz @ R5V init","V",4,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"110kHz @ R5V cal check","V",4,5.0,results[mw_chIdx],100,100,5.8 mV,0,0,0,0,hdr2,1,module(),slot());


//*************************************************************  
     //***********   AWG_LF - Cal Gain @ R=2.5V        ******
//************************************************************  

	  awg->setAwgLfRange(loopSignal, 2.5  );
   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Gain; BYPASS @ R=2.5V //////////////////
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   amplitude = 2.50 V;
   lf_pFS_Wave.setAmplitude(amplitude);				  	    // set Amplitude
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 2.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"bypass @ R2.5V init","V",4,2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"bypass @ R2.5V cal check","V",4,2.50,results[mw_chIdx],100,100,3.3 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);     				////////////////// AWG_LF_Gain; 1.4kHz @ R=2.5V //////////////////
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 2.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"1.4kHz @ R2.5V init","V",4, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"1.4kHz @ R2.5V cal check","V",4, 2.50,results[mw_chIdx],100,100,3.3 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     				////////////////// AWG_LF_Gain; 5kHz @ R=2.5V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 2.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"  5kHz @ R2.5V init","V",4, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"  5kHz @ R2.5V cal check","V",4, 2.50,results[mw_chIdx],100,100,3.3 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     				////////////////// AWG_LF_Gain; 10kHz @ R=2.5V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 2.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr," 10kHz @ R2.5V init","V",4, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr," 10kHz @ R2.5V cal check","V",4, 2.50,results[mw_chIdx],100,100,3.3 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     				////////////////// AWG_LF_Gain; 25kHz @ R=2.5V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 2.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr," 25kHz @ R2.5V init","V",4, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr," 25kHz @ R2.5V cal check","V",4, 2.50,results[mw_chIdx],100,100,3.3 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     				////////////////// AWG_LF_Gain; 110kHz @ R=2.5V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 2.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"110kHz @ R2.5V init","V",4, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"110kHz @ R2.5V cal check","V",4, 2.50,results[mw_chIdx],100,100,3.3 mV,0,0,0,0,hdr2,1,module(),slot());




//*************************************************************  
     //***********   AWG_LF - Cal Gain @ R=1.25V        *****
//************************************************************

	  awg->setAwgLfRange(loopSignal, 1.25  );
   awg->setAwgLfFilter(loopSignal, BYPASS);     				////////////////// AWG_LF_Gain; BYPASS @ R=1.25V //////////////////
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   amplitude = 1.250 V;
   lf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 1.25V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"bypass @ R1.25V init","V",4,1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"bypass @ R1.25V cal check","V",4, 1.25,results[mw_chIdx],100,100,2.05 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);     				////////////////// AWG_LF_Gain; 1.4kHz @ R=1.25V //////////////////
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 1.25V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"1.4kHz @ R1.25V init","V",4, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"1.4kHz @ R1.25V cal check","V",4, 1.25,results[mw_chIdx],100,100,2.05 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     				////////////////// AWG_LF_Gain; 5kHz @ R=1.25V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 1.25V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"  5kHz @ R1.25V init","V",4, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"  5kHz @ R1.25V cal check","V",4, 1.25,results[mw_chIdx],100,100,2.05 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     				////////////////// AWG_LF_Gain; 10kHz @ R=1.25V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 1.25V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr," 10kHz @ R1.25V init","V",4, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr," 10kHz @ R1.25V cal check","V",4, 1.25,results[mw_chIdx],100,100,2.05 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     				////////////////// AWG_LF_Gain; 25kHz @ R=1.25V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 1.25V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr," 25kHz @ R1.25V init","V",4, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr," 25kHz @ R1.25V cal check","V",4, 1.25,results[mw_chIdx],100,100,2.05 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     				////////////////// AWG_LF_Gain; 110kHz @ R=1.25V //////////////////	
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&lf_pFS_Wave);
   awg->stopAwg(loopSignal);      							// force 1.25V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"110kHz @ R1.25V init","V",4, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"110kHz @ R1.25V cal check","V",4, 1.25,results[mw_chIdx],100,100,2.05 mV,0,0,0,0,hdr2,1,module(),slot());


//*************************************************************  
     //*********** End of  AWG_LF - Cal Gain @ R=1.25V  ***
//************************************************************  
 
	  LOOP_END;


   lf_pFS_Wave.setAmplitude(0 V);			// set Amplitude
   inst()->armAwg(awgCh,&lf_pFS_Wave);
   awg->stopAwg( awgCh );      				 // force 9V DC


//------------------------------------------------------------------------------------      
//----------------------------------  LF AWG reset ------------------------------------------
//------------------------------------------------------------------------------------         
   
   mux->connect(awgCh  , PMU_PATH , MUX_DISCONNECT);
   mux->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   setClk( awgCh ,LOW_FREQUENCY ,  16.384E6, CLOCK_1 ,false);




//***********************************************************************************************************************
     //************************************************************  End of  AWG_HF - GAIN    **************************
	  //***********************************************************************************************************************


	  passDetect = result();		// fail = false, pass = true
   if( doCal)
   {

   if(passDetect)
   {
      awg->writeAwgCalDataToEeprom(sig());
      if( dispPassRes )
      printf("\n\n*** P A S S !!!  =>  LF AWG cal datas are written to eeprom ***\n\n");
   }
   else
   {
      printf("\n\n*** F A I L !!!  =>  LF AWG cal datas are  n o t  written to eeprom ***\n\n");
   }

}
   return result();


}		//end of cal  DAC











////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////        cal HF AWG            ///////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////










class calHfAwgTest : public MultiWaveTest
{
public:
   calHfAwgTest() : MultiWaveTest(2003, "Cal HF AWG") {};



   /////////////////////////////////////////////////////////////////////////////////////////////
   double adjustHfAwgBasePoffset(long loopSignal )
      {

	 long lsbs=0;
	 long loopCnt=0;
	 double resolution = 5.0 / 0x8000; // 1 << 15
	 double pmuRes=1E12;

	 while (loopCnt <= 3 && fabs( pmuRes) > (0.6*resolution))
	 {
	    inst()->awg()->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, (int)lsbs);
	    inst()->awg()->setAwgHfBaseline(loopSignal, 0 V,  0 V );

	    wait (10 ms);
	    inst()->pmu()->trigger(loopSignal);
	    inst()->pmu()->getMeasValueV(loopSignal,pmuRes);

	    lsbs += (long)round( pmuRes/resolution );
	    loopCnt++;
	 }
	 return( pmuRes );
      }

   /////////////////////////////////////////////////////////////////////////////////////////////
   double adjustHfAwgBaseNoffset(long loopSignal )
      {

	 long lsbs=0;
	 long loopCnt=0;
	 double resolution = 5.0 / 0x8000; // 1 << 15
	 double pmuRes=1E12;

	 while (loopCnt <= 3 && fabs( pmuRes) >(0.6*resolution))
	 {
	    inst()->awg()->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, (int)lsbs);
	    inst()->awg()->setAwgHfBaseline(loopSignal, 0 V,  0 V );

	    wait (10 ms);
	    inst()->pmu()->trigger(loopSignal);
	    inst()->pmu()->getMeasValueV(loopSignal,pmuRes);

	    lsbs += (long)round( pmuRes/resolution );
	    loopCnt++;
	 }
	 return( pmuRes );
      }



   /////////////////////////////////////////////////////////////////////////////////////////////
   double adjustLfAwgGain(long loopSignal, double range , CSCMultiWaveArbitraryWave  *sinAwgWave  )
      {

	 long lsbs=0;
	 long loopCnt=0;
	 double resolution;
	 double pmuRes=1E12;

	 resolution = range / 0x800000; // 1 << 23

	 while (loopCnt <= 3 && fabs( pmuRes) > (0.6*resolution))
	 {

	    inst()->awg()->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY,lsbs);
	    inst()->awg()->armAwg(loopSignal,sinAwgWave);
	    inst()->awg()->stopAwg(loopSignal);      				 // force 10V DC
	    wait (10 ms);
	    inst()->pmu()->trigger(loopSignal);
	    inst()->pmu()->getMeasValueV(loopSignal,pmuRes);

	    lsbs += (long)round( (range-pmuRes)/resolution );
	    loopCnt++;
	 }
	 return( pmuRes );
      }


   /////////////////////////////////////////////////////////////////////////////////////////////
   double adjustHfAwgGain(long loopSignal, double range , CSCMultiWaveArbitraryWave  *sinAwgWave  )
      {

	 long lsbs=0;
	 long loopCnt=0;
	 double resolution;
	 double pmuRes=1E12;

	 resolution = range / 0x8000; // 1 << 15

	 while (loopCnt <= 2 && fabs( range-pmuRes) > resolution)
	 {

	    inst()->awg()->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY,lsbs);
	    inst()->awg()->armAwg(loopSignal,sinAwgWave);
	    inst()->awg()->stopAwg(loopSignal);      				 // force 10V DC
	    wait (10 ms);
	    inst()->pmu()->trigger(loopSignal);
	    inst()->pmu()->getMeasValueV(loopSignal,pmuRes);

	    lsbs += (long)round( (range-pmuRes)/resolution );
	    loopCnt++;
	 }
	 return( pmuRes );
      }



   virtual bool test();
};

static calHfAwgTest calHfAwgTest;


bool calHfAwgTest::test()
{
	

   
   double   gain;
   long awgCh,acpCh;
   double amplitude;
   long  lsbs;
   string wname;
   int hdr=0,hdr2=0;
   long signal;
   char testName[100];
   double resolutionBaseHf = 8.96 / 0x10000; // 1 << 16
   bool passDetect=false;
   double results[8];

   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;
   CSCMultiWaveTypeGenerator *awg;
   CSCMultiWaveTypeDigitizer *acp;


  if( !(sig() & 0x55))
   {
      cout << "" << endl;
      cout << "*************************    no AWG channel selected   *************************************************" << endl;
      cout << "*************************    HF AWG cal/check aborted  *************************************************" << endl;
      cout << "" << endl;

     return(result());
   }






if( doCal && dispPassRes)
{
   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "**************************              HF AWG CALIBRATION               ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;
}

   
   csc::UINT32 signals = sig();
   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

   awgCh =  awgSignal | (( acpSignal & 0xAA )>>1); // add  AWG if the depending ACP is selected
   acpCh =  acpSignal | (( awgSignal & 0x55 )<<1); // add  ACP if the depending AWG is selected 
   
   signal =sig()&0xFF;
   pmu = inst()->pmu();
   mux = inst()->mux();
   awg = inst()->awg();
   acp = inst()->acp();


//////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  generate arb waves for p/n FS        /////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////

   long N=128,n;

   DspWaveform *wf_pFS, *wf_nFS;
   wf_pFS  = new DspWaveform(N, DspWaveform::wftCRect, "pFS", true);	    //create polar wf
   wf_nFS  = new DspWaveform(N, DspWaveform::wftCRect, "nFS", true);	    //create polar wf

   for( n=0;n<N;n++)
   {
      wf_pFS->setData(n, DspWaveform::wfcValue, 1.0 );
      wf_nFS->setData(n, DspWaveform::wfcValue, -1.0 );
   }

   CSCMultiWaveArbitraryWave  hf_pFS_Wave("HF_pFS");
   hf_pFS_Wave.setDspWaveform(wf_pFS);
   hf_pFS_Wave.setPath( HIGH_FREQUENCY);  	 // set Path
   hf_pFS_Wave.setIncrement(1);	// 0 is 1 word
   hf_pFS_Wave.setLoop( LOOP_FOREVER);	// loop forever
   inst()->awg()->memory()->loadWaveform(awgCh,&hf_pFS_Wave);

   CSCMultiWaveArbitraryWave  hf_nFS_Wave("HF_nFS");
   hf_nFS_Wave.setDspWaveform(wf_nFS);
   hf_nFS_Wave.setPath( HIGH_FREQUENCY);  	 // set Path
   hf_nFS_Wave.setIncrement(1);	// 0 is 1 word
   hf_nFS_Wave.setLoop( LOOP_FOREVER);	// loop forever
   inst()->awg()->memory()->loadWaveform(awgCh,&hf_nFS_Wave);


//   delete wf_nFS;
//   delete wf_pFS;





   // **************************************************************************************************************
   // ************************************************   Cal BASE_LINE LF    ***************************************
   // **************************************************************************************************************

   

   //------------------------------------------------------------------------------------
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   pmu->linkFS(awgCh,  true );   
   pmu->turnOff(awgCh);
   pmu->setForceMode(awgCh,IFVM );
   pmu->setMultiple(awgCh, 2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
   pmu->setVClampPositive(awgCh,15 V) ;
   pmu->setVClampNegative(awgCh,- 5 V) ;
   pmu->setVMeasRange(awgCh,11,-4);
   mux->connect(awgCh  , GND_SENSE , MUX_INTERN);
   mux->connect(awgCh  , PMU_PATH , MUX_SINGLE_P);



   //------------------------------------------------------------------------------------
   //--------------------------------- HF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   setClk( awgCh ,HIGH_FREQUENCY ,  200E6, CLOCK_1 ,true);

   awg->setAwgHfFilter(awgCh, F_1P2_MHZ); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ
   awg->setAwgHfRange(awgCh,3 V );  // 3 V for optimum THD,
   inst()->awg()->setAwgHfBaseline(awgCh, 0 V,  0 V );

   amplitude = 0 V;
   hf_pFS_Wave.setAmplitude(amplitude);				// set Amplitude
   inst()->armAwg(awgCh,&hf_pFS_Wave);
   awg->stopAwg( awgCh );      // force 0V DC


   mux->connect(awgCh  , PMU_PATH , MUX_SINGLE_P);
   mux->connect(awgCh  , SIGNAL_PATH_HF , MUX_DIFFERENTIAL);
   wait (10 ms );




//***********************************************************************************************************************
//********************************************************   AWG_HF - Cal BASE_P  **********************************  
//***********************************************************************************************************************  
   
     AWG_LOOP;

   hdr=0;
   if( doCal ) sprintf(testName,"Cal HF AWG BasP");
   else sprintf(testName,"Chk HF AWG BasP");


//*************************************************************
//*********** Cal BASE_P Offset @ R=4V ***************   
//************************************************************


   awg->setAwgHfRange(loopSignal, 3.4);
   awg->setAwgHfFilter(loopSignal, BYPASS);     									////////////////// AWG_HF_Offset; BYPASS @ R=4V //////////////////	
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      				// force 0V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  bypass @ R4V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  bypass @ R4V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
      
      
    
   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=4V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  1.2MHz @ R4V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  1.2MHz @ R4V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
  
   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 12MHz @ R=4V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   12MHz @ R4V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   12MHz @ R4V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgHfFilter(loopSignal, F_50_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 100MHz @ R=4V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  50MHz @ R4V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  50MHz @ R4V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());


// ***********************************************************************************
// *************    AWG_HF -    Cal Offset @ R=2V       **************
// **********************************************************************************       
 
   awg->setAwgHfRange(loopSignal, 2.0 V );
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Offset; BYPASS @ R=2V //////////////////	
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  bypass @ R2V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  bypass @ R2V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=2V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  1.2MHz @ R2V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  1.2MHz @ R2V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   

  
   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 12MHz @ R=2V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   12MHz @ R2V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   12MHz @ R2V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgHfFilter(loopSignal, F_50_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 100MHz @ R=2V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  50MHz @ R2V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  50MHz @ R2V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
     

 
// ***********************************************************************************     
// ************    AWG_HF -    Cal BASE_P Offset @ R=1.0V       *************
// **********************************************************************************        
 
   awg->setAwgHfRange(loopSignal,  1.0 V );
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Offset; BYPASS @ R=1.0V //////////////////	
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  bypass @ R1V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  bypass @ R1V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
      
       
    
   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=1.0V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  1.2MHz @ R1V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  1.2MHz @ R1V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
  
   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 12MHz @ R=1.0V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   12MHz @ R1V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   12MHz @ R1V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgHfFilter(loopSignal, F_50_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 100MHz @ R=1.0V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  50MHz @ R1V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  50MHz @ R1V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   

// ***********************************************************************************     
// ************   AWG_HF -    Cal BASE_P Offset @ R=0.50V      *************
// **********************************************************************************       
 
   awg->setAwgHfRange(loopSignal, 0.5 V);						        
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Offset; BYPASS @ R=0.50V //////////////////
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  bypass @ R0.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  bypass @ R0.5V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
      
       
    
   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=0.50V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  1.2MHz @ R0.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  1.2MHz @ R0.5V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
  
   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 12MHz @ R=0.50V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   12MHz @ R0.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   12MHz @ R0.5V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());

   
   
   awg->setAwgHfFilter(loopSignal, F_50_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 100MHz @ R=0.50V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  50MHz @ R0.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  50MHz @ R0.50V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   

// *********************************************************************   
// ***********        Cal BASE_P Gain @ R=4.0V        ************
// *********************************************************************     


   awg->setAwgHfRange(loopSignal, 3.4);
   awg->setAwgHfFilter(loopSignal, BYPASS);     									////////////////// AWG_HF_Gain; BYPASS @ R=4V //////////////////	
   if( doCal) awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, HIGH_FREQUENCY, 0);		  // workaround - command incorrect for writing cal-gain to address of LF/HF

   awg->setAwgHfBaseline(loopSignal, 3 V,  0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal )
   {
      displayDcData((mw_chIdx*2),testName,hdr,"Gain    bypass @ R4V init","V",4,3.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      gain = results[mw_chIdx] - 3.0;
      gain = gain * 4.48 / 3;
      gain = gain / resolutionBaseHf; 							      
      gain = gain * (-1);
      if(gain >= 0)    {	lsbs= (long)(gain+0.5);     }				   			
      else	 	      {  lsbs= (long)(gain-0.5);  	}   
      awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, HIGH_FREQUENCY, (int)lsbs); 	// workaround - command incorrect for writing cal-gain to address of LF/HF
      awg->setAwgHfBaseline(loopSignal, 3 V,  0 V );
      wait (10 ms);
      pmu->trigger(loopSignal);
      pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   }
   displayDcData((mw_chIdx*2), testName,hdr,"Gain    bypass @ R4V cal check","V",4,3.0,results[mw_chIdx],100,100, 6 mV,0,0,0,0,hdr2,1,module(),slot());
      

 
   LOOP_END;   




// ***********************************************************************************************************************
// ***********************************************************   AWG_HF - Cal BASE_N  ****************************
// ***********************************************************************************************************************  
   inst()->mux()->connect(awgCh  , PMU_PATH , MUX_SINGLE_N);

   AWG_LOOP;
	       hdr=0;
   if( doCal ) sprintf(testName,"Cal HF AWG BasN");
   else sprintf(testName,"Chk HF AWG BasN");

   

// **************************************************************************    
// **************** AWG_HF - Cal BASE_N @ R=4V *****************   
// *************************************************************************


   awg->setAwgHfRange(loopSignal, 3.4);
   awg->setAwgHfFilter(loopSignal, BYPASS);     									////////////////// AWG_HF_Offset; BYPASS @ R=4V //////////////////
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  bypass @ R4V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  bypass @ R4V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=4V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  1.2MHz @ R4V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  1.2MHz @ R4V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
  
  
   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 12MHz @ R=4V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   12MHz @ R4V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   12MHz @ R4V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgHfFilter(loopSignal, F_50_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 100MHz @ R=4V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  50MHz @ R4V init","V",4,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  50MHz @ R4V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());


// ***********************************************************************************   
// *************    AWG_HF -    Cal BASE_N Offset @ R=2V       **************
// **********************************************************************************     
 
   awg->setAwgHfRange(loopSignal, 2.0 V );						        
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Offset; BYPASS @ R=2V //////////////////	
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  bypass @ R2V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  bypass @ R2V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
      
      
    
   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=2V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  1.2MHz @ R2V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  1.2MHz @ R2V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
  
   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 12MHz @ R=2V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   12MHz @ R2V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   12MHz @ R2V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgHfFilter(loopSignal, F_50_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 100MHz @ R=2V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  50MHz @ R2V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  50MHz @ R2V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   

 
// ***********************************************************************************  
// ************   AWG_HF -     Cal BASE_N Offset @ R=1V       *************
// **********************************************************************************      
 
   awg->setAwgHfRange(loopSignal, 1.0 V );
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Offset; BYPASS @ R=1V //////////////////	
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  bypass @ R1V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  bypass @ R1V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());

      
    
   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=1V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  1.2MHz @ R1V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  1.2MHz @ R1V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 12MHz @ R=1V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   12MHz @ R1V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   12MHz @ R1V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
   
   awg->setAwgHfFilter(loopSignal, F_50_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 100MHz @ R=1V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  50MHz @ R1V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  50MHz @ R1V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());


// ***********************************************************************************   
// ************   AWG_HF -    Cal BASE_N Offset @ R=0.5V      *************
// **********************************************************************************     
 
   awg->setAwgHfRange(loopSignal,  0.5 V );					        
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Offset; BYPASS @ R=0.5V //////////////////
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  bypass @ R0.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  bypass @ R0.5V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
      
      
    
   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=0.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  1.2MHz @ R0.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  1.2MHz @ R0.5V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   
   
  
   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     					
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter	
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 12MHz @ R=0.5V //////////////////				  
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off   12MHz @ R0.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off   12MHz @ R0.5V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());


   
   awg->setAwgHfFilter(loopSignal, F_50_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 100MHz @ R=0.5V //////////////////
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"off  50MHz @ R0.5V init","V",4,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"off  50MHz @ R0.5V cal check","V",4,0,results[mw_chIdx],100,100,3 mV,0,0,0,0,hdr2,1,module(),slot());
   

 
// *********************************************************************   
// ***********        Cal BASE_N Gain @ R=4.0V        ************
// *********************************************************************     

   awg->setAwgHfRange(loopSignal, 3.4);
   awg->setAwgHfFilter(loopSignal, BYPASS);     									////////////////// AWG_HF_Gain; BYPASS @ R=4V //////////////////	
   if( doCal) awg->setAwgCalibrationBaseLineNegativeGain(loopSignal, HIGH_FREQUENCY, 0);

   awg->setAwgHfBaseline(loopSignal, 0 V, 3 V );
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"Gain    bypass @ R4V init","V",4,3.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      gain = results[mw_chIdx] - 3.0;
      gain = gain * 4.48 / 3;
      gain = gain / resolutionBaseHf; 							      
      gain = gain * (-1);
      if(gain >= 0)    {	lsbs= (long)(gain+0.5);     }				   			
      else	 	      {  lsbs= (long)(gain-0.5);  	}   
      awg->setAwgCalibrationBaseLineNegativeGain(loopSignal, HIGH_FREQUENCY, (int)lsbs);
      awg->setAwgHfBaseline(loopSignal, 0 V,  3 V );
      wait (10 ms);
      pmu->trigger(loopSignal);
      pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   }
   displayDcData((mw_chIdx*2), testName,hdr,"Gain    bypass @ R4V cal check","V",4,3.0,results[mw_chIdx],100,100, 6 mV,0,0,0,0,hdr2,1,module(),slot());
      



   LOOP_END;



   
   

   
   
//***********************************************************************************************************************
//************************************************************   AWG_HF - GAIN    **********************************
//***********************************************************************************************************************  
   
     //------------------------------------------------------------------------------------      
     //--------------------------------- HF AWG setup ----------------------------------------
     //------------------------------------------------------------------------------------  

     awg->setAwgHfFilter(awgCh, F_1P2_MHZ);
   awg->setAwgHfRange(awgCh,3 V );  									// 3 V for optimum THD,
   awg->setAwgHfBaseline(awgCh, 0 V,  0 V );

   amplitude = 0.00 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   inst()->armAwg(awgCh,&hf_pFS_Wave);
   awg->stopAwg( awgCh );      							// force 0V DC


   
   mux->connect(awgCh  , PMU_PATH , MUX_SINGLE_P);

   wait (10 ms );
   
   
   


   AWG_LOOP;
   hdr=0;
   if( doCal ) sprintf(testName,"Cal HF AWG GAIN");
   else sprintf(testName,"Chk HF AWG GAIN");

   

//*************************************************************  
//*********** AWG_HF - Cal Gain @ R=4V **
//************************************************************

   awg->setAwgHfRange(loopSignal, 3.4);
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Gain; BYPASS @ R=4V //////////////////	
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range

   amplitude = 3.00 V;
   hf_pFS_Wave.setAmplitude(amplitude);			// set Amplitude
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg(loopSignal);      				
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"bypass @ R4V init","V",4, 3.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 3 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"bypass @ R4V cal check","V",4, 3.00,results[mw_chIdx],100,100,25 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     				////////////////// AWG_HF_Gain; 1.2MHz @ R=4V //////////////////	
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					      // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg(loopSignal);      				
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"1.2MHz @ R4V init","V",4, 3.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 3 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"1.2MHz @ R4V cal check","V",4, 3.00,results[mw_chIdx],100,100,25 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     				////////////////// AWG_HF_Gain; 12MHz @ R=4V //////////////////
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					      // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg(loopSignal);
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr," 12MHz @ R4V init","V",4, 3.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 3 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr," 12MHz @ R4V cal check","V",4, 3.00,results[mw_chIdx],100,100,25 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_50_MHZ);     				////////////////// AWG_HF_Gain; 50MHz @ R=4V //////////////////
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					      // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg(loopSignal);      				
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"50MHz @ R4V init","V",4, 3.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 3 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"50MHz @ R4V cal check","V",4, 3.00,results[mw_chIdx],100,100,25 mV,0,0,0,0,hdr2,1,module(),slot());


//*************************************************************  
//*********** AWG_HF - Cal Gain @ R=2V  ************** 
//************************************************************

     awg->setAwgHfRange(loopSignal, 2.0 );  				        
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Gain; BYPASS @ R=2V //////////////////
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range

   amplitude = 2.0 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 2.00V DC

   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"bypass @ R2V init","V",4, 2.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 2 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"bypass @ R2V cal check","V",4, 2.00,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     				////////////////// AWG_HF_Gain; 1.2MHz @ R=2V //////////////////	
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 2.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"1.2MHz @ R2V init","V",4, 2.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 2 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"1.2MHz @ R2V cal check","V",4, 2.00,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     				////////////////// AWG_HF_Gain; 12MHz @ R=2V //////////////////	
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 2.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"12MHz  @ R2V init","V",4, 2.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 2 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"12MHz  @ R2V cal check","V",4, 2.00,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_50_MHZ);     				////////////////// AWG_HF_Gain; 50MHz @ R=2V //////////////////
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 2.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"50MHz @ R2V init","V",4, 2.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 2 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"50MHz @ R2V cal check","V",4, 2.00,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,1,module(),slot());




//*************************************************************  
//*********** AWG_HF - Cal Gain @ R=1.0V  ************** 
//************************************************************  #if false

     awg->setAwgHfRange(loopSignal, 1.0 V );
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Gain; BYPASS @ R=1.0V //////////////////
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range

   amplitude = 1.0 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 1.00V DC

   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"bypass @ R1V init","V",4, 1.00,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 1 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"bypass @ R1V cal check","V",4, 1.00,results[mw_chIdx],100,100,8 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     				////////////////// AWG_HF_Gain; 1.2MHz @ R=1.0V //////////////////	
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 1.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"1.2MHz @ R1V init","V",4, 1.00,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 1 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"1.2MHz @ R1V cal check","V",4, 1.00,results[mw_chIdx],100,100,8 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     				////////////////// AWG_HF_Gain; 12MHz @ R=1.0V //////////////////	
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 1.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"12MHz  @ R1V init","V",4, 1.00,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 1 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"12MHz  @ R1V cal check","V",4, 1.00,results[mw_chIdx],100,100,8 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_50_MHZ);     				////////////////// AWG_HF_Gain; 50MHz @ R=1.0V //////////////////
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					      // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 1.00V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"50MHz @ R1V init","V",4, 1.00,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 1 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"50MHz @ R1V cal check","V",4, 1.00,results[mw_chIdx],100,100,8 mV,0,0,0,0,hdr2,1,module(),slot());



//*************************************************************  
//*********** AWG_HF - Cal Gain @ R=0.5V  **********
//************************************************************ 

     awg->setAwgHfRange(loopSignal, 0.5 V );
   awg->setAwgHfFilter(loopSignal, BYPASS);     				////////////////// AWG_HF_Gain; BYPASS @ R=0.50V //////////////////	
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range

   amplitude = 0.5 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 0.50V DC

   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"bypass @ R0.50V init","V",4, 0.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 0.5 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"bypass @ R0.50V cal check","V",4, 0.50,results[mw_chIdx],100,100,7 mV,0,0,0,0,hdr2,1,module(),slot());


   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     				////////////////// AWG_HF_Gain; 1.2MHz @ R=0.50V //////////////////
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 0.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"1.2MHz @ R0.50V init","V",4, 0.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 0.5 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"1.2MHz @ R0.50V cal check","V",4, 0.50,results[mw_chIdx],100,100,7 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     				////////////////// AWG_HF_Gain; 12MHz @ R=0.50V //////////////////	
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 0.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"12MHz  @ R0.50V init","V",4, 0.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 0.5 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"12MHz  @ R0.50V cal check","V",4, 0.50,results[mw_chIdx],100,100,7 mV,0,0,0,0,hdr2,1,module(),slot());



   awg->setAwgHfFilter(loopSignal, F_50_MHZ);     				////////////////// AWG_HF_Gain; 50MHz @ R=0.50V //////////////////
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   inst()->armAwg(loopSignal,&hf_pFS_Wave);
   awg->stopAwg( loopSignal );      							// force 0.50V DC
   wait (10 ms);
   pmu->trigger(loopSignal);
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);					 
   if( doCal)
   {
      displayDcData((mw_chIdx*2),testName,hdr,"50MHz @ R0.50V init","V",4, 0.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,hdr2,1,module(),slot());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 0.5 V ,&hf_pFS_Wave );
   }
   displayDcData((mw_chIdx*2), testName,hdr,"50MHz @ R0.50V cal check","V",4, 0.50,results[mw_chIdx],100,100,7 mV,0,0,0,0,hdr2,1,module(),slot());


   LOOP_END;if( doCal)


	       amplitude = 0.00 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   inst()->armAwg(awgCh,&hf_pFS_Wave);
   awg->stopAwg( awgCh );      							// force 0V DC


   mux->connect(awgCh  , PMU_PATH , MUX_DISCONNECT);
   mux->connect(awgCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);
   setClk( awgCh ,HIGH_FREQUENCY ,  200E6, CLOCK_1 ,false);



//***********************************************************************************************************************
//************************************************************  End of  AWG_HF - GAIN    **************************
//***********************************************************************************************************************  
 
     if( doCal)
  {
     passDetect = result();		// fail = false, pass = true

     if(passDetect)							
     {
	awg->writeAwgCalDataToEeprom(sig());
	if( dispPassRes )
	   printf("\n\n*** P A S S !!!  =>  HF AWG cal datas are written to eeprom ***\n\n");
     }
     else
     {
	printf("\n\n*** F A I L !!!  =>  HF AWG cal datas are  n o t  written to eeprom ***\n\n");
     }

  }
   return result();


}		//end of cal  DAC


/***************************************************************************************************************************
****************************************************************************************************************************
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****   
*****   //////////////////////////////                                                         //////////////////////////////////////////////////   *****    
*****   //////////////////////////////         End of DAC CALIBRATION         //////////////////////////////////////////////////   ***** 
*****   /////////////////////////////                                                         ///////////////////////////////////////////////////   *****
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
****************************************************************************************************************************
***************************************************************************************************************************/







/***************************************************************************************************************************
****************************************************************************************************************************
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****   
*****   //////////////////////////////                                                         //////////////////////////////////////////////////   *****    
*****   //////////////////////////////              ADC CALIBRATION              //////////////////////////////////////////////////   ***** 
*****   /////////////////////////////                                                         ///////////////////////////////////////////////////   *****
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
****************************************************************************************************************************
***************************************************************************************************************************/




class calLfAdcTest : public MultiWaveTest
{
public:
   calLfAdcTest() : MultiWaveTest(2004, "Cal LF ADC ") {};
   
   
   CSCRunStatus  wait4Digitizer( long signals )
      {
	 CSCRunStatus status;
	 long loopCnt=0; 

	 inst()->getAcpStatus(signals ,status);
	 while ( status != READY  && loopCnt<2000 )
	 {
	    CSCUtilImpl::DMD_wait ( 1 ms );  
	    loopCnt++;
	    inst()->getAcpStatus(signals ,status);
         
	 }
	 return status;
      }


   double sampleLF_DC( long loopSignal , CSCMultiWaveArbitraryWave  *acpWave  )
      {
	 DspWaveform *acpDspWave;
	 double  mean;

	 CSCUtilImpl::DMD_wait ( 10 ms );   							//  wait for HW settling

	 inst()->armAcp(loopSignal,acpWave);
	 CSCUtilImpl::DMD_wait ( 1 ms );   				//  wait for ADC settling
	 inst()->startAcp(loopSignal);
	 CSCUtilImpl::DMD_wait ( 10 ms );
	 wait4Digitizer(loopSignal);
	 inst()->stopAcp(loopSignal);

	 inst()->memory()->getWaveform(loopSignal,acpWave);
	 acpDspWave = acpWave->getDspWaveform();
	 acpDspWave->meanStdMeas( DspWaveform::wfcValue, &mean, NULL, NULL,	NULL    ) ;
	 return( mean);


      }


   double adjustLFADCoffset( long loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target )
      {
	 long lsbs=0;
	 long n=0;
	 double resolution = range / 0x800000; // 1 << 23
	 double dc=1E12;;

	 dc= sampleLF_DC( loopSignal , acpWave  );

	 while( n< 4 && fabs(dc-target ) > ( 100 uV ))
	 {
            lsbs += (long)round( ( target-dc) /resolution );
	    inst()->acp()->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, lsbs);
	    dc= sampleLF_DC( loopSignal , acpWave  );
	    n++;

	 }
	 return( dc );
      }


   double adjustLFADCgain( long loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target )
      {
	 long lsbs=0;
	 long n=0;
	 double resolution = range / 0x800000; // 1 << 23
	 double scale=range/target;
	 double dc=10E12;

	    
         dc= sampleLF_DC( loopSignal , acpWave  );

	 while ( n<4 && fabs( target-dc) > ( 0.0001 * target))
	 {
            lsbs += (long)round( ( target-dc) /resolution * scale);
	    inst()->acp()->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, lsbs);
            dc= sampleLF_DC( loopSignal , acpWave  );
            n++;
	 }
	 return( dc );
      }


   virtual bool test();
};

static calLfAdcTest calLfAdcTest;


bool calLfAdcTest::test()
{


   
   double  fset, offset, gain;
   long awgCh,acpCh;
   string wname;
   int hdr=0,hdr2=0;
   long signal;
   char testName[100];
   double vnotch  = 2110.0 / 110.0;   	// 19.18181818;
   

   bool passDetect=false;
   double mean;
   double fsetNotch;

   double   specLimitLfOffset;

   double    specLimitLfGain,
      specLimitLfGainDiff,
      specLimitLfGainNotch,
      specLimitLfGainNotchDiff;





   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux; 
   CSCMultiWaveTypeGenerator *awg;
   CSCMultiWaveTypeDigitizer *acp; 



   
   csc::UINT32 signals = sig();
   
   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

   awgCh =  awgSignal | (( acpSignal & 0xAA )>>1); 		// add  AWG if the depending ACP is selected
   acpCh =  acpSignal | (( awgSignal & 0x55 )<<1); 		 // add  ACP if the depending AWG is selected 
   
   signal =sig()&0xFF;
   pmu = inst()->pmu();
   mux = inst()->mux();
   awg = inst()->awg();
   acp = inst()->acp();



   if( !(sig() & 0xAA))
   {
      cout << "" << endl;
      cout << "*************************    no DIG channel selected   *************************************************" << endl;
      cout << "*************************    LF DIG cal/check aborted  *************************************************" << endl;
      cout << "" << endl;

     return(result());
   }


   //------------------------------------------------------------------------------------      
   //--------------------------------- power up DDS and HF_ADC    -----------------------
   //------------------------------------------------------------------------------------

   




if( doCal && dispPassRes)
{
   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "**************************              LF DIG CALIBRATION               ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;
}

   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   
   /////////////////////////////////////     ADC_LF - CALIBRATION      ////////////////////////////////////////// 
      //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
      //------------------------------------------------------------------------------------      
      //--------------------------------- LF ACP setup ----------------------------------------
      //------------------------------------------------------------------------------------
      
     
      setClk( acpCh ,LOW_FREQUENCY ,  512.0/ 0.02 *256.0   , CLOCK_1 ,true);   // sample 1 power line cycle
      wait (10 ms );
      inst()->setAcpLfOSRMode(acpCh, 256,  FULLY_FILTERED );

      //------------------------------------------------------------------------------------
      //--------------------------------- wave setup -------------------------------------
      //------------------------------------------------------------------------------------

      CSCMultiWaveArbitraryWave  acpWave("acp_wave");
      acpWave.setPath(LOW_FREQUENCY);  	 // set Path
      acpWave.setLength(  512 );
      acpWave.setIncrement(1);	// 0 is 1 word
      inst()->memory()->createWaveform(acpCh,&acpWave);

      //------------------------------------------------------------------------------------      
      //--------------------------------- PMU setup ----------------------------------------
      //------------------------------------------------------------------------------------  
   
      fset = 0.0;
      pmu->linkFS(acpCh,  true );   
      pmu->turnOff(acpCh);  
      pmu->setForceMode(acpCh,VFVM );
      pmu->setVForce(acpCh, fset,2 V);
      pmu->setIForce(acpCh,0 mA,2.0 mA );  		   // dummy to setup current ranges
      pmu->setMultiple(acpCh, 2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
      pmu->setVClampPositive(acpCh,15 V) ;
      pmu->setVClampNegative(acpCh,- 5 V) ;   
      pmu->setVMeasRange(acpCh,11,-4);
      pmu->turnOn(acpCh);  
   
      mux->connect(acpCh  , GND_SENSE , MUX_INTERN);
      mux->connect(acpCh  , PMU_PATH , MUX_SINGLE_P);



   
// ********************************************************************************************************************************************
// ********************************************************************   ACP_LF - Cal OFFSET      *************************************   
// ********************************************************************************************************************************************


      mux->connect(acpCh, SIGNAL_PATH_LF, MUX_SINGLE_P); // MUX_SINGLE_P MUX_DISCONNECT

      ACP_LOOP;
      hdr=0;
      if( doCal) sprintf(testName,"Cal LF Offset");
      else sprintf(testName,"Chk LF Offset");
      specLimitLfOffset = 0.0008;			// 800 uV

// ********************************************************************************************
// ************   ACP_LF - Cal_Offset @ R=10V          *******************
// ********************************************************************************************


      inst()->setAcpLfRange(loopSignal, 10 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes


// ****************************************  BYPASS  + Single_End  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R10V sing init","mV",4, 0, offset ,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R10V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************   F_25_KHZ + Single_End  @ R=10V **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);   
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R10V sing cal","mV ",4, 0 , offset,100,100,specLimitLfOffset * 20,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R10V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************   F_100_KHZ  + Single_End  @ R=10V**************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R10V sing init","mV",4, 0, offset ,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R10V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



      // ****************************************   F_250_KHZ + Single_End  @ R=10V **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R10V sing init","mV",4, 0, offset ,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R10V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************   NOTCH  + Single_End  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R10V sing init","mV",4, 0, offset ,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R10V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset*4,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  BYPASS  + Differential  @ R=10V  **************************************

      inst()->setAcpLfRange(loopSignal, 10 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R10V diff init","mV",4, 0, offset ,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R10V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************   F_25_KHZ + Differential  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R10V diff init","mV",4, 0, offset ,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R10V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************   F_100_KHZ  + Differential  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R10V diff init","mV",4, 0, offset ,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R10V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


      // ****************************************   F_250_KHZ + Differential  @ R=10V **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R10V diff init","mV",4, 0, offset ,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R10V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************   NOTCH  + Differential  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R10V diff init","mV",4, 0, offset ,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R10V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset*4,  0.0,0,0,0,hdr2,1,module(),slot());




// ********************************************************************************************   
// ************   ACP_LF - Cal_Offset @ R=5V                               *******************
// ********************************************************************************************

      inst()->setAcpLfRange(loopSignal, 5 V , SINGLE_ENDED);						// diffIAL + SINGLE_ENDED - 2 Modes


// ****************************************  BYPASS  + Single_End  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R5V sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R5V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_25_KHZ  + Single_End  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R5V sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R5V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_100_KHZ  + Single_End  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R5V sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R5V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_250_KHZ  + Single_End  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R5V sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R5V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  NOTCH  + Single_End  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R5V sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R5V sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset*4,  0.0,0,0,0,hdr2,1,module(),slot());





// ****************************************  BYPASS  + DIFFERENTIAL  @ R=5V  **************************************

      inst()->setAcpLfRange(loopSignal, 5 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R5V diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R5V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_25_KHZ  + DIFFERENTIAL  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R5V diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R5V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_100_KHZ  + DIFFERENTIAL  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R5V diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R5V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_250_KHZ  + DIFFERENTIAL  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R5V diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R5V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  NOTCH  + DIFFERENTIAL  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R5V diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R5V diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset*4,  0.0,0,0,0,hdr2,1,module(),slot());



// ********************************************************************************************   
// *******************     ACP_LF - Cal_Offset @ R=2.5V              **********************
// ********************************************************************************************     

      inst()->setAcpLfRange(loopSignal, 2.5 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes


// ****************************************  BYPASS  + Single_End  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R2V5 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R2V5 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_25_KHZ  + Single_End  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R2V5 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R2V5 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_100_KHZ  + Single_End  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R2V5 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R2V5 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_250_KHZ  + Single_End  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R2V5 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R2V5 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  NOTCH  + Single_End  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R2V5 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R2V5 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset*4,  0.0,0,0,0,hdr2,1,module(),slot());





// ****************************************  BYPASS  + DIFFERENTIAL  @ R=2.5V  **************************************

      inst()->setAcpLfRange(loopSignal, 2.5 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R2V5 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R2V5 diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_25_KHZ  + DIFFERENTIAL  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R2V5 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R2V5 diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_100_KHZ  + DIFFERENTIAL  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R2V5 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R2V5 diff cal check","mV ",4, 0 , offset, 100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_250_KHZ  + DIFFERENTIAL  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R2V5 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R2V5 diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  NOTCH  + DIFFERENTIAL  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R2V5 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R2V5 diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset*4,  0.0,0,0,0,hdr2,1,module(),slot());




// ********************************************************************************************
// ************   ACP_LF - Cal_Offset @ R=1.25V            ********************************
// ********************************************************************************************
      inst()->setAcpLfRange(loopSignal, 1.25 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes


// ****************************************  BYPASS  + Single_End  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V25 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V25 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_25_KHZ  + Single_End  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R1V25 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R1V25 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_100_KHZ  + Single_End  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R1V25 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R1V25 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_250_KHZ  + Single_End  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R1V25 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R1V25 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  NOTCH  + Single_End  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R1V25 sing init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R1V25 sing cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset*4,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************  BYPASS  + DIFFERENTIAL  @ R=1.25V  **************************************

      inst()->setAcpLfRange(loopSignal, 1.25 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V25 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V25 diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_25_KHZ  + DIFFERENTIAL  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R1V25 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R1V25 diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_100_KHZ  + DIFFERENTIAL  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R1V25 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R1V25 diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  F_250_KHZ  + DIFFERENTIAL  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R1V25 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R1V25 diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,hdr2,1,module(),slot());


// ****************************************  NOTCH  + DIFFERENTIAL  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Fil0ter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R1V25 diff init","mV",4, 0, offset,100,100,800 mV,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R1V25 diff cal check","mV ",4, 0 , offset,100,100,specLimitLfOffset*4,  0.0,0,0,0,hdr2,1,module(),slot());




      LOOP_END;



// ********************************************************************************************************************************************
// ********************************************************************   ACP_LF - Cal GAIN      *****************************************
// ********************************************************************************************************************************************






// ********************************************************************************************
// ************   ACP_LF - Cal_Gain @ R=10V          *******************
// ********************************************************************************************     

      fset = 10.0;
      pmu->linkFS(acpCh,  true );
      pmu->setForceMode(acpCh,VFVM );
      pmu->setVForce(acpCh, fset, 12 V);
      pmu->turnOn(acpCh);

      specLimitLfGain 	       = specLimitLfOffset + (fset * 0.001);					 // limit for measured voltage = 800uV + (programmed Value * 0.1%)
      specLimitLfGainDiff      = specLimitLfOffset + (fset *2 * 0.001);					// measVoltage in differential mode = 0.5 *  measVoltage in single_ended mode
      specLimitLfGainNotch     = specLimitLfOffset + ((fset / 20 *vnotch) * 0.001);  		// calculate a gain of 18.18.... @ notch filter; therefore programmed voltage is divided by 20
      specLimitLfGainNotchDiff = specLimitLfOffset + ((fset / 20 *vnotch * 2) * 0.001);  		// calculate differential mode (see above) and notch behaviour

      double rangeErr = 0.1;
      double offsetErr  = 800 uV;
      double highGB = 100;
      double lowGB = 100;

      double notchGain = 2110.0/110.0 ;  // real HW gain
//      double notchGain = 20.0;    // virtual gain



      double  waitDMMReady = 0;
      double ref10V=10.0,ref5V=5.0,ref2V5=2.5,ref1V25=1.25;


      ACP_LOOP;




      hdr=0;
      if ( doCal ) sprintf(testName,"Cal LF ADC Gain");
      else sprintf(testName,"Chk LF ADC Gain");

      //------------------------------------------------------------------------------------
      //--------------------------------- DMM ref measurement -------------------------------------
      //------------------------------------------------------------------------------------


      setDMMVoltMode(fset , 0, 1, waitDMMReady);

      inst()->connectDMM( module(),slot() , dmm::VMEAS_CALP);
      mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
      mux->connect(loopSignal , CAL_BUS , MUX_SINGLE_P);

      fset = 10 V;
      pmu->setVForce(loopSignal,fset,15 V);
      ref10V= MWmeasDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization


      fset = 5 V;
      pmu->setVForce(loopSignal,fset,15 V);
      ref5V= MWmeasDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization

      fset = 2.5 V;
      pmu->setVForce(loopSignal,fset,15 V);
      ref2V5= MWmeasDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization


      fset = 1.25 V;
      pmu->setVForce(loopSignal,fset,15 V);
      ref1V25= MWmeasDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization

      mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);
      mux->connect(loopSignal  , PMU_PATH , MUX_SINGLE_P);
      mux->connect(loopSignal  , SIGNAL_PATH_LF , MUX_SINGLE_P);



      fset = 10 V;
      pmu->setVForce(loopSignal,fset,15 V);

      inst()->setAcpLfRange(loopSignal, 10 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes

      rangeErr = 0.1;
      offsetErr  = 800 uV;
      highGB = 100;
      lowGB = 100;

// ****************************************  BYPASS  + Single_End  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R10V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R10V sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_25_KHZ  + sing  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R10V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R10V sing cal check","V ",4,fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_100_KHZ  + sing  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R10V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R10V sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



      // ****************************************  F_250_KHZ  + sing  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R10V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R10V sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



      // ****************************************  NOTCH  + sing  @ R=10V  **************************************
      fsetNotch = fset / notchGain; 						// because of vnotch = 18.1818...
      pmu->setVForce(loopSignal, fsetNotch, 2 V);
      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R10V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R10V sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*4,0,0,0,hdr2,1,module(),slot());





// ****************************************  BYPASS  + diffIAL  @ R=10V  **************************************

      pmu->setVForce(loopSignal, fset, 12 V);

      inst()->setAcpLfRange(loopSignal, 10 V , DIFFERENTIAL);						// diffIAL + singED - 2 Modes
      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R10V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R10V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



      // ****************************************  F_25_KHZ  + diffial  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R10V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R10V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_100_KHZ  + diffial  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R10V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R10V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_250_KHZ  + diffial  @ R=10V  **************************************   

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R10V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R10V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  NOTCH  + diffial  @ R=10V  **************************************   --- it doesn't work, yet
   
      fsetNotch = fset/notchGain;
      pmu->setVForce(loopSignal, fsetNotch, 2 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R10V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R10V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*4,0,0,0,hdr2,1,module(),slot());



// ********************************************************************************************
// ************   End of    ACP_LF - Cal_Gain @ R=10V          *******************
// ********************************************************************************************

      fset = 5.0;
      pmu->setVForce(loopSignal, fset, 7 V);

      specLimitLfGain 	       = specLimitLfOffset + (fset * 0.001);					 // limit for measured voltage = 800uV + (programmed Value * 0.1%)
      specLimitLfGainDiff 	       = specLimitLfOffset + (fset /2 * 0.001);					// measVoltage in diffial mode = 0.5 *  measVoltage in singed mode
      specLimitLfGainNotch     = specLimitLfOffset + ((fset / 20 *vnotch) * 0.001);  		// calculate a gain of 18.18.... @ notch filter; therefore programmed voltage is divided by 20
      specLimitLfGainNotchDiff = specLimitLfOffset + ((fset / 20 *vnotch / 2) * 0.001);  		// calculate diffial mode (see above) and notch behaviour


// ********************************************************************************************   
// ************               ACP_LF - Cal_Gain @ R=5V                   *******************   
// ********************************************************************************************

      inst()->setAcpLfRange(loopSignal, 5 V , SINGLE_ENDED);						// diffIAL + singED - 2 Modes


// ****************************************  BYPASS  + sing  @ R=5V  **************************************   

      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R5V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) +adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R5V sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_25_KHZ  + sing  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R5V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R5V sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_100_KHZ  + sing  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R5V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R5V sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_250_KHZ  + sing  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R5V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) +adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R5V sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  NOTCH  + sing  @ R=5V  **************************************



      fsetNotch = fset / notchGain;
      pmu->setVForce(loopSignal, fsetNotch, 2 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R5V sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R5V sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*4,0,0,0,hdr2,1,module(),slot());


// ****************************************  BYPASS  + diffIAL  @ R=5V  **************************************

      pmu->setVForce(loopSignal, fset, 7 V);

      inst()->setAcpLfRange(loopSignal, 5 V , DIFFERENTIAL);						// diffIAL + singED - 2 Modes
      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R5V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 11 V , &acpWave, ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R5V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_25_KHZ  + diffial  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R5V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 11 V , &acpWave, ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R5V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_100_KHZ  + diffial  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R5V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 11 V , &acpWave, ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R5V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_250_KHZ  + diffial  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R5V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 11 V , &acpWave,ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R5V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



      // ****************************************  NOTCH  + diffial  @ R=5V  **************************************   	-- it doesn't work, yet

      fsetNotch = fset / notchGain;
      pmu->setVForce(loopSignal, fsetNotch, 2 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R5V diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref5V ) +adjustLFADCgain( loopSignal, 11 V , &acpWave, ref5V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R5V diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*4,0,0,0,hdr2,1,module(),slot());




// ********************************************************************************************
// ************          End of    ACP_LF - Cal_Gain @ R=5V            *******************
// ********************************************************************************************


      fset = 2.50;
      pmu->setVForce(loopSignal, fset, 4 V);

      specLimitLfGain 	       = specLimitLfOffset + (fset * 0.001);					 // limit for measured voltage = 800uV + (programmed Value * 0.1%)
      specLimitLfGainDiff 	       = specLimitLfOffset + (fset /2 * 0.001);					// measVoltage in diffial mode = 0.5 *  measVoltage in singed mode
      specLimitLfGainNotch     = specLimitLfOffset + ((fset / 20 *vnotch) * 0.001);  		// calculate a gain of 18.18.... @ notch filter; therefore programmed voltage is divided by 20
      specLimitLfGainNotchDiff = specLimitLfOffset + ((fset / 20 *vnotch / 2) * 0.001);  		// calculate diffial mode (see above) and notch behaviour


// ********************************************************************************************
// ************               ACP_LF - Cal_Gain @ R=2.5V                   *******************
// ********************************************************************************************



      inst()->setAcpLfRange(loopSignal, 2.5 V , SINGLE_ENDED);						// diffIAL + singED - 2 Modes


// ****************************************  BYPASS  + sing  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R2V5 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave,ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R2V5 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_25_KHZ  + sing  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R2V5 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R2V5 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_100_KHZ  + sing  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      inst()->armAcp(loopSignal,&acpWave);
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R2V5 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R2V5 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_250_KHZ  + sing  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R2V5 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R2V5 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  NOTCH  + sing  @ R=2.5V  **************************************

      fsetNotch = fset / notchGain;
      pmu->setVForce(loopSignal, fsetNotch, 1 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R2V5 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R2V5 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*4,0,0,0,hdr2,1,module(),slot());




// ****************************************  BYPASS  + diffIAL  @ R=2.5V  **************************************

      pmu->setVForce(loopSignal, fset, 4 V);

      inst()->setAcpLfRange(loopSignal, 2.5 V , DIFFERENTIAL);						// diffIAL + singED - 2 Modes
      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R2V5 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R2V5 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_25_KHZ  + diffial  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R2V5 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R2V5 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



      // ****************************************  F_100_KHZ  + diffial  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R2V5 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R2V5 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_250_KHZ  + diffial  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R2V5 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R2V5 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());




      // ****************************************  NOTCH  + diffial  @ R=2.5V  **************************************   	-- it doesn't work, yet

      fsetNotch = fset / notchGain;
      pmu->setVForce(loopSignal, fsetNotch, 1 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R2V5 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R2V5 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*4,0,0,0,hdr2,1,module(),slot());




// ********************************************************************************************   
// ************          End of    ACP_LF - Cal_Gain @ R=2.5V            *******************
// ********************************************************************************************



      fset = 1.250;
      pmu->setVForce(loopSignal, fset, 2 V);

      specLimitLfGain 	       = specLimitLfOffset + (fset * 0.001);					 // limit for measured voltage = 800uV + (programmed Value * 0.1%)
      specLimitLfGainDiff 	       = specLimitLfOffset + (fset /2 * 0.001);					// measVoltage in diffial mode = 0.5 *  measVoltage in singed mode
      specLimitLfGainNotch     = specLimitLfOffset + ((fset / 20 *vnotch) * 0.001);  		// calculate a gain of 18.18.... @ notch filter; therefore programmed voltage is divided by 20
      specLimitLfGainNotchDiff = specLimitLfOffset + ((fset / 20 *vnotch / 2) * 0.001);  		// calculate diffial mode (see above) and notch behaviour



// ********************************************************************************************
// ************               ACP_LF - Cal_Gain @ R=1.25V                   *******************
// ********************************************************************************************

      inst()->setAcpLfRange(loopSignal, 1.25 V , SINGLE_ENDED);						// diffIAL + singED - 2 Modes


// ****************************************  BYPASS  + sing  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V25 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 1.4 V , &acpWave, ref1V25 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V25 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_25_KHZ  + sing  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R1V25 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 1.4 V , &acpWave,ref1V25 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R1V25 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_100_KHZ  + sing  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R1V25 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 1.4 V , &acpWave, ref1V25 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R1V25 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_250_KHZ  + sing  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R1V25 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 1.4 V , &acpWave, ref1V25 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R1V25 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  NOTCH  + sing  @ R=1.25V  **************************************

      fsetNotch = fset / notchGain / 1.2;
      pmu->setVForce(loopSignal, fsetNotch, 0.5 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R1V25 sing init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=  adjustLFADCgain( loopSignal, 1.4 V , &acpWave, fsetNotch * notchGain );
      }
      gain *= 1.2;
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R1V25 sing cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());



// ****************************************  BYPASS  + diffIAL  @ R=1.25V  **************************************

      pmu->setVForce(loopSignal, fset, 2 V);

      inst()->setAcpLfRange(loopSignal, 1.25 V , DIFFERENTIAL);						// diffIAL + singED - 2 Modes
      inst()->setAcpLfLowPassFilter(loopSignal, BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V25 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref1V25 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V25 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_25_KHZ  + diffial  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      inst()->armAcp(loopSignal,&acpWave);
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R1V25 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref1V25 ) +adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref1V25 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 25kHz @ R1V25 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_100_KHZ  + diffial  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R1V25 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref1V25 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"100kHz @ R1V25 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());


      // ****************************************  F_250_KHZ  + diffial  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R1V25 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain=(fset -ref1V25 ) +adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref1V25 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"250kHz @ R1V25 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());




      // ****************************************  NOTCH  + diffial  @ R=1.25V  **************************************   	-- it doesn't work, yet

      fsetNotch = fset / notchGain / 1.2;
      pmu->setVForce(loopSignal, fsetNotch, 0.50 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R1V25 diff init","V",4, fset, gain ,100,100,1000 mV,  0,0,0,0,hdr2,1,module(),slot());
	 gain   =  adjustLFADCgain( loopSignal, 2.8 V , &acpWave, fsetNotch * notchGain);
      }
      gain *= 1.2;
      displayDcData((mw_chIdx*2)+1,testName, hdr," notch @ R1V25 diff cal check","V ",4, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());



// ********************************************************************************************
// ************          End of    ACP_LF - Cal_Gain @ R=1.25V            *******************
// ********************************************************************************************



      pmu->turnOff(loopSignal);
      LOOP_END;


// ********************************************************************************************************************************************
// ********************************************************************  End of ACP_LF - Cal  GAIN      **********************************
// ********************************************************************************************************************************************

      inst()->memory()->removeWaveform(acpCh ,&acpWave);
      acp->setAcpLfClock(acpCh,false);



      pmu->linkFS(sig(),  true );
      pmu->setVForce(acpCh,0 V,15 V);
      pmu->turnOff(acpCh);


      mux->connect(acpCh  , GND_SENSE , MUX_INTERN);
      mux->connect(acpCh  , PMU_PATH , MUX_DISCONNECT);
      mux->connect(acpCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);






      if( doCal)

      {
	 passDetect=result();

	 if(passDetect)
	 {
	    acp->writeAcpCalDataToEeprom(acpCh);
	    if( dispPassRes )
	      printf("\n\n*** P A S S !!!  =>  acp cal datas are written to eeprom ***\n\n");
	 }
	 else
	 {
	    printf("\n\n*** F A I L !!!  =>  acp cal datas are  n o t  written to eeprom ***\n\n");
	 }
      }
      return result();


}


//////////////////////////////////////////////////////////////////////////////////////////////////////////

class calHfAdcTest : public MultiWaveTest
{
public:
   calHfAdcTest() : MultiWaveTest(2005, "Cal HF ADC ") {};
   
   
   CSCRunStatus  wait4Digitizer( long signals )
      {
	 CSCRunStatus status;
	 long loopCnt=0; 

	 inst()->getAcpStatus(signals ,status);
	 while ( status != READY  && loopCnt<2000 )
	 {
	    CSCUtilImpl::DMD_wait ( 1 ms );  
	    loopCnt++;
	    inst()->getAcpStatus(signals ,status);
         
	 }
	 return status;
      }



   double sampleHF_DC( long loopSignal , CSCMultiWaveArbitraryWave  *acpWave  )
      {
	 DspWaveform *acpDspWave;
	 double  mean;

	 CSCUtilImpl::DMD_wait ( 10 ms );   							//  wait for HW settling

	 inst()->armAcp(loopSignal,acpWave);
	 CSCUtilImpl::DMD_wait ( 1 ms );   				//  wait for ADC settling
	 inst()->startAcp(loopSignal);
	 CSCUtilImpl::DMD_wait ( 1 ms );
	 wait4Digitizer(loopSignal);
	 inst()->stopAcp(loopSignal);

	 inst()->memory()->getWaveform(loopSignal,acpWave);
	 acpDspWave = acpWave->getDspWaveform();
	 acpDspWave->meanStdMeas( DspWaveform::wfcValue, &mean, NULL, NULL,	NULL    ) ;
	 acpDspWave->writeAwavFile("DCsampling");
	 return( mean);


      }


   double adjustHFADCoffset( long loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target )
      {
	 long lsbs=0;
	 long n=0;
	 double resolution = range / 0x8000; // 1 << 15
	 double dc=1E12;;

	 dc= sampleHF_DC( loopSignal , acpWave  );

	 while( n< 4 && fabs(dc-target ) > ( 100 uV ))
	 {
            lsbs += (long)round( ( target-dc) /resolution );
	    inst()->acp()->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, lsbs);
	    dc= sampleHF_DC( loopSignal , acpWave  );
	    n++;
	 }
	 return( dc );
      }



   double adjustHFADCgain( long loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target )
      {
	 long lsbs=0;
	 long n=0;
	 double resolution = range / 0x8000; // 1 << 15
	 double scale=range/target;
	 double dc=10E12;
	 double start=0;
	 double delta=0;

	 dc= sampleHF_DC( loopSignal , acpWave  );
         delta = ( target-dc);

	 while ( n<8 && fabs( delta) > ( 0.0001 * target))
	 {
           lsbs += (long)round( delta /resolution * scale);
	   inst()->acp()->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, lsbs);
	   dc = sampleHF_DC( loopSignal , acpWave  );
           delta = ( target-dc);
           n++;
	   resolution  = (   resolution*n +  fabs(( dc-start )/ (double)lsbs )) / (double)(n+1);

	 }
	 return( dc );
      }







   virtual bool test();
};

static calHfAdcTest calHfAdcTest;


bool calHfAdcTest::test()
{


   
   double  fset, offset;
   long awgCh,acpCh;
   string wname;
   int hdr=0,hdr2=0;
   long signal;
   char testName[100];
//   double vnotch  = 2110 / 110;   	// 19.18181818;


   bool passDetect=false;
   double   specLimitHfOffsetR3,
      specLimitHfOffsetR1,
      specLimitHfOffsetR0P5;
   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux; 
   CSCMultiWaveTypeGenerator *awg;
   CSCMultiWaveTypeDigitizer *acp; 




   csc::UINT32 signals = sig();

   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

   awgCh =  awgSignal | (( acpSignal & 0xAA )>>1); 		// add  AWG if the depending ACP is selected
   acpCh =  acpSignal | (( awgSignal & 0x55 )<<1); 		 // add  ACP if the depending AWG is selected 
   
   signal =sig()&0xFF;
   pmu = inst()->pmu();
   mux = inst()->mux();
   awg = inst()->awg();
   acp = inst()->acp();

  if( !(sig() & 0xAA))
   {
      cout << "" << endl;
      cout << "*************************    no DIG channel selected   *************************************************" << endl;
      cout << "*************************    HF DIG cal/check aborted  *************************************************" << endl;
      cout << "" << endl;


     return(result());
   }



   //------------------------------------------------------------------------------------      
   //--------------------------------- power up DDS and HF_ADC    -----------------------
   //------------------------------------------------------------------------------------

   if( doCal&& dispPassRes )
   {
      cout << "" << endl<< endl<< endl;
      cout << "*******************************************************************************************************" << endl;
      cout << "*******************************************************************************************************" << endl;
      cout << "**************************              HF DIG CALIBRATION               ******************************" << endl;
      cout << "*******************************************************************************************************" << endl;
      cout << "*******************************************************************************************************" << endl << endl<< endl;
   }

    

   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   /////////////////////////////////////     ADC_HF - CALIBRATION      ////////////////////////////////////////// 
      //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   
   
      //------------------------------------------------------------------------------------
      //--------------------------------- PMU setup ----------------------------------------
      //------------------------------------------------------------------------------------

      fset = 0.0;
      pmu->linkFS(acpCh,  true );
      pmu->turnOff(acpCh);
      pmu->setForceMode(acpCh,VFVM );
      pmu->setVForce(acpCh, fset,2 V);
      pmu->setIForce(acpCh,0 mA,2.0 mA );  		   // dummy to setup current ranges
      pmu->setMultiple(acpCh, 2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
      pmu->setVClampPositive(acpCh,15 V) ;
      pmu->setVClampNegative(acpCh,- 5 V) ;
      pmu->setVMeasRange(acpCh,11,-4);
      pmu->turnOff(acpCh);

      mux->connect(acpCh  , PMU_PATH , MUX_DISCONNECT);
      mux->connect(acpCh  , GND_SENSE , MUX_INTERN);

      //------------------------------------------------------------------------------------      
      //--------------------------------- HF ACP setup ----------------------------------------
      //------------------------------------------------------------------------------------  


      setClk( acpCh ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,true);

      inst()->setAcpHfRange(acpCh, 3 V , SINGLE_ENDED);
      inst()->setAcpHfLowPassFilter(acpCh, BYPASS);
      inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );
      inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
      inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
      CSCUtilImpl::DMD_wait ( 10 ms );   							//  wait for HW settling
      mux->connect(acpCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);			// 2 lines just for debug

      //------------------------------------------------------------------------------------      
      //--------------------------------- wave setup -------------------------------------
      //------------------------------------------------------------------------------------  

      CSCMultiWaveArbitraryWave  acpWave("acp_wave");
      acpWave.setPath(HIGH_FREQUENCY);  	 								
      acpWave.setLength(  1024 );
      acpWave.setIncrement(1);	// 0 is 1 word
      inst()->memory()->createWaveform(acpCh,&acpWave);
 
  
//////////////////////////////////////////////////////////////////////////////////////////////////////////        




      specLimitHfOffsetR3     = 0.010;
      specLimitHfOffsetR1     = 0.005;
      specLimitHfOffsetR0P5 = 0.003;


// ********************************************************************************************************************************************   
// ********************************************************************   ACP_HF - Cal OFFSET      *************************************   
// ********************************************************************************************************************************************

      double highGB=100;
      double lowGB=100;
      double offsetErr=10 mV;
      double rangeErr=100;
      double maxInitOff=800 mV;

// ********************************************************************************************   
// ************   ACP_HF - Cal_Offset @ R=3V          *******************   
// ********************************************************************************************     



      ACP_LOOP;
      hdr=0;
      if( doCal ) sprintf(testName,"Cal HF DIG Offs");
      else sprintf(testName,"Cal HF DIG Offs");

      inst()->setAcpHfRange(loopSignal, 3 V , SINGLE_ENDED);

     highGB=100;
     lowGB=100;
     offsetErr=10 mV;
     rangeErr=100;
     maxInitOff=800 mV;


// ****************************************  BYPASS  + Single_End  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);   									
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
         acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R3V sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 3.3 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R3V sing cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Single_End  @ R=3V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);											  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R3V sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 3.3 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R3V sing cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Single_End  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);											  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R3V sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 3.3 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R3V sing cal check","mV ",4, 0 ,offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());





// ****************************************  F_50_MHZ  + Single_End  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R3V sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 3.3 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R3V sing cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());


// ****************************************  BYPASS  + Differential  @ R=3V  **************************************

      inst()->setAcpHfRange(loopSignal, 3 V , DIFFERENTIAL);
      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R3V diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 6.6 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R3V diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Differential  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R3V diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 6.6 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R3V diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Differential  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R3V diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 6.6 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R3V diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_50_MHZ  + Differential  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R3V diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 6.6 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R3V diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,hdr2,1,module(),slot());

// ********************************************************************************************
// ************   End of ACP_HF - Cal_Offset @ R=3V          *******************
// ********************************************************************************************     



// ********************************************************************************************
// ****************           ACP_HF - Cal_Offset @ R=1V             **********************
// ********************************************************************************************

      highGB=100;
      lowGB=100;
      offsetErr=5 mV;
      rangeErr=100;
      maxInitOff=800 mV;



      inst()->setAcpHfRange(loopSignal, 1 V , SINGLE_ENDED);
  

// ****************************************  BYPASS  + Single_End  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 1.1 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V sing cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Single_End  @ R=1V  **************************************
      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R1V sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 1.1 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R1V sing cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Single_End  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R1V sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 1.1 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R1V sing cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());





// ****************************************  F_50_MHZ  + Single_End  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R1V sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 1.1 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R1V sing cal check","mV ",4, 0 ,offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



//#if FALSE

// ****************************************  BYPASS  + Differential  @ R=1V  **************************************

      inst()->setAcpHfRange(loopSignal, 1 V , DIFFERENTIAL);
      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);   							     
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);

      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 2.2 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Differential  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R1V diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 2.2 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R1V diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Differential  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R1V diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 2.2 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R1V diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_50_MHZ  + Differential  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R1V diff init","mV",4, 0,offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 2.2 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R1V diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());
//#endif

// ********************************************************************************************   
// ************    End of ACP_HF - Cal_Offset @ R=1V           *******************   
// ********************************************************************************************     
   

   

// ********************************************************************************************   
// ****************           ACP_HF - Cal_Offset @ R=0.5V             **********************   
// ********************************************************************************************     
     
      highGB=100;
      lowGB=100;
      offsetErr=3 mV;
      rangeErr=100;
      maxInitOff=800 mV;

      inst()->setAcpHfRange(loopSignal, 0.5 V , SINGLE_ENDED);

// ****************************************  BYPASS  + Single_End  @ R=0.5V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R0V5 sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 0.65 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R0V5 sing cal check","mV ",4, 0,offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Single_End  @ R=0.5V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R0V5 sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 0.65 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R0V5 sing cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Single_End  @ R=0.5V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R0V5 sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 0.65 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R0V5 sing cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());





// ****************************************  F_50_MHZ  + Single_End  @ R=0.5V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R0V5 sing init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 0.65 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R0V5 sing cal check","mV ",4, 0 ,offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  BYPASS  + Differential  @ R=0.5V  **************************************   

      inst()->setAcpHfRange(loopSignal, 0.5 V , DIFFERENTIAL);						
      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);   							     
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R0V5 diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 1.3 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R0V5 diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Differential  @ R=0.5V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R0V5 diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 1.3 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R0V5 diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Differential  @ R=0.5V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);												  		
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R0V5 diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 1.3 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R0V5 diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_50_MHZ  + Differential  @ R=0.5V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   							
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R0V5 diff init","mV",4, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,hdr2,1,module(),slot());
	 offset=adjustHFADCoffset( loopSignal, 1.3 V ,&acpWave, 0 V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R0V5 diff cal check","mV ",4, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,hdr2,1,module(),slot());

// ********************************************************************************************   
// ************    End of ACP_HF - Cal_Offset @ R=0.5V           *******************   
// ********************************************************************************************     
   

      LOOP_END;

// ********************************************************************************************************************************************   
// ********************************************************************  End of ACP_HF - Cal  OFFSET      **********************************   
// ********************************************************************************************************************************************




// ********************************************************************************************************************************************
// ********************************************************************   ACP_HF - Cal GAIN      *****************************************   
// ********************************************************************************************************************************************     

      double  ref3V,ref1V,ref0V5;
// double results[8];


      ACP_LOOP;
      hdr=0;
      if( doCal ) sprintf(testName,"Cal HF Gain");
      else sprintf(testName,"Chk HF Gain");


      //------------------------------------------------------------------------------------
      //--------------------------------- PMU setup -------------------------------------
      //------------------------------------------------------------------------------------

      fset = 3.0;
      pmu->linkFS(acpCh,  true );
      pmu->setForceMode(acpCh,VFVM );
      pmu->setVForce(acpCh, fset, 5 V);
      pmu->turnOn(acpCh);


      //------------------------------------------------------------------------------------
      //--------------------------------- DMM ref measurement -------------------------------------
      //------------------------------------------------------------------------------------
      double waitDMMReady=0;

      setDMMVoltMode(fset , 0, 1, waitDMMReady);

      inst()->connectDMM( module(),slot() , dmm::VMEAS_CALP);
      mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
      mux->connect(loopSignal , CAL_BUS , MUX_SINGLE_P);

      fset = 3 V;
      pmu->setVForce(loopSignal,fset,15 V);
      ref3V= MWmeasDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization


      fset = 1 V;
      pmu->setVForce(loopSignal,fset,15 V);
      ref1V= MWmeasDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization

      fset = 0.5 V;
      pmu->setVForce(loopSignal,fset,15 V);
      ref0V5= MWmeasDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization


      pmu->setVForce(loopSignal,0 V,15 V);


      mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);
      mux->connect(loopSignal  , PMU_PATH , MUX_SINGLE_P);
      mux->connect(loopSignal  , SIGNAL_PATH_HF , MUX_SINGLE_P);
      CSCUtilImpl::DMD_wait ( 5 ms );   				//  wait for ADC settling



// ********************************************************************************************
// ************   ACP_HF - Cal_Gain @ R=3V          *******************
// ********************************************************************************************     



      double specLimitHfGain 	        =  specLimitHfOffsetR3 + (fset * 0.005);		 // limit for measured voltage = 10mV + (programmed Value * 0.5%)
      double specLimitHfGainDiff 	        = specLimitHfOffsetR3 + (fset *1 * 0.005);	// measVoltage in differential mode = 0.5 *  measVoltage in single_ended mode



      inst()->setAcpHfRange(acpCh, 3 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      CSCUtilImpl::DMD_wait ( 5 ms );   				//  wait for ADC settling

      inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );
      inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
      inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_500);
      mux->connect(loopSignal  , SIGNAL_PATH_HF , MUX_SINGLE_P);


      fset = 3 V;
      pmu->setVForce(loopSignal,fset,15 V);
      CSCUtilImpl::DMD_wait ( 5 ms );   				//  wait for ADC settling



// ****************************************  BYPASS  + Single_End  @ R=3V  **************************************   
      inst()->setAcpHfRange(loopSignal, 3 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R3V sing init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 3.3 V ,&acpWave, ref3V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R3V sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Single_End  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R3V sing init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 3.3 V ,&acpWave, ref3V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R3V sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Single_End  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R3V sing init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 3.3 V ,&acpWave, ref3V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R3V sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_50_MHZ  + Single_End  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R3V sing init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 3.3 V ,&acpWave, ref3V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R3V sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());


// ****************************************  BYPASS  + Differential  @ R=3V  **************************************   

      inst()->setAcpHfRange(loopSignal, 3 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R3V diff init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 6.6 V ,&acpWave, ref3V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R3V diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Differential  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R3V diff init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 6.6 V ,&acpWave, ref3V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R3V diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Differential  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R3V diff init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 6.6 V ,&acpWave, ref3V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R3V diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_50_MHZ  + Differential  @ R=3V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R3V diff init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 6.6 V ,&acpWave, ref3V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R3V diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());


// ********************************************************************************************
// ************          End of    ACP_HF - Cal_Gain @ R=3V            *******************   
// ********************************************************************************************     





// ********************************************************************************************
// ************          ACP_HF - Cal_Gain @ R=1V            *******************   
// ********************************************************************************************     
      specLimitHfGain 	   =  specLimitHfOffsetR1 + (fset * 0.005);					 // limit for measured voltage = 10mV + (programmed Value * 0.5%)
      specLimitHfGainDiff 	   = specLimitHfOffsetR1 + (fset *1 * 0.005);					// measVoltage in differential mode = 0.5 *  measVoltage in single_ended mode

      fset = 1.0;
      pmu->setVForce(loopSignal, fset, 10 V);
      CSCUtilImpl::DMD_wait ( 5 ms );   				//  wait for ADC settling

      inst()->setAcpHfRange(loopSignal, 1 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes


// ****************************************  BYPASS  + Single_End  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V sing init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref1V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Single_End  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R1V sing init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref1V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R1V sing cal chec","V ",4,  fset , offset,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Single_End  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      inst()->armAcp(loopSignal,&acpWave);
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R1V sing init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref1V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R1V sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_50_MHZ  + Single_End  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R1V sing init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref1V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R1V sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());


//#if FALSE
// ****************************************  BYPASS  + Differential  @ R=1V  **************************************   

      inst()->setAcpHfRange(loopSignal, 1 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V diff init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 2.2 V ,&acpWave, ref1V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R1V diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Differential  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R1V diff init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 2.2 V ,&acpWave, ref1V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R1V diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Differential  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R1V diff init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 2.2 V ,&acpWave, ref1V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R1V diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_50_MHZ  + Differential  @ R=1V  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R1V diff init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 2.2 V ,&acpWave, ref1V );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R1V diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());

//#endif
// ********************************************************************************************   
// ************       End of   ACP_HF - Cal_Gain @ R=1`V            *******************   
// ********************************************************************************************     

      fset = 0.50;
      pmu->setVForce(loopSignal, fset, 10 V);
      CSCUtilImpl::DMD_wait ( 5 ms );   				//  wait for ADC settling


      specLimitHfGain 	 =  specLimitHfOffsetR0P5 + (fset * 0.005);					 // limit for measured voltage = 10mV + (programmed Value * 0.5%)
      specLimitHfGainDiff 	 = specLimitHfOffsetR0P5 + (fset *1 * 0.005);					// measVoltage in differential mode = 0.5 *  measVoltage in single_ended mode



// ********************************************************************************************
// ****************           ACP_HF - Cal_Gain @ R=0.5V               *******************
// ********************************************************************************************     

      inst()->setAcpHfRange(loopSignal, 0.5 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
//      double resolutionAcpR0P5Gain = 1.2 / 0x10000; // 1 << 16

// ****************************************  BYPASS  + Single_End  @ R=0.5  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R0V5 sing init","V",4,  fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 0.55 V ,&acpWave, ref0V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R0V5 sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());








// ****************************************  F_1P2_MHZ  + Single_End  @ R=0.5  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R0V5 sing init","V",4,  fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 0.55 V ,&acpWave, ref0V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R0V5 sing cal chec","V ",4, fset, offset ,100,100, specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Single_End  @ R=0.5  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R0V5 sing init","V",4,  fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 0.55 V ,&acpWave, ref0V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R0V5 sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_50_MHZ  + Single_End  @ R=0.5  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R0V5 sing init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 0.55 V ,&acpWave, ref0V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R0V5 sing cal chec","V ",4, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  BYPASS  + Differential  @ R=0.5  **************************************   

      inst()->setAcpHfRange(loopSignal, 0.5 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      inst()->setAcpHfLowPassFilter(loopSignal, BYPASS);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R0V5 diff init","V",4,  fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref0V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"bypass @ R0V5 diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_1P2_MHZ  + Differential  @ R=0.5  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R0V5 diff init","V",4,  fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref0V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr,"1.2MHz @ R0V5 diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_12_MHZ  + Differential  @ R=0.5  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R0V5 diff init","V",4, fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref0V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 12MHz @ R0V5 diff cal chec","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());



// ****************************************  F_50_MHZ  + Differential  @ R=0.5  **************************************   

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);   
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R0V5 diff init","V",4,  fset, offset ,100,100,800 mV,  0,0,0,0,hdr2,1,module(),slot());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref0V5 );
      }
      displayDcData((mw_chIdx*2)+1,testName, hdr," 50MHz @ R0V5 diff cal check","V ",4, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,hdr2,1,module(),slot());

// ********************************************************************************************   
// ************       End of   ACP_HF - Cal_Gain @ R=0.5V            *******************
// ********************************************************************************************     



      pmu->turnOff(loopSignal);


      LOOP_END;
      inst()->memory()->removeWaveform(acpCh ,&acpWave);



// ********************************************************************************************************************************************   
// ********************************************************************  End of ACP_HF - Cal  GAIN      **********************************   
// ********************************************************************************************************************************************




//  *******************    reset  *********************

      acp->setAcpHfClock(acpCh,false);  
   
      mux->connect(acpCh  , GND_SENSE , MUX_INTERN); 			
      mux->connect(acpCh  , PMU_PATH , MUX_DISCONNECT);
      mux->connect(acpCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);



      //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
      /////////////////////////////////////     End of ADC_HF - CALIBRATION      ////////////////////////////////////////// 
	 //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    
   
    
	 fset = 0; 
	 pmu->setVForce(sig(),fset,15 V);
	 wait (10 ms );
  
	 pmu->linkFS(sig(),  true );   
	 pmu->turnOff(sig());   
    
   
   
   
   
	 if( doCal )
	 {

	    passDetect=result();

	    if(passDetect)							
	    {
	       acp->writeAcpCalDataToEeprom(acpCh);
	       if( dispPassRes )
	          printf("\n\n*** P A S S !!!  =>  HF ADC cal datas are written to eeprom ***\n\n");
	    }
	    else
	    {
	       printf("\n\n*** F A I L !!!  =>  HF ADC  cal datas are  n o t  written to eeprom ***\n\n");
	    }
	 }
	 return result();
								

}


/***************************************************************************************************************************
****************************************************************************************************************************
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****   
*****   //////////////////////////////                                                         //////////////////////////////////////////////////   *****    
*****   //////////////////////////////        End of ADC CALIBRATION          ///////////////////////////////////////////////////   ***** 
*****   /////////////////////////////                                                         ///////////////////////////////////////////////////   *****
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
*****   /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////   *****    
****************************************************************************************************************************
***************************************************************************************************************************/


   
   

class measResistors : public MultiWaveTest
{
public:
   measResistors() : MultiWaveTest(5000, "ST Resistors") {};

   virtual bool test();
};

static measResistors measResistors;

bool measResistors::test()
{

   long  signal;
   double  waitDMMReady = 0;   




   double    resistor,
      trueResValue10M, 
      trueResValue1M, 
      trueResValue500k, 
      trueResValue50k,
      trueResValue5k, 
      trueResValue500R, 
      trueResValue200R;

  char testName[100];
   int hdr=0,hdr2=0;

   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux; 
    signal =sig()&0xFF;

   pmu = inst()->pmu();
   mux = inst()->mux();
    
   ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
      /////////////////////////////////////////////   CAL_RESISTOR CALIBRATION ///////////////////////////////////////////
      ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
 
  
      vm()->resetMeter();					
      vm()->clrError();
 
   
      mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
      mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);
        
      inst()->connectDMM( module(),slot() , dmm::RMEAS_KELVIN);	
     
     
      if( dispPassRes )
      {
       cout << "" << endl<< endl;
      cout << "****************************************************************************" << endl;
      cout << "*****************          RESISTOR CALIBRATION            *****************" << endl;
      cout << "****************************************************************************" << endl << endl;
     }


      vm()->dmdFResConfig();						// auf R configuration

      vm()->setNPLC(FRes, 10);
//  vm()->setNPLC(FRes, 100);

  
  
  
      sprintf(testName,"CAL Resistor");
	

      inst()->connectCALRes(module(),slot(),cal::R10M);
      vm()->setResRng(10e6);
      CSCUtilImpl::DMD_wait( 10 ms );
      resistor = MWmeasDMM(waitDMMReady);
      trueResValue10M=resistor;
      displayDcData(0,testName,hdr," 10MOhm","Oh",1,10000000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());

      inst()->connectCALRes(module(),slot(),cal::R1M);
      vm()->setResRng(1e6);
      CSCUtilImpl::DMD_wait( 10 ms );
      resistor = vm()->measRes();
      resistor = MWmeasDMM(waitDMMReady);
      trueResValue1M=resistor;
      displayDcData(0,testName,hdr," 1MOhm","Oh",2,1000000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());

      inst()->connectCALRes(module(),slot(),cal::R500k);
      vm()->setResRng(600e3);
      CSCUtilImpl::DMD_wait( 10 ms );
      resistor = MWmeasDMM(waitDMMReady);
      trueResValue500k=resistor;
      displayDcData(0,testName,hdr," 500kOhm","Oh",3,500000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());
	
      inst()->connectCALRes(module(),slot(),cal::R50k);
      vm()->setResRng(60e3);
      CSCUtilImpl::DMD_wait( 10 ms );
      resistor = MWmeasDMM(waitDMMReady);
      trueResValue50k=resistor;
      displayDcData(0,testName,hdr," 50kOhm","Oh",3,50000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());
	
      inst()->connectCALRes(module(),slot(),cal::R5k);
      vm()->setResRng(6000);
      CSCUtilImpl::DMD_wait( 10 ms );
      resistor = MWmeasDMM(waitDMMReady);
      trueResValue5k=resistor;
      displayDcData(0,testName,hdr," 5kOhm","Oh",3,5000,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());
	
      inst()->connectCALRes(module(),slot(),cal::R500R);
      vm()->setResRng(600);
      CSCUtilImpl::DMD_wait( 10 ms );
      resistor = MWmeasDMM(waitDMMReady);
      trueResValue500R=resistor;
      displayDcData(0,testName,hdr," 500Ohm","Oh",3,500,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());
	
      inst()->connectCALRes(module(),slot(),cal::R200R);
      vm()->setResRng(300);
      CSCUtilImpl::DMD_wait( 10 ms );
      resistor = MWmeasDMM(waitDMMReady);
      trueResValue200R=resistor;
      displayDcData(0,testName,hdr," 200Ohm","Oh",3,200,resistor,100,100,0,1.0,0,0,0,hdr2,0,module(),slot());
		
	   	
      inst()->connectDMM( module(),slot() , dmm::OPEN);
      inst()->connectCALRes(module(),slot(),cal::ROPEN );
	
      waitms(1);
      vm()->dmdVoltConfig();						// auf Vmeas configuration


   if(  result())   // check if resisors passed
   {

    inst()->writeCALResDataToEeprom(sig(), cal::R10M ,   trueResValue10M );
    inst()->writeCALResDataToEeprom(sig(), cal::R1M ,  trueResValue1M );
    inst()->writeCALResDataToEeprom(sig(), cal::R500k ,   trueResValue500k );
    inst()->writeCALResDataToEeprom(sig(), cal::R50k ,   trueResValue50k );
    inst()->writeCALResDataToEeprom(sig(), cal::R5k ,   trueResValue5k );
    inst()->writeCALResDataToEeprom(sig(), cal::R500R ,   trueResValue500R );
    inst()->writeCALResDataToEeprom(sig(), cal::R200R ,   trueResValue200R );

    if( dispPassRes )
    {
    cout << "******************       resistor measurement PASSED !!!!   ******************" << endl;
    cout << "******************     resistor values are stored in EEPROM     **************" << endl << endl;
    }

  }
  else
  {
    cout << "******************       resistor measurement FAILED !!!!   ******************" << endl;
    cout << "************************    aborting PMU verification ************************" << endl << endl;
  }










  
      //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
      /////////////////////////////////////////////  END of RESISTOR CALIBRATION ////////////////////////////////////////
	 //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	 return( result());
}






class allCalTest : public MultiWaveTest
{
public:
   allCalTest() : MultiWaveTest(2000, "run complete calibration") {};

   virtual bool test();
};

static allCalTest allCalTest;



bool allCalTest::test()
{
   dispPassRes = false;
   bool pass=false;

   vm()->resetMeter();


   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************      RUN COMPLETE CALIBRATION            ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;


   doCal=true;

    cout << "running PMU cal       ............................ "<<flush ;
    pass = calPmuTest.run(sig());
    if(pass )   cout << "PASS" << endl;


    cout << "running LF AWG cal    ............................ "<<flush ;
    pass=calLfAwgTest.run(sig());
    if(pass )   cout << "PASS" << endl;

    cout << "running HF AWG cal    ............................ "<<flush ;
    pass=calHfAwgTest.run(sig());
    if(pass )   cout << "PASS" << endl;

    cout << "running LF DIG cal    ............................ "<<flush ;
     pass=calLfAdcTest.run(sig());
    if(pass )   cout << "PASS" << endl;

    cout << "running HF DIG cal    ............................ "<<flush ;
     pass=calHfAdcTest.run(sig());
     if(pass )   cout << "PASS" << endl;


   return( result());
}




//////////////////////////////////////////////////////////////////////////////////////////////
class checkPmuCalibration : public MultiWaveTest
{
public:
   checkPmuCalibration() : MultiWaveTest(3001, "check PMU calibration") {};

   virtual bool test();
};

static checkPmuCalibration checkPmuCalibration;



bool checkPmuCalibration::test()
{
   vm()->resetMeter();


   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************          CHECK PMU  CALIBRATION          ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;

   doCal=false;
   calPmuTest.run(sig());

   return( result());
}


//////////////////////////////////////////////////////////////////////////////////////////////
class checkLfAwgCalibration : public MultiWaveTest
{
public:
   checkLfAwgCalibration() : MultiWaveTest(3002, "check LF AWG calibration") {};

   virtual bool test();
};

static checkLfAwgCalibration checkLfAwgCalibration;



bool checkLfAwgCalibration::test()
{

   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************       CHECK LF AWG  CALIBRATION          ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;

   doCal=false;
   calLfAwgTest.run(sig());

   return( result());
}

//////////////////////////////////////////////////////////////////////////////////////////////
class checkHfAwgCalibration : public MultiWaveTest
{
public:
   checkHfAwgCalibration() : MultiWaveTest(3003, "check HF AWG calibration") {};

   virtual bool test();
};

static checkHfAwgCalibration checkHfAwgCalibration;



bool checkHfAwgCalibration::test()
{

   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************       CHECK HF AWG  CALIBRATION          ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;

   doCal=false;
   calHfAwgTest.run(sig());

   return( result());
}



//////////////////////////////////////////////////////////////////////////////////////////////
class checkLfDigCalibration : public MultiWaveTest
{
public:
   checkLfDigCalibration() : MultiWaveTest(3004, "check LF DIG calibration") {};

   virtual bool test();
};

static checkLfDigCalibration checkLfDigCalibration;



bool checkLfDigCalibration::test()
{
   vm()->resetMeter();


   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************       CHECK LF DIG  CALIBRATION          ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;

   doCal=false;
   calLfAdcTest.run(sig());

   return( result());
}



//////////////////////////////////////////////////////////////////////////////////////////////
class checkHfDigCalibration : public MultiWaveTest
{
public:
   checkHfDigCalibration() : MultiWaveTest(3005, "check HF DIG calibration") {};

   virtual bool test();
};

static checkHfDigCalibration checkHfDigCalibration;



bool checkHfDigCalibration::test()
{

   vm()->resetMeter();

   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************       CHECK HF DIG  CALIBRATION          ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;

   doCal=false;
   calHfAdcTest.run(sig());

   return( result());
}






//////////////////////////////////////////////////////////////////////////////////////////////
class checkAll : public MultiWaveTest
{
public:
   checkAll() : MultiWaveTest(3000, "check complete calibration") {};

   virtual bool test();
};

static checkAll checkAll;



bool checkAll::test()
{
 dispPassRes = false;
  bool pass=false;

   vm()->resetMeter();

   cout << "" << endl<< endl<< endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************       CHECK COMPLETE  CALIBRATION        ******************************" << endl;
   cout << "*******************************************************************************************************" << endl;
   cout << "*******************************************************************************************************" << endl << endl<< endl;

    doCal=false;

    cout << "running PMU cal check      ............................ "<<flush ;
    pass = calPmuTest.run(sig());
    if(pass )   cout << "PASS" << endl;


    cout << "running LF AWG cal check   ............................ "<<flush ;
    pass=calLfAwgTest.run(sig());
    if(pass )   cout << "PASS" << endl;

    cout << "running HF AWG cal check   ............................ "<<flush ;
    pass=calHfAwgTest.run(sig());
    if(pass )   cout << "PASS" << endl;

    cout << "running LF DIG cal check   ............................ "<<flush ;
     pass=calLfAdcTest.run(sig());
    if(pass )   cout << "PASS" << endl;

    cout << "running HF DIG cal check   ............................ "<<flush ;
     pass=calHfAdcTest.run(sig());
     if(pass )   cout << "PASS" << endl;

   return( result());



}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class clearEEPROM : public MultiWaveTest
{
public:
   clearEEPROM() : MultiWaveTest(7000, "erase cal data from EEPROM") {};

   virtual bool test();
};

static clearEEPROM clearEEPROM;

bool clearEEPROM::test()
{
   csc::UINT32 eAdr  = 0;
   csc::UINT32 eData = 0;
   long fails;
    hdr=0;


   for(eAdr = 0;eAdr < 512*4;eAdr++)
   {
      inst()->eeprom()->writeBufferd(sig(),eAdr,0);
   }

   inst()->eeprom()->flushBuffer(sig());

   fails=0;
   for(eAdr = 0;eAdr < 512*4;eAdr++)
   {
      inst()->eeprom()->read(sig(),eAdr ,eData);
      if( eData != 0 )
      {
         fails++;
         cout << "EEPROM fail @"<<eAdr << " = " <<fails << endl;
      }
   }

   displayDcData(channel(),"erase EEPROM",hdr,"data = 0","FAIL",0,0 ,fails,0,0,00,1.0,0,0,0,hdr2,0,module(),slot());

   return( result());
   }    

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class readEEPROM : public MultiWaveTest
{
public:
   readEEPROM() : MultiWaveTest(7001, "EEPROM dump") {};

   virtual bool test();
};

static readEEPROM readEEPROM;

bool readEEPROM::test()
{
   csc::UINT32 storedData[512*4];
   csc::UINT32 eAdr  = 0;
   hdr=0;



   for(eAdr = 0;eAdr < 512*4;eAdr++)
   {
      inst()->eeprom()->read(sig(),eAdr ,storedData[eAdr]);
      cout << "EEPROM data @"<<hex<<eAdr << " = " <<storedData[eAdr] << dec<<endl;
   }

   displayDcData(channel(),"read EEPROM",hdr,"data cnt","",0,512*4 ,eAdr,0,0,00,1.0,0,0,0,hdr2,0,module(),slot());
   return( result());
   }











#if FALSE

//////////////////////////////////////////////////////////////////////////////////////////////
class FXcheckAll : public MultiWaveTest
{
public:
   FXcheckAll() : MultiWaveTest(8000, "FX check all calibrations") {};

   virtual bool test();
};

static FXcheckAll FXcheckAll;



bool FXcheckAll::test()
{
    calLfAdcTest.run(sig());
     calHfAdcTest.run(sig());

   return( result());
}

#endif

