/**********************************************************************
 * Module:	CSCMeasurePETemperature.cpp                                              
 *                                                                    
 * Author:	Ovi Chitayat
 *		Copyright 2006, Credence Systems Corporation              
 *                                                                    
 * Purpose:	Measure channel 6/7 Venus for temperature offset with respect to 
 *		TemperatureBaseline to determine vernier correction.
 *		implemented for STIL. 
 **********************************************************************/

#include <iostream>
#include <math.h>

#include "UtilImpl.h"
#include "CSCAbortTestException.h"
#include "CSCMeasurePETemperature.h"
#include "PateDiag.h"
#include "CDPin96BoardDiag.h"
#include "CDP96DiagUtil.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"



using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;
using namespace CSC::Services::Dibu ;

static Slot2SlotCalStruct S2ScalData;
static TempBaselineCalStruct BLcalData ;


CSCMeasurePETemperature::CSCMeasurePETemperature()
{
        setDCInterface(this) ;
}
CSCMeasurePETemperature::~CSCMeasurePETemperature()
{

}


teDiagResult
CSCMeasurePETemperature::Test ()
{
        teDiagResult testPassed(keCalDiagPass);
    try {
	testPassed = readVenusSensors();
    } catch ( Diag::MaxFailAbortTestException e ) {
        ;
    } catch ( Diag::AbortTestException e ) {
        cleanup ( );
        return keCalDiagAborted;
    } 
    cleanup ( );
    /*m_strStrm << endl << " CSCMeasurePETemperature "
              << ( ( testPassed  == keCalDiagPass ) ? " Passed " : " Failed " )
              << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return testPassed ;
}

int CSCMeasurePETemperature::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;
   ::teDiagResult result;
   
   // Get Slot of the board being tested
   std::vector<int> vSlot;
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Measure PE Temperature";
   m_dlog->DLogTestTitle(taskName);

   if(PhxUtils::isPhoenixSystem())
       return keTR_PASSED;

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   for (int i = 0; i < vSlot.size();++ i) {
	   iSlot = vSlot[i];
	   DiagSupportLib::SetSlotNumber(iSlot);

   
   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks                                       //up thr RT library
      result = Test();
	  if (result == keCalDiagPass)
			  ++resultPass;
		  if (result == keCalDiagFail)
			++resultFail;
   }
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   }
     
  // m_dlog->DLog(0, "", result,0,0, U_INT, "", DiagSupportLib::GetSlotNumber(), -1);			   

  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;
}

void CSCMeasurePETemperature::registerTask()
{
//    Register("Measure PE Temperature",
//          keTSKTYPE_DIAGNOSTICS,
//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
//          "REV000",
//          // description:
//          "Measure Channel 6's Venus Temperature Sensor for use in vernier cal correction");
//    DeclareTargetType(keInstrumentType_DPin96);
}

teDiagResult CSCMeasurePETemperature::readVenusSensors()
{
	char s[100];
	teDiagResult result ;
	double measValue;
	int NumAvgs=3, sensor = 3 ;
	int channel = sensor*2;
	CSCSDPIN96Nvm *nvm = pDPIN96->getNvm();

	pDPIN96->getNvm()->initSlot2SlotCalData(S2ScalData);
	pDPIN96->getNvm()->initTempBaselineCalData(BLcalData);
	// Reset the hw
	CSCDP96DiagUtil::dp96DiagReset(IC_RST_GLB, pDPIN96);

	pDPIN96->init(0);
	pDPIN96->setDriveModeHiZ(dpin96::SIG_SysAll);

	// Disable the monitoring on all channels
	CSCDP96DiagUtil::disableMonitorAllChan(pDPIN96);

	// Close ADC Relay mux to monitor bus
	CSCDP96DiagUtil::dp96SetAdcMuxSelect(DP96_MONITOR, pDPIN96);
	CSCUtilImpl::DMD_wait(0.001);       // UtilImpl.h

	// Set all DACs to range 1
	pDPIN96->loadPateDataByBrdAll(A_PE_PPMU_VR,
                               PATE_DRIVE_VR1
                               | PATE_CMP_VR1
                               | PATE_FV_VR1
                               | PATE_PPMU_VR1);


	// Only need the general setup for the first sensor.
	CSCDP96DiagUtil::readVenusSensor(pDPIN96, channel, NumAvgs, measValue, (sensor == 0));
	//sprintf(s, "%s %g degC\n", "Channel 6/7 PE temperature sensor reads ", measValue );
      //  m_dlog->DLogTestMessage(1, s);
	
	m_dlog->DLog(0, "", measValue, 0.0,  80.0, U_deg_C, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);
	if ( measValue > 0.0 && measValue < 80.0 ){
		S2ScalData.m_calTemp[0] = measValue;
		result = keCalDiagPass ;
	}
	else {
		S2ScalData.m_calTemp[0] =  BLcalData.m_venusTemp[sensor] ;
		result = keCalDiagFail ;
	}


	nvm->setSlot2SlotCalData(S2ScalData);
	nvm->setAcCalibratedState ( true );
	nvm->saveAcCalibrationData();

	// Disable VS-100 from montitor bus before going to next Venus.
	CSCDP96DiagUtil::disableMonitorAllChan(pDPIN96);
	return result ;
}

