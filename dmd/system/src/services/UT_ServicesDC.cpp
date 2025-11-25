//************************************************************************
//                                                                        
// File Name: UT_ServicesDC.cpp                                                                      
//------------------------------------------------------------------------
//                                                                        
//   Copyright(c) Credence Systems Inc., 2004
//                                                                        
//   Version:       1.0                                                   
//                                                                        
//   Date:          Jan 5th 2004
//                                                                        
//   Author:        cko
//                                                                        
//   Description:   The UnitTest for DC in Instrument Services Layer
//                  
//                                                                        
//                                                                        
//------------------------------------------------------------------------
//                                                                        
//   Change log:                                                          
//                                                                        
//   Date       Rev ID.     Author              Description               
//   --------   ----------  ------              --------------------------
//   01/05/2004    0.1      cko                  Create     
//   03/01/04 KS Add DPIN96 test code.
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
//#include "CscDmdApi.h"

//<unitTestName>UT_ServicesDC</unitTestName>
//<unitTestFiles>
//CInstrumentType.h
//CInstrumentType.cpp
//CInstrumentManager.h
//CInstrumentManager.cpp
//CPlanetATE.h
//CPlanetATE.cpp
//DPIN96Type.h
//DPIN96Type.cpp
//DPIN96CardImp.h
//DPIN96CardImp.cpp
//DPIN96PlanetATE.h
//DPIN96PlanetATE.cpp
//</unitTestFiles>

                                                                          
//using namespace csc;                                                      
using namespace std;                                                      
using namespace csc;
using namespace CSC::DMD;                                                      
 
#define START_SCREEN    "UT_ServicesDC is an unit test for DC Api in Instrument Services Layer.\n" \
                        " Copyright(c) Credence Systems Inc., 2004"

const double DeltaValue = 1.0e-9; // Delta value for floating point value comparasion.

int result = 0;  // indicates error type
                 // result = 0;   pass
                 // result = 1; Can't detect invalid voltage range passing through 
                 // result = 4: Can't detect invalid voltage values;    
                 // result = 5;  CSCErrorException error detected on DPIN96DCReadWriteTest()
                 // result = 10; error detected on DPIN96DCTest() function.
                 // result = 3; CSCErrorException error detected on main() loop;
                 // result = 2; std::domain_error error detected on main() loop;

enum DCApiFuncName {
  testSetVIH = 0,
  testSetVIL,
  testSetVOH,
  testSetVOL,
  testSetVIHH,
  testSetVClampHi,
  testSetVClampLo,
  UnknownAPIName
};


void DPIN96DCTest ( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap );                       
void APITest();
void resMapSetup();
void createSigForTest( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap, csc::SignalID &sigNo );
void DPIN96DCReadWriteTest( CSCInstrumentType *pInstType, csc::SignalID uiSignal_0);
void DPIN96DCBoundaryCheck( CSCInstrumentType *pInstType, csc::SignalID sigID);
void testValidValueOnVR2(CSCInstrumentType *pInstType, csc::SignalID sigID, DCApiFuncName whichAPI, double value);
void testValidValueOnVR0(CSCInstrumentType *pInstType, csc::SignalID sigID, DCApiFuncName whichAPI, double value);
void testValidValueOnVR1(CSCInstrumentType *pInstType, csc::SignalID sigID, DCApiFuncName whichAPI, double value);
void testValidVoltage(CSCInstrumentType *pInstType, csc::SignalID sigID, DCApiFuncName whichAPI);
void testValidVRange(CSCInstrumentType *pInstType, csc::SignalID sigID, DCApiFuncName whichAPI, double range);

void openFile(const string& sFileName, fstream& stream, bool bWriteAccess)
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

int main(int argc, char* argv[])
{
    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    CSCOutputHandler *streamHandler = new CSCStreamHandler;
    msg->addHandler(streamHandler);
    
    result = 0;

    try {
        CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
        pIManager->initIM();
        pIManager->initInstruments();
        pIManager->initCleanup();
        //UT_ServicesUtil::loadDiagonalResMap();
        resMapSetup();
        APITest();
    } 
    catch (CSCErrorException &e ){
        result = 3;
	    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Error_T, e.getMessage().c_str());
        msg->output(csc::Error_T, "UT_ServicesDC unit test fail.\n");
    } 
    catch (std::domain_error &ex){
        cout << "UT_ServicesDC unit test fail " << endl;
        result = 2;
    }
    if( result == 0){
        cout << " UT_SericesDC Unit Test is PASS " << endl;
    } 
    else {
        cout << " UT_SericesDC Unit Test is FAIL " << endl;
    }

    return result;
}

void APITest()
{
    CSCInstrumentType *pInstrumentType = 0;
    CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    CSCRM_ResMapInterface *pRsMap      = pResMapIfImpl->getResMapInterface();    
    csc::UINT32 instTypeCount          = pRsMap->getInstrumentTypeCount();
    csc::UINT32 i                      = 0;
    csc::InstrumentTypeID instrumentType_ID;

    for( i=0; i < instTypeCount; ++i ) {
        CSCRM_InstrumentTypeInfo *pInsTypeInfo= pRsMap->getInstrumentTypeInfo( i ); 
        instrumentType_ID = createInstrumentTypeID(pInsTypeInfo->getType(), 0);

        switch( getInstrumentType(instrumentType_ID)/*pInsTypeInfo->getType()*/ ){ // from idTranslations.h
            case csc::keInstrumentType_DPin96:
                pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( pInsTypeInfo->getType());               
                DPIN96DCTest(pInstrumentType, pRsMap);               
                break;

            default:
                break;
        }
    }   
}

// Create signals to use for DPIN96 instrument type test
void createSigForTest( CSCInstrumentType *pInstType,
					   CSCRM_ResMapInterface *pRsMap, 
					   csc::SignalID &sigNo )    
{
	csc::UINT32 sigIndex =0;
    int instTypeCount = pRsMap->getInstrumentTypeCount();
    csc::ResID  resID    = 0;
    csc::Site   site     = 0;
    csc::Channel channel = 0;
    csc::UINT32 sigCount = 0;
    csc::SignalID     uiSignal   = 0;
    csc::SignalID     uiSignal_0 = 0;
    csc::SignalID     uiSignal_1 = 0;

    CSCRM_SigChannelPairs *pSigChannelPairs;
   
    vector<csc::Site> *pSiteVec = pRsMap->getQualifiedSites();   
       
    site = pSiteVec->at(0); // only test first site

    for( int i = 0; i < instTypeCount; ++i ) {
        CSCRM_InstrumentTypeInfo *pInsTypeInfo= pRsMap->getInstrumentTypeInfo( i ); 
        vector<csc::ResID > *pResIDVec = 0;
        
        switch( pInsTypeInfo->getType() ){
            case csc::keInstrumentType_DPin96:
                pResIDVec= pInsTypeInfo->getResourceIDs();
                if( !pResIDVec->empty() ){
                    resID = pResIDVec->at(0);   // Test first resource
                    pSigChannelPairs = pRsMap->getSignalChannel( resID, site );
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
                }
                break;

            default:
                break; 
        }
    }

	sigNo = uiSignal_0;
}

void DPIN96DCTest( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap )    
{
	csc::SignalID sigNo = 0;

	// 4/15/04
	// By now, only do Online or Offline test, not DSIM simulation test 
	// which is done on UT_DPIN96CardImpDC.
    if( UT_ServicesUtil::isOnline() ){
        cout << "*** DPIN96 Instrument DC Levels Services Layer Online Unit Test *** " << endl;
    } else {
        cout << "*** DPIN96 Instrument DC Levels Services Layer Offline Unit Test *** " << endl;
    }

	// Create a signal to do the test
    createSigForTest( pInstType, pRsMap, sigNo);

    // DC Levels API Basic write/read test
    DPIN96DCReadWriteTest(pInstType, sigNo);
    
    // 6/17 KS will fix soon.
    // DC Levels API passing parameter boundary check
	//DPIN96DCBoundaryCheck(pInstType, sigNo);

}

void DPIN96DCBoundaryCheck( CSCInstrumentType *pInstType, csc::SignalID sigID)
{
    cout << "DC Levels API setter boundary check:" << endl;
    
    // Test level valid range / voltage value. 
    cout << "Test setVIH() valid passing paratemters: voltage rangee and voltage value." << endl;
    testValidVoltage(pInstType, sigID, testSetVIH);
    
    cout << "Test setVIL() valid passing paratemters: voltage rangee and voltage value." << endl;
    testValidVoltage(pInstType, sigID, testSetVIL);

    cout << "Test setVOH() valid passing paratemters: voltage rangee and voltage value." << endl;
	testValidVoltage(pInstType, sigID, testSetVOH);

    cout << "Test setVOL() valid passing paratemters: voltage rangee and voltage value." << endl;
	testValidVoltage(pInstType, sigID, testSetVOL);

    cout << "Test setVIHH() valid passing paratemters: voltage rangee and voltage value." << endl;
	testValidVoltage(pInstType, sigID, testSetVIHH);

    cout << "Test setVClampHi() valid passing paratemters: voltage rangee and voltage value." << endl;
	testValidVoltage(pInstType, sigID, testSetVClampHi);

    cout << "Test setVClampLo() valid passing paratemters: voltage rangee and voltage value." << endl;
    testValidVoltage(pInstType, sigID, testSetVClampLo);

    cout << "  DC Levels API setter boundary check is complete." << endl;
}

void DPIN96DCReadWriteTest( CSCInstrumentType *pInstType, csc::SignalID uiSignal_0)
{       
    double range = 8.0;
    double setValue = 0.0;
    double getValue = 0.0;

    try {   
        range = 8.0;
        setValue = 2.5;
        pInstType->setVIL(uiSignal_0, range, setValue );
        cout << "Set VIL value to " << (double)setValue << " volt. " << endl;
        getValue = 0.0;
        pInstType->getVIL(uiSignal_0, getValue);
        cout << "VIL value read back from HW is: " << (double)getValue << endl;
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
        if((getValue <= setValue + DeltaValue) && 
           (getValue >= setValue - DeltaValue)){
            cout << "PASS: the read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "FAIL: the read back value is not equal to the data written to the HW?????\n" << endl;
        }
        //}

        setValue = 1.1;
        pInstType->setVIH(uiSignal_0, range, setValue );
        cout << "VIH value written to HW is " << (double)setValue << ". " << endl;
        getValue = 0.0;
        pInstType->getVIH(uiSignal_0, getValue);
        cout << "VIH value read back from HW is: " << (double)getValue << endl;
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
        if((getValue <= setValue + DeltaValue) &&  
           (getValue >= setValue - DeltaValue)){
            cout << "The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "The read back value is not equal to the data written to the HW?????\n" << endl;
        }
        cout << endl;
        //} 

        setValue = 0.5;
        pInstType->setVOH(uiSignal_0, range, setValue );
        cout << "VOH value written to HW is " << (double)setValue << endl;
        getValue = 0.0;
        pInstType->getVOH(uiSignal_0, getValue);
        cout << "VOH value read back from HW is: " << (double)getValue << endl;
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
        if((getValue <= setValue + DeltaValue) && 
           (getValue >= setValue - DeltaValue)){
            cout << "The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "The read back value is not equal to the data written to the HW?????\n" << endl;
        }
        cout << endl;
        //} 

        setValue = 0.5;
        pInstType->setVOL(uiSignal_0, range, setValue );
        cout << "VOL value written to HW is " << (double)setValue << endl;
        getValue = 0.0;
        pInstType->getVOL(uiSignal_0, getValue);
        cout << "VOL value read back from HW is: " << (double)getValue << endl;
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
        if((getValue <= setValue + DeltaValue) && 
           (getValue >= setValue - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW?????\n" << endl;
        }
        cout << endl;
        //} 

        setValue = 4.5;
        range = 8.0;
        pInstType->setVIHH(uiSignal_0, range, setValue );
        cout << "VIHH value written to HW is " << (double)setValue << endl;
        getValue = 0.0;
        pInstType->getVIHH(uiSignal_0, getValue);
        cout << "VIHH value read back from HW is: " << (double)getValue << endl;
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
        if((getValue <= setValue + DeltaValue) && 
           (getValue >= setValue - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW?????\n" << endl;
        }
        cout << endl;
        //} 
          
        setValue = 2.5;
        range = 8.0;
        pInstType->setVClampHi(uiSignal_0, range, setValue);
        cout << "High voltage clamp value written to HW is " << (double)setValue << ". \n" << endl;
        getValue = 0.0;
        pInstType->getVClampHi(uiSignal_0, getValue);
        cout << "High voltage clamp value read back from HW is: " << getValue << endl;
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
        if((getValue <= setValue + DeltaValue) && 
           (getValue >= setValue - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW?????\n" << endl;
        }
        cout << endl;
        //} 

        setValue = 0.5;
        pInstType->setVClampLo(uiSignal_0, range, setValue);
        cout << "Low voltage clamp value written to HW is " << (double)setValue << ". \n" << endl;
        getValue = 0.0;
        pInstType->getVClampLo(uiSignal_0, getValue);
        cout << "Low voltage clamp value read back from HW is: " << (double) getValue << endl;
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
        if((getValue <= setValue + DeltaValue) && 
           (getValue >= setValue - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW?????\n" << endl;
        }
        cout << endl;
        //} 

        // test force hi, lo, pattern
        pInstType->setForceHi(uiSignal_0);
        cout << "VIH is applied as static drive high voltage (Set to FORCE_HI)." << endl;
        CSCVForceMode state = UNKNOWN_VFORCEMODE;
        pInstType->getForce(uiSignal_0, state);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(state == FORCE_HI) {
            cout << "PASS: Read back VForce mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back VForce mode is not equal to the setup????? \n" << endl;
        }
        cout << endl;
        //}

        pInstType->setForceLo(uiSignal_0);
        cout << "Set Voltage Force mode to FORCE LOW." << endl;
        state = UNKNOWN_VFORCEMODE;
        pInstType->getForce(uiSignal_0, state);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(state == FORCE_LO) {
            cout << "PASS: Read back VForce mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back VForce mode is not equal to the setup.\n" << endl;
        }
        cout << endl;
        //}

        pInstType->setForcePattern(uiSignal_0);
        cout << "Set Voltage Force mode to FORCE PATTERN." << endl;
        state = UNKNOWN_VFORCEMODE;
        pInstType->getForce(uiSignal_0, state);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(state == FORCE_PATTERN) {
            cout << "PASS: Read back VForce mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back VForce mode is not equal to the setup.\n" << endl;
        }
        cout << endl;
        //}       

        pInstType->setForceOff(uiSignal_0);
        cout << "Set Voltage Force mode to FORCE Off." << endl;
        state = UNKNOWN_VFORCEMODE;
        pInstType->getForce(uiSignal_0, state);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(state == FORCE_OFF) {
            cout << "PASS: Read back VForce mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back VForce mode is not equal to the setup.\n" << endl;
        }
        cout << endl;
        //}

        // test driverDisable/getDriverStatus()
        CSCDriverStatus drStatus;
        pInstType->driverDisable(uiSignal_0);
        cout << "Disable Drives via driverDisable() API." << endl;
        cout << "Read back driver setup via getDriverStatus()." << endl;
	    pInstType->getDriverStatus(uiSignal_0, drStatus);
        if(drStatus == DRIVER_DISABLE) {
            cout << "PASS: Driver status read back is equal to the setup. " << endl; 	      	
	    }
	    else {
            cout << "FAIL: Driver status read back IS NOT equal to the setup." << endl;
        }
        cout << endl;
		       
        // test driverEnable/getDriverStatus()
        cout << "Enable Drives via driverEnable() API." << endl;
        pInstType->driverEnable(uiSignal_0);
        cout << "Read back driver setup via getDriverStatus()." << endl;
	    pInstType->getDriverStatus(uiSignal_0, drStatus);
        if(drStatus == DRIVER_ENABLE) {
            cout << "PASS: Driver status read back is equal to the setup. " << endl; 	      	
	    }
	    else {
            cout << "FAIL: Driver status read back IS NOT equal to the setup." << endl;
        }
        cout << endl;
	
        // test disableComparator/getComparatorStatus()
        CSCCmpStatus cmpStatus;
        cout << "Disable Comparators via disableComparator()." << endl;
        pInstType->disableComparator(uiSignal_0);
        cout << "Read back comparator setup via getComparatorStatus()." << endl;
	    cmpStatus = pInstType->getComparatorStatus(uiSignal_0);
        if(cmpStatus == CMP_DISABLE) {
            cout << "PASS: Comparator status read back is equal to the setup. " << endl; 	      	
	    }
	    else {
            cout << "FAIL: Comparator status read back IS NOT equal to the setup." << endl;
        }
        cout << endl;

        // test enableComparator/getComparatorStatus()
        cout << "Enable Comparators via enableComparator()." << endl;
        pInstType->enableComparator(uiSignal_0);       
        cout << "Read back comparator setup via getComparatorStatus()." << endl;
        cmpStatus = pInstType->getComparatorStatus(uiSignal_0);
        if(cmpStatus == CMP_ENABLE){
            cout << "PASS: Comparator status read back is equal to the setup. " << endl;
        }else{
            cout << "FAIL: Comparator status read back IS NOT equal to the setup." << endl;
        }
        cout << endl;

        // test disableVClamp/ getVClampStatus()
        CSCVClampStatus vcStatus;
        cout << "Disable Voltage clamp via disableVClamp().\n" << endl;
        pInstType->disableVClamp(uiSignal_0);
        cout << "Read back voltage clamp setup via getVClampStatus()." << endl;
        pInstType->getVClampStatus(uiSignal_0, vcStatus);
        if(vcStatus == VCLAMP_DISABLE){
            cout << "PASS: Voltage clamp status read back is equal to the setup. " << endl;
        }else{
            cout << "FAIL: Voltage clamp status read back IS NOT equal to the setup." << endl;
        }
        cout << endl;
       
        // test enableVClamp/ getVClampStatus()
        cout << "Enable Voltage clamp via enableVClamp().\n" << endl;
        pInstType->enableVClamp(uiSignal_0);
        cout << "Read back voltage clamp setup via getVClampStatus()." << endl;
        pInstType->getVClampStatus(uiSignal_0, vcStatus);
        if(vcStatus == VCLAMP_ENABLE){
            cout << "PASS: Voltage clamp status read back is equal to the setup. " << endl;
        }else{
            cout << "FAIL: Voltage clamp status read back IS NOT equal to the setup." << endl;
        } 
        cout << endl;

		// Test read back range APIs
        // Read back Drive range setup
		setValue = 2.0;
		range = 8.0;
        pInstType->setVIH(uiSignal_0, range, setValue);
        cout << "Set driver voltage range to "<< (double)range << "via API setVIH()" << endl;
        getValue = 0.0;
        pInstType->getDriveVRange(uiSignal_0, getValue);
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
		cout << "Driver voltage range setup on HW is: " << (double)getValue << endl;
        if((getValue <= range + DeltaValue) && 
           (getValue >= range - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW?????\n" << endl;
        }
        cout << endl;
        //} 

       
        // Read back Compare voltage range setup
		setValue = 1.0;
		range = 8.0;
        pInstType->setVOH(uiSignal_0, range, setValue);
        cout << "Set compare voltage range to "<< (double)range << "via API setVOH()" << endl;
        getValue = 0.0;
        pInstType->getCompareVRange(uiSignal_0, getValue);
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
		cout << "Compare voltage range setup on HW is: " << (double)getValue << endl;
        if((getValue <= range + DeltaValue) && 
           (getValue >= range - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW." << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW." << endl;
        }
        cout << endl;
        //} 

		// Read back Force/Clamp voltage range setup
		setValue = 0.6;
		range = 8.0;
        pInstType->setVClampLo(uiSignal_0, range, setValue);
        cout << "Set ForceV / VClamp voltage range to "<< (double)range << "via API setVClampLo()" << endl;
        getValue = 0.0;
        pInstType->getForceClampVRange(uiSignal_0, getValue);
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
		cout << "Force Voltage / VClamp voltage range setup on HW is: " << (double)getValue << endl;
        if((getValue <= range + DeltaValue) && 
           (getValue >= range - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW?????\n" << endl;
        }
        cout << endl;
        //} 
        
        // Test setDriveModeVIHH/setDriveModeHiZ/getDriveMode APIs
        // test setDriveModeVIHH
        CSCDriveMode mode = UNKNOWN_DRIVEMODE;
        cout << "Test setDriveMode()/getDriveMode() API." << endl;
        pInstType->setDriveModeVIHH(uiSignal_0);
        cout << "Set drive mode to  DRIVE_VIHH." << endl;
        cout << "Read back drive mode setup via getDriveMode()." << endl;  
        pInstType->getDriveMode(uiSignal_0, mode);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(mode == DRIVE_VIHH) {
            cout << "PASS: Read back Drive Mode is equal to the setup." << endl;
        }
        else {
            cout << "FAIL: Read back Drive Mode is not equal to the setup." << endl;
        }
        cout << endl;
        //}
  
		// test setDriveModeHiZ()
        pInstType->setDriveModeHiZ(uiSignal_0);
        cout << "Set drive mode to normal HiZ drive mode. \n" << endl;
        mode = UNKNOWN_DRIVEMODE;  
        cout << "Read back drive mode setup via getDriveMode()." << endl;
        pInstType->getDriveMode(uiSignal_0, mode);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(mode == DRIVE_HIZ) {
            cout << "PASS: Read back Drive Mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back Drive Mode is not equal to the setup????? \n" << endl;
        }
        cout << endl;
        //}

        // test VM vector size read back
        cout << "getVMemDepth function test" <<endl;
        csc::VecMemAddr vm_size;
        for (int mod=0; mod<4; mod++) {
            for (int slot=0; slot<10; slot++) {
                vm_size=pInstType->getVMemDepth(mod, slot);
                cout << "mod: " << mod << " slot: " << slot << " size:" << vm_size << endl;
            }
        }
       
    } 
    catch (CSCErrorException &e ){
	    //CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        //msg->output(csc::Error_T, e.getMessage().c_str());
        //char buf[128];
        cout << "DPIN96 DC Levels API Read/Write Unit Test Fail." << endl;
        result = 5;
        //sprintf(buf, "DPIN96 DC Levels Test Fail");
        //throw domain_error(buf);                   
    } 
}

// Validate voltage range and voltage value passing to DC Levels API functions.
// Valid voltage ranges are: 
// range 4.0v, min = -0.5v / max = 3.5v
// rnage 8.0v, min = -1.0v / max = 7.0v
// rnage 16.0v min = -2.0v / max = 14.0v
void testValidVoltage(CSCInstrumentType *pInstType, csc::SignalID sigID, DCApiFuncName whichAPI)
{
	double rngValue = 0.0;
	//double data = 0.0;
	double minValue = 0.0;
	double maxValue = 0.0;

	cout << "   Valid voltage range, valid min/max value test" << endl;

	// Test 4.0v range 
	rngValue = 4.1;
	cout << "Test 4.0v range." << endl;
	testValidVRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 4.0v range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 4.0 range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 4.0 v range." << endl;
    minValue = -1.0;
    testValidValueOnVR0(pInstType, sigID, whichAPI, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 4.0v range." << endl;
	}
	if (result == 2) {
        cout << "FAIL on valid minimum value test on 4.0v range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 4.0 v range." << endl;
    maxValue = 3.8;
    testValidValueOnVR0(pInstType, sigID, whichAPI, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 4.0v range." << endl;
	}
	if (result == 2) {
        cout << "FAIL on valid maximum value test on 4.0v range." << endl;
	}
	cout << endl;
	
    // Test 8.0v range
    rngValue = 7.9;
	cout << "Test 8.0v range." << endl;
	testValidVRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 8.0v range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 8.0 range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 8.0 v range." << endl;
    minValue = -1.2;
    testValidValueOnVR1(pInstType, sigID, whichAPI, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 8.0v range." << endl;
	}
	if (result == 2) {
        cout << "FAIL on valid minimum value test on 8.0v range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 8.0 v range." << endl;
    maxValue = 7.1;
    testValidValueOnVR1(pInstType, sigID, whichAPI, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 8.0v range." << endl;
	}
	if (result == 2) {
        cout << "FAIL on valid maximum value test on 8.0v range." << endl;
	}
	cout << endl; 

	// Test 16.0v range
    rngValue = 17.0;
	cout << "Test 8.0v range." << endl;
	testValidVRange(pInstType, sigID, whichAPI, rngValue);
	if(result == 0) {
	    cout << "PASS on 16.0v range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 16.0 range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 16.0 v range." << endl;
    minValue = -2.2;
    testValidValueOnVR2(pInstType, sigID, whichAPI, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 16.0v range." << endl;
	}
	if (result == 2) {
        cout << "FAIL on valid minimum value test on 16.0v range." << endl;
	}
	cout << endl;


	cout << "Test valid maximum value on 8.0 v range." << endl;
    maxValue = 14.1;
    testValidValueOnVR2(pInstType, sigID, whichAPI, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 16.0v range." << endl;
	}
	if (result == 2) {
        cout << "FAIL on valid maximum value test on 16.0v range." << endl;
	}
	cout << endl;
    

}

void testValidVRange(CSCInstrumentType *pInstType, csc::SignalID sigID, 
					 DCApiFuncName whichAPI, double range)
{
    double value = 1.0;
	
    try{

        switch(whichAPI) {
		    case testSetVIH:
				pInstType->setVIH(sigID, range, value);
			    break;

            case testSetVIL:
				pInstType->setVIL(sigID, range, value);
			    break;

		    case testSetVOH:
				pInstType->setVOH(sigID, range, value);
			    break;

		    case testSetVOL:
				pInstType->setVOL(sigID, range, value);
			    break;

		    case testSetVIHH:
				pInstType->setVIHH(sigID, range, value);
			    break;

		    case testSetVClampHi:
				pInstType->setVClampHi(sigID, range, value);
			    break;

            case testSetVClampLo:
				pInstType->setVClampLo(sigID, range, value);
			    break;

		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}

	}
	catch (CSCErrorServicesInvalidVRngException &e ){
        cout << "   Have detected invalid range passing through." << endl;
		result = 0;
		return;
	}

	cout << "    Can not detect invalid voltage range passing through." << endl;
	result = 1;

}


// 4.0v range. test valid min/max value.
void testValidValueOnVR0(CSCInstrumentType *pInstType, csc::SignalID sigID, 
					     DCApiFuncName whichAPI, double value)
{
    double range = 4.0;
	
    try{
        switch(whichAPI) {
		    case testSetVIH:
                pInstType->setVIH(sigID, range, value);
			    break;

            case testSetVIL:
				pInstType->setVIL(sigID, range, value);
			    break;

		    case testSetVOH:
				pInstType->setVOH(sigID, range, value);
			    break;

		    case testSetVOL:
				pInstType->setVOL(sigID, range, value);
			    break;

		    case testSetVIHH:
				pInstType->setVIHH(sigID, range, value);
			    break;

		    case testSetVClampHi:
				pInstType->setVClampHi(sigID, range, value);
			    break;

            case testSetVClampLo:
				pInstType->setVClampLo(sigID, range, value);
			    break;

		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}		
	}
	catch (CSCErrorServicesVOutOfRngException &e ){
        cout << "   Have detected invalid voltage value passing through on 4.0v range." << endl;
		result = 0;
		return;
	}

	cout << "   Can not detect invalid voltage value passing through on 4.0v range." << endl;
	result = 2;

}


// 8.0v range
void testValidValueOnVR1(CSCInstrumentType *pInstType, csc::SignalID sigID, 
					     DCApiFuncName whichAPI, double value)
{
	double range = 8.0;
	
    try{
        // test minimum value
        switch(whichAPI) {
		    case testSetVIH:
                pInstType->setVIH(sigID, range, value);
			    break;

            case testSetVIL:
				pInstType->setVIL(sigID, range, value);
			    break;

		    case testSetVOH:
				pInstType->setVOH(sigID, range, value);
			    break;

		    case testSetVOL:
				pInstType->setVOL(sigID, range, value);
			    break;

		    case testSetVIHH:
				pInstType->setVIHH(sigID, range, value);
			    break;

		    case testSetVClampHi:
				pInstType->setVClampHi(sigID, range, value);
			    break;

            case testSetVClampLo:
				pInstType->setVClampLo(sigID, range, value);
			    break;

		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}

	}
	catch (CSCErrorServicesVOutOfRngException &e ){
        cout << "Have detected invalid value passing through on 8.0v range." << endl;
		result = 0;
		return;
	}

	cout << "Can not detect invalid value passing through on 8.0v range." << endl;
	result = 2;

}

// 16.0v range
void testValidValueOnVR2(CSCInstrumentType *pInstType, csc::SignalID sigID, 
					     DCApiFuncName whichAPI, double value)
{
	double range = 16.0;
	
    try{
        
        switch(whichAPI) {
		    case testSetVIH:
                pInstType->setVIH(sigID, range, value);
			    break;

            case testSetVIL:
				pInstType->setVIL(sigID, range, value);
			    break;

		    case testSetVOH:
				pInstType->setVOH(sigID, range, value);
			    break;

		    case testSetVOL:
				pInstType->setVOL(sigID, range, value);
			    break;

		    case testSetVIHH:
				pInstType->setVIHH(sigID, range, value);
			    break;

		    case testSetVClampHi:
				pInstType->setVClampHi(sigID, range, value);
			    break;

            case testSetVClampLo:
				pInstType->setVClampLo(sigID, range, value);
			    break;

		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}

	}
	catch (CSCErrorServicesVOutOfRngException &e ){
        cout << "Have detected invalid value passing through on 16.0v range." << endl;
		result = 0;
		return;
	}

	cout << "Can not detect invalid value passing through on 16.0v range." << endl;
	result = 2;

}
