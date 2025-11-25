//************************************************************************
//                                                                        
//   Revision Information:                  
//                                               
//   $Revision: 1 $                              
//   $Date: $                                              	
//   $Author: rtai $                                                  
//                                         
//************************************************************************
//                                                                        
//   $Workfile: UT_DPS16.cpp $                                 
//                                                                        
//------------------------------------------------------------------------
//                                                                        
//   Copyright(c) Credence Systems Inc., 2001                             
//                                                                        
//   Version:       1.0                                                   
//                                                                        
//   Date:          Nov, 18, 2003                                         
//                                                                        
//   Author:        Regine Tai
//                                                                        
//   Description:   The Unit Test is to test CSCDPS16Type and CSCDPS16CardImp
//                  functionalities.                                                      
//                  It performs the exception test and compare with the 
//                  golden file,  does the measuring voltage test, measuring
//                  current test and current clamping test, and set/get
//                  read back test.
//                  
//   How to run the test:
//                  UT_DPS16 - run all the following tests
//                  UT_DPS16 1 - run exception test, read back test and
//                               measuring voltage test
//                  UT_DPS16 2 - run Measureing I test
//                  UT_DPS16 3 - run I clamping test        
//                  UT_DPS16 0 - run benchmark test if it is benchmark built 
//  <unitTestName>UT_DPS16</unitTestName>
//  <unitTestFiles>
//  DPS16Type.cpp
//  DPS16CardImpl.cpp
//  DPS16Type.h
//  DPS16CardImpl.h
//  Dps16OpRegDef.h
//  </unitTestFiles>
//
//                                                                        
//************************************************************************
                                                                          
#include <iostream>                          //    cout, cin, cerr        
#include <vector>
#include <fstream>                           //    file stream            
#include <cmath>                           //    file stream            
#include <sys/stat.h>                        //    for mkdir()            
#include <sys/types.h>                       //    for mkdir()    
#include <unistd.h>                          //    for usleep()
#include "CSCTracer.h"
#include "CSCRM_ResMap.h"                    //    CSCRM_ResMap class     
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class 
#include "CSCRM_ResourceInfo.h"              //    CSCRM_ResourceInfo clas
#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include "CInstrumentManager.h"              //    CSCInstrumentManager cl
#include "CInstrumentType.h"
#include "DPS16Type.h"
#include "OutputImpl.h"
#include "CSCMessageDriverInterface.h"
#include "CInstrumentException.h"
#include "idTranslations.h"                  //    ID translations
#include "DPSManager.h"
#include "UT_ServicesUtil.h"
#include "CSCStreamHandler.h"
#include "Util.h"
#include "CSCDps16CalContainer.h"
#include "UtilImpl.h"
#include "cosmlib/time/MicroSecDelay.h"

using namespace csc;                                                      
using namespace std;                                                      
using namespace dps16; 
using namespace CSC::DMD; 
using LTXC::Cosmos::MicroSecDelay;

void unitTest(int test);
bool isOnline();
void exceptionTest(CSCDPS16Type *pInstType);
void measureITest(CSCDPS16Type *pInstType);
void measureVTest(CSCDPS16Type *pInstType);
void IClampTest(CSCDPS16Type *pInstType);
void calFuncTest(CSCDPS16Type *pInstType);
void readBackTest(CSCDPS16Type *pInstType);
//void DPSManagerTest();
void getDps16ModSlot();
#ifdef CSC_BENCHMARK_EN
void benchmarkTest(CSCDPS16Type *pInstType);
#endif

#define SITE_COUNT              1

#define SINGLE_MODE_CHANNEL     0
#define DUAL_MODE_CHANNEL       17
#define QUAD_MODE_CHANNEL       25
#define OCTAL_MODE_CHANNEL      29

#define LOGFILE "UT_DPS16.log"
#define GOLDENFILE "$DMD/tools/unitTestSupportFiles/UT_DPS16.log.golden"

CSCOutputImpl *msg = CSCOutputImpl::getInstance();
csc::UINT32 dps16_mod;
csc::UINT32 dps16_slot;
CSCDPS16Type *pDPS16Type;
csc::UINT32 sigID = (keInstrumentType_DPS16 << 24) | 0x10; // all 16 pins
ofstream logfile(LOGFILE);

unsigned long dpsMask[numPhysicalDPS] = {
    0x1, 0x2, 0x4, 0x8,
    0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800,
    0x1000, 0x2000, 0x4000, 0x8000
    };

// the vale of the referance resistors on the dps board
double refResistors[ 4 ];

void resMapSetupDPS16Only() {

  vector<UINT32> vec_mod;
  vector<UINT32> vec_slot;
  vector<UINT32> vec_brdOffset;
  vector<csc::teInstrumentType> vec_instType;
  UT_ServicesUtil util;
  
  if( util.getTestHeadConfigMapByInstType( csc::keInstrumentType_DPS16, vec_mod, vec_slot ) == false ) {
    cerr << "Error: UT_ServicesUtil::getTestHeadConfigMapByInstType() " << endl;
    return; 
  }

  vector<UINT32>::iterator iter;
  int boardOffset = 0;
  for( iter = vec_slot.begin(); iter != vec_slot.end(); ++iter ) {
    vec_brdOffset.push_back(boardOffset);
    vec_instType.push_back(csc::keInstrumentType_DPS16 );
  }
  util.createDiagonalResMap(vec_mod, vec_slot, vec_instType, vec_brdOffset);
  
}


int main(int argc, char* argv[])
{
    int    result = 0;
    CSCOutputHandler *streamHandler = new CSCStreamHandler;

    msg->addHandler(streamHandler);
    //CSCRM_ServicesResMapInterfaceImpl* pResMap =CSCRM_ServicesResMapInterfaceImpl::getInterface();

    //const uint64_t CPU_SPEED = 2395902000;        // curacao-lnx
    //double CPU_SPEED = 2395.902; // MHz
    //CSCTRACER_SETCLKRATE( CPU_SPEED ); // MHz
    CSCTRACER_SETCLKRATE_EXT;

    //  if file can't be opened raise an exception
    if (!logfile.is_open())
    {
        cerr << "File write error" << endl;
        return 1;
    }

    try{
        CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
        pIManager->initIM();
        pIManager->initInstruments();
        pIManager->initCleanup();
        //CSCDPS16Type *tmpDPS16 = new CSCDPS16Type(0);
        //tmpDPS16->hardwareReset();
        //delete tmpDPS16;
        //UT_ServicesUtil::loadDiagonalResMap();
	resMapSetupDPS16Only();

        int test = 99;
        if (argc > 1) {
            test = atoi(argv[1]);
        }
        unitTest(test);

    }
    catch (CSCErrorException &e ){
      result = 3;
      msg->output(csc::Error_T, e.getMessage().c_str());
      msg->output(csc::Message_T, "UT_DPS16 Fail\n");
     }
    catch (std::domain_error &ex) {
      //    output error description
      std::cerr << ex.what() << endl;
      std::cerr << "UT_DPS16 Fail\n";
      result = 2;
     }

    if (logfile.is_open()) {
        logfile.close();
    }
     
    return result;
}

void getReferanceResistors ( )
{
  CSCDps16CalContainer calContainer ( dps16_mod, dps16_slot );
  calContainer.getNistRref ( refResistors[ 0 ], refResistors[ 1 ],
			     refResistors[ 2 ], refResistors[ 3 ] );
}

void unitTest(int test)
{
    CSCInstrumentType *pInstrumentType = 0;
    CSCDPS16Type *pDPS16Type = 0;
    CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    //CSCRM_ResMapInterface *pRsMap      = pResMapIfImpl->getResMapInterface();      


    //pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( createInstrumentTypeID(keInstrumentType_DPS16, 0) );
    pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( keInstrumentType_DPS16 );
    pDPS16Type = (CSCDPS16Type *)pInstrumentType;

    if (!pDPS16Type) {
        cout << "No DPS16 board available" << endl;
        return;
    }
    getDps16ModSlot();
    //dps16_mod = 0; dps16_slot = 3;
    // reset memory write control logic, reset ADC write
    //pDPS16Type->writeReg(dps16_mod, dps16_slot, 0x8, 0x42, -1);

    getReferanceResistors ( );

    // general functions testing
    if (test == 1 || test == 99) {
        exceptionTest(pDPS16Type);     
        measureVTest(pDPS16Type);
    }
    
    
    // general functions testing
    if (test == 2 || test == 99) {
       measureITest(pDPS16Type);
    }

    // general functions testing
    if (test == 3 || test == 99) {
        IClampTest(pDPS16Type);
    }

    // data read back test
    if (test > 0 || test == 99) {
        readBackTest(pDPS16Type);
    }

#ifdef CSC_BENCHMARK_EN
    if (test == 0) { 
        benchmarkTest(pDPS16Type);
    }
#endif

}


void getDps16ModSlot()
{
    // get first DPS16 module slot from test head config
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    //CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;
    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );

    csc::InstrumentTypeID instrumentType_ID;
                         
    for( configIter= slotConfigMapVec.begin();
         configIter != slotConfigMapVec.end();
         configIter++){
        instrumentType_ID   = createInstrumentTypeID(configIter->get_m_instrumentType(), 0);
        if (getInstrumentType(instrumentType_ID) == csc::keInstrumentType_DPS16){
            dps16_mod          = configIter->get_m_module();
            dps16_slot         = configIter->get_m_slot();
            break;
        }
    }

}

void getMeasurementFromAdc ( CSCDPS16Type *pInstType,
			     int templateLoc,
			     std::vector<double>& data )
{
    

    pInstType->resetADCPointer(dps16_mod, dps16_slot);
    csc::UINT32 ADCCtrl = 0x410 | templateLoc;
    pInstType->startADCConversion(dps16_mod, dps16_slot, ADCCtrl); //run accumulated mode

    pInstType->waitForSequencer( dps16_mod, dps16_slot);

    pInstType->readADCDataViaRAM(dps16_mod, dps16_slot, data);
}

void getOffLineMeasurement ( double expectedValue,
			     std::vector<double>& measuredData)
{
    measuredData.clear ( );
    for ( int dpsNum = 0 ; dpsNum < dps16::numPhysicalDPS; ++dpsNum ) {
	measuredData.push_back ( expectedValue );
    }
	
}

void getVoltageMeasurement ( CSCDPS16Type *pInstType,
			     int           templateLoc,
			     double        expectedV,
			     bool          accrossRefV,
			     std::vector<double>& data )
{
    if ( isOnline ( ) == false ) {
	getOffLineMeasurement ( expectedV, data );
	return;
    } 

    if ( expectedV > 4) {
	pInstType->setMeasSource(sigID, accrossRefV ? V_MEAS_RCAL_8V : V_MEAS_8V); 
    } else {
	pInstType->setMeasSource(sigID, accrossRefV ? V_MEAS_RCAL_4V : V_MEAS_4V); 
    }

    getMeasurementFromAdc ( pInstType, templateLoc, data );
}

void measureVTest(CSCDPS16Type *pInstType)
{
    cout << "< Measure Voltage Testing >" << endl;

    sigID = (keInstrumentType_DPS16 << 24) | 0x10; // all 16 pins

    //double slew_rate = 0.01; // 10mV/us
    double iRange = 2.0;
    double iClamp = 1.95;
    double filterTime = 15.0e-6; // 15 us
    dps16::MeasSource measSource = V_MEAS_4V;
    double delay = 50.0e-3; // 50ms
    double sampleInterval = 10.0e-6; // 10us
    int samples = 100;
    int templateLoc = 0;

    cout << "Set I range     = " << iRange << endl; 
    pInstType->setIRange(sigID, iRange);
    cout << "Set I clamp     = " << iClamp << endl;
    pInstType->setIClamp(sigID, 2.0, iClamp); // range, value
    cout << "Filter time     = " << filterTime << endl;  
    pInstType->setMeasFilter(sigID, filterTime); // 15us , or 80us
    cout << "Measure source  = " << measSource << endl; 
    pInstType->setMeasSource(sigID, measSource); 
    cout << "Template loc    = " << templateLoc << endl; 
    cout << "ADC delay       = " << delay << endl; 
    cout << "Sample interval = " << sampleInterval << endl;
    cout << "Num of samples  = " << samples << endl;
    pInstType->setMeasParam(sigID, templateLoc, delay, sampleInterval, samples);
    pInstType->setVForce(sigID, 6.0, 0); // range, value
    pInstType->connectOutPut(sigID);
    double preVol = 0;
    //int settlingTime = 0;
    //double wait;
    //double getV;
    UINT32  i;
    double v;
    int status = 0;

    // forcing voltage from 0 to 6
    for (v=1; v<=6; v++) {
        cout << "Forcing Voltage = " << v << endl;
        cout << "---------------------------------------------------------------" << endl;
        pInstType->setVForce(sigID, 6.0, v); // range, value

        // Calculate the settling time
        //settlingTime = (int)((v - preVol) / slew_rate) + 600;
        preVol = v;
        CSCUtilImpl::DMD_wait(50.0e-3);  

	std::vector<double> measuredV;
	bool accrossRef = false;
	getVoltageMeasurement ( pInstType, templateLoc, v, accrossRef, measuredV );

        for (i = 0; i < measuredV.size( ); i++) {
            cout << "DPS element " << i << " = " << measuredV[ i ] << endl;
	    double maxError = (v * dps16::DPS16_V_LIMIT_ACC) + dps16::DPS16_V_LIMIT_OFFSET;
	    if ( fabs ( v - measuredV[ i ] ) > maxError ) {
                cout << "FAIL" << endl;
                status = status | 1;
            }
        }
        cout << "---------------------------------------------------------------" << endl;
    }
    pInstType->setVForce(sigID, 6.0, 0.0); // range, value

    if (status) {
        cout << "Measure voltage failed on some DPS elements" << endl;
        cout << "Please run dps16 diag to verify those elements" << endl;
    }

}

void measureITest(CSCDPS16Type *pInstType)
{
    cout << "< Measure Current Testing at 2A range>" << endl;

    //double slew_rate = 0.01; // 10mV/us
    double iRange[4] = {2.0, 0.2, 0.002, 0.0002 };
    double iClamp[4] = {2.0, 0.2, 0.010, 0.010 };

    double iRangeOffsetSpec[dps16::numOfCurrentRanges] = { 
	dps16::DPS16_I_LIMIT_OFFSET_Rng1,
	dps16::DPS16_I_LIMIT_OFFSET_Rng2,
	dps16::DPS16_I_LIMIT_OFFSET_Rng3,
	dps16::DPS16_I_LIMIT_OFFSET_Rng4 };

    double iRangeAccSpec[dps16::numOfCurrentRanges] = {
	dps16::DPS16_I_LIMIT_ACC_Rng1,
	dps16::DPS16_I_LIMIT_ACC_Rng2,
	dps16::DPS16_I_LIMIT_ACC_Rng3,
	dps16::DPS16_I_LIMIT_ACC_Rng4
    };

    
    dps16::CalCtrlFunc calCtrlAry[4] = {R1, R2, R3, R4};
    double filterTime = 80.0e-6; // 80 us
    dps16::MeasSource measSource = I_MEAS;
    double delay = 5.0e-3; // 5ms 
    double sampleInterval = 10.0e-6; // 10us
    int samples = 10;
    int templateLoc = 0;
    //int preVol = 0;
    //int settlingTime = 0;
    //int wait;
    //double error = 0.1;  // 90%
    //unsigned long int numOfData = 0; 
    //double *data, range;
    double iResult, iExpect, iExpectLo, iExpectHi;
    int v;
    string Result;
    bool status = true;
    csc::UINT32 ADCCtrl; 
    for (int rangeIdx = 0; rangeIdx < 4; rangeIdx++) {
        //usleep(100);
        cout << "Measure source  = " << measSource << endl; 
        pInstType->setMeasSource(sigID, measSource); 
        cout << "Set I clamp     = " << iClamp[rangeIdx] << endl;
        pInstType->setIClamp(sigID, 2.0, iClamp[rangeIdx]); // range, value
        cout << "Set I range     = " << iRange[rangeIdx] << endl; 
        pInstType->setIRange(sigID, iRange[rangeIdx]);
        cout << "Filter time     = " << filterTime << endl;  
        pInstType->setMeasFilter(sigID, filterTime); // 15us , or 80us
        cout << "Template loc    = " << templateLoc << endl; 
        cout << "ADC delay       = " << delay << endl; 
        cout << "Sample interval = " << sampleInterval << endl;
        cout << "Num of samples  = " << samples << endl;
        pInstType->setMeasParam(sigID, templateLoc, delay, sampleInterval, samples);
        pInstType->setVForce(sigID, 6.0, 0); // range, value
        // select the R1 func
        for (int dpsNum=0; dpsNum < dps16::numPhysicalDPS; dpsNum++) {
            pInstType->setCalCtrl(dps16_mod, dps16_slot, calCtrlAry[rangeIdx]);
            cout << "DPS#  vForce      rLoad      iRange      iClamp     iExpectLo   current   iExpectHi Pass/Fail"<< endl;
            //sigID = (keInstrumentType_DPS16 << 24) | dpsNum;
            // connect all dps pins to the calibration high current load bus
            if (rangeIdx < 2) {
                pInstType->setHCCalBus(dps16_mod, dps16_slot, dpsMask[dpsNum]);
                pInstType->setLCCalBus(dps16_mod, dps16_slot, 0);
            } else {
                pInstType->setHCCalBus(dps16_mod, dps16_slot, 0);
                pInstType->setLCCalBus(dps16_mod, dps16_slot, dpsMask[dpsNum]);
            }
            // forcing voltage from 1 to 6
            pInstType->connectOutPut(sigID);
            for (v=1; v<=5; v++) {
                //pInstType->resetADCPointer(dps16_mod, dps16_slot);
                pInstType->setVForce(sigID, 6.0, v); // range, value

                CSCUtilImpl::DMD_wait(20.0e-3);  
		std::vector<double> vRead;

		bool accrossRef = true;
		getVoltageMeasurement ( pInstType, templateLoc, v, accrossRef, vRead );
		
		pInstType->setMeasSource(sigID, measSource); 
                CSCUtilImpl::DMD_wait(20.0e-3);  

                ADCCtrl = 0x410 | templateLoc; //run accumulated mode
                pInstType->startMeas(sigID, templateLoc); 
		pInstType->waitForSequencer( dps16_mod, dps16_slot);

                csc::SignalID elemSigID = (keInstrumentType_DPS16 << 24) | dpsNum; 
                iResult = pInstType->getMeasData(elemSigID, 0);

                Result = "  PASS  ";
		double vr = vRead[ dpsNum ];
                iExpect =  vr / refResistors[rangeIdx];
                if (iExpect > iClamp[rangeIdx]) {
                    iExpect = iClamp[rangeIdx];
                }
		double maxError = (iRangeAccSpec[ rangeIdx ] * iExpect) + iRangeOffsetSpec[rangeIdx];
                iExpectHi =  iExpect + maxError;
                iExpectLo =  iExpect - maxError;
                    if ( (iResult > iExpectHi) || (iResult < iExpectLo) ) {
                        Result = "- FAIL -";
                        if ((v == 0) && (iResult < 0.02)) {
                            Result = "  PASS  ";               
                        } else {
                            status = false;
                        }
                    }
                    printf("%4d  %5.3f   %8.3f Ohm   %8.6f   %8.6f    %8.6f   %8.6f   %8.6f  %s\n", dpsNum,
                           vr, refResistors[rangeIdx], iRange[rangeIdx], iClamp[rangeIdx], iExpectLo, iResult, iExpectHi, Result.c_str() );
            }
      
            // select back to the normal dps func
            pInstType->setHCCalBus(dps16_mod, dps16_slot, 0);
            pInstType->setLCCalBus(dps16_mod, dps16_slot, 0);
            pInstType->setCalCtrl(dps16_mod, dps16_slot, Normal_DPS);
            pInstType->setVForce(sigID, 6.0, 0); // range, value
        }
    }
    cout << "---------------------------------------------------------------" << endl;

    if (status == false) {
        cout << "Measure Current failed on some DPS elements" << endl;
        cout << "Please run dps16 diag to verify those elements" << endl;
    }

    pInstType->setVForce(sigID, 6.0, 0.0); // range, value
}


void IClampTest(CSCDPS16Type *pInstType)
{
    cout << "< Current Clamp Testing at 2A range>" << endl;

    double slew_rate = 0.01; // 10mV/us
    double iRange[4] = {2.0, 0.2, 0.002, 0.0002 };

    double iClamp;
    dps16::CalCtrlFunc calCtrlAry[4] = {R1, R2, R3, R4};
    double filterTime = 15.0e-6; // 15 us
    dps16::MeasSource measSource = I_MEAS;
    double delay = 1.0e-3;      // 1ms
    double sampleInterval = 10.0e-6; // 10us
    int samples = 100;
    int templateLoc = 0;
    double v, preVol = 0;
    double settlingTime = 0;
    //int wait;
    //unsigned long int numOfData = 0; 
    double iResult, iExpect, iExpectLo, iExpectHi;
    std::vector<double> data;
    string Result;
    bool status = true;
    csc::UINT32 ADCCtrl; 
    sigID = (keInstrumentType_DPS16 << 24) | 0x10; // all 16 pins

    // check over current latch status before running the clamping test
    CSCDPSManager *DPSMgr = CSCDPSManager::getInstance();
    DPSMgr->checkOverCurrentLatchStatus();
    for (int rangeIdx = 0; rangeIdx < 1; rangeIdx++) {
        //usleep(100);
        cout << "Measure source  = " << measSource << endl; 
        pInstType->setMeasSource(sigID, measSource); 
        cout << "Set I range     = " << iRange[rangeIdx] << endl; 
        pInstType->setIRange(sigID, iRange[rangeIdx]);
        cout << "Filter time     = " << filterTime << endl;  
        pInstType->setMeasFilter(sigID, filterTime); // 15us , or 80us
        cout << "Template loc    = " << templateLoc << endl; 
        cout << "ADC delay       = " << delay << endl; 
        cout << "Sample interval = " << sampleInterval << endl;
        cout << "Num of samples  = " << samples << endl;
        pInstType->setMeasParam(sigID, templateLoc, delay, sampleInterval, samples);
        // select the R1 func
        pInstType->setVForce(sigID, 6.0, 0); // range, value
        pInstType->connectOutPut(sigID);
        for (int dpsNum=0; dpsNum<numPhysicalDPS; dpsNum++) {
            pInstType->setCalCtrl(dps16_mod, dps16_slot, calCtrlAry[rangeIdx]);
            cout << "DPS#  vForce      rLoad      iRange      iClamp     iExpectLo   current   iExpectHi Pass/Fail"<< endl;
            //sigID = (keInstrumentType_DPS16 << 24) | dpsNum;
            // connect all dps pins to the calibration high current load bus
            if (rangeIdx < 2) {
                pInstType->setHCCalBus(dps16_mod, dps16_slot, dpsMask[dpsNum]);
                pInstType->setLCCalBus(dps16_mod, dps16_slot, 0);
            } else {
                pInstType->setHCCalBus(dps16_mod, dps16_slot, 0);
                pInstType->setLCCalBus(dps16_mod, dps16_slot, dpsMask[dpsNum]);
            }
            // forcing voltage from 0 to 6
            for (iClamp=0.1; iClamp<=1.6; iClamp = iClamp+0.09) {
                pInstType->resetADCPointer(dps16_mod, dps16_slot);
                pInstType->setIClamp(sigID, 2.0, iClamp); // range, value

		v = 5.0;
                pInstType->setVForce(sigID, 6.0, v); // range, value
                // Calculate the settling time
                preVol = v;
                settlingTime = ((v - preVol) / slew_rate) + 1.0e-3;
                preVol = v;
                CSCUtilImpl::DMD_wait(settlingTime);  
                ADCCtrl = 0x410 | templateLoc; //run accumulated mode
                pInstType->startADCConversion(dps16_mod, dps16_slot, ADCCtrl); 
                double wait = delay + samples * sampleInterval + 1.0e-3;
                CSCUtilImpl::DMD_wait(wait);
                pInstType->readADCDataViaRAM(dps16_mod, dps16_slot, data);
                Result = "  PASS  ";
                iExpect = (double)v / refResistors[rangeIdx];
                if (iExpect > iClamp) {
                    iExpect = iClamp;
                }
		double maxError = (iExpect * dps16::DPS16_I_CLAMP_ACC) + dps16::DPS16_I_CLMAP_OFFSET;
                iExpectHi =  iExpect + maxError;
                iExpectLo =  iExpect - maxError;
                if ( data.size ( ) > 0 ) {
                    iResult = data[dpsNum];
                    if ( (iResult > iExpectHi) || (iResult < iExpectLo) ) {
                        Result = "- FAIL -";
                        if ((v == 0) && (iResult < 0.02)) {
                            Result = "  PASS  ";               
                        } else {
                            status = false;
                        }
                    }
                    printf("%4d  %5.3f   %8.5f Ohm   %8.6f   %8.6f    %8.6f   %8.6f   %8.6f  %s\n", dpsNum,
                           (double)v, refResistors[rangeIdx], iRange[rangeIdx], iClamp, iExpectLo, iResult, iExpectHi, Result.c_str() );
                } else {
                    Result = "  N/A  ";               
                    iResult = 0;
                    printf("%4d  %5.3f   %5f Ohm   %8.6f   %8.6f    %8.6f   %8.6f   %8.6f  %s\n", dpsNum,
                           (double)v, refResistors[rangeIdx], iRange[rangeIdx], iClamp, iExpectLo, iResult, iExpectHi, Result.c_str() );
                }
            }
      
            // select back to the normal dps func
            pInstType->setHCCalBus(dps16_mod, dps16_slot, 0);
            pInstType->setLCCalBus(dps16_mod, dps16_slot, 0);
            pInstType->setCalCtrl(dps16_mod, dps16_slot, Normal_DPS);
            pInstType->setVForce(sigID, 6.0, 0); // range, value
        }
    }
    cout << "---------------------------------------------------------------" << endl;
    DPSMgr->checkOverCurrentLatchStatus();
    UINT32 latchStatus = 0;
    pInstType->getOverCurrentSrcLatchViaReg(dps16_mod, dps16_slot, latchStatus);
    cout << "Over current source latch status = " << hex << latchStatus << dec << endl;
    // get over current latch status
    bool boolStatus = pInstType->getOverCurrentLatchStatus(sigID, 0);
    cout << "Latch status for sigID " << hex << sigID << " = " << dec << boolStatus << endl;
    if (boolStatus != true) {
        cout << "over current latch status is wrong, please check....." << endl;
	status = false;
    }
    pInstType->getOverCurrentSrcLatchViaReg(dps16_mod, dps16_slot, latchStatus);
    cout << "Over current source latch status = " << hex << latchStatus << dec << endl;

    DPSMgr->checkOverCurrentLatchStatus();
    boolStatus = pInstType->getOverCurrentLatchStatus(sigID, 0);
    cout << "Clear latch status for sigID" << hex << sigID << " = " << dec << boolStatus << endl;

    if (status == false) {
        cout << "Current Clamping failed on some DPS elements" << endl;
        cout << "Please run dps16 diag to verify those elements" << endl;
    }

}


void readBackTest(CSCDPS16Type *pInstType)
{


    cout << "< Read Back Testing >" << endl;
    UINT32 config;
    bool fail = false; 
    double delta = 0.02;

    pInstType->getConfiguration(dps16_mod, dps16_slot, config);
    cout << "getConfiguration(mod= " << dps16_mod <<", slot=" <<
        dps16_slot <<") = " << hex << config << dec << endl;
    cout << "---------------------------------------------------------------" << endl;

    UINT32 siteReg;
    pInstType->readReg(dps16_mod, dps16_slot, 0xA0, siteReg, -1);
    cout << "get enabled site register(mod= " << dps16_mod <<", slot=" <<
        dps16_slot <<") = " << hex << siteReg << dec << endl;
    cout << "---------------------------------------------------------------" << endl;



    UINT32 *data = new UINT32[DPS16CHANNEL_COUNT];
    pInstType->getSigGrpTable(dps16_mod, dps16_slot, DPS16CHANNEL_COUNT, data);
    for (int i = 0; i< DPS16CHANNEL_COUNT; i++) {
        cout << "getSigGrpTable(mod= " << dps16_mod <<", slot=" <<
            dps16_slot <<", sig" << i << ") = " << hex << *(data+i) << dec << endl;
    }
    delete [] data;
    cout << "---------------------------------------------------------------" << endl;

    data = new UINT32[SITE_COUNT];
    pInstType->getSiteTable(dps16_mod, dps16_slot, SITE_COUNT, data);
    for (int i = 0; i< SITE_COUNT; i++) {
        cout << "getSiteTable(mod= " << dps16_mod <<", slot=" <<
            dps16_slot <<", site" << i << ") = " << hex << *(data+i) << dec << endl;
    }
    delete [] data;


    dps16::MeasSource getMeasSrc;
    int measSrcIdx;
    for (measSrcIdx = dps16::MeasSrc_HexBegin; measSrcIdx <= MeasSrc_HexEnd;
         measSrcIdx++) {
        pInstType->setMeasSource(sigID, (dps16::MeasSource)measSrcIdx);
        cout << "setMeasSource(sigID = " << sigID << ") = " << measSrcIdx << endl;
        //usleep(1000);
        pInstType->getMeasSource(sigID, getMeasSrc);
        cout << "getMeasSource(sigID = " << sigID << ") = " << getMeasSrc << endl;
        if (((dps16::MeasSource)measSrcIdx != getMeasSrc)  && isOnline()) {
            if ( measSrcIdx == V_MEAS_RCAL_8V && getMeasSrc != V_MEAS_RCAL_4V) {
		cout << "FAIL" << endl;
		fail = true;
	    }
        }
    }
    cout << "---------------------------------------------------------------" << endl;
    
    double filter = 80.0e-6, getFilter;
    delta = 0.1e-6;    
    pInstType->setMeasFilter(sigID, filter);
    cout << "setMeasFilter(sigID = " << sigID << ") = " << filter << endl;
    //usleep(1000);
    pInstType->getMeasFilter(sigID, getFilter);
    cout << "getMeasFilter(sigID = " << sigID << ") = " << getFilter << endl;
    if (((getFilter > (filter + delta)) || 
         (getFilter < (filter - delta)) && isOnline())){
        cout << "FAIL" << endl;
        fail = true;
    }
    cout << "---------------------------------------------------------------" << endl;
    
    filter = 15.0e-6;
        
    pInstType->setMeasFilter(sigID, filter);
    cout << "setMeasFilter(sigID = " << sigID << ") = " << filter << endl;
    //usleep(1000);
    pInstType->getMeasFilter(sigID, getFilter);
    cout << "getMeasFilter(sigID = " << sigID << ") = " << getFilter << endl;
    if (((getFilter > (filter + delta)) || 
         (getFilter < (filter - delta)) && isOnline())){
        cout << "FAIL" << endl;
        fail = true;
    }
    cout << "---------------------------------------------------------------" << endl;

    double  getIRange = 0.0, iRange = 2.0;
    //int iRangeIdx;
    pInstType->setIRange(sigID, iRange);
    cout << "setIRange(sigID = " << sigID << ") = " << iRange << endl ;
    //usleep(1000);
    pInstType->getIRange(sigID, getIRange);
    cout << "getIRange(sigID = " << sigID << ") = " << getIRange << endl;
    if (((getIRange > (iRange + delta)) || 
         (getIRange < (iRange - delta)) && isOnline())){
         cout << "FAIL" << endl;
         fail = true;
    }
    cout << "---------------------------------------------------------------" << endl;

    getIRange = 0.0;
    iRange = 0.002;
    pInstType->setIRange(sigID, iRange);
    cout << "setIRange(sigID = " << sigID << ") = " << iRange << endl ;
    //usleep(1000);
    pInstType->getIRange(sigID, getIRange);
    cout << "getIRange(sigID = " << sigID << ") = " << getIRange << endl;
    if (((getIRange > (iRange + delta)) || 
         (getIRange < (iRange - delta)) && isOnline())){
         cout << "FAIL" << endl;
         fail = true;
    }
    cout << "---------------------------------------------------------------" << endl;
    
    // turn on dps
    bool dpsOn;
    cout << "turn on DPS (sigID = " << sigID << ")" << endl;
    pInstType->connectOutPut(sigID);
    //usleep(1000);
    pInstType->getDPSOn(sigID, dpsOn);
    cout << "getDPSOn(sigID=" << sigID << ") = " << dpsOn << endl;
    if ((dpsOn == false) && isOnline() ){
        cout << "FAIL" << endl;
        fail = true;
    }
    cout << "---------------------------------------------------------------" << endl;


    // set Meas Parameter
    UINT32 loc = 0;
    double delay = 100.0e-6, getDelay;
    double SI = 20.0e-6, getSI; 
    UINT32 NS = 400, getNS;
    cout << "setMeasParam = (delay = " << delay << ", SI = " << 
        SI << ", NS = " << dec << NS << ")" << endl; 
    pInstType->setMeasParam(sigID, loc, delay, SI, NS);
    MicroSecDelay::wait(1000);
    pInstType->getMeasParam(sigID, loc, getDelay, getSI, getNS);
    cout << "getMeasParam = (delay = " << getDelay << ", SI = " << 
        getSI << ", NS = " << dec << getNS << ")" << endl; 
    if ((getDelay > (delay + delta)) || 
        (getDelay < (delay - delta)) && isOnline()) {
        cout << "delay read back FAIL" << endl;
         fail = true;
    }
    if ((getSI > (SI + delta)) || 
        (getSI < (SI - delta)) && isOnline()) {
        cout << "sample interval read back FAIL" << endl;
	    fail = true;
    }
    if ((getNS != NS) && isOnline()) { 
        cout << "number of sample read back FAIL" << endl;
        fail = true;
    }
    cout << "---------------------------------------------------------------" << endl;

    // set V Force and get V Force
    double getVForce, vForce = 1.0;
    cout << "setVForce on DPS (sigID = " << sigID << ") = " << vForce << endl;
    pInstType->setVForce(sigID, 6.0, vForce); 
    pInstType->getVForce(sigID, getVForce); 
    cout << "getVForce on DPS (sigID = " << sigID << ") = " << getVForce << endl;
    if (((getVForce > (vForce + 0.02)) || 
         (getVForce < (vForce - 0.02)) && isOnline())){
         cout << "FAIL" << endl;
         fail = true;
    }

    cout << "---------------------------------------------------------------" << endl;
    // set I Clamp and get I Clamp
    double getIClamp, iClamp = 2.0;
    cout << "setIClamp on DPS (sigID = " << sigID << ") = " << iClamp << endl;
    pInstType->setIClamp(sigID, 2.0, iClamp); 
    pInstType->getIClamp(sigID, getIClamp); 
    cout << "getIClamp on DPS (sigID = " << sigID << ") = " << getIClamp << endl;
    if (((getIClamp > (iClamp + 0.02)) || 
         (getIClamp < (iClamp - 0.02)) && isOnline())){
         cout << "FAIL" << endl;
         fail = true;
    }

    // set I Clamp and get I Clamp
    iClamp = 0.010;
    cout << "setIClamp on DPS (sigID = " << sigID << ") = " << iClamp << endl;
    pInstType->setIClamp(sigID, 2.0, iClamp); 
    pInstType->getIClamp(sigID, getIClamp); 
    cout << "getIClamp on DPS (sigID = " << sigID << ") = " << getIClamp << endl;
    if (((getIClamp > (iClamp + 0.02)) || 
         (getIClamp < (iClamp - 0.02)) && isOnline())){
         cout << "FAIL" << endl;
         fail = true;
    }

    cout << "---------------------------------------------------------------" << endl;
    // set V Force and get V Force
    vForce = 0.0;
    cout << "setVForce on DPS (sigID = " << sigID << ") = " << vForce << endl;
    pInstType->setVForce(sigID, 6.0, vForce); 
    pInstType->getVForce(sigID, getVForce); 
    cout << "getVForce on DPS (sigID = " << sigID << ") = " << getVForce << endl;
    if (((getVForce > (vForce + delta)) || 
         (getVForce < (vForce - delta)) && isOnline())){
         cout << "FAIL" << endl;
         fail = true;
    }
    
    cout << "---------------------------------------------------------------" << endl;

    if (fail && isOnline()) {
        exit(1);
    }
}

#ifdef CSC_BENCHMARK_EN
void benchmarkTest(CSCDPS16Type *pInstType)
{


    cout << "< DPS16 Service API Bench Mark Testing >" << endl;
    UINT32 config;
    bool fail = false; 
    double delta = 0.02;
    int numtimes = 1;
    int i;
    dps16::MeasSource getMeasSrc;
    int measSrc = dps16::MeasSrc_HexBegin;
    std::vector<double> data;
    double result;


#if 0
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "setMeasSource()" );
        pInstType->setMeasSource(sigID, (dps16::MeasSource)measSrc);
        CSCTRACER_TMREND( "setMeasSource()", "" );
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "getMeasSource()" );
        pInstType->getMeasSource(sigID, getMeasSrc);
        CSCTRACER_TMREND( "getMeasSource()", "" );
    }
#endif
    double  getIRange = 0.0, iRange = 0.2;
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "setIRange()    " );
        pInstType->setIRange(sigID, iRange);
        CSCTRACER_TMREND( "setIRange()    ", "" );
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "setIRange()    " );
        pInstType->setIRange(sigID, iRange);
        CSCTRACER_TMREND( "setIRange()    ", "" );
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "getIRange()    " );
        pInstType->getIRange(sigID, getIRange);
        CSCTRACER_TMREND( "getIRange()    ", "" );
    }
    // set I Clamp and get I Clamp
    double getIClamp, iClamp = 0.2;
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "setIClamp()    ");
        pInstType->setIClamp(sigID, 2.0, iClamp); 
        CSCTRACER_TMREND( "setIClamp()    ", "");
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "getIClamp()    " );
        pInstType->getIClamp(sigID, getIClamp); 
        CSCTRACER_TMREND( "getIClamp()    ", "" );
    }
    double filter = 80.0e-6, getFilter;
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "setMeasFilter()" );
        pInstType->setMeasFilter(sigID, filter);
        CSCTRACER_TMREND( "setMeasFilter()", "" );
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "getMeasFilter()" );
        pInstType->getMeasFilter(sigID, getFilter);
        CSCTRACER_TMREND( "getMeasFilter()", "" );
    }
    // set Meas Parameter
    UINT32 loc = 0;
    double delay = 500.0e-6, getDelay;
    double SI = 10.0e-6, getSI; 
    UINT32 NS = 100, getNS;
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "setMeasParam() " );
        pInstType->setMeasParam(sigID, loc, delay, SI, NS);
        CSCTRACER_TMREND( "setMeasParam() ", "" );
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "getMeasParam() " );
        pInstType->getMeasParam(sigID, loc, getDelay, getSI, getNS);
        CSCTRACER_TMREND( "getMeasParam() ", "" );
    }
    // turn on dps
    bool dpsOn;
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "connect()      " );
        pInstType->connectOutPut(sigID);
        CSCTRACER_TMREND( "connect()      ", "" );
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "getConnectStatus()" );
        pInstType->getDPSOn(sigID, dpsOn);
        CSCTRACER_TMREND( "getConnectStatus()", "" );
    }

    // set V Force and get V Force
    double getVForce, vForce = 1.0;
    for (i = 0; i <= numtimes; i++) {
        CSCTRACER_TMRSTART( "setVForce(1V)  " );
        pInstType->setVForce(sigID, 6.0, vForce); 
        CSCTRACER_TMREND( "setVForce(1V)  ", "");
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "getVForce()    " );
        pInstType->getVForce(sigID, getVForce); 
        CSCTRACER_TMREND( "getVForce()    ", "" );
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "startMeas()      " );
        pInstType->startMeas(sigID, loc); 
        CSCTRACER_TMREND( "startMeas()      ", "" );
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "getMeasData()      " );
        result = pInstType->getMeasData(sigID, 0); // site 0
        CSCTRACER_TMREND( "getMeasData()      ", "" );
    }
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "readADCDataViaRAM()" );
        pInstType->readADCDataViaRAM(dps16_mod, dps16_slot, data );
        CSCTRACER_TMREND( "readADCDataViaRAM()", "" );
    }
    // set V Force and get V Force
    vForce = 0.0;
    pInstType->setVForce(sigID, 6.0, vForce); 
    for (i = 0; i < numtimes; i++) {
        CSCTRACER_TMRSTART( "disconnect     " );
        pInstType->disConnectOutPut(sigID);
        CSCTRACER_TMREND( "disconnect     ", "");
    }
}
#endif


void exceptionTest(CSCDPS16Type *pInstType)
{

    cout << "< Exception Testing >" << endl;
    // boundary test
    try{
        cout << "setIRange = 0.25 " << endl; 
        pInstType->setIRange(sigID, 0.25);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    try{
        cout << "setIRange = 0.2 " << endl; 
        pInstType->setIRange(sigID, 0.2);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setVForce = 6.5, V range = 6.0 " << endl; 
        pInstType->setVForce(sigID, 6.0, 6.5); // range, value
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    try {
        cout << "setVForce = 6.5, V range = 6.3 " << endl; 
        pInstType->setVForce(sigID, 6.3, 6.0); // range, value
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setIClamp = 2.5, clamp range = 2.0 " << endl; 
        pInstType->setIClamp(sigID, 2.0, 2.5); // range, value
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    try {
        cout << "setIClamp = 2.0 , range = 2.001" << endl; 
        pInstType->setIClamp(sigID, 2.001, 2.0); // range, value
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    try {
        cout << "setIClamp = 0.010 , range = 2.0" << endl; 
        pInstType->setIClamp(sigID, 2.0, 0.010); // range, value
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasParam = (delay = 150ms, SI = 10us, NS = 400) " << endl; 
        pInstType->setMeasParam(sigID, 0, 150.0e-3, 10.0e-6, 400);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasParam = (delay = 99us, SI = 10us, NS = 400) " << endl; 
        pInstType->setMeasParam(sigID, 0, 99.0e-6, 10.0e-6, 400);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasParam = (delay = 125us, SI = 10us, NS = 400) " << endl; 
        pInstType->setMeasParam(sigID, 0, 125.0e-6, 10.0e-6, 400);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasParam = (delay = 100us, SI = 15us, NS = 400) " << endl; 
        pInstType->setMeasParam(sigID, 0, 100.0e-6, 15.0e-6, 400);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasParam = (delay = 100us, SI = 110us, NS = 400) " << endl; 
        pInstType->setMeasParam(sigID, 0, 100.0e-6, 110.0e-6, 400);
    } catch (CSCException &e ){
        msg->output(csc::Error_T,e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasParam (delay = 150us, SI = 50us, NS = 70000) " << endl; 
        pInstType->setMeasParam(sigID, 0, 0.000150, 0.000050, 70000);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    try {
        cout << "setMeasParam using wrong template index " << endl; 
        pInstType->setMeasParam(sigID, 16, 0.000150, 0.000050, 70000);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "wait = 50ns" << endl; 
        pInstType->wait(50.0e-9);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "wait = 1s" << endl; 
        pInstType->wait(1);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasFilter = 300us" << endl; 
        pInstType->setMeasFilter(sigID, 300.0e-6);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasMode = MEAS_DIFF_V" << endl; 
        pInstType->setMeasMode(sigID, MEAS_DIFF_V);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasVRange = 6V" << endl; 
        pInstType->setMeasVRange(sigID, 6.0);
    } catch (CSCException &e ){
        msg->output(csc::Error_T, e.getMessage().c_str());
        logfile << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    
    logfile.close();
    //    compare log file with golden file
   char buf[1024];
   sprintf(buf, "diff -b %s %s", LOGFILE, GOLDENFILE);
   if (system(buf) != 0){
       cout << "test" << endl;
      throw domain_error("Output differs from the golden file!");
   }
}

bool isOnline()
{
    CSCTesterMode*  tmode = CSCTesterMode::getInstance();
    return tmode->getTesterMode() == csc::keOnline;
}

#if 0
void DPSManagerTest()
{
    cout << "< DPSManager Testing >" << endl;
    CSCDPSManager *DPSMgr = CSCDPSManager::getInstance();
    DPSMgr->acquireMeasData();
    double result = DPSMgr->getMeasData(sigID, SITE);
    cout << "sigID = " << sigID << ", Site = " << SITE << " , Meas Result = " << result << endl;
    cout << "---------------------------------------------------------------" << endl;

}
#endif

#if 0
void loadCurrConfigResMap(CSCRM_ServicesResMapInterfaceImpl* pResMap)
{


    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;
    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );

    csc::UINT32 res_count   = pTHConfig->get_m_configMapSize();
    csc::UINT32 site_count  = 1; //  assumption for unit test
    csc::UINT32 module_count= 4; //  only one module at this moment
    csc::UINT32 slot_count  = 10; //  Max of Slot 
                         
    pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    pResMap->init(res_count, site_count, module_count, slot_count);


   // csc::UINT32 channel_count     = 0;
  //  csc::UINT32 resource_ID       = 0;
    bool bDPS16SetFlag            = false;

    int channel_count = 16; // for DPS16

    csc::UINT32 brdNum            =0;
    for( configIter= slotConfigMapVec.begin(), brdNum =0;
         configIter != slotConfigMapVec.end();
         configIter++, brdNum++ ){

        csc::UINT32 resource_ID         = 0;
        csc::InstrumentTypeID instrumentType_ID   = createInstrumentTypeID(configIter->get_m_instrumentType(), 0);
        csc::UINT32 res_module          = configIter->get_m_module();
        csc::UINT32 res_slot            = configIter->get_m_slot();

        switch( getInstrumentType(instrumentType_ID) ){
        
         case csc::keInstrumentType_DPS16:            
            // at instrumentType for one time only
            dps16_mod = configIter->get_m_module();
            dps16_slot = configIter->get_m_slot();

            if( bDPS16SetFlag == false ){            
                pResMap->getResMap()->addInstrumentType(getInstrumentType(instrumentType_ID), DPS16CHANNEL_COUNT + 1, DPS16CHANNEL_COUNT);
                bDPS16SetFlag = true;
            }


            break;

        default:
            break;

        }

        csc::UINT32 temp32Buff = 0;
        resource_ID = (instrumentType_ID & 0xFFFF) << 16;
       
        temp32Buff  = (res_module & 0x0F ) << 12;
        resource_ID = resource_ID | temp32Buff;
        temp32Buff  = (res_slot & 0x0F ) << 8;
        resource_ID = resource_ID | temp32Buff;
        temp32Buff  = brdNum  & 0xFF;
        resource_ID = resource_ID | brdNum;

        //  add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
        pResMap->getResMap()->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_module, res_slot);

#if 0
        //  create signal map
        //  use channel 0 to 1 - single mode E1, E2
        UINT32 uiSignalID;
        for (UINT32 uiChannel = 0; uiChannel < 2; ++uiChannel)
            {
                uiSignalID = (instrumentType_ID << 16) | uiChannel;
                pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel); 
            }
       //  use channel 17  - dual mode E3, E4
       uiSignalID = (instrumentType_ID << 16) | DUAL_MODE_CHANNEL;
       pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, 17); 
       //  use channel 25 - quad mode E5, E6, E7, E8
       uiSignalID = (instrumentType_ID << 16) | QUAD_MODE_CHANNEL;
       pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, 25); 
       //  use channel 29 - octal mode E9 - E16
       uiSignalID = (instrumentType_ID << 16) | OCTAL_MODE_CHANNEL;
       pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, 29); 
#endif
#if 1
        UINT32 uiSignalID;
        if (getInstrumentType(instrumentType_ID) == csc::keInstrumentType_DPS16) {
            //  add diagnol signal group
            for (UINT32 uiChannel = 0; uiChannel < channel_count; ++uiChannel)
                {
                    uiSignalID = (instrumentType_ID << 16) | uiChannel;
                    pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel); 
                }
            //  add ALL signal group
            uiSignalID = (instrumentType_ID << 16) | channel_count;
            for (UINT32 uiChannel = 0; uiChannel < channel_count; ++uiChannel)
                {
                    pResMap->getResMap()->addSignalGroup(uiSignalID, SITE, resource_ID, uiChannel); 
                }
        }

#endif

#if 0
        UINT32 uiSignalID;
        //  add signal group 0 for fisrt 16 channels
        uiSignalID = (instrumentType_ID << 16) | 0; 
        for (UINT32 uiChannel = 0; uiChannel < 16; ++uiChannel)
            {
                pResMap->getResMap()->addSignalGroup(uiSignalID, SITE, resource_ID, uiChannel); 
            } 
#endif
    }
    //  instantiate instrument manager
    CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
   
    //  introduce Resource Map to Instrument Manager
    vector<UINT32> failModeVec;
    vector<UINT32> failSlotVec;
    vector<UINT32> failInstVec;
    pIManager->initResourceMap(pResMap, failModeVec, failSlotVec, failInstVec);
    //  generate signal/site map memory images
    pResMap->generateTables();
    
    pIManager->loadResource();
    
    // set qualified sites
    UINT32 siteBits[8] = {0, 0, 0, 0, 0, 0, 0, 0};  
    siteBits[0] = 0x1;

    pIManager->setQualifySite(site_count, siteBits);

}
#endif


