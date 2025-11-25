#include <iostream>
#include <string>
#include <stdlib.h>
#include <cmath>

#include "PhxUtils.h"
#include "DcvPmu.h"


#include <taskMultiWaveCalibrationDiag.h>

#include "TestIDRegistry_chk.h"
#include "testerbus/manager/TesterBusIf.h"

static const int autoIncr_mw = -10;
static const int idStep_mw   = -autoIncr_mw;
static const double extra_wait = 0.002;

#define	VERSION			    	1
#define	ADC_DAC_DELAY_CAL		1
#define	DUMP_LF_ADC_REG			0

#define REAL_MACHINE_MODE 1

using namespace LTXC;
using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace multiwave;
using namespace multiwave::alarm;

using namespace multiwave::cal;
using namespace multiwave::eeprom;

bool useDMM=true;


void MultiWaveCalPmu::registerTask()
{
}

void MultiWaveCalPmu::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
}

bool MultiWaveCalPmu::test()
{
   const char *testName = "Calibrate PMU";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);

   return doTest(true);
}

void MultiWaveTestPmu::registerTask()
{
}

void MultiWaveTestPmu::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
}

bool MultiWaveTestPmu::test()
{
   const char *testName = "Verify PMU";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   return doTest(false);
}

double MultiWaveDoPmu::adjustPmuFIoffset(signed int loopSignal, double iRange, double resValue  )
{
   signed int forceLsb=0,measLsb=0;
   signed int loopCnt=0;
   double voltage,realCurrent=1E6;
   double resolution = iRange / 0x8000; // 1 << 15
   double pmuRes=1E12;

   while (loopCnt < 2 &&  ( fabs(realCurrent)>resolution || fabs(realCurrent-pmuRes )>resolution) )
   {
      // write default's to register
      inst()->pmu()->setIForce(loopSignal,0.0 uA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );

      inst()->pmu()->trigger(loopSignal);
      voltage= measDMM( 0);
      inst()->pmu()->getMeasValueI(loopSignal,pmuRes);

      // vmeas offset - internal measurement - value after initialization
      realCurrent= voltage / resValue;
      forceLsb += (signed int)round( -realCurrent/resolution );
      measLsb += (signed int)round( -(realCurrent-pmuRes)/resolution );
      inst()->pmu()->setForceOffset(loopSignal , forceLsb );
      inst()->pmu()->setMeasOffset(loopSignal ,  measLsb ); 				    // write cal_vmeas_offset to register

      loopCnt++;
   }
   return(realCurrent );
}

/////////////////////////////////////////////////////////////////////////////////////////////
double MultiWaveDoPmu::adjustPmuFIgain(signed int loopSignal, double iRange, double resValue  )
{

   signed int forceLsb=0,measLsb=0;
   signed int loopCnt=0;
   double voltage,realCurrent=1E6;
   double resolution = iRange / 0x8000; // 1 << 15
   double pmuRes=1E12;

   while (loopCnt < 2 &&  ( fabs(realCurrent-iRange )>resolution || fabs(realCurrent-pmuRes )>resolution) )
   {
      inst()->pmu()->setForceGain(loopSignal , forceLsb ); 		                     // write default's to register
      inst()->pmu()->setMeasGain(loopSignal , measLsb ); 		                     // write default's to register
      inst()->pmu()->setIForce(loopSignal, iRange ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );

      inst()->pmu()->trigger(loopSignal);
      voltage= measDMM( 0);
      inst()->pmu()->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / resValue;
      forceLsb += (signed int)round( -(realCurrent-iRange)/resolution );
      measLsb += (signed int)round( (realCurrent-pmuRes)/resolution );
      inst()->pmu()->setForceGain(loopSignal , forceLsb ); 		                     // write default's to register
      inst()->pmu()->setMeasGain(loopSignal , measLsb ); 		                     // write default's to register

      loopCnt++;
   }
   return(realCurrent );
}


bool MultiWaveDoPmu::doTest(bool doCal)
{

   double    realCurrent,  voltage;
   double   currRanges[]={25.0 mA , 2.0 mA , 200.0 uA,20 uA,2 uA};
   double   iRange;
   signed int  n,mult;
   double   fset,pClamp,nClamp;
   int  gainInit;
   //signed int  signal;
   double  waitDMMReady = 0;
   double results[8], offset, measOffset, gain, measGain, pmuRes;
   double resolution          = 20.0        / 65535.0;
   int    chan_testId;
   int    ml_testId;
   int    testIdIf;
   int    testId = 0;
   //csc::UINT32	brdVersion = inst()->getBoardVersion(sig());

   std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());


   bool dispPassRes = true;	// marten
   bool localFail;

   signed int lsbs;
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
   //bool failed;
   CSC::DMD::CSCMuxPath calConnection;


   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;

   cal::sense_t calSense[]={cal::CAL_PMU_DAC1_SENSE, cal::CAL_PMU_ADC1_SENSE,
			    cal::CAL_PMU_DAC2_SENSE, cal::CAL_PMU_ADC2_SENSE,
			    cal::CAL_PMU_DAC3_SENSE,cal::CAL_PMU_ADC3_SENSE,
			    cal::CAL_PMU_DAC4_SENSE, cal::CAL_PMU_ADC4_SENSE,
			    cal::CAL_OPEN};

    if (DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar) == false)
    {
        m_extAcLoopBackPar = 0;
    }

    if(m_extAcLoopBackPar )
    {
      calConnection =MUX_SINGLE_P;
    }
    else
    {
      calConnection =MUX_LOOP_BACK_P;
    }

   //cout << "Mainsignal is " << hex << sig() << endl;

   pmu = inst()->pmu();
   mux = inst()->mux();
#  if REAL_MACHINE_MODE
   vm()->resetMeter();
   vm()->clrError();
#  endif
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);


#if (0)
   if( doCal)	// CWLEE
   {
    	ACP_LOOP;
		for (unsigned int k = 0; k < 512 * 4; k++ )
		{
				inst()->eeprom()->writeBufferd(loopSignal, k, 0uL);
		}
		inst()->eeprom()->flushBuffer(loopSignal);
    	LOOP_END;
   }
#endif

   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   ////////////////////////////////////////////   CAL_RESISTOR CALIBRATION /////////////////////////////////////////
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

   if( dispPassRes )
   {
      m_dlog->DLogTestMessage(0,"\n");
      m_dlog->DLogTestMessage(0,"****************************************************************************");
      m_dlog->DLogTestMessage(0,"*****************          RESISTOR CALIBRATION            *****************");
      m_dlog->DLogTestMessage(0,"****************************************************************************\n\n");
   }

   sprintf(testName,"CAL Resistor");


   if (testerType == "PHX")
   {
	  int					gpmu_slot;

	  double	fi[]       = {  400.0e-9, 4.0e-6};
	  double	wri[]	   = { 100.0e-3, 10.0e-3}; // Rise time waiting period
	  double	wfi[]	   = {  10.0e-3, 1.0e-3}; // Fall time waiting period
      eVrng   dvm_vrange[] = { hundredMiliVolt, oneVolt };

	  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	  int module;
	  translator.systemSlot2physicalCageSlot(slot(), module);
	  gpmu_slot = translator.physicalCageSlot2systemSlot(module, 30);

   	  ML_BEGIN;
      localFail = false;

	  for (int rng = 0; rng < 2; rng++)
	  {
		double	rReading;
		double	vReading;
		double	offsetReading;
		double	iMeas;

	    g_pmu->init(gpmu_slot);

		// Connect 80K Ohm reference resistor
		PhxUtils::PhxWriteReg(0x420, gpmu_slot, 2, 0x2000);
		// Close the relays to DMM
		// Relays K1, K2, K3, K45 and K46
		PhxUtils::controlDVMRelays(gpmu_slot, true);
		// Close the relays to ref resistors
		// Relays K18, K20, K21, K50 and K51
		PhxUtils::controlRefMuxRelays(gpmu_slot, true);
		vm()->confResRng(hundredKOhm, 1);

        // Since DmdBus_waitSecDly() does not have concept of gpmu_slot number,
        // we use the target mwave slot instead to pass to the waiting 
        // function. We actually break the accuracy of the time delay due to 
        // compromise, we on purpose to double the waiting period in case faster
        // CPU hooked on the tester in the future.
		PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  0.002 ); // 2 milli seconds

		// Close state: K1, K46, K3, K2, K45, K21, K20, K50, K18, K51
	    vm()->readMeter(rReading);

		// Open the relays to DMM
		PhxUtils::controlDVMRelays(gpmu_slot, false);
		// Close DMM measure voltage connections
		// Relays K27, K41 and K44
		PhxUtils::controlDvmMVRelay(gpmu_slot, true);

		// Close K1
		PhxUtils::controlK1Relay(gpmu_slot, true);

		vm()->confVoltRng(dvm_vrange[rng], 1);
		vm()->setInputImpedance(10.0e+9);
    	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  0.001 ); // 1 milli seconds

		// Close state: K1, K41, K44, K21, K20, K50, K18, K51, K27
		vm()->readMeter(offsetReading);

		g_pmu->force(gpmu_slot, 1, 6.0, 16.0, fi[rng], 10.0e-6,  DcvPmu::ForceCurrent);
	  	g_pmu->close_relay_cal_bus(gpmu_slot, 1);

		// Open K47, K5 and K16
		PhxUtils::controlK47K5Rlay(gpmu_slot, false);
		PhxUtils::controlK16Relay(gpmu_slot, false);
    	PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  0.002 ); // 2 milli seconds

		g_pmu->gate_on(gpmu_slot, 1);
    	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  0.002 ); // 2 milli seconds
		// Close state: K1, K41, K44, K21, K20, K50, K18, K51, K27, K17, S_VHS_I, S_VHF_I
		vm()->readMeter(vReading);

	    g_pmu->gate_off(gpmu_slot, 1);
   	    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  0.002 ); // 2 milli seconds

	  	g_pmu->open_relay_cal_bus(gpmu_slot, 1);
		vm()->setInputImpedance(10.0e+6);

		vReading -= offsetReading;
		iMeas = vReading / rReading;

		//*********************************************
		// Measure the voltage drop of 10M/1M Ohms resistor
		//*********************************************
		PhxUtils::controlRefMuxRelays(gpmu_slot, false);

		// Connect 4-wire to DMM
        inst()->connectDMM(slot(), dmm::RMEAS_KELVIN);

		// Open DVM relays, K41 ,K44 and K27 stay close.
		PhxUtils::controlDVMRelays(gpmu_slot, false);
		// Close K1
		PhxUtils::controlK1Relay(gpmu_slot, true);

		// Close state: K1, K41, K44, K27

		if (rng == 0)
		{
        	inst()->connectCALRes(slot(),cal::R10M);
		}
		else
		{
        	inst()->connectCALRes(slot(),cal::R1M);
		}
		vm()->confVoltRng(tenVolt, 2);
		vm()->setInputImpedance(10.0e+9);
		g_pmu->force(gpmu_slot, 1, 6.0, 16.0, fi[rng], 10.0e-6,  DcvPmu::ForceCurrent);
	  	g_pmu->close_relay_cal_bus(gpmu_slot, 1);
		PhxUtils::controlK47K5Rlay(gpmu_slot, false);
   	        PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  0.002 ); // 2 milli seconds

		g_pmu->gate_on(gpmu_slot, 1);
    	PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), wri[rng]); // Rise time wait 100ms for 10M & 10ms for 1M

		// Close state: K1, K41, K44, K27, K16, K17, S_VHS_I, SVHF_I
		vm()->readMeter(vReading);

	    g_pmu->gate_off(gpmu_slot, 1);
   	    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  wfi[rng]); // Fall time wait 10ms for 10M & 1ms for 1M

		vm()->setInputImpedance(10.0e+6);
	  	g_pmu->open_relay_cal_bus(gpmu_slot, 1);
    	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  0.002 ); // 2 milli seconds

		// Open 4-wire to DMM
        inst()->connectDMM(slot(), dmm::OPEN);

	    g_pmu->init(gpmu_slot);

        resistor = vReading / iMeas;

		if (rng == 0)
		{
           trueResValue10M = resistor;
           localFail+=displayDcDataOSI(testId,0,testName," 10MOhm",U_Ohms,10000000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
		}
		else
		{
           trueResValue1M = resistor;
           localFail+=displayDcDataOSI(testId,0,testName," 1MOhm",U_Ohms,1000000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
		}
        testId += idStep_mw;
	  }

      ML_END(localFail);

#  	  if REAL_MACHINE_MODE
	  vm()->dmdInit();
      vm()->dmdFResConfig();						// auf R configuration
      vm()->setNPLC(FRes, 10);
#     endif
      inst()->connectDMM(slot(), dmm::RMEAS_KELVIN);
   }
   else
   {
#  	  if REAL_MACHINE_MODE
      vm()->dmdFResConfig();						// auf R configuration
      vm()->setNPLC(FRes, 10);
#     endif
      inst()->connectDMM(slot(), dmm::RMEAS_KELVIN);

   	  ML_BEGIN;
      localFail = false;

      inst()->connectCALRes(slot(),cal::R10M);
#     if REAL_MACHINE_MODE
      vm()->setResRng(10e6);
#     endif
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      resistor = measDMM(waitDMMReady);
      trueResValue10M=resistor;
      localFail+=displayDcDataOSI(testId,0,testName," 10MOhm",U_Ohms,10000000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
      testId += idStep_mw;


      inst()->connectCALRes(slot(),cal::R1M);
#     if REAL_MACHINE_MODE
      vm()->setResRng(1e6);
#     endif
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
#     if REAL_MACHINE_MODE
      resistor = vm()->measRes();
#     endif
      resistor = measDMM(waitDMMReady);
      trueResValue1M=resistor;
      localFail+=displayDcDataOSI(testId,0,testName," 1MOhm",U_Ohms,1000000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
      testId += idStep_mw;
      ML_END(localFail);
   }

   ML_BEGIN;
   localFail = false;

   inst()->connectCALRes(slot(),cal::R500k);
#  if REAL_MACHINE_MODE
   vm()->setResRng(600e3);
#  endif
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   resistor = measDMM(waitDMMReady);
   trueResValue500k=resistor;
   localFail+=displayDcDataOSI(testId,0,testName," 500kOhm",U_Ohms,500000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   testId += idStep_mw;

   inst()->connectCALRes(slot(),cal::R50k);
#  if REAL_MACHINE_MODE
   vm()->setResRng(60e3);
#  endif
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   resistor = measDMM(waitDMMReady);
   trueResValue50k=resistor;
   localFail+=displayDcDataOSI(testId,0,testName," 50kOhm",U_Ohms,50000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   testId += idStep_mw;

   inst()->connectCALRes(slot(),cal::R5k);
#  if REAL_MACHINE_MODE
   vm()->setResRng(6000);
#  endif
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   resistor = measDMM(waitDMMReady);
   trueResValue5k=resistor;
   localFail+=displayDcDataOSI(testId,0,testName," 5kOhm",U_Ohms,5000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   testId += idStep_mw;

   inst()->connectCALRes(slot(),cal::R500R);
#  if REAL_MACHINE_MODE
   vm()->setResRng(600);
#  endif
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   resistor = measDMM(waitDMMReady);
   trueResValue500R=resistor;
   localFail+=displayDcDataOSI(testId,0,testName," 500Ohm",U_Ohms,500,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   testId += idStep_mw;

   inst()->connectCALRes(slot(),cal::R200R);
#  if REAL_MACHINE_MODE
   vm()->setResRng(300);
#  endif
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   resistor = measDMM(waitDMMReady);
   trueResValue200R=resistor;
   localFail+=displayDcDataOSI(testId,0,testName," 200Ohm",U_Ohms,200,resistor,100,100,10 mOhm,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   testId += idStep_mw;

   ML_END(localFail);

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
	    m_dlog->DLogTestMessage(0,"******************       resistor measurement PASSED !!!!   ******************");
	    m_dlog->DLogTestMessage(0,"******************     resistor values are stored in EEPROM     **************\n\n");
	 }

      }
      else
      {
	 m_dlog->DLogTestMessage(0,"******************       resistor measurement FAILED !!!!   ******************");
	 m_dlog->DLogTestMessage(0,"************************    aborting PMU calibration ************************\n\n");
      }
   }


   if( ! result())
   {
      m_dlog->DLogTestMessage(0,"******************       resistor measurement FAILED !!!!   ******************");
      m_dlog->DLogTestMessage(0,"************************    aborting PMU verification ************************\n\n");
   }

   inst()->connectDMM(slot(), dmm::OPEN);
   inst()->connectCALRes(slot(),cal::ROPEN );




   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   ////////////////////////////////////////////  PMU CALIBRATION //////////////////////////////////////////////////////////////
   //////////////////////////////    FORCE VOLTAGE & MEAS VOLTAGE    /////////////////////////////////////////////
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


   if( doCal && dispPassRes)
   {
      m_dlog->DLogTestMessage(0,"\n\n\n");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************          PMU  CALIBRATION                ******************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************\n\n\n");
   }

#  if REAL_MACHINE_MODE
   vm()->dmdVoltConfig();						// auf Vmeas configuration
#  endif
   inst()->connectDMM(slot(), dmm::VMEAS_CALP);

  chan_testId = testId + idStep_mw * 3;
  CH_LOOP;

   mult = 100;
   pClamp=15.0 V;
   nClamp = -5.0 V;

   n=0;
   pmu->setVForce(sig(),0 V,14 V);
   pmu->setIForce(sig(),0 mA,currRanges[n] );  		   // dummy to setup current ranges
   pmu->setForceMode(sig(),VFVM );
   pmu->setMultiple(sig(),  2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
   pmu->setVClampPositive(sig(),15 V) ;
   pmu->setVClampNegative(sig(),- 5 V) ;
   pmu->setVMeasRange(sig(),14);

   pmu->linkFS(sig(),  true );
   pmu->turnOn(sig());


   mux->connect(loopSignal  , PMU_PATH , calConnection);


   ////////////////////////////////  PMU_Calibration;  VOffset  & VMeasOffset @15V      /////////////////////////////////////////////////////////

   sprintf(testName,"Cal PMU FV/MV");

   fset = 5;
   pmu->setVForce(loopSignal,fset,14 V);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   setDMMVoltMode(fset , 0, 1, waitDMMReady);
   mux->connect(loopSignal , CAL_BUS , MUX_SINGLE_P);

   ml_testId = chan_testId;
   ML_BEGIN;
  localFail = false;
  testIdIf = ml_testId;
   if( doCal )
   {

      pmu->setMeasGain(loopSignal, 0 );   				// init  register; only for actual setup
      pmu->setMeasOffset(loopSignal, 0 ); 				// but for all in cmask enabled CH's

      pmu->setForceGain(loopSignal, 0 );
      pmu->setForceOffset(loopSignal, 0 );

      pmu->setVForce(loopSignal,fset,14 V);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );


      pmu->trigger(loopSignal);
      results[mw_chIdx]= measDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization
      pmu->getMeasValueV(loopSignal,pmuRes);					// vmeas offset - internal measurement - value after initialization

      offset = fset - results[mw_chIdx];
      localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"FV R=15V V=5V init",U_V,5,results[mw_chIdx],100,100,100.0 mV,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      lsbs = (signed int)round( offset / resolution );
      pmu->setForceOffset(loopSignal , lsbs ); 		                     // write cal_offset to register

      ////////////    cal vmeas offset  ////////////
      measOffset = results[mw_chIdx]-pmuRes  ;
      localFail+=displayDcDataOSI(testIdIf+idStep_mw,mw_chIdx,testName,"MV R=15V V=5V init ",U_V,5,pmuRes,100,100,100.0 mV,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      lsbs = (signed int)round( measOffset / resolution );
      pmu->setMeasOffset(loopSignal , lsbs ); 				    // write cal_vmeas_offset to register

   }


   //////////    calibrated measurement  /////////////
   pmu->setVForce(loopSignal,fset,14 V);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(loopSignal);
   results[mw_chIdx]= measDMM(waitDMMReady);
   pmu->getMeasValueV(loopSignal,pmuRes);

   localFail+=displayDcDataOSI(testIdIf+2*idStep_mw,mw_chIdx,testName,"FV R=15V V=5V cal check",U_V,5,results[mw_chIdx],100,100,10.0 mV,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+3*idStep_mw,mw_chIdx,testName,"MV R=15V V=5V cal check",U_V,5,pmuRes,             100,100,10.0 mV,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   ML_END(localFail);
   mux->connect(loopSignal , CAL_BUS , MUX_DISCONNECT);


   ////////////////////////////////  End of PMU_Calibration;  VOffset  & VMeasOffset      ////////////////////////////////////////////////////////



   //////////////////////////////// PMU_Calibration; VGain &VMeasGain @ +14V       ///////////////////////////////////////////////////////

   fset = 14;
   pmu->setVForce(loopSignal,fset,14 V);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   setDMMVoltMode(fset , 0, 1, waitDMMReady);

   mux->connect(loopSignal , CAL_BUS , MUX_SINGLE_P);

   ml_testId = chan_testId + idStep_mw * 5;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal )
   {
      pmu->trigger(loopSignal);
      results[mw_chIdx]= measDMM(waitDMMReady);	   				  // force voltage gain - measurement via DMM - value after initialization
      pmu->getMeasValueV(loopSignal,pmuRes);			  				 // vmeas gain - internal measurement - value after initialization
      gain = fset - results[mw_chIdx];
      localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"FV R=15V V=14V init",U_V,14,results[mw_chIdx],100,100,100.0 mV,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      lsbs = (signed int)round( gain / resolution );
      pmu->setForceGain(loopSignal , lsbs ); 		      				      // write cal_gain to register


      //////////   cal vmeas gain  ////////////

      measGain = results[mw_chIdx]-pmuRes  ;
      localFail+=displayDcDataOSI(testIdIf+idStep_mw,mw_chIdx,testName,"MV R=15V V=14V init",U_V,14,pmuRes,100,100,100.0 mV,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      lsbs = (signed int)round( measGain / resolution );
      pmu->setMeasGain(loopSignal , lsbs ); 		    					// write cal_vmeas_gain to register

      pmu->getMeasGain(loopSignal , gainInit );

   }

   //////////// calibrated measurement ///////////

   pmu->setVForce(loopSignal,fset,14 V);			// +14V
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(loopSignal);
   results[mw_chIdx]= measDMM(waitDMMReady);
   pmu->getMeasValueV(loopSignal,pmuRes);
   localFail+=displayDcDataOSI(testIdIf+idStep_mw*2,mw_chIdx,testName,"FV R=15V V=14V cal check",U_V,14,results[mw_chIdx],100,100,20.0 mV,0.0,0,0,1,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+idStep_mw*3,mw_chIdx,testName,"MV R=15V V=14V cal check",U_V,14,pmuRes,              100,100,20.0 mV,0.0,0,0,1,1,DiagSupportLib::GetSlotNumber());


   fset = 0 V;
   pmu->setVForce(loopSignal,fset,14 V);			// +14V
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(loopSignal);
   results[mw_chIdx]= measDMM(waitDMMReady);
   pmu->getMeasValueV(loopSignal,pmuRes);
   localFail+=displayDcDataOSI(testIdIf+idStep_mw*4,mw_chIdx,testName,"FV R=15V V=0V cal check",U_V,0,results[mw_chIdx],100,100,20.0 mV,0.0,0,0,1,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+idStep_mw*5,mw_chIdx,testName,"MV R=15V V=0V cal check",U_V,0,pmuRes,              100,100,20.0 mV,0.0,0,0,1,1,DiagSupportLib::GetSlotNumber());


   fset = -4 V;
   pmu->setVForce(loopSignal,fset,14 V);			// +14V
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   pmu->trigger(loopSignal);
   results[mw_chIdx]= measDMM(waitDMMReady);
   pmu->getMeasValueV(loopSignal,pmuRes);
   localFail+=displayDcDataOSI(testIdIf+idStep_mw*6,mw_chIdx,testName,"FV R=15V V=-4V cal check",U_V,-4,results[mw_chIdx],100,100,20.0 mV,0.0,0,0,1,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+idStep_mw*7,mw_chIdx,testName,"MV R=15V V==4V cal check",U_V,-4,pmuRes,              100,100,20.0 mV,0.0,0,0,1,1,DiagSupportLib::GetSlotNumber());

   ML_END(localFail);

   pmu->setVForce(loopSignal,0 ,14 V);			// +14V

   //////////////////////////////////   End PMU_Calibration; VGain &VMeasGain @ +14V  -  one Channel ////////////////////////////////////

  pmu->setVForce(loopSignal,0 ,14 V);			// +14V

   //////////////////////////////////   End PMU_Calibration; VGain &VMeasGain @ +14V  -  one Channel ////////////////////////////////////



   //////////////////////////////////   start PMU_Calibration; clamp gain + offset  -  one Channel ////////////////////////////////////

  double  gain;
  double v1,v2, offset;

   sprintf(testName,"Cal PMU Clamp");

  if( doCal )
   {

      pmu->setClampGainN(loopSignal, 0 );   				// init  register; only for actual setup
      pmu->setClampGainP(loopSignal, 0 );   				// init  register; only for actual setup
      pmu->setClampOffsetN(loopSignal, 0 );   				// init  register; only for actual setup
      pmu->setClampOffsetP(loopSignal, 0 );   				// init  register; only for actual setup
   }
   pClamp=14.0 V;
   nClamp = -4.0 V;

   pmu->setVClampPositive(sig(),pClamp) ;
   pmu->setVClampNegative(sig(),nClamp) ;
   pmu->setForceMode(sig(),IFIM);

   pmu->setIForce(sig(),1 mA,1 mA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );


   ////////////////////    offset clamp P   //////////////

   ml_testId = chan_testId + idStep_mw * 15;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal )
   {
   pmu->setVClampPositive(sig(),5 V) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   v2  = measDMM(waitDMMReady);
   offset = 5 - v2 ;
   localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"clamp P offset init",U_V, 0.0 V ,offset ,100,100, 150 mV   ,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   lsbs = (signed int)round( offset / resolution );
   pmu->setClampOffsetP(loopSignal , lsbs );
   }
   pmu->setVClampPositive(sig(),5 V) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   v2  = measDMM(waitDMMReady);
   offset = 5 - v2 ;
   localFail+=displayDcDataOSI(testIdIf+idStep_mw,mw_chIdx,testName,"clamp P offset cal check",U_V, 0.0 V ,offset ,100,100, 100 mV   ,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   ML_END(localFail);

   ////////////////////    gain clamp P   //////////////

   ml_testId = chan_testId + idStep_mw * 20;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal )
   {
   pmu->setVClampPositive(sig(),14 V) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   v1  = measDMM(waitDMMReady);
   localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"clamp P gain init",U_V, 14.0 V , v1   ,100,100, 100 mV   ,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   lsbs = (signed int)round( ( 14.0 V - v1 ) / resolution * 10.0 / 9.0 );
   pmu->setClampGainP(loopSignal , lsbs );
   }
   pmu->setVClampPositive(sig(),14 V) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   v1  = measDMM(waitDMMReady);
   localFail+=displayDcDataOSI(testIdIf+idStep_mw,mw_chIdx,testName,"clamp P gain cal check",U_V, 14.0 V , v1   ,100,100, 100 mV   ,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   ML_END(localFail);


   pmu->setIForce(sig(),-1 mA,1 mA );  // dummy to setup current ranges
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );


   ////////////////////    offset clamp N   //////////////

   ml_testId = chan_testId + idStep_mw * 24;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal )
   {
    pmu->setVClampNegative(sig(), -0.1 V) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   v1  = measDMM(waitDMMReady);

   pmu->setVClampNegative(sig(), -4.1 V) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   v2  = measDMM(waitDMMReady);

   gain = (v1 - v2 ) / 4.0;
   offset = ( ( 9.1  ) * gain ) + v2;
   offset =  offset-5  ;
   localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"clamp N offset init",U_V, 0.0 V ,offset ,100,100, 150 mV   ,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   lsbs = (signed int)round( -offset / resolution );
   pmu->setClampOffsetN(loopSignal , lsbs );
  }
   pmu->setVClampNegative(sig(), -0.1 V) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   v1  = measDMM(waitDMMReady);

   pmu->setVClampNegative(sig(), -4.1 V) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   v2  = measDMM(waitDMMReady);

   gain = (v1 - v2 ) / 4.0;
   offset = ( ( 9.1  ) * gain ) + v2;
   offset =  offset-5  ;
   localFail+=displayDcDataOSI(testIdIf+idStep_mw,mw_chIdx,testName,"clamp N offset cal check",U_V, 0.0 V ,offset ,100,100, 100 mV  ,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   ML_END(localFail);


   ////////////////////    gain clamp N   //////////////

   ml_testId = chan_testId + idStep_mw * 28;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal )
   {
      pmu->setVClampNegative(sig(),-4 V) ;
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
      v1  = measDMM(waitDMMReady);
      localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"clamp N gain init",U_V, -4.0 V , v1   ,100,100, 100 mV   ,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

      lsbs = (signed int)round( -( -4.0 V - v1 ) / resolution );
      pmu->setClampGainN(loopSignal , lsbs );
   }
   pmu->setVClampNegative(sig(),-4 V) ;
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
   v1  = measDMM(waitDMMReady);
   localFail+=displayDcDataOSI(testIdIf+idStep_mw,mw_chIdx,testName,"clamp N gain cal check",U_V, -4.0 V , v1   ,100,100,100 mV   ,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   ML_END(localFail);


   pmu->setIForce(sig(),0 mA,1 mA );  // dummy to setup current ranges
  pmu->setVClampPositive(sig(),15) ;
   pmu->setVClampNegative(sig(),-5) ;

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );




   mux->connect(loopSignal , CAL_BUS ,  MUX_DISCONNECT);
   mux->connect(loopSignal , PMU_PATH , MUX_DISCONNECT);


   LOOP_END;
   ////////////////////////////////////  END of LOOP Force & Meas Voltage Calibration   ////////////////////////////////////////////////

   fset = 0;
   pmu->setVForce(sig(),fset,14 V);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );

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

   pmu->setVForce(sig(),0 V,14 V);
   pmu->setIForce(sig(),0 mA,1 mA );  // dummy to setup current ranges
   pmu->setMultiple(sig(),  2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
   pmu->setVClampPositive(sig(),pClamp) ;
   pmu->setVClampNegative(sig(),nClamp) ;
   pmu->linkFS(sig(),  true );
   /* pmu->turnOn(sig());  */





   ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   ////////////////////////////////////////////  IFIM  mode tests - Cal IF    ///////////////////////////
   //////////////////////////////////////////////////////////////////////////////////////////////////////////////

   inst()->connectCALRes(slot(),cal::ROPEN );
   inst()->connectCALSense(slot(), cal::CAL_OPEN);

#if REAL_MACHINE_MODE
   vm()->resetMeter();					            					//necessary for 1st run - otherwise 'ERROR' on DMM-Display !!!
#endif
   inst()->connectDMM(slot(), dmm::VMEAS_RSENSE);

   pmu->setVForce(sig(),0 V ,14 V);
   pmu->setIForce(sig(),0.0 mA ,25 mA);
   pmu->setForceMode(sig(),IFIM);

   sprintf(testName,"Cal PMU FI/MI");

   //////////////////////////////////////////////////////////////////////////////////////////////////////////
   chan_testId = testId + idStep_mw * 50;
   CH_LOOP;



   mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
   mux->connect(loopSignal  , CAL_BUS , MUX_SINGLE_P);
   inst()->connectCALSense(slot(), calSense[mw_chIdx]);

   pmu->turnOn(loopSignal);


   ////////////////////////   2uA - Range ////////////////////////
   fset=10.2;
   iRange = 2 uA;
   inst()->connectCALRes(slot(),cal::R1M );
   setDMMVoltMode(fset , 0, 1, waitDMMReady);
   pmu->setForceMode(loopSignal,IFIM);
   pmu->linkFS(loopSignal,  false );

   pmu->setIForce(loopSignal,0.0 uA ,iRange);

   ml_testId = chan_testId;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal)
   {
      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue1M;
      localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"FI R=  2uA I= 0uA @1M init",U_uA,0 uA,realCurrent,100,100,0.1 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+idStep_mw,mw_chIdx,testName,"MI R=  2uA I= 0uA @1M init",U_uA,0 uA,pmuRes,100,100,0.1 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue1M  );

      pmu->setIForce(loopSignal,2.0 uA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue1M;
      localFail+=displayDcDataOSI(testIdIf+2*idStep_mw,mw_chIdx,testName,"FI R=  2uA I= 2uA @1M init",      U_uA,2 uA,realCurrent,100,100,0.1 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+3*idStep_mw,mw_chIdx,testName,"MI R=  2uA I= 2uA @1M init",      U_uA,2 uA,pmuRes,100,100,0.1 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue1M  );
   }

   ////////////// verify calibration

   pmu->setIForce(loopSignal,0.0 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue1M;
   localFail+=displayDcDataOSI(testIdIf+4*idStep_mw,mw_chIdx,testName,"FI R=  2uA cal check  0",U_uA,0 uA,realCurrent,100,100,0.01 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+5*idStep_mw,mw_chIdx,testName,"MI R=  2uA cal check  0",U_uA,0 uA,pmuRes,100,100,0.01 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,2.0 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue1M;
   localFail+=displayDcDataOSI(testIdIf+6*idStep_mw,mw_chIdx,testName,"FI R=  2uA cal check +FS",U_uA,2 uA,realCurrent,100,100,0.012 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+7*idStep_mw,mw_chIdx,testName,"MI R=  2uA cal check +FS",U_uA,2 uA,pmuRes,100,100,0.012 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,-0.8 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue1M;
   localFail+=displayDcDataOSI(testIdIf+8*idStep_mw,mw_chIdx,testName,"FI R=  2uA cal check -FS",U_uA,-0.8 uA,realCurrent,100,100,0.0108 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+9*idStep_mw,mw_chIdx,testName,"MI R=  2uA cal check -FS",U_uA,-0.8 uA,pmuRes,100,100,0.0108 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);

   ML_END(localFail);


   //////////////////////// 20uA - Range ////////////////////////
   iRange = 20 uA;
   inst()->connectCALRes(slot(),cal::R500k);
   setDMMVoltMode(fset , 0, 1, waitDMMReady);
   pmu->linkFS(loopSignal,  false );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);

   ml_testId = chan_testId + idStep_mw * 15;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal)
   {

      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue500k;
      localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"FI R= 20uA I= 0uA @500k init",U_uA,0 uA,realCurrent,100,100,0.5 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+2*idStep_mw,mw_chIdx,testName,"MI R= 20uA I= 0uA @500k init",U_uA,0 uA,pmuRes,100,100,0.5 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue500k  );

      pmu->setIForce(loopSignal,20.0 uA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue500k;
      localFail+=displayDcDataOSI(testIdIf+3*idStep_mw,mw_chIdx,testName,"FI R= 20uA I=20uA @500k init",U_uA,20 uA,realCurrent,100,100,0.5 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+4*idStep_mw,mw_chIdx,testName,"MI R= 20uA I=20uA @500k init",U_uA,20 uA,pmuRes,100,100,0.5 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue500k  );
   }

   ////////////// verify calibration


   pmu->setIForce(loopSignal,0.0 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500k;
   localFail+=displayDcDataOSI(testIdIf+5*idStep_mw,mw_chIdx,testName,"FI R= 20uA cal check  0",U_uA,0 uA,realCurrent,100,100,0.10 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+6*idStep_mw,mw_chIdx,testName,"MI R= 20uA cal check  0",U_uA,0 uA,pmuRes,100,100,0.10 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,20.0 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500k;
   localFail+=displayDcDataOSI(testIdIf+7*idStep_mw,mw_chIdx,testName,"FI R= 20uA cal check +FS",U_uA,20 uA,realCurrent,100,100,0.12 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+8*idStep_mw,mw_chIdx,testName,"MI R= 20uA cal check +FS",U_uA,20 uA,pmuRes,100,100,0.12 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,-8.0 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500k;
   localFail+=displayDcDataOSI(testIdIf+9*idStep_mw,mw_chIdx,testName,"FI R= 20uA cal check -FS",U_uA,-8 uA,realCurrent,100,100,0.108 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+10*idStep_mw,mw_chIdx,testName,"MI R= 20uA cal check -FS",U_uA,-8 uA,pmuRes,100,100,0.108 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);

   ML_END(localFail);


   //////////////////////// 200uA - Range ////////////////////////
   iRange = 200 uA;
   inst()->connectCALRes(slot(),cal::R50k);
   setDMMVoltMode(fset , 0, 1, waitDMMReady);
   pmu->linkFS(loopSignal,  false );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);

   ml_testId = chan_testId + idStep_mw * 30;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal)
   {
      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue50k;
      localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"FI R=200uA I=  0uA @50k init",U_uA,0 uA,realCurrent,100,100,5 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+2*idStep_mw,mw_chIdx,testName,"MI R=200uA I=  0uA @50k init",U_uA,0 uA,pmuRes,100,100,5 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue50k  );

      pmu->setIForce(loopSignal,200.0 uA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue50k;
      localFail+=displayDcDataOSI(testIdIf+3*idStep_mw,mw_chIdx,testName,"FI R=200uA I=200uA @50k init",U_uA,200 uA,realCurrent,100,100,5 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+4*idStep_mw,mw_chIdx,testName,"MI R=200uA I=200uA @50k init",U_uA,200 uA,pmuRes,100,100,5 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue50k  );  pmu->setIForce(loopSignal,0.0 uA ,iRange);
   }

   ////////////// verify calibration


   pmu->setIForce(loopSignal,0.0 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue50k;
   localFail+=displayDcDataOSI(testIdIf+idStep_mw*5,mw_chIdx,testName,"FI R=200uA cal check  0",U_uA,0 uA,realCurrent,100,100,1 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+6*idStep_mw,mw_chIdx,testName,"MI R=200uA cal check  0",U_uA,0 uA,pmuRes,100,100,1 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,200.0 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue50k;
   localFail+=displayDcDataOSI(testIdIf+7*idStep_mw,mw_chIdx,testName,"FI R=200uA cal check +FS",U_uA,200 uA,realCurrent,100,100,1.2 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+8*idStep_mw,mw_chIdx,testName,"MI R=200uA cal check +FS",U_uA,200 uA,pmuRes,100,100,1.2 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,-80 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue50k;
   localFail+=displayDcDataOSI(testIdIf+9*idStep_mw,mw_chIdx,testName,"FI R=200uA cal check -FS",U_uA,-80 uA,realCurrent,100,100,1.08 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+10*idStep_mw,mw_chIdx,testName,"MI R=200uA cal check -FS",U_uA,-80 uA,pmuRes,100,100,1.08 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);

   ML_END(localFail);


   //////////////////////// 2mA - Range ////////////////////////
   iRange = 2 mA;
   inst()->connectCALRes(slot(),cal::R5k);
   pmu->linkFS(loopSignal,  false );
   pmu->setIForce(loopSignal,0.0 uA ,iRange);

   ml_testId = chan_testId + idStep_mw * 45;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal)
   {

      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue5k;
      localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"FI R=  2mA I= 0mA @5k init",U_mA,0 mA,realCurrent,100,100,50 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+2*idStep_mw,mw_chIdx,testName,"MI R=  2mA I= 0mA @5k init",U_mA,0 mA,pmuRes,100,100,50 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue5k  );

      pmu->setIForce(loopSignal,2 mA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue5k;
      localFail+=displayDcDataOSI(testIdIf+3*idStep_mw,mw_chIdx,testName,"FI R=  2mA I= 2mA @5k init",U_mA,2 mA,realCurrent,100,100,50 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+4*idStep_mw,mw_chIdx,testName,"MI R=  2mA I= 2mA @5k init",U_mA,2 mA,pmuRes,100,100,50 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue5k  );
  }


   //////////////  verify calibration

   pmu->setIForce(loopSignal,0.0 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue5k;
   localFail+=displayDcDataOSI(testIdIf+idStep_mw*5,mw_chIdx,testName,"FI R=  2mA cal check  0",U_mA,0 uA,realCurrent,100,100,10 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+6*idStep_mw,mw_chIdx,testName,"MI R=  2mA cal check  0",U_mA,0 uA,pmuRes,100,100,10 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,2.0 mA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue5k;
   localFail+=displayDcDataOSI(testIdIf+7*idStep_mw,mw_chIdx,testName,"FI R=  2mA cal check +FS",U_mA,2 mA,realCurrent,100,100,12 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+8*idStep_mw,mw_chIdx,testName,"MI R=  2mA cal check +FS",U_mA,2 mA,pmuRes,100,100,12 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,-800 uA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue5k;
   localFail+=displayDcDataOSI(testIdIf+9*idStep_mw,mw_chIdx,testName,"FI R=  2mA cal check -FS",U_mA,-800 uA,realCurrent,100,100,10.8 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+10*idStep_mw,mw_chIdx,testName,"MI R=  2mA cal check -FS",U_mA,-800 uA,pmuRes,100,100,10.8 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 mA ,iRange);

   ML_END(localFail);


   //////////////////////// 25mA - Range ////////////////////////
   fset=13;
   iRange = 25 mA;
   inst()->connectCALRes(slot(),cal::R500R);
   setDMMVoltMode(fset , 0, 1, waitDMMReady);
   pmu->linkFS(loopSignal,  false );

   ml_testId = chan_testId + idStep_mw * 60;
   ML_BEGIN;
   localFail = false;
   testIdIf = ml_testId;
   if( doCal)
   {

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      pmu->setForceOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setForceGain(loopSignal, 0 );
      pmu->setMeasOffset(loopSignal , 0 ); 		                     // write default's to register
      pmu->setMeasGain(loopSignal, 0 );

      pmu->setIForce(loopSignal,0.0 uA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue500R;
      localFail+=displayDcDataOSI(testIdIf,mw_chIdx,testName,"FI R= 25mA I= 0mA @500R init",U_mA,0 mA,realCurrent,100,100,500 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+2*idStep_mw,mw_chIdx,testName,"MI R= 25mA I= 0mA @500R init",U_mA,0 mA,pmuRes,100,100,500 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=adjustPmuFIoffset( loopSignal, iRange, trueResValue500R  );


      pmu->setIForce(loopSignal,25 mA ,iRange);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      pmu->trigger(loopSignal);
      voltage= measDMM(waitDMMReady);
      pmu->getMeasValueI(loopSignal,pmuRes);
      realCurrent= voltage / trueResValue500R;
      localFail+=displayDcDataOSI(testIdIf+3*idStep_mw,mw_chIdx,testName,"FI R= 25mA I=25mA @500R init",U_mA,25 mA,realCurrent,100,100,500 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      localFail+=displayDcDataOSI(testIdIf+4*idStep_mw,mw_chIdx,testName,"MI R= 25mA I=25mA @500R init",U_mA,25 mA,pmuRes,100,100,500 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      realCurrent=  adjustPmuFIgain( loopSignal, iRange, trueResValue500R  );
   }

   ////////////// verify calibration


   pmu->setIForce(loopSignal,0.0 mA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);  pmu->setIForce(loopSignal,0.0 uA ,iRange);
   realCurrent= voltage / trueResValue500R;
   localFail+=displayDcDataOSI(testIdIf+idStep_mw*5,mw_chIdx,testName,"FI R= 25mA cal check  0",U_mA,0 mA,realCurrent,100,100,100 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+6*idStep_mw,mw_chIdx,testName,"MI R= 25mA cal check  0",U_mA,0 mA,pmuRes,100,100,100 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,25.0 mA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500R;
   localFail+=displayDcDataOSI(testIdIf+7*idStep_mw,mw_chIdx,testName,"FI R= 25mA cal check +FS",U_mA,25 mA,realCurrent,100,100,125 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+8*idStep_mw,mw_chIdx,testName,"MI R= 25mA cal check +FS",U_mA,25 mA,pmuRes,100,100,125 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->setIForce(loopSignal,-8 mA ,iRange);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   pmu->trigger(loopSignal);
   voltage= measDMM(waitDMMReady);
   pmu->getMeasValueI(loopSignal,pmuRes);
   realCurrent= voltage / trueResValue500R;
   localFail+=displayDcDataOSI(testIdIf+9*idStep_mw,mw_chIdx,testName,"FI R= 25mA cal check -FS",U_mA,-8 mA,realCurrent,100,100, 108 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   localFail+=displayDcDataOSI(testIdIf+10*idStep_mw,mw_chIdx,testName,"MI R= 25mA cal check -FS",U_mA,-8 mA,pmuRes,100,100, 108 uA,0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   pmu->linkFS(loopSignal,  true );
   pmu->setIForce(loopSignal,0.0 mA ,iRange);

   ML_END(localFail);


   //////////////////////// End ////////////////////////

   pmu->turnOff(loopSignal);

   mux->connect(loopSignal  , PMU_PATH , MUX_DISCONNECT);
   mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);

   LOOP_END; 			//////////////////////////////////////////////////////////////////////////////////////////////////////////

   pmu->turnOff(sig());

   inst()->connectCALRes(slot(),cal::ROPEN );
   inst()->connectCALSense(slot(), cal::CAL_OPEN); // ????
   inst()->connectDMM(slot(), dmm::OPEN);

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
	 pmu->readCalDataFromEeprom(sig());
	 if( dispPassRes )
	    printf("\n\n*** F A I L !!!  =>  pmu cal datas are  n o t  written to eeprom ***\n\n");
      }

   }

   return result();
}













/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

double MultiWaveDoLfAwg::measVoltage(signed int loopSignal , double wtime )
{
   double measValue;
   csc::UINT32	brdVersion = inst()->getBoardVersion(loopSignal);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),wtime);

   if(brdVersion <=3 || useDMM==false )
   {
      inst()->pmu()->trigger(loopSignal);
      inst()->pmu()->getMeasValueV(loopSignal,measValue);
   }
   else
   {
      measValue= measDMM(0.0);
   }


   return (measValue );

}


double MultiWaveDoLfAwg::adjustLfAwgBasePoffset(signed int loopSignal , double initValue )
{

   signed int lsbs=0;
   signed int loopCnt=0;
   double resolution = 10.75 / 0x8000; // 1 << 15
   double pmuRes=1E12;

   lsbs += (signed int)round( initValue/resolution );


   while (loopCnt <= 3 && fabs( pmuRes) > (0.5*resolution))
   {
      inst()->awg()->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, (int)lsbs);
      inst()->awg()->setAwgLfBaseline(loopSignal, 0 V,  0 V );

      pmuRes = measVoltage(loopSignal , 10 ms);

      lsbs += (signed int)round( pmuRes/resolution );
      loopCnt++;
   }
   return( pmuRes );
}

/////////////////////////////////////////////////////////////////////////////////////////////
double MultiWaveDoLfAwg::adjustLfAwgBaseNoffset(signed int loopSignal , double initValue )
{

   signed int lsbs=0;
   signed int loopCnt=0;
   double resolution = 10.75 / 0x8000; // 1 << 15
   double pmuRes=1E12;

   lsbs += (signed int)round( initValue/resolution );

   while (loopCnt <= 3 && fabs( pmuRes) > (0.5*resolution))
   {
      inst()->awg()->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, (int)lsbs);
      inst()->awg()->setAwgLfBaseline(loopSignal, 0 V,  0 V );

      pmuRes = measVoltage(loopSignal , 10 ms  );

      lsbs += (signed int)round( pmuRes/resolution );
      loopCnt++;
   }
   return( pmuRes );
}








void MultiWaveDoLfAwg::updateLfAwgOutput(signed int loopSignal, CSCMultiWaveArbitraryWave  *arbAwgWave)
{
   inst()->awg()->armAwg(loopSignal,arbAwgWave);
   inst()->awg()->setGain(loopSignal,arbAwgWave->getPath(), arbAwgWave->getAmplitude(), 1.0);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   inst()->awg()->startAwg(loopSignal);      				 // force 10V DC
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),5 ms);
   inst()->awg()->stopAwg(loopSignal);      				 // force 10V DC
}



double MultiWaveDoLfAwg::adjustLfAwgGain(signed int loopSignal, double range , CSCMultiWaveArbitraryWave  *arbAwgWave, double initValue  )
{

   signed int lsbs=0;
   signed int loopCnt=0;
   double resolution;
   double pmuRes=1E12;

   resolution =range / 0x800000 /*(1 << 23)*/ * 1.015;
   lsbs += (signed int)round( (range-initValue)/resolution );

   while (loopCnt <= 3 && fabs(range-pmuRes) > (100 uV))
   {

      inst()->awg()->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY,lsbs);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms *2);
      updateLfAwgOutput( loopSignal, arbAwgWave);
      pmuRes = measVoltage(loopSignal , 10 ms  );

      lsbs += (signed int)round( (range-pmuRes)/resolution );
      loopCnt++;
   }
   return( pmuRes );
}


void MultiWaveCalLfAwg::registerTask()
{
}

void MultiWaveTestLfAwg::registerTask()
{
}

bool MultiWaveCalLfAwg::test()
{
   const char *testName = "Calibrate LF AWG";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   return doTest(true);
}

bool MultiWaveTestLfAwg::test()
{
   const char *testName = "Verify LF AWG";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   return doTest(false);
}


void MultiWaveDoLfAwg::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddsFreq;


   if(brdVersion >=2)
   {
      maxDDS= 400E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 356E6;
   }


   divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAwgHfClock(signals,onOff);
      //inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAwgLfClock(signals,onOff);
      //inst()->setAcpLfClock(signals,onOff);
   }


}

bool MultiWaveDoLfAwg::doTest(bool doCal)
{
   double    gain;
   double amplitude;
   signed int  lsbs;
   string wname;
//   signed int signal;
   char testName[100];
   bool passDetect=false;
   double results[8];

   int main_testId = 0;
   int testId = 0 ;
   int ml_testId;
   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;
   CSCMultiWaveTypeGenerator *awg;
   CSCMultiWaveTypeDigitizer *acp;

   bool dispPassRes = true;	// marten
   bool localFail;
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());

   setChannel( allAwgChannels() );	// will select only awg channels from slected channels, so sig() will return only awg channels





   if( doCal  && 	 dispPassRes )
   {
      m_dlog->DLogTestMessage(0,"\n\n\n");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"**************************              LF AWG CALIBRATION               ******************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************\n\n\n");
   }

   pmu = inst()->pmu();
   mux = inst()->mux();
   awg = inst()->awg();
   acp = inst()->acp();


//////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  generate arb waves for p/n FS        /////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////

   signed int N=128,n;

   DspWaveform *wf_pFS, *wf_nFS;
   wf_pFS  = new DspWaveform(N, DspWaveform::wftRRect, "pFS", true);	    //create polar wf
   wf_nFS  = new DspWaveform(N, DspWaveform::wftRRect, "nFS", true);	    //create polar wf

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
   inst()->awg()->memory()->loadWaveform(sig(),&lf_pFS_Wave);

   CSCMultiWaveArbitraryWave  lf_nFS_Wave("LF_nFS");
   lf_nFS_Wave.setDspWaveform(wf_nFS);
   lf_nFS_Wave.setPath( LOW_FREQUENCY);  	 // set Path
   lf_nFS_Wave.setIncrement(1);	// 0 is 1 word
   lf_nFS_Wave.setLoop( LOOP_FOREVER);	// loop forever
   inst()->awg()->memory()->loadWaveform(sig(),&lf_nFS_Wave);


   // **************************************************************************************************************
   // ************************************************   Cal BASE_LINE LF    ***************************************
   // **************************************************************************************************************

   double waitDMMReady = 0.0;

   mux->connect(sig()  , GND_SENSE , MUX_INTERN);

   if( brdVersion <=3  || useDMM==false)
   {
      pmu->linkFS(sig(),  true );
      pmu->turnOff(sig());
      pmu->setForceMode(sig(),IFVM );
      pmu->setMultiple(sig(), 2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
      pmu->setVClampPositive(sig(),15 V) ;
      pmu->setVClampNegative(sig(),- 5 V) ;
      pmu->setVMeasRange(sig(),11,-4);
   }

   else
   {
#if REAL_MACHINE_MODE
      vm()->resetMeter();
      vm()->clrError();
      vm()->dmdVoltConfig();						// auf Vmeas configuration
#endif
      setDMMVoltMode(1  V , 0, 1, waitDMMReady);
      setDMMVoltMode(10  V , 0, 1, waitDMMReady);
      inst()->connectCALRes(slot(),cal::ROPEN );
   }


   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------

   setClk( sig() ,LOW_FREQUENCY ,  16.384E6, CLOCK_1 ,true);

   awg->setAwgLfFilter(sig(), F_1P4_KHZ);     				// F_1_KHZ,BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfRange(sig(),10 V );  							// 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfBaseline(sig(), 0 V,  0 V );

   amplitude = 0 V;
   lf_pFS_Wave.setAmplitude(amplitude);   		// set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( sig(), &lf_pFS_Wave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms);


//*******************************************************************************************
//************************************************  AWG_LF - Cal BASE_P  ********************
//*******************************************************************************************
     int loopTestId = main_testId;
     double baselineOffset = 2.4 mV;
     AWG_LOOP;

   if( doCal ) sprintf(testName,"Cal LF AWG BasP");
   else sprintf(testName,"Chk LF AWG BasP");



   if( brdVersion <=3 || useDMM==false)
   {
      inst()->pmu()->setVMeasRange(loopSignal,1 V,-1);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_LOOP_BACK_P);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_LOOP_BACK_P);

   }
   else
   {
      setDMMVoltMode(1  V , 0, 1, waitDMMReady);
      inst()->connectDMM(slot(), dmm::VMEAS_CALP);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_LOOP_BACK_P);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_SINGLE_P);
   }
   ml_testId = loopTestId;
   ML_BEGIN;
   localFail = false;
   testId = ml_testId;

//*************************************************************
//*********** AWG_LF - Cal BASE_P Offset @ R=10V **
//************************************************************


   awg->setAwgLfRange(loopSignal, 10 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);

   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );

   if( doCal )
   {
      localFail+=displayDcDataOSI(testId,mw_chIdx,testName,"off bypass @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName,"off bypass @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset ,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1kHz @ R=10V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*2,mw_chIdx,testName,"off  1.4kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*3,mw_chIdx,testName,"off  1.4kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 5kHz @ R=10V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*4,mw_chIdx,testName,"off   5kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*5,mw_chIdx,testName,"off   5kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 10kHz @ R=10V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*6,mw_chIdx,testName,"off  10kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*7,mw_chIdx,testName,"off  10kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 25kHz @ R=10V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*8,mw_chIdx,testName,"off  25kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*9,mw_chIdx,testName,"off  25kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 110kHz @ R=10V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*10,mw_chIdx,testName,"off 110kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*11,mw_chIdx,testName,"off 110kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());




// **********************************************************************
// *************    AWG_LF -    Cal BASE_P Offset @ R=5V       *
// *********************************************************************

   awg->setAwgLfRange(loopSignal, 5 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Offset; CSC::DMD::BYPASS @ R=5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*12,mw_chIdx,testName,"off bypass @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*13,mw_chIdx,testName,"off bypass @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*14,mw_chIdx,testName,"off  1.4kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*15,mw_chIdx,testName,"off  1.4kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 5kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*16,mw_chIdx,testName,"off   5kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*17,mw_chIdx,testName,"off   5kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 10kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*18,mw_chIdx,testName,"off  10kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*19,mw_chIdx,testName,"off  10kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 25kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*20,mw_chIdx,testName,"off  25kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
  localFail+=displayDcDataOSI(testId+idStep_mw*21,mw_chIdx,testName,"off  25kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 110kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*22,mw_chIdx,testName,"off 110kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*23,mw_chIdx,testName,"off 110kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());




// **********************************************************************
// ************     AWG_LF -   Cal BASE_P Offset @ R=2.5V
// *********************************************************************

   awg->setAwgLfRange(loopSignal, 2.5 V );


   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Offset; CSC::DMD::BYPASS @ R=2.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*24,mw_chIdx,testName,"off bypass @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*25,mw_chIdx,testName,"off bypass @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1kHz @ R=2..5V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*26,mw_chIdx,testName,"off  1.4kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*27,mw_chIdx,testName,"off  1.4kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 5kHz @ R=2.5V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*28,mw_chIdx,testName,"off   5kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*29,mw_chIdx,testName,"off   5kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 10kHz @ R=2.5V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*30,mw_chIdx,testName,"off  10kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*31,mw_chIdx,testName,"off  10kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 25kHz @ R=2.5V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*32,mw_chIdx,testName,"off  25kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*33,mw_chIdx,testName,"off  25kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 110kHz @ R=2.5V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*34,mw_chIdx,testName,"off 110kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*35,mw_chIdx,testName,"off 110kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// **********************************************************************
// ************   AWG_LF -    Cal BASE_P Offset @ R=1.25V
// *********************************************************************

   awg->setAwgLfRange(loopSignal, 1.25 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);

   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Offset; CSC::DMD::BYPASS @ R=2.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*36,mw_chIdx,testName,"off bypass @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*37,mw_chIdx,testName,"off bypass @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1kHz @ R=2..5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*38,mw_chIdx,testName,"off  1.4kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*39,mw_chIdx,testName,"off  1.4kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 5kHz @ R=2.5V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*40,mw_chIdx,testName,"off   5kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*41,mw_chIdx,testName,"off   5kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 10kHz @ R=2.5V //////////////////

   results[mw_chIdx] = measVoltage(loopSignal , 10 ms);
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*42,mw_chIdx,testName,"off  10kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*43,mw_chIdx,testName,"off  10kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 25kHz @ R=2.5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*44,mw_chIdx,testName,"off  25kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*45,mw_chIdx,testName,"off  25kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 110kHz @ R=2.5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*46,mw_chIdx,testName,"off 110kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBasePoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*47,mw_chIdx,testName,"off 110kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// *************************************************************
// *********      Cal BASE_P Gain @ R=10V       *********
// ************************************************************

   if( brdVersion <=3 || useDMM==false)
   {
      inst()->pmu()->setVMeasRange(loopSignal,10 V,-1);
   }
   else
   {
      setDMMVoltMode(10  V , 0, 1, waitDMMReady);
   }

   awg->setAwgLfRange(loopSignal, 10 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);

   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, LOW_FREQUENCY, 0);
   //awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, HIGH_FREQUENCY, 0);		    // workaround - command incorrect for writing cal-gain to address of LF/HF
   awg->setAwgLfBaseline(loopSignal, 10 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*48,mw_chIdx,testName,"Gain   bypass @ R10V init",U_V,10.1,results[mw_chIdx],100,100,300 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      gain = (10.0 - results[mw_chIdx]) / (20.0 / 0x10000/*(1 << 16)*/);
	  lsbs = static_cast<signed int>(gain + ((gain >= 0.0) ? 0.5 : -0.5));
      awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, LOW_FREQUENCY, (int)lsbs);
      // awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, HIGH_FREQUENCY, (int)lsbs);  	 // workaround - command incorrect for writing cal-gain to address of LF/HF
      awg->setAwgLfBaseline(loopSignal, 10 V,  0 V );
      results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*49,mw_chIdx,testName,"Gain   bypass @ R10V cal check",U_V,10,results[mw_chIdx],100,100,11.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   ML_END(localFail);


// ***********************************************************************************************************************
// *********************************************************** AWG_LF - End of  Cal BASE_P  **********************
// ***********************************************************************************************************************
   if( brdVersion <=3 || useDMM==false)
   {
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_DISCONNECT);

   }
   else
   {
      inst()->connectDMM(slot(), dmm::OPEN);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_DISCONNECT);
   }
   LOOP_END;


// ***********************************************************************************************************************
// ***********************************************************  AWG_LF -  Cal BASE_N  ****************************
// ***********************************************************************************************************************


   loopTestId = main_testId + idStep_mw * 60;
   AWG_LOOP;
   if( doCal) sprintf(testName,"Cal LF AWG BasN");
   else sprintf(testName,"Chk LF AWG BasN");


   if( brdVersion <=3 || useDMM==false)
   {
      inst()->pmu()->setVMeasRange(loopSignal,1 V,-1);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_LOOP_BACK_N);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_LOOP_BACK_N);

   }
   else
   {
      setDMMVoltMode(1  V , 0, 1, waitDMMReady);
      inst()->connectDMM(slot(), dmm::VMEAS_CALN);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_LOOP_BACK_N);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_SINGLE_N);
   }



   ml_testId = loopTestId;
   ML_BEGIN;
   localFail = false;
   testId = ml_testId;

// *************************************************************
// **************** AWG_LF - Cal BASE_N @ R=10V ****
// ************************************************************


   awg->setAwgLfRange(loopSignal, 10 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);

   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Offset; CSC::DMD::BYPASS @ R=10V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId,mw_chIdx,testName,"off bypass @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName,"off bypass @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1kHz @ R=10V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*2,mw_chIdx,testName,"off  1.4kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*3,mw_chIdx,testName,"off  1.4kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 5kHz @ R=10V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*4,mw_chIdx,testName,"off   5kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*5,mw_chIdx,testName,"off   5kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 10kHz @ R=10V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*6,mw_chIdx,testName,"off  10kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*7,mw_chIdx,testName,"off  10kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );						  	////////////////// AWG_LF_Offset; 25kHz @ R=10V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*8,mw_chIdx,testName,"off  25kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*9,mw_chIdx,testName,"off  25kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 110kHz @ R=10V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*10,mw_chIdx,testName,"off 110kHz @ R10V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*11,mw_chIdx,testName,"off 110kHz @ R10V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// **********************************************************************
// *************     AWG_LF -   Cal BASE_N Offset @ R=5V       *
// *********************************************************************

   awg->setAwgLfRange(loopSignal, 5 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);

   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Offset; CSC::DMD::BYPASS @ R=5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*12,mw_chIdx,testName,"off bypass @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*13,mw_chIdx,testName,"off bypass @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*14,mw_chIdx,testName,"off  1.4kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*15,mw_chIdx,testName,"off  1.4kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 5kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*16,mw_chIdx,testName,"off   5kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*17,mw_chIdx,testName,"off   5kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 10kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*18,mw_chIdx,testName,"off  10kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*19,mw_chIdx,testName,"off  10kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );						  	////////////////// AWG_LF_Offset; 25kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*20,mw_chIdx,testName,"off  25kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*21,mw_chIdx,testName,"off  25kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 110kHz @ R=5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*22,mw_chIdx,testName,"off 110kHz @ R5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*23,mw_chIdx,testName,"off 110kHz @ R5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// **********************************************************************
// ************     AWG_LF -   Cal BASE_N Offset @ R=2.5V
// *********************************************************************

   awg->setAwgLfRange(loopSignal, 2.5 V );

   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Offset; CSC::DMD::BYPASS @ R=2.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*24,mw_chIdx,testName,"off bypass @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*25,mw_chIdx,testName,"off bypass @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1kHz @ R=2.5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*26,mw_chIdx,testName,"off  1.4kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*27,mw_chIdx,testName,"off  1.4kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 5kHz @ R=2.5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*28,mw_chIdx,testName,"off   5kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*29,mw_chIdx,testName,"off   5kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 10kHz @ R=2.5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*30,mw_chIdx,testName,"off  10kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*31,mw_chIdx,testName,"off  10kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );						  	////////////////// AWG_LF_Offset; 25kHz @ R=2.5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*32,mw_chIdx,testName,"off  25kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*33,mw_chIdx,testName,"off  25kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 110kHz @ R=2.5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*34,mw_chIdx,testName,"off 110kHz @ R2.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*35,mw_chIdx,testName,"off 110kHz @ R2.5V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// **********************************************************************
// ************    AWG_LF -   Cal BASE_N Offset @ R=1.25V
// *********************************************************************

   awg->setAwgLfRange(loopSignal, 1.25 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);

   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Offset; CSC::DMD::BYPASS @ R=1.25V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*36,mw_chIdx,testName,"off bypass @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*37,mw_chIdx,testName,"off bypass @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset ,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_LF_Offset; 1kHz @ R=1.25V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*38,mw_chIdx,testName,"off  1.4kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*39,mw_chIdx,testName,"off  1.4kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_5_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 5kHz @ R=1.25V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*40,mw_chIdx,testName,"off   5kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*41,mw_chIdx,testName,"off   5kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_10_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 10kHz @ R=1.25V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*42,mw_chIdx,testName,"off  10kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*43,mw_chIdx,testName,"off  10kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_25_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );						  	////////////////// AWG_LF_Offset; 25kHz @ R=1.25V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*44,mw_chIdx,testName,"off  25kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*45,mw_chIdx,testName,"off  25kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset ,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgLfFilter(loopSignal, F_110_KHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, LOW_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgLfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_LF_Offset; 110kHz @ R=1.25V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*46,mw_chIdx,testName,"off 110kHz @ R1.25V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgBaseNoffset(loopSignal , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*47,mw_chIdx,testName,"off 110kHz @ R1.25V cal check",U_V,0,results[mw_chIdx],100,100,baselineOffset,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

// *************************************************************
// *********      Cal BASE_N Gain @ R=10V       *********
// ************************************************************
   if( brdVersion <=3 || useDMM==false)
   {
      inst()->pmu()->setVMeasRange(loopSignal,10 V,-1);
   }
   else
   {
      setDMMVoltMode(10  V , 0, 1, waitDMMReady);
   }

   awg->setAwgLfRange(loopSignal, 10 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);

   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal )
      awg->setAwgCalibrationBaseLineNegativeGain(loopSignal, LOW_FREQUENCY, 0);		  // workaround - command incorrect for writing cal-gain to address of LF/HF
   awg->setAwgLfBaseline(loopSignal, 0 V,  10 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*48,mw_chIdx,testName,"Gain   bypass @ R10V init",U_V,10.1,results[mw_chIdx],100,100,300 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      gain = (10.0 - results[mw_chIdx]) / (20.0 / 0x10000/*(1 << 16)*/);
	  lsbs = static_cast<signed int>(gain + ((gain >= 0.0) ? 0.5 : -0.5));
      awg->setAwgCalibrationBaseLineNegativeGain(loopSignal, LOW_FREQUENCY, (int)lsbs);   	// workaround - command incorrect for writing cal-gain to address of LF/HF
      awg->setAwgLfBaseline(loopSignal, 0 V,  10 V );
      results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*49,mw_chIdx,testName,"Gain   bypass @ R10V cal check",U_V,10,results[mw_chIdx],100,100,11.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   ML_END(localFail);




// ***************************************************************************************************************************************************************************************************************************
// **************************************************************************************************************************************************   Cal GAIN - AWG          ******************************
// ****************************************************************************************************************************************************************************************************************************
   if( brdVersion <=3 || useDMM==false)
   {
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_DISCONNECT);

   }
   else
   {
      inst()->connectDMM(slot(), dmm::OPEN);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_DISCONNECT);
   }

   LOOP_END;

//   cout << "" << endl << endl;
//   cout << "****************************************************************************" << endl;
//   cout << "*****************        LF AWG CALIBRATION - GAIN         *****************" << endl;
//   cout << "****************************************************************************" << endl << endl;





//------------------------------------------------------------------------------------
//--------------------------------- LF AWG setup ----------------------------------------
//------------------------------------------------------------------------------------



   awg->setAwgLfFilter(sig(), CSC::DMD::BYPASS);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfRange(sig(),10 V );  							// 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfBaseline(sig(), 0 V,  0 V );


   lf_pFS_Wave.setAmplitude(0 V);			// set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( sig(), &lf_pFS_Wave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms);






//***********************************************************************************************************************
     //********************************************************************  AWG_LF - GAIN  ********************
	  //***********************************************************************************************************************

      loopTestId = main_testId + idStep_mw * 120;
	  AWG_LOOP;


   if( doCal) sprintf(testName,"Cal LF AWG Gain");
   else sprintf(testName,"Chk LF AWG Gain");

   if( brdVersion <=3 || useDMM==false)
   {
      inst()->pmu()->setVMeasRange(loopSignal,10 V,-1);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_LOOP_BACK_P);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_LOOP_BACK_P);

   }
   else
   {
      setDMMVoltMode(10  V , 0, 1, waitDMMReady);
      inst()->connectDMM(slot(), dmm::VMEAS_CALP);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_LOOP_BACK_P);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_SINGLE_P);
   }

   ml_testId = loopTestId;
   ML_BEGIN;
   localFail = false;
   testId = ml_testId;


//*************************************************************
     //***********   AWG_LF - Cal Gain @ R=10V   ***********
//************************************************************


	  awg->setAwgLfRange(loopSignal, 10 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Gain; CSC::DMD::BYPASS @ R=10V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   amplitude = 10 V;
   lf_pFS_Wave.setAmplitude(amplitude);			// set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId,mw_chIdx,testName,"bypass @ R10V init",U_V,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName,"bypass @ R10V cal check",U_V,10,results[mw_chIdx],100,100,11.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);     				////////////////// AWG_LF_Gain; 1kHz @ R=10V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*2,mw_chIdx,testName," 1.4kHz @ R10V init",U_V,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*3,mw_chIdx,testName," 1.4kHz @ R10V cal check",U_V,10,results[mw_chIdx],100,100,11.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     				////////////////// AWG_LF_Gain; 5kHz @ R=10V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*4,mw_chIdx,testName,"  5kHz @ R10V init",U_V,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*5,mw_chIdx,testName,"  5kHz @ R10V cal check",U_V,10,results[mw_chIdx],100,100,11.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     				////////////////// AWG_LF_Gain; 10kHz @ R=10V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*6,mw_chIdx,testName," 10kHz @ R10V init",U_V,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*7,mw_chIdx,testName," 10kHz @ R10V cal check",U_V,10,results[mw_chIdx],100,100,11.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     				////////////////// AWG_LF_Gain; 25kHz @ R=10V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*8,mw_chIdx,testName," 25kHz @ R10V init",U_V,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*9,mw_chIdx,testName," 25kHz @ R10V cal check",U_V,10,results[mw_chIdx],100,100,11.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     				////////////////// AWG_LF_Gain; 110kHz @ R=10V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*10,mw_chIdx,testName,"110kHz @ R10V init",U_V,10,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 10 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*11,mw_chIdx,testName,"110kHz @ R10V cal check",U_V,10,results[mw_chIdx],100,100,11.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


//*************************awg->setAwgCalibrationGain************************************
     //***********   AWG_LF - Cal Gain @ R=5V        ********
//************************************************************

     awg->setAwgLfRange(loopSignal, 5  );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     							////////////////// AWG_LF_Gain; CSC::DMD::BYPASS @ R=5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   amplitude = 5.00 V;
   lf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*12,mw_chIdx,testName,"bypass @ R5V init",U_V,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*13,mw_chIdx,testName,"bypass @ R5V cal check",U_V,5.0,results[mw_chIdx],100,100,6.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);     				////////////////// AWG_LF_Gain; 1kHz @ R=5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*14,mw_chIdx,testName," 1.4kHz @ R5V init",U_V,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*15,mw_chIdx,testName," 1.4kHz @ R5V cal check",U_V,5.0,results[mw_chIdx],100,100,6.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     				////////////////// AWG_LF_Gain; 5kHz @ R=5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*16,mw_chIdx,testName,"  5kHz @ R5V init",U_V,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*17,mw_chIdx,testName,"  5kHz @ R5V cal check",U_V,5.0,results[mw_chIdx],100,100,6.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     				////////////////// AWG_LF_Gain; 10kHz @ R=5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*18,mw_chIdx,testName," 10kHz @ R5V init",U_V,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*19,mw_chIdx,testName," 10kHz @ R5V cal check",U_V,5.0,results[mw_chIdx],100,100,6.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     				////////////////// AWG_LF_Gain; 25kHz @ R=5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*20,mw_chIdx,testName," 25kHz @ R5V init",U_V,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*21,mw_chIdx,testName," 25kHz @ R5V cal check",U_V,5.0,results[mw_chIdx],100,100,6.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     				////////////////// AWG_LF_Gain; 110kHz @ R=5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*22,mw_chIdx,testName,"110kHz @ R5V init",U_V,5.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*23,mw_chIdx,testName,"110kHz @ R5V cal check",U_V,5.0,results[mw_chIdx],100,100,6.6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


//*************************************************************
     //***********   AWG_LF - Cal Gain @ R=2.5V        ******
//************************************************************

	  awg->setAwgLfRange(loopSignal, 2.5  );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Gain; CSC::DMD::BYPASS @ R=2.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   amplitude = 2.50 V;
   lf_pFS_Wave.setAmplitude(amplitude);				  	    // set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*24,mw_chIdx,testName,"bypass @ R2.5V init",U_V,2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*25,mw_chIdx,testName,"bypass @ R2.5V cal check",U_V,2.50,results[mw_chIdx],100,100,4.1 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);     				////////////////// AWG_LF_Gain; 1kHz @ R=2.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*26,mw_chIdx,testName," 1.4kHz @ R2.5V init",U_V, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*27,mw_chIdx,testName," 1.4kHz @ R2.5V cal check",U_V, 2.50,results[mw_chIdx],100,100,4.1 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     				////////////////// AWG_LF_Gain; 5kHz @ R=2.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*28,mw_chIdx,testName,"  5kHz @ R2.5V init",U_V, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*29,mw_chIdx,testName,"  5kHz @ R2.5V cal check",U_V, 2.50,results[mw_chIdx],100,100,4.1 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     				////////////////// AWG_LF_Gain; 10kHz @ R=2.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*30,mw_chIdx,testName," 10kHz @ R2.5V init",U_V, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*31,mw_chIdx,testName," 10kHz @ R2.5V cal check",U_V, 2.50,results[mw_chIdx],100,100,4.1 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     				////////////////// AWG_LF_Gain; 25kHz @ R=2.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*32,mw_chIdx,testName," 25kHz @ R2.5V init",U_V, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*33,mw_chIdx,testName," 25kHz @ R2.5V cal check",U_V, 2.50,results[mw_chIdx],100,100,4.1 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     				////////////////// AWG_LF_Gain; 110kHz @ R=2.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*34,mw_chIdx,testName,"110kHz @ R2.5V init",U_V, 2.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 2.5 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*35,mw_chIdx,testName,"110kHz @ R2.5V cal check",U_V, 2.50,results[mw_chIdx],100,100,4.1 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());




//*************************************************************
     //***********   AWG_LF - Cal Gain @ R=1.25V        *****
//************************************************************

	  awg->setAwgLfRange(loopSignal, 1.25  );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgLfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_LF_Gain; CSC::DMD::BYPASS @ R=1.25V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   amplitude = 1.250 V;
   lf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*36,mw_chIdx,testName,"bypass @ R1.25V init",U_V,1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*37,mw_chIdx,testName,"bypass @ R1.25V cal check",U_V, 1.25,results[mw_chIdx],100,100,2.9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_1P4_KHZ);     				////////////////// AWG_LF_Gain; 1kHz @ R=1.25V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , extra_wait);
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*38,mw_chIdx,testName," 1.4kHz @ R1.25V init",U_V, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*39,mw_chIdx,testName," 1.4kHz @ R1.25V cal check",U_V, 1.25,results[mw_chIdx],100,100,2.9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_5_KHZ);     				////////////////// AWG_LF_Gain; 5kHz @ R=1.25V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*40,mw_chIdx,testName,"  5kHz @ R1.25V init",U_V, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*41,mw_chIdx,testName,"  5kHz @ R1.25V cal check",U_V, 1.25,results[mw_chIdx],100,100,2.9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_10_KHZ);     				////////////////// AWG_LF_Gain; 10kHz @ R=1.25V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*42,mw_chIdx,testName," 10kHz @ R1.25V init",U_V, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*43,mw_chIdx,testName," 10kHz @ R1.25V cal check",U_V, 1.25,results[mw_chIdx],100,100,2.9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_25_KHZ);     				////////////////// AWG_LF_Gain; 25kHz @ R=1.25V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*44,mw_chIdx,testName," 25kHz @ R1.25V init",U_V, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave, results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*45,mw_chIdx,testName," 25kHz @ R1.25V cal check",U_V, 1.25,results[mw_chIdx],100,100,2.9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgLfFilter(loopSignal, F_110_KHZ);     				////////////////// AWG_LF_Gain; 110kHz @ R=1.25V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)
      awg->setAwgCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( loopSignal, &lf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId+idStep_mw*46,mw_chIdx,testName,"110kHz @ R1.25V init",U_V, 1.25,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustLfAwgGain(loopSignal, 1.25 V ,&lf_pFS_Wave , results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId+idStep_mw*47,mw_chIdx,testName,"110kHz @ R1.25V cal check",U_V, 1.25,results[mw_chIdx],100,100,2.9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


//*************************************************************
     //*********** End of  AWG_LF - Cal Gain @ R=1.25V  ***
//************************************************************


   ML_END(localFail);

	  if( brdVersion <=3 || useDMM==false)
       {
	  inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_DISCONNECT);
	  inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_DISCONNECT);

       }
   else
   {
      inst()->connectDMM(slot(), dmm::OPEN);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_DISCONNECT);
   }





   LOOP_END;


   lf_pFS_Wave.setAmplitude(0 V);			// set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateLfAwgOutput( sig(), &lf_pFS_Wave);


//------------------------------------------------------------------------------------
//----------------------------------  LF AWG reset ------------------------------------------
//------------------------------------------------------------------------------------

   setClk( sig() ,LOW_FREQUENCY ,  16.384E6, CLOCK_1 ,false);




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
	 awg->readAwgCalDataFromEeprom(sig());
	 printf("\n\n*** F A I L !!!  =>  LF AWG cal datas are  n o t  written to eeprom ***\n\n");
      }

   }
   delete wf_pFS;
   delete wf_nFS;

   return result();

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////                                                  ///////////////////////////////////////
///////////////////////////////////            calibration of HF AWH                 ///////////////////////////////////////
///////////////////////////////////                                                  ///////////////////////////////////////
///////////////////////////////////                                                  ///////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

double MultiWaveDoHfAwg::measVoltage(signed int loopSignal , double wtime )
{
   double measValue;
   csc::UINT32	brdVersion = inst()->getBoardVersion(loopSignal);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),wtime);

   if(brdVersion <=3 )
   {
      inst()->pmu()->trigger(loopSignal);
      inst()->pmu()->getMeasValueV(loopSignal,measValue);
   }
   else
   {
      measValue= measDMM(0.0);
   }


   return (measValue );

}



void MultiWaveDoHfAwg::updateHfAwgOutput(signed int loopSignal, CSCMultiWaveArbitraryWave  *arbAwgWave)
{
   inst()->awg()->armAwg(loopSignal,arbAwgWave);
   inst()->awg()->setGain(loopSignal,arbAwgWave->getPath(), arbAwgWave->getAmplitude(), 1.0);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   inst()->awg()->startAwg(loopSignal);      				 // force 10V DC
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),5 ms);
   inst()->awg()->stopAwg(loopSignal);      				 // force 10V DC
}




double MultiWaveDoHfAwg::adjustHfAwgBasePoffset(signed int loopSignal, double initValue )
{

   signed int lsbs=0;
   signed int loopCnt=0;
   double resolution = 5.275 / 0x8000; // 1 << 15
   double pmuRes=1E12;


   lsbs += (signed int)round( initValue/resolution );

   while (loopCnt <= 3 && fabs( pmuRes) > (0.6*resolution))
   {
      inst()->awg()->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, (int)lsbs);
      inst()->awg()->setAwgHfBaseline(loopSignal, 0 V,  0 V );

      pmuRes = measVoltage( loopSignal , 10 ms);

      lsbs += (signed int)round( pmuRes/resolution );
      loopCnt++;
   }
   return( pmuRes );
}

/////////////////////////////////////////////////////////////////////////////////////////////
double MultiWaveDoHfAwg::adjustHfAwgBaseNoffset(signed int loopSignal, double initValue )
{

   signed int lsbs=0;
   signed int loopCnt=0;
   double resolution = 5.375 / 0x8000; // 1 << 15
   double pmuRes=1E12;

   lsbs += (signed int)round( initValue/resolution );

   while (loopCnt <= 3 && fabs( pmuRes) >(0.6*resolution))
   {
      inst()->awg()->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, (int)lsbs);
      inst()->awg()->setAwgHfBaseline(loopSignal, 0 V,  0 V );
      pmuRes = measVoltage( loopSignal , 10 ms);

      lsbs += (signed int)round( pmuRes/resolution );
      loopCnt++;
   }
   return( pmuRes );
}




/////////////////////////////////////////////////////////////////////////////////////////////
double MultiWaveDoHfAwg::adjustHfAwgGain(signed int loopSignal, double range , CSCMultiWaveArbitraryWave  *arbAwgWave, double initValue  )
{

   signed int lsbs=0;
   signed int loopCnt=0;
   double resolution;
   double pmuRes=1E12;

   resolution = range / 0x8000; // 1 << 15

   lsbs += (signed int)round( (range-initValue)/resolution );

   while (loopCnt <= 2 && fabs( range-pmuRes) > resolution)
   {

      inst()->awg()->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY,lsbs);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
      updateHfAwgOutput( loopSignal, arbAwgWave);
      pmuRes = measVoltage( loopSignal , 10 ms);

      lsbs += (signed int)round( (range-pmuRes)/resolution );
      loopCnt++;
   }
   return( pmuRes );
}


void MultiWaveCalHfAwg::registerTask()
{
}

void MultiWaveTestHfAwg::registerTask()
{
}

bool MultiWaveCalHfAwg::test()
{
   const char *testName = "Calibrate HF AWG";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   return doTest(true);
}

bool MultiWaveTestHfAwg::test()
{
   const char *testName = "Verify HF AWG";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   return doTest(false);
}


void MultiWaveDoHfAwg::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddsFreq;


   if(brdVersion >=2)
   {
      maxDDS= 400E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 356E6;
   }


   divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAwgHfClock(signals,onOff);
      //inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAwgLfClock(signals,onOff);
      //inst()->setAcpLfClock(signals,onOff);
   }


}

bool MultiWaveDoHfAwg::doTest(bool doCal)
{
   double   gain;
   double amplitude;
   signed int  lsbs;
   string wname;
//   signed int signal;
   char testName[100];
   double resolutionBaseHf = 8.96 / 0x10000; // 1 << 16
   bool passDetect=false;
   double results[8];
   int testId = 0;
   int main_testId = 0;
   int ml_testId = 0;

   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;
   CSCMultiWaveTypeGenerator *awg;
   CSCMultiWaveTypeDigitizer *acp;

   bool dispPassRes = true;	// marten
   bool localFail;
   double waitDMMReady=0.0;

   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());

   setChannel( allAwgChannels() );	// will select only awg channels from slected channels, so sig() will return only awg channels



   if( doCal && dispPassRes)
   {
      m_dlog->DLogTestMessage(0,"\n\n\n");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"**************************              HF AWG CALIBRATION               ******************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************\n\n\n");;
   }

   pmu = inst()->pmu();
   mux = inst()->mux();
   awg = inst()->awg();
   acp = inst()->acp();



//////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  generate arb waves for p/n FS        /////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////

   signed int N=128,n;

   DspWaveform *wf_pFS, *wf_nFS;
   wf_pFS  = new DspWaveform(N, DspWaveform::wftRRect, "pFS", true);	    //create polar wf
   wf_nFS  = new DspWaveform(N, DspWaveform::wftRRect, "nFS", true);	    //create polar wf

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
   inst()->awg()->memory()->loadWaveform(sig(),&hf_pFS_Wave);

   CSCMultiWaveArbitraryWave  hf_nFS_Wave("HF_nFS");
   hf_nFS_Wave.setDspWaveform(wf_nFS);
   hf_nFS_Wave.setPath( HIGH_FREQUENCY);  	 // set Path
   hf_nFS_Wave.setIncrement(1);	// 0 is 1 word
   hf_nFS_Wave.setLoop( LOOP_FOREVER);	// loop forever
   inst()->awg()->memory()->loadWaveform(sig(),&hf_nFS_Wave);


   // **************************************************************************************************************
   // ************************************************   Cal BASE_LINE HF    ***************************************
   // **************************************************************************************************************

    mux->connect(sig()  , GND_SENSE , MUX_INTERN);

   if ( brdVersion <=3 )
   {
   pmu->linkFS(sig(),  true );
   pmu->turnOff(sig());
   pmu->setForceMode(sig(),IFVM );
   pmu->setMultiple(sig(), 2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
   pmu->setVClampPositive(sig(),15 V) ;
   pmu->setVClampNegative(sig(),- 5 V) ;
   pmu->setVMeasRange(sig(),11,-4);
//   mux->connect(sig()  , PMU_PATH , MUX_SINGLE_P);
   }

   else
   {
#if REAL_MACHINE_MODE
      vm()->resetMeter();
      vm()->clrError();
      vm()->dmdVoltConfig();						// auf Vmeas configuration
#endif
	setDMMVoltMode(0  V , 0, 1, waitDMMReady );
      inst()->connectCALRes(slot(),cal::ROPEN );
   }



   //------------------------------------------------------------------------------------
   //--------------------------------- HF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   setClk( sig() ,HIGH_FREQUENCY ,  200E6, CLOCK_1 ,true);

   awg->setAwgHfFilter(sig(), F_1P2_MHZ);     // F_1_KHZ,CSC::DMD::BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfRange(sig(),3 V );  // 3 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   inst()->awg()->setAwgHfBaseline(sig(), 0 V,  0 V );

   amplitude = 0 V;
   hf_pFS_Wave.setAmplitude(amplitude);				// set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateHfAwgOutput( sig(), &hf_pFS_Wave);


//***********************************************************************************************************************
//********************************************************   AWG_HF - Cal BASE_P  **********************************
//***********************************************************************************************************************

     int loop_TestId = main_testId;
     AWG_LOOP;

   if( doCal ) sprintf(testName,"Cal HF AWG BasP");
   else sprintf(testName,"Chk HF AWG BasP");


   if( brdVersion <=3)
   {
      inst()->pmu()->setVMeasRange(loopSignal,1 V,-1);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_LOOP_BACK_P);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_LOOP_BACK_P);

   }
   else
   {
      setDMMVoltMode(0  V , 0, 1, waitDMMReady);
      inst()->connectDMM(slot(), dmm::VMEAS_CALP);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_LOOP_BACK_P);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_SINGLE_P);
   }

   ml_testId = loop_TestId;
   ML_BEGIN;
   localFail = false;
   testId = ml_testId;

//*************************************************************
//*********** Cal BASE_P Offset @ R=4V ***************
//************************************************************


   awg->setAwgHfRange(loopSignal, 3.3 V  );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     									////////////////// AWG_HF_Offset; CSC::DMD::BYPASS @ R=4V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateHfAwgOutput( loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId,mw_chIdx,testName,"off  bypass @ R4V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName,"off  bypass @ R4V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=4V //////////////////
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 2 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R4V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 3 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R4V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 12MHz @ R=4V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 4 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R4V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 5 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R4V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 100MHz @ R=4V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 6 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R4V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 7 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R4V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// ***********************************************************************************
// *************    AWG_HF -    Cal Offset @ R=2V       **************
// **********************************************************************************

   awg->setAwgHfRange(loopSignal, 2.0 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Offset; CSC::DMD::BYPASS @ R=2V //////////////////	
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 8 * idStep_mw,mw_chIdx,testName,"off  bypass @ R2V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 9 * idStep_mw,mw_chIdx,testName,"off  bypass @ R2V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 10 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R2V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 11 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R2V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 12MHz @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 12 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R2V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 13 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R2V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 100MHz @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 14 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R2V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 15 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R2V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());




// ***********************************************************************************
// ************    AWG_HF -    Cal BASE_P Offset @ R=1.0V       *************
// **********************************************************************************

   awg->setAwgHfRange(loopSignal,  1.0 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Offset; CSC::DMD::BYPASS @ R=1.0V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 16 * idStep_mw,mw_chIdx,testName,"off  bypass @ R1V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 17 * idStep_mw,mw_chIdx,testName,"off  bypass @ R1V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=1.0V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 18 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R1V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 19 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R1V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 12MHz @ R=1.0V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
    results[mw_chIdx] = measVoltage(loopSignal , extra_wait  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 20 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R1V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 21 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R1V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 100MHz @ R=1.0V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 22 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R1V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 23 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R1V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// ***********************************************************************************
// ************   AWG_HF -    Cal BASE_P Offset @ R=0.50V      *************
// **********************************************************************************

   awg->setAwgHfRange(loopSignal, 0.5 V);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Offset; CSC::DMD::BYPASS @ R=0.50V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 24 * idStep_mw,mw_chIdx,testName,"off  bypass @ R0.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 25 * idStep_mw,mw_chIdx,testName,"off  bypass @ R0.5V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=0.50V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 26 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R0.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 27 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R0.5V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 12MHz @ R=0.50V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 28 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R0.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 29 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R0.5V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 100MHz @ R=0.50V //////////////////
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 30 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R0.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBasePoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 31 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R0.50V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

// *********************************************************************
// ***********        Cal BASE_P Gain @ R=4.0V        ************
// *********************************************************************
   if( brdVersion <=3)
   {
      inst()->pmu()->setVMeasRange(loopSignal,10 V,-1);
   }
   else
   {
      setDMMVoltMode(10  V , 0, 1, waitDMMReady);
   }


   awg->setAwgHfRange(loopSignal, 3.3 V  );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     									////////////////// AWG_HF_Gain; CSC::DMD::BYPASS @ R=4V //////////////////	
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, HIGH_FREQUENCY, 0);		  // workaround - command incorrect for writing cal-gain to address of LF/HF

   awg->setAwgHfBaseline(loopSignal, 3 V,  0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  if( doCal )
   {
      localFail+=displayDcDataOSI(testId + 32 * idStep_mw,mw_chIdx,testName,"Gain    bypass @ R4V init",U_V,3.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      gain = results[mw_chIdx] - 3.0;
      gain = gain * 4.48 / 3;
      gain = gain / resolutionBaseHf;
      gain = gain * (-1);
      if(gain >= 0)    {	lsbs= (signed int)(gain+0.5);     }
      else	 	      {  lsbs= (signed int)(gain-0.5);  	}
      awg->setAwgCalibrationBaseLinePositiveGain(loopSignal, HIGH_FREQUENCY, (int)lsbs); 	// workaround - command incorrect for writing cal-gain to address of LF/HF
      awg->setAwgHfBaseline(loopSignal, 3 V,  0 V );
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  }
   localFail+=displayDcDataOSI(testId + 33 * idStep_mw,mw_chIdx,testName,"Gain    bypass @ R4V cal check",U_V,3.0,results[mw_chIdx],100,100, 9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );

   ML_END(localFail);


   if( brdVersion <=3)
   {
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_DISCONNECT);

   }
   else
   {
      inst()->connectDMM(slot(), dmm::OPEN);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_DISCONNECT);
   }


   LOOP_END;




// ***********************************************************************************************************************
// ***********************************************************   AWG_HF - Cal BASE_N  ****************************
// ***********************************************************************************************************************

   loop_TestId = main_testId + idStep_mw * 50;
   AWG_LOOP;

   if( doCal ) sprintf(testName,"Cal HF AWG BasN");
   else sprintf(testName,"Chk HF AWG BasN");

    if( brdVersion <=3)
   {
      inst()->pmu()->setVMeasRange(loopSignal,1 V,-1);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_LOOP_BACK_N);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_LOOP_BACK_N);

   }
   else
   {
      setDMMVoltMode(0.1  V , 0, 1, waitDMMReady);
      inst()->connectDMM(slot(), dmm::VMEAS_CALN);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_LOOP_BACK_N);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_SINGLE_N);
   }

   ml_testId = loop_TestId;
   ML_BEGIN;
   localFail = false;
   testId = ml_testId;

// **************************************************************************
// **************** AWG_HF - Cal BASE_N @ R=4V *****************
// *************************************************************************


   awg->setAwgHfRange(loopSignal, 3.3 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     									////////////////// AWG_HF_Offset; CSC::DMD::BYPASS @ R=4V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId,mw_chIdx,testName,"off  bypass @ R4V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName,"off  bypass @ R4V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=4V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 2 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R4V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 3 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R4V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 12MHz @ R=4V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 4 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R4V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 5 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R4V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 100MHz @ R=4V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 6 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R4V init",U_V,0,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 7 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R4V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// ***********************************************************************************
// *************    AWG_HF -    Cal BASE_N Offset @ R=2V       **************
// **********************************************************************************

   awg->setAwgHfRange(loopSignal, 2.0 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Offset; CSC::DMD::BYPASS @ R=2V //////////////////	
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 8 * idStep_mw,mw_chIdx,testName,"off  bypass @ R2V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 9 * idStep_mw,mw_chIdx,testName,"off  bypass @ R2V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 10 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R2V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 11 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R2V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 12MHz @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 12 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R2V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 13 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R2V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 100MHz @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 14 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R2V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 15 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R2V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ***********************************************************************************
// ************   AWG_HF -     Cal BASE_N Offset @ R=1V       *************
// **********************************************************************************

   awg->setAwgHfRange(loopSignal, 1.0 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Offset; CSC::DMD::BYPASS @ R=1V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 16 * idStep_mw,mw_chIdx,testName,"off  bypass @ R1V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 17 * idStep_mw,mw_chIdx,testName,"off  bypass @ R1V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=1V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 18 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R1V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 19 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R1V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 12MHz @ R=1V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 20 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R1V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 21 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R1V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 100MHz @ R=1V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 22 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R1V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 23 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R1V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// ***********************************************************************************
// ************   AWG_HF -    Cal BASE_N Offset @ R=0.5V      *************
// **********************************************************************************

   awg->setAwgHfRange(loopSignal,  0.5 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Offset; CSC::DMD::BYPASS @ R=0.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);		   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 24 * idStep_mw,mw_chIdx,testName,"off  bypass @ R0.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 25 * idStep_mw,mw_chIdx,testName,"off  bypass @ R0.5V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );						////////////////// AWG_HF_Offset; 1.2MHz @ R=0.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 26 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R0.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 27 * idStep_mw,mw_chIdx,testName,"off  1.2MHz @ R0.5V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 12MHz @ R=0.5V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 28 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R0.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 29 * idStep_mw,mw_chIdx,testName,"off   12MHz @ R0.5V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeOffset(loopSignal, HIGH_FREQUENCY, 0);	   // init offset_cal_values - depending on range + filter
   awg->setAwgHfBaseline(loopSignal, 0 V, 0 V );							////////////////// AWG_HF_Offset; 100MHz @ R=0.5V //////////////////
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 30 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R0.5V init",U_V,0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgBaseNoffset(loopSignal,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 31 * idStep_mw,mw_chIdx,testName,"off  100MHz @ R0.5V cal check",U_V,0,results[mw_chIdx],100,100,6 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// *********************************************************************
// ***********        Cal BASE_N Gain @ R=4.0V        ************
// *********************************************************************
   if( brdVersion <=3)
   {
      inst()->pmu()->setVMeasRange(loopSignal,10 V,-1);
   }
   else
   {
      setDMMVoltMode(10  V , 0, 1, waitDMMReady);
   }


   awg->setAwgHfRange(loopSignal, 3.3 V  );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     									////////////////// AWG_HF_Gain; CSC::DMD::BYPASS @ R=4V //////////////////	
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal) awg->setAwgCalibrationBaseLineNegativeGain(loopSignal, HIGH_FREQUENCY, 0);

   awg->setAwgHfBaseline(loopSignal, 0 V, 3 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 32 * idStep_mw,mw_chIdx,testName,"Gain    bypass @ R4V init",U_V,3.0,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      gain = results[mw_chIdx] - 3.0;
      gain = gain * 4.48 / 3;
      gain = gain / resolutionBaseHf;
      gain = gain * (-1);
      if(gain >= 0)    {	lsbs= (signed int)(gain+0.5);     }
      else	 	      {  lsbs= (signed int)(gain-0.5);  	}
      awg->setAwgCalibrationBaseLineNegativeGain(loopSignal, HIGH_FREQUENCY, (int)lsbs);
      awg->setAwgHfBaseline(loopSignal, 0 V,  3 V );
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   }
   localFail+=displayDcDataOSI(testId + 33 * idStep_mw,mw_chIdx,testName,"Gain    bypass @ R4V cal check",U_V,3.0,results[mw_chIdx],100,100, 9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
   awg->setAwgHfBaseline(loopSignal, 0 V,  0 V );

   ML_END(localFail);


   if( brdVersion <=3)
   {
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_DISCONNECT);

   }
   else
   {
      inst()->connectDMM(slot(), dmm::OPEN);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_LF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_DISCONNECT);
   }




   LOOP_END;








//***********************************************************************************************************************
//************************************************************   AWG_HF - GAIN    **********************************
//***********************************************************************************************************************

     //------------------------------------------------------------------------------------
     //--------------------------------- HF AWG setup ----------------------------------------
     //------------------------------------------------------------------------------------

     awg->setAwgHfFilter(sig(), F_1P2_MHZ);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfRange(sig(),3 V );  									// 3 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfBaseline(sig(), 0 V,  0 V );

   amplitude = 0.00 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateHfAwgOutput( sig(), &hf_pFS_Wave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );




   loop_TestId = main_testId + idStep_mw * 100;
   AWG_LOOP;
   if( doCal ) sprintf(testName,"Cal HF AWG GAIN");
   else sprintf(testName,"Chk HF AWG GAIN");


   if( brdVersion <=3)
   {
      inst()->pmu()->setVMeasRange(loopSignal,10 V,-1);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_LOOP_BACK_P);
      inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_LOOP_BACK_P);

   }
   else
   {
      setDMMVoltMode(10  V , 0, 1, waitDMMReady);
      inst()->connectDMM(slot(), dmm::VMEAS_CALP);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_LOOP_BACK_P);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_SINGLE_P);
   }

   ml_testId  = loop_TestId;
   ML_BEGIN;
   localFail = false;
   testId = ml_testId;

//*************************************************************
//*********** AWG_HF - Cal Gain @ R=4V **
//************************************************************

   awg->setAwgHfRange(loopSignal, 3.3 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Gain; CSC::DMD::BYPASS @ R=4V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range

   amplitude = 3.00 V;
   hf_pFS_Wave.setAmplitude(amplitude);			// set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId,mw_chIdx,testName,"bypass @ R4V init",U_V, 3.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 3 V ,&hf_pFS_Wave ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName,"bypass @ R4V cal check",U_V, 3.00,results[mw_chIdx],100,100,9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     				////////////////// AWG_HF_Gain; 1.2MHz @ R=4V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					      // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 2 * idStep_mw,mw_chIdx,testName,"1.2MHz @ R4V init",U_V, 3.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 3 V ,&hf_pFS_Wave ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 3 * idStep_mw,mw_chIdx,testName,"1.2MHz @ R4V cal check",U_V, 3.00,results[mw_chIdx],100,100,9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     				////////////////// AWG_HF_Gain; 12MHz @ R=4V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					      // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 4 * idStep_mw,mw_chIdx,testName," 12MHz @ R4V init",U_V, 3.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 3 V ,&hf_pFS_Wave ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 5 * idStep_mw,mw_chIdx,testName," 12MHz+@ R4V cal check",U_V, 3.00,results[mw_chIdx],100,100,9  mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);     				////////////////// AWG_HF_Gain; 100MHz @ R=4V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					      // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 6 * idStep_mw,mw_chIdx,testName,"100MHz @ R4V init",U_V, 3.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 3 V ,&hf_pFS_Wave ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 7 * idStep_mw,mw_chIdx,testName,"100MHz @ R4V cal check",U_V, 3.00,results[mw_chIdx],100,100,9 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


//*************************************************************
//*********** AWG_HF - Cal Gain @ R=2V  **************
//************************************************************

     awg->setAwgHfRange(loopSignal, 2.0 );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Gain; CSC::DMD::BYPASS @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range

   amplitude = 2.0 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 8 * idStep_mw,mw_chIdx,testName,"bypass @ R2V init",U_V, 2.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 2 V ,&hf_pFS_Wave ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 9 * idStep_mw,mw_chIdx,testName,"bypass @ R2V cal check",U_V, 2.00,results[mw_chIdx],100,100,8 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     				////////////////// AWG_HF_Gain; 1.2MHz @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 10 ms);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 10 * idStep_mw,mw_chIdx,testName,"1.2MHz @ R2V init",U_V, 2.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 2 V ,&hf_pFS_Wave ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 11 * idStep_mw,mw_chIdx,testName,"1.2MHz @ R2V cal check",U_V, 2.00,results[mw_chIdx],100,100,8 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     				////////////////// AWG_HF_Gain; 12MHz @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 12 * idStep_mw,mw_chIdx,testName,"12MHz  @ R2V init",U_V, 2.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 2 V ,&hf_pFS_Wave ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 13 * idStep_mw,mw_chIdx,testName,"12MHz  @ R2V cal check",U_V, 2.00,results[mw_chIdx],100,100,8 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);     				////////////////// AWG_HF_Gain; 100MHz @ R=2V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 14 * idStep_mw,mw_chIdx,testName,"100MHz @ R2V init",U_V, 2.00,results[mw_chIdx],100,100,800 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 2 V ,&hf_pFS_Wave,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 15 * idStep_mw,mw_chIdx,testName,"100MHz @ R2V cal check",U_V, 2.00,results[mw_chIdx],100,100,8 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());




//*************************************************************
//*********** AWG_HF - Cal Gain @ R=1.0V  **************
//************************************************************  #if false

     awg->setAwgHfRange(loopSignal, 1.0 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Gain; CSC::DMD::BYPASS @ R=1.0V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range

   amplitude = 1.0 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 16 * idStep_mw,mw_chIdx,testName,"bypass @ R1V init",U_V, 1.00,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 1 V ,&hf_pFS_Wave ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 17 * idStep_mw,mw_chIdx,testName,"bypass @ R1V cal check",U_V, 1.00,results[mw_chIdx],100,100,7 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     				////////////////// AWG_HF_Gain; 1.2MHz @ R=1.0V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 18 * idStep_mw,mw_chIdx,testName,"1.2MHz @ R1V init",U_V, 1.00,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 1 V ,&hf_pFS_Wave ,results[mw_chIdx]);
   }
   localFail+=displayDcDataOSI(testId + 19 * idStep_mw,mw_chIdx,testName,"1.2MHz @ R1V cal check",U_V, 1.00,results[mw_chIdx],100,100,7 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     				////////////////// AWG_HF_Gain; 12MHz @ R=1.0V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 20 * idStep_mw,mw_chIdx,testName,"12MHz  @ R1V init",U_V, 1.00,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 1 V ,&hf_pFS_Wave,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 21 * idStep_mw,mw_chIdx,testName,"12MHz  @ R1V cal check",U_V, 1.00,results[mw_chIdx],100,100,7 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);     				////////////////// AWG_HF_Gain; 100MHz @ R=1.0V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					      // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 22 * idStep_mw,mw_chIdx,testName,"100MHz @ R1V init",U_V, 1.00,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 1 V ,&hf_pFS_Wave,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 23 * idStep_mw,mw_chIdx,testName,"100MHz @ R1V cal check",U_V, 1.00,results[mw_chIdx],100,100,7 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



//*************************************************************
//*********** AWG_HF - Cal Gain @ R=0.5V  **********
//************************************************************

     awg->setAwgHfRange(loopSignal, 0.5 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   awg->setAwgHfFilter(loopSignal, CSC::DMD::BYPASS);     				////////////////// AWG_HF_Gain; CSC::DMD::BYPASS @ R=0.50V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range

   amplitude = 0.5 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 24 * idStep_mw,mw_chIdx,testName,"bypass @ R0.50V init",U_V, 0.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 0.5 V ,&hf_pFS_Wave,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 25 * idStep_mw,mw_chIdx,testName,"bypass @ R0.50V cal check",U_V, 0.50,results[mw_chIdx],100,100,6.5 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());


   awg->setAwgHfFilter(loopSignal, F_1P2_MHZ);     				////////////////// AWG_HF_Gain; 1.2MHz @ R=0.50V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
    results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
  if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 26 * idStep_mw,mw_chIdx,testName,"1.2MHz @ R0.50V init",U_V, 0.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 0.5 V ,&hf_pFS_Wave,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 27 * idStep_mw,mw_chIdx,testName,"1.2MHz @ R0.50V cal check",U_V, 0.50,results[mw_chIdx],100,100,6.5 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_12_MHZ);     				////////////////// AWG_HF_Gain; 12MHz @ R=0.50V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 29 * idStep_mw,mw_chIdx,testName,"12MHz  @ R0.50V init",U_V, 0.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 0.5 V ,&hf_pFS_Wave,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 30 * idStep_mw,mw_chIdx,testName,"12MHz  @ R0.50V cal check",U_V, 0.50,results[mw_chIdx],100,100,6.5 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());



   awg->setAwgHfFilter(loopSignal, F_100_MHZ);     				////////////////// AWG_HF_Gain; 100MHz @ R=0.50V //////////////////
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait);
   if( doCal)       awg->setAwgCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  // depending on Filter + Range
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1 ms);
   updateHfAwgOutput(loopSignal, &hf_pFS_Wave);
   results[mw_chIdx] = measVoltage(loopSignal , 10 ms  );
   if( doCal)
   {
      localFail+=displayDcDataOSI(testId + 31 * idStep_mw,mw_chIdx,testName,"100MHz @ R0.50V init",U_V, 0.50,results[mw_chIdx],100,100,200 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      results[mw_chIdx]=adjustHfAwgGain(loopSignal, 0.5 V ,&hf_pFS_Wave,results[mw_chIdx] );
   }
   localFail+=displayDcDataOSI(testId + 32 * idStep_mw,mw_chIdx,testName,"100MHz @ R0.50V cal check",U_V, 0.50,results[mw_chIdx],100,100,6.5 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());

   ML_END(localFail);


   if( brdVersion <=3)
       {
	  inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_DISCONNECT);
	  inst()->mux()->connect(loopSignal  , PMU_PATH       , MUX_DISCONNECT);

       }
   else
   {
      inst()->connectDMM(slot(), dmm::OPEN);
      inst()->mux()->connect(loopSignal  , SIGNAL_PATH_HF , MUX_DISCONNECT);
      inst()->mux()->connect(loopSignal  , CAL_BUS        , MUX_DISCONNECT);
   }



   LOOP_END;



   amplitude = 0.00 V;
   hf_pFS_Wave.setAmplitude(amplitude);				  // set Amplitude
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),1 ms);
   updateHfAwgOutput(sig(), &hf_pFS_Wave);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms);

   setClk( sig() ,HIGH_FREQUENCY ,  200E6, CLOCK_1 ,false);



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
	awg->readAwgCalDataFromEeprom(sig());
	printf("\n\n*** F A I L !!!  =>  HF AWG cal datas are  n o t  written to eeprom ***\n\n");
     }

  }
   delete wf_pFS;
   delete wf_nFS;

   return result();
}

#if (ADC_DAC_DELAY_CAL)
bool MultiWaveCalAdcDac::memCalDacAdcOSI (
    int 		slot,
    int 		memType  //memType == 0 is ADC, 1 is DAC
)
{
    int 		bitSel;
    int 		calStep;
    int 		channel;

    int 		bitFailFlag;
    int 		prevPassFail;
    int 		negEdge;
    int 		posEdge;
    int 		idealTapValue;
    int 		instSlot;
    int		    time_count;
    int		    timeout_flag;
    int         testerId = 0;  //OSI
    char        comment[256];
    unsigned int read_data;
    unsigned int write_data;
    unsigned int err_count = 0;
    bool        localFail;

    CSCMultiWaveTypeGenerator *awg;

    awg = inst()->awg();
    setChannel(allAwgChannels());

    setPass();

    CSCMessageDriverInterface *DIf = CSCMessageDriverInterface::getInstance();

    std::stringstream	sbuf;

    instSlot   = slot;
    DiagSupportLib::SetSlotNumber(instSlot);

    //****************************************************************
    //* This block is used to determine the IC firmware revision
    //****************************************************************
    csc::UINT32	IC_Reg   = 0x40034;
    csc::UINT32	regVal;
    csc::UINT32	rev;
    csc::UINT32	ver;

    DIf->writeData(slot, IC_Reg, 0);
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10E-6);
    regVal = DIf->readData(slot, IC_Reg);
    PhxUtils::DmdBus_waitSecDly(slot,10E-6);
    rev = ((regVal >> 8) & 0xFF );  // board revision  bit 8..15
    ver = ((regVal >> 0) & 0xFF );  // board version  bit 0..7

    DIf->writeData(slot, IC_Reg, 1);
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10E-6);
    regVal = DIf->readData(slot, IC_Reg);
    PhxUtils::DmdBus_waitSecDly(slot,10E-6);

    if (rev * 100000 + ver * 1000 + (regVal & 0xFFFF) < 101004) {
        sbuf << "IC rev:" << rev << "." << ver << "." << (regVal & 0xFFFF);
        sbuf << "; Expected IC rev:1.1.4 and above";
        //OSI
        m_dlog->DLogFailMessage(slot,MW_TR_NO_INT,testerId,DiagSupportLib::GetExternalName(), sbuf.str().c_str());
        setFail();
        return(result());
    }
    else {
        m_dlog->DLogPassMessage(slot, MW_TR_NO_INT, testerId, "", "");
    }
    //****************************************************************
    //* End of IC firmware revision checking
    //****************************************************************

    localFail = false;

    if (memType)
    {
        testerId += 1000;
    }

    //************************************************************************************
    //* If the first try of the calibration fails, one more chance is given.
    //************************************************************************************
    for (int cal_try = 0; cal_try < 2; cal_try++) {

//        if (cal_try == 0)   m_dlog->DLogTestMessage (0,"The first calibration try.\n");
//        else		        m_dlog->DLogTestMessage(0,"Give one more chance to try.\n");

        setPass();

		// The following note is important, do NOT delete the block. -- CWLEE
  		// The pipe select registers must be initailized to zero, otherwise the
  		// ADC/DAC training will be fail all the time.
  		for (channel = 0; channel < 4; channel++) {
     		for (int i = 0; i < 4; i++) {
        		DIf->writeData(instSlot,
							0x40fe4 + i * 4 + 0x8000 * channel, 0x04924924);
        		DIf->writeData(instSlot,
							0x40fa4 + i * 4 + 0x8000 * channel, 0x04924924);
     		}
  		}
		// end of important block  -- CWLEE

        //**************************************************************************
        // there are four channels on the MW, each with an ADC and DAC RAM interface
        //
        // How the ADC/DAC channels map to the 8 channels on multiwave board
        //        ADC                 DAC             CHAN
        //         0                   1                1
        //         2                   3                2
        //         4                   5                3
        //         6                   7                4
        //**************************************************************************
        for (channel = 0; channel < 4; channel++) {

            sbuf << endl;
            if (memType == 0) {
                sbuf << "Channel " << channel
                     << " ADC RAM Calibration - * indicates bad idelay tap value"
                     << endl;
            }
            else {
                sbuf << "Channel " << channel
                     << " DAC RAM Calibration - * indicates bad idelay tap value"
                     << endl;
            }
            sbuf << "------------------------------------------------------------------"
                 << endl;
            sbuf << " 0         10        20        30        40        50        60  "
                 << " <- Idelay Tap Value, 0 to 63"
                 << endl;
            sbuf << "|     +    +    +    +    +    +    +    +    +    +    +    +   "
                 << "|" << endl;

            //**********************************************************************
            //* the memory interface is 36 bits wide, but 4 of the bits are accessed
            //* differently
            //**********************************************************************
            for (bitSel = 0; bitSel < 36; bitSel ++) {
                //------------------------------------------------------
                // write data to be read back for cal, alternating 0 & 1s for the
                // bit being calibrated
                // Reg 0x500 IC_ADC_MEM_ADDR_BUS_W
                DIf->writeData(instSlot,
                                    0x40500 + (memType * 0x200) + (0x8000 * channel),
                                    0x0); // memory start address

                //************************************************************************
                // write alternating data to 10 locations (this is largest number of
                // locations that will read back at full speed via the register interface)
                //************************************************************************
                for (int i = 0; i < 10; i ++) {
                    if ((bitSel == 16) || (bitSel == 17) ||
                        (bitSel == 34) || (bitSel == 35)) { //triggers
                        if 	  (bitSel == 16) 	write_data =  (i & 0x1);
                        else if (bitSel == 17) 	write_data =  (i & 0x1) << 1;
                        else if (bitSel == 34) 	write_data =  (i & 0x1) << 2;
                        else 				    write_data =  (i & 0x1) << 3;

                        // Reg 0x50C IC_ADC_MEM_SYNC_W
                        DIf->writeData(instSlot,
                                    0x4050c + (memType * 0x200) + (0x8000 * channel),
                                    write_data); // memory write trigger data

                        write_data = 0;
                    }
                    else if (bitSel < 16) {
                        write_data =  (i & 0x1) <<  bitSel;
                    }
                    else {
                        write_data =  (i & 0x1) << (bitSel - 2);
                    }

                    // Reg 0x508 IC_ADC_MEM_DATA_W
                    DIf->writeData(instSlot,
                                    0x40508 + (memType * 0x200) + (0x8000 * channel),
                                    write_data); // memory write data
                } //end for i

                //**********************************************************************
                //* begin calibration
                //* the HW allows the data to be caputured on one of two rising or one
                //* falling edge of the clock, so up to three cal steps may be required
                //**********************************************************************
                for (calStep = 0; calStep < 3; calStep++) {
                    if (calStep == 0) {
#                       if (!VERSION)
                        // Reg IC_ADC_CAL_RAM_PIP_SEL
                        // set capture to posedge of clock
                        DIf->writeData(instSlot,
                                            0x40524 + (memType * 0x200) + (0x8000 * channel),
                                            (bitSel << 8) + 0x80);
#                       else // VERSION
                        // set capture to posedge of clock
                        DIf->writeData(instSlot,
                                            0x40fe4 + ((bitSel / 9) * 4) - (memType * 0x40) +
                                            (0x8000 * channel),
                                            0x4 << ((bitSel % 9) * 3));
#                       endif // VESRION
                    }
                    else if (calStep == 1) {
                        // set capture to negedge of clock
#                       if (!VERSION)
                        DIf->writeData(instSlot,
                                            0x40524 + (memType * 0x200) + (0x8000 * channel),
                                            (bitSel << 8) + 0x81);
#                       else // VERSION
                        DIf->writeData(instSlot,
                                            0x40fe4 + ((bitSel / 9) * 4) - (memType * 0x40) +
                                            (0x8000 * channel),
                                            0x5 << ((bitSel % 9) * 3));
#                       endif // VESRION

                    }
                    else  if (calStep == 2) {
                        // set capture to posedge of clock, one cycle later
#                       if (!VERSION)
                        DIf->writeData(instSlot,
                                            0x40524 + (memType * 0x200) + (0x8000 * channel),
                                            (bitSel << 8) + 0x82);
#                       else // VERSION
                        DIf->writeData(instSlot,
                                            0x40fe4 + ((bitSel / 9) * 4) - (memType * 0x40) +
                                            (0x8000 * channel),
                                            0x6 << ((bitSel % 9) * 3));
#                       endif // VESRION
                    }

                    sbuf << "|";
                    prevPassFail = 0;
                    negEdge = 0;
                    posEdge = 0;

                    for (int idelayStep = 0; idelayStep < 64; idelayStep++) {
                        //adjusting idelay
                        // 0x40 selects no IDELAY value change, HW powers up at tap 0
                        if (idelayStep == 0) { //reset the tap value for the first pass
#                           if (!VERSION)
                            // Reg IC_ADC_CAL_RAM_IDELAY
                            DIf->writeData(instSlot,
                                                0x40f84 - (memType * 0x4) + (0x8000 * channel),
                                                (bitSel << 8) + 0xc0);
#                           else
                            // 0x40 selects default iDelay tap value which is zero in HW
                            DIf->writeData(instSlot,
                                                0x40fc0 + ((bitSel / 4) * 4) - (memType * 0x40) +
                                                (0x8000 * channel),
                                                0xc0 << ((bitSel % 4) * 8));
#                           endif // VERSION
                        }
                        else {
                            // IDELAY value
#                           if (!VERSION)
                            DIf->writeData(instSlot,
                                                0x40f84 - (memType * 0x4) + (0x8000 * channel),
                                                (bitSel << 8) + (idelayStep-1) + 0x80);
#                           else
                            DIf->writeData(instSlot,
                                                0x40fc0 + ((bitSel / 4) * 4) - (memType * 0x40) +
                                                (0x8000 * channel),
                                                (0x80 + (idelayStep-1)) << ((bitSel % 4) * 8));
#                           endif // VERSION
                        }

#                       if (VERSION)
                        //trigger iDelay update
                        DIf->writeData(instSlot,
                                            0x40ffc - (memType * 0x40) + (0x8000 * channel),
                                            0x3); // Force new IDELAY values

                        //wait for idelay update to complete
                        //first read may be too quick, so its value is ignored
                        read_data = DIf->readData(instSlot, 0x40ffc - (memType * 0x40) + (0x8000 * channel));

                        time_count   = 5000;
                        timeout_flag = 0;
                        do {
			    read_data = DIf->readData(instSlot, 0x40ffc - (memType * 0x40) + (0x8000 * channel));
                            time_count--;
                        } while ((read_data & 0x4) && (time_count > 0));
                        if (time_count == 0) {
                            sbuf << "Error : chan=" << channel << ", bitSelect=" << bitSel << ", IDelayStep="
                                 << idelayStep << ", ==> Reading data timeout" << endl;
                            timeout_flag = 1;
                            err_count++;
                            setFail();
                        }

#                       endif // VERSION

                        // Reg 0x504 IC_ADC_MEM_ADDR_BUS_R
                        // sets the read address and starts the read from ram to fifo
                        // at full speed
                        DIf->writeData(instSlot,
                                            0x40504 + (memType * 0x200) + (0x8000 * channel),
                                            0x0);

                        //------------------------------------------
                        //read back the data and check for pass/fail
                        bitFailFlag = 0;
                        for (int i = 0; i < 10; i ++) {
                            // Reg 0x510 IC_ADC_MEM_DATA_R
			    read_data = DIf->readData(instSlot, 0x40510 + (memType * 0x200) + (0x8000 * channel));

                            // readback of trigger bits is reverse of a write sequence,
                            // read data then trigger
                            if ((bitSel == 16) || (bitSel == 17) ||
                                (bitSel == 34) | (bitSel == 35)) { //triggers
                                // Reg 0x514 IC_ADC_MEM_SYNC_R
                                read_data = DIf->readData(instSlot, 0x40514 + (memType * 0x200) + (0x8000 * channel));

                                if (bitSel == 16) 	    write_data =  (i & 0x1) <<  0;
                                else if (bitSel == 17) 	write_data =  (i & 0x1) <<  1;
                                else if (bitSel == 34) 	write_data =  (i & 0x1) <<  2;
                                else if (bitSel == 35) 	write_data =  (i & 0x1) <<  3;
                            }
                            else if (bitSel < 16) {
                                write_data =  (i & 0x1) <<  bitSel;
                            }
                            else {
                                write_data =  (i & 0x1) << (bitSel - 2);
                            }

                            if (read_data != write_data) {
                                bitFailFlag = 1;
                                i = 10;    //end loop, bit failure detected
                            } //end if
                        } //end for i

                        if (bitFailFlag == 1) {
                            sbuf << "*";

                            if (prevPassFail == 1) {
                                //this will detect the last good to bad transition
                                posEdge = idelayStep;
                            }
                        }
                        else {
                            sbuf << " ";

                            if (idelayStep == 1){
                                if (prevPassFail == 0) {
                                    //this will detect the last first bad to good transistion
                                    negEdge = idelayStep;
                                }
                            }
                            else{
                                // checking idelayStep prevents moving negEdge from a single
                                // temporary good point
                                if ((prevPassFail == 0) & (posEdge != (idelayStep - 1))) {
                                    // this will detect the first bad to good transistion
                                    negEdge = idelayStep;
                                }
                            }
                        }

                        prevPassFail = !bitFailFlag;
                        //------------------------------------------
                    } // end for idelayStep

                    // determine proper idelay value
                    // this can happen if there are no errors, or there was an error
                    // for every idelay value
                    if ((posEdge == 0) && (negEdge == 0)) {
                        if (prevPassFail == 0) //this indicates that no idelay value was good
                            idealTapValue = -1;  //set to -1 to indicate bad calibration
                        else
                            idealTapValue = 31; //set to midpoint
                    }
                    else if (negEdge == 0) {//the ideal idelay value is 2ns prior to
                                            //the edge detected
                                            // 27 taps is 2.025ns, which is ~1/2 pipe for DAC, leaving the
                                            // same margin for ADC to make cal more successful
                        idealTapValue = posEdge - 27;
                    }
                    else {      //the ideal idelay value is 2ns after the edge detected
                        idealTapValue = negEdge + 27;
                    }

                    //display cal step information
                    if (calStep == 0) {
                        sbuf << "|: Posedge Bit " << dec << bitSel;
                    }
                    else if (calStep == 1) {
                        sbuf << "|: Negedge Bit " << dec << bitSel;
                    }
                    else if (calStep == 2) {
                        sbuf << "|: Posedge +1 Pipe Bit " << dec << bitSel;
                    }

                    //sbuf << ", negEdge/posEdge=" << negEdge << "/" << posEdge;
                    sbuf << ", idealTapValue = " << idealTapValue;

                    if (timeout_flag == 1) {
                        timeout_flag = 0;
                        sbuf << " *** Hardware busy ***" << endl;
                    }
                    else
                    if ((idealTapValue < 0) || (idealTapValue > 63)) {
                        if (calStep < 2) {
                            sbuf << " *calStep++" << endl;
                        }
                        else {
                            err_count++;
                            setFail();
                            this->ReportMsrmntResult(keTR_FAILED);

                            sbuf << " ***CAL FAILED***" << endl;

#                           if (!VERSION)
                            // restore bit back to default settings
                            // set capture to posedge of clock, default setting
                            DIf->writeData(instSlot,
                                                0x40524 + (memType * 0x200) + (0x8000 * channel),
                                                (bitSel << 8) + 0x80);

                            // set default IDELAY value
                            DIf->writeData(instSlot,
                                                0x40f84 - (memType * 0x4) + (0x8000 * channel),
                            (bitSel << 8) + 0x40 + 0x80);
#                           else
                            //restore bit back to default settings
                            // set default IDELAY value
                            DIf->writeData(instSlot,
                                                0x40fc0 + ((bitSel / 4) * 4) - (memType * 0x40) +
                                                (0x8000 * channel),
                                                0xc0 << ((bitSel % 4) * 8));
#                           endif // VERSION
                        }
                    }
                    else {
                        this->ReportMsrmntResult(keTR_PASSED);
                        sbuf << endl;

                        // if cal was successful, set the idelay value so the bit is in cal
                        // set calibrated IDELAY value
#                       if (!VERSION)
                        DIf->writeData(instSlot,
                                            0x40f84 - (memType * 0x4) + (0x8000 * channel),
                                            (bitSel << 8) + idealTapValue + 0x80);
#                       else
                        DIf->writeData(instSlot,
                                            0x40fc0 + ((bitSel / 4) * 4) - (memType * 0x40) +
                                            (0x8000 * channel),
                        (idealTapValue + 0x80) << ((bitSel % 4) * 8));
#                       endif  // VERSION

                        // end calStep loop, calibration is already done, no need to
                        // try negedge
                        calStep = 3;
                    }

#                   if (VERSION)
                    //trigger iDelay update
                    DIf->writeData(instSlot,
                                        0x40ffc - (memType * 0x40) + (0x8000 * channel),
                                        0x3); // Force new IDELAY values

                    //wait for idelay update to complete
                    //first read may be too fast so it is ignored
                    read_data = DIf->readData(instSlot, 0x40ffc - (memType * 0x40) + (0x8000 * channel));

                    time_count   = 5000;
                    do {
                        read_data = DIf->readData(instSlot, 0x40ffc - (memType * 0x40) + (0x8000 * channel));
                        time_count--;
                    } while ((read_data & 0x4) && (time_count > 0));
                    if (time_count == 0) {
                        sbuf << "Error : chan=" << channel << ", bitSelect=" << bitSel
                             << ", delay update fail" << endl;
                        err_count++;
                        setFail();
                    }
#                   endif  // VERSION
                } //end for calStep
            } //end for bitSel
            //OSI
            if (memType == 0)
            {
                sprintf(comment, "ADC Cal, try number %d", cal_try);
            }
            else
            {
                sprintf(comment, "DAC Cal, try number %d", cal_try);
            }
            localFail+=displayDcDataOSI(testerId, channel, "", comment, U_INT, 0, err_count, 100,100,
                                        0, 0, 0, 0, 0, 0, DiagSupportLib::GetSlotNumber());
        } //end for channel
        if (result() == true) break;
        testerId += 10;
    } //end for cal_try

    //  printCalString(sbuf);

    if(result() == true) {
        awg->writeAwgCalDataToEeprom(sig());
    }
    else {
        awg->readAwgCalDataFromEeprom(sig());
    }

    return(result());

}


void MultiWaveCalAdcDac::registerTask()
{
}

bool MultiWaveCalAdcDac::test()
{

   bool	pass_flag = true;
   const char *testName = "Align ADC-DAC RAM Interface";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);

   //memType = 0 is ADC, 1 is DAC
   if (memCalDacAdcOSI( slot(), 0) == false) pass_flag = false;

   if (memCalDacAdcOSI( slot(), 1) == false) pass_flag = false;

   return pass_flag;

}
#endif  // ADC_DAC_DELAY_CAL

void MultiWaveCalLfAdc::registerTask()
{
}

void MultiWaveTestLfAdc::registerTask()
{
}

bool MultiWaveCalLfAdc::test()
{
   const char *testName = "Calibrate LF ADC";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   return doTest(true);
}


bool MultiWaveTestLfAdc::test()
{
   const char *testName = "Verify LF ADC";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   return doTest(false);
}


void MultiWaveDoLfAdc::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddsFreq;


   if(brdVersion >=2)
   {
      maxDDS= 400E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 356E6;
   }


   divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      //inst()->setAwgHfClock(signals,onOff);
      inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      //inst()->setAwgLfClock(signals,onOff);
      inst()->setAcpLfClock(signals,onOff);
   }


}
double MultiWaveDoLfAdc::sampleLF_DC( signed int loopSignal , CSCMultiWaveArbitraryWave  *acpWave  )
{
   DspWaveform *acpDspWave;
   double  mean;

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );   							//  wait for HW settling

   inst()->armAcp(loopSignal,acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  1 ms );   				//  wait for ADC settling
   inst()->startAcp(loopSignal);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
   inst()->waitForAcpCaptureFinish(loopSignal);
   inst()->stopAcp(loopSignal);

   inst()->memory()->getWaveform(loopSignal,acpWave);
   acpDspWave = acpWave->getDspWaveform();
   acpDspWave->meanStdMeas( DspWaveform::wfcValue, &mean, NULL, NULL,	NULL    ) ;
   delete acpWave->getDspWaveform();
   return( mean);


}


double MultiWaveDoLfAdc::adjustLFADCoffset( signed int loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target )
{
   signed int lsbs=0;
   signed int n=0;
   double resolution = range / 0x800000; // 1 << 23
   double dc = 1E12;

   dc= sampleLF_DC( loopSignal , acpWave  );

   while( n< 4 && fabs(dc-target ) > ( 100 uV ))
   {
      lsbs += (signed int)round( ( target-dc) /resolution );
      inst()->acp()->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, lsbs);
      dc= sampleLF_DC( loopSignal , acpWave  );
      n++;

   }
   return( dc );
}


double MultiWaveDoLfAdc::adjustLFADCgain( signed int loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target )
{
   signed int lsbs=0;
   signed int n=0;
   double resolution = range / 0x800000; // 1 << 23
   double scale=range/target;
   double dc=10E12;


   dc= sampleLF_DC( loopSignal , acpWave  );

   while ( n<4 && fabs( target-dc) > ( 0.0001 * target))
   {
      lsbs += (signed int)round( ( target-dc) /resolution * scale);
      inst()->acp()->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, lsbs);
      dc= sampleLF_DC( loopSignal , acpWave  );
      n++;
   }
   return( dc );
}

#if (DUMP_LF_ADC_REG)
void MultiWaveDoLfAdc::DumpReg()
{
	unsigned int data;
	unsigned int ch_offset;

	for (ch_offset = 0x40000; ch_offset < 0x59000; ch_offset += 0x8000)
	{
		data = 0;
   		inst()->readReg(slot(),0x1E4 + ch_offset,data,0.0);
		printf("ADC LF CTRL   Addr=%lX data=%lX\n", 0x1E4 + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x420 + ch_offset,data,0.0);
		printf("ADC LF DIRECT Addr=%lX data=%lX\n", 0x420 + ch_offset, data);

		data = 0;
   		inst()->readReg(slot(),0x420 + ch_offset,data,0.0);
		printf("ADC LF DIRECT Addr=%lX data=%lX\n", 0x420 + ch_offset, data);

		data = 0;
   		inst()->readReg(slot(),0x580 + ch_offset,data,0.0);
		printf("ADC CTRL      Addr=%lX data=%lX\n", 0x580 + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x404 + ch_offset,data,0.0);
		printf("AD7760 CNTL 1 Addr=%lX data=%lX\n", 0x404 + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x408 + ch_offset,data,0.0);
		printf("AD7760 CNTL 2 Addr=%lX data=%lX\n", 0x408 + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x418 + ch_offset,data,0.0);
		printf("AD7760 CNTL 3 Addr=%lX data=%lX\n", 0x418 + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x58C + ch_offset,data,0.0);
		printf("ADC_DECIMA    Addr=%lX data=%lX\n", 0x58C + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x200 + ch_offset,data,0.0);
		printf("MUX1          Addr=%lX data=%lX\n", 0x200 + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x204 + ch_offset,data,0.0);
		printf("MUX2          Addr=%lX data=%lX\n", 0x204 + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x380 + ch_offset,data,0.0);
		printf("IC_MEAS_ADC_CLKddr=%lX data=%lX\n", 0x380 + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x388 + ch_offset,data,0.0);
		printf("IC_ADC_PAR_CLKddr=%lX data=%lX\n", 0x388 + ch_offset, data);
		data = 0;
   		inst()->readReg(slot(),0x398 + ch_offset,data,0.0);
		printf("IC_RAM_DAT_CLKddr=%lX data=%lX\n", 0x398 + ch_offset, data);
	}
	printf("****************************************\n");

}
#else // DUMP_LF_ADC_REG
void MultiWaveDoLfAdc::DumpReg()
{
}
#endif // DUMP_LF_ADC_REG

bool MultiWaveDoLfAdc::doTest(bool doCal)
{
   double  fset, offset, gain;
   string wname;
//   signed int signal;
   char testName[100];
   double vnotch  = 2110.0 / 110.0;   	// 19.18181818;
   double pmuOffset[8];
   int testId = 0;
   int main_testId = 0;
   int ml_testId = 0;
   bool passDetect=false;
   double mean;
   double fsetNotch;

   bool dispPassRes = true;	// marten

   double   specLimitLfOffset;
   double	notchGain = 2110.0/110.0 ;  // real HW gain

   double    specLimitLfGain,
      specLimitLfGainDiff,
      specLimitLfGainNotch,
      specLimitLfGainNotchDiff;
   bool localFail;


   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;
   CSCMultiWaveTypeGenerator *awg;
   CSCMultiWaveTypeDigitizer *acp;

#	if (1)	// Turn this on per request from Ben Brown
	{
		// This is used to help developer understand the problem, do NOT use this code
		// to be the problem fixing.
		// If the test fails to switch from HF to LF, the following block of code will
		// force the switch to work correct. The program is provided by James Jula.
		unsigned int ch_offset;

		for (ch_offset = 0x40000; ch_offset < 0x59000; ch_offset += 0x8000)
		{
   			inst()->writeReg( slot(), 0x224 + ch_offset, 0x02000000, 0.0);
   			inst()->writeReg( slot(), 0x260 + ch_offset, 62, 0.0);
   			inst()->writeReg( slot(), 0x264 + ch_offset, 61, 0.0);
   			inst()->writeReg( slot(), 0x224 + ch_offset, 0x00000200, 0.0);
      		PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 us );
   			inst()->writeReg( slot(), 0x1e4 + ch_offset, 0x08000000, 0.0);
   			inst()->writeReg( slot(), 0x220 + ch_offset, 0x00010001, 0.0);
   			inst()->writeReg( slot(), 0x580 + ch_offset, 0xffff0044, 0.0);
   			inst()->writeReg( slot(), 0x220 + ch_offset, 0xffff0002, 0.0);
   			inst()->writeReg( slot(), 0x418 + ch_offset, 0xffff0001, 0.0);
   			inst()->writeReg( slot(), 0x418 + ch_offset, 0xffff0000, 0.0);
      		PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 us );
		}
	}
#	endif

   setChannel( allAcpChannels() );	// will select only acp channels from slected channels, so sig() will return only acp channels

   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 10 us );

   /*  csc::UINT32 signals = sig();

   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

   sig() =  awgSignal | (( acpSignal & 0xAA )>>1); 		// add  AWG if the depending ACP is selected
   sig() =  acpSignal | (( awgSignal & 0x55 )<<1); 		 // add  ACP if the depending AWG is selected

   signal =sig()&0xFF;     */

   pmu = inst()->pmu();
   mux = inst()->mux();
   awg = inst()->awg();
   acp = inst()->acp();


   /* if( !(sig() & 0xAA))
      {
      cout << "" << endl;
      cout << "*************************    no DIG channel selected   *************************************************" << endl;
      cout << "*************************    LF DIG cal/check aborted  *************************************************" << endl;
      cout << "" << endl;

      return(result());
      }  */


   //------------------------------------------------------------------------------------
   //--------------------------------- power up DDS and HF_ADC    -----------------------
   //------------------------------------------------------------------------------------






   if( doCal && dispPassRes)
   {
      m_dlog->DLogTestMessage(0,"\n\n\n");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"**************************              LF DIG CALIBRATION               ******************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************\n\n\n");
   }

   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   /////////////////////////////////////     ADC_LF - CALIBRATION      //////////////////////////////////////////
      //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

      //------------------------------------------------------------------------------------
      //--------------------------------- LF ACP setup ----------------------------------------
      //------------------------------------------------------------------------------------


      setClk( sig() ,LOW_FREQUENCY ,  512.0/ 0.02 *256.0   , CLOCK_1 ,true);   // sample 1 power line cycle
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 50 ms );
      inst()->setAcpLfOSRMode(sig(), 256,  FULLY_FILTERED );

      //------------------------------------------------------------------------------------
      //--------------------------------- wave setup -------------------------------------
      //------------------------------------------------------------------------------------

      CSCMultiWaveArbitraryWave  acpWave("acp_wave");


      acpWave.setPath(LOW_FREQUENCY);  	 // set Path
      acpWave.setLength(  512 );
      acpWave.setIncrement(1);	// 0 is 1 word
      inst()->memory()->createWaveform(sig(),&acpWave);

      //------------------------------------------------------------------------------------
      //--------------------------------- PMU setup ----------------------------------------
      //------------------------------------------------------------------------------------

      fset = 0.0;
      pmu->linkFS(sig(),  true );
      pmu->turnOff(sig());
      pmu->setForceMode(sig(),VFVM );
      pmu->setVForce(sig(), fset,14 V);
      pmu->setIForce(sig(),0 mA,2.0 mA );  		   // dummy to setup current ranges
      pmu->setMultiple(sig(), 2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
      pmu->setVClampPositive(sig(),15 V) ;
      pmu->setVClampNegative(sig(),- 5 V) ;
      pmu->setVMeasRange(sig(),11,-4);
      pmu->turnOn(sig());

      mux->connect(sig()  , GND_SENSE , MUX_INTERN);
      mux->connect(sig()  , PMU_PATH , MUX_SINGLE_P);


	  // Force MCLK divided by 2 (required to stablize the data capture)
	  for (csc::UINT32 ch_offset = 0x40000; ch_offset < 0x59000; ch_offset += 0x8000)
	  {
		csc::UINT32 data;
   	  	inst()->readReg(slot(),0x408 + ch_offset,data,0.0);
		data &= 0xFFFFFFDF;
		data |= 0x00200000;
   	  	inst()->writeReg(slot(),0x408 + ch_offset,data,0.0);
	  }

// ********************************************************************************************************************************************
// ********************************************************************   ACP_LF - Cal OFFSET      *************************************
// ********************************************************************************************************************************************


//    mux->connect(sig()  , SIGNAL_PATH_LF , MUX_SINGLE_P);		// both inputs to GND
      mux->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);		// both inputs to GND
      int loopTestId = main_testId;
      ACP_LOOP;

      if( doCal) sprintf(testName,"Cal LF Offset");
      else sprintf(testName,"Chk LF Offset");

      specLimitLfOffset = 0.0008;			// 800 uV
      double limitLfOffsetR10V = 2.5 mV;
      double limitLfOffsetR5V = 1.5 mV;

      ml_testId = loopTestId;
      ML_BEGIN;
      localFail = false;
      testId = ml_testId;

// ********************************************************************************************
// ************   ACP_LF - Cal_Offset @ R=10V          *******************
// ********************************************************************************************


      inst()->setAcpLfRange(loopSignal, 10 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      offset= sampleLF_DC(  loopSignal , &acpWave  );     							//dummy sampling to clear pipeline


// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId,mw_chIdx,testName, "bypass @ R10V sing init",U_mV, 0, offset ,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName, "bypass @ R10V sing cal check",U_mV, 0 , offset,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	  DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 2 * idStep_mw,mw_chIdx,testName, " 25kHz @ R10V sing init",U_mV, 0 , offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 3 * idStep_mw,mw_chIdx,testName, " 25kHz @ R10V sing cal check",U_mV, 0 , offset,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());


	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 4 * idStep_mw,mw_chIdx,testName, "100kHz @ R10V sing init",U_mV, 0, offset ,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 5 * idStep_mw,mw_chIdx,testName, "100kHz @ R10V sing cal check",U_mV, 0 , offset,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 6 * idStep_mw,mw_chIdx,testName, "250kHz @ R10V sing init",U_mV, 0, offset ,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 7 * idStep_mw,mw_chIdx,testName, "250kHz @ R10V sing cal check",U_mV, 0 , offset,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 8 * idStep_mw,mw_chIdx,testName, " notch @ R10V sing init",U_mV, 0, offset / notchGain ,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 12 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 9 * idStep_mw,mw_chIdx,testName, " notch @ R10V sing cal check",U_mV, 0 , offset / notchGain,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

// ****************************************  CSC::DMD::BYPASS  + Differential  @ R=10V  **************************************

      inst()->setAcpLfRange(loopSignal, 10 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 10 * idStep_mw,mw_chIdx,testName, "bypass @ R10V diff init",U_mV, 0, offset ,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 11 * idStep_mw,mw_chIdx,testName, "bypass @ R10V diff cal check",U_mV, 0 , offset,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 12 * idStep_mw,mw_chIdx,testName, " 25kHz @ R10V diff init",U_mV, 0, offset ,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 13 * idStep_mw,mw_chIdx,testName, " 25kHz @ R10V diff cal check",U_mV, 0 , offset,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 14 * idStep_mw,mw_chIdx,testName, "100kHz @ R10V diff init",U_mV, 0, offset ,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 15 * idStep_mw,mw_chIdx,testName, "100kHz @ R10V diff cal check",U_mV, 0 , offset,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 16 * idStep_mw,mw_chIdx,testName, "250kHz @ R10V diff init",U_mV, 0, offset ,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 17 * idStep_mw,mw_chIdx,testName, "250kHz @ R10V diff cal check",U_mV, 0 , offset,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 18 * idStep_mw,mw_chIdx,testName, " notch @ R10V diff init",U_mV, 0, offset / notchGain ,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 24 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 19 * idStep_mw,mw_chIdx,testName, " notch @ R10V diff cal check",U_mV, 0 , offset / notchGain,100,100,limitLfOffsetR10V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();



// ********************************************************************************************
// ************   ACP_LF - Cal_Offset @ R=5V                               *******************
// ********************************************************************************************

      inst()->setAcpLfRange(loopSignal, 5 V , SINGLE_ENDED);						// diffIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );


// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 20 * idStep_mw,mw_chIdx,testName, "bypass @ R5V sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 21 * idStep_mw,mw_chIdx,testName, "bypass @ R5V sing cal check",U_mV, 0 , offset,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();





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
	 localFail+=displayDcDataOSI(testId + 22 * idStep_mw,mw_chIdx,testName, " 25kHz @ R5V sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 23 * idStep_mw,mw_chIdx,testName, " 25kHz @ R5V sing cal check",U_mV, 0 , offset,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 24 * idStep_mw,mw_chIdx,testName, "100kHZ @ R5V sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 25 * idStep_mw,mw_chIdx,testName, "100kHz @ R5V sing cal check",U_mV, 0 , offset,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 26 * idStep_mw,mw_chIdx,testName, "250kHz @ R5V sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 27 * idStep_mw,mw_chIdx,testName, "250kHz @ R5V sing cal check",U_mV, 0 , offset,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 28 * idStep_mw,mw_chIdx,testName, " notch @ R5V sing init",U_mV, 0, offset / notchGain,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V  ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 29 * idStep_mw,mw_chIdx,testName, " notch @ R5V sing cal check",U_mV, 0 , offset / notchGain,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();




// ****************************************  CSC::DMD::BYPASS  + DIFFERENTIAL  @ R=5V  **************************************

      inst()->setAcpLfRange(loopSignal, 5 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 30 * idStep_mw,mw_chIdx,testName, "bypass @ R5V diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 31 * idStep_mw,mw_chIdx,testName, "bypass @ R5V diff cal check",U_mV, 0 , offset,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 32 * idStep_mw,mw_chIdx,testName, " 25kHz @ R5V diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 33 * idStep_mw,mw_chIdx,testName, " 25kHz @ R5V diff cal check",U_mV, 0 , offset,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 34 * idStep_mw,mw_chIdx,testName, "100kHZ @ R5V diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 35 * idStep_mw,mw_chIdx,testName, "100kHz @ R5V diff cal check",U_mV, 0 , offset,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 36 * idStep_mw,mw_chIdx,testName, "250kHz @ R5V diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 37 * idStep_mw,mw_chIdx,testName, "250kHz @ R5V diff cal check",U_mV, 0 , offset,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 38 * idStep_mw,mw_chIdx,testName, " notch @ R5V diff init",U_mV, 0, offset / notchGain,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 10 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 39 * idStep_mw,mw_chIdx,testName, " notch @ R5V diff cal check",U_mV, 0 , offset / notchGain,100,100,limitLfOffsetR5V,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


// ********************************************************************************************
// *******************     ACP_LF - Cal_Offset @ R=2.5V              **********************
// ********************************************************************************************

      inst()->setAcpLfRange(loopSignal, 2.5 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );


// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }				  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 40 * idStep_mw,mw_chIdx,testName, "bypass @ R2V5 sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 41 * idStep_mw,mw_chIdx,testName, "bypass @ R2V5 sing cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 42 * idStep_mw,mw_chIdx,testName, " 25kHz @ R2V5 sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 43 * idStep_mw,mw_chIdx,testName, " 25kHz @ R2V5 sing cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 44 * idStep_mw,mw_chIdx,testName, "100kHZ @ R2V5 sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 45 * idStep_mw,mw_chIdx,testName, "100kHz @ R2V5 sing cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 46 * idStep_mw,mw_chIdx,testName, "250kHz @ R2V5 sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 47 * idStep_mw,mw_chIdx,testName, "250kHz @ R2V5 sing cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 48 * idStep_mw,mw_chIdx,testName, " notch @ R2V5 sing init",U_mV, 0, offset / notchGain,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 49 * idStep_mw,mw_chIdx,testName, " notch @ R2V5 sing cal check",U_mV, 0 , offset / notchGain,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();




// ****************************************  CSC::DMD::BYPASS  + DIFFERENTIAL  @ R=2.5V  **************************************

      inst()->setAcpLfRange(loopSignal, 2.5 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 50 * idStep_mw,mw_chIdx,testName, "bypass @ R2V5 diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 51 * idStep_mw,mw_chIdx,testName, "bypass @ R2V5 diff cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 52 * idStep_mw,mw_chIdx,testName, " 25kHz @ R2V5 diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 53 * idStep_mw,mw_chIdx,testName, " 25kHz @ R2V5 diff cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 54 * idStep_mw,mw_chIdx,testName, "100kHZ @ R2V5 diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 55 * idStep_mw,mw_chIdx,testName, "100kHz @ R2V5 diff cal check",U_mV, 0 , offset, 100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 56 * idStep_mw,mw_chIdx,testName, "250kHz @ R2V5 diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 57 * idStep_mw,mw_chIdx,testName, "250kHz @ R2V5 diff cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 58 * idStep_mw,mw_chIdx,testName, " notch @ R2V5 diff init",U_mV, 0, offset / notchGain,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 5 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 59 * idStep_mw,mw_chIdx,testName, " notch @ R2V5 diff cal check",U_mV, 0 , offset / notchGain,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();



// ********************************************************************************************
// ************   ACP_LF - Cal_Offset @ R=1.25V            ********************************
// ********************************************************************************************
      inst()->setAcpLfRange(loopSignal, 1.25 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );


// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }					  		// depending on Filter + Range + Mode
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 60 * idStep_mw,mw_chIdx,testName, "bypass @ R1V25 sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 61 * idStep_mw,mw_chIdx,testName, "bypass @ R1V25 sing cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 62 * idStep_mw,mw_chIdx,testName, " 25kHz @ R1V25 sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 63 * idStep_mw,mw_chIdx,testName, " 25kHz @ R1V25 sing cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 64 * idStep_mw,mw_chIdx,testName, "100kHZ @ R1V25 sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 65 * idStep_mw,mw_chIdx,testName, "100kHz @ R1V25 sing cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 66 * idStep_mw,mw_chIdx,testName, "250kHz @ R1V25 sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 67 * idStep_mw,mw_chIdx,testName, "250kHz @ R1V25 sing cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

#if FALSE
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
	 localFail+=displayDcDataOSI(testId + 68 * idStep_mw,mw_chIdx,testName, " notch @ R1V25 sing init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 1.25 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 69 * idStep_mw,mw_chIdx,testName, " notch @ R1V25 sing cal check",U_mV, 0 , offset,100,100,specLimitLfOffset*3,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
#endif


// ****************************************  CSC::DMD::BYPASS  + DIFFERENTIAL  @ R=1.25V  **************************************

      inst()->setAcpLfRange(loopSignal, 1.25 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
      {
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
	 acp->setAcpCalibrationOffset(loopSignal, LOW_FREQUENCY, 0);
      }
      offset= sampleLF_DC(  loopSignal , &acpWave  );
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 70 * idStep_mw,mw_chIdx,testName, "bypass @ R1V25 diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 71 * idStep_mw,mw_chIdx,testName, "bypass @ R1V25 diff cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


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
	 localFail+=displayDcDataOSI(testId + 72 * idStep_mw,mw_chIdx,testName, " 25kHz @ R1V25 diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 73 * idStep_mw,mw_chIdx,testName, " 25kHz @ R1V25 diff cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 74 * idStep_mw,mw_chIdx,testName, "100kHZ @ R1V25 diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 75 * idStep_mw,mw_chIdx,testName, "100kHz @ R1V25 diff cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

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
	 localFail+=displayDcDataOSI(testId + 76 * idStep_mw,mw_chIdx,testName, "250kHz @ R1V25 diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 77 * idStep_mw,mw_chIdx,testName, "250kHz @ R1V25 diff cal check",U_mV, 0 , offset,100,100,specLimitLfOffset,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

#if FALSE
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
	 localFail+=displayDcDataOSI(testId + 78 * idStep_mw,mw_chIdx,testName, " notch @ R1V25 diff init",U_mV, 0, offset,100,100,800 mV,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset= adjustLFADCoffset( loopSignal, 2.7 V ,&acpWave , 0 V  );
      }
      localFail+=displayDcDataOSI(testId + 79 * idStep_mw,mw_chIdx,testName, " notch @ R1V25 diff cal check",U_mV, 0 , offset,100,100,specLimitLfOffset*3,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
#endif

      ML_END(localFail);

      LOOP_END;


// ********************************************************************************************************************************************
// ********************************************************************   ACP_LF - Cal GAIN      *****************************************
// ********************************************************************************************************************************************






// ********************************************************************************************
// ************   ACP_LF - Cal_Gain @ R=10V          *******************
// ********************************************************************************************

      fset = 10.0;

      pmu->turnOff(sig());
      pmu->setForceMode(sig(),VFVM );
      pmu->setVForce(sig(), fset,14 V);
      pmu->setIForce(sig(),0 mA,20.0 mA );  		   // dummy to setup current ranges
      pmu->setMultiple(sig(), 2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
      pmu->setVClampPositive(sig(),15 V) ;
      pmu->setVClampNegative(sig(),- 5 V) ;
      pmu->setVMeasRange(sig(),11,-4);
      pmu->turnOn(sig());






      specLimitLfGain 	       = specLimitLfOffset + (fset * 0.001);					 // limit for measured voltage = 800uV + (programmed Value * 0.1%)
      specLimitLfGainDiff      = specLimitLfOffset + (fset *2 * 0.001);					// measVoltage in differential mode = 0.5 *  measVoltage in single_ended mode
      specLimitLfGainNotch     = specLimitLfOffset + ((fset / 20 *vnotch) * 0.001);  		// calculate a gain of 18.18.... @ notch filter; therefore programmed voltage is divided by 20
      specLimitLfGainNotchDiff = specLimitLfOffset + ((fset / 20 *vnotch * 2) * 0.001);  		// calculate differential mode (see above) and notch behaviour

      double rangeErr = 0.1;
      double offsetErr  = 800 uV;
      double highGB = 100;
      double lowGB = 100;

//      double notchGain = 20.0;    // virtual gain



      double  waitDMMReady = 0;
      double ref10V=10.0,ref5V=5.0,ref2V5=2.5,ref1V25=1.25;

      loopTestId = main_testId + idStep_mw * 100;
      ACP_LOOP;

      if ( doCal ) sprintf(testName,"Cal LF ADC Gain");
      else sprintf(testName,"Chk LF ADC Gain");

      //------------------------------------------------------------------------------------
      //--------------------------------- DMM ref measurement -------------------------------------
      //------------------------------------------------------------------------------------


      setDMMVoltMode(fset , 0, 1, waitDMMReady);

      inst()->connectDMM(slot(), dmm::VMEAS_CALP);
      mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
      mux->connect(loopSignal , CAL_BUS , MUX_SINGLE_P);

      fset = 10 V;
      pmu->setVForce(loopSignal,fset,14 V);
      ref10V= measDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization


      fset = 5 V;
      pmu->setVForce(loopSignal,fset,14 V);
      ref5V= measDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization

      fset = 2.5 V;
      pmu->setVForce(loopSignal,fset,14 V);
      ref2V5= measDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization


      fset = 1.25 V;
      pmu->setVForce(loopSignal,fset,14 V);
      ref1V25= measDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization



      mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);

      //    measure offset between PMU 0 V and AGND potential
      fset = 0.0 V;
      pmu->setVForce(loopSignal,fset,14 V);
      mux->connect(loopSignal  , PMU_PATH , MUX_SINGLE_P);
      mux->connect(loopSignal  , SIGNAL_PATH_LF , MUX_SINGLE_P);

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      inst()->setAcpLfRange(loopSignal, 10 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );

      offset= sampleLF_DC(  loopSignal , &acpWave  );
      pmuOffset[mw_chIdx]=offset;

//      cout << "PMU offset difference : " <<   pmuOffset[mw_chIdx] << " V " << endl;

      pmu->setVForce(loopSignal,fset-pmuOffset[mw_chIdx],14 V);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );
      offset= sampleLF_DC(  loopSignal , &acpWave  );
//      cout << "PMU offset compensated : " <<   offset << " V " << endl;




      ml_testId = loopTestId;
      ML_BEGIN;
      localFail = false;
      testId = ml_testId;

      fset = 10 V;
      pmu->setVForce(loopSignal,fset- pmuOffset[mw_chIdx],14 V);

      inst()->setAcpLfRange(loopSignal, 10 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes

      rangeErr = 0.1;
      offsetErr  = 800 uV;
      highGB = 100;
      lowGB = 100;

// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId,mw_chIdx,testName, "bypass @ R10V sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName, "bypass @ R10V sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_25_KHZ  + sing  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 2 * idStep_mw,mw_chIdx,testName, " 25kHz @ R10V sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + 3 * idStep_mw,mw_chIdx,testName, " 25kHz @ R10V sing cal check",U_NULL,fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_100_KHZ  + sing  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 4 * idStep_mw,mw_chIdx,testName, "100kHz @ R10V sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + 5 * idStep_mw,mw_chIdx,testName, "100kHz @ R10V sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


      // ****************************************  F_250_KHZ  + sing  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 6 * idStep_mw,mw_chIdx,testName, "250kHz @ R10V sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + 7 * idStep_mw,mw_chIdx,testName, "250kHz @ R10V sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


      // ****************************************  NOTCH  + sing  @ R=10V  **************************************
      fsetNotch = fset / notchGain; 						// because of vnotch = 18.1818...
      pmu->setVForce(loopSignal, fsetNotch- pmuOffset[mw_chIdx], 14 V);
      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	   localFail+=displayDcDataOSI(testId + 8 * idStep_mw,mw_chIdx,testName, " notch @ R10V sing init",U_NULL, fset / notchGain, gain / notchGain ,100,100,50 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	   gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 12 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + 9 * idStep_mw,mw_chIdx,testName, " notch @ R10V sing cal check",U_NULL, fset / notchGain, gain / notchGain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();




// ****************************************  CSC::DMD::BYPASS  + diffIAL  @ R=10V  **************************************

      pmu->setVForce(loopSignal, fset- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfRange(loopSignal, 10 V , DIFFERENTIAL);						// diffIAL + singED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 10 * idStep_mw,mw_chIdx,testName, "bypass @ R10V diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + 11 * idStep_mw,mw_chIdx,testName, "bypass @ R10V diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


      // ****************************************  F_25_KHZ  + diffial  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 12 * idStep_mw,mw_chIdx,testName, " 25kHz @ R10V diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref10V ) + adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + 13 * idStep_mw,mw_chIdx,testName, " 25kHz @ R10V diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_100_KHZ  + diffial  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 14 * idStep_mw,mw_chIdx,testName, "100kHz @ R10V diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + 15 * idStep_mw,mw_chIdx,testName, "100kHz @ R10V diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_250_KHZ  + diffial  @ R=10V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 16 * idStep_mw,mw_chIdx,testName, "250kHz @ R10V diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + 17 * idStep_mw,mw_chIdx,testName, "250kHz @ R10V diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  NOTCH  + diffial  @ R=10V  **************************************   --- it doesn't work, yet

      fsetNotch = fset/notchGain;
      pmu->setVForce(loopSignal, fsetNotch- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref10V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 18 * idStep_mw,mw_chIdx,testName, " notch @ R10V diff init",U_NULL, fset / notchGain, gain / notchGain ,100,100,50 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref10V ) +adjustLFADCgain( loopSignal, 24 V , &acpWave, ref10V );
      }
      localFail+=displayDcDataOSI(testId + 19 * idStep_mw,mw_chIdx,testName, " notch @ R10V diff cal check",U_NULL, fset / notchGain, gain / notchGain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


// ********************************************************************************************
// ************   End of    ACP_LF - Cal_Gain @ R=10V          *******************
// ********************************************************************************************

      fset = 5.0;
      pmu->setVForce(loopSignal, fset- pmuOffset[mw_chIdx], 14 V);

      specLimitLfGain 	       = specLimitLfOffset + (fset * 0.001);					 // limit for measured voltage = 800uV + (programmed Value * 0.1%)
      specLimitLfGainDiff 	       = specLimitLfOffset + (fset /2 * 0.001);					// measVoltage in diffial mode = 0.5 *  measVoltage in singed mode
      specLimitLfGainNotch     = specLimitLfOffset + ((fset / 20 *vnotch) * 0.001);  		// calculate a gain of 18.18.... @ notch filter; therefore programmed voltage is divided by 20
      specLimitLfGainNotchDiff = specLimitLfOffset + ((fset / 20 *vnotch / 2) * 0.001);  		// calculate diffial mode (see above) and notch behaviour


// ********************************************************************************************
// ************               ACP_LF - Cal_Gain @ R=5V                   *******************
// ********************************************************************************************

      inst()->setAcpLfRange(loopSignal, 5 V , SINGLE_ENDED);						// diffIAL + singED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );


// ****************************************  CSC::DMD::BYPASS  + sing  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 20 * idStep_mw,mw_chIdx,testName, "bypass @ R5V sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) +adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      localFail+=displayDcDataOSI(testId + 21 * idStep_mw,mw_chIdx,testName, "bypass @ R5V sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_25_KHZ  + sing  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 22 * idStep_mw,mw_chIdx,testName, " 25kHz @ R5V sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      localFail+=displayDcDataOSI(testId + 23 * idStep_mw,mw_chIdx,testName, " 25kHz @ R5V sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_100_KHZ  + sing  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 24 * idStep_mw,mw_chIdx,testName, "100kHz @ R5V sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      localFail+=displayDcDataOSI(testId + 25 * idStep_mw,mw_chIdx,testName, "100kHz @ R5V sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_250_KHZ  + sing  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 26 * idStep_mw,mw_chIdx,testName, "250kHz @ R5V sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) +adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      localFail+=displayDcDataOSI(testId + 27 * idStep_mw,mw_chIdx,testName, "250kHz @ R5V sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  NOTCH  + sing  @ R=5V  **************************************



      fsetNotch = fset / notchGain;
      pmu->setVForce(loopSignal, fsetNotch- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 28 * idStep_mw,mw_chIdx,testName, " notch @ R5V sing init",U_NULL, fset / notchGain, gain / notchGain ,100,100,50 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 5.5 V , &acpWave, ref5V );
      }
      localFail+=displayDcDataOSI(testId + 29 * idStep_mw,mw_chIdx,testName, " notch @ R5V sing cal check",U_NULL, fset / notchGain, gain / notchGain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

// ****************************************  CSC::DMD::BYPASS  + diffIAL  @ R=5V  **************************************

      pmu->setVForce(loopSignal, fset- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfRange(loopSignal, 5 V , DIFFERENTIAL);						// diffIAL + singED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 30 * idStep_mw,mw_chIdx,testName, "bypass @ R5V diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 11 V , &acpWave, ref5V );
      }
      localFail+=displayDcDataOSI(testId + 31 * idStep_mw,mw_chIdx,testName, "bypass @ R5V diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_25_KHZ  + diffial  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 32 * idStep_mw,mw_chIdx,testName, " 25kHz @ R5V diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 11 V , &acpWave, ref5V );
      }
      localFail+=displayDcDataOSI(testId + 33 * idStep_mw,mw_chIdx,testName, " 25kHz @ R5V diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_100_KHZ  + diffial  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 34 * idStep_mw,mw_chIdx,testName, "100kHz @ R5V diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 11 V , &acpWave, ref5V );
      }
      localFail+=displayDcDataOSI(testId + 35 * idStep_mw,mw_chIdx,testName, "100kHz @ R5V diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_250_KHZ  + diffial  @ R=5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 36 * idStep_mw,mw_chIdx,testName, "250kHz @ R5V diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) + adjustLFADCgain( loopSignal, 11 V , &acpWave,ref5V );
      }
      localFail+=displayDcDataOSI(testId + 37 * idStep_mw,mw_chIdx,testName, "250kHz @ R5V diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


      // ****************************************  NOTCH  + diffial  @ R=5V  **************************************   	-- it doesn't work, yet

      fsetNotch = fset / notchGain;
      pmu->setVForce(loopSignal, fsetNotch- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref5V ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 38 * idStep_mw,mw_chIdx,testName, " notch @ R5V diff init",U_NULL, fset / notchGain, gain / notchGain ,100,100,50 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref5V ) +adjustLFADCgain( loopSignal, 11 V , &acpWave, ref5V );
      }
      localFail+=displayDcDataOSI(testId + 39 * idStep_mw,mw_chIdx,testName, " notch @ R5V diff cal check",U_NULL, fset / notchGain, gain / notchGain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();



// ********************************************************************************************
// ************          End of    ACP_LF - Cal_Gain @ R=5V            *******************
// ********************************************************************************************


      fset = 2.50;
      pmu->setVForce(loopSignal, fset- pmuOffset[mw_chIdx], 14 V);

      specLimitLfGain 	       = specLimitLfOffset + (fset * 0.001);					 // limit for measured voltage = 800uV + (programmed Value * 0.1%)
      specLimitLfGainDiff 	       = specLimitLfOffset + (fset /2 * 0.001);					// measVoltage in diffial mode = 0.5 *  measVoltage in singed mode
      specLimitLfGainNotch     = specLimitLfOffset + ((fset / 20 *vnotch) * 0.001);  		// calculate a gain of 18.18.... @ notch filter; therefore programmed voltage is divided by 20
      specLimitLfGainNotchDiff = specLimitLfOffset + ((fset / 20 *vnotch / 2) * 0.001);  		// calculate diffial mode (see above) and notch behaviour


// ********************************************************************************************
// ************               ACP_LF - Cal_Gain @ R=2.5V                   *******************
// ********************************************************************************************



      inst()->setAcpLfRange(loopSignal, 2.5 V , SINGLE_ENDED);						// diffIAL + singED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );


// ****************************************  CSC::DMD::BYPASS  + sing  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 40 * idStep_mw,mw_chIdx,testName, "bypass @ R2V5 sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave,ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 41 * idStep_mw,mw_chIdx,testName, "bypass @ R2V5 sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_25_KHZ  + sing  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 42 * idStep_mw,mw_chIdx,testName, " 25kHz @ R2V5 sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 43 * idStep_mw,mw_chIdx,testName, " 25kHz @ R2V5 sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_100_KHZ  + sing  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      inst()->armAcp(loopSignal,&acpWave);
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 44 * idStep_mw,mw_chIdx,testName, "100kHz @ R2V5 sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 45 * idStep_mw,mw_chIdx,testName, "100kHz @ R2V5 sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_250_KHZ  + sing  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 46 * idStep_mw,mw_chIdx,testName, "250kHz @ R2V5 sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 47 * idStep_mw,mw_chIdx,testName, "250kHz @ R2V5 sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  NOTCH  + sing  @ R=2.5V  **************************************

      fsetNotch = fset / notchGain- pmuOffset[mw_chIdx];
      pmu->setVForce(loopSignal, fsetNotch, 14 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 48 * idStep_mw,mw_chIdx,testName, " notch @ R2V5 sing init",U_NULL, fset / notchGain, gain / notchGain ,100,100,50 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 49 * idStep_mw,mw_chIdx,testName, " notch @ R2V5 sing cal check",U_NULL, fset / notchGain, gain / notchGain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();



// ****************************************  CSC::DMD::BYPASS  + diffIAL  @ R=2.5V  **************************************

      pmu->setVForce(loopSignal, fset- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfRange(loopSignal, 2.5 V , DIFFERENTIAL);						// diffIAL + singED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 50 * idStep_mw,mw_chIdx,testName, "bypass @ R2V5 diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 51 * idStep_mw,mw_chIdx,testName, "bypass @ R2V5 diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_25_KHZ  + diffial  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 52 * idStep_mw,mw_chIdx,testName, " 25kHz @ R2V5 diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 53 * idStep_mw,mw_chIdx,testName, " 25kHz @ R2V5 diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


      // ****************************************  F_100_KHZ  + diffial  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 54 * idStep_mw,mw_chIdx,testName, "100kHz @ R2V5 diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 55 * idStep_mw,mw_chIdx,testName, "100kHz @ R2V5 diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_250_KHZ  + diffial  @ R=2.5V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 56 * idStep_mw,mw_chIdx,testName, "250kHz @ R2V5 diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 57 * idStep_mw,mw_chIdx,testName, "250kHz @ R2V5 diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();



      // ****************************************  NOTCH  + diffial  @ R=2.5V  **************************************   	-- it doesn't work, yet

      fsetNotch = fset / notchGain;
      pmu->setVForce(loopSignal, fsetNotch- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref2V5 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 58 * idStep_mw,mw_chIdx,testName, " notch @ R2V5 diff init",U_NULL, fset / notchGain, gain / notchGain ,100,100,50 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref2V5 ) + adjustLFADCgain( loopSignal, 5.6 V , &acpWave, ref2V5 );
      }
      localFail+=displayDcDataOSI(testId + 59 * idStep_mw,mw_chIdx,testName, " notch @ R2V5 diff cal check",U_NULL, fset / notchGain, gain / notchGain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();



// ********************************************************************************************
// ************          End of    ACP_LF - Cal_Gain @ R=2.5V            *******************
// ********************************************************************************************



      fset = 1.250;
      pmu->setVForce(loopSignal, fset- pmuOffset[mw_chIdx], 14 V);

      specLimitLfGain 	       = specLimitLfOffset + (fset * 0.001);					 // limit for measured voltage = 800uV + (programmed Value * 0.1%)
      specLimitLfGainDiff 	       = specLimitLfOffset + (fset /2 * 0.001);					// measVoltage in diffial mode = 0.5 *  measVoltage in singed mode
      specLimitLfGainNotch     = specLimitLfOffset + ((fset / 20 *vnotch) * 0.001);  		// calculate a gain of 18.18.... @ notch filter; therefore programmed voltage is divided by 20
      specLimitLfGainNotchDiff = specLimitLfOffset + ((fset / 20 *vnotch / 2) * 0.001);  		// calculate diffial mode (see above) and notch behaviour



// ********************************************************************************************
// ************               ACP_LF - Cal_Gain @ R=1.25V                   *******************
// ********************************************************************************************

      inst()->setAcpLfRange(loopSignal, 1.25 V , SINGLE_ENDED);						// diffIAL + singED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );


// ****************************************  CSC::DMD::BYPASS  + sing  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 60 * idStep_mw,mw_chIdx,testName, "bypass @ R1V25 sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 1.4 V , &acpWave, ref1V25 );
      }
      localFail+=displayDcDataOSI(testId + 61 * idStep_mw,mw_chIdx,testName, "bypass @ R1V25 sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_25_KHZ  + sing  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 62 * idStep_mw,mw_chIdx,testName, " 25kHz @ R1V25 sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 1.4 V , &acpWave,ref1V25 );
      }
      localFail+=displayDcDataOSI(testId + 63 * idStep_mw,mw_chIdx,testName, " 25kHz @ R1V25 sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_100_KHZ  + sing  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 64 * idStep_mw,mw_chIdx,testName, "100kHz @ R1V25 sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 1.4 V , &acpWave, ref1V25 );
      }
      localFail+=displayDcDataOSI(testId + 65 * idStep_mw,mw_chIdx,testName, "100kHz @ R1V25 sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_250_KHZ  + sing  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 66 * idStep_mw,mw_chIdx,testName, "250kHz @ R1V25 sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 1.4 V , &acpWave, ref1V25 );
      }
      localFail+=displayDcDataOSI(testId + 67 * idStep_mw,mw_chIdx,testName, "250kHz @ R1V25 sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();
#if FALSE
      // ****************************************  NOTCH  + sing  @ R=1.25V  **************************************

      fsetNotch = fset / notchGain / 1.2;
      pmu->setVForce(loopSignal, fsetNotch- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 68 * idStep_mw,mw_chIdx,testName, " notch @ R1V25 sing init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=  adjustLFADCgain( loopSignal, 1.4 V , &acpWave, fsetNotch * notchGain );
      }
      gain *= 1.2;
      localFail+=displayDcDataOSI(testId + 69 * idStep_mw,mw_chIdx,testName, " notch @ R1V25 sing cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*3,0,0,0,1,DiagSupportLib::GetSlotNumber());
#endif


// ****************************************  CSC::DMD::BYPASS  + diffIAL  @ R=1.25V  **************************************

      pmu->setVForce(loopSignal, fset- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfRange(loopSignal, 1.25 V , DIFFERENTIAL);						// diffIAL + singED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpLfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 70 * idStep_mw,mw_chIdx,testName, "bypass @ R1V25 diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref1V25 );
      }
      localFail+=displayDcDataOSI(testId + 71 * idStep_mw,mw_chIdx,testName, "bypass @ R1V25 diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_25_KHZ  + diffial  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      inst()->armAcp(loopSignal,&acpWave);
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 72 * idStep_mw,mw_chIdx,testName, " 25kHz @ R1V25 diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref1V25 ) +adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref1V25 );
      }
      localFail+=displayDcDataOSI(testId + 73 * idStep_mw,mw_chIdx,testName, " 25kHz @ R1V25 diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_100_KHZ  + diffial  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_100_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 74 * idStep_mw,mw_chIdx,testName, "100kHz @ R1V25 diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref1V25 ) + adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref1V25 );
      }
      localFail+=displayDcDataOSI(testId + 75 * idStep_mw,mw_chIdx,testName, "100kHz @ R1V25 diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();

      // ****************************************  F_250_KHZ  + diffial  @ R=1.25V  **************************************

      inst()->setAcpLfLowPassFilter(loopSignal, F_250_KHZ);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 76 * idStep_mw,mw_chIdx,testName, "250kHz @ R1V25 diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain=(fset -ref1V25 ) +adjustLFADCgain( loopSignal, 2.8 V , &acpWave, ref1V25 );
      }
      localFail+=displayDcDataOSI(testId + 77 * idStep_mw,mw_chIdx,testName, "250kHz @ R1V25 diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

	 DumpReg();


#if FALSE
      // ****************************************  NOTCH  + diffial  @ R=1.25V  **************************************   	-- it doesn't work, yet

      fsetNotch = fset / notchGain / 1.2;
      pmu->setVForce(loopSignal, fsetNotch- pmuOffset[mw_chIdx], 14 V);

      inst()->setAcpLfLowPassFilter(loopSignal, NOTCH);
      if( doCal)
	 acp->setAcpCalibrationGain(loopSignal, LOW_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      mean = sampleLF_DC(  loopSignal , &acpWave  );
      gain=(fset -ref1V25 ) + mean ;
      if( doCal)
      {
	 localFail+=displayDcDataOSI(testId + 78 * idStep_mw,mw_chIdx,testName, " notch @ R1V25 diff init",U_NULL, fset, gain ,100,100,1000 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 gain   =  adjustLFADCgain( loopSignal, 2.8 V , &acpWave, fsetNotch * notchGain);
      }
      gain *= 1.2;
      localFail+=displayDcDataOSI(testId + 79 * idStep_mw,mw_chIdx,testName, " notch @ R1V25 diff cal check",U_NULL, fset, gain ,highGB,lowGB, offsetErr,  rangeErr*3,0,0,0,1,DiagSupportLib::GetSlotNumber());
#endif


// ********************************************************************************************
// ************          End of    ACP_LF - Cal_Gain @ R=1.25V            *******************
// ********************************************************************************************

      ML_END(localFail);

      pmu->turnOff(loopSignal);
      LOOP_END;


// ********************************************************************************************************************************************
// ********************************************************************  End of ACP_LF - Cal  GAIN      **********************************
// ********************************************************************************************************************************************

      inst()->memory()->removeWaveform(sig() ,&acpWave);
      acp->setAcpLfClock(sig(),false);



      pmu->linkFS(sig(),  true );
      pmu->setVForce(sig(),0 V,14 V);
      pmu->turnOff(sig());


      mux->connect(sig()  , GND_SENSE , MUX_INTERN);
      mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);
      mux->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);
      inst()->connectDMM( slot(), dmm::OPEN);

      if( doCal)

      {
	 passDetect=result();

	 if(passDetect)
	 {
	    acp->writeAcpCalDataToEeprom(sig());
	    if( dispPassRes )
	       printf("\n\n*** P A S S !!!  =>  acp cal datas are written to eeprom ***\n\n");
	 }
	 else
	 {
	    acp->readAcpCalDataFromEeprom(sig());
	    printf("\n\n*** F A I L !!!  =>  acp cal datas are  n o t  written to eeprom ***\n\n");


	 }
      }
      return result();
}

void MultiWaveCalHfAdc::registerTask()
{
}

bool MultiWaveCalHfAdc::test()
{
   const char *testName = "Calibrate HF ADC";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   return doTest(true);
}


void MultiWaveTestHfAdc::registerTask()
{
}


bool MultiWaveTestHfAdc::test()
{
   const char *testName = "Verify HF ADC";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   return doTest(false);
}


void MultiWaveDoHfAdc::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddsFreq;


   if(brdVersion >=2)
   {
      maxDDS= 400E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 356E6;
   }


   divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      //inst()->setAwgHfClock(signals,onOff);
      inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      //inst()->setAwgLfClock(signals,onOff);
      inst()->setAcpLfClock(signals,onOff);
   }


}

double MultiWaveDoHfAdc::sampleHF_DC( signed int loopSignal , CSCMultiWaveArbitraryWave  *acpWave  )
{
   DspWaveform *acpDspWave;
   double  mean;

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );   							//  wait for HW settling

   inst()->armAcp(loopSignal,acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  1 ms );   				//  wait for ADC settling
   inst()->startAcp(loopSignal);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  1 ms );
   inst()->waitForAcpCaptureFinish(loopSignal);
   inst()->stopAcp(loopSignal);

   inst()->memory()->getWaveform(loopSignal,acpWave);
   acpDspWave = acpWave->getDspWaveform();
   acpDspWave->meanStdMeas( DspWaveform::wfcValue, &mean, NULL, NULL,	NULL    ) ;
   delete acpWave->getDspWaveform();
   return( mean);


}


double MultiWaveDoHfAdc::adjustHFADCoffset( signed int loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target )
{
   signed int lsbs=0;
   signed int n=0;
   double resolution = range / 0x8000; // 1 << 15
   double dc = 1e12;

   dc= sampleHF_DC( loopSignal , acpWave  );

   while( n< 4 && fabs(dc-target ) > ( 100 uV ))
   {
      lsbs += (signed int)round( ( target-dc) /resolution );
      inst()->acp()->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, lsbs);
      dc= sampleHF_DC( loopSignal , acpWave  );
      n++;
   }
   return( dc );
}



double MultiWaveDoHfAdc::adjustHFADCgain( signed int loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target )
{
   signed int lsbs=0;
   signed int n=0;
   double resolution = range / 0x8000; // 1 << 15
   double scale=range/target;
   double dc=10E12;
   double start=0;
   double delta=0;

   dc= sampleHF_DC( loopSignal , acpWave  );
   delta = ( target-dc);

   while ( n<8 && fabs( delta) > ( 0.0001 * target))
   {
      lsbs += (signed int)round( delta /resolution * scale);
      inst()->acp()->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, lsbs);
      dc = sampleHF_DC( loopSignal , acpWave  );
      delta = ( target-dc);
      n++;
      resolution  = (   resolution*n +  fabs(( dc-start )/ (double)lsbs )) / (double)(n+1);

   }
   return( dc );
}

bool MultiWaveDoHfAdc::doTest(bool doCal)
{
   double  fset, offset;
   string wname;
//   signed int signal;
   char testName[100];
   int testId = 0;
   int main_testId = 0;
   int ml_testId = 0;
//   double vnotch  = 2110 / 110;   	// 19.18181818;

   bool localFail;

   bool passDetect=false;
   double   specLimitHfOffsetR3,
      specLimitHfOffsetR1,
      specLimitHfOffsetR0P5;
   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;
   CSCMultiWaveTypeGenerator *awg;
   CSCMultiWaveTypeDigitizer *acp;


   bool dispPassRes = true;	// marten

#	if (0)	// Turn this on per request from Ben Brown
	{
		// This is used to help developer understand the problem, do NOT use this code
		// to be the problem fixing.
		// If the test fails to switch from LF to HF, the following block of code will
		// force the switch to work correct. The program is provided by James Jula.
		unsigned int ch_offset;

		for (ch_offset = 0x40000; ch_offset < 0x59000; ch_offset += 0x8000)
		{
   			inst()->writeReg( slot(), 0x224 + ch_offset, 0x02000000, 0.0);
   			inst()->writeReg( slot(), 0x260 + ch_offset, 12, 0.0);
   			inst()->writeReg( slot(), 0x264 + ch_offset, 11, 0.0);
   			inst()->writeReg( slot(), 0x224 + ch_offset, 0x00000200, 0.0);
      		PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 us );
   			inst()->writeReg( slot(), 0x580 + ch_offset, 0xffff0002, 0.0);
   			inst()->writeReg( slot(), 0x220 + ch_offset, 0xffff0001, 0.0);
   			inst()->writeReg( slot(), 0x1E4 + ch_offset, 0x08000000, 0.0);
      		PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 us );
		}
	}
#	endif

   setChannel( allAcpChannels() );	// will select only acp channels from slected channels, so sig() will return only acp channels

   pmu = inst()->pmu();
   mux = inst()->mux();
   awg = inst()->awg();
   acp = inst()->acp();

   if( !(sig() & 0xAA))
   {
      m_dlog->DLogTestMessage(0,"");
      m_dlog->DLogTestMessage(0,"*************************    no DIG channel selected   *************************************************");
      m_dlog->DLogTestMessage(0,"*************************    HF DIG cal/check aborted  *************************************************");
      m_dlog->DLogTestMessage(0,"");


      return(result());
   }



   //------------------------------------------------------------------------------------
   //--------------------------------- power up DDS and HF_ADC    -----------------------
   //------------------------------------------------------------------------------------

   if( doCal&& dispPassRes )
   {
      m_dlog->DLogTestMessage(0,"\n\n\n");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"**************************              HF DIG CALIBRATION               ******************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************");
      m_dlog->DLogTestMessage(0,"*******************************************************************************************************\n\n\n");
   }



   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   /////////////////////////////////////     ADC_HF - CALIBRATION      //////////////////////////////////////////
      //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


      //------------------------------------------------------------------------------------
      //--------------------------------- PMU setup ----------------------------------------
      //------------------------------------------------------------------------------------

      fset = 0.0;
      pmu->linkFS(sig(),  true );
      pmu->turnOff(sig());
      pmu->setForceMode(sig(),VFVM );
      pmu->setVForce(sig(), fset,14 V);
      pmu->setIForce(sig(),0 mA,2.0 mA );  		   // dummy to setup current ranges
      pmu->setMultiple(sig(), 2000 );    // 2000 samples x 100 kHz = 20 ms = 1 power line cicle
      pmu->setVClampPositive(sig(),15 V) ;
      pmu->setVClampNegative(sig(),- 5 V) ;
      pmu->setVMeasRange(sig(),11,-4);
      pmu->turnOff(sig());

      mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);
      mux->connect(sig()  , GND_SENSE , MUX_INTERN);

      //------------------------------------------------------------------------------------
      //--------------------------------- HF ACP setup ----------------------------------------
      //------------------------------------------------------------------------------------


      setClk( sig() ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,true);

      inst()->setAcpHfRange(sig(), 3 V , SINGLE_ENDED);
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpHfLowPassFilter(sig(), CSC::DMD::BYPASS);
      inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );
      inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
      inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );   							//  wait for HW settling
      mux->connect(sig()  , SIGNAL_PATH_HF , MUX_DISCONNECT);			// 2 lines just for debug

      //------------------------------------------------------------------------------------
      //--------------------------------- wave setup -------------------------------------
      //------------------------------------------------------------------------------------

      CSCMultiWaveArbitraryWave  acpWave("acp_wave");
      acpWave.setPath(HIGH_FREQUENCY);
      acpWave.setLength(  1024 );
      acpWave.setIncrement(1);	// 0 is 1 word
      inst()->memory()->createWaveform(sig(),&acpWave);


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
      int loopTestId = main_testId;
      ACP_LOOP;
      if( doCal ) sprintf(testName,"Cal HF DIG Offs");
      else sprintf(testName,"Cal HF DIG Offs");
      ml_testId = loopTestId;
      ML_BEGIN;
      localFail = false;
      testId = ml_testId;

// ********************************************************************************************
// ************   ACP_HF - Cal_Offset @ R=3V          *******************
// ********************************************************************************************


      inst()->setAcpHfRange(loopSignal, 3 V , SINGLE_ENDED);
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );

      highGB=100;
      lowGB=100;
      offsetErr=10 mV;
      rangeErr=100;
      maxInitOff=800 mV;


// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=3V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
         acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         localFail+=displayDcDataOSI(testId,mw_chIdx,testName, "bypass @ R3V sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 3.3 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName, "bypass @ R3V sing cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 2 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R3V sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 3.3 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 3 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R3V sing cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 4 * idStep_mw,mw_chIdx,testName, " 12MHz @ R3V sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 3.3 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 5 * idStep_mw,mw_chIdx,testName, " 12MHz @ R3V sing cal check",U_mV, 0 ,offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,1,DiagSupportLib::GetSlotNumber());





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
         localFail+=displayDcDataOSI(testId + 6 * idStep_mw,mw_chIdx,testName, " 50MHz @ R3V sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 3.3 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 7 * idStep_mw,mw_chIdx,testName, " 50MHz @ R3V sing cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,1,DiagSupportLib::GetSlotNumber());


// ****************************************  CSC::DMD::BYPASS  + Differential  @ R=3V  **************************************

      inst()->setAcpHfRange(loopSignal, 3 V , DIFFERENTIAL);
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         localFail+=displayDcDataOSI(testId + 8 * idStep_mw,mw_chIdx,testName, "bypass @ R3V diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 6.6 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 9 * idStep_mw,mw_chIdx,testName, "bypass @ R3V diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 10 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R3V diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 6.6 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 11 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R3V diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 12 * idStep_mw,mw_chIdx,testName, " 12MHz @ R3V diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 6.6 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 13 * idStep_mw,mw_chIdx,testName, " 12MHz @ R3V diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 14 * idStep_mw,mw_chIdx,testName, " 50MHz @ R3V diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 6.6 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 15 * idStep_mw,mw_chIdx,testName, " 50MHz @ R3V diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr*10,0,0,0,1,DiagSupportLib::GetSlotNumber());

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
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );


// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         localFail+=displayDcDataOSI(testId + 16 * idStep_mw,mw_chIdx,testName, "bypass @ R1V sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 1.1 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 17 * idStep_mw,mw_chIdx,testName, "bypass @ R1V sing cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 18 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R1V sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 1.1 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 19 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R1V sing cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 20 * idStep_mw,mw_chIdx,testName, " 12MHz @ R1V sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 1.1 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 21 * idStep_mw,mw_chIdx,testName, " 12MHz @ R1V sing cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());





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
         localFail+=displayDcDataOSI(testId + 22 * idStep_mw,mw_chIdx,testName, " 50MHz @ R1V sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 1.1 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 23 * idStep_mw,mw_chIdx,testName, " 50MHz @ R1V sing cal check",U_mV, 0 ,offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());




// ****************************************  CSC::DMD::BYPASS  + Differential  @ R=1V  **************************************

      inst()->setAcpHfRange(loopSignal, 1 V , DIFFERENTIAL);
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);

      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         localFail+=displayDcDataOSI(testId + 24 * idStep_mw,mw_chIdx,testName, "bypass @ R1V diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 2.2 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 25 * idStep_mw,mw_chIdx,testName, "bypass @ R1V diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 26 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R1V diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 2.2 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 27 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R1V diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 28 * idStep_mw,mw_chIdx,testName, " 12MHz @ R1V diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 2.2 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 29 * idStep_mw,mw_chIdx,testName, " 12MHz @ R1V diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 30 * idStep_mw,mw_chIdx,testName, " 50MHz @ R1V diff init",U_mV, 0,offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 2.2 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 31 * idStep_mw,mw_chIdx,testName, " 50MHz @ R1V diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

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
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );

// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=0.5V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         localFail+=displayDcDataOSI(testId + 32 * idStep_mw,mw_chIdx,testName, "bypass @ R0V5 sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 0.65 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 33 * idStep_mw,mw_chIdx,testName, "bypass @ R0V5 sing cal check",U_mV, 0,offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 34 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R0V5 sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 0.65 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 35 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R0V5 sing cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 36 * idStep_mw,mw_chIdx,testName, " 12MHz @ R0V5 sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 0.65 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 37 * idStep_mw,mw_chIdx,testName, " 12MHz @ R0V5 sing cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());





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
         localFail+=displayDcDataOSI(testId + 38 * idStep_mw,mw_chIdx,testName, " 50MHz @ R0V5 sing init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 0.65 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 39 * idStep_mw,mw_chIdx,testName, " 50MHz @ R0V5 sing cal check",U_mV, 0 ,offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  CSC::DMD::BYPASS  + Differential  @ R=0.5V  **************************************

      inst()->setAcpHfRange(loopSignal, 0.5 V , DIFFERENTIAL);
      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      if( doCal )
      {
         acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);
	 acp->setAcpCalibrationOffset(loopSignal, HIGH_FREQUENCY, 0);
      }
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      if( doCal )
      {
         localFail+=displayDcDataOSI(testId + 40 * idStep_mw,mw_chIdx,testName, "bypass @ R0V5 diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 1.3 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 41 * idStep_mw,mw_chIdx,testName, "bypass @ R0V5 diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 42 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R0V5 diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 1.3 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 43 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R0V5 diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 44 * idStep_mw,mw_chIdx,testName, " 12MHz @ R0V5 diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 1.3 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 45 * idStep_mw,mw_chIdx,testName, " 12MHz @ R0V5 diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());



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
         localFail+=displayDcDataOSI(testId + 46 * idStep_mw,mw_chIdx,testName, " 50MHz @ R0V5 diff init",U_mV, 0, offset,highGB,lowGB,maxInitOff,  0.0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=adjustHFADCoffset( loopSignal, 1.3 V ,&acpWave, 0 V );
      }
      localFail+=displayDcDataOSI(testId + 47 * idStep_mw,mw_chIdx,testName, " 50MHz @ R0V5 diff cal check",U_mV, 0 , offset, highGB,lowGB, offsetErr,  rangeErr,0,0,0,1,DiagSupportLib::GetSlotNumber());

// ********************************************************************************************
// ************    End of ACP_HF - Cal_Offset @ R=0.5V           *******************
// ********************************************************************************************

      ML_END(localFail);

      LOOP_END;

// ********************************************************************************************************************************************
// ********************************************************************  End of ACP_HF - Cal  OFFSET      **********************************
// ********************************************************************************************************************************************




// ********************************************************************************************************************************************
// ********************************************************************   ACP_HF - Cal GAIN      *****************************************
// ********************************************************************************************************************************************

      double  ref3V,ref1V,ref0V5;
// double results[8];

      loopTestId = main_testId + idStep_mw * 60;
      ACP_LOOP;
      if( doCal ) sprintf(testName,"Cal HF Gain");
      else sprintf(testName,"Chk HF Gain");


      //------------------------------------------------------------------------------------
      //--------------------------------- PMU setup -------------------------------------
      //------------------------------------------------------------------------------------

      fset = 3.0;
      pmu->linkFS(sig(),  true );
      pmu->setForceMode(sig(),VFVM );
      pmu->setVForce(sig(), fset, 14 V);
      pmu->turnOn(sig());


      //------------------------------------------------------------------------------------
      //--------------------------------- DMM ref measurement -------------------------------------
      //------------------------------------------------------------------------------------
      double waitDMMReady=0;

      setDMMVoltMode(fset , 0, 1, waitDMMReady);

      inst()->connectDMM(slot(), dmm::VMEAS_CALP);
      mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
      mux->connect(loopSignal , CAL_BUS , MUX_SINGLE_P);

      fset = 3 V;
      pmu->setVForce(loopSignal,fset,14 V);
      ref3V= measDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization


      fset = 1 V;
      pmu->setVForce(loopSignal,fset,14 V);
      ref1V= measDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization

      fset = 0.5 V;
      pmu->setVForce(loopSignal,fset,14 V);
      ref0V5= measDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization


      pmu->setVForce(loopSignal,0 V,14 V);


      mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);
      mux->connect(loopSignal  , PMU_PATH , MUX_SINGLE_P);
      mux->connect(loopSignal  , SIGNAL_PATH_HF , MUX_SINGLE_P);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  5 ms );   				//  wait for ADC settling


      ml_testId = loopTestId;
      ML_BEGIN;
      localFail = false;
      testId = ml_testId;

// ********************************************************************************************
// ************   ACP_HF - Cal_Gain @ R=3V          *******************
// ********************************************************************************************

      double specLimitHfGain 	        =  specLimitHfOffsetR3 + (fset * 0.005);		 // limit for measured voltage = 10mV + (programmed Value * 0.5%)
      double specLimitHfGainDiff 	        = specLimitHfOffsetR3 + (fset *1 * 0.005);	// measVoltage in differential mode = 0.5 *  measVoltage in single_ended mode


      inst()->setAcpHfRange(sig(), 3 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  5 ms );   				//  wait for ADC settling

      inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );
      inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
      inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_500);
      mux->connect(loopSignal  , SIGNAL_PATH_HF , MUX_SINGLE_P);


      fset = 3 V;
      pmu->setVForce(loopSignal,fset,14 V);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  5 ms );   				//  wait for ADC settling



// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=3V  **************************************
      inst()->setAcpHfRange(loopSignal, 3 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId,mw_chIdx,testName, "bypass @ R3V sing init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 3.3 V ,&acpWave, ref3V );
      }
      localFail+=displayDcDataOSI(testId + idStep_mw,mw_chIdx,testName, "bypass @ R3V sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_1P2_MHZ  + Single_End  @ R=3V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 2 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R3V sing init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 3.3 V ,&acpWave, ref3V );
      }
      localFail+=displayDcDataOSI(testId + 3 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R3V sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_12_MHZ  + Single_End  @ R=3V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 4 * idStep_mw,mw_chIdx,testName, " 12MHz @ R3V sing init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 3.3 V ,&acpWave, ref3V );
      }
      localFail+=displayDcDataOSI(testId + 5 * idStep_mw,mw_chIdx,testName, " 12MHz @ R3V sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_50_MHZ  + Single_End  @ R=3V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 6 * idStep_mw,mw_chIdx,testName, " 50MHz @ R3V sing init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 3.3 V ,&acpWave, ref3V );
      }
      localFail+=displayDcDataOSI(testId + 7 * idStep_mw,mw_chIdx,testName, " 50MHz @ R3V sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// ****************************************  CSC::DMD::BYPASS  + Differential  @ R=3V  **************************************

      inst()->setAcpHfRange(loopSignal, 3 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 8 * idStep_mw,mw_chIdx,testName, "bypass @ R3V diff init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 6.6 V ,&acpWave, ref3V );
      }
      localFail+=displayDcDataOSI(testId + 9 * idStep_mw,mw_chIdx,testName, "bypass @ R3V diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_1P2_MHZ  + Differential  @ R=3V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 10 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R3V diff init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 6.6 V ,&acpWave, ref3V );
      }
      localFail+=displayDcDataOSI(testId + 11 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R3V diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_12_MHZ  + Differential  @ R=3V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 12 * idStep_mw,mw_chIdx,testName, " 12MHz @ R3V diff init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 6.6 V ,&acpWave, ref3V );
      }
      localFail+=displayDcDataOSI(testId + 13 * idStep_mw,mw_chIdx,testName, " 12MHz @ R3V diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_50_MHZ  + Differential  @ R=3V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref3V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 14 * idStep_mw,mw_chIdx,testName, " 50MHz @ R3V diff init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref3V)+adjustHFADCgain( loopSignal, 6.6 V ,&acpWave, ref3V );
      }
      localFail+=displayDcDataOSI(testId + 15 * idStep_mw,mw_chIdx,testName, " 50MHz @ R3V diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// ********************************************************************************************
// ************          End of    ACP_HF - Cal_Gain @ R=3V            *******************
// ********************************************************************************************





// ********************************************************************************************
// ************          ACP_HF - Cal_Gain @ R=1V            *******************
// ********************************************************************************************
      specLimitHfGain 	   =  specLimitHfOffsetR1 + (fset * 0.005);					 // limit for measured voltage = 10mV + (programmed Value * 0.5%)
      specLimitHfGainDiff 	   = specLimitHfOffsetR1 + (fset *1 * 0.005);					// measVoltage in differential mode = 0.5 *  measVoltage in single_ended mode

      fset = 1.0;
      pmu->setVForce(loopSignal, fset, 14 V);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  5 ms );   				//  wait for ADC settling

      inst()->setAcpHfRange(loopSignal, 1 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );


// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 16 * idStep_mw,mw_chIdx,testName, "bypass @ R1V sing init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref1V );
      }
      localFail+=displayDcDataOSI(testId + 17 * idStep_mw,mw_chIdx,testName, "bypass @ R1V sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_1P2_MHZ  + Single_End  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 18 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R1V sing init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref1V );
      }
      localFail+=displayDcDataOSI(testId + 19 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R1V sing cal chec",U_V,  fset , offset,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_12_MHZ  + Single_End  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      inst()->armAcp(loopSignal,&acpWave);
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 20 * idStep_mw,mw_chIdx,testName, " 12MHz @ R1V sing init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref1V );
      }
      localFail+=displayDcDataOSI(testId + 21 * idStep_mw,mw_chIdx,testName, " 12MHz @ R1V sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_50_MHZ  + Single_End  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 22 * idStep_mw,mw_chIdx,testName, " 50MHz @ R1V sing init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref1V );
      }
      localFail+=displayDcDataOSI(testId + 23 * idStep_mw,mw_chIdx,testName, " 50MHz @ R1V sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());


// ****************************************  CSC::DMD::BYPASS  + Differential  @ R=1V  **************************************

      inst()->setAcpHfRange(loopSignal, 1 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 24 * idStep_mw,mw_chIdx,testName, "bypass @ R1V diff init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 2.2 V ,&acpWave, ref1V );
      }
      localFail+=displayDcDataOSI(testId + 25 * idStep_mw,mw_chIdx,testName, "bypass @ R1V diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_1P2_MHZ  + Differential  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 26 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R1V diff init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 2.2 V ,&acpWave, ref1V );
      }
      localFail+=displayDcDataOSI(testId + 27 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R1V diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_12_MHZ  + Differential  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 28 * idStep_mw,mw_chIdx,testName, " 12MHz @ R1V diff init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 2.2 V ,&acpWave, ref1V );
      }
      localFail+=displayDcDataOSI(testId + 29 * idStep_mw,mw_chIdx,testName, " 12MHz @ R1V diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_50_MHZ  + Differential  @ R=1V  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref1V);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 30 * idStep_mw,mw_chIdx,testName, " 50MHz @ R1V diff init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref1V)+adjustHFADCgain( loopSignal, 2.2 V ,&acpWave, ref1V );
      }
      localFail+=displayDcDataOSI(testId + 31 * idStep_mw,mw_chIdx,testName, " 50MHz @ R1V diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());

// ********************************************************************************************
// ************       End of   ACP_HF - Cal_Gain @ R=1`V            *******************
// ********************************************************************************************

      fset = 0.50;
      pmu->setVForce(loopSignal, fset, 14 V);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  5 ms );   				//  wait for ADC settling


      specLimitHfGain 	 =  specLimitHfOffsetR0P5 + (fset * 0.005);					 // limit for measured voltage = 10mV + (programmed Value * 0.5%)
      specLimitHfGainDiff 	 = specLimitHfOffsetR0P5 + (fset *1 * 0.005);					// measVoltage in differential mode = 0.5 *  measVoltage in single_ended mode



// ********************************************************************************************
// ****************           ACP_HF - Cal_Gain @ R=0.5V               *******************
// ********************************************************************************************

      inst()->setAcpHfRange(loopSignal, 0.5 V , SINGLE_ENDED);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
//      double resolutionAcpR0P5Gain = 1.2 / 0x10000; // 1 << 16

// ****************************************  CSC::DMD::BYPASS  + Single_End  @ R=0.5  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 32 * idStep_mw,mw_chIdx,testName, "bypass @ R0V5 sing init",U_V,  fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 0.55 V ,&acpWave, ref0V5 );
      }
      localFail+=displayDcDataOSI(testId + 33 * idStep_mw,mw_chIdx,testName, "bypass @ R0V5 sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());








// ****************************************  F_1P2_MHZ  + Single_End  @ R=0.5  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 34 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R0V5 sing init",U_V,  fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 0.55 V ,&acpWave, ref0V5 );
      }
      localFail+=displayDcDataOSI(testId + 35 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R0V5 sing cal chec",U_V, fset, offset ,100,100, specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_12_MHZ  + Single_End  @ R=0.5  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 36 * idStep_mw,mw_chIdx,testName, " 12MHz @ R0V5 sing init",U_V,  fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 0.55 V ,&acpWave, ref0V5 );
      }
      localFail+=displayDcDataOSI(testId + 37 * idStep_mw,mw_chIdx,testName, " 12MHz @ R0V5 sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_50_MHZ  + Single_End  @ R=0.5  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 38 * idStep_mw,mw_chIdx,testName, " 50MHz @ R0V5 sing init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 0.55 V ,&acpWave, ref0V5 );
      }
      localFail+=displayDcDataOSI(testId + 39 * idStep_mw,mw_chIdx,testName, " 50MHz @ R0V5 sing cal chec",U_V, fset, offset ,100,100,specLimitHfGain,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  CSC::DMD::BYPASS  + Differential  @ R=0.5  **************************************

      inst()->setAcpHfRange(loopSignal, 0.5 V , DIFFERENTIAL);						// DIFFERENTIAL + SINGLE_ENDED - 2 Modes
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
      inst()->setAcpHfLowPassFilter(loopSignal, CSC::DMD::BYPASS);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 40 * idStep_mw,mw_chIdx,testName, "bypass @ R0V5 diff init",U_V,  fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref0V5 );
      }
      localFail+=displayDcDataOSI(testId + 41 * idStep_mw,mw_chIdx,testName, "bypass @ R0V5 diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_1P2_MHZ  + Differential  @ R=0.5  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_1P2_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 42 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R0V5 diff init",U_V,  fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref0V5 );
      }
      localFail+=displayDcDataOSI(testId + 43 * idStep_mw,mw_chIdx,testName, "1.2MHz @ R0V5 diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_12_MHZ  + Differential  @ R=0.5  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_12_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 44 * idStep_mw,mw_chIdx,testName, " 12MHz @ R0V5 diff init",U_V, fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref0V5 );
      }
      localFail+=displayDcDataOSI(testId + 45 * idStep_mw,mw_chIdx,testName, " 12MHz @ R0V5 diff cal chec",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());



// ****************************************  F_50_MHZ  + Differential  @ R=0.5  **************************************

      inst()->setAcpHfLowPassFilter(loopSignal, F_50_MHZ);
      if( doCal )
	 acp->setAcpCalibrationGain(loopSignal, HIGH_FREQUENCY, 0);					  		// depending on Filter + Range + Mode
      offset= sampleHF_DC(  loopSignal , &acpWave  );
      offset+=(fset-ref0V5);
      if( doCal )
      {
	 localFail+=displayDcDataOSI(testId + 46 * idStep_mw,mw_chIdx,testName, " 50MHz @ R0V5 diff init",U_V,  fset, offset ,100,100,800 mV,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());
	 offset=(fset-ref0V5)+adjustHFADCgain( loopSignal, 1.1 V ,&acpWave, ref0V5 );
      }
      localFail+=displayDcDataOSI(testId + 47 * idStep_mw,mw_chIdx,testName, " 50MHz @ R0V5 diff cal check",U_V, fset, offset ,100,100,specLimitHfGainDiff,  0,0,0,0,1,DiagSupportLib::GetSlotNumber());

// ********************************************************************************************
// ************       End of   ACP_HF - Cal_Gain @ R=0.5V            *******************
// ********************************************************************************************


      ML_END(localFail);

      pmu->turnOff(loopSignal);


      LOOP_END;
      inst()->memory()->removeWaveform(sig() ,&acpWave);



// ********************************************************************************************************************************************
// ********************************************************************  End of ACP_HF - Cal  GAIN      **********************************
// ********************************************************************************************************************************************




//  *******************    reset  *********************

      acp->setAcpHfClock(sig(),false);

      mux->connect(sig()  , GND_SENSE , MUX_INTERN);
      mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);
      mux->connect(sig()  , SIGNAL_PATH_HF , MUX_DISCONNECT);



      //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      /////////////////////////////////////     End of ADC_HF - CALIBRATION      //////////////////////////////////////////
	 //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////




	 fset = 0;
	 pmu->setVForce(sig(),fset,14 V);
	 PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),10 ms );

	 pmu->linkFS(sig(),  true );
	 pmu->turnOff(sig());

	 inst()->connectDMM( slot(), dmm::OPEN);

	 if( doCal )
	 {

	    passDetect=result();

	    if(passDetect)
	    {
	       acp->writeAcpCalDataToEeprom(sig());
	       if( dispPassRes )
	          printf("\n\n*** P A S S !!!  =>  HF ADC cal datas are written to eeprom ***\n\n");
	    }
	    else
	    {
	       acp->readAcpCalDataFromEeprom(sig());
	       printf("\n\n*** F A I L !!!  =>  HF ADC  cal datas are  n o t  written to eeprom ***\n\n");
	    }
	 }
	 return result();

}

void MultiWaveResistorCal::registerTask()
{
}

//  This test is absent in SMC list"
bool MultiWaveResistorCal::test()
{
//	 signed int  signal;
   double  waitDMMReady = 0;

   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle("CAL Resistor");
   }
   setTestName("CAL Resistor");
   int testId = 0;


   double    resistor,
      trueResValue10M,
      trueResValue1M,
      trueResValue500k,
      trueResValue50k,
      trueResValue5k,
      trueResValue500R,
      trueResValue200R;

   char testName[100];
   bool failed;

   bool dispPassRes = true;

   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;

   pmu = inst()->pmu();
   mux = inst()->mux();

   ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      /////////////////////////////////////////////   CAL_RESISTOR CALIBRATION ///////////////////////////////////////////
      ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#if REAL_MACHINE_MODE
      vm()->resetMeter();
      vm()->clrError();
#endif

      mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
      mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

      inst()->connectDMM(slot(), dmm::RMEAS_KELVIN);


      if( dispPassRes )
      {
	 m_dlog->DLogTestMessage(0,"\n\n");
	 m_dlog->DLogTestMessage(0,"****************************************************************************");
	 m_dlog->DLogTestMessage(0,"*****************          RESISTOR CALIBRATION            *****************");
	 m_dlog->DLogTestMessage(0,"****************************************************************************\n\n");
      }


#if REAL_MACHINE_MODE
      vm()->dmdFResConfig();						// auf R configuration

      vm()->setNPLC(FRes, 10);
#endif
//  vm()->setNPLC(FRes, 100);




      sprintf(testName,"CAL Resistor");


      inst()->connectCALRes(slot(),cal::R10M);
#if REAL_MACHINE_MODE
      vm()->setResRng(10e6);
#endif
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      resistor = measDMM(waitDMMReady);
      trueResValue10M=resistor;
      failed=displayDcDataOSI(testId,0,testName," 10MOhm",U_Ohms,10000000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

      inst()->connectCALRes(slot(),cal::R1M);
#if REAL_MACHINE_MODE
      vm()->setResRng(1e6);
#endif
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
#if REAL_MACHINE_MODE
      resistor = vm()->measRes();
#endif
      resistor = measDMM(waitDMMReady);
      trueResValue1M=resistor;
      failed=displayDcDataOSI(autoIncr_mw,0,testName," 1MOhm",U_Ohms,1000000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

      inst()->connectCALRes(slot(),cal::R500k);
#if REAL_MACHINE_MODE
      vm()->setResRng(600e3);
#endif
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      resistor = measDMM(waitDMMReady);
      trueResValue500k=resistor;
      failed=displayDcDataOSI(autoIncr_mw,0,testName," 500kOhm",U_Ohms,500000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

      inst()->connectCALRes(slot(),cal::R50k);
#if REAL_MACHINE_MODE
      vm()->setResRng(60e3);
#endif
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      resistor = measDMM(waitDMMReady);
      trueResValue50k=resistor;
      failed=displayDcDataOSI(autoIncr_mw,0,testName," 50kOhm",U_Ohms,50000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

      inst()->connectCALRes(slot(),cal::R5k);
#if REAL_MACHINE_MODE
      vm()->setResRng(6000);
#endif
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      resistor = measDMM(waitDMMReady);
      trueResValue5k=resistor;
      failed=displayDcDataOSI(autoIncr_mw,0,testName," 5kOhm",U_Ohms,5000,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

      inst()->connectCALRes(slot(),cal::R500R);
#if REAL_MACHINE_MODE
      vm()->setResRng(600);
#endif
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      resistor = measDMM(waitDMMReady);
      trueResValue500R=resistor;
      failed=displayDcDataOSI(autoIncr_mw,0,testName," 500Ohm",U_Ohms,500,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

      inst()->connectCALRes(slot(),cal::R200R);
#if REAL_MACHINE_MODE
      vm()->setResRng(300);
#endif
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      resistor = measDMM(waitDMMReady);
      trueResValue200R=resistor;
      failed=displayDcDataOSI(autoIncr_mw,0,testName," 200Ohm",U_Ohms,200,resistor,100,100,0,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());


      inst()->connectDMM(slot(), dmm::OPEN);
      inst()->connectCALRes(slot(),cal::ROPEN );

      waitms(1);
#if REAL_MACHINE_MODE
      vm()->dmdVoltConfig();						// auf Vmeas configuration
#endif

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
	    m_dlog->DLogTestMessage(0,"******************       resistor measurement PASSED !!!!   ******************");
	    m_dlog->DLogTestMessage(0,"******************     resistor values are stored in EEPROM     **************\n\n");
	 }

      }
      else
      {
	 m_dlog->DLogTestMessage(0,"******************       resistor measurement FAILED !!!!   ******************");
	 m_dlog->DLogTestMessage(0,"************************    aborting PMU verification ************************\n\n");
      }

      //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      /////////////////////////////////////////////  END of RESISTOR CALIBRATION ////////////////////////////////////////
	 //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	 return( result());
}



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void MultiWaveClearCalData::registerTask()
{
}

bool MultiWaveClearCalData::test()
{
   csc::UINT32 length = 502;
   bool failed;

   const char *testName = "Clear Caldata";
   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   int testId = 0;

   for(csc::UINT32 i = 0 ; i < length; i++)
   {
      inst()->eeprom()->writeBufferd(sig(),i,0);
   }

   inst()->eeprom()->flushBuffer(sig());

   // compare stored values

   int fails=0;
   for(csc::UINT32 i = 0; i < length; i++)
   {
      csc::UINT32 eData;

      inst()->eeprom()->read(sig(),i ,eData);

      if( eData != 0 )
      {
	 fails++;
      }
   }

   failed=displayDcDataOSI(testId,channel(),"clear Caldata","data = 0",U_INT,0 ,fails,0,0,00,1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

   return( result());
}



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void MultiWaveMeasAgnd::registerTask()
{
}

bool MultiWaveMeasAgnd::test()
{
   double   waitDMMReady=0.0;
//   double   measVal;
//   bool 	failed;
   const char *testName = "meas AGND";
//   signed int fails=0;
   double aGndOffset[8];

   if (!m_title)
   {
   		m_dlog->useRegistry(localRegistryMW);
   		m_dlog->DLogTestTitle(testName);
   }
   setTestName(testName);
   int testId = 0;
#if REAL_MACHINE_MODE
      vm()->resetMeter();
      vm()->clrError();
      vm()->dmdVoltConfig();						// auf Vmeas configuration
#endif
     setDMMVoltMode(1 V , 0, 1, waitDMMReady);

     inst()->connectDMM(slot(), dmm::VMEAS_CALP);
     inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);
     inst()->connectCALRes(slot(),cal::ROPEN);


     setChannel( allAcpChannels() );	// enable acp channels

     inst()->mux()->connect(sig(),SIGNAL_PATH_HF,MUX_LOOP_BACK);
     inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
     inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED);

      ACP_LOOP;

      inst()->mux()->connect(loopSignal , CAL_BUS , MUX_SINGLE_P);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );
      aGndOffset[mw_chIdx]= measDMM(waitDMMReady);	  		  // force voltage offset - measurement via DMM - value after initialization
      inst()->mux()->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),  10 ms );


     LOOP_END;


     inst()->connectDMM(slot(), dmm::OPEN);



     displayDcDataOSI(testId,mw_chIdx ,testName, "HF ADC inputs AGND",U_mV,    0 mV , aGndOffset[mw_chIdx],100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());



   return( result());
}



