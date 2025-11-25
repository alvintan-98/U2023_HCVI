/**
 *  Copyright(C) Credence Systems Corporation 2003.
 *  All rights reserved.
 *
 *  UT_VFMTest - unit test of VFM at service layer
 * 
 *  Description:   The Unit Test is to test Virtual Fail Memory 
 *                 functionalities.                                                      
 *                 It simulates the fail data in the history ram for DPIN96
 *                 and then read from history ram to generate the VFM data structure
 *                 and performs the VFM API testing
 *  
 *  <unitTestName>UT_VFMTest</unitTestName>
 *  <unitTestFiles>
 *  CSCVFMManager.cpp
 *  CSCVFM.cpp
 *  CSCVFMData.cpp
 *  CSCVFM.h
 *  CSCVFMData.h
 *  CCVFMManager.h
 *  </unitTestFiles>
 *
 *  @author Regine Tai
 *  @reversion 04/29/04
 *
 *  **********************************************************************
 */                                                               
#include <iostream>
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include "CSCRM_ResMap.h"
#include "CInstrumentManager.h"
#include "CException.h"
#include "CSCVFMManager.h"
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class 
#include "CSCRM_ResourceInfo.h"              //    CSCRM_ResourceInfo clas
#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include "CInstrumentType.h"
#include "CSCMessageDriverInterface.h"
#include "idTranslations.h"                  //    ID translations
#include "UT_ServicesUtil.h"
#include "CSCKalosRT.h"

using namespace std;
using namespace csc;

#define RES_COUNT           1       /* Number of resources=1 */
#define SITE_COUNT          1       /* Number of sites=1 */
#define MODULE_COUNT        1       /* Number of modules=1 */
#define SLOT_COUNT          2      /* Number of slots=1 */


void unitTestVFM();
void loadDefaultResMap();
//void loadCurrConfigResMap() throw (domain_error);
void getDpin96ModSlot();

static int dpin96_mod;
static int dpin96_slot;

int main(int argc, char *argv[])
{
    try {
        // load default resouce map
        //loadDefaultResMap();
        CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
        pIManager->initIM();
        pIManager->initInstruments();
        pIManager->initCleanup();
        //UT_ServicesUtil::loadDiagonalResMap();

        //  do VFM testing
        unitTestVFM();

        cout << "SUCCESS!" << endl;
    	return 0;
    }
    catch (CSCException& ex)
    {
        cerr << "ERROR: " << ex.getMessage() << endl;
    }
    catch (exception& ex)
    {
        cerr << "ERROR: " << ex.what() << endl;
    }
	return 1;
}


void unitTestVFM()
{
    CSCVFMManager vfmManager;
    CSCVFM *vfm;
    CSCVFMData *failData;
    csc::VecMemAddr failVmemAddr;
    csc::CycleCount failCycle;
    vector<csc::SignalID> failSignals;
    vector<csc::SignalID>::iterator sigItr;

    getDpin96ModSlot();

    CSCKalosRT *pRT = new CSCKalosRT;
    CSCMessageDriverInterface *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
    pRT->setInstrumentInfo(pMsgDrvIF->getInstInfoObj((int)dpin96_mod, (int)dpin96_slot));

    csc_rt::UINT data;
    // write some fails on the history RAM
    if (UT_ServicesUtil::isOnline() || UT_ServicesUtil::isSimulation()) {
        pRT->w_rt_hist_clear(OMNI);
        
        pRT->w_K2write(OMNI, R_PG_HST_CYC_CNTR, 5);
        data = pRT->w_K2read(OMNI, R_PG_HST_CYC_CNTR);
        cout << "R_PG_HST_CYC_CNTR = " << hex << data << dec<< endl;

        pRT->w_K2write(OMNI, R_PG_HST_LVM_ADD, 10);
        data = pRT->w_K2read(OMNI, R_PG_HST_LVM_ADD);
        cout << "R_PG_HST_LVM_ADD = " << hex << data << dec<< endl;
        
        pRT->w_K2write(OMNI, R_CHAN_REG, 0x02);
        data = pRT->w_K2read(OMNI, R_CHAN_REG);
        cout << "R_CHAN_REG = " << hex << data << dec<< endl;
        
        data = pRT->w_K2read(OMNI, R_TG_HST_ADD);
        cout << "R_TG_HST_ADD = " << hex << data << dec<< endl;

        pRT->w_K2write(OMNI, R_TG_FP_ACCU_FAIL, 0x1);
        cout << "R_TG_FP_ACCU_FAIL = " << hex << data << dec<< endl;

        pRT->w_K2write(OMNI, R_TG_HST_RAM, 0xffffffff);
        data = pRT->w_K2read(OMNI, R_TG_HST_RAM);
        cout << "R_TG_HST_RAM = " << hex << data << dec<< endl;
    } 
    // create VFM
    vfmManager.setCaptureDepth(1);
    vfmManager.createVFM();
    vfmManager.retrieveFailMemory();
 
    vector<csc::Site> failSites;
    vector<csc::Site>::iterator itr;
    unsigned long failCount;
    bool firstTime = true;
    
    // get fail sites
    vfmManager.getFailSites(failSites);
    // get fail data
    for (itr = failSites.begin(); itr != failSites.end(); ++itr) {
        vfm = vfmManager.getVFM(*itr);
        failCount = vfm->getFailCount();
        if (failCount == 0) {
            break;
        }
        cout << "Site : " << *itr << endl;
        cout << "Fail Cycle   Fail VmemAddr     Fail Signal IDs" << endl;
        cout << "==============================================" << endl;
        for (csc::Site i = 0; i<failCount; i++) {
            vfm->setIndex(i);
            vfm->getFailRecord(&failCycle, &failData);
            failVmemAddr = failData->getVmemAddr();
            failData->getFailSignals(failSignals);
            printf("%10llu   ", failCycle);
            printf("%10llu        ", failVmemAddr);
            for (sigItr=failSignals.begin(); sigItr != failSignals.end(); ++sigItr) {
                if (!firstTime) {
                    printf("%31s", " ");
                }
                printf("%lx\n", *sigItr);
                firstTime = false; 
            }
            cout << endl;
        }

    }

    delete pRT;

}

void getDpin96ModSlot()
{
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;
    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );

    vector<UINT32>      vec_mod;
    vector<UINT32>      vec_slot;
    vector<teInstrumentType> vec_instType;
    vector<UINT32>      vec_boardOffset;

    csc::InstrumentTypeID instrumentType_ID;
                         
    for( configIter= slotConfigMapVec.begin();
         configIter != slotConfigMapVec.end();
         configIter++){
        instrumentType_ID   = createInstrumentTypeID(configIter->get_m_instrumentType(), 0);
        if (getInstrumentType(instrumentType_ID) == csc::keInstrumentType_DPin96){
            dpin96_mod          = configIter->get_m_module();
            dpin96_slot         = configIter->get_m_slot();

	    UT_ServicesUtil     util;
	    vec_mod.push_back( dpin96_mod);
	    vec_slot.push_back( dpin96_slot);
	    vec_instType.push_back( csc::keInstrumentType_DPin96);
	    vec_boardOffset.push_back(0);

	    util.createDiagonalResMap( vec_mod, vec_slot, vec_instType, vec_boardOffset);
            break;
        }
    }

}

