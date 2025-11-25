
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
//   $Workfile: UT_DPS16_4A.cpp $                                 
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
//   Description:   The Unit Test is to test the gang mode for DPS16
//                  It takes channel from 16 to 23  which gangs
//                  2 DPS elements and should draw up to 4A current.   
//                  The measuremnet is done by the on board resisters
//                  3 Ohm on the Cal bus, so the maximum ganged current
//                  is 2A.
//  <unitTestName>UT_DPS16</unitTestName>
//  <unitTestFiles>
//  DPS16Type.cpp
//  DPS16CardImpl.cpp
//  CInstrumentType.cpp
//  DPS16Type.h
//  DPS16CardImpl.h
//  CInstrumentType.h
//  Dps16OpRegDef.h
//  </unitTestFiles>
//
//                                                                        
//************************************************************************
                                                                          
#include <iostream>                          //    cout, cin, cerr        
#include <vector>
#include <fstream>                           //    file stream            
#include <sys/stat.h>                        //    for mkdir()            
#include <sys/types.h>                       //    for mkdir()    
#include <unistd.h>                          //    for usleep()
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
#include "cosmlib/time/MicroSecDelay.h"

using namespace csc;                                                      
using namespace std;                                                      
using namespace dps16; 
using LTXC::Cosmos::MicroSecDelay;

void unitTest();
bool isOnline();
void measureITest(CSCDPS16Type *pInstType);
void getDps16ModSlot();
void load4AGangModeResMap() throw (domain_error);
void readConfig(CSCDPS16Type *pInstType);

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
ofstream logfile(LOGFILE);

unsigned long dpsMask[24] = {
    0x1, 0x2, 0x4, 0x8,
    0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800,
    0x1000, 0x2000, 0x4000, 0x8000,
    0x0003, 0x000C, 0x0030, 0x00C0,
    0x0300, 0x0C00, 0x3000, 0xC000
    };

int main(int argc, char* argv[])
{
    int    result = 0;
    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    //CSCRM_ServicesResMapInterfaceImpl* pResMap =CSCRM_ServicesResMapInterfaceImpl::getInterface();
    CSCOutputHandler *streamHandler = new CSCStreamHandler;

    msg->addHandler(streamHandler);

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
        load4AGangModeResMap();

        unitTest();

    }
    catch (CSCErrorException &e ){
            result = 3;
            msg->output(csc::Error_T, e.getMessage().c_str());
            msg->output(csc::Error_T, "UT_DPS16 Fail\n");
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

void unitTest()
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

    readConfig(pDPS16Type);
    measureITest(pDPS16Type);
    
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


void measureITest(CSCDPS16Type *pInstType)
{
    cout << "< Measure Current Testing at ganged 4A range>" << endl;

    double slew_rate = 0.01; // 10mV/us
    double iRange = 2.0;
    double iClamp = 1.0;
    int iLoad = 3;
    
    dps16::CalCtrlFunc calCtrl = R1;
    double filterTime = 15.0e-6; // 15 us
    dps16::MeasSource measSource = I_MEAS;
    double delay = 10.0e-6; // 10us
    double sampleInterval = 10.0e-6; // 10us
    int samples = 100;
    int templateLoc = 0;
    double preVol = 0;
    int settlingTime = 0;
    int wait;
    double errorRate = 0.1;  // 90%
    //unsigned long int numOfData = 0; 
    double iResult, iExpect, iExpectLo, iExpectHi;
    //int i;
    double v;
    string Result;
    bool status = true;
    //csc::UINT32 ADCCtrl; 
    //CSCDPSManager *DPSMgr = CSCDPSManager::getInstance();
    csc::UINT32 sigID = (keInstrumentType_DPS16 << 24) | DPS16CHANNEL_COUNT; 
    // talks to channel 16 to 23

        cout << "Measure source  = " << measSource << endl; 
        pInstType->setMeasSource(sigID, measSource); 
        cout << "Set I clamp     = " << iClamp << endl;
        pInstType->setIClamp(sigID, 2.0, iClamp); // range, value
        cout << "Set I range     = " << iRange << endl; 
        pInstType->setIRange(sigID, iRange);
        cout << "Filter time     = " << filterTime << endl;  
        pInstType->setMeasFilter(sigID, filterTime); // 15us , or 80us
        cout << "Template loc    = " << templateLoc << endl; 
        cout << "ADC delay       = " << delay << endl;     // reset memory write control logic
        cout << "Sample interval = " << sampleInterval << endl;
        cout << "Num of samples  = " << samples << endl;
        pInstType->setMeasParam(sigID, templateLoc, delay, sampleInterval, samples);
        pInstType->setVForce(sigID, 6.0, 0); // range, value
        pInstType->connectOutPut(sigID);
        // select the R1 func
        for (int dpsNum=16; dpsNum<24; dpsNum++) {
            pInstType->setCalCtrl(dps16_mod, dps16_slot, calCtrl);
            cout << "DPS#  vForce   rLoad      iRange      iClamp     iExpectLo   current   iExpectHi Pass/Fail"<< endl;
            // connect the dps channels to the calibration high current load bus
            pInstType->setHCCalBus(dps16_mod, dps16_slot, dpsMask[dpsNum]);
            pInstType->setLCCalBus(dps16_mod, dps16_slot, 0);
            sigID = (keInstrumentType_DPS16 << 24) | dpsNum; 
            // forcing voltage from 0 to 2
            for (v=3; v<=6; v++) {
                iClamp = (double)v / iLoad;
                pInstType->setIClamp(sigID, 2.0, iClamp); // range, value
                pInstType->setVForce(sigID, 6.0, v); // range, value
                // Calculate the settling time
                settlingTime = (int)((v - preVol) / slew_rate) + 600;
                preVol = v;
                MicroSecDelay::wait(settlingTime);  
                pInstType->startMeas(sigID, templateLoc); 
                wait = 10 + samples * (int)sampleInterval+ 500;
                MicroSecDelay::wait(wait);
                //DPSMgr->acquireMeasData();
                iResult = pInstType->getMeasData(sigID, 0); // site 0

                Result = "  PASS  ";
                iExpect = ((double)v / iLoad);
                if (iExpect > (iClamp * 2)) {
                    iExpect = iClamp * 2;
                }
                iExpectLo = iExpect * (1-errorRate);
                iExpectHi = iExpect * (1+errorRate);
                if (isOnline()) {
                    if ( (iResult > iExpectHi) || (iResult < iExpectLo) ) {
                            Result = "- FAIL -";
                            if ((v == 0) && (iResult < 0.02)) {
                                Result = "  PASS  ";               
                            } else {
                                status = false;
                            }
                    }
                } else {
                    Result = "  N/A   ";               
                }
                printf("%4d  %5.3f   %5d Ohm   %8.6f   %8.6f    %8.6f   %8.6f   %8.6f  %s\n", dpsNum,
                       (double)v, iLoad, iRange, iClamp, iExpectLo, iResult, iExpectHi, Result.c_str() );
            }
      
            // select back to the normal dps func
            pInstType->setHCCalBus(dps16_mod, dps16_slot, 0);
            pInstType->setLCCalBus(dps16_mod, dps16_slot, 0);
            pInstType->setCalCtrl(dps16_mod, dps16_slot, Normal_DPS);
            pInstType->setVForce(sigID, 6.0, 0); // range, value
        }
    cout << "---------------------------------------------------------------" << endl;
    //turn off all dps
    sigID = (keInstrumentType_DPS16 << 24) | DPS16CHANNEL_COUNT;
    pInstType->disConnectOutPut(sigID);

    if (status == false) {
        cout << "Measure Current failed on some DPS elements" << endl;
        cout << "Please run dps16 diag to verify those elements" << endl;
    }
}


void load4AGangModeResMap()
       throw ( domain_error )
{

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

void readConfig(CSCDPS16Type *pInstType)
{
    cout << "< Read Back Testing >" << endl;
    UINT32 config;

    pInstType->getConfiguration(dps16_mod, dps16_slot, config);
    cout << "getConfiguration(mod= " << dps16_mod <<", slot=" <<
        dps16_slot <<") = " << hex << config << dec << endl;
    cout << "---------------------------------------------------------------" << endl;

    UINT32 siteReg;
    pInstType->readReg(dps16_mod, dps16_slot, 0xA0, siteReg, -1);
    cout << "get enabled site register(mod= " << dps16_mod <<", slot=" <<
        dps16_slot <<") = " << hex << siteReg << dec << endl;
    cout << "---------------------------------------------------------------" << endl;


    UINT32 *data = new UINT32[DPS16CHANNEL_COUNT+1];
    memset(data, 0, sizeof(UINT32) * (DPS16CHANNEL_COUNT+1));
    pInstType->getSigGrpTable(dps16_mod, dps16_slot, DPS16CHANNEL_COUNT + 1 , data);
    for (int i = 0; i< (DPS16CHANNEL_COUNT+1); i++) {                         
        cout << "getSigGrpTable(mod= " << dps16_mod <<", slot=" <<
            dps16_slot <<", sig" << i << ") = " << hex << *(data+i) << dec << endl;
    }
    delete [] data;
    cout << "---------------------------------------------------------------" << endl;

    data = new UINT32[SITE_COUNT];   
    memset(data, 0, sizeof(UINT32) * SITE_COUNT);
    pInstType->getSiteTable(dps16_mod, dps16_slot, SITE_COUNT, data);
    for (int i = 0; i< SITE_COUNT; i++) {
        cout << "getSiteTable(mod= " << dps16_mod <<", slot=" <<
            dps16_slot <<", site" << i << ") = " << hex << *(data+i) << dec << endl;
    }
    delete [] data;
    cout << "---------------------------------------------------------------" << endl;
}

bool isOnline()
{

    CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    csc::teOnlineMode thOnLineMode       = pTHConfig->get_THConfigMode();
    if( thOnLineMode == csc::keOnline ){
        return true;
    }
    return false;
}

