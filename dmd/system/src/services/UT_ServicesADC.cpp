//************************************************************************
//                                                                        
// File Name: UT_ServicesADC.cpp                                                                      
//------------------------------------------------------------------------
//                                                                        
//   Copyright(c) Credence Systems Inc., 2004                             
//                                                                        
//   Version:       1.0                                                   
//                                                                        
//   Date:          January 16, 2004
//                                                                        
//   Author:        Karen Shi
//                                                                        
//   Description:   The UnitTest for Instrument Layer ADC measurement API calls.
// 
//<unitTestName>UT_ServicesPPMU</unitTestName>
//<unitTestFiles>
//CInstrumentType.h
//CInstrumentType.cpp
//CInstrumentManager.h
//CInstrumentManager.cpp
//DPIN96Type.h
//DPIN96Type.cpp
//DPIN96CardImp.h
//DPIN96CardImp.cpp
//DPIN96PlanetATE.h
//DPIN96PlanetATE.cpp
//</unitTestFiles>
//                                                                                                                                                                 
//------------------------------------------------------------------------
//                                                                        
//   Change log:                                                          
//                                                                        
//   Date        Description               
//   --------    -----------------------------------------
//   01/16/04 KS Create     
//                                                                                                                                    
//========================================================================
                                                                          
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
#include "OutputImpl.h"
#include "UT_ServicesUtil.h"
#include "CSCStreamHandler.h"
                                                                          
using namespace csc;                                                      
using namespace std;                                                      
 
#define START_SCREEN    "UT_ServicesADC is an unit test for Instrment Layer ADC Measurement API calls.\n" \
                        " Copyright(c) Credence Systems Inc., 2004"

void DPIN96ADCTest ( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap );                       

void APITest();
void resMapSetupDPIN96Only();
void openFile(const string& sFileName, fstream& stream, bool bWriteAccess)
    throw (domain_error)
{
    if (bWriteAccess)
        stream.open(sFileName.c_str(), fstream::out | fstream::binary);
    else
        stream.open(sFileName.c_str(), fstream::in | fstream::binary);
    if (!stream.is_open())
    {
        char    buf[256];
        if (bWriteAccess)
            sprintf(buf, "Can't open %s file for writing!", sFileName.c_str());
        else
            sprintf(buf, "Can't open %s file for reading!", sFileName.c_str());
        throw domain_error(buf);
    }
}
                                                

void resMapSetupDPIN96Only() {

  vector<UINT32> vec_mod;
  vector<UINT32> vec_slot;
  vector<UINT32> vec_brdOffset;
  vector<csc::teInstrumentType> vec_instType;
  UT_ServicesUtil util;
  
  if( util.getTestHeadConfigMapByInstType( csc::keInstrumentType_DPin96, vec_mod, vec_slot ) == false ) {
    cerr << "Error: UT_ServicesUtil::getTestHeadConfigMapByInstType() " << endl;
    return; 
  }

  vector<UINT32>::iterator iter;
  UINT32 i =0;
  for( iter = vec_slot.begin(); iter != vec_slot.end(); ++iter ) {
    vec_brdOffset.push_back(i++);
    vec_instType.push_back(csc::keInstrumentType_DPin96 );
  }

  util.createDiagonalResMap(vec_mod, vec_slot, vec_instType, vec_brdOffset);
  
}

int main(int argc, char* argv[])
{
    int result = 0;
    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    //CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    CSCOutputHandler *streamHandler = new CSCStreamHandler;

    msg->addHandler(streamHandler);
    
    try {
        CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
        pIManager->initIM();
        pIManager->initInstruments();
        pIManager->initCleanup();
        resMapSetupDPIN96Only();
        APITest();
    } 
    catch (CSCErrorException &e ){
        result = 3;
	    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Error_T, e.getMessage().c_str());
        msg->output(csc::Message_T, "UT_ServicesADC unit test fail.\n");
    } 
    catch (std::domain_error &ex){
        cout << "UT_ServicesADC unit test fail " << endl;
        result = 2;
    }

    if( result == 0 ) {
        cout << "UT_ServicesADC Unit Test is PASS " << endl;

    } 
    else {
        cout << "UT_ServicesADC Unit Test is FAIL " << endl;
    }

    return result;
}

void resMapSetup() {

  vector<UINT32> vec_mod;
  vector<UINT32> vec_slot;
  vector<UINT32> vec_brdOffset;
  vector<csc::teInstrumentType> vec_instType;
  UT_ServicesUtil util;
  
  if( util.getTestHeadConfigMapByInstType( csc::keInstrumentType_DPin96, vec_mod, vec_slot ) == false ) {
    cerr << "Error: UT_ServicesUtil::getTestHeadConfigMapByInstType() " << endl;
    return; 
  }

  vector<UINT32>::iterator iter;
  UINT32 i =0;
  for( iter = vec_slot.begin(); iter != vec_slot.end(); ++iter ) {
    vec_brdOffset.push_back(i++);
    vec_instType.push_back(csc::keInstrumentType_DPin96 );
  }

  util.createDiagonalResMap(vec_mod, vec_slot, vec_instType, vec_brdOffset);
  
}

void APITest()
{
    CSCInstrumentType *pInstrumentType = 0;
    CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    CSCRM_ResMapInterface *pRsMap = pResMapIfImpl->getResMapInterface();    
    csc::UINT32 instTypeCount = pRsMap->getInstrumentTypeCount();
    csc::UINT32 i = 0;
    csc::InstrumentTypeID instrumentType_ID;    
        

    for( i=0; i < instTypeCount; ++i ) {
        CSCRM_InstrumentTypeInfo *pInsTypeInfo = pRsMap->getInstrumentTypeInfo( i ); 
        instrumentType_ID = createInstrumentTypeID(pInsTypeInfo->getType(), 0);

        switch( getInstrumentType(instrumentType_ID) ){ // from idTranslations.h

            case csc:: keInstrumentType_DPS16:
                break;

            case csc::keInstrumentType_DPin96:
                pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( pInsTypeInfo->getType());               
                DPIN96ADCTest(pInstrumentType, pRsMap);               
                break;

            default:
                break;
        }
    }   
}


void DPIN96ADCTest( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap )
{
  //char buff[256];
   int i = 0;
   csc::UINT32 sigIndex =0;
   int instTypeCount = pRsMap->getInstrumentTypeCount();
   csc::ResID  resID        = 0;
   csc::Site   site         = 0;
   csc::Channel channel     = 0;
   csc::UINT32 sigCount     = 0;
   csc::SignalID uiSignal   = 0;
   csc::SignalID uiSignal_0 = 0;
   csc::SignalID uiSignal_1 = 0;
   //csc::SignalID sigID      = 0;
   //csc::UINT16 grpNum       = 0;
   csc::InstrumentTypeID instrTypeID;
   CSCRM_SigChannelPairs *pSigChannelPairs;
   //vector<CSCRM_ResChannelPair*> *pResChan;
   //vector<csc::SignalID>* pSigIDList;
   vector<csc::Site> *pSiteVec = pRsMap->getQualifiedSites();  
           
   // Get first site
   site = pSiteVec->at(0);
 
   if( UT_ServicesUtil::isOnline() ){
       cout << "*** DPIN96 Instrument Online Test *** " << endl;
   } 
   else {
       cout << "*** DPIN96 Instrument Offline Test *** " << endl;
   }

   for( i = 0; i < instTypeCount; ++i ) {
       CSCRM_InstrumentTypeInfo *pInsTypeInfo = 
       pRsMap->getInstrumentTypeByType(csc::keInstrumentType_DPin96); 

       vector<csc::ResID > *pResIDVec = 0;

       instrTypeID = createInstrumentTypeID(pInsTypeInfo->getType(), 0);
       
       switch( getInstrumentType(instrTypeID) ){
           case csc::keInstrumentType_DPin96:
               pResIDVec = pInsTypeInfo->getResourceIDs();

               if( !pResIDVec->empty() ){
                   for (unsigned int j = 0; j < pResIDVec->size(); ++j) {                   
                       // 1/19/04 KS
                       // Later, may consider to test on all resources.
                       // Use first resource
                       //resID = pResIDVec->at(0);
                       resID = (*pResIDVec)[j];

                       pSigChannelPairs = pRsMap->getSignalChannel(resID, site);
           
                       // Number of signals on the resource.
                       sigCount = pSigChannelPairs->getCount();

                       for( sigIndex = 0; sigIndex < sigCount; sigIndex++ ){
                           pSigChannelPairs->getPair(sigIndex, uiSignal, channel );
                           if( sigIndex == 0 ){
                               uiSignal_0 = uiSignal;
                           }
                           if( sigIndex == 1 ){
                               uiSignal_1 = uiSignal;
                           }
                       }                 


                       /*
                       // Search for elemental signal.
                       // For now, it only allows one channel on an ADC measruement.
                       for( sigIndex =0; sigIndex < sigCount; sigIndex++ ){
                           // Get signal / channel pair
                           pSigChannelPairs->getPair(sigIndex, sigID, chanNum );
                       // Check if this signal is the elemental signal. If size of
                       // pResChan is 1, then, it is elemental signal
                           pResChan = pRsMap->getResChannel(sigID, site);
                           cout << "Size of vectors: " << pResChan->size() << endl;
                           if(pResChan->size() == 1) {
                               cout << "Find elemental signal.\n" << endl;
                               break;
                           }
                       }
                    
                       if(sigIndex == sigCount) {
                           cout << "Can not find the elemental signal." << endl;
                       }
                       */

                   }
               }
               break;

           default:
               break;
       }
   }

   //if( UT_ServicesUtil::isOnline() == false) {
   //    cout << "*** Services Layer ADC Unit Test Offline Test ***" <<  endl;
   //} else {
   //    cout << "*** Services Layer ADC Unit TestOnline Test ***" << endl;
   //}

   double value = 0.0;

   try {

       // Test connectADC(), startADCConversion(), 
       // getADCMeasResult(), and disconnectADC().
       cout << " Test connectADC() API. " << endl;
       pInstType->connectADC(uiSignal_0);
   
       cout << " Test startADCConversion() API. " << endl;
       pInstType->startADCConversion(uiSignal_0);

       cout << " Test getADCMeasResult() API. " << endl;
       pInstType->getADCMeasResult(uiSignal_0, value);
       cout << " The read back data from ADC is \n" << (double)value << endl;

       cout << " Test disconnectADC() API. " << endl;
       pInstType->disconnectADC(uiSignal_0);
   }
   catch (CSCErrorException &e ){
	   CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Error_T, e.getMessage().c_str());
        char buf[128];
        cout << "DPIN96 Services layer ADC Unit Test Fail" << endl;
        sprintf(buf, "DPIN96 Services layer ADC Unit Test Fail");
        throw domain_error(buf);       
            
    } catch (std::domain_error &ex){
        char buf[128];
        cout << "DPIN96 Services layer ADC Unit Test Fail" << endl;
        sprintf(buf, "DPIN96 Services layer ADC Unit Test Fail");
        throw domain_error(buf);       
    }

}   


