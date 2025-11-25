/**
 *  Copyright(C) Credence Systems Corporation 2003.
 *  All rights reserved.
 *
 *  UT_ResMapTest - creates resource map and stuffs it with some defaults. 
 *
 *  Usage: UT_ResMapTest
 *
 *  @author Suren Baghdasaryan
 *  @version 18Sep03
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date	Revision	Author			Description
 *   --------------------------------------------------------------------
 *   9/18/03	0.1		sbaghdas		more complex test	
 *  **********************************************************************
 */
#include <iostream>
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include "CSCRM_ResMap.h"
#include "CInstrumentManager.h"
#include "CException.h"
#include "idTranslations.h"                  //    ID translations
using namespace std;
using namespace csc;
using namespace CSC::DMD;

#define RES_COUNT           1       /* Number of resources=1 */
#define SITE_COUNT          1       /* Number of sites=1 */
#define MODULE_COUNT        4       /* Number of modules=1 */
#define SLOT_COUNT          csc::KMAX_SLOT      /* Number of slots=1 */

#define ONLINE_MODE         false   /* Online/Offline mode=Offline */
#define INSTRUMENTTYPE_ID   createInstrumentTypeID(keInstrumentType_DPin96, 0)    /* 1 Instrument type=DPIN96 */
#define CHANNEL_COUNT       96     /* Number of channels=96 */
#define RESOURCE_ID         0x00010000  /* from left to right: 1. Instrument Type=0x0001 for DPIN; 0x00-Module=0, Slot=0; 0x00-Board#=0 */
#define RES_MODILE          0       /* Module where we locate the resource */
#define RES_SLOT            0       /* Slot where we locate the resource */
#define SITE                0       /* The only site=0 */

int main()
{
    try {
        CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
        pResMap->init(RES_COUNT, SITE_COUNT, MODULE_COUNT, SLOT_COUNT);
        //  add instrument type
        pResMap->getResMap()->addInstrumentType(getInstrumentType(INSTRUMENTTYPE_ID), CHANNEL_COUNT + 1, 0, CHANNEL_COUNT);
        //  add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
        pResMap->getResMap()->addResource(RESOURCE_ID, getInstrumentType(INSTRUMENTTYPE_ID), RES_MODILE, RES_SLOT);
        //  create diagonal signal map
        UINT32 uiSignalID;
        for (UINT32 uiChannel = 0; uiChannel < CHANNEL_COUNT; ++uiChannel)
        {
            uiSignalID = (INSTRUMENTTYPE_ID << 16) | uiChannel;
            pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, RESOURCE_ID, uiChannel); 
        }
        //  add ALL signal group
        uiSignalID = (INSTRUMENTTYPE_ID << 16) | CHANNEL_COUNT;
        for (UINT32 uiChannel = 0; uiChannel < CHANNEL_COUNT; ++uiChannel)
        {
            pResMap->getResMap()->addSignalGroup(uiSignalID, SITE, RESOURCE_ID, uiChannel); 
        }
        //  instantiate instrument manager
        CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
        //  introduce Resource Map to Instrument Manager
        if (ONLINE_MODE)
        {
            //vector<ResID>   failResources;
		    vector<UINT32> failModeVec;
		    vector<UINT32> failSlotVec;
		    vector<UINT32> failInstVec;
    		pIManager->initResourceMap(pResMap, failModeVec, failSlotVec, failInstVec);
            //  generate signal/site map memory images
            pResMap->generateTables();
            pIManager->loadResource();
        }
        else
        {
            pIManager->initRtomLinker(pResMap);
            //  generate signal/site map memory images
            pResMap->generateTables();
        }
    //  do services testing



        cout << "SUCCESS!" << endl;
    	return 0;
    }
    catch (CSCErrorException& ex)
    {
        cerr << "ERROR: " << ex.getMessage() << endl;
    }
    catch (exception& ex)
    {
        cerr << "ERROR: " << ex.what() << endl;
    }
	return 1;
}


